#include <Key.h>
#include <Keypad.h>
#include <LiquidCrystal.h>

// --- Definities ---
#define redLED1 10
#define redLED2 11
#define BUZZER_PIN 12
#define MQ2pin A4          // Rooksensor
#define Threshold 120      // aangepaste rookdrempel
#define KNOCK_SENSOR_PIN 13
#define LDR_PIN 9          // Digital LDR module

// Functie declaraties
void setLocked(bool locked);
void showWelcomeMessage();
void triggerAlarm(const char* message);
void clearAlarm();
void playKeyTone(char key);
void playSuccessTone();

// Variabelen
char* password = "1234";
int pozisyon = 0;
bool smokeDetected = false;
bool knockDetected = false;
bool ldrDetected = false;
bool alarmActive = false;

const byte rows = 4;
const byte cols = 4;

char keyMap[rows][cols] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[rows] = {1, 2, 3, 4};
byte colPins[cols] = {5, 6, 7, 8};

Keypad myKeypad = Keypad(makeKeymap(keyMap), rowPins, colPins, rows, cols);
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

int keyFrequencies[rows][cols] = {
  {262, 294, 330, 349},
  {392, 440, 494, 523},
  {587, 659, 698, 784},
  {880, 988, 1047, 1175}
};

void setup() {
  lcd.begin(16, 2);
  pinMode(redLED1, OUTPUT);
  pinMode(redLED2, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(KNOCK_SENSOR_PIN, INPUT);
  pinMode(LDR_PIN, INPUT); // Digital LDR input
  setLocked(true);
  showWelcomeMessage();
  delay(20000);  // MQ2 opwarmtijd
}

void loop() {
  // --- Keypad check ---
  char key = myKeypad.getKey();

  if (alarmActive) {
    // Alleen wachtwoord kan alarm uitschakelen
    if (key) {
      if (key == password[pozisyon]) {
        pozisyon++;
        if (pozisyon == 4) {
          // Correct wachtwoord
          alarmActive = false;
          smokeDetected = false;
          knockDetected = false;
          ldrDetected = false;
          noTone(BUZZER_PIN);
          setLocked(false);
          lcd.clear();
          lcd.print("*** Verified ***");
          playSuccessTone();
          pozisyon = 0;
          delay(3000);
          showWelcomeMessage();
        }
      } else {
        pozisyon = 0;  // reset bij fout
        lcd.clear();
        lcd.print("Wrong Password!");
        tone(BUZZER_PIN, 200, 300); 
        delay(1000);
        showWelcomeMessage();
      }
    }
    return; // geen andere checks zolang alarm actief
  }

  if (key) {
    playKeyTone(key);
  }

  // --- MQ2 Rooksensor ---
  int sensorValue = analogRead(MQ2pin);
  if (sensorValue > Threshold && !smokeDetected) {
    smokeDetected = true;
    triggerAlarm("SMOKE DETECTED");
  }

  // --- Knock sensor ---
  if (digitalRead(KNOCK_SENSOR_PIN) == LOW && !knockDetected) {
    knockDetected = true;
    triggerAlarm("KNOCK DETECTED");
  }

  // --- LDR / Laser sensor ---
  if (digitalRead(LDR_PIN) == HIGH && !ldrDetected) {
    ldrDetected = true;
    triggerAlarm("LASER BROKEN");
  }

  // --- Welkomstscherm ---
  if (!alarmActive && !smokeDetected && !knockDetected && !ldrDetected && !key) {
    showWelcomeMessage();
  }

  delay(100);
}

// --- Functies ---
void setLocked(bool locked) {
  digitalWrite(redLED1, locked ? HIGH : LOW);
  digitalWrite(redLED2, locked ? LOW : HIGH);
}

void showWelcomeMessage() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  Welcome");
  lcd.setCursor(0, 1);
  lcd.print("  Enter Password");
}

void triggerAlarm(const char* message) {
  lcd.clear();
  lcd.print(message);
  lcd.setCursor(0, 1);
  lcd.print("EVACUATE NOW");
  tone(BUZZER_PIN, 1000);
  alarmActive = true;
  setLocked(true);
}

void playKeyTone(char key) {
  for (byte i = 0; i < rows; i++) {
    for (byte j = 0; j < cols; j++) {
      if (keyMap[i][j] == key) {
        tone(BUZZER_PIN, keyFrequencies[i][j], 100);
        return;
      }
    }
  }
}

void playSuccessTone() {
  tone(BUZZER_PIN, 523, 200);
  delay(200);
  tone(BUZZER_PIN, 659, 200);
  delay(200);
  tone(BUZZER_PIN, 784, 400);
  delay(400);
  noTone(BUZZER_PIN);
}

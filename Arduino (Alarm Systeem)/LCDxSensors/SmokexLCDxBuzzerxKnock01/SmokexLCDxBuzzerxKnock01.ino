#include <Key.h>
#include <Keypad.h>
#include <LiquidCrystal.h>

// --- Definities ---
#define redLED1 10
#define redLED2 11
#define BUZZER_PIN 12
#define MQ2pin A4 // Analoog pin voor rookdetector (MQ2)
#define Threshold 400000
#define KNOCK_SENSOR_PIN 13

// Functie declaraties
void setLocked(int locked);
void showWelcomeMessage();
void triggerSmokeAlarm();
void triggerKnockAlarm();
void clearAlarm();
void silenceAlarm();
void playKeyTone(char key);
bool isInvalidKey(char key);
void showInvalidKeyMessage();
void unlockSystem();
void playSuccessTone();

// Variabelen
char* password = "1234";
int pozisyon = 0;
bool smokeDetected = false;
bool knockDetected = false;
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
  pinMode(KNOCK_SENSOR_PIN, INPUT);  // Let op: INPUT, geen INPUT_PULLUP
  setLocked(true);
  showWelcomeMessage();
  delay(20000);  // MQ2 opwarmtijd
}

unsigned long lastKeyTime = 0;      // Tijdstip van laatste toetsaanslag
const unsigned long disableDuration = 5000; // 5 seconden pauze

void loop() {
  char key = myKeypad.getKey();

  // --- Detecteer toets en update tijd ---
  if (key) {
    lastKeyTime = millis();  // sla de tijd van laatste toets op
    playKeyTone(key);

    if (alarmActive && isInvalidKey(key)) {
      silenceAlarm();
      showInvalidKeyMessage();
      showWelcomeMessage();
    }
    else if (isInvalidKey(key)) {
      pozisyon = 0;
      setLocked(true);
      showInvalidKeyMessage();
      showWelcomeMessage();
    }
    else {
      if (key == password[pozisyon]) {
        pozisyon++;
        if (pozisyon == 4) {
          unlockSystem();
          pozisyon = 0;
        }
      } else {
        pozisyon = 0;
        lcd.clear();
        lcd.print(" Wrong Password!");
        tone(BUZZER_PIN, 200, 300); // korte lage piep
        delay(1000);
        showWelcomeMessage();
      }
    }
  }

  // --- Alleen rook/knock detecteren als 5 seconden voorbij zijn sinds laatste toets ---
  if (millis() - lastKeyTime > disableDuration) {
    float sensorValue = analogRead(MQ2pin);

    // Rookdetectie
    if (sensorValue > Threshold && !smokeDetected) {
      smokeDetected = true;
      alarmActive = true;
      triggerSmokeAlarm();
    } 
    else if (sensorValue <= Threshold && smokeDetected) {
      smokeDetected = false;
      if (alarmActive) {
//        alarmActive = false;
  //      clearAlarm();
        showWelcomeMessage();
      }
    }

    // Knockdetectie
    bool currentKnockState = (digitalRead(KNOCK_SENSOR_PIN) == LOW);
    if (currentKnockState && !knockDetected) {
      knockDetected = true;
      alarmActive = true;
      triggerKnockAlarm();
    }
    else if (!currentKnockState && knockDetected) {
      knockDetected = false;
      if (alarmActive) {
        alarmActive = false;
        clearAlarm();
        showWelcomeMessage();
      }
    }
  }

  // Alleen welkomsscherm tonen als alles rustig is
  if (!alarmActive && !smokeDetected && !knockDetected && !key) {
    showWelcomeMessage();
  }

  delay(100);
}



// --------- Functies ---------

void setLocked(int locked) {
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

void triggerSmokeAlarm() {
  lcd.clear();
  lcd.print(" SMOKE DETECTED ");
  lcd.setCursor(0, 1);
  lcd.print("  EVACUATE NOW  ");
  tone(BUZZER_PIN, 1000);
}

void triggerKnockAlarm() {
  lcd.clear();
  lcd.print("KNOCK DETECTED");
  lcd.setCursor(0, 1);
  lcd.print(" EVACUATE NOW ");
  tone(BUZZER_PIN, 1000);
}

void clearAlarm() {
  noTone(BUZZER_PIN);
}

void silenceAlarm() {
  alarmActive = false;
  noTone(BUZZER_PIN);
}

bool isInvalidKey(char key) {
  return (key == '*' || key == '#' || key == 'A' ||
          key == 'B' || key == 'C' || key == 'D');
}

void showInvalidKeyMessage() {
  lcd.clear();
  lcd.print("  Invalid Key!");
  delay(1000);
}

void unlockSystem() {
  setLocked(false);
  lcd.clear();
  lcd.print("*** Verified ***");
  playSuccessTone();
  delay(3000);
  lcd.clear();
  lcd.print("  You are so");
  lcd.setCursor(0, 1);
  lcd.print("   Gnarrlyy <3");
  delay(7000);
  lcd.clear();

  // RESET-sensorstatus na verificatie
  smokeDetected = false;
  knockDetected = false;
  alarmActive = false;
  noTone(BUZZER_PIN);
  showWelcomeMessage();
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

#include <Key.h>
#include <Keypad.h>
#include <LiquidCrystal.h>

// --- Definities ---
#define redLED1 10
#define redLED2 11
#define BUZZER_PIN 12
#define MQ2pin A4                // rookdetector
#define KNOCK_SENSOR_PIN 13      // knock sensor
#define LDR_PIN A5               // laser-gebroken detectie

int ldrThreshold = 6000;          // LDR waarde wanneer laser onderbroken wordt

// Functie declaraties
void setLocked(int locked);
void showWelcomeMessage();
void triggerSmokeAlarm();
void triggerKnockAlarm();
void triggerLaserAlarm();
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

// Status flags
bool smokeDetected = false;       // actuele sensor status
bool knockDetected = false;
bool laserBroken = false;

bool smokeTriggered = false;      // alarm actief of geweest sinds laatste unlock
bool knockTriggered = false;
bool laserTriggered = false;

bool alarmActive = false;

const byte rows = 4;
const byte cols = 4;

char keyMap[rows][cols] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[rows] = {1,2,3,4};
byte colPins[cols] = {5,6,7,8};

Keypad myKeypad = Keypad(makeKeymap(keyMap), rowPins, colPins, rows, cols);
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

int keyFrequencies[rows][cols] = {
  {262, 294, 330, 349},
  {392, 440, 494, 523},
  {587, 659, 698, 784},
  {880, 988, 1047, 1175}
};

unsigned long lastKeyTime = 0;
const unsigned long disableDuration = 5000; // 5 sec pauze

void setup() {
  lcd.begin(16, 2);
  pinMode(redLED1, OUTPUT);
  pinMode(redLED2, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(KNOCK_SENSOR_PIN, INPUT_PULLUP); // pullup tegen floating

  setLocked(true);
  showWelcomeMessage();
  delay(20000); // MQ2 opwarmtijd
}

void loop() {
  // ----------- KEYPAD -----------
  char key = myKeypad.getKey();

  if (key) {
    lastKeyTime = millis();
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
        tone(BUZZER_PIN, 200, 300);
        delay(1000);
        showWelcomeMessage();
      }
    }
  }

  // ----------- SENSOR DETECTIE -----------
  if (millis() - lastKeyTime > disableDuration) {

    // --- LASER ---
    int ldrValue = analogRead(LDR_PIN);
    if (ldrValue < ldrThreshold) {
      laserBroken = true;
      if (!laserTriggered) {
        laserTriggered = true;
        alarmActive = true;
        triggerLaserAlarm();
      }
    } else {
      laserBroken = false; // reset sensor status, alarm blijft tot wachtwoord
    }

    // --- ROOK ---
    float sensorValue = analogRead(MQ2pin);
    if (sensorValue > 4000) {
      smokeDetected = true;
      if (!smokeTriggered) {
        smokeTriggered = true;
        alarmActive = true;
        triggerSmokeAlarm();
      }
    } else {
      smokeDetected = false;
    }

    // --- KNOCK ---
    bool currentKnockState = (digitalRead(KNOCK_SENSOR_PIN) == LOW);
    if (currentKnockState) {
      knockDetected = true;
      if (!knockTriggered) {
        knockTriggered = true;
        alarmActive = true;
        triggerKnockAlarm();
      }
    } else {
      knockDetected = false;
    }
  }

  // Standaard welkom scherm
  if (!alarmActive && !smokeDetected && !knockDetected && !laserBroken && !key) {
    showWelcomeMessage();
  }

  delay(100);
}

// ---------------------- FUNCTIES ----------------------
void setLocked(int locked) {
  digitalWrite(redLED1, locked ? HIGH : LOW);
  digitalWrite(redLED2, locked ? LOW : HIGH);
}

void showWelcomeMessage() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  Welcome");
  lcd.setCursor(0, 1);
  lcd.print(" Enter Password");
}

void triggerSmokeAlarm() {
  lcd.clear();
  lcd.print(" SMOKE DETECTED ");
  lcd.setCursor(0, 1);
  lcd.print(" EVACUATE NOW! ");
  tone(BUZZER_PIN, 1000);
}

void triggerKnockAlarm() {
  lcd.clear();
  lcd.print("KNOCK DETECTED");
  lcd.setCursor(0, 1);
  lcd.print(" EVACUATE NOW ");
  tone(BUZZER_PIN, 1000);
}

void triggerLaserAlarm() {
  lcd.clear();
  lcd.print(" LASER TRIPPED ");
  lcd.setCursor(0, 1);
  lcd.print(" INTRUDER!!! ");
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
  lcd.print(" Invalid Key!");
  delay(1000);
}

void unlockSystem() {
  setLocked(false);
  lcd.clear();
  lcd.print("*** Verified ***");
  playSuccessTone();
  delay(3000);

  // Alarm uitzetten
  alarmActive = false;
  noTone(BUZZER_PIN);
  showWelcomeMessage();

  // Flags resetten zodat nieuwe triggers weer kunnen afgaan
  smokeTriggered = false;
  knockTriggered = false;
  laserTriggered = false;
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

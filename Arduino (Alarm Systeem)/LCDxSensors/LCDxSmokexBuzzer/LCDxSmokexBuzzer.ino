#include <Key.h>
#include <Keypad.h>
#include <LiquidCrystal.h>

#define redLED1 10
#define redLED2 11
#define BUZZER_PIN 12
#define SMOKE_SENSOR_PIN 9

char* password = "1234";
int pozisyon = 0;
bool smokeDetected = false;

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

// Frequency mapping for each key
int keyFrequencies[rows][cols] = {
  {262, 294, 330, 349},  // C4, D4, E4, F4
  {392, 440, 494, 523},  // G4, A4, B4, C5
  {587, 659, 698, 784},  // D5, E5, F5, G5
  {880, 988, 1047, 1175} // A5, B5, C6, D6
};

void setup() {
  lcd.begin(16, 2);
  pinMode(redLED1, OUTPUT);
  pinMode(redLED2, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(SMOKE_SENSOR_PIN, INPUT);
  setLocked(true);
}

void loop() {
  // Check smoke sensor (MQ-2 digital output)
  if (digitalRead(SMOKE_SENSOR_PIN) == LOW) { // LOW = Smoke detected
    if (!smokeDetected) {
      smokeDetected = true;
      lcd.clear();
      lcd.print(" SMOKE DETECTED ");
      lcd.setCursor(0, 1);
      lcd.print("  EVACUATE NOW  ");
      tone(BUZZER_PIN, 1000); // Continuous alarm
    }
  } 
  else if (smokeDetected) {
    smokeDetected = false;
    noTone(BUZZER_PIN);
    lcd.clear();
  }

  // Handle keypad input
  char whichKey = myKeypad.getKey();

  // Normal display when no smoke detected
  if (!smokeDetected) {
    lcd.setCursor(0, 0);
    lcd.print("  Welcome");
    lcd.setCursor(0, 1);
    lcd.print("  Enter Password");
  }

  if (whichKey) {
    playKeyTone(whichKey); // Play tone for any pressed key
    
    // If smoke alert is active and invalid key pressed
    if (smokeDetected && (whichKey == '*' || whichKey == '#' || whichKey == 'A' ||
        whichKey == 'B' || whichKey == 'C' || whichKey == 'D')) {
      silenceSmokeAlarm();
    }
    
    // Normal keypad processing
    if (whichKey == '*' || whichKey == '#' || whichKey == 'A' ||
        whichKey == 'B' || whichKey == 'C' || whichKey == 'D') {
      pozisyon = 0;
      setLocked(true);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("  Invalid Key!");
      delay(1000);
      lcd.clear();
    }
    
    if (whichKey == password[pozisyon]) {
      pozisyon++;
    }
    
    if (pozisyon == 4) {
      setLocked(false);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("*** Verified ***");
      playSuccessTone();
      delay(3000);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("  You are so");
      lcd.setCursor(0, 1);
      lcd.print("   Gnarrlyy <3");
      delay(7000);
      lcd.clear();
    }
  }
  delay(100);
}

void silenceSmokeAlarm() {
  smokeDetected = false;
  noTone(BUZZER_PIN);
  lcd.clear();
}

void setLocked(int locked) {
  if (locked) {
    digitalWrite(redLED1, HIGH);
    digitalWrite(redLED2, LOW);
  } else {
    digitalWrite(redLED1, LOW);
    digitalWrite(redLED2, HIGH);
  }
}

void playKeyTone(char key) {
  for (byte i = 0; i < rows; i++) {
    for (byte j = 0; j < cols; j++) {
      if (keyMap[i][j] == key) {
        tone(BUZZER_PIN, keyFrequencies[i][j], 100); // Play tone for 100ms
        return;
      }
    }
  }
}

void playSuccessTone() {
  tone(BUZZER_PIN, 523, 200); // C5
  delay(200);
  tone(BUZZER_PIN, 659, 200); // E5
  delay(200);
  tone(BUZZER_PIN, 784, 400); // G5
  delay(400);
  noTone(BUZZER_PIN);
}

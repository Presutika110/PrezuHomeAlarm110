#include <Keypad.h>

// --- Pins ---
const int ldrPin = A5;        // LDR / laser
const int buzzerPin = 12;     // buzzer
const int knockPin = 13;      // knock sensor

// --- Threshold ---
int thresholdValue = 600;

// --- Keypad Setup ---
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// --- Password ---
String correctPassword = "1234";
String inputPassword = "";

// --- State ---
bool alarmActive = false;

void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(knockPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  int ldrValue = analogRead(ldrPin);
  int knockState = digitalRead(knockPin);

  Serial.print("LDR: "); Serial.print(ldrValue);
  Serial.print(" | Knock: "); Serial.println(knockState);

  // --- Alarm trigger (latch) ---
  if (!alarmActive) {  // alleen triggeren als alarm nog niet actief
    if (ldrValue < thresholdValue) {
      alarmActive = true;
      Serial.println("ALARM TRIGGERED BY LDR");
    }
    else if (knockState == HIGH) {
      alarmActive = true;
      Serial.println("ALARM TRIGGERED BY KNOCK");
      delay(200);  // debounce knock
    }
  }

  // --- Alarm behaviour ---
  if (alarmActive) {
    tone(buzzerPin, 2000);  // buzzer blijft aan

    char key = keypad.getKey();
    if (key) {
      Serial.print("Pressed: "); Serial.println(key);

      if (key == '*') {
        inputPassword = ""; // clear input
        Serial.println("Input cleared");
      } 
      else if (key == '#') {
        // check password bij #
        if (inputPassword == correctPassword) {
          alarmActive = false;    // alarm uit
          inputPassword = "";
          noTone(buzzerPin);
          Serial.println("CORRECT PASSWORD - ALARM DISABLED");
        } else {
          inputPassword = "";
          Serial.println("WRONG PASSWORD");
        }
      } 
      else {
        inputPassword += key; // voeg cijfer toe
      }
    }
  } else {
    noTone(buzzerPin); // geen alarm
  }

  delay(50);
}

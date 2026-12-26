#include <Keypad.h>

// --- Pins ---
const int ldrPin = A5;
const int buzzerPin = 12;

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
  Serial.begin(9600);
}

void loop() {

  int ldrValue = analogRead(ldrPin);
  Serial.println(ldrValue);

  // --- Alarm trigger ---
  if (ldrValue < thresholdValue && !alarmActive) {
    alarmActive = true;
  }

  // --- Alarm behaviour ---
  if (alarmActive) {
    tone(buzzerPin, 2000);  // ALARM SOUND

    char key = keypad.getKey();
    if (key) {
      Serial.print("Pressed: ");
      Serial.println(key);

      if (key == '#') {
        inputPassword = "";  // reset input
      } 
      else if (key == '*') {
        // Check password
        if (inputPassword == correctPassword) {
          alarmActive = false;
          inputPassword = "";
          noTone(buzzerPin);
          Serial.println("CORRECT PASSWORD - ALARM DISABLED");
        } else {
          inputPassword = "";
          Serial.println("WRONG PASSWORD");
        }
      }
      else {
        inputPassword += key;
      }
    }
  }

  // --- No alarm ---
  if (!alarmActive) {
    noTone(buzzerPin);
  }

  delay(40);
}

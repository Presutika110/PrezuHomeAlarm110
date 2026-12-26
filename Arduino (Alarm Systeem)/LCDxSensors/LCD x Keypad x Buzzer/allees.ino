#include <Key.h>
#include <Keypad.h>
#include <LiquidCrystal.h>

#define redLED1 10
#define redLED2 9
#define buzzerPin 12

const char* password = "1234";
const int passwordLength = 4;

int pozisyon = 0;
int wrongAttempts = 0;

const byte rows = 4;
const byte cols = 4;

char keyMap[rows][cols] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// LCD-pinnen aangepast zodat pin 12 vrij blijft
LiquidCrystal lcd(8, 7, 6, 5, 4, 3);
byte rowPins[rows] = {A0, A1, A2, A3};
byte colPins[cols] = {A4, A5, 2, 11};  // Let op: pin 2 en 11 gebruikt voor keypad

Keypad myKeypad = Keypad(makeKeymap(keyMap), rowPins, colPins, rows, cols);

const int melody[] = {
  659, 698, 784, 880, 784, 698, 659,
  784, 880, 988, 1047, 988, 880,
  784, 880, 784, 659, 784
};

const int noteDurations[] = {
  250, 250, 250, 250, 250, 250, 500,
  250, 250, 250, 500, 250, 500,
  250, 250, 250, 250, 750
};

void setup() {
  lcd.begin(16, 2);
  pinMode(redLED1, OUTPUT);
  pinMode(redLED2, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  setLocked(true);
}

void loop() {
  static bool promptShown = false;
  char whichKey = myKeypad.getKey();

  if (!whichKey && !promptShown) {
    lcd.setCursor(0, 0);
    lcd.print("  Welcome       ");
    lcd.setCursor(0, 1);
    lcd.print("Enter Password  ");
    promptShown = true;
  }

  if (whichKey) {
    promptShown = false;

    if (whichKey == '*' || whichKey == '#' || whichKey == 'A' ||
        whichKey == 'B' || whichKey == 'C' || whichKey == 'D') {
      pozisyon = 0;
      wrongAttempts++;
      handleWrongAttempt();
    }
    else if (whichKey == password[pozisyon]) {
      pozisyon++;
      if (pozisyon == passwordLength) {
        setLocked(false);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("*** Verified ***");
        playMelody();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("  You are so");
        lcd.setCursor(0, 1);
        lcd.print("   Gnarrlyy <3");
        delay(7000);
        lcd.clear();
        pozisyon = 0;
        wrongAttempts = 0;
        setLocked(true);
      }
    }
    else {
      pozisyon = 0;
      wrongAttempts++;
      handleWrongAttempt();
    }
  }

  delay(100);
}

void setLocked(bool locked) {
  digitalWrite(redLED1, locked ? HIGH : LOW);
  digitalWrite(redLED2, locked ? LOW : HIGH);
  noTone(buzzerPin);  // Zorg dat buzzer stopt bij reset
}

void playMelody() {
  for (int i = 0; i < sizeof(melody) / sizeof(int); i++) {
    tone(buzzerPin, melody[i], noteDurations[i]);
    delay(noteDurations[i] + 50);
  }
  noTone(buzzerPin);
}

void handleWrongAttempt() {
  lcd.clear();
  if (wrongAttempts >= 3) {
    lcd.setCursor(0, 0);
    lcd.print("  ACCESS DENIED ");
    lcd.setCursor(0, 1);
    lcd.print(" Try again later");
    tone(buzzerPin, 200, 2000);
    delay(2500);
    noTone(buzzerPin);
    lcd.clear();
    wrongAttempts = 0;
  } else {
    lcd.setCursor(0, 0);
    lcd.print("  Wrong Key!");
    delay(1000);
    lcd.clear();
  }
}



// include the library code:
#include <Key.h>
#include <Keypad.h>
#include <LiquidCrystal.h>

#define redLED1 10
#define redLED2 11

char* password= "1234";
int pozisyon = 0;

const byte rows = 4;
const byte cols = 4;

char keyMap [rows] [cols] = {

  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
  
};

byte rowPins [rows] = {1, 2, 3, 4};
byte colPins [cols] = {5, 6, 7, 8};

Keypad myKeypad = Keypad(makeKeymap(keyMap), rowPins, colPins, rows, cols);
LiquidCrystal lcd (A0, A1, A2, A3, A4, A5);

void setup(){
  lcd.begin(16, 2);
  pinMode (redLED1, OUTPUT);
  pinMode (redLED2, OUTPUT);
  setLocked (true);
}

void loop(){
  char whichKey = myKeypad.getKey();

  lcd.setCursor(0, 0);
  lcd.print("  Welcome");
  lcd.setCursor(0, 1);
  lcd.print("  Enter Password");

  if(whichKey == '*' || whichKey == '#' || whichKey == 'A' ||
  whichKey == 'B' || whichKey =='C' || whichKey == 'D'){
    pozisyon=0;
    setLocked (true);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  Invalid Key!");
    delay(1000);
    lcd.clear();
  }
  if (whichKey == password [pozisyon]){
    pozisyon ++;
  }
  if(pozisyon == 4){
    setLocked (false);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("*** Verified ***");
    delay(3000);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  You are so");
    lcd.setCursor(0, 1);
    lcd.print("   Gnarrlyy <3");
    delay(7000);
    lcd.clear();
  }
  delay(100);
}

void setLocked(int locked){
  if(locked){
    digitalWrite(redLED1, HIGH);
    digitalWrite(redLED2, LOW);
  }
  else{
    digitalWrite(redLED1, LOW);
    digitalWrite (redLED2, HIGH);
  }
}

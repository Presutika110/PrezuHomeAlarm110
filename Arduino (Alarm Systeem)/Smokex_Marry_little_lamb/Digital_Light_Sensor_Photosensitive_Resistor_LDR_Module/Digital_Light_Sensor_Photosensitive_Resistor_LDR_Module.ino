//const int ldrPin = A5;     // digitale output van LDR module
//const int buzzerPin = 12;  // buzzer
//
//void setup() {
//  pinMode(ldrPin, INPUT);     // digitale input
//  pinMode(buzzerPin, OUTPUT); // buzzer
//  Serial.begin(9600);
//}
//
//void loop() {
//  int state = digitalRead(ldrPin);  // lees HIGH/LOW
//
//  Serial.print("LDR state: ");
//  Serial.println(state);
//
//  if (state == LOW) {
//    // Laser onderbroken → ALARM
//    tone(buzzerPin, 2000);
//  } 
//  else {
//    // Laser is goed → stil
//    noTone(buzzerPin);
//  }
//
//  delay(150);
//}


#define LDR_PIN 9

void setup() {
  pinMode(LDR_PIN, INPUT);  // of eventueel INPUT_PULLUP als nodig
  Serial.begin(9600);
}

void loop() {
  int ldrState = digitalRead(LDR_PIN);
  Serial.println(ldrState);  // zie HIGH of LOW wanneer laser zichtbaar of geblokkeerd
  delay(500);
}

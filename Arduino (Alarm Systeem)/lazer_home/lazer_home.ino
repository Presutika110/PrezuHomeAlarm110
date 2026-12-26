const int ldrPin = A5;
const int buzzerPin = 12;

int thresholdValue = 600;

void setup() {
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int ldrValue = analogRead(ldrPin);
  Serial.println(ldrValue);

  if (ldrValue < thresholdValue) {
    tone(buzzerPin, 2000);   // create a beep
  } else {
    noTone(buzzerPin);       // stop beep
  }

  delay(50);
}

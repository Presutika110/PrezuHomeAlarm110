const int smokePin = A5;
const int buzzerPin = 12;
const int buttonPin = 11;

const int smokeThreshold = 150;  // PAS DEZE WAARDE AAN NAAR JOUW MQ2

bool alarmActive = false;

void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // knop naar GND
  Serial.begin(9600);
}

void loop() {
  int smokeValue = analogRead(smokePin);
  Serial.println(smokeValue);

  // Rook gedetecteerd → alarm aan
  if (smokeValue > smokeThreshold) {
    alarmActive = true;
  }

  // Knop ingedrukt → alarm uit
  if (digitalRead(buttonPin) == LOW) {
    alarmActive = false;
    delay(300); // debounce
  }

  // Buzzer aan/uit
  if (alarmActive) {
    digitalWrite(buzzerPin, HIGH);
  } else {
    digitalWrite(buzzerPin, LOW);
  }
}

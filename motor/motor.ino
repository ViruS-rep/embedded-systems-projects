#define motorEnable 9   // PWM
#define motorInput1 8   // Direction 1
#define motorInput2 7   // Direction 2
#define potPin A0       // Potentiometer
#define switchPin 2     

void setup() {
  pinMode(motorEnable, OUTPUT);
  pinMode(motorInput1, OUTPUT);
  pinMode(motorInput2, OUTPUT);
  pinMode(switchPin, INPUT);
}

void loop() {
  int potValue = analogRead(potPin);         // 0–1023
  int motorSpeed = map(potValue, 0, 1023, 0, 255); // Scale to PWM range

  int direction = digitalRead(switchPin);

  if (direction == HIGH) {
    digitalWrite(motorInput1, HIGH);
    digitalWrite(motorInput2, LOW);
  } else {
    digitalWrite(motorInput1, LOW);
    digitalWrite(motorInput2, HIGH);
  }

  analogWrite(motorEnable, motorSpeed);
}

const int potPin = A0;       // Potentiometer 
const int ledPin = 9;        // LED to digital PWM pin 9
int potValue = 0;            
int ledBright = 0;       

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  potValue = analogRead(potPin);  // Read analog value (0–1023)
  ledBright = map(potValue, 0, 1023, 0, 255); // Map to 0–255
  analogWrite(ledPin, ledBright); // Set LED brightness
  delay(20); // for proper execution
}

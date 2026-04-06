#include <Servo.h>

Servo wiper;

const int buttonPin = 2;
const int servoPin = 9;

int pos = 0;
bool increasing = true;

void setup() {
  pinMode(buttonPin, INPUT);
  wiper.attach(servoPin);
  wiper.write(90); 
}

void loop() {
  if (digitalRead(buttonPin) == HIGH) {
    // Move servo in the current direction
    if (increasing) {
      pos++;
      if (pos >= 100) {
        pos = 100;
        increasing = false;
        
      }
    } else {
      pos--;
      if (pos <= 0) {
        pos = 0;
        increasing = true;
        
      }
    }
    wiper.write(pos);
    delay(15); 
  } else {
    // Stop servo at current position
    wiper.write(-90);
    delay(10);
  }
}

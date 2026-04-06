int pirPin = 2;
int ledPin = 3;
int buzzerPin = 4;
int buttonPin = 5;
int tempPin = A0;

bool buzzerActive = false;
unsigned long buzzerStartTime = 0;

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // active LOW
  Serial.begin(9600);
}

void loop() {
  int motion = digitalRead(pirPin);
  int button = digitalRead(buttonPin);
  float temp = analogRead(tempPin) * (5.0 / 1023.0) * 100;

  //LED Logic
  if (motion == HIGH && temp < 30.0) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }

  //Buzzer Logic
  if (temp > 80.0 && !buzzerActive) {
    buzzerActive = true;
    buzzerStartTime = millis();
  }

  if (buzzerActive) {
    unsigned long elapsed = millis() - buzzerStartTime;
    if (elapsed <= 5000) {
      if ((elapsed / 1000) % 2 == 0) {
        digitalWrite(buzzerPin, HIGH);
      } else {
        digitalWrite(buzzerPin, LOW);
      }
    } else {
      digitalWrite(buzzerPin, LOW);
      if (button == LOW) {
        buzzerActive = false; 
      }
    }
  } else {
    digitalWrite(buzzerPin, LOW);
  }
}

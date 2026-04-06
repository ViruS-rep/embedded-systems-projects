#include <LiquidCrystal.h>

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const int sensorPin = A0;
const float zeroCurrentVoltage = 2.5;
const float sensitivity = 0.011; // V/A for WCS1500

void setup() {
  lcd.begin(16, 2);
  lcd.print("Current Sensor");
}

void loop() {
  int raw = analogRead(sensorPin);
  float voltage = raw * (5.0 / 1023.0);
  float current = ((voltage - zeroCurrentVoltage-0.0024) / sensitivity); //the 0.0024 is for caliberation with zero current for open circuit across WCS1500

  lcd.setCursor(0, 1);
  lcd.print("I = ");
  lcd.print(current, 2);
  lcd.print(" A   ");
  delay(500);
}

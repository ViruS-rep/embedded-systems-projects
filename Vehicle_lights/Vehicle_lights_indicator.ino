#include <Adafruit_NeoPixel.h>

#define LED_PIN     6
#define NUM_LEDS    20

#define LEFT_INDICATOR_PIN   2
#define RIGHT_INDICATOR_PIN  3
#define HEADLIGHT_PIN        4

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

unsigned long previousMillis = 0;
const long blinkInterval = 200; 
bool blinkState = false;

void setup() {
  strip.begin();
  strip.show();

  pinMode(LEFT_INDICATOR_PIN, INPUT_PULLUP);
  pinMode(RIGHT_INDICATOR_PIN, INPUT_PULLUP);
  pinMode(HEADLIGHT_PIN, INPUT_PULLUP);
}

void loop() {
  // Read button states
  bool leftOn = !digitalRead(LEFT_INDICATOR_PIN);
  bool rightOn = !digitalRead(RIGHT_INDICATOR_PIN);
  bool headlightOn = !digitalRead(HEADLIGHT_PIN);

  // blinking time
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= blinkInterval) {
    previousMillis = currentMillis;
    blinkState = !blinkState;
  }

  // Headlights (middle 10 LEDs: 5–14)
  for (int i = 5; i < 15; i++) {
    strip.setPixelColor(i, headlightOn ? strip.Color(255, 255, 0) : 0); // Yellow
  }

  //Left Indicator (LEDs 0–4)
  for (int i = 0; i < 5; i++) {
    if (leftOn && blinkState) {
      strip.setPixelColor(i, strip.Color(255, 165, 0)); // Orange
    } else {
      strip.setPixelColor(i, 0); // Off
    }
  }

  //Right Indicator (LEDs 15–19)
  for (int i = 15; i < 20; i++) {
    if (rightOn && blinkState) {
      strip.setPixelColor(i, strip.Color(255, 165, 0)); // Orange
    } else {
      strip.setPixelColor(i, 0); // Off
    }
  }

  strip.show();
}

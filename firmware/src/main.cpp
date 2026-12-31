#include <Arduino.h>
#include <Wire.h>

#include "btle.h"
#include "display.h"
#include "prefs.h"
#include "sensor.h"

uint16_t co2Concentration;
float temperature;
float relativeHumidity;

void setup() {
  Serial.begin(115200);
  // while (!Serial) delay(100);

  Prefs::setup();
  Wire.setPins(5, 6);
  Wire.begin();
  Display::setup();
  BTLE::setup();
  Display::drawSensor(0, 0, 0);

  delay(250);
  Sensor::setup(digitalRead(Prefs::BUTTON_PIN) == LOW);
}

void loop() {
  Prefs::update();
  if (Prefs::screen == Prefs::Screen::None) {
    if (Sensor::update(co2Concentration, temperature, relativeHumidity)) {
      if (Serial) {
        Serial.printf("%d PPM %0.2f C\n", co2Concentration, temperature);
      }
      Display::drawSensor(co2Concentration, temperature, relativeHumidity);
      BTLE::update(co2Concentration, temperature, relativeHumidity);
    }
  }
}

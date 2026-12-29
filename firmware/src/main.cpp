#include <Arduino.h>
#include <Wire.h>

#include "btle.h"
#include "display.h"
#include "prefs.h"
#include "sensor.h"

const int SAMPLE_PERIOD = 10000;
uint16_t co2Concentration;
float temperature;
float relativeHumidity;

void setup() {
  Serial.begin(115200);
  // while (!Serial) {
  //   delay(100);
  // }

  Prefs::setup();
  Wire.setPins(5, 6);
  Wire.begin();
  Display::setup();
  BTLE::setup();
  Display::drawSensor(co2Concentration, temperature, relativeHumidity);

  delay(500);
  Sensor::setup(digitalRead(Prefs::BUTTON_PIN) == LOW);
}

void loop() {
  Prefs::update();
  if (Prefs::screen == Prefs::Screen::None) {
    if (Sensor::update(co2Concentration, temperature, relativeHumidity)) {
      Serial.printf("%d PPM %0.2f C\n", co2Concentration, temperature);
      Display::drawSensor(co2Concentration, temperature, relativeHumidity);
      BTLE::update(co2Concentration, temperature, relativeHumidity);
    }
  }
}

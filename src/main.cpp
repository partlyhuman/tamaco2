#include <Arduino.h>
#include <Wire.h>

#include "btle.h"
#include "display.h"
#include "sensor.h"

const int SAMPLE_PERIOD = 10000;

void setup() {
  Serial.begin(115200);
  // while (!Serial) {
  //   delay(100);
  // }

  Display::setup();
  Sensor::setup();
  BTLE::setup();
}

void loop() {
  uint16_t co2Concentration;
  float temperature;
  float relativeHumidity;
  Sensor::update(co2Concentration, temperature, relativeHumidity);
  Display::update(co2Concentration, temperature, relativeHumidity);
  BTLE::update(co2Concentration, temperature, relativeHumidity);
  delay(SAMPLE_PERIOD);
}

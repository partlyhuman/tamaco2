#pragma once
#include <Arduino.h>

namespace Display {

void setup();

void redrawLastSensor();
void drawSensor(uint16_t co2Concentration, float temperature,
                float relativeHumidity);

void drawMenu(const char* label, const char* value);

}  // namespace Display
#pragma once
#include <Arduino.h>

namespace Display {

void setup();
void update(uint16_t co2Concentration, float temperature,
            float relativeHumidity);

}  // namespace Display
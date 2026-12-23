#pragma once
#include <Arduino.h>

namespace BTLE {

void setup();
void update(uint16_t co2Concentration, float temperature,
            float relativeHumidity);

}  // namespace BTLE
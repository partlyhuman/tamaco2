#pragma once

#include <Arduino.h>

namespace Sensor {

void setup(bool reset);

bool update(uint16_t &co2Concentration, float &temperature,
            float &relativeHumidity);

}  // namespace Sensor
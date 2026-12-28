#pragma once
#include <Arduino.h>

namespace Prefs {

enum class Screen {
  None = 0,
  // SamplePeriod,
  Brightness,
  TempUnits,
  // TempCalibration,
  COUNT
};

enum class TempUnits { C, F };

const int BUTTON_PIN{9};
extern TempUnits units;
extern Screen screen;
extern int refresh;
extern uint8_t brightness;
void setup();
void update();

}  // namespace Prefs
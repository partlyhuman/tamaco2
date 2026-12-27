#include "prefs.h"

#include <AceButton.h>
#include <Preferences.h>

#include <array>
#include <map>
#include <string>
#include <tuple>

#include "display.h"

// built-in BOOT button
#define BUTTON_PIN 9
using namespace ace_button;

namespace Prefs {

Preferences prefs;
AceButton button(BUTTON_PIN);

Screen screen{Screen::None};

int tempUnitsIndex;
TempUnits units;

int refresh;
int samplePeriodIndex;

uint8_t brightness;
int brightnessIndex;

int tempCalibration;

const std::array TEMP_UNITS_OPTIONS{TempUnits::C, TempUnits::F};
const std::array SAMPLE_PERIOD_OPTIONS{1000,  5000,  10000,  15000,
                                       30000, 60000, 300000, 600000};
const std::array BRIGHTNESS_OPTIONS{4, 8, 16, 32, 255};
const int TEMP_CALIBRATION_MAX = 20;

const std::map<Screen, const char*> PREF_KEYS{{Screen::Brightness, "bright"},
                                              {Screen::SamplePeriod, "period"},
                                              {Screen::TempUnits, "unit"},
                                              {Screen::TempCalibration, "adj"}};

void onButton(AceButton* button, uint8_t eventType, uint8_t buttonState) {
  // Serial.printf("Button %d got event type %d\n", button->getId(), eventType);
  // if (screen == Screen::None) {
  //   if (eventType == AceButton::kEventClicked ||
  //       eventType == AceButton::kEventLongPressed) {
  //     Serial.println("Go to first menu");
  //     screen = (Screen)1;
  //   }
  //   return;
  // }
  if (eventType == AceButton::kEventClicked) {
    screen = (Screen)(((int)screen + 1) % (int)Screen::COUNT);
    Serial.printf("Go to next menu %d\n", (int)screen);
    return;
  }
  if (eventType == AceButton::kEventLongPressed) {
    switch (screen) {
      case Screen::SamplePeriod:
        samplePeriodIndex =
            (samplePeriodIndex + 1) % SAMPLE_PERIOD_OPTIONS.size();
        prefs.putInt(PREF_KEYS.at(screen), samplePeriodIndex);
        refresh = SAMPLE_PERIOD_OPTIONS[samplePeriodIndex];
        break;
      case Screen::Brightness:
        brightnessIndex = (brightnessIndex + 1) % BRIGHTNESS_OPTIONS.size();
        prefs.putInt(PREF_KEYS.at(screen), brightnessIndex);
        brightness = BRIGHTNESS_OPTIONS[brightnessIndex];
        break;
      case Screen::TempUnits:
        tempUnitsIndex = (tempUnitsIndex + 1) % TEMP_UNITS_OPTIONS.size();
        prefs.putInt(PREF_KEYS.at(screen), tempUnitsIndex);
        units = TEMP_UNITS_OPTIONS[tempUnitsIndex];
        break;
      case Screen::TempCalibration:
        tempCalibration = (tempCalibration + 1) % TEMP_CALIBRATION_MAX;
        prefs.putInt(PREF_KEYS.at(screen), tempCalibration);
        break;
    }
  }
}

void update() {
  button.check();

  static char str[32];
  switch (screen) {
    case Screen::SamplePeriod:
      snprintf(str, sizeof(str), refresh >= 60000 ? "%d min" : "%d sec",
               refresh >= 60000 ? refresh / 60000 : refresh / 1000);
      Display::drawMenu("Sample", str);
      break;
    case Screen::Brightness:
      snprintf(str, sizeof(str), "%d", brightnessIndex + 1);
      Display::drawMenu(
          "Bright",
          brightnessIndex == BRIGHTNESS_OPTIONS.size() - 1 ? "MAX" : str);
      break;
    case Screen::TempUnits:
      Display::drawMenu("Unit", units == TempUnits::C ? "C" : "F");
      break;
    case Screen::TempCalibration:
      snprintf(str, sizeof(str), "-%d C", tempCalibration);
      Display::drawMenu("Temp Adj", str);
      break;
  }
}

void setup() {
  if (!prefs.begin("tama")) {
    Serial.println("No prefs");
    return;
  }

  samplePeriodIndex = prefs.getInt(PREF_KEYS.at(Screen::SamplePeriod), 2);
  refresh = SAMPLE_PERIOD_OPTIONS[samplePeriodIndex];
  brightnessIndex = prefs.getInt(PREF_KEYS.at(Screen::Brightness), 5);
  brightness = BRIGHTNESS_OPTIONS[brightnessIndex];
  tempUnitsIndex = prefs.getInt(PREF_KEYS.at(Screen::TempUnits), 0);
  units = TEMP_UNITS_OPTIONS[tempUnitsIndex];
  tempCalibration = prefs.getInt(PREF_KEYS.at(Screen::TempCalibration), 0);

  // Uses external pullup
  pinMode(BUTTON_PIN, INPUT);
  auto config = button.getButtonConfig();
  config->setFeature(ButtonConfig::kFeatureClick);
  config->setFeature(ButtonConfig::kFeatureLongPress);
  config->setLongPressDelay(300);
  config->setEventHandler(onButton);

  Serial.println("PRefs startup");
  Serial.println(refresh);
  Serial.println(brightness);
  Serial.println(tempUnitsIndex);
}

}  // namespace Prefs
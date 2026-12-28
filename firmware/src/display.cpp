#include "display.h"

#include <U8g2lib.h>

#include "prefs.h"

namespace Display {

U8G2_SSD1306_72X40_ER_F_HW_I2C u8g2(U8G2_R2, U8X8_PIN_NONE, 6, 5);
uint16_t co2Concentration;
float temperature;
float relativeHumidity;

void setup() {
  u8g2.begin();
  u8g2.enableUTF8Print();
}

void redrawLastSensor() {
  drawSensor(co2Concentration, temperature, relativeHumidity);
}

void drawSensor(uint16_t c, float t, float rh) {
  co2Concentration = c;
  temperature = t;
  relativeHumidity = rh;
  u8g2.setContrast(MAX(Prefs::brightness, 4));

  u8g2.clearBuffer();
  u8g2.setFontMode(1);
  u8g2.setBitmapMode(1);
  u8g2.setFontDirection(0);

  u8g2.setFont(u8g2_font_profont29_tr);
  u8g2.setCursor(co2Concentration >= 1000 ? 4 : 12, 32);
  u8g2.printf("%d", co2Concentration);

  u8g2.drawBox(0, 37, 24, 3);

  u8g2.drawBox(0, 37, 24, 3);
  if (co2Concentration >= 1000) u8g2.drawBox(25, 37, 23, 3);
  if (co2Concentration >= 1400) u8g2.drawBox(49, 37, 23, 3);

  // u8g2.setFont(u8g2_font_5x8_tr);
  // u8g2.setFontDirection(1);
  // u8g2.drawStr(65, 17, "PPM");

  if (!(co2Concentration == 0 && temperature == 0 && relativeHumidity == 0)) {
    u8g2.setFont(u8g2_font_6x12_tf);
    u8g2.setCursor(1, 9);
    // u8g2.printf("%3.1f°C", temperature);
    if (Prefs::units == Prefs::TempUnits::F) {
      temperature = temperature * 9.0 / 5.0 + 32.0;
      u8g2.printf("%.0f°F", roundf(temperature));
    } else {
      u8g2.printf("%.0f°C", roundf(temperature));
    }

    u8g2.setFont(u8g2_font_6x12_tr);
    u8g2.setCursor(54, 9);
    u8g2.printf("%2.0f%%", relativeHumidity);
  }

  u8g2.updateDisplay();
}

void drawMenu(const char* label, const char* value) {
  u8g2.setContrast(MAX(Prefs::brightness, 4));

  u8g2.clearBuffer();
  u8g2.setFontMode(1);
  u8g2.setBitmapMode(1);
  u8g2.setFont(u8g2_font_profont17_tr);
  u8g2.setCursor(2, 16);
  u8g2.print(label);
  u8g2.setCursor(2, 34);
  u8g2.printf(value);
  u8g2.updateDisplay();
}

}  // namespace Display
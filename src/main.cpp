#include <Arduino.h>
#include <SensirionI2cScd4x.h>
#include <U8g2lib.h>
#include <Wire.h>

const int16_t NO_ERROR = 0;
const int SAMPLE_PERIOD = 10000;

SensirionI2cScd4x sensor;
static char errorMessage[64];
static int16_t error;
uint16_t co2Concentration = 0;
float temperature = 0.0;
float relativeHumidity = 0.0;

U8G2_SSD1306_72X40_ER_F_HW_I2C u8g2(U8G2_R2, U8X8_PIN_NONE, 6, 5);

void PrintUint64(uint64_t& value) {
  Serial.print("0x");
  Serial.print((uint32_t)(value >> 32), HEX);
  Serial.print((uint32_t)(value & 0xFFFFFFFF), HEX);
}

void updateScreen() {
  u8g2.clearBuffer();
  u8g2.setFontMode(1);
  u8g2.setBitmapMode(1);

  u8g2.setFont(u8g2_font_profont29_tr);
  u8g2.setCursor(2, 21);
  u8g2.printf("%3d", co2Concentration);

  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.drawStr(53, 9, "PPM");

  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.setCursor(2, 37);
  u8g2.printf("%3.1f°C", temperature);

  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.setCursor(53, 37);
  u8g2.printf("%2.0f%%", relativeHumidity);

  u8g2.updateDisplay();
}

void updateScreen2(void) {
  u8g2.clearBuffer();
  u8g2.setFontMode(1);
  u8g2.setBitmapMode(1);
  u8g2.setFontDirection(0);

  u8g2.setFont(u8g2_font_profont29_tr);
  u8g2.setCursor(co2Concentration >= 1000 ? 4 : 12, 32);
  u8g2.printf("%d", co2Concentration);

  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.setCursor(1, 9);
  // u8g2.printf("%3.1f°C", temperature);
  u8g2.printf("%2.0f°C", roundf(temperature));

  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.setCursor(54, 9);
  u8g2.printf("%2.0f%%", relativeHumidity);

  u8g2.drawBox(0, 37, 24, 3);

  u8g2.drawBox(0, 37, 24, 3);
  if (co2Concentration >= 1000) u8g2.drawBox(25, 37, 23, 3);
  if (co2Concentration >= 1400) u8g2.drawBox(49, 37, 23, 3);

  // u8g2.setFont(u8g2_font_5x8_tr);
  // u8g2.setFontDirection(1);
  // u8g2.drawStr(65, 17, "PPM");

  u8g2.updateDisplay();
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(100);
  }

  u8g2.begin();
  u8g2.enableUTF8Print();
  delay(100);

  // Wire.setPins(5, 6);
  sensor.begin(Wire, SCD41_I2C_ADDR_62);

  // Ensure sensor is in clean state
  error = sensor.wakeUp();
  if (error != NO_ERROR) {
    Serial.print("Error trying to execute wakeUp(): ");
    errorToString(error, errorMessage, sizeof errorMessage);
    Serial.println(errorMessage);
  }
  error = sensor.stopPeriodicMeasurement();
  if (error != NO_ERROR) {
    Serial.print("Error trying to execute stopPeriodicMeasurement(): ");
    errorToString(error, errorMessage, sizeof errorMessage);
    Serial.println(errorMessage);
  }

  error = sensor.reinit();
  if (error != NO_ERROR) {
    Serial.print("Error trying to execute reinit(): ");
    errorToString(error, errorMessage, sizeof errorMessage);
    Serial.println(errorMessage);
  }
  //
  // If temperature offset and/or sensor altitude compensation
  // is required, you should call the respective functions here.
  // Check out the header file for the function definitions.
  // Start periodic measurements (5sec interval)
  error = sensor.startPeriodicMeasurement();
  if (error != NO_ERROR) {
    Serial.print("Error trying to execute startPeriodicMeasurement(): ");
    errorToString(error, errorMessage, sizeof errorMessage);
    Serial.println(errorMessage);
    return;
  }
  //
  // If low-power mode is required, switch to the low power
  // measurement function instead of the standard measurement
  // function above. Check out the header file for the definition.
  // For SCD41, you can also check out the single shot measurement example.
  //
  delay(1000);
}

void loop() {
  bool dataReady = false;

  error = sensor.getDataReadyStatus(dataReady);
  if (error != NO_ERROR) {
    Serial.print("Error trying to execute getDataReadyStatus(): ");
    errorToString(error, errorMessage, sizeof errorMessage);
    Serial.println(errorMessage);
    return;
  }
  while (!dataReady) {
    delay(100);
    error = sensor.getDataReadyStatus(dataReady);
    if (error != NO_ERROR) {
      Serial.print("Error trying to execute getDataReadyStatus(): ");
      errorToString(error, errorMessage, sizeof errorMessage);
      Serial.println(errorMessage);
      return;
    }
  }
  //
  // If ambient pressure compenstation during measurement
  // is required, you should call the respective functions here.
  // Check out the header file for the function definition.
  error =
      sensor.readMeasurement(co2Concentration, temperature, relativeHumidity);
  if (error != NO_ERROR) {
    Serial.print("Error trying to execute readMeasurement(): ");
    errorToString(error, errorMessage, sizeof errorMessage);
    Serial.println(errorMessage);
    return;
  }
  //
  // Print results in physical units.
  Serial.print("CO2 concentration [ppm]: ");
  Serial.print(co2Concentration);
  Serial.println();
  Serial.print("Temperature [°C]: ");
  Serial.print(temperature);
  Serial.println();
  Serial.print("Relative Humidity [RH]: ");
  Serial.print(relativeHumidity);
  Serial.println();

  updateScreen2();
  delay(SAMPLE_PERIOD);
}

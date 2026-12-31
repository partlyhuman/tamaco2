#include "sensor.h"

#include <Arduino.h>
#include <SensirionI2cScd4x.h>

namespace Sensor {

const int16_t NO_ERROR = 0;

SensirionI2cScd4x sensor;
static char errorMessage[64];
static int16_t error;

void setup(bool reset) {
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

  if (reset) {
    Serial.println("RESETTING SENSOR");
    sensor.performFactoryReset();
    if (error != NO_ERROR) {
      Serial.print("Error trying to factory reset: ");
      errorToString(error, errorMessage, sizeof errorMessage);
      Serial.println(errorMessage);
    }
  }

  // -- currently manual process
  // sensor.setTemperatureOffset(15.0);
  // sensor.persistSettings();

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
}

void start() {}

bool update(uint16_t &co2Concentration, float &temperature,
            float &relativeHumidity) {
  bool dataReady = false;

  error = sensor.getDataReadyStatus(dataReady);
  if (error != NO_ERROR) {
    Serial.print("Error trying to execute getDataReadyStatus(): ");
    errorToString(error, errorMessage, sizeof errorMessage);
    Serial.println(errorMessage);
    return false;
  }
  if (!dataReady) {
    return false;
  }
  // while (!dataReady) {
  //   delay(100);
  //   error = sensor.getDataReadyStatus(dataReady);
  //   if (error != NO_ERROR) {
  //     Serial.print("Error trying to execute getDataReadyStatus(): ");
  //     errorToString(error, errorMessage, sizeof errorMessage);
  //     Serial.println(errorMessage);
  //     return false;
  //   }
  // }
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
    return false;
  }

  return true;
}

}  // namespace Sensor
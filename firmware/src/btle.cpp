
#include "btle.h"

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

namespace BTLE {

const BLEUUID SERVICE_CO2("51eac985-d651-4576-baa9-f77454bf653b");
const BLEUUID CHARACTERISTIC_CO2("5d276399-fdec-4810-9b8e-a39d5a27aaa2");
const BLEUUID CHARACTERISTIC_TEMP("5d276399-fdec-4810-9b8e-a39d5a27aaa3");
const BLEUUID CHARACTERISTIC_REL_HUMID("5d276399-fdec-4810-9b8e-a39d5a27aaa4");
const BLEUUID CHARACTERISTIC_USER_DESCRIPTION((uint16_t)0x2901);

BLEServer *server;
BLECharacteristic *co2Characteristic;
BLECharacteristic *tempCharacteristic;
BLECharacteristic *relHumidCharacteristic;

bool connected;
unsigned long lastActivityMs;

class ServerCallbacks : public BLEServerCallbacks {
  void onDisconnect(BLEServer *s) override {
    BLEServerCallbacks::onDisconnect(s);  // super
    auto connectedCount = s->getConnectedCount();
    Serial.printf("DISCONNECTED! OLD count=%d\n", connectedCount);
    if (connectedCount <= 1) {
      Serial.println("All clients disconnected, going back to advertise");
      lastActivityMs = millis();
      BLEDevice::startAdvertising();
      connected = false;
    }
  }
  void onConnect(BLEServer *s) override {
    BLEServerCallbacks::onConnect(s);
    auto connectedCount = s->getConnectedCount();
    Serial.printf("CONNECTED! OLD count=%d\n", connectedCount);
    connected = true;
    lastActivityMs = millis();
  }
};

BLEDescriptor *userDescription(const char *str) {
  BLEDescriptor *desc = new BLEDescriptor(CHARACTERISTIC_USER_DESCRIPTION);
  desc->setValue(str);
  return desc;
}

void setup() {
  BLEDevice::init("CO2 Sensor");

  server = BLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks());

  BLEService *service = server->createService(SERVICE_CO2);

  co2Characteristic = service->createCharacteristic(
      CHARACTERISTIC_CO2,
      BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
  co2Characteristic->addDescriptor(userDescription("CO2 PPM"));
  co2Characteristic->setValue((uint16_t)0);

  tempCharacteristic = service->createCharacteristic(
      CHARACTERISTIC_TEMP, BLECharacteristic::PROPERTY_READ);
  tempCharacteristic->addDescriptor(userDescription("Temperature °C"));
  tempCharacteristic->setValue(0.0f);

  relHumidCharacteristic = service->createCharacteristic(
      CHARACTERISTIC_REL_HUMID, BLECharacteristic::PROPERTY_READ);
  relHumidCharacteristic->addDescriptor(userDescription("Relative Humidity %"));
  relHumidCharacteristic->setValue(0.0f);

  service->start();

  BLEAdvertising *advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(SERVICE_CO2);
  advertising->setScanResponse(true);
  // functions that help with iPhone connections issue
  //   advertising->setMinPreferred(0x06);
  //   advertising->setMaxPreferred(0x12);
  BLEDevice::startAdvertising();
}

void update(uint16_t co2Concentration, float temperature,
            float relativeHumidity) {
  co2Characteristic->setValue(co2Concentration);
  tempCharacteristic->setValue(temperature);
  relHumidCharacteristic->setValue(relativeHumidity);
  co2Characteristic->notify();
}

}  // namespace BTLE
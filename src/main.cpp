#include <Arduino.h>
#include <BLEAdvertisedDevice.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <algorithm>
#include <vector>

// Settings
#define SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define RGB_BRIGHTNESS 64

// Globals
static volatile int blinkInterval = 2000;
static volatile unsigned long lastPacketTime = 0;
static bool ledState = false;
static unsigned long lastBlinkTime = 0;
static BLEScan *pBLEScan;

// Filters
class MedianFilter {
...
};

class KalmanFilter {
...
};

static MedianFilter mFilter(5);
static KalmanFilter kFilter(5.0, 1.0, 0.1);

// Callbacks
class MyCallbacks : public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice advertisedDevice) {
    if (advertisedDevice.isAdvertisingService(BLEUUID(SERVICE_UUID))) {
      lastPacketTime = millis();
      float smooth =
          kFilter.update((float)mFilter.update(advertisedDevice.getRSSI()));
      blinkInterval = map(constrain((int)smooth, -95, -35), -95, -35, 1500, 50);
    }
  }
};

void scanCompleteCB(BLEScanResults results) { pBLEScan->clearResults(); }

// App
void setup() {
  Serial.begin(921600);
  pinMode(RGB_BUILTIN, OUTPUT);
  lastPacketTime = millis();

  BLEDevice::init("ESP32-C6-NODE");

  // BLE Advertise
  BLEServer *pServer = BLEDevice::createServer();
  pServer->createService(SERVICE_UUID)->start();
  BLEAdvertising *pAdv = BLEDevice::getAdvertising();
  pAdv->addServiceUUID(SERVICE_UUID);
  BLEDevice::startAdvertising();

  // BLE Scan
  pBLEScan = BLEDevice::getScan();
  pBLEScan->setAdvertisedDeviceCallbacks(new MyCallbacks(), true);
  pBLEScan->setActiveScan(true);
  pBLEScan->setInterval(40);
  pBLEScan->setWindow(20);
  pBLEScan->start(0, scanCompleteCB, false);
}

void loop() {
  unsigned long now = millis();

  // Timeout
  if (now - lastPacketTime > 5000) {
    rgbLedWrite(RGB_BUILTIN, RGB_BRIGHTNESS, 0, 0);
  } else {
    // Blink
    if (now - lastBlinkTime >= (unsigned long)blinkInterval) {
      lastBlinkTime = now;
      ledState = !ledState;
      ledState ? rgbLedWrite(RGB_BUILTIN, 0, RGB_BRIGHTNESS, 0)
               : rgbLedWrite(RGB_BUILTIN, 0, 0, 0);
    }
  }
}
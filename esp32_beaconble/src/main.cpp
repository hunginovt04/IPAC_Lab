#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEAdvertising.h>
#include "esp_bt.h"

// Pointer to the BLE advertising object
BLEAdvertising *pAdvertising;

void setup()
{
    // Initialize Serial Monitor
    Serial.begin(115200);

    // Set BLE transmit power to the maximum level (+9 dBm)
    esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_ADV, ESP_PWR_LVL_P9);

    // Initialize the BLE device with a unique device name
    BLEDevice::init("ESP32_RSSI_BEACON_1");

    // Get the BLE advertising instance
    pAdvertising = BLEDevice::getAdvertising();

    // Configure advertising data
    BLEAdvertisementData advData;

    // Beacon name used for identification
    advData.setName("BEACON_1");

    // Optional manufacturer-specific data
    advData.setManufacturerData("ID_01");

    // Apply the advertising data
    pAdvertising->setAdvertisementData(advData);

    // Set the advertising interval (0x20 = 20 ms)
    // A shorter interval increases advertising frequency,
    // making the beacon easier to detect.
    pAdvertising->setMinInterval(0x20);
    pAdvertising->setMaxInterval(0x20);

    // Start BLE advertising
    pAdvertising->start();

    Serial.println("Starting BLE advertising...");
}

void loop()
{
    // Nothing to do.
    // BLE advertising runs automatically in the background.
}
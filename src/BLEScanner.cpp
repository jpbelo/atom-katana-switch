#include "BLEScanner.h"

// MIDI Service UUID for BLE MIDI
const char* MIDI_SERVICE_UUID = "03B80E5A-EDE8-4B33-A751-6CE34EC4C700";

BLEScannerCallback::BLEScannerCallback(std::vector<BLEDeviceInfo> *deviceList) {
    pDeviceList = deviceList;
}

void BLEScannerCallback::onResult(BLEAdvertisedDevice advertisedDevice) {
    BLEDeviceInfo deviceInfo;

    // Get device name
    if (advertisedDevice.haveName()) {
        deviceInfo.name = String(advertisedDevice.getName().c_str());
    } else {
        deviceInfo.name = "Unknown";
    }

    // Get address
    deviceInfo.address = String(advertisedDevice.getAddress().toString().c_str());

    // Get signal strength
    deviceInfo.rssi = advertisedDevice.getRSSI();

    // Check if device has MIDI service
    deviceInfo.hasMIDI = false;
    if (advertisedDevice.haveServiceUUID()) {
        if (advertisedDevice.isAdvertisingService(BLEUUID(MIDI_SERVICE_UUID))) {
            deviceInfo.hasMIDI = true;
        }
    }

    // Check if device already exists in list (by address)
    bool exists = false;
    for (auto& dev : *pDeviceList) {
        if (dev.address == deviceInfo.address) {
            exists = true;
            // Update RSSI if device already in list
            dev.rssi = deviceInfo.rssi;
            break;
        }
    }

    // Add to list if new
    if (!exists) {
        pDeviceList->push_back(deviceInfo);
        Serial.printf("Found device: %s (%s) RSSI: %d MIDI: %s\n",
                     deviceInfo.name.c_str(),
                     deviceInfo.address.c_str(),
                     deviceInfo.rssi,
                     deviceInfo.hasMIDI ? "Yes" : "No");
    }
}

BLEScanner::BLEScanner() {
    deviceList.clear();
}

void BLEScanner::init() {
    Serial.println("Initializing BLE Scanner...");
    BLEDevice::init("Katana Switch");
    pBLEScan = BLEDevice::getScan();
    BLEScannerCallback *callback = new BLEScannerCallback(&deviceList);
    pBLEScan->setAdvertisedDeviceCallbacks(callback);
    pBLEScan->setActiveScan(true);
    pBLEScan->setInterval(100);
    pBLEScan->setWindow(99);
    Serial.println("BLE Scanner initialized");
}

void BLEScanner::startScan(unsigned int scanDuration) {
    Serial.printf("Starting BLE scan for %d seconds...\n", scanDuration);
    scanComplete = false;
    deviceList.clear();

    pBLEScan->start(scanDuration, false);
    scanComplete = true;

    Serial.printf("Scan complete. Found %d devices\n", deviceList.size());
}

bool BLEScanner::isScanComplete() {
    return scanComplete;
}

int BLEScanner::getDeviceCount() {
    return deviceList.size();
}

BLEDeviceInfo BLEScanner::getDevice(int index) {
    if (index >= 0 && index < deviceList.size()) {
        return deviceList[index];
    }
    return BLEDeviceInfo{"", "", 0, false};
}

std::vector<BLEDeviceInfo>& BLEScanner::getDeviceList() {
    return deviceList;
}

void BLEScanner::clearDevices() {
    deviceList.clear();
    scanComplete = false;
}

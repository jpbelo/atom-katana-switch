#ifndef BLE_SCANNER_H_
#define BLE_SCANNER_H_

#include <BLEDevice.h>
#include <Arduino.h>
#include <vector>

struct BLEDeviceInfo {
    String name;
    String address;
    int rssi;
    bool hasMIDI;
};

class BLEScannerCallback : public BLEAdvertisedDeviceCallbacks {
private:
    std::vector<BLEDeviceInfo> *pDeviceList;

public:
    BLEScannerCallback(std::vector<BLEDeviceInfo> *deviceList);
    void onResult(BLEAdvertisedDevice advertisedDevice) override;
};

class BLEScanner {
private:
    std::vector<BLEDeviceInfo> deviceList;
    BLEScan *pBLEScan = nullptr;
    bool scanComplete = false;

public:
    BLEScanner();
    void init();
    void startScan(unsigned int scanDuration);
    bool isScanComplete();
    int getDeviceCount();
    BLEDeviceInfo getDevice(int index);
    std::vector<BLEDeviceInfo>& getDeviceList();
    void clearDevices();
};

#endif

#include <Arduino.h>
#include <M5AtomS3.h>
#include "BLEScanner.h"

// BLE Scanner
BLEScanner bleScanner;

// Display state
int currentDeviceIndex = 0;
int displayOffset = 0;  // For scrolling
const int MAX_VISIBLE_DEVICES = 6;  // How many devices fit on screen

// States
enum State {
    STATE_SCANNING,
    STATE_SHOWING_DEVICES,
    STATE_SELECTED
};

State currentState = STATE_SCANNING;

void displayDeviceList() {
    M5.Lcd.clear();
    M5.Lcd.setRotation(2);
    M5.Lcd.setTextColor(WHITE, BLACK);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(0, 0);

    int deviceCount = bleScanner.getDeviceCount();

    if (deviceCount == 0) {
        M5.Lcd.println("No devices found");
        M5.Lcd.println("");
        M5.Lcd.println("Hold button to");
        M5.Lcd.println("scan again");
        return;
    }

    M5.Lcd.printf("Found: %d devices\n", deviceCount);
    M5.Lcd.println("----------------");

    // Display devices with scrolling
    int visibleCount = min(MAX_VISIBLE_DEVICES, deviceCount - displayOffset);

    for (int i = 0; i < visibleCount; i++) {
        int deviceIdx = displayOffset + i;
        BLEDeviceInfo device = bleScanner.getDevice(deviceIdx);

        // Highlight selected device
        if (deviceIdx == currentDeviceIndex) {
            M5.Lcd.setTextColor(BLACK, WHITE);  // Inverted colors for selection
        } else {
            M5.Lcd.setTextColor(WHITE, BLACK);
        }

        // Truncate name if too long
        String displayName = device.name;
        if (displayName.length() > 20) {
            displayName = displayName.substring(0, 17) + "...";
        }

        M5.Lcd.printf("%s\n", displayName.c_str());

        // Show MIDI indicator
        if (device.hasMIDI) {
            M5.Lcd.setTextColor(GREEN, BLACK);
            M5.Lcd.print(" [MIDI]");
            M5.Lcd.setTextColor(WHITE, BLACK);
        }

        M5.Lcd.println();
    }

    // Show scroll indicators
    M5.Lcd.setTextColor(YELLOW, BLACK);
    if (displayOffset > 0) {
        M5.Lcd.setCursor(110, 10);
        M5.Lcd.print("^");
    }
    if (displayOffset + MAX_VISIBLE_DEVICES < deviceCount) {
        M5.Lcd.setCursor(110, 110);
        M5.Lcd.print("v");
    }
}

void displayScanning() {
    M5.Lcd.clear();
    M5.Lcd.setRotation(2);
    M5.Lcd.setTextColor(CYAN, BLACK);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(10, 40);
    M5.Lcd.println("Scanning");
    M5.Lcd.setCursor(10, 60);
    M5.Lcd.println("BLE...");
}

void displaySelected() {
    M5.Lcd.clear();
    M5.Lcd.setRotation(2);
    M5.Lcd.setTextColor(GREEN, BLACK);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(0, 20);

    BLEDeviceInfo device = bleScanner.getDevice(currentDeviceIndex);

    M5.Lcd.println("Selected:");
    M5.Lcd.println("");
    M5.Lcd.setTextColor(WHITE, BLACK);
    M5.Lcd.println(device.name);
    M5.Lcd.println("");
    M5.Lcd.setTextSize(1);
    M5.Lcd.println(device.address);
    M5.Lcd.println("");
    M5.Lcd.printf("RSSI: %d\n", device.rssi);

    if (device.hasMIDI) {
        M5.Lcd.setTextColor(GREEN, BLACK);
        M5.Lcd.println("\nMIDI Supported");
    }
}

void moveSelectionUp() {
    if (currentDeviceIndex > 0) {
        currentDeviceIndex--;

        // Adjust display offset if selection goes above visible area
        if (currentDeviceIndex < displayOffset) {
            displayOffset = currentDeviceIndex;
        }
    }
}

void moveSelectionDown() {
    int deviceCount = bleScanner.getDeviceCount();
    if (currentDeviceIndex < deviceCount - 1) {
        currentDeviceIndex++;

        // Adjust display offset if selection goes below visible area
        if (currentDeviceIndex >= displayOffset + MAX_VISIBLE_DEVICES) {
            displayOffset = currentDeviceIndex - MAX_VISIBLE_DEVICES + 1;
        }
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("\n\nKatana BLE Switch - Starting...");

    // Initialize M5 Atom S3
    auto cfg = M5.config();
    M5.begin(cfg);

    // Show scanning screen
    displayScanning();

    // Initialize BLE scanner
    bleScanner.init();

    // Start scanning for 5 seconds
    bleScanner.startScan(5);

    // Change to device list state
    currentState = STATE_SHOWING_DEVICES;
    displayDeviceList();
}

void loop() {
    M5.update();

    switch (currentState) {
        case STATE_SCANNING:
            // Scanning is done in setup, this state is just for display
            if (bleScanner.isScanComplete()) {
                currentState = STATE_SHOWING_DEVICES;
                displayDeviceList();
            }
            break;

        case STATE_SHOWING_DEVICES:
            // Screen button - select current device
            if (M5.BtnA.wasPressed()) {
                if (bleScanner.getDeviceCount() > 0) {
                    currentState = STATE_SELECTED;
                    displaySelected();
                    Serial.printf("Selected device: %s\n",
                                bleScanner.getDevice(currentDeviceIndex).name.c_str());
                }
            }

            // Long press - rescan
            if (M5.BtnA.pressedFor(2000)) {
                currentState = STATE_SCANNING;
                displayScanning();
                bleScanner.clearDevices();
                currentDeviceIndex = 0;
                displayOffset = 0;
                bleScanner.startScan(5);
                currentState = STATE_SHOWING_DEVICES;
                displayDeviceList();
                // Wait for button release
                while (M5.BtnA.isPressed()) {
                    M5.update();
                    delay(10);
                }
            }

            // TODO: Add external button handling for up/down navigation
            // For now, we'll use these placeholder functions that will be
            // triggered by the dual button unit in the next phase
            break;

        case STATE_SELECTED:
            // Screen button - go back to list
            if (M5.BtnA.wasPressed()) {
                currentState = STATE_SHOWING_DEVICES;
                displayDeviceList();
            }

            // Long press - rescan
            if (M5.BtnA.pressedFor(2000)) {
                currentState = STATE_SCANNING;
                displayScanning();
                bleScanner.clearDevices();
                currentDeviceIndex = 0;
                displayOffset = 0;
                bleScanner.startScan(5);
                currentState = STATE_SHOWING_DEVICES;
                displayDeviceList();
                // Wait for button release
                while (M5.BtnA.isPressed()) {
                    M5.update();
                    delay(10);
                }
            }
            break;
    }

    delay(50);
}

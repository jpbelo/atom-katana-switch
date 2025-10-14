# Development Guide - Atom Katana Switch

## Prerequisites

### Software Installation
1. **PlatformIO** (recommended) or **Arduino IDE**
   - PlatformIO: Install via VS Code extension or CLI: `pip install platformio`
   - Arduino IDE: Download from https://www.arduino.cc/en/software

2. **USB Drivers**
   - ESP32S3 USB drivers (usually auto-installed on macOS)
   - CH340/CP2102 drivers if needed

3. **Required Libraries**
   - M5AtomS3 library
   - ESP32 BLE MIDI library
   - BLE libraries for ESP32

### Hardware Setup
- Connect M5 Atom S3 via USB-C
- Attach Unit Dual Button to Grove port
- Optional: Attach TailBat for portable power

## Project Setup

### Option 1: PlatformIO (Recommended)

1. **Initialize project**
   ```bash
   platformio init --board m5stack-atoms3
   ```

2. **Configure platformio.ini**
   ```ini
   [env:m5stack-atoms3]
   platform = espressif32
   board = m5stack-atoms3
   framework = arduino
   monitor_speed = 115200
   lib_deps =
       m5stack/M5AtomS3
       lathoub/BLE-MIDI
   ```

3. **Create source structure**
   ```
   src/
   ├── main.cpp              # Main application entry
   ├── ble_midi.h/cpp        # BLE MIDI host implementation
   ├── ui_manager.h/cpp      # Display and UI logic
   ├── button_handler.h/cpp  # Button input handling
   ├── state_manager.h/cpp   # Device state and persistence
   └── config.h              # Configuration constants
   ```

4. **Build and upload**
   ```bash
   platformio run --target upload
   platformio device monitor
   ```

### Option 2: Arduino IDE

1. **Install ESP32 board support**
   - File → Preferences → Additional Boards Manager URLs
   - Add: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - Tools → Board → Boards Manager → Install "esp32"

2. **Install libraries**
   - Sketch → Include Library → Manage Libraries
   - Search and install:
     - M5AtomS3
     - BLE-MIDI (by lathoub)

3. **Configure board**
   - Tools → Board → ESP32 Arduino → M5Stack Atom S3
   - Tools → USB CDC On Boot → Enabled
   - Tools → Port → Select your device

4. **Create sketch**
   - File → New Sketch → Save as `atom-katana-switch.ino`

## Development Plan

### Phase 1: Basic Hardware Setup
**Goal**: Verify hardware and display basic output

1. **Test M5 Atom S3 display**
   - Initialize M5.begin()
   - Test LCD drawing (blue/red sections)
   - Display text in each section

2. **Test button inputs**
   - Initialize dual button unit
   - Read button states (blue, red, screen button)
   - Detect long-press on screen button
   - Print button events to serial

3. **Test display modes**
   - Implement mode switching (A ↔ B)
   - Update display text on mode change
   - Persist mode in memory (not yet flash)

### Phase 2: Bluetooth BLE Scanning
**Goal**: Scan for and display available BLE devices

1. **Initialize BLE in host mode**
   - Setup ESP32 BLE stack
   - Start scanning for BLE devices
   - Filter for MIDI-capable devices

2. **Display device list**
   - Show discovered device names on screen
   - Implement scrolling with dual buttons
   - Highlight selected device

3. **Device selection**
   - Detect screen button press
   - Store selected device MAC address

### Phase 3: BLE MIDI Connection
**Goal**: Connect to Katana and establish MIDI communication

1. **Implement BLE connection**
   - Connect to selected device by MAC
   - Handle connection success/failure
   - Implement auto-reconnect logic

2. **Establish MIDI over BLE**
   - Find MIDI service UUID
   - Subscribe to MIDI characteristics
   - Test sending MIDI messages

3. **Katana MIDI mapping**
   - Research Katana Gen3 MIDI CC assignments:
     - BOOST toggle
     - SOLO SW toggle
     - MOD toggle
     - FX toggle
   - Implement MIDI message sending

### Phase 4: Effect Control
**Goal**: Toggle Katana effects with button presses

1. **Button to MIDI mapping**
   - Mode A: Blue → BOOST CC, Red → SOLO SW CC
   - Mode B: Blue → MOD CC, Red → FX CC
   - Send appropriate MIDI CC messages on button press

2. **Visual feedback**
   - Show button press on display
   - Indicate MIDI message sent
   - Handle effect state tracking (if feedback available)

3. **Error handling**
   - Handle BLE disconnection
   - Show connection status on display
   - Attempt auto-reconnect

### Phase 5: Persistence & Polish
**Goal**: Save settings and handle power cycling

1. **Implement NVS (Non-Volatile Storage)**
   - Save paired device MAC address
   - Save last used mode
   - Implement factory reset (long-press on boot)

2. **Auto-connect on boot**
   - Check for stored device MAC
   - Skip scanning if device found
   - Connect automatically

3. **Edge cases**
   - Handle no devices found
   - Handle failed pairing
   - Battery level indication (if TailBat used)

## Testing Checklist

- [ ] Display shows Mode A sections correctly
- [ ] Display shows Mode B sections correctly
- [ ] Mode switching works with screen button
- [ ] Blue button input detected
- [ ] Red button input detected
- [ ] Long-press on boot detected
- [ ] BLE scanning finds devices
- [ ] List navigation with buttons works
- [ ] Device selection and pairing works
- [ ] Auto-reconnect on subsequent boots
- [ ] BOOST toggle sends correct MIDI
- [ ] SOLO SW toggle sends correct MIDI
- [ ] MOD toggle sends correct MIDI
- [ ] FX toggle sends correct MIDI
- [ ] Factory reset clears pairing
- [ ] Connection loss handled gracefully

## Katana MIDI Reference

Boss Katana 100 Gen3 MIDI Control Change (CC) numbers (verify these):
- **BOOST**: CC# 104 (value 0=off, 127=on)
- **SOLO**: CC# ?? (needs research)
- **MOD**: CC# 70 (value 0=off, 127=on)
- **FX**: CC# ?? (needs research)
- **Channel**: Typically channel 1

**Important**: Verify exact CC numbers from Katana Gen3 MIDI implementation docs.

## Debugging Tips

1. **Serial Monitor**
   - Always use `Serial.begin(115200)` in setup
   - Print BLE events, button presses, MIDI messages
   - Monitor connection state changes

2. **BLE Issues**
   - Use BLE scanner app on phone to verify Katana visibility
   - Check BLE service UUIDs match MIDI specification
   - Verify ESP32 is in host mode, not peripheral

3. **Display Issues**
   - Check I2C connections for Unit Dual Button
   - Verify correct GPIO pins for peripherals
   - Test display with simple shapes before text

4. **Power Issues**
   - USB power during development
   - Test with TailBat for portable operation
   - Monitor current draw if buttons/BLE unreliable

## Resources

- [M5AtomS3 Documentation](https://docs.m5stack.com/en/core/AtomS3)
- [BLE-MIDI Specification](https://www.midi.org/specifications/midi-transports-specifications/bluetooth-low-energy-ble-midi)
- [ESP32 BLE Examples](https://github.com/espressif/arduino-esp32/tree/master/libraries/BLE)
- [Boss Katana MIDI Guide](https://www.boss.info/global/support/by_product/katana-100_mk3/owners_manuals/)

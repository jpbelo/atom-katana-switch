# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is an embedded firmware project for a MIDI controller that connects to a Boss Katana 100 Gen3 amplifier via Bluetooth Low Energy (BLE). The device acts as a BLE host and sends MIDI commands to control the amplifier's effects.

### Hardware Platform
- **Microcontroller**: M5 Atom S3 (ESP32S3)
- **Input**: Unit Dual Button (two physical buttons - blue and red)
- **Display**: Built-in screen/button on M5 Atom S3
- **Power**: M5Stack ATOM TailBat (optional)

### Core Functionality
The device operates as a BLE MIDI host with two operational modes:
- **Mode A**: Controls BOOST (blue button) and SOLO SW (red button)
- **Mode B**: Controls MOD (blue button) and FX (red button)

Mode switching is done by pressing the screen/button. Each button press toggles the corresponding effect on/off on the Katana amplifier.

### User Interface Flow
1. **First boot / Factory reset**: Scan for BLE devices, display list, navigate with two buttons, select by pressing screen/button
2. **Hold screen/button on power-on**: Unpair current device and show scanning list again
3. **Normal boot**: Auto-connect to previously paired device
4. **Main screen**: Shows current mode (A or B) with top section in blue and bottom section in red displaying the effect names

## Development Environment

This is an ESP32S3 embedded project. When code is added, it will likely use:
- **Arduino framework** (.ino files) or **ESP-IDF** (C/C++)
- **PlatformIO** or **Arduino IDE** for building and flashing
- **ESP32 BLE libraries** for Bluetooth MIDI communication
- **M5 Atom S3 libraries** for display and button handling

## Key Technical Requirements

### Bluetooth MIDI Implementation
- Device must act as BLE **host** (not peripheral)
- Connect to Boss Katana 100 Gen3 via BLE MIDI protocol
- Send MIDI CC (Control Change) or PC (Program Change) messages to toggle effects

### Display Management
- Two-color display sections (blue top, red bottom)
- Handle device pairing list UI
- Show current mode and effect names

### Button Handling
- Two external buttons (blue/red) for effect toggling
- Screen/button for mode switching and menu navigation
- Long-press detection on power-on for factory reset

### State Management
- Persist paired device information across reboots
- Track current mode (A or B)
- Handle connection state and reconnection logic

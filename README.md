# Atom Katana switch

Use the micro controller send midi messages to Boss Katana 100 gen3.

## How to use:

When turning on the device, it should start scaning for bluetooth devices. It operates as a bluetooth host.

A list of devices should be shown in the screen. Use the 2 connected buttons to go up and down on the list. Press the screen/button to confirm. This should pair the device to the selected bluetooth device.
If a device was already paired, it should automatically connect to it.
If the screen/button is being hold when the device is powered on, it should unpair and show the list again to select a new device.

There are two modes of operation: "A" and "B". Mode A is for BOOST and SOLO SW toggles. Mode B is for MOD and FX.
Pressing the screen/button should switch between 2 modes.

When paired, the initial screen should be Mode A, divided in 2 sections:
- in the top section, in blue, it should display "BOOST"
- in the bottom section, in red, it should display "SOLO SW"

On Mode B, the sections are:
- in the top section, in blue, it should display "MOD"
- in the bottom section, in red, it should display "FX"

Pressing the Blue or Red buttons send the midi message that toggles the pedal state between on and off.


## Hardware:

- M5 - Atom S3 - ESP32S3
- Unit Dual Button
- M5Stack ATOM TailBat (optional but convinient)

## How it works:
Use the microcontroller as a BLE host to connect to the Katana's bluetooth and send MIDI commands.

Messages send over ch. 1

## MIDI commands

- Booster SW - CC#16
- Mod SW - CC#17
- FX SW - CC#18
- solo SW - ignore for now leave empty send nothing
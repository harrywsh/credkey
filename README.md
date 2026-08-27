# CredKey v0.1

CredKey is an experimental UI and USB HID workflow prototype for the M5Stack
Cardputer ADV. It contains only obvious, hard-coded test credentials.

> **Do not use this prototype with real usernames or passwords.** It has no
> encryption, secure storage, authentication, or protection against firmware
> extraction. It deliberately has no Wi-Fi, BLE sync, cloud/password-manager
> integration, FIDO2, custom cryptography, or persistent secrets.

## What it does

- Browses three fake credentials on the Cardputer ADV display.
- Shows each account name and test username (passwords are not displayed).
- Offers **Fill username**, **Fill password**, and **Fill both**.
- Requires a separate physical Enter press on a confirmation screen before HID
  output begins.
- Never sends Enter/Return after a username or password.

Controls:

- arrow-marked `;`/`.`/`,`/`/` keys without `Fn`, or `W`/`S`: move
- `Enter`: select or explicitly confirm HID output
- `Backspace`: back/cancel

## Requirements

- M5Stack Cardputer ADV and a USB-C **data** cable
- [Visual Studio Code](https://code.visualstudio.com/)
- [PlatformIO IDE extension](https://platformio.org/install/ide?install=vscode)

The project pins PlatformIO's Espressif32 platform to `6.7.0` (Arduino-ESP32
2.0.16) and M5Cardputer to `1.1.1`. M5Cardputer 1.1.1 detects the ADV board and
uses its TCA8418 keyboard reader automatically.

## Build and upload

1. Install VS Code and the PlatformIO IDE extension.
2. Choose **File > Open Folder** and open this repository.
3. Let PlatformIO install the pinned platform and libraries.
4. Use PlatformIO's **Build** task, or run:

   ```sh
   pio run
   ```

5. Connect the Cardputer ADV through its USB-C port and use PlatformIO's
   **Upload** task, or run:

   ```sh
   pio run --target upload
   ```

If upload does not connect, enter download mode: switch the device off, hold
the `G0` button, connect USB (or switch it on), then release `G0` once the host
detects it. List ports with `pio device list` and, if necessary, add
`--upload-port /dev/your-port` to the upload command.

## Serial Monitor

The firmware does not print credential values—or anything else—to Serial.
Serial Monitor is therefore optional, but can be opened at 115200 baud with:

```sh
pio device monitor --baud 115200
```

The USB device may re-enumerate after reset, so the serial port can disappear
and return under a different name. Close Serial Monitor before uploading if it
holds the port open.

## Safe HID test

1. Open a blank, disposable text-editor document on the connected computer.
2. On CredKey, choose a fake credential and an action.
3. Put the text cursor in the editor (or, for **Fill both**, in the first of two
   harmless test fields).
4. Return to the Cardputer and press Enter on the confirmation screen.
5. Verify the fake text appears and that CredKey does not press Enter afterward.

HID follows the host's keyboard layout. These ASCII test values are intended
for a US keyboard layout; punctuation can differ under another layout.

## USB mode notes

Cardputer ADV uses an ESP32-S3 native USB connection. USB HID needs the Arduino
TinyUSB/OTG path, so `platformio.ini` deliberately sets:

```ini
-DARDUINO_USB_MODE=0
-DARDUINO_USB_CDC_ON_BOOT=1
```

Do not change `ARDUINO_USB_MODE` to `1`: that selects the ESP32-S3 hardware
USB-Serial/JTAG path and the Arduino USB HID class will not be available. CDC
and HID are exposed as a composite native USB device in the selected mode.

## Project layout

```text
include/                 Models and service interfaces
src/credential_store.cpp Hard-coded fake test records
src/ui.cpp               Screen rendering and physical-key state machine
src/hid_service.cpp      Native USB keyboard output (never Enter)
src/main.cpp             Hardware setup and application loop
```

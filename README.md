# CredKey v0.2

CredKey is an experimental encrypted local-vault and USB HID workflow prototype
for the M5Stack Cardputer ADV.

> **Use only the included fake data.** Cardputer ADV is not a hardened secure
> element and this prototype is not suitable for real credentials.

## Features

- PIN-gated local vault using PBKDF2-HMAC-SHA256 and AES-256-GCM from mbedTLS
- Three encrypted fake/test credentials
- 120-second inactivity lock and a manual **Lock** action
- Explicit physical confirmation before every USB HID fill
- Username, password, or username + Tab + password filling
- No automatic Enter, networking, BLE, cloud sync, FIDO2, or persistent PIN state

## Demo PIN and first boot

The demo PIN is **`123456`**. PIN input is numeric, six digits, and masked.
Backspace removes a digit; the backtick/Escape-labelled key without `Fn` clears
the entry. Enter attempts unlock only after six digits.

On first boot, CredKey mounts the internal LittleFS partition. It formats an
uninitialized filesystem once and records that fact in NVS; later mount failures
are reported rather than silently erasing a previously initialized vault. If
`/credkey.vault` does not exist, CredKey copies a pre-encrypted demo vault into it. The
firmware contains no plaintext credential records and does not rewrite an
existing vault. Reflashing only the application normally preserves LittleFS;
erasing flash or replacing the filesystem partition provisions the demo again.

After three incorrect attempts, retry delays increase from 1 to 32 seconds.
This state is RAM-only and resets on reboot, so it is not production-grade
anti-bruteforce protection.

## Vault format

All integers are little-endian. The 44-byte header is authenticated as GCM AAD:

| Offset | Size | Meaning |
|---:|---:|---|
| 0 | 4 | Magic `CKV2` |
| 4 | 1 | Format version (`1`) |
| 5 | 1 | KDF ID (`1` = PBKDF2-HMAC-SHA256) |
| 6 | 2 | Header size (`44`) |
| 8 | 4 | PBKDF2 iteration count (`50000` for the demo) |
| 12 | 16 | Per-vault random salt |
| 28 | 12 | Per-vault random GCM nonce |
| 40 | 4 | Ciphertext length |
| 44 | variable | Ciphertext |
| end-16 | 16 | GCM authentication tag |

The decrypted demo payload is a bounded length-prefixed binary record list.
Malformed headers, unsupported versions, filesystem failures, bad PINs, and GCM
authentication failures never fall back to plaintext interpretation.

The derived 256-bit key exists only inside the crypto operation and is
explicitly overwritten afterward. PIN, decrypted payload, credential strings,
and temporary encrypted buffers are explicitly overwritten where practical
when no longer needed or when the vault locks. The zeroing routine uses volatile
writes to resist dead-store elimination, but C++ allocator copies and the wider
runtime still prevent guarantees equivalent to hardened secure hardware.

## Controls

- Numbers: enter PIN
- `Backspace`: erase PIN digit or go back/cancel
- backtick/Escape-labelled key without `Fn`: clear PIN
- arrow-labelled `;`/`.`/`,`/`/` keys without `Fn`, or `W`/`S`: move
- `Enter`: select, unlock, or explicitly confirm HID output
- **Lock** in credential details: immediately wipe decrypted state and re-lock

## Build and upload

Install [VS Code](https://code.visualstudio.com/) and the
[PlatformIO IDE extension](https://platformio.org/install/ide?install=vscode),
open this folder, then use the PlatformIO Build and Upload tasks. CLI equivalents:

```sh
pio run
pio run --target upload
```

If upload cannot connect, turn the Cardputer ADV off, hold `G0`, connect USB or
turn it on, release `G0` after detection, and retry. To choose a port explicitly:

```sh
pio device list
pio run --target upload --upload-port /dev/cu.usbmodem101
```

Optional Serial Monitor:

```sh
pio device monitor --baud 115200
```

CredKey does not log PINs, keys, usernames, passwords, or decrypted vault data.

## Safe HID test

Open a blank disposable text document, unlock with `123456`, select a fake
credential and fill action, focus the document, then press Enter on CredKey's
confirmation screen. Verify that no Enter follows the typed value. HID text is
mapped as a US keyboard layout.

## Threat model and limitations

v0.2 primarily protects stored credential plaintext from casual inspection of
the filesystem. AES-GCM also detects vault tampering before parsing plaintext.
It does **not** protect against physical flash extraction plus offline PIN
guessing, malicious/replaced firmware, RAM probing, debug access, sophisticated
hardware attacks, or a compromised connected computer. The demo PIN is public,
the retry counter is volatile, secure boot and flash encryption are not enabled,
and no secure element is used. Continue using fake credentials only.

## USB mode

ESP32-S3 HID requires Arduino TinyUSB/OTG mode. `platformio.ini` therefore
removes the board default and sets `ARDUINO_USB_MODE=0` with USB CDC enabled.
Changing it to hardware USB-Serial/JTAG mode disables Arduino USB HID.

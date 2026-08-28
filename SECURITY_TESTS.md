# CredKey debug security tests

The Serial console exists only in the `cardputer_adv_debug` environment. It
must be used only with the fake demo vault.

## Build, flash, and connect

```sh
pio run -e cardputer_adv_debug
pio run -e cardputer_adv_debug --target upload
pio device monitor --baud 115200
```

If upload needs an explicit port, add `--upload-port /dev/cu.usbmodem...`.
Terminate Serial Monitor before the next upload.

Commands are newline-delimited:

```text
status
lock
vault_info
vault_corrupt <offset>
```

The console intentionally has no commands for passphrases, keys, plaintext, decrypted
records, usernames, passwords, or memory dumps.

## Baseline tests

1. At the startup lock screen, run `status`. Expect `state: LOCKED` and
   `vault_loaded: false`.
2. Complete first-boot setup, unlock with the configured passphrase, and run
   `status`. Expect a credential UI state and
   `vault_loaded: true`.
3. Run `lock`. Expect `OK: locked`, the physical lock screen, and
   `vault_loaded: false` on the next `status`. This invokes the same cleanup path
   as the production manual and inactivity locks.
4. Run `vault_info`. Expect path `/credkey.vault`, existence, size, version 2,
   PBKDF2-HMAC-SHA256, and 200000 iterations. No raw salt, nonce, tag, or payload
   bytes should appear.

## Parser rejection tests

Each input must return an error without restarting or changing the vault:

```text
unknown
vault_corrupt
vault_corrupt abc
vault_corrupt -1
vault_corrupt 999999999999
vault_corrupt 999999
```

Unlock the vault and try `vault_corrupt 44`; expect:

```text
ERR: lock device before modifying vault
```

## Authenticated tamper tests

Run `vault_info` first and record its file size. The current format has a
44-byte authenticated header, followed by ciphertext, with the final 16 bytes
holding the authentication tag. Perform each test on a freshly restored demo
vault:

1. Confirm the correct PIN unlocks normally, then run `lock`.
2. Ciphertext: run `vault_corrupt 44`.
3. Attempt the correct passphrase. Expect `Vault authentication failed`; no credential
   list or HID action may become available.
4. Restore the vault, unlock once, lock, and corrupt the first tag byte at
   `file_size - 16`. The correct passphrase must again fail authentication.
5. Restore again, unlock once, lock, and run `vault_corrupt 28` to modify the
   nonce in the authenticated header. The correct passphrase must fail authentication.
6. Restore again and corrupt offset `4` (the version). Unlock must report an
   unsupported vault version, never interpret data as plaintext.

Corruption is intentional and persistent. To restore the demo vault, erase the
device flash and upload again. **This erases the entire device flash:**

```sh
pio run -e cardputer_adv_debug --target erase
pio run -e cardputer_adv_debug --target upload
```

## Release exclusion verification

Build the normal environment and confirm its compiler configuration does not
contain `CREDKEY_DEBUG`:

```sh
pio run -e cardputer_adv -v 2>&1 | rg 'CREDKEY_DEBUG'
```

No output is expected. Then check both the binary and ELF on macOS:

```sh
strings .pio/build/cardputer_adv/firmware.bin | rg 'vault_corrupt|vault_info|CredKey debug console'
strings .pio/build/cardputer_adv/firmware.elf | rg 'vault_corrupt|vault_info|CredKey debug console'
```

Again, no output is expected. As a positive control, the debug ELF should match:

```sh
strings .pio/build/cardputer_adv_debug/firmware.elf | rg 'vault_corrupt|vault_info|CredKey debug console'
```

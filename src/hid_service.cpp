#include "hid_service.h"

#include <Arduino.h>
#include <USB.h>
#include <USBHIDKeyboard.h>

namespace {

USBHIDKeyboard keyboard;

}  // namespace

void HidService::begin() {
#ifdef CREDKEY_DEBUG
    USB.productName("CredKey DEBUG Prototype");
#else
    USB.productName("CredKey Test Prototype");
#endif
    USB.manufacturerName("CredKey");
    keyboard.begin();
    USB.begin();
}

void HidService::execute(HidAction action, const Credential& credential) {
    switch (action) {
        case HidAction::FillUsername:
            typeText(credential.username.c_str());
            break;
        case HidAction::FillPassword:
            typeText(credential.password.c_str());
            break;
        case HidAction::FillBoth:
            typeText(credential.username.c_str());
            sendTab();
            typeText(credential.password.c_str());
            break;
        case HidAction::None:
            break;
    }

    // Intentionally no Enter/Return report is ever sent.
    keyboard.releaseAll();
}

void HidService::typeText(const char* text) {
    // Writing one character at a time gives conservative hosts time to process
    // every key-down/key-up pair.
    while (*text != '\0') {
        keyboard.write(static_cast<uint8_t>(*text++));
        delay(8);
    }
}

void HidService::sendTab() {
    keyboard.write(KEY_TAB);
    delay(30);
}

#include <Arduino.h>
#include <M5Cardputer.h>

#include "credential_store.h"
#include "hid_service.h"
#include "ui.h"

namespace {

CredentialStore credentialStore;
HidService hidService;
Ui ui(credentialStore);

}  // namespace

void setup() {
    auto config = M5.config();
    M5Cardputer.begin(config, true);
    hidService.begin();
    ui.begin();
}

void loop() {
    const HidAction action = ui.update();
    if (action != HidAction::None) {
        hidService.execute(action, ui.selectedCredential());
    }
    delay(10);
}


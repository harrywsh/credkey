#pragma once

#include <cstddef>

#include "credential_store.h"
#include "hid_action.h"

class Ui {
public:
    explicit Ui(const CredentialStore& store);

    void begin();
    HidAction update();
    const Credential& selectedCredential() const;

private:
    enum class Screen {
        CredentialList,
        CredentialDetail,
        Confirmation,
        Sent,
    };

    void render();
    void renderCredentialList();
    void renderCredentialDetail();
    void renderConfirmation();
    void renderSent();
    void moveSelection(int direction);
    bool consumePress();

    const CredentialStore& store_;
    Screen screen_ = Screen::CredentialList;
    std::size_t credentialIndex_ = 0;
    std::size_t actionIndex_ = 0;
    HidAction pendingAction_ = HidAction::None;
    bool keyWasDown_ = false;
    bool dirty_ = true;
};

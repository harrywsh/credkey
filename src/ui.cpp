#include "ui.h"

#include <M5Cardputer.h>

namespace {

constexpr uint16_t kBackground = TFT_BLACK;
constexpr uint16_t kForeground = TFT_WHITE;
constexpr uint16_t kAccent = TFT_CYAN;
constexpr uint16_t kWarning = TFT_YELLOW;

const char* const kActionLabels[] = {
    "Fill username",
    "Fill password",
    "Fill both",
    "Back",
};

constexpr std::size_t kActionCount = sizeof(kActionLabels) / sizeof(kActionLabels[0]);

HidAction actionForIndex(std::size_t index) {
    switch (index) {
        case 0: return HidAction::FillUsername;
        case 1: return HidAction::FillPassword;
        case 2: return HidAction::FillBoth;
        default: return HidAction::None;
    }
}

}  // namespace

Ui::Ui(const CredentialStore& store) : store_(store) {}

void Ui::begin() {
    auto& display = M5Cardputer.Display;
    display.setRotation(1);
    display.setTextWrap(false);
    dirty_ = true;
    render();
}

HidAction Ui::update() {
    M5Cardputer.update();
    if (!consumePress()) {
        if (dirty_) render();
        return HidAction::None;
    }

    const auto& keys = M5Cardputer.Keyboard.keysState();
    const bool previous = M5Cardputer.Keyboard.isKeyPressed(';') ||
                          M5Cardputer.Keyboard.isKeyPressed(',') ||
                          M5Cardputer.Keyboard.isKeyPressed('w');
    const bool next = M5Cardputer.Keyboard.isKeyPressed('.') ||
                      M5Cardputer.Keyboard.isKeyPressed('/') ||
                      M5Cardputer.Keyboard.isKeyPressed('s');
    const bool select = keys.enter;
    const bool back = keys.del;

    switch (screen_) {
        case Screen::CredentialList:
            if (previous) moveSelection(-1);
            if (next) moveSelection(1);
            if (select) {
                actionIndex_ = 0;
                screen_ = Screen::CredentialDetail;
                dirty_ = true;
            }
            break;

        case Screen::CredentialDetail:
            if (previous) moveSelection(-1);
            if (next) moveSelection(1);
            if (back || (select && actionIndex_ == kActionCount - 1)) {
                screen_ = Screen::CredentialList;
                dirty_ = true;
            } else if (select) {
                pendingAction_ = actionForIndex(actionIndex_);
                screen_ = Screen::Confirmation;
                dirty_ = true;
            }
            break;

        case Screen::Confirmation:
            if (back) {
                pendingAction_ = HidAction::None;
                screen_ = Screen::CredentialDetail;
                dirty_ = true;
            } else if (select) {
                const HidAction confirmed = pendingAction_;
                pendingAction_ = HidAction::None;
                screen_ = Screen::Sent;
                dirty_ = true;
                render();
                return confirmed;
            }
            break;

        case Screen::Sent:
            if (select || back) {
                screen_ = Screen::CredentialDetail;
                dirty_ = true;
            }
            break;
    }

    if (dirty_) render();
    return HidAction::None;
}

const Credential& Ui::selectedCredential() const {
    return store_.at(credentialIndex_);
}

bool Ui::consumePress() {
    const bool keyDown = M5Cardputer.Keyboard.isPressed() != 0;
    const bool newPress = keyDown && !keyWasDown_;
    keyWasDown_ = keyDown;
    return newPress;
}

void Ui::moveSelection(int direction) {
    std::size_t count = screen_ == Screen::CredentialList ? store_.size() : kActionCount;
    std::size_t& index = screen_ == Screen::CredentialList ? credentialIndex_ : actionIndex_;
    index = direction < 0 ? (index + count - 1) % count : (index + 1) % count;
    dirty_ = true;
}

void Ui::render() {
    auto& display = M5Cardputer.Display;
    display.fillScreen(kBackground);
    display.setTextColor(kForeground, kBackground);
    display.setTextSize(1);
    display.setCursor(8, 7);

    switch (screen_) {
        case Screen::CredentialList: renderCredentialList(); break;
        case Screen::CredentialDetail: renderCredentialDetail(); break;
        case Screen::Confirmation: renderConfirmation(); break;
        case Screen::Sent: renderSent(); break;
    }

    dirty_ = false;
}

void Ui::renderCredentialList() {
    auto& display = M5Cardputer.Display;
    display.setTextColor(kAccent, kBackground);
    display.setTextSize(2);
    display.println("CredKey");
    display.setTextSize(1);
    display.setTextColor(kWarning, kBackground);
    display.println("FAKE / TEST CREDENTIALS ONLY");
    display.println();

    for (std::size_t i = 0; i < store_.size(); ++i) {
        display.setTextColor(i == credentialIndex_ ? kAccent : kForeground, kBackground);
        display.printf("%c %s\n", i == credentialIndex_ ? '>' : ' ', store_.at(i).name);
    }
    display.setTextColor(kForeground, kBackground);
    display.println("\n; . , / or W/S  Enter: select");
}

void Ui::renderCredentialDetail() {
    auto& display = M5Cardputer.Display;
    const Credential& credential = selectedCredential();
    display.setTextColor(kAccent, kBackground);
    display.setTextSize(2);
    display.println(credential.name);
    display.setTextSize(1);
    display.setTextColor(kForeground, kBackground);
    display.println(credential.username);
    display.println();

    for (std::size_t i = 0; i < kActionCount; ++i) {
        display.setTextColor(i == actionIndex_ ? kAccent : kForeground, kBackground);
        display.printf("%c %s\n", i == actionIndex_ ? '>' : ' ', kActionLabels[i]);
    }
}

void Ui::renderConfirmation() {
    auto& display = M5Cardputer.Display;
    display.setTextColor(kWarning, kBackground);
    display.setTextSize(2);
    display.println("Send test data?");
    display.setTextSize(1);
    display.setTextColor(kForeground, kBackground);
    display.println();
    display.println(selectedCredential().name);
    display.println(kActionLabels[static_cast<std::size_t>(pendingAction_) - 1]);
    display.println();
    display.setTextColor(kWarning, kBackground);
    display.println("Press Enter to confirm");
    display.setTextColor(kForeground, kBackground);
    display.println("Backspace to cancel");
}

void Ui::renderSent() {
    auto& display = M5Cardputer.Display;
    display.setTextColor(kAccent, kBackground);
    display.setTextSize(2);
    display.println("Sent");
    display.setTextSize(1);
    display.setTextColor(kForeground, kBackground);
    display.println();
    display.println("No Enter key was sent.");
    display.println("Enter/Backspace: return");
}

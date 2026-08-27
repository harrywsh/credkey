#pragma once

#include "credential.h"
#include "hid_action.h"

class HidService {
public:
    void begin();
    void execute(HidAction action, const Credential& credential);

private:
    void typeText(const char* text);
    void sendTab();
};

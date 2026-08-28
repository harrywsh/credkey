#pragma once
#include "app_state.h"
#include "credential_store.h"
#include "hid_service.h"
#include "pin_manager.h"
#include "ui.h"
#include "vault.h"
class App { public:void begin();void update();
#ifdef CREDKEY_DEBUG
 void lockForDebug(); AppState stateForDebug()const; bool vaultUnlockedForDebug()const; Vault& vaultForDebug(); static constexpr uint32_t autoLockMsForDebug(){return kAutoLockMs;}
#endif
private:void lock();void render();void handleProvision(const UiInput&);void handleLocked(const UiInput&);void handleUnlocked(const UiInput&);const char* vaultError(VaultStatus)const;static constexpr uint32_t kAutoLockMs=120000;AppState state_=AppState::Locked;CredentialStore store_;Vault vault_;PinManager pin_;PinManager setupPass_;Ui ui_;HidService hid_;size_t credential_=0,action_=0;HidAction pending_=HidAction::None;uint32_t lastInput_=0;const char* message_="";};

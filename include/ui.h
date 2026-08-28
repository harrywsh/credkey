#pragma once
#include <cstddef>
#include <cstdint>
#include "credential_store.h"
#include "hid_action.h"
struct UiInput { bool pressed=false,previous=false,next=false,enter=false,back=false,escape=false; char character=0; };
class Ui { public: void begin(); UiInput poll(); void showPassphraseSetup(std::size_t,bool,const char*); void showLocked(std::size_t,uint32_t,const char*); void showList(const CredentialStore&,std::size_t); void showDetail(const Credential&,std::size_t); void showConfirmation(const Credential&,HidAction); void showSent(); void showError(const char*); private: void header(const char*,uint16_t); bool keyWasDown_=false; };

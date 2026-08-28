#include "debug_console.h"
#ifdef CREDKEY_DEBUG
#include <Arduino.h>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include "app.h"
namespace {
const char* stateName(AppState state){switch(state){case AppState::ProvisionNew:return "PROVISION_NEW";case AppState::ProvisionConfirm:return "PROVISION_CONFIRM";case AppState::Locked:return "LOCKED";case AppState::CredentialList:return "CREDENTIAL_LIST";case AppState::CredentialDetail:return "CREDENTIAL_DETAIL";case AppState::ConfirmFill:return "CONFIRM_FILL";case AppState::Sent:return "SENT";case AppState::Error:return "ERROR";}return "UNKNOWN";}
char* trim(char* value){while(*value==' '||*value=='\t')++value;char* end=value+strlen(value);while(end>value&&(end[-1]==' '||end[-1]=='\t'))--end;*end='\0';return value;}
}
DebugConsole::DebugConsole(App& app):app_(app){}
void DebugConsole::begin(){Serial.begin(115200);Serial.println("CredKey debug console ready");}
void DebugConsole::poll(){while(Serial.available()){char c=static_cast<char>(Serial.read());if(c=='\r')continue;if(c=='\n'){line_[length_]='\0';execute(trim(line_));length_=0;line_[0]='\0';continue;}if(length_<sizeof(line_)-1)line_[length_++]=c;else{length_=0;line_[0]='\0';Serial.println("ERR: command too long");}}}
void DebugConsole::execute(char* line){if(!strcmp(line,"status")){status();return;}if(!strcmp(line,"lock")){app_.lockForDebug();Serial.println("OK: locked");return;}if(!strcmp(line,"vault_info")){vaultInfo();return;}constexpr char prefix[]="vault_corrupt";if(!strncmp(line,prefix,sizeof(prefix)-1)){const char* argument=line+sizeof(prefix)-1;if(*argument!=' '&&*argument!='\t'){Serial.println("ERR: malformed command");return;}corrupt(trim(const_cast<char*>(argument)));return;}Serial.println("ERR: unknown command");}
void DebugConsole::status(){Serial.printf("build: credkey-debug\nstate: %s\nvault_loaded: %s\nauto_lock_enabled: true\nauto_lock_seconds: %lu\n",stateName(app_.stateForDebug()),app_.vaultUnlockedForDebug()?"true":"false",static_cast<unsigned long>(app_.autoLockMsForDebug()/1000));}
void DebugConsole::vaultInfo(){VaultDebugInfo info=app_.vaultForDebug().debugInfo();Serial.println("path: /credkey.vault");Serial.printf("exists: %s\nsize: %lu\n",info.exists?"true":"false",static_cast<unsigned long>(info.size));if(info.headerReadable){Serial.printf("version: %u\nkdf: PBKDF2-HMAC-SHA256\niterations: %lu\n",info.version,static_cast<unsigned long>(info.iterations));}else Serial.println("metadata: unavailable");}
void DebugConsole::corrupt(const char* argument){if(app_.stateForDebug()!=AppState::Locked){Serial.println("ERR: lock device before modifying vault");return;}if(!*argument||*argument<'0'||*argument>'9'){Serial.println("ERR: invalid offset");return;}errno=0;char* end=nullptr;unsigned long long parsed=strtoull(argument,&end,10);while(end&&(*end==' '||*end=='\t'))++end;if(errno==ERANGE||!end||*end!='\0'||parsed>SIZE_MAX){Serial.println("ERR: invalid offset");return;}VaultCorruptResult result=app_.vaultForDebug().corruptByteForDebug(static_cast<size_t>(parsed));switch(result){case VaultCorruptResult::Ok:Serial.printf("OK: corrupted byte %llu\n",parsed);break;case VaultCorruptResult::Missing:Serial.println("ERR: vault not found");break;case VaultCorruptResult::InvalidOffset:Serial.println("ERR: offset out of range");break;case VaultCorruptResult::IoError:Serial.println("ERR: vault I/O failure");break;}}
#endif

#include "ui.h"
#include <M5Cardputer.h>
#include "secure_memory.h"
namespace { constexpr uint16_t BG=TFT_BLACK,FG=TFT_WHITE,ACC=TFT_CYAN,WARN=TFT_YELLOW; const char* actions[]={"Fill username","Fill password","Fill both","Back","Lock"}; }
void Ui::begin(){auto&d=M5Cardputer.Display;d.setRotation(1);d.setTextWrap(false);d.fillScreen(BG);}
UiInput Ui::poll(){M5Cardputer.update();UiInput o;bool down=M5Cardputer.Keyboard.isPressed();o.pressed=down&&!keyWasDown_;keyWasDown_=down;if(!o.pressed)return o;auto&k=M5Cardputer.Keyboard;auto&s=k.keysState();o.previous=k.isKeyPressed(';')||k.isKeyPressed(',')||k.isKeyPressed('w');o.next=k.isKeyPressed('.')||k.isKeyPressed('/')||k.isKeyPressed('s');o.enter=s.enter;o.back=s.del;o.escape=k.isKeyPressed('`');for(char c:s.word)if(c>=32&&c<=126){o.character=c;break;}if(!s.word.empty()){secureZero(s.word.data(),s.word.size());s.word.clear();}return o;}
void Ui::header(const char*t,uint16_t c){auto&d=M5Cardputer.Display;d.fillScreen(BG);d.setCursor(8,7);d.setTextColor(c,BG);d.setTextSize(2);d.println(t);d.setTextSize(1);d.setTextColor(FG,BG);
#ifdef CREDKEY_DEBUG
d.setTextColor(WARN,BG);d.println("DEBUG BUILD - TEST DATA ONLY");d.setTextColor(FG,BG);
#endif
}
void Ui::showPassphraseSetup(size_t n,bool confirm,const char*m){header("CredKey setup",ACC);auto&d=M5Cardputer.Display;d.setTextColor(WARN,BG);d.println(confirm?"Confirm passphrase":"Create passphrase (12+ chars)");d.setTextColor(FG,BG);for(size_t i=0;i<n;i++)d.print("*");d.println();if(m&&*m){d.setTextColor(WARN,BG);d.printf("\n%s",m);}d.setTextColor(FG,BG);d.println("\nEnter: continue  `: clear");}
void Ui::showLocked(size_t n,uint32_t wait,const char*m){header("CredKey",ACC);auto&d=M5Cardputer.Display;d.setTextColor(WARN,BG);d.println("LOCKED - TEST VAULT");d.setTextColor(FG,BG);d.println("\nEnter passphrase:");for(size_t i=0;i<n;i++)d.print("*");d.println();if(wait)d.printf("\nRetry in %lu seconds",static_cast<unsigned long>(wait));else{if(m&&*m){d.setTextColor(WARN,BG);d.printf("\n%s",m);}d.setTextColor(FG,BG);d.println("\nEnter: unlock  Backspace: erase");}}
void Ui::showList(const CredentialStore&s,size_t selected){header("CredKey",ACC);auto&d=M5Cardputer.Display;d.setTextColor(WARN,BG);d.println("FAKE / TEST CREDENTIALS ONLY\n");for(size_t i=0;i<s.size();i++){d.setTextColor(i==selected?ACC:FG,BG);d.printf("%c %s\n",i==selected?'>':' ',s.at(i).name.c_str());}d.setTextColor(selected==s.size()?ACC:FG,BG);d.printf("%c Lock\n",selected==s.size()?'>':' ');d.setTextColor(FG,BG);d.println("\n; . , / or W/S  Enter: select");}
void Ui::showDetail(const Credential&c,size_t selected){header(c.name.c_str(),ACC);auto&d=M5Cardputer.Display;d.println(c.username.c_str());d.println();for(size_t i=0;i<5;i++){d.setTextColor(i==selected?ACC:FG,BG);d.printf("%c %s\n",i==selected?'>':' ',actions[i]);}}
void Ui::showConfirmation(const Credential&c,HidAction a){header("Send test data?",WARN);auto&d=M5Cardputer.Display;d.println();d.println(c.name.c_str());d.println(actions[size_t(a)-1]);d.println();d.setTextColor(WARN,BG);d.println("Press Enter to confirm");d.setTextColor(FG,BG);d.println("Backspace to cancel");}
void Ui::showSent(){header("Sent",ACC);auto&d=M5Cardputer.Display;d.println("\nNo Enter key was sent.");d.println("Enter/Backspace: return");}
void Ui::showError(const char*m){header("Vault error",WARN);M5Cardputer.Display.printf("\n%s\n\nRestart after fixing storage.",m);}

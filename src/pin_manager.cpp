#include "pin_manager.h"
#include "secure_memory.h"
#include <Preferences.h>
namespace { uint32_t retryDelay(uint32_t failures){if(failures<=3)return 0;uint32_t exponent=failures-4>5?5:failures-4;return 1000UL<<exponent;} void saveFailures(uint32_t failures){Preferences p;if(p.begin("credkey_auth",false)){p.putUInt("failures",failures);p.end();}} }
void PinManager::begin(uint32_t now){Preferences p;if(p.begin("credkey_auth",true)){failures_=p.getUInt("failures",0);p.end();}retryAt_=now+retryDelay(failures_);}
bool PinManager::append(char d){if(d<32||d>126||length_==kMaxLength)return false;pin_[length_++]=static_cast<uint8_t>(d);return true;}
void PinManager::backspace(){if(length_)pin_[--length_]=0;}
void PinManager::clear(){secureZero(pin_,sizeof(pin_));length_=0;}
bool PinManager::complete()const{return length_>=kMinLength;} const uint8_t* PinManager::data()const{return pin_;} std::size_t PinManager::length()const{return length_;}
bool PinManager::equals(const PinManager& other)const{if(length_!=other.length_)return false;uint8_t difference=0;for(size_t i=0;i<length_;++i)difference|=pin_[i]^other.pin_[i];return difference==0;}
void PinManager::recordFailure(uint32_t now){if(failures_<UINT32_MAX)++failures_;retryAt_=now+retryDelay(failures_);saveFailures(failures_);clear();}
void PinManager::recordSuccess(){failures_=0;retryAt_=0;saveFailures(0);clear();}
uint32_t PinManager::retrySeconds(uint32_t now)const{if(int32_t(retryAt_-now)<=0)return 0;return(retryAt_-now+999)/1000;}

#include "pin_manager.h"
#include "secure_memory.h"
bool PinManager::append(char d){if(d<'0'||d>'9'||length_==kPinLength)return false;pin_[length_++]=d;return true;}
void PinManager::backspace(){if(length_)pin_[--length_]=0;}
void PinManager::clear(){secureZero(pin_,sizeof(pin_));length_=0;}
bool PinManager::complete()const{return length_==kPinLength;} const uint8_t* PinManager::data()const{return pin_;} std::size_t PinManager::length()const{return length_;}
void PinManager::recordFailure(uint32_t now){++failures_;if(failures_>3){uint8_t e=failures_-4>5?5:failures_-4;retryAt_=now+(1000UL<<e);}clear();}
void PinManager::recordSuccess(){failures_=0;retryAt_=0;clear();}
uint32_t PinManager::retrySeconds(uint32_t now)const{if(int32_t(retryAt_-now)<=0)return 0;return(retryAt_-now+999)/1000;}

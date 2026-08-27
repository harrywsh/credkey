#include "secure_memory.h"
void secureZero(void* data, std::size_t length) {
    volatile uint8_t* bytes = static_cast<volatile uint8_t*>(data);
    while (length--) *bytes++ = 0;
}
void secureClear(std::string& value) {
    if (!value.empty()) secureZero(&value[0], value.size());
    value.clear(); value.shrink_to_fit();
}
void secureClear(std::vector<uint8_t>& value) {
    if (!value.empty()) secureZero(value.data(), value.size());
    value.clear(); value.shrink_to_fit();
}

#pragma once
#include <cstddef>
#include <cstdint>
class PinManager { public: static constexpr std::size_t kMinLength=12; static constexpr std::size_t kMaxLength=64;
 void begin(uint32_t now); bool append(char); void backspace(); void clear(); bool complete() const; const uint8_t* data() const; std::size_t length() const; bool equals(const PinManager&)const;
 void recordFailure(uint32_t); void recordSuccess(); uint32_t retrySeconds(uint32_t) const;
private: uint8_t pin_[kMaxLength]={}; std::size_t length_=0; uint32_t failures_=0; uint32_t retryAt_=0; };

#pragma once
#include <cstddef>
#include <cstdint>
class PinManager { public: static constexpr std::size_t kPinLength=6;
 bool append(char); void backspace(); void clear(); bool complete() const; const uint8_t* data() const; std::size_t length() const;
 void recordFailure(uint32_t); void recordSuccess(); uint32_t retrySeconds(uint32_t) const;
private: uint8_t pin_[kPinLength]={}; std::size_t length_=0; uint8_t failures_=0; uint32_t retryAt_=0; };

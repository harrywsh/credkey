#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
class CryptoService { public:
 bool decrypt(const uint8_t*,std::size_t,const uint8_t*,std::size_t,const uint8_t*,std::size_t,uint32_t,const uint8_t*,std::size_t,const uint8_t*,std::size_t,const uint8_t*,std::size_t,std::vector<uint8_t>&) const;
};

#pragma once
#include <cstddef>
#include <string>
#include <vector>
void secureZero(void* data, std::size_t length);
void secureClear(std::string& value);
void secureClear(std::vector<uint8_t>& value);

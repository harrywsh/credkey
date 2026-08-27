#pragma once
#include <string>

struct Credential {
    std::string name;
    std::string username;
    std::string password;
    void clear();
};

#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "credential.h"

class CredentialStore {
public:
    std::size_t size() const;
    const Credential& at(std::size_t index) const;
    bool load(const uint8_t* plaintext, std::size_t length);
    void clear();
private:
    std::vector<Credential> credentials_;
};

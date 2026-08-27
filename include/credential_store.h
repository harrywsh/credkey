#pragma once

#include <cstddef>

#include "credential.h"

class CredentialStore {
public:
    std::size_t size() const;
    const Credential& at(std::size_t index) const;
};


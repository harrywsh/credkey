#include "credential_store.h"

#include "secure_memory.h"

namespace { bool readString(const uint8_t*& p, const uint8_t* end, std::string& out) {
    if (end - p < 2) return false;
    std::size_t n = p[0] | (std::size_t(p[1]) << 8); p += 2;
    if (n > 128 || std::size_t(end - p) < n) return false;
    out.assign(reinterpret_cast<const char*>(p), n); p += n; return true;
} }

void Credential::clear() { secureClear(name); secureClear(username); secureClear(password); }

std::size_t CredentialStore::size() const {
    return credentials_.size();
}

const Credential& CredentialStore::at(std::size_t index) const {
    return credentials_.at(index);
}

bool CredentialStore::load(const uint8_t* data, std::size_t length) {
    clear(); if (length < 1) return false;
    const uint8_t* p = data; const uint8_t* end = data + length; uint8_t count = *p++;
    if (!count || count > 16) return false;
    credentials_.reserve(count);
    for (uint8_t i = 0; i < count; ++i) {
        credentials_.emplace_back();
        Credential& credential = credentials_.back();
        if (!readString(p,end,credential.name) || !readString(p,end,credential.username) || !readString(p,end,credential.password)) {
            clear(); return false;
        }
    }
    if (p != end) { clear(); return false; }
    return true;
}
void CredentialStore::clear() {
    for (auto& c : credentials_) c.clear();
    credentials_.clear(); credentials_.shrink_to_fit();
}

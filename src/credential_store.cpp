#include "credential_store.h"

#include <array>

namespace {

// Deliberately public, fake test data. Never replace these with real secrets.
constexpr std::array<Credential, 3> kTestCredentials{{
    {"GitHub Personal", "test.github@example.com", "demo-github-password-123"},
    {"Google Test", "test.google@example.com", "demo-google-password-456"},
    {"Homelab", "admin", "demo-homelab-password-789"},
}};

}  // namespace

std::size_t CredentialStore::size() const {
    return kTestCredentials.size();
}

const Credential& CredentialStore::at(std::size_t index) const {
    return kTestCredentials.at(index);
}


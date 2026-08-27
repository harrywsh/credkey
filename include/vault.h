#pragma once
#include <cstddef>
#include <cstdint>
#include "credential_store.h"
#include "crypto_service.h"
enum class VaultStatus { Ready, StorageError, Missing, Malformed, Unsupported, AuthenticationFailed };
class Vault { public: VaultStatus begin(); VaultStatus unlock(const uint8_t*,std::size_t,CredentialStore&); private: bool provision(); CryptoService crypto_; };

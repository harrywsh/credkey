#pragma once
#include <cstddef>
#include <cstdint>
#include "credential_store.h"
#include "crypto_service.h"
enum class VaultStatus { Ready, StorageError, Missing, Malformed, Unsupported, AuthenticationFailed };
#ifdef CREDKEY_DEBUG
struct VaultDebugInfo { bool exists=false; std::size_t size=0; uint8_t version=0; uint32_t iterations=0; bool headerReadable=false; };
enum class VaultCorruptResult { Ok, Missing, InvalidOffset, IoError };
#endif
class Vault { public: VaultStatus begin(); VaultStatus unlock(const uint8_t*,std::size_t,CredentialStore&); bool needsPassphraseSetup()const; VaultStatus provisionPassphrase(const uint8_t*,std::size_t);
#ifdef CREDKEY_DEBUG
 VaultDebugInfo debugInfo()const; VaultCorruptResult corruptByteForDebug(std::size_t offset);
#endif
private: bool provision(); bool writeAtomically(const std::vector<uint8_t>&); CryptoService crypto_; bool needsSetup_=false; };

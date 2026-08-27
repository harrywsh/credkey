#include "crypto_service.h"
#include <mbedtls/gcm.h>
#include <mbedtls/md.h>
#include <mbedtls/pkcs5.h>
#include "secure_memory.h"
bool CryptoService::decrypt(const uint8_t* pin,std::size_t pinLen,const uint8_t* header,std::size_t headerLen,const uint8_t* salt,std::size_t saltLen,uint32_t iterations,const uint8_t* nonce,std::size_t nonceLen,const uint8_t* cipher,std::size_t cipherLen,const uint8_t* tag,std::size_t tagLen,std::vector<uint8_t>& plain) const {
 uint8_t key[32]={}; mbedtls_md_context_t md; mbedtls_md_init(&md);
 const auto* info=mbedtls_md_info_from_type(MBEDTLS_MD_SHA256); int r=info?mbedtls_md_setup(&md,info,1):-1;
 if(!r) r=mbedtls_pkcs5_pbkdf2_hmac(&md,pin,pinLen,salt,saltLen,iterations,sizeof(key),key);
 mbedtls_md_free(&md); if(r){secureZero(key,sizeof(key));return false;}
 plain.assign(cipherLen,0); mbedtls_gcm_context g; mbedtls_gcm_init(&g);
 r=mbedtls_gcm_setkey(&g,MBEDTLS_CIPHER_ID_AES,key,256);
 if(!r) r=mbedtls_gcm_auth_decrypt(&g,cipherLen,nonce,nonceLen,header,headerLen,tag,tagLen,cipher,plain.data());
 mbedtls_gcm_free(&g); secureZero(key,sizeof(key)); if(r) secureClear(plain); return r==0;
}

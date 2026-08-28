#include "crypto_service.h"
#include <mbedtls/gcm.h>
#include <mbedtls/md.h>
#include <mbedtls/pkcs5.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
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
bool CryptoService::encrypt(const uint8_t* pass,size_t passLen,const uint8_t* header,size_t headerLen,const uint8_t* salt,size_t saltLen,uint32_t iterations,const uint8_t* nonce,size_t nonceLen,const uint8_t* plain,size_t plainLen,std::vector<uint8_t>& cipher,uint8_t* tag,size_t tagLen)const{
 uint8_t key[32]={};mbedtls_md_context_t md;mbedtls_md_init(&md);const auto* info=mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);int r=info?mbedtls_md_setup(&md,info,1):-1;if(!r)r=mbedtls_pkcs5_pbkdf2_hmac(&md,pass,passLen,salt,saltLen,iterations,sizeof(key),key);mbedtls_md_free(&md);if(r){secureZero(key,sizeof(key));return false;}
 cipher.assign(plainLen,0);mbedtls_gcm_context g;mbedtls_gcm_init(&g);r=mbedtls_gcm_setkey(&g,MBEDTLS_CIPHER_ID_AES,key,256);if(!r)r=mbedtls_gcm_crypt_and_tag(&g,MBEDTLS_GCM_ENCRYPT,plainLen,nonce,nonceLen,header,headerLen,plain,cipher.data(),tagLen,tag);mbedtls_gcm_free(&g);secureZero(key,sizeof(key));if(r){secureClear(cipher);secureZero(tag,tagLen);}return r==0;
}
bool CryptoService::randomBytes(uint8_t* output,size_t length)const{
 mbedtls_entropy_context entropy;mbedtls_ctr_drbg_context drbg;mbedtls_entropy_init(&entropy);mbedtls_ctr_drbg_init(&drbg);const uint8_t personal[]={'C','r','e','d','K','e','y'};int r=mbedtls_ctr_drbg_seed(&drbg,mbedtls_entropy_func,&entropy,personal,sizeof(personal));if(!r)r=mbedtls_ctr_drbg_random(&drbg,output,length);mbedtls_ctr_drbg_free(&drbg);mbedtls_entropy_free(&entropy);if(r)secureZero(output,length);return r==0;
}

#include "vault.h"
#include <LittleFS.h>
#include <Preferences.h>
#include <cstring>
#include <vector>
#include "secure_memory.h"
namespace {
constexpr char kPath[]="/credkey.vault"; constexpr size_t kHeader=44,kTag=16,kMax=4096;
constexpr char kTempPath[]="/credkey.vault.tmp";constexpr char kBackupPath[]="/credkey.vault.bak";constexpr uint32_t kNewIterations=200000;
constexpr uint8_t kLegacyVersion=1;
constexpr uint8_t kPassphraseVersion=2;
// Pre-encrypted fake/test seed vault; demo PIN 123456. Neither its plaintext PIN
// nor plaintext credential records are present in the firmware image.
const uint8_t kDemo[]={
0x43,0x4b,0x56,0x32,0x01,0x01,0x2c,0x00,0x50,0xc3,0x00,0x00,0xc0,0xc1,0x5a,0x9a,0xeb,0xbc,0xd6,0xf0,0x8e,0x54,0x0a,0xad,0x57,0x43,0x69,0x7a,0x62,0x3d,0x10,0x6d,0x4c,0xb2,0xac,0x47,0x01,0xc1,0x74,0x1c,0xb0,0x00,0x00,0x00,0xb9,0xc7,0xa7,0x05,0x5e,0x6f,0xa5,0x74,0x71,0xca,0x1e,0x0e,0x77,0x02,0xd5,0xb1,0x71,0x40,0xfd,0x82,0x71,0x97,0xde,0xf3,0xb4,0x35,0xd7,0x4f,0x04,0x1f,0xdf,0x01,0x98,0x65,0xb3,0x5d,0x91,0x93,0xdf,0xfe,0xb0,0xce,0xc6,0xa0,0xaa,0xbb,0x3a,0x1b,0x5e,0xe8,0xf0,0xd8,0xf2,0x94,0x2e,0xd7,0x64,0x15,0x30,0xb4,0xb3,0x16,0x8b,0xa2,0x4f,0xfe,0x6f,0x4a,0xb4,0x9f,0x04,0xf1,0xf3,0x07,0x65,0x7d,0xcc,0xb9,0xd2,0x5d,0xb6,0x48,0xf3,0x13,0x57,0xa4,0xff,0xbb,0x56,0xa5,0x54,0xd2,0x75,0x9b,0x21,0x6d,0xd2,0x4d,0x2e,0xfb,0x52,0x81,0x44,0x89,0x1f,0x06,0xf2,0x55,0xd5,0x5a,0x8d,0x99,0x7a,0x62,0x18,0x7b,0x2b,0xf6,0x13,0x64,0x76,0xdd,0x93,0x20,0x90,0x93,0x08,0xbd,0x7b,0xdc,0x0d,0xd7,0x0b,0x17,0xb0,0x26,0xc1,0xac,0x6e,0xf4,0x90,0x76,0x25,0xe3,0xc7,0x67,0x92,0xd6,0xe5,0x6f,0x28,0x8d,0xc5,0xc1,0x89,0x26,0x46,0x32,0x85,0x96,0xb4,0x06,0x68,0x86,0xd8,0x6c,0xb4,0x12,0x67,0x09,0xa2,0x3e,0xa0,0xd1,0x51,0xc0,0x5c,0x2d,0xbf,0x35,0x3c,0x16,0x44,0x7e,0xd7,0x9e,0x98,0x60,0x08,0x48,0x28,0xf8};
uint32_t le32(const uint8_t* p){return p[0]|uint32_t(p[1])<<8|uint32_t(p[2])<<16|uint32_t(p[3])<<24;}
}
VaultStatus Vault::begin(){
 Preferences preferences;
 if(!preferences.begin("credkey",false))return VaultStatus::StorageError;
 const bool previouslyInitialized=preferences.getBool("fs_init",false);
 if(!LittleFS.begin(false)){
  if(previouslyInitialized||!LittleFS.format()||!LittleFS.begin(false)){preferences.end();return VaultStatus::StorageError;}
 }
 preferences.putBool("fs_init",true);preferences.end();
 if(!LittleFS.exists(kPath)){
  if(!provision())return VaultStatus::Missing;
 }
 File vault=LittleFS.open(kPath,FILE_READ);
 uint8_t prefix[5]={};
 if(!vault||vault.size()<kHeader+kTag||vault.read(prefix,sizeof(prefix))!=sizeof(prefix)){
  if(vault)vault.close();
  return VaultStatus::Malformed;
 }
 vault.close();
 if(memcmp(prefix,"CKV2",4)!=0)return VaultStatus::Malformed;
 if(prefix[4]!=kLegacyVersion&&prefix[4]!=kPassphraseVersion)return VaultStatus::Unsupported;
 needsSetup_=prefix[4]==kLegacyVersion;
 return VaultStatus::Ready;
}
bool Vault::provision(){File f=LittleFS.open(kPath,FILE_WRITE);if(!f)return false;bool ok=f.write(kDemo,sizeof(kDemo))==sizeof(kDemo);f.close();if(!ok)LittleFS.remove(kPath);return ok;}
VaultStatus Vault::unlock(const uint8_t* pin,size_t pinLen,CredentialStore& store){
 File f=LittleFS.open(kPath,FILE_READ);if(!f)return VaultStatus::Missing;size_t n=f.size();
 if(n<kHeader+kTag||n>kHeader+kMax+kTag){f.close();return VaultStatus::Malformed;}
 std::vector<uint8_t>b(n);if(f.read(b.data(),n)!=n){f.close();secureClear(b);return VaultStatus::StorageError;}f.close();
 if(memcmp(b.data(),"CKV2",4)||b[6]!=kHeader||b[7]){secureClear(b);return VaultStatus::Malformed;}
 if((b[4]!=kLegacyVersion&&b[4]!=kPassphraseVersion)||b[5]!=1){secureClear(b);return VaultStatus::Unsupported;}
 uint32_t it=le32(b.data()+8),cn=le32(b.data()+40);
 if(it<10000||it>1000000||!cn||cn>kMax||cn!=n-kHeader-kTag){secureClear(b);return VaultStatus::Malformed;}
 std::vector<uint8_t>p;bool ok=crypto_.decrypt(pin,pinLen,b.data(),kHeader,b.data()+12,16,it,b.data()+28,12,b.data()+kHeader,cn,b.data()+kHeader+cn,kTag,p);secureClear(b);
 if(!ok)return VaultStatus::AuthenticationFailed;
 bool parsed=store.load(p.data(),p.size());
 secureClear(p);
 return parsed?VaultStatus::Ready:VaultStatus::Malformed;
}
bool Vault::needsPassphraseSetup()const{return needsSetup_;}
bool Vault::writeAtomically(const std::vector<uint8_t>& blob){
 LittleFS.remove(kTempPath);File f=LittleFS.open(kTempPath,FILE_WRITE);if(!f)return false;bool ok=f.write(blob.data(),blob.size())==blob.size();f.flush();f.close();if(!ok){LittleFS.remove(kTempPath);return false;}
 f=LittleFS.open(kTempPath,FILE_READ);if(!f||f.size()!=blob.size()){if(f)f.close();LittleFS.remove(kTempPath);return false;}std::vector<uint8_t>check(blob.size());ok=f.read(check.data(),check.size())==check.size()&&memcmp(check.data(),blob.data(),blob.size())==0;f.close();secureClear(check);if(!ok){LittleFS.remove(kTempPath);return false;}
 LittleFS.remove(kBackupPath);if(LittleFS.exists(kPath)&&!LittleFS.rename(kPath,kBackupPath)){LittleFS.remove(kTempPath);return false;}if(!LittleFS.rename(kTempPath,kPath)){if(LittleFS.exists(kBackupPath))LittleFS.rename(kBackupPath,kPath);return false;}LittleFS.remove(kBackupPath);return true;
}
VaultStatus Vault::provisionPassphrase(const uint8_t* pass,size_t passLen){
 if(!needsSetup_||passLen<12||passLen>64)return VaultStatus::Malformed;
 const uint8_t legacyPass[]={'1','2','3','4','5','6'};CredentialStore unused;std::vector<uint8_t>legacyBlob;
 File f=LittleFS.open(kPath,FILE_READ);if(!f)return VaultStatus::Missing;size_t n=f.size();legacyBlob.resize(n);if(n<kHeader+kTag||f.read(legacyBlob.data(),n)!=n){f.close();secureClear(legacyBlob);return VaultStatus::StorageError;}f.close();
 if(memcmp(legacyBlob.data(),"CKV2",4)!=0||legacyBlob[4]!=kLegacyVersion||legacyBlob[5]!=1||legacyBlob[6]!=kHeader||legacyBlob[7]!=0){secureClear(legacyBlob);return VaultStatus::Malformed;}uint32_t legacyIterations=le32(legacyBlob.data()+8),cipherLength=le32(legacyBlob.data()+40);if(cipherLength>kMax||cipherLength!=n-kHeader-kTag){secureClear(legacyBlob);return VaultStatus::Malformed;}
 std::vector<uint8_t>plain;if(!crypto_.decrypt(legacyPass,sizeof(legacyPass),legacyBlob.data(),kHeader,legacyBlob.data()+12,16,legacyIterations,legacyBlob.data()+28,12,legacyBlob.data()+kHeader,cipherLength,legacyBlob.data()+kHeader+cipherLength,kTag,plain)){secureClear(legacyBlob);return VaultStatus::AuthenticationFailed;}secureClear(legacyBlob);
 std::vector<uint8_t>header(kHeader,0);memcpy(header.data(),"CKV2",4);header[4]=kPassphraseVersion;header[5]=1;header[6]=kHeader;header[8]=kNewIterations&0xff;header[9]=(kNewIterations>>8)&0xff;header[10]=(kNewIterations>>16)&0xff;header[11]=(kNewIterations>>24)&0xff;uint32_t length=plain.size();header[40]=length&0xff;header[41]=(length>>8)&0xff;header[42]=(length>>16)&0xff;header[43]=(length>>24)&0xff;
 if(!crypto_.randomBytes(header.data()+12,16)||!crypto_.randomBytes(header.data()+28,12)){secureClear(plain);secureClear(header);return VaultStatus::StorageError;}
 std::vector<uint8_t>cipher;uint8_t tag[kTag]={};bool encrypted=crypto_.encrypt(pass,passLen,header.data(),header.size(),header.data()+12,16,kNewIterations,header.data()+28,12,plain.data(),plain.size(),cipher,tag,sizeof(tag));secureClear(plain);if(!encrypted){secureClear(header);return VaultStatus::StorageError;}
 std::vector<uint8_t>blob;blob.reserve(header.size()+cipher.size()+sizeof(tag));blob.insert(blob.end(),header.begin(),header.end());blob.insert(blob.end(),cipher.begin(),cipher.end());blob.insert(blob.end(),tag,tag+sizeof(tag));secureClear(header);secureClear(cipher);secureZero(tag,sizeof(tag));bool written=writeAtomically(blob);secureClear(blob);if(!written)return VaultStatus::StorageError;
 needsSetup_=false;return VaultStatus::Ready;
}
#ifdef CREDKEY_DEBUG
VaultDebugInfo Vault::debugInfo()const{
 VaultDebugInfo info;info.exists=LittleFS.exists(kPath);if(!info.exists)return info;
 File f=LittleFS.open(kPath,FILE_READ);if(!f)return info;info.size=f.size();uint8_t header[kHeader]={};
 if(info.size>=kHeader&&f.read(header,kHeader)==kHeader&&memcmp(header,"CKV2",4)==0&&header[6]==kHeader&&header[7]==0){info.headerReadable=true;info.version=header[4];info.iterations=le32(header+8);}f.close();return info;
}
VaultCorruptResult Vault::corruptByteForDebug(size_t offset){
 if(!LittleFS.exists(kPath))return VaultCorruptResult::Missing;
 File f=LittleFS.open(kPath,"r+");if(!f)return VaultCorruptResult::IoError;
 const size_t size=f.size();if(offset>=size){f.close();return VaultCorruptResult::InvalidOffset;}
 if(!f.seek(offset,SeekSet)){f.close();return VaultCorruptResult::IoError;}
 int value=f.read();if(value<0||!f.seek(offset,SeekSet)){f.close();return VaultCorruptResult::IoError;}
 const uint8_t changed=static_cast<uint8_t>(value)^0x01;
 if(f.write(&changed,1)!=1){f.close();return VaultCorruptResult::IoError;}f.flush();f.close();return VaultCorruptResult::Ok;
}
#endif

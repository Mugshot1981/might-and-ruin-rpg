#pragma once
#include <SD.h>
#include <stdint.h>
#include <stddef.h>
#include <string>
namespace rpg {
enum class SdError {Ok,Unavailable,Invalid,NotFound,Exists,Busy,Io,NoSpace,Offset,Integrity,Recovery};
struct SdEntry {std::string name;bool directory=false;uint64_t size=0;};
struct SdListing {uint32_t next=0;bool more=false;uint64_t capacity=0,used=0;};
constexpr size_t SD_CHUNK_BYTES=4096;
bool sdPath(const char* raw,std::string& path);
bool sdName(const char* raw);
uint32_t sdCrc32(uint32_t state,const uint8_t* bytes,size_t length);
class SdService {
 public:
  bool begin();
  bool ready() const {return ready_;}
  bool busy() const {return active_;}
  void tick(uint32_t now);
  SdError list(const char* path,uint32_t skip,SdListing& result,void* context,bool (*visit)(void*,const SdEntry&));
  SdError mkdir(const char* parent,const char* name);
  File openRead(const char* raw);
  SdError beginUpload(const char* parent,const char* name,uint32_t size,uint8_t owner,uint32_t token,uint32_t now);
  SdError writeChunk(uint8_t owner,uint32_t token,uint32_t offset,const uint8_t* bytes,size_t length,uint32_t now);
  SdError finishUpload(uint8_t owner,uint32_t token,uint32_t crc);
  SdError cancelUpload(uint8_t owner,uint32_t token);
  uint32_t received() const {return received_;}
 private:
  bool ready_=false,active_=false;
  uint8_t owner_=0;
  uint32_t token_=0,expected_=0,received_=0,crc_=0xffffffff,touched_=0;
  File writing_;
  std::string target_;
  void discard();
  bool recover();
};
SdService& sdService();
}

#include "sd_service.h"
#include <SPI.h>
#include <cstring>

namespace rpg {
namespace {
SPIClass sdBus(FSPI);
const char* const partPath="/rpg/.mr-part";
const char* const backupPath="/rpg/.mr-backup";
const char* const journalPath="/rpg/.mr-target";
constexpr size_t pathLimit=192;
constexpr uint32_t uploadTimeout=60000;
bool directory(const std::string& path){File file=SD.open(path.c_str(),FILE_READ);return file&&file.isDirectory();}
bool removeIfPresent(const char* path){return !SD.exists(path)||SD.remove(path);}
bool childPath(const char* parent,const char* name,std::string& result){
  std::string root;
  if(!sdPath(parent,root)||!sdName(name))return false;
  result=root+"/"+name;return result.size()<=pathLimit;
}
}
bool sdName(const char* raw){
  if(!raw)return false;
  const size_t n=std::strlen(raw);
  if(!n||n>80||raw[0]=='.'||raw[n-1]==' '||raw[n-1]=='.')return false;
  for(size_t i=0;i<n;++i){const unsigned char c=raw[i];
    if(c<32||c==127||std::strchr("\\/:*?\"<>|%~",c))return false;
  }
  return true;
}
bool sdPath(const char* raw,std::string& path){
  path.clear();if(!raw)return false;
  std::string p(raw);if(p.size()>pathLimit)return false;
  if(p=="/rpg"||p=="/rpg/"){path="/rpg";return true;}
  if(p.compare(0,5,"/rpg/")!=0||p.back()=='/')return false;
  size_t from=5;
  while(from<p.size()){
    const size_t end=p.find('/',from);
    const std::string name=p.substr(from,end==std::string::npos?p.size()-from:end-from);
    if(!sdName(name.c_str()))return false;
    if(end==std::string::npos)break;
    from=end+1;
  }
  path=p;return true;
}
uint32_t sdCrc32(uint32_t state,const uint8_t* bytes,size_t length){
  for(size_t i=0;i<length;++i){state^=bytes[i];for(uint8_t bit=0;bit<8;++bit)state=(state>>1)^(0xedb88320u&(0u-(state&1u)));}
  return state;
}
bool SdService::begin(){
  if(active_)discard();
  ready_=false;sdBus.begin(12,13,11,10);
  if(!SD.begin(10,sdBus,4000000)||SD.cardType()==CARD_NONE)return false;
  if(!SD.exists("/rpg")&&!SD.mkdir("/rpg"))return false;
  if(!directory("/rpg")||!recover())return false;
  if(!SD.exists("/rpg/images")&&!SD.mkdir("/rpg/images"))return false;
  ready_=directory("/rpg/images");return ready_;
}
void SdService::discard(){
  writing_.close();removeIfPresent(partPath);active_=false;owner_=0;token_=0;target_.clear();
}
void SdService::tick(uint32_t now){if(active_&&uint32_t(now-touched_)>=uploadTimeout)discard();}
bool SdService::recover(){
  if(SD.exists(journalPath)){
    File journal=SD.open(journalPath,FILE_READ);
    if(!journal||journal.isDirectory()||!journal.size()||journal.size()>pathLimit)return false;
    std::string target;target.resize(size_t(journal.size()));
    const size_t read=journal.read(reinterpret_cast<uint8_t*>(&target[0]),target.size());journal.close();
    std::string checked;
    if(read!=target.size()||target.find('\0')!=std::string::npos||!sdPath(target.c_str(),checked)||checked=="/rpg")return false;
    if(SD.exists(backupPath)){
      if(SD.exists(checked.c_str())){if(!removeIfPresent(backupPath))return false;}
      else if(!SD.rename(backupPath,checked.c_str()))return false;
    }
    if(!removeIfPresent(partPath)||!removeIfPresent(journalPath))return false;
  }else{
    // An orphaned backup is evidence of an inconsistent journal: preserve it.
    if(SD.exists(backupPath))return false;
    if(!removeIfPresent(partPath))return false;
  }
  return true;
}
SdError SdService::list(const char* raw,uint32_t skip,SdListing& result,void* context,bool (*visit)(void*,const SdEntry&)){
  if(!ready_)return SdError::Unavailable;
  std::string path;if(!sdPath(raw,path))return SdError::Invalid;
  File dir=SD.open(path.c_str(),FILE_READ);if(!dir||!dir.isDirectory())return SdError::NotFound;
  result=SdListing();result.capacity=SD.totalBytes();result.used=SD.usedBytes();uint32_t index=0,shown=0;
  while(true){
    File file=dir.openNextFile();if(!file)break;
    std::string name=file.name();const size_t slash=name.find_last_of('/');if(slash!=std::string::npos)name=name.substr(slash+1);
    if(!sdName(name.c_str())){file.close();continue;}
    if(index++<skip){file.close();continue;}
    if(shown>=50){file.close();result.more=true;break;}
    SdEntry entry;entry.name=name;entry.directory=file.isDirectory();entry.size=file.size();file.close();
    ++shown;if(visit&&!visit(context,entry))break;
  }
  result.next=skip+shown;dir.close();return SdError::Ok;
}
SdError SdService::mkdir(const char* parent,const char* name){
  if(!ready_)return SdError::Unavailable;
  if(active_)return SdError::Busy;
  std::string path;if(!childPath(parent,name,path))return SdError::Invalid;
  std::string root;if(!sdPath(parent,root)||!directory(root))return SdError::NotFound;
  if(SD.exists(path.c_str()))return SdError::Exists;
  return SD.mkdir(path.c_str())?SdError::Ok:SdError::Io;
}
File SdService::openRead(const char* raw){
  std::string path;if(!ready_||!sdPath(raw,path))return File();
  File file=SD.open(path.c_str(),FILE_READ);if(file&&file.isDirectory())file.close();return file;
}
SdError SdService::beginUpload(const char* parent,const char* name,uint32_t size,uint8_t owner,uint32_t token,uint32_t now){
  if(!ready_)return SdError::Unavailable;
  if(active_)return SdError::Busy;
  std::string path;if(!owner||!token||!childPath(parent,name,path))return SdError::Invalid;
  std::string root;sdPath(parent,root);if(!directory(root))return SdError::NotFound;
  if(directory(path))return SdError::Exists;
  if(!recover()){ready_=false;return SdError::Recovery;}
  const uint64_t capacity=SD.totalBytes(),used=SD.usedBytes();
  if(capacity<=used||uint64_t(size)+4096>capacity-used)return SdError::NoSpace;
  writing_=SD.open(partPath,FILE_WRITE);if(!writing_)return SdError::Io;
  active_=true;owner_=owner;token_=token;expected_=size;received_=0;crc_=0xffffffff;touched_=now;target_=path;
  return SdError::Ok;
}
SdError SdService::writeChunk(uint8_t owner,uint32_t token,uint32_t offset,const uint8_t* bytes,size_t length,uint32_t now){
  if(!ready_)return SdError::Unavailable;
  if(!active_||owner!=owner_||token!=token_)return SdError::Invalid;
  if(offset!=received_)return SdError::Offset;
  if(!bytes||!length||length>SD_CHUNK_BYTES||length>expected_-received_)return SdError::Invalid;
  if(writing_.write(bytes,length)!=length){discard();return SdError::Io;}
  crc_=sdCrc32(crc_,bytes,length);received_+=uint32_t(length);touched_=now;return SdError::Ok;
}
SdError SdService::finishUpload(uint8_t owner,uint32_t token,uint32_t crc){
  if(!ready_)return SdError::Unavailable;
  if(!active_||owner!=owner_||token!=token_)return SdError::Invalid;
  if(received_!=expected_||(crc_^0xffffffff)!=crc){discard();return SdError::Integrity;}
  writing_.flush();writing_.close();
  File check=SD.open(partPath,FILE_READ);const bool complete=check&&check.size()==expected_;check.close();
  if(!complete){discard();return SdError::Io;}
  File journal=SD.open(journalPath,FILE_WRITE);
  const bool recorded=journal&&journal.write(reinterpret_cast<const uint8_t*>(target_.data()),target_.size())==target_.size();journal.flush();journal.close();
  if(!recorded){removeIfPresent(journalPath);discard();return SdError::Io;}
  const bool existing=SD.exists(target_.c_str());
  if(existing&&!SD.rename(target_.c_str(),backupPath)){
    removeIfPresent(journalPath);discard();return SdError::Io;
  }
  if(!SD.rename(partPath,target_.c_str())){
    active_=false;owner_=0;token_=0;target_.clear();
    if(!recover()){ready_=false;return SdError::Recovery;}
    return SdError::Io;
  }
  active_=false;owner_=0;token_=0;target_.clear();
  if(!removeIfPresent(backupPath)||!removeIfPresent(journalPath)){ready_=false;return SdError::Recovery;}
  return SdError::Ok;
}
SdError SdService::cancelUpload(uint8_t owner,uint32_t token){
  if(!active_||owner!=owner_||token!=token_)return SdError::Invalid;
  discard();return SdError::Ok;
}
SdService& sdService(){static SdService s;return s;}
}

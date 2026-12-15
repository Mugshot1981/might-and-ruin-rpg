#pragma once
#include "SPI.h"
#include <map>
#include <memory>
#include <string>
#include <vector>
#include <cstring>
#include <algorithm>
#define FILE_READ "r"
#define FILE_WRITE "w"
#define CARD_NONE 0
namespace fake_sd {
struct Node {bool dir=false;std::string bytes;};
struct Disk {std::map<std::string,std::shared_ptr<Node>> nodes;bool present=true,failRead=false,failWrite=false,failRename=false;uint64_t capacity=1024ull*1024*1024;int renameCalls=0,failRenameAt=0;};
inline Disk& disk(){static Disk d;return d;}
}
class File {
 public:
  File(){} explicit File(const std::string& path):path_(path){auto& d=fake_sd::disk();auto i=d.nodes.find(path);if(i!=d.nodes.end())node_=i->second;}
  explicit operator bool() const{return !!node_;}
  bool isDirectory() const{return node_&&node_->dir;}
  const char* name() const {auto at=path_.find_last_of('/');return path_.c_str()+(at==std::string::npos?0:at+1);}
  uint64_t size() const{return node_?node_->bytes.size():0;}
  size_t write(const uint8_t* p,size_t n){if(!node_||node_->dir||fake_sd::disk().failWrite)return 0;node_->bytes.append(reinterpret_cast<const char*>(p),n);return n;}
  size_t read(uint8_t* p,size_t n){if(!node_||node_->dir||fake_sd::disk().failRead)return 0;n=std::min(n,node_->bytes.size()-offset_);std::memcpy(p,node_->bytes.data()+offset_,n);offset_+=n;return n;}
  int read(){uint8_t b=0;return read(&b,1)?b:-1;}
  int available() const{return node_?int(node_->bytes.size()-offset_):0;}
  bool seek(uint32_t pos){if(!node_||pos>node_->bytes.size())return false;offset_=pos;return true;}
  void flush(){} void close(){node_.reset();}
  File openNextFile(){
    if(!isDirectory())return File();
    std::vector<std::string> paths;const auto prefix=path_+"/";
    for(const auto& row:fake_sd::disk().nodes)if(row.first.compare(0,prefix.size(),prefix)==0&&row.first.find('/',prefix.size())==std::string::npos)paths.push_back(row.first);
    return index_<paths.size()?File(paths[index_++]):File();
  }
 private:std::string path_;std::shared_ptr<fake_sd::Node> node_;size_t offset_=0,index_=0;
};
class FakeSD {
 public:
  bool begin(int,SPIClass&,uint32_t){return fake_sd::disk().present;}
  int cardType(){return fake_sd::disk().present?1:CARD_NONE;}
  bool exists(const char* p){return fake_sd::disk().nodes.count(p);}
  File open(const char* p,const char* mode=FILE_READ){
    if(!fake_sd::disk().present)return File();
    if(mode[0]=='w'&&!exists(p)){auto n=std::make_shared<fake_sd::Node>();fake_sd::disk().nodes[p]=n;}
    return File(p);
  }
  bool mkdir(const char* p){if(exists(p))return false;auto n=std::make_shared<fake_sd::Node>();n->dir=true;fake_sd::disk().nodes[p]=n;return true;}
  bool remove(const char* p){return fake_sd::disk().nodes.erase(p);}
  bool rename(const char* a,const char* b){if(++fake_sd::disk().renameCalls==fake_sd::disk().failRenameAt||fake_sd::disk().failRename||!exists(a)||exists(b))return false;fake_sd::disk().nodes[b]=fake_sd::disk().nodes[a];fake_sd::disk().nodes.erase(a);return true;}
  uint64_t totalBytes(){return fake_sd::disk().capacity;}
  uint64_t usedBytes(){uint64_t n=0;for(auto& r:fake_sd::disk().nodes)n+=r.second->bytes.size();return n;}
};
extern FakeSD SD;

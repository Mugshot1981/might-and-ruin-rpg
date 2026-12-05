#pragma once
#include <string>
#include <map>
#include <vector>
#include <cstring>
#include <algorithm>
#include <stdint.h>

namespace fake_nvs {
struct Storage {
  std::map<std::string,std::vector<unsigned char>> keys;
  std::vector<bool> readOnly;
  std::vector<std::string> namespaces;
  bool exists = true;
  bool shortRead = false;
};
inline Storage& state() { static Storage value; return value; }
template<class T> void put(const std::string& key,const T& value) {
  const unsigned char* p=reinterpret_cast<const unsigned char*>(&value);
  state().keys[key]=std::vector<unsigned char>(p,p+sizeof(value));
}
}
class Preferences {
 public:
  bool begin(const char* name,bool readOnly=false) {
    fake_nvs::state().readOnly.push_back(readOnly);
    fake_nvs::state().namespaces.push_back(name);
    return fake_nvs::state().exists;
  }
  void end() {}
  size_t getBytesLength(const char* key) {
    return fake_nvs::state().keys[key].size();
  }
  size_t getBytes(const char* key,void* out,size_t count) {
    auto& value=fake_nvs::state().keys[key];
    size_t n=std::min(count,value.size());
    if (fake_nvs::state().shortRead && n) --n;
    std::memcpy(out,value.data(),n); return n;
  }
  uint32_t getUInt(const char* key,uint32_t fallback=0) {
    auto& value=fake_nvs::state().keys[key]; uint32_t result=fallback;
    if(value.size()==sizeof(result)) std::memcpy(&result,value.data(),sizeof(result));
    return result;
  }
  bool getBool(const char* key,bool fallback=false) {
    auto& value=fake_nvs::state().keys[key];
    return value.size()==1 ? value[0]!=0 : fallback;
  }
};

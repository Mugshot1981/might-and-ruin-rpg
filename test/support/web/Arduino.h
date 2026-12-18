#pragma once
#include "../Arduino.h"
#include <algorithm>
#include <string>
#include <type_traits>

// Test-only allocation pressure, shared across translation units. Like ESP32
// String::concat, failed growth leaves the existing text intact.
inline size_t& testStringLimit(){static size_t value=0;return value;}
inline size_t& testStringPeak(){static size_t value=0;return value;}
inline size_t& testStringFailures(){static size_t value=0;return value;}

class String {
 public:
  String() {}
  String(const char* value):value_(value?value:"") {}
  String(const std::string& value):value_(value) {}
  String(char value):value_(1,value) {}
  template<class T,typename std::enable_if<std::is_integral<T>::value,int>::type=0>
  String(T value):value_(std::to_string(value)) {}
  const char* c_str() const { return value_.c_str(); }
  size_t length() const { return value_.size(); }
  char operator[](size_t i) const { return value_[i]; }
  bool reserve(size_t count) {
    if(testStringLimit()&&count>testStringLimit()){++testStringFailures();return false;}
    value_.reserve(count);return true;
  }
  String& operator+=(const String& value) {return append(value.value_);}
  String& operator+=(const char* value) {return append(value);}
  String& operator+=(char value) {return append(std::string(1,value));}
  bool operator==(const char* value) const {return value_==value;}
  bool operator!=(const char* value) const {return value_!=value;}
  bool operator==(const String& value) const {return value_==value.value_;}
  bool operator!=(const String& value) const {return value_!=value.value_;}
 private:
  String& append(const std::string& value){
    if(testStringLimit()&&value_.size()+value.size()>testStringLimit()){++testStringFailures();return *this;}
    value_+=value;testStringPeak()=std::max(testStringPeak(),value_.size());return *this;
  }
  std::string value_;
};
struct FakeSerial {
  template<class T> void print(const T&) {}
  template<class T> void println(const T&) {}
  void println() {}
};
extern FakeSerial Serial;
inline uint32_t& testClock() {static uint32_t value=1000;return value;}
inline uint32_t millis() {return testClock();}

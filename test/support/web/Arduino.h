#pragma once
#include "../Arduino.h"
#include <string>
#include <type_traits>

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
  void reserve(size_t count) { value_.reserve(count); }
  String& operator+=(const String& value) {value_+=value.value_;return *this;}
  String& operator+=(const char* value) {value_+=value;return *this;}
  String& operator+=(char value) {value_+=value;return *this;}
  bool operator==(const char* value) const {return value_==value;}
  bool operator!=(const char* value) const {return value_!=value;}
  bool operator==(const String& value) const {return value_==value.value_;}
  bool operator!=(const String& value) const {return value_!=value.value_;}
 private:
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

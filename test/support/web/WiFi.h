#pragma once
#include "Arduino.h"
constexpr int WIFI_AP=1;
struct FakeWiFi {
  void mode(int) {}
  bool softAP(const char*,const char*,int,bool,int) {return true;}
  String softAPIP() const {return String("192.168.4.1");}
};
extern FakeWiFi WiFi;

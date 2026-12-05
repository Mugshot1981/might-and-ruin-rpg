#pragma once
#include <stdint.h>

// Host double for the LED hardware; recognition remains real.
struct CRGB {
  uint8_t r, g, b;
  CRGB(uint8_t red=0,uint8_t green=0,uint8_t blue=0)
      : r(red),g(green),b(blue) {}
  static const CRGB Black;
  static const CRGB White;
};
inline void fill_solid(CRGB* pixels,int count,const CRGB& color) {
  for(int i=0;i<count;++i) pixels[i]=color;
}

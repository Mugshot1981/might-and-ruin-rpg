#pragma once
#include <stddef.h>
#include <stdint.h>
namespace rpg {
constexpr size_t AUDIO_BLOCK_FRAMES=128;
struct AudioVolumes {uint8_t ambience=25,effects=75;uint32_t revision=1;};
// PCM-only DSP: no SD, I2S, clocks or game rules.
class AudioMixer {
 public:
  void levels(uint8_t ambience,uint8_t effects);
  void render(const int16_t* ambience,const int16_t* first,const int16_t* second,
              int16_t* stereo,size_t frames,bool background,bool foreground);
  bool fading() const {return fade_>0;}
 private:
  int32_t ambience_=8192,effects_=24576,ambienceTarget_=8192,effectsTarget_=24576;
  int32_t fade_=0,duck_=32768,limiter_=32768;
};
}

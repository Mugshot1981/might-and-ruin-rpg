#include "audio_mixer.h"
#include <algorithm>
#include <cstdlib>
namespace rpg {
namespace {
int32_t approach(int32_t value,int32_t target,int32_t step){return value<target?std::min(target,value+step):std::max(target,value-step);}
}
void AudioMixer::levels(uint8_t ambience,uint8_t effects){ambienceTarget_=std::min<int32_t>(100,ambience)*32768/100;effectsTarget_=std::min<int32_t>(100,effects)*32768/100;}
void AudioMixer::render(const int16_t* ambience,const int16_t* first,const int16_t* second,int16_t* stereo,size_t frames,bool background,bool foreground){
  frames=std::min(frames,AUDIO_BLOCK_FRAMES);int32_t mixed[AUDIO_BLOCK_FRAMES];int32_t peak=1;
  for(size_t n=0;n<frames;++n){
    ambience_=approach(ambience_,ambienceTarget_,64);effects_=approach(effects_,effectsTarget_,64);
    fade_=approach(fade_,background?32768:0,3);
    const int32_t duckTarget=foreground&&effectsTarget_?16384:32768;
    duck_=approach(duck_,duckTarget,duckTarget<duck_?128:4);
    const int32_t bgGain=int32_t((int64_t(ambience_)*fade_/32768)*duck_/32768);
    const int32_t bg=ambience?int32_t(ambience[n])*bgGain/32768:0;
    const int32_t fx=(first?int32_t(first[n]):0)+(second?int32_t(second[n]):0);
    mixed[n]=bg+fx*effects_/32768;peak=std::max(peak,std::abs(mixed[n]));
  }
  // Block lookahead leaves headroom without wrapping or hard-clipping summed PCM.
  const int32_t allowed=peak>30000?int32_t(int64_t(30000)*32768/peak):32768;
  limiter_=std::min(allowed,limiter_+256);
  for(size_t n=0;n<frames;++n){const int16_t sample=int16_t(int64_t(mixed[n])*limiter_/32768);stereo[n*2]=stereo[n*2+1]=sample;}
}
}

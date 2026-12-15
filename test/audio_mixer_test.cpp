#include "audio_mixer.h"
#include <cassert>
#include <iostream>
#include <algorithm>
using namespace rpg;
int main(){
 int16_t bg[AUDIO_BLOCK_FRAMES],a[AUDIO_BLOCK_FRAMES],b[AUDIO_BLOCK_FRAMES],out[AUDIO_BLOCK_FRAMES*2];
 std::fill(bg,bg+AUDIO_BLOCK_FRAMES,int16_t(1000));std::fill(a,a+AUDIO_BLOCK_FRAMES,int16_t(10000));std::fill(b,b+AUDIO_BLOCK_FRAMES,int16_t(-3000));
 AudioMixer m;m.levels(100,100);
 for(int n=0;n<150;++n)m.render(bg,a,b,out,AUDIO_BLOCK_FRAMES,true,false);
 assert(out[254]==8000&&out[255]==8000);
 m.levels(0,100);for(int n=0;n<10;++n)m.render(bg,a,b,out,AUDIO_BLOCK_FRAMES,true,false);assert(out[254]==7000);
 m.levels(100,0);for(int n=0;n<150;++n)m.render(bg,a,b,out,AUDIO_BLOCK_FRAMES,true,true);assert(out[254]==1000);
 m.levels(100,100);for(int n=0;n<150;++n)m.render(bg,nullptr,nullptr,out,AUDIO_BLOCK_FRAMES,true,true);assert(out[254]==500);
 for(int n=0;n<150;++n){m.render(bg,nullptr,nullptr,out,AUDIO_BLOCK_FRAMES,true,false);}assert(out[254]==1000);
 for(int n=0;n<150;++n){m.render(bg,a,b,out,AUDIO_BLOCK_FRAMES,false,false);}assert(!m.fading()&&out[254]==7000);
 std::fill(bg,bg+AUDIO_BLOCK_FRAMES,int16_t(32767));std::fill(a,a+AUDIO_BLOCK_FRAMES,int16_t(32767));std::fill(b,b+AUDIO_BLOCK_FRAMES,int16_t(32767));
 for(int n=0;n<150;++n){m.render(bg,a,b,out,AUDIO_BLOCK_FRAMES,true,false);for(int sample:out)assert(sample>=0&&sample<=30000);}
 m.levels(0,0);for(int n=0;n<150;++n)m.render(bg,a,b,out,AUDIO_BLOCK_FRAMES,true,false);for(int sample:out)assert(sample==0);
 std::cout<<"Mixer DSP: summed voices, independent mute, duck/recovery, fade and overload headroom passed\n";
}

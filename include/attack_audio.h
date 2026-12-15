#pragma once
#include <stdint.h>
#include <stddef.h>
namespace rpg {
constexpr uint8_t AUDIO_STREAMS=3;
struct AttackClip {const int16_t* prefix=nullptr;const char* path=nullptr;size_t frames=0;uint32_t dataOffset=0;size_t prefixFrames=0,crossfadeFrames=0;};
// Catalog/prefix loading and bounded SD reads stay on the main thread.
uint8_t loadAttackSounds();
uint8_t attackSoundCount();
const AttackClip* attackClip(bool faultline,uint8_t variant,bool breach=false);
const AttackClip* ambienceClip();
uint32_t prepareAudioStream(uint8_t slot,const AttackClip& clip,bool loop=false);
void cancelAudioStream(uint8_t slot);
void updateAttackAudio();
size_t readAudioSamples(uint8_t slot,uint32_t stream,int16_t* out,size_t frames);
bool audioStreamFinished(uint8_t slot,uint32_t stream);
uint32_t ambienceLoopCount();
uint32_t audioReadErrors();
}

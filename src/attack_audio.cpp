#include "attack_audio.h"
#include "audio_test.h"
#include "sd_service.h"
#include <Arduino.h>
#include <algorithm>
#include <cstdlib>
#include <cstring>
namespace rpg {
namespace {
constexpr size_t PREFIX=2048,CAPACITY=4096,LOOP_BLEND=5512;
const char* const paths[]={"/rpg/audio/sword_attack1.wav","/rpg/audio/sword_attack2.wav","/rpg/audio/sword_attack3.wav","/rpg/audio/sword_attack4.wav","/rpg/audio/sword_attack5.wav","/rpg/audio/faultline1.wav","/rpg/audio/dungeon_ambience_01.wav","/rpg/audio/breach1.wav"};
const char* const dungeonPaths[]={"/rpg/audio/room1-intro.wav","/rpg/audio/room1-detected.wav","/rpg/audio/room1-guardian.wav","/rpg/audio/room1-cart.wav","/rpg/audio/battle-assault-06.wav",
 "/rpg/audio/insect_chirp_01.wav","/rpg/audio/insect_chirp_02.wav","/rpg/audio/insect_chirp_03.wav","/rpg/audio/insect_chirp_04.wav","/rpg/audio/insect_chirp_05.wav","/rpg/audio/insect_chirp_06.wav","/rpg/audio/insect_chirp_07.wav","/rpg/audio/insect_chirp_08.wav","/rpg/audio/insect_chirp_09.wav","/rpg/audio/insect_chirp_10.wav","/rpg/audio/insect_chirp_11.wav","/rpg/audio/insect_chirp_12.wav","/rpg/audio/insect_chirp_13.wav"};
const char* const dawnPaths[]={"/rpg/audio/sunlance-impact-01.wav","/rpg/audio/heal1.wav","/rpg/audio/heal2.wav","/rpg/audio/heal3.wav","/rpg/audio/dazzling-light-01.wav"};
const char* const dawnCuePaths[]={"/rpg/audio/sunlance-charge-01.wav","/rpg/audio/mending-heartbeat-01.wav","/rpg/audio/dazzling-start-01.wav","/rpg/audio/mending-heartbeat-02.wav"};
AttackClip clips[8],dungeonClips[18],dawnClips[5],dawnCues[4];uint8_t count=0;uint32_t loops=0,errors=0;
struct Stream {File file;const AttackClip* clip=nullptr;int16_t ring[CAPACITY];size_t used=0,readAt=0,writeAt=0,cursor=0;uint32_t serial=0;bool ended=true,loop=false;};
Stream streams[AUDIO_STREAMS];portMUX_TYPE streamMux=portMUX_INITIALIZER_UNLOCKED;
uint16_t le16(const uint8_t* b){return uint16_t(b[0])|(uint16_t(b[1])<<8);}
uint32_t le32(const uint8_t* b){return uint32_t(b[0])|(uint32_t(b[1])<<8)|(uint32_t(b[2])<<16)|(uint32_t(b[3])<<24);}
bool take(File& file,uint8_t* out,size_t n){return file.read(out,n)==n;}
bool skip(File& file,uint32_t n){uint8_t scratch[256];while(n){const size_t part=std::min<size_t>(n,sizeof(scratch));if(!take(file,scratch,part))return false;n-=part;}return true;}
bool readClip(File& file,AttackClip& clip,bool ambience,uint32_t maximum=4,size_t prefixSize=PREFIX){
  uint8_t head[16];if(!take(file,head,12)||std::memcmp(head,"RIFF",4)||std::memcmp(head+8,"WAVE",4))return false;
  const uint32_t riff=le32(head+4);if(riff<4||uint64_t(riff)+8!=file.size())return false;
  uint32_t left=riff-4,offset=12;bool format=false;
  while(left>=8&&offset<16384){
    if(!take(file,head,8))return false;
    const uint32_t n=le32(head+4);left-=8;offset+=8;
    if(n>left||uint64_t(n)+(n&1)>left)return false;
    const bool fmt=std::memcmp(head,"fmt ",4)==0,data=std::memcmp(head,"data",4)==0;
    if(!data&&n>16384)return false;
    if(fmt){
      if(format||n<16||!take(file,head,16))return false;
      if(le16(head)!=1||le16(head+2)!=1||le32(head+4)!=22050||le32(head+8)!=44100||le16(head+12)!=2||le16(head+14)!=16||!skip(file,n-16))return false;
      format=true;
    }else if(data){
      if(!format||!n||(n&1)||n>22050u*2*(ambience?900:maximum))return false;
      const size_t frames=n/2,fade=ambience&&frames>=8?std::min<size_t>(LOOP_BLEND,frames/4):0;
      const size_t first=std::min(frames,std::max(prefixSize,fade));
      auto* prefix=static_cast<int16_t*>(std::malloc(first*2));if(!prefix)return false;
      if(!take(file,reinterpret_cast<uint8_t*>(prefix),first*2)){std::free(prefix);return false;}
      clip.prefix=prefix;clip.frames=frames;clip.prefixFrames=first;clip.dataOffset=offset;clip.crossfadeFrames=fade;return true;
    }else if(!skip(file,n))return false;
    if((n&1)&&!skip(file,1))return false;
    left-=n+(n&1);offset+=n+(n&1);
  }
  return false;
}
void fill(uint8_t slot){
  auto& s=streams[slot];if(!s.file||!s.clip||s.ended)return;
  portENTER_CRITICAL(&streamMux);const size_t free=CAPACITY-s.used;portEXIT_CRITICAL(&streamMux);
  if(free<256)return;
  const size_t n=std::min<size_t>(std::min<size_t>(free,1024),s.clip->frames-s.cursor);
  int16_t input[1024];const size_t bytes=s.file.read(reinterpret_cast<uint8_t*>(input),n*2),got=bytes/2;
  if(s.loop&&s.clip->crossfadeFrames){
    const size_t start=s.clip->frames-s.clip->crossfadeFrames,span=s.clip->crossfadeFrames;
    for(size_t i=0;i<got;++i)if(s.cursor+i>=start){const size_t at=s.cursor+i-start;
      input[i]=int16_t((int32_t(input[i])*int32_t(span-1-at)+int32_t(s.clip->prefix[at])*int32_t(at))/int32_t(span-1));
    }
  }
  bool end=bytes!=n*2;s.cursor+=got;
  if(!end&&s.cursor==s.clip->frames){
    if(s.loop){const size_t next=s.clip->crossfadeFrames;end=!s.file.seek(s.clip->dataOffset+next*2);if(!end){s.cursor=next;++loops;}}
    else end=true;
  }
  portENTER_CRITICAL(&streamMux);
  for(size_t i=0;i<got;++i){s.ring[s.writeAt]=input[i];s.writeAt=(s.writeAt+1)%CAPACITY;}
  s.used+=got;s.ended=end;portEXIT_CRITICAL(&streamMux);
  if(bytes!=n*2){++errors;Serial.println("RPG | AUDIO_READ_ERROR");}
  if(end)s.file.close();
}
}
uint8_t loadAttackSounds(){
  if(sdService().busy())return count;
  for(uint8_t i=0;i<AUDIO_STREAMS;++i)if(audioStreamInUse(i))return count;
  for(uint8_t i=0;i<AUDIO_STREAMS;++i)cancelAudioStream(i);
  count=0;loops=errors=0;
  for(uint8_t i=0;i<8;++i){
    std::free(const_cast<int16_t*>(clips[i].prefix));clips[i]=AttackClip();File file=sdService().openRead(paths[i]);
    if(file&&readClip(file,clips[i],i==6)){clips[i].path=paths[i];if(i!=6)++count;}
    else {Serial.print("RPG | AUDIO_FILE_UNAVAILABLE=");Serial.println(paths[i]);}file.close();
  }
  for(uint8_t i=0;i<18;++i){
    std::free(const_cast<int16_t*>(dungeonClips[i].prefix));dungeonClips[i]=AttackClip();File file=sdService().openRead(dungeonPaths[i]);
    if(file&&readClip(file,dungeonClips[i],i==4,i<4?120:4,i>=5?512:PREFIX))dungeonClips[i].path=dungeonPaths[i];
    file.close();
  }
  for(uint8_t i=0;i<5;++i){
    std::free(const_cast<int16_t*>(dawnClips[i].prefix));dawnClips[i]=AttackClip();File file=sdService().openRead(dawnPaths[i]);
    if(file&&readClip(file,dawnClips[i],false,i==0?7:6,512))dawnClips[i].path=dawnPaths[i];
    file.close();
  }
  for(uint8_t i=0;i<4;++i){
    std::free(const_cast<int16_t*>(dawnCues[i].prefix));dawnCues[i]=AttackClip();File file=sdService().openRead(dawnCuePaths[i]);
    if(file&&readClip(file,dawnCues[i],false,4,512))dawnCues[i].path=dawnCuePaths[i];
    else {Serial.print("RPG | AUDIO_FILE_UNAVAILABLE=");Serial.println(dawnCuePaths[i]);}file.close();
  }
  Serial.print("RPG | ATTACK_AUDIO=");Serial.println(count);Serial.print("RPG | AMBIENCE=");Serial.println(clips[6].prefix?"OK":"UNAVAILABLE");return count;
}
uint8_t attackSoundCount(){return count;}
const AttackClip* attackClip(bool faultline,uint8_t variant,bool breach){const auto& clip=clips[breach?7:faultline?5:variant%5];return clip.prefix&&clip.frames?&clip:nullptr;}
const AttackClip* ambienceClip(){return clips[6].prefix?&clips[6]:nullptr;}
const AttackClip* narrationClip(uint8_t cue){return cue>=1&&cue<=4&&dungeonClips[cue-1].prefix?&dungeonClips[cue-1]:nullptr;}
const AttackClip* battleMusicClip(){return dungeonClips[4].prefix?&dungeonClips[4]:nullptr;}
const AttackClip* insectClip(uint8_t variant){return dungeonClips[5+variant%13].prefix?&dungeonClips[5+variant%13]:nullptr;}
const AttackClip* dawnClip(uint8_t skill,uint8_t variant){
 if(skill<12||skill>14)return nullptr;
 const uint8_t offset=skill==12?0:skill==13?1:4,count=skill==13?3:1;
 const auto& clip=dawnClips[offset+variant%count];return clip.prefix&&clip.frames?&clip:nullptr;
}
const AttackClip* dawnCueClip(uint8_t skill,uint8_t variant){if(skill<12||skill>14||variant>1||(variant&&skill!=13))return nullptr;const auto& clip=dawnCues[variant?3:skill-12];return clip.prefix&&clip.frames?&clip:nullptr;}
void cancelAudioStream(uint8_t slot){if(slot>=AUDIO_STREAMS)return;auto& s=streams[slot];if(!s.clip&&!s.file&&s.ended&&!s.used)return;s.file.close();portENTER_CRITICAL(&streamMux);if(++s.serial==0)++s.serial;s.used=s.readAt=s.writeAt=s.cursor=0;s.ended=true;s.clip=nullptr;portEXIT_CRITICAL(&streamMux);}
uint32_t prepareAudioStream(uint8_t slot,const AttackClip& clip,bool loop){
  if(slot>=AUDIO_STREAMS||sdService().busy())return 0;
  cancelAudioStream(slot);auto& s=streams[slot];const size_t first=std::min<size_t>(CAPACITY,clip.prefixFrames);
  s.file=sdService().openRead(clip.path);
  if(!s.file||!s.file.seek(clip.dataOffset+first*2)){s.file.close();Serial.print("RPG | AUDIO_FILE_UNAVAILABLE=");Serial.println(clip.path);return 0;}
  portENTER_CRITICAL(&streamMux);if(++s.serial==0)++s.serial;s.clip=&clip;s.loop=loop;s.used=first;s.writeAt=first%CAPACITY;s.cursor=first;s.ended=!loop&&first==clip.frames;std::memcpy(s.ring,clip.prefix,first*2);const uint32_t value=s.serial;portEXIT_CRITICAL(&streamMux);
  // Small loop fixtures may already include their tail in the cached prefix.
  if(loop&&first>clip.frames-clip.crossfadeFrames){
    const size_t span=clip.crossfadeFrames,start=clip.frames-span;
    for(size_t at=start;at<first&&span>1;++at){const size_t n=at-start;s.ring[at]=int16_t((int32_t(s.ring[at])*int32_t(span-1-n)+int32_t(clip.prefix[n])*int32_t(n))/int32_t(span-1));}
  }
  if(loop&&s.cursor==clip.frames){s.cursor=clip.crossfadeFrames;if(!s.file.seek(clip.dataOffset+s.cursor*2)){cancelAudioStream(slot);return 0;}++loops;}
  fill(slot);return value;
}
void updateAttackAudio(){updateEffectSequences();for(uint8_t i=0;i<AUDIO_STREAMS;++i){if(!audioStreamInUse(i)){cancelAudioStream(i);continue;}fill(i);}}
size_t readAudioSamples(uint8_t slot,uint32_t value,int16_t* out,size_t frames){
  if(slot>=AUDIO_STREAMS)return 0;
  auto& s=streams[slot];portENTER_CRITICAL(&streamMux);const size_t n=value==s.serial?std::min(s.used,frames):0;
  for(size_t i=0;i<n;++i){out[i]=s.ring[s.readAt];s.readAt=(s.readAt+1)%CAPACITY;}s.used-=n;portEXIT_CRITICAL(&streamMux);return n;
}
bool audioStreamFinished(uint8_t slot,uint32_t value){if(slot>=AUDIO_STREAMS)return true;auto& s=streams[slot];portENTER_CRITICAL(&streamMux);const bool done=value!=s.serial||(s.ended&&!s.used);portEXIT_CRITICAL(&streamMux);return done;}
uint32_t ambienceLoopCount(){return loops;}
uint32_t audioReadErrors(){return errors;}
}

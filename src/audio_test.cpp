#include "audio_test.h"
#include "attack_audio.h"
#include <Arduino.h>
#include "driver/i2s.h"
#include "freertos/task.h"
#include <algorithm>
#include <math.h>
namespace rpg {
namespace {
constexpr uint32_t RATE=22050,TONE_FRAMES=RATE/5;
bool ready=false,workerRunning=false,ambienceWanted=false,battleWanted=false;
struct Voice {uint32_t sequence=0,stream=0,played=0;uint8_t cue=0,quality=0,priority=0;bool active=false,accent=true;const AttackClip* clip=nullptr;};
Voice voices[AUDIO_STREAMS];uint32_t issued=0,underruns=0;AudioVolumes volumes;
const AttackClip* nextClips[AUDIO_STREAMS]={};uint8_t nextQuality[AUDIO_STREAMS]={};uint32_t nextSequence[AUDIO_STREAMS]={};
uint8_t narratorSlot=255,lastInsect=255;uint32_t narratorSequence=0;
uint8_t lastDawn[3]={255,255,255};
portMUX_TYPE audioMux=portMUX_INITIALIZER_UNLOCKED;
bool active(){for(const auto& v:voices)if(v.active)return true;return false;}
void finish(uint8_t slot,uint32_t sequence){portENTER_CRITICAL(&audioMux);if(voices[slot].sequence==sequence)voices[slot].active=false;portEXIT_CRITICAL(&audioMux);}
int16_t tone(uint8_t cue,uint8_t quality,uint32_t position){
  static const float frequencies[]={660,300,480,180,140,880,740,520,220,110};
  const float base=frequencies[cue<10?cue:0];
  const float edge=position<220?float(position)/220:TONE_FRAMES-position<220?float(TONE_FRAMES-position)/220:1;
  const float rise=cue?1.0f+.45f*float(position)/TONE_FRAMES+.10f*quality:1.0f;
  const float note=quality>=4?1.0f+.25f*(position/(RATE/24)):cue==5?1.0f+.25f*(position/(RATE/15)):1.0f;
  return int16_t(1000*edge*sinf(6.28318530718f*base*rise*note*position/RATE));
}
void audioTask(void*){
  uint32_t sequence[AUDIO_STREAMS]={},position[AUDIO_STREAMS]={};AudioMixer mixer;
  int16_t input[AUDIO_STREAMS][AUDIO_BLOCK_FRAMES],stereo[AUDIO_BLOCK_FRAMES*2];
  i2s_zero_dma_buffer(I2S_NUM_0);
  for(;;){
    Voice current[AUDIO_STREAMS];bool wanted;AudioVolumes levels;
    portENTER_CRITICAL(&audioMux);for(uint8_t i=0;i<AUDIO_STREAMS;++i)current[i]=voices[i];wanted=ambienceWanted;levels=volumes;portEXIT_CRITICAL(&audioMux);
    bool foreground=false,background=false;
    for(uint8_t slot=0;slot<AUDIO_STREAMS;++slot){
      std::fill(input[slot],input[slot]+AUDIO_BLOCK_FRAMES,int16_t(0));const auto& v=current[slot];
      if(v.sequence!=sequence[slot]){sequence[slot]=v.sequence;position[slot]=0;}
      if(!v.active)continue;
      if(v.clip){
        const size_t n=readAudioSamples(slot,v.stream,input[slot],AUDIO_BLOCK_FRAMES);
        if(n<AUDIO_BLOCK_FRAMES&&!audioStreamFinished(slot,v.stream)){portENTER_CRITICAL(&audioMux);++underruns;portEXIT_CRITICAL(&audioMux);}
        if(slot&&v.accent&&v.quality>=4)for(size_t i=0;i<n;++i)if(position[slot]+i<RATE/8){
          const uint32_t at=position[slot]+i;const float env=1-float(at)/(RATE/8);
          const int value=input[slot][i]+int(650*env*sinf(6.28318530718f*(1320+at/8)*at/RATE));
          input[slot][i]=int16_t(std::max(-32768,std::min(32767,value)));
        }
        position[slot]+=n;
        portENTER_CRITICAL(&audioMux);if(voices[slot].sequence==v.sequence)voices[slot].played=position[slot];portEXIT_CRITICAL(&audioMux);
        if(audioStreamFinished(slot,v.stream)){finish(slot,v.sequence);if(!slot)wanted=false;}
      }else{
        const size_t n=std::min<size_t>(AUDIO_BLOCK_FRAMES,TONE_FRAMES-position[slot]);
        for(size_t i=0;i<n;++i)input[slot][i]=tone(v.cue,v.quality,position[slot]+i);
        position[slot]+=n;if(position[slot]==TONE_FRAMES)finish(slot,v.sequence);
      }
      if(slot&&v.priority>=2)foreground=true;
      if(!slot)background=wanted;
    }
    mixer.levels(levels.ambience,levels.effects);
    mixer.render(input[0],input[1],input[2],stereo,AUDIO_BLOCK_FRAMES,background,foreground);
    if(!wanted&&!mixer.fading()&&current[0].active)finish(0,current[0].sequence);
    size_t written=0;const size_t bytes=sizeof(stereo);
    const bool ok=i2s_write(I2S_NUM_0,stereo,bytes,&written,pdMS_TO_TICKS(40))==ESP_OK&&written==bytes;
    if(!ok){portENTER_CRITICAL(&audioMux);ready=false;for(auto& v:voices)v.active=false;ambienceWanted=false;portEXIT_CRITICAL(&audioMux);Serial.println("RPG | AUDIO_OUTPUT_ERROR");}
    portENTER_CRITICAL(&audioMux);const bool idle=!active();portEXIT_CRITICAL(&audioMux);
    if(idle){
      // 4 x 128 frames = 23.2ms nominal output queue, rather than 371.5ms.
      vTaskDelay(pdMS_TO_TICKS(30));i2s_zero_dma_buffer(I2S_NUM_0);
      portENTER_CRITICAL(&audioMux);const bool done=!active();if(done)workerRunning=false;portEXIT_CRITICAL(&audioMux);
      if(done)break;
    }
  }
  vTaskDelete(nullptr);
}
bool publish(uint8_t slot,Voice voice){
  nextClips[slot]=nullptr;
  portENTER_CRITICAL(&audioMux);voice.sequence=++issued;voice.active=true;voices[slot]=voice;const bool launch=!workerRunning;if(launch)workerRunning=true;portEXIT_CRITICAL(&audioMux);
  if(!launch||xTaskCreatePinnedToCore(audioTask,"rpg-mixer",6144,nullptr,2,nullptr,0)==pdPASS)return true;
  portENTER_CRITICAL(&audioMux);voices[slot].active=false;workerRunning=false;portEXIT_CRITICAL(&audioMux);cancelAudioStream(slot);return false;
}
int effectSlot(uint8_t priority,bool toneOnly){
  int result=-1;uint32_t oldest=UINT32_MAX;
  portENTER_CRITICAL(&audioMux);
  if(toneOnly)for(uint8_t i=1;i<AUDIO_STREAMS;++i)if(voices[i].active&&!voices[i].clip&&voices[i].priority>=priority){portEXIT_CRITICAL(&audioMux);return -1;}
  for(uint8_t i=1;i<AUDIO_STREAMS;++i)if(!voices[i].active){result=i;break;}
  if(result<0)for(uint8_t i=1;i<AUDIO_STREAMS;++i)if(voices[i].priority<=priority&&voices[i].sequence<oldest){result=i;oldest=voices[i].sequence;}
  portEXIT_CRITICAL(&audioMux);return result;
}
}
bool initializeAudioTest(){
  i2s_config_t config={};
  config.mode=static_cast<i2s_mode_t>(I2S_MODE_MASTER|I2S_MODE_TX);config.sample_rate=RATE;
  config.bits_per_sample=I2S_BITS_PER_SAMPLE_16BIT;config.channel_format=I2S_CHANNEL_FMT_RIGHT_LEFT;
  config.communication_format=I2S_COMM_FORMAT_STAND_I2S;config.intr_alloc_flags=ESP_INTR_FLAG_LEVEL1;
  config.dma_buf_count=4;config.dma_buf_len=128;config.use_apll=false;config.tx_desc_auto_clear=true;config.fixed_mclk=0;
  if(i2s_driver_install(I2S_NUM_0,&config,0,nullptr)!=ESP_OK)return false;
  i2s_pin_config_t pins={};pins.mck_io_num=I2S_PIN_NO_CHANGE;pins.bck_io_num=14;pins.ws_io_num=15;pins.data_out_num=21;pins.data_in_num=I2S_PIN_NO_CHANGE;
  if(i2s_set_pin(I2S_NUM_0,&pins)!=ESP_OK){i2s_driver_uninstall(I2S_NUM_0);return false;}
  i2s_zero_dma_buffer(I2S_NUM_0);ready=true;return true;
}
bool audioTestReady(){portENTER_CRITICAL(&audioMux);const bool value=ready;portEXIT_CRITICAL(&audioMux);return value;}
bool audioTestBusy(){portENTER_CRITICAL(&audioMux);const bool result=workerRunning;portEXIT_CRITICAL(&audioMux);return result;}
bool audioStreamInUse(uint8_t slot){if(slot>=AUDIO_STREAMS)return false;portENTER_CRITICAL(&audioMux);const bool value=voices[slot].active&&voices[slot].clip;portEXIT_CRITICAL(&audioMux);return value;}
bool audioAmbiencePlaying(){return audioStreamInUse(0);}
bool startSkillSound(uint8_t cue,uint8_t quality,uint8_t preparationVariant){
  if(!audioTestReady())return false;
  if(cue>=12&&cue<=14){
    const uint8_t index=cue-12,count=quality&&cue==13?3:1,priority=quality?2:1;
    for(uint8_t n=0;n<count;++n){
      const uint8_t variant=(lastDawn[index]==255?n:lastDawn[index]+1+n)%count;const auto* clip=quality?dawnClip(cue,variant):dawnCueClip(cue,preparationVariant);if(!clip)continue;
      const int slot=effectSlot(priority,false);if(slot<0)return false;const auto stream=prepareAudioStream(uint8_t(slot),*clip);if(!stream)continue;
      Voice voice;voice.clip=clip;voice.stream=stream;voice.quality=quality;voice.priority=priority;voice.accent=false;
      if(!publish(uint8_t(slot),voice))return false;
      if(quality)lastDawn[index]=variant;
      return true;
    }
    return false; // Dawn spells never substitute electronic beeps for missing WAVs.
  }
  const uint8_t priority=cue>=6?3:quality?2:1;const int slot=effectSlot(priority,true);if(slot<0)return false;
  cancelAudioStream(uint8_t(slot));Voice voice;voice.cue=cue;voice.quality=quality;voice.priority=priority;return publish(uint8_t(slot),voice);
}
bool startAttackSound(bool faultline,uint8_t variant,uint8_t quality,bool breach){
  const auto* clip=attackClip(faultline,variant,breach);if(!clip||!audioTestReady())return false;const int slot=effectSlot(2,false);if(slot<0)return false;
  const uint32_t stream=prepareAudioStream(uint8_t(slot),*clip);if(!stream)return false;
  Voice voice;voice.clip=clip;voice.stream=stream;voice.quality=quality;voice.priority=2;return publish(uint8_t(slot),voice);
}
void updateAmbiencePlayback(bool wanted,bool battle){
  if(!audioTestReady())wanted=false;
  portENTER_CRITICAL(&audioMux);const bool changed=wanted!=ambienceWanted||battle!=battleWanted;ambienceWanted=wanted;battleWanted=battle;portEXIT_CRITICAL(&audioMux);
  if(wanted&&changed){const auto* clip=battle?battleMusicClip():ambienceClip();if(!clip)clip=ambienceClip();if(!clip)return;const auto stream=prepareAudioStream(0,*clip,true);if(stream){Voice v;v.clip=clip;v.stream=stream;publish(0,v);}}
  if(!wanted&&!audioAmbiencePlaying())cancelAudioStream(0);
}
bool startNarrationSound(uint8_t cue){
 const auto* clip=narrationClip(cue);if(!clip||!audioTestReady())return false;
 const int slot=effectSlot(4,false);if(slot<0)return false;const auto stream=prepareAudioStream(uint8_t(slot),*clip);if(!stream)return false;
 Voice v;v.clip=clip;v.stream=stream;v.priority=4;if(!publish(uint8_t(slot),v))return false;
 portENTER_CRITICAL(&audioMux);narratorSlot=uint8_t(slot);narratorSequence=voices[slot].sequence;portEXIT_CRITICAL(&audioMux);return true;
}
bool narrationSoundPlaying(){portENTER_CRITICAL(&audioMux);const bool result=narratorSlot<AUDIO_STREAMS&&voices[narratorSlot].sequence==narratorSequence&&voices[narratorSlot].active;portEXIT_CRITICAL(&audioMux);return result;}
uint32_t narrationSoundPositionMs(){portENTER_CRITICAL(&audioMux);const auto frames=narratorSlot<AUDIO_STREAMS&&voices[narratorSlot].sequence==narratorSequence?voices[narratorSlot].played:0;portEXIT_CRITICAL(&audioMux);return uint32_t(uint64_t(frames)*1000/RATE);}
void stopNarrationSound(){
 portENTER_CRITICAL(&audioMux);const auto slot=narratorSlot;const bool same=slot<AUDIO_STREAMS&&voices[slot].sequence==narratorSequence;if(same)voices[slot].active=false;narratorSlot=255;narratorSequence=0;portEXIT_CRITICAL(&audioMux);
 if(same){nextClips[slot]=nullptr;cancelAudioStream(slot);}
}
bool startInsectAttackSound(uint8_t variant,uint8_t quality){
 uint8_t chosen=variant%13;if(chosen==lastInsect)chosen=(chosen+1)%13;
 const AttackClip* chirp=nullptr;for(uint8_t n=0;n<13;++n){const uint8_t at=(chosen+n)%13;if(at==lastInsect&&n<12)continue;if((chirp=insectClip(at))){chosen=at;break;}}
 const auto* hit=attackClip(false,variant);if(!chirp||!hit)return startAttackSound(false,variant,quality);
 if(!audioTestReady())return false;
 const int slot=effectSlot(2,false);if(slot<0)return false;const auto stream=prepareAudioStream(uint8_t(slot),*chirp);if(!stream)return false;
 Voice v;v.clip=chirp;v.stream=stream;v.priority=2;if(!publish(uint8_t(slot),v))return false;
 lastInsect=chosen;nextClips[slot]=hit;nextQuality[slot]=quality;portENTER_CRITICAL(&audioMux);nextSequence[slot]=voices[slot].sequence;portEXIT_CRITICAL(&audioMux);return true;
}
uint8_t lastInsectSound(){return lastInsect;}
void updateEffectSequences(){
 for(uint8_t slot=1;slot<AUDIO_STREAMS;++slot)if(nextClips[slot]){
  portENTER_CRITICAL(&audioMux);const bool same=voices[slot].sequence==nextSequence[slot],finished=!voices[slot].active;portEXIT_CRITICAL(&audioMux);
  if(!same){nextClips[slot]=nullptr;continue;}if(!finished)continue;
  const auto* clip=nextClips[slot];const auto quality=nextQuality[slot];nextClips[slot]=nullptr;
  const auto stream=prepareAudioStream(slot,*clip);if(stream){Voice v;v.clip=clip;v.stream=stream;v.priority=2;v.quality=quality;publish(slot,v);}
 }
}
AudioVolumes audioVolumes(){portENTER_CRITICAL(&audioMux);const auto value=volumes;portEXIT_CRITICAL(&audioMux);return value;}
bool setAudioVolumes(uint8_t ambience,uint8_t effects,uint32_t revision){
  if(ambience>100||effects>100)return false;
  portENTER_CRITICAL(&audioMux);const bool valid=revision==volumes.revision;
  if(valid&&(ambience!=volumes.ambience||effects!=volumes.effects)){volumes.ambience=ambience;volumes.effects=effects;++volumes.revision;}
  portEXIT_CRITICAL(&audioMux);return valid;
}
uint32_t audioUnderruns(){portENTER_CRITICAL(&audioMux);const auto value=underruns;portEXIT_CRITICAL(&audioMux);return value;}
bool startAudioTest(){return startSkillSound(0,0);}
}

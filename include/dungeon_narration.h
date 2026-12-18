#pragma once
#include <stdint.h>
namespace rpg {
struct DungeonSpeech {uint8_t cue=0;uint32_t serial=0,elapsed=0,duration=0;bool active=false;};
class DungeonNarration {
 public:
 void reset(bool fresh=true){const auto serial=speech_.serial;speech_=DungeonSpeech();if(!fresh)speech_.serial=serial;pending_=played_=0;}
 void request(uint8_t cue){if(cue>=1&&cue<=4&&!(played_&(1u<<cue)))pending_|=uint8_t(1u<<cue);}
 uint8_t next() const {if(speech_.active)return 0;for(uint8_t i=1;i<=4;++i)if(pending_&(1u<<i))return i;return 0;}
 void skip(uint8_t cue){pending_&=~(1u<<cue);played_|=uint8_t(1u<<cue);}
 void start(uint8_t cue,uint32_t duration){skip(cue);if(!++speech_.serial)++speech_.serial;speech_.cue=cue;speech_.duration=duration;speech_.elapsed=0;speech_.active=true;}
 void progress(uint32_t value){speech_.elapsed=value<speech_.duration?value:speech_.duration;}
 void finish(){speech_.active=false;speech_.cue=0;}
 bool played(uint8_t cue) const {return (played_&(1u<<cue))!=0;}
 const DungeonSpeech& view() const {return speech_;}
 private:
 DungeonSpeech speech_;uint8_t pending_=0,played_=0;
};
const char* dungeonNarrationText(uint8_t cue);
class CombatEngine;
bool dungeonNarrationReady(const CombatEngine& engine);
}

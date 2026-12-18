#pragma once
#include <stdint.h>
#include "talents.h"

namespace rpg {
// Total-XP thresholds, including level 1 at zero. Encounter data supplies the curve.
struct ProgressionCurve {
  const uint32_t* thresholds;
  uint8_t count;
  ProgressionCurve(const uint32_t* values=nullptr,uint8_t levels=0):thresholds(values),count(levels) {}
  bool valid() const {
    if(!thresholds||!count||thresholds[0])return false;
    for(uint8_t i=1;i<count;++i)if(thresholds[i]<=thresholds[i-1])return false;
    return true;
  }
};
struct CharacterProgress {
  uint32_t xp=0,sequence=0,lastGain=0;
  uint8_t level=1,points=0;
  TalentMask talents=0;
  bool firstHitGranted=false,firstChoicePending=false;
  uint8_t order[6]={1,10,11,12,13,14};
  uint32_t talentSequence=0;
  TalentPurchase learn(uint8_t id){
    if(!talentDefinition(id))return TalentPurchase::Invalid;
    id=talentNextRank(talents,id);if(!id)return TalentPurchase::AlreadyLearned;
    const auto reason=talentPurchase(talents,points,id);if(reason!=TalentPurchase::Ok)return reason;
    talents|=talentBit(id);--points;if(!++talentSequence)++talentSequence;return TalentPurchase::Ok;
  }
  bool gain(uint32_t amount,ProgressionCurve curve){
    if(!amount||!curve.valid()||!level||level>curve.count)return false;
    const uint32_t actual=amount>UINT32_MAX-xp?UINT32_MAX-xp:amount;
    if(!actual)return false;
    xp+=actual;lastGain=actual;if(!++sequence)++sequence;
    while(level<curve.count&&xp>=curve.thresholds[level]){++level;if(points<UINT8_MAX)++points;}
    return true;
  }
};
}

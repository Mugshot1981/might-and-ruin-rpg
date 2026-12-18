#pragma once
#include <stdint.h>
#include "talents.h"
namespace rpg {
// Prepared test builds, not saved character progression or earned inventory.
struct BrakkProfile {
  uint8_t level;
  bool upgraded;
  bool practice;
  uint16_t raiderHp;
  bool progression=false;
  bool customTalents=false;
  TalentMask selectedTalents=0;
  uint8_t order[6]={1,11,10,0,0,0};
  BrakkProfile(uint8_t value=1,bool weapon=false,bool training=false,uint16_t health=40):level(value),upgraded(weapon),practice(training),raiderHp(health) {}
  bool valid() const {
    if(level<1||level>(progression?65:6)||(raiderHp!=40&&raiderHp!=100&&raiderHp!=200))return false;
    if(progression&&(upgraded||practice||raiderHp!=40))return false;
    if(!validTalentMask(talentMask())||talentCount(talentMask())>level-1+(progression?1:0))return false;
    uint8_t filled=0;
    for(uint8_t i=0;i<6;++i){
      if(!order[i])continue;
      if(!progression&&order[i]>11)return false;
      if(order[i]!=1&&order[i]!=10&&order[i]!=11&&order[i]!=12&&order[i]!=13&&order[i]!=14)return false;
      for(uint8_t j=0;j<i;++j)if(order[i]==order[j])return false;
      ++filled;
    }
    return progression?(filled==3||filled==6):filled==3;
  }
  TalentMask talentMask() const {return progression||customTalents?selectedTalents:preparedTalents(level);}
  uint8_t unspent() const {return level-1-talentCount(talentMask());}
  bool has(Talent talent) const {return (talentMask()&talentBit(talent))!=0;}
  bool breach() const {return has(Talent::Breach);}
  bool fullWeight() const {return has(Talent::FullWeight);}
};
}

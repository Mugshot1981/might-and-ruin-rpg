#include "brakk_rules.h"
#include <algorithm>
#include <cstdlib>
namespace rpg {
const SkillDefinition& brakkSkillDefinition(Skill skill){
  static const SkillDefinition weapon={"Weapon Strike","One adjacent enemy directly ahead of your facing. Tap to begin; tap STRIKE when the green core reaches that enemy. Timing scales your weapon damage; bright green is a critical hit. Physical damage uses Armor. Rear attacks gain 20% before defense.",1,1,true};
  return skill==Skill::Sword?weapon:skillDefinition(skill);
}
bool brakkSkillAllowed(Skill skill){return skill==Skill::Sword||skill==Skill::Faultline||skill==Skill::Breach||dawnSkill(skill);}
uint32_t brakkTimingDuration(Skill skill){return skill==Skill::Sword?3u*2400:skill==Skill::Faultline?3u*1200:0;}
int faultlineError(uint8_t index,int32_t elapsed){
  if(index>=3||elapsed<0)return 1200;
  return std::abs(int(elapsed%1200)-(200+int(index)*400));
}
uint16_t executionPermille(int error){
  const int e=std::abs(error);
  if(e<=90)return 1500;
  if(e<=180)return uint16_t(1500-(e-90)*500/90);
  if(e<=400)return uint16_t(1000-(e-180)*250/220);
  if(e<=800)return uint16_t(750-(e-400)*250/400);
  return 500;
}
uint8_t executionQuality(int error){const int e=std::abs(error);return e<=90?4:e<=180?3:e<=400?2:1;}
ExecutionColor executionColor(int error){
  const int e=std::abs(error);
  ExecutionColor a,b;int n=0,d=1;
  if(e<=90){a.red=60;a.green=255;a.blue=90;return a;}
  if(e<=180){a.red=60;a.green=255;a.blue=90;b.red=15;b.green=190;b.blue=25;n=e-90;d=90;}
  else if(e<=400){a.red=15;a.green=190;a.blue=25;b.red=235;b.green=130;b.blue=0;n=e-180;d=220;}
  else if(e<=800){a.red=235;a.green=130;a.blue=0;b.red=170;b.green=5;b.blue=0;n=e-400;d=400;}
  else {a.red=170;a.green=5;return a;}
  ExecutionColor out;
  out.red=uint8_t(int(a.red)+(int(b.red)-a.red)*n/d);
  out.green=uint8_t(int(a.green)+(int(b.green)-a.green)*n/d);
  out.blue=uint8_t(int(a.blue)+(int(b.blue)-a.blue)*n/d);
  return out;
}
uint32_t rpgDamage(uint32_t power,uint16_t execution,uint32_t defense,bool rear,bool fullWeight,bool fractured,bool guarded,uint8_t powerBonus){
  if(!power||!execution)return 0;
  // 6/5 bonuses and 3/4 protection keep the complete rational value in64bits.
  // Defense and all modifiers are rounded only once, at the end.
  uint64_t numerator=uint64_t(power)*execution*(rear?6:5)*(fullWeight?6:5)*(fractured?6:5)*(guarded?3:4);
  uint64_t denominator=5000*(uint64_t(defense)+100);
  if(powerBonus){
    // Reduce first so even UINT32_MAX power/defense and UINT16_MAX execution
    // fit before the percentage multiplication. No intermediate rounding.
    uint64_t a=numerator,b=denominator;while(b){const auto r=a%b;a=b;b=r;}
    numerator=numerator/a*(100u+powerBonus);denominator=denominator/a*100u;
  }
  return uint32_t(std::min<uint64_t>(UINT32_MAX,(numerator+denominator/2)/denominator));
}
}

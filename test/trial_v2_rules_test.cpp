#include "trial_skills.h"
#include "combat_profile.h"
#include <cassert>
#include <iostream>
using namespace rpg;
int main(){
 const auto g=trialGeometry();
 for(int d=0;d<6;++d){
  const auto cone=skillCone(g,18,d,3);assert(__builtin_popcountll(cone)==9);
  assert(!(cone&(uint64_t(1)<<18)));
  for(int t=0;t<TILE_COUNT;++t)if(cone&(uint64_t(1)<<t))assert(skillDistance(g,18,t)<=3);
  assert(swirlQuality(d,0,d*400+200)==4);
  assert(swirlQuality(d,0,d*400+300)==3);
  assert(swirlQuality(d,0,d*400+500)==2);
  assert(swirlQuality(d,0,d*400+850)==1);
  assert(swirlQuality(d,0,d*400+2600)==4);
 }
 assert(timingQuality(Skill::Sparks,700)==4);
 assert(timingQuality(Skill::Sparks,600)==3);
 assert(timingQuality(Skill::Sparks,400)==2);
 assert(timingQuality(Skill::Sparks,0)==1);
 assert(timingQuality(Skill::Sparks,2100)==4);
 assert(skillDefinition(Skill::Breath).range==3);
 assert(skillDefinition(Skill::Sparks).range==3);
 std::cout<<"V2 rules: nine-cell cone, repeating gradient timing, narrow crits and ranges passed\n";
}

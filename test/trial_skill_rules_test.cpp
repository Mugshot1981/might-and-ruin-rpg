#include "trial_skills.h"
#include "combat_profile.h"
#include <cassert>
#include <iostream>
int main(){
  using namespace rpg;
  for(uint32_t hp=0;hp<=18;++hp){
    uint32_t sum=0;unsigned lit=0;
    for(uint8_t i=0;i<6;++i){const auto level=healthLevel(hp,i);assert(level<=3);sum+=level;lit+=level>0;}
    assert(sum==hp);
    if(hp){unsigned previous=0;for(uint8_t i=0;i<6;++i)previous+=healthLevel(hp-1,i)>0;assert(previous<=lit);}
  }
  assert(healthLevel(9,0)==2&&healthLevel(9,2)==2&&healthLevel(9,3)==1);
  assert(skillRemaining(1,4)==3&&skillRemaining(2,4)==2&&skillRemaining(4,4)==0);
  assert(skillDefinition(Skill::Leap).interval==3&&skillDefinition(Skill::Sparks).interval==4);
  auto map=trialGeometry();
  const int origin=18;
  for(int direction=0;direction<6;++direction){
    const int first=skillStep(map,origin,direction);assert(first>=0);
    assert(skillDistance(map,origin,first)==1);
    assert(sunrayZone(map,origin,direction,first)==2);
    for(int t=0;t<TILE_COUNT;++t){
      const auto z=sunrayZone(map,origin,direction,t);assert(z<=2);
      if(z)assert(sunrayArea(map,origin,direction,z)&(uint64_t(1)<<t));
      if(z==2)for(int d=0;d<6;++d){const int neighbor=skillStep(map,t,d);if(neighbor>=0&&neighbor!=origin)assert(sunrayZone(map,origin,direction,neighbor)>0);}
      const auto path=leapPath(map,origin,t);
      if(t!=origin&&skillDistance(map,origin,t)<=2){assert(path&(uint64_t(1)<<origin));assert(path&(uint64_t(1)<<t));}
      else assert(!path);
    }
  }
  assert(swirlQuality(0,0,200)==4);
  assert(swirlQuality(0,0,351)==2);
  assert(swirlQuality(0,0,1000)==1);
  assert(timingDirection(2,600)==3&&timingDirection(2,1800)==0);
  assert(timingQuality(Skill::Breath,600)==4);
  std::cout<<"Trial skill rules: additive HP, cooldown boundaries, physical geometry and timing passed\n";
}

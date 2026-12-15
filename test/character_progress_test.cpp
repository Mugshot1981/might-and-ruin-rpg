#include "character_progress.h"
#include <cassert>
#include <iostream>
using namespace rpg;
int main(){
  const uint32_t first[]={0,24};const ProgressionCurve curve(first,2);
  CharacterProgress hero;assert(hero.xp==0&&hero.level==1&&hero.points==0);
  for(int kill=1;kill<=3;++kill){assert(hero.gain(8,curve));assert(hero.xp==uint32_t(kill*8));assert(hero.level==(kill==3?2:1));assert(hero.points==(kill==3?1:0));}
  assert(hero.gain(8,curve)&&hero.xp==32&&hero.points==1&&hero.level==2);
  const auto sequence=hero.sequence;assert(!hero.gain(0,curve)&&hero.sequence==sequence);
  CharacterProgress other;assert(other.xp==0&&other.points==0);
  const uint32_t multi[]={0,10,20,40};assert(other.gain(40,ProgressionCurve(multi,4))&&other.level==4&&other.points==3);
  const uint32_t invalid[]={0,0};assert(!other.gain(8,ProgressionCurve(invalid,2))&&other.xp==40&&other.points==3);
  assert(!hero.gain(8,ProgressionCurve())&&hero.xp==32);
  CharacterProgress maximum;assert(maximum.gain(UINT32_MAX,curve));assert(maximum.xp==UINT32_MAX&&maximum.level==2&&maximum.points==1);
  assert(!maximum.gain(1,curve)&&maximum.xp==UINT32_MAX&&maximum.points==1);
  other=CharacterProgress();assert(other.xp==0&&other.level==1&&other.points==0);
  std::cout<<"Character progress: total XP thresholds, earned unspent points, cap, multiple levels, independent characters, invalid curves, overflow and fresh reset passed\n";
}

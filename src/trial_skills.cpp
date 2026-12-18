#include "trial_skills.h"
#include <algorithm>
#include <cstdlib>
namespace rpg {
const SkillDefinition& skillDefinition(Skill skill){
  static const SkillDefinition definitions[SKILL_COUNT]={
    {"None","",0,0,false},
    {"Sword Strike","A gradient swirl rotates around you every 2.4 seconds. Tap when the enemy is in bright green: critical 4 damage. Green, orange and red deal 3, 2 and 1. Allies are safe. Rear attacks modify direct damage.",1,1,true},
    {"Breath","Stop a rotating cone reaching three hexes (up to nine cells). Bright green is a critical 4 damage; green, orange and red deal 3, 2 and 1. Only enemies are hit.",2,3,true},
    {"Push","Push an adjacent enemy one hex directly away from you. The landing hex must be free. Follow the board lights and place the enemy with the indicated facing.",2,1,true},
    {"Flame Leap","Trace your own route, one confirmed adjacent hex at a time, up to two steps. Finish early with Finish Trail. Every visited hex burns for two rounds; later entry deals 1. This skill does not burn its caster during the route.",3,2,false},
    {"Healing Stream","Choose a wounded friendly unit within three hexes, including yourself. A stream arrives, then the target pulses red-orange-green and back. Tap bright green for a critical 5 HP heal; other timing heals 1, 2 or 3. No overload damage.",4,3,false},
    {"Bolt of Light","A direct light projectile at one hero, up to three hexes away. Deals 3 base damage; facing applies.",1,3,true},
    {"Lightstep","Relocate up to two hexes. Correct physical placement and facing are required before the boss continues.",2,2,false},
    {"Solar Nova","A short charge and burst in the same boss turn. Deals 3 damage to every adjacent hero.",3,1,true},
    {"Sunray","Charge a fixed direction, then fire on the next boss turn. The core deals 6 damage and its flanks deal 2. Pushing the boss shifts the marked area without cancelling the charge.",3,0,true},
    {"Faultline","A three-hex physical ground rupture straight ahead. Tap once: the line appears, then the pressure wave starts automatically. Tap SLAM to strike. Each enemy takes damage based on the color under its own hex. Bright green is critical; allies are safe. No rear bonus.",3,3,true},
    {"Breach","Tap the Breach icon, then lift your hero and place them on a white-blue endpoint. Choose any free hex reachable within three steps around you, toward or away from enemies. The route may turn; occupied or uncertain hexes block it. Choose facing physically. No damage. Returning to the original hex and facing cancels. If you learn Full Weight, moving at least two steps boosts this turn's next physical attack by 20%.",3,3,false}
    ,{"Solar Beam","A focused bolt of sunlight. Lift and replace a visible enemy in your forward fan, then tap once as each of three golden rays reaches your caster. Base magic power 14 before Spell Power, timing and Ward. Three perfect taps give a critical hit. Missing a ray misses.",1,3,true},
    {"Mending Light","Heal one living ally, including yourself, using 8 base power before Spell Power and timing. Lift and replace the target in clear sight, then tap MEND on the third heartbeat after two soft pulses. Cannot revive. Combat only; no tap gives no healing.",3,3,false},
    {"Dazzling Light","Weaken one visible enemy for its next2turns. Green:20%less attack and skill damage; critical:25%. One target per caster. Lift and replace the target, then tap CLOSE when both wide golden rings join and flash bright green. No tap gives no mark.",3,3,true}
  };
  const auto id=static_cast<uint8_t>(skill);
  return definitions[id<SKILL_COUNT?id:0];
}
uint8_t skillRemaining(uint32_t turn,uint32_t ready){
  const int32_t left=static_cast<int32_t>(ready-turn);
  return left>0?static_cast<uint8_t>(std::min<int32_t>(255,left)):0;
}
uint8_t healthLevel(uint32_t hp,uint8_t led){
  if(led>=6)return 0;
  hp=std::min<uint32_t>(18,hp);
  return static_cast<uint8_t>(hp/6+(led<hp%6?1:0));
}
int skillStep(const CombatGeometry& g,int tile,int direction){
  if(tile<0||tile>=TILE_COUNT||direction<0||direction>=6)return -1;
  for(int t=0;t<TILE_COUNT;++t)
    if((g.allowed&(uint64_t(1)<<t))&&g.x[t]==g.x[tile]+g.dx[direction]&&g.y[t]==g.y[tile]+g.dy[direction])return t;
  return -1;
}
int skillDistance(const CombatGeometry& g,int a,int b){return combatDistance(g,a,b);}
int skillDirection(const CombatGeometry& g,int a,int b){
  if(a<0||a>=TILE_COUNT||b<0||b>=TILE_COUNT||a==b)return -1;
  int best=-2147483647,result=0;
  for(int d=0;d<6;++d){
    const int dot=3*(g.x[b]-g.x[a])*g.dx[d]+(g.y[b]-g.y[a])*g.dy[d];
    if(dot>best){best=dot;result=d;}
  }
  return result;
}
uint64_t skillRay(const CombatGeometry& g,int origin,int direction,uint8_t range){
  uint64_t area=0;int t=origin;
  for(uint8_t n=0;n<range;++n){t=skillStep(g,t,direction);if(t<0)break;area|=uint64_t(1)<<t;}
  return area;
}
uint64_t skillCone(const CombatGeometry& g,int origin,int direction,uint8_t range){
  if(direction<0||direction>5)return 0;
  uint64_t area=0;int centre=origin;
  for(int depth=1;depth<=range;++depth){
    centre=skillStep(g,centre,direction);if(centre<0)break;
    area|=uint64_t(1)<<centre;
    // Each depth has 1/3/5 cells: side branches start after a forward step.
    for(int side:{-1,1}){
      int t=centre;
      for(int n=1;n<depth;++n){t=skillStep(g,t,(direction+(side<0?4:2))%6);if(t<0)break;area|=uint64_t(1)<<t;}
    }
  }
  return area;
}
int swirlError(int direction,int startFacing,int32_t elapsed){
  if(elapsed<0||direction<0)return 1200;
  const int centre=((direction-startFacing+6)%6)*400+200;
  int delta=std::abs(int(elapsed%2400)-centre);return std::min(delta,2400-delta);
}
uint8_t swirlQuality(int direction,int startFacing,int32_t elapsed){
  const int e=swirlError(direction,startFacing,elapsed);
  return e<=70?4:e<=150?3:e<=400?2:1;
}
uint8_t sunrayZone(const CombatGeometry& g,int origin,int direction,int tile){
  if(tile<0||tile>=TILE_COUNT||tile==origin||direction<0||direction>=6)return 0;
  const uint64_t core=skillRay(g,origin,direction,TILE_COUNT);
  if(core&(uint64_t(1)<<tile))return 2;
  for(int t=0;t<TILE_COUNT;++t)if(core&(uint64_t(1)<<t))
    if(skillStep(g,t,(direction+2)%6)==tile||skillStep(g,t,(direction+4)%6)==tile)return 1;
  return 0;
}
uint64_t sunrayArea(const CombatGeometry& g,int origin,int direction,uint8_t zone){
  uint64_t area=0;
  for(int t=0;t<TILE_COUNT;++t)if(sunrayZone(g,origin,direction,t)==zone)area|=uint64_t(1)<<t;
  return area;
}
uint64_t leapPath(const CombatGeometry& g,int from,int to){
  if(from<0||from>=TILE_COUNT||to<0||to>=TILE_COUNT||from==to||!(g.allowed&(uint64_t(1)<<to)))return 0;
  const int distance=skillDistance(g,from,to);
  if(distance<1||distance>2)return 0;
  uint64_t path=(uint64_t(1)<<from)|(uint64_t(1)<<to);
  if(distance==1)return path;
  for(int d=0;d<6;++d){const int middle=skillStep(g,from,d);if(middle>=0&&skillDistance(g,middle,to)==1)return path|(uint64_t(1)<<middle);}
  return 0;
}
uint8_t timingQuality(Skill skill,int32_t elapsed){
  if(elapsed<0)return 1;
  if(skill==Skill::Sparks){const int e=std::abs(elapsed%1400-700);return e<=70?4:e<=150?3:e<=350?2:1;}
  return swirlQuality(timingDirection(0,elapsed),0,elapsed);
}
int timingDirection(int startFacing,int32_t elapsed){return (startFacing+(elapsed>0?elapsed/400:0))%6;}
}

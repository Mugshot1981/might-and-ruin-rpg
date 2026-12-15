#include "combat_engine.h"
#include "brakk_rules.h"
#include <algorithm>
#include <cstdlib>
namespace rpg {
namespace {
bool front(int facing,int direction){const int delta=(direction-facing+6)%6;return delta==0||delta==1||delta==5;}
}
void CombatEngine::advanceSolarAI(){
  auto& boss=state_.units[state_.active-1];auto& k=state_.skills;const uint8_t id=boss.id;
  if(k.intent.step!=BossStep::None){if(static_cast<int32_t>(now_-k.intent.until)>=0)resolveBossIntent();return;}
  const auto available=[&](Skill skill){return !skillRemaining(k.turns[id-1],k.ready[id-1][static_cast<uint8_t>(skill)]);};
  if(k.sunrayActor==id&&k.turns[id-1]>=k.sunrayDue){
    const uint64_t area=sunrayArea(map_,boss.tile,k.sunrayFacing,1)|sunrayArea(map_,boss.tile,k.sunrayFacing,2);
    announceBoss(BossStep::Fire,Skill::Sunray,0,area);return;
  }
  if(state_.attacked){if(!k.heavyThisTurn)k.ordinaryRequired=false;nextTurn();return;}
  uint8_t target=0,adjacent=0;int best=-2147483647;
  for(const auto& hero:state_.units)if(hero.id&&hero.hp&&hero.team==CombatTeam::Party){
    const int distance=skillDistance(map_,boss.tile,hero.tile);if(distance==1)++adjacent;
    const int score=100-distance*8+int(std::min<uint32_t>(threat(id,hero.id),100))-int(hero.hp);
    if(score>best){best=score;target=hero.id;}
  }
  if(!target){nextTurn();return;}
  boss.target=target;state_.target=target;const auto& hero=state_.units[target-1];
  const bool nova=adjacent&&available(Skill::Nova);
  bool ray=false;
  if(state_.ap==2&&available(Skill::Sunray))for(const auto& h:state_.units)
    if(h.id&&h.hp&&h.team==CombatTeam::Party&&sunrayZone(map_,boss.tile,boss.facing,h.tile))ray=true;
  if(!k.ordinaryRequired&&(nova||ray)&&randomBelow(100)<35){
    if(nova&&(!ray||adjacent>1||randomBelow(100)<60)){
      uint64_t area=0;for(int d=0;d<6;++d){const int t=skillStep(map_,boss.tile,d);if(t>=0)area|=uint64_t(1)<<t;}
      announceBoss(BossStep::Cast,Skill::Nova,0,area);return;
    }
    announceBoss(BossStep::Charge,Skill::Sunray,0,sunrayArea(map_,boss.tile,boss.facing,1)|sunrayArea(map_,boss.tile,boss.facing,2));return;
  }
  const int distance=skillDistance(map_,boss.tile,hero.tile);
  if(available(Skill::Lightstep)&&(adjacent||distance>3||(boss.hp<=6&&randomBelow(100)<25))){
    int destination=-1,score=-2147483647;
    for(int t=0;t<TILE_COUNT;++t)if(t!=boss.tile&&skillDistance(map_,boss.tile,t)<=2&&freeSkillTile(t)){
      int closest=1000;for(const auto& h:state_.units)if(h.id&&h.hp&&h.team==CombatTeam::Party)closest=std::min(closest,skillDistance(map_,t,h.tile));
      if(closest<2)continue;
      int candidate=20-std::abs(skillDistance(map_,t,hero.tile)-2)*8+closest;
      if(k.fire[t].owner)candidate-=20;
      for(const auto& spark:k.sparks)if(spark.tile==t&&boss.hp<boss.stats.maxHp)candidate+=8;
      candidate+=randomBelow(3);
      if(candidate>score){score=candidate;destination=t;}
    }
    if(destination>=0){
      announceBoss(BossStep::Move,Skill::Lightstep,target,(uint64_t(1)<<boss.tile)|(uint64_t(1)<<destination),destination,skillDirection(map_,destination,hero.tile));return;
    }
  }
  const int direction=skillDirection(map_,boss.tile,hero.tile);
  if(!adjacent&&distance<=3){
    if(!front(boss.facing,direction)){
      announceBoss(BossStep::Turn,Skill::None,target,uint64_t(1)<<boss.tile,boss.tile,direction);return;
    }
    uint64_t path=uint64_t(1)<<boss.tile;int current=boss.tile;
    for(int n=0;n<3&&current!=hero.tile;++n){int next=-1;for(int d=0;d<6;++d){const int t=skillStep(map_,current,d);if(t>=0&&skillDistance(map_,t,hero.tile)<skillDistance(map_,current,hero.tile)){next=t;break;}}if(next<0)break;path|=uint64_t(1)<<next;current=next;}
    path|=uint64_t(1)<<hero.tile;
    announceBoss(BossStep::Cast,Skill::Bolt,target,path);return;
  }
  int destination=-1,score=-2147483647;
  for(int d=0;d<6;++d){const int t=skillStep(map_,boss.tile,d);if(t<0||!freeSkillTile(t))continue;
    const int candidate=20-std::abs(skillDistance(map_,t,hero.tile)-2)*8-(k.fire[t].owner?12:0);
    if(candidate>score){score=candidate;destination=t;}
  }
  if(destination<0){k.ordinaryRequired=false;nextTurn();return;}
  announceBoss(BossStep::Move,Skill::None,target,(uint64_t(1)<<boss.tile)|(uint64_t(1)<<destination),destination,skillDirection(map_,destination,hero.tile));
}
void CombatEngine::announceBoss(BossStep step,Skill skill,uint8_t target,uint64_t area,int to,int facing){
  auto& k=state_.skills;const auto sequence=k.intent.sequence+1;k.intent=BossIntent();
  auto& i=k.intent;i.sequence=sequence;i.step=step;i.skill=skill;i.actor=state_.active;i.target=target;
  i.from=state_.units[i.actor-1].tile;i.to=to;i.facing=facing;i.area=area;
  // 1.2 seconds to read the announcement, then 0.6 seconds of board buildup.
  i.until=now_+1800;k.health=false;bump();
}
void CombatEngine::resolveBossIntent(){
  auto& k=state_.skills;const auto i=k.intent;auto& boss=state_.units[i.actor-1];
  k.intent.step=BossStep::None;
  if(i.step==BossStep::Move||i.step==BossStep::Turn){
    SkillMotion m;m.actor=i.actor;m.caster=i.actor;m.from=i.from;m.to=i.to;m.facing=i.facing;m.path=i.area;m.skill=i.skill;m.turnOnly=i.step==BossStep::Turn;
    k.motion=m;setBlock(CombatBlock::Moving,i.actor);bump();return;
  }
  if(i.step==BossStep::Charge){
    k.sunrayActor=i.actor;k.sunrayFacing=boss.facing;k.sunrayDue=k.turns[i.actor-1]+1;
    k.effect.skill=Skill::Sunray;k.effect.actor=i.actor;k.effect.area=i.area;k.effect.started=now_;k.effect.origin=boss.tile;++k.effect.sequence;
    state_.ap=0;bump();nextTurn();return;
  }
  if(i.skill==Skill::Bolt){
    const auto& hero=state_.units[i.target-1];
    const bool normal=front(hero.facing,skillDirection(map_,hero.tile,boss.tile));
    const auto hit=weaponRules(state_.ruleset)?rpgDamage(boss.stats.damage,1000,hero.stats.ward,!normal,false,false,directGuard(i.target)):modifiedDamage(3,normal?Defense::Normal:Defense::Vulnerable);
    skillDamage(i.actor,i.target,hit,false,true);k.ordinaryRequired=false;
  }else if(i.skill==Skill::Nova){
    for(const auto& h:state_.units)if(h.id&&h.hp&&h.team==CombatTeam::Party&&(i.area&(uint64_t(1)<<h.tile)))skillDamage(i.actor,h.id,3);
    k.ordinaryRequired=true;k.heavyThisTurn=true;
  }else if(i.step==BossStep::Fire){
    for(const auto& h:state_.units)if(h.id&&h.hp&&h.team==CombatTeam::Party){const auto zone=sunrayZone(map_,boss.tile,k.sunrayFacing,h.tile);if(zone)skillDamage(i.actor,h.id,zone==2?6:2);}
    k.sunrayActor=0;k.sunrayFacing=-1;k.ordinaryRequired=true;k.heavyThisTurn=true;
  }
  finishSkill(i.skill,i.actor,i.area);
  if(i.step==BossStep::Fire)state_.ap=0;
  finishSkillState();
}
}

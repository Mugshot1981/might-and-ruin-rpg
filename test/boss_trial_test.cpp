#include "combat_fixture.h"
#include "trial_skills.h"
#include <cassert>
using namespace rpg;
struct BossFixture:CombatFixture{
  BossFixture():CombatFixture(2){
    seeds[0].tile=11;seeds[0].facing=0;seeds[0].stats=CombatStats(12,2,100);
    seeds[1].tile=14;seeds[1].stats=CombatStats(12,2,80);
    seeds[4].pattern=11;seeds[4].ai=CombatAi::SolarArcanist;seeds[4].stats=CombatStats(18,3,-100);
    for(auto& t:board)t.match=PatternMatch();
    for(const auto& u:seeds)if(u.id)put(u.pattern,u.tile,u.facing);
  }
  uint32_t rev()const{return engine.view().revision;}
  void pass(){auto s=engine.view();assert(s.units[s.active-1].team==CombatTeam::Party);require(engine.endTurn(s.units[s.active-1].controller,s.active,s.revision)==CombatError::Ok,"end own turn");}
};
int main(){
  BossFixture f;f.start();assert(f.engine.view().skills.enabled);
  assert(f.engine.view().active==1);const_cast<CombatState&>(f.engine.view()).units[1].hp=4;
  const auto initial=f.rev();
  require(f.engine.previewSkill(1,1,Skill::Sparks,f.rev(),2)==CombatError::Ok,"preview sparks");
  const auto area=f.engine.view().skills.run.area;assert(__builtin_popcountll(area)==1);
  assert(f.engine.view().ap==2&&f.engine.view().skills.ready[0][5]==0);
  require(f.engine.previewSkill(1,1,Skill::Sparks,initial,2)==CombatError::Stale,"stale preview cannot reroll");
  require(f.engine.previewSkill(1,1,Skill::Breath,f.rev())==CombatError::Ok,"switch preview");
  require(f.engine.previewSkill(1,1,Skill::Sparks,f.rev(),2)==CombatError::Ok,"return preview");
  assert(f.engine.view().skills.run.area==area);
  require(f.engine.startSkill(1,1,Skill::Sparks,f.rev(),0)==CombatError::Ok,"cast sparks");
  const auto hs=f.engine.view().skills.run.starts+700;require(f.engine.hitSkill(1,1,f.rev(),hs,hs+100)==CombatError::Ok,"heal resolves");
  assert(f.engine.view().ap==1&&skillRemaining(f.engine.view().skills.turns[0],f.engine.view().skills.ready[0][5])==4);
  assert(f.engine.view().skills.ready[1][5]==0);
  const auto after=f.rev();require(f.engine.previewSkill(1,1,Skill::Sparks,after)==CombatError::NoAttack,"cooldown refused");
  assert(f.rev()==after);
  require(f.engine.showHealth(f.rev())==CombatError::Ok,"health on request");assert(f.engine.view().skills.health);
  f.put(1,-1,0);f.tick();assert(!f.engine.view().skills.health&&f.engine.view().block==CombatBlock::Moving);
  f.put(1,11,0);f.tick();assert(f.engine.view().ap==1);
  require(f.engine.previewSkill(1,1,Skill::Breath,f.rev())==CombatError::Ok,"breath preview");
  assert(!f.engine.view().skills.health);
  require(f.engine.startSkill(1,1,Skill::Breath,f.rev(),100)==CombatError::Ok,"timing start");
  assert(f.engine.view().ap==1);
  require(f.engine.attack(1,1,5,f.rev())==CombatError::Blocked,"legacy attack cannot bypass active timing");
  require(f.engine.showHealth(f.rev())==CombatError::Blocked,"health cannot hide timing");
  auto uncertain=f.board[11];f.board[11].fresh=false;f.tick();
  assert(f.engine.view().skills.run.phase!=SkillPhase::Timing&&f.engine.view().ap==1);
  require(f.engine.showHealth(f.rev())==CombatError::Blocked,"health cannot conceal a sensor fault");
  f.board[11]=uncertain;f.tick();
  BossFixture leap;leap.start();
  require(leap.engine.previewSkill(1,1,Skill::Leap,leap.rev())==CombatError::Ok,"leap preview");
  int destination=-1;for(int t=0;t<TILE_COUNT;++t)if((leap.engine.view().skills.run.area&(uint64_t(1)<<t))){destination=t;break;}
  assert(destination>=0);
  const auto path=leapPath(leap.engine.geometry(),11,destination);
  require(leap.engine.startSkill(1,1,Skill::Leap,leap.rev(),0)==CombatError::Ok,"leap starts");
  leap.put(1,destination,4);leap.tick();
  assert(leap.engine.view().units[0].tile==destination&&leap.engine.view().units[0].facing==4);
  assert(leap.engine.view().units[0].hp==12&&leap.engine.view().ap==1);
  for(int t=0;t<TILE_COUNT;++t)if(path&(uint64_t(1)<<t))assert(leap.engine.view().skills.fire[t].owner==1);
  require(leap.engine.finishTrail(1,1,leap.rev())==CombatError::Ok,"finish route early");
  leap.put(1,destination,3);leap.tick();assert(leap.engine.view().units[0].hp==12);
  BossFixture hit;hit.start();
  require(hit.engine.previewSkill(1,1,Skill::Breath,hit.rev())==CombatError::Ok,"timed preview");
  require(hit.engine.startSkill(1,1,Skill::Breath,hit.rev(),100)==CombatError::Ok,"timed start");
  const auto stamp=hit.engine.view().skills.run.starts+600;
  require(hit.engine.hitSkill(1,1,hit.rev(),stamp,stamp+250)==CombatError::Ok,"corrected input timestamp accepted");
  assert(hit.engine.view().skills.effect.quality==4&&hit.engine.view().skills.timingLatency==250);
  BossFixture push;push.start();
  require(push.engine.previewSkill(1,1,Skill::Push,push.rev())==CombatError::Ok,"push preview");
  require(push.engine.startSkill(1,1,Skill::Push,push.rev(),0)==CombatError::Ok,"push start");
  const auto pending=push.engine.view().skills.motion;assert(pending.actor==5&&push.engine.view().ap==2);
  push.put(11,pending.to,(pending.facing+1)%6);push.tick();
  assert(push.engine.view().units[4].tile==pending.from&&push.engine.view().ap==2);
  push.put(11,pending.from,pending.facing);push.tick();
  push.put(11,pending.to,pending.facing);push.tick();
  assert(push.engine.view().units[4].tile==pending.to&&push.engine.view().ap==1&&push.engine.view().attacked);
  bool testedRay=false;
  for(uint32_t seed=1;seed<100&&!testedRay;++seed){
    BossFixture ray;ray.seeds[4].stats.initiative=300;ray.seeds[0].tile=4;ray.seeds[1].tile=5;
    ray.put(1,4,0);ray.put(2,5,1);
    require(ray.engine.start(ray.seeds,3,seed,ray.board,0)==CombatError::Ok,"boss-first encounter");ray.tick(700);ray.tick(1800);
    if(ray.engine.view().skills.sunrayActor!=5)continue;
    testedRay=true;assert(ray.engine.view().damageSequence==0);
    int flank=-1;for(int d=0;d<6;++d){const int t=skillStep(ray.engine.geometry(),4,d);if(t>=0&&t!=5&&sunrayZone(ray.engine.geometry(),18,3,t)==1){flank=t;break;}}
    assert(flank>=0);ray.put(1,flank,0);ray.tick();ray.pass();ray.pass();
    assert(ray.engine.view().active==5);ray.tick(700);ray.tick(1800);
    assert(ray.engine.view().units[0].hp==10&&ray.engine.view().skills.sunrayActor==0);
    assert(skillRemaining(ray.engine.view().skills.turns[4],ray.engine.view().skills.ready[4][9])==3);
  }
  assert(testedRay);
  std::cout<<"Boss trial: preview/no costs, no rerolls, ownership, cooldowns, sensor interruption, full fire path and timestamp timing passed\n";
}

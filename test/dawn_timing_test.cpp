#include "dawn_fixture.h"
#include "dungeon_definition.h"
static void rayTap(DawnFixture& f,int elapsed=1200,uint32_t latency=0){auto& e=f.engine;const auto start=e.view().skills.run.starts;f.now=start+elapsed;assert(e.hitSkill(1,1,e.view().revision,f.now,f.now+latency,start)==CombatError::Ok);f.now+=latency;}
int main(){
 for(auto skill:{Skill::Sunlance,Skill::MendingLight,Skill::DazzlingLight}){auto t=dawnTiming(skill);assert(executionQuality(dawnTimingError(skill,t.peak))==4);assert(executionQuality(dawnTimingError(skill,t.peak+t.critical))==4);assert(executionQuality(dawnTimingError(skill,t.peak+t.critical+1))==3);assert(executionQuality(dawnTimingError(skill,t.peak+t.normal))==3);assert(executionQuality(dawnTimingError(skill,t.peak+t.normal+1))==2);assert(executionQuality(dawnTimingError(skill,0))==1);}
 // Every corner and edge, both actual dungeon floors, and a narrow corridor.
 for(int room=-1;room<2;++room){const auto map=room<0?trialGeometry():dungeonGeometry(dungeonRoom(room));const auto floor=map.effectFloor?map.effectFloor:map.allowed;
  for(int origin=0;origin<TILE_COUNT;++origin)if(floor&(uint64_t(1)<<origin))for(int ray=0;ray<3;++ray){const auto path=sunlanceRay(map,origin,ray);assert(path.count>=1&&path.count<=4&&path.tiles[path.count-1]==origin);for(int n=0;n<path.count;++n){assert(path.tiles[n]>=0&&path.tiles[n]<TILE_COUNT&&(floor&(uint64_t(1)<<path.tiles[n])));if(n)assert(skillDistance(map,path.tiles[n-1],path.tiles[n])==1);}}
 }
 {auto map=trialGeometry();const int origin=18,next=skillStep(map,origin,0);map.allowed=(uint64_t(1)<<origin)|(uint64_t(1)<<next);for(int n=0;n<3;++n){auto ray=sunlanceRay(map,origin,n);assert(ray.count==2&&ray.tiles[0]==next&&ray.tiles[1]==origin);}}
 {DawnFixture f;auto& e=f.engine;f.unlock(1,8);e.beginDungeonCombat(1,false);f.aim(1,Skill::Sunlance,5);const auto hp=e.view().units[4].hp,old=e.view().skills.run.starts;const auto ap=e.view().ap;
  assert(e.chargeDawnSkill(1,1,e.view().revision,old,old,old)==CombatError::Invalid);
  assert(e.hitSkill(2,1,e.view().revision,old+1200,old+1200,old)==CombatError::NotOwner);
  rayTap(f);assert(e.view().skills.run.sunStep==1&&e.view().units[4].hp==hp&&e.view().ap==ap&&!e.view().attacked&&!e.view().skills.ready[0][12]);
  const auto revision=e.view().revision;assert(e.hitSkill(1,1,revision,old+1200,old+1200,old)==CombatError::Invalid&&e.view().revision==revision);
  rayTap(f);assert(e.view().skills.run.sunStep==2&&e.view().units[4].hp==hp&&e.view().ap==ap);
  f.now=e.view().skills.run.starts+1200;f.tick(0);BoardOverlay lights;brakkSkillFeedback(e,lights);assert(lights.tiles[e.view().units[0].tile].leds[0].green>=245);
  rayTap(f);assert(e.view().units[4].hp==hp-21&&e.view().ap==ap-1&&e.view().attacked&&e.view().skills.ready[0][12]==e.view().skills.turns[0]+1);
  assert(e.hitSkill(1,1,e.view().revision,f.now,f.now,old)==CombatError::Invalid);
 }
 for(int completed=0;completed<3;++completed){DawnFixture f;auto& e=f.engine;f.unlock(1,8);e.beginDungeonCombat(1,false);f.aim(1,Skill::Sunlance,5);const auto hp=e.view().units[4].hp;for(int n=0;n<completed;++n)rayTap(f);f.now=e.view().skills.run.starts+2550;f.tick(0);assert(e.view().units[4].hp==hp&&e.view().ap==1&&e.view().skills.timingFault==3);f.tick(60000);assert(e.view().ap==1);}
 {DawnFixture f;auto& e=f.engine;f.unlock(1,8);e.beginDungeonCombat(1,false);f.aim(1,Skill::Sunlance,5);const auto start=e.view().skills.run.starts;assert(e.hitSkill(1,1,e.view().revision,start+1200,start+1951,start)==CombatError::TimingUncertain);assert(e.view().ap==2&&e.view().skills.run.phase==SkillPhase::Preview);}
 {DawnFixture f;auto& e=f.engine;f.unlock(1,8);e.beginDungeonCombat(1,false);f.now=UINT32_MAX-1500;f.aim(1,Skill::Sunlance,5);const auto hp=e.view().units[4].hp;for(int n=0;n<3;++n)rayTap(f,1200,750);assert(e.view().units[4].hp==hp-21&&e.view().ap==1);}
 {DawnFixture f;auto& e=f.engine;f.unlock(1,8);e.beginDungeonCombat(1,false);f.aim(1,Skill::Sunlance,5);const auto hp=e.view().units[4].hp;rayTap(f,1200);rayTap(f,1200);rayTap(f,0);assert(e.view().units[4].hp<hp&&e.view().units[4].hp>hp-21&&e.view().skills.effect.quality!=4);}
 {DawnFixture f;auto& e=f.engine;f.unlock(1,9);auto& s=const_cast<CombatState&>(e.view());s.units[0].hp=30;e.beginDungeonCombat(1,false);f.aim(1,Skill::MendingLight,1);const auto start=s.skills.run.starts;BoardOverlay a,b,c;f.now=start+400;f.tick(0);brakkSkillFeedback(e,a);f.now=start+700;f.tick(0);brakkSkillFeedback(e,b);assert(a.tiles[s.units[0].tile].leds[0].red>b.tiles[s.units[0].tile].leds[0].red);f.now=start+1600;f.tick(0);brakkSkillFeedback(e,c);assert(c.tiles[s.units[0].tile].leds[0].green>=245);f.hit(1);assert(s.units[0].hp==42&&s.skills.ready[0][13]==s.skills.turns[0]+3);}
 {DawnFixture f;auto& e=f.engine;f.unlock(1,10);e.beginDungeonCombat(1,false);f.aim(1,Skill::DazzlingLight,5);const auto at=e.view().skills.run.starts;f.now=at+1139;f.tick(0);BoardOverlay almost;brakkSkillFeedback(e,almost);bool gold=false;for(auto p:almost.tiles[e.view().units[4].tile].leds)gold|=p.red>p.green;assert(gold);
  f.now=at+1200;f.tick(0);BoardOverlay closed;brakkSkillFeedback(e,closed);int rings[3]={};const int target=e.view().units[4].tile;for(int tile=0;tile<TILE_COUNT;++tile){const int ring=skillDistance(e.geometry(),target,tile);for(auto p:closed.tiles[tile].leds)if(p.green>=245&&p.red==60&&ring<=2)++rings[ring];}assert(rings[0]==6&&rings[1]>=24&&rings[2]>=24);
  f.hit(1);assert(e.dazzleReduction(5)==25&&e.view().skills.effect.target==5&&e.view().skills.effect.reduction==25);
 }
 std::cout<<"Dawn: three real Sun taps/one attack, partial/absent/mixed input, owner/cast/duplicate/750ms/wrap guards, all room edges/corridor paths, two spatial Dazzle rings/real result and unchanged third-beat healing passed\n";
}

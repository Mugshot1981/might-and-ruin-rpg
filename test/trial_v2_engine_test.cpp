#include "combat_fixture.h"
#include "trial_skills.h"
#include <cassert>
using namespace rpg;
struct F:CombatFixture{
 F():CombatFixture(2){
  seeds[0].tile=11;seeds[0].facing=0;seeds[0].stats=CombatStats(12,2,100);
  seeds[1].tile=14;seeds[1].stats=CombatStats(12,2,80);
  seeds[4].pattern=10;seeds[4].ai=CombatAi::SolarArcanist;seeds[4].stats=CombatStats(18,3,-100);
  for(auto& t:board)t.match=PatternMatch();
  for(const auto& u:seeds)if(u.id)put(u.pattern,u.tile,u.facing);
 }
 uint32_t rev()const{return engine.view().revision;}
};
int main(){
 F h;h.seeds[0].stats.maxHp=12;h.start();
 // Create actual injury via the boss before using the single-target heal.
 auto& state=const_cast<CombatState&>(h.engine.view());state.units[1].hp=4;
 require(h.engine.previewSkill(1,1,Skill::Sparks,h.rev(),2)==CombatError::Ok,"choose wounded friendly target");
 require(h.engine.startSkill(1,1,Skill::Sparks,h.rev(),100)==CombatError::Ok,"start stream");
 const auto start=h.engine.view().skills.run.starts;
 require(h.engine.hitSkill(1,1,h.rev(),start+700,start+760)==CombatError::Ok,"heal critical");
 assert(h.engine.view().units[1].hp==9);
 const auto event=h.engine.view().damageEvents[0];assert(event.healing&&event.critical&&event.amount==5&&event.target==2);
 F s;s.start();
 require(s.engine.previewSkill(1,1,Skill::Sword,s.rev())==CombatError::Ok,"sword preview");
 require(s.engine.startSkill(1,1,Skill::Sword,s.rev(),0)==CombatError::Ok,"sword start");
 const auto run=s.engine.view().skills.run;
 const int d=skillDirection(s.engine.geometry(),11,18);
 const uint32_t stamp=run.starts+uint32_t(((d-run.facing+6)%6)*400+200);
 require(s.engine.hitSkill(1,1,s.rev(),stamp,stamp+100)==CombatError::Ok,"swirl critical");
 assert(s.engine.view().damageEvents[0].critical&&s.engine.view().damageEvents[0].amount>=4);
 assert(s.engine.view().units[1].hp==12);
 F breath;
 const int facing=skillDirection(breath.engine.geometry(),11,18);
 const auto cone=skillCone(breath.engine.geometry(),11,facing,3);int friendly=-1;
 for(int t=0;t<TILE_COUNT;++t)if(t!=18&&(cone&(uint64_t(1)<<t))){friendly=t;break;}
 assert(friendly>=0);breath.seeds[1].tile=friendly;breath.put(2,friendly,1);breath.start();
 require(breath.engine.previewSkill(1,1,Skill::Breath,breath.rev())==CombatError::Ok,"cone preview");
 require(breath.engine.startSkill(1,1,Skill::Breath,breath.rev(),0)==CombatError::Ok,"cone timing");
 const auto br=breath.engine.view().skills.run;
 const auto bt=br.starts+uint32_t(((facing-br.facing+6)%6)*400+200);
 require(breath.engine.hitSkill(1,1,breath.rev(),bt,bt+80)==CombatError::Ok,"cone critical");
 assert(breath.engine.view().units[1].hp==12&&breath.engine.view().units[4].hp==14);
 assert(breath.engine.view().skills.effect.area&(uint64_t(1)<<friendly));
 F route;route.start();
 require(route.engine.previewSkill(1,1,Skill::Leap,route.rev())==CombatError::Ok,"route preview");
 require(route.engine.startSkill(1,1,Skill::Leap,route.rev(),0)==CombatError::Ok,"route start");
 int a=-1,b=-1;
 for(int t=0;t<TILE_COUNT;++t)if(route.engine.view().skills.run.area&(uint64_t(1)<<t)){a=t;break;}
 assert(a>=0);route.put(1,a,0);route.tick();
 assert(route.engine.view().skills.run.phase==SkillPhase::Leap&&route.engine.view().skills.run.steps==1);
 assert(route.engine.view().ap==1&&route.engine.view().skills.fire[11].owner==1);
 uint8_t choices[TILE_COUNT]={};route.engine.moves(choices);
 for(int t=0;t<TILE_COUNT;++t)if(choices[t]){b=t;break;}
 assert(b>=0);route.put(1,b,0);route.tick();
 assert(route.engine.view().skills.run.phase==SkillPhase::None&&route.engine.view().ap==1);
 assert(route.engine.view().skills.fire[a].owner==1&&route.engine.view().skills.fire[b].owner==1&&route.engine.view().units[0].hp==12);
 F boss;boss.seeds[4].stats.initiative=300;boss.start();boss.tick(700);
 const auto intent=boss.engine.view().skills.intent;
 assert(intent.step!=BossStep::None&&boss.engine.view().damageSequence==0&&!boss.engine.view().skills.motion.actor);
 boss.tick(300);assert(boss.engine.view().damageSequence==0);
 boss.tick(1800);assert(boss.engine.view().skills.intent.step==BossStep::None);
 std::cout<<"V2 engine: selected heal/critical event, swirl critical, safe ally, traced two-step fire and announced boss action passed\n";
}

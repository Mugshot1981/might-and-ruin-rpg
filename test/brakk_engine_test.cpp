#include "combat_engine.h"
#include "combat_profile.h"
#include "brakk_rules.h"
#include "combat_feedback.h"
#include <cassert>
#include <iostream>
using namespace rpg;
struct Fixture {
 TileObservation board[TILE_COUNT];CombatUnit seeds[COMBAT_MAX_UNITS];CombatEngine engine{trialGeometry()};uint32_t now=0;
 Fixture(bool second=false,bool ally=false,bool rear=false){
  for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
  auto& hero=seeds[0];hero.id=1;hero.controller=1;hero.pattern=1;hero.tile=18;hero.facing=skillDirection(trialGeometry(),18,22);hero.stats=brakkHeroStats();hero.stats.initiative=100;put(1,18,hero.facing);
  auto& enemy=seeds[1];enemy.id=2;enemy.pattern=10;enemy.team=CombatTeam::Enemy;enemy.ai=CombatAi::Melee;enemy.tile=22;enemy.facing=rear?hero.facing:skillDirection(trialGeometry(),22,18);enemy.stats=CombatStats(40,20,0,20,10);put(10,22,enemy.facing);
  if(second){auto& other=seeds[2];other.id=3;other.pattern=ally?3:9;other.team=ally?CombatTeam::Party:CombatTeam::Enemy;other.controller=ally?1:0;other.ai=ally?CombatAi::None:CombatAi::Melee;other.tile=26;other.facing=skillDirection(trialGeometry(),26,22);other.stats=ally?brakkHeroStats():CombatStats(30,24);put(other.pattern,26,other.facing);}
  assert(engine.start(seeds,second?3:2,123,board,now,CombatRuleset::BrakkTrial)==CombatError::Ok);
  assert(engine.view().active==1);
 }
 void put(int pattern,int tile,int face){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();auto& t=board[tile];t.match.kind=MatchKind::Known;t.match.patternId=pattern;t.match.facing=face;}
 void tick(uint32_t time){now+=time;engine.observe(board,now);}
 CombatError begin(Skill skill){return engine.previewSkill(1,1,skill,engine.view().revision);}
 CombatError hit(uint32_t elapsed,uint32_t delay=20){const uint32_t stamp=engine.view().skills.run.starts+elapsed;now=stamp+delay;return engine.hitSkill(1,1,engine.view().revision,stamp,now);}
 void enemyRound(){assert(engine.endTurn(1,1,engine.view().revision)==CombatError::Ok);tick(650);assert(engine.view().skills.intent.step==BossStep::Cast);const auto hp=engine.view().units[0].hp;tick(1799);assert(engine.view().units[0].hp==hp);tick(1);assert(engine.view().units[0].hp==hp-14);tick(650);assert(engine.view().active==1);}
};
void timingDeadlineChecks(){
 // A missing expiry path, charging twice, or using the end-of-cycle grade would fail these checks.
 for(const auto skill:{Skill::Sword,Skill::Faultline}){
  const uint32_t duration=skill==Skill::Sword?7200:3600;
  Fixture f;assert(f.begin(skill)==CombatError::Ok);const auto run=f.engine.view().skills.run;
  const auto revision=f.engine.view().revision;
  f.tick(649);assert(f.engine.view().ap==2&&f.engine.view().units[1].hp==40);
  f.tick(duration+750);assert(f.engine.view().skills.run.phase==SkillPhase::Timing);
  f.tick(1);const auto& state=f.engine.view();
  assert(state.units[1].hp==32); // WD20 * lowest factor0.5 / Armor1.2 = 8, not a miss.
  assert(state.ap==1&&state.attacked&&state.skills.run.phase==SkillPhase::None);
  assert(state.damageSequence==1&&state.damageEvents[0].amount==8&&!state.damageEvents[0].critical);
  assert(state.skills.effect.quality==1&&state.skills.effect.area==run.area);
  assert(state.skills.ready[0][static_cast<uint8_t>(skill)]==state.skills.turns[0]+(skill==Skill::Sword?1:3));
  f.tick(1000);assert(f.engine.view().units[1].hp==32&&f.engine.view().ap==1&&f.engine.view().damageSequence==1);
  assert(f.engine.hitSkill(1,1,revision,run.starts+duration,f.now)==CombatError::Stale);
 }
 // All three real cycles remain playable. A fourth cycle cannot yield another crit.
 for(const auto skill:{Skill::Sword,Skill::Faultline}){
  Fixture f;assert(f.begin(skill)==CombatError::Ok);const auto run=f.engine.view().skills.run;
  const uint32_t cycle=skill==Skill::Sword?2400:1200;
  const uint32_t centre=skill==Skill::Sword?((f.seeds[0].facing-run.facing+6)%6)*400+200:200;
  assert(f.hit(cycle*2+centre)==CombatError::Ok);assert(f.engine.view().units[1].hp==15&&f.engine.view().damageEvents[0].critical);
  Fixture late;assert(late.begin(skill)==CombatError::Ok);const auto lateRun=late.engine.view().skills.run;
  const uint32_t lateCentre=skill==Skill::Sword?((late.seeds[0].facing-lateRun.facing+6)%6)*400+200:200;
  assert(late.hit(cycle*3+lateCentre)==CombatError::Ok);assert(late.engine.view().units[1].hp==32&&!late.engine.view().damageEvents[0].critical);
 }
 // The small existing transport allowance accepts a press made before the cutoff.
 for(const auto skill:{Skill::Sword,Skill::Faultline}){
  const uint32_t duration=skill==Skill::Sword?7200:3600;
  Fixture prompt;assert(prompt.begin(skill)==CombatError::Ok);assert(prompt.hit(duration-1,0)==CombatError::Ok);const auto expected=prompt.engine.view().units[1].hp;
  Fixture delayed;assert(delayed.begin(skill)==CombatError::Ok);const auto run=delayed.engine.view().skills.run;
  delayed.tick(run.starts+duration+100);assert(delayed.engine.view().skills.run.phase==SkillPhase::Timing);
  assert(delayed.hit(duration-1,101)==CombatError::Ok);assert(delayed.engine.view().units[1].hp==expected);
 }
 // No fourth sweep during transport allowance: affected tiles stay red.
 {Fixture f;assert(f.begin(Skill::Faultline)==CombatError::Ok);const auto run=f.engine.view().skills.run;f.tick(run.starts+3800);
  BoardOverlay out;combatFeedback(f.engine,nullptr,0,out);for(const auto& pixel:out.tiles[22].leds)assert(pixel.red>100&&pixel.green<10);
 }
 // Uncertain readings never force an attack or an AP cost, even at expiry.
 {Fixture f;assert(f.begin(Skill::Faultline)==CombatError::Ok);const auto run=f.engine.view().skills.run;f.board[30].fresh=false;f.tick(run.starts+4350);
  assert(f.engine.view().units[1].hp==40&&f.engine.view().ap==2&&f.engine.view().skills.run.phase==SkillPhase::Preview);
 }
 {Fixture f;assert(f.begin(Skill::Sword)==CombatError::Ok);const auto run=f.engine.view().skills.run;f.board[22].fresh=false;f.tick(run.starts+7950);
  assert(f.engine.view().units[1].hp==40&&f.engine.view().ap==2&&f.engine.view().skills.run.phase==SkillPhase::Preview);
 }
 {Fixture f(true,true);assert(f.begin(Skill::Faultline)==CombatError::Ok);const auto run=f.engine.view().skills.run;f.tick(run.starts+4350);
  assert(f.engine.view().units[1].hp==32&&f.engine.view().units[2].hp==80);
 }
 {Fixture f(true);assert(f.begin(Skill::Faultline)==CombatError::Ok);const auto run=f.engine.view().skills.run;f.tick(run.starts+4350);
  assert(f.engine.view().units[1].hp==32&&f.engine.view().units[2].hp==20);
 }
 {Fixture f(false,false,true);assert(f.begin(Skill::Sword)==CombatError::Ok);const auto run=f.engine.view().skills.run;f.tick(run.starts+7950);
  assert(f.engine.view().units[1].hp==30); // Existing rear bonus still applies to the lowest-quality strike.
 }
 {Fixture f;f.now=UINT32_MAX-1000;f.engine.observe(f.board,f.now);assert(f.begin(Skill::Sword)==CombatError::Ok);f.tick(649+7200+750);assert(f.engine.view().units[1].hp==40);f.tick(1);assert(f.engine.view().units[1].hp==32);}
 std::cout<<"Brakk deadline: three cycles, weakest real hit, one AP/cooldown charge, third-cycle crit, fourth-cycle refusal, transport, red cutoff, certainty, allies, rear and clock wrap passed\n";
}
int main(){
 timingDeadlineChecks();
 {Fixture f;assert(f.begin(Skill::Sword)==CombatError::Ok);const auto run=f.engine.view().skills.run;assert(run.phase==SkillPhase::Timing&&run.target==2);const auto revision=f.engine.view().revision;const int centre=((f.engine.view().units[0].facing-run.facing+6)%6)*400+200;assert(f.hit(centre)==CombatError::Ok);assert(f.engine.view().units[1].hp==15);assert(f.engine.view().damageEvents[0].critical);assert(f.engine.view().ap==1);assert(f.engine.hitSkill(1,1,revision,run.starts+centre,f.now)==CombatError::Stale);assert(f.begin(Skill::Faultline)==CombatError::NoAttack);}
 {Fixture f;assert(f.begin(Skill::Faultline)==CombatError::Ok);assert(f.hit(380)==CombatError::Ok);assert(f.engine.view().units[1].hp==23);assert(f.engine.view().skills.ready[0][10]==4);f.enemyRound();assert(skillRemaining(f.engine.view().skills.turns[0],f.engine.view().skills.ready[0][10])==2);assert(f.begin(Skill::Faultline)==CombatError::NoAttack);f.enemyRound();assert(skillRemaining(f.engine.view().skills.turns[0],f.engine.view().skills.ready[0][10])==1);f.enemyRound();assert(f.begin(Skill::Faultline)==CombatError::Ok);}
 {Fixture f(true);assert(f.begin(Skill::Faultline)==CombatError::Ok);assert(f.hit(200)==CombatError::Ok);assert(f.engine.view().units[1].hp==15);assert(f.engine.view().units[2].hp==15);}
 {Fixture f(true,true);assert(f.begin(Skill::Faultline)==CombatError::Ok);assert(f.hit(200)==CombatError::Ok);assert(f.engine.view().units[2].hp==80);}
 {Fixture f;f.board[30].fresh=false;f.tick(1);const auto ap=f.engine.view().ap;assert(f.begin(Skill::Faultline)==CombatError::NotReady);assert(f.engine.view().ap==ap);}
 {Fixture f;assert(f.begin(Skill::Faultline)==CombatError::Ok);const auto hp=f.engine.view().units[1].hp;assert(f.hit(200,751)==CombatError::TimingUncertain);assert(f.engine.view().units[1].hp==hp&&f.engine.view().ap==2);}
 {Fixture f;assert(f.begin(Skill::Faultline)==CombatError::Ok);auto run=f.engine.view().skills.run;f.now=run.starts+200;f.engine.observe(f.board,f.now);BoardOverlay out;combatFeedback(f.engine,nullptr,0,out);assert(out.tiles[22].individual);for(const auto& pixel:out.tiles[22].leds){assert(pixel.green>pixel.red*3&&pixel.green>=200);}}
 {Fixture f;assert(f.begin(Skill::Faultline)==CombatError::Ok);assert(f.hit(380)==CombatError::Ok);
  const auto hp=f.engine.view().units[1].hp;const auto ap=f.engine.view().ap;const auto started=f.engine.view().skills.effect.started;
  f.now=started+40;f.engine.observe(f.board,f.now);BoardOverlay early;combatFeedback(f.engine,nullptr,0,early);assert(!early.tiles[30].active);
  f.now=started+250;f.engine.observe(f.board,f.now);BoardOverlay grown;combatFeedback(f.engine,nullptr,0,grown);assert(grown.tiles[30].active&&grown.tiles[30].individual);
  f.now=started+1001;f.engine.observe(f.board,f.now);BoardOverlay restored;combatFeedback(f.engine,nullptr,0,restored);assert(!restored.tiles[30].active);
  assert(f.engine.view().units[1].hp==hp&&f.engine.view().ap==ap);
 }
 std::cout<<"Brakk engine: single-tap start, physical target, per-target grading, ally safety, cooldown, AP, duplicate/late input, uncertain paths, announced AI and shared LED timing passed\n";
}

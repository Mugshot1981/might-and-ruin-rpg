#include "combat_engine.h"
#include "combat_profile.h"
#include "brakk_rules.h"
#include "combat_feedback.h"
#include <cassert>
#include <iostream>
#include <algorithm>
using namespace rpg;
struct Trial {
 TileObservation board[TILE_COUNT];CombatUnit seeds[COMBAT_MAX_UNITS];CombatEngine e{trialGeometry()};uint32_t now=0;
 Trial(uint8_t level=3,bool upgrade=false,int origin=32,int enemy=22,bool second=false,bool ally=false){
  for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
  auto& h=seeds[0];h.id=1;h.controller=1;h.pattern=1;h.tile=origin;h.facing=0;h.stats=brakkHeroStats(BrakkProfile(level,upgrade));h.stats.initiative=100;
  auto& r=seeds[1];r.id=2;r.pattern=10;r.team=CombatTeam::Enemy;r.ai=CombatAi::Melee;r.tile=enemy;r.facing=skillDirection(trialGeometry(),enemy,18);r.stats=CombatStats(200,20,0,20,10);
  if(second){auto& other=seeds[2];other.id=3;other.pattern=ally?3:9;other.controller=ally?1:0;other.team=ally?CombatTeam::Party:CombatTeam::Enemy;other.ai=ally?CombatAi::None:CombatAi::Melee;other.tile=26;other.facing=0;other.stats=CombatStats(200,20,0,20,10);put(other.pattern,26,0);}
  put(1,origin,h.facing);put(10,enemy,r.facing);
  assert(e.start(seeds,second?3:2,123,board,now,CombatRuleset::BrakkTrial,BrakkProfile(level,upgrade))==CombatError::Ok);
 }
 void put(int pattern,int tile,int face){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){auto& t=board[tile];t.match.kind=MatchKind::Known;t.match.patternId=pattern;t.match.facing=face;}}
 void tick(){e.observe(board,++now);}
 CombatError begin(Skill s){return e.previewSkill(1,1,s,e.view().revision);}
 void land(int tile=18){put(1,tile,skillDirection(trialGeometry(),tile,22));tick();}
 void green(Skill s=Skill::Sword){assert(begin(s)==CombatError::Ok);auto run=e.view().skills.run;
  int centre=s==Skill::Sword?((skillDirection(trialGeometry(),e.view().units[0].tile,22)-run.facing+6)%6)*400+200:200;
  now=run.starts+centre+180;assert(e.hitSkill(1,1,e.view().revision,now,now)==CombatError::Ok);
 }
};
int main(){
 for(uint8_t level=1;level<=3;++level){Trial t(level);assert(t.e.view().units[0].hp==uint32_t(76+level*4));assert(t.e.view().units[0].stats.damage==20);assert(t.e.view().units[0].stats.armor==40&&t.e.view().units[0].stats.ward==10);}
 {Trial t(1);auto revision=t.e.view().revision;assert(t.begin(Skill::Breach)==CombatError::NoAttack);assert(t.e.view().revision==revision&&t.e.view().ap==2);}
 {Trial t(2);auto rev=t.e.view().revision;assert(t.begin(Skill::Breach)==CombatError::Ok);assert(t.e.view().ap==2);assert(t.e.previewSkill(1,1,Skill::Breach,rev)==CombatError::Stale);
  uint8_t moves[TILE_COUNT];t.e.moves(moves);assert(moves[18]&&moves[26]);
  BoardOverlay out;combatFeedback(t.e,nullptr,0,out);assert(out.tiles[18].active&&out.tiles[18].individual);
  assert(t.e.endTurn(1,1,t.e.view().revision)==CombatError::Blocked);
  t.put(1,-1,0);t.tick();assert(t.e.view().block==CombatBlock::Moving&&t.e.view().ap==2);t.land();
  assert(t.e.view().units[0].tile==18&&t.e.view().units[0].facing==skillDirection(trialGeometry(),18,22));
  assert(t.e.view().ap==1&&!t.e.view().attacked&&!t.e.view().skills.fullWeightReady);
  assert(t.e.view().skills.ready[0][11]==4&&t.e.view().damageSequence==0);
  t.tick();assert(t.e.view().ap==1);t.green();assert(t.e.view().units[1].hp==183);
 }
 {Trial t;assert(t.begin(Skill::Breach)==CombatError::Ok);t.land();assert(t.e.view().skills.fullWeightReady);t.green();assert(t.e.view().units[1].hp==180&&!t.e.view().skills.fullWeightReady);}
 {Trial t;t.begin(Skill::Breach);t.land(26);assert(t.e.view().skills.fullWeightReady);t.green();assert(t.e.view().units[1].hp==176);}
 {Trial t(3,true);assert(t.e.view().units[0].stats.damage==22);t.begin(Skill::Breach);t.land();t.green();assert(t.e.view().units[1].hp==178);}
 {Trial t(3,false,25);assert(t.begin(Skill::Breach)==CombatError::Ok);t.land();assert(!t.e.view().skills.fullWeightReady);t.green();assert(t.e.view().units[1].hp==183);}
 {Trial t;t.begin(Skill::Breach);t.put(1,-1,0);t.tick();t.put(1,32,0);t.tick();assert(t.e.view().skills.run.phase==SkillPhase::None&&t.e.view().ap==2&&t.e.view().skills.ready[0][11]==0);}
 {Trial t;t.begin(Skill::Breach);t.put(1,-1,0);t.tick();t.board[18].fresh=false;t.land();assert(t.e.view().units[0].tile==32&&t.e.view().ap==2);t.board[18].fresh=true;t.tick();assert(t.e.view().units[0].tile==18&&t.e.view().ap==1);}
 {Trial t;t.begin(Skill::Breach);t.board[25].fresh=false;t.land();assert(t.e.view().units[0].tile==18&&t.e.view().ap==1);assert(!(t.e.view().skills.effect.area&(uint64_t(1)<<25)));}
 {Trial t;t.begin(Skill::Breach);t.put(1,18,0);t.board[18].match.facing=-1;t.tick();assert(t.e.view().ap==2&&t.e.view().units[0].tile==32);t.land();assert(t.e.view().ap==1);}
 {Trial t;t.begin(Skill::Breach);t.put(1,18,0);t.board[0].match=t.board[18].match;t.tick();assert(t.e.view().ap==2);t.board[0].match=PatternMatch();t.land();assert(t.e.view().ap==1);}
 {Trial t;t.begin(Skill::Breach);t.put(1,0,0);t.tick();assert(t.e.view().block==CombatBlock::Restore&&t.e.view().ap==2);t.put(1,32,0);t.tick();assert(t.e.view().skills.run.phase==SkillPhase::None&&t.e.view().ap==2);}
 {Trial t;t.begin(Skill::Breach);t.land();assert(t.e.view().skills.fullWeightReady);assert(t.e.endTurn(1,1,t.e.view().revision)==CombatError::Ok);assert(!t.e.view().skills.fullWeightReady);}
 {Trial t(3,false,32,22,true);t.begin(Skill::Breach);t.land();t.green(Skill::Faultline);assert(t.e.view().units[1].hp==180&&t.e.view().units[2].hp==181);}
 {Trial t(3,false,32,22,true,true);t.begin(Skill::Breach);t.land();t.green(Skill::Faultline);assert(t.e.view().units[1].hp==180&&t.e.view().units[2].hp==200);}
 {Trial t(3,false,32,25);assert(t.begin(Skill::Breach)==CombatError::Ok);uint8_t moves[TILE_COUNT];t.e.moves(moves);assert(moves[18]);t.land();assert(t.e.view().ap==1&&t.e.view().units[0].tile==18);assert(!(t.e.view().skills.effect.area&(uint64_t(1)<<25)));}
 {Trial t;t.begin(Skill::Breach);t.put(1,-1,0);t.tick();t.put(1,32,1);t.tick();assert(t.e.view().block==CombatBlock::Restore&&t.e.view().ap==2&&t.e.view().units[0].facing==0);t.put(1,32,0);t.tick();assert(t.e.view().skills.run.phase==SkillPhase::None&&t.e.view().ap==2);}
 {Trial t;t.begin(Skill::Breach);t.land();
  for(int turn=2;turn<=4;++turn){assert(t.e.endTurn(1,1,t.e.view().revision)==CombatError::Ok);
   for(int guard=0;guard<20&&t.e.view().active!=1;++guard){t.now+=2000;t.e.observe(t.board,t.now);const auto motion=t.e.view().pending;if(motion.active()){t.put(10,motion.to,motion.facing);t.tick();}}
   assert(t.e.view().active==1&&!t.e.view().skills.fullWeightReady);
   assert(skillRemaining(t.e.view().skills.turns[0],t.e.view().skills.ready[0][11])==std::max(0,4-turn));
   if(turn<4)assert(t.begin(Skill::Breach)==CombatError::NoAttack);else assert(t.begin(Skill::Breach)==CombatError::Ok);
  }
 }
 for(int origin=0;origin<TILE_COUNT;++origin){if(origin==22)continue;Trial t(2,false,origin);auto result=t.begin(Skill::Breach);assert(result==CombatError::Ok||result==CombatError::NoAttack);if(result!=CombatError::Ok)continue;
  uint8_t moves[TILE_COUNT];t.e.moves(moves);for(int tile=0;tile<TILE_COUNT;++tile)if(moves[tile]){
   assert(combatDistance(trialGeometry(),origin,tile)>=1&&combatDistance(trialGeometry(),origin,tile)<=3);// Ending beside an enemy is no longer required.
   assert(tile!=22&&tile!=origin);
  }
 }
 {Trial t;t.begin(Skill::Breach);t.land();t.begin(Skill::Faultline);auto run=t.e.view().skills.run;
  t.now=run.starts+200+751;assert(t.e.hitSkill(1,1,t.e.view().revision,run.starts+200,t.now)==CombatError::TimingUncertain);
  assert(t.e.view().skills.fullWeightReady&&t.e.view().ap==1&&t.e.view().units[1].hp==200);t.green(Skill::Faultline);assert(t.e.view().units[1].hp==180);
 }
 {Trial t;t.begin(Skill::Breach);t.land();t.begin(Skill::Sword);auto run=t.e.view().skills.run;t.board[22].fresh=false;t.now=run.starts+7950;t.e.observe(t.board,t.now);
  assert(t.e.view().skills.fullWeightReady&&t.e.view().ap==1&&t.e.view().units[1].hp==200);t.board[22].fresh=true;t.tick();t.green();assert(t.e.view().units[1].hp==180);
 }
 for(bool upgrade:{false,true}){Trial t(3,upgrade);t.begin(Skill::Breach);t.land();t.begin(Skill::Sword);auto run=t.e.view().skills.run;t.now=run.starts+7950;t.e.observe(t.board,t.now);
  assert(t.e.view().units[1].hp==uint32_t(upgrade?189:190));assert(t.e.view().damageSequence==1&&!t.e.view().skills.fullWeightReady);
 }
 assert(rpgDamage(20,1000,20,false,true)==20);assert(rpgDamage(20,1000,20,true,true)==24);
 assert(rpgDamage(22,1000,20,false,true)==22);assert(rpgDamage(22,1000,20)==18);
 assert(rpgDamage(20,750,20,false,true)==15); // Early rounding gives 13 * 1.20 = 16, which is wrong.
 assert(rpgDamage(21,750,13,true,true)==20);
 std::cout<<"Brakk progression: profiles, weapon, physical Breach, facing/certainty/cancel/duplicate guards, AP/cooldown and Full Weight passed\n";
}

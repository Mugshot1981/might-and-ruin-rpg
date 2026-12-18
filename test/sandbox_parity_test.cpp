#include "combat_fixture.h"
#include "combat_trial.h"
#include "brakk_rules.h"
#include <cassert>
using namespace rpg;
struct CombatPair {
 TileObservation board[TILE_COUNT];CombatEngine dungeon,sandbox;uint32_t now=1000;int origin=-1,target=-1,direction=0;
 CombatPair():dungeon(dungeonGeometry(dungeonRoom(1))),sandbox(dungeonGeometry(dungeonRoom(1))){
  for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
  const auto map=dungeon.geometry();for(int tile=0;tile<TILE_COUNT&&origin<0;++tile)if(map.allowed&(uint64_t(1)<<tile))for(int d=0;d<6;++d){const int a=skillStep(map,tile,d),b=a<0?-1:skillStep(map,a,d);if(a>=0&&b>=0){origin=tile;target=a;direction=d;break;}}
  assert(origin>=0);put(1,target,(direction+3)%6);put(12,origin,direction);
  CombatUnit seeds[COMBAT_MAX_UNITS];auto& h=seeds[0];h.id=h.controller=h.pattern=h.characterId=1;h.tile=target;h.facing=(direction+3)%6;h.stats=CombatStats(80,20);
  auto& m=seeds[1];m.id=2;m.pattern=12;m.team=CombatTeam::Enemy;m.ai=CombatAi::Guardian;m.tile=origin;m.facing=direction;m.stats=mobStats(*monsterDefinition(6),1);
  assert(dungeon.startDungeonRoom(map,seeds,2,123,board,now,nullptr,true)==CombatError::Ok);assert(sandbox.startDungeonRoom(map,seeds,2,123,board,now,nullptr,true)==CombatError::Ok);
  sandbox.configureSandbox(uint16_t(1)<<1);
 }
 void put(int pattern,int tile,int face){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){auto& p=board[tile].match;p.kind=MatchKind::Known;p.patternId=pattern;p.facing=face;}}
 void observe(uint32_t time){now=time;dungeon.observe(board,now);sandbox.observe(board,now);}
 void build(std::initializer_list<uint8_t> talents){
  auto& progress=const_cast<CharacterProgress&>(dungeon.characterProgress(1));assert(progress.gain(24*talents.size(),brakkTrialCurve())||talents.size()==0);assert(sandbox.setSandboxLevel(1,1,progress.level,sandbox.view().revision)==CombatError::Ok);
  for(const auto talent:talents){assert(dungeon.learnTalent(1,1,talent,dungeon.view().revision)==CombatError::Ok);assert(sandbox.learnTalent(1,1,talent,sandbox.view().revision)==CombatError::Ok);}
  // Both contexts use the same actual item definition and equipment transaction.
  assert(dungeon.claimDungeonItem(1,12)==CombatError::Ok);assert(sandbox.giveSandboxItem(1,1,12,sandbox.view().revision)==CombatError::Ok);
  assert(dungeon.changeEquipment(1,1,1,true,dungeon.view().revision)==CombatError::Ok);assert(sandbox.changeEquipment(1,1,1,true,sandbox.view().revision)==CombatError::Ok);
  assert(dungeon.view().units[0].stats.ward==4&&sandbox.view().units[0].stats.ward==4);
  dungeon.beginDungeonCombat(1,false);assert(sandbox.pauseSandbox(false,sandbox.view().revision)==CombatError::Ok);
 }
 void cast(Skill skill){
  if(skill==Skill::MendingLight){const_cast<CombatState&>(dungeon.view()).units[0].hp=25;const_cast<CombatState&>(sandbox.view()).units[0].hp=25;}
  assert(dungeon.previewSkill(1,1,skill,dungeon.view().revision)==CombatError::Ok);assert(sandbox.previewSkill(1,1,skill,sandbox.view().revision)==CombatError::Ok);
  if(dawnSkill(skill)){
   const auto chosen=skill==Skill::MendingLight?1:12;const auto tile=skill==Skill::MendingLight?target:origin;const auto face=skill==Skill::MendingLight?(direction+3)%6:direction;
   put(chosen,-1,face);observe(now+10);put(chosen,tile,face);observe(now+10);
  }
  const uint32_t elapsed=skill==Skill::Sunlance?1200:skill==Skill::MendingLight?1750:dawnSkill(skill)?1050:600;
  for(int n=0;n<(skill==Skill::Sunlance?3:1);++n){const auto ds=dungeon.view().skills.run.starts,ss=sandbox.view().skills.run.starts;
   assert(dungeon.hitSkill(1,1,dungeon.view().revision,ds+elapsed,ds+elapsed,ds)==CombatError::Ok);assert(sandbox.hitSkill(1,1,sandbox.view().revision,ss+elapsed,ss+elapsed,ss)==CombatError::Ok);}
  assert(dungeon.view().units[0].hp==sandbox.view().units[0].hp&&dungeon.view().units[1].hp==sandbox.view().units[1].hp);
  assert(dungeon.view().ap==sandbox.view().ap&&dungeon.view().attacked==sandbox.view().attacked);
  assert(dungeon.view().skills.effect.quality==sandbox.view().skills.effect.quality);
  for(int n=0;n<SKILL_COUNT;++n)assert(dungeon.view().skills.ready[0][n]==sandbox.view().skills.ready[0][n]);
  assert(dungeon.dazzleReduction(2)==sandbox.dazzleReduction(2));
 }
};
int main(){
 {CombatPair p;p.build({});p.cast(Skill::Sword);}
 {CombatPair p;p.build({1,17,17,17,7,2,4});p.cast(Skill::Faultline);}
 {CombatPair p;p.build({9,24,24,24,8,11,12});p.cast(Skill::Sunlance);}
 {CombatPair p;p.build({9,13,14});p.cast(Skill::MendingLight);assert(p.dungeon.view().units[0].hp==35);}
 {CombatPair p;p.build({9,24,24,24,10,15,16});p.cast(Skill::DazzlingLight);assert(p.dungeon.dazzleReduction(2)==25);}
 // The activated dummy executes the same Guardian telegraph/Bash/forced move.
 {CombatPair p;p.build({});assert(p.sandbox.pauseSandbox(true,p.sandbox.view().revision)==CombatError::Ok);assert(p.sandbox.setSandboxDummy(2,true,p.sandbox.view().revision)==CombatError::Ok);assert(p.sandbox.pauseSandbox(false,p.sandbox.view().revision)==CombatError::Ok);
  for(int turn=0;turn<2;++turn){assert(p.dungeon.endTurn(1,1,p.dungeon.view().revision)==CombatError::Ok);assert(p.sandbox.endTurn(1,1,p.sandbox.view().revision)==CombatError::Ok);p.observe(p.now+700);if(!turn)assert(p.dungeon.dungeonCombat().mobs[1].windup&&p.sandbox.dungeonCombat().mobs[1].windup);}
  assert(p.dungeon.view().units[0].hp==p.sandbox.view().units[0].hp&&p.dungeon.view().units[0].hp<80);assert(p.dungeon.view().skills.motion.actor==1&&p.sandbox.view().skills.motion.actor==1);assert(p.dungeon.view().skills.motion.to==p.sandbox.view().skills.motion.to);
 }
 std::cout<<"Sandbox/Dungeon parity: actual Sword, Faultline+upgrades, Sunlance+upgrades, Mending+upgrades, Dazzle+upgrades, item Ward, AP/crit/cooldown and activated Guardian telegraph/Bash/forced destination match\n";
}

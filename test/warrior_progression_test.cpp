#include "combat_fixture.h"
#include "combat_trial.h"
#include "sandbox.h"
#include <cassert>
using namespace rpg;
struct WarriorFixture {
 TileObservation board[TILE_COUNT];GameSession game;CombatTrial trial;uint32_t now=1000;
 WarriorFixture(){for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;uint8_t owner=0;assert(game.join("1234567890abcdef1234567890abcdef",owner)==SessionError::Ok);}
 void put(int pattern,int tile,int face=0){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){auto& p=board[tile].match;p.kind=MatchKind::Known;p.patternId=pattern;p.facing=face;}}
 void tick(){++now;game.observe(board);trial.update(game,board,now);}
 void start(){SandboxConfig config;config.heroes=2;config.count=1;config.monsters[0]=5;uint8_t owners[]={1,1,1,1};assert(trial.startSandbox(game,1,game.generation(),config,owners,123)==CombatError::Ok);tick();put(1,18);put(3,11);tick();put(12,19,3);tick();}
};
int main(){
 CharacterProgress empty;assert(empty.learn(0)==TalentPurchase::Invalid);
 assert(investedArchetypes(0)==0&&canInvestInArchetype(0,"archer"));
 const auto mixed=talentBit(Talent::Breach)|talentBit(Talent::Sunlance);
 assert(investedArchetypes(mixed)==2&&!canInvestInArchetype(mixed,"archer")&&canInvestInArchetype(mixed,"warrior")&&canInvestInArchetype(mixed,"dawnweaver"));
 WarriorFixture f;f.start();auto& e=f.trial.engine();
 assert(e.setSandboxLevel(1,1,20,e.view().revision)==CombatError::Ok);
 const auto other=e.view().units[1];const auto hp=e.view().units[0].hp;const auto ap=e.view().ap;
 assert(e.learnTalent(1,1,7,e.view().revision)==CombatError::TalentPrerequisite);
 assert(e.learnTalent(1,1,17,e.view().revision)==CombatError::TalentPrerequisite);
 assert(e.learnTalent(1,1,1,e.view().revision)==CombatError::Ok);
 for(uint8_t rank=1;rank<=3;++rank){
  const auto points=e.talentPoints(1);const auto revision=e.view().revision;
  assert(e.learnTalent(1,1,17,revision)==CombatError::Ok);
  assert(e.talentPoints(1)==points-1);
  assert(e.learnTalent(1,1,17,revision)==CombatError::Stale);
  if(rank<3){assert(e.learnTalent(1,1,7,e.view().revision)==CombatError::TalentPrerequisite);assert(e.learnTalent(1,1,20,e.view().revision)==CombatError::TalentPrerequisite);}
 }
 assert(e.learnTalent(1,1,17,e.view().revision)==CombatError::TalentKnown);
 assert(!(e.talentsFor(1)&(talentBit(5)|talentBit(6))));
 assert(e.learnTalent(1,1,7,e.view().revision)==CombatError::Ok);
 const auto baseHp=156u;
 for(uint8_t rank=1;rank<=4;++rank){
  assert(e.learnTalent(1,1,20,e.view().revision)==CombatError::Ok);
  assert(e.view().units[0].stats.maxHp==(baseHp*(100+5*rank)+50)/100);
  assert(e.view().units[0].hp==hp);
 }
 assert(e.learnTalent(1,1,20,e.view().revision)==CombatError::TalentKnown);
 assert(e.talentPoints(1)==11&&talentCount(e.talentsFor(1))==9);
 assert(e.view().units[0].stats.armor==(e.characterEquipment(1).totals().armor*115+50)/100);
 assert(e.view().units[1].hp==other.hp&&e.view().units[1].stats.maxHp==other.stats.maxHp&&e.talentsFor(2)==0);
 assert(e.view().ap==ap);
 // Gear changes recompute from raw worn Armor, never from the boosted previous total.
 assert(e.changeEquipment(1,1,2,false,e.view().revision)==CombatError::Ok);
 assert(e.view().units[0].stats.armor==(e.characterEquipment(1).totals().armor*115+50)/100);
 const auto armorWithoutChest=e.view().units[0].stats.armor;
 assert(e.removeSandboxTalent(1,1,20,e.view().revision)==CombatError::Ok);
 assert(e.view().units[0].stats.maxHp==(baseHp*115+50)/100&&e.view().units[0].stats.armor==armorWithoutChest);
 assert(e.learnTalent(1,1,20,e.view().revision)==CombatError::Ok&&e.view().units[0].hp==hp);
 assert(e.removeSandboxTalent(1,1,17,e.view().revision)==CombatError::Ok);
 assert((e.talentsFor(1)&talentBit(17))&&(e.talentsFor(1)&talentBit(18))&&!(e.talentsFor(1)&talentBit(19)));
 assert(!(e.talentsFor(1)&(talentBit(7)|talentBit(20)|talentBit(21)|talentBit(22)|talentBit(23))));
 assert(e.talentPoints(1)==17&&e.view().units[0].stats.maxHp==baseHp&&e.view().units[0].hp==hp);
 assert(e.removeSandboxTalent(1,1,1,e.view().revision)==CombatError::Ok);
 assert(!e.talentsFor(1)&&e.talentPoints(1)==20&&e.view().units[0].stats.armor==e.characterEquipment(1).totals().armor);
 assert(e.learnTalent(1,1,9,e.view().revision)==CombatError::Ok);
 assert(e.basicWeapon(1)&&std::string(e.basicWeapon(1)->icon)=="fighting-stick-01.webp");
 // Removing Health clamps only excess HP; a dead hero remains dead when buying it.
 for(uint8_t id:{1,17,17,17,20})assert(e.learnTalent(1,1,id,e.view().revision)==CombatError::Ok);
 auto& hero=const_cast<CombatState&>(e.view()).units[0];hero.hp=hero.stats.maxHp;
 assert(e.removeSandboxTalent(1,1,20,e.view().revision)==CombatError::Ok&&hero.hp==baseHp);
 hero.hp=0;assert(e.learnTalent(1,1,20,e.view().revision)==CombatError::Ok&&hero.hp==0);
 assert(e.setSandboxLevel(1,1,3,e.view().revision)==CombatError::Ok&&hero.hp==0&&hero.stats.maxHp==88&&hero.stats.armor==e.characterEquipment(1).totals().armor);
 std::cout<<"Warrior progression: Breach/Armor3 gate, optional sides, both branches, ranks/costs, stale requests, no healing/AP change, separate heroes, cascade refunds and equipped-weapon identity passed\n";
}

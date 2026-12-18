#include "combat_profile.h"
#include "bord.h"
#include "room_definition.h"
#include <cstring>
namespace rpg {
CombatGeometry trialGeometry() {
  CombatGeometry g;g.x=bordX;g.y=bordY;g.dx=richtingDX;g.dy=richtingDY;
  g.neighbors=buren;g.neighborCount=aantalBuren;g.allowed=roomBoardMask(trialRoom());return g;
}
CombatStats trialHeroStats() {return CombatStats(100,25);}
CombatStats brakkHeroStats(BrakkProfile profile) {return profile.valid()?CombatStats(76+4*profile.level,profile.upgraded?22:20,0,40,10):CombatStats();}
namespace {
const MobDefinition monsters[]={
 {"goblin-warrior","Goblin Warrior","G",CombatAi::Melee,{CombatStats(15,5),CombatStats(30,10),CombatStats(45,12),CombatStats(60,15)},nullptr},
 {"solar-arcanist","Solar Arcanist","Boss",CombatAi::SolarArcanist,{CombatStats(18,3),CombatStats(18,3),CombatStats(18,3),CombatStats(18,3)},"solar-arcanist-01.webp"},
 {"training-raider","Raider","R",CombatAi::Melee,{CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10)},"solar-arcanist-01.webp"},
 {"raider-minion","Raider Minion","M",CombatAi::Melee,{CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10)},"solar-arcanist-01.webp"},
 {"hive-worker","Worker","W",CombatAi::Worker,{CombatStats(20,5),CombatStats(20,5),CombatStats(20,5),CombatStats(20,5)},"worker-01.webp"},
 {"hive-guardian","Guardian","G",CombatAi::Guardian,{CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25)},"guardian-01.webp"},
 {"hive-burrower","Burrower","B",CombatAi::Burrower,{CombatStats(40,20,0,5),CombatStats(40,20,0,5),CombatStats(40,20,0,5),CombatStats(40,20,0,5)},"burrower-01.webp"},
 {"hive-venomweaver","Venomweaver","V",CombatAi::Venomweaver,{CombatStats(32,12,0,0,15),CombatStats(32,12,0,0,15),CombatStats(32,12,0,0,15),CombatStats(32,12,0,0,15)},"acidweaver-01.webp"},
 {"training-dummy","Training Dummy","T",CombatAi::Melee,{CombatStats(50000,1),CombatStats(50000,1),CombatStats(50000,1),CombatStats(50000,1)},nullptr}
};
}
uint8_t monsterCount(){return sizeof(monsters)/sizeof(monsters[0]);}
const MobDefinition* monsterDefinition(uint8_t id){return id&&id<=monsterCount()?&monsters[id-1]:nullptr;}
bool dungeonMonster(const MobDefinition& mob){return mob.ai==CombatAi::Worker||mob.ai==CombatAi::Guardian||mob.ai==CombatAi::Burrower||mob.ai==CombatAi::Venomweaver;}
bool trainingDummy(const MobDefinition& mob){return mob.type&&std::strcmp(mob.type,"training-dummy")==0;}
bool sandboxMonster(const MobDefinition& mob){return dungeonMonster(mob)||trainingDummy(mob);}
EncounterDefinition brakkEncounter(){static const MobDefinition* const mobs[]={monsterDefinition(3)};return EncounterDefinition(mobs,1,CombatRuleset::BrakkTrial);}
EncounterDefinition brakkMinionEncounter(){static const MobDefinition* const mobs[]={monsterDefinition(4)};return EncounterDefinition(mobs,1,CombatRuleset::BrakkTrial);}
ProgressionCurve brakkTrialCurve(){
  // Accelerated test-arena curve only. 24 XP = one three-minion wave.
  struct TestCurve {uint32_t thresholds[65];TestCurve(){for(uint8_t i=0;i<65;++i)thresholds[i]=24u*i;}};
  static const TestCurve curve;return ProgressionCurve(curve.thresholds,65);
}
uint32_t brakkMinionExperience(){return 8;}
CombatStats mobStats(const MobDefinition& mob,uint8_t heroes) {
  if(heroes<1 || heroes>4) return CombatStats();
  return mob.partyStats[heroes-1];
}
const MobDefinition& goblinWarriorProfile(){return *monsterDefinition(1);}
EncounterDefinition trialEncounter(){static const MobDefinition* const mobs[]={monsterDefinition(1),monsterDefinition(1)};return EncounterDefinition(mobs,2);}
EncounterDefinition solarBossEncounter(){static const MobDefinition* const mobs[]={monsterDefinition(2)};return EncounterDefinition(mobs,1);}
}

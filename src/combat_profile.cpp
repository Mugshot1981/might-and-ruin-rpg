#include "combat_profile.h"
#include "bord.h"
#include "room_definition.h"
namespace rpg {
CombatGeometry trialGeometry() {
  CombatGeometry g;g.x=bordX;g.y=bordY;g.dx=richtingDX;g.dy=richtingDY;
  g.neighbors=buren;g.neighborCount=aantalBuren;g.allowed=roomBoardMask(trialRoom());return g;
}
CombatStats trialHeroStats() {return CombatStats(100,25);}
CombatStats brakkHeroStats(BrakkProfile profile) {return profile.valid()?CombatStats(76+4*profile.level,profile.upgraded?22:20,0,40,10):CombatStats();}
EncounterDefinition brakkEncounter(){
  static const MobDefinition raider={"training-raider","Raider","R",CombatAi::Melee,
    {CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10)},"solar-arcanist-01.webp"};
  static const MobDefinition* const mobs[]={&raider};
  return EncounterDefinition(mobs,1,CombatRuleset::BrakkTrial);
}
EncounterDefinition brakkMinionEncounter(){
  static const MobDefinition minion={"raider-minion","Raider Minion","M",CombatAi::Melee,
    {CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10),CombatStats(40,15,0,20,10)},"solar-arcanist-01.webp"};
  static const MobDefinition* const mobs[]={&minion};
  return EncounterDefinition(mobs,1,CombatRuleset::BrakkTrial);
}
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
const MobDefinition& goblinWarriorProfile() {
  static const MobDefinition value={"goblin-warrior","Goblin Warrior","G",CombatAi::Melee,
    {CombatStats(15,5),CombatStats(30,10),CombatStats(45,12),CombatStats(60,15)},nullptr};
  return value;
}
EncounterDefinition trialEncounter() {
  static const MobDefinition* const mobs[]={&goblinWarriorProfile(),&goblinWarriorProfile()};
  return EncounterDefinition{mobs,uint8_t(sizeof(mobs)/sizeof(mobs[0]))};
}
EncounterDefinition solarBossEncounter(){
  static const MobDefinition boss={"solar-arcanist","Solar Arcanist","Boss",CombatAi::SolarArcanist,
    {CombatStats(18,3),CombatStats(18,3),CombatStats(18,3),CombatStats(18,3)},"solar-arcanist-01.webp"};
  static const MobDefinition* const mobs[]={&boss};
  return EncounterDefinition{mobs,1};
}
}

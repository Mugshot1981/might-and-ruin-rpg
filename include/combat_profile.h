#pragma once
#include "combat_rules.h"
#include "brakk_profile.h"
#include "character_progress.h"
namespace rpg {
struct MobDefinition {
  const char* type;
  const char* name;
  const char* labelPrefix;
  CombatAi ai;
  CombatStats partyStats[4]; // Explicit entries for 1, 2, 3 and 4 heroes.
  const char* portrait; // Existing SD image filename, or nullptr for a label fallback.
};
struct EncounterDefinition {
  const MobDefinition* const* mobs;
  uint8_t count;
  CombatRuleset ruleset;
  EncounterDefinition(const MobDefinition* const* definitions=nullptr,uint8_t number=0,CombatRuleset rules=CombatRuleset::Legacy):mobs(definitions),count(number),ruleset(rules) {}
};
CombatGeometry trialGeometry();
CombatStats trialHeroStats();
CombatStats mobStats(const MobDefinition& mob,uint8_t heroes);
uint8_t monsterCount();
const MobDefinition* monsterDefinition(uint8_t id);
bool dungeonMonster(const MobDefinition& mob);
bool trainingDummy(const MobDefinition& mob);
bool sandboxMonster(const MobDefinition& mob);
const MobDefinition& goblinWarriorProfile();
EncounterDefinition trialEncounter();
EncounterDefinition solarBossEncounter();
CombatStats brakkHeroStats(BrakkProfile profile=BrakkProfile());
EncounterDefinition brakkEncounter();
EncounterDefinition brakkMinionEncounter();
ProgressionCurve brakkTrialCurve();
uint32_t brakkMinionExperience();
}

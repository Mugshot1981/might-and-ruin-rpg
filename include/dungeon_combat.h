#pragma once
#include "combat_rules.h"
#include "trial_skills.h"
namespace rpg {
struct DungeonMobState {
 bool called=false,windup=false,courier=false,courierFight=false;
 uint32_t turn=0,ready=0,arrivedRound=0,buffReady=0;
 int8_t origin=-1,facing=-1;
 uint64_t area=0;
};
struct DungeonCombatState {
 bool exploring=true,paused=false;
 uint8_t incoming=0,pusher=0;
 uint16_t calls=0,pushes=0;
 DungeonMobState mobs[COMBAT_MAX_UNITS];
};
struct DungeonPartyCarry {
 bool valid=false;
 CombatUnit heroes[4];
 uint32_t turns[4]={};
 uint32_t ready[4][SKILL_COUNT]={};
 uint8_t order[6]={1,11,10,0,0,0};
};
}

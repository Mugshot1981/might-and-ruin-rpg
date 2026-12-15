#pragma once
#include "combat_profile.h"
#include "trial_skills.h"
namespace rpg {
struct DungeonPopulation {uint8_t workers=0,guardians=0;bool valid=false;};
struct WorkerRoute {uint8_t labels[5]={};uint8_t count=0;int8_t facing[5]={};};
struct DungeonRoomDefinition {
 const char* name="";bool valid=false;uint8_t count=0;
 int8_t cells[23]={};uint64_t floor=0,blocked=0,walkable=0,gather=0;
 int8_t heroes[4]={-1,-1,-1,-1},workers[3]={-1,-1,-1},guardians[3]={-1,-1,-1};
 int8_t exit=-1;WorkerRoute routes[3];
 int tile(uint8_t label) const {return label>=1&&label<=count?cells[label-1]:-1;}
};
const DungeonRoomDefinition& dungeonRoom(uint8_t index);
DungeonPopulation dungeonPopulation(uint8_t room,uint8_t heroes);
CombatGeometry dungeonGeometry(const DungeonRoomDefinition& room);
bool dungeonVisible(const DungeonRoomDefinition& room,int origin,int facing,int target);
}

#pragma once
#include "physical_core.h"
#include <stdint.h>

namespace rpg {
constexpr uint8_t COMBAT_MAX_UNITS=PATTERN_COUNT;
enum class CombatTeam : uint8_t {Party,Enemy};
enum class CombatAi : uint8_t {None,Melee,SolarArcanist,Worker,Guardian,Burrower,Venomweaver};
enum class Defense : uint8_t {Protected,Normal,Vulnerable};
enum class CombatRuleset : uint8_t {Legacy,BrakkTrial,Dungeon};
inline bool weaponRules(CombatRuleset value){return value==CombatRuleset::BrakkTrial||value==CombatRuleset::Dungeon;}
struct CombatStats {
  uint32_t maxHp=0,damage=0;
  uint32_t armor=0,ward=0;
  int16_t initiative=0;
  CombatStats()=default;
  CombatStats(uint32_t hp,uint32_t hit,int16_t speed=0,uint32_t protection=0,uint32_t magicProtection=0):maxHp(hp),damage(hit),armor(protection),ward(magicProtection),initiative(speed) {}
};
struct CombatUnit {
  uint8_t id=0,controller=0,pattern=0,target=0;
  uint8_t characterId=0,killedBy=0;
  uint32_t experience=0;
  bool experienceAwarded=false;
  CombatTeam team=CombatTeam::Party;
  CombatAi ai=CombatAi::None;
  CombatStats stats;
  uint32_t hp=0;
  bool removed=false,submerged=false;
  int8_t tile=-1,facing=-1;
  int32_t roll=0;
};
inline bool combatPresent(const CombatUnit& unit){return unit.id&&unit.hp&&!unit.submerged;}
struct CombatGeometry {
  const int *x=nullptr,*y=nullptr,*dx=nullptr,*dy=nullptr;
  const uint8_t (*neighbors)[6]=nullptr;
  const uint8_t* neighborCount=nullptr;
  uint64_t allowed=(uint64_t(1)<<TILE_COUNT)-1;
  uint64_t effectFloor=0; // Cosmetic room floor, including furniture; zero uses allowed.
};
uint64_t combatLine(const CombatGeometry& map,int from,int to,uint8_t range=3);
bool usableTile(const TileObservation& tile);
int combatDirection(const CombatGeometry& map,int from,int to);
int combatDistance(const CombatGeometry& map,int from,int to);
bool facesTile(const CombatGeometry& map,int from,int facing,int to);
Defense facingDefense(const CombatGeometry& map,int defender,int facing,int attacker);
uint32_t modifiedDamage(uint32_t base,Defense defense);
void combatRoutes(const CombatGeometry& map,const TileObservation board[TILE_COUNT],
                  const CombatUnit units[COMBAT_MAX_UNITS],uint8_t actor,
                  uint8_t limit,uint8_t costs[TILE_COUNT],int8_t predecessors[TILE_COUNT]=nullptr,bool requireFresh=true,bool blockAllies=false);
}

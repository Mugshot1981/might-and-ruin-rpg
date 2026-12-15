#pragma once
#include "equipment.h"
#include "physical_core.h"
namespace rpg {
// Encounter-specific roll; shared item and ground storage stay independent of AI.
uint8_t rollRaiderItem(uint32_t& randomState);
struct LootPickup {uint8_t count=0,lastItem=0;};
class GroundLoot {
 public:
  void clear();
  bool add(int tile,uint8_t item);
  uint32_t count(int tile,uint8_t item) const;
  bool hasItems(int tile) const;
  LootPickup collect(int tile,CharacterEquipment& equipment);
 private:
  // Kept in the long-lived trial, never in copied combat state or HTTP-task temporaries.
  uint32_t items_[TILE_COUNT][ITEM_COUNT]={};
};
}

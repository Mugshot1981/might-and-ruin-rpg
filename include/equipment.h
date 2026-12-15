#pragma once
#include <stdint.h>

namespace rpg {
constexpr uint8_t EQUIPMENT_SLOTS=14;
constexpr uint8_t BAG_CAPACITY=10;
constexpr uint8_t STARTER_ITEM_COUNT=4;
constexpr uint8_t ITEM_COUNT=24;
enum class GearSlot : uint8_t {Head,Shoulders,Chest,Wrists,Hands,Waist,Legs,Feet,Neck,Back,RingOne,RingTwo,MainHand,OffHand,None=255};
enum class ItemRarity : uint8_t {Junk,Common,Uncommon,Rare,Epic,Legendary};
const char* itemRarityName(ItemRarity rarity);
enum class EquipmentError : uint8_t {Ok,Invalid,Empty,Full};
struct GearSlotDefinition {const char* key;const char* name;};
struct ItemDefinition {
  uint8_t id;
  GearSlot slot;
  const char* name;
  const char* icon;
  const char* type;
  const char* description;
  uint16_t damage,armor,ward;
  ItemRarity rarity;
  uint16_t value;
  uint8_t range;
  uint16_t heal;
  bool twoHanded;
};
struct EquipmentTotals {uint32_t damage=0,armor=0,ward=0;};
const GearSlotDefinition* gearSlotDefinition(uint8_t slot);
const ItemDefinition* itemDefinition(uint8_t id);
bool itemFits(const ItemDefinition& item,uint8_t slot);
// Character-owned items, independent of avatar, archetype and per-run gold.
// This increment has no class restrictions or future armor-training rules.
struct CharacterEquipment {
  uint8_t equipped[EQUIPMENT_SLOTS]={};
  uint8_t bag[BAG_CAPACITY]={};
  uint16_t quantities[BAG_CAPACITY]={};
  uint32_t sequence=0;
  explicit CharacterEquipment(bool starter=true);
  EquipmentTotals totals() const;
  uint16_t quantity(uint8_t bagSlot) const;
  EquipmentError receive(uint8_t item);
  EquipmentError consume(uint8_t bagSlot,uint8_t expectedItem);
  EquipmentError discard(uint8_t bagSlot,uint8_t expectedItem);
  EquipmentError equip(uint8_t bagSlot);
  EquipmentError unequip(uint8_t gearSlot);
  EquipmentError move(uint8_t from,bool fromBag,uint8_t to,bool toBag);
 private:
  void changed(){if(!++sequence)++sequence;}
};
}

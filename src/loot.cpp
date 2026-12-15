#include "loot.h"
#include <cstring>
namespace rpg {
namespace {
uint32_t randomBelow(uint32_t& state,uint32_t limit){
  if(!state)state=0x9e3779b9u;
  state^=state<<13;state^=state>>17;state^=state<<5;
  return state%limit;
}
}
uint8_t rollRaiderItem(uint32_t& state){
  const auto chance=randomBelow(state,10000);
  ItemRarity quality;
  if(chance<5000)quality=ItemRarity::Junk;
  else if(chance<6000)quality=ItemRarity::Common;
  else if(chance<6500)quality=ItemRarity::Uncommon;
  else if(chance<6650)quality=ItemRarity::Rare;
  else return 0;
  uint8_t size=0;
  for(uint8_t id=STARTER_ITEM_COUNT+1;id<=22;++id)if(itemDefinition(id)->rarity==quality)++size;
  if(!size)return 0;
  uint32_t index=randomBelow(state,size);
  for(uint8_t id=STARTER_ITEM_COUNT+1;id<=22;++id)
    if(itemDefinition(id)->rarity==quality&&index--==0)return id;
  return 0;
}
void GroundLoot::clear(){std::memset(items_,0,sizeof(items_));}
bool GroundLoot::add(int tile,uint8_t item){
  if(tile<0||tile>=TILE_COUNT||!itemDefinition(item)||items_[tile][item-1]==UINT32_MAX)return false;
  ++items_[tile][item-1];return true;
}
uint32_t GroundLoot::count(int tile,uint8_t item) const {
  return tile>=0&&tile<TILE_COUNT&&item>=1&&item<=ITEM_COUNT?items_[tile][item-1]:0;
}
bool GroundLoot::hasItems(int tile) const {
  if(tile<0||tile>=TILE_COUNT)return false;
  for(auto value:items_[tile])if(value)return true;
  return false;
}
LootPickup GroundLoot::collect(int tile,CharacterEquipment& equipment){
  LootPickup result;if(tile<0||tile>=TILE_COUNT)return result;
  while(result.count<BAG_CAPACITY){
    uint8_t best=0;
    for(uint8_t id=1;id<=ITEM_COUNT;++id)if(items_[tile][id-1]&&
       (!best||itemDefinition(id)->rarity>itemDefinition(best)->rarity))best=id;
    if(!best||equipment.receive(best)!=EquipmentError::Ok)break;
    --items_[tile][best-1];++result.count;if(!result.lastItem)result.lastItem=best;
  }
  return result;
}
}

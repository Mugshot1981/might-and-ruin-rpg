#include "equipment.h"

namespace rpg {
const char* itemRarityName(ItemRarity rarity){
  static const char* names[]={"junk","common","uncommon","rare","epic","legendary"};
  const auto id=static_cast<uint8_t>(rarity);return id<6?names[id]:"common";
}
const GearSlotDefinition* gearSlotDefinition(uint8_t slot){
  static const GearSlotDefinition slots[]={
    {"head","Head"},{"shoulders","Shoulders"},{"chest","Chest"},{"wrists","Wrists"},
    {"hands","Hands"},{"waist","Waist"},{"legs","Legs"},{"feet","Feet"},
    {"neck","Neck"},{"back","Back"},{"ring-1","Ring 1"},{"ring-2","Ring 2"},
    {"main-hand","Main hand"},{"off-hand","Off hand"}
  };
  return slot<EQUIPMENT_SLOTS?&slots[slot]:nullptr;
}
const ItemDefinition* itemDefinition(uint8_t id){
  static const ItemDefinition items[]={
    {1,GearSlot::MainHand,"Fighting Stick","fighting-stick-01.webp","Weapon","A sturdy wooden stick for close combat.",20,0,0,ItemRarity::Common,0,1,0,false},
    {2,GearSlot::Chest,"Simple Tunic","starter-tunic-01.webp","Light armor","A plain cloth tunic. Gives a little protection.",0,5,0,ItemRarity::Common,0,0,0,false},
    {3,GearSlot::Legs,"Worn Trousers","worn-trousers-01.webp","Light armor","Worn cloth trousers with stitched repairs.",0,3,0,ItemRarity::Common,0,0,0,false},
    {4,GearSlot::Feet,"Simple Shoes","simple-shoes-01.webp","Light armor","Simple leather shoes that offer a little protection.",0,2,0,ItemRarity::Common,0,0,0,false},
    {5,GearSlot::None,"Torn Cloth","torn-cloth-01.webp","Junk","A torn scrap of linen.",0,0,0,ItemRarity::Junk,1,0,0,false},
    {6,GearSlot::None,"Cracked Bone","cracked-bone-01.webp","Junk","A cracked dry animal bone.",0,0,0,ItemRarity::Junk,1,0,0,false},
    {7,GearSlot::None,"Broken Buckle","broken-buckle-01.webp","Junk","A broken bronze buckle.",0,0,0,ItemRarity::Junk,1,0,0,false},
    {8,GearSlot::None,"Chipped Figurine","chipped-figurine-01.webp","Junk","A small chipped stone bird.",0,0,0,ItemRarity::Junk,2,0,0,false},
    {9,GearSlot::MainHand,"Raider's Club","raiders-club-01.webp","Weapon","A rough wooden club with a leather grip.",22,0,0,ItemRarity::Common,0,1,0,false},
    {10,GearSlot::Chest,"Patched Vest","patched-vest-01.webp","Light armor","A cloth vest with hand-stitched repairs.",0,7,0,ItemRarity::Common,0,0,0,false},
    {11,GearSlot::Wrists,"Leather Wraps","leather-wraps-01.webp","Light armor","Soft leather wraps for the wrists.",0,2,0,ItemRarity::Common,0,0,0,false},
    {12,GearSlot::Neck,"Faded Charm","faded-charm-02.webp","Ward charm","A faded bone charm with a protective carving.",0,0,4,ItemRarity::Common,0,0,0,false},
    {13,GearSlot::MainHand,"Ironbound Club","ironbound-club-01.webp","Weapon","Iron bands strengthen this wooden club.",24,0,0,ItemRarity::Uncommon,0,1,0,false},
    {14,GearSlot::Chest,"Reinforced Vest","reinforced-vest-01.webp","Light armor","Leather panels reinforce this cloth vest.",0,10,0,ItemRarity::Uncommon,0,0,0,false},
    {15,GearSlot::Legs,"Stitched Trousers","stitched-trousers-01.webp","Light armor","Strong seams and leather patches protect the legs.",0,6,0,ItemRarity::Uncommon,0,0,0,false},
    {16,GearSlot::Feet,"Raider Boots","raider-boots-01.webp","Light armor","Sturdy leather boots with reinforced toes.",0,5,0,ItemRarity::Uncommon,0,0,0,false},
    {17,GearSlot::Wrists,"Hardened Bracers","hardened-bracers-01.webp","Light armor","Shaped leather bracers with secure straps.",0,4,0,ItemRarity::Uncommon,0,0,0,false},
    {18,GearSlot::Neck,"Etched Charm","etched-charm-01.webp","Ward charm","A bronze charm with a deeply etched protective mark.",0,0,10,ItemRarity::Uncommon,0,0,0,false},
    {19,GearSlot::MainHand,"Splitter","splitter-01.webp","Weapon","A broad ironbound club with a carved V mark.",28,0,0,ItemRarity::Rare,0,1,0,false},
    {20,GearSlot::Chest,"Veteran's Vest","veterans-vest-01.webp","Light armor","A well-made vest with quilted leather panels.",0,14,0,ItemRarity::Rare,0,0,0,false},
    {21,GearSlot::RingOne,"Warding Ring","warding-ring-01.webp","Ward charm","A metal ring set with pale protective quartz.",0,0,12,ItemRarity::Rare,0,0,0,false},
    {22,GearSlot::Neck,"Runebound Charm","runebound-charm-01.webp","Ward charm","A carved ivory stone held in a bronze setting.",0,0,18,ItemRarity::Rare,0,0,0,false},
    {23,GearSlot::MainHand,"Caravan Shortbow","caravan-shortbow-01.webp","Two-handed bow","A wooden bow. Lift and replace an enemy in the forward fan, up to three hexes away. Shoot when your ring is green.",20,0,0,ItemRarity::Common,0,3,0,true},
    {24,GearSlot::None,"Healing Potion","healing-potion-01.webp","Potion","Drink during your turn to restore up to 40 HP. Costs 1 AP.",0,0,0,ItemRarity::Common,0,0,40,false}
  };
  return id>=1&&id<=ITEM_COUNT?&items[id-1]:nullptr;
}
bool itemFits(const ItemDefinition& item,uint8_t slot){
  if(slot>=EQUIPMENT_SLOTS)return false;
  return static_cast<uint8_t>(item.slot)==slot||
    ((item.slot==GearSlot::RingOne||item.slot==GearSlot::RingTwo)&&
     (slot==static_cast<uint8_t>(GearSlot::RingOne)||slot==static_cast<uint8_t>(GearSlot::RingTwo)));
}
CharacterEquipment::CharacterEquipment(bool starter){
  if(starter)for(uint8_t id=1;id<=STARTER_ITEM_COUNT;++id){const auto& item=*itemDefinition(id);equipped[static_cast<uint8_t>(item.slot)]=id;}
}
EquipmentTotals CharacterEquipment::totals() const {
  EquipmentTotals result;
  for(uint8_t slot=0;slot<EQUIPMENT_SLOTS;++slot){
    const auto* item=itemDefinition(equipped[slot]);
    if(item&&itemFits(*item,slot)){result.damage+=item->damage;result.armor+=item->armor;result.ward+=item->ward;}
  }
  return result;
}
uint16_t CharacterEquipment::quantity(uint8_t slot) const {
  if(slot>=BAG_CAPACITY||!bag[slot])return 0;
  const auto* item=itemDefinition(bag[slot]);
  return item&&item->heal&&quantities[slot]?quantities[slot]:1;
}
EquipmentError CharacterEquipment::receive(uint8_t id){
  const auto* item=itemDefinition(id);if(!item)return EquipmentError::Invalid;
  if(item->heal)for(uint8_t slot=0;slot<BAG_CAPACITY;++slot)if(bag[slot]==id&&quantity(slot)<UINT16_MAX){quantities[slot]=quantity(slot)+1;changed();return EquipmentError::Ok;}
  for(uint8_t slot=0;slot<BAG_CAPACITY;++slot)if(!bag[slot]){bag[slot]=id;quantities[slot]=1;changed();return EquipmentError::Ok;}
  return EquipmentError::Full;
}
EquipmentError CharacterEquipment::discard(uint8_t slot,uint8_t expected){
  if(slot>=BAG_CAPACITY||!itemDefinition(expected))return EquipmentError::Invalid;
  if(!bag[slot])return EquipmentError::Empty;
  if(bag[slot]!=expected)return EquipmentError::Invalid;
  bag[slot]=0;quantities[slot]=0;changed();return EquipmentError::Ok;
}
EquipmentError CharacterEquipment::consume(uint8_t slot,uint8_t expected){
  const auto* item=itemDefinition(expected);
  if(slot>=BAG_CAPACITY||!item||!item->heal||bag[slot]!=expected)return EquipmentError::Invalid;
  const auto count=quantity(slot);if(!count)return EquipmentError::Empty;
  quantities[slot]=count-1;if(!quantities[slot])bag[slot]=0;changed();return EquipmentError::Ok;
}
EquipmentError CharacterEquipment::equip(uint8_t slot){
  if(slot>=BAG_CAPACITY)return EquipmentError::Invalid;
  if(!bag[slot])return EquipmentError::Empty;
  const auto* item=itemDefinition(bag[slot]);if(!item||static_cast<uint8_t>(item->slot)>=EQUIPMENT_SLOTS)return EquipmentError::Invalid;
  auto to=static_cast<uint8_t>(item->slot);
  if(item->slot==GearSlot::RingOne&&equipped[to]&&!equipped[11])to=11;
  return move(slot,true,to,false);
}
EquipmentError CharacterEquipment::unequip(uint8_t slot){
  if(slot>=EQUIPMENT_SLOTS)return EquipmentError::Invalid;
  if(!equipped[slot])return EquipmentError::Empty;
  for(uint8_t to=0;to<BAG_CAPACITY;++to)if(!bag[to])return move(slot,false,to,true);
  return EquipmentError::Full;
}
EquipmentError CharacterEquipment::move(uint8_t from,bool fromBag,uint8_t to,bool toBag){
  if(from>=(fromBag?BAG_CAPACITY:EQUIPMENT_SLOTS)||to>=(toBag?BAG_CAPACITY:EQUIPMENT_SLOTS)||(fromBag==toBag&&from==to))return EquipmentError::Invalid;
  auto& source=fromBag?bag[from]:equipped[from];auto& dest=toBag?bag[to]:equipped[to];
  if(!source)return EquipmentError::Empty;
  const auto* a=itemDefinition(source);const auto* b=itemDefinition(dest);
  if(!a||(dest&&!b)||(!fromBag&&!itemFits(*a,from))||(!toBag&&!itemFits(*a,to))||(b&&!toBag&&!itemFits(*b,to))||(b&&!fromBag&&!itemFits(*b,from)))return EquipmentError::Invalid;
  const uint16_t sourceCount=fromBag?quantity(from):1,destCount=toBag?quantity(to):(dest?1:0);
  if(fromBag&&toBag&&source==dest&&a->heal){
    if(uint32_t(sourceCount)+destCount>UINT16_MAX)return EquipmentError::Full;
    quantities[to]=sourceCount+destCount;source=0;quantities[from]=0;changed();return EquipmentError::Ok;
  }
  const auto old=dest;dest=source;source=old;
  const auto* main=itemDefinition(equipped[12]);
  if(main&&main->twoHanded&&equipped[13]){source=dest;dest=old;return EquipmentError::Invalid;}
  if(toBag)quantities[to]=sourceCount;
  if(fromBag)quantities[from]=destCount;
  changed();return EquipmentError::Ok;
}
}

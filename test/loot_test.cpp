#include "loot.h"
#include <cassert>
#include <iostream>
#include <cmath>
using namespace rpg;
int main(){
  CharacterEquipment gear;
  assert(gear.totals().damage==20&&gear.totals().armor==10&&gear.totals().ward==0);
  unsigned pools[6]={};
  for(uint8_t id=STARTER_ITEM_COUNT+1;id<=22;++id){
    const auto& item=*itemDefinition(id);++pools[static_cast<uint8_t>(item.rarity)];
    assert((item.slot==GearSlot::None)==(item.rarity==ItemRarity::Junk));
  }
  assert(pools[0]==4&&pools[1]==4&&pools[2]==6&&pools[3]==4&&!pools[4]&&!pools[5]);
  assert(gear.receive(12)==EquipmentError::Ok&&gear.equip(0)==EquipmentError::Ok&&gear.totals().ward==4);
  assert(gear.receive(21)==EquipmentError::Ok&&gear.move(0,true,11,false)==EquipmentError::Ok&&gear.totals().ward==16);
  assert(gear.receive(21)==EquipmentError::Ok&&gear.move(0,true,10,false)==EquipmentError::Ok&&gear.totals().ward==28);
  assert(gear.receive(5)==EquipmentError::Ok);const auto sequence=gear.sequence;
  assert(gear.equip(0)==EquipmentError::Invalid&&gear.move(0,true,2,false)==EquipmentError::Invalid&&gear.sequence==sequence);
  assert(gear.discard(0,6)==EquipmentError::Invalid&&gear.sequence==sequence&&gear.bag[0]==5);
  assert(gear.discard(0,5)==EquipmentError::Ok&&!gear.bag[0]);
  GroundLoot ground;assert(!ground.add(-1,5)&&!ground.add(TILE_COUNT,5)&&!ground.add(2,0));
  assert(ground.add(2,5)&&ground.add(2,19)&&ground.add(2,19)&&ground.add(3,12));
  for(auto& cell:gear.bag)cell=5;
  assert(!ground.collect(2,gear).count&&ground.count(2,19)==2&&ground.count(2,5)==1);
  assert(gear.discard(4,5)==EquipmentError::Ok);
  auto picked=ground.collect(2,gear);assert(picked.count==1&&picked.lastItem==19&&gear.bag[4]==19&&ground.count(2,19)==1&&ground.count(2,5)==1);
  assert(!ground.collect(2,gear).count);assert(ground.count(3,12)==1);
  assert(gear.discard(6,5)==EquipmentError::Ok);picked=ground.collect(2,gear);assert(picked.count==1&&picked.lastItem==19&&!ground.count(2,19));
  assert(gear.discard(7,5)==EquipmentError::Ok);assert(ground.collect(2,gear).count==1&&!ground.hasItems(2));
  assert(!ground.collect(2,gear).count&&ground.hasItems(3));ground.clear();assert(!ground.hasItems(3));
  uint32_t random=0x5ab1e7u;unsigned quality[7]={},itemCounts[ITEM_COUNT+1]={};
  const unsigned rolls=1000000;
  for(unsigned n=0;n<rolls;++n){const auto id=rollRaiderItem(random);assert(!id||(id>STARTER_ITEM_COUNT&&id<=22));++itemCounts[id];++quality[id?static_cast<unsigned>(itemDefinition(id)->rarity):6];}
  const double expected[7]={.50,.10,.05,.015,0,0,.335};
  for(unsigned i=0;i<7;++i)assert(std::abs(double(quality[i])/rolls-expected[i])<.0025);
  for(uint8_t id=STARTER_ITEM_COUNT+1;id<=22;++id){const auto q=static_cast<uint8_t>(itemDefinition(id)->rarity);const double mean=double(quality[q])/pools[q];assert(std::abs(itemCounts[id]-mean)<mean*.15);}
  std::cout<<"Loot:18item pools,0startWard,ring compatibility,junk refusal,exact discard,full-bag ground retention,rare-first pickup,item conservation and66.5%/1.5%Rare cascade distribution passed\n";
}

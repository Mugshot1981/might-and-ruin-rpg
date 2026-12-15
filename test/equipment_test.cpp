#include "equipment.h"
#include <cassert>
#include <iostream>

using namespace rpg;
namespace {
unsigned count(const CharacterEquipment& e,uint8_t id){unsigned n=0;for(auto v:e.equipped)n+=v==id;for(auto v:e.bag)n+=v==id;return n;}
void same(const CharacterEquipment& a,const CharacterEquipment& b){
  assert(a.sequence==b.sequence);for(int i=0;i<14;++i)assert(a.equipped[i]==b.equipped[i]);for(int i=0;i<10;++i)assert(a.bag[i]==b.bag[i]);
}
}
int main(){
  CharacterEquipment heroes[4];
  for(auto& e:heroes){assert(e.totals().damage==20&&e.totals().armor==10);for(uint8_t id=1;id<=4;++id)assert(count(e,id)==1);}
  auto& e=heroes[0];
  assert(e.unequip(static_cast<uint8_t>(GearSlot::Chest))==EquipmentError::Ok);
  assert(e.totals().armor==5&&e.bag[0]==2&&e.sequence==1);
  const auto after=e;assert(e.unequip(static_cast<uint8_t>(GearSlot::Chest))==EquipmentError::Empty);same(e,after);
  assert(e.equip(0)==EquipmentError::Ok&&e.totals().armor==10&&e.bag[0]==0&&e.sequence==2);
  for(auto slot:{GearSlot::Chest,GearSlot::Legs,GearSlot::Feet})assert(e.unequip(static_cast<uint8_t>(slot))==EquipmentError::Ok);
  assert(e.totals().armor==0&&e.totals().damage==20);
  assert(e.unequip(static_cast<uint8_t>(GearSlot::MainHand))==EquipmentError::Ok&&e.totals().damage==0);
  for(uint8_t id=1;id<=4;++id)assert(count(e,id)==1);
  for(int i=1;i<4;++i)assert(heroes[i].totals().armor==10&&heroes[i].totals().damage==20&&heroes[i].sequence==0);
  for(uint8_t i=0;i<10;++i)if(e.bag[i])assert(e.equip(i)==EquipmentError::Ok);
  assert(e.totals().damage==20&&e.totals().armor==10);
  const auto before=e;assert(e.equip(10)==EquipmentError::Invalid);assert(e.unequip(14)==EquipmentError::Invalid);assert(e.equip(0)==EquipmentError::Empty);same(e,before);
  for(auto& cell:e.bag)cell=2;
  const auto full=e;assert(e.unequip(static_cast<uint8_t>(GearSlot::Feet))==EquipmentError::Full);same(e,full);
  const auto tunics=count(e,2);assert(e.equip(6)==EquipmentError::Ok&&count(e,2)==tunics&&e.bag[6]==2&&e.totals().armor==10);
  e.sequence=UINT32_MAX;assert(e.equip(6)==EquipmentError::Ok&&e.sequence==1);
  CharacterEquipment naked(false);assert(!naked.totals().armor&&!naked.totals().damage);
  CharacterEquipment drag;
  const auto chest=static_cast<uint8_t>(GearSlot::Chest),feet=static_cast<uint8_t>(GearSlot::Feet);
  assert(drag.move(chest,false,8,true)==EquipmentError::Ok&&drag.bag[8]==2&&!drag.bag[0]&&drag.totals().armor==5);
  assert(drag.move(8,true,3,true)==EquipmentError::Ok&&drag.bag[3]==2&&!drag.bag[8]);
  auto intact=drag;
  assert(drag.move(3,true,feet,false)==EquipmentError::Invalid);same(drag,intact);
  assert(drag.move(feet,false,3,true)==EquipmentError::Invalid);same(drag,intact);
  assert(drag.move(3,true,3,true)==EquipmentError::Invalid);same(drag,intact);
  assert(drag.move(10,true,chest,false)==EquipmentError::Invalid);same(drag,intact);
  assert(drag.move(14,false,3,true)==EquipmentError::Invalid);same(drag,intact);
  assert(drag.move(0,true,9,true)==EquipmentError::Empty);same(drag,intact);
  assert(drag.move(3,true,chest,false)==EquipmentError::Ok&&drag.totals().armor==10&&drag.sequence==3);
  for(auto& cell:drag.bag)cell=2;
  auto tunicCount=count(drag,2);
  assert(drag.move(9,true,chest,false)==EquipmentError::Ok&&count(drag,2)==tunicCount&&drag.bag[9]==2);
  assert(drag.move(chest,false,6,true)==EquipmentError::Ok&&count(drag,2)==tunicCount&&drag.equipped[chest]==2);
  drag.bag[0]=1;drag.bag[1]=4;intact=drag;
  assert(drag.move(0,true,1,true)==EquipmentError::Ok&&drag.bag[0]==4&&drag.bag[1]==1);
  for(uint8_t id=1;id<=4;++id)assert(count(drag,id)==count(intact,id));
  std::cout<<"Equipment: shared starter sets, real derived totals, item conservation, full-bag atomic swaps, rejected operations and character isolation passed\n";
}

#include "equipment.h"
#include <cassert>
#include <iostream>
using namespace rpg;
int main(){
 CharacterEquipment e;assert(e.receive(23)==EquipmentError::Ok);assert(e.receive(24)==EquipmentError::Ok);assert(e.receive(24)==EquipmentError::Ok);assert(e.receive(24)==EquipmentError::Ok);
 assert(e.bag[0]==23&&e.bag[1]==24&&e.quantity(1)==3&&e.quantity(2)==0);
 assert(e.move(1,true,8,true)==EquipmentError::Ok&&e.bag[8]==24&&e.quantity(8)==3&&!e.bag[1]);
 assert(e.equip(8)==EquipmentError::Invalid&&e.quantity(8)==3);
 assert(e.equip(0)==EquipmentError::Ok&&e.equipped[12]==23&&e.bag[0]==1&&e.totals().damage==20);
 assert(itemDefinition(23)->range==3&&itemDefinition(23)->twoHanded&&itemDefinition(24)->heal==40);
 assert(e.consume(8,24)==EquipmentError::Ok&&e.quantity(8)==2);
 assert(e.consume(8,23)==EquipmentError::Invalid&&e.quantity(8)==2);
 assert(e.move(8,true,2,true)==EquipmentError::Ok&&e.quantity(2)==2&&!e.bag[8]);
 assert(e.discard(2,24)==EquipmentError::Ok&&!e.bag[2]&&!e.quantity(2));
 assert(e.equip(0)==EquipmentError::Ok&&e.equipped[12]==1&&e.bag[0]==23);
 CharacterEquipment stack(false);for(unsigned n=0;n<65536;++n)assert(stack.receive(24)==EquipmentError::Ok);
 assert(stack.quantity(0)==65535&&stack.quantity(1)==1);
 const auto sequence=stack.sequence;assert(stack.move(1,true,0,true)==EquipmentError::Full&&stack.sequence==sequence&&stack.quantity(0)==65535&&stack.quantity(1)==1);
 assert(stack.consume(0,24)==EquipmentError::Ok&&stack.move(1,true,0,true)==EquipmentError::Ok&&stack.quantity(0)==65535&&!stack.bag[1]);
 for(unsigned n=0;n<9;++n)assert(stack.receive(5)==EquipmentError::Ok);
 assert(stack.receive(24)==EquipmentError::Full&&stack.consume(0,24)==EquipmentError::Ok&&stack.receive(24)==EquipmentError::Ok&&stack.quantity(0)==65535);
 assert(stack.discard(0,24)==EquipmentError::Ok&&!stack.bag[0]&&!stack.quantity(0));
 assert(stack.receive(24)==EquipmentError::Ok&&stack.consume(0,24)==EquipmentError::Ok&&!stack.bag[0]&&!stack.quantity(0));
 std::cout<<"Weapons equipment: potion stack, exact move, one-copy consumption, invalid/gear refusal, bow swap and starter conservation passed\n";
}

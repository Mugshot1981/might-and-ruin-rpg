#include "brakk_rules.h"
#include <cassert>
#include <iostream>
#include <climits>
int main(){
 using namespace rpg;
 assert(rpgDamage(20,500,20)==8);
 assert(rpgDamage(20,750,20)==13);
 assert(rpgDamage(20,1000,20)==17);
 assert(rpgDamage(20,1500,20)==25);
 assert(rpgDamage(20,1000,20,true)==20);
 assert(rpgDamage(20,1500,20,true)==30);
 assert(rpgDamage(20,1000,40)==14);
 assert(rpgDamage(24,1000,10)==22);
 assert(executionPermille(90)==1500);
 assert(executionPermille(180)==1000);
 assert(executionPermille(400)==750);
 assert(executionPermille(800)==500);
 for(int e=1;e<1000;++e)assert(executionPermille(e)<=executionPermille(e-1));
 assert(executionQuality(90)==4&&executionQuality(91)!=4);
 assert(faultlineError(0,200)==0&&faultlineError(1,200)==400&&faultlineError(2,200)==800);
 assert(faultlineError(1,600)==0&&faultlineError(0,600)==400);
 assert(executionPermille(faultlineError(0,-1))==500);
 assert(rpgDamage(UINT32_MAX,1500,UINT32_MAX)>0);
 assert(rpgDamage(UINT32_MAX,1500,0,true)==UINT32_MAX);
 assert(executionColor(90).green==255&&executionColor(800).red>executionColor(800).green);
 std::cout<<"Brakk rules: graded damage, rear, Armor/Ward, rounding, overflow bounds and shared wave/color anchors passed\n";
}

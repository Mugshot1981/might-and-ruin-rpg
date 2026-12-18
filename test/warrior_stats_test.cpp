#include "combat_fixture.h"
#include "brakk_rules.h"
#include <cassert>
using namespace rpg;
int main(){
 CombatFixture f(1);auto& e=f.engine;f.seeds[0].characterId=1;
 const int direction=skillDirection(trialGeometry(),f.seeds[0].tile,f.seeds[4].tile);assert(direction>=0);f.seeds[0].facing=direction;f.put(1,f.seeds[0].tile,direction);
 assert(e.startDungeonRoom(trialGeometry(),f.seeds,2,123,f.board,0,nullptr,true)==CombatError::Ok);
 auto& progress=const_cast<CharacterProgress&>(e.characterProgress(1));assert(progress.gain(24*19,brakkTrialCurve())&&progress.level==20);
 for(uint8_t id:{1,17,17,17,20,20,20,20})assert(e.learnTalent(1,1,id,e.view().revision)==CombatError::Ok);
 auto& hero=const_cast<CombatState&>(e.view()).units[0];hero.hp=100;
 assert(hero.stats.maxHp==187&&hero.stats.armor==12);
 e.beginDungeonCombat(1,false);auto& enemy=const_cast<CombatState&>(e.view()).units[4];enemy.hp=1;enemy.experience=24;
 assert(e.previewSkill(1,1,Skill::Sword,e.view().revision)==CombatError::Ok);const auto run=e.view().skills.run;f.now=run.starts+((direction-run.facing+6)%6)*400+200;
 assert(e.hitSkill(1,1,e.view().revision,f.now,f.now)==CombatError::Ok);
 assert(progress.level==21&&hero.stats.maxHp==192&&hero.hp==100&&hero.stats.armor==12);
 auto carry=e.captureDungeonParty();assert(carry.valid);
 e.stop();assert(e.startDungeonRoom(trialGeometry(),f.seeds,2,123,f.board,f.now,&carry,false)==CombatError::Ok);
 assert(e.view().units[0].stats.maxHp==192&&e.view().units[0].stats.armor==12&&e.view().units[0].hp==100);
 CombatUnit carried[COMBAT_MAX_UNITS];for(int i=0;i<COMBAT_MAX_UNITS;++i)carried[i]=e.view().units[i];carry=e.captureDungeonParty();
 e.stop();assert(e.startDungeonRoom(trialGeometry(),carried,2,123,f.board,f.now,&carry,false)==CombatError::Ok);
 assert(e.view().units[0].stats.maxHp==192&&e.view().units[0].stats.armor==12&&e.view().units[0].hp==100);
 e.stop();assert(e.startDungeonRoom(trialGeometry(),f.seeds,2,123,f.board,f.now,nullptr,true)==CombatError::Ok);
 assert(!e.talentsFor(1)&&e.characterProgress(1).level==1&&e.view().units[0].stats.maxHp==80&&e.view().units[0].stats.armor==10);
 std::cout<<"Warrior stats: real earned level-up scales Health without healing; raw and already boosted room seeds retain HP/Armor without compounding; fresh Dungeon resets bonuses passed\n";
}

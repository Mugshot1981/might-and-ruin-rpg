#include "combat_fixture.h"
#include "dungeon_combat.h"
#include "dungeon_definition.h"
#include <cassert>
using namespace rpg;
int main(){
 CombatFixture f(1);const auto& room=dungeonRoom(0);for(auto& t:f.board)t.match=PatternMatch();
 f.seeds[0].tile=room.heroes[0];f.seeds[0].characterId=1;f.seeds[0].facing=0;f.seeds[0].stats=CombatStats(80,20);
 f.seeds[4].tile=room.workers[1];f.seeds[4].facing=0;f.seeds[4].ai=CombatAi::Worker;f.seeds[4].stats=CombatStats(20,5);f.seeds[4].experience=8;
 f.put(1,f.seeds[0].tile,0);f.put(2,f.seeds[4].tile,0);
 auto& e=f.engine;assert(e.startDungeonRoom(dungeonGeometry(room),f.seeds,2,123,f.board,0,nullptr,true)==CombatError::Ok);
 auto& s=const_cast<CombatState&>(e.view());assert(e.dungeonCombat().exploring&&s.active==1&&s.ap==2);
 const auto& gear=e.characterEquipment(1);assert(gear.equipped[12]==1&&gear.bag[0]==24&&gear.quantity(0)==3&&s.units[0].stats.ward==0);
 assert(e.canChangeEquipment(1));assert(e.consumePotion(1,1,0,24,s.revision)==CombatError::FullHealth);
 e.beginDungeonCombat(1,true);assert(!e.dungeonCombat().exploring&&s.active==1&&s.ap==1&&s.attacked&&!e.canChangeEquipment(1));
 assert(e.previewSkill(1,1,Skill::Faultline,s.revision)==CombatError::NoAttack);
 assert(e.endTurn(1,1,s.revision)==CombatError::Ok);f.tick(700);assert(e.dungeonCombat().calls!=0);
 const auto calls=e.takeDungeonCalls();assert(calls&&e.takeDungeonCalls()==0);
 // The real carry API preserves current HP and cooldown clocks without copying the engine.
 s.units[0].hp=37;const auto carry=e.captureDungeonParty();assert(carry.valid&&carry.heroes[0].hp==37);
 e.stop();for(auto& t:f.board)t.match=PatternMatch();const auto& second=dungeonRoom(1);
 f.seeds[0].tile=second.heroes[0];f.seeds[4].tile=second.workers[0];f.put(1,f.seeds[0].tile,0);f.put(2,f.seeds[4].tile,0);
 assert(e.startDungeonRoom(dungeonGeometry(second),f.seeds,2,123,f.board,1000,&carry,false)==CombatError::Ok);
 assert(s.units[0].hp==37&&e.characterEquipment(1).quantity(0)==3&&s.skills.turns[0]==carry.turns[0]);
 std::cout<<"Dungeon engine: exploration2AP, real starter/potion kit without bow, guarded fullHP, opening attack accounting, Worker call once and preserved HP/inventory/cooldown clocks passed\n";
}

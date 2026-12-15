#include "combat_fixture.h"
#include "dungeon_definition.h"
#include <cassert>
using namespace rpg;
int main(){
 CombatFixture f(1);const auto& room=dungeonRoom(1);for(auto& t:f.board)t.match=PatternMatch();const auto g=dungeonGeometry(room);
 f.seeds[4].tile=room.tile(16);f.seeds[4].facing=2;f.seeds[4].ai=CombatAi::Guardian;f.seeds[4].stats=CombatStats(60,15,0,25);
 f.seeds[0].tile=skillStep(g,f.seeds[4].tile,2);f.seeds[0].facing=0;f.seeds[0].characterId=1;f.seeds[0].stats=CombatStats(80,20);
 assert(f.seeds[0].tile>=0);f.put(1,f.seeds[0].tile,0);f.put(2,f.seeds[4].tile,2);
 auto& e=f.engine;assert(e.startDungeonRoom(g,f.seeds,2,123,f.board,0,nullptr,true)==CombatError::Ok);auto& s=const_cast<CombatState&>(e.view());e.beginDungeonCombat(1,false);
 assert(e.endTurn(1,1,s.revision)==CombatError::Ok);f.tick(700);assert(e.dungeonCombat().mobs[4].windup&&s.units[0].hp==80&&s.active==1);
 const auto area=e.dungeonCombat().mobs[4].area;assert(__builtin_popcountll(area)==3);
 assert(e.endTurn(1,1,s.revision)==CombatError::Ok);f.tick(700);
 assert(s.units[0].hp==53&&s.skills.motion.actor==1&&s.skills.motion.guardian&&e.dungeonCombat().mobs[4].ready==e.dungeonCombat().mobs[4].turn+3);
 const auto motion=s.skills.motion;assert(motion.facing==0&&motion.to==room.tile(18));const auto hp=s.units[0].hp;f.tick(100);assert(s.units[0].hp==hp);
 f.put(1,motion.to,1);f.tick();assert(s.skills.motion.actor==1&&s.units[0].tile==motion.from);f.put(1,motion.to,0);f.tick();assert(!s.skills.motion.actor&&s.units[0].tile==motion.to&&s.units[0].facing==0&&s.units[0].hp==53);
 std::cout<<"Guardian: next-activation fixed3hex telegraph,30raw physical with Armor, once-only damage,3activation cooldown and physically confirmed facing-preserving onehex push passed\n";
}

#include "combat_fixture.h"
#include "dungeon_definition.h"
#include "combat_feedback.h"
#include <cassert>
#include <cstring>
using namespace rpg;
static void guardian(){
 CombatFixture f(1);const auto g=dungeonGeometry(dungeonRoom(1));for(auto& t:f.board)t.match=PatternMatch();
 f.seeds[4].tile=dungeonRoom(1).tile(16);f.seeds[4].facing=2;f.seeds[4].ai=CombatAi::Guardian;f.seeds[4].stats=CombatStats(60,15,0,25);
 f.seeds[0].tile=skillStep(g,f.seeds[4].tile,2);f.seeds[0].facing=0;f.seeds[0].characterId=1;f.seeds[0].stats=CombatStats(200,20);
 f.put(1,f.seeds[0].tile,0);f.put(2,f.seeds[4].tile,2);auto& e=f.engine;assert(e.startDungeonRoom(g,f.seeds,2,123,f.board,0,nullptr,true)==CombatError::Ok);e.beginDungeonCombat(1,false);
 for(int n=0;n<2;++n){assert(e.endTurn(1,1,e.view().revision)==CombatError::Ok);f.tick(700);}
 const auto motion=e.view().skills.motion;assert(motion.guardian);BoardOverlay overlay;brakkSkillFeedback(e,overlay);
 assert(overlay.tiles[motion.to].active&&overlay.tiles[motion.to].individual&&"Guardian push needs a visible destination.");bool lit=false;for(auto p:overlay.tiles[motion.to].leds)lit|=p.blue>=150;assert(lit);
 f.put(1,motion.to,motion.facing);f.tick();const auto hp=e.view().units[0].hp;
 for(int n=0;n<30&&e.view().units[0].hp==hp;++n){
  if(e.view().active==1)assert(e.endTurn(1,1,e.view().revision)==CombatError::Ok);
  f.tick(700);const auto pending=e.view().pending;if(pending.active()){f.put(e.view().units[pending.actor-1].pattern,pending.to,pending.facing);f.tick();}
 }
 assert(e.view().units[0].hp<hp&&e.view().skills.effect.skill==Skill::Sword&&"Guardian must use an ordinary attack during Bash cooldown.");
}
static void worker(){
 CombatFixture f(1);const auto g=dungeonGeometry(dungeonRoom(0));for(auto& t:f.board)t.match=PatternMatch();
 f.seeds[4].tile=dungeonRoom(0).tile(16);f.seeds[4].facing=2;f.seeds[4].ai=CombatAi::Worker;f.seeds[4].stats=CombatStats(20,5);
 f.seeds[0].tile=dungeonRoom(0).tile(18);f.seeds[0].facing=0;f.seeds[0].characterId=1;f.seeds[0].stats=CombatStats(200,20);
 f.put(1,f.seeds[0].tile,0);f.put(2,f.seeds[4].tile,2);auto& e=f.engine;assert(e.startDungeonRoom(g,f.seeds,2,123,f.board,0,nullptr,true)==CombatError::Ok);e.beginDungeonCombat(1,false);
 assert(e.endTurn(1,1,e.view().revision)==CombatError::Ok);f.tick(700);assert(e.takeDungeonCalls());const auto hp=e.view().units[0].hp;
 for(int n=0;n<30&&e.view().units[0].hp==hp;++n){
  if(e.view().active==1)assert(e.endTurn(1,1,e.view().revision)==CombatError::Ok);
  f.tick(700);const auto pending=e.view().pending;if(pending.active()){f.put(e.view().units[pending.actor-1].pattern,pending.to,pending.facing);f.tick();}
 }
 assert(e.view().units[0].hp<hp&&"After its once-only alarm, a distant Worker must approach and attack.");assert(e.takeDungeonCalls()==0);
}
int main(int argc,char** argv){if(argc>1&&!std::strcmp(argv[1],"worker"))worker();else{guardian();worker();}std::cout<<"Dungeon actions: visible exact Guardian push, ordinary cooldown attack and once-only-alarm Worker approach/attack passed\n";}

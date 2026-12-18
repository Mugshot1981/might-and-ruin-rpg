#include "combat_fixture.h"
#include "combat_trial.h"
#include "dungeon_run.h"
#include <cassert>
using namespace rpg;
namespace {
struct Fixture {
 TileObservation board[TILE_COUNT];GameSession game;CombatTrial trial;uint32_t now=0;
 Fixture(){for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;uint8_t owner=0;assert(game.join("1234567890abcdef1234567890abcdef",owner)==SessionError::Ok);}
 void put(int pattern,int tile,int facing){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){auto& p=board[tile].match;p.kind=MatchKind::Known;p.patternId=pattern;p.facing=facing;}}
 void tick(){game.observe(board);trial.update(game,board,++now);}
 void placeAll(){for(int n=0;n<20&&trial.dungeon().stage()==DungeonStage::Place;++n){const auto p=trial.dungeon().placement();assert(p.active());put(p.pattern,p.tile,p.facing<0?0:p.facing);tick();}assert(trial.dungeon().stage()==DungeonStage::Explore||trial.dungeon().stage()==DungeonStage::Combat);}
};
}
int main(){
 for(uint8_t heroes=1;heroes<=4;++heroes){
  Fixture f;uint8_t owners[]={1,1,1,1};assert(f.trial.startDungeon(f.game,1,f.game.generation(),heroes,owners,123)==CombatError::Ok);f.tick();f.placeAll();
  auto& e=f.trial.engine();auto& s=const_cast<CombatState&>(e.view());
  for(auto& u:s.units)if(u.id&&u.team==CombatTeam::Enemy){u.hp=0;u.removed=true;f.put(u.pattern,-1,0);}
  auto& h=s.units[0];h.tile=f.trial.dungeon().definition().exit;f.put(h.pattern,h.tile,h.facing);f.tick();
  assert(f.trial.dungeon().nextRoom(e,1,1,s.revision)==CombatError::Ok);
  for(auto& t:f.board){t.match=PatternMatch();}f.tick();f.placeAll();
  assert(f.trial.enemyCount()==dungeonPopulation(1,heroes).guardians&&"Room2starts with Guardians; food Workers enter after discovery.");

  if(heroes==2){
   f.tick();auto q=f.trial.dungeon().interaction();assert(q.kind==DungeonInteractionKind::RoomIntro);assert(f.trial.dungeon().respond(e,1,q.actor,e.view().revision,q.id,true)==CombatError::Ok);
   auto& state=const_cast<CombatState&>(e.view());for(auto& enemy:state.units)if(enemy.id&&enemy.team==CombatTeam::Enemy){enemy.hp=0;enemy.removed=true;f.put(enemy.pattern,-1,0);}
   auto& hero=state.units[0];hero.tile=f.trial.dungeon().definition().tile(12);state.ap=1;f.put(hero.pattern,hero.tile,hero.facing);f.tick();q=f.trial.dungeon().interaction();assert(q.kind==DungeonInteractionKind::TableA);assert(f.trial.dungeon().respond(e,1,1,state.revision,q.id,true)==CombatError::Ok);f.tick();q=f.trial.dungeon().interaction();assert(state.active==2&&q.actor==1&&"A last-AP search must keep its receipt with the hero who searched.");
  }
  if(heroes==1){
   // Isolate table interactions after actual setup; combat/couriers get separate tests.
   f.tick();auto q=f.trial.dungeon().interaction();assert(q.kind==DungeonInteractionKind::RoomIntro);assert(f.trial.dungeon().respond(e,1,q.actor,e.view().revision,q.id,true)==CombatError::Ok);
   auto& state=const_cast<CombatState&>(e.view());for(auto& enemy:state.units)if(enemy.id&&enemy.team==CombatTeam::Enemy){enemy.hp=0;enemy.removed=true;f.put(enemy.pattern,-1,0);}
   auto& hero=state.units[0];hero.tile=f.trial.dungeon().definition().tile(12);f.put(hero.pattern,hero.tile,hero.facing);f.tick();
   assert(f.trial.dungeon().interaction().kind==DungeonInteractionKind::TableA&&"Standing beside tableA must offer the authoritative search question.");
  }
 }
 std::cout<<"Sorting room initial population passed\n";
}

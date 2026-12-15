#include "combat_fixture.h"
#include "dungeon_feedback.h"
#include <cassert>
using namespace rpg;
static TileObservation observations[TILE_COUNT];
namespace rpg {const TileObservation& tileObservation(uint8_t index){return observations[index];}}
int main(){
 for(auto& t:observations)t.fresh=t.observed=t.calibrationReady=true;
 GameSession game;uint8_t owner=0;assert(game.join("1234567890abcdef1234567890abcdef",owner)==SessionError::Ok);CombatTrial trial;uint8_t owners[]={1,1,1,1};assert(trial.startDungeon(game,1,0,1,owners,123)==CombatError::Ok);
 trial.update(game,observations,1);assert(trial.dungeon().stage()==DungeonStage::Place);BoardOverlay overlay;dungeonFeedback(trial,overlay);
 const auto wanted=trial.dungeon().placement();assert(wanted.active()&&overlay.tiles[wanted.tile].active&&overlay.tiles[wanted.tile].individual);
 bool lit=false;for(auto p:overlay.tiles[wanted.tile].leds)lit=lit||p.blue>=150;assert(lit);
 const auto& room=trial.dungeon().definition();const auto cart=overlay.tiles[room.tile(10)];assert(cart.active&&cart.red>cart.blue);
 std::cout<<"Dungeon LEDs: true room mask, blocked cart and focused physical placement destination passed\n";
}

#include "combat_fixture.h"
#include "dungeon_feedback.h"
#include "combat_feedback.h"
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
 for(int n=0;n<20&&trial.dungeon().stage()==DungeonStage::Place;++n){const auto p=trial.dungeon().placement();auto& t=observations[p.tile].match;t.kind=MatchKind::Known;t.patternId=p.pattern;t.facing=p.facing<0?0:p.facing;game.observe(observations);trial.update(game,observations,n+2);}
 assert(trial.dungeon().stage()==DungeonStage::Explore);overlay=BoardOverlay();dungeonFeedback(trial,overlay);const auto door=overlay.tiles[room.exit];assert(door.active&&door.red>door.green&&door.green>door.blue&&door.green>=60);
 for(int label:{7,12,16}){const auto tile=room.tile(label);assert(overlay.tiles[tile].red<40&&"Old gather hex must not remain an exit marker");}
 auto& engine=trial.engine();assert(engine.previewRange(1,1,Skill::Faultline,engine.view().revision)==CombatError::Ok);const auto range=engine.rangeView();assert(range.area);
 int itemTile=-1;for(int tile=0;tile<TILE_COUNT;++tile)if((range.area&(uint64_t(1)<<tile))&&observations[tile].match.kind==MatchKind::Empty){itemTile=tile;break;}assert(itemTile>=0);
 const_cast<GroundLoot&>(trial.dungeon().ground()).add(itemTile,1);overlay=BoardOverlay();combatFeedback(engine,nullptr,0,overlay);dungeonFeedback(trial,overlay);
 assert(overlay.tiles[itemTile].individual&&overlay.tiles[itemTile].leds[0].blue>overlay.tiles[itemTile].leds[0].green&&"Range preview must remain above ground-item lighting.");
 for(int tile=0;tile<TILE_COUNT;++tile)if(!(room.floor&(uint64_t(1)<<tile)))assert(!overlay.tiles[tile].active);
 std::cout<<"Dungeon LEDs: true room mask, blocked cart and focused physical placement and exactly one distinct gold door without gather markers passed\n";
}

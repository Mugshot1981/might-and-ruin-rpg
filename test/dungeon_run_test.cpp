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
 for(uint8_t heroes=1;heroes<=4;++heroes){Fixture f;uint8_t owners[]={1,1,1,1};assert(f.trial.startDungeon(f.game,1,f.game.generation(),heroes,owners,123)==CombatError::Ok);assert(f.trial.dungeon().stage()==DungeonStage::Clear);f.tick();assert(f.trial.dungeon().stage()==DungeonStage::Place);f.placeAll();assert(f.trial.engine().view().partySize==heroes);assert(f.trial.enemyCount()==dungeonPopulation(0,heroes).workers);for(uint8_t n=1;n<=heroes;++n)assert(f.trial.engine().characterEquipment(n).quantity(0)==3);}
 Fixture f;uint8_t owners[]={1,1,1,1};assert(f.trial.startDungeon(f.game,1,f.game.generation(),1,owners,123)==CombatError::Ok);f.tick();f.placeAll();auto& engine=f.trial.engine();auto& state=const_cast<CombatState&>(engine.view());
 assert(!f.trial.dungeon().canLeave(engine));const auto before=engine.captureDungeonParty();assert(f.trial.dungeon().nextRoom(engine,1,1,state.revision)!=CombatError::Ok);
 // Isolate validated door transfer; real fighting/physical walking is covered by the end-to-end HTTP case.
 for(auto& u:state.units)if(u.id&&u.team==CombatTeam::Enemy){u.hp=0;u.removed=true;f.put(u.pattern,-1,0);}
 auto& hero=state.units[0];hero.tile=f.trial.dungeon().definition().exit;hero.hp=39;f.put(1,hero.tile,hero.facing);f.tick();
 assert(f.trial.dungeon().canLeave(engine));assert(f.trial.dungeon().nextRoom(engine,2,1,state.revision)==CombatError::NotOwner);
 assert(f.trial.dungeon().nextRoom(engine,1,1,state.revision)==CombatError::Ok);assert(f.trial.dungeon().stage()==DungeonStage::Clear&&f.trial.dungeon().roomIndex()==1);
 f.tick();assert(f.trial.dungeon().stage()==DungeonStage::Clear);for(auto& t:f.board)t.match=PatternMatch();f.tick();f.placeAll();
 assert(engine.view().units[0].hp==39&&engine.characterEquipment(1).quantity(0)==3&&engine.view().skills.turns[0]==before.turns[0]);assert(f.trial.enemyCount()==1);
 std::cout<<"Dungeon run: all1–4hero actual setups/scaled enemies, fresh potions, exit/owner guards, required clearing and true second-room HP/inventory/cooldown continuity passed\n";
}

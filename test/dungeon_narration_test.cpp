#include "combat_fixture.h"
#include "combat_trial.h"
#include <cassert>
using namespace rpg;
struct Scene {
 TileObservation board[TILE_COUNT];GameSession game;CombatTrial trial;uint32_t now=0;
 void put(int pattern,int tile,int face=0){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){board[tile].match.kind=MatchKind::Known;board[tile].match.patternId=pattern;board[tile].match.facing=face;}}
 void tick(){game.observe(board);trial.update(game,board,++now);}
 Scene(){for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;uint8_t owner=0;assert(game.join("1234567890abcdef1234567890abcdef",owner)==SessionError::Ok);uint8_t owners[]={1,1,1,1};assert(trial.startDungeon(game,1,0,1,owners,123)==CombatError::Ok);tick();for(int n=0;n<20&&trial.dungeon().stage()==DungeonStage::Place;++n){const auto p=trial.dungeon().placement();put(p.pattern,p.tile,p.facing<0?0:p.facing);tick();}}
};
int main(){
 Scene f;auto& run=f.trial.dungeon();auto& engine=f.trial.engine();auto& story=run.narration();assert(story.next()==1&&"Room entry must request its narration once.");
 story.start(1,28317);const auto ap=engine.view().ap;const auto hp=engine.view().units[0].hp;f.now+=1000;f.tick();assert(engine.dungeonCombat().paused&&engine.view().ap==ap&&engine.view().units[0].hp==hp);
 story.progress(7000);assert(story.view().elapsed==7000&&story.view().active);story.finish();f.tick();assert(!engine.dungeonCombat().paused&&story.next()==0);f.tick();assert(story.next()==0);
 engine.beginDungeonCombat(1,false);f.tick();assert(story.next()==2);story.skip(2);for(int n=0;n<5;++n)f.tick();assert(story.next()==0);
 Scene c;auto& cart=c.trial.dungeon();auto& e=c.trial.engine();cart.narration().skip(1);auto& s=const_cast<CombatState&>(e.view());for(auto& u:s.units)if(u.id&&u.team==CombatTeam::Enemy){u.hp=0;u.removed=true;c.put(u.pattern,-1);}
 s.units[0].tile=cart.definition().tile(14);c.put(1,s.units[0].tile,s.units[0].facing);c.tick();
 auto& gear=const_cast<CharacterEquipment&>(e.characterEquipment(1));while(gear.receive(23)==EquipmentError::Ok){}assert(cart.investigate(e,1,1,s.revision)==CombatError::EquipmentFull);assert(!cart.cartClaimed()&&cart.food()==0&&cart.narration().next()==0);
 assert(gear.discard(9,gear.bag[9])==EquipmentError::Ok);assert(cart.investigate(e,1,1,s.revision)==CombatError::Ok);assert(cart.food()==1&&cart.cartClaimed()&&cart.narration().next()==4);
 const auto sequence=gear.sequence;assert(cart.investigate(e,1,1,s.revision)!=CombatError::Ok&&cart.food()==1&&gear.sequence==sequence);
 Scene timing;auto& te=timing.trial.engine();timing.trial.dungeon().narration().skip(1);assert(dungeonNarrationReady(te));
 // Arrange an actual durable target in the firing line; then start the real minigame.
 auto& target=const_cast<CombatState&>(te.view()).units[1];const int targetTile=skillStep(te.geometry(),te.view().units[0].tile,te.view().units[0].facing);assert(targetTile>=0);target.tile=targetTile;target.stats.maxHp=target.hp=200;timing.put(target.pattern,target.tile,target.facing);timing.tick();
 assert(te.previewSkill(1,1,Skill::Sword,te.view().revision)==CombatError::Ok);assert(te.view().skills.run.phase==SkillPhase::Timing);timing.trial.dungeon().narration().request(2);assert(!dungeonNarrationReady(te));
 timing.now=te.view().skills.run.starts+600;timing.tick();assert(te.hitSkill(1,1,te.view().revision,timing.now,timing.now)==CombatError::Ok);assert(!dungeonNarrationReady(te));timing.now+=1100;timing.tick();assert(dungeonNarrationReady(te));
 std::cout<<"Dungeon narration: once-only entry/detection, authoritative pause/no action loss, full-bag retry and one atomic bow/food receipt passed\n";
}

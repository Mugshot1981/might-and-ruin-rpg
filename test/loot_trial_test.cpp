#include "combat_fixture.h"
#include "quick_trial.h"
#include <cassert>
using namespace rpg;
int main(){
 CombatFixture f(1);for(auto& t:f.board)t.match=PatternMatch();f.put(1,18,0);f.put(10,11,3);
 GameSession game;CombatTrial trial;BrakkProfile profile;profile.progression=true;
 // Force a known rare roll through the real roll function, independently of AI RNG.
 uint32_t seed=1;for(;;++seed){uint32_t random=seed^0x6d2b79f5u;if(rollRaiderItem(random)==19)break;}
 assert(startBrakkTrial(game,trial,"1234567890abcdef1234567890abcdef",0,f.board,seed,0,profile)==CombatError::Ok);
 auto& engine=trial.engine();auto& state=const_cast<CombatState&>(engine.view());
 auto& gear=const_cast<CharacterEquipment&>(engine.characterEquipment(1));
 assert(state.units[0].stats.ward==0);
 // Keep this full-bag pickup fixture independent of the separately tested temporary kit.
 for(unsigned i=0;i<BAG_CAPACITY;++i)if(gear.bag[i])assert(gear.discard(i,gear.bag[i])==EquipmentError::Ok);
 for(unsigned i=0;i<BAG_CAPACITY;++i)assert(gear.receive(5)==EquipmentError::Ok);
 // Synthetic completed kill isolates pickup guards; grind_http proves actual combat kills.
 state.phase=CombatPhase::Won;state.units[1].hp=0;state.block=CombatBlock::None;state.pending=CombatMotion();
 trial.update(game,f.board,1);assert(trial.minions().kills==1&&trial.groundLoot().count(11,19)==1);
 for(int n=0;n<6;++n)trial.update(game,f.board,2+n);
 assert(trial.minions().kills==1&&trial.groundLoot().count(11,19)==1&&!trial.minions().inventory.gold);
 f.put(10,-1,0);trial.update(game,f.board,10);f.put(1,11,0);
 f.board[0].fresh=false;trial.update(game,f.board,11);assert(!trial.minions().inventory.gold&&trial.groundLoot().count(11,19)==1);
 f.board[0].fresh=true;f.board[2].match=f.board[11].match;trial.update(game,f.board,12);assert(!trial.minions().inventory.gold);
 f.board[2].match=PatternMatch();trial.update(game,f.board,13);
 assert(trial.minions().inventory.gold==1&&!trial.minions().inventory.itemSequence&&trial.groundLoot().count(11,19)==1);
 const uint32_t revision=state.revision,ap=state.ap,hp=state.units[0].hp,xp=engine.characterProgress(1).xp;
 assert(engine.discardItem(2,1,4,5,revision)==CombatError::NotOwner);
 assert(engine.discardItem(1,1,4,5,revision-1)==CombatError::Stale);
 assert(engine.discardItem(1,1,4,6,revision)==CombatError::Invalid&&gear.bag[4]==5);
 assert(engine.discardItem(1,1,4,5,revision)==CombatError::Ok);
 trial.update(game,f.board,14);
 assert(gear.bag[4]==19&&!trial.groundLoot().hasItems(11)&&trial.minions().inventory.itemSequence==1&&trial.minions().inventory.lastItem==19&&trial.minions().inventory.lastCount==1);
 for(int n=0;n<5;++n)trial.update(game,f.board,15+n);
 assert(trial.minions().inventory.gold==1&&trial.minions().inventory.itemSequence==1&&state.ap==ap&&state.units[0].hp==hp&&engine.characterProgress(1).xp==xp);
 // Ward applies through the same authoritative move path, including either ring slot.
 assert(engine.discardItem(1,1,0,5,state.revision)==CombatError::Ok);assert(gear.receive(12)==EquipmentError::Ok);
 assert(engine.moveItem(1,1,0,true,8,false,state.revision)==CombatError::Ok&&state.units[0].stats.ward==4);
 assert(engine.discardItem(1,1,1,5,state.revision)==CombatError::Ok);assert(gear.receive(21)==EquipmentError::Ok);
 assert(engine.moveItem(1,1,0,true,11,false,state.revision)==CombatError::Ok&&state.units[0].stats.ward==16);
 auto& ground=const_cast<GroundLoot&>(trial.groundLoot());assert(ground.add(4,22));
 f.put(1,18,0);f.put(10,11,3);
 assert(startBrakkTrial(game,trial,"1234567890abcdef1234567890abcdef",game.generation(),f.board,seed,100,profile,true)==CombatError::Ok);
 assert(!trial.groundLoot().hasItems(4)&&!trial.minions().inventory.gold&&!trial.minions().inventory.itemSequence&&engine.characterEquipment(1).equipped[11]==21&&engine.view().units[0].stats.ward==16);
 assert(engine.discardItem(1,1,2,5,engine.view().revision)==CombatError::EquipmentDuringCombat);
 std::cout<<"Loot trial: once-per-life roll, physical certainty/duplicate guards, full-bag gold, retained rare, pickup after exact discard, no repeated rewards/AP/HP/XP cost, live Ward, ring2 and restart lifecycle passed\n";
}

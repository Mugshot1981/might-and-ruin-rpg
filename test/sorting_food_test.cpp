#include "combat_fixture.h"
#include "combat_trial.h"
#include "dungeon_run.h"
#include <cassert>
using namespace rpg;
struct SortFixture {
 TileObservation board[TILE_COUNT];GameSession game;CombatTrial trial;uint32_t now=0;
 SortFixture(){for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;uint8_t owner=0;assert(game.join("1234567890abcdef1234567890abcdef",owner)==SessionError::Ok);uint8_t owners[]={1,1,1,1};assert(trial.startDungeon(game,1,game.generation(),1,owners,123)==CombatError::Ok);tick();place();auto& s=state();for(auto& u:s.units)if(u.id&&u.team==CombatTeam::Enemy){u.hp=0;u.removed=true;put(u.pattern,-1,0);}locate(trial.dungeon().definition().exit);assert(trial.dungeon().nextRoom(engine(),1,1,s.revision)==CombatError::Ok);for(auto& t:board){t.match=PatternMatch();}tick();place();tick();answer();}
 CombatEngine& engine(){return trial.engine();}CombatState& state(){return const_cast<CombatState&>(engine().view());}
 void put(int pattern,int tile,int face){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){auto& p=board[tile].match;p.kind=MatchKind::Known;p.patternId=pattern;p.facing=face;}}
 void tick(uint32_t elapsed=1){now+=elapsed;game.observe(board);trial.update(game,board,now);}
 void place(){for(int n=0;n<20&&trial.dungeon().stage()==DungeonStage::Place;++n){const auto p=trial.dungeon().placement();assert(p.active());put(p.pattern,p.tile,p.facing<0?0:p.facing);tick();}}
 void answer(bool yes=true){const auto q=trial.dungeon().interaction();assert(q.active());assert(trial.dungeon().respond(engine(),1,q.actor,state().revision,q.id,yes)==CombatError::Ok);}
 // Establish known unit-test positions; accepted walking is separately covered by HTTP acceptance.
 void locate(int tile){auto& h=state().units[0];h.tile=tile;put(h.pattern,h.tile,h.facing);tick();}
 void clearGuardians(){for(auto& u:state().units)if(u.id&&u.ai==CombatAi::Guardian){u.hp=0;u.removed=true;put(u.pattern,-1,0);}tick();}
 void idle(){const auto p=trial.dungeon().placement();if(p.active()){put(p.pattern,p.tile,p.facing);tick();return;}for(auto& u:state().units)if(u.id&&!u.hp&&!u.removed)put(u.pattern,-1,0);if(state().pending.active()){const auto m=state().pending;put(state().units[m.actor-1].pattern,m.to,m.facing);}if(state().active==1&&state().block==CombatBlock::None)assert(engine().endTurn(1,1,state().revision)==CombatError::Ok);tick(700);}
};
static void searchesAndStoredRope(){
 SortFixture f;f.clearGuardians();const auto& room=f.trial.dungeon().definition();f.locate(room.tile(12));auto& run=f.trial.dungeon();auto& e=f.engine();
 assert(run.tableFood()==3&&run.food()==0);auto q=run.interaction();assert(q.kind==DungeonInteractionKind::TableA);const auto rev=e.view().revision,id=q.id;const auto ap=e.view().ap;
 assert(run.respond(e,2,1,rev,id,true)==CombatError::NotOwner);assert(run.respond(e,1,1,rev-1,id,true)==CombatError::Stale);f.answer();assert(run.food()==3&&run.tableFood()==0&&e.view().ap==ap-1);assert(run.respond(e,1,1,rev,id,true)!=CombatError::Ok);f.tick();f.answer();
 f.tick();if(run.interaction().active())f.answer(false);assert(run.interact(e,1,1,e.view().revision,DungeonInteractionKind::TableB)==CombatError::Ok);assert(run.rope());f.tick();f.answer();
 if(e.view().active==1&&e.view().ap<2){assert(e.endTurn(1,1,e.view().revision)==CombatError::Ok);}f.tick();if(run.interaction().active())f.answer(false);
 // The former puzzle locations must be ordinary walkable room hexes, with no free food or rope consumption.
 for(int label:{4,1,12}){f.locate(room.tile(label));if(run.interaction().active()){assert(run.interaction().kind==DungeonInteractionKind::TableA||run.interaction().kind==DungeonInteractionKind::TableB);f.answer(false);}assert(run.rope()&&run.food()==3);}
 assert(run.interact(e,1,1,e.view().revision,DungeonInteractionKind::TableA)!=CombatError::Ok);
 assert(run.interact(e,1,1,e.view().revision,DungeonInteractionKind::TableB)!=CombatError::Ok);
 // A stale request for each removed action is denied without AP/food/item mutation.
 for(int oldKind:{5,6,7}){const auto before=e.view().ap;assert(run.interact(e,1,1,e.view().revision,static_cast<DungeonInteractionKind>(oldKind))!=CombatError::Ok);assert(run.rope()&&run.food()==3&&e.view().ap==before);}
 f.locate(room.exit);f.tick();if(run.interaction().active())f.answer(false);assert(run.canLeave(e));assert(run.nextRoom(e,1,1,e.view().revision)==CombatError::Ok);assert(run.rope()&&run.food()==3&&run.stage()==DungeonStage::Complete);
}
static void escape(){
 SortFixture f;auto& e=f.engine();auto& state=f.state();auto& run=f.trial.dungeon();
 // Keep this test focused on the courier lifecycle, not Guardian balance.
 for(auto& u:state.units)if(u.id&&u.ai==CombatAi::Guardian){u.ai=CombatAi::Melee;u.stats.damage=1;}
 f.locate(run.definition().tile(15));e.beginDungeonCombat(1,false);f.tick();assert(run.queued()==1||run.placement().active());bool carried=false;
 for(int n=0;n<180&&run.lostFood()<3;++n){f.idle();unsigned total=run.food()+run.tableFood()+run.lostFood();for(int t=0;t<TILE_COUNT;++t)total+=run.foodAt(t);for(const auto& u:state.units)if(u.id){total+=run.carriedFood(u.id);carried|=run.carriedFood(u.id)>0;}assert(total==3&&"Food must be conserved through loading, carrying, death and escape.");}
 assert(carried&&run.lostFood()==3&&run.tableFood()==0&&run.food()==0);assert(e.characterProgress(1).xp==0);for(int tile=0;tile<TILE_COUNT;++tile)assert(!run.goldAt(tile));
}

static void recoverCarrier(){
 SortFixture f;auto& e=f.engine();auto& state=f.state();auto& run=f.trial.dungeon();
 for(auto& u:state.units)if(u.id&&u.ai==CombatAi::Guardian){u.ai=CombatAi::Melee;u.stats.damage=1;}
 f.locate(run.definition().tile(15));e.beginDungeonCombat(1,false);f.tick();uint8_t carrier=0;
 for(int n=0;n<150&&!carrier;++n){f.idle();if(state.active==1&&state.block==CombatBlock::None)for(const auto& u:state.units)if(u.id&&u.hp&&run.carriedFood(u.id))carrier=u.id;}
 assert(carrier);const auto worker=state.units[carrier-1];const auto bags=run.carriedFood(carrier);int position=-1;
 for(int d=0;d<6;++d){const int tile=skillStep(e.geometry(),worker.tile,d);if(tile<0)continue;bool occupied=false;for(const auto& u:state.units)occupied|=u.id&&u.hp&&u.id!=1&&u.tile==tile;if(!occupied){position=tile;break;}}
 assert(position>=0);auto& hero=state.units[0];hero.tile=position;hero.facing=combatDirection(e.geometry(),position,worker.tile);f.put(hero.pattern,position,hero.facing);f.tick();assert(e.previewSkill(1,1,Skill::Sword,state.revision)==CombatError::Ok);const auto skill=state.skills.run;const int dir=skillDirection(e.geometry(),hero.tile,worker.tile);f.now=skill.starts+((dir-skill.facing+6)%6)*400+200;assert(e.hitSkill(1,1,state.revision,f.now,f.now)==CombatError::Ok);assert(!state.units[carrier-1].hp);
 f.put(worker.pattern,-1,0);f.tick();assert(run.foodAt(worker.tile)==bags&&run.carriedFood(carrier)==0&&run.lostFood()==0);assert(e.characterProgress(1).xp==8);
 // Actual one-AP adjacent movement onto the emptied corpse hex, without changing logical state.
 f.put(hero.pattern,worker.tile,hero.facing);f.tick();assert(hero.tile==worker.tile&&run.food()==bags&&run.foodAt(worker.tile)==0&&run.inventory().gold==1);const auto food=run.food();f.tick();assert(run.food()==food);
}
int main(){searchesAndStoredRope();escape();recoverCarrier();std::cout<<"Sorting food: AP/owner/stale/once-only searches, rope retained without puzzle actions, all food states conserved, killed carrier recovered by a real move and escaped Worker gives no XP/gold passed\n";}

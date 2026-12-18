#pragma once
#include "combat_engine.h"
#include "dungeon_definition.h"
#include "game_session.h"
#include "run_inventory.h"
#include "dungeon_narration.h"
namespace rpg {
enum class DungeonStage:uint8_t {Inactive,Clear,Place,Explore,Combat,Complete,Defeat};
struct DungeonPlacement {
 uint8_t actor=0,pattern=0;int8_t tile=-1,facing=-1;bool hero=false,arrival=false;
 const char* name="";
 bool active() const {return pattern!=0;}
};
enum class DungeonInteractionKind:uint8_t {None,Door,Cart,TableA,TableB,RoomIntro=8,Clue,Feedback};
struct DungeonInteraction {DungeonInteractionKind kind=DungeonInteractionKind::None;uint32_t id=0;uint8_t actor=0;bool active() const {return kind!=DungeonInteractionKind::None;}};
using DungeonInventory=RunInventory;
class DungeonRun {
 public:
 void reset();
 void begin(uint8_t heroes,uint32_t seed);
 void update(CombatEngine& engine,const GameSession& game,const TileObservation* board,uint32_t now);
 CombatError nextRoom(CombatEngine& engine,uint8_t controller,uint8_t actor,uint32_t revision);
 CombatError investigate(CombatEngine& engine,uint8_t controller,uint8_t actor,uint32_t revision);
 CombatError respond(CombatEngine& engine,uint8_t controller,uint8_t actor,uint32_t revision,uint32_t interaction,bool yes);
 DungeonInteraction interaction() const {return interaction_;}
 bool canRespond(const CombatEngine& engine,uint8_t controller) const;
 bool active() const {return stage_!=DungeonStage::Inactive;}
 DungeonStage stage() const {return stage_;}
 uint8_t roomIndex() const {return room_;}
 uint8_t enemyCount() const {return enemies_;}
 uint8_t enemyPattern(uint8_t index) const;
 const MobDefinition* enemyProfile(uint8_t index) const;
 DungeonPlacement placement() const {return placement_;}
 const DungeonInventory& inventory() const {return inventory_;}
 uint8_t food() const {return food_;}
 uint32_t foodSequence() const {return foodSequence_;}
 uint8_t lastFood() const {return lastFood_;}
 uint8_t foodAt(int tile) const {return tile>=0&&tile<TILE_COUNT?foodDrops_[tile]:0;}
 uint8_t carriedFood(uint8_t actor) const {return actor>=1&&actor<=COMBAT_MAX_UNITS?carried_[actor-1]:0;}
 uint8_t tableFood() const {return tableFood_;}
 uint8_t lostFood() const {return lostFood_;}
 bool rope() const {return rope_;}
 bool escaped(uint8_t actor) const {return actor&&actor<=COMBAT_MAX_UNITS&&(escaped_&(uint16_t(1)<<(actor-1)));}
 bool canInteract(const CombatEngine& engine,uint8_t actor,DungeonInteractionKind kind) const;
 const char* interactionText() const;
 const char* interactionTitle() const;
 CombatError interact(CombatEngine& engine,uint8_t controller,uint8_t actor,uint32_t revision,DungeonInteractionKind kind);
 DungeonNarration& narration(){return narration_;}
 const DungeonNarration& narration() const {return narration_;}
 const GroundLoot& ground() const {return ground_;}
 uint16_t goldAt(int tile) const {return tile>=0&&tile<TILE_COUNT?drops_[tile]:0;}
 bool sensorsReady() const {return certain_;}
 uint64_t errors() const {return errors_;}
 bool cartClaimed() const {return cartClaimed_;}
 bool canInvestigate(const CombatEngine& engine,uint8_t actor) const;
 bool canLeave(const CombatEngine& engine) const;
 uint8_t queued() const {return queued_;}
 uint32_t clock() const {return now_;}
 uint32_t rippleUntil() const {return rippleUntil_;}
 const DungeonRoomDefinition& definition() const {return dungeonRoom(room_);}
 private:
 DungeonStage stage_=DungeonStage::Inactive;
 uint8_t room_=0,heroes_=0,enemies_=0,workers_=0,guards_=0,queued_=0,setup_=0;
 uint32_t now_=0,seed_=1,rippleUntil_=0,workRound_=0,lootRandom_=1;
 uint64_t errors_=0;uint16_t recorded_=0;bool certain_=false,cartClaimed_=false,fresh_=true;
 uint8_t routePositions_[3]={},cleanupSteps_[3]={};bool cleanup_=false,pendingCleanup_=false;uint8_t workerPending_=0,nextRoute_=0;
 DungeonPlacement placement_;
 DungeonInteraction interaction_;uint32_t interactionSequence_=0;uint8_t doorSeen_=0,cartSeen_=0;
 DungeonInventory inventory_;GroundLoot ground_;uint16_t drops_[TILE_COUNT]={};
 DungeonPartyCarry carry_;
 DungeonNarration narration_;uint8_t food_=0,lastFood_=0;uint32_t foodSequence_=0;
 void secureFood(uint8_t amount);
 uint8_t plannedWorkers_=0,tableFood_=0,lostFood_=0;bool workersCalled_=false,tableSearched_[2]={},rope_=false,introPending_=false;
 uint8_t foodDrops_[TILE_COUNT]={},carried_[COMBAT_MAX_UNITS]={},tableSeen_[2]={};uint16_t escaped_=0;
 uint8_t noticeActor_=0;const char* feedback_="";DungeonInteractionKind notice_=DungeonInteractionKind::None;
 void updateCouriers(CombatEngine& engine);
 void prepareRoom();
 void updatePlacement(CombatEngine& engine,const GameSession& game,const TileObservation* board,uint32_t now);
 void updateWork(CombatEngine& engine);
 void updateArrival(CombatEngine& engine,const TileObservation* board,uint32_t now);
 void loot(CombatEngine& engine);
 void updateInteractions(CombatEngine& engine);
};
}

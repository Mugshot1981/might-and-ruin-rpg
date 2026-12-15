#pragma once
#include "combat_engine.h"
#include "dungeon_definition.h"
#include "game_session.h"
#include "run_inventory.h"
namespace rpg {
enum class DungeonStage:uint8_t {Inactive,Clear,Place,Explore,Combat,Complete,Defeat};
struct DungeonPlacement {
 uint8_t actor=0,pattern=0;int8_t tile=-1,facing=-1;bool hero=false,arrival=false;
 const char* name="";
 bool active() const {return pattern!=0;}
};
using DungeonInventory=RunInventory;
class DungeonRun {
 public:
 void reset();
 void begin(uint8_t heroes,uint32_t seed);
 void update(CombatEngine& engine,const GameSession& game,const TileObservation* board,uint32_t now);
 CombatError nextRoom(CombatEngine& engine,uint8_t controller,uint8_t actor,uint32_t revision);
 CombatError investigate(CombatEngine& engine,uint8_t controller,uint8_t actor,uint32_t revision);
 bool active() const {return stage_!=DungeonStage::Inactive;}
 DungeonStage stage() const {return stage_;}
 uint8_t roomIndex() const {return room_;}
 uint8_t enemyCount() const {return enemies_;}
 uint8_t enemyPattern(uint8_t index) const;
 const MobDefinition* enemyProfile(uint8_t index) const;
 DungeonPlacement placement() const {return placement_;}
 const DungeonInventory& inventory() const {return inventory_;}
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
 DungeonInventory inventory_;GroundLoot ground_;uint16_t drops_[TILE_COUNT]={};
 DungeonPartyCarry carry_;
 void prepareRoom();
 void updatePlacement(CombatEngine& engine,const GameSession& game,const TileObservation* board,uint32_t now);
 void updateWork(CombatEngine& engine);
 void updateArrival(CombatEngine& engine,const TileObservation* board,uint32_t now);
 void loot(CombatEngine& engine);
};
}

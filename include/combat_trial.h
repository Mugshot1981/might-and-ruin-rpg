#pragma once
#include "combat_engine.h"
#include "combat_profile.h"
#include "game_session.h"
#include "piece_binding.h"
#include "dungeon_run.h"
#include "run_inventory.h"
#include "sandbox.h"
namespace rpg {
enum class MinionStage : uint8_t {Inactive,Fighting,Remove,Place,Rest,Complete,Defeat};
struct MinionSequence {
  MinionStage stage=MinionStage::Inactive;
  uint8_t defeated=0,total=3;
  int8_t tile=-1,facing=-1;
  bool certain=false,heroPlaced=false;
  uint32_t wave=1,kills=0;
  int8_t pendingCorpse=-1;
  uint16_t drops[TILE_COUNT]={};
  RunInventory inventory;
};
class CombatTrial {
 public:
  explicit CombatTrial(EncounterDefinition encounter=trialEncounter()):engine_(trialGeometry()),encounter_(encounter) {}
  CombatError startDungeon(GameSession& game,uint8_t controller,uint32_t generation,uint8_t heroes,const uint8_t* owners,uint32_t seed);
  CombatError startSandbox(GameSession& game,uint8_t controller,uint32_t generation,const SandboxConfig& config,const uint8_t* owners,uint32_t seed);
  const SandboxRun& sandbox() const {return sandbox_;}
  const DungeonRun& dungeon() const {return dungeon_;}
  DungeonRun& dungeon() {return dungeon_;}
  void update(const GameSession& game,const TileObservation board[TILE_COUNT],uint32_t now);
  CombatError bindStart(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision,uint8_t enemy);
  CombatError bindConfirm(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision,
                          uint8_t enemy,uint8_t tile,uint8_t pattern,const TileObservation board[TILE_COUNT]);
  CombatError bindCancel(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision,uint8_t enemy);
  CombatError unbind(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision,uint8_t enemy);
  CombatError start(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision,
                    uint32_t seed,const TileObservation board[TILE_COUNT],uint32_t now,BrakkProfile profile=BrakkProfile());
  CombatError stop(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision);
  CombatError nextWave(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision);
  CombatError finishRun(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision);
  bool locked() const {return sandbox_.active||dungeon_.active()||engine_.view().phase!=CombatPhase::Setup;}
  uint8_t binding() const {return binding_;}
  uint8_t enemyCount() const;
  bool bossEncounter() const;
  bool brakkEncounter() const {return weaponRules(encounter_.ruleset);}
  void configureEncounter(EncounterDefinition encounter);
  uint8_t enemyId(uint8_t index) const;
  uint8_t enemyPattern(uint8_t enemy) const;
  const MobDefinition* enemyProfile(uint8_t enemy) const;
  PieceSighting enemySighting(uint8_t enemy) const;
  const PieceSighting* enemySightings() const {return sightings_;}
  bool patternUsed(uint8_t pattern,uint8_t exceptEnemy=0) const;
  CombatEngine& engine() {return engine_;}
  const CombatEngine& engine() const {return engine_;}
  const MinionSequence& minions() const {return minions_;}
  const GroundLoot& groundLoot() const {return dungeon_.active()?dungeon_.ground():ground_;}
 private:
  DungeonRun dungeon_;
  SandboxRun sandbox_;
  void updateSandbox(const GameSession& game,const TileObservation* board,uint32_t now);
  MinionSequence minions_;
  GroundLoot ground_;
  uint32_t lootRandom_=0;
  void updateMinions(const TileObservation board[TILE_COUNT],uint32_t now);
  CombatEngine engine_;
  EncounterDefinition encounter_;
  uint32_t generation_=0;
  uint8_t heroes_=0,binding_=0;
  uint8_t patterns_[COMBAT_MAX_UNITS]={};
  PieceSighting sightings_[COMBAT_MAX_UNITS];
  int enemyIndex(uint8_t enemy) const;
  CombatError authorize(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision) const;
};
}

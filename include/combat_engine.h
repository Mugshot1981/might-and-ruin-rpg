#pragma once
#include "combat_rules.h"
#include "trial_skills.h"
#include "brakk_profile.h"
#include "piece_binding.h"
#include "character_progress.h"
#include "equipment.h"
#include "loot.h"
#include "dungeon_combat.h"
#include "hive_combat.h"
namespace rpg {
enum class CombatPhase : uint8_t {Setup,Playing,Won,Lost};
enum class CombatError : uint8_t {Ok,Invalid,NotReady,NotOwner,NotActive,Stale,Blocked,NoAP,NoAttack,Locked,BindingBusy,PatternUsed,NotHost,TimingUncertain,TalentPoints,TalentKnown,TalentPrerequisite,TalentDuringCombat,EquipmentDuringCombat,EquipmentFull,EquipmentEmpty,FullHealth,TalentArchetypes};
enum class CombatBlock : uint8_t {None,Sensors,Moving,Restore,Remove};
enum class CombatAction : uint8_t {None,Start,Move,Turn,Attack,EndTurn,Stop};
struct CombatEvent {
  CombatAction kind=CombatAction::None;
  uint8_t actor=0,target=0;
  uint32_t amount=0;
  int8_t from=-1,to=-1,facing=-1;
};
constexpr uint8_t DAMAGE_EVENT_CAPACITY=8;
struct DamageEvent {
  uint32_t id=0,amount=0,created=0;
  uint8_t actor=0,target=0,tile=0;
  bool critical=false,healing=false;
  uint8_t talent=0;
};
struct CombatMotion {
  CombatAction kind=CombatAction::None;
  uint8_t actor=0,cost=0;
  int8_t to=-1,facing=-1;
  bool active() const {return actor!=0;}
};
struct CombatState {
  CombatRuleset ruleset=CombatRuleset::Legacy;
  BrakkProfile brakk;
  CombatPhase phase=CombatPhase::Setup;
  uint32_t revision=1,round=0;
  uint8_t partySize=0,unitCount=0,active=0,ap=0,index=0;
  uint8_t order[COMBAT_MAX_UNITS]={};
  CombatUnit units[COMBAT_MAX_UNITS];
  bool attacked=false,recovery=false;
  bool sandbox=false,sandboxPaused=false;
  uint16_t passiveDummies=0,fixedDummies=0;
  CombatBlock block=CombatBlock::None;
  uint8_t blockedActor=0,target=0;
  CombatMotion pending;
  CombatEvent last;
  uint32_t damageSequence=0;
  DamageEvent damageEvents[DAMAGE_EVENT_CAPACITY];
  TrialSkillState skills;
};
class CombatEngine {
 public:
  explicit CombatEngine(CombatGeometry map):map_(map),baseMap_(map) {}
  CombatError start(const CombatUnit seeds[COMBAT_MAX_UNITS],uint8_t count,uint32_t seed,
                    const TileObservation board[TILE_COUNT],uint32_t now,CombatRuleset ruleset=CombatRuleset::Legacy,BrakkProfile profile=BrakkProfile(),ProgressionCurve curve=ProgressionCurve());
  CombatError startDungeonRoom(CombatGeometry map,const CombatUnit* seeds,uint8_t count,uint32_t seed,const TileObservation* board,uint32_t now,const DungeonPartyCarry* carry,bool fresh);
  void configureSandbox(uint16_t passive,uint16_t fixed=0);
  bool canPauseSandbox() const;
  bool sandboxEditable() const;
  bool canSetSandboxLevel(uint8_t actor) const;
  CombatError setSandboxLevel(uint8_t controller,uint8_t actor,uint8_t level,uint32_t revision);
  CombatError pauseSandbox(bool paused,uint32_t revision);
  CombatError setSandboxDummy(uint8_t actor,bool enabled,uint32_t revision);
  CombatError resetSandbox(const TileObservation* board,uint32_t now,uint32_t seed,uint32_t revision);
  CombatError removeSandboxTalent(uint8_t controller,uint8_t actor,uint8_t talent,uint32_t revision);
  CombatError giveSandboxItem(uint8_t controller,uint8_t actor,uint8_t item,uint32_t revision);
  const DungeonCombatState& dungeonCombat() const {return dungeon_;}
  const HiveCombatState& hive() const {return hive_;}
  BurrowMotion burrowerMotion() const;
  DungeonPartyCarry captureDungeonParty() const;
  void beginDungeonCombat(uint8_t actor=0,bool opening=false);
  void pauseDungeon(bool paused,bool sensors=false);
  void setDungeonIncoming(uint8_t count);
  uint16_t takeDungeonCalls();
  CombatError spawnDungeonEnemy(const CombatUnit& enemy,const TileObservation* board,uint32_t now);
  CombatError requestWorkerStep(uint8_t actor,int tile,int facing);
  void completeEnemyActivation();
  void setDungeonCourier(uint8_t actor,bool fighting=false);
  CombatError escapeDungeonEnemy(uint8_t actor);
  CombatError spendDungeonAction(uint8_t controller,uint8_t actor,uint32_t revision);
  void finishDungeon();
  CombatError claimDungeonItem(uint8_t actor,uint8_t item);
  const CharacterProgress& characterProgress(uint8_t character) const;
  void resetCharacterProgress(uint8_t character);
  const CharacterEquipment& characterEquipment(uint8_t character) const;
  bool canChangeEquipment(uint8_t actor) const;
  bool canChangeWeapons(uint8_t actor) const;
  CombatError changeEquipment(uint8_t controller,uint8_t actor,uint8_t slot,bool fromBag,uint32_t revision);
  CombatError moveItem(uint8_t controller,uint8_t actor,uint8_t from,bool fromBag,uint8_t to,bool toBag,uint32_t revision);
  CombatError discardItem(uint8_t controller,uint8_t actor,uint8_t slot,uint8_t item,uint32_t revision);
  CombatError consumePotion(uint8_t controller,uint8_t actor,uint8_t slot,uint8_t item,uint32_t revision);
  bool canDrinkPotion(uint8_t actor) const;
  const ItemDefinition* basicWeapon(uint8_t actor) const;
  bool rangedAttack(uint8_t actor) const;
  LootPickup collectItems(uint8_t actor,GroundLoot& ground,int tile);
  CombatError reinforce(const CombatUnit& enemy,const TileObservation board[TILE_COUNT],uint32_t now);
  void completeTestWave();
  void rest();
  void stop();
  void observe(const TileObservation board[TILE_COUNT],uint32_t now);
  CombatError attack(uint8_t controller,uint8_t actor,uint8_t target,uint32_t revision);
  CombatError endTurn(uint8_t controller,uint8_t actor,uint32_t revision);
  CombatError previewSkill(uint8_t controller,uint8_t actor,Skill skill,uint32_t revision,uint8_t target=0);
  CombatError finishTrail(uint8_t controller,uint8_t actor,uint32_t revision);
  CombatError startSkill(uint8_t controller,uint8_t actor,Skill skill,uint32_t revision,uint32_t now);
  CombatError hitSkill(uint8_t controller,uint8_t actor,uint32_t revision,uint32_t occurred,uint32_t received,uint32_t cast=0);
  CombatError chargeDawnSkill(uint8_t controller,uint8_t actor,uint32_t revision,uint32_t occurred,uint32_t received,uint32_t cast);
  CombatError showHealth(uint32_t revision);
  uint32_t now() const {return now_;}
  PieceSighting pieceSighting(uint8_t actor) const {return actor>=1&&actor<=COMBAT_MAX_UNITS&&state_.units[actor-1].id?locatePiece(board_,state_.units[actor-1].pattern):PieceSighting();}
  bool certainTile(int tile) const {return tile>=0&&tile<TILE_COUNT&&usableTile(board_[tile]);}
  const CombatState& view() const {return state_;}
  const CombatGeometry& geometry() const {return map_;}
  uint64_t bowArea(uint8_t actor) const;
  uint64_t bowTargets(uint8_t actor) const;
  uint32_t attackDamage(uint8_t actor,uint8_t target) const;
  void moves(uint8_t costs[TILE_COUNT]) const;
  const char* brakkSkillReason(uint8_t actor,Skill skill) const;
  CombatError setSkillOrder(uint8_t controller,uint8_t actor,const uint8_t order[6],uint32_t revision);
  CombatError previewRange(uint8_t controller,uint8_t actor,Skill skill,uint32_t revision);
  SkillRange rangeView() const;
  TalentMask talentsFor(uint8_t actor) const;
  bool earnedTalents() const {return weaponRules(state_.ruleset)&&state_.brakk.progression;}
  bool skillLearned(uint8_t actor,Skill skill) const;
  const uint8_t* skillOrder(uint8_t actor) const;
  uint64_t dawnArea(uint8_t actor,Skill skill,bool targetsOnly=false) const;
  uint8_t dazzleReduction(uint8_t actor) const;
  uint8_t talentPoints(uint8_t actor) const;
  bool canLearnTalents(uint8_t actor) const;
  CombatError learnTalent(uint8_t controller,uint8_t actor,uint8_t talent,uint32_t revision);
  uint32_t threat(uint8_t enemy,uint8_t hero) const;
  uint8_t chooseEnemyTarget() const;
 private:
  CombatGeometry map_,baseMap_;
  DungeonCombatState dungeon_;
  HiveCombatState hive_;
  bool advanceVenomweaver();
  bool advanceBurrower();
  bool checkBurrowerFeet();
  void cleanHive();
  void hiveEntry(uint8_t actor);
  void hiveEffect(HiveAbility ability,uint8_t actor,uint64_t area,uint8_t quality=3);
  uint64_t venomPoolArea(int target,int source) const;
  void refreshDungeonBattle();
  bool advanceDungeonWorker();
  bool advanceDungeonGuardian();
  void nextGuardianPush();
  CombatState state_;
  CharacterProgress characters_[4];
  CharacterEquipment equipment_[4];
  bool testKitGiven_[4]={};
  bool sandboxWeaponTransfer(uint8_t actor,uint8_t from,bool fromBag,uint8_t to,bool toBag) const;
  void supplyTestKit(uint8_t character);
  ProgressionCurve curve_;
  TileObservation board_[TILE_COUNT];
  uint32_t threat_[COMBAT_MAX_UNITS][COMBAT_MAX_UNITS]={};
  uint32_t random_=1,now_=0,aiSince_=0;
  uint8_t randomBelow(uint8_t limit);
  void bump();
  void setBlock(CombatBlock block,uint8_t actor=0);
  void beginTurn();
  void nextTurn();
  void afterAction();
  void damage(uint8_t actor,uint8_t target);
  void settleKills();
  bool checkBoard();
  bool canAttackThisTurn(uint8_t target) const;
  int approachDistance(uint8_t target) const;
  void advanceAI();
  bool skillBusy() const;
  bool checkSkillMotion();
  bool completeLeap(int tile,int facing);
  void beginSkillTurn();
  void pollSkills();
  uint64_t breachPath(uint8_t actor,int destination,bool requireFresh=true) const;
  uint64_t breachLandings(uint8_t actor,bool requireFresh=true) const;
  bool observeBowTarget();
  void resolveBow(const SkillRun& run,int32_t elapsed);
  CombatError beginDawnSkill(uint8_t actor,Skill skill);
  void resolveDawnSkill(const SkillRun& run,int32_t elapsed);
  uint32_t reduceOutgoing(uint8_t actor,uint32_t amount) const;
  void grantFirstHit(uint8_t actor);
  bool observeBreach(const PieceSighting& actual);
  CombatError beginBrakkSkill(uint8_t actor,Skill skill);
  void resolveBrakkSkill(const SkillRun& run,int32_t elapsed);
  uint64_t skillLandings(uint8_t actor) const;
  bool freeSkillTile(int tile,uint8_t except=0) const;
  bool certainSkillPath(uint64_t path) const;
  void skillDamage(uint8_t actor,uint8_t target,uint32_t amount,bool critical=false,bool direct=false,uint8_t talent=0);
  void skillHeal(uint8_t actor,uint8_t target,uint32_t amount,bool critical);
  void skillEntry(uint8_t actor,bool fire=true);
  void finishSkill(Skill skill,uint8_t actor,uint64_t area,uint8_t quality=0);
  void finishSkillState();
  void advanceSolarAI();
  void announceBoss(BossStep step,Skill skill,uint8_t target,uint64_t area,int to=-1,int facing=-1);
  void resolveBossIntent();
  bool directFracture(uint8_t actor,uint8_t target) const;
  bool directGuard(uint8_t target) const;
  void consumeDirectTalents(uint8_t actor,uint8_t target);
  void beginTalentTurn();
  void endTalentTurn(uint8_t actor);
  void cleanTalents();
  bool pollTalents();
  bool pendingTalents() const;
  void finishUpheaval(const SkillMotion& motion);
  CombatError authorize(uint8_t controller,uint8_t actor,uint32_t revision) const;
  CombatError authorizeEquipment(uint8_t controller,uint8_t actor,uint32_t revision) const;
  void applyEquipment(uint8_t actor);
  void applyTalentStats(uint8_t actor,bool resetHealth=false);
};
}

#pragma once
#include "combat_rules.h"
namespace rpg {
enum class Skill : uint8_t {None,Sword,Breath,Push,Leap,Sparks,Bolt,Lightstep,Nova,Sunray,Faultline,Breach,Sunlance,MendingLight,DazzlingLight};
enum class SkillPhase : uint8_t {None,Preview,Timing,Leap,Breach,Aim};
constexpr uint8_t SKILL_COUNT=15;
inline uint32_t skillResultDuration(CombatRuleset rules){return weaponRules(rules)?1000u:1100u;}
inline bool dawnSkill(Skill skill){return skill==Skill::Sunlance||skill==Skill::MendingLight||skill==Skill::DazzlingLight;}
int dawnTimingError(int32_t elapsed);
struct DawnTiming {uint16_t duration,peak,critical,normal;};
DawnTiming dawnTiming(Skill skill);
int dawnTimingError(Skill skill,int32_t elapsed);
struct SunlanceRay {int8_t tiles[4]={-1,-1,-1,-1};uint8_t count=0;};
SunlanceRay sunlanceRay(const CombatGeometry& map,int origin,uint8_t ray);
struct SkillDefinition {
  const char* name;const char* description;uint8_t interval,range;bool offensive;
};
const SkillDefinition& skillDefinition(Skill skill);
uint8_t skillRemaining(uint32_t turn,uint32_t ready);
uint8_t healthLevel(uint32_t hp,uint8_t led);
int skillStep(const CombatGeometry& map,int tile,int direction);
int skillDistance(const CombatGeometry& map,int a,int b);
int skillDirection(const CombatGeometry& map,int a,int b);
uint64_t skillRay(const CombatGeometry& map,int origin,int direction,uint8_t range);
uint64_t skillCone(const CombatGeometry& map,int origin,int direction,uint8_t range);
int swirlError(int direction,int startFacing,int32_t elapsed);
uint8_t swirlQuality(int direction,int startFacing,int32_t elapsed);
uint8_t sunrayZone(const CombatGeometry& map,int origin,int direction,int tile);
uint64_t sunrayArea(const CombatGeometry& map,int origin,int direction,uint8_t zone);
uint64_t leapPath(const CombatGeometry& map,int from,int to);
uint8_t timingQuality(Skill skill,int32_t elapsed);
int timingDirection(int startFacing,int32_t elapsed);
struct SkillMotion {
  uint8_t actor=0,caster=0;int8_t from=-1,to=-1,facing=-1;
  Skill skill=Skill::None;uint64_t path=0;bool turnOnly=false,guardian=false;
  uint8_t talent=0;
};
struct SkillRun {
  SkillPhase phase=SkillPhase::None;Skill skill=Skill::None;
  uint8_t actor=0,target=0;uint64_t area=0;uint32_t starts=0;int8_t facing=-1;
  uint8_t steps=0;int8_t origin=-1;uint64_t route=0;bool ranged=false;
  uint8_t weaponItem=0;uint32_t weaponDamage=0;
  bool charging=false;uint32_t chargeStarts=0;
  uint8_t sunStep=0,sunCritical=0;uint16_t sunPower=0;
};
inline uint32_t dawnDuration(const SkillRun& run){return dawnTiming(run.skill).duration;}
inline uint32_t dawnStart(const SkillRun& run){return run.starts;}
enum class BossStep:uint8_t {None,Move,Turn,Cast,Charge,Fire};
struct BossIntent {
  BossStep step=BossStep::None;Skill skill=Skill::None;uint8_t actor=0,target=0;
  int8_t from=-1,to=-1,facing=-1;uint64_t area=0;uint32_t until=0,sequence=0;
};
struct FireTile {uint32_t until=0;uint8_t owner=0;};
struct SparkTile {int8_t tile=-1;uint8_t owner=0;};
struct SkillEffect {
  uint32_t sequence=0,started=0;Skill skill=Skill::None;
  uint8_t actor=0,quality=0;uint64_t area=0;
  int8_t origin=-1;bool ranged=false;
  uint8_t target=0,reduction=0;
};
struct SkillRange {
  uint8_t actor=0,controller=0;Skill skill=Skill::None;uint32_t until=0;
  int8_t origin=-1,facing=-1;uint64_t area=0,targets=0;
};
struct FractureStatus {uint8_t owner=0;uint32_t until=0;};
struct AftershockStatus {uint64_t area=0;uint32_t due=0,power=0;int8_t origin=-1;};
struct DazzleStatus {uint8_t target=0,reduction=0,turns=0;};
struct TalentRuntime {
  DazzleStatus dazzles[COMBAT_MAX_UNITS];
  FractureStatus fractures[COMBAT_MAX_UNITS];
  AftershockStatus echoes[COMBAT_MAX_UNITS];
  bool guards[COMBAT_MAX_UNITS]={};
  uint16_t pushes=0;
  uint8_t pushCaster=0,shockActor=0,effectTalent=0;
  int8_t pushDirection=-1;
  uint32_t shockStarts=0,effectId=0;
};
struct TrialSkillState {
  TalentRuntime talents;
  bool enabled=false,health=false;SkillRange range;SkillRun run;SkillMotion motion;SkillEffect effect;BossIntent intent;
  uint32_t turns[COMBAT_MAX_UNITS]={};uint32_t ready[COMBAT_MAX_UNITS][SKILL_COUNT]={};
  uint64_t sparkPreview[COMBAT_MAX_UNITS]={};bool sparkPreviewSet[COMBAT_MAX_UNITS]={};
  FireTile fire[TILE_COUNT];SparkTile sparks[12];
  uint8_t sunrayActor=0;int8_t sunrayFacing=-1;uint32_t sunrayDue=0;
  bool ordinaryRequired=false,heavyThisTurn=false,fullWeightReady=false;int32_t timingError=0;uint32_t timingLatency=0;uint8_t timingFault=0;
};
}

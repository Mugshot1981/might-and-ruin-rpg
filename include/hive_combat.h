#pragma once
#include "combat_rules.h"
namespace rpg {
enum class HiveAbility:uint8_t {None,VenomSpit,ToxicPool,HiveFrenzy,TunnelStrike,Burrow,TunnelWarning};
const char* hiveAbilityName(HiveAbility ability);
enum class BurrowStage:uint8_t {Surface,Lift,Underground,Warning,Place};
struct BurrowerState {BurrowStage stage=BurrowStage::Surface;uint32_t ready=2;uint64_t trail=0;uint8_t target=0;int8_t exit=-1,facing=-1,victim=-1;};
enum class BurrowMotionKind:uint8_t {None,Lift,Place,Remove};
struct BurrowMotion {BurrowMotionKind kind=BurrowMotionKind::None;uint8_t actor=0;int8_t tile=-1,facing=-1;};
struct HivePool {uint8_t owner=0;uint64_t area=0;uint32_t untilRound=0;};
struct HiveBuff {uint8_t source=0,turns=0;};
struct HiveCombatState {
 HiveAbility casting=HiveAbility::None,effect=HiveAbility::None;
 uint8_t effectActor=0;uint32_t effectSequence=0;
 HivePool pools[COMBAT_MAX_UNITS];HiveBuff buffs[COMBAT_MAX_UNITS];
 BurrowerState burrowers[COMBAT_MAX_UNITS];
 uint32_t poisonedAt[4]={};bool poisoned[4]={};
};
}

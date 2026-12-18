#include "bow_attack.h"
#include "combat_engine.h"
#include "brakk_rules.h"
#include <algorithm>
#include <cstdlib>
namespace rpg {
int bowTimingError(int32_t elapsed){
  if(elapsed<0||elapsed>=int32_t(BOW_TIMING_MS))return 1200;
  const int e=std::abs(int(elapsed)-1200);
  if(e<=90)return e;
  if(e<=135)return 90+(e-90)*2;
  if(e<=240)return 180+(e-135)*220/105;
  if(e<=600)return 400+(e-240)*400/360;
  return 1200;
}
uint64_t bowLine(const CombatGeometry& g,const TileObservation* board,int from,int to){
  if(!board)return 0;
  const auto route=combatLine(g,from,to,3);if(!route)return 0;
  for(int tile=0;tile<TILE_COUNT;++tile)if(route&(uint64_t(1)<<tile)){
    if(!usableTile(board[tile])||(tile!=from&&tile!=to&&board[tile].match.kind!=MatchKind::Empty))return 0;
  }
  return route;
}

uint64_t CombatEngine::bowArea(uint8_t actor) const {
  if(!rangedAttack(actor)||actor<1||actor>COMBAT_MAX_UNITS)return 0;
  const auto& u=state_.units[actor-1];const auto fan=skillCone(map_,u.tile,u.facing,3);uint64_t area=0;
  for(int tile=0;tile<TILE_COUNT;++tile)if((fan&(uint64_t(1)<<tile))&&bowLine(map_,board_,u.tile,tile))area|=uint64_t(1)<<tile;
  return area;
}
uint64_t CombatEngine::bowTargets(uint8_t actor) const {
  if(!rangedAttack(actor)||actor<1||actor>COMBAT_MAX_UNITS)return 0;
  const auto& u=state_.units[actor-1];const auto area=bowArea(actor);uint64_t targets=0;
  for(const auto& enemy:state_.units)if(combatPresent(enemy)&&enemy.team!=u.team&&(area&(uint64_t(1)<<enemy.tile))&&bowLine(map_,board_,u.tile,enemy.tile))targets|=uint64_t(1)<<enemy.tile;
  return targets;
}
bool CombatEngine::observeBowTarget(){
  auto& run=state_.skills.run;const auto& actor=state_.units[run.actor-1];
  for(int t=0;t<TILE_COUNT;++t)if(!usableTile(board_[t])){setBlock(CombatBlock::Sensors);return false;}
  const bool dawn=dawnSkill(run.skill);uint8_t missing=0;const auto area=dawn?dawnArea(actor.id,run.skill,true):bowTargets(actor.id);
  for(const auto& u:state_.units)if(combatPresent(u)){
    const auto seen=pieceSighting(u.id);
    if(seen.presence==PiecePresence::Present&&seen.tile==u.tile&&seen.facing==u.facing)continue;
    const bool lifted=(dawn||u.team!=actor.team)&&seen.presence==PiecePresence::Missing&&board_[u.tile].match.kind==MatchKind::Empty&&(area&(uint64_t(1)<<u.tile));
    if(!lifted||missing||(run.target&&run.target!=u.id)){
      run=SkillRun();state_.recovery=true;setBlock(CombatBlock::Restore,u.id);return false;
    }
    missing=u.id;
  }
  if(missing){if(run.target!=missing){run.target=missing;bump();}setBlock(CombatBlock::Moving,missing);return false;}
  if(run.target){
    const auto& target=state_.units[run.target-1];const auto path=dawn?(target.tile==actor.tile?uint64_t(1)<<target.tile:combatLine(map_,actor.tile,target.tile,run.skill==Skill::MendingLight&&(talentsFor(actor.id)&talentBit(Talent::GentleReach))?4:3)):bowLine(map_,board_,actor.tile,target.tile);
    if(!path||!(area&(uint64_t(1)<<target.tile))){run=SkillRun();setBlock(CombatBlock::None);bump();return true;}
    run.phase=SkillPhase::Timing;run.area=uint64_t(1)<<target.tile;run.route=path;run.steps=skillDistance(map_,actor.tile,target.tile);run.starts=now_+run.steps*(dawn?120:BOW_TRACE_STEP_MS);bump();
  }
  setBlock(CombatBlock::None);return true;
}
void CombatEngine::resolveBow(const SkillRun& run,int32_t elapsed){
  const bool missed=elapsed>=int32_t(BOW_TIMING_MS);const int error=bowTimingError(elapsed);const auto& actor=state_.units[run.actor-1];
  const auto mask=talentsFor(actor.id);const bool weight=(mask&talentBit(Talent::FullWeight))&&state_.skills.fullWeightReady;
  if(!missed){const auto& target=state_.units[run.target-1];const int toward=skillDirection(map_,target.tile,actor.tile),delta=(toward-target.facing+6)%6;const bool rear=delta!=0&&delta!=1&&delta!=5;
    skillDamage(actor.id,target.id,rpgDamage(run.weaponDamage,executionPermille(error),target.stats.armor,rear,weight,directFracture(actor.id,target.id),directGuard(target.id)),executionQuality(error)==4,true);
  }
  state_.skills.fullWeightReady=false;state_.skills.timingError=error;if(missed)state_.skills.timingFault=3;
  finishSkill(Skill::Sword,actor.id,run.area,missed?0:executionQuality(error));state_.skills.effect.ranged=true;finishSkillState();
}
}

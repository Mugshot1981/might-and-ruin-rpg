#include "combat_engine.h"
#include "brakk_rules.h"
#include <algorithm>
#include <cstring>
namespace rpg {
CombatError CombatEngine::setSkillOrder(uint8_t controller,uint8_t actor,const uint8_t order[6],uint32_t revision){
  if(revision!=state_.revision)return CombatError::Stale;
  if(!weaponRules(state_.ruleset)||state_.phase==CombatPhase::Setup||!order||actor<1||actor>COMBAT_MAX_UNITS)return CombatError::Invalid;
  const auto& unit=state_.units[actor-1];
  if(!unit.id||unit.team!=CombatTeam::Party)return CombatError::Invalid;
  if(!controller||unit.controller!=controller)return CombatError::NotOwner;
  if(state_.phase==CombatPhase::Playing&&state_.active!=actor&&!sandboxEditable())return CombatError::NotActive;
  if(skillBusy()||state_.pending.active()||state_.block!=CombatBlock::None||state_.recovery)return CombatError::Blocked;
  if(!earnedTalents())for(int n=0;n<6;++n)if(order[n]>11)return CombatError::Invalid;
  auto profile=state_.brakk;bool changed=false;
  if(earnedTalents()){const auto& saved=characters_[unit.characterId-1];profile.level=state_.sandbox?65:saved.level;profile.selectedTalents=saved.talents;profile.customTalents=true;}
  for(int i=0;i<6;++i){changed|=profile.order[i]!=order[i];profile.order[i]=order[i];}
  if(!profile.valid())return CombatError::Invalid;
  if(earnedTalents()){int filled=0;for(int n=0;n<6;++n)filled+=order[n]!=0;if(filled!=6)return CombatError::Invalid;}
  if(earnedTalents()){auto& saved=characters_[unit.characterId-1].order;for(int n=0;n<6;++n){changed|=saved[n]!=order[n];saved[n]=order[n];}}
  if(changed){state_.brakk=profile;bump();}
  return CombatError::Ok;
}
const char* CombatEngine::brakkSkillReason(uint8_t actor,Skill skill) const {
  if(!weaponRules(state_.ruleset)||actor<1||actor>COMBAT_MAX_UNITS||!brakkSkillAllowed(skill))return "unavailable";
  const auto& u=state_.units[actor-1];const auto& k=state_.skills;const auto id=static_cast<uint8_t>(skill);
  if(!u.id||u.team!=CombatTeam::Party)return "unavailable";
  if(dawnSkill(skill)&&!earnedTalents())return "unavailable";
  if(!skillLearned(actor,skill))return "not-learned";
  if(state_.phase!=CombatPhase::Playing)return "not-playing";
  if(state_.active!=actor)return "not-your-turn";
  if(state_.block==CombatBlock::Sensors)return "uncertain-reading";
  if(state_.block==CombatBlock::Restore||state_.recovery)return "restore-pieces";
  if(state_.block==CombatBlock::Remove)return "remove-defeated";
  if(state_.ruleset==CombatRuleset::Dungeon&&dungeon_.paused)return "finish-effect";
  if(pendingTalents())return "finish-effect";
  if(state_.pending.active()||state_.block==CombatBlock::Moving)return "place-hero";
  if(!state_.ap)return "no-ap";
  if(k.run.phase==SkillPhase::Breach)return "place-hero";
  if(skillBusy())return (k.run.phase==SkillPhase::Timing||k.run.phase==SkillPhase::Aim)&&k.run.actor==actor&&k.run.skill==skill?"":"finish-skill";
  if(skillRemaining(k.turns[actor-1],k.ready[actor-1][id]))return "cooldown";
  if(skillDefinition(skill).offensive&&state_.attacked)return "attack-used";
  if(skill==Skill::Breach){
    if(breachLandings(actor))return "";
    return breachLandings(actor,false)?"uncertain-path":"no-landing";
  }
  if(dawnSkill(skill)){
    if(skill==Skill::MendingLight&&state_.ruleset==CombatRuleset::Dungeon&&dungeon_.exploring)return "combat-only";
    return dawnArea(actor,skill,true)?"":"no-spell-target";
  }
  if(!u.stats.damage)return "no-weapon";
  if(skill==Skill::Sword&&rangedAttack(actor))return bowTargets(actor)?"":"no-bow-target";
  const auto area=skill==Skill::Sword?skillRay(map_,u.tile,u.facing,1):skillRay(map_,u.tile,u.facing,3);
  if(!certainSkillPath(area))return "uncertain-path";
  for(const auto& enemy:state_.units)if(combatPresent(enemy)&&enemy.team!=u.team&&(area&(uint64_t(1)<<enemy.tile)))return "";
  if(skill==Skill::Sword)for(const auto& enemy:state_.units)
    if(combatPresent(enemy)&&enemy.team!=u.team&&combatDirection(map_,u.tile,enemy.tile)>=0)return "face-enemy";
  return skill==Skill::Sword?"no-target":"no-line-target";
}
uint64_t CombatEngine::breachPath(uint8_t actor,int destination,bool requireFresh) const {
  if(actor<1||actor>COMBAT_MAX_UNITS||destination<0||destination>=TILE_COUNT)return 0;
  uint8_t costs[TILE_COUNT];int8_t previous[TILE_COUNT];
  combatRoutes(map_,board_,state_.units,actor,3,costs,previous,requireFresh,true);
  if(!costs[destination])return 0;
  uint64_t path=uint64_t(1)<<destination;int at=destination;
  for(int step=0;step<3&&at!=state_.units[actor-1].tile;++step){
    at=previous[at];if(at<0)return 0;path|=uint64_t(1)<<at;
  }
  return at==state_.units[actor-1].tile?path:0;
}
uint64_t CombatEngine::breachLandings(uint8_t actor,bool requireFresh) const {
  uint8_t costs[TILE_COUNT];combatRoutes(map_,board_,state_.units,actor,3,costs,nullptr,requireFresh,true);
  uint64_t area=0;for(int tile=0;tile<TILE_COUNT;++tile)if(costs[tile])area|=uint64_t(1)<<tile;
  return area;
}
CombatError CombatEngine::previewRange(uint8_t controller,uint8_t actor,Skill skill,uint32_t revision){
  if(revision!=state_.revision)return CombatError::Stale;
  if(!weaponRules(state_.ruleset)||actor<1||actor>COMBAT_MAX_UNITS)return CombatError::Invalid;
  const auto& u=state_.units[actor-1];
  if(!u.id||u.team!=CombatTeam::Party)return CombatError::Invalid;
  if(!controller||u.controller!=controller)return CombatError::NotOwner;
  if(skill==Skill::None){if(state_.skills.range.actor==actor&&state_.skills.range.controller==controller)state_.skills.range=SkillRange();return CombatError::Ok;}
  if(!brakkSkillAllowed(skill))return CombatError::Invalid;
  if(state_.phase!=CombatPhase::Playing||state_.active!=actor||!u.hp)return CombatError::NotActive;
  if(state_.block!=CombatBlock::None||state_.recovery||state_.pending.active()||pendingTalents()||state_.skills.run.phase!=SkillPhase::None||
     state_.skills.intent.step!=BossStep::None||state_.skills.motion.actor)return CombatError::Blocked;
  auto& v=state_.skills.range;v=SkillRange();v.actor=actor;v.controller=controller;v.skill=skill;v.until=now_+2000;v.origin=u.tile;v.facing=u.facing;
  return CombatError::Ok;
}
SkillRange CombatEngine::rangeView() const {
  auto v=state_.skills.range;const auto& k=state_.skills;
  if(!v.actor||!weaponRules(state_.ruleset)||state_.phase!=CombatPhase::Playing||state_.active!=v.actor||
     int32_t(now_-v.until)>=0||state_.block!=CombatBlock::None||state_.recovery||state_.pending.active()||
     k.run.phase!=SkillPhase::None||k.motion.actor||k.intent.step!=BossStep::None||
     (k.effect.sequence&&uint32_t(now_-k.effect.started)<1000))return SkillRange();
  const auto& u=state_.units[v.actor-1];
  if(!u.hp||u.tile!=v.origin||u.facing!=v.facing||!certainTile(u.tile))return SkillRange();
  if(dawnSkill(v.skill)){v.area=dawnArea(v.actor,v.skill);v.targets=dawnArea(v.actor,v.skill,true);}
  else if(v.skill==Skill::Breach)v.area=breachLandings(v.actor);
  else if(v.skill==Skill::Sword&&rangedAttack(v.actor)){v.area=bowArea(v.actor);v.targets=bowTargets(v.actor);}
  else{
    int at=u.tile;const int reach=v.skill==Skill::Sword?1:3;
    for(int step=0;step<reach;++step){at=skillStep(map_,at,u.facing);if(at<0||!(map_.allowed&(uint64_t(1)<<at))||!certainTile(at))break;v.area|=uint64_t(1)<<at;}
    for(const auto& enemy:state_.units)if(combatPresent(enemy)&&enemy.team!=u.team&&(v.area&(uint64_t(1)<<enemy.tile)))v.targets|=uint64_t(1)<<enemy.tile;
  }
  return v;
}
bool CombatEngine::observeBreach(const PieceSighting& actual){
  auto& run=state_.skills.run;auto& actor=state_.units[run.actor-1];
  if(actual.presence!=PiecePresence::Present){
    const bool lifted=actual.presence==PiecePresence::Missing&&usableTile(board_[actor.tile])&&board_[actor.tile].match.kind==MatchKind::Empty;
    if(lifted&&!run.steps){run.steps=1;bump();}
    setBlock(lifted?CombatBlock::Moving:CombatBlock::Sensors,actor.id);return false;
  }
  if(actual.tile==actor.tile&&actual.facing==actor.facing){
    if(run.steps){run=SkillRun();bump();}
    setBlock(CombatBlock::None);return true;
  }
  run.steps=1;
  const auto path=breachPath(actor.id,actual.tile);
  if(!path){
    if(breachPath(actor.id,actual.tile,false))setBlock(CombatBlock::Sensors,actor.id);
    else {state_.recovery=true;setBlock(CombatBlock::Restore,actor.id);}
    return false;
  }
  const int origin=actor.tile;uint8_t steps=0;for(int tile=0;tile<TILE_COUNT;++tile)if(path&(uint64_t(1)<<tile))++steps;--steps;
  actor.tile=actual.tile;actor.facing=actual.facing;
  const auto talents=talentsFor(actor.id);
  state_.skills.fullWeightReady=(talents&talentBit(Talent::FullWeight))&&steps>=2&&!state_.attacked;
  if(talents&talentBit(Talent::ImpactGuard))state_.skills.talents.guards[actor.id-1]=true;
  finishSkill(Skill::Breach,actor.id,path);
  state_.skills.effect.origin=origin;
  state_.last.kind=CombatAction::Move;state_.last.from=origin;state_.last.to=actor.tile;state_.last.facing=actor.facing;
  skillEntry(actor.id);setBlock(CombatBlock::None);finishSkillState();return true;
}
CombatError CombatEngine::beginBrakkSkill(uint8_t actor,Skill skill){
  if(!brakkSkillAllowed(skill))return CombatError::Invalid;
  const auto reason=brakkSkillReason(actor,skill);
  if(*reason)return std::strcmp(reason,"uncertain-path")==0?CombatError::NotReady:CombatError::NoAttack;
  auto& k=state_.skills;const auto& unit=state_.units[actor-1];const auto id=static_cast<uint8_t>(skill);
  if(!k.enabled||(skillDefinition(skill).offensive&&state_.attacked)||skillRemaining(k.turns[actor-1],k.ready[actor-1][id]))return CombatError::NoAttack;
  if(skill==Skill::Breach&&!(talentsFor(actor)&talentBit(Talent::Breach)))return CombatError::NoAttack;
  if(dawnSkill(skill))return beginDawnSkill(actor,skill);
  SkillRun run;run.skill=skill;run.actor=actor;run.phase=SkillPhase::Timing;run.origin=unit.tile;
  const auto* weapon=basicWeapon(actor);run.weaponItem=weapon?weapon->id:0;run.weaponDamage=unit.stats.damage;
  run.facing=unit.facing;run.starts=now_+650;
  if(skill==Skill::Sword&&rangedAttack(actor)){
    run.phase=SkillPhase::Aim;run.ranged=true;run.starts=0;run.area=bowTargets(actor);
    k.range=SkillRange();k.run=run;k.health=false;k.timingFault=0;bump();return CombatError::Ok;
  }
  if(skill==Skill::Breach){
    run.phase=SkillPhase::Breach;run.starts=0;run.area=breachLandings(actor);
    if(!run.area)return CombatError::NoAttack;
  }else if(skill==Skill::Sword){
    const int tile=skillStep(map_,unit.tile,unit.facing);
    for(const auto& target:state_.units)if(combatPresent(target)&&target.team!=unit.team&&target.tile==tile&&attackDamage(actor,target.id)){
      run.target=target.id;run.area=uint64_t(1)<<tile;break;
    }
    if(!run.target)return CombatError::NoAttack;
    // The light may start at any direction; physical facing and target stay fixed.
    run.facing=randomBelow(6);
  }else{
    run.area=skillRay(map_,unit.tile,unit.facing,3);
    bool target=false;
    for(const auto& enemy:state_.units)if(combatPresent(enemy)&&enemy.team!=unit.team&&(run.area&(uint64_t(1)<<enemy.tile)))target=true;
    if(!target)return CombatError::NoAttack;
  }
  if(!certainSkillPath(run.area))return CombatError::NotReady;
  k.range=SkillRange();k.run=run;k.health=false;k.timingFault=0;bump();return CombatError::Ok;
}
void CombatEngine::resolveBrakkSkill(const SkillRun& run,int32_t elapsed){
  const auto& actor=state_.units[run.actor-1];uint8_t best=0;
  const auto talents=talentsFor(actor.id);
  const bool fullWeight=(talents&talentBit(Talent::FullWeight))&&state_.skills.fullWeightReady;
  const bool expired=elapsed>=static_cast<int32_t>(brakkTimingDuration(run.skill));
  if(expired)state_.skills.timingFault=3;
  int bestError=1200;
  for(auto& target:state_.units)if(combatPresent(target)&&target.team!=actor.team&&(run.area&(uint64_t(1)<<target.tile))){
    const int error=expired?1200:run.skill==Skill::Sword?
      swirlError(skillDirection(map_,actor.tile,target.tile),run.facing,elapsed):
      faultlineError(uint8_t(skillDistance(map_,actor.tile,target.tile)-1),elapsed);
    const bool rear=run.skill==Skill::Sword&&facingDefense(map_,target.tile,target.facing,actor.tile)==Defense::Vulnerable;
    const auto quality=executionQuality(error);
    const bool direct=run.skill==Skill::Sword;
    const auto amount=rpgDamage(run.weaponDamage,executionPermille(error),target.stats.armor,rear,fullWeight,direct&&directFracture(actor.id,target.id),direct&&directGuard(target.id));
    skillDamage(actor.id,target.id,amount,quality==4,direct);
    if(run.skill==Skill::Faultline&&target.hp&&quality>=3){
      if(talents&talentBit(Talent::Fracture)){auto& mark=state_.skills.talents.fractures[target.id-1];mark.owner=actor.id;mark.until=state_.skills.turns[actor.id-1]+1;}
      if(talents&talentBit(Talent::Upheaval)){auto& t=state_.skills.talents;t.pushes|=uint16_t(1)<<(target.id-1);t.pushCaster=actor.id;t.pushDirection=actor.facing;}
    }
    best=std::max(best,quality);bestError=std::min(bestError,error);
  }
  state_.skills.fullWeightReady=false;
  if(run.skill==Skill::Faultline&&(talents&talentBit(Talent::Aftershock))){auto& echo=state_.skills.talents.echoes[actor.id-1];echo.area=run.area;echo.origin=run.origin;echo.power=actor.stats.damage;echo.due=state_.skills.turns[actor.id-1]+1;}
  state_.skills.timingError=bestError;
  finishSkill(run.skill,actor.id,run.area,best);finishSkillState();
}
}

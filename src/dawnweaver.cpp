#include "combat_engine.h"
#include "brakk_rules.h"
#include <algorithm>
#include <cstdlib>
namespace rpg {
uint8_t dawnPowerBonus(TalentMask talents){return 5*talentRank(talents,static_cast<uint8_t>(Talent::SpellPower));}
uint32_t dawnBasePower(Skill skill,TalentMask talents){
 return skill==Skill::Sunlance?14+((talents&talentBit(Talent::FocusedLight))?3:0):skill==Skill::MendingLight?((talents&talentBit(Talent::Warmth))?10:8):((talents&talentBit(Talent::DeepGlare))?25:20);
}
uint32_t dawnHealing(TalentMask talents,uint8_t quality){
 if(!quality)return 0;
 const uint32_t numerator=dawnBasePower(Skill::MendingLight,talents)*(quality==4?3:quality==2?3:1)*(100+dawnPowerBonus(talents));
 const uint32_t denominator=100*(quality==4?2:quality==3?1:quality==2?4:2);
 return (numerator+denominator/2)/denominator;
}
DawnTiming dawnTiming(Skill skill){return skill==Skill::Sunlance?DawnTiming{1800,1200,100,220}:skill==Skill::MendingLight?DawnTiming{2400,1600,80,260}:DawnTiming{2400,1200,60,180};}
SunlanceRay sunlanceRay(const CombatGeometry& geometry,int origin,uint8_t ray){
 auto map=geometry;if(map.effectFloor)map.allowed=map.effectFloor;
 SunlanceRay out;if(origin<0||origin>=TILE_COUNT||!(map.allowed&(uint64_t(1)<<origin)))return out;
 uint8_t length[6]={},directions[6]={};uint8_t count=0;
 for(int d=0;d<6;++d){int tile=origin;for(int step=0;step<3;++step){tile=skillStep(map,tile,d);if(tile<0)break;++length[d];}}
 for(int rank=0;rank<6;++rank){int best=-1;for(int d=0;d<6;++d)if(length[d]&&(best<0||length[d]>length[best]))best=d;if(best<0)break;directions[count++]=best;length[best]=0;}
 int path[4]={origin,-1,-1,-1},steps=0;
 if(count){const int direction=directions[ray%count];for(int n=1;n<4;++n){const int tile=skillStep(map,path[n-1],direction);if(tile<0)break;path[n]=tile;steps=n;}}
 for(int n=steps;n>=0;--n)out.tiles[out.count++]=path[n];
 return out;
}
int dawnTimingError(Skill skill,int32_t elapsed){
 const auto t=dawnTiming(skill);if(elapsed<0||elapsed>=t.duration)return 1200;
 const int distance=std::abs(int(elapsed)-t.peak);
 if(distance<=t.critical)return distance*90/t.critical;
 if(distance<=t.normal)return 91+(distance-t.critical-1)*89/(t.normal-t.critical-1);
 if(distance<=t.normal+220)return 181+(distance-t.normal-1)*219/219;
 return std::min(1200,401+(distance-t.normal-220)*799/1200);
}
int dawnTimingError(int32_t elapsed){return dawnTimingError(Skill::DazzlingLight,elapsed);}
CombatError CombatEngine::chargeDawnSkill(uint8_t controller,uint8_t actor,uint32_t revision,uint32_t occurred,uint32_t received,uint32_t cast){
 now_=received;const auto allowed=authorize(controller,actor,revision);if(allowed!=CombatError::Ok)return allowed;
 // Old clients may not start the retired hold/release minigame.
 (void)occurred;(void)cast;return CombatError::Invalid;
}
bool CombatEngine::skillLearned(uint8_t actor,Skill skill) const {
 if(actor<1||actor>COMBAT_MAX_UNITS||!state_.units[actor-1].id||state_.units[actor-1].team!=CombatTeam::Party)return false;
 const auto mask=talentsFor(actor);
 if(skill==Skill::Sword)return true;
 if(skill==Skill::Faultline)return !earnedTalents()||(mask&talentBit(Talent::Faultline));
 if(skill==Skill::Breach)return mask&talentBit(Talent::Breach);
 if(!earnedTalents())return false;
 return skill==Skill::Sunlance?(mask&talentBit(Talent::Sunlance)):skill==Skill::MendingLight?(mask&talentBit(Talent::MendingLight)):skill==Skill::DazzlingLight&&(mask&talentBit(Talent::DazzlingLight));
}
const uint8_t* CombatEngine::skillOrder(uint8_t actor) const {
 if(earnedTalents()&&actor>=1&&actor<=4&&state_.units[actor-1].characterId)return characters_[state_.units[actor-1].characterId-1].order;
 return state_.brakk.order;
}
void CombatEngine::grantFirstHit(uint8_t actor){
 if(state_.sandbox)return;
 if(!earnedTalents()||actor<1||actor>4)return;
 const auto& hero=state_.units[actor-1];if(!hero.id||hero.team!=CombatTeam::Party||hero.characterId<1||hero.characterId>4)return;
 auto& progress=characters_[hero.characterId-1];if(progress.firstHitGranted)return;
 progress.firstHitGranted=progress.firstChoicePending=true;if(progress.points<UINT8_MAX)++progress.points;if(!++progress.talentSequence)++progress.talentSequence;bump();
}
uint8_t CombatEngine::dazzleReduction(uint8_t actor) const {
 uint8_t result=0;for(const auto& mark:state_.skills.talents.dazzles)if(mark.target==actor&&mark.turns)result=std::max(result,mark.reduction);return result;
}
uint32_t CombatEngine::reduceOutgoing(uint8_t actor,uint32_t amount) const {
 const auto reduction=dazzleReduction(actor);const uint32_t bonus=actor&&actor<=COMBAT_MAX_UNITS&&hive_.buffs[actor-1].turns?120:100;
 return uint32_t(std::min<uint64_t>(UINT32_MAX,(uint64_t(amount)*(100-reduction)*bonus+5000)/10000));
}
uint64_t CombatEngine::dawnArea(uint8_t actor,Skill skill,bool targetsOnly) const {
 if(actor<1||actor>COMBAT_MAX_UNITS||!dawnSkill(skill))return 0;
 const auto& caster=state_.units[actor-1];if(!caster.id||!caster.hp)return 0;
 const int reach=skill==Skill::MendingLight&&(talentsFor(actor)&talentBit(Talent::GentleReach))?4:3;
 const auto fan=skillCone(map_,caster.tile,caster.facing,reach);uint64_t area=0;
 for(int tile=0;tile<TILE_COUNT;++tile){
  if(!(map_.allowed&(uint64_t(1)<<tile))||!certainTile(tile)||combatDistance(map_,caster.tile,tile)>reach||(skill==Skill::Sunlance&&!(fan&(uint64_t(1)<<tile))))continue;
  const auto line=tile==caster.tile?uint64_t(1)<<tile:combatLine(map_,caster.tile,tile,reach);if(!line)continue;
  bool clear=true;for(int t=0;t<TILE_COUNT;++t)if((line&(uint64_t(1)<<t))&&(!certainTile(t)||(t!=caster.tile&&t!=tile&&board_[t].match.kind!=MatchKind::Empty)))clear=false;
  if(!clear)continue;
  bool target=false;for(const auto& unit:state_.units)if(combatPresent(unit)&&unit.tile==tile)target|=skill==Skill::MendingLight?unit.team==caster.team&&unit.hp<unit.stats.maxHp:unit.team!=caster.team;
  if(!targetsOnly||target)area|=uint64_t(1)<<tile;
 }
 return area;
}
CombatError CombatEngine::beginDawnSkill(uint8_t actor,Skill skill){
 const auto targets=dawnArea(actor,skill,true);if(!targets)return CombatError::NoAttack;
 SkillRun run;run.skill=skill;run.actor=actor;run.phase=SkillPhase::Aim;run.origin=state_.units[actor-1].tile;run.facing=state_.units[actor-1].facing;run.area=targets;
 state_.skills.range=SkillRange();state_.skills.run=run;state_.skills.health=false;state_.skills.timingFault=0;bump();return CombatError::Ok;
}
void CombatEngine::resolveDawnSkill(const SkillRun& run,int32_t elapsed){
 const bool missed=elapsed<0||elapsed>=dawnTiming(run.skill).duration;int error=dawnTimingError(run.skill,elapsed);uint8_t quality=missed?0:executionQuality(error);const auto mask=talentsFor(run.actor);
 uint16_t execution=executionPermille(error);
 if(run.skill==Skill::Sunlance&&!missed){
  const uint16_t total=run.sunPower+execution;const uint8_t criticals=run.sunCritical+(quality==4?1:0);
  if(run.sunStep<2){auto& next=state_.skills.run;next.sunPower=total;next.sunCritical=criticals;++next.sunStep;next.starts=now_+400;bump();return;}
  execution=total/3;quality=criticals==3?4:execution>=1000?3:execution>=750?2:1;
  error=quality==4?0:quality==3?180:quality==2?400:1200;
 }
 if(!missed&&run.target>=1&&run.target<=COMBAT_MAX_UNITS){
  const auto& target=state_.units[run.target-1];
  if(run.skill==Skill::Sunlance){const uint32_t power=dawnBasePower(run.skill,mask);const auto strength=(mask&talentBit(Talent::SteadyBeam))?std::max<uint16_t>(750,execution):execution;skillDamage(run.actor,run.target,rpgDamage(power,strength,target.stats.ward,false,false,directFracture(run.actor,target.id),directGuard(target.id),dawnPowerBonus(mask)),quality==4,true);}
  else if(run.skill==Skill::MendingLight){skillHeal(run.actor,run.target,dawnHealing(mask,quality),quality==4);}
  else if(run.skill==Skill::DazzlingLight){auto& mark=state_.skills.talents.dazzles[run.actor-1];mark.target=run.target;mark.reduction=5+quality*5+((mask&talentBit(Talent::DeepGlare))?5:0);mark.turns=(mask&talentBit(Talent::LastingGlare))?3:2;}
 }
 state_.skills.timingError=error;if(missed)state_.skills.timingFault=3;
 finishSkill(run.skill,run.actor,run.area,quality);
 state_.skills.effect.target=run.target;
 state_.skills.effect.reduction=run.skill==Skill::DazzlingLight&&!missed?dazzleReduction(run.target):0;
 finishSkillState();
}
}

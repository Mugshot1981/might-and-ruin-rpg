#include "combat_engine.h"
#include "brakk_rules.h"
#include "combat_profile.h"
#include <algorithm>

namespace rpg {
TalentMask CombatEngine::talentsFor(uint8_t actor) const {
 if(!weaponRules(state_.ruleset)||actor<1||actor>COMBAT_MAX_UNITS)return 0;
 const auto& hero=state_.units[actor-1];if(!hero.id||hero.team!=CombatTeam::Party)return 0;
 return state_.brakk.progression?characterProgress(hero.characterId).talents:state_.brakk.talentMask();
}
uint8_t CombatEngine::talentPoints(uint8_t actor) const {
 if(!weaponRules(state_.ruleset)||actor<1||actor>COMBAT_MAX_UNITS||!state_.units[actor-1].id||state_.units[actor-1].team!=CombatTeam::Party)return 0;
 return state_.brakk.progression?characterProgress(state_.units[actor-1].characterId).points:state_.brakk.unspent();
}
bool CombatEngine::canLearnTalents(uint8_t actor) const {
 if(!weaponRules(state_.ruleset)||state_.phase==CombatPhase::Setup||actor<1||actor>COMBAT_MAX_UNITS)return false;
 const auto& hero=state_.units[actor-1];if(!hero.id||hero.team!=CombatTeam::Party)return false;
 if(skillBusy()||state_.pending.active()||state_.recovery||state_.block!=CombatBlock::None)return false;
 if(state_.sandbox)return canSetSandboxLevel(actor);
 return (earnedTalents()&&characterProgress(hero.characterId).firstChoicePending)||state_.phase!=CombatPhase::Playing||(state_.ruleset==CombatRuleset::Dungeon&&dungeon_.exploring)||(state_.brakk.practice&&state_.active==actor);
}
CombatError CombatEngine::learnTalent(uint8_t controller,uint8_t actor,uint8_t talent,uint32_t revision){
 if(revision!=state_.revision)return CombatError::Stale;
 if(!weaponRules(state_.ruleset)||actor<1||actor>COMBAT_MAX_UNITS||!talentDefinition(talent))return CombatError::Invalid;
 const auto& hero=state_.units[actor-1];
 if(!hero.id||hero.team!=CombatTeam::Party)return CombatError::Invalid;
 if(!controller||hero.controller!=controller)return CombatError::NotOwner;
 if(!canLearnTalents(actor))return state_.phase==CombatPhase::Playing&&!state_.brakk.practice?CombatError::TalentDuringCombat:CombatError::Blocked;
 if(!earnedTalents()&&talent>6)return CombatError::Invalid;
 talent=talentNextRank(talentsFor(actor),talent);if(!talent)return CombatError::TalentKnown;
 const auto required=talentRequirements(talent,earnedTalents());
 if((talentsFor(actor)&required)!=required)return CombatError::TalentPrerequisite;
 const auto reason=talentPurchase(talentsFor(actor),talentPoints(actor),talent);
 if(reason==TalentPurchase::AlreadyLearned)return CombatError::TalentKnown;
 if(reason==TalentPurchase::Prerequisite)return CombatError::TalentPrerequisite;
 if(reason==TalentPurchase::NoPoints)return CombatError::TalentPoints;
 if(reason==TalentPurchase::ArchetypeLimit)return CombatError::TalentArchetypes;
 if(reason!=TalentPurchase::Ok)return CombatError::Invalid;
 const auto learned=talentsFor(actor)|talentBit(talent);
 if(state_.brakk.progression){
  if(hero.characterId<1||hero.characterId>4)return CombatError::Invalid;
  const auto bought=characters_[hero.characterId-1].learn(talent);characters_[hero.characterId-1].firstChoicePending=false;if(bought!=TalentPurchase::Ok)return CombatError::Invalid;
 }
 state_.brakk.selectedTalents=learned;state_.brakk.customTalents=true;applyTalentStats(actor);bump();return CombatError::Ok;
}
void CombatEngine::applyTalentStats(uint8_t actor,bool resetHealth){
 if(!earnedTalents()||actor<1||actor>COMBAT_MAX_UNITS)return;
 auto& hero=state_.units[actor-1];if(!hero.id||hero.team!=CombatTeam::Party||hero.characterId<1||hero.characterId>4)return;
 const auto mask=talentsFor(actor);const auto armor=characterEquipment(hero.characterId).totals().armor;
 hero.stats.armor=uint32_t(std::min<uint64_t>(UINT32_MAX,(uint64_t(armor)*(100+5*talentRank(mask,17))+50)/100));
 const auto health=talentRank(mask,20);
 if(health||resetHealth){auto profile=BrakkProfile(characterProgress(hero.characterId).level);profile.progression=true;
  const auto base=brakkHeroStats(profile).maxHp;hero.stats.maxHp=uint32_t(std::min<uint64_t>(UINT32_MAX,(uint64_t(base)*(100+5*health)+50)/100));hero.hp=std::min(hero.hp,hero.stats.maxHp);
 }
}
bool CombatEngine::directFracture(uint8_t actor,uint8_t target) const {
 if(!weaponRules(state_.ruleset)||actor<1||actor>COMBAT_MAX_UNITS||target<1||target>COMBAT_MAX_UNITS)return false;
 return state_.units[actor-1].team==CombatTeam::Party&&state_.units[target-1].team==CombatTeam::Enemy&&state_.skills.talents.fractures[target-1].owner;
}
bool CombatEngine::directGuard(uint8_t target) const {
 return weaponRules(state_.ruleset)&&target>=1&&target<=COMBAT_MAX_UNITS&&state_.skills.talents.guards[target-1];
}
void CombatEngine::consumeDirectTalents(uint8_t actor,uint8_t target){
 if(directFracture(actor,target))state_.skills.talents.fractures[target-1]=FractureStatus();
 if(directGuard(target))state_.skills.talents.guards[target-1]=false;
}
bool CombatEngine::pendingTalents() const {
 return weaponRules(state_.ruleset)&&(state_.skills.talents.shockActor||state_.skills.talents.pushes);
}
void CombatEngine::beginTalentTurn(){
 if(!weaponRules(state_.ruleset)||!state_.active)return;
 auto& t=state_.skills.talents;const uint8_t actor=state_.active;
 t.guards[actor-1]=false;
 const auto& echo=t.echoes[actor-1];
 if(echo.area&&static_cast<int32_t>(state_.skills.turns[actor-1]-echo.due)>=0){t.shockActor=actor;t.shockStarts=now_+900;}
}
void CombatEngine::endTalentTurn(uint8_t actor){
 if(actor&&actor<=COMBAT_MAX_UNITS&&hive_.buffs[actor-1].turns&&!--hive_.buffs[actor-1].turns)hive_.buffs[actor-1]=HiveBuff();
 if(!weaponRules(state_.ruleset)||!actor||actor>COMBAT_MAX_UNITS)return;
 for(auto& mark:state_.skills.talents.dazzles)if(mark.target==actor&&mark.turns&&!--mark.turns)mark=DazzleStatus();
 for(auto& mark:state_.skills.talents.fractures)if(mark.owner==actor&&static_cast<int32_t>(state_.skills.turns[actor-1]-mark.until)>=0)mark=FractureStatus();
}
void CombatEngine::cleanTalents(){
 if(!weaponRules(state_.ruleset))return;
 auto& t=state_.skills.talents;
 for(uint8_t index=0;index<COMBAT_MAX_UNITS;++index){
  if(!state_.units[index].id||!state_.units[index].hp){t.fractures[index]=FractureStatus();t.echoes[index]=AftershockStatus();t.guards[index]=false;t.pushes&=~(uint16_t(1)<<index);}
  auto& dazzle=t.dazzles[index];if(dazzle.target&&(!state_.units[index].hp||!state_.units[dazzle.target-1].hp))dazzle=DazzleStatus();
  auto& mark=t.fractures[index];if(mark.owner&&(mark.owner>COMBAT_MAX_UNITS||!state_.units[mark.owner-1].hp))mark=FractureStatus();
 }
 if(t.pushCaster&&(!state_.units[t.pushCaster-1].hp||!t.pushes)){t.pushes=0;t.pushCaster=0;t.pushDirection=-1;}
 if(t.shockActor&&!state_.units[t.shockActor-1].hp)t.shockActor=0;
}
bool CombatEngine::pollTalents(){
 if(!weaponRules(state_.ruleset))return false;
 auto& k=state_.skills;auto& t=k.talents;
 if(t.shockActor){
  const uint8_t actor=t.shockActor;const auto echo=t.echoes[actor-1];
  if(static_cast<int32_t>(now_-t.shockStarts)<0)return true;
  if(!certainSkillPath(echo.area)){setBlock(CombatBlock::Sensors,actor);return true;}
  t.shockActor=0;t.echoes[actor-1]=AftershockStatus();
  for(auto& enemy:state_.units)if(enemy.id&&enemy.hp&&enemy.team!=state_.units[actor-1].team&&(echo.area&(uint64_t(1)<<enemy.tile)))
    skillDamage(actor,enemy.id,rpgDamage(echo.power,500,enemy.stats.armor),false,false,static_cast<uint8_t>(Talent::Aftershock));
  ++k.effect.sequence;k.effect.skill=Skill::Faultline;k.effect.actor=actor;k.effect.area=echo.area;k.effect.origin=echo.origin;k.effect.quality=2;k.effect.started=now_;
  t.effectId=k.effect.sequence;t.effectTalent=static_cast<uint8_t>(Talent::Aftershock);
  state_.last=CombatEvent();state_.last.kind=CombatAction::Attack;state_.last.actor=actor;bump();setBlock(CombatBlock::None);finishSkillState();return true;
 }
 if(!t.pushes)return false;
 if(k.motion.actor)return true;
 while(t.pushes){
  int chosen=-1,distance=-1;
  for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i)if(t.pushes&(uint16_t(1)<<i)){
   const auto& enemy=state_.units[i];
   if(!enemy.id||!enemy.hp){t.pushes&=~(uint16_t(1)<<i);continue;}
   const int far=skillDistance(map_,state_.units[t.pushCaster-1].tile,enemy.tile);if(far>distance){distance=far;chosen=i;}
  }
  if(chosen<0)break;
  auto& enemy=state_.units[chosen];const int to=skillStep(map_,enemy.tile,t.pushDirection);
  if(to<0){t.pushes&=~(uint16_t(1)<<chosen);continue;}
  if(!certainTile(to)){setBlock(CombatBlock::Sensors,enemy.id);return true;}
  if(!freeSkillTile(to)){t.pushes&=~(uint16_t(1)<<chosen);continue;}
  SkillMotion motion;motion.actor=enemy.id;motion.caster=t.pushCaster;motion.from=enemy.tile;motion.to=to;motion.facing=enemy.facing;
  motion.path=(uint64_t(1)<<enemy.tile)|(uint64_t(1)<<to);motion.skill=Skill::Faultline;motion.talent=static_cast<uint8_t>(Talent::Upheaval);
  k.motion=motion;setBlock(CombatBlock::Moving,enemy.id);bump();return true;
 }
 t.pushes=0;t.pushCaster=0;t.pushDirection=-1;setBlock(CombatBlock::None);bump();return false;
}
void CombatEngine::finishUpheaval(const SkillMotion& motion){
 auto& k=state_.skills;auto& t=k.talents;t.pushes&=~(uint16_t(1)<<(motion.actor-1));
 if(!t.pushes){t.pushCaster=0;t.pushDirection=-1;}
 ++k.effect.sequence;k.effect.skill=Skill::Push;k.effect.actor=motion.caster;k.effect.origin=motion.from;k.effect.area=motion.path;k.effect.quality=3;k.effect.started=now_;
 t.effectId=k.effect.sequence;t.effectTalent=static_cast<uint8_t>(Talent::Upheaval);
 state_.last=CombatEvent();state_.last.kind=CombatAction::Move;state_.last.actor=motion.actor;state_.last.from=motion.from;state_.last.to=motion.to;state_.last.facing=motion.facing;
 aiSince_=now_;bump();
}
}

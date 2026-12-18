#include "combat_engine.h"
#include "combat_profile.h"
#include <algorithm>
namespace rpg {
void CombatEngine::configureSandbox(uint16_t passive,uint16_t fixed){
 state_.sandbox=true;state_.fixedDummies=fixed;state_.passiveDummies=passive|fixed;beginDungeonCombat(1,false);
 for(const auto& u:state_.units)if(u.id&&u.team==CombatTeam::Party){auto& p=characters_[u.characterId-1];p.firstHitGranted=true;p.firstChoicePending=false;p.points=uint8_t(std::max<int>(0,int(p.level)-talentCount(p.talents)));}
 state_.sandboxPaused=true;pauseDungeon(true);bump();
}
bool CombatEngine::canPauseSandbox() const {
 return state_.sandbox&&!skillBusy()&&!state_.pending.active()&&state_.skills.intent.step==BossStep::None&&!state_.recovery&&(state_.block==CombatBlock::None||state_.block==CombatBlock::Remove)&&
  (!state_.skills.effect.sequence||uint32_t(now_-state_.skills.effect.started)>=1000);
}
bool CombatEngine::sandboxEditable() const {return state_.sandbox&&state_.sandboxPaused&&!skillBusy()&&!state_.pending.active()&&state_.block==CombatBlock::None;}
bool CombatEngine::canSetSandboxLevel(uint8_t actor) const {
 return state_.sandbox&&state_.phase==CombatPhase::Playing&&actor>=1&&actor<=4&&state_.units[actor-1].id&&state_.units[actor-1].team==CombatTeam::Party&&
  !skillBusy()&&!state_.pending.active()&&!state_.recovery&&state_.block==CombatBlock::None&&state_.skills.intent.step==BossStep::None;
}
CombatError CombatEngine::setSandboxLevel(uint8_t controller,uint8_t actor,uint8_t level,uint32_t revision){
 if(revision!=state_.revision)return CombatError::Stale;
 if(!state_.sandbox||actor<1||actor>4||!state_.units[actor-1].id||state_.units[actor-1].team!=CombatTeam::Party||!curve_.valid()||!level||level>curve_.count)return CombatError::Invalid;
 auto& u=state_.units[actor-1];if(!controller||u.controller!=controller)return CombatError::NotOwner;
 if(!canSetSandboxLevel(actor))return CombatError::Blocked;
 auto& p=characters_[u.characterId-1];if(p.level==level)return CombatError::Ok;
 p.level=level;p.xp=curve_.thresholds[level-1];p.lastGain=0;p.talents=0;p.points=level;p.firstHitGranted=true;p.firstChoicePending=false;++p.sequence;++p.talentSequence;
 auto profile=BrakkProfile(level);profile.progression=true;u.stats.maxHp=brakkHeroStats(profile).maxHp;u.hp=std::min(u.hp,u.stats.maxHp);
 applyTalentStats(actor,true);
 auto& t=state_.skills.talents;t.echoes[actor-1]=AftershockStatus();t.guards[actor-1]=false;t.dazzles[actor-1]=DazzleStatus();
 for(auto& mark:t.fractures)if(mark.owner==actor)mark=FractureStatus();
 if(state_.active==actor){state_.brakk.level=level;state_.skills.fullWeightReady=false;state_.skills.heavyThisTurn=false;}
 state_.skills.range=SkillRange();bump();return CombatError::Ok;
}
CombatError CombatEngine::pauseSandbox(bool paused,uint32_t revision){
 if(revision!=state_.revision)return CombatError::Stale;
 if(!state_.sandbox)return CombatError::Invalid;
 if(paused){if(!canPauseSandbox())return CombatError::Blocked;state_.sandboxPaused=true;pauseDungeon(true);bump();return CombatError::Ok;}
 if(!sandboxEditable()||state_.phase!=CombatPhase::Playing)return CombatError::Blocked;
 for(int t=0;t<TILE_COUNT;++t){if(!usableTile(board_[t]))return CombatError::NotReady;
  if(knownPiece(board_[t])){bool found=false;for(const auto& u:state_.units)found|=u.id&&u.hp&&u.pattern==board_[t].match.patternId;if(!found)return CombatError::NotReady;}}
 for(const auto& u:state_.units)if(u.id&&u.hp){const auto seen=locatePiece(board_,u.pattern);if(seen.presence!=(u.submerged?PiecePresence::Missing:PiecePresence::Present))return CombatError::NotReady;}
 for(auto& u:state_.units)if(combatPresent(u)){const auto seen=locatePiece(board_,u.pattern);u.tile=seen.tile;u.facing=seen.facing;}
 state_.sandboxPaused=false;pauseDungeon(false);aiSince_=now_;bump();return CombatError::Ok;
}
CombatError CombatEngine::setSandboxDummy(uint8_t actor,bool enabled,uint32_t revision){
 if(revision!=state_.revision)return CombatError::Stale;
 if(!sandboxEditable())return CombatError::Blocked;
 if(actor<1||actor>COMBAT_MAX_UNITS||!state_.units[actor-1].id||state_.units[actor-1].team!=CombatTeam::Enemy)return CombatError::Invalid;
 if(enabled&&(state_.fixedDummies&(uint16_t(1)<<(actor-1))))return CombatError::Blocked;
 if(!enabled&&state_.units[actor-1].submerged)return CombatError::Blocked;
 if(enabled)state_.passiveDummies&=~(uint16_t(1)<<(actor-1));else state_.passiveDummies|=uint16_t(1)<<(actor-1);bump();return CombatError::Ok;
}
CombatError CombatEngine::removeSandboxTalent(uint8_t controller,uint8_t actor,uint8_t talent,uint32_t revision){
 if(revision!=state_.revision)return CombatError::Stale;
 if(!state_.sandbox||actor<1||actor>4||!state_.units[actor-1].id||!talentDefinition(talent))return CombatError::Invalid;
 const auto& u=state_.units[actor-1];if(!controller||u.controller!=controller)return CombatError::NotOwner;
 if(!canSetSandboxLevel(actor))return CombatError::Blocked;
 auto mask=talentsFor(actor);const bool hadHealth=talentRank(mask,20)>0;talent=talentRemoveRank(mask,talent);if(!talent)return CombatError::Invalid;mask&=~talentBit(talent);
 bool changed=true;while(changed){changed=false;for(uint8_t id=1;id<=TALENT_COUNT;++id)if((mask&talentBit(id))&&(mask&talentRequirements(id,true))!=talentRequirements(id,true)){mask&=~talentBit(id);changed=true;}}
 auto& p=characters_[u.characterId-1];p.talents=mask;p.points=uint8_t(std::max<int>(0,int(p.level)-talentCount(mask)));++p.talentSequence;
 applyTalentStats(actor,hadHealth);
 auto& runtime=state_.skills.talents;runtime.echoes[actor-1]=AftershockStatus();runtime.guards[actor-1]=false;runtime.dazzles[actor-1]=DazzleStatus();
 for(auto& mark:runtime.fractures)if(mark.owner==actor)mark=FractureStatus();
 if(state_.active==actor){state_.skills.fullWeightReady=false;state_.skills.heavyThisTurn=false;}bump();return CombatError::Ok;
}
CombatError CombatEngine::giveSandboxItem(uint8_t controller,uint8_t actor,uint8_t item,uint32_t revision){
 if(revision!=state_.revision)return CombatError::Stale;
 if(!state_.sandbox||actor<1||actor>4||!state_.units[actor-1].id||!itemDefinition(item))return CombatError::Invalid;
 const auto& u=state_.units[actor-1];if(!controller||u.controller!=controller)return CombatError::NotOwner;
 const auto& def=*itemDefinition(item);if(!sandboxEditable()&&!(canChangeWeapons(actor)&&(itemFits(def,12)||itemFits(def,13))))return CombatError::Blocked;
 if(equipment_[u.characterId-1].receive(item)!=EquipmentError::Ok)return CombatError::EquipmentFull;
 bump();return CombatError::Ok;
}
CombatError CombatEngine::resetSandbox(const TileObservation* board,uint32_t now,uint32_t seed,uint32_t revision){
 if(revision!=state_.revision)return CombatError::Stale;
 if(!state_.sandbox||(!state_.sandboxPaused&&state_.phase==CombatPhase::Playing)||!board)return CombatError::Blocked;
 for(int t=0;t<TILE_COUNT;++t){if(!usableTile(board[t]))return CombatError::NotReady;if(knownPiece(board[t])){bool found=false;for(const auto& u:state_.units)found|=u.id&&u.pattern==board[t].match.patternId;if(!found)return CombatError::NotReady;}}
 CombatUnit seeds[COMBAT_MAX_UNITS];for(const auto& u:state_.units)if(u.id){const auto seen=locatePiece(board,u.pattern);if(seen.presence!=PiecePresence::Present)return CombatError::NotReady;seeds[u.id-1]=u;auto& added=seeds[u.id-1];added.tile=seen.tile;added.facing=seen.facing;added.hp=added.stats.maxHp;added.removed=false;added.submerged=false;added.killedBy=0;added.experience=0;added.experienceAwarded=false;if(added.team==CombatTeam::Party)added.stats.damage=std::max<uint32_t>(1,added.stats.damage);}
 const auto count=state_.unitCount;const auto passive=state_.passiveDummies,fixed=state_.fixedDummies;const auto map=map_;stop();
 const auto result=startDungeonRoom(map,seeds,count,seed,board,now,nullptr,false);if(result==CombatError::Ok)configureSandbox(passive,fixed);return result;
}
}

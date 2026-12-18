#include "combat_engine.h"
#include "brakk_rules.h"
#include "bow_attack.h"
#include <algorithm>
namespace rpg {
const char* hiveAbilityName(HiveAbility ability){switch(ability){case HiveAbility::VenomSpit:return "Venom Spit";case HiveAbility::ToxicPool:return "Toxic Pool";case HiveAbility::HiveFrenzy:return "Hive Frenzy";case HiveAbility::TunnelStrike:return "Tunnel Strike";case HiveAbility::Burrow:return "Burrow";case HiveAbility::TunnelWarning:return "Tunnel Strike";default:return "";}}
void CombatEngine::cleanHive(){
 for(auto& pool:hive_.pools)if(pool.owner&&(!state_.units[pool.owner-1].hp||static_cast<int32_t>(state_.round-pool.untilRound)>=0))pool=HivePool();
 for(uint8_t n=0;n<COMBAT_MAX_UNITS;++n){auto& buff=hive_.buffs[n];if(buff.source&&(!state_.units[n].hp||!state_.units[buff.source-1].hp))buff=HiveBuff();}
}
void CombatEngine::hiveEffect(HiveAbility ability,uint8_t actor,uint64_t area,uint8_t quality){
 auto& e=state_.skills.effect;++e.sequence;e.skill=ability==HiveAbility::HiveFrenzy?Skill::Sparks:ability==HiveAbility::Burrow||ability==HiveAbility::TunnelWarning?Skill::Faultline:Skill::Bolt;e.actor=actor;e.area=area;e.origin=state_.units[actor-1].tile;e.quality=quality;e.ranged=false;e.started=now_;
 hive_.effect=ability;hive_.effectActor=actor;hive_.effectSequence=e.sequence;state_.last=CombatEvent();state_.last.kind=CombatAction::Attack;state_.last.actor=actor;bump();aiSince_=now_;
}
void CombatEngine::hiveEntry(uint8_t actor){
 if(state_.ruleset!=CombatRuleset::Dungeon||dungeon_.paused||actor<1||actor>4)return;
 auto& hero=state_.units[actor-1];if(!hero.id||!hero.hp||hero.team!=CombatTeam::Party||hero.tile<0||!certainTile(hero.tile))return;
 for(int tile=0;tile<TILE_COUNT;++tile)if(!usableTile(board_[tile]))return;
 const auto seen=pieceSighting(actor);if(seen.presence!=PiecePresence::Present||seen.tile!=hero.tile||seen.facing!=hero.facing)return;
 cleanHive();const auto turn=state_.skills.turns[actor-1];if(hive_.poisoned[actor-1]&&hive_.poisonedAt[actor-1]==turn)return;
 for(const auto& pool:hive_.pools)if(pool.owner&&(pool.area&(uint64_t(1)<<hero.tile))){
  hive_.poisoned[actor-1]=true;hive_.poisonedAt[actor-1]=turn;skillDamage(pool.owner,actor,rpgDamage(4,1000,hero.stats.ward));bump();
  if(!hero.hp){state_.ap=0;}cleanTalents();refreshDungeonBattle();afterAction();break;
 }
}
uint64_t CombatEngine::venomPoolArea(int target,int source) const {
 uint64_t area=uint64_t(1)<<target;const int toward=skillDirection(map_,target,source);const int offsets[]={0,1,-1,2,-2,3};int count=1;
 for(int side:offsets){const int tile=skillStep(map_,target,(toward+side+6)%6);if(tile>=0&&!(area&(uint64_t(1)<<tile))){area|=uint64_t(1)<<tile;if(++count==3)break;}}
 return area;
}
bool CombatEngine::advanceVenomweaver(){
 if(dungeon_.exploring)return true;
 auto& actor=state_.units[state_.active-1];auto& r=dungeon_.mobs[actor.id-1];auto& intent=state_.skills.intent;
 if(intent.step!=BossStep::None&&hive_.casting!=HiveAbility::None){
  if(static_cast<int32_t>(now_-intent.until)<0)return true;
  const auto event=intent;const auto ability=hive_.casting;
  if(!certainSkillPath(event.area)){setBlock(CombatBlock::Sensors,actor.id);return true;}
  intent=BossIntent();hive_.casting=HiveAbility::None;
  bool valid=event.target&&state_.units[event.target-1].hp&&bowLine(map_,board_,actor.tile,state_.units[event.target-1].tile);
  if(ability==HiveAbility::VenomSpit&&valid){const auto& target=state_.units[event.target-1];valid=target.team!=actor.team&&(skillCone(map_,actor.tile,actor.facing,3)&(uint64_t(1)<<target.tile));if(valid)skillDamage(actor.id,target.id,rpgDamage(actor.stats.damage,1000,target.stats.ward,false,false,false,directGuard(target.id)),false,true);}
  else if(ability==HiveAbility::HiveFrenzy&&valid){valid=state_.units[event.target-1].team==actor.team;if(valid){auto& buff=hive_.buffs[event.target-1];buff.source=actor.id;buff.turns=2;}r.buffReady=r.turn+4;}
  state_.attacked=true;state_.ap=0;hiveEffect(ability,actor.id,event.area,valid?3:0);finishSkillState();return true;
 }
 if(r.windup){
  if(!certainSkillPath(r.area)){setBlock(CombatBlock::Sensors,actor.id);return true;}
  r.windup=false;r.ready=r.turn+4;auto& pool=hive_.pools[actor.id-1];pool.owner=actor.id;pool.area=r.area;pool.untilRound=state_.round+3;
  state_.attacked=true;state_.ap=0;hiveEffect(HiveAbility::ToxicPool,actor.id,r.area,3);finishSkillState();return true;
 }
 if(state_.attacked)return false;
 const uint8_t target=chooseEnemyTarget();if(!target)return false;const auto& hero=state_.units[target-1];const auto line=bowLine(map_,board_,actor.tile,hero.tile);
 if(!line)return false;
 actor.target=target;if(state_.target!=target){state_.target=target;bump();}
 if(r.turn>=r.ready){r.windup=true;r.area=venomPoolArea(hero.tile,actor.tile);r.origin=actor.tile;r.facing=actor.facing;bump();completeEnemyActivation();return true;}
 uint8_t ally=0;
 if(r.turn>=r.buffReady)for(const auto& u:state_.units)if(combatPresent(u)&&u.id!=actor.id&&u.team==actor.team&&!hive_.buffs[u.id-1].turns&&bowLine(map_,board_,actor.tile,u.tile)&&(!ally||u.stats.damage>state_.units[ally-1].stats.damage))ally=u.id;
 if(ally){announceBoss(BossStep::Cast,Skill::Sparks,ally,uint64_t(1)<<state_.units[ally-1].tile);hive_.casting=HiveAbility::HiveFrenzy;return true;}
 if(!(skillCone(map_,actor.tile,actor.facing,3)&(uint64_t(1)<<hero.tile))){state_.pending.actor=actor.id;state_.pending.kind=CombatAction::Turn;state_.pending.to=actor.tile;state_.pending.facing=skillDirection(map_,actor.tile,hero.tile);state_.pending.cost=1;setBlock(CombatBlock::Moving,actor.id);bump();return true;}
 announceBoss(BossStep::Cast,Skill::Bolt,target,uint64_t(1)<<hero.tile);hive_.casting=HiveAbility::VenomSpit;return true;
}
}

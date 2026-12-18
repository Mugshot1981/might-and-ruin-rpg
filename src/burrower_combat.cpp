#include "combat_engine.h"
#include "brakk_rules.h"
#include <algorithm>
namespace rpg {
BurrowMotion CombatEngine::burrowerMotion() const {
 BurrowMotion motion;if(state_.phase!=CombatPhase::Playing)return motion;
 for(const auto& u:state_.units)if(u.id&&u.hp&&u.ai==CombatAi::Burrower){const auto& r=hive_.burrowers[u.id-1];
  if(u.id==state_.active&&r.stage==BurrowStage::Lift){motion.kind=BurrowMotionKind::Lift;motion.actor=u.id;motion.tile=u.tile;motion.facing=u.facing;return motion;}
  if(u.id==state_.active&&r.stage==BurrowStage::Place){motion.kind=BurrowMotionKind::Place;motion.actor=u.id;motion.tile=r.exit;motion.facing=r.facing;return motion;}
  if(u.submerged&&pieceSighting(u.id).presence==PiecePresence::Present){motion.kind=BurrowMotionKind::Remove;motion.actor=u.id;motion.tile=pieceSighting(u.id).tile;return motion;}
 }
 return motion;
}
bool CombatEngine::checkBurrowerFeet(){
 for(auto& u:state_.units)if(u.id&&u.hp&&u.ai==CombatAi::Burrower){
  auto& r=hive_.burrowers[u.id-1];const auto seen=pieceSighting(u.id);
  if(!u.submerged&&r.stage!=BurrowStage::Lift)continue;
  for(int tile=0;tile<TILE_COUNT;++tile)if(!usableTile(board_[tile])){setBlock(CombatBlock::Sensors,u.id);return false;}
  if(seen.presence==PiecePresence::Uncertain||seen.presence==PiecePresence::Duplicate){setBlock(CombatBlock::Sensors,u.id);return false;}
  const bool active=u.id==state_.active;
  if(r.stage==BurrowStage::Lift||(r.stage==BurrowStage::Place&&active)){
   for(const auto& other:state_.units)if(combatPresent(other)&&other.id!=u.id){const auto p=pieceSighting(other.id);if(p.presence!=PiecePresence::Present||p.tile!=other.tile||p.facing!=other.facing){state_.recovery=true;setBlock(CombatBlock::Restore,other.id);return false;}}
   if(r.stage==BurrowStage::Lift&&active&&seen.presence==PiecePresence::Missing){
    u.submerged=true;r.stage=BurrowStage::Underground;r.trail=uint64_t(1)<<u.tile;setBlock(CombatBlock::None);hiveEffect(HiveAbility::Burrow,u.id,r.trail);completeEnemyActivation();return false;
   }
   if(r.stage==BurrowStage::Place&&seen.presence==PiecePresence::Present&&seen.tile==r.exit&&seen.facing==r.facing&&freeSkillTile(r.exit,u.id)){
    u.tile=r.exit;u.facing=r.facing;u.submerged=false;r.stage=BurrowStage::Surface;r.ready=dungeon_.mobs[u.id-1].turn+3;setBlock(CombatBlock::None);
    // The warning fixes both the emergence hex and victim hex. Moving away avoids the strike.
    const bool target=r.target&&state_.units[r.target-1].hp&&state_.units[r.target-1].tile==r.victim&&combatDirection(map_,u.tile,r.victim)>=0;
    if(target){announceBoss(BossStep::Cast,Skill::Sword,r.target,uint64_t(1)<<r.victim);hive_.casting=HiveAbility::TunnelStrike;}
    else{state_.ap=0;state_.attacked=true;hiveEffect(HiveAbility::TunnelStrike,u.id,uint64_t(1)<<u.tile,0);finishSkillState();}
    return false;
   }
   setBlock(CombatBlock::Moving,u.id);return false;
  }
  if(seen.presence!=PiecePresence::Missing){setBlock(CombatBlock::Moving,u.id);return false;}
 }
 return true;
}
bool CombatEngine::advanceBurrower(){
 if(dungeon_.exploring)return true;
 auto& actor=state_.units[state_.active-1];auto& r=hive_.burrowers[actor.id-1];auto& intent=state_.skills.intent;
 if(hive_.casting==HiveAbility::TunnelStrike&&intent.step!=BossStep::None){
  if(static_cast<int32_t>(now_-intent.until)<0)return true;
  const auto event=intent;if(!certainSkillPath(event.area|(uint64_t(1)<<actor.tile))){setBlock(CombatBlock::Sensors,actor.id);return true;}
  intent=BossIntent();hive_.casting=HiveAbility::None;bool hit=false;
  if(event.target){const auto& target=state_.units[event.target-1];hit=combatPresent(target)&&target.team!=actor.team&&(event.area&(uint64_t(1)<<target.tile))&&combatDirection(map_,actor.tile,target.tile)>=0&&facesTile(map_,actor.tile,actor.facing,target.tile);if(hit)skillDamage(actor.id,target.id,rpgDamage(26,1000,target.stats.armor,false,false,false,directGuard(target.id)),false,true);}
  state_.ap=0;state_.attacked=true;hiveEffect(HiveAbility::TunnelStrike,actor.id,event.area,hit?3:0);finishSkillState();return true;
 }
 if(r.stage==BurrowStage::Lift||r.stage==BurrowStage::Place){setBlock(CombatBlock::Moving,actor.id);return true;}
 if(r.stage==BurrowStage::Warning){
  if(!certainTile(r.exit)){setBlock(CombatBlock::Sensors,actor.id);return true;}
  if(!freeSkillTile(r.exit,actor.id)){r.stage=BurrowStage::Underground;r.exit=-1;r.facing=-1;r.victim=-1;r.trail=uint64_t(1)<<actor.tile;bump();completeEnemyActivation();return true;}
  r.stage=BurrowStage::Place;setBlock(CombatBlock::Moving,actor.id);bump();return true;
 }
 if(r.stage==BurrowStage::Underground){
  uint8_t target=0;for(const auto& hero:state_.units)if(combatPresent(hero)&&hero.team==CombatTeam::Party&&(!target||threat(actor.id,hero.id)>threat(actor.id,target)||(threat(actor.id,hero.id)==threat(actor.id,target)&&combatDistance(map_,actor.tile,hero.tile)<combatDistance(map_,actor.tile,state_.units[target-1].tile))))target=hero.id;
  if(!target){completeEnemyActivation();return true;}r.target=target;actor.target=target;state_.target=target;const auto& hero=state_.units[target-1];
  // Virtual underground travel stays on room floor; pieces do not obstruct it.
  int8_t previous[TILE_COUNT];uint8_t distance[TILE_COUNT],queue[TILE_COUNT];for(int t=0;t<TILE_COUNT;++t){distance[t]=255;previous[t]=-1;}int head=0,tail=0;queue[tail++]=actor.tile;distance[actor.tile]=0;
  while(head<tail){const int from=queue[head++];if(distance[from]>=3)continue;for(int d=0;d<6;++d){const int to=skillStep(map_,from,d);if(to<0||distance[to]!=255)continue;if(!certainTile(to)){setBlock(CombatBlock::Sensors,actor.id);return true;}distance[to]=distance[from]+1;previous[to]=from;queue[tail++]=to;}}
  int landing=-1;for(int t=0;t<TILE_COUNT;++t)if(distance[t]!=255&&combatDirection(map_,t,hero.tile)>=0&&freeSkillTile(t,actor.id)&&(landing<0||distance[t]<distance[landing]))landing=t;
  int destination=landing;if(destination<0){destination=actor.tile;for(int t=0;t<TILE_COUNT;++t)if(distance[t]!=255&&combatDistance(map_,t,hero.tile)<combatDistance(map_,destination,hero.tile))destination=t;}
  r.trail=uint64_t(1)<<destination;for(int t=destination;previous[t]>=0;t=previous[t])r.trail|=uint64_t(1)<<previous[t];actor.tile=destination;
  if(landing>=0){r.exit=landing;r.facing=combatDirection(map_,landing,hero.tile);r.victim=hero.tile;r.stage=BurrowStage::Warning;hiveEffect(HiveAbility::TunnelWarning,actor.id,r.trail|(uint64_t(1)<<hero.tile));}
  else hiveEffect(HiveAbility::Burrow,actor.id,r.trail);
  completeEnemyActivation();return true;
 }
 if(state_.skills.intent.step==BossStep::None&&!state_.attacked&&dungeon_.mobs[actor.id-1].turn>=r.ready){r.stage=BurrowStage::Lift;r.trail=uint64_t(1)<<actor.tile;setBlock(CombatBlock::Moving,actor.id);bump();return true;}
 return false;
}
}

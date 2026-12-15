#include "combat_engine.h"
#include "brakk_rules.h"
namespace rpg {
void CombatEngine::advanceDungeonWorker(){
 if(dungeon_.exploring)return;
 const auto actor=state_.active;auto& runtime=dungeon_.mobs[actor-1];
 if(!runtime.called){runtime.called=true;dungeon_.calls|=uint16_t(1)<<(actor-1);bump();completeEnemyActivation();return;}
 uint8_t target=0;for(const auto& u:state_.units)if(u.id&&u.hp&&u.team==CombatTeam::Party&&combatDirection(map_,state_.units[actor-1].tile,u.tile)>=0){target=u.id;break;}
 if(!target||state_.attacked){completeEnemyActivation();return;}
 if(attackDamage(actor,target)){damage(actor,target);return;}
 const auto& u=state_.units[actor-1];state_.pending.actor=actor;state_.pending.kind=CombatAction::Turn;state_.pending.to=u.tile;state_.pending.facing=combatDirection(map_,u.tile,state_.units[target-1].tile);state_.pending.cost=1;setBlock(CombatBlock::Moving,actor);bump();
}
bool CombatEngine::advanceDungeonGuardian(){
 if(dungeon_.exploring)return true;
 auto& actor=state_.units[state_.active-1];auto& runtime=dungeon_.mobs[actor.id-1];
 if(runtime.arrivedRound&&state_.round<=runtime.arrivedRound){completeEnemyActivation();return true;}
 if(dungeon_.pushes&&dungeon_.pusher==actor.id){nextGuardianPush();return true;}
 if(state_.skills.intent.step!=BossStep::None)return false;
 if(runtime.windup){
  const bool stance=actor.tile==runtime.origin&&actor.facing==runtime.facing;
  if(stance){
   if(!certainSkillPath(runtime.area)){setBlock(CombatBlock::Sensors,actor.id);return true;}
   for(const auto& hero:state_.units)if(hero.id&&hero.hp&&hero.team==CombatTeam::Party&&(runtime.area&(uint64_t(1)<<hero.tile))){
    const int dest=skillStep(map_,hero.tile,skillDirection(map_,actor.tile,hero.tile));
    if(dest>=0&&!certainTile(dest)){setBlock(CombatBlock::Sensors,hero.id);return true;}
   }
  }
  runtime.windup=false;runtime.ready=runtime.turn+3;dungeon_.pushes=0;
  if(stance)for(const auto& hero:state_.units)if(hero.id&&hero.hp&&hero.team==CombatTeam::Party&&(runtime.area&(uint64_t(1)<<hero.tile))){
   skillDamage(actor.id,hero.id,rpgDamage(30,1000,hero.stats.armor,false,false,false,directGuard(hero.id)),false,true);
   const int dest=skillStep(map_,hero.tile,skillDirection(map_,actor.tile,hero.tile));
   if(hero.hp&&dest>=0&&freeSkillTile(dest,hero.id))dungeon_.pushes|=uint16_t(1)<<(hero.id-1);
  }
  dungeon_.pusher=dungeon_.pushes?actor.id:0;state_.ap=0;state_.attacked=true;
  auto& effect=state_.skills.effect;++effect.sequence;effect.skill=Skill::Push;effect.actor=actor.id;effect.origin=runtime.origin;effect.area=runtime.area;effect.quality=stance?3:0;effect.ranged=false;effect.started=now_;
  state_.last=CombatEvent();state_.last.kind=CombatAction::Attack;state_.last.actor=actor.id;bump();aiSince_=now_;finishSkillState();
  if(state_.phase==CombatPhase::Playing&&dungeon_.pushes)nextGuardianPush();
  return true;
 }
 if(!state_.attacked&&runtime.turn>=runtime.ready){
  uint64_t area=0;for(int side=-1;side<=1;++side){const int tile=skillStep(map_,actor.tile,(actor.facing+side+6)%6);if(tile>=0)area|=uint64_t(1)<<tile;}
  bool target=false;for(const auto& hero:state_.units)target=target||(hero.id&&hero.hp&&hero.team==CombatTeam::Party&&(area&(uint64_t(1)<<hero.tile)));
  if(target){runtime.windup=true;runtime.origin=actor.tile;runtime.facing=actor.facing;runtime.area=area;bump();completeEnemyActivation();return true;}
 }
 return false;
}
void CombatEngine::nextGuardianPush(){
 if(!dungeon_.pusher||state_.skills.motion.actor)return;
 const auto& source=state_.units[dungeon_.pusher-1];
 for(uint8_t actor=1;actor<=4;++actor)if(dungeon_.pushes&(uint16_t(1)<<(actor-1))){
  const auto& hero=state_.units[actor-1];const int to=skillStep(map_,hero.tile,skillDirection(map_,source.tile,hero.tile));
  if(to>=0&&!certainTile(to)){setBlock(CombatBlock::Sensors,actor);return;}
  if(!hero.hp||to<0||!freeSkillTile(to,actor)){dungeon_.pushes&=~(uint16_t(1)<<(actor-1));continue;}
  auto& move=state_.skills.motion;move=SkillMotion();move.actor=actor;move.caster=source.id;move.from=hero.tile;move.to=to;move.facing=hero.facing;move.skill=Skill::Push;move.path=(uint64_t(1)<<hero.tile)|(uint64_t(1)<<to);move.guardian=true;setBlock(CombatBlock::Moving,actor);bump();return;
 }
 dungeon_.pusher=0;setBlock(CombatBlock::None);afterAction();
}
}

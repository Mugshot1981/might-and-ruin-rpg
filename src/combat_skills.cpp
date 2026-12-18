#include "combat_engine.h"
#include "piece_binding.h"
#include "brakk_rules.h"
#include "bow_attack.h"
#include <algorithm>
#include <cstdlib>
namespace rpg {
namespace {constexpr int32_t TIMING_TRANSPORT_MS=750;}
bool CombatEngine::skillBusy() const {
  return (state_.ruleset==CombatRuleset::Dungeon&&((dungeon_.paused&&!(state_.sandbox&&state_.sandboxPaused))||dungeon_.pushes))||(state_.skills.enabled&&(state_.skills.motion.actor||pendingTalents()||state_.skills.run.phase==SkillPhase::Aim||state_.skills.run.phase==SkillPhase::Timing||state_.skills.run.phase==SkillPhase::Leap||state_.skills.run.phase==SkillPhase::Breach));
}
bool CombatEngine::freeSkillTile(int tile,uint8_t except) const {
  if(tile<0||tile>=TILE_COUNT||!(map_.allowed&(uint64_t(1)<<tile))||!usableTile(board_[tile]))return false;
  for(const auto& u:state_.units)if(combatPresent(u)&&u.id!=except&&u.tile==tile)return false;
  return board_[tile].match.kind==MatchKind::Empty||(except&&board_[tile].match.patternId==state_.units[except-1].pattern);
}
bool CombatEngine::certainSkillPath(uint64_t path) const {
  for(int t=0;t<TILE_COUNT;++t)if((path&(uint64_t(1)<<t))&&!usableTile(board_[t]))return false;
  return true;
}
uint64_t CombatEngine::skillLandings(uint8_t actor) const {
  uint64_t area=0;const auto& u=state_.units[actor-1];
  for(int d=0;d<6;++d){const int t=skillStep(map_,u.tile,d);if(t>=0&&!(state_.skills.run.route&(uint64_t(1)<<t))&&freeSkillTile(t,actor))area|=uint64_t(1)<<t;}
  return area;
}
void CombatEngine::beginSkillTurn(){
  auto& k=state_.skills;if(!k.enabled)return;
  ++k.turns[state_.active-1];k.run=SkillRun();k.motion=SkillMotion();k.health=false;k.heavyThisTurn=false;k.fullWeightReady=false;k.timingFault=0;
  k.sparkPreviewSet[state_.active-1]=false;
  for(auto& fire:k.fire)if(fire.owner&&static_cast<int32_t>(state_.round-fire.until)>=0)fire=FireTile();
  beginTalentTurn();
}
CombatError CombatEngine::previewSkill(uint8_t controller,uint8_t actor,Skill skill,uint32_t revision,uint8_t target){
  const auto error=authorize(controller,actor,revision);if(error!=CombatError::Ok)return error;
  auto& k=state_.skills;const auto id=static_cast<uint8_t>(skill);
  if(weaponRules(state_.ruleset)){
    if(k.run.phase==SkillPhase::Aim&&k.run.actor==actor&&(skill==Skill::Sword||dawnSkill(skill))){k.run=SkillRun();bump();return CombatError::Ok;}
    if(skillBusy())return CombatError::Blocked;
    return beginBrakkSkill(actor,skill);
  }
  if(!k.enabled||id<1||id>5)return CombatError::Invalid;
  if(skillBusy())return CombatError::Blocked;
  if(skillRemaining(k.turns[actor-1],k.ready[actor-1][id])||(skillDefinition(skill).offensive&&state_.attacked))return CombatError::NoAttack;
  const auto& u=state_.units[actor-1];SkillRun run;run.skill=skill;run.actor=actor;run.phase=SkillPhase::Preview;run.facing=u.facing;
  if(skill==Skill::Sword||skill==Skill::Push){
    for(const auto& enemy:state_.units)if(enemy.id&&enemy.hp&&enemy.team!=u.team&&attackDamage(actor,enemy.id)){
      const int to=skillStep(map_,enemy.tile,combatDirection(map_,u.tile,enemy.tile));
      if(skill==Skill::Push&&!freeSkillTile(to))continue;
      run.target=enemy.id;run.area=uint64_t(1)<<enemy.tile;
      if(skill==Skill::Push)run.area|=uint64_t(1)<<to;
      break;
    }
    if(!run.target)return CombatError::NoAttack;
  }else if(skill==Skill::Breath){for(int d=0;d<6;++d)run.area|=skillCone(map_,u.tile,d,3);}
  else if(skill==Skill::Leap){run.area=skillLandings(actor);if(!run.area)return CombatError::NoAttack;}
  else if(skill==Skill::Sparks){
    for(const auto& ally:state_.units)if(ally.id&&ally.hp&&ally.team==u.team&&ally.hp<ally.stats.maxHp&&skillDistance(map_,u.tile,ally.tile)<=3)run.area|=uint64_t(1)<<ally.tile;
    if(!run.area)return CombatError::NoAttack;
    if(target){if(target>COMBAT_MAX_UNITS||!state_.units[target-1].id||!(run.area&(uint64_t(1)<<state_.units[target-1].tile)))return CombatError::Invalid;run.target=target;}
  }
  k.run=run;k.health=false;k.timingFault=0;bump();return CombatError::Ok;
}
CombatError CombatEngine::startSkill(uint8_t controller,uint8_t actor,Skill skill,uint32_t revision,uint32_t now){
  now_=now;const auto error=authorize(controller,actor,revision);if(error!=CombatError::Ok)return error;
  auto& k=state_.skills;const auto id=static_cast<uint8_t>(skill);
  if(!k.enabled||id<1||id>5||k.run.phase!=SkillPhase::Preview||k.run.actor!=actor||k.run.skill!=skill)return CombatError::Invalid;
  if(skillRemaining(k.turns[actor-1],k.ready[actor-1][id])||(skillDefinition(skill).offensive&&state_.attacked))return CombatError::NoAttack;
  k.health=false;
  if(skill==Skill::Sword||skill==Skill::Breath||skill==Skill::Sparks){
    if(skill==Skill::Sword&&!attackDamage(actor,k.run.target))return CombatError::NoAttack;
    if(skill==Skill::Sparks&&!k.run.target)return CombatError::Invalid;
    k.run.phase=SkillPhase::Timing;k.run.starts=now+1200;k.run.facing=state_.units[actor-1].facing;bump();return CombatError::Ok;
  }
  if(skill==Skill::Leap){
    k.run.area=skillLandings(actor);if(!k.run.area)return CombatError::NoAttack;
    k.run.phase=SkillPhase::Leap;k.run.origin=state_.units[actor-1].tile;k.run.route=uint64_t(1)<<k.run.origin;k.run.steps=0;bump();return CombatError::Ok;
  }
  if(skill==Skill::Push){
    const auto& from=state_.units[actor-1];const auto& target=state_.units[k.run.target-1];
    if(!attackDamage(actor,target.id))return CombatError::NoAttack;
    const int to=skillStep(map_,target.tile,combatDirection(map_,from.tile,target.tile));
    if(!freeSkillTile(to))return CombatError::NoAttack;
    SkillMotion motion;motion.actor=target.id;motion.caster=actor;motion.from=target.tile;motion.to=to;motion.facing=target.facing;motion.skill=skill;
    motion.path=(uint64_t(1)<<target.tile)|(uint64_t(1)<<to);k.motion=motion;k.run=SkillRun();++k.effect.sequence;k.effect.skill=Skill::Push;k.effect.actor=actor;k.effect.origin=from.tile;k.effect.started=now_;k.effect.area=motion.path|(uint64_t(1)<<from.tile);setBlock(CombatBlock::Moving,target.id);bump();return CombatError::Ok;
  }
  return CombatError::Invalid;
}
CombatError CombatEngine::hitSkill(uint8_t controller,uint8_t actor,uint32_t revision,uint32_t occurred,uint32_t received,uint32_t cast){
  now_=received;const auto error=authorize(controller,actor,revision);if(error!=CombatError::Ok)return error;
  auto& k=state_.skills;const auto run=k.run;
  if(!k.enabled||run.phase!=SkillPhase::Timing||run.actor!=actor)return CombatError::Invalid;
  const int32_t latency=static_cast<int32_t>(received-occurred);
  if(latency < -100||latency>TIMING_TRANSPORT_MS){if(!run.ranged)k.run.phase=SkillPhase::Preview;k.timingFault=2;bump();return CombatError::TimingUncertain;}
  if(run.skill==Skill::Sunlance&&cast!=run.starts)return CombatError::Invalid;
  const int32_t elapsed=static_cast<int32_t>(occurred-(dawnSkill(run.skill)?dawnStart(run):run.starts));
  const uint8_t quality=run.skill==Skill::Sword?swirlQuality(skillDirection(map_,state_.units[actor-1].tile,state_.units[run.target-1].tile),run.facing,elapsed):timingQuality(run.skill,elapsed);
  const auto& u=state_.units[actor-1];uint64_t area=run.area;
  if(weaponRules(state_.ruleset)){
    if(!certainSkillPath((run.ranged||dawnSkill(run.skill))?run.route:area)){k.run.phase=SkillPhase::Preview;k.timingFault=1;bump();return CombatError::NotReady;}
    if(dawnSkill(run.skill)){if(elapsed<0)return CombatError::Invalid;k.timingLatency=latency>0?latency:0;resolveDawnSkill(run,elapsed);return CombatError::Ok;}
    if(run.ranged){if(elapsed<0)return CombatError::Invalid;k.timingLatency=latency>0?latency:0;resolveBow(run,elapsed);return CombatError::Ok;}
    k.timingLatency=latency>0?latency:0;
    resolveBrakkSkill(run,elapsed);return CombatError::Ok;
  }
  if(run.skill==Skill::Breath)area=skillCone(map_,u.tile,timingDirection(run.facing,elapsed),3);
  if(run.skill==Skill::Sparks)area=uint64_t(1)<<state_.units[run.target-1].tile;
  if(!certainSkillPath(area)){k.run.phase=SkillPhase::Preview;k.timingFault=1;bump();return CombatError::NotReady;}
  k.timingLatency=latency>0?latency:0;
  k.timingError=run.skill==Skill::Sword?swirlError(skillDirection(map_,u.tile,state_.units[run.target-1].tile),run.facing,elapsed):run.skill==Skill::Sparks?elapsed%1400-700:elapsed%400-200;
  if(run.skill==Skill::Sparks){skillHeal(actor,run.target,quality==4?5:quality,quality==4);finishSkill(run.skill,actor,area,quality);finishSkillState();return CombatError::Ok;}
  for(auto& target:state_.units)if(combatPresent(target)&&target.team!=u.team&&(area&(uint64_t(1)<<target.tile))){
    const uint32_t amount=run.skill==Skill::Sword?modifiedDamage(quality,facingDefense(map_,target.tile,target.facing,u.tile)):quality;
    skillDamage(actor,target.id,amount,quality==4);
  }
  finishSkill(run.skill,actor,area,quality);finishSkillState();return CombatError::Ok;
}
CombatError CombatEngine::showHealth(uint32_t revision){
  if(revision!=state_.revision)return CombatError::Stale;
  if(!state_.skills.enabled||state_.phase==CombatPhase::Setup)return CombatError::Invalid;
  if(skillBusy()||state_.block!=CombatBlock::None)return CombatError::Blocked;
  state_.skills.health=!state_.skills.health;bump();return CombatError::Ok;
}
void CombatEngine::skillDamage(uint8_t actor,uint8_t target,uint32_t amount,bool critical,bool direct,uint8_t talent){
  auto& t=state_.units[target-1];if(!combatPresent(t))return;const uint32_t hit=std::min(t.hp,reduceOutgoing(actor,amount));if(!hit)return;
  t.hp-=hit;if(!t.hp)t.killedBy=actor;if(t.team==CombatTeam::Enemy)grantFirstHit(actor);if(!++state_.damageSequence)++state_.damageSequence;
  auto& event=state_.damageEvents[(state_.damageSequence-1)%DAMAGE_EVENT_CAPACITY];
  event=DamageEvent();event.critical=critical;
  event.talent=talent;if(direct)consumeDirectTalents(actor,target);
  event.id=state_.damageSequence;event.created=now_;event.actor=actor;event.target=target;event.amount=hit;event.tile=t.tile+1;
  if(actor&&state_.units[actor-1].team==CombatTeam::Party&&t.team==CombatTeam::Enemy){auto& threat=threat_[target-1][actor-1];threat=uint32_t(std::min<uint64_t>(UINT32_MAX,uint64_t(threat)+hit));}
}
void CombatEngine::skillHeal(uint8_t actor,uint8_t target,uint32_t amount,bool critical){
  auto& u=state_.units[target-1];if(!u.id||!u.hp||u.team!=state_.units[actor-1].team)return;
  const auto healed=std::min(amount,u.stats.maxHp-u.hp);if(!healed)return;
  u.hp+=healed;if(!++state_.damageSequence)++state_.damageSequence;
  auto& e=state_.damageEvents[(state_.damageSequence-1)%DAMAGE_EVENT_CAPACITY];e=DamageEvent();
  e.id=state_.damageSequence;e.created=now_;e.actor=actor;e.target=target;e.amount=healed;e.tile=u.tile+1;e.healing=true;e.critical=critical;
}
void CombatEngine::finishSkill(Skill skill,uint8_t actor,uint64_t area,uint8_t quality){
  auto& k=state_.skills;const auto id=static_cast<uint8_t>(skill);
  k.ready[actor-1][id]=k.turns[actor-1]+skillDefinition(skill).interval;
  if(state_.ap)--state_.ap;
  if(skillDefinition(skill).offensive)state_.attacked=true;
  k.run=SkillRun();k.health=false;++k.effect.sequence;k.effect.skill=skill;k.effect.actor=actor;k.effect.area=area;k.effect.quality=quality;k.effect.ranged=false;k.effect.started=now_;k.effect.origin=state_.units[actor-1].tile;
  state_.last=CombatEvent();state_.last.kind=CombatAction::Attack;state_.last.actor=actor;
  bump();aiSince_=now_;
  if(state_.ruleset==CombatRuleset::Dungeon&&dungeon_.exploring&&skillDefinition(skill).offensive)beginDungeonCombat(actor,true);
}
void CombatEngine::finishSkillState(){
  settleKills();
  cleanTalents();
  if(state_.ruleset==CombatRuleset::Dungeon){refreshDungeonBattle();afterAction();return;}
  bool party=false,enemy=false;
  for(const auto& u:state_.units)if(u.id&&u.hp){if(u.team==CombatTeam::Party)party=true;else enemy=true;}
  if(!party||!enemy){state_.phase=party?CombatPhase::Won:CombatPhase::Lost;state_.active=state_.ap=0;state_.pending=CombatMotion();state_.skills.run=SkillRun();state_.skills.motion=SkillMotion();state_.skills.sunrayActor=0;setBlock(CombatBlock::None);bump();}
  else afterAction();
}
void CombatEngine::skillEntry(uint8_t actor,bool fire){
  if(!state_.skills.enabled)return;
  auto& k=state_.skills;auto& u=state_.units[actor-1];hiveEntry(actor);if(!combatPresent(u))return;
  if(fire&&k.fire[u.tile].owner){skillDamage(k.fire[u.tile].owner,actor,1);++k.effect.sequence;k.effect.skill=Skill::Leap;k.effect.actor=actor;k.effect.area=uint64_t(1)<<u.tile;k.effect.started=now_;}
  if(u.hp&&u.hp<u.stats.maxHp)for(auto& spark:k.sparks)if(spark.tile==u.tile){
    u.hp=std::min(u.stats.maxHp,u.hp+2);spark=SparkTile();++k.effect.sequence;k.effect.skill=Skill::Sparks;k.effect.actor=actor;k.effect.area=uint64_t(1)<<u.tile;k.effect.started=now_;bump();break;
  }
}
bool CombatEngine::completeLeap(int tile,int facing){
  auto& k=state_.skills;const uint8_t actor=state_.active;auto& u=state_.units[actor-1];
  if(!(skillLandings(actor)&(uint64_t(1)<<tile))||!freeSkillTile(tile,actor)){state_.recovery=true;setBlock(CombatBlock::Restore,actor);return false;}
  const auto path=(uint64_t(1)<<u.tile)|(uint64_t(1)<<tile);
  if(!certainSkillPath(path)){setBlock(CombatBlock::Sensors,actor);return false;}
  for(int t=0;t<TILE_COUNT;++t)if(path&(uint64_t(1)<<t)){k.fire[t].owner=actor;k.fire[t].until=state_.round+2;}
  const int from=u.tile;u.tile=tile;u.facing=facing;
  auto run=k.run;++run.steps;run.route|=uint64_t(1)<<tile;
  if(run.steps==1){finishSkill(Skill::Leap,actor,path);k.run=run;}
  else{++k.effect.sequence;k.effect.skill=Skill::Leap;k.effect.actor=actor;k.effect.area=path;k.effect.started=now_;}
  state_.last.kind=CombatAction::Move;state_.last.from=from;state_.last.to=tile;state_.last.facing=facing;
  setBlock(CombatBlock::None);bump();
  k.run.area=skillLandings(actor);
  if(run.steps>=2||!k.run.area){k.run=SkillRun();finishSkillState();}
  return true;
}
CombatError CombatEngine::finishTrail(uint8_t controller,uint8_t actor,uint32_t revision){
  const auto e=authorize(controller,actor,revision);if(e!=CombatError::Ok&&e!=CombatError::NoAP)return e;
  auto& run=state_.skills.run;if(run.phase!=SkillPhase::Leap||run.actor!=actor||!run.steps)return CombatError::Invalid;
  run=SkillRun();bump();finishSkillState();return CombatError::Ok;
}
bool CombatEngine::checkSkillMotion(){
  auto& k=state_.skills;const auto motion=k.motion;
  for(const auto& u:state_.units)if(combatPresent(u)&&u.id!=motion.actor){
    const auto sight=locatePiece(board_,u.pattern);
    if(sight.presence!=PiecePresence::Present||sight.tile!=u.tile||sight.facing!=u.facing){
      if(sight.presence==PiecePresence::Present){state_.recovery=true;setBlock(CombatBlock::Restore,u.id);}else setBlock(CombatBlock::Sensors,u.id);
      return false;
    }
  }
  auto& u=state_.units[motion.actor-1];const auto sight=locatePiece(board_,u.pattern);
  if(sight.presence!=PiecePresence::Present){setBlock(CombatBlock::Moving,u.id);return false;}
  if(sight.tile==motion.to&&sight.facing==motion.facing){
    if(!usableTile(board_[motion.from])||!freeSkillTile(motion.to,u.id)){setBlock(CombatBlock::Sensors,u.id);return false;}
    u.tile=motion.to;u.facing=motion.facing;k.motion=SkillMotion();
    if(motion.guardian){
      dungeon_.pushes&=~(uint16_t(1)<<(u.id-1));if(!dungeon_.pushes)dungeon_.pusher=0;
      state_.last=CombatEvent();state_.last.kind=CombatAction::Move;state_.last.actor=u.id;state_.last.from=motion.from;state_.last.to=motion.to;state_.last.facing=u.facing;
      setBlock(CombatBlock::None);bump();finishSkillState();return true;
    }
    if(motion.talent==static_cast<uint8_t>(Talent::Upheaval)){
      finishUpheaval(motion);setBlock(CombatBlock::None);finishSkillState();return true;
    }
    if(motion.turnOnly||motion.skill==Skill::None){--state_.ap;state_.last=CombatEvent();state_.last.kind=motion.turnOnly?CombatAction::Turn:CombatAction::Move;state_.last.actor=u.id;state_.last.from=motion.from;state_.last.to=motion.to;state_.last.facing=u.facing;if(!motion.turnOnly)skillEntry(u.id);bump();aiSince_=now_;}
    else {finishSkill(motion.skill,motion.caster,motion.path);skillEntry(u.id);}
    setBlock(CombatBlock::None);finishSkillState();return true;
  }
  if((motion.guardian||motion.talent==static_cast<uint8_t>(Talent::Upheaval))&&sight.tile==motion.to){
    setBlock(CombatBlock::Moving,u.id);return false; // Correct the requested facing in place; do not commit it early.
  }
  if(sight.tile!=motion.from||sight.facing!=u.facing){state_.recovery=true;setBlock(CombatBlock::Restore,u.id);}
  else setBlock(CombatBlock::Moving,u.id);
  return false;
}
void CombatEngine::pollSkills(){
  auto& k=state_.skills;if(!k.enabled)return;
  if(pollTalents())return;
  if(weaponRules(state_.ruleset)&&k.run.phase==SkillPhase::Timing){
    const auto run=k.run;const auto duration=dawnSkill(run.skill)?dawnDuration(run):run.ranged?BOW_TIMING_MS:brakkTimingDuration(run.skill);const auto starts=dawnSkill(run.skill)?dawnStart(run):run.starts;
    if((run.ranged||dawnSkill(run.skill))&&!certainSkillPath(run.route)){k.run.phase=SkillPhase::Preview;k.timingFault=1;bump();return;}
    // Close the bow after one pass and melee after three cycles. Keep the existing
    // 750ms input-transport allowance, so an on-time press can arrive late.
    if(duration&&static_cast<int32_t>(now_-starts)>=static_cast<int32_t>(duration+TIMING_TRANSPORT_MS)){
      if(!certainSkillPath((run.ranged||dawnSkill(run.skill))?run.route:run.area)){k.run.phase=SkillPhase::Preview;k.timingFault=1;bump();return;}
      k.timingLatency=0;if(dawnSkill(run.skill))resolveDawnSkill(run,static_cast<int32_t>(duration));else if(run.ranged)resolveBow(run,static_cast<int32_t>(duration));else resolveBrakkSkill(run,static_cast<int32_t>(duration));
    }
    return;
  }
  if(k.run.phase==SkillPhase::Timing&&static_cast<int32_t>(now_-k.run.starts)>20000){const auto run=k.run;k.timingFault=3;finishSkill(run.skill,run.actor,0,0);finishSkillState();}
}
}

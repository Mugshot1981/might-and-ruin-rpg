#include "combat_engine.h"
#include "piece_binding.h"
#include "brakk_rules.h"
#include <algorithm>

namespace rpg {
namespace {
bool indexValid(int t) {return t>=0 && t<TILE_COUNT;}
bool rawPattern(const TileObservation* board,uint8_t pattern) {
  for(uint8_t t=0;t<TILE_COUNT;++t)
    if(board[t].observed && board[t].match.kind==MatchKind::Known && board[t].match.patternId==pattern)return true;
  return false;
}
bool exact(const PieceSighting& sight,const CombatUnit& u) {
  return sight.presence==PiecePresence::Present && sight.tile==u.tile && sight.facing==u.facing;
}
int toward(const CombatGeometry& g,int from,int to) {
  int result=0,best=-2147483647;
  for(int d=0;d<6;++d) {
    const int dot=3*(g.x[to]-g.x[from])*g.dx[d]+(g.y[to]-g.y[from])*g.dy[d];
    if(dot>best) {best=dot;result=d;}
  }
  return result;
}
}
void CombatEngine::bump() {if(++state_.revision==0)++state_.revision;}
uint8_t CombatEngine::randomBelow(uint8_t limit) {
  random_^=random_<<13;random_^=random_>>17;random_^=random_<<5;
  return limit ? random_%limit : 0;
}
void CombatEngine::setBlock(CombatBlock block,uint8_t actor) {
  if(state_.block!=block || state_.blockedActor!=actor) {
    state_.block=block;state_.blockedActor=actor;bump();
  }
}
CombatError CombatEngine::start(const CombatUnit* seeds,uint8_t count,uint32_t seed,
                               const TileObservation* board,uint32_t now,CombatRuleset ruleset,BrakkProfile profile,ProgressionCurve curve) {
  if(state_.phase!=CombatPhase::Setup)return CombatError::Locked;
  if(!seeds || !board || count<2 || count>COMBAT_MAX_UNITS || !map_.x || !map_.y ||
     !map_.dx || !map_.dy || !map_.neighbors || !map_.neighborCount)return CombatError::Invalid;
  if(ruleset!=CombatRuleset::Legacy&&!weaponRules(ruleset))return CombatError::Invalid;
  if(weaponRules(ruleset)&&!profile.valid())return CombatError::Invalid;
  CombatState next;next.revision=state_.revision;next.ruleset=ruleset;next.brakk=profile;
  next.skills.enabled=weaponRules(ruleset);
  uint16_t patterns=0;uint64_t places=0;uint8_t enemies=0;
  for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i) {
    const CombatUnit& u=seeds[i];if(!u.id)continue;
    if(u.id>COMBAT_MAX_UNITS || next.units[u.id-1].id || !u.pattern || u.pattern>PATTERN_COUNT ||
       (patterns&(uint16_t(1)<<u.pattern)) || !indexValid(u.tile) || u.facing<0 || u.facing>=6 ||
       !(map_.allowed&(uint64_t(1)<<u.tile)) || (places&(uint64_t(1)<<u.tile)) ||
       !u.stats.maxHp || !u.stats.damage || u.submerged)return CombatError::Invalid;
    if((u.team==CombatTeam::Party && (!u.controller || u.controller>4)) ||
       (u.team==CombatTeam::Enemy && (u.controller || (u.ai!=CombatAi::Melee && u.ai!=CombatAi::SolarArcanist && !(ruleset==CombatRuleset::Dungeon&&(u.ai==CombatAi::Worker||u.ai==CombatAi::Guardian||u.ai==CombatAi::Burrower||u.ai==CombatAi::Venomweaver))))) ||
       (u.team!=CombatTeam::Party && u.team!=CombatTeam::Enemy))return CombatError::Invalid;
    if(!(ruleset==CombatRuleset::Dungeon&&u.team==CombatTeam::Party&&u.removed&&!u.hp)&&!exact(locatePiece(board,u.pattern),u))return CombatError::NotReady;
    next.units[u.id-1]=u;next.units[u.id-1].hp=ruleset==CombatRuleset::Dungeon&&u.team==CombatTeam::Party&&u.removed&&!u.hp?0:u.stats.maxHp;next.units[u.id-1].removed=!next.units[u.id-1].hp;
    if(weaponRules(ruleset)&&profile.progression&&u.team==CombatTeam::Party){
      if(u.characterId<1||u.characterId>4)return CombatError::Invalid;
      const auto gear=characterEquipment(u.characterId).totals();
      next.units[u.id-1].stats.damage=gear.damage;next.units[u.id-1].stats.armor=gear.armor;next.units[u.id-1].stats.ward=gear.ward;
    }
    next.units[u.id-1].target=0;
    patterns|=uint16_t(1)<<u.pattern;places|=uint64_t(1)<<u.tile;
    next.order[next.unitCount++]=u.id;
    if(u.team==CombatTeam::Party)++next.partySize;else ++enemies;
    if(u.team==CombatTeam::Enemy&&u.ai==CombatAi::SolarArcanist)next.skills.enabled=true;
  }
  if(next.unitCount!=count || next.partySize<1 || next.partySize>4 || !enemies)return CombatError::Invalid;
  for(uint8_t t=0;t<TILE_COUNT;++t)
    if(knownPiece(board[t]) && !(patterns&(uint16_t(1)<<board[t].match.patternId)))return CombatError::NotReady;
  if(ruleset==CombatRuleset::BrakkTrial&&profile.progression){
    // Validate all fresh grants before changing any character bank.
    for(const auto& u:next.units)if(u.id&&u.team==CombatTeam::Party&&!testKitGiven_[u.characterId-1]){
      uint8_t empty=0;for(auto id:equipment_[u.characterId-1].bag)if(!id)++empty;
      if(empty<2)return CombatError::EquipmentFull;
    }
    for(const auto& u:next.units)if(u.id&&u.team==CombatTeam::Party)supplyTestKit(u.characterId);
  }
  state_=next;hive_=HiveCombatState();curve_=curve;now_=now;random_=seed ? seed : 0x9e3779b9;
  for(auto& hero:state_.units)if(hero.id&&hero.team==CombatTeam::Party){const bool full=hero.hp&&hero.hp==hero.stats.maxHp;applyTalentStats(hero.id);if(full)hero.hp=hero.stats.maxHp;}
  for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i)if(state_.units[i].id)
    state_.units[i].roll=state_.units[i].stats.initiative+1+randomBelow(6);
  // A fresh tie lot within the primary die result; no actor-ID advantage.
  for(uint8_t i=state_.unitCount-1;i>0;--i)std::swap(state_.order[i],state_.order[randomBelow(i+1)]);
  for(uint8_t i=1;i<state_.unitCount;++i) {
    const uint8_t id=state_.order[i];uint8_t j=i;
    while(j && state_.units[state_.order[j-1]-1].roll<state_.units[id-1].roll) {
      state_.order[j]=state_.order[j-1];--j;
    }
    state_.order[j]=id;
  }
  for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i)for(uint8_t j=0;j<COMBAT_MAX_UNITS;++j)threat_[i][j]=0;
  for(uint8_t t=0;t<TILE_COUNT;++t)board_[t]=board[t];
  state_.phase=CombatPhase::Playing;state_.round=1;state_.index=0;
  if(ruleset==CombatRuleset::Dungeon){
    uint8_t n=0;for(uint8_t id=1;id<=COMBAT_MAX_UNITS;++id)if(state_.units[id-1].id&&state_.units[id-1].team==CombatTeam::Party)state_.order[n++]=id;
    for(uint8_t id=1;id<=COMBAT_MAX_UNITS;++id)if(state_.units[id-1].id&&state_.units[id-1].team==CombatTeam::Enemy)state_.order[n++]=id;
    while(state_.index<state_.unitCount&&!state_.units[state_.order[state_.index]-1].hp)++state_.index;
    if(state_.index>=state_.unitCount){stop();return CombatError::Invalid;}
  }
  state_.last.kind=CombatAction::Start;bump();beginTurn();return CombatError::Ok;
}
void CombatEngine::stop() {
  map_=baseMap_;dungeon_=DungeonCombatState();hive_=HiveCombatState();
  const uint32_t previous=state_.revision;state_=CombatState();state_.revision=previous;bump();
  state_.last.kind=CombatAction::Stop;
  for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i)for(uint8_t j=0;j<COMBAT_MAX_UNITS;++j)threat_[i][j]=0;
}
void CombatEngine::beginTurn() {
  state_.skills.range=SkillRange();
  state_.active=state_.order[state_.index];state_.ap=2;state_.attacked=false;
  state_.target=state_.units[state_.active-1].target;
  state_.pending=CombatMotion();if(state_.ruleset==CombatRuleset::Dungeon)++dungeon_.mobs[state_.active-1].turn;beginSkillTurn();cleanHive();hiveEntry(state_.active);aiSince_=now_;bump();
  if(state_.phase!=CombatPhase::Playing||!state_.active)return;
  // Practice advances the normal turn clock/AP/cooldowns but gives the target no AI action.
  if(state_.units[state_.active-1].team==CombatTeam::Enemy&&((state_.sandbox&&(state_.passiveDummies&(uint16_t(1)<<(state_.active-1))))||(weaponRules(state_.ruleset)&&state_.brakk.practice))){state_.ap=0;nextTurn();}
}
void CombatEngine::nextTurn() {
  if(state_.phase!=CombatPhase::Playing)return;
  endTalentTurn(state_.active);
  for(uint8_t i=0;i<state_.unitCount;++i) {
    if(++state_.index>=state_.unitCount) {state_.index=0;++state_.round;}
    if(state_.units[state_.order[state_.index]-1].hp && !(state_.ruleset==CombatRuleset::Dungeon&&dungeon_.exploring&&state_.units[state_.order[state_.index]-1].ai==CombatAi::Guardian)) {beginTurn();return;}
  }
}
void CombatEngine::afterAction() {
  if(state_.phase!=CombatPhase::Playing)return;
  for(const auto& u:state_.units)if(u.id && !u.hp && !u.removed) {setBlock(CombatBlock::Remove,u.id);return;}
  if(!state_.ap && !skillBusy())nextTurn();
}
CombatError CombatEngine::authorize(uint8_t controller,uint8_t actor,uint32_t revision) const {
  if(revision!=state_.revision)return CombatError::Stale;
  if(state_.phase!=CombatPhase::Playing || actor!=state_.active)return CombatError::NotActive;
  const auto& u=state_.units[actor-1];
  if(u.team!=CombatTeam::Party || !controller || u.controller!=controller)return CombatError::NotOwner;
  if(state_.block!=CombatBlock::None || state_.pending.active() || state_.recovery || (state_.ruleset==CombatRuleset::Dungeon&&dungeon_.paused))return CombatError::Blocked;
  return state_.ap ? CombatError::Ok : CombatError::NoAP;
}
uint32_t CombatEngine::attackDamage(uint8_t actor,uint8_t target) const {
  if(state_.phase!=CombatPhase::Playing || !actor || actor>COMBAT_MAX_UNITS || !target || target>COMBAT_MAX_UNITS)return 0;
  const auto& a=state_.units[actor-1];const auto& t=state_.units[target-1];
  if(!combatPresent(a) || !combatPresent(t) || a.team==t.team || !facesTile(map_,a.tile,a.facing,t.tile) ||
     !exact(locatePiece(board_,a.pattern),a) || !exact(locatePiece(board_,t.pattern),t))return 0;
  if(weaponRules(state_.ruleset))
    return rpgDamage(a.stats.damage,1000,t.stats.armor,facingDefense(map_,t.tile,t.facing,a.tile)==Defense::Vulnerable,false,directFracture(actor,target),directGuard(target));
  return modifiedDamage(a.stats.damage,facingDefense(map_,t.tile,t.facing,a.tile));
}
void CombatEngine::damage(uint8_t actor,uint8_t target) {
  auto& a=state_.units[actor-1];auto& t=state_.units[target-1];
  const uint32_t hit=std::min(t.hp,reduceOutgoing(actor,attackDamage(actor,target)));if(!hit)return;
  t.hp-=hit;if(!t.hp)t.killedBy=actor;if(t.team==CombatTeam::Enemy)grantFirstHit(actor);--state_.ap;state_.attacked=true;
  consumeDirectTalents(actor,target);
  if(!++state_.damageSequence)++state_.damageSequence;
  auto& feedback=state_.damageEvents[(state_.damageSequence-1)%DAMAGE_EVENT_CAPACITY];
  feedback=DamageEvent();
  feedback.id=state_.damageSequence;feedback.created=now_;feedback.actor=actor;feedback.target=target;feedback.amount=hit;feedback.tile=t.tile+1;
  if(a.team==CombatTeam::Party && t.team==CombatTeam::Enemy) {
    uint32_t& value=threat_[target-1][actor-1];value=uint32_t(std::min<uint64_t>(UINT32_MAX,uint64_t(value)+hit));
  }
  state_.last=CombatEvent();state_.last.kind=CombatAction::Attack;state_.last.actor=actor;
  state_.last.target=target;state_.last.amount=hit;bump();aiSince_=now_;
  settleKills();
  cleanTalents();
  if(state_.ruleset==CombatRuleset::Dungeon){refreshDungeonBattle();afterAction();return;}
  bool party=false,enemy=false;
  for(const auto& u:state_.units)if(u.id && u.hp) {if(u.team==CombatTeam::Party)party=true;else enemy=true;}
  if(!party || !enemy) {
    state_.phase=party ? CombatPhase::Won : CombatPhase::Lost;
    state_.active=state_.ap=0;state_.pending=CombatMotion();setBlock(CombatBlock::None);bump();
  } else afterAction();
}
const CharacterProgress& CombatEngine::characterProgress(uint8_t character) const {
  static const CharacterProgress empty;
  return character>=1&&character<=4?characters_[character-1]:empty;
}
void CombatEngine::resetCharacterProgress(uint8_t character){
  if(character>=1&&character<=4){
    const bool hadHealth=talentRank(characters_[character-1].talents,20)>0;
    characters_[character-1]=CharacterProgress();equipment_[character-1]=CharacterEquipment();testKitGiven_[character-1]=false;
    if(state_.ruleset==CombatRuleset::BrakkTrial&&state_.brakk.progression)supplyTestKit(character);
    // New Test resets the bank only after a validated start; synchronize that live hero too.
    if(weaponRules(state_.ruleset)&&state_.brakk.progression)
      for(const auto& hero:state_.units)if(hero.id&&hero.team==CombatTeam::Party&&hero.characterId==character){applyEquipment(hero.id);if(hadHealth)applyTalentStats(hero.id,true);}
    bump();
  }
}
void CombatEngine::completeTestWave(){
  if(state_.phase!=CombatPhase::Won||state_.ruleset!=CombatRuleset::BrakkTrial||!state_.brakk.progression)return;
  for(auto& u:state_.units)if(u.id&&u.hp&&u.team==CombatTeam::Party&&u.characterId>=1&&u.characterId<=4){
    auto& progress=characters_[u.characterId-1];const uint8_t before=progress.level;
    if(curve_.valid()&&progress.level<curve_.count)progress.gain(curve_.thresholds[progress.level]-progress.xp,curve_);
    u.stats.maxHp+=4u*(progress.level-before);state_.brakk.level=progress.level;
    applyTalentStats(u.id);
  }
  rest();
}
void CombatEngine::rest(){
  if(state_.phase!=CombatPhase::Won||state_.ruleset!=CombatRuleset::BrakkTrial||!state_.brakk.progression)return;
  for(auto& u:state_.units)if(u.id&&u.team==CombatTeam::Party&&u.hp)u.hp=u.stats.maxHp;
  bump();
}
void CombatEngine::settleKills(){
  cleanHive();
  for(auto& defeated:state_.units){
    if(!defeated.id||defeated.hp||defeated.team!=CombatTeam::Enemy||!defeated.experience||defeated.experienceAwarded)continue;
    defeated.experienceAwarded=true;
    if(!defeated.killedBy||defeated.killedBy>COMBAT_MAX_UNITS)continue;
    auto& hero=state_.units[defeated.killedBy-1];
    if(hero.team!=CombatTeam::Party||hero.characterId<1||hero.characterId>4)continue;
    auto& progress=characters_[hero.characterId-1];const auto level=progress.level;
    if(!progress.gain(defeated.experience,curve_))continue;
    if(weaponRules(state_.ruleset)&&state_.brakk.progression){
      state_.brakk.level=progress.level;
      hero.stats.maxHp+=4u*(progress.level-level); // Current HP is preserved, never a free full heal/revive.
      applyTalentStats(hero.id);
    }
    bump();
  }
}
CombatError CombatEngine::reinforce(const CombatUnit& enemy,const TileObservation* board,uint32_t now){
  if(state_.phase!=CombatPhase::Won||!board||!enemy.id||enemy.id>COMBAT_MAX_UNITS)return CombatError::Invalid;
  const auto& old=state_.units[enemy.id-1];
  if(!old.id||old.team!=CombatTeam::Enemy||old.hp||enemy.team!=CombatTeam::Enemy||enemy.pattern!=old.pattern||
     enemy.ai!=old.ai||enemy.characterId||!enemy.stats.maxHp||!enemy.stats.damage||!indexValid(enemy.tile)||
     enemy.facing<0||enemy.facing>5||!(map_.allowed&(uint64_t(1)<<enemy.tile)))return CombatError::Invalid;
  if(!exact(locatePiece(board,enemy.pattern),enemy))return CombatError::NotReady;
  for(int tile=0;tile<TILE_COUNT;++tile){
    if(!usableTile(board[tile]))return CombatError::NotReady;
    if(knownPiece(board[tile])){
      bool allowed=board[tile].match.patternId==enemy.pattern;
      for(const auto& hero:state_.units)if(hero.id&&hero.hp&&hero.team==CombatTeam::Party)allowed|=board[tile].match.patternId==hero.pattern;
      if(!allowed)return CombatError::NotReady;
    }
  }
  for(const auto& hero:state_.units)if(hero.id&&hero.hp&&hero.team==CombatTeam::Party)
    if(hero.tile==enemy.tile||!exact(locatePiece(board,hero.pattern),hero))return CombatError::NotReady;
  const int32_t roll=old.roll;state_.units[enemy.id-1]=enemy;auto& added=state_.units[enemy.id-1];
  added.hp=added.stats.maxHp;added.removed=false;added.killedBy=0;added.experienceAwarded=false;added.roll=roll;
  state_.skills.talents.fractures[enemy.id-1]=FractureStatus();state_.skills.talents.guards[enemy.id-1]=false;
  for(uint8_t actor=0;actor<COMBAT_MAX_UNITS;++actor)threat_[enemy.id-1][actor]=0;
  for(int tile=0;tile<TILE_COUNT;++tile)board_[tile]=board[tile];
  now_=now;state_.phase=CombatPhase::Playing;state_.index=0;++state_.round;
  state_.skills.run=SkillRun();state_.skills.range=SkillRange();state_.skills.motion=SkillMotion();state_.skills.intent=BossIntent();
  state_.recovery=false;state_.last=CombatEvent();state_.last.kind=CombatAction::Start;
  setBlock(CombatBlock::None);beginTurn();return CombatError::Ok;
}
CombatError CombatEngine::attack(uint8_t controller,uint8_t actor,uint8_t target,uint32_t revision) {
  const CombatError allowed=authorize(controller,actor,revision);if(allowed!=CombatError::Ok)return allowed;
  if(skillBusy())return CombatError::Blocked;
  if(state_.skills.enabled)return CombatError::NoAttack;
  if(state_.attacked || !attackDamage(actor,target))return CombatError::NoAttack;
  damage(actor,target);return CombatError::Ok;
}
CombatError CombatEngine::endTurn(uint8_t controller,uint8_t actor,uint32_t revision) {
  const CombatError allowed=authorize(controller,actor,revision);if(allowed!=CombatError::Ok)return allowed;
  if(skillBusy())return CombatError::Blocked;
  state_.last=CombatEvent();state_.last.kind=CombatAction::EndTurn;state_.last.actor=actor;bump();nextTurn();return CombatError::Ok;
}
uint32_t CombatEngine::threat(uint8_t enemy,uint8_t hero) const {
  return enemy && enemy<=COMBAT_MAX_UNITS && hero && hero<=COMBAT_MAX_UNITS ? threat_[enemy-1][hero-1] : 0;
}
void CombatEngine::moves(uint8_t costs[TILE_COUNT]) const {
  if(state_.ruleset==CombatRuleset::Dungeon&&dungeon_.paused){for(int t=0;t<TILE_COUNT;++t)costs[t]=0;return;}
  for(uint8_t t=0;t<TILE_COUNT;++t)costs[t]=0;
  if(state_.phase!=CombatPhase::Playing || !state_.active || state_.recovery || state_.pending.active() ||
     (state_.block!=CombatBlock::None && state_.block!=CombatBlock::Moving))return;
  if(state_.units[state_.active-1].team==CombatTeam::Party)
    combatRoutes(map_,board_,state_.units,state_.active,state_.ap,costs);
  if(state_.skills.run.phase==SkillPhase::Breach){const auto area=breachLandings(state_.active);for(int t=0;t<TILE_COUNT;++t)costs[t]=(area&(uint64_t(1)<<t))?1:0;}
  else if(state_.skills.run.phase==SkillPhase::Leap){const auto area=skillLandings(state_.active);for(int t=0;t<TILE_COUNT;++t)costs[t]=(area&(uint64_t(1)<<t))?1:0;}
  else if(state_.skills.run.phase==SkillPhase::Timing||state_.skills.run.phase==SkillPhase::Aim)for(int t=0;t<TILE_COUNT;++t)costs[t]=0;
}
bool CombatEngine::checkBoard() {
  PieceSighting sightings[COMBAT_MAX_UNITS];
  for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i)if(state_.units[i].id)sightings[i]=locatePiece(board_,state_.units[i].pattern);
  for(auto& u:state_.units)if(u.id && !u.hp) {
    if(rawPattern(board_,u.pattern)) {u.removed=false;setBlock(CombatBlock::Remove,u.id);return false;}
    if(!u.removed) {
      if(!usableTile(board_[u.tile])) {setBlock(CombatBlock::Sensors,u.id);return false;}
      u.removed=true;bump();if(u.id==state_.active){nextTurn();return false;}
    }
  }
  for(uint8_t t=0;t<TILE_COUNT;++t)if(knownPiece(board_[t])) {
    bool found=false;for(const auto& u:state_.units)found=found || (u.id && u.pattern==board_[t].match.patternId);
    if(!found) {state_.recovery=true;setBlock(CombatBlock::Restore);return false;}
  }
  if(state_.recovery) {
    for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i)if(combatPresent(state_.units[i]) && !exact(sightings[i],state_.units[i])) {
      setBlock(CombatBlock::Restore,state_.units[i].id);return false;
    }
    state_.recovery=false;bump();
  }
  if(!checkBurrowerFeet())return false;
  if(state_.skills.motion.actor)return checkSkillMotion();
  if(state_.skills.run.phase==SkillPhase::Aim&&(state_.skills.run.ranged||dawnSkill(state_.skills.run.skill)))return observeBowTarget();
  for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i) {
    const auto& u=state_.units[i];if(!combatPresent(u) || u.id==state_.active)continue;
    if(exact(sightings[i],u))continue;
    if(sightings[i].presence==PiecePresence::Present ||
       (usableTile(board_[u.tile]) && board_[u.tile].match.kind==MatchKind::Empty)) {
      state_.recovery=true;setBlock(CombatBlock::Restore,u.id);
    } else setBlock(CombatBlock::Sensors,u.id);
    return false;
  }
  auto& active=state_.units[state_.active-1];const auto& actual=sightings[state_.active-1];
  if(active.submerged){setBlock(CombatBlock::None);return true;}
  if(state_.pending.active()) {
    const auto motion=state_.pending;
    if(actual.presence==PiecePresence::Present && actual.tile==motion.to && actual.facing==motion.facing) {
      if(!usableTile(board_[active.tile])) {setBlock(CombatBlock::Sensors,active.id);return false;}
      uint8_t costs[TILE_COUNT]={};combatRoutes(map_,board_,state_.units,active.id,state_.ap,costs);
      const uint8_t price=motion.kind==CombatAction::Turn ? 1 : costs[motion.to];
      if(price!=motion.cost || price>state_.ap) {
        uint8_t possible[TILE_COUNT]={};combatRoutes(map_,board_,state_.units,active.id,state_.ap,possible,nullptr,false);
        if(motion.kind==CombatAction::Move && possible[motion.to]==motion.cost) {
          setBlock(CombatBlock::Sensors,active.id);return false;
        }
        state_.recovery=true;setBlock(CombatBlock::Restore,active.id);return false;
      }
      state_.last=CombatEvent();state_.last.kind=motion.kind;state_.last.actor=active.id;
      state_.last.from=active.tile;state_.last.to=motion.to;state_.last.facing=motion.facing;
      active.tile=motion.to;active.facing=motion.facing;state_.ap-=price;state_.pending=CombatMotion();
      if(state_.skills.enabled && motion.kind==CombatAction::Move)skillEntry(active.id);
      aiSince_=now_;bump();setBlock(CombatBlock::None);if(state_.skills.enabled)finishSkillState();else afterAction();return true;
    }
    if(actual.presence==PiecePresence::Present && !exact(actual,active)) {
      state_.recovery=true;setBlock(CombatBlock::Restore,active.id);
    } else setBlock(CombatBlock::Moving,active.id);
    return false;
  }
  if(state_.skills.run.phase==SkillPhase::Breach)return observeBreach(actual);
  if(exact(actual,active)) {setBlock(CombatBlock::None);return true;}
  if(state_.skills.run.phase==SkillPhase::Timing||pendingTalents()){state_.recovery=true;setBlock(CombatBlock::Restore,active.id);return false;}
  if(actual.presence!=PiecePresence::Present) {
    const bool lifted=usableTile(board_[active.tile]) && board_[active.tile].match.kind==MatchKind::Empty;
    if(lifted&&active.team==CombatTeam::Party&&state_.skills.enabled){
      if(state_.skills.health||state_.skills.run.phase==SkillPhase::Preview){state_.skills.health=false;if(state_.skills.run.phase==SkillPhase::Preview)state_.skills.run=SkillRun();bump();}
    }
    setBlock(lifted && active.team==CombatTeam::Party ? CombatBlock::Moving : CombatBlock::Sensors,active.id);return false;
  }
  if(active.team!=CombatTeam::Party) {
    state_.recovery=true;setBlock(CombatBlock::Restore,active.id);return false;
  }
  if(state_.skills.run.phase==SkillPhase::Leap)return completeLeap(actual.tile,actual.facing);
  if(!usableTile(board_[active.tile])) {setBlock(CombatBlock::Sensors,active.id);return false;}
  uint8_t costs[TILE_COUNT]={};combatRoutes(map_,board_,state_.units,active.id,state_.ap,costs);
  const uint8_t price=actual.tile==active.tile ? 1 : costs[actual.tile];
  if(!price || price>state_.ap) {
    uint8_t possible[TILE_COUNT]={};combatRoutes(map_,board_,state_.units,active.id,state_.ap,possible,nullptr,false);
    if(actual.tile!=active.tile && possible[actual.tile] && possible[actual.tile]<=state_.ap) {
      setBlock(CombatBlock::Sensors,active.id);return false;
    }
    state_.recovery=true;setBlock(CombatBlock::Restore,active.id);return false;
  }
  state_.last=CombatEvent();state_.last.kind=actual.tile==active.tile ? CombatAction::Turn : CombatAction::Move;
  state_.last.actor=active.id;state_.last.from=active.tile;state_.last.to=actual.tile;state_.last.facing=actual.facing;
  active.tile=actual.tile;active.facing=actual.facing;state_.ap-=price;
  if(state_.skills.enabled){state_.skills.health=false;state_.skills.run=SkillRun();if(state_.last.kind==CombatAction::Move)skillEntry(active.id);}
  bump();setBlock(CombatBlock::None);if(state_.skills.enabled)finishSkillState();else afterAction();return true;
}
void CombatEngine::observe(const TileObservation* board,uint32_t now) {
  now_=now;
  for(uint8_t t=0;t<TILE_COUNT;++t)board_[t]=board ? board[t] : TileObservation();
  if(state_.phase==CombatPhase::Won&&state_.ruleset==CombatRuleset::BrakkTrial&&state_.brakk.progression){
    // Free movement outside combat. Only a complete, certain frame may change a game position.
    if(!board){setBlock(CombatBlock::Sensors);return;}
    for(int t=0;t<TILE_COUNT;++t){
      if(!usableTile(board_[t])){setBlock(CombatBlock::Sensors);return;}
      if(knownPiece(board_[t])){bool found=false;for(const auto& u:state_.units)found|=u.id&&u.pattern==board_[t].match.patternId;
        if(!found){setBlock(CombatBlock::Restore);return;}}
    }
    for(auto& u:state_.units)if(u.id&&u.hp&&u.team==CombatTeam::Party){
      const auto seen=locatePiece(board_,u.pattern);
      if(seen.presence!=PiecePresence::Present||!(map_.allowed&(uint64_t(1)<<seen.tile))){setBlock(CombatBlock::Moving,u.id);return;}
      if(u.tile!=seen.tile||u.facing!=seen.facing){u.tile=seen.tile;u.facing=seen.facing;bump();}
    }
    state_.recovery=false;setBlock(CombatBlock::None);return;
  }
  if(state_.phase!=CombatPhase::Playing)return;
  if(state_.ruleset==CombatRuleset::Dungeon&&dungeon_.paused)return;
  if(!checkBoard()){
    if(state_.skills.run.phase==SkillPhase::Timing){state_.skills.run.phase=SkillPhase::Preview;state_.skills.timingFault=1;bump();}
    return;
  }
  hiveEntry(state_.active);if(state_.phase!=CombatPhase::Playing||state_.block!=CombatBlock::None)return;
  pollSkills();
  afterAction();
  if(state_.phase==CombatPhase::Playing && state_.units[state_.active-1].team==CombatTeam::Enemy &&
     state_.block==CombatBlock::None && uint32_t(now_-aiSince_)>=650)advanceAI();
}
int CombatEngine::approachDistance(uint8_t target) const {
  const auto& a=state_.units[state_.active-1];const auto& t=state_.units[target-1];
  if(combatDirection(map_,a.tile,t.tile)>=0)return 1;
  uint8_t costs[TILE_COUNT]={};combatRoutes(map_,board_,state_.units,a.id,TILE_COUNT,costs);
  int best=1000;
  for(uint8_t tile=0;tile<TILE_COUNT;++tile)
    if(costs[tile] && combatDirection(map_,tile,t.tile)>=0)best=std::min(best,int(costs[tile])+1);
  return best;
}
bool CombatEngine::canAttackThisTurn(uint8_t target) const {
  if(state_.attacked || !state_.ap)return false;
  if(attackDamage(state_.active,target))return true;
  if(state_.ap<2)return false;
  const auto& a=state_.units[state_.active-1];const auto& t=state_.units[target-1];
  if(combatDirection(map_,a.tile,t.tile)>=0)return true;
  uint8_t costs[TILE_COUNT]={};combatRoutes(map_,board_,state_.units,a.id,1,costs);
  for(uint8_t tile=0;tile<TILE_COUNT;++tile)
    if(costs[tile]==1 && combatDirection(map_,tile,t.tile)>=0)return true;
  return false;
}
uint8_t CombatEngine::chooseEnemyTarget() const {
  if(state_.phase!=CombatPhase::Playing || !state_.active || state_.units[state_.active-1].team!=CombatTeam::Enemy)return 0;
  bool available[COMBAT_MAX_UNITS]={},attackable[COMBAT_MAX_UNITS]={};bool anyAttack=false;
  int distance[COMBAT_MAX_UNITS]={};
  for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i) {
    const auto& u=state_.units[i];if(!u.id || !u.hp || u.team!=CombatTeam::Party)continue;
    distance[i]=approachDistance(u.id);available[i]=distance[i]<1000;
    attackable[i]=available[i] && canAttackThisTurn(u.id);anyAttack=anyAttack || attackable[i];
  }
  uint8_t best=0;
  for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i)if(available[i] && (!anyAttack || attackable[i])) {
    const uint8_t id=i+1;
    if(!best || threat(state_.active,id)>threat(state_.active,best) ||
       (threat(state_.active,id)==threat(state_.active,best) &&
        (id==state_.target || (best!=state_.target && distance[i]<distance[best-1]))))best=id;
  }
  const uint8_t current=state_.target;
  if(best && current && current<=COMBAT_MAX_UNITS && available[current-1] && (!anyAttack || attackable[current-1])) {
    const uint32_t old=threat(state_.active,current),fresh=threat(state_.active,best);
    if(fresh<=old || uint64_t(fresh)*100<uint64_t(old)*125)return current;
  }
  return best;
}
void CombatEngine::advanceAI() {
  auto& actor=state_.units[state_.active-1];
  if(actor.ai==CombatAi::Worker&&advanceDungeonWorker())return;
  if(actor.ai==CombatAi::Guardian&&advanceDungeonGuardian())return;
  if(actor.ai==CombatAi::Venomweaver&&advanceVenomweaver())return;
  if(actor.ai==CombatAi::Burrower&&advanceBurrower())return;
  if(actor.ai==CombatAi::SolarArcanist){advanceSolarAI();return;}
  if(weaponRules(state_.ruleset)&&state_.skills.intent.step!=BossStep::None){
    const auto intent=state_.skills.intent;
    if(static_cast<int32_t>(now_-intent.until)<0)return;
    state_.skills.intent.step=BossStep::None;bump();
    if(intent.target&&attackDamage(actor.id,intent.target)){
      auto& effect=state_.skills.effect;++effect.sequence;effect.skill=Skill::Sword;effect.actor=actor.id;
      effect.area=intent.area;effect.origin=actor.tile;effect.started=now_;effect.quality=3;
      damage(actor.id,intent.target);
    }
    return;
  }
  const uint8_t target=state_.attacked && state_.target && state_.units[state_.target-1].hp ? state_.target : chooseEnemyTarget();
  actor.target=target;
  if(target!=state_.target) {state_.target=target;bump();}
  if(!target) {nextTurn();return;}
  const auto& hero=state_.units[target-1];
  if(state_.attacked) {
    const int direction=toward(map_,actor.tile,hero.tile);
    if(state_.ap && direction!=actor.facing) {
      state_.pending.kind=CombatAction::Turn;state_.pending.actor=actor.id;state_.pending.to=actor.tile;
      state_.pending.facing=direction;state_.pending.cost=1;setBlock(CombatBlock::Moving,actor.id);bump();
    } else nextTurn();
    return;
  }
  if(attackDamage(actor.id,target)) {
    if(weaponRules(state_.ruleset)){announceBoss(BossStep::Cast,Skill::Sword,target,uint64_t(1)<<hero.tile);return;}
    damage(actor.id,target);return;
  }
  if(combatDirection(map_,actor.tile,hero.tile)>=0) {
    state_.pending.kind=CombatAction::Turn;state_.pending.actor=actor.id;state_.pending.to=actor.tile;
    state_.pending.facing=combatDirection(map_,actor.tile,hero.tile);state_.pending.cost=1;
    setBlock(CombatBlock::Moving,actor.id);bump();return;
  }
  uint8_t costs[TILE_COUNT]={};int8_t previous[TILE_COUNT];
  combatRoutes(map_,board_,state_.units,actor.id,TILE_COUNT,costs,previous);
  int destination=-1,price=255;
  for(uint8_t t=0;t<TILE_COUNT;++t)if(costs[t] && combatDirection(map_,t,hero.tile)>=0 && costs[t]<price) {
    destination=t;price=costs[t];
  }
  while(destination>=0 && price>state_.ap) {destination=previous[destination];--price;}
  while(destination>=0 && !costs[destination]) {destination=previous[destination];--price;}
  if(destination<0 || price<1) {nextTurn();return;}
  state_.pending.kind=CombatAction::Move;state_.pending.actor=actor.id;state_.pending.to=destination;
  state_.pending.facing=toward(map_,destination,hero.tile);state_.pending.cost=price;
  setBlock(CombatBlock::Moving,actor.id);bump();
}
}

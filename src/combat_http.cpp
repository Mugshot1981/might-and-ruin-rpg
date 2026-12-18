#include "combat_http.h"
#include "sd_service.h"
#include "skill_http.h"
#include "dungeon_http.h"
#include "combat_feedback.h"
#include "hive_http.h"
#include <esp_random.h>
namespace rpg {
namespace {
const char* flag(bool v) {return v ? "true" : "false";}
String location(int tile) {return tile<0 ? String("null") : String(tile+1);}
String direction(int face) {return face<0 ? String("null") : String(face);}
const char* phaseName(CombatPhase p) {
  switch(p) {case CombatPhase::Setup:return "setup";case CombatPhase::Playing:return "playing";
    case CombatPhase::Won:return "won";case CombatPhase::Lost:return "lost";}
  return "setup";
}
const char* blockName(CombatBlock b) {
  switch(b) {case CombatBlock::None:return "none";case CombatBlock::Sensors:return "sensors";
    case CombatBlock::Moving:return "moving";case CombatBlock::Restore:return "restore";case CombatBlock::Remove:return "remove";}
  return "sensors";
}
const char* pieceName(PiecePresence p) {
  switch(p) {case PiecePresence::Unbound:return "unbound";case PiecePresence::Present:return "present";
    case PiecePresence::Missing:return "missing";case PiecePresence::Uncertain:return "uncertain";case PiecePresence::Duplicate:return "duplicate";}
  return "uncertain";
}
const char* actionName(CombatAction a) {
  switch(a) {case CombatAction::None:return "none";case CombatAction::Start:return "start";
    case CombatAction::Move:return "move";case CombatAction::Turn:return "turn";case CombatAction::Attack:return "attack";
    case CombatAction::EndTurn:return "end-turn";case CombatAction::Stop:return "stop";}
  return "none";
}
}
void CombatHttp::reply(CombatError error) {
  int status=409;const char* text="The encounter changed. Refresh and retry.";
  switch(error) {
    case CombatError::FullHealth:text="Your HP is already full.";break;
    case CombatError::TimingUncertain:text="Timing connection was unstable. No AP or cooldown was spent. Start the skill again.";break;
    case CombatError::Ok:phoneReply(server_,200,"{\"ok\":true}");return;
    case CombatError::Invalid:status=400;text="Invalid combat action or input.";break;
    case CombatError::NotReady:text="Link every hero and enemy, assign players, and remove extra pieces. Wait for certain readings.";break;
    case CombatError::NotOwner:status=403;text="This browser does not control the active hero.";break;
    case CombatError::NotHost:status=403;text="Only the host can link enemy pieces and start or end the encounter.";break;
    case CombatError::NotActive:text="It is not this hero's turn.";break;
    case CombatError::Stale:text="The turn or encounter changed. Wait for current board data.";break;
    case CombatError::Blocked:text="Complete the requested physical placement or restore the valid setup first.";break;
    case CombatError::NoAP:text="This unit has no AP remaining.";break;
    case CombatError::NoAttack:text="Skill unavailable. Check cooldown, AP, range, facing and valid targets.";break;
    case CombatError::Locked:text="End combat before changing the setup.";break;
    case CombatError::BindingBusy:text="Finish the active piece link first.";break;
    case CombatError::PatternUsed:text="This physical pattern is already assigned or reserved for a hero. Use another recognized piece.";break;
    case CombatError::TalentPoints:text="No unspent talent point is available.";break;
    case CombatError::TalentKnown:text="This talent is already learned.";break;
    case CombatError::TalentPrerequisite:text="Learn the connected prerequisite first.";break;
    case CombatError::TalentArchetypes:text="Invest in at most two archetypes.";break;
    case CombatError::TalentDuringCombat:text="Finish combat before learning a talent. Skill Practice allows choices during an idle own turn.";break;
    case CombatError::EquipmentDuringCombat:text="Change equipment between fights. You can inspect items during combat.";break;
    case CombatError::EquipmentFull:text="Your bag is full. Keep this item equipped until a bag slot is free.";break;
    case CombatError::EquipmentEmpty:text="This slot is empty. Wait for current inventory data.";break;
  }
  String json="{\"ok\":false,\"error\":\"";json+=text;json+="\"}";phoneReply(server_,status,json.c_str());
}
bool CombatHttp::guardHeroAction(const String& action,uint8_t pattern) {
  if(sdService().busy()){phoneReply(server_,409,"{\"ok\":false,\"error\":\"SD upload active. Wait for it to finish.\"}");return false;}
  if(trial_.locked()) {reply(CombatError::Locked);return false;}
  if(action=="bind-start" && trial_.binding()) {reply(CombatError::BindingBusy);return false;}
  if(action=="bind-confirm" && trial_.patternUsed(pattern)) {reply(CombatError::PatternUsed);return false;}
  return true;
}
void CombatHttp::registerRoutes() {
  server_.on("/api/combat/action",HTTP_POST,[this]{action();});
  server_.on("/api/combat/clock",HTTP_GET,[this]{String json="{\"now\":";json+=String(millis());json+=",\"boot\":";phoneQuoted(json,boot_);json+='}';phoneReply(server_,200,json.c_str());});
}
void CombatHttp::action() {
  if(sdService().busy()){phoneReply(server_,409,"{\"ok\":false,\"error\":\"SD upload active. Wait for it to finish.\"}");return;}
  if(!phoneCurrentRequest(server_,boot_))return;
  const uint8_t controller=game_.controllerFor(server_.header("X-RPG-Client").c_str());
  if(!controller) {reply(CombatError::NotOwner);return;}
  uint32_t generation=0,revision=0,actor=0,target=0,tile=0,pattern=0,enemy=0;
  if(!phoneUnsignedArg(server_,"generation",0,UINT32_MAX,generation) ||
     !phoneUnsignedArg(server_,"revision",0,UINT32_MAX,revision)) {reply(CombatError::Invalid);return;}
  if(generation!=game_.generation()) {reply(CombatError::Stale);return;}
  const String name=server_.arg("action");CombatError error=CombatError::Invalid;
  if(name=="world-choice"){
    uint32_t interaction=0,yes=0;if(!phoneUnsignedArg(server_,"actor",1,4,actor)||!phoneUnsignedArg(server_,"interaction",1,UINT32_MAX,interaction)||!phoneUnsignedArg(server_,"yes",0,1,yes)){reply(CombatError::Invalid);return;}
    reply(trial_.dungeon().respond(trial_.engine(),controller,actor,revision,interaction,yes));return;
  }
  if((trial_.dungeon().interaction().active()||trial_.dungeon().narration().view().active)&&name!="stop"){reply(CombatError::Blocked);return;}
  if(name=="dungeon-next"||name=="cart-investigate"){
    if(!phoneUnsignedArg(server_,"actor",1,4,actor)){reply(CombatError::Invalid);return;}
    reply(name=="dungeon-next"?trial_.dungeon().nextRoom(trial_.engine(),controller,actor,revision):trial_.dungeon().investigate(trial_.engine(),controller,actor,revision));return;
  }
  if(name=="next-wave"){reply(trial_.nextWave(game_,controller,generation,revision));return;}
  if(name=="finish-run"){reply(trial_.finishRun(game_,controller,generation,revision));return;}
  if(name=="item-use"){
    uint32_t slot=0,item=0;
    if(!phoneUnsignedArg(server_,"actor",1,COMBAT_MAX_UNITS,actor)||!phoneUnsignedArg(server_,"slot",0,BAG_CAPACITY-1,slot)||!phoneUnsignedArg(server_,"item",1,ITEM_COUNT,item)){reply(CombatError::Invalid);return;}
    reply(trial_.engine().consumePotion(controller,actor,slot,item,revision));return;
  }
  if(name=="item-discard"){
    uint32_t slot=0,item=0;
    if(!phoneUnsignedArg(server_,"actor",1,COMBAT_MAX_UNITS,actor)||
       !phoneUnsignedArg(server_,"slot",0,BAG_CAPACITY-1,slot)||!phoneUnsignedArg(server_,"item",1,ITEM_COUNT,item)){reply(CombatError::Invalid);return;}
    reply(trial_.engine().discardItem(controller,actor,slot,item,revision));return;
  }
  if(name=="item-move"){
    uint32_t from=0,to=0,fromBag=0,toBag=0;
    if(!phoneUnsignedArg(server_,"actor",1,COMBAT_MAX_UNITS,actor)||
       !phoneUnsignedArg(server_,"fromBag",0,1,fromBag)||!phoneUnsignedArg(server_,"toBag",0,1,toBag)||
       !phoneUnsignedArg(server_,"from",0,fromBag?BAG_CAPACITY-1:EQUIPMENT_SLOTS-1,from)||
       !phoneUnsignedArg(server_,"to",0,toBag?BAG_CAPACITY-1:EQUIPMENT_SLOTS-1,to)){reply(CombatError::Invalid);return;}
    reply(trial_.engine().moveItem(controller,actor,from,fromBag,to,toBag,revision));return;
  }
  if(name=="item-equip"||name=="item-unequip"){
    uint32_t slot=0;const bool fromBag=name=="item-equip";
    if(!phoneUnsignedArg(server_,"actor",1,COMBAT_MAX_UNITS,actor)||
       !phoneUnsignedArg(server_,"slot",0,fromBag?BAG_CAPACITY-1:EQUIPMENT_SLOTS-1,slot)){reply(CombatError::Invalid);return;}
    reply(trial_.engine().changeEquipment(controller,actor,slot,fromBag,revision));return;
  }
  if(name=="talent-learn"){
    uint32_t talent=0;if(!phoneUnsignedArg(server_,"actor",1,COMBAT_MAX_UNITS,actor)||!phoneUnsignedArg(server_,"talent",1,TALENT_COUNT,talent)){reply(CombatError::Invalid);return;}
    reply(trial_.engine().learnTalent(controller,actor,talent,revision));return;
  }
  if(name=="skill-range"){
    uint32_t skill=0;if(!phoneUnsignedArg(server_,"actor",1,COMBAT_MAX_UNITS,actor)||!phoneUnsignedArg(server_,"skill",0,11,skill)){reply(CombatError::Invalid);return;}
    reply(trial_.engine().previewRange(controller,actor,static_cast<Skill>(skill),revision));return;
  }
  if(name=="skill-layout"){
    if(!phoneUnsignedArg(server_,"actor",1,COMBAT_MAX_UNITS,actor)){reply(CombatError::Invalid);return;}
    uint8_t slots[6];const char* names[]={"slot1","slot2","slot3","slot4","slot5","slot6"};
    for(int i=0;i<6;++i){uint32_t value=0;if(!phoneUnsignedArg(server_,names[i],0,11,value)){reply(CombatError::Invalid);return;}slots[i]=value;}
    reply(trial_.engine().setSkillOrder(controller,actor,slots,revision));return;
  }
  if(name=="health"){reply(trial_.engine().showHealth(revision));return;}
  if(name=="trail-finish"){
    if(!phoneUnsignedArg(server_,"actor",1,COMBAT_MAX_UNITS,actor)){reply(CombatError::Invalid);return;}
    reply(trial_.engine().finishTrail(controller,actor,revision));return;
  }
  if(name=="skill-preview"||name=="skill-start"||name=="skill-hit"||name=="skill-charge"){
    uint32_t skill=0,occurred=0,cast=0;
    if(!phoneUnsignedArg(server_,"actor",1,COMBAT_MAX_UNITS,actor)){reply(CombatError::Invalid);return;}
    if(name=="skill-hit"||name=="skill-charge"){
      if(!phoneUnsignedArg(server_,"occurred",0,UINT32_MAX,occurred)){reply(CombatError::Invalid);return;}
      if((name=="skill-charge"||trial_.engine().view().skills.run.skill==Skill::Sunlance)&&!phoneUnsignedArg(server_,"run",0,UINT32_MAX,cast)){reply(CombatError::Invalid);return;}
      error=name=="skill-charge"?trial_.engine().chargeDawnSkill(controller,actor,revision,occurred,millis(),cast):trial_.engine().hitSkill(controller,actor,revision,occurred,millis(),cast);
    }else{
      if(!phoneUnsignedArg(server_,"skill",1,SKILL_COUNT-1,skill)){reply(CombatError::Invalid);return;}
      uint32_t selected=0;
      if(server_.arg("target").length()&&!phoneUnsignedArg(server_,"target",1,COMBAT_MAX_UNITS,selected)){reply(CombatError::Invalid);return;}
      error=name=="skill-preview"?trial_.engine().previewSkill(controller,actor,static_cast<Skill>(skill),revision,selected):trial_.engine().startSkill(controller,actor,static_cast<Skill>(skill),revision,millis());
    }
    reply(error);return;
  }
  if((name=="bind-start" || name=="bind-cancel" || name=="bind-confirm" || name=="unbind") &&
     !phoneUnsignedArg(server_,"enemy",1,COMBAT_MAX_UNITS,enemy)) {reply(CombatError::Invalid);return;}
  if(name=="bind-start")error=trial_.bindStart(game_,controller,generation,revision,enemy);
  else if(name=="bind-cancel")error=trial_.bindCancel(game_,controller,generation,revision,enemy);
  else if(name=="unbind")error=trial_.unbind(game_,controller,generation,revision,enemy);
  else if(name=="bind-confirm") {
    if(!phoneUnsignedArg(server_,"tile",1,37,tile) || !phoneUnsignedArg(server_,"pattern",1,12,pattern)) {reply(CombatError::Invalid);return;}
    error=trial_.bindConfirm(game_,controller,generation,revision,enemy,tile-1,pattern,board_);
  } else if(name=="start") {
    uint32_t seed=0;esp_fill_random(&seed,sizeof(seed));
    error=trial_.start(game_,controller,generation,revision,seed,board_,millis());
  } else if(name=="stop")error=trial_.stop(game_,controller,generation,revision);
  else if(name=="attack" || name=="end-turn") {
    if(!phoneUnsignedArg(server_,"actor",1,COMBAT_MAX_UNITS,actor)) {reply(CombatError::Invalid);return;}
    if(name=="attack") {
      if(!phoneUnsignedArg(server_,"target",1,COMBAT_MAX_UNITS,target)) {reply(CombatError::Invalid);return;}
      error=trial_.engine().attack(controller,actor,target,revision);
    } else error=trial_.engine().endTurn(controller,actor,revision);
  }
  reply(error);
}
void CombatHttp::appendState(String& json,JsonFlush flush) const {
  const auto& engine=trial_.engine();const auto& s=engine.view();
  uint8_t viewActor=1;
  if(trial_.dungeon().active()||trial_.sandbox().active){
    const auto controller=game_.controllerFor(server_.header("X-RPG-Client").c_str());uint32_t requested=0;
    if(server_.arg("hero").length()&&phoneUnsignedArg(server_,"hero",1,4,requested)&&game_.hero(requested)&&game_.hero(requested)->controller==controller)viewActor=requested;
    else if(s.active&&s.units[s.active-1].team==CombatTeam::Party&&s.units[s.active-1].controller==controller)viewActor=s.active;
    else for(uint8_t h=1;h<=game_.heroCount();++h)if(game_.hero(h)->controller==controller){viewActor=h;break;}
  }
  json+=",\"combat\":{\"revision\":";json+=String(s.revision);json+=",\"phase\":\"";json+=phaseName(s.phase);json+='"';
  json+=",\"round\":";json+=String(s.round);json+=",\"partySize\":";json+=String(s.partySize);
  json+=",\"active\":";json+=String(s.active);json+=",\"ap\":";json+=String(s.ap);
  json+=",\"attacked\":";json+=flag(s.attacked);json+=",\"block\":\"";json+=blockName(s.block);json+='"';
  json+=",\"blockedActor\":";json+=String(s.blockedActor);json+=",\"target\":";json+=String(s.target);
  json+=",\"capacity\":";json+=String(COMBAT_MAX_UNITS);
  json+=",\"bindingEnemy\":";json+=String(trial_.binding());json+=",\"enemies\":[";
  for(uint8_t i=0;i<trial_.enemyCount();++i) {
    if(i)json+=',';
    const uint8_t id=trial_.enemyId(i);const auto* profile=trial_.enemyProfile(id);
    const auto seen=trial_.enemySighting(id);const auto stats=mobStats(*profile,game_.heroCount());
    String label=profile->labelPrefix;label+=String(i+1);
    json+="{\"id\":";json+=String(id);json+=",\"label\":";phoneQuoted(json,label.c_str());
    json+=",\"type\":";phoneQuoted(json,profile->type);json+=",\"name\":";phoneQuoted(json,profile->name);
    json+=",\"portrait\":";if(profile->portrait)phoneQuoted(json,profile->portrait);else json+="null";
    json+=",\"patternId\":";json+=trial_.enemyPattern(id) ? String(trial_.enemyPattern(id)) : String("null");
    json+=",\"presence\":\"";json+=pieceName(seen.presence);json+='"';
    json+=",\"tile\":";json+=location(seen.tile);json+=",\"facing\":";json+=direction(seen.facing);
    json+=",\"maxHp\":";json+=String(s.units[id-1].id ? s.units[id-1].stats.maxHp : stats.maxHp);
    json+=",\"hp\":";json+=String(s.units[id-1].id ? s.units[id-1].hp : stats.maxHp);
    json+=",\"damage\":";json+=String(s.units[id-1].id ? s.units[id-1].stats.damage : stats.damage);
    json+=",\"target\":";json+=String(s.units[id-1].id ? s.units[id-1].target : 0);json+='}';
    if(flush)flush(json);
  }
  json+=']';
  json+=",\"units\":[";bool first=true;
  for(const auto& u:s.units)if(u.id) {
    if(!first)json+=',';
    first=false;
    json+="{\"id\":";json+=String(u.id);json+=",\"kind\":\"";json+=u.team==CombatTeam::Party ? "hero" : "enemy";json+='"';
    json+=",\"controller\":";json+=String(u.controller);json+=",\"patternId\":";json+=String(u.pattern);
    json+=",\"hp\":";json+=String(u.hp);json+=",\"maxHp\":";json+=String(u.stats.maxHp);
    json+=",\"submerged\":";json+=flag(u.submerged);json+=",\"damage\":";json+=String(u.stats.damage);json+=",\"initiative\":";json+=String(u.stats.initiative);
    json+=",\"armor\":";json+=String(u.stats.armor);json+=",\"ward\":";json+=String(u.stats.ward);
    json+=",\"roll\":";json+=String(u.roll);json+=",\"tile\":";json+=location(u.tile);
    json+=",\"facing\":";json+=direction(u.facing);json+=",\"target\":";json+=String(u.target);json+=",\"threats\":[";
    if(u.team==CombatTeam::Party)for(uint8_t i=0;i<trial_.enemyCount();++i) {
      if(i)json+=',';
      const uint8_t enemy=trial_.enemyId(i);
      json+="{\"enemy\":";json+=String(enemy);json+=",\"value\":";json+=String(engine.threat(enemy,u.id));json+='}';
    }
    json+="]}";
    if(flush)flush(json);
  }
  json+="],\"order\":[";
  for(uint8_t i=0;i<s.unitCount;++i) {if(i)json+=',';json+=String(s.order[i]);}
  json+="],\"moves\":[";uint8_t costs[TILE_COUNT]={};engine.moves(costs);
  for(uint8_t t=0;t<TILE_COUNT;++t) {if(t)json+=',';json+=String(costs[t]);}
  json+="],\"attacks\":[";
  for(uint8_t i=0;i<trial_.enemyCount();++i) {
    if(i)json+=',';
    const uint8_t enemy=trial_.enemyId(i);uint32_t hit=0;
    if(s.active && s.units[s.active-1].team==CombatTeam::Party && !s.attacked && s.ap && s.block==CombatBlock::None) {
      const uint32_t raw=engine.attackDamage(s.active,enemy);hit=raw<s.units[enemy-1].hp ? raw : s.units[enemy-1].hp;
    }
    json+="{\"target\":";json+=String(enemy);json+=",\"damage\":";json+=String(hit);json+='}';
  }
  json+=']';
  json+=",\"pending\":";
  if(!s.pending.active())json+="null";
  else {
    json+="{\"actor\":";json+=String(s.pending.actor);json+=",\"kind\":\"";json+=actionName(s.pending.kind);json+='"';
    json+=",\"tile\":";json+=location(s.pending.to);json+=",\"facing\":";json+=direction(s.pending.facing);
    json+=",\"cost\":";json+=String(s.pending.cost);json+='}';
  }
  const auto cue=enemyMotionCue(engine);json+=",\"enemyMotion\":";
  if(!cue.actor)json+="null";
  else{json+="{\"actor\":";json+=String(cue.actor);json+=",\"kind\":";phoneQuoted(json,cue.kind==CombatAction::Turn?"turn":"move");
    json+=",\"from\":";json+=String(cue.from+1);json+=",\"tile\":";json+=String(cue.to+1);json+=",\"facing\":";json+=String(cue.facing);
    json+=",\"lifted\":";json+=flag(cue.lifted);json+='}';}
  json+=",\"damageSequence\":";json+=String(s.damageSequence);json+=",\"damageEvents\":[";
  bool firstHit=true;
  const uint32_t oldest=s.damageSequence>DAMAGE_EVENT_CAPACITY ? s.damageSequence-DAMAGE_EVENT_CAPACITY+1 : 1;
  for(uint32_t id=oldest;id && id<=s.damageSequence;++id){
    const auto& hit=s.damageEvents[(id-1)%DAMAGE_EVENT_CAPACITY];if(!hit.id)continue;
    if(!firstHit)json+=',';
    firstHit=false;
    json+="{\"id\":";json+=String(hit.id);json+=",\"actor\":";json+=String(hit.actor);json+=",\"target\":";json+=String(hit.target);
    json+=",\"amount\":";json+=String(hit.amount);json+=",\"tile\":";json+=String(hit.tile);json+=",\"critical\":";json+=hit.critical?"true":"false";json+=",\"healing\":";json+=hit.healing?"true":"false";json+=",\"talent\":";json+=String(hit.talent);
    const uint32_t age=engine.now()-hit.created,duration=skillResultDuration(s.ruleset);
    json+=",\"lightRemainingMs\":";json+=String(age<duration?duration-age:0);json+='}';
    if(flush)flush(json);
  }
  json+=']';
  if(flush)flush(json);
  appendDungeon(json,trial_,viewActor,game_.controllerFor(server_.header("X-RPG-Client").c_str()));
  if(flush)flush(json);
  appendTrialSkills(json,trial_,viewActor,flush);
  appendHive(json,engine,flush);
  json+=",\"last\":{\"kind\":\"";json+=actionName(s.last.kind);json+='"';
  json+=",\"actor\":";json+=String(s.last.actor);json+=",\"target\":";json+=String(s.last.target);
  json+=",\"amount\":";json+=String(s.last.amount);json+=",\"from\":";json+=location(s.last.from);
  json+=",\"to\":";json+=location(s.last.to);json+=",\"facing\":";json+=direction(s.last.facing);json+="}}";
}
}

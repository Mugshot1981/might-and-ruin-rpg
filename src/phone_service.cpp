#include "phone_service.h"
#include "audio_test.h"
#include "attack_audio.h"
#include "quick_trial.h"
#include "sandbox_http.h"
#include "board_service.h"
#include "calibration_store.h"
#include "kalibratie.h"
#include "sensoren.h"
#include "game_session.h"
#include "combat_http.h"
#include "combat_feedback.h"
#include "dungeon_feedback.h"
#include "room_definition.h"
#include "sd_http.h"
#include <Arduino.h>
#include <cstdlib>
#include <cstdio>
#include <WiFi.h>
#include <WebServer.h>
#include <stdlib.h>
#include <esp_random.h>

extern const uint8_t rpgHtml[] asm("_binary_phone_ui_index_html_start");
extern const uint8_t rpgCss[] asm("_binary_phone_ui_board_css_start");
extern const uint8_t rpgJs[] asm("_binary_phone_ui_board_js_start");
extern const uint8_t rpgSessionJs[] asm("_binary_phone_ui_session_js_start");
extern const uint8_t rpgCombatJs[] asm("_binary_phone_ui_combat_js_start");
extern const uint8_t rpgStyleCss[] asm("_binary_phone_ui_style_css_start");
extern const uint8_t rpgRoomJs[] asm("_binary_phone_ui_room_js_start");
extern const uint8_t rpgCameraJs[] asm("_binary_phone_ui_camera_js_start");
extern const uint8_t rpgPregameJs[] asm("_binary_phone_ui_pregame_js_start");
extern const uint8_t rpgWorldJs[] asm("_binary_phone_ui_world_layer_js_start");
extern const uint8_t rpgAppJs[] asm("_binary_phone_ui_app_js_start");
extern const uint8_t rpgQuickJs[] asm("_binary_phone_ui_quick_trial_js_start");
extern const uint8_t rpgTrialJs[] asm("_binary_phone_ui_trial_panel_js_start");
extern const uint8_t rpgTalentsJs[] asm("_binary_phone_ui_talents_js_start");
extern const uint8_t rpgEquipmentJs[] asm("_binary_phone_ui_equipment_js_start");
extern const uint8_t rpgTrialCss[] asm("_binary_phone_ui_trial_panel_css_start");
extern const uint8_t rpgUiJs[] asm("_binary_phone_ui_ui_js_start");
extern const uint8_t rpgFontLicenses[] asm("_binary_phone_ui_assets_font_licenses_txt_start");
extern const uint8_t rpgClientJs[] asm("_binary_phone_ui_client_identity_js_start");
extern const uint8_t rpgMaintenanceHtml[] asm("_binary_phone_ui_maintenance_html_start");
extern const uint8_t rpgMaintenanceCss[] asm("_binary_phone_ui_maintenance_css_start");
extern const uint8_t rpgMaintenanceJs[] asm("_binary_phone_ui_maintenance_js_start");
extern const uint8_t rpgCinzel[] asm("_binary_phone_ui_assets_cinzel_01_ttf_gz_start");
extern const uint8_t rpgCinzelEnd[] asm("_binary_phone_ui_assets_cinzel_01_ttf_gz_end");
extern const uint8_t rpgAlegreya[] asm("_binary_phone_ui_assets_alegreya_regular_01_ttf_gz_start");
extern const uint8_t rpgAlegreyaEnd[] asm("_binary_phone_ui_assets_alegreya_regular_01_ttf_gz_end");
extern const uint8_t rpgAlegreyaBold[] asm("_binary_phone_ui_assets_alegreya_bold_01_ttf_gz_start");
extern const uint8_t rpgAlegreyaBoldEnd[] asm("_binary_phone_ui_assets_alegreya_bold_01_ttf_gz_end");

namespace rpg {
namespace {
WebServer server(80);
GameSession game;
TileObservation sessionBoard[TILE_COUNT];
char bootId[33] = {};
CombatTrial trial;
CombatHttp combatHttp(server,game,trial,sessionBoard,bootId);
SdHttp sdHttp(server,game,trial,bootId);
BoardOverlay combatOverlay;
uint32_t lastSkillSound=0,lastTimingSound=0;
bool quickMode=true;
BrakkProfile lastBrakkProfile(1,false,true,200);
uint32_t dawnBeatRun=0;uint8_t dawnBeat=0,dawnBeatActor=0;bool dawnPrepareSeen=false;
uint32_t narrationGeneration=0,narrationStarted=0,narrationEnded=0,lastInsectEvent=0;
void updateDungeonNarration(){
 auto& run=trial.dungeon();const auto now=millis();
 if(!run.active()||narrationGeneration!=game.generation()){
  stopNarrationSound();narrationGeneration=game.generation();narrationStarted=narrationEnded=lastInsectEvent=0;
  if(!run.active())return;
 }
 auto& narration=run.narration();const auto speech=narration.view();
 if(speech.active){
  narration.progress(narrationSoundPositionMs());
  if(narrationSoundPlaying())narrationEnded=0;
  else if(!narrationEnded)narrationEnded=now?now:1;
  if((narrationEnded&&uint32_t(now-narrationEnded)>=40)||uint32_t(now-narrationStarted)>speech.duration+30000){narration.finish();stopNarrationSound();}
 }
 const auto next=narration.next();if(!next)return;
 const auto* clip=narrationClip(next);
 if(!clip){narration.skip(next);Serial.print("RPG | NARRATION_UNAVAILABLE=");Serial.println(next);return;}
 // Do not consume a running skill's timing window while speech is queued.
 if(!run.sensorsReady()||!dungeonNarrationReady(trial.engine()))return;
 if(startNarrationSound(next)){narration.start(next,uint32_t((uint64_t(clip->frames)*1000+22049)/22050));narrationStarted=now;narrationEnded=0;trial.engine().pauseDungeon(true);}
 else{narration.skip(next);Serial.print("RPG | NARRATION_UNAVAILABLE=");Serial.println(next);}
}
void updateInsectAudio(){
 const auto& engine=trial.engine();const auto& state=engine.view();
 if(!trial.dungeon().active()&&!trial.sandbox().active){lastInsectEvent=0;return;}
 if(state.damageSequence<lastInsectEvent)lastInsectEvent=0;
 const uint32_t first=state.damageSequence>=DAMAGE_EVENT_CAPACITY?state.damageSequence-DAMAGE_EVENT_CAPACITY+1:1;
 bool played=false;
 for(uint32_t id=std::max(first,lastInsectEvent+1);id<=state.damageSequence&&id;++id){
  const auto& hit=state.damageEvents[(id-1)%DAMAGE_EVENT_CAPACITY];if(hit.id!=id||hit.healing||!hit.actor)continue;
  const auto ai=state.units[hit.actor-1].ai;
  if(!played&&(ai==CombatAi::Worker||ai==CombatAi::Guardian||ai==CombatAi::Venomweaver||ai==CombatAi::Burrower)){uint8_t variant=0;esp_fill_random(&variant,sizeof(variant));played=startInsectAttackSound(variant,hit.critical?4:0);}
 }
 lastInsectEvent=state.damageSequence;
}
uint8_t skillSoundCue(Skill skill){
 if(skill==Skill::Faultline||skill==Skill::Breach)return 4;
 if(skill==Skill::Sunlance)return 6;
 if(skill==Skill::MendingLight)return 5;
 if(skill==Skill::DazzlingLight)return 2;
 return static_cast<uint8_t>(skill);
}
void updateSkillAudio(){
  updateInsectAudio();
  const auto& engine=trial.engine();const auto& k=engine.view().skills;
  if(!k.enabled){lastSkillSound=lastTimingSound=0;dawnBeatActor=dawnBeat=0;dawnPrepareSeen=false;return;}
  if(!k.effect.sequence)lastSkillSound=0;
  const auto ai=k.effect.actor?engine.view().units[k.effect.actor-1].ai:CombatAi::None;
  const bool hiveHit=engine.hive().effectSequence==k.effect.sequence&&(engine.hive().effect==HiveAbility::VenomSpit||engine.hive().effect==HiveAbility::TunnelStrike);
  const bool insectHit=(trial.dungeon().active()||trial.sandbox().active)&&(ai==CombatAi::Worker||ai==CombatAi::Guardian||((ai==CombatAi::Venomweaver||ai==CombatAi::Burrower)&&(k.effect.skill==Skill::Sword||hiveHit)));
  if(k.effect.sequence&&k.effect.sequence!=lastSkillSound&&!insectHit){
    // An on-time early MEND can resolve just before the third scheduled beat.
    // Give that final water pulse once, rather than silently dropping it.
    if(k.effect.skill==Skill::MendingLight&&k.effect.quality&&dawnBeatActor==k.effect.actor&&dawnBeat==2){startSkillSound(13,0);dawnBeat=3;}
    const uint8_t quality=k.effect.skill==Skill::Sunray?(k.sunrayActor?0:3):k.effect.quality;
    const bool attack=k.effect.skill==Skill::Sword||k.effect.skill==Skill::Faultline||k.effect.skill==Skill::Breach;
    uint8_t variant=0;if(attack)esp_fill_random(&variant,sizeof(variant));
    const bool played=attack&&startAttackSound(k.effect.skill==Skill::Faultline,variant,quality,k.effect.skill==Skill::Breach);
    const uint8_t cue=dawnSkill(k.effect.skill)?static_cast<uint8_t>(k.effect.skill):skillSoundCue(k.effect.skill);
    if((dawnSkill(k.effect.skill)&&!quality)||played||startSkillSound(cue,quality)||uint32_t(engine.now()-k.effect.started)>400)lastSkillSound=k.effect.sequence;
  }
  if(k.run.phase==SkillPhase::Timing&&k.run.skill==Skill::MendingLight){
    dawnPrepareSeen=false;const int32_t elapsed=static_cast<int32_t>(engine.now()-k.run.starts);if(dawnBeatRun!=k.run.starts||dawnBeatActor!=k.run.actor){dawnBeatRun=k.run.starts;dawnBeatActor=k.run.actor;dawnBeat=0;}
    const uint8_t due=elapsed>=1600?3:elapsed>=1000?2:elapsed>=400?1:0;if(due>dawnBeat){if(elapsed<int32_t(400+(due-1)*600+150))startSkillSound(13,0,due<3?1:0);dawnBeat=due;}
  }else if(k.run.phase==SkillPhase::Timing&&dawnSkill(k.run.skill)){
    dawnBeatActor=0;const int32_t elapsed=static_cast<int32_t>(engine.now()-k.run.starts);
    if(elapsed>=0&&(!dawnPrepareSeen||lastTimingSound!=k.run.starts)){if(elapsed<150)startSkillSound(static_cast<uint8_t>(k.run.skill),0);lastTimingSound=k.run.starts;dawnPrepareSeen=true;}
  }else if(k.run.phase==SkillPhase::Timing&&weaponRules(engine.view().ruleset)){
    dawnPrepareSeen=false;dawnBeatActor=0;
    // One preparation cue leaves the audio task free for the actual hit/critical cue.
    const uint8_t cue=skillSoundCue(k.run.skill);
    if(lastTimingSound!=k.run.starts&&startSkillSound(cue,0))lastTimingSound=k.run.starts;
  }else if(k.run.phase==SkillPhase::Timing){
    const int32_t elapsed=static_cast<int32_t>(engine.now()-k.run.starts);
    const bool heal=k.run.skill==Skill::Sparks;
    const int period=heal?1400:400,centre=heal?700:200;
    const uint32_t key=k.run.starts+(elapsed>=0?uint32_t(elapsed/period)*period:0);
    if(elapsed>=0&&std::abs(elapsed%period-centre)<=70&&lastTimingSound!=key&&startSkillSound(k.run.skill==Skill::Faultline?4:static_cast<uint8_t>(k.run.skill),3))lastTimingSound=key;
  }else {lastTimingSound=0;dawnBeatActor=0;dawnPrepareSeen=false;}
}
const char* jsonBool(bool value) { return value ? "true" : "false"; }
void noCache() { server.sendHeader("Cache-Control","no-store"); }
void binaryAsset(const char* type,const uint8_t* begin,const uint8_t* end,bool compressed=false) {
  server.sendHeader("Cache-Control","public, max-age=604800, immutable");
  if(compressed)server.sendHeader("Content-Encoding","gzip");
  server.send_P(200,type,reinterpret_cast<const char*>(begin),size_t(end-begin));
}
void reply(int status,const char* text) {
  noCache(); server.send(status,"application/json; charset=utf-8",text);
}
uint8_t requester() { return game.controllerFor(server.header("X-RPG-Client").c_str()); }
void copyBoard(TileObservation board[TILE_COUNT]) {
  for(uint8_t t=0;t<TILE_COUNT;++t) board[t]=tileObservation(t);
}
void makeBootId() {
  uint8_t bytes[16];esp_fill_random(bytes,sizeof(bytes));
  const char* hex="0123456789abcdef";
  for(uint8_t i=0;i<16;++i) {
    bootId[i*2]=hex[bytes[i]>>4];bootId[i*2+1]=hex[bytes[i]&15];
  }
  bootId[32]='\0';
}
const char* presenceName(HeroPresence value) {
  switch(value) {
    case HeroPresence::Unbound:return "unbound";
    case HeroPresence::Present:return "present";
    case HeroPresence::Missing:return "missing";
    case HeroPresence::Uncertain:return "uncertain";
    case HeroPresence::Duplicate:return "duplicate";
  }
  return "uncertain";
}
void appendSession(String& json) {
  json+=",\"session\":{\"boot\":\"";json+=bootId;
  json+="\",\"generation\":";json+=String(game.generation());
  json+=",\"me\":";json+=String(requester());
  json+=",\"host\":";json+=String(game.host());
  json+=",\"controllers\":";json+=String(game.controllerCount());
  json+=",\"heroCount\":";json+=String(game.heroCount());
  json+=",\"bindingHero\":";json+=String(game.bindingHero());
  json+=",\"bindingController\":";json+=String(game.bindingController());
  json+=",\"lobbyRevision\":";json+=String(game.lobbyRevision());
  json+=",\"lobby\":{\"active\":";json+=jsonBool(game.fixedHeroes());
  json+=",\"players\":";json+=String(game.playerLimit());
  json+=",\"stage\":";json+=String(game.lobbyStage());
  json+=",\"positions\":[";
  for(uint8_t p=1;p<=4;++p){if(p>1)json+=',';json+=jsonBool(game.occupied(p));}
  json+="],\"confirmed\":[";
  for(uint8_t p=1;p<=4;++p){if(p>1)json+=',';json+=jsonBool(game.confirmed(p));}
  json+="],\"owners\":[";
  for(uint8_t c=1;c<=4;++c){if(c>1)json+=',';json+=String(game.characterOwner(c));}
  json+="]}";
  json+=",\"heroes\":[";
  for(uint8_t id=1;id<=game.heroCount();++id) {
    if(id>1) json+=',';
    const SessionHero& hero=*game.hero(id);
    json+="{\"id\":";json+=String(id);
    json+=",\"characterId\":";json+=String(hero.characterId);
    json+=",\"controller\":";json+=String(hero.controller);
    json+=",\"patternId\":";json+=hero.pattern ? String(hero.pattern) : String("null");
    json+=",\"tile\":";json+=hero.tile>=0 ? String(hero.tile+1) : String("null");
    json+=",\"facing\":";json+=hero.facing>=0 ? String(hero.facing) : String("null");
    json+=",\"lastTile\":";json+=hero.lastTile>=0 ? String(hero.lastTile+1) : String("null");
    json+=",\"lastFacing\":";json+=hero.lastFacing>=0 ? String(hero.lastFacing) : String("null");
    json+=",\"presence\":\"";json+=presenceName(hero.presence);json+="\"}";
  }
  json+="]}";
}
bool currentRequest() {return phoneCurrentRequest(server,bootId);}
bool unsignedArg(const char* name,uint32_t minimum,uint32_t maximum,uint32_t& result) {
  return phoneUnsignedArg(server,name,minimum,maximum,result);
}
void sessionReply(SessionError error) {
  switch(error) {
    case SessionError::NotReady:reply(409,"{\"ok\":false,\"error\":\"This step is unavailable. Wait for the shared lobby, or return to Home.\"}");return;
    case SessionError::FixedPiece:reply(409,"{\"ok\":false,\"error\":\"This hero has a fixed physical piece. Place that piece on the board.\"}");return;
    case SessionError::Ok:reply(200,"{\"ok\":true}");return;
    case SessionError::InvalidClient:reply(400,"{\"ok\":false,\"error\":\"Browser identity is invalid. Reload this page.\"}");return;
    case SessionError::Full:reply(409,"{\"ok\":false,\"error\":\"Keep at least one free character for each remaining player.\"}");return;
    case SessionError::UnknownController:reply(403,"{\"ok\":false,\"error\":\"This browser has not joined the board.\"}");return;
    case SessionError::InvalidCount:reply(400,"{\"ok\":false,\"error\":\"Choose one, two, three or four heroes.\"}");return;
    case SessionError::NoSession:reply(409,"{\"ok\":false,\"error\":\"Create a party first.\"}");return;
    case SessionError::StaleSession:reply(409,"{\"ok\":false,\"error\":\"The session changed. Wait for current board data.\"}");return;
    case SessionError::NotHost:reply(403,"{\"ok\":false,\"error\":\"Only the host can replace the party.\"}");return;
    case SessionError::InvalidHero:reply(400,"{\"ok\":false,\"error\":\"Choose valid, unique heroes and their players.\"}");return;
    case SessionError::Taken:reply(409,"{\"ok\":false,\"error\":\"That position or character is already taken by another player.\"}");return;
    case SessionError::NotOwner:reply(403,"{\"ok\":false,\"error\":\"This browser does not control this hero.\"}");return;
    case SessionError::BindingBusy:reply(409,"{\"ok\":false,\"error\":\"Finish the active piece link first.\"}");return;
    case SessionError::NoBinding:reply(409,"{\"ok\":false,\"error\":\"This piece link is no longer active.\"}");return;
    case SessionError::InvalidTile:reply(400,"{\"ok\":false,\"error\":\"Choose a hex from 1 to 37.\"}");return;
    case SessionError::NotRecognized:reply(409,"{\"ok\":false,\"error\":\"The selected piece is not recognized with certainty. Keep it still, then select its hex again.\"}");return;
    case SessionError::PatternInUse:reply(409,"{\"ok\":false,\"error\":\"This physical pattern is already linked to another hero.\"}");return;
    case SessionError::DuplicatePattern:reply(409,"{\"ok\":false,\"error\":\"This pattern appears on multiple hexes. Use only one matching piece.\"}");return;
  }
  reply(500,"{\"ok\":false,\"error\":\"Unknown session error.\"}");
}
void joinSession() {
  if(!currentRequest()) return;
  uint8_t controller=0;
  SessionError error=SessionError::InvalidClient;
  if(server.arg("position")=="next")error=game.join(server.header("X-RPG-Client").c_str(),controller);
  else if(server.arg("position").length()){
    uint32_t position=0,generation=0;
    if(!unsignedArg("position",1,4,position)||!unsignedArg("generation",0,UINT32_MAX,generation)){sessionReply(error);return;}
    if(sdService().busy() || trial.binding() || game.bindingHero()){sessionReply(SessionError::NotReady);return;}
    error=game.joinPosition(server.header("X-RPG-Client").c_str(),position,generation);controller=requester();
  }else {reply(400,"{\"ok\":false,\"error\":\"Choose a player position on Home. Opening this page does not join the game.\"}");return;}
  if(error!=SessionError::Ok) {sessionReply(error);return;}
  quickMode=false;
  String json="{\"ok\":true,\"controller\":";json+=String(controller);json+='}';
  noCache();server.send(200,"application/json; charset=utf-8",json);
}
bool partyList(const String& text,uint8_t count,uint8_t* values) {
  if(text.length()!=size_t(count*2-1))return false;
  for(uint8_t i=0;i<count;++i) {
    const char c=text[i*2];if(c<'1' || c>'4' || (i && text[i*2-1]!=','))return false;
    values[i]=uint8_t(c-'0');
  }
  return true;
}
void sessionAction() {
  if(!currentRequest()) return;
  const uint8_t controller=requester();
  if(!controller) {sessionReply(SessionError::UnknownController);return;}
  uint32_t generation=0,hero=0;
  if(!unsignedArg("generation",0,UINT32_MAX,generation)) {
    reply(400,"{\"ok\":false,\"error\":\"Invalid session number.\"}");return;
  }
  const String action=server.arg("action");
  if(!combatHttp.guardHeroAction(action))return;
  if(game.fixedHeroes()){sessionReply(SessionError::FixedPiece);return;}
  if(action=="create") {
    uint32_t count=0;
    if(!unsignedArg("count",1,4,count)) {sessionReply(SessionError::InvalidCount);return;}
    const String characters=server.arg("characters"),owners=server.arg("owners");
    if(characters.length() || owners.length()) {
      uint8_t profileIds[4]={},controllerIds[4]={};
      if(!partyList(characters,count,profileIds) || !partyList(owners,count,controllerIds)) {
        sessionReply(SessionError::InvalidHero);return;
      }
      sessionReply(game.createParty(controller,generation,count,profileIds,controllerIds));return;
    }
    sessionReply(game.create(controller,generation,count));return;
  }
  if(!unsignedArg("hero",1,4,hero)) {sessionReply(SessionError::InvalidHero);return;}
  SessionError error=SessionError::InvalidHero;
  if(action=="claim") error=game.claim(controller,generation,hero);
  else if(action=="release") error=game.release(controller,generation,hero);
  else if(action=="bind-start") error=game.beginBinding(controller,generation,hero);
  else if(action=="bind-cancel") error=game.cancelBinding(controller,generation,hero);
  else if(action=="unbind") error=game.unbind(controller,generation,hero);
  else if(action=="bind-confirm") {
    uint32_t tile=0,pattern=0;
    if(!unsignedArg("tile",1,37,tile)) {sessionReply(SessionError::InvalidTile);return;}
    if(!unsignedArg("pattern",1,12,pattern)) {sessionReply(SessionError::NotRecognized);return;}
    if(!combatHttp.guardHeroAction(action,pattern))return;
    error=game.confirmBinding(controller,generation,hero,tile-1,pattern,sessionBoard);
  } else {reply(400,"{\"ok\":false,\"error\":\"Unknown session action.\"}");return;}
  sessionReply(error);
}
void lobbyAction(){
  if(!currentRequest())return;
  if(sdService().busy() || trial.locked() || trial.binding() || game.bindingHero()){sessionReply(SessionError::NotReady);return;}
  uint32_t generation=0,revision=0,value=0;
  if(!unsignedArg("generation",0,UINT32_MAX,generation)||!unsignedArg("revision",1,UINT32_MAX,revision)){sessionReply(SessionError::StaleSession);return;}
  const uint8_t player=requester();const String action=server.arg("action");SessionError e=SessionError::InvalidHero;
  if(action=="players"){
    if(!unsignedArg("count",1,4,value)){sessionReply(SessionError::InvalidCount);return;}
    e=game.setPlayers(player,generation,revision,value);
  }else if(action=="characters")e=game.beginCharacters(player,generation,revision);
  else if(action=="choose"){
    if(!unsignedArg("character",1,4,value)){sessionReply(e);return;}
    e=game.chooseCharacter(player,generation,revision,value);
  }else if(action=="confirm")e=game.confirmCharacters(player,generation,revision);
  else if(action=="edit")e=game.editCharacters(player,generation,revision);
  else if(action=="dungeon"){
    if(server.arg("dungeon")!="first"&&server.arg("dungeon")!="solar-arcanist"){reply(400,"{\"ok\":false,\"error\":\"This dungeon is unavailable.\"}");return;}
    e=game.finalizeParty(player,generation,revision);
    if(e==SessionError::Ok)trial.configureEncounter(server.arg("dungeon")=="solar-arcanist"?solarBossEncounter():trialEncounter());
  }else if(action=="leave")e=game.leavePosition(player,generation,revision);
  else if(action=="reset")e=game.resetParty(player,generation,revision);
  if(e==SessionError::Ok)quickMode=false;
  sessionReply(e);
}
void quickPlayersAction(){
  if(!currentRequest())return;
  if(sdService().busy()||trial.locked()||trial.dungeon().active()||trial.sandbox().active||trial.binding()||game.bindingHero()){
    sessionReply(SessionError::NotReady);return;
  }
  uint32_t generation=0,revision=0,value=0;
  if(!unsignedArg("generation",0,UINT32_MAX,generation)||generation!=game.generation()||
     !unsignedArg("revision",1,UINT32_MAX,revision)||revision!=game.lobbyRevision()){
    sessionReply(SessionError::StaleSession);return;
  }
  GameSession next=game;const auto key=server.header("X-RPG-Client");
  const String action=server.arg("action");SessionError result=SessionError::InvalidHero;
  if(action=="count"){
    if(!unsignedArg("count",1,4,value)){sessionReply(SessionError::InvalidCount);return;}
    if(!next.controllerCount()){
      result=next.joinPosition(key.c_str(),1,generation);if(result!=SessionError::Ok){sessionReply(result);return;}
    }
    if(next.controllerFor(key.c_str())!=1){sessionReply(SessionError::NotHost);return;}
    if(next.heroCount()){
      result=next.resetParty(1,next.generation(),next.lobbyRevision());if(result!=SessionError::Ok){sessionReply(result);return;}
    }
    result=next.setPlayers(1,next.generation(),next.lobbyRevision(),value);
  }else if(action=="join"){
    if(!unsignedArg("position",1,4,value)){sessionReply(SessionError::InvalidClient);return;}
    result=next.joinPosition(key.c_str(),value,generation);
  }else if(action=="leave"){
    result=next.leavePosition(next.controllerFor(key.c_str()),generation,revision);
  }
  // Count/reset and registration are one transaction; failed changes keep the old party.
  if(result==SessionError::Ok){game=next;quickMode=true;}
  sessionReply(result);
}
void quickAction(bool launch){
  if(!currentRequest())return;
  if(sdService().busy()){reply(409,"{\"ok\":false,\"error\":\"Wait for the SD upload to finish.\"}");return;}
  uint32_t generation=0;
  if(!unsignedArg("generation",0,UINT32_MAX,generation)||generation!=game.generation()){combatHttp.reply(CombatError::Stale);return;}
  if(launch){
    if(!trial.locked())loadAttackSounds();
    uint32_t seed=0;esp_fill_random(&seed,sizeof(seed));
    const auto e=startQuickTrial(game,trial,server.header("X-RPG-Client").c_str(),generation,sessionBoard,seed,millis());
    if(e==CombatError::Ok)quickMode=true;
    combatHttp.reply(e);return;
  }
  if(trial.locked()||trial.binding()||game.bindingHero()){combatHttp.reply(CombatError::Locked);return;}
  const auto e=game.joinPosition(server.header("X-RPG-Client").c_str(),1,generation);
  if(e==SessionError::Ok)quickMode=true;
  sessionReply(e);
}
void brakkAction(bool restart,bool fresh=false){
  if(!currentRequest())return;
  if(sdService().busy()){reply(409,"{\"ok\":false,\"error\":\"Wait for the SD upload to finish.\"}");return;}
  uint32_t generation=0;
  if(!unsignedArg("generation",0,UINT32_MAX,generation)||generation!=game.generation()){combatHttp.reply(CombatError::Stale);return;}
  BrakkProfile profile(1,false,true,200);
  if(restart){
    const auto controller=game.controllerFor(server.header("X-RPG-Client").c_str());
    if(!controller||controller!=game.host()){combatHttp.reply(CombatError::NotHost);return;}
    // Reset uses the current certain placement; its generation guards duplicate or old requests.
    if(!trial.brakkEncounter()||!trial.locked()){combatHttp.reply(CombatError::Invalid);return;}
    profile=trial.engine().view().brakk;
    if(fresh){
      uint32_t revision=0;
      if(!unsignedArg("revision",1,UINT32_MAX,revision)||revision!=trial.engine().view().revision){combatHttp.reply(CombatError::Stale);return;}
      const auto previous=profile;profile=BrakkProfile(1,false,false,40);profile.progression=true;
      for(uint8_t i=0;i<6;++i)profile.order[i]=previous.order[i];
    }else if(profile.progression){profile.level=trial.engine().characterProgress(1).level;profile.selectedTalents=trial.engine().characterProgress(1).talents;}
  }else{
    uint32_t level=1,weapon=0,practice=1,hp=200,progression=0;
    if((server.arg("level").length()&&!unsignedArg("level",1,6,level))||
       (server.arg("weapon").length()&&!unsignedArg("weapon",0,1,weapon))||
       (server.arg("practice").length()&&!unsignedArg("practice",0,1,practice))||
       (server.arg("raiderHp").length()&&!unsignedArg("raiderHp",40,200,hp))||
       (server.arg("progression").length()&&!unsignedArg("progression",0,1,progression))){combatHttp.reply(CombatError::Invalid);return;}
    profile=BrakkProfile(level,weapon==1,practice==1,hp);
    if(progression){profile=BrakkProfile(trial.engine().characterProgress(1).level,false,false,40);profile.progression=true;profile.selectedTalents=trial.engine().characterProgress(1).talents;}
    const char* slots[]={"slot1","slot2","slot3","slot4","slot5","slot6"};
    for(uint8_t i=0;i<6;++i)if(server.arg(slots[i]).length()){
      uint32_t skill=0;if(!unsignedArg(slots[i],0,11,skill)){combatHttp.reply(CombatError::Invalid);return;}profile.order[i]=skill;
    }
    if(!profile.valid()){combatHttp.reply(CombatError::Invalid);return;}
  }
  if(!trial.locked())loadAttackSounds();
  uint32_t seed=0;esp_fill_random(&seed,sizeof(seed));
  const auto error=startBrakkTrial(game,trial,server.header("X-RPG-Client").c_str(),generation,sessionBoard,seed,millis(),profile,restart);
  if(error==CombatError::Ok){
    if(fresh)trial.engine().resetCharacterProgress(1);
    quickMode=true;lastBrakkProfile=profile;
  }
  combatHttp.reply(error);
}
bool quickOwnersReady(const GameSession& next,uint8_t heroes,const uint8_t* owners){
  // Older compatibility clients retain their original explicit owner validation.
  if(!server.arg("players").length())return true;
  uint32_t players=0;
  if(!unsignedArg("players",1,4,players)){combatHttp.reply(CombatError::Invalid);return false;}
  if(players!=(next.playerLimit()?next.playerLimit():1)||next.controllerCount()!=players||heroes<players){combatHttp.reply(CombatError::NotReady);return false;}
  uint8_t assigned=0;
  for(uint8_t h=0;h<heroes;++h){if(!owners[h]||owners[h]>players||!next.occupied(owners[h])){combatHttp.reply(CombatError::Invalid);return false;}assigned|=uint8_t(1u<<(owners[h]-1));}
  if(assigned!=uint8_t((1u<<players)-1)){combatHttp.reply(CombatError::NotReady);return false;}
  return true;
}
void startDungeonAction(){
  if(!currentRequest())return;
  if(sdService().busy()){combatHttp.reply(CombatError::Blocked);return;}
  uint32_t generation=0,heroes=0;
  if(!unsignedArg("generation",0,UINT32_MAX,generation)||generation!=game.generation()){combatHttp.reply(CombatError::Stale);return;}
  if(!unsignedArg("heroes",1,4,heroes)){combatHttp.reply(CombatError::Invalid);return;}
  if(trial.dungeon().active()){uint32_t revision=0;if(!unsignedArg("revision",1,UINT32_MAX,revision)||revision!=trial.engine().view().revision){combatHttp.reply(CombatError::Stale);return;}}
  GameSession next=game;const auto key=server.header("X-RPG-Client");
  if(!next.controllerCount()&&next.joinPosition(key.c_str(),1,generation)!=SessionError::Ok){combatHttp.reply(CombatError::NotOwner);return;}
  const auto controller=next.controllerFor(key.c_str());uint8_t owners[4]={};const char* fields[]={"owner1","owner2","owner3","owner4"};
  for(uint8_t i=0;i<heroes;++i){uint32_t owner=controller;if(server.arg(fields[i]).length()&&!unsignedArg(fields[i],1,4,owner)){combatHttp.reply(CombatError::Invalid);return;}owners[i]=owner;}
  if(!quickOwnersReady(next,heroes,owners))return;
  uint32_t seed=0;esp_fill_random(&seed,sizeof(seed));const auto result=trial.startDungeon(next,controller,generation,heroes,owners,seed);
  if(result==CombatError::Ok){game=next;quickMode=true;loadAttackSounds();}
  combatHttp.reply(result);
}
void startSandboxAction(){
 if(!currentRequest())return;
 if(sdService().busy()){combatHttp.reply(CombatError::Blocked);return;}
 uint32_t generation=0,revision=0,heroes=0,count=0;
 if(!unsignedArg("generation",0,UINT32_MAX,generation)||!unsignedArg("revision",0,UINT32_MAX,revision)||!unsignedArg("heroes",1,4,heroes)||!unsignedArg("count",1,SANDBOX_MAX_DUMMIES,count)){combatHttp.reply(CombatError::Invalid);return;}
 if(generation!=game.generation()||revision!=trial.engine().view().revision){combatHttp.reply(CombatError::Stale);return;}
 SandboxConfig config;config.heroes=heroes;config.count=count;
 for(uint8_t n=0;n<count;++n){char field[24];uint32_t value=0;std::snprintf(field,sizeof(field),"monster%u",unsigned(n+1));if(!unsignedArg(field,1,monsterCount(),value)){combatHttp.reply(CombatError::Invalid);return;}config.monsters[n]=value;std::snprintf(field,sizeof(field),"active%u",unsigned(n+1));if(!unsignedArg(field,0,1,value)){combatHttp.reply(CombatError::Invalid);return;}config.enabled[n]=value;}
 GameSession next=game;const auto key=server.header("X-RPG-Client");if(!next.controllerCount()&&next.joinPosition(key.c_str(),1,generation)!=SessionError::Ok){combatHttp.reply(CombatError::NotOwner);return;}
 const auto controller=next.controllerFor(key.c_str());uint8_t owners[4]={};const char* fields[]={"owner1","owner2","owner3","owner4"};
 for(uint8_t h=0;h<heroes;++h){uint32_t owner=controller;if(server.arg(fields[h]).length()&&!unsignedArg(fields[h],1,4,owner)){combatHttp.reply(CombatError::Invalid);return;}owners[h]=owner;}
 if(!quickOwnersReady(next,heroes,owners))return;
 uint32_t seed=0;esp_fill_random(&seed,sizeof(seed));const auto result=trial.startSandbox(next,controller,generation,config,owners,seed);
 if(result==CombatError::Ok){game=next;quickMode=true;loadAttackSounds();}combatHttp.reply(result);
}
void sandboxAction(){
 if(!currentRequest())return;
 if(sdService().busy()){combatHttp.reply(CombatError::Blocked);return;}
 const auto controller=requester();if(!controller){combatHttp.reply(CombatError::NotOwner);return;}
 uint32_t generation=0,revision=0,actor=0,value=0;
 if(!unsignedArg("generation",0,UINT32_MAX,generation)||!unsignedArg("revision",0,UINT32_MAX,revision)){combatHttp.reply(CombatError::Invalid);return;}
 if(generation!=game.generation()||revision!=trial.engine().view().revision){combatHttp.reply(CombatError::Stale);return;}
 if(!trial.sandbox().active){combatHttp.reply(CombatError::Invalid);return;}
 auto& engine=trial.engine();const auto action=server.arg("action");
 if(action=="level"){
  if(!unsignedArg("actor",1,4,actor)||!unsignedArg("level",1,65,value)){combatHttp.reply(CombatError::Invalid);return;}
  combatHttp.reply(engine.setSandboxLevel(controller,actor,value,revision));return;
 }
 if(action=="item"||action=="talent-remove"){
  if(!unsignedArg("actor",1,4,actor)||!unsignedArg(action=="item"?"item":"talent",1,action=="item"?ITEM_COUNT:TALENT_COUNT,value)){combatHttp.reply(CombatError::Invalid);return;}
  combatHttp.reply(action=="item"?engine.giveSandboxItem(controller,actor,value,revision):engine.removeSandboxTalent(controller,actor,value,revision));return;
 }
 if(controller!=game.host()){combatHttp.reply(CombatError::NotHost);return;}
 if(action=="pause"||action=="resume"){combatHttp.reply(engine.pauseSandbox(action=="pause",revision));return;}
 if(action=="reset"){uint32_t seed=0;esp_fill_random(&seed,sizeof(seed));combatHttp.reply(engine.resetSandbox(sessionBoard,millis(),seed,revision));return;}
 if(action=="dummy"){
  if(!unsignedArg("actor",1,COMBAT_MAX_UNITS,actor)||!unsignedArg("active",0,1,value)){combatHttp.reply(CombatError::Invalid);return;}
  combatHttp.reply(engine.setSandboxDummy(actor,value,revision));return;
 }
 combatHttp.reply(CombatError::Invalid);
}
void skipDungeonNarrationAction(){
  if(!currentRequest())return;
  if(!requester()){combatHttp.reply(CombatError::NotOwner);return;}
  uint32_t generation=0,revision=0,serial=0;
  if(!unsignedArg("generation",0,UINT32_MAX,generation)||
     !unsignedArg("revision",0,UINT32_MAX,revision)||
     !unsignedArg("narration",1,UINT32_MAX,serial)){combatHttp.reply(CombatError::Invalid);return;}
  auto& run=trial.dungeon();const auto speech=run.narration().view();
  if(generation!=game.generation()||revision!=trial.engine().view().revision||
     !run.active()||!speech.active||speech.serial!=serial){combatHttp.reply(CombatError::Stale);return;}
  stopNarrationSound();run.narration().finish();narrationStarted=narrationEnded=0;
  // The next normal board update resumes play with the existing sensor locks.
  combatHttp.reply(CombatError::Ok);
}
void appendBrakkProfile(String& json,const BrakkProfile& profile){
  json+="{\"level\":";json+=String(profile.level);json+=",\"upgraded\":";json+=jsonBool(profile.upgraded);
  json+=",\"practice\":";json+=jsonBool(profile.practice);json+=",\"raiderHp\":";json+=String(profile.raiderHp);
  json+=",\"progression\":";json+=jsonBool(profile.progression);
  json+=",\"order\":[";for(int i=0;i<6;++i){if(i)json+=',';json+=String(profile.order[i]);}json+="]}";
}
void appendBrakk(String& json){
  const auto q=inspectBrakkTrial(sessionBoard);
  const bool enabled=quickMode&&(trial.engine().view().phase==CombatPhase::Setup||trial.brakkEncounter());
  json+=",\"brakkTrial\":{\"enabled\":";json+=jsonBool(enabled);json+=",\"ready\":";json+=jsonBool(q.ready);
  if(trial.brakkEncounter()&&trial.locked())lastBrakkProfile=trial.engine().view().brakk;
  json+=",\"selected\":";appendBrakkProfile(json,lastBrakkProfile);
  json+=",\"profiles\":[";
  for(uint8_t level=1;level<=6;++level){if(level>1)json+=',';const auto stats=brakkHeroStats(BrakkProfile(level));
    json+="{\"level\":";json+=String(level);json+=",\"maxHp\":";json+=String(stats.maxHp);json+=",\"weaponDamage\":";json+=String(stats.damage);json+=",\"armor\":";json+=String(stats.armor);json+=",\"ward\":";json+=String(stats.ward);json+='}';
  }
  json+="],\"upgradeDamage\":";json+=String(brakkHeroStats(BrakkProfile(1,true)).damage);
  json+=",\"message\":";phoneQuoted(json,q.message);json+=",\"pieces\":[";
  const char* names[]={"Brakk","Raider"};const uint8_t patterns[]={1,10};
  for(int n=0;n<2;++n){if(n)json+=',';const auto& piece=q.pieces[n];
    json+="{\"name\":";phoneQuoted(json,names[n]);json+=",\"pattern\":";json+=String(patterns[n]);
    json+=",\"presence\":";phoneQuoted(json,piece.presence==PiecePresence::Present?"present":piece.presence==PiecePresence::Duplicate?"duplicate":piece.presence==PiecePresence::Uncertain?"uncertain":piece.presence==PiecePresence::Missing?"missing":"unbound");
    json+=",\"tile\":";json+=piece.tile>=0?String(piece.tile+1):String("null");json+=",\"facing\":";json+=piece.facing>=0?String(piece.facing):String("null");json+='}';
  }
  json+="]}";
}
void appendQuick(String& json){
  const auto q=inspectQuickTrial(sessionBoard);
  json+=",\"quickTrial\":{\"enabled\":";json+=jsonBool(quickMode);json+=",\"ready\":";json+=jsonBool(q.ready);
  json+=",\"message\":";phoneQuoted(json,q.message);json+=",\"pieces\":[";
  const char* names[]={"Brakk","Veyra","Solar Arcanist"};const uint8_t patterns[]={1,3,10};
  for(int n=0;n<3;++n){if(n)json+=',';const auto& p=q.pieces[n];json+="{\"name\":";phoneQuoted(json,names[n]);json+=",\"pattern\":";json+=String(patterns[n]);json+=",\"presence\":";phoneQuoted(json,p.presence==PiecePresence::Present?"present":p.presence==PiecePresence::Duplicate?"duplicate":p.presence==PiecePresence::Uncertain?"uncertain":p.presence==PiecePresence::Missing?"missing":"unbound");json+=",\"tile\":";json+=p.tile>=0?String(p.tile+1):String("null");json+=",\"facing\":";json+=p.facing>=0?String(p.facing):String("null");json+='}';}
  json+="]}";
}
const char* observationStatus(const TileObservation& o) {
  if(!o.fresh) return "offline";
  if(!o.calibrationReady) return "calibration-needed";
  if(o.settling || !o.observed) return "settling";
  if(o.match.kind==MatchKind::Known) return "known";
  if(o.match.kind==MatchKind::Uncertain) return "uncertain";
  return "empty";
}
void flushState(String& json) {
  if(json.length()<1024)return;
  server.sendContent(json);
  json=""; // Retain the reserved buffer; do not allocate the entire document.
}
void sendState() {
  const CalibrationStatus& calibration=calibrationStatus();
  String json;
  if(!json.reserve(4096)){
    reply(503,"{\"ok\":false,\"error\":\"State buffer unavailable. Try again.\"}");return;
  }
  noCache();
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200,"application/json; charset=utf-8","");
  json="{\"application\":\"might-and-ruin-rpg\",\"milestone\":\"disconnect-01\",\"schemaVersion\":1";
  json+=",\"uptime\":"; json+=String(millis());
  json+=",\"sensorDataReady\":"; json+=jsonBool(sensorenActueel());
  json+=",\"calibration\":{\"loaded\":"; json+=jsonBool(calibration.loaded);
  json+=",\"baselineReady\":"; json+=jsonBool(baselineGereed);
  json+=",\"version\":"; json+=String(calibration.version);
  json+=",\"patterns\":"; json+=String(calibration.patterns);
  json+=",\"message\":\""; json+=calibration.message; json+="\"}";
  json+=",\"audio\":{\"ready\":"; json+=jsonBool(audioTestReady());
  json+=",\"busy\":"; json+=jsonBool(audioTestBusy()); json+=",\"attackFiles\":";json+=String(attackSoundCount());
  json+=",\"ambienceReady\":";json+=jsonBool(ambienceClip()!=nullptr);
  json+=",\"ambiencePlaying\":";json+=jsonBool(audioAmbiencePlaying());
  json+=",\"loops\":";json+=String(ambienceLoopCount());json+=",\"underruns\":";json+=String(audioUnderruns());
  json+=",\"readErrors\":";json+=String(audioReadErrors());
  const auto levels=audioVolumes();json+=",\"volumes\":{\"ambience\":";json+=String(levels.ambience);json+=",\"effects\":";json+=String(levels.effects);json+=",\"version\":";json+=String(levels.revision);json+="}}";
  json+=",\"zones\":[";
  for(byte z=1;z<=7;++z) {
    if(z>1) json+=',';
    ZoneHerstartInfo info; leesZoneHerstartInfo(z,info);
    json+="{\"id\":"; json+=String(z); json+=",\"online\":";
    json+=jsonBool(info.online); json+='}';
  }
  json+="],\"tiles\":[";
  for(byte t=0;t<TILE_COUNT;++t) {
    if(t) json+=',';
    const TileObservation& o=tileObservation(t);
    json+="{\"id\":"; json+=String(t+1);
    json+=",\"x\":"; json+=String(bordX[t]);
    json+=",\"y\":"; json+=String(bordY[t]);
    json+=",\"fresh\":"; json+=jsonBool(o.fresh);
    json+=",\"status\":\""; json+=observationStatus(o); json+='"';
    json+=",\"patternId\":";
    const bool known=o.observed && o.match.kind==MatchKind::Known;
    json+=known ? String(o.match.patternId) : String("null");
    json+=",\"facing\":";
    json+=known ? String(static_cast<int>(o.match.facing)) : String("null");
    json+=",\"quality\":"; json+=String(static_cast<uint8_t>(o.match.quality));
    json+='}';
    flushState(json);
  }
  json+=']';
  const auto& room=trial.sandbox().active?sandboxVisualRoom():trial.dungeon().active()?dungeonVisualRoom(trial.dungeon().roomIndex()):trialRoom();
  json+=",\"room\":{\"id\":";phoneQuoted(json,room.id);json+=",\"name\":";phoneQuoted(json,room.name);
  json+=",\"floor\":[";
  for(uint16_t i=0;i<room.floorCount;++i) {
    if(i)json+=',';
    json+="{\"x\":";json+=String(room.floor[i].x);json+=",\"y\":";json+=String(room.floor[i].y);json+='}';
  }
  json+="],\"doors\":[";
  for(uint8_t i=0;i<room.doorCount;++i) {
    if(i)json+=',';
    json+="{\"x\":";json+=String(room.doors[i].x);json+=",\"y\":";json+=String(room.doors[i].y);
    json+=",\"facing\":";json+=String(room.doors[i].facing);if(trial.dungeon().active())json+=",\"exit\":true";json+='}';
  }
  const auto displayStats=quickMode&&(trial.brakkEncounter()||trial.engine().view().phase==CombatPhase::Setup)?brakkHeroStats(trial.engine().view().brakk):quickMode?CombatStats(12,2):trialHeroStats();
  json+="]},\"heroStats\":{\"maxHp\":";json+=String(displayStats.maxHp);
  json+=",\"damage\":";json+=String(displayStats.damage);json+='}';
  flushState(json);appendSession(json);flushState(json);
  combatHttp.appendState(json,flushState);flushState(json);
  sdHttp.appendState(json);flushState(json);
  appendQuick(json);flushState(json);appendBrakk(json);flushState(json);appendSandbox(json,trial,game,flushState);json+='}';
  if(json.length())server.sendContent(json);
  server.sendContent(""); // Exactly one final zero-length chunk.
}
}

bool startPhoneService() {
  WiFi.mode(WIFI_AP);
  if(!WiFi.softAP("MIGHT_RUIN_RPG","RuinBoard37",1,false,4)) return false;
  game=GameSession();trial.configureEncounter(trialEncounter());trial.engine().resetCharacterProgress(1);
  quickMode=true;lastBrakkProfile=BrakkProfile(1,false,false,40);lastBrakkProfile.progression=true;makeBootId();
  Serial.println(sdService().begin()?"RPG | SD=OK | ROOT=/rpg":"RPG | SD=UNAVAILABLE | ROOT=/rpg");
  setBoardOverlay(nullptr);
  static const char* headers[]={"X-RPG-Client","X-RPG-Request"};
  server.collectHeaders(headers,2);
  server.on("/",HTTP_GET,[]{noCache();server.send_P(200,"text/html; charset=utf-8",reinterpret_cast<const char*>(rpgHtml));});
  server.on("/board.css",HTTP_GET,[]{noCache();server.send_P(200,"text/css; charset=utf-8",reinterpret_cast<const char*>(rpgCss));});
  server.on("/board.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgJs));});
  server.on("/session.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgSessionJs));});
  server.on("/combat.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgCombatJs));});
  server.on("/style.css",HTTP_GET,[]{noCache();server.send_P(200,"text/css; charset=utf-8",reinterpret_cast<const char*>(rpgStyleCss));});
  server.on("/room.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgRoomJs));});
  server.on("/ui.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgUiJs));});
  server.on("/assets/brakk-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/brakk-01.webp");});
  server.on("/assets/stone-02.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/stone-02.webp");});
  server.on("/assets/fighting-stick-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/fighting-stick-01.webp");});
  server.on("/assets/caravan-shortbow-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/caravan-shortbow-01.webp");});
  server.on("/assets/healing-potion-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/healing-potion-01.webp");});
  server.on("/assets/sword-strike-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/sword-strike-01.webp");});
  server.on("/assets/faultline-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/faultline-01.webp");});
  server.on("/assets/breach-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/breach-01.webp");});
  server.on("/assets/warrior-breach-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/warrior-breach-01.webp");});
  server.on("/assets/warrior-faultline-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/warrior-faultline-01.webp");});
  server.on("/assets/warrior-armor-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/warrior-armor-01.webp");});
  server.on("/assets/warrior-health-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/warrior-health-01.webp");});
  server.on("/assets/fracture-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/fracture-01.webp");});
  server.on("/assets/upheaval-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/upheaval-01.webp");});
  server.on("/assets/aftershock-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/aftershock-01.webp");});
  server.on("/assets/full-weight-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/full-weight-01.webp");});
  server.on("/assets/impact-guard-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/impact-guard-01.webp");});
  server.on("/assets/sunlance-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/sunlance-01.webp");});
  server.on("/assets/dazzling-light-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/dazzling-light-01.webp");});
  server.on("/assets/dawnweaver-mending-light-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/dawnweaver-mending-light-01.webp");});
  server.on("/assets/dawnweaver-spell-power-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/dawnweaver-spell-power-01.webp");});
  server.on("/assets/dawnweaver-solar-beam-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/dawnweaver-solar-beam-01.webp");});
  server.on("/assets/dawnweaver-dazzling-light-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/dawnweaver-dazzling-light-01.webp");});
  server.on("/assets/breath-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/breath-01.webp");});
  server.on("/assets/push-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/push-01.webp");});
  server.on("/assets/flame-leap-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/flame-leap-01.webp");});
  server.on("/assets/healing-sparks-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/healing-sparks-01.webp");});
  server.on("/assets/veyra-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/veyra-01.webp");});
  server.on("/assets/solar-arcanist-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/solar-arcanist-01.webp");});
  server.on("/assets/cinzel-01.ttf",HTTP_GET,[]{binaryAsset("font/ttf",rpgCinzel,rpgCinzelEnd,true);});
  server.on("/assets/alegreya-regular-01.ttf",HTTP_GET,[]{binaryAsset("font/ttf",rpgAlegreya,rpgAlegreyaEnd,true);});
  server.on("/assets/alegreya-bold-01.ttf",HTTP_GET,[]{binaryAsset("font/ttf",rpgAlegreyaBold,rpgAlegreyaBoldEnd,true);});
  server.on("/assets/font-licenses.txt",HTTP_GET,[]{noCache();server.send_P(200,"text/plain; charset=utf-8",reinterpret_cast<const char*>(rpgFontLicenses));});
  server.on("/client-identity.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgClientJs));});
  server.on("/maintenance",HTTP_GET,[]{noCache();server.send_P(200,"text/html; charset=utf-8",reinterpret_cast<const char*>(rpgMaintenanceHtml));});
  server.on("/maintenance.css",HTTP_GET,[]{noCache();server.send_P(200,"text/css; charset=utf-8",reinterpret_cast<const char*>(rpgMaintenanceCss));});
  server.on("/maintenance.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgMaintenanceJs));});
  sdHttp.registerRoutes();
  server.on("/camera.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgCameraJs));});
  server.on("/pregame.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgPregameJs));});
  server.on("/world-layer.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgWorldJs));});
  server.on("/app.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgAppJs));});
  server.on("/quick-trial.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgQuickJs));});
  server.on("/talents.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgTalentsJs));});
  server.on("/equipment.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgEquipmentJs));});
  server.on("/assets/starter-tunic-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/starter-tunic-01.webp");});
  server.on("/assets/worn-trousers-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/worn-trousers-01.webp");});
  server.on("/assets/simple-shoes-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/simple-shoes-01.webp");});
  server.on("/assets/equipment-figure-02.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/equipment-figure-02.webp");});
  server.on("/assets/inventory-frame-02.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/inventory-frame-02.webp");});
  server.on("/assets/loot-pouch-02.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/loot-pouch-02.webp");});
  server.on("/assets/torn-cloth-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/torn-cloth-01.webp");});
  server.on("/assets/cracked-bone-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/cracked-bone-01.webp");});
  server.on("/assets/broken-buckle-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/broken-buckle-01.webp");});
  server.on("/assets/chipped-figurine-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/chipped-figurine-01.webp");});
  server.on("/assets/raiders-club-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/raiders-club-01.webp");});
  server.on("/assets/patched-vest-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/patched-vest-01.webp");});
  server.on("/assets/leather-wraps-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/leather-wraps-01.webp");});
  server.on("/assets/faded-charm-02.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/faded-charm-02.webp");});
  server.on("/assets/ironbound-club-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/ironbound-club-01.webp");});
  server.on("/assets/reinforced-vest-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/reinforced-vest-01.webp");});
  server.on("/assets/stitched-trousers-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/stitched-trousers-01.webp");});
  server.on("/assets/raider-boots-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/raider-boots-01.webp");});
  server.on("/assets/hardened-bracers-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/hardened-bracers-01.webp");});
  server.on("/assets/etched-charm-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/etched-charm-01.webp");});
  server.on("/assets/splitter-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/splitter-01.webp");});
  server.on("/assets/veterans-vest-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/veterans-vest-01.webp");});
  server.on("/assets/warding-ring-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/warding-ring-01.webp");});
  server.on("/assets/runebound-charm-01.webp",HTTP_GET,[]{sdHttp.serveFile("/rpg/images/runebound-charm-01.webp");});
  server.on("/trial-panel.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgTrialJs));});
  server.on("/trial-panel.css",HTTP_GET,[]{noCache();server.send_P(200,"text/css; charset=utf-8",reinterpret_cast<const char*>(rpgTrialCss));});
  combatHttp.registerRoutes();
  server.on("/api/state",HTTP_GET,sendState);
  server.on("/api/trial/start",HTTP_POST,[]{quickAction(true);});
  server.on("/api/brakk/start",HTTP_POST,[]{brakkAction(false);});
  server.on("/api/dungeon/start",HTTP_POST,startDungeonAction);
  server.on("/api/trial/players",HTTP_POST,quickPlayersAction);
  server.on("/api/sandbox/start",HTTP_POST,startSandboxAction);
  server.on("/api/sandbox/action",HTTP_POST,sandboxAction);
  server.on("/api/dungeon/narration/skip",HTTP_POST,skipDungeonNarrationAction);
  server.on("/api/brakk/restart",HTTP_POST,[]{brakkAction(true);});
  server.on("/api/brakk/new-test",HTTP_POST,[]{brakkAction(true,true);});
  server.on("/api/trial/claim",HTTP_POST,[]{quickAction(false);});
  server.on("/api/session/join",HTTP_POST,joinSession);
  server.on("/api/lobby/action",HTTP_POST,lobbyAction);
  server.on("/api/session/action",HTTP_POST,sessionAction);
  server.on("/api/led-test",HTTP_POST,[]{
    if(trial.locked()) {combatHttp.reply(CombatError::Locked);return;}
    const String value=server.arg("tile");
    char* end=nullptr;
    const long tile=strtol(value.c_str(),&end,10);
    if(value.length()==0 || end==value.c_str() || *end!='\0' || tile<1 || tile>TILE_COUNT) {
      reply(400,"{\"ok\":false,\"error\":\"Choose a hex from 1 to 37.\"}"); return;
    }
    startLedTest(static_cast<uint8_t>(tile),millis());
    reply(200,"{\"ok\":true}");
  });
  server.on("/api/audio/volume",HTTP_POST,[]{
    if(!currentRequest())return;
    if(!requester()&&!(quickMode&&trial.engine().view().phase==CombatPhase::Setup)){reply(403,"{\"ok\":false,\"error\":\"Start or join a game to change board volume.\"}");return;}
    uint32_t ambience=0,effects=0,revision=0;
    if(!unsignedArg("ambience",0,100,ambience)||!unsignedArg("effects",0,100,effects)||!unsignedArg("version",1,UINT32_MAX,revision)){reply(400,"{\"ok\":false,\"error\":\"Choose volume from 0 to 100.\"}");return;}
    if(!setAudioVolumes(ambience,effects,revision)){reply(409,"{\"ok\":false,\"error\":\"Board volume changed. Try again with the current settings.\"}");return;}
    const auto value=audioVolumes();String json="{\"ok\":true,\"ambience\":";json+=String(value.ambience);json+=",\"effects\":";json+=String(value.effects);json+=",\"version\":";json+=String(value.revision);json+="}";noCache();server.send(200,"application/json; charset=utf-8",json);
  });
  server.on("/api/audio-test",HTTP_POST,[]{
    if(!audioTestReady()) {reply(503,"{\"ok\":false,\"error\":\"Sound is unavailable.\"}");return;}
    if(!startAudioTest()) {reply(409,"{\"ok\":false,\"error\":\"The sound test is already busy or could not start.\"}");return;}
    reply(202,"{\"ok\":true}");
  });
  server.onNotFound([]{if(sdHttp.serveFile())return;reply(404,"{\"ok\":false,\"error\":\"Not found.\"}");});
  server.begin();
  Serial.println("RPG | UI=DISCONNECT-01 | HEROES=1-4");
  Serial.print("RPG | Open http://"); Serial.println(WiFi.softAPIP());
  return true;
}
void updatePhoneService() {
  updateDungeonNarration();
  copyBoard(sessionBoard);game.observe(sessionBoard);trial.update(game,sessionBoard,millis());
  updateDungeonNarration();
  combatFeedback(trial.engine(),trial.enemySightings(),trial.enemyCount(),combatOverlay);
  minionPlacementFeedback(trial,combatOverlay);
  dungeonFeedback(trial,combatOverlay);
  if(trial.sandbox().active){for(int tile=0;tile<TILE_COUNT;++tile)if(!combatOverlay.tiles[tile].active){auto& ring=combatOverlay.tiles[tile];ring.active=true;ring.red=3;ring.green=10;ring.blue=13;}guardianTelegraphFeedback(trial.engine(),combatOverlay,millis());hiveFeedback(trial.engine(),combatOverlay,millis());}
  const auto& run=trial.minions();const auto& live=trial.engine().view();
  if(run.stage!=MinionStage::Inactive&&run.stage!=MinionStage::Complete&&run.stage!=MinionStage::Defeat&&
     live.block==CombatBlock::None&&!live.pending.active()&&!live.skills.motion.actor&&
     live.skills.run.phase==SkillPhase::None&&live.skills.intent.step==BossStep::None&&!live.skills.talents.shockActor&&!trial.engine().rangeView().actor&&
     (!live.skills.effect.sequence||uint32_t(trial.engine().now()-live.skills.effect.started)>=900)){
    for(int tile=0;tile<TILE_COUNT;++tile)if((run.drops[tile]||trial.groundLoot().hasItems(tile))&&run.pendingCorpse!=tile&&
       trial.engine().certainTile(tile)&&sessionBoard[tile].match.kind==MatchKind::Empty&&
       !(run.stage==MinionStage::Place&&run.tile==tile)){
      auto& ring=combatOverlay.tiles[tile];ring.active=true;ring.individual=false;ring.facing=-1;
      ring.red=10;ring.green=170;ring.blue=35;
    }
  }
  setBoardOverlay(&combatOverlay);
  const auto stage=trial.minions().stage;
  const auto& dungeon=trial.dungeon();const auto speech=dungeon.narration().view();
  const bool battle=dungeon.active()&&!trial.engine().dungeonCombat().exploring&&(dungeon.roomIndex()>0||dungeon.narration().played(2))&&!(speech.active&&speech.cue==2);
  updateAmbiencePlayback(trial.brakkEncounter()&&(trial.engine().view().phase==CombatPhase::Playing||stage==MinionStage::Remove||stage==MinionStage::Place||stage==MinionStage::Rest),battle);
  updateAttackAudio();updateSkillAudio();
  sdService().tick(millis());server.handleClient();
}
}

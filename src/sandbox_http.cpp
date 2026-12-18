#include "sandbox_http.h"
namespace rpg {
void appendSandbox(String& json,const CombatTrial& trial,const GameSession& game,JsonFlush flush){
 const auto& run=trial.sandbox();const auto& engine=trial.engine();const auto& s=engine.view();
 const char* stage=!run.active?"inactive":s.phase==CombatPhase::Setup?"place":s.phase==CombatPhase::Lost?"lost":s.sandboxPaused?"paused":"playing";
 json+=",\"sandbox\":{\"version\":1,\"active\":";json+=run.active?"true":"false";json+=",\"stage\":";phoneQuoted(json,stage);
 json+=",\"certain\":";json+=run.certain?"true":"false";json+=",\"ambiguous\":";json+=run.ambiguous?"true":"false";
 json+=",\"canPause\":";json+=engine.canPauseSandbox()?"true":"false";json+=",\"canEdit\":";json+=engine.sandboxEditable()?"true":"false";
 json+=",\"heroes\":";json+=String(run.active?game.heroCount():0);json+=",\"count\":";json+=String(run.count);json+=",\"bound\":";json+=String(run.bound);
 json+=",\"expected\":";const SessionHero* missing=nullptr;
 if(run.active&&s.phase==CombatPhase::Setup)for(uint8_t h=1;h<=game.heroCount();++h)if(game.hero(h)->presence!=HeroPresence::Present){missing=game.hero(h);break;}
 if(missing){const char* names[]={"Brakk","Veyra","Nim","Orren"};json+="{\"name\":";phoneQuoted(json,names[missing->characterId-1]);json+=",\"pattern\":";json+=String(missing->pattern);json+='}';}
 else if(run.active&&s.phase==CombatPhase::Setup&&run.bound<run.count){json+="{\"name\":";phoneQuoted(json,run.profiles[run.bound].name);json+=",\"pattern\":null}";}
 else json+="null";
 json+=",\"charges\":[";bool firstCharge=true;for(const auto& u:s.units)if(u.id&&u.hp&&u.ai==CombatAi::Guardian&&engine.dungeonCombat().mobs[u.id-1].windup){if(!firstCharge)json+=',';firstCharge=false;json+="{\"actor\":";json+=String(u.id);json+=",\"tiles\":[";bool firstTile=true;for(int t=0;t<TILE_COUNT;++t)if(engine.dungeonCombat().mobs[u.id-1].area&(uint64_t(1)<<t)){if(!firstTile)json+=',';firstTile=false;json+=String(t+1);}json+="]}";}json+=']';
 json+=",\"dummies\":[";
 for(uint8_t n=0;n<run.count;++n){if(n)json+=',';json+="{\"actor\":";json+=String(game.heroCount()+n+1);json+=",\"monster\":";json+=String(run.monsters[n]);json+=",\"name\":";phoneQuoted(json,run.profiles[n].name);
  json+=",\"pattern\":";json+=run.patterns[n]?String(run.patterns[n]):String("null");json+=",\"active\":";json+=(s.sandbox?!(s.passiveDummies&(uint16_t(1)<<(game.heroCount()+n))):run.enabled[n])?"true":"false";json+='}';if(flush)flush(json);}
 json+="],\"monsters\":[";
 bool firstMonster=true;for(uint8_t id=1;id<=monsterCount();++id){const auto& mob=*monsterDefinition(id);if(!sandboxMonster(mob))continue;if(!firstMonster)json+=',';firstMonster=false;json+="{\"id\":";json+=String(id);json+=",\"type\":";phoneQuoted(json,mob.type);json+=",\"name\":";phoneQuoted(json,mob.name);json+=",\"portrait\":";if(mob.portrait)phoneQuoted(json,mob.portrait);else json+="null";
  json+=",\"stats\":[";for(int n=0;n<4;++n){if(n)json+=',';const auto& v=mob.partyStats[n];json+="{\"hp\":";json+=String(v.maxHp);json+=",\"damage\":";json+=String(v.damage);json+=",\"armor\":";json+=String(v.armor);json+=",\"ward\":";json+=String(v.ward);json+='}';}json+="]}";if(flush)flush(json);}
 json+="]}";
}
}

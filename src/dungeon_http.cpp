#include "dungeon_http.h"
#include "phone_http.h"
namespace rpg {
namespace {
void tiles(String& json,uint64_t mask){json+='[';bool first=true;for(int tile=0;tile<TILE_COUNT;++tile)if(mask&(uint64_t(1)<<tile)){if(!first)json+=',';first=false;json+=String(tile+1);}json+=']';}
}
void appendDungeon(String& json,const CombatTrial& trial,uint8_t actor){
 const auto& run=trial.dungeon();if(!run.active())return;const auto& engine=trial.engine();const auto& room=run.definition();const auto& state=engine.view();const auto stage=run.stage();
 const char* text=stage==DungeonStage::Clear?"clear":stage==DungeonStage::Place?"place":stage==DungeonStage::Complete?"complete":stage==DungeonStage::Defeat?"defeat":engine.dungeonCombat().exploring?"explore":"combat";
 json+=",\"dungeon\":{\"version\":1,\"stage\":";phoneQuoted(json,text);json+=",\"room\":";json+=String(run.roomIndex()+1);json+=",\"rooms\":2,\"name\":";phoneQuoted(json,room.name);
 json+=",\"viewActor\":";json+=String(actor);json+=",\"heroes\":";json+=String(state.partySize?state.partySize:state.phase==CombatPhase::Setup?trial.enemyId(0)-1:0);
 json+=",\"certain\":";json+=run.sensorsReady()?"true":"false";json+=",\"busy\":";json+=(stage==DungeonStage::Clear||stage==DungeonStage::Place||engine.dungeonCombat().paused)?"true":"false";
 json+=",\"exploring\":";json+=engine.dungeonCombat().exploring&&state.phase==CombatPhase::Playing?"true":"false";json+=",\"queued\":";json+=String(run.queued());
 json+=",\"canLeave\":";json+=run.canLeave(engine)?"true":"false";json+=",\"canInvestigate\":";json+=run.canInvestigate(engine,actor)?"true":"false";json+=",\"cartClaimed\":";json+=run.cartClaimed()?"true":"false";
 json+=",\"errors\":";tiles(json,run.errors());json+=",\"floor\":";tiles(json,room.floor);json+=",\"obstacles\":";tiles(json,room.blocked);json+=",\"gather\":";tiles(json,room.gather);json+=",\"exit\":";json+=String(room.exit+1);
 json+=",\"expected\":";const auto placement=run.placement();if(!placement.active())json+="null";
 else{json+="{\"actor\":";json+=String(placement.actor);json+=",\"name\":";phoneQuoted(json,placement.name);json+=",\"pattern\":";json+=String(placement.pattern);json+=",\"tile\":";json+=String(placement.tile+1);json+=",\"facing\":";json+=placement.facing<0?String("null"):String(placement.facing);json+=",\"hero\":";json+=placement.hero?"true":"false";json+=",\"arrival\":";json+=placement.arrival?"true":"false";json+='}';}
 json+=",\"charges\":[";bool first=true;for(const auto& unit:state.units)if(unit.id&&unit.hp&&unit.ai==CombatAi::Guardian){const auto& charge=engine.dungeonCombat().mobs[unit.id-1];if(!charge.windup)continue;if(!first)json+=',';first=false;json+="{\"actor\":";json+=String(unit.id);json+=",\"tiles\":";tiles(json,charge.area);json+='}';}json+="]}";
}
}

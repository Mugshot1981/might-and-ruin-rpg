#include "dungeon_http.h"
#include "phone_http.h"
namespace rpg {
namespace {
void tiles(String& json,uint64_t mask){json+='[';bool first=true;for(int tile=0;tile<TILE_COUNT;++tile)if(mask&(uint64_t(1)<<tile)){if(!first)json+=',';first=false;json+=String(tile+1);}json+=']';}
}
void appendDungeon(String& json,const CombatTrial& trial,uint8_t actor,uint8_t controller){
 const auto& run=trial.dungeon();if(!run.active())return;const auto& engine=trial.engine();const auto& room=run.definition();const auto& state=engine.view();const auto stage=run.stage();
 const char* text=stage==DungeonStage::Clear?"clear":stage==DungeonStage::Place?"place":stage==DungeonStage::Complete?"complete":stage==DungeonStage::Defeat?"defeat":engine.dungeonCombat().exploring?"explore":"combat";
 json+=",\"dungeon\":{\"version\":5,\"stage\":";phoneQuoted(json,text);json+=",\"room\":";json+=String(run.roomIndex()+1);json+=",\"rooms\":2,\"name\":";phoneQuoted(json,room.name);
 json+=",\"viewActor\":";json+=String(actor);json+=",\"heroes\":";json+=String(state.partySize?state.partySize:state.phase==CombatPhase::Setup?trial.enemyId(0)-1:0);
 json+=",\"certain\":";json+=run.sensorsReady()?"true":"false";json+=",\"busy\":";json+=(stage==DungeonStage::Clear||stage==DungeonStage::Place||engine.dungeonCombat().paused||run.interaction().active()||run.narration().view().active)?"true":"false";
 json+=",\"exploring\":";json+=engine.dungeonCombat().exploring&&state.phase==CombatPhase::Playing?"true":"false";json+=",\"queued\":";json+=String(run.queued());
 json+=",\"canLeave\":";json+=run.canLeave(engine)?"true":"false";json+=",\"canInvestigate\":";json+=run.canInvestigate(engine,actor)?"true":"false";json+=",\"cartClaimed\":";json+=run.cartClaimed()?"true":"false";
 json+=",\"errors\":";tiles(json,run.errors());json+=",\"floor\":";tiles(json,room.floor);json+=",\"obstacles\":";tiles(json,room.blocked);json+=",\"gather\":";tiles(json,room.gather);json+=",\"exit\":";json+=String(room.exit+1);
 json+=",\"expected\":";const auto placement=run.placement();if(!placement.active())json+="null";
 else{json+="{\"actor\":";json+=String(placement.actor);json+=",\"name\":";phoneQuoted(json,placement.name);json+=",\"pattern\":";json+=String(placement.pattern);json+=",\"tile\":";json+=String(placement.tile+1);json+=",\"facing\":";json+=placement.facing<0?String("null"):String(placement.facing);json+=",\"hero\":";json+=placement.hero?"true":"false";json+=",\"arrival\":";json+=placement.arrival?"true":"false";json+='}';}
 const auto question=run.interaction();json+=",\"interaction\":";
 if(!question.active())json+="null";
 else{json+="{\"id\":";json+=String(question.id);json+=",\"kind\":";phoneQuoted(json,question.kind==DungeonInteractionKind::Door?"door":question.kind==DungeonInteractionKind::Cart?"cart":question.kind==DungeonInteractionKind::TableA?"table-a":question.kind==DungeonInteractionKind::TableB?"table-b":"notice");json+=",\"title\":";phoneQuoted(json,run.interactionTitle());json+=",\"text\":";phoneQuoted(json,run.interactionText());json+=",\"single\":";json+=(question.kind==DungeonInteractionKind::RoomIntro||question.kind==DungeonInteractionKind::Clue||question.kind==DungeonInteractionKind::Feedback)?"true":"false";json+=",\"actor\":";json+=String(question.actor);json+=",\"canRespond\":";json+=run.canRespond(engine,controller)?"true":"false";json+='}';}
 json+=",\"foodSequence\":";json+=String(run.foodSequence());json+=",\"lastFood\":";json+=String(run.lastFood());
 json+=",\"tableFood\":";json+=String(run.tableFood());json+=",\"lostFood\":";json+=String(run.lostFood());json+=",\"rope\":";json+=run.rope()?"true":"false";
 json+=",\"foodDrops\":[";bool firstFood=true;for(int tile=0;tile<TILE_COUNT;++tile)if(run.foodAt(tile)){if(!firstFood)json+=',';firstFood=false;json+="{\"tile\":";json+=String(tile+1);json+=",\"count\":";json+=String(run.foodAt(tile));json+='}';}json+=']';
 json+=",\"couriers\":[";bool firstCourier=true;for(const auto& u:state.units)if(u.id&&u.ai==CombatAi::Worker&&run.roomIndex()){if(!firstCourier)json+=',';firstCourier=false;json+="{\"actor\":";json+=String(u.id);json+=",\"food\":";json+=String(run.carriedFood(u.id));json+=",\"escaped\":";json+=run.escaped(u.id)?"true":"false";json+='}';}json+=']';
 const auto speech=run.narration().view();json+=",\"food\":";json+=String(run.food());json+=",\"foodGoal\":10,\"narration\":";
 if(!speech.active)json+="null";
 else{json+="{\"id\":";json+=String(speech.serial);json+=",\"cue\":";json+=String(speech.cue);json+=",\"elapsed\":";json+=String(speech.elapsed);json+=",\"duration\":";json+=String(speech.duration);json+=",\"text\":";phoneQuoted(json,dungeonNarrationText(speech.cue));json+='}';}
 json+=",\"charges\":[";bool first=true;for(const auto& unit:state.units)if(unit.id&&unit.hp&&unit.ai==CombatAi::Guardian){const auto& charge=engine.dungeonCombat().mobs[unit.id-1];if(!charge.windup)continue;if(!first)json+=',';first=false;json+="{\"actor\":";json+=String(unit.id);json+=",\"tiles\":";tiles(json,charge.area);json+='}';}json+="]}";
}
}

#include "dungeon_feedback.h"
#include "combat_feedback.h"
namespace rpg {
namespace {
const int faceLed[6]={0,5,4,3,2,1};
void solid(BoardOverlay& out,int tile,uint8_t red,uint8_t green,uint8_t blue){if(tile<0||tile>=TILE_COUNT)return;auto& ring=out.tiles[tile];ring=BoardPixelHint();ring.active=true;ring.red=red;ring.green=green;ring.blue=blue;}
void target(BoardOverlay& out,const DungeonPlacement& placement,uint32_t now){
 auto& ring=out.tiles[placement.tile];ring=BoardPixelHint();ring.active=ring.individual=true;
 const int head=(now/140)%6;for(int n=0;n<6;++n){ring.leds[n].red=8;ring.leds[n].green=n==head?150:35;ring.leds[n].blue=n==head?200:65;}
 if(placement.facing>=0&&placement.facing<6){auto& face=ring.leds[faceLed[placement.facing]];face.red=235;face.green=245;face.blue=225;}
}
}
void dungeonFeedback(const CombatTrial& trial,BoardOverlay& overlay){
 const auto& run=trial.dungeon();if(!run.active())return;const auto& engine=trial.engine();const auto& state=engine.view();const auto& room=run.definition();const auto now=run.clock();
 if(run.stage()==DungeonStage::Clear){overlay=BoardOverlay();overlay.hideKnown=true;for(int tile=0;tile<TILE_COUNT;++tile)if(knownPiece(tileObservation(tile)))solid(overlay,tile,now/200%2?170:35,10,5);return;}
 for(int tile=0;tile<TILE_COUNT;++tile)if(!overlay.tiles[tile].active){if(room.blocked&(uint64_t(1)<<tile))solid(overlay,tile,32,15,3);else if(room.walkable&(uint64_t(1)<<tile))solid(overlay,tile,3,10,13);}
 if(!run.sensorsReady())return;
 if(run.errors()){for(int tile=0;tile<TILE_COUNT;++tile)if(run.errors()&(uint64_t(1)<<tile))solid(overlay,tile,now/200%2?170:35,10,5);return;}
 const auto placement=run.placement();if(placement.active()){
  int source=-1,count=0;for(int tile=0;tile<TILE_COUNT;++tile)if(knownPiece(tileObservation(tile))&&tileObservation(tile).match.patternId==placement.pattern){source=tile;++count;}
  if(count==1&&source!=placement.tile){auto& glow=overlay.tiles[source];glow=BoardPixelHint();glow.active=glow.individual=true;for(int led=0;led<6;++led){glow.leds[led].red=5;glow.leds[led].green=led==int(now/140%6)?145:15;glow.leds[led].blue=led==int(now/140%6)?205:25;}}
  target(overlay,placement,now);return;
 }
 if(engine.rangeView().actor)return;
 if(engine.burrowerMotion().actor){hiveFeedback(engine,overlay,now);return;}
 if(state.block!=CombatBlock::None||state.pending.active()||state.skills.motion.actor||state.skills.run.phase!=SkillPhase::None)return;
 if(state.skills.effect.sequence&&uint32_t(now-state.skills.effect.started)<900)return;
 if(static_cast<int32_t>(run.rippleUntil()-now)>0){const uint8_t pulse=uint8_t(now/110%3);for(int tile=0;tile<TILE_COUNT;++tile)if(room.walkable&(uint64_t(1)<<tile))solid(overlay,tile,35+25*pulse,35+20*pulse,5);return;}
 guardianTelegraphFeedback(engine,overlay,now);
 for(int tile=0;tile<TILE_COUNT;++tile)if((run.goldAt(tile)||run.foodAt(tile)||run.ground().hasItems(tile))&&tileObservation(tile).match.kind==MatchKind::Empty)solid(overlay,tile,10,170,35);
 for(const auto& unit:state.units)if(unit.id&&unit.hp&&run.carriedFood(unit.id)){
  auto& glow=overlay.tiles[unit.tile];glow.active=glow.individual=true;const int face=faceLed[unit.facing];for(int n=0;n<6;++n)if(n!=face){glow.leds[n].red=150;glow.leds[n].green=105;glow.leds[n].blue=20;}
 }
 if(engine.dungeonCombat().exploring&&!run.queued())solid(overlay,room.exit,now/260%2?175:95,now/260%2?120:65,18);
 hiveFeedback(engine,overlay,now);
}
}

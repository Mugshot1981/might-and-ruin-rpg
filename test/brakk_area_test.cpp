#include "combat_engine.h"
#include "combat_profile.h"
#include "combat_feedback.h"
#include <cassert>
#include <iostream>
using namespace rpg;
struct AreaTrial {
 TileObservation board[TILE_COUNT];CombatUnit units[COMBAT_MAX_UNITS];CombatEngine engine{trialGeometry()};uint32_t now=0;
 AreaTrial(bool practice=true){
  for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
  auto& h=units[0];h.id=1;h.controller=1;h.pattern=1;h.tile=18;h.facing=combatDirection(trialGeometry(),18,22);h.stats=brakkHeroStats(BrakkProfile(3));h.stats.initiative=100;
  auto& e=units[1];e.id=2;e.pattern=10;e.team=CombatTeam::Enemy;e.ai=CombatAi::Melee;e.tile=22;e.facing=0;e.stats=CombatStats(200,20,0,20,10);
  put(1,18,h.facing);put(10,22,0);assert(engine.start(units,2,123,board,now,CombatRuleset::BrakkTrial,BrakkProfile(3,false,practice,200))==CombatError::Ok);
 }
 void put(int pattern,int tile,int face){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){board[tile].match.kind=MatchKind::Known;board[tile].match.patternId=pattern;board[tile].match.facing=face;}}
 void tick(){engine.observe(board,++now);}
 void begin(){assert(engine.previewSkill(1,1,Skill::Breach,engine.view().revision)==CombatError::Ok);}
};
int main(){
 {AreaTrial t;t.begin();uint8_t moves[TILE_COUNT];t.engine.moves(moves);assert(moves[7]&&"The off-axis T8 is within two steps and must be reachable");
  t.put(1,7,3);t.tick();assert(t.engine.view().units[0].tile==7&&t.engine.view().ap==1&&t.engine.view().skills.fullWeightReady);
 }
 {AreaTrial t;t.board[7].fresh=false;t.tick();t.begin();uint8_t moves[TILE_COUNT];t.engine.moves(moves);assert(!moves[7]);
  t.board[7].fresh=true;t.put(1,7,3);t.tick();assert(t.engine.view().units[0].tile==7&&t.engine.view().ap==1&&"A newly certain highlighted destination must really be legal");
 }
 {AreaTrial t;t.begin();for(int d=0;d<6;++d){int tile=skillStep(trialGeometry(),7,d);if(tile>=0&&tile!=18&&tile!=22)t.board[tile].fresh=false;}
  t.put(1,7,3);t.tick();assert(t.engine.view().ap==2&&t.engine.view().units[0].tile==18&&t.engine.view().block==CombatBlock::Sensors);
  for(auto& b:t.board){b.fresh=true;}t.tick();assert(t.engine.view().units[0].tile==7&&t.engine.view().ap==1);
 }
 {AreaTrial t;const auto revision=t.engine.view().revision;assert(t.engine.previewRange(1,1,Skill::Sword,revision)==CombatError::Ok);auto v=t.engine.rangeView();assert(v.area==(uint64_t(1)<<22)&&v.targets==v.area);
  BoardOverlay preview,ordinary;combatFeedback(t.engine,nullptr,0,preview);assert(preview.tiles[22].leds[0].red>preview.tiles[22].leds[0].blue);
  assert(t.engine.previewRange(1,1,Skill::Breach,revision)==CombatError::Ok);v=t.engine.rangeView();assert(v.area&(uint64_t(1)<<7));assert(!v.targets);combatFeedback(t.engine,nullptr,0,preview);assert(preview.tiles[7].leds[0].blue>preview.tiles[7].leds[0].red);
  assert(t.engine.previewRange(1,1,Skill::None,revision)==CombatError::Ok);combatFeedback(t.engine,nullptr,0,ordinary);assert(!ordinary.tiles[7].active);
  assert(t.engine.previewRange(1,1,Skill::Sword,revision)==CombatError::Ok);assert(t.engine.previewSkill(1,1,Skill::Sword,revision)==CombatError::Ok);assert(!t.engine.rangeView().actor);
 }
 {AreaTrial t;CombatUnit units[COMBAT_MAX_UNITS];for(int i=0;i<COMBAT_MAX_UNITS;++i)units[i]=t.engine.view().units[i];
  auto& ally=units[2];ally.id=3;ally.controller=1;ally.pattern=3;ally.hp=10;ally.tile=11;ally.facing=0;
  t.put(3,11,0);auto map=trialGeometry();map.allowed=(uint64_t(1)<<18)|(uint64_t(1)<<11)|(uint64_t(1)<<7)|(uint64_t(1)<<22);uint8_t costs[TILE_COUNT];
  combatRoutes(map,t.board,units,1,3,costs);assert(costs[7]==2); // Retained ordinary ally traversal.
  combatRoutes(map,t.board,units,1,3,costs,nullptr,true,true);assert(!costs[7]); // Rush treats every piece as an obstacle.
 }
 {AreaTrial t(false);assert(t.engine.previewRange(1,1,Skill::Breach,t.engine.view().revision)==CombatError::Ok);
  assert(t.engine.endTurn(1,1,t.engine.view().revision)==CombatError::Ok);assert(t.engine.view().active==2&&!t.engine.rangeView().actor);
  assert(t.engine.previewRange(1,1,Skill::Breach,t.engine.view().revision)==CombatError::NotActive);
  t.now=700;t.tick();assert(!t.engine.rangeView().actor); // Enemy intent/placement always owns the board.
 }
 {AreaTrial t;t.now=UINT32_MAX-1000;t.tick();assert(t.engine.previewRange(1,1,Skill::Breach,t.engine.view().revision)==CombatError::Ok);assert(t.engine.rangeView().actor==1);
  t.now+=2001;t.tick();assert(!t.engine.rangeView().actor); // Lease expiry across millis wrap.
 }
 std::cout<<"Filled Breach: bent landing, live certainty, no unsafe route, preview colours/close and timing priority passed\n";
}

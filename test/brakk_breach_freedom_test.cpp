#include "combat_engine.h"
#include "combat_profile.h"
#include <cassert>
#include <iostream>
using namespace rpg;
struct RushTrial {
 TileObservation board[TILE_COUNT]; CombatUnit seeds[COMBAT_MAX_UNITS];
 CombatEngine engine{trialGeometry()}; uint32_t now=0;
 RushTrial(int origin=18,int direction=0){
  for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
  auto& h=seeds[0];h.id=1;h.controller=1;h.pattern=1;h.tile=origin;h.facing=direction;
  h.stats=brakkHeroStats(BrakkProfile(3));h.stats.initiative=100;
  auto& e=seeds[1];e.id=2;e.pattern=10;e.team=CombatTeam::Enemy;e.ai=CombatAi::Melee;
  e.tile=skillStep(trialGeometry(),origin,direction);assert(e.tile>=0);e.facing=(direction+3)%6;e.stats=CombatStats(200,20,0,20,10);
  put(1,h.tile,h.facing);put(10,e.tile,e.facing);
  assert(engine.start(seeds,2,123,board,now,CombatRuleset::BrakkTrial,BrakkProfile(3,false,true,200))==CombatError::Ok);
 }
 void put(int pattern,int tile,int face){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){board[tile].match.kind=MatchKind::Known;board[tile].match.patternId=pattern;board[tile].match.facing=face;}}
 void tick(){engine.observe(board,++now);}
 void begin(){assert(engine.previewSkill(1,1,Skill::Breach,engine.view().revision)==CombatError::Ok);}
};
int main(){
 {RushTrial t;t.begin();uint8_t moves[TILE_COUNT];t.engine.moves(moves);
  const int away=skillStep(trialGeometry(),18,3);
  assert(moves[away]&&"Breach must allow rushing away while adjacent to an enemy");
  assert(!moves[t.seeds[1].tile]&&"An occupied hex stops the rush");
  int end=18;for(int n=0;n<3;++n)end=skillStep(trialGeometry(),end,3);
  assert(end>=0&&moves[end]);t.put(1,end,5);t.tick();
  assert(t.engine.view().units[0].tile==end&&t.engine.view().units[0].facing==5);
  assert(t.engine.view().ap==1&&t.engine.view().skills.fullWeightReady);
  assert(t.engine.view().damageSequence==0&&t.engine.view().skills.ready[0][11]==4);
 }
 for(int origin=0;origin<TILE_COUNT;++origin){
  int enemyDirection=0;while(enemyDirection<6&&skillStep(trialGeometry(),origin,enemyDirection)<0)++enemyDirection;
  RushTrial t(origin,enemyDirection);t.begin();uint8_t moves[TILE_COUNT];t.engine.moves(moves);bool expected[TILE_COUNT]={};
  // Independent all-pairs graph oracle: all free destinations within three steps.
  int distance[TILE_COUNT][TILE_COUNT];for(int a=0;a<TILE_COUNT;++a)for(int b=0;b<TILE_COUNT;++b)distance[a][b]=a==b?0:999;
  for(int a=0;a<TILE_COUNT;++a)if(a!=t.seeds[1].tile)for(int d=0;d<6;++d){int b=skillStep(trialGeometry(),a,d);if(b>=0&&b!=t.seeds[1].tile)distance[a][b]=1;}
  for(int k=0;k<TILE_COUNT;++k)for(int a=0;a<TILE_COUNT;++a)for(int b=0;b<TILE_COUNT;++b)if(distance[a][k]+distance[k][b]<distance[a][b])distance[a][b]=distance[a][k]+distance[k][b];
  for(int tile=0;tile<TILE_COUNT;++tile)expected[tile]=tile!=origin&&distance[origin][tile]<=3;
  for(int tile=0;tile<TILE_COUNT;++tile)assert(bool(moves[tile])==expected[tile]);
 }
 {RushTrial t;const int middle=skillStep(trialGeometry(),18,3),end=skillStep(trialGeometry(),middle,3);
  t.begin();t.board[middle].fresh=false;t.put(1,end,3);t.tick();
  assert(t.engine.view().ap==1&&t.engine.view().units[0].tile==end); // A certain bent alternative route remains valid.
  t.board[middle].fresh=true;t.tick();assert(t.engine.view().ap==1&&t.engine.view().units[0].tile==end);
 }
 std::cout<<"Breach freedom: retreat from adjacency, all37 origins/filled radius3, occupied stops, facing and uncertain route passed\n";
}

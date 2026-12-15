#pragma once
#include "combat_engine.h"
#include "combat_profile.h"
#include <cstdlib>
#include <iostream>

inline void require(bool result,const char* why) {
  if(!result) {std::cerr<<why<<'\n';std::exit(1);}
}
struct CombatFixture {
  rpg::TileObservation board[rpg::TILE_COUNT];
  rpg::CombatUnit seeds[rpg::COMBAT_MAX_UNITS];
  rpg::CombatEngine engine;
  uint32_t now=0;
  explicit CombatFixture(uint8_t heroes=2):engine(rpg::trialGeometry()) {
    for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
    const int tiles[]={11,14,15,21};
    for(uint8_t i=0;i<heroes;++i) {
      auto& u=seeds[i];u.id=i+1;u.controller=i+1;u.pattern=i+1;
      u.tile=tiles[i];u.facing=i==0?0:1;u.stats=rpg::trialHeroStats();u.stats.initiative=100-i*20;
      put(u.pattern,u.tile,u.facing);
    }
    auto& e=seeds[4];e.id=5;e.pattern=heroes+1;e.team=rpg::CombatTeam::Enemy;
    e.ai=rpg::CombatAi::Melee;e.tile=18;e.facing=3;e.stats=rpg::mobStats(rpg::goblinWarriorProfile(),heroes);put(e.pattern,e.tile,e.facing);
  }
  void put(uint8_t pattern,int tile,int face) {
    for(auto& t:board)if(t.match.patternId==pattern) {t.match=rpg::PatternMatch();}
    if(tile<0)return;
    auto& t=board[tile];t.match.kind=rpg::MatchKind::Known;t.match.patternId=pattern;t.match.facing=face;
  }
  void start(uint8_t heroes=2) {
    require(engine.start(seeds,heroes+1,123,board,now)==rpg::CombatError::Ok,"A valid configured battle must start");
  }
  void tick(uint32_t elapsed=1) {now+=elapsed;engine.observe(board,now);}
};

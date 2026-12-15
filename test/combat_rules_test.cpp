#include "combat_profile.h"
#include "bord.h"
#include <cstdlib>
#include <iostream>

static void check(bool result,const char* why) {
  if(!result) {std::cerr<<why<<'\n';std::exit(1);}
}
int main() {
  check(rpg::trialHeroStats().maxHp==100,"A vanilla hero must start with 100 HP");
  check(rpg::trialHeroStats().damage==25,"A vanilla hero must deal 25 base damage");
  const uint32_t health[]={15,30,45,60},damage[]={5,10,12,15};
  for(uint8_t n=1;n<=4;++n) {
    const auto stats=rpg::mobStats(rpg::goblinWarriorProfile(),n);
    check(stats.maxHp==health[n-1] && stats.damage==damage[n-1] && stats.initiative==0,
          "Goblin scaling must depend on participating heroes");
  }
  check(rpg::mobStats(rpg::goblinWarriorProfile(),0).maxHp==0 && rpg::mobStats(rpg::goblinWarriorProfile(),5).maxHp==0,
        "Unsupported party sizes must not silently get a valid profile");
  using namespace rpg;
  check(modifiedDamage(25,Defense::Protected)==20,"Protected must reduce 25 damage to 20");
  check(modifiedDamage(25,Defense::Normal)==25 && modifiedDamage(25,Defense::Vulnerable)==30,
        "Normal and Vulnerable must apply their exact percentage");
  check(modifiedDamage(2,Defense::Protected)==2 && modifiedDamage(3,Defense::Vulnerable)==4,
        "The actual damage must be rounded, rather than only its display");
  check(modifiedDamage(1,Defense::Protected)==1 && modifiedDamage(0,Defense::Normal)==0,
        "Positive damage has a floor of one; zero remains zero");
  check(modifiedDamage(UINT32_MAX,Defense::Vulnerable)==UINT32_MAX,"Large damage must not wrap");
  const auto map=trialGeometry();
  check(combatDirection(map,18,25)==0 && combatDirection(map,18,11)==3,"Canonical directions must be preserved");
  check(facesTile(map,18,0,25) && facesTile(map,18,0,22) && facesTile(map,18,0,21),
        "The three front neighbors are attackable");
  check(!facesTile(map,18,0,11) && !facesTile(map,18,0,32),"Rear and distant targets are not melee attacks");
  check(facingDefense(map,25,3,18)==Defense::Normal && facingDefense(map,25,0,18)==Defense::Vulnerable,
        "Defender facing determines Normal versus Vulnerable");
  TileObservation board[TILE_COUNT];
  for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
  CombatUnit units[COMBAT_MAX_UNITS];
  units[0].id=1;units[0].controller=1;units[0].pattern=1;units[0].tile=18;units[0].facing=0;units[0].hp=100;
  units[1].id=2;units[1].controller=2;units[1].pattern=2;units[1].tile=25;units[1].facing=0;units[1].hp=100;
  units[4].id=5;units[4].team=CombatTeam::Enemy;units[4].pattern=3;units[4].tile=11;units[4].facing=0;units[4].hp=60;
  for(const auto& u:units)if(u.id) {board[u.tile].match.kind=MatchKind::Known;board[u.tile].match.patternId=u.pattern;board[u.tile].match.facing=u.facing;}
  uint8_t costs[TILE_COUNT]={};combatRoutes(map,board,units,1,2,costs);
  check(costs[25]==0 && costs[32]==2,"Heroes on different phones are allies: pass through, never end on ally");
  check(costs[11]==0 && costs[4]==0,"An enemy blocks both its tile and the route through it");
  check(costs[22]==1,"Adjacency to an enemy must not pin the mover");
  board[32].fresh=false;combatRoutes(map,board,units,1,2,costs);
  check(costs[32]==0,"Offline tiles cannot be a movement destination");
  std::cout<<"Combat rule checks passed\n";
}

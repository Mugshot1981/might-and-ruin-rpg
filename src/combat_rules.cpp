#include "combat_rules.h"
#include <algorithm>
#include <cstdlib>
namespace rpg {
namespace {bool valid(int t) {return t>=0 && t<TILE_COUNT;}}
uint64_t combatLine(const CombatGeometry& g,int from,int to,uint8_t range){
  if(!g.x||!g.y||!valid(from)||!valid(to))return 0;
  const int distance=combatDistance(g,from,to);if(distance<1||distance>range)return 0;uint64_t route=0;
  for(int step=0;step<=distance;++step){
    const int x=g.x[from]*(distance-step)+g.x[to]*step,y=g.y[from]*(distance-step)+g.y[to]*step;int best=2147483647;uint64_t nearest=0;
    for(int t=0;t<TILE_COUNT;++t){const int dx=g.x[t]*distance-x,dy=g.y[t]*distance-y,error=3*dx*dx+dy*dy;if(error<best){best=error;nearest=0;}if(error==best)nearest|=uint64_t(1)<<t;}
    if(nearest&~g.allowed)return 0;
    route|=nearest;
  }
  return route;
}
bool usableTile(const TileObservation& t) {
  return t.fresh && t.calibrationReady && t.observed && !t.settling &&
    (t.match.kind==MatchKind::Empty || (t.match.kind==MatchKind::Known &&
      t.match.patternId>=1 && t.match.patternId<=PATTERN_COUNT && t.match.facing>=0 && t.match.facing<6));
}
int combatDirection(const CombatGeometry& g,int from,int to) {
  if(!valid(from) || !valid(to) || !g.x || !g.y || !g.dx || !g.dy) return -1;
  for(int d=0;d<6;++d)
    if(g.x[to]-g.x[from]==g.dx[d] && g.y[to]-g.y[from]==g.dy[d]) return d;
  return -1;
}
int combatDistance(const CombatGeometry& g,int from,int to) {
  if(!valid(from) || !valid(to) || !g.x || !g.y) return 1000;
  const int q=g.x[to]-g.x[from],r=(g.y[to]-g.y[from]-q)/2;
  return (std::abs(q)+std::abs(r)+std::abs(q+r))/2;
}
bool facesTile(const CombatGeometry& g,int from,int facing,int to) {
  const int direction=combatDirection(g,from,to);
  if(direction<0 || facing<0 || facing>=6) return false;
  const int delta=(direction-facing+6)%6;
  return delta==0 || delta==1 || delta==5;
}
Defense facingDefense(const CombatGeometry& g,int defender,int facing,int attacker) {
  return facesTile(g,defender,facing,attacker) ? Defense::Normal : Defense::Vulnerable;
}
uint32_t modifiedDamage(uint32_t base,Defense defense) {
  if(!base) return 0;
  const uint32_t percent=defense==Defense::Protected ? 80 : defense==Defense::Vulnerable ? 120 : 100;
  const uint64_t value=(uint64_t(base)*percent+50)/100;
  return uint32_t(std::min<uint64_t>(UINT32_MAX,std::max<uint64_t>(1,value)));
}
void combatRoutes(const CombatGeometry& g,const TileObservation* board,const CombatUnit* units,
                  uint8_t actor,uint8_t limit,uint8_t costs[TILE_COUNT],int8_t predecessors[TILE_COUNT],bool requireFresh,bool blockAllies) {
  for(uint8_t i=0;i<TILE_COUNT;++i) costs[i]=0;
  if(predecessors)for(uint8_t i=0;i<TILE_COUNT;++i)predecessors[i]=-1;
  if(!board || !units || !g.neighbors || !g.neighborCount || actor<1 || actor>COMBAT_MAX_UNITS) return;
  const CombatUnit& mover=units[actor-1];
  if(!mover.id || !mover.hp || !valid(mover.tile) || (requireFresh && !usableTile(board[mover.tile]))) return;
  uint8_t distance[TILE_COUNT],queue[TILE_COUNT];
  for(auto& d:distance)d=255;
  uint8_t head=0,tail=0;queue[tail++]=mover.tile;distance[mover.tile]=0;
  while(head<tail) {
    const uint8_t from=queue[head++];
    if(distance[from]>=limit) continue;
    for(uint8_t n=0;n<g.neighborCount[from] && n<6;++n) {
      const int to=int(g.neighbors[from][n])-1;
      if(!valid(to) || !(g.allowed&(uint64_t(1)<<to)) || distance[to]!=255 || (requireFresh && !usableTile(board[to]))) continue;
      const CombatUnit* occupant=nullptr;
      for(uint8_t u=0;u<COMBAT_MAX_UNITS;++u)
        if(units[u].id && units[u].hp && units[u].tile==to) occupant=&units[u];
      if(occupant && (blockAllies || occupant->team!=mover.team || (requireFresh && (board[to].match.kind!=MatchKind::Known ||
                      board[to].match.patternId!=occupant->pattern)))) continue;
      if(requireFresh && !occupant && board[to].match.kind!=MatchKind::Empty && board[to].match.patternId!=mover.pattern) continue;
      distance[to]=distance[from]+1;
      if(predecessors)predecessors[to]=from;
      if(!occupant && to!=mover.tile) costs[to]=distance[to];
      queue[tail++]=uint8_t(to);
    }
  }
}
}

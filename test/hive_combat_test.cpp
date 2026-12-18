#include "combat_fixture.h"
#include "combat_trial.h"
#include "brakk_rules.h"
#include "bow_attack.h"
#include <cassert>
using namespace rpg;
struct HiveBattle {
 TileObservation board[TILE_COUNT];CombatEngine engine;uint32_t now=1000;int home=-1,source=-1;uint8_t heroes;
 HiveBattle(uint8_t party=1,bool guardian=false,bool sandbox=true):engine(dungeonGeometry(dungeonRoom(1))),heroes(party){
  for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
  const auto& g=engine.geometry();for(int a=0;a<TILE_COUNT&&home<0;++a){if(g.allowed&(uint64_t(1)<<a)){for(int b=0;b<TILE_COUNT;++b){if((g.allowed&(uint64_t(1)<<b))&&skillDistance(g,a,b)==2&&combatLine(g,a,b,3)){home=a;source=b;break;}}}}assert(home>=0);
  CombatUnit seeds[COMBAT_MAX_UNITS];for(uint8_t n=0;n<heroes;++n){auto& h=seeds[n];h.id=n+1;h.controller=1;h.characterId=n+1;h.pattern=n?3:1;h.tile=home;if(n){int distance=-1;for(int t=0;t<TILE_COUNT;++t)if((g.allowed&(uint64_t(1)<<t))&&t!=home&&t!=source&&skillDistance(g,source,t)>distance){h.tile=t;distance=skillDistance(g,source,t);}}h.facing=skillDirection(g,h.tile,source);h.stats=CombatStats(80,20);put(h.pattern,h.tile,h.facing);}
  auto& v=seeds[heroes];v.id=heroes+1;v.pattern=12;v.team=CombatTeam::Enemy;v.ai=monsterDefinition(8)->ai;v.stats=mobStats(*monsterDefinition(8),heroes);v.tile=source;v.facing=skillDirection(g,source,home);put(12,v.tile,v.facing);
  if(guardian){auto& u=seeds[heroes+1];u.id=heroes+2;u.pattern=4;u.team=CombatTeam::Enemy;u.ai=CombatAi::Guardian;u.stats=mobStats(*monsterDefinition(6),heroes);for(int d=0;d<6;++d){int t=skillStep(g,home,d);if(t>=0&&t!=source&&!(combatLine(g,source,home,3)&(uint64_t(1)<<t))&&combatLine(g,source,t,3)&&!(combatLine(g,source,t,3)&(uint64_t(1)<<home))){u.tile=t;break;}}assert(u.tile>=0);u.facing=skillDirection(g,u.tile,home);put(4,u.tile,u.facing);seeds[0].facing=skillDirection(g,home,u.tile);put(1,home,seeds[0].facing);}
  assert(engine.startDungeonRoom(g,seeds,heroes+1+guardian,123,board,now,nullptr,true)==CombatError::Ok);if(sandbox){engine.configureSandbox(guardian?uint16_t(1)<<(heroes+1):0);assert(engine.pauseSandbox(false,engine.view().revision)==CombatError::Ok);}else engine.beginDungeonCombat(1,false);
 }
 void put(int pattern,int tile,int face){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){auto& p=board[tile].match;p.kind=MatchKind::Known;p.patternId=pattern;p.facing=face;}}
 void tick(uint32_t elapsed=700){now+=elapsed;engine.observe(board,now);}
 void round(){assert(engine.endTurn(1,1,engine.view().revision)==CombatError::Ok);for(int n=0;n<60;++n){const auto& s=engine.view();if(s.phase!=CombatPhase::Playing||s.block==CombatBlock::Remove||(s.active==1&&s.units[0].hp))return;if(s.pending.active()){const auto p=s.pending;put(s.units[p.actor-1].pattern,p.to,p.facing);tick(1);}else if(s.units[s.active-1].team==CombatTeam::Party){assert(engine.endTurn(1,s.active,s.revision)==CombatError::Ok);}else tick();}assert(false);}
};
int main(){
 // This must use the exact same turns, terrain, magic damage and pool timing in both contexts.
 {HiveBattle dungeon(1,false,false),sandbox;for(int n=0;n<5;++n){dungeon.round();sandbox.round();assert(dungeon.engine.view().units[0].hp==sandbox.engine.view().units[0].hp);assert(dungeon.engine.view().ap==sandbox.engine.view().ap);assert(dungeon.engine.hive().pools[1].area==sandbox.engine.hive().pools[1].area);for(const auto& pool:sandbox.engine.hive().pools)assert(!(pool.area&~sandbox.engine.geometry().allowed));}}
 // Stale readings hold the announced pool rather than charging damage against uncertain positions.
 {HiveBattle b;b.round();auto& s=b.engine.view();assert(b.engine.dungeonCombat().mobs[1].windup);b.board[b.home].fresh=false;assert(b.engine.endTurn(1,1,s.revision)==CombatError::Ok);b.tick();assert(b.engine.view().units[0].hp==80&&!b.engine.hive().pools[1].owner);b.board[b.home].fresh=true;for(int n=0;n<5&&b.engine.view().active!=1;++n)b.tick();assert(b.engine.view().units[0].hp==76);}
 // Poison may down the active hero; removing that piece must allow the living partner to continue.
 {HiveBattle b(2);b.round();const_cast<CombatState&>(b.engine.view()).units[0].hp=3;b.round();assert(b.engine.view().phase==CombatPhase::Playing&&b.engine.view().block==CombatBlock::Remove);b.put(1,-1,0);b.tick(1);assert(b.engine.view().active==2&&b.engine.view().units[1].hp>0);}
 // The final hero can die on a poison turn without accessing actor zero or continuing combat.
 {HiveBattle b;b.round();const_cast<CombatState&>(b.engine.view()).units[0].hp=3;b.round();assert(b.engine.view().phase==CombatPhase::Lost&&b.engine.view().active==0);}
 // Venom Spit is a direct magic hit: Ward and Impact Guard apply; poison is separate.
 {HiveBattle b;b.round();b.round();b.tick(1100);auto& s=const_cast<CombatState&>(b.engine.view());s.units[0].stats.ward=25;s.skills.talents.guards[0]=true;const auto before=s.units[0].hp;b.round();assert(before-b.engine.view().units[0].hp==10);}
 // The real caster selects an ally and applies a temporary +20% buff; ordinary melee uses it.
 {HiveBattle b(1,true);auto& runtime=const_cast<DungeonCombatState&>(b.engine.dungeonCombat());runtime.mobs[2].ready=100;b.round();b.round();b.tick(1100);assert(b.engine.pauseSandbox(true,b.engine.view().revision)==CombatError::Ok);assert(b.engine.setSandboxDummy(3,true,b.engine.view().revision)==CombatError::Ok);assert(b.engine.pauseSandbox(false,b.engine.view().revision)==CombatError::Ok);assert(b.engine.endTurn(1,1,b.engine.view().revision)==CombatError::Ok);
  for(int n=0;n<15&&!(b.engine.view().active==3&&b.engine.view().skills.intent.step==BossStep::Cast);++n){b.tick();}assert(b.engine.view().active==3&&b.engine.hive().buffs[2].turns==2&&b.engine.hive().buffs[2].source==2);const auto hp=b.engine.view().units[0].hp;for(int n=0;n<3&&b.engine.view().units[0].hp==hp;++n){b.tick();}if(hp-b.engine.view().units[0].hp!=17)std::cerr<<"frenzy hit before="<<hp<<" after="<<b.engine.view().units[0].hp<<" buff="<<int(b.engine.hive().buffs[2].turns)<<" power="<<b.engine.attackDamage(3,1)<<"\n";assert(hp-b.engine.view().units[0].hp==17);
 }
 std::cout<<"Hive core: exact Dungeon/Sandbox Venomweaver parity, masked pool, sensor wait, poison down/defeat and actual allied frenzy melee damage passed\n";
}

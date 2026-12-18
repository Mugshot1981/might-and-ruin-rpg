#include "combat_fixture.h"
#include "combat_trial.h"
#include "brakk_rules.h"
#include <cassert>
using namespace rpg;
struct BurrowBattle {
 TileObservation board[TILE_COUNT];CombatEngine engine;uint32_t now=1000;int home=18,hole=19;
 BurrowBattle(bool sandbox=true,CombatGeometry map=trialGeometry()):engine(map){
  if(!(map.allowed&(uint64_t(1)<<home))){for(int t=0;t<TILE_COUNT;++t)if(map.allowed&(uint64_t(1)<<t)){home=t;break;}}
  hole=-1;for(int d=0;d<6;++d){int t=skillStep(map,home,d);if(t>=0){hole=t;break;}}assert(hole>=0);
  for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
  CombatUnit seeds[COMBAT_MAX_UNITS];auto& h=seeds[0];h.id=h.controller=h.characterId=h.pattern=1;h.tile=home;h.facing=skillDirection(map,home,hole);h.stats=CombatStats(80,20);put(1,home,h.facing);
  auto& m=seeds[1];m.id=2;m.pattern=12;m.team=CombatTeam::Enemy;m.ai=monsterDefinition(7)->ai;m.stats=mobStats(*monsterDefinition(7),1);m.tile=hole;m.facing=skillDirection(map,hole,home);put(12,hole,m.facing);
  assert(engine.startDungeonRoom(engine.geometry(),seeds,2,123,board,now,nullptr,true)==CombatError::Ok);if(sandbox){engine.configureSandbox(0);assert(engine.pauseSandbox(false,engine.view().revision)==CombatError::Ok);}else engine.beginDungeonCombat(1,false);
 }
 void put(int pattern,int tile,int face=0){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){auto& p=board[tile].match;p.kind=MatchKind::Known;p.patternId=pattern;p.facing=face;}}
 void tick(uint32_t dt=700){now+=dt;engine.observe(board,now);}
 void end(){assert(engine.endTurn(1,1,engine.view().revision)==CombatError::Ok);}
 void toHero(){for(int n=0;n<40&&engine.view().active!=1;++n){const auto& p=engine.view().pending;if(p.active())put(engine.view().units[p.actor-1].pattern,p.to,p.facing);tick();}assert(engine.view().active==1);}
};
int main(){
 for(bool sandbox:{false,true}){
  BurrowBattle b(sandbox);auto& e=b.engine;b.end();b.toHero();assert(e.view().units[0].hp==62);b.hole=e.view().units[1].tile;
  b.end();b.tick();assert(e.burrowerMotion().kind==BurrowMotionKind::Lift&&!e.view().units[1].submerged);
  // Uncertain removal cannot start the underground state.
  b.put(12,-1);b.board[0].fresh=false;b.tick();assert(!e.view().units[1].submerged&&e.view().block==CombatBlock::Sensors);b.board[0].fresh=true;b.tick();assert(e.view().active==1&&e.view().units[1].submerged&&e.view().units[1].hp==40);
  assert(e.attackDamage(1,2)==0);assert(e.previewSkill(1,1,Skill::Sword,e.view().revision)==CombatError::NoAttack);
  // The vacated hex is real free floor and accepts the hero's ordinary physical move.
  b.put(1,b.hole,4);b.tick(1);assert(e.view().units[0].tile==b.hole&&e.view().ap==1);b.end();b.toHero();assert(e.hive().burrowers[1].stage==BurrowStage::Warning);
  const auto warning=e.hive().burrowers[1];assert(warning.exit>=0&&(e.geometry().allowed&(uint64_t(1)<<warning.exit)));
  // Neither elapsed real time nor an unexpected returned foot advances the warning.
  const auto hp=e.view().units[0].hp;b.tick(60000);assert(e.view().units[0].hp==hp);b.put(12,warning.exit,warning.facing);b.tick(1);assert(e.view().units[1].submerged&&e.burrowerMotion().kind==BurrowMotionKind::Remove);b.put(12,-1);b.tick(1);
  b.end();b.tick();assert(e.burrowerMotion().kind==BurrowMotionKind::Place);
  b.put(12,warning.exit,(warning.facing+1)%6);b.tick(1);assert(e.view().units[1].submerged&&e.view().units[0].hp==hp);
  b.put(12,warning.exit,warning.facing);b.tick(1);assert(!e.view().units[1].submerged);b.toHero();assert(hp-e.view().units[0].hp==24); //26power versus10Armor
 }
 // An actual Faultline/Aftershock build cannot damage or mark the unit after it has burrowed.
 {BurrowBattle b;auto& e=b.engine;assert(e.setSandboxLevel(1,1,6,e.view().revision)==CombatError::Ok);for(int id:{7,4,8})assert(e.learnTalent(1,1,id,e.view().revision)==CombatError::Ok);b.end();b.toHero();assert(e.previewSkill(1,1,Skill::Faultline,e.view().revision)==CombatError::Ok);const auto at=e.view().skills.run.starts+600;b.now=at;assert(e.hitSkill(1,1,e.view().revision,at,at)==CombatError::Ok);const auto hp=e.view().units[1].hp,sequence=e.view().damageSequence;b.end();b.tick();b.put(12,-1);b.tick(1);b.tick(1000);assert(e.view().units[1].submerged&&e.view().units[1].hp==hp&&e.view().damageSequence==sequence);assert(!e.dawnArea(1,Skill::Sunlance,true));assert(e.giveSandboxItem(1,1,23,e.view().revision)==CombatError::Ok);assert(e.changeEquipment(1,1,1,true,e.view().revision)==CombatError::Ok);assert(!e.bowTargets(1));}
 // Moving off the fixed victim hex avoids the tunnel hit, with no tracking damage.
 {BurrowBattle b;auto& e=b.engine;b.end();b.toHero();b.end();b.tick();b.put(12,-1);b.tick(1);b.end();b.toHero();const auto w=e.hive().burrowers[1];int safe=-1;for(int d=0;d<6;++d){int t=skillStep(e.geometry(),b.home,d);if(t>=0&&t!=w.exit){safe=t;break;}}assert(safe>=0);b.put(1,safe,1);b.tick(1);const auto hp=e.view().units[0].hp;b.end();b.tick();b.put(12,w.exit,w.facing);b.tick(1);b.toHero();assert(e.view().units[0].hp==hp);}
 // An occupied emergence hex postpones the strike; no piece may overlap or teleport.
 {BurrowBattle b;auto& e=b.engine;b.end();b.toHero();b.end();b.tick();b.put(12,-1);b.tick(1);b.end();b.toHero();const auto w=e.hive().burrowers[1];b.put(1,w.exit,1);b.tick(1);b.end();b.toHero();assert(e.view().units[1].submerged&&e.hive().burrowers[1].stage==BurrowStage::Underground);}
 // The same pursuit/warning stays inside actual Dungeon room floor and outside table/cart hexes.
 {BurrowBattle b(false,dungeonGeometry(dungeonRoom(1)));auto& e=b.engine;b.end();b.toHero();b.end();b.tick();b.put(12,-1);b.tick(1);b.end();b.toHero();const auto& r=e.hive().burrowers[1];assert(r.stage==BurrowStage::Warning&&!(r.trail&~e.geometry().allowed)&&(e.geometry().allowed&(uint64_t(1)<<r.exit)));}
 std::cout<<"Burrower: shared Dungeon/Sandbox ordinary hit20, certain lift, untargetable/free floor, one full response turn, exact physical emergence/facing,26power hit and real dodge passed\n";
}

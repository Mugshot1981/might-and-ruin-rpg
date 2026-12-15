#include "support/combat_fixture.h"
#include <set>
using namespace rpg;

// Failure caught: a one-enemy check or fixed five-slot limit rejects a real party with two mobs.
static void four_heroes_two_enemies() {
  CombatFixture f(4);CombatUnit seeds[12];
  for(uint8_t i=0;i<5;++i)seeds[i]=f.seeds[i];
  auto& second=seeds[5];second.id=6;second.pattern=6;second.team=CombatTeam::Enemy;
  second.ai=CombatAi::Melee;second.tile=12;second.facing=3;second.stats=CombatStats(60,15);f.put(6,12,3);
  require(f.engine.start(seeds,6,123,f.board,0)==CombatError::Ok,
          "The combat core must start four heroes and two independently recognized mobs");
  std::set<int> order;
  for(uint8_t n=0;n<f.engine.view().unitCount;++n)order.insert(f.engine.view().order[n]);
  require(order.size()==6 && f.engine.view().partySize==4,"Both enemies get their own initiative entry, without increasing party size");
}
static void addEnemy(CombatFixture& f,int tile,int face) {
  auto& e=f.seeds[5];e.id=6;e.pattern=4;e.team=CombatTeam::Enemy;
  e.ai=CombatAi::Melee;e.tile=tile;e.facing=face;e.stats=CombatStats(1000,10);f.put(4,tile,face);
}
static void finishEnemy(CombatFixture& f,uint8_t actor) {
  for(int n=0;n<12 && f.engine.view().active==actor;++n) {
    const auto motion=f.engine.view().pending;
    if(motion.active())f.put(f.engine.view().units[actor-1].pattern,motion.to,motion.facing);
    f.tick(700);
  }
  require(f.engine.view().active!=actor,"An AI activation must finish after its two AP");
}
// Failure caught: G2 overwrites G1's remembered target between tied-Threat activations.
static void independent_target_memory() {
  CombatFixture f;f.seeds[1].tile=21;f.seeds[1].facing=1;f.put(2,21,1);
  f.seeds[4].stats=CombatStats(1000,10,200);addEnemy(f,25,4);f.seeds[5].stats.initiative=180;
  require(f.engine.start(f.seeds,4,123,f.board,0)==CombatError::Ok,"Two mobs must start alongside two heroes");
  f.tick(700);require(f.engine.view().target==1,"First melee mob chooses its directly attackable hero");finishEnemy(f,5);
  f.tick(700);require(f.engine.view().target==2,"Second melee mob chooses its own directly attackable hero");finishEnemy(f,6);
  require(f.engine.endTurn(1,1,f.engine.view().revision)==CombatError::Ok,"H1 waits");
  require(f.engine.endTurn(2,2,f.engine.view().revision)==CombatError::Ok,"H2 waits");
  require(f.engine.view().active==5 && f.engine.chooseEnemyTarget()==1,
          "A mob must retain its own target on tied Threat, never inherit the other mob's target");
}
// Failure caught: damage or Threat is recorded against a global enemy instead of the selected unit.
static void separate_hp_and_threat() {
  CombatFixture f;f.seeds[4].stats.maxHp=1000;addEnemy(f,15,3);
  require(f.engine.start(f.seeds,4,123,f.board,0)==CombatError::Ok,"Start two-mob fight");
  require(f.engine.attack(1,1,6,f.engine.view().revision)==CombatError::Ok,"H1 can choose the second legal enemy");
  require(f.engine.view().units[4].hp==1000 && f.engine.view().units[5].hp==975 &&
          f.engine.threat(6,1)==25 && f.engine.threat(5,1)==0,"Selected target alone loses HP and gains Threat");
  require(f.engine.attack(1,1,5,f.engine.view().revision)==CombatError::NoAttack,"Changing target cannot bypass the one-attack limit");
  require(f.engine.endTurn(1,1,f.engine.view().revision)==CombatError::Ok,"H1 finishes");
  require(f.engine.attack(2,2,5,f.engine.view().revision)==CombatError::Ok,"H2 attacks the first enemy");
  require(f.engine.threat(5,2)==25 && f.engine.threat(6,2)==0,"Each mob owns an independent hero Threat table");
}
// Failure caught: first mob death incorrectly wins the room or leaves a dead actor in turn processing.
static void victory_requires_all_enemies() {
  CombatFixture f;addEnemy(f,17,1);f.seeds[4].stats.maxHp=f.seeds[5].stats.maxHp=1;
  f.seeds[0].stats.damage=f.seeds[1].stats.damage=1000;
  f.seeds[1].facing=5;f.put(2,14,5);
  require(f.engine.start(f.seeds,4,123,f.board,0)==CombatError::Ok,"Start two-mob victory test");
  require(f.engine.attack(1,1,5,f.engine.view().revision)==CombatError::Ok,"Defeat G1");
  require(f.engine.view().phase==CombatPhase::Playing && f.engine.view().block==CombatBlock::Remove &&
          f.engine.view().blockedActor==5,"One surviving enemy keeps the room active and asks to remove only the defeated piece");
  f.put(3,-1,0);f.tick();require(f.engine.endTurn(1,1,f.engine.view().revision)==CombatError::Ok,"Continue after removing G1");
  require(f.engine.attack(2,2,6,f.engine.view().revision)==CombatError::Ok,"Defeat G2");
  require(f.engine.view().phase==CombatPhase::Won,"Only the last enemy death wins the room");
}
int main() {
  four_heroes_two_enemies();independent_target_memory();separate_hp_and_threat();victory_requires_all_enemies();
  std::cout<<"Multiple enemy core checks passed\n";
}

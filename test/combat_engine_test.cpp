#include "combat_fixture.h"
#include <set>
using namespace rpg;
static void driveEnemy(CombatFixture& f) {
  for(int n=0;n<40 && f.engine.view().phase==CombatPhase::Playing &&
      f.engine.view().units[f.engine.view().active-1].team==CombatTeam::Enemy;++n) {
    const auto motion=f.engine.view().pending;
    if(motion.active())f.put(f.engine.view().units[motion.actor-1].pattern,motion.to,motion.facing);
    for(const auto& u:f.engine.view().units)if(u.id && !u.hp)f.put(u.pattern,-1,0);
    f.tick(700);
  }
}
static void damage_and_authorization() {
  CombatFixture f;f.start();const auto rev=f.engine.view().revision;
  require(f.engine.view().active==1 && f.engine.view().ap==2 && f.engine.view().round==1,
          "Highest initiative starts with exactly two AP");
  require(f.engine.attack(2,1,5,rev)==CombatError::NotOwner,"Another phone cannot attack for this hero");
  require(f.engine.attack(1,1,2,rev)==CombatError::NoAttack,"Heroes on different phones are not enemies");
  require(f.engine.attack(1,1,5,rev)==CombatError::Ok,"A legal front melee attack must succeed");
  require(f.engine.view().units[4].hp==5 && f.engine.view().ap==1 && f.engine.threat(5,1)==25,
          "Attack subtracts actual damage, spends one AP and adds matching Threat");
  require(f.engine.attack(1,1,5,f.engine.view().revision)==CombatError::NoAttack,
          "One offensive action per activation is enforced");
  const auto current=f.engine.view().revision;
  require(f.engine.endTurn(1,1,rev)==CombatError::Stale,"A stale command cannot affect the next state");
  require(f.engine.endTurn(1,1,current)==CombatError::Ok && f.engine.view().active==2,"End turn advances to next living unit");
}
static void physical_movement() {
  CombatFixture f;f.start();
  f.put(1,4,3);f.tick();
  require(f.engine.view().units[0].tile==4 && f.engine.view().ap==1,
          "A stable legal move counts once even when the lift was not sampled");
  f.tick(500);require(f.engine.view().ap==1,"Repeated observations do not spend extra AP");
  f.put(1,4,5);f.tick();
  require(f.engine.view().active==2 && f.engine.view().units[0].facing==5,
          "A real rotation costs the last AP and ends the activation");
  CombatFixture bad;bad.start();bad.put(1,36,0);bad.tick();
  require(bad.engine.view().recovery && bad.engine.view().ap==2 && bad.engine.view().units[0].tile==11,
          "An illegal move cannot update the accepted position or AP");
  bad.put(1,4,0);bad.tick();require(bad.engine.view().recovery,"An illegal action must first return to its accepted origin");
  bad.put(1,11,0);bad.tick();require(!bad.engine.view().recovery && bad.engine.view().ap==2,"Restoring costs no AP");
  bad.put(2,14,3);bad.tick();require(bad.engine.view().recovery,"Rotating an inactive hero requires restoration");
  bad.put(2,14,1);bad.tick();require(!bad.engine.view().recovery,"Inactive hero restoration releases the board");
  bad.put(1,-1,0);bad.tick();
  require(bad.engine.view().block==CombatBlock::Moving && bad.engine.view().ap==2,"Lifting previews movement without spending AP");
  require(bad.engine.attack(1,1,5,bad.engine.view().revision)==CombatError::Blocked,"An attack waits for physical placement");
  bad.put(1,4,0);bad.board[4].settling=true;bad.tick();
  require(bad.engine.view().units[0].tile==11 && bad.engine.view().ap==2,"A settling observation is not a committed move");
  bad.board[4].settling=false;bad.tick();require(bad.engine.view().units[0].tile==4 && bad.engine.view().ap==1,"Stable placement commits once");
}
static void stale_sensor() {
  CombatFixture f;f.start();f.board[11].fresh=false;f.tick();
  require(f.engine.view().block==CombatBlock::Sensors && f.engine.view().ap==2,"Stale actor data pauses without AP loss");
  require(f.engine.endTurn(1,1,f.engine.view().revision)==CombatError::Blocked,"A stale board cannot finish an activation");
  f.board[11].fresh=true;f.tick();require(f.engine.view().block==CombatBlock::None,"Fresh matching data resumes the same state");
}
static void same_controller() {
  CombatFixture f;f.seeds[1].controller=1;f.start();const auto old=f.engine.view().revision;
  require(f.engine.endTurn(1,1,old)==CombatError::Ok && f.engine.view().active==2,"One phone can have consecutive hero turns");
  require(f.engine.endTurn(1,1,old)==CombatError::Stale && f.engine.view().active==2,
          "A repeated End Turn must not skip the next hero on the same phone");
}
static void victory_restart() {
  CombatFixture f;f.seeds[4].stats.maxHp=5;f.start();
  require(f.engine.attack(1,1,5,f.engine.view().revision)==CombatError::Ok,"Overkill attack succeeds");
  require(f.engine.view().phase==CombatPhase::Won && f.engine.view().units[4].hp==0 &&
          f.engine.threat(5,1)==5 && f.engine.view().last.amount==5,"Zero HP wins once; Threat uses actual HP loss");
  const auto old=f.engine.view().revision;f.engine.stop();f.start();
  require(f.engine.view().revision>old && f.engine.threat(5,1)==0 && f.engine.view().units[0].hp==100,
          "Restart resets health/Threat with a fresh command revision");
}
static void initiative_scaling() {
  std::set<int> first;
  for(uint32_t seed=1;seed<=128;++seed) {
    CombatFixture f(4);for(auto& u:f.seeds)u.stats.initiative=0;
    require(f.engine.start(f.seeds,5,seed,f.board,0)==CombatError::Ok,"Four heroes plus one enemy must fit");
    const auto& s=f.engine.view();first.insert(s.active);std::set<int> ids;
    int32_t previous=1000;
    for(uint8_t i=0;i<s.unitCount;++i) {
      const auto& u=s.units[s.order[i]-1];require(u.roll<=previous,"Order follows descending initiative roll");
      previous=u.roll;ids.insert(u.id);
    }
    require(ids.size()==5 && s.partySize==4 && s.units[4].stats.maxHp==60 && s.units[4].stats.damage==15,
            "NPC is not counted as a fifth hero; every actor appears once");
  }
  require(first.size()>1,"Equal initiative must not always favor the same actor ID");
}
static void threat_threshold(uint32_t second,uint8_t expected) {
  CombatFixture f;f.seeds[0].stats.damage=20;f.seeds[1].stats.damage=second;
  f.seeds[4].stats.maxHp=1000;f.seeds[4].stats.initiative=200;
  f.seeds[1].tile=7;f.seeds[1].facing=0;f.put(2,7,0);f.start();driveEnemy(f);
  require(f.engine.view().active==1 && f.engine.view().units[4].target==1,"Goblin initially targets the nearest hero");
  require(f.engine.attack(1,1,5,f.engine.view().revision)==CombatError::Ok,"First hero builds Threat");
  require(f.engine.endTurn(1,1,f.engine.view().revision)==CombatError::Ok,"First hero finishes");
  f.put(2,14,1);f.tick();require(f.engine.attack(2,2,5,f.engine.view().revision)==CombatError::Ok,"Second hero builds Threat");
  require(f.engine.view().active==5 && f.engine.chooseEnemyTarget()==expected,"Target switching obeys exactly 25 percent threshold");
  if(expected==2) {
    driveEnemy(f);require(f.engine.view().active==1,"Enemy finishes its activation");
    require(f.engine.endTurn(1,1,f.engine.view().revision)==CombatError::Ok,"First hero waits");
    f.put(2,3,3);f.tick();
    require(f.engine.view().active==5 && f.engine.chooseEnemyTarget()==1,
            "A directly executable attack takes precedence over chasing the higher-Threat hero");
  }
}
static void defeat() {
  CombatFixture f;f.seeds[0].stats.maxHp=f.seeds[1].stats.maxHp=1;
  f.seeds[4].stats.initiative=200;f.start();
  for(int n=0;n<80 && f.engine.view().phase==CombatPhase::Playing;++n) {
    const auto s=f.engine.view();
    for(const auto& u:s.units)if(u.id && !u.hp)f.put(u.pattern,-1,0);
    if(s.pending.active())f.put(s.units[s.pending.actor-1].pattern,s.pending.to,s.pending.facing);
    f.tick(700);
    const auto current=f.engine.view();
    if(current.phase==CombatPhase::Playing && current.active!=5 && current.block==CombatBlock::None)
      require(f.engine.endTurn(current.units[current.active-1].controller,current.active,current.revision)==CombatError::Ok,"A living hero can wait");
    require(f.engine.view().partySize==2 && f.engine.view().units[4].stats.maxHp==30,
            "Downed heroes do not weaken the enemy's locked party scale");
  }
  require(f.engine.view().phase==CombatPhase::Lost && f.engine.view().units[0].hp==0 && f.engine.view().units[1].hp==0,
          "All heroes down means defeat, without unsigned HP underflow");
}
static void temporary_staleness_during_move() {
  CombatFixture f;f.start();f.put(1,0,3);f.board[4].fresh=false;f.tick();
  require(!f.engine.view().recovery && f.engine.view().block==CombatBlock::Sensors && f.engine.view().ap==2,
          "A temporarily offline route pauses a plausible move instead of declaring it physically wrong");
  f.board[4].fresh=true;f.tick();
  require(f.engine.view().units[0].tile==0 && f.engine.view().active==2,"Restored route data commits the waiting move exactly once");
}
static void npc_temporary_staleness() {
  CombatFixture npc;npc.seeds[4].stats.initiative=200;
  npc.seeds[0].tile=0;npc.put(1,0,0);npc.seeds[1].tile=6;npc.seeds[1].facing=0;npc.put(2,6,0);npc.start();npc.tick(700);
  const auto pending=npc.engine.view().pending;require(pending.active() && pending.kind==CombatAction::Move,"Distant AI must plan a physical move");
  npc.put(3,pending.to,pending.facing);npc.board[18].fresh=false;npc.tick();
  require(!npc.engine.view().recovery && npc.engine.view().block==CombatBlock::Sensors && npc.engine.view().ap==2,
          "A stale source during an otherwise correct NPC placement waits without consuming or latching AP");
  npc.board[18].fresh=true;npc.tick();
  require(npc.engine.view().units[4].tile==pending.to,"Fresh source data completes the planned NPC move");
}
int main(int argc,char**) {
  if(argc>1) {npc_temporary_staleness();return 0;}
  damage_and_authorization();physical_movement();stale_sensor();same_controller();victory_restart();
  initiative_scaling();threat_threshold(24,1);threat_threshold(25,2);defeat();temporary_staleness_during_move();npc_temporary_staleness();
  std::cout<<"Combat engine checks passed\n";
}

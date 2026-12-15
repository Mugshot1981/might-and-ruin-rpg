#include "combat_fixture.h"
#include "combat_feedback.h"
#include <cassert>
int main(){
  using namespace rpg;CombatFixture f;
  f.seeds[0].stats=CombatStats(12,2,100);f.seeds[1].stats=CombatStats(12,2,80);
  f.seeds[4].stats=CombatStats(18,3,-100);f.seeds[4].ai=CombatAi::SolarArcanist;f.start();
  BoardOverlay frame;combatFeedback(f.engine,nullptr,0,frame);
  assert(frame.hideKnown&&!frame.tiles[11].individual);
  require(f.engine.showHealth(f.engine.view().revision)==CombatError::Ok,"show HP");combatFeedback(f.engine,nullptr,0,frame);
  assert(frame.tiles[11].individual&&frame.tiles[18].individual);
  for(int n=0;n<6;++n){const auto& hero=frame.tiles[11].leds[n];assert(hero.red>hero.green&&hero.green>0&&hero.blue==0);const auto& boss=frame.tiles[18].leds[n];assert(boss.green>boss.red);}
  require(f.engine.previewSkill(1,1,Skill::Sword,f.engine.view().revision)==CombatError::Ok,"select strike");combatFeedback(f.engine,nullptr,0,frame);
  assert(!frame.tiles[18].individual&&frame.tiles[18].active);
  require(f.engine.startSkill(1,1,Skill::Sword,f.engine.view().revision,0)==CombatError::Ok,"start strike");
  const auto impact=f.engine.view().skills.run.starts+uint32_t(((skillDirection(f.engine.geometry(),11,18)-f.engine.view().skills.run.facing+6)%6)*400+200);
  require(f.engine.hitSkill(1,1,f.engine.view().revision,impact,impact)==CombatError::Ok,"perfect strike");
  combatFeedback(f.engine,nullptr,0,frame);assert(!f.engine.view().skills.health);
  require(f.engine.showHealth(f.engine.view().revision)==CombatError::Ok,"inspect remaining HP");combatFeedback(f.engine,nullptr,0,frame);
  assert(f.engine.view().units[4].hp==14);
  for(int n=0;n<6;++n){const auto& p=frame.tiles[18].leds[n];if(n<2)assert(p.green>p.red);else assert(p.red>p.green&&p.green>0);}
  CombatFixture finalHit;finalHit.seeds[4].ai=CombatAi::SolarArcanist;finalHit.seeds[4].stats=CombatStats(3,3,-100);finalHit.start();
  require(finalHit.engine.previewSkill(1,1,Skill::Sword,finalHit.engine.view().revision)==CombatError::Ok,"finishing preview");
  require(finalHit.engine.startSkill(1,1,Skill::Sword,finalHit.engine.view().revision,0)==CombatError::Ok,"finishing start");
  require(finalHit.engine.hitSkill(1,1,finalHit.engine.view().revision,1400,1400)==CombatError::Ok,"finishing hit");
  assert(finalHit.engine.view().phase==CombatPhase::Won);combatFeedback(finalHit.engine,nullptr,0,frame);assert(frame.tiles[18].active);
  bool projectile=false;
  for(uint32_t seed=1;seed<100&&!projectile;++seed){
    CombatFixture bolt;bolt.seeds[4].ai=CombatAi::SolarArcanist;bolt.seeds[4].stats=CombatStats(18,3,300);bolt.seeds[0].tile=4;bolt.seeds[1].tile=5;
    bolt.put(1,4,0);bolt.put(2,5,1);
    require(bolt.engine.start(bolt.seeds,3,seed,bolt.board,0)==CombatError::Ok,"projectile encounter");bolt.tick(700);bolt.tick(1800);
    if(bolt.engine.view().skills.effect.skill!=Skill::Bolt)continue;
    projectile=true;combatFeedback(bolt.engine,nullptr,0,frame);assert(frame.tiles[4].red<150);
    bolt.tick(500);combatFeedback(bolt.engine,nullptr,0,frame);assert(frame.tiles[4].red>=150);
  }
  assert(projectile);
  std::cout<<"Trial LED feedback: HP only on request, six independent layer colors, preview and impact passed\n";
}

#include "combat_fixture.h"
#include "combat_feedback.h"
#include <cassert>
using namespace rpg;
int main(){
 CombatFixture f(2);f.seeds[4].ai=CombatAi::SolarArcanist;f.start();
 auto& s=const_cast<CombatState&>(f.engine.view());s.skills.run.phase=SkillPhase::Timing;s.skills.run.actor=1;s.skills.run.skill=Skill::Sword;s.skills.run.facing=0;s.skills.run.starts=100;
 f.engine.observe(f.board,300);BoardOverlay a;trialSkillFeedback(f.engine,a);
 const int target=skillStep(f.engine.geometry(),s.units[0].tile,0);assert(target>=0&&a.tiles[target].individual);
 const auto bright=a.tiles[target].leds[0].green;
 f.engine.observe(f.board,450);BoardOverlay b;trialSkillFeedback(f.engine,b);
 assert(b.tiles[target].individual&&b.tiles[target].leds[0].green<bright);
 int ring=0;for(int d=0;d<6;++d){int t=skillStep(f.engine.geometry(),s.units[0].tile,d);if(t>=0&&b.tiles[t].individual)++ring;}
 assert(ring>=3&&!b.tiles[s.units[0].tile].individual);
 s.skills.run.skill=Skill::Sparks;s.skills.run.target=2;s.skills.run.starts=1000;
 f.engine.observe(f.board,500);BoardOverlay stream;trialSkillFeedback(f.engine,stream);int lit=0;for(const auto& t:stream.tiles)if(t.active)++lit;assert(lit>=3);
 f.engine.observe(f.board,1700);BoardOverlay heal;trialSkillFeedback(f.engine,heal);assert(heal.tiles[s.units[1].tile].individual);
 s.skills.run=SkillRun();s.skills.fire[5].owner=1;
 BoardOverlay fire;trialSkillFeedback(f.engine,fire);assert(fire.tiles[5].individual&&fire.tiles[5].leds[0].green!=fire.tiles[5].leds[1].green);
 std::cout<<"V2 feedback: off-hero swirl, smooth brightness, arriving heal stream, target gradient and multicolour fire passed\n";
}

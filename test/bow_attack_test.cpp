#include "combat_fixture.h"
#include "bow_attack.h"
#include "brakk_rules.h"
#include "combat_feedback.h"
#include <cassert>
using namespace rpg;
int main(){
 assert(bowTimingError(1200)==0&&bowTimingError(1110)==90&&bowTimingError(1290)==90);
 assert(bowTimingError(1291)>90&&bowTimingError(1335)==180&&bowTimingError(1440)==400&&bowTimingError(1801)>800);
 CombatFixture f(1);const auto g=trialGeometry();int target=18;for(int i=0;i<3;++i)target=skillStep(g,target,0);assert(target>=0);
 for(auto& t:f.board)t.match=PatternMatch();
 f.seeds[0].tile=18;f.seeds[0].facing=0;f.seeds[0].characterId=1;f.seeds[0].stats.maxHp=80;
 f.seeds[4].tile=target;f.seeds[4].facing=3;f.seeds[4].stats.maxHp=200;f.seeds[4].stats.armor=0;f.put(1,18,0);f.put(2,target,3);
 BrakkProfile profile;profile.progression=true;auto& e=f.engine;
 assert(e.start(f.seeds,2,123,f.board,0,CombatRuleset::BrakkTrial,profile)==CombatError::Ok);
 auto& state=const_cast<CombatState&>(e.view());state.phase=CombatPhase::Won;
 assert(e.moveItem(1,1,0,true,12,false,state.revision)==CombatError::Ok);state.phase=CombatPhase::Playing;
 assert(e.rangedAttack(1)&&e.bowTargets(1)&(uint64_t(1)<<target));
 assert(e.previewSkill(1,1,Skill::Sword,state.revision)==CombatError::Ok&&state.skills.run.phase==SkillPhase::Aim);
 const auto hp=state.units[4].hp;f.put(2,-1,0);f.tick();assert(state.skills.run.target==5&&state.ap==2&&state.units[4].hp==hp);
 f.put(2,target,3);f.tick();assert(state.skills.run.phase==SkillPhase::Timing&&state.skills.run.ranged&&state.skills.run.steps==3);
 const auto starts=state.skills.run.starts;f.now=starts;f.tick();BoardOverlay overlay;assert(brakkSkillFeedback(e,overlay)&&overlay.tiles[18].leds[0].red==170&&overlay.tiles[18].leds[0].green==5);
assert(e.hitSkill(1,1,state.revision,starts-1,starts-1)==CombatError::Invalid&&state.ap==2);
 assert(e.hitSkill(1,1,state.revision,starts+1200,starts+1200)==CombatError::Ok&&state.units[4].hp==hp-30&&state.ap==1&&state.attacked);
 assert(e.hitSkill(1,1,state.revision,starts+1200,starts+1200)!=CombatError::Ok&&state.units[4].hp==hp-30);
 // New synthetic own activation isolates timeout without changing combat AI.
 state.ap=2;state.attacked=false;state.skills.ready[0][1]=0;
 assert(e.previewSkill(1,1,Skill::Sword,state.revision)==CombatError::Ok);f.put(2,-1,0);f.tick();f.put(2,target,3);f.tick();
 const auto deadline=state.skills.run.starts+2400+750;f.now=deadline;f.tick();assert(state.units[4].hp==hp-30&&state.ap==1&&state.attacked&&state.skills.timingFault==3);
 const auto line=bowLine(g,f.board,18,target);assert(line);const int middle=skillStep(g,18,0);auto blocked=g;blocked.allowed&=~(uint64_t(1)<<middle);assert(!bowLine(blocked,f.board,18,target));
 f.board[middle].fresh=false;assert(!bowLine(g,f.board,18,target));f.board[middle].fresh=true;f.board[middle].match.kind=MatchKind::Known;f.board[middle].match.patternId=3;f.board[middle].match.facing=0;assert(!bowLine(g,f.board,18,target));
 std::cout<<"Bow: exact crit window, wider bad zones, range/fan, physical lift/return, trace, early/duplicate refusal,20WD crit, once-only missed timeout and blocked/uncertain/occupied line passed\n";
}

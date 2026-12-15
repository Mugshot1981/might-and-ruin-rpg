#include "combat_fixture.h"
#include "bow_attack.h"
#include <cassert>
using namespace rpg;
namespace {
struct BowFixture:CombatFixture {
 int target=18,middle=-1;
 explicit BowFixture(bool second=false):CombatFixture(1){
  const auto g=trialGeometry();for(auto& t:board)t.match=PatternMatch();for(int i=0;i<3;++i)target=skillStep(g,target,0);middle=skillStep(g,18,0);
  seeds[0].tile=18;seeds[0].facing=0;seeds[0].characterId=1;seeds[4].tile=target;seeds[4].facing=3;seeds[4].stats.maxHp=200;seeds[4].stats.armor=0;put(1,18,0);put(2,target,3);
  if(second){seeds[5]=seeds[4];seeds[5].id=6;seeds[5].pattern=3;seeds[5].tile=skillStep(g,middle,1);put(3,seeds[5].tile,3);}
  BrakkProfile profile;profile.progression=true;assert(engine.start(seeds,second?3:2,123,board,0,CombatRuleset::BrakkTrial,profile)==CombatError::Ok);
  state().phase=CombatPhase::Won;assert(engine.moveItem(1,1,0,true,12,false,state().revision)==CombatError::Ok);state().phase=CombatPhase::Playing;
 }
 CombatState& state(){return const_cast<CombatState&>(engine.view());}
 void aim(){assert(engine.previewSkill(1,1,Skill::Sword,state().revision)==CombatError::Ok);}
 uint32_t select(){aim();put(2,-1,0);tick();put(2,target,3);tick();assert(state().skills.run.phase==SkillPhase::Timing);return state().skills.run.starts;}
 void rejected(){assert(state().skills.run.phase==SkillPhase::None&&state().block==CombatBlock::Restore&&state().ap==2&&!state().attacked&&state().units[4].hp==200);}
};
}
int main(){
 {BowFixture f;f.aim();assert(f.engine.previewSkill(1,1,Skill::Sword,f.state().revision)==CombatError::Ok&&f.state().skills.run.phase==SkillPhase::None&&f.state().ap==2);}
 {BowFixture f;f.aim();f.put(1,-1,0);f.tick();f.rejected();}
 {BowFixture f;f.aim();f.put(2,-1,0);f.tick();f.put(2,f.target,2);f.tick();f.rejected();}
 {BowFixture f;f.aim();f.put(2,-1,0);f.tick();f.put(2,f.middle,3);f.tick();f.rejected();}
 {BowFixture f;f.aim();auto duplicate=f.board[f.target].match;f.board[0].match=duplicate;f.tick();f.rejected();}
 {BowFixture f(true);f.aim();f.put(2,-1,0);f.put(3,-1,0);f.tick();f.rejected();}
 {BowFixture f;f.select();f.board[f.middle].fresh=false;f.tick();assert(f.state().ap==2&&!f.state().attacked&&f.state().skills.run.phase==SkillPhase::Preview);f.board[f.middle].fresh=true;f.tick();f.aim();assert(f.state().skills.run.phase==SkillPhase::Aim&&!f.state().skills.run.target);}
 {BowFixture f;const auto starts=f.select();auto& s=f.state();assert(f.engine.hitSkill(1,1,s.revision,starts+1200,starts+1951)==CombatError::TimingUncertain&&s.skills.run.phase==SkillPhase::Timing&&s.ap==2);f.now=starts+3150;f.tick();assert(s.ap==1&&s.attacked&&s.units[4].hp==200);f.tick();assert(s.ap==1&&s.units[4].hp==200);}
 {BowFixture f;const auto starts=f.select();auto& s=f.state();f.now=starts+3149;f.tick(0);assert(s.ap==2);assert(f.engine.hitSkill(1,1,s.revision,starts+2399,starts+3149)==CombatError::Ok&&s.ap==1&&s.units[4].hp<200);}
 {BowFixture f;const auto starts=f.select();auto& s=f.state();assert(f.engine.hitSkill(1,1,s.revision,starts+2400,starts+2400)==CombatError::Ok&&s.ap==1&&s.units[4].hp==200&&s.skills.effect.quality==0);}
 // Every legal forward fan stays within three physical steps, in all orientations.
 const auto g=trialGeometry();TileObservation board[TILE_COUNT];for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
 for(int origin=0;origin<TILE_COUNT;++origin)for(int facing=0;facing<6;++facing){const auto fan=skillCone(g,origin,facing,3);assert(!(fan&(uint64_t(1)<<origin)));for(int tile=0;tile<TILE_COUNT;++tile)if(fan&(uint64_t(1)<<tile)){assert(combatDistance(g,origin,tile)>=1&&combatDistance(g,origin,tile)<=3);assert(bowLine(g,board,origin,tile));}}
 std::cout<<"Bow guards: free cancel, wrong/multiple/duplicate piece, changed tile/facing, uncertainty restart, late transport without retries, on-time 750ms allowance, exact end miss and all board/facing ranges passed\n";
}

#include "combat_fixture.h"
#include <cassert>
using namespace rpg;
int main(){
 CombatFixture f(1);f.seeds[0].characterId=1;f.seeds[0].stats.maxHp=80;BrakkProfile profile;profile.progression=true;
 assert(f.engine.start(f.seeds,2,123,f.board,0,CombatRuleset::BrakkTrial,profile)==CombatError::Ok);
 auto& engine=f.engine;auto& state=const_cast<CombatState&>(engine.view());const auto& items=engine.characterEquipment(1);
 assert(items.bag[0]==23&&items.bag[1]==24&&items.quantity(1)==3&&items.equipped[12]==1);
 const auto rev=state.revision;
 assert(engine.consumePotion(1,1,1,24,rev)==CombatError::FullHealth&&state.ap==2&&items.quantity(1)==3);
 state.units[0].hp=25;
 assert(engine.consumePotion(2,1,1,24,rev)==CombatError::NotOwner);
 assert(engine.consumePotion(1,1,1,24,rev-1)==CombatError::Stale);
 assert(engine.consumePotion(1,1,0,23,rev)==CombatError::Invalid);
 assert(engine.consumePotion(1,1,1,24,rev)==CombatError::Ok&&state.units[0].hp==65&&state.ap==1&&!state.attacked&&items.quantity(1)==2);
 assert(engine.consumePotion(1,1,1,24,rev)==CombatError::Stale&&items.quantity(1)==2);
 state.units[0].hp=75;state.ap=2;state.attacked=true;
 assert(engine.consumePotion(1,1,1,24,state.revision)==CombatError::Ok&&state.units[0].hp==80&&state.attacked&&state.ap==1&&items.quantity(1)==1);
 engine.stop();assert(engine.start(f.seeds,2,123,f.board,2,CombatRuleset::BrakkTrial,profile)==CombatError::Ok&&items.quantity(1)==1);
 engine.resetCharacterProgress(1);assert(items.bag[0]==23&&items.quantity(1)==3&&items.equipped[12]==1&&state.units[0].stats.ward==0);
 // The UI must accept the same Preview permission that the engine supplies.
 {CombatFixture g(1);g.seeds[0].characterId=1;g.seeds[0].stats.maxHp=80;assert(g.engine.start(g.seeds,2,123,g.board,0,CombatRuleset::BrakkTrial,profile)==CombatError::Ok);
  auto& v=const_cast<CombatState&>(g.engine.view());v.units[0].hp=25;v.skills.run.phase=SkillPhase::Preview;v.skills.run.actor=1;v.skills.run.skill=Skill::Sword;
  assert(g.engine.canDrinkPotion(1)&&g.engine.characterEquipment(1).quantity(1)==3&&v.ap==2);
  for(auto phase:{SkillPhase::Timing,SkillPhase::Aim,SkillPhase::Breach,SkillPhase::Leap}){v.skills.run.phase=phase;assert(!g.engine.canDrinkPotion(1));}
  v.skills.run.phase=SkillPhase::Preview;assert(g.engine.consumePotion(1,1,1,24,v.revision)==CombatError::Ok);assert(v.units[0].hp==65&&v.ap==1&&g.engine.characterEquipment(1).quantity(1)==2);
 }
 std::cout<<"Potion engine: once-only kit,40HP/cap/1AP, captured item, owner/revision/fullHP guards, offensive flag retention, restart stock and fresh reset passed\n";
}

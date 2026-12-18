#define main retainedSandboxMain
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#include "sandbox_test.cpp"
#pragma GCC diagnostic pop
#undef main
#include <cstring>
int main(){
 const auto* dummy=monsterDefinition(9);assert(dummy&&!std::strcmp(dummy->type,"training-dummy"));assert(sandboxMonster(*dummy)&&!dungeonMonster(*dummy));
 for(uint8_t heroes=1;heroes<=4;++heroes){
  SandboxFixture f;SandboxConfig cfg;cfg.heroes=heroes;cfg.monsters[0]=9;cfg.enabled[0]=true;uint8_t owners[]={1,1,1,1};
  assert(f.trial.startSandbox(f.game,1,f.game.generation(),cfg,owners,123)==CombatError::Ok);f.tick();
  const uint8_t feet[]={1,3,2,4};for(uint8_t h=0;h<heroes;++h)f.put(feet[h],h?int(h-1):18,0);f.tick();
  const int tile=skillStep(trialGeometry(),18,0);f.put(12,tile,3);f.tick();auto& e=f.trial.engine();const uint8_t actor=heroes+1;const auto bit=uint16_t(1)<<(actor-1);
  assert(e.view().sandboxPaused&&e.view().units[actor-1].hp==50000&&e.view().units[actor-1].stats.maxHp==50000);
  assert(e.view().units[actor-1].stats.armor==0&&e.view().units[actor-1].stats.ward==0&&(e.view().passiveDummies&bit));
  assert(!f.trial.sandbox().enabled[0]);assert(e.setSandboxDummy(actor,true,e.view().revision)==CombatError::Blocked);
  assert(e.pauseSandbox(false,e.view().revision)==CombatError::Ok);for(int turn=0;turn<8;++turn){const auto active=e.view().active;assert(active<=heroes);assert(e.endTurn(1,active,e.view().revision)==CombatError::Ok);f.tick(700);assert(e.view().units[actor-1].tile==tile);}
  for(uint8_t h=0;h<heroes;++h)assert(e.view().units[h].hp==e.view().units[h].stats.maxHp);
  assert(e.pauseSandbox(true,e.view().revision)==CombatError::Ok);assert(e.resetSandbox(f.board,f.now,456,e.view().revision)==CombatError::Ok);
  assert(e.view().units[actor-1].hp==50000&&(e.view().passiveDummies&bit)&&e.setSandboxDummy(actor,true,e.view().revision)==CombatError::Blocked);
 }
 std::cout<<"Training Dummy: fixed50000HP/zero defenses for1–4 heroes, forced passive, no attacks/movement, forbidden activation, reset and Dungeon exclusion passed\n";
}

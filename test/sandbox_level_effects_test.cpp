#include "combat_fixture.h"
#include "combat_trial.h"
#include "sandbox.h"
#include <cassert>
using namespace rpg;
struct SandboxFixture {
 TileObservation board[TILE_COUNT];GameSession game;CombatTrial trial;uint32_t now=1000;
 SandboxFixture(){for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;uint8_t owner=0;assert(game.join("1234567890abcdef1234567890abcdef",owner)==SessionError::Ok);}
 void put(int pattern,int tile,int face=0){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){auto& p=board[tile].match;p.kind=MatchKind::Known;p.patternId=pattern;p.facing=face;}}
 void tick(uint32_t dt=1){now+=dt;game.observe(board);trial.update(game,board,now);}
 void start(uint8_t heroes=1,uint8_t count=1){SandboxConfig config;config.heroes=heroes;config.count=count;for(int n=0;n<count;++n)config.monsters[n]=5;uint8_t owners[]={1,1,1,1};assert(trial.startSandbox(game,1,game.generation(),config,owners,123)==CombatError::Ok);tick();}
};
int main(){
 SandboxFixture f;f.start(2);f.put(1,18);f.put(3,11);f.tick();f.put(12,19,3);f.tick();auto& e=f.trial.engine();
 assert(e.setSandboxLevel(1,1,6,e.view().revision)==CombatError::Ok);assert(e.learnTalent(1,1,1,e.view().revision)==CombatError::Ok);
 auto& runtime=const_cast<CombatState&>(e.view()).skills.talents;
 runtime.guards[1]=true;runtime.echoes[1].area=uint64_t(1)<<19;runtime.fractures[2].owner=2;
 runtime.guards[0]=true;runtime.echoes[0].area=uint64_t(1)<<18;
 assert(e.removeSandboxTalent(1,1,1,e.view().revision)==CombatError::Ok);
 assert(runtime.guards[1]&&runtime.echoes[1].area&&(runtime.fractures[2].owner==2));
 assert(!runtime.guards[0]&&!runtime.echoes[0].area);
 assert(e.setSandboxLevel(1,1,3,e.view().revision)==CombatError::Ok);
 assert(runtime.guards[1]&&runtime.echoes[1].area&&(runtime.fractures[2].owner==2));
 std::cout<<"Sandbox build edits preserve other heroes' live protection, Aftershock and fracture marks passed\n";
}

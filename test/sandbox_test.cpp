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
 assert(monsterCount()==8);for(uint8_t id=1;id<=monsterCount();++id)assert(monsterDefinition(id)&&monsterDefinition(id)->partyStats[0].maxHp);
 SandboxFixture f;f.start();f.put(1,18);f.tick();assert(f.trial.sandbox().patterns[0]==0);
 // The player chooses the physical foot. Even an unused hero-pattern foot is free.
 f.put(4,19,3);f.tick();assert(f.trial.sandbox().patterns[0]==4);assert(f.trial.engine().view().sandbox&&f.trial.engine().view().sandboxPaused);
 auto& e=f.trial.engine();assert(e.geometry().allowed==((uint64_t(1)<<TILE_COUNT)-1));assert(e.view().units[1].ai==CombatAi::Worker);
 assert(e.setSandboxLevel(1,1,6,e.view().revision)==CombatError::Ok);
 assert(e.learnTalent(1,1,8,e.view().revision)==CombatError::Ok);assert(e.learnTalent(1,1,9,e.view().revision)==CombatError::Ok);assert(e.learnTalent(1,1,10,e.view().revision)==CombatError::Ok);
 assert(e.removeSandboxTalent(1,1,8,e.view().revision)==CombatError::Ok&&!e.skillLearned(1,Skill::Sunlance));assert(e.talentPoints(1)==4);
 assert(e.giveSandboxItem(1,1,23,e.view().revision)==CombatError::Ok);assert(e.characterEquipment(1).bag[1]==23);
 assert(e.changeEquipment(1,1,12,false,e.view().revision)==CombatError::Ok&&e.view().units[0].stats.damage==0);
 assert(e.resetSandbox(f.board,f.now,123,e.view().revision)==CombatError::Ok&&e.view().sandboxPaused&&e.view().units[0].stats.damage==0);
 assert(e.talentsFor(1)==(talentBit(Talent::MendingLight)|talentBit(Talent::DazzlingLight)));
 assert(e.changeEquipment(1,1,2,true,e.view().revision)==CombatError::Ok);
 f.put(1,0,1);f.put(4,36,2);f.tick();assert(e.pauseSandbox(false,e.view().revision)==CombatError::Ok);assert(e.view().units[0].tile==0&&e.view().units[1].tile==36);
 assert(!e.canChangeEquipment(1)&&e.canChangeWeapons(1));assert(e.learnTalent(1,1,8,e.view().revision)==CombatError::Ok);assert(e.removeSandboxTalent(1,1,9,e.view().revision)==CombatError::Ok);
 assert(e.endTurn(1,1,e.view().revision)==CombatError::Ok);assert(e.view().active==1); // passive enemy advances its normal turn clock only
 assert(e.pauseSandbox(true,e.view().revision)==CombatError::Ok);assert(e.setSandboxDummy(2,true,e.view().revision)==CombatError::Ok);assert(e.pauseSandbox(false,e.view().revision)==CombatError::Ok);
 assert(e.endTurn(1,1,e.view().revision)==CombatError::Ok);f.tick(700);assert(e.dungeonCombat().mobs[1].called); // real Worker alarm behavior
 // Multiple unassigned feet are ambiguous, never silently assigned by number.
 SandboxFixture ambiguous;ambiguous.start(1,2);ambiguous.put(1,18);ambiguous.put(12,0);ambiguous.put(7,36);ambiguous.tick();assert(ambiguous.trial.sandbox().bound==0&&ambiguous.trial.sandbox().ambiguous);
 ambiguous.put(7,-1);ambiguous.tick();assert(ambiguous.trial.sandbox().patterns[0]==12);ambiguous.put(7,36);ambiguous.tick();assert(ambiguous.trial.sandbox().patterns[1]==7&&ambiguous.trial.engine().view().sandboxPaused);
 // The only limit is the real twelve-foot capacity, not fixed monster numbers.
 for(uint8_t heroes=1;heroes<=4;++heroes){SandboxFixture many;many.start(heroes,COMBAT_MAX_UNITS-heroes);const uint8_t heroFeet[]={1,3,2,4};uint16_t used=0;for(uint8_t h=0;h<heroes;++h){many.put(heroFeet[h],h);used|=uint16_t(1)<<heroFeet[h];}many.tick();int tile=heroes;for(int foot=PATTERN_COUNT;foot>=1;--foot)if(!(used&(uint16_t(1)<<foot))){many.put(foot,tile++);many.tick();}assert(many.trial.engine().view().unitCount==COMBAT_MAX_UNITS&&many.trial.engine().view().sandboxPaused);
  auto& engine=many.trial.engine();assert(engine.setSandboxLevel(1,1,TALENT_COUNT,engine.view().revision)==CombatError::Ok);for(int pass=0;pass<TALENT_COUNT;++pass)for(uint8_t talent=1;talent<=TALENT_COUNT;++talent)if(!(engine.talentsFor(1)&talentBit(talent))&&(engine.talentsFor(1)&talentRequirements(talent,true))==talentRequirements(talent,true))assert(engine.learnTalent(1,1,talent,engine.view().revision)==CombatError::Ok);
  assert(talentCount(engine.talentsFor(1))==TALENT_COUNT&&engine.talentPoints(1)==0&&engine.characterProgress(1).level==TALENT_COUNT);
 }
 // Same catalogue/profile and no sandbox overrides leak into a new dungeon.
 const auto generation=f.game.generation();uint8_t owners[]={1,1,1,1};assert(f.trial.startDungeon(f.game,1,generation,1,owners,123)==CombatError::Ok);assert(!f.trial.engine().view().sandbox);
 std::cout<<"Sandbox: canonical monster catalogue, physical player-chosen/ambiguous foot binding, full board, free shared talents/items, normal paused/live guards, active real Worker and dungeon isolation passed\n";
}

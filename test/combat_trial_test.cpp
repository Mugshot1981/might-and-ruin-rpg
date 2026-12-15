#include "combat_fixture.h"
#include "combat_trial.h"
using namespace rpg;
static const char* keys[]={"10000000000000000000000000000001","20000000000000000000000000000002",
                          "30000000000000000000000000000003","40000000000000000000000000000004"};
static void scenario(uint8_t heroes) {
  CombatFixture f(heroes);f.put(heroes+2,12,3);GameSession game;uint8_t player=0;
  for(uint8_t n=0;n<heroes;++n)require(game.join(keys[n],player)==SessionError::Ok,"Register real phone identities");
  require(game.create(1,0,heroes)==SessionError::Ok,"Create the requested hero party");
  for(uint8_t n=0;n<heroes;++n) {
    require(game.claim(n+1,1,n+1)==SessionError::Ok,"Claim hero");
    require(game.beginBinding(n+1,1,n+1)==SessionError::Ok,"Begin hero binding");
    require(game.confirmBinding(n+1,1,n+1,f.seeds[n].tile,f.seeds[n].pattern,f.board)==SessionError::Ok,"Bind hero physically");
  }
  CombatTrial trial;trial.update(game,f.board,0);const uint8_t first=heroes+1,second=heroes+2;
  auto rev=[&](){return trial.engine().view().revision;};
  require(trial.enemyCount()==2 && trial.enemyId(0)==first && trial.enemyId(1)==second,"Room data supplies mobs after actual hero IDs");
  require(trial.bindStart(game,1,1,rev(),1)==CombatError::Invalid,"A hero ID cannot be rebound as an enemy");
  require(trial.bindStart(game,1,1,rev(),first)==CombatError::Ok,"The maker starts binding a selected mob");
  require(trial.bindStart(game,1,1,rev(),second)==CombatError::BindingBusy,"Mob bindings cannot overlap");
  require(trial.bindConfirm(game,2,1,rev(),first,18,first,f.board)==CombatError::NotHost,"Another phone cannot replace a mob");
  require(trial.bindConfirm(game,1,1,rev(),first,f.seeds[0].tile,1,f.board)==CombatError::PatternUsed,"A hero and mob cannot share one pattern");
  require(trial.bindConfirm(game,1,1,rev(),first,18,first,f.board)==CombatError::Ok,"Bind first mob");
  require(trial.start(game,1,1,rev(),456,f.board,0)==CombatError::NotReady,"Every configured mob must be bound before start");
  require(trial.bindStart(game,1,1,rev(),second)==CombatError::Ok,"Begin second mob binding");
  require(trial.bindConfirm(game,1,1,rev(),second,18,first,f.board)==CombatError::PatternUsed,"Mobs cannot share patterns");
  require(trial.bindConfirm(game,1,1,rev(),second,12,second,f.board)==CombatError::Ok,"Bind second mob");
  trial.update(game,f.board,0);
  require(trial.enemySighting(first).tile==18 && trial.enemySighting(second).tile==12,"Mobs follow real observations");
  const auto before=rev();require(trial.start(game,1,1,before,456,f.board,0)==CombatError::Ok,"Start room");
  require(trial.locked() && trial.engine().view().partySize==heroes && trial.engine().view().unitCount==heroes+2,"Only heroes determine party scaling");
  const uint32_t hp[]={15,30,45,60},damage[]={5,10,12,15};
  for(uint8_t id:{first,second}) {
    const auto& enemy=trial.engine().view().units[id-1];
    require(enemy.hp==hp[heroes-1] && enemy.stats.damage==damage[heroes-1] && !enemy.controller && enemy.ai==CombatAi::Melee,
            "Each mob receives its profile scaled to the chosen party");
  }
  require(trial.bindStart(game,1,1,rev(),first)==CombatError::Locked,"Cannot rebind during combat");
  require(trial.stop(game,1,1,before)==CombatError::Stale,"Old Stop cannot discard newer state");
  require(trial.stop(game,1,1,rev())==CombatError::Ok && !trial.locked(),"Maker may prepare another trial");
  require(trial.enemyPattern(first)==first && trial.enemyPattern(second)==second && game.hero(1)->pattern==1,"Stopping preserves bindings");
  require(trial.unbind(game,1,1,rev(),second)==CombatError::Ok && trial.enemyPattern(first)==first && !trial.enemyPattern(second),"Unbind only selected mob");
  require(trial.bindStart(game,1,1,rev(),second)==CombatError::Ok &&
          trial.bindConfirm(game,1,1,rev(),second,12,second,f.board)==CombatError::Ok,"Rebind selected mob");
  f.put(12,0,0);require(trial.start(game,1,1,rev(),1,f.board,0)==CombatError::NotReady,"Extra pieces prevent start");f.put(12,-1,0);
  f.board[f.seeds[0].tile].fresh=false;
  require(trial.start(game,1,1,rev(),1,f.board,0)==CombatError::NotReady,"Offline hero prevents start");f.board[f.seeds[0].tile].fresh=true;
  require(game.beginBinding(1,1,1)==SessionError::Ok,"Hero pairing remains available in setup");
  require(trial.bindStart(game,1,1,rev(),first)==CombatError::BindingBusy,"Hero and mob pairing cannot overlap");
  require(game.cancelBinding(1,1,1)==SessionError::Ok,"Cancel hero pairing");
  require(game.create(1,1,2)==SessionError::Ok,"Create new session");trial.update(game,f.board,0);
  require(!trial.enemyPattern(3) && !trial.enemyPattern(4) && !trial.binding() && !trial.locked(),"New session clears all old mob bindings and combat");
}
int main() {scenario(1);scenario(2);scenario(3);scenario(4);std::cout<<"Combat trial integration checks passed\n";}

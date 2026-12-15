#include "support/combat_fixture.h"
#include "combat_trial.h"
using namespace rpg;
// Failure caught: the room adapter replaces the first mob when a second piece is paired.
static void two_mob_room() {
  CombatFixture f;f.put(4,25,4);GameSession game;uint8_t player=0;
  require(game.join("10000000000000000000000000000001",player)==SessionError::Ok,"Register host");
  require(game.create(1,0,2)==SessionError::Ok,"Create two heroes");
  for(uint8_t h=1;h<=2;++h) {
    require(game.claim(1,1,h)==SessionError::Ok,"Claim hero");
    require(game.beginBinding(1,1,h)==SessionError::Ok,"Start hero pairing");
    require(game.confirmBinding(1,1,h,f.seeds[h-1].tile,h,f.board)==SessionError::Ok,"Pair hero");
  }
  CombatTrial trial;trial.update(game,f.board,0);
  for(uint8_t n=0;n<2;++n) {
    require(trial.bindStart(game,1,1,trial.engine().view().revision,n+3)==CombatError::Ok,"Pair next monster");
    require(trial.bindConfirm(game,1,1,trial.engine().view().revision,n+3,n?25:18,n+3,f.board)==CombatError::Ok,"Confirm monster");
  }
  require(trial.start(game,1,1,trial.engine().view().revision,123,f.board,0)==CombatError::Ok,
          "A configured room must retain both mob bindings and start with both physical pieces");
  require(trial.enemyPattern(3)==3 && trial.enemyPattern(4)==4 && trial.engine().view().unitCount==4,
          "Each configured mob owns its own pattern independently of hero slots");
}
// Failure caught: registration/turn order depends on two entries, a fixed ID or a specific mob name.
static void configured_room(uint8_t heroes,uint8_t count) {
  CombatFixture f(heroes);for(auto& t:f.board)t.match=PatternMatch();
  MobDefinition sentry=goblinWarriorProfile();sentry.type="test-sentry";sentry.name="Stone Sentry";sentry.labelPrefix="S";
  for(auto& stats:sentry.partyStats)stats=CombatStats(175,7,9);
  MobDefinition stalker=goblinWarriorProfile();stalker.type="test-stalker";stalker.name="Ash Stalker";stalker.labelPrefix="A";
  for(auto& stats:stalker.partyStats)stats=CombatStats(230,9,-2);
  const MobDefinition* mobs[COMBAT_MAX_UNITS]={};
  for(uint8_t i=0;i<count;++i)mobs[i]=i%3==1 ? &sentry : i%3==2 ? &stalker : &goblinWarriorProfile();
  CombatTrial trial(EncounterDefinition{mobs,count});GameSession game;uint8_t player=0;
  require(game.join("10000000000000000000000000000001",player)==SessionError::Ok,"Register test host");
  require(game.create(1,0,heroes)==SessionError::Ok,"Create configured party");
  for(uint8_t h=1;h<=heroes;++h) {
    f.put(h,h-1,0);require(game.claim(1,1,h)==SessionError::Ok,"Claim configured hero");
    require(game.beginBinding(1,1,h)==SessionError::Ok,"Begin configured hero binding");
    require(game.confirmBinding(1,1,h,h-1,h,f.board)==SessionError::Ok,"Bind configured hero");
  }
  for(uint8_t i=0;i<count;++i)f.put(heroes+i+1,heroes+i,3);
  trial.update(game,f.board,0);require(trial.enemyCount()==count,"Encounter count is data, not a two-goblin limit");
  for(uint8_t i=0;i<count;++i) {
    const uint8_t actor=heroes+i+1;const auto revision=trial.engine().view().revision;
    require(trial.bindStart(game,1,1,revision,actor)==CombatError::Ok,"Bind arbitrary encounter entry");
    require(trial.bindConfirm(game,1,1,trial.engine().view().revision,actor,heroes+i,actor,f.board)==CombatError::Ok,"Confirm arbitrary encounter entry");
  }
  require(trial.start(game,1,1,trial.engine().view().revision,456,f.board,0)==CombatError::Ok,"Start arbitrary valid encounter");
  const auto& state=trial.engine().view();require(state.unitCount==heroes+count && state.partySize==heroes,"Every configured unit receives an initiative entry");
  for(uint8_t i=0;i<count;++i) {
    const auto& u=state.units[heroes+i];
    require(u.id==heroes+i+1 && u.pattern==heroes+i+1 && u.team==CombatTeam::Enemy && !u.controller,"Mob identity is independent of its type and controller");
    if(i%3==1)require(u.hp==175 && u.stats.damage==7 && u.stats.initiative==9,"A different mob profile retains its own stats");
    if(i%3==2)require(u.hp==230 && u.stats.damage==9 && u.stats.initiative==-2,"A third profile does not inherit another type's stats");
  }
  require(trial.stop(game,1,1,state.revision)==CombatError::Ok,"Stop arbitrary encounter");
  for(uint8_t i=0;i<count;++i)require(trial.enemyPattern(heroes+i+1)==heroes+i+1,"Stopping retains every configured binding");
}
static void invalid_encounter() {
  CombatFixture f;GameSession game;uint8_t player=0;
  require(game.join("10000000000000000000000000000001",player)==SessionError::Ok,"Register invalid-room host");
  require(game.create(1,0,2)==SessionError::Ok,"Create invalid-room party");
  const MobDefinition* mobs[]={&goblinWarriorProfile()};
  for(uint8_t count:{uint8_t(0),uint8_t(11),uint8_t(255)}) {
    CombatTrial trial(EncounterDefinition{mobs,count});trial.update(game,f.board,0);
    require(!trial.enemyCount(),"An invalid count is rejected before indexing definition data");
    require(trial.start(game,1,1,trial.engine().view().revision,1,f.board,0)==CombatError::NotReady,"An invalid room cannot start");
  }
  f.seeds[4].ai=CombatAi::None;
  require(f.engine.start(f.seeds,3,1,f.board,0)==CombatError::Invalid,"Unsupported AI is rejected instead of starting an inert monster");
}
int main() {
  two_mob_room();configured_room(1,1);configured_room(1,2);configured_room(2,1);configured_room(2,3);configured_room(2,10);configured_room(4,8);invalid_encounter();
  std::cout<<"Mob encounter checks: variable counts, mixed profiles, physical capacity and isolated bindings passed\n";
}

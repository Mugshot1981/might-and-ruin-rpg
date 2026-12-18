#include "combat_fixture.h"
#include "combat_trial.h"
#include <cassert>
using namespace rpg;
int main(){
 TileObservation board[TILE_COUNT];for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
 GameSession game;uint8_t owner=0;assert(game.join("1234567890abcdef1234567890abcdef",owner)==SessionError::Ok);assert(game.join("2234567890abcdef1234567890abcdef",owner)==SessionError::Ok&&owner==2);CombatTrial trial;uint8_t owners[]={1,2,1,1};assert(trial.startDungeon(game,1,0,2,owners,123)==CombatError::Ok);uint32_t now=0;
 auto tick=[&](){game.observe(board);trial.update(game,board,++now);};auto put=[&](int pattern,int tile,int face){for(auto& p:board)if(p.match.patternId==pattern)p.match=PatternMatch();if(tile>=0){board[tile].match.kind=MatchKind::Known;board[tile].match.patternId=pattern;board[tile].match.facing=face;}};
 tick();for(int n=0;n<20&&trial.dungeon().stage()==DungeonStage::Place;++n){const auto p=trial.dungeon().placement();put(p.pattern,p.tile,p.facing<0?0:p.facing);tick();}
 auto& e=trial.engine();auto& s=const_cast<CombatState&>(e.view());
 // Isolate door eligibility: a quiet room, one hero at the door, the other at the original start.
 for(auto& u:s.units){if(u.id&&u.team==CombatTeam::Enemy){u.hp=0;u.removed=true;put(u.pattern,-1,0);}}
 s.units[0].tile=trial.dungeon().definition().exit;put(1,s.units[0].tile,s.units[0].facing);tick();
 assert(trial.dungeon().canLeave(e)&&"One hero at the door must suffice; the other hero need not gather.");
 auto question=trial.dungeon().interaction();assert(question.kind==DungeonInteractionKind::Door&&question.actor==1&&trial.dungeon().canRespond(e,1)&&!trial.dungeon().canRespond(e,2));
 assert(trial.dungeon().respond(e,2,1,s.revision,question.id,true)==CombatError::NotOwner);
 assert(trial.dungeon().respond(e,2,2,s.revision,question.id,true)==CombatError::NotOwner);
 assert(trial.dungeon().respond(e,1,1,s.revision-1,question.id,true)==CombatError::Stale);
 assert(trial.dungeon().respond(e,1,1,s.revision,question.id+1,true)==CombatError::Stale);
 assert(trial.dungeon().respond(e,1,1,s.revision,question.id,false)==CombatError::Ok);tick();for(int n=0;n<8;++n)tick();assert(!trial.dungeon().interaction().active());
 const int facing=(s.units[0].facing+1)%6;put(1,s.units[0].tile,facing);tick();assert(!trial.dungeon().interaction().active());
 int away=-1;for(int d=0;d<6;++d){int t=skillStep(e.geometry(),trial.dungeon().definition().exit,d);if(t>=0&&t!=s.units[1].tile){away=t;break;}}assert(away>=0);put(1,away,facing);tick();assert(s.units[0].tile==away);
 if(s.active==2){assert(e.endTurn(2,2,s.revision)==CombatError::Ok);tick();}assert(s.active==1);put(1,trial.dungeon().definition().exit,facing);tick();question=trial.dungeon().interaction();assert(question.active()&&question.actor==1);
 board[0].fresh=false;tick();const auto hp=s.units[0].hp;assert(trial.dungeon().respond(e,1,1,s.revision,question.id,true)==CombatError::Blocked&&trial.dungeon().roomIndex()==0&&s.units[0].hp==hp);board[0].fresh=true;tick();
 assert(trial.dungeon().respond(e,1,1,s.revision,question.id,false)==CombatError::Ok);put(1,away,facing);tick();
 // The next hero entering the same door gets a new owned question.
 s.units[1].tile=trial.dungeon().definition().exit;put(3,s.units[1].tile,s.units[1].facing);tick();question=trial.dungeon().interaction();assert(question.actor==2&&trial.dungeon().canRespond(e,2)&&!trial.dungeon().canRespond(e,1));
 const auto previous=e.captureDungeonParty();assert(trial.dungeon().respond(e,2,2,s.revision,question.id,true)==CombatError::Ok&&trial.dungeon().roomIndex()==1&&trial.dungeon().stage()==DungeonStage::Clear);
 assert(trial.dungeon().respond(e,2,2,e.view().revision,question.id,true)==CombatError::Stale);
 for(auto& t:board){t.match=PatternMatch();}tick();for(int n=0;n<20&&trial.dungeon().stage()==DungeonStage::Place;++n){const auto p=trial.dungeon().placement();put(p.pattern,p.tile,p.facing<0?0:p.facing);tick();}assert(e.view().units[0].hp==previous.heroes[0].hp&&e.characterEquipment(1).quantity(0)==3);
 std::cout<<"Dungeon context: one-door party transition, owned Yes/No, no poll/facing repeat, physical reentry, other hero, certainty, stale replay and HP/stock carry passed\n";
}

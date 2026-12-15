#include "combat_fixture.h"
#include "quick_trial.h"
#include <cassert>
using namespace rpg;
int main(){
 CombatFixture f(2);for(auto& t:f.board)t.match=PatternMatch();f.put(1,11,0);f.put(3,14,1);f.put(10,18,3);
 assert(inspectQuickTrial(f.board).ready);
 GameSession game;CombatTrial trial;const char* key="1234567890abcdef1234567890abcdef";
 const auto original=f.board[0];f.board[0].fresh=false;
 assert(startQuickTrial(game,trial,key,0,f.board,1,0)==CombatError::NotReady);
 assert(game.controllerCount()==0&&game.heroCount()==0);
 f.board[0]=original;
 assert(startQuickTrial(game,trial,key,0,f.board,1,0)==CombatError::Ok);
 assert(game.heroCount()==2&&game.controllerFor(key)==1);
 assert(game.hero(1)->pattern==1&&game.hero(2)->pattern==3&&game.hero(2)->controller==1);
 assert(trial.enemyPattern(3)==10&&trial.engine().view().units[2].hp==18&&trial.engine().view().units[0].hp==12);
 assert(startQuickTrial(game,trial,key,game.generation(),f.board,1,0)==CombatError::Locked);
 trial.stop(game,1,game.generation(),trial.engine().view().revision);
 assert(startQuickTrial(game,trial,"abcdef1234567890abcdef1234567890",game.generation(),f.board,1,0)==CombatError::NotHost);
 assert(startQuickTrial(game,trial,key,game.generation(),f.board,1,0)==CombatError::Ok);
 std::cout<<"Quick trial: exact calibrated patterns, all-cell certainty, atomic refusal, one-phone party and safe retry passed\n";
}

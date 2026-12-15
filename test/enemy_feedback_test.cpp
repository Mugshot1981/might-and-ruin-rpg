#include "combat_fixture.h"
#include "combat_feedback.h"
#include <cassert>
using namespace rpg;
static const int ledForFacing[6]={0,5,4,3,2,1};
struct Trial : CombatFixture {
 Trial(bool turn=false,bool boss=false):CombatFixture(1){
  seeds[0].tile=turn?skillStep(trialGeometry(),18,0):0;put(1,seeds[0].tile,0);
  seeds[4].stats.initiative=1000;seeds[4].facing=turn?(skillDirection(trialGeometry(),18,seeds[0].tile)+3)%6:3;seeds[4].ai=boss?CombatAi::SolarArcanist:CombatAi::Melee;
  if(boss){seeds[4].tile=36;}
  put(seeds[4].pattern,seeds[4].tile,seeds[4].facing);
  auto& other=seeds[5];other=seeds[4];other.id=6;other.pattern=4;other.tile=30;other.facing=3;other.stats.initiative=-200;other.ai=CombatAi::Melee;put(4,30,3);
  require(engine.start(seeds,3,123,board,0)==CombatError::Ok,"multi-enemy cue fixture starts");tick(700);
 }
 BoardOverlay render(){BoardOverlay out;const PieceSighting enemies[]={locatePiece(board,seeds[4].pattern),locatePiece(board,4)};combatFeedback(engine,enemies,2,out);return out;}
};
void facing(const BoardPixelHint& cue,int face){
 require(cue.active&&cue.individual,"Enemy destination must use six controlled pixels");
 for(int led=0;led<6;++led){const auto& c=cue.leds[led];
  if(led==ledForFacing[face])require(c.red==255&&c.green==255&&c.blue==255,"Facing is a fixed full-white pixel");
  else require(c.red<=64&&c.green<=64&&c.blue<=64,"The ring stays dim enough to read facing");
 }
}
int main(){
 {Trial t;const auto motion=t.engine.view().pending;require(motion.active()&&motion.kind==CombatAction::Move,"real AI requests movement");
  auto first=t.render();facing(first.tiles[motion.to],motion.facing);t.tick(180);auto next=t.render();
  bool changed=false;for(int led=0;led<6;++led){const auto& a=first.tiles[18].leds[led];const auto& b=next.tiles[18].leds[led];changed|=a.red!=b.red||a.green!=b.green||a.blue!=b.blue;}
  require(changed,"The requested enemy's source glow travels around its hex");
  require(first.tiles[30].red==next.tiles[30].red&&first.tiles[30].green==next.tiles[30].green,"Other enemies keep their own stable cues");
  const auto ap=t.engine.view().ap;t.put(t.seeds[4].pattern,-1,0);t.tick();next=t.render();
  require(!next.tiles[18].active,"The source glow stops after confirmed lifting");facing(next.tiles[motion.to],motion.facing);
  t.put(t.seeds[4].pattern,motion.to,motion.facing);t.tick();require(!t.engine.view().pending.active()&&t.engine.view().units[4].tile==motion.to&&t.engine.view().units[4].facing==motion.facing&&(t.engine.view().active!=5||t.engine.view().ap==ap-motion.cost),"Only correct placement resolves normal movement");
 }
 {Trial t(true);const auto motion=t.engine.view().pending;require(motion.kind==CombatAction::Turn,"real AI requests turning");
  facing(t.render().tiles[motion.to],motion.facing);t.tick(180);facing(t.render().tiles[motion.to],motion.facing);
 }
 {Trial t;const auto motion=t.engine.view().pending;t.board[18].fresh=false;t.tick();const auto out=t.render();
  require(t.engine.view().block==CombatBlock::Sensors||t.engine.view().block==CombatBlock::Moving,"Unknown readings remain blocked");
  require(!out.tiles[motion.to].active,"No destination cue overrides an uncertain source reading");
 }
 {Trial t;const auto motion=t.engine.view().pending;t.put(4,-1,0);t.tick();const auto out=t.render();
  require(t.engine.view().block==CombatBlock::Restore&&t.engine.view().blockedActor==6,"Moving another enemy keeps its restoration instruction");
  require(!out.tiles[motion.to].active&&out.tiles[30].active,"Wrong-enemy recovery replaces the normal destination cue");
 }
 {Trial t;const auto motion=t.engine.view().pending;const auto ap=t.engine.view().ap;t.board[motion.to].fresh=false;t.tick();const auto out=t.render();
  require(!out.tiles[motion.to].active&&t.engine.view().ap==ap,"An uncertain destination must not look ready for placement");
 }
 {Trial t;const auto motion=t.engine.view().pending;t.board[1].match=t.board[18].match;t.tick();
  require(!t.render().tiles[motion.to].active,"Duplicate patterns suppress the destination cue");
  t.board[1].match=PatternMatch();t.tick();facing(t.render().tiles[motion.to],motion.facing);
 }
 {Trial t(false,true);require(t.engine.view().skills.intent.step==BossStep::Move,"Boss announces its existing move");t.tick(1800);
  const auto motion=t.engine.view().skills.motion;require(motion.actor==5,"Boss placement is committed after the announcement");facing(t.render().tiles[motion.to],motion.facing);
 }
 std::cout<<"Enemy feedback: exact multi-enemy actor, travelling source, fixed facing, confirmed lift/land, sensor priority and boss placement passed\n";
}

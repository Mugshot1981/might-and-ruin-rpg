#include "combat_engine.h"
#include "combat_profile.h"
#include "brakk_rules.h"
#include "combat_feedback.h"
#include <cassert>
#include <iostream>
using namespace rpg;
struct Trial {
 TileObservation board[TILE_COUNT];CombatUnit seeds[COMBAT_MAX_UNITS];CombatEngine e{trialGeometry()};uint32_t now=0;
 Trial(TalentMask talents,int origin=18,int target=11,bool practice=true,int friendTile=-1,uint32_t enemyHp=200){
  for(auto& t:board)t.fresh=t.observed=t.calibrationReady=true;
  BrakkProfile profile(6,false,practice,200);profile.customTalents=true;profile.selectedTalents=talents;assert(profile.valid());
  auto& h=seeds[0];h.id=1;h.controller=1;h.characterId=1;h.pattern=1;h.tile=origin;h.facing=skillDirection(trialGeometry(),origin,target);h.stats=brakkHeroStats(profile);h.stats.initiative=100;
  auto& r=seeds[1];r.id=2;r.pattern=10;r.team=CombatTeam::Enemy;r.ai=CombatAi::Melee;r.tile=target;r.facing=skillDirection(trialGeometry(),target,origin);r.stats=CombatStats(enemyHp,20,0,20,10);r.experience=8;
  if(friendTile>=0){auto& ally=seeds[2];ally.id=3;ally.controller=2;ally.characterId=3;ally.pattern=3;ally.tile=friendTile;ally.facing=0;ally.stats=brakkHeroStats(profile);ally.stats.initiative=90;put(3,friendTile,0);}
  put(1,origin,h.facing);put(10,target,r.facing);assert(e.start(seeds,friendTile>=0?3:2,123,board,now,CombatRuleset::BrakkTrial,profile,brakkTrialCurve())==CombatError::Ok);
 }
 void put(int pattern,int tile,int face){for(auto& t:board)if(t.match.patternId==pattern)t.match=PatternMatch();if(tile>=0){auto& t=board[tile];t.match.kind=MatchKind::Known;t.match.patternId=pattern;t.match.facing=face;}}
 void tick(uint32_t add=1){now+=add;e.observe(board,now);}
 void end(){assert(e.endTurn(1,1,e.view().revision)==CombatError::Ok);}
 void strike(Skill skill=Skill::Sword,int error=180){
  assert(e.previewSkill(1,1,skill,e.view().revision)==CombatError::Ok);const auto run=e.view().skills.run;
  const auto& hero=e.view().units[0];const auto& enemy=e.view().units[1];
  const int centre=skill==Skill::Sword?((skillDirection(trialGeometry(),hero.tile,enemy.tile)-run.facing+6)%6)*400+200:(skillDistance(trialGeometry(),hero.tile,enemy.tile)-1)*400+200;
  now=run.starts+centre+error;assert(e.hitSkill(1,1,e.view().revision,now,now)==CombatError::Ok);
 }
 void follow(){const auto p=e.view().pending;if(p.active())put(e.view().units[p.actor-1].pattern,p.to,p.facing);tick(700);}
};
int main(){
 {Trial t(talentBit(Talent::Fracture));t.strike(Skill::Faultline);assert(t.e.view().units[1].hp==183);
  t.end();assert(t.e.view().active==1);t.strike();assert(t.e.view().units[1].hp==163); // +20% raw, consumed once.
  t.end();t.strike();assert(t.e.view().units[1].hp==146);
 }
 {Trial t(talentBit(Talent::Fracture));t.strike(Skill::Faultline);t.end();t.end();t.strike();assert(t.e.view().units[1].hp==166);}
 {Trial t(talentBit(Talent::Fracture));t.strike(Skill::Faultline,400);assert(t.e.view().units[1].hp==187);t.end();t.strike();assert(t.e.view().units[1].hp==170);}
 {Trial t(talentBit(Talent::Upheaval));t.strike(Skill::Faultline);t.tick();const auto m=t.e.view().skills.motion;
  assert(m.actor==2&&m.from==11&&m.to==4&&m.facing==t.seeds[1].facing);assert(t.e.view().ap==1&&t.e.view().units[1].hp==183);
  assert(t.e.endTurn(1,1,t.e.view().revision)==CombatError::Blocked);
  t.put(10,m.to,(m.facing+1)%6);t.tick();assert(t.e.view().skills.motion.actor==2&&t.e.view().ap==1);
  t.put(10,m.to,m.facing);t.board[m.to].fresh=false;t.tick();assert(t.e.view().skills.motion.actor==2);
  t.board[m.to].fresh=true;t.tick();assert(!t.e.view().skills.motion.actor&&t.e.view().units[1].tile==4&&t.e.view().units[1].facing==m.facing&&t.e.view().ap==1);
  assert(t.e.view().skills.ready[0][10]==4&&t.e.view().damageSequence==1);
 }
 {Trial t(talentBit(Talent::Upheaval));t.board[4].fresh=false;t.strike(Skill::Faultline);t.tick();assert(t.e.view().units[1].tile==11&&t.e.view().ap==1);
  t.board[4].fresh=true;t.tick();assert(t.e.view().skills.motion.actor==2);
 }
 {Trial t(talentBit(Talent::Upheaval),18,11,true,4);t.strike(Skill::Faultline);t.tick();
  assert(!t.e.view().skills.motion.actor&&t.e.view().units[1].tile==11&&t.e.view().units[1].hp==183);
  assert(t.e.view().units[2].hp==100&&t.e.view().ap==1); // Occupied landing causes no collision or allied damage.
 }
 {Trial t(talentBit(Talent::Upheaval));t.strike(Skill::Faultline);t.board[4].match=t.board[11].match;t.tick();
  assert(t.e.view().units[1].tile==11&&t.e.view().ap==1&&!t.e.view().skills.motion.actor);
  assert(t.e.endTurn(1,1,t.e.view().revision)==CombatError::Blocked);
  t.board[4].match=PatternMatch();t.tick();assert(t.e.view().skills.motion.actor==2);
 }
 {Trial t(talentBit(Talent::Aftershock));t.strike(Skill::Faultline);assert(t.e.view().units[1].hp==183);t.end();
  assert(t.e.view().ap==2&&!t.e.view().attacked);assert(t.e.previewSkill(1,1,Skill::Sword,t.e.view().revision)==CombatError::Blocked);
  assert(t.e.previewRange(1,1,Skill::Faultline,t.e.view().revision)==CombatError::Blocked);
  t.board[4].fresh=false;t.tick(1500);assert(t.e.view().units[1].hp==183);t.board[4].fresh=true;t.tick();
  assert(t.e.view().units[1].hp==175&&t.e.view().ap==2&&!t.e.view().attacked);
  const auto events=t.e.view().damageSequence;t.tick(2000);assert(t.e.view().damageSequence==events);
 }
 {Trial t(talentBit(Talent::Aftershock),18,11,true,-1,25);t.strike(Skill::Faultline);t.end();t.tick(1100);
  assert(t.e.view().phase==CombatPhase::Won&&t.e.view().units[1].hp==0&&t.e.characterProgress(1).xp==8);
  assert(t.e.view().damageEvents[1].talent==static_cast<uint8_t>(Talent::Aftershock));
  t.tick(5000);assert(t.e.characterProgress(1).xp==8&&t.e.view().damageSequence==2);
 }
 {Trial t(talentBit(Talent::Aftershock),18,11,true,4);t.strike(Skill::Faultline);t.end();
  // Ally acts before the next Brakk turn; ending this activation does not trigger Brakk's echo early.
  assert(t.e.view().active==3);assert(t.e.endTurn(2,3,t.e.view().revision)==CombatError::Ok);t.tick(1100);
  assert(t.e.view().units[2].hp==100&&t.e.view().units[1].hp==175&&t.e.view().ap==2);
 }
 {Trial t(talentBit(Talent::Aftershock)|talentBit(Talent::Fracture));t.strike(Skill::Faultline);t.end();t.tick(1100);
  assert(t.e.view().units[1].hp==175);t.strike();assert(t.e.view().units[1].hp==155); // Echo did not consume the direct-hit mark.
 }
 {Trial t(talentBit(Talent::Aftershock)|talentBit(Talent::Upheaval),32,11);t.strike(Skill::Faultline);t.tick();const auto m=t.e.view().skills.motion;
  assert(m.to==4);t.put(10,m.to,m.facing);t.tick();t.end();t.tick(1100);assert(t.e.view().units[1].hp==183); // Pushed beyond the original echo line.
 }
 {Trial t(talentBit(Talent::Breach)|talentBit(Talent::ImpactGuard),32,22,false);
  assert(t.e.previewSkill(1,1,Skill::Breach,t.e.view().revision)==CombatError::Ok);
  t.put(1,18,skillDirection(trialGeometry(),18,22));t.tick();t.end();
  for(int n=0;n<40&&t.e.view().active!=1;++n){t.follow();}
  assert(t.e.view().active==1&&t.e.view().units[0].hp==89);
  t.end();for(int n=0;n<40&&t.e.view().active!=1;++n){t.follow();}
  assert(t.e.view().units[0].hp==75);
 }
 {CharacterProgress hero;assert(hero.gain(24,brakkTrialCurve())&&hero.level==2&&hero.points==1);
  assert(hero.learn(2)==TalentPurchase::Ok&&hero.points==0&&hero.talents==talentBit(Talent::Fracture));
  assert(hero.gain(23,brakkTrialCurve())&&hero.level==2&&hero.points==0);
  assert(hero.gain(1,brakkTrialCurve())&&hero.level==3&&hero.points==1);
  assert(hero.gain(96,brakkTrialCurve())&&hero.level==7&&hero.points==5);
  assert(talentPurchase(0,1,5)==TalentPurchase::Prerequisite);
 }
 assert(rpgDamage(20,750,20,false,false,false,true)==9); // Round once:13 rounded first and then75% would incorrectly give10.
 assert(rpgDamage(UINT32_MAX,UINT16_MAX,0,true,true,true,true)==UINT32_MAX);
 std::cout<<"Warrior talents: Fracture raw bonus/one-use/expiry/orange, sensor-confirmed Upheaval/facing/AP, Aftershock wait/certainty/one-use/no AP/no procs, spatial combination, Impact Guard and accelerated test XP curve passed\n";
}

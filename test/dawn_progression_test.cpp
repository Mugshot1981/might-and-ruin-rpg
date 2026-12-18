#include "dawn_fixture.h"
static void budget(DawnFixture& f){auto& p=const_cast<CharacterProgress&>(f.engine.characterProgress(1));assert(p.gain(24*20,brakkTrialCurve()));}
static void buy(DawnFixture& f,uint8_t id){auto& e=f.engine;assert(e.learnTalent(1,1,id,e.view().revision)==CombatError::Ok);}
static void power(DawnFixture& f,uint8_t ranks){buy(f,9);for(uint8_t n=0;n<ranks;++n)buy(f,24);}
static void gates(){
 DawnFixture f;auto& e=f.engine;assert(!e.skillLearned(1,Skill::MendingLight));budget(f);const auto points=e.talentPoints(1);const auto hp=e.view().units[0].hp;
 assert(e.learnTalent(1,1,8,e.view().revision)==CombatError::TalentPrerequisite);
 assert(e.learnTalent(1,1,10,e.view().revision)==CombatError::TalentPrerequisite);
 assert(e.learnTalent(1,1,24,e.view().revision)==CombatError::TalentPrerequisite);
 buy(f,9);assert(e.talentPoints(1)==points-1&&e.skillLearned(1,Skill::MendingLight));
 for(int rank=1;rank<=3;++rank){buy(f,24);assert(talentRank(e.talentsFor(1),24)==rank);if(rank<3){assert(e.learnTalent(1,1,8,e.view().revision)==CombatError::TalentPrerequisite);assert(e.learnTalent(1,1,10,e.view().revision)==CombatError::TalentPrerequisite);}}
 assert(e.learnTalent(1,1,24,e.view().revision)==CombatError::TalentKnown);
 buy(f,8);buy(f,10);assert(e.skillLearned(1,Skill::Sunlance)&&e.skillLearned(1,Skill::DazzlingLight));
 assert(e.talentPoints(1)==points-6&&e.view().units[0].hp==hp&&e.talentsFor(2)==0);
 assert(e.learnTalent(2,1,13,e.view().revision)==CombatError::NotOwner);
 assert(e.learnTalent(1,1,13,e.view().revision-1)==CombatError::Stale);
 assert(validTalentMask(e.talentsFor(1))&&!validTalentMask(talentBit(8)));
}
static void healing(){
 const uint32_t normal[]={8,8,9,9},critical[]={12,13,13,14};
 for(uint8_t rank=0;rank<=3;++rank)for(bool crit:{false,true}){
  DawnFixture f;budget(f);power(f,rank);auto& e=f.engine;auto& s=const_cast<CombatState&>(e.view());s.units[0].hp=20;e.beginDungeonCombat(1,false);
  f.aim(1,Skill::MendingLight,1);f.hit(1,crit?1600:1800);
  assert(s.units[0].hp==20+(crit?critical[rank]:normal[rank]));assert(s.ap==1&&!s.attacked&&s.skills.ready[0][13]==s.skills.turns[0]+3);
 }
 // Warmth's 7.5HP orange result at +10% is8.25 ->8, not round(8*1.1)=9.
 DawnFixture f;budget(f);power(f,2);buy(f,13);auto& e=f.engine;auto& s=const_cast<CombatState&>(e.view());s.units[0].hp=20;e.beginDungeonCombat(1,false);f.aim(1,Skill::MendingLight,1);f.hit(1,1861);assert(s.units[0].hp==28);
}
static void beam(){
 for(uint32_t ward:{0u,15u,37u,100u}){DawnFixture f;budget(f);power(f,3);buy(f,8);auto& e=f.engine;auto& s=const_cast<CombatState&>(e.view());s.units[4].stats.ward=ward;e.beginDungeonCombat(1,false);const auto hp=s.units[4].hp;f.aim(1,Skill::Sunlance,5);f.hit(1);
  const uint64_t n=uint64_t(14)*1500*115,d=1000*(ward+100);assert(hp-s.units[4].hp==(n+d/2)/d);assert(s.ap==1&&s.attacked&&s.skills.ready[0][12]==s.skills.turns[0]+1);
 }
 uint32_t weapon=0;for(uint8_t rank=0;rank<=3;++rank){DawnFixture f;budget(f);power(f,rank);auto& e=f.engine;e.beginDungeonCombat(1,false);const auto hp=e.view().units[4].hp;assert(e.previewSkill(1,1,Skill::Sword,e.view().revision)==CombatError::Ok);f.hit(1,200);const auto damage=hp-e.view().units[4].hp;if(!rank)weapon=damage;assert(damage==weapon);}
}
static void refunds(){
 DawnFixture f;auto& e=f.engine;e.configureSandbox(uint16_t(1)<<4);assert(e.setSandboxLevel(1,1,20,e.view().revision)==CombatError::Ok);power(f,3);for(uint8_t id:{8,10,11,12,15,16})buy(f,id);buy(f,13);buy(f,14);
 assert(e.removeSandboxTalent(1,1,24,e.view().revision)==CombatError::Ok);
 assert(talentRank(e.talentsFor(1),24)==2&&e.skillLearned(1,Skill::MendingLight)&&!e.skillLearned(1,Skill::Sunlance)&&!e.skillLearned(1,Skill::DazzlingLight));
 assert((e.talentsFor(1)&(talentBit(13)|talentBit(14)))==(talentBit(13)|talentBit(14))&&e.talentPoints(1)+talentCount(e.talentsFor(1))==20);
 assert(e.removeSandboxTalent(1,1,9,e.view().revision)==CombatError::Ok&&e.talentsFor(1)==0&&e.talentPoints(1)==20);
}
int main(){gates();healing();beam();refunds();
 // Independent arbitrary-precision reference results at the integer limits.
 assert(rpgDamage(UINT32_MAX,UINT16_MAX,UINT32_MAX,true,true,true,false)==11324);
 assert(rpgDamage(UINT32_MAX,UINT16_MAX,UINT32_MAX,true,true,true,false,15)==13023);
 assert(rpgDamage(UINT32_MAX,UINT16_MAX,UINT32_MAX,true,true,true,true,15)==9767);
 assert(rpgDamage(UINT32_MAX,UINT16_MAX,UINT32_MAX,true,true,true,false,255)==40202);
 assert(rpgDamage(UINT32_MAX,UINT16_MAX,0,true,true,true,false,15)==UINT32_MAX);
 std::cout<<"Dawn progression: paid Heal root, three paid5%ranks/gates/cap, both spells, once-rounded actual heals/beam/Ward, unchanged weapon/AP/cooldowns, separate banks, owner/stale guards, cascade refunds and overflow bounds passed\n";
}

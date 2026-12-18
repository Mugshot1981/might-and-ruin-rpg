#pragma once
#include "combat_fixture.h"
#include "brakk_rules.h"
#include "combat_feedback.h"
#include <cassert>
#include <cstring>
using namespace rpg;
struct DawnFixture:CombatFixture {
 DawnFixture():CombatFixture(2){const auto g=trialGeometry();seeds[0].characterId=1;seeds[1].characterId=2;seeds[1].controller=1;seeds[4].tile=skillStep(g,seeds[0].tile,0);seeds[4].stats=CombatStats(200,5);put(seeds[4].pattern,seeds[4].tile,3);assert(engine.startDungeonRoom(g,seeds,3,123,board,0,nullptr,true)==CombatError::Ok);}
 void next(uint8_t actor){for(int n=0;n<20;++n){const auto& s=engine.view();if(s.active==actor&&!s.attacked&&s.ap==2)return;if(s.units[s.active-1].team==CombatTeam::Party)assert(engine.endTurn(1,s.active,s.revision)==CombatError::Ok);else engine.completeEnemyActivation();}assert(false);}
 void advance(uint8_t actor){assert(engine.endTurn(1,actor,engine.view().revision)==CombatError::Ok);next(actor);}
 void unlock(uint8_t actor,uint8_t id){auto& p=const_cast<CharacterProgress&>(engine.characterProgress(actor));if(p.level<20)p.gain(456-p.xp,brakkTrialCurve());const auto needs=talentRequirements(id,true);for(uint8_t n=1;n<=TALENT_COUNT;++n)if((needs&talentBit(n))&&!(engine.talentsFor(actor)&talentBit(n)))unlock(actor,n);if(!(engine.talentsFor(actor)&talentBit(id)))assert(engine.learnTalent(1,actor,id,engine.view().revision)==CombatError::Ok);}
 void aim(uint8_t actor,Skill skill,uint8_t target){assert(engine.previewSkill(1,actor,skill,engine.view().revision)==CombatError::Ok);assert(engine.view().skills.run.phase==SkillPhase::Aim);const auto unit=engine.view().units[target-1];const auto ap=engine.view().ap;put(unit.pattern,-1,0);tick();assert(engine.view().skills.run.target==target&&engine.view().ap==ap);put(unit.pattern,unit.tile,unit.facing);tick();assert(engine.view().skills.run.phase==SkillPhase::Timing&&engine.view().ap==ap);}
 void hit(uint8_t actor,int elapsed=-1){const auto skill=engine.view().skills.run.skill;if(elapsed<0)elapsed=dawnTiming(skill).peak;do{now=engine.view().skills.run.starts+elapsed;assert(engine.hitSkill(1,actor,engine.view().revision,now,now,engine.view().skills.run.starts)==CombatError::Ok);}while(skill==Skill::Sunlance&&engine.view().skills.run.phase==SkillPhase::Timing);}
};

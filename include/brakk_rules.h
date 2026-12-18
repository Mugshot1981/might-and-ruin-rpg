#pragma once
#include "trial_skills.h"
#include "talents.h"
namespace rpg {
struct ExecutionColor {uint8_t red=0,green=0,blue=0;};
const SkillDefinition& brakkSkillDefinition(Skill skill);
bool brakkSkillAllowed(Skill skill);
uint32_t brakkTimingDuration(Skill skill);
int faultlineError(uint8_t index,int32_t elapsed);
uint16_t executionPermille(int error);
uint8_t executionQuality(int error);
ExecutionColor executionColor(int error);
uint32_t rpgDamage(uint32_t power,uint16_t execution,uint32_t defense,bool rear=false,bool fullWeight=false,bool fractured=false,bool guarded=false,uint8_t powerBonus=0);
uint8_t dawnPowerBonus(TalentMask talents);
uint32_t dawnBasePower(Skill skill,TalentMask talents);
uint32_t dawnHealing(TalentMask talents,uint8_t quality);
}

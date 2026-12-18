#pragma once
#include <stdint.h>
#include <string.h>

namespace rpg {
using TalentMask=uint64_t;
enum class Talent : uint8_t {None=0,Breach=1,Fracture=2,Upheaval=3,Aftershock=4,FullWeight=5,ImpactGuard=6,Faultline=7,Sunlance=8,MendingLight=9,DazzlingLight=10,FocusedLight=11,SteadyBeam=12,Warmth=13,GentleReach=14,DeepGlare=15,LastingGlare=16,Armor=17,Armor2=18,Armor3=19,Health=20,Health2=21,Health3=22,Health4=23,SpellPower=24,SpellPower2=25,SpellPower3=26};
constexpr uint8_t TALENT_COUNT=26;
constexpr uint8_t TALENT_ARCHETYPE_LIMIT=2;
inline TalentMask talentBit(uint8_t id){return id>=1&&id<=64?TalentMask(1)<<(id-1):0;}
inline TalentMask talentBit(Talent id){return talentBit(static_cast<uint8_t>(id));}
inline uint8_t talentCount(TalentMask mask){uint8_t result=0;while(mask){mask&=mask-1;++result;}return result;}
struct TalentDefinition {
 uint8_t id;
 const char* key;const char* name;const char* description;const char* icon;const char* parent;
 TalentMask prerequisites;
 int16_t radius,angle;
 uint8_t skill;
 const char* branch;
};
inline const TalentDefinition* talentDefinition(uint8_t id){
 static const TalentDefinition nodes[]={
  {1,"breach","Breach","Move to a free hex up to 3 steps away. Your route can turn.\nCosts 1 AP. Ready again after 3 of your turns.\nTap Breach, then move your piece to a lit hex and choose its facing.","warrior-breach-01.webp","warrior",0,255,35,11,"warrior"},
  {2,"fracture","Fracture","When Faultline hits on green or bright green, it marks the enemy.\nThe next single-target attack from you or an ally deals 20% more damage to that enemy.\nThe mark ends after that attack or at the end of your next turn. Aftershock does not use it.","fracture-01.webp","faultline",0,378,-64,0,"warrior"},
  {3,"upheaval","Upheaval","When Faultline hits on green or bright green, push the surviving enemy 1 hex farther along the crack.\nIf that hex is blocked, the enemy stays put.\nMove the enemy piece to the lit hex. Keep it facing the same way.","upheaval-01.webp","faultline",0,430,-39,0,"warrior"},
  {4,"aftershock","Aftershock","Faultline leaves a crack behind. At the start of your next turn, enemies still on those same 3 hexes take half the damage of a green Faultline hit.\nAllies are safe. This second hit costs no AP and needs no timing tap.","aftershock-01.webp","faultline",0,400,-13,0,"warrior"},
  {5,"full-weight","Full Weight","Move at least 2 steps with Breach.\nYour next physical attack that turn deals 20% more damage. This includes Weapon Strike and Faultline.\nThe bonus ends when used or when your turn ends. It does not strengthen Aftershock.","full-weight-01.webp","breach",talentBit(Talent::Breach),415,20,0,"warrior"},
  {6,"impact-guard","Impact Guard","Using Breach protects you.\nThe next direct hit you take deals 25% less damage.\nThe protection ends after that hit or at the start of your next turn.","impact-guard-01.webp","breach",talentBit(Talent::Breach),410,54,0,"warrior"},
  {7,"faultline","Faultline","Strike enemies on the 3 hexes straight ahead. Stop the travelling green pulse for a stronger hit. Allies are safe.\nCosts 1 AP. Ready after 3 of your turns.","warrior-faultline-01.webp","armor",talentBit(Talent::Armor3),255,-35,10,"warrior"},
  {8,"sunlance","Solar Beam","Strike one enemy in your forward fan, up to 3 hexes away, with 14 base magic power before Spell Power and Ward.\nLift and replace your target. Three golden rays travel to your caster, one after another. Tap once as each ray reaches the caster. Three perfect taps give a critical beam. Missing a ray misses the shot.\nRequires Spell Power 3/3. Costs 1 AP. Ready next turn.","dawnweaver-solar-beam-01.webp","spell-power",talentBit(Talent::SpellPower3),255,-45,12,"dawnweaver"},
  {9,"mending-light","Mending Light","The first Dawnweaver skill; learn it for 1 talent point. Heal yourself or one living ally in clear sight within 3 hexes. Base healing is 8 HP on green or 12 on bright green, before Spell Power. Cannot revive.\nLift and replace the target, then follow two heartbeats and tap MEND on the third. One pass; no tap means no healing.\nCosts 1 AP. Ready after 3 of your turns. Combat only.","dawnweaver-mending-light-01.webp","dawnweaver",0,255,0,13,"dawnweaver"},
  {10,"dazzling-light","Dazzling Light","Weaken one enemy in clear sight within 3 hexes for its next 2 turns. Green reduces its attack and skill damage by 20%; bright green by 25%. Poor timing gives 10–15%.\nLift and replace the target, then tap CLOSE when both wide golden rings join and flash bright green. Only one target per caster. A new mark replaces your old one; marks never multiply. Spell Power does not change this reduction.\nRequires Spell Power 3/3. Costs 1 AP. Ready after 3 of your turns.","dawnweaver-dazzling-light-01.webp","spell-power",talentBit(Talent::SpellPower3),255,45,14,"dawnweaver"},
  {11,"focused-light","Focused Light","Solar Beam gains 3 base magic power, before Spell Power, timing and Ward.","dawnweaver-solar-beam-01.webp","sunlance",talentBit(Talent::Sunlance),400,-60,0,"dawnweaver"},
  {12,"steady-beam","Steady Beam","A poorly timed Solar Beam retains at least 75% of its normal power. Missing the entire timing pass still misses.","dawnweaver-solar-beam-01.webp","sunlance",talentBit(Talent::Sunlance),400,-30,0,"dawnweaver"},
  {13,"warmth","Warmth","Mending Light has 10 base healing on green or 15 on bright green, before Spell Power. Its cooldown stays 3 turns.","dawnweaver-mending-light-01.webp","mending-light",talentBit(Talent::MendingLight),400,-10,0,"dawnweaver"},
  {14,"gentle-reach","Gentle Reach","Mending Light reaches allies up to 4 hexes away. You still need clear sight.","dawnweaver-mending-light-01.webp","mending-light",talentBit(Talent::MendingLight),400,10,0,"dawnweaver"},
  {15,"deep-glare","Deep Glare","Dazzling Light reduces damage by 25% on green or 30% on bright green. Poor timing gives 15–20%.","dawnweaver-dazzling-light-01.webp","dazzling-light",talentBit(Talent::DazzlingLight),400,30,0,"dawnweaver"},
  {16,"lasting-glare","Lasting Glare","Dazzling Light lasts for the enemy's next 3 turns instead of 2. A new target still replaces your previous mark.","dawnweaver-dazzling-light-01.webp","dazzling-light",talentBit(Talent::DazzlingLight),400,60,0,"dawnweaver"},
  {17,"armor","Armor","Each point increases the total Armor from your currently worn equipment by 5%. Three ranks give 15%. Item values are summed before the bonus is rounded.","warrior-armor-01.webp","breach",talentBit(Talent::Breach),400,0,0,"warrior"},
  {18,"armor-rank-2","Armor","Second Armor investment.","warrior-armor-01.webp","armor",talentBit(Talent::Armor),400,0,0,"warrior"},
  {19,"armor-rank-3","Armor","Third Armor investment. Unlocks Health and Faultline.","warrior-armor-01.webp","armor",talentBit(Talent::Armor2),400,0,0,"warrior"},
  {20,"health","Health","Each point increases maximum HP by 5%. Four ranks give 20%. Buying a rank does not heal or revive.","warrior-health-01.webp","armor",talentBit(Talent::Armor3),600,-30,0,"warrior"},
  {21,"health-rank-2","Health","Second Health investment.","warrior-health-01.webp","health",talentBit(Talent::Health),600,-30,0,"warrior"},
  {22,"health-rank-3","Health","Third Health investment.","warrior-health-01.webp","health",talentBit(Talent::Health2),600,-30,0,"warrior"},
  {23,"health-rank-4","Health","Fourth Health investment.","warrior-health-01.webp","health",talentBit(Talent::Health3),600,-30,0,"warrior"},
  {24,"spell-power","Spell Power","Each point increases spell damage and healing by 5%: 5%, 10%, 15% total. Timing, bonuses and defense are rounded once at the end; a small increase may round to the same HP. Does not change weapon damage or Dazzling Light's reduction.\nRequires Mending Light. Rank 3 unlocks both Solar Beam and Dazzling Light; each skill costs its own point.","dawnweaver-spell-power-01.webp","mending-light",talentBit(Talent::MendingLight),400,0,0,"dawnweaver"},
  {25,"spell-power-rank-2","Spell Power","Second Spell Power investment: 10% total spell damage and healing.","dawnweaver-spell-power-01.webp","spell-power",talentBit(Talent::SpellPower),400,0,0,"dawnweaver"},
  {26,"spell-power-rank-3","Spell Power","Third Spell Power investment: 15% total. Unlocks both Solar Beam and Dazzling Light.","dawnweaver-spell-power-01.webp","spell-power",talentBit(Talent::SpellPower2),400,0,0,"dawnweaver"}
 };
 return id>=1&&id<=TALENT_COUNT?&nodes[id-1]:nullptr;
}
inline uint8_t talentBaseId(uint8_t id){return id>=17&&id<=19?17:id>=20&&id<=23?20:id>=24&&id<=26?24:id;}
inline uint8_t talentMaxRanks(uint8_t id){return id>=17&&id<=19?3:id>=20&&id<=23?4:id>=24&&id<=26?3:1;}
inline uint8_t talentRank(TalentMask mask,uint8_t id){const uint8_t base=talentBaseId(id),count=talentMaxRanks(id);uint8_t rank=0;for(uint8_t n=0;n<count;++n)if(mask&talentBit(base+n))++rank;return rank;}
inline uint8_t talentNextRank(TalentMask mask,uint8_t id){const auto base=talentBaseId(id);if(base!=id)return id;for(uint8_t n=0;n<talentMaxRanks(id);++n)if(!(mask&talentBit(base+n)))return base+n;return 0;}
inline uint8_t talentRemoveRank(TalentMask mask,uint8_t id){const auto base=talentBaseId(id);if(base!=id)return (mask&talentBit(id))?id:0;for(uint8_t n=talentMaxRanks(id);n;--n)if(mask&talentBit(base+n-1))return base+n-1;return 0;}
inline uint8_t investedArchetypes(TalentMask mask){
 const char* branches[TALENT_COUNT]={};uint8_t count=0;
 for(uint8_t id=1;id<=TALENT_COUNT;++id)if(mask&talentBit(id)){const char* branch=talentDefinition(id)->branch;bool found=false;for(uint8_t n=0;n<count;++n)found|=strcmp(branches[n],branch)==0;if(!found)branches[count++]=branch;}
 return count;
}
inline bool canInvestInArchetype(TalentMask mask,const char* branch){
 if(!branch||!*branch)return false;
 for(uint8_t id=1;id<=TALENT_COUNT;++id)if((mask&talentBit(id))&&strcmp(talentDefinition(id)->branch,branch)==0)return true;
 return investedArchetypes(mask)<TALENT_ARCHETYPE_LIMIT;
}
inline TalentMask talentRequirements(uint8_t id,bool neutral){const auto* d=talentDefinition(id);return d?d->prerequisites|((neutral&&id>=2&&id<=4)?talentBit(Talent::Faultline):0):0;}
inline bool validTalentMask(TalentMask mask){
 TalentMask known=0;
 for(uint8_t id=1;id<=TALENT_COUNT;++id){const auto& d=*talentDefinition(id);known|=talentBit(id);if((mask&talentBit(id))&&(mask&d.prerequisites)!=d.prerequisites)return false;}
 return !(mask&~known);
}
inline TalentMask preparedTalents(uint8_t level){return (level>=2?talentBit(Talent::Breach):0)|(level>=3?talentBit(Talent::FullWeight):0);}
enum class TalentPurchase : uint8_t {Ok,Invalid,AlreadyLearned,Prerequisite,NoPoints,ArchetypeLimit};
inline TalentPurchase talentPurchase(TalentMask learned,uint8_t points,uint8_t id){
 const auto* d=talentDefinition(id);if(!d)return TalentPurchase::Invalid;
 if(learned&talentBit(id))return TalentPurchase::AlreadyLearned;
 if((learned&d->prerequisites)!=d->prerequisites)return TalentPurchase::Prerequisite;
 if(!canInvestInArchetype(learned,d->branch))return TalentPurchase::ArchetypeLimit;
 return points?TalentPurchase::Ok:TalentPurchase::NoPoints;
}
}

#pragma once
#include <stdint.h>

namespace rpg {
using TalentMask=uint64_t;
enum class Talent : uint8_t {None=0,Breach=1,Fracture=2,Upheaval=3,Aftershock=4,FullWeight=5,ImpactGuard=6,Faultline=7,Sunlance=8,MendingLight=9,DazzlingLight=10,FocusedLight=11,SteadyBeam=12,Warmth=13,GentleReach=14,DeepGlare=15,LastingGlare=16};
constexpr uint8_t TALENT_COUNT=16;
inline TalentMask talentBit(uint8_t id){return id>=1&&id<=64?TalentMask(1)<<(id-1):0;}
inline TalentMask talentBit(Talent id){return talentBit(static_cast<uint8_t>(id));}
inline uint8_t talentCount(TalentMask mask){uint8_t result=0;while(mask){mask&=mask-1;++result;}return result;}
struct TalentDefinition {
 uint8_t id;
 const char* key;const char* name;const char* description;const char* icon;const char* parent;
 TalentMask prerequisites;
 int16_t radius,angle;
 uint8_t skill;
};
inline const TalentDefinition* talentDefinition(uint8_t id){
 static const TalentDefinition nodes[]={
  {1,"breach","Breach","Move to a free hex up to 3 steps away. Your route can turn.\nCosts 1 AP. Ready again after 3 of your turns.\nTap Breach, then move your piece to a lit hex and choose its facing.","breach-01.webp","warrior",0,255,35,11},
  {2,"fracture","Fracture","When Faultline hits on green or bright green, it marks the enemy.\nThe next single-target attack from you or an ally deals 20% more damage to that enemy.\nThe mark ends after that attack or at the end of your next turn. Aftershock does not use it.","fracture-01.webp","faultline",0,378,-64,0},
  {3,"upheaval","Upheaval","When Faultline hits on green or bright green, push the surviving enemy 1 hex farther along the crack.\nIf that hex is blocked, the enemy stays put.\nMove the enemy piece to the lit hex. Keep it facing the same way.","upheaval-01.webp","faultline",0,430,-39,0},
  {4,"aftershock","Aftershock","Faultline leaves a crack behind. At the start of your next turn, enemies still on those same 3 hexes take half the damage of a green Faultline hit.\nAllies are safe. This second hit costs no AP and needs no timing tap.","aftershock-01.webp","faultline",0,400,-13,0},
  {5,"full-weight","Full Weight","Move at least 2 steps with Breach.\nYour next physical attack that turn deals 20% more damage. This includes Weapon Strike and Faultline.\nThe bonus ends when used or when your turn ends. It does not strengthen Aftershock.","full-weight-01.webp","breach",talentBit(Talent::Breach),415,20,0},
  {6,"impact-guard","Impact Guard","Using Breach protects you.\nThe next direct hit you take deals 25% less damage.\nThe protection ends after that hit or at the start of your next turn.","impact-guard-01.webp","breach",talentBit(Talent::Breach),410,54,0},
  {7,"faultline","Faultline","Strike enemies on the 3 hexes straight ahead. Stop the travelling green pulse for a stronger hit. Allies are safe.\nCosts 1 AP. Ready after 3 of your turns.","faultline-01.webp","warrior",0,255,-35,10},
  {8,"sunlance","Sunlance","Strike one enemy in your forward fan, up to 3 hexes away, with 14 magic power. Ward reduces the damage.\nLift and replace your target. Three golden rays travel to your caster, one after another. Tap once as each ray reaches the caster. Three perfect taps give a critical beam. A critical hit has 21 power. Missing a ray misses the shot.\nCosts 1 AP. Ready next turn.","sunlance-01.webp","dawnweaver",0,255,-45,12},
  {9,"mending-light","Mending Light","Heal yourself or one living ally in clear sight within 3 hexes. A good pulse heals 8 HP; bright green heals 12. Cannot revive.\nLift and replace the target, then follow two heartbeats and tap MEND on the third. One pass; no tap means no healing.\nCosts 1 AP. Ready after 3 of your turns. Combat only.","healing-sparks-01.webp","dawnweaver",0,255,0,13},
  {10,"dazzling-light","Dazzling Light","Weaken one enemy in clear sight within 3 hexes for its next 2 turns. Green reduces its attack and skill damage by 20%; bright green by 25%. Poor timing gives 10–15%.\nLift and replace the target, then tap CLOSE when both wide golden rings join and flash bright green. Only one target per caster. A new mark replaces your old one; marks never multiply.\nCosts 1 AP. Ready after 3 of your turns.","dazzling-light-01.webp","dawnweaver",0,255,45,14},
  {11,"focused-light","Focused Light","Sunlance gains 3 magic power: 17 on green and 26 on a critical hit, before Ward.","sunlance-01.webp","sunlance",talentBit(Talent::Sunlance),400,-60,0},
  {12,"steady-beam","Steady Beam","A poorly timed Sunlance retains at least 75% of its normal power. Missing the entire timing pass still misses.","sunlance-01.webp","sunlance",talentBit(Talent::Sunlance),400,-30,0},
  {13,"warmth","Warmth","Mending Light heals 10 HP on green or 15 on bright green. Its cooldown stays 3 turns.","healing-sparks-01.webp","mending-light",talentBit(Talent::MendingLight),400,-10,0},
  {14,"gentle-reach","Gentle Reach","Mending Light reaches allies up to 4 hexes away. You still need clear sight.","healing-sparks-01.webp","mending-light",talentBit(Talent::MendingLight),400,10,0},
  {15,"deep-glare","Deep Glare","Dazzling Light reduces damage by 25% on green or 30% on bright green. Poor timing gives 15–20%.","dazzling-light-01.webp","dazzling-light",talentBit(Talent::DazzlingLight),400,30,0},
  {16,"lasting-glare","Lasting Glare","Dazzling Light lasts for the enemy's next 3 turns instead of 2. A new target still replaces your previous mark.","dazzling-light-01.webp","dazzling-light",talentBit(Talent::DazzlingLight),400,60,0}
 };
 return id>=1&&id<=TALENT_COUNT?&nodes[id-1]:nullptr;
}
inline TalentMask talentRequirements(uint8_t id,bool neutral){const auto* d=talentDefinition(id);return d?d->prerequisites|((neutral&&id>=2&&id<=4)?talentBit(Talent::Faultline):0):0;}
inline bool validTalentMask(TalentMask mask){
 TalentMask known=0;
 for(uint8_t id=1;id<=TALENT_COUNT;++id){const auto& d=*talentDefinition(id);known|=talentBit(id);if((mask&talentBit(id))&&(mask&d.prerequisites)!=d.prerequisites)return false;}
 return !(mask&~known);
}
inline TalentMask preparedTalents(uint8_t level){return (level>=2?talentBit(Talent::Breach):0)|(level>=3?talentBit(Talent::FullWeight):0);}
enum class TalentPurchase : uint8_t {Ok,Invalid,AlreadyLearned,Prerequisite,NoPoints};
inline TalentPurchase talentPurchase(TalentMask learned,uint8_t points,uint8_t id){
 const auto* d=talentDefinition(id);if(!d)return TalentPurchase::Invalid;
 if(learned&talentBit(id))return TalentPurchase::AlreadyLearned;
 if((learned&d->prerequisites)!=d->prerequisites)return TalentPurchase::Prerequisite;
 return points?TalentPurchase::Ok:TalentPurchase::NoPoints;
}
}

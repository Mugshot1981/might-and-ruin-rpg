#pragma once
#include <stdint.h>

namespace rpg {
using TalentMask=uint64_t;
enum class Talent : uint8_t {None=0,Breach=1,Fracture=2,Upheaval=3,Aftershock=4,FullWeight=5,ImpactGuard=6};
constexpr uint8_t TALENT_COUNT=6;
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
  {6,"impact-guard","Impact Guard","Using Breach protects you.\nThe next direct hit you take deals 25% less damage.\nThe protection ends after that hit or at the start of your next turn.","impact-guard-01.webp","breach",talentBit(Talent::Breach),410,54,0}
 };
 return id>=1&&id<=TALENT_COUNT?&nodes[id-1]:nullptr;
}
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

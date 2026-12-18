#include "combat_engine.h"

namespace rpg {
const CharacterEquipment& CombatEngine::characterEquipment(uint8_t character) const {
  static const CharacterEquipment empty(false);
  return character>=1&&character<=4?equipment_[character-1]:empty;
}
const ItemDefinition* CombatEngine::basicWeapon(uint8_t actor) const {
  if(!weaponRules(state_.ruleset)||actor<1||actor>COMBAT_MAX_UNITS)return nullptr;
  const auto& u=state_.units[actor-1];if(!u.id||u.team!=CombatTeam::Party)return nullptr;
  const auto& run=state_.skills.run;if(run.actor==actor&&run.weaponItem&&run.phase!=SkillPhase::None)return itemDefinition(run.weaponItem);
  if(!state_.brakk.progression)return itemDefinition(1);
  return itemDefinition(characterEquipment(u.characterId).equipped[12]);
}
bool CombatEngine::rangedAttack(uint8_t actor) const {const auto* item=basicWeapon(actor);return item&&item->range>1;}
void CombatEngine::supplyTestKit(uint8_t character){
  if(character<1||character>4||testKitGiven_[character-1])return;
  auto& e=equipment_[character-1];
  e.receive(23);for(int i=0;i<3;++i)e.receive(24);
  testKitGiven_[character-1]=true;
}
bool CombatEngine::canDrinkPotion(uint8_t actor) const {
  if(state_.sandbox&&state_.sandboxPaused)return false;
  if(!weaponRules(state_.ruleset)||!state_.brakk.progression||state_.phase!=CombatPhase::Playing||actor!=state_.active||!state_.ap||actor<1||actor>COMBAT_MAX_UNITS||state_.block!=CombatBlock::None||state_.pending.active()||state_.recovery||skillBusy())return false;
  const auto& u=state_.units[actor-1];return u.id&&u.hp&&u.team==CombatTeam::Party&&u.characterId>=1&&u.characterId<=4&&u.hp<u.stats.maxHp;
}
CombatError CombatEngine::consumePotion(uint8_t controller,uint8_t actor,uint8_t slot,uint8_t item,uint32_t revision){
  const auto allowed=authorize(controller,actor,revision);if(allowed!=CombatError::Ok)return allowed;
  if(!weaponRules(state_.ruleset)||!state_.brakk.progression||skillBusy())return CombatError::Blocked;
  auto& u=state_.units[actor-1];const auto* def=itemDefinition(item);
  if(!u.hp||u.characterId<1||u.characterId>4||!def||!def->heal||slot>=BAG_CAPACITY)return CombatError::Invalid;
  if(!canDrinkPotion(actor))return u.hp>=u.stats.maxHp?CombatError::FullHealth:CombatError::Blocked;
  if(equipment_[u.characterId-1].consume(slot,item)!=EquipmentError::Ok)return CombatError::Invalid;
  skillHeal(actor,actor,def->heal,false);--state_.ap;state_.skills.range=SkillRange();bump();afterAction();return CombatError::Ok;
}
bool CombatEngine::canChangeEquipment(uint8_t actor) const {
  if(!weaponRules(state_.ruleset)||!state_.brakk.progression||actor<1||actor>COMBAT_MAX_UNITS||
     state_.phase==CombatPhase::Setup||(state_.phase==CombatPhase::Playing&&!(state_.ruleset==CombatRuleset::Dungeon&&dungeon_.exploring)&&!sandboxEditable()))return false;
  const auto& hero=state_.units[actor-1];
  return hero.id&&hero.team==CombatTeam::Party&&hero.characterId>=1&&hero.characterId<=4&&
    !skillBusy()&&!state_.pending.active()&&!state_.recovery&&state_.block==CombatBlock::None;
}
bool CombatEngine::canChangeWeapons(uint8_t actor) const {
  return state_.sandbox&&state_.phase!=CombatPhase::Setup&&actor>=1&&actor<=4&&state_.units[actor-1].id&&
    state_.units[actor-1].team==CombatTeam::Party&&state_.units[actor-1].characterId>=1&&state_.units[actor-1].characterId<=4;
}
bool CombatEngine::sandboxWeaponTransfer(uint8_t actor,uint8_t from,bool fromBag,uint8_t to,bool toBag) const {
  if(!canChangeWeapons(actor)||(fromBag?from>=BAG_CAPACITY:from>=EQUIPMENT_SLOTS)||(toBag?to>=BAG_CAPACITY:to>=EQUIPMENT_SLOTS))return false;
  if((!fromBag&&from<12)||(!toBag&&to<12))return false;
  const auto& e=characterEquipment(state_.units[actor-1].characterId);
  const auto* a=itemDefinition(fromBag?e.bag[from]:e.equipped[from]);const auto* b=itemDefinition(toBag?e.bag[to]:e.equipped[to]);
  return a&&(itemFits(*a,12)||itemFits(*a,13))&&(!b||itemFits(*b,12)||itemFits(*b,13));
}
CombatError CombatEngine::authorizeEquipment(uint8_t controller,uint8_t actor,uint32_t revision) const {
  if(revision!=state_.revision)return CombatError::Stale;
  if(actor<1||actor>COMBAT_MAX_UNITS||!state_.units[actor-1].id||state_.units[actor-1].team!=CombatTeam::Party)return CombatError::Invalid;
  if(!controller||state_.units[actor-1].controller!=controller)return CombatError::NotOwner;
  if(!canChangeEquipment(actor)&&!canChangeWeapons(actor))return state_.phase==CombatPhase::Playing?CombatError::EquipmentDuringCombat:CombatError::Blocked;
  return CombatError::Ok;
}
void CombatEngine::applyEquipment(uint8_t actor){
  auto& hero=state_.units[actor-1];const auto totals=characterEquipment(hero.characterId).totals();
  hero.stats.damage=totals.damage;hero.stats.armor=totals.armor;hero.stats.ward=totals.ward;
  applyTalentStats(actor);
}
CombatError CombatEngine::changeEquipment(uint8_t controller,uint8_t actor,uint8_t slot,bool fromBag,uint32_t revision){
  const auto allowed=authorizeEquipment(controller,actor,revision);if(allowed!=CombatError::Ok)return allowed;
  auto& items=equipment_[state_.units[actor-1].characterId-1];
  if(!canChangeEquipment(actor)){
    if(fromBag){if(slot>=BAG_CAPACITY)return CombatError::Invalid;const auto* value=itemDefinition(items.bag[slot]);if(!value||(!itemFits(*value,12)&&!itemFits(*value,13)))return CombatError::EquipmentDuringCombat;}
    else if(slot<12||slot>=EQUIPMENT_SLOTS)return CombatError::EquipmentDuringCombat;
  }
  const auto result=fromBag?items.equip(slot):items.unequip(slot);
  if(result==EquipmentError::Full)return CombatError::EquipmentFull;
  if(result==EquipmentError::Empty)return CombatError::EquipmentEmpty;
  if(result!=EquipmentError::Ok)return CombatError::Invalid;
  applyEquipment(actor);state_.skills.range=SkillRange();bump();return CombatError::Ok;
}
CombatError CombatEngine::moveItem(uint8_t controller,uint8_t actor,uint8_t from,bool fromBag,uint8_t to,bool toBag,uint32_t revision){
  const auto allowed=authorizeEquipment(controller,actor,revision);if(allowed!=CombatError::Ok)return allowed;
  auto& items=equipment_[state_.units[actor-1].characterId-1];
  if(!canChangeEquipment(actor)&&!sandboxWeaponTransfer(actor,from,fromBag,to,toBag))return CombatError::EquipmentDuringCombat;
  const auto result=items.move(from,fromBag,to,toBag);
  if(result==EquipmentError::Empty)return CombatError::EquipmentEmpty;
  if(result!=EquipmentError::Ok)return CombatError::Invalid;
  applyEquipment(actor);state_.skills.range=SkillRange();bump();return CombatError::Ok;
}
CombatError CombatEngine::discardItem(uint8_t controller,uint8_t actor,uint8_t slot,uint8_t item,uint32_t revision){
  const auto allowed=authorizeEquipment(controller,actor,revision);if(allowed!=CombatError::Ok)return allowed;
  const auto* def=itemDefinition(item);if(!canChangeEquipment(actor)&&(!def||(!itemFits(*def,12)&&!itemFits(*def,13))))return CombatError::EquipmentDuringCombat;
  const auto result=equipment_[state_.units[actor-1].characterId-1].discard(slot,item);
  if(result==EquipmentError::Empty)return CombatError::EquipmentEmpty;
  if(result!=EquipmentError::Ok)return CombatError::Invalid;
  bump();return CombatError::Ok;
}
LootPickup CombatEngine::collectItems(uint8_t actor,GroundLoot& ground,int tile){
  if(!weaponRules(state_.ruleset)||!state_.brakk.progression||actor<1||actor>COMBAT_MAX_UNITS||
     state_.phase==CombatPhase::Setup||state_.block!=CombatBlock::None||state_.pending.active()||skillBusy())return {};
  const auto& hero=state_.units[actor-1];const auto seen=pieceSighting(actor);
  if(!hero.id||!hero.hp||hero.team!=CombatTeam::Party||hero.characterId<1||hero.characterId>4||
     hero.tile!=tile||seen.presence!=PiecePresence::Present||seen.tile!=tile||seen.facing!=hero.facing)return {};
  const auto result=ground.collect(tile,equipment_[hero.characterId-1]);if(result.count)bump();return result;
}
}

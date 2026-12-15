#include "skill_http.h"
#include "phone_http.h"
#include "brakk_rules.h"
namespace rpg {
namespace {
void tiles(String& json,uint64_t area){
  json+='[';bool first=true;for(int t=0;t<TILE_COUNT;++t)if(area&(uint64_t(1)<<t)){if(!first)json+=',';first=false;json+=String(t+1);}json+=']';
}
void talentIds(String& json,TalentMask mask){
 json+='[';bool first=true;for(uint8_t id=1;id<=TALENT_COUNT;++id)if(mask&talentBit(id)){if(!first)json+=',';first=false;json+=String(id);}json+=']';
}
void appendEquipment(String& json,const CombatEngine& engine,uint8_t actor){
 const auto& hero=engine.view().units[actor-1];const auto& gear=engine.characterEquipment(hero.characterId);
 const auto totals=gear.totals();
 json+=",\"equipment\":{\"version\":3,\"actor\":";json+=String(actor);
 json+=",\"character\":";json+=String(hero.characterId);json+=",\"sequence\":";json+=String(gear.sequence);
 json+=",\"canChange\":";json+=engine.canChangeEquipment(actor)?"true":"false";
 json+=",\"canDrink\":";json+=engine.canDrinkPotion(actor)?"true":"false";
 json+=",\"weaponDamage\":";json+=String(totals.damage);json+=",\"armor\":";json+=String(totals.armor);
  json+=",\"ward\":";json+=String(hero.stats.ward);
 json+=",\"slots\":[";
 for(uint8_t slot=0;slot<EQUIPMENT_SLOTS;++slot){if(slot)json+=',';const auto& def=*gearSlotDefinition(slot);
  json+="{\"key\":";phoneQuoted(json,def.key);json+=",\"name\":";phoneQuoted(json,def.name);
  json+=",\"item\":";json+=gear.equipped[slot]?String(gear.equipped[slot]):String("null");json+='}';
 }
 json+="],\"items\":[";
 for(uint8_t id=1;id<=ITEM_COUNT;++id){if(id>1)json+=',';const auto& item=*itemDefinition(id);
  json+="{\"id\":";json+=String(id);json+=",\"slot\":";
  const auto* slot=gearSlotDefinition(static_cast<uint8_t>(item.slot));if(slot)phoneQuoted(json,slot->key);else json+="null";
  json+=",\"name\":";phoneQuoted(json,item.name);json+=",\"icon\":";phoneQuoted(json,item.icon);
  json+=",\"type\":";phoneQuoted(json,item.type);json+=",\"description\":";phoneQuoted(json,item.description);
  json+=",\"damage\":";json+=String(item.damage);json+=",\"armor\":";json+=String(item.armor);
  json+=",\"ward\":";json+=String(item.ward);json+=",\"rarity\":";phoneQuoted(json,itemRarityName(item.rarity));
  json+=",\"value\":";json+=String(item.value);json+=",\"range\":";json+=String(item.range);json+=",\"heal\":";json+=String(item.heal);json+=",\"twoHanded\":";json+=item.twoHanded?"true":"false";json+='}';
 }
 json+="]}";
}
void appendTalents(String& json,const CombatEngine& engine,uint8_t actor){
 const auto& s=engine.view();const auto learned=engine.talentsFor(actor);
 json+=",\"talents\":{\"version\":1,\"actor\":";json+=String(actor);json+=",\"character\":";json+=String(s.units[actor-1].characterId);
 json+=",\"level\":";json+=String(s.brakk.progression?engine.characterProgress(s.units[actor-1].characterId).level:s.brakk.level);json+=",\"points\":";json+=String(engine.talentPoints(actor));
 json+=",\"spent\":";json+=String(talentCount(learned));json+=",\"learned\":";talentIds(json,learned);
 json+=",\"canLearn\":";json+=engine.canLearnTalents(actor)?"true":"false";
 json+=",\"testBuild\":";json+=s.brakk.progression?"false":"true";
 const auto& runtime=s.skills.talents;
 json+=",\"busy\":";json+=(runtime.shockActor||runtime.pushes||s.skills.motion.talent)?"true":"false";
 json+=",\"echo\":";
 if(!runtime.shockActor)json+="null";
 else{json+="{\"actor\":";json+=String(runtime.shockActor);json+=",\"starts\":";json+=String(runtime.shockStarts);json+=",\"tiles\":";tiles(json,runtime.echoes[runtime.shockActor-1].area);json+='}';}
 json+=",\"effect\":";json+=String(runtime.effectId==s.skills.effect.sequence?runtime.effectTalent:0);
 json+=",\"statuses\":[";bool firstStatus=true;
 for(const auto& unit:s.units)if(unit.id){if(!firstStatus)json+=',';firstStatus=false;
  json+="{\"actor\":";json+=String(unit.id);json+=",\"fracturedBy\":";json+=String(runtime.fractures[unit.id-1].owner);
  json+=",\"guard\":";json+=runtime.guards[unit.id-1]?"true":"false";json+=",\"echoTiles\":";tiles(json,runtime.echoes[unit.id-1].area);json+='}';
 }
 json+=']';
 json+=",\"branches\":[{\"key\":\"warrior\",\"name\":\"Warrior\",\"angle\":0,\"radius\":135,\"icon\":\"sword-strike-01.webp\",\"description\":\"Weapon attacks, ground attacks and short rushes. Spend points on the talents you want. Choosing this view does not lock your character to Warrior.\"}]";
 json+=",\"starters\":[{\"key\":\"weapon-strike\",\"name\":\"Weapon Strike\",\"branch\":\"warrior\",\"parent\":\"warrior\",\"radius\":255,\"angle\":-85,\"skill\":1,\"icon\":\"sword-strike-01.webp\",\"description\":\"Attack the enemy on the hex directly ahead. Tap Weapon Strike, then tap STRIKE when the green light reaches the enemy. Costs 1 AP. Available each turn.\"},{\"key\":\"faultline\",\"name\":\"Faultline\",\"skill\":10,\"branch\":\"warrior\",\"parent\":\"warrior\",\"radius\":255,\"angle\":-35,\"icon\":\"faultline-01.webp\",\"description\":\"Hit enemies on the 3 hexes straight ahead. Tap Faultline to start, then tap SLAM as the green light reaches your target. Costs 1 AP; ready again after 3 of your turns. Allies are safe.\"}]";
 json+=",\"nodes\":[";
 for(uint8_t id=1;id<=TALENT_COUNT;++id){if(id>1)json+=',';const auto& d=*talentDefinition(id);
  json+="{\"id\":";json+=String(id);json+=",\"key\":";phoneQuoted(json,d.key);json+=",\"name\":";phoneQuoted(json,d.name);
  json+=",\"description\":";phoneQuoted(json,d.description);json+=",\"icon\":";phoneQuoted(json,d.icon);
  json+=",\"branch\":\"warrior\",\"parent\":";phoneQuoted(json,d.parent);json+=",\"requires\":";talentIds(json,d.prerequisites);
  json+=",\"cost\":1,\"ranks\":1,\"radius\":";json+=String(d.radius);json+=",\"angle\":";json+=String(d.angle);
  json+=",\"skill\":";json+=String(d.skill);json+='}';
 }
 json+="]}";
}
}
void appendTrialSkills(String& json,const CombatTrial& trial,uint8_t actor){
  const auto& engine=trial.engine();const auto& s=engine.view();const auto& k=s.skills;
  const bool brakk=trial.brakkEncounter(),dungeon=trial.dungeon().active();
  if(actor<1||actor>4||!s.units[actor-1].id)actor=1;
  const auto learned=engine.talentsFor(actor);
  json+=",\"scenario\":\"";json+=brakk?"brakk-trial-01":trial.bossEncounter()?"solar-arcanist":"legacy-trial";json+='"';
  if(brakk){
    json+=",\"brakk\":{\"level\":";json+=String(s.brakk.progression?engine.characterProgress(s.units[actor-1].characterId).level:s.brakk.level);json+=",\"upgraded\":";json+=s.brakk.upgraded?"true":"false";
    json+=",\"breach\":";json+=(learned&talentBit(Talent::Breach))?"true":"false";json+=",\"fullWeight\":";json+=(learned&talentBit(Talent::FullWeight))?"true":"false";
    json+=",\"fullWeightReady\":";json+=k.fullWeightReady&&(!dungeon||actor==s.active)?"true":"false";
    json+=",\"practice\":";json+=s.brakk.practice?"true":"false";json+=",\"raiderHp\":";json+=String(s.brakk.raiderHp);
    json+=",\"progression\":";json+=s.brakk.progression?"true":"false";
    json+=",\"order\":[";for(int i=0;i<6;++i){if(i)json+=',';json+=String(s.brakk.order[i]);}json+="]}";
    appendTalents(json,engine,actor);
    if(s.brakk.progression){
      const auto& progress=engine.characterProgress(s.units[actor-1].characterId);const auto curve=brakkTrialCurve();
      json+=",\"progression\":{\"character\":";json+=String(s.units[actor-1].characterId);json+=",\"xp\":";json+=String(progress.xp);
      json+=",\"level\":";json+=String(progress.level);json+=",\"points\":";json+=String(progress.points);
      json+=",\"sequence\":";json+=String(progress.sequence);json+=",\"lastGain\":";json+=String(progress.lastGain);
      json+=",\"levelXp\":";json+=String(curve.thresholds[progress.level-1]);
      json+=",\"spent\":";json+=String(talentCount(progress.talents));
      json+=",\"nextLevelXp\":";json+=progress.level<curve.count?String(curve.thresholds[progress.level]):String("null");json+='}';
      const auto& run=trial.minions();
      if(!dungeon){
      const char* stage=run.stage==MinionStage::Fighting?"fighting":run.stage==MinionStage::Remove?"remove":run.stage==MinionStage::Place?"place":run.stage==MinionStage::Rest?"rest":run.stage==MinionStage::Complete?"complete":run.stage==MinionStage::Defeat?"defeat":"inactive";
      json+=",\"minions\":{\"stage\":";phoneQuoted(json,stage);
      json+=",\"wave\":";json+=String(run.wave);json+=",\"kills\":";json+=String(run.kills);
      json+=",\"corpsePending\":";json+=run.pendingCorpse>=0?"true":"false";
      json+=",\"defeated\":";json+=String(run.defeated);json+=",\"total\":";json+=String(run.total);
      json+=",\"tile\":";json+=run.tile>=0?String(run.tile+1):String("null");
      json+=",\"facing\":";json+=run.facing>=0?String(run.facing):String("null");
      json+=",\"certain\":";json+=run.certain?"true":"false";json+=",\"heroPlaced\":";json+=run.heroPlaced?"true":"false";json+='}';
      }
      const auto& inventory=dungeon?trial.dungeon().inventory():run.inventory;
      json+=",\"inventory\":{\"capacity\":10,\"gold\":";json+=String(inventory.gold);
      json+=",\"sequence\":";json+=String(inventory.sequence);
      json+=",\"itemSequence\":";json+=String(inventory.itemSequence);
      json+=",\"lastItem\":";json+=inventory.lastItem?String(inventory.lastItem):String("null");
      json+=",\"lastCount\":";json+=String(inventory.lastCount);json+=",\"slots\":[";
      const auto& gear=engine.characterEquipment(s.units[actor-1].characterId);
      for(uint8_t slot=0;slot<BAG_CAPACITY;++slot){if(slot)json+=',';json+=gear.bag[slot]?String(gear.bag[slot]):String("null");}json+="],\"quantities\":[";for(uint8_t slot=0;slot<BAG_CAPACITY;++slot){if(slot)json+=',';json+=String(gear.quantity(slot));}json+="]}";
      appendEquipment(json,engine,actor);
      json+=",\"lootTiles\":[";bool firstDrop=true;
      const auto& ground=trial.groundLoot();
      for(int tile=0;tile<TILE_COUNT;++tile)if((dungeon?trial.dungeon().goldAt(tile):run.drops[tile])||ground.hasItems(tile)){if(!firstDrop)json+=',';firstDrop=false;
        json+="{\"tile\":";json+=String(tile+1);json+=",\"gold\":";json+=String(dungeon?trial.dungeon().goldAt(tile):run.drops[tile]);json+=",\"items\":[";bool first=true;
        for(uint8_t item=1;item<=ITEM_COUNT;++item)if(ground.count(tile,item)){
          if(!first)json+=',';
          first=false;json+="{\"id\":";json+=String(item);json+=",\"count\":";json+=String(ground.count(tile,item));json+='}';
        }
        json+="]}";
      }json+=']';
    }
  }
  json+=",\"skills\":{\"enabled\":";json+=k.enabled?"true":"false";
  json+=",\"health\":";json+=k.health?"true":"false";
  json+=",\"phase\":\"";json+=k.run.phase==SkillPhase::Aim?"aim":k.run.phase==SkillPhase::Preview?"preview":k.run.phase==SkillPhase::Timing?"timing":k.run.phase==SkillPhase::Leap?"leap":k.run.phase==SkillPhase::Breach?"breach":"none";json+='"';
  json+=",\"actor\":";json+=String(k.run.actor);json+=",\"selected\":";json+=String(static_cast<uint8_t>(k.run.skill));
  json+=",\"starts\":";json+=String(k.run.starts);json+=",\"serverNow\":";json+=String(engine.now());
  json+=",\"ranged\":";json+=k.run.ranged?"true":"false";json+=",\"shotMiss\":";json+=k.effect.ranged&&!k.effect.quality?"true":"false";
  json+=",\"target\":";json+=String(k.run.target);json+=",\"steps\":";json+=String(k.run.steps);
  json+=",\"intent\":";
  if(k.intent.step==BossStep::None)json+="null";
  else{const auto& i=k.intent;json+="{\"sequence\":";json+=String(i.sequence);json+=",\"step\":";json+=String(static_cast<uint8_t>(i.step));json+=",\"skill\":";json+=String(static_cast<uint8_t>(i.skill));json+=",\"name\":";phoneQuoted(json,i.skill==Skill::None?(i.step==BossStep::Turn?"Turn":"Move"):(brakk?brakkSkillDefinition(i.skill):skillDefinition(i.skill)).name);json+=",\"target\":";json+=String(i.target);json+=",\"tile\":";json+=String(i.to+1);json+=",\"facing\":";json+=String(i.facing);json+=",\"until\":";json+=String(i.until);json+='}';}
  json+=",\"timingFault\":";json+=String(k.timingFault);json+=",\"timingErrorMs\":";json+=String(k.timingError);
  json+=",\"transportMs\":";json+=String(k.timingLatency);json+=",\"previewTiles\":";tiles(json,k.run.area);
  if(brakk){const auto view=engine.rangeView();json+=",\"rangeView\":";
    if(!view.actor)json+="null";else{json+="{\"actor\":";json+=String(view.actor);json+=",\"skill\":";json+=String(static_cast<uint8_t>(view.skill));json+=",\"until\":";json+=String(view.until);json+=",\"tiles\":";tiles(json,view.area);json+=",\"targets\":";tiles(json,view.targets);json+='}';}
  }
  json+=",\"effectSequence\":";json+=String(k.effect.sequence);
  json+=",\"motion\":";
  if(!k.motion.actor)json+="null";
  else{json+="{\"actor\":";json+=String(k.motion.actor);json+=",\"caster\":";json+=String(k.motion.caster);json+=",\"tile\":";json+=String(k.motion.to+1);json+=",\"facing\":";json+=String(k.motion.facing);json+=",\"skill\":";json+=String(static_cast<uint8_t>(k.motion.skill));json+=",\"talent\":";json+=String(k.motion.talent);json+=",\"forced\":";json+=k.motion.guardian?"true":"false";json+='}';}
  json+=",\"sunray\":";
  if(!k.sunrayActor)json+="null";
  else{const auto& boss=s.units[k.sunrayActor-1];json+="{\"actor\":";json+=String(boss.id);json+=",\"direction\":";json+=String(k.sunrayFacing);json+=",\"core\":";tiles(json,sunrayArea(engine.geometry(),boss.tile,k.sunrayFacing,2));json+=",\"flanks\":";tiles(json,sunrayArea(engine.geometry(),boss.tile,k.sunrayFacing,1));json+='}';}
  json+=",\"units\":[";bool first=true;
  for(const auto& u:s.units)if(u.id){
    if(!first){json+=',';}
    first=false;json+="{\"actor\":";json+=String(u.id);json+=",\"turn\":";json+=String(k.turns[u.id-1]);json+=",\"cooldowns\":[";
    for(uint8_t id=1;id<(brakk?SKILL_COUNT:10);++id){if(id>1)json+=',';json+=String(skillRemaining(k.turns[u.id-1],k.ready[u.id-1][id]));}json+=']';
    if(brakk){json+=",\"availability\":[";for(uint8_t id=1;id<SKILL_COUNT;++id){if(id>1)json+=',';phoneQuoted(json,engine.brakkSkillReason(u.id,static_cast<Skill>(id)));}json+=']';}json+='}';
  }
  json+="],\"definitions\":[";
  bool firstDefinition=true;
  for(uint8_t id=1;id<SKILL_COUNT;++id){const auto skill=static_cast<Skill>(id);if(brakk?!brakkSkillAllowed(skill):id>5)continue;
    if(!firstDefinition){json+=',';}
    firstDefinition=false;const auto& d=brakk?brakkSkillDefinition(skill):skillDefinition(skill);
const auto* weapon=brakk&&skill==Skill::Sword?engine.basicWeapon(dungeon?actor:s.active&&s.units[s.active-1].team==CombatTeam::Party?s.active:1):nullptr;
    const bool bow=weapon&&weapon->range>1;
    json+="{\"id\":";json+=String(id);json+=",\"name\":";phoneQuoted(json,weapon&&s.brakk.progression?weapon->name:d.name);json+=",\"description\":";phoneQuoted(json,bow?"Lift and replace a target in the forward fan, up to three hexes away. Watch the light return, then tap SHOOT when your ring is bright green. One pass; no press means a miss. Physical damage uses Armor.":d.description);
    if(weapon){json+=",\"icon\":";phoneQuoted(json,weapon->icon);json+=",\"ranged\":";json+=bow?"true":"false";}
    json+=",\"ap\":1,\"interval\":";json+=String(d.interval);json+=",\"range\":";json+=String(bow?3:d.range);json+=",\"offensive\":";json+=d.offensive?"true":"false";
    if(brakk){json+=",\"learned\":";json+=skill!=Skill::Breach||(learned&talentBit(Talent::Breach))?"true":"false";}json+='}';
  }
  json+="]}";
}
}

"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),path=require("node:path");
const {environment,clone}=require("./live_ui_harness");
const captured=JSON.parse(fs.readFileSync(path.join(__dirname,"fixtures/disconnect-preview-potion.json"),"utf8"));
function checkPermission(state,allowed){
 const w=environment(state),test=clone(state);test.combat.equipment.canDrink=false;
 assert.doesNotThrow(()=>w.context.rpgCombat.validateState(test),"The rest of the state must remain valid");
 if(allowed)assert.doesNotThrow(()=>w.context.rpgCombat.validateState(state));
 else assert.throws(()=>w.context.rpgCombat.validateState(state),/combatgegevens/);
}
(async()=>{
 assert.equal(captured.combat.skills.phase,"preview");assert.equal(captured.combat.equipment.canDrink,true);
 assert.equal(captured.combat.units[0].hp,84);assert.equal(captured.combat.units[0].maxHp,104);
 assert.equal(captured.combat.inventory.quantities[0],3);
 for(const me of [0,1]){
  const state=clone(captured);state.session.me=me;checkPermission(state,true);
  const w=environment(state);let offline=0,online=0;w.context.addEventListener("rpg:offline",()=>++offline);w.context.addEventListener("rpg:state",()=>++online);await w.flush();
  for(let n=0;n<5;++n)await w.refresh();assert.equal(offline,0);assert(online>=6,"Repeated complete API replies must stay online");
  assert.equal(w.state.combat.inventory.quantities[0],3,"Reading the state consumes no potion");
 }
 const idle=clone(captured);idle.combat.skills.phase="none";checkPermission(idle,true);
 const timing=clone(captured);timing.combat.skills.phase="timing";checkPermission(timing,false);
 const aim=clone(captured);aim.combat.skills.phase="aim";aim.combat.skills.selected=12;checkPermission(aim,false);
 const noAp=clone(captured);noAp.combat.ap=0;noAp.combat.attacks.forEach(a=>a.damage=0);noAp.combat.moves.fill(0);checkPermission(noAp,false);
 const full=clone(captured);full.combat.units[0].hp=full.combat.units[0].maxHp;checkPermission(full,false);
 const uncertain=clone(captured);uncertain.combat.block="sensors";uncertain.combat.attacks.forEach(a=>a.damage=0);uncertain.combat.moves.fill(0);checkPermission(uncertain,false);
 const malformed=clone(captured);malformed.combat.equipment.canDrink="true";checkPermission(malformed,false);
 console.log("Disconnect UI: actual wounded hero/Preview/potion permission remains online across repeated polls, anonymous/owned views; no consumption, idle accepted, active casting/aim/noAP/fullHP/uncertainty/malformed permissions still refused");
})().catch(error=>{console.error(error);process.exit(1);});

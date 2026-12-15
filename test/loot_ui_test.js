"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment,clone}=require("./live_ui_harness");
const base=JSON.parse(fs.readFileSync(process.argv[2]+".rest","utf8"));
function fixture(){const s=clone(base);s.combat.inventory.slots=[5,9,13,19,12,21,22,null,null,null];s.combat.inventory.quantities=s.combat.inventory.slots.map(id=>id?1:0);s.combat.equipment.sequence++;return s;}
const posts=w=>w.requests.filter(r=>r.method==="POST");
(async()=>{
 const w=environment(fixture());await w.flush();await w.find("character-inventory").emit("click");
 for(const [index,quality] of ["junk","common","uncommon","rare"].entries())assert.equal(w.find("inventory-slot-"+index).dataset.quality,quality);
 await w.find("inventory-slot-0").emit("click");assert(w.find("equipment-detail").textContent.includes("Value 1 gold"));assert(!w.find("equipment-discard").hidden);
 w.context.confirm=()=>false;await w.find("equipment-discard").emit("click");await w.flush();assert(!posts(w).length);
 w.context.confirm=()=>true;await w.find("equipment-discard").emit("click");await w.flush();
 const request=posts(w).at(-1);assert.equal(request.body.action,"item-discard");assert.equal(request.body.slot,"0");assert.equal(request.body.item,"5");assert.equal(request.body.actor,"1");
 assert(w.find("inventory-slot-0").getAttribute("aria-label").includes("Torn Cloth"),"Wait for the actual server state before removing an icon.");
 await w.find("inventory-slot-4").emit("click");assert(w.find("equipment-detail").textContent.includes("Ward 4"));assert(!w.find("equipment-detail").textContent.includes("Armor 0"));
 await w.find("equipment-detail-close").emit("click");
 const prior=w.state.combat.inventory.itemSequence;
 w.state.combat.inventory.itemSequence=prior+1;w.state.combat.inventory.lastItem=19;w.state.combat.inventory.lastCount=1;await w.refresh();
 assert(!w.find("loot-notice").hidden&&w.find("loot-notice").textContent.includes("Splitter looted"));
 const itemLine=w.find("loot-notice").children[1];assert.equal(itemLine.dataset.quality,"rare");assert(w.find("loot-notice").children[0].hidden);
 await w.fireTimer(3000);assert(w.find("loot-notice").hidden);await w.refresh();assert(w.find("loot-notice").hidden,"A repeated state must not replay a pickup.");
 w.state.combat.inventory.sequence++;w.state.combat.inventory.gold++;await w.refresh();assert.equal(w.find("loot-notice").textContent,"1 gold looted");assert(itemLine.hidden);
 w.state.combat.inventory.slots.fill(5);w.state.combat.inventory.quantities.fill(1);const hero=w.state.combat.units.find(u=>u.kind==="hero");w.state.combat.lootTiles=[{tile:hero.tile,gold:0,items:[{id:19,count:1}]}];await w.refresh();
 assert(w.find("equipment-view").textContent.includes("Bag full · Items remain on this hex."));
 const offline=environment(fixture());await offline.flush();await offline.find("character-inventory").emit("click");await offline.find("inventory-slot-0").emit("click");
 offline.context.confirm=()=>{offline.context.dispatchEvent(new offline.context.CustomEvent("rpg:offline",{detail:null}));return true;};await offline.find("equipment-discard").emit("click");await offline.flush();assert(!posts(offline).length);
 const combat=JSON.parse(fs.readFileSync(process.argv[2]+".playing","utf8"));combat.combat.inventory.slots[0]=5;combat.combat.inventory.quantities[0]=1;const locked=environment(combat);await locked.flush();await locked.find("character-inventory").emit("click");await locked.find("inventory-slot-0").emit("click");assert(locked.find("equipment-discard").disabled);await locked.find("equipment-discard").emit("click");assert(!posts(locked).length);
 for(const corrupt of [s=>s.combat.equipment.items.find(i=>i.id===12).ward=70000,s=>s.combat.inventory.slots[0]=255,s=>s.combat.equipment.items.find(i=>i.id===5).slot="chest",s=>s.combat.equipment.items.find(i=>i.id===9).rarity="blue",s=>s.combat.lootTiles=[{tile:hero.tile,gold:0,items:[{id:19,count:0}]}]]){const s=fixture();corrupt(s);const v=environment(s);await v.flush();assert.throws(()=>v.context.rpgCombat.validateState(s));}
 console.log("Loot UI: actual catalogue, four item qualities, Ward details, exact confirmed discard, no optimistic delete, offline/combat guard, full-bag message and once-only 3000ms item/gold receipts passed");
})().catch(error=>{console.error(error);process.exit(1);});

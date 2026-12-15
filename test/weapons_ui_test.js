"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment,walk}=require("./live_ui_harness");
const prefix=process.argv[2],read=s=>JSON.parse(fs.readFileSync(prefix+s,"utf8"));
const posts=w=>w.requests.filter(r=>r.method==="POST"&&r.body.action!=="skill-range");
const icon=b=>walk(b,n=>n.tagName==="img");
(async()=>{
 for(const suffix of [".playing",".wounded",".healed",".rest",".bow-equipped",".bow-aim",".bow-held",".bow-trace",".bow-shot",".bow-missed",".reset"]){const s=read(suffix),v=environment(s);await v.flush();assert.doesNotThrow(()=>v.context.rpgCombat.validateState(s),suffix);}
 const w=environment(read(".playing"));await w.flush();assert.equal(icon(w.find("trial-skill-1")).src,"/assets/fighting-stick-01.webp");
 await w.find("character-inventory").emit("click");assert.equal(w.find("inventory-capacity").textContent,"2 / 10");assert.equal(w.find("inventory-slot-1-count").textContent,"3");
 await w.find("inventory-slot-1").emit("click");assert(w.find("equipment-detail").textContent.includes("40 HP"));assert(w.find("equipment-drink").disabled);await w.find("equipment-drink").emit("click");assert(!posts(w).length);
 w.state=read(".wounded");await w.refresh();assert(!w.find("equipment-drink").disabled);await w.find("equipment-drink").emit("click");await w.flush();
 const request=posts(w).at(-1);assert.equal(request.body.action,"item-use");assert.equal(request.body.item,"24");assert.equal(request.body.slot,"1");assert.equal(request.body.actor,"1");assert.equal(w.find("inventory-slot-1-count").textContent,"3","No optimistic potion removal");
 w.state=read(".healed");await w.refresh();assert.equal(w.find("inventory-slot-1-count").textContent,"2");
 for(const mutate of [s=>s.session.me=2,s=>s.combat.equipment.canDrink=false]){const s=read(".wounded");mutate(s);const v=environment(s);await v.flush();const view=v.context.rpgEquipment.create({action:()=>assert.fail("Forbidden potion request")});view.render(s,true,false);const find=id=>walk(view.root,n=>n.id===id);await find("inventory-slot-1").emit("click");assert(find("equipment-drink").disabled);await find("equipment-drink").emit("click");assert(!posts(v).length);}
 const offline=environment(read(".wounded"));await offline.flush();await offline.find("character-inventory").emit("click");await offline.find("inventory-slot-1").emit("click");offline.context.dispatchEvent(new offline.context.CustomEvent("rpg:offline",{detail:null}));await offline.find("equipment-drink").emit("click");assert(!posts(offline).length);
 const b=environment(read(".bow-equipped"));await b.flush();const basic=b.find("trial-skill-1");assert.equal(icon(basic).src,"/assets/caravan-shortbow-01.webp");assert.equal(basic.getAttribute("aria-label"),"Caravan Shortbow");
 await basic.emit("pointerenter",{pointerType:"mouse"});assert(b.find("trial-info").textContent.includes("One pass"));assert(!b.find("trial-info").textContent.includes("three full cycles"));assert(b.find("trial-range-help").textContent.includes("forward fan"));await basic.emit("pointerleave");
 b.state=read(".bow-aim");await b.refresh();assert(b.find("trial-panel").textContent.includes("Lift a target"));assert(b.find("character-inventory").disabled);assert(b.find("trial-end").disabled);
 await b.find("trial-skill-1").emit("click");await b.flush();assert.equal(posts(b).at(-1).body.action,"skill-preview","A second tap cancels aim without shooting");
 b.state=read(".bow-held");await b.refresh();assert(b.find("trial-panel").textContent.includes("Replace the target"));
 b.state=read(".bow-trace");b.time=b.state.combat.skills.serverNow;await b.refresh();const count=posts(b).length;assert.equal(b.find("trial-skill-1").getAttribute("aria-disabled"),"true");await b.find("trial-skill-1").emit("click");await b.flush();assert.equal(posts(b).length,count,"No early press during the returning trail");
 b.time=b.state.combat.skills.starts+1200;await b.refresh();assert(b.find("trial-skill-1").textContent.includes("SHOOT"));await b.find("trial-skill-1").emit("click");await b.flush();assert.equal(posts(b).at(-1).body.action,"skill-hit");
 b.state=read(".bow-shot");await b.refresh();assert(b.find("trial-impact").textContent.includes("CRITICAL!"));await b.fireTimer(1300);
 b.state=read(".bow-missed");await b.refresh();for(let n=0;n<10&&!b.find("trial-impact").textContent.includes("MISS");++n)await b.fireTimer(1300);assert(b.find("trial-impact").textContent.includes("MISS"));assert(!b.find("trial-impact").textContent.includes("−0"));await b.fireTimer(1300);await b.refresh();assert(b.find("trial-impact").hidden,"Repeated state cannot replay a miss");
 for(const corrupt of [s=>s.combat.inventory.quantities[1]=0,s=>s.combat.inventory.quantities[0]=2,s=>s.combat.equipment.items.find(i=>i.id===24).heal=70000,s=>s.combat.skills.phase="aim"]){const s=read(".playing");corrupt(s);const v=environment(s);await v.flush();assert.throws(()=>v.context.rpgCombat.validateState(s));}
 console.log("Weapons UI: real v3 snapshots, weapon icon/name, stacked potion detail/use/guards, no optimistic mutation, physical aim/cancel, trace guard, SHOOT, single MISS feedback and invalid-state rejection passed");
})().catch(error=>{console.error(error);process.exit(1);});

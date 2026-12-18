"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment}=require("./live_ui_harness");
const base=process.argv[2],read=s=>JSON.parse(fs.readFileSync(base+s,"utf8"));
(async()=>{
 const s=read(".bowChanged"),w=environment(s);await w.flush();assert.doesNotThrow(()=>w.context.rpgCombat.validateState(s));assert.equal(w.find("character-inventory").disabled,false,"Sandbox inventory stays available during own timing.");await w.find("character-inventory").emit("click");
 let moved=false;w.onCombat=body=>{assert.equal(body.action,"item-move");assert.equal(body.from,"1");assert.equal(body.fromBag,"1");assert.equal(body.to,"12");assert.equal(body.toBag,"0");moved=true;};
 await w.find("inventory-slot-1").emit("keydown",{key:" "});await w.find("equipment-slot-main-hand").emit("keydown",{key:"Enter"});await w.flush();assert(moved,"A real existing weapon can be moved without pausing the running shot.");
 const count=w.requests.filter(r=>r.method==="POST").length;await w.find("equipment-slot-chest").emit("keydown",{key:" "});await w.find("inventory-slot-3").emit("keydown",{key:"Enter"});await w.flush();assert.equal(w.requests.filter(r=>r.method==="POST").length,count,"Live weapon permission does not unlock clothing swaps.");
 await w.find("character-combat").emit("click");assert.match(w.find("trial-skill-1").getAttribute("aria-label"),/Caravan Shortbow/);
 const live=environment(read(".live"));await live.flush();await live.find("menu-open").emit("click");await live.find("menu-sandbox").emit("click");live.find("sandbox-item").value="23";await live.find("sandbox-item").emit("change");assert.equal(live.find("sandbox-give-item").disabled,false,"Test weapons can be added during combat.");live.find("sandbox-item").value="2";await live.find("sandbox-item").emit("change");assert(live.find("sandbox-give-item").disabled,"Other item grants still require pause.");
 console.log("Sandbox weapon UI: real running-shot inventory, guarded weapon drag, original shot icon, live weapon grants and unchanged clothing lock passed");
})().catch(e=>{console.error(e);process.exit(1);});

"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment,clone}=require("./live_ui_harness");
const base=process.argv[2],read=s=>JSON.parse(fs.readFileSync(base+s,"utf8"));
const child=(node,cls)=>node.children.find(n=>n.className===cls);
(async()=>{
 for(const name of [".initial",".ready",".breach",".armor1",".armor2",".armor3",".full",".other",".removed"]){const state=read(name),w=environment(state);await w.flush();assert.doesNotThrow(()=>w.context.rpgCombat.validateState(state),name);}
 const ready=read(".ready"),w=environment(ready);await w.flush();const get=id=>w.find(id);
 await get("character-talents").emit("click");await get("talent-archetype-warrior").emit("click");
 assert(!get("talent-node-weapon-strike"));assert(get("talent-node-breach")&&get("talent-node-armor")&&get("talent-node-health")&&get("talent-node-faultline"));
 assert.equal(child(get("talent-node-faultline"),"talent-node-frame").getAttribute("d"),"M-62-62 H62 V62 H-62 Z");
 const hex=get("talent-node-armor").children.find(n=>n.tagName==="image").getAttribute("clip-path");assert(hex.endsWith("-hex)"));
 assert.equal(get("talent-node-armor").getAttribute("data-state"),"locked");
 const canvas=get("talent-canvas"),bottom=canvas.getAttribute("viewBox").split(" ").map(Number);assert(bottom[1]+bottom[3]>0&&bottom[1]>-1100,"Open at the Breach root; Fit remains a separate action");
 await get("talent-node-breach").emit("click");w.onCombat=body=>{assert.equal(body.action,"talent-learn");assert.equal(body.talent,"1");w.state=read(".breach");};await get("talent-learn").emit("click");await w.flush();
 assert.equal(get("talent-node-breach").getAttribute("data-state"),"learned");
 const armor=get("talent-node-armor");await armor.emit("click");const camera=canvas.getAttribute("viewBox");
 for(let rank=1;rank<=3;++rank){w.onCombat=body=>{assert.equal(body.talent,"17");w.state=read(".armor"+rank);};assert(!get("talent-learn").disabled);await get("talent-learn").emit("click");await w.flush();assert.equal(get("talent-node-armor"),armor,"An investment must not rebuild nodes");assert.equal(child(armor,"talent-node-rank").textContent,rank+"/3");assert.equal(canvas.getAttribute("viewBox"),camera,"Investing must retain pan and zoom");assert.equal(get("talent-archetype-warrior-points").textContent,(1+rank)+" points");assert.equal(get("talent-node-faultline").getAttribute("data-state"),rank<3?"locked":"available");}
 assert(get("talent-learn").disabled&&!get("talent-remove").disabled,"Full Armor remains removable in Sandbox");
 w.state=read(".full");await w.refresh();assert.equal(get("talent-archetype-warrior-points").textContent,"9 points");assert.equal(child(get("talent-node-health"),"talent-node-rank").textContent,"4/4");
 const definitions=w.state.combat.skills.definitions;assert.equal(definitions.find(d=>d.id===10).icon,"warrior-faultline-01.webp");assert.equal(definitions.find(d=>d.id===11).icon,"warrior-breach-01.webp");assert.equal(definitions.find(d=>d.id===1).icon,"fighting-stick-01.webp");
 w.onSandbox=(path,body)=>{assert.equal(path,"/api/sandbox/action");assert.equal(body.action,"talent-remove");assert.equal(body.talent,"17");w.state=read(".removed");return {ok:true};};await get("talent-remove").emit("click");await w.flush();assert.equal(child(get("talent-node-armor"),"talent-node-rank").textContent,"2/3");assert.equal(get("talent-archetype-warrior-points").textContent,"3 points");assert.equal(get("talent-node-faultline").getAttribute("data-state"),"locked");
 const before=canvas.getAttribute("viewBox");await canvas.emit("pointerdown",{pointerId:8,button:0,clientX:200,clientY:120});await canvas.emit("pointermove",{pointerId:8,clientX:270,clientY:160});await canvas.emit("pointerup",{pointerId:8,clientX:270,clientY:160});assert.notEqual(canvas.getAttribute("viewBox"),before);await get("talent-fit").emit("click");const fitted=canvas.getAttribute("viewBox");await get("talent-zoom-in").emit("click");assert.notEqual(canvas.getAttribute("viewBox"),fitted);
 w.offline=true;await w.refresh();await get("talent-node-armor").emit("click");assert(get("talent-learn").disabled&&get("talent-remove").disabled);
 for(const change of [s=>s.combat.talents.nodes.find(n=>n.id===17).rank=1,s=>s.combat.equipment.armor++,s=>s.combat.equipment.baseArmor++,s=>s.combat.talents.nodes.find(n=>n.id===20).rankIds=[20,21,22,17]]){const bad=clone(read(".full"));change(bad);assert.throws(()=>w.context.rpgCombat.validateState(bad));}
 console.log("Warrior UI: real v3 HTTP states validate; square skills/clipped hex upgrades, bottom opening, per-rank investments and counters, stable camera, locked paths, Sandbox removal, skillbar/weapon identity, pan/Fit/zoom, offline and malformed-state guards passed");
})().catch(e=>{console.error(e);process.exit(1);});

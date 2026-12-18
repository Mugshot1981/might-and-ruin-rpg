"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment,clone}=require("./live_ui_harness");
const base=process.argv[2],read=s=>JSON.parse(fs.readFileSync(base+s,"utf8"));
(async()=>{
 for(const name of [".lift",".underground",".warning",".paused",".place",".emerged",".reset"]){const s=read(name),w=environment(s);await w.flush();assert.doesNotThrow(()=>w.context.rpgCombat.validateState(s),name);if(!w.find("sandbox-backdrop").hidden)await w.find("sandbox-close").emit("click");assert(!w.find("world-title").textContent.includes("DISCONNECTED"),name);
  if(name===".lift"||name===".place"){assert(!w.find("world-layer").hidden);assert.equal(w.find("world-title").textContent,name===".lift"?"LIFT UNIT 12":"PLACE UNIT 12");assert.equal(w.find("world-unit").textContent,"Burrower 1");}
  if(name===".warning"){assert(w.find("brakk-enemy-panel").textContent.includes("UNDERGROUND"));assert(w.find("trial-boss-banner").textContent.includes("Tunnel Strike"));}
  if(name===".paused")assert(w.find("sandbox-active-2").disabled,"An underground foot must be returned with Reset before its AI can be made passive.");
 }
 const s=read(".underground"),w=environment(s);await w.flush();const bad=clone(s);bad.combat.units[0].submerged=true;assert.throws(()=>w.context.rpgCombat.validateState(bad));const misplaced=clone(s);misplaced.combat.hive.motion={actor:2,kind:"place",tile:19,facing:0};assert.throws(()=>w.context.rpgCombat.validateState(misplaced));
 console.log("Burrower UI: real numbered LIFT/PLACE overlays, original foot12, Underground identity, tunnel warning, safe reset route and malformed hidden/motion refusal passed");
})().catch(e=>{console.error(e);process.exit(1);});

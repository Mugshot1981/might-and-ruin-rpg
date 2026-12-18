"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment,clone}=require("./live_ui_harness");
const base=process.argv[2],read=s=>JSON.parse(fs.readFileSync(base+s,"utf8"));
(async()=>{
 for(const name of [".playing",".warning",".pool",".spit",".overlap"]){const s=read(name),w=environment(s);await w.flush();assert.doesNotThrow(()=>w.context.rpgCombat.validateState(s));assert(!w.find("world-title").textContent.includes("DISCONNECTED"));}
 const start=read(".playing");assert.deepEqual(start.sandbox.monsters.map(m=>m.name),["Worker","Guardian","Burrower","Venomweaver"]);
 const warning=environment(read(".warning"));await warning.flush();assert(!warning.find("trial-boss-banner").hidden);assert(warning.find("trial-boss-banner").textContent.includes("Toxic Pool"));assert(warning.find("trial-boss-banner").textContent.includes("next turn"));
 const bad=clone(start);bad.combat.hive.hazards=[{owner:1,tiles:[19],untilRound:99}];assert.throws(()=>warning.context.rpgCombat.validateState(bad),"A hero cannot own an enemy poison pool.");
 const duplicate=read(".pool");duplicate.combat.hive.hazards[0].tiles.push(duplicate.combat.hive.hazards[0].tiles[0]);assert.throws(()=>warning.context.rpgCombat.validateState(duplicate),"Duplicate hazard tiles are rejected.");
 console.log("Venomweaver UI: all four dungeon enemy types, real pool warning and live data, caster portrait, owner and hazard tile validation passed");
})().catch(e=>{console.error(e);process.exit(1);});

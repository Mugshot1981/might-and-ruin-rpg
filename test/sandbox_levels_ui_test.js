"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment}=require("./live_ui_harness");
const base=process.argv[2],read=s=>JSON.parse(fs.readFileSync(base+s,"utf8"));
(async()=>{
 for(const name of [".level6",".reset3",".otherHero",".live2",".dungeon"]){const state=read(name),w=environment(state);await w.flush();assert.doesNotThrow(()=>w.context.rpgCombat.validateState(state),name);}
 const w=environment(read(".level6"));await w.flush();await w.find("menu-open").emit("click");await w.find("menu-sandbox").emit("click");assert(w.find("sandbox-level")&&!w.find("sandbox-level").disabled);assert.equal(w.find("sandbox-level").value,"6");
 w.find("sandbox-level").value="3";w.onSandbox=(path,body)=>{assert.equal(path,"/api/sandbox/action");assert.equal(body.action,"level");assert.equal(body.actor,"1");assert.equal(body.level,"3");w.state=read(".reset3");return {ok:true};};await w.find("sandbox-set-level").emit("click");await w.flush();assert.equal(w.find("sandbox-level").value,"3");assert.equal(w.state.combat.talents.spent,0);await w.find("sandbox-close").emit("click");await w.find("character-talents").emit("click");assert.equal(w.find("talent-points").textContent,"3 talent points");
 const live=environment(read(".live2"));await live.flush();await live.find("menu-open").emit("click");await live.find("menu-sandbox").emit("click");assert(!live.find("sandbox-level").disabled,"Level changes do not require pausing a test.");
 console.log("Sandbox level UI: real per-hero level budgets validate, guarded live selector resets selected talents and renders actual returned points without fake local progress");
})().catch(e=>{console.error(e);process.exit(1);});

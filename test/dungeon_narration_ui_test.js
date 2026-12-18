"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment}=require("./live_ui_harness");
const prefix=process.argv[2],read=s=>JSON.parse(fs.readFileSync(prefix+s,"utf8"));
(async()=>{
 const s=read(".intro"),w=environment(s);await w.flush();assert.doesNotThrow(()=>w.context.rpgCombat.validateState(s));
 assert(!w.find("world-layer").hidden);assert(w.find("world-layer").classList.contains("is-narrating"));assert.equal(w.find("world-copy").textContent,s.combat.dungeon.narration.text);
 for(const tab of ["inventory","talents","combat"]){await w.find("character-"+tab).emit("click");assert(!w.find("world-layer").hidden);assert.equal(w.find("world-copy").textContent,s.combat.dungeon.narration.text);}
 await w.find("menu-open").emit("click");assert(!w.find("world-layer").hidden,"Narration remains above Menu");await w.find("modal-close").emit("click");
 for(let n=0;n<3;++n)await w.refresh();assert(!w.requests.some(r=>r.method==="POST"),"Polls never replay or acknowledge audio");
 const detected=environment(read(".detected"));await detected.flush();assert.equal(detected.find("world-copy").textContent,read(".detected").combat.dungeon.narration.text);
 const ready=environment(read(".ready"));await ready.flush();assert(!ready.find("world-layer").classList.contains("is-narrating"));
 for(const change of [n=>n.cue=9,n=>n.elapsed=n.duration+1,n=>n.text="",n=>n.duration=999999]){const bad=read(".intro");change(bad.combat.dungeon.narration);assert.throws(()=>w.context.rpgCombat.validateState(bad));}
 console.log("Narration UI: exact confirmed text above all tabs/Menu, no replay on polling, clean completion and malformed-state refusal passed");
})().catch(e=>{console.error(e);process.exit(1);});

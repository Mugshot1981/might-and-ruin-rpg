"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment}=require("./live_ui_harness");
const prefix=process.argv[2],read=s=>JSON.parse(fs.readFileSync(prefix+"."+s,"utf8"));
(async()=>{
 const names=["setup","eight-units"];
 for(let heroes=1;heroes<=4;++heroes){names.push("intro"+heroes,"ready"+heroes);for(let h=1;h<=heroes;++h)names.push(`inspect${heroes}-${h}`);}
 for(const name of names){
  const s=read(name),w=environment(s);await w.flush();
  assert.doesNotThrow(()=>w.context.rpgCombat.validateState(s),name);
  assert.equal(s.audio.volumes.ambience,0);assert.equal(s.audio.volumes.effects,0);
  assert(s.quickTrial&&s.brakkTrial,"Tail of the document must survive after the entire equipment/skill catalogue");
  assert(!w.find("world-title").textContent.includes("DISCONNECTED"),name);
  if(name.startsWith("intro")){
   assert(s.combat.equipment.items.length>=24&&s.combat.talents.nodes.length===16);
   assert.equal(w.find("world-copy").textContent,s.combat.dungeon.narration.text);
  }
  await w.refresh();assert(!w.find("world-title").textContent.includes("DISCONNECTED"),name+" poll");
 }
 assert.equal(read("eight-units").combat.units.length,8);
 assert.equal(read("unavailable").ok,false);
 console.log("State stream UI: 20 complete real API snapshots parse and validate, muted narration/catalogues/tail preserved, 1-4 heroes/owned inspection/eight units remain connected on repeated polls");
})().catch(error=>{console.error(error);process.exit(1);});

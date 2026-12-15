"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment}=require("./live_ui_harness");
const base=process.argv[2],read=s=>JSON.parse(fs.readFileSync(base+s,"utf8"));
(async()=>{
 const w=environment(read(""));await w.flush();
 assert(!w.find("trial-skill-11"));
 w.state=read(".level3");await w.refresh();
 assert.equal(w.state.combat.skills.definitions.find(d=>d.id===11).learned,true);
 assert.equal(w.find("trial-skill-11").getAttribute("aria-disabled"),"false","A new learned profile must replace the old level-1 button gate without reloading the page.");
 await w.find("trial-skill-11").emit("click");await w.flush();
 assert.equal(w.requests.filter(r=>r.body?.action==="skill-preview"&&r.body.skill==="11").length,1);
 w.state=read("");await w.refresh();
 assert(!w.find("trial-skill-11"),"Returning to level 1 must remove Breach.");
 console.log("Brakk level switch: learned state changes in both directions without a page reload passed");
})().catch(e=>{console.error(e);process.exit(1);});

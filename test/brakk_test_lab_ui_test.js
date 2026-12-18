"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment,walk}=require("./live_ui_harness");
const base=process.argv[2],read=s=>JSON.parse(fs.readFileSync(base+s,"utf8"));
(async()=>{
 const w=environment(read(".setup"));await w.flush();
 assert.deepEqual(w.find("brakk-test-mode").children.map(n=>n.textContent),["Dungeon Test","Sandbox"]);
 assert(!w.find("brakk-raider-hp")&&!w.find("brakk-profile-level")&&!w.find("quick-edit-skills"));
 assert(!w.requests.some(r=>r.method==="POST"),"Opening the modern setup never starts a legacy mode.");
 const p=environment(read(".playing"));await p.flush();assert.deepEqual(p.find("brakk-skill-row").children.filter(n=>n.dataset.skill).map(n=>n.dataset.skill),["1","11","10"]);
 assert(p.find("brakk-enemy-hp").textContent.includes("200"));
 assert.equal(p.find("turn-order").children.length,1,"The passive target must not be announced as NEXT.");
 await p.find("trial-skill-11").emit("pointerdown",{pointerType:"touch"});await p.fireTimer(500);assert(!p.find("trial-info").textContent.includes("STRIKE"),"Breach help must describe physical placement, not an attack-timing tap.");await p.find("trial-info-close").emit("click");
 await p.find("menu-open").emit("click");assert(p.find("menu-restart-test").hidden,"The removed lab restart cannot be started from Menu.");
 const blocked=environment(read(".nolanding"));await blocked.flush();const before=blocked.requests.length;
 await blocked.find("trial-skill-11").emit("click");await blocked.flush();assert(!blocked.find("trial-panel").textContent.includes("No legal Breach landing"));
 assert(blocked.requests.slice(before).some(r=>r.url==="/api/combat/action"&&r.body.skill==="11"),"Distant enemies no longer prevent a free rush.");
 assert.equal(blocked.find("map-shell").hidden,true);
 const uncertain=environment(read(".uncertainpath"));await uncertain.flush();await uncertain.find("trial-skill-11").emit("click");await uncertain.flush();assert(uncertain.find("trial-panel").textContent.includes("steady readings along"));
 uncertain.state=read(".steadypath");await uncertain.refresh();assert(!uncertain.find("trial-panel").textContent.includes("steady readings along"),"A resolved path warning must clear even if the combat revision did not change.");

 console.log("Brakk test lab UI: removed legacy setup/restart, retained real bar order/passive target, physical help and blocked-skill reason passed");
})().catch(e=>{console.error(e);process.exit(1);});

"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment}=require("./live_ui_harness");
const base=process.argv[2],read=s=>JSON.parse(fs.readFileSync(base+s,"utf8"));
const post=w=>w.requests.filter(r=>r.method==="POST");
(async()=>{
 const w=environment(read(".playing"));await w.flush();const b=w.find("trial-skill-1");
 await b.emit("pointerenter",{pointerType:"mouse"});await w.flush();assert(!post(w).length,"Mouse hover must stay local.");await b.emit("pointerleave");
 await b.emit("pointerdown",{pointerType:"touch"});await w.fireTimer(500);await w.flush();
 assert(post(w).some(r=>r.body.action==="skill-range"&&r.body.skill==="1"),"Holding opens a non-casting board range preview.");
 assert.equal(w.find("trial-info").hidden,false);assert(w.find("trial-range-help").textContent.includes("Range: 1 hex"));
 await b.emit("pointerup");await b.emit("click");await w.flush();assert(!post(w).some(r=>r.body.action!=="skill-range"));
 const count=post(w).length;await w.fireTimer(800);assert(post(w).length>count,"An open guide renews its short board lease.");
 await w.find("trial-info-close").emit("click");await w.flush();assert.equal(post(w).at(-1).body.skill,"0");
 assert.equal(w.state.combat.ap,2);assert.equal(w.state.combat.damageSequence,0);
 const r=environment(read(".playing"));await r.flush();await r.find("trial-skill-11").emit("pointerdown",{pointerType:"touch"});await r.fireTimer(500);assert(r.find("trial-range-help").textContent.includes("Range: 3 hexes"));assert(r.find("trial-range-help").textContent.includes("area"));
 r.context.document.visibilityState="hidden";r.context.dispatchEvent(new r.context.CustomEvent("visibilitychange",{detail:null}));await r.flush();assert.equal(post(r).at(-1).body.skill,"0");r.context.document.visibilityState="visible";r.context.dispatchEvent(new r.context.CustomEvent("visibilitychange",{detail:null}));await r.flush();
 r.context.dispatchEvent(new r.context.CustomEvent("rpg:offline",{detail:null}));const offline=post(r).length;await r.fireTimer(800);assert.equal(post(r).length,offline,"Disconnected previews stop renewing.");
 const f=environment(read(".playing"));await f.flush();await f.find("trial-skill-10").emit("pointerdown",{pointerType:"touch"});await f.fireTimer(500);assert(f.find("trial-range-help").textContent.includes("straight line"));await f.find("trial-info-close").emit("click");
 // A short tap still starts the existing action without a preliminary range request.
 const quick=environment(read(".playing"));await quick.flush();await quick.find("trial-skill-11").emit("pointerdown",{pointerType:"touch"});await quick.find("trial-skill-11").emit("pointerup");await quick.find("trial-skill-11").emit("click");await quick.flush();assert(post(quick).some(r=>r.body.action==="skill-preview"));assert(!post(quick).some(r=>r.body.action==="skill-range"));
 const priority=environment(read(".playing"));await priority.flush();await priority.find("trial-skill-11").emit("pointerdown",{pointerType:"touch"});await priority.fireTimer(500);assert(!priority.find("trial-info").hidden);priority.state=read(".moving");await priority.refresh();assert(priority.find("trial-info").hidden,"A physical skill instruction must not stay hidden beneath an old range guide.");
 console.log("Range UI: hold/help/board request, release without cast, short-tap cast, shape/range text, close, renewal and offline lease stop passed");
})().catch(e=>{console.error(e);process.exit(1);});

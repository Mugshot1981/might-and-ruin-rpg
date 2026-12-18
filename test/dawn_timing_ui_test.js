"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment,clone}=require("./live_ui_harness");
const base=process.argv[2],read=s=>JSON.parse(fs.readFileSync(base+s,"utf8"));
(async()=>{
 for(const name of [".sun-ready",".sun-two",".sun-three",".sun-crit",".sun-hit",".heal-ready",".heal-first",".heal-second",".heal-crit",".heal-hit",".pulse"]){const s=read(name),w=environment(s);w.time=s.combat.skills.starts;await w.flush();assert.doesNotThrow(()=>w.context.rpgCombat.validateState(s),name);}
 const s=read(".sun-ready"),w=environment(s);w.time=s.combat.skills.starts+1200;await w.flush();let hits=0;
 w.onCombat=body=>{assert.equal(body.action,"skill-hit");assert.equal(body.run,String(w.state.combat.skills.starts));assert.equal(body.occurred,String(w.time));hits++;w.state=read(hits===1?".sun-two":hits===2?".sun-three":".sun-hit");};
 for(let ray=1;ray<=3;ray++){
  const b=w.find("trial-skill-12");assert.equal(b.getAttribute("aria-label"),`Solar Beam: TAP ${ray} / 3`);w.time=w.state.combat.skills.starts+1200;await w.refresh();await b.emit("pointerdown",{pointerType:"touch",pointerId:ray,timeStamp:w.time});await w.flush();assert.equal(hits,ray,"One tap accepts one ray only");await b.emit("pointerup",{pointerId:ray,timeStamp:w.time});await b.emit("click");await w.flush();assert.equal(hits,ray,"Release/click may not consume the next ray");
 }
 assert(!w.requests.some(r=>r.body.action==="skill-charge"));
 const keyboard=environment(s);keyboard.time=s.combat.skills.starts+1200;await keyboard.flush();keyboard.onCombat=body=>{assert.equal(body.action,"skill-hit");keyboard.state=read(".sun-two");};const kb=keyboard.find("trial-skill-12");await kb.emit("keydown",{key:"Enter",repeat:false});await keyboard.flush();await kb.emit("keydown",{key:"Enter",repeat:true});await kb.emit("keyup",{key:"Enter"});await kb.emit("click");await keyboard.flush();assert.equal(keyboard.requests.filter(r=>r.body.action==="skill-hit").length,1);
 const expired=environment(s);expired.time=s.combat.skills.starts+1800;await expired.flush();await expired.find("trial-skill-12").emit("pointerdown",{pointerId:4,timeStamp:expired.time});await expired.flush();assert(!expired.requests.some(r=>r.body.action==="skill-hit"));
 const popup=environment(read(".pulse"));await popup.flush();assert(popup.find("trial-impact").hidden);popup.state=read(".dazzled");await popup.refresh();assert(!popup.find("trial-impact").hidden);assert(popup.find("trial-impact").textContent.includes("30%"));assert(popup.find("trial-impact").textContent.includes("LESS DAMAGE"));await popup.fireTimer(1600);assert(popup.find("trial-impact").hidden);await popup.refresh();assert(popup.find("trial-impact").hidden,"Polling cannot replay a debuff receipt");
 const bad=clone(s);bad.combat.skills.sunRay=4;assert.throws(()=>w.context.rpgCombat.validateState(bad));bad.combat.skills.sunRay=1;bad.combat.skills.markTarget=999;assert.throws(()=>w.context.rpgCombat.validateState(bad));
 const heal=environment(read(".heal-crit"));heal.time=heal.state.combat.skills.starts+1600;await heal.flush();assert(heal.find("trial-panel").textContent.includes("third"));
 console.log("Dawn UI: three immediate Sun taps, no held/release casts, correct ray context/timestamps, no duplicate clicks/key repeats/expired presses, actual30%popup once, healing retained passed");
})().catch(e=>{console.error(e);process.exit(1);});

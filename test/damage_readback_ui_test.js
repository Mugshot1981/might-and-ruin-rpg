"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment,clone}=require("./live_ui_harness");
const base=process.argv[2],read=n=>JSON.parse(fs.readFileSync(base+n,"utf8"));
async function show(name){const w=environment(read(".ready"));w.time=read(name).combat.skills.serverNow;await w.flush();w.state=read(name);await w.refresh();assert(!w.find("trial-impact").hidden);return w;}
(async()=>{
 const w=await show(".damage"),box=w.find("trial-impact"),number=box.children.find(n=>n.className==="impact-number").textContent;
 await w.advance(1000);assert(!box.hidden&&!box.classList.contains("fading"),"The number must stay during the real board-result light window");
 await w.advance(2999);assert(!box.hidden&&!box.classList.contains("fading"),"Three full readable seconds begin after the light show");assert.equal(box.children.find(n=>n.className==="impact-number").textContent,number);
 await w.advance(1);assert(box.classList.contains("fading"));await w.advance(300);assert(box.hidden);await w.advance(4000);assert(box.hidden,"Polling cannot replay a finished receipt");
 for(const [name,hold] of [[".half",3500],[".finished",3000],[".late",3000]]){const v=await show(name);await v.advance(hold-1);assert(!v.find("trial-impact").classList.contains("fading"),name);await v.advance(1);assert(v.find("trial-impact").classList.contains("fading"),name);}
 const next=await show(".damage");next.onCombat=b=>assert.equal(b.action,"end-turn");await next.find("trial-end").emit("click");await next.flush();assert(next.find("trial-impact").hidden,"The next chosen action clears the old number");await next.advance(5000);assert(next.find("trial-impact").hidden);
 const move=await show(".damage");move.state=read(".move");await move.refresh();assert(move.find("trial-impact").hidden,"An actual own physical move clears the old result");
 const reset=await show(".damage");reset.state=read(".reset");await reset.refresh();assert(reset.find("trial-impact").hidden);reset.state=read(".second-damage");await reset.refresh();assert(!reset.find("trial-impact").hidden,"The first hit after Reset Fight must be shown despite restarting event IDs");
 const setup=environment(read(".setup"));await setup.flush();const mode=setup.find("brakk-test-mode");mode.value="4";await mode.emit("change");const select=setup.find("sandbox-monster-0");assert(select.children.some(n=>n.value==="9"||n.value===9));select.value="9";await select.emit("change");assert(setup.find("sandbox-enable-0").disabled&&!setup.find("sandbox-enable-0").checked);
 for(const value of [-1,1101,"1000"]){const bad=clone(read(".damage"));bad.combat.damageEvents[0].lightRemainingMs=value;assert.throws(()=>w.context.rpgCombat.validateState(bad));}
 if(process.argv[3]){const dawn=n=>JSON.parse(fs.readFileSync(process.argv[3]+n,"utf8"));const heal=environment(dawn(".heal-ready"));await heal.flush();heal.state=dawn(".heal-hit");await heal.refresh();assert(!heal.find("trial-impact").hidden);await heal.advance(1299);assert(!heal.find("trial-impact").hidden);await heal.advance(1);assert(heal.find("trial-impact").hidden,"Healing retains its existing1.3s presentation");}
 console.log("Damage readback: actual API light deadlines, stable light+3s hold/short fade, late delivery, no poll replay, next action/physical move retirement and fixed Training Dummy selection passed");
})().catch(e=>{console.error(e);process.exit(1);});

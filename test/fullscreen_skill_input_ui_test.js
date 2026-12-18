"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment,clone}=require("./live_ui_harness");
const base=process.argv[2],read=n=>JSON.parse(fs.readFileSync(base+n,"utf8"));
const count=w=>w.requests.filter(r=>r.body.action==="skill-hit").length;
async function world(s){const w=environment(s);w.time=s.combat.skills.starts+1200;await w.flush();return w;}
async function touch(w,id=1,extra={}){const target=w.find("trial-skill-input");assert(target&&!target.hidden,"An owned active minigame needs full-screen input");await w.input(target,"pointerdown",{pointerType:"touch",pointerId:id,timeStamp:w.time,...extra});await w.flush();return target;}
async function pageTouch(w,target,id=1,extra={}){await w.input(target,"pointerdown",{pointerType:"touch",pointerId:id,timeStamp:w.time,...extra});await w.flush();return target;}
(async()=>{
 const ready=read(".sun-ready"),w=await world(ready);let hits=0;
 w.onCombat=body=>{assert.equal(body.action,"skill-hit");assert.equal(body.occurred,String(w.time));assert.equal(body.run,String(w.state.combat.skills.starts));w.state=read(++hits===1?".sun-two":hits===2?".sun-three":".sun-hit");};
 for(let ray=1;ray<=3;ray++){
  w.time=w.state.combat.skills.starts+1200;await w.refresh();
  const targets=[w.context.document.body,w.find("character-inventory"),w.find("trial-skill-1").children[0].children[0]];
  const surface=await pageTouch(w,targets[ray-1],ray,{clientX:ray===1?0:843,clientY:ray===1?0:389});
  assert.equal(hits,ray,"A touch anywhere resolves one ray immediately");
  await w.input(surface,"pointerdown",{pointerId:ray+20,isPrimary:false,timeStamp:w.time});await w.flush();assert.equal(hits,ray,"A second finger cannot resolve another ray");
  await w.input(surface,"pointerup",{pointerId:ray});await w.input(surface,"click",{pointerId:ray});await w.flush();assert.equal(hits,ray,"Release/click cannot resolve the following ray");
 }
 assert(w.find("trial-skill-input").hidden,"Normal controls return when the run finishes");
 const mend=await world(read(".heal-crit"));mend.time=mend.state.combat.skills.starts+1600;await mend.refresh();mend.onCombat=body=>{assert.equal(body.action,"skill-hit");mend.state=read(".heal-hit");};
 const surface=await touch(mend);assert.equal(count(mend),1);const tab=mend.find("character-inventory");
 await mend.input(tab,"click");await mend.flush();assert.equal(mend.find("trial-skill-input").hidden,true);assert.equal(tab.getAttribute("aria-current"),"false","The finishing click cannot open another control");
 await mend.input(tab,"pointerdown",{pointerId:2});await mend.input(tab,"pointerup",{pointerId:2});await mend.input(tab,"click");await mend.flush();assert.equal(tab.getAttribute("aria-current"),"page","A fresh press after completion restores normal controls");
 const blocked=await world(ready);blocked.onCombat=()=>{};await touch(blocked,1);await blocked.input(blocked.find("trial-skill-input"),"pointerdown",{pointerId:2,timeStamp:blocked.time});await blocked.flush();assert.equal(count(blocked),1,"Holding and additional pointer-downs cannot duplicate the hit");
 const menuEvent=await blocked.input(blocked.context.document.body,"contextmenu");assert(menuEvent.defaultPrevented,"Holding on any part of an active game cannot open a context menu");
 await blocked.input(blocked.find("trial-skill-input"),"pointercancel",{pointerId:1});blocked.offline=true;await blocked.refresh();assert(blocked.find("trial-skill-input").hidden);
 for(const change of [s=>s.combat.skills.phase="preview",s=>s.combat.skills.phase="aim",s=>s.combat.skills.phase="leap",s=>s.combat.skills.phase="breach",s=>s.combat.skills.enabled=false,s=>s.session.me=2,s=>s.combat.skills.actor=2]){
  const s=clone(ready);change(s);const v=environment(ready);await v.flush();v.context.rpgTrialPanel.render(s,true,false);assert(v.find("trial-skill-input").hidden,"Preview, targeting and another controller never gain full-screen timing input");
 }
 const beforeStart=await world(ready);const preview=clone(ready);preview.combat.skills.phase="preview";beforeStart.context.rpgTrialPanel.render(preview,true,false);const icon=beforeStart.find("trial-skill-12");await beforeStart.input(icon,"pointerdown",{pointerId:1,timeStamp:beforeStart.time});beforeStart.context.rpgTrialPanel.render(ready,true,false);await beforeStart.input(icon,"pointerup",{pointerId:1});await beforeStart.input(icon,"click");await beforeStart.flush();assert.equal(count(beforeStart),0,"A press begun before the game cannot become its timing input");
 const key=await world(ready);key.onCombat=()=>{};const keys=key.find("trial-skill-input");await key.input(keys,"keydown",{key:"Enter",repeat:false,detail:0});await key.flush();await key.input(keys,"keydown",{key:"Enter",repeat:true,detail:0});await key.input(keys,"keyup",{key:"Enter",detail:0});await key.input(keys,"click",{detail:0});assert.equal(count(key),1,"A held key and generated click count once");
 const future=await world(ready);future.time=future.state.combat.skills.starts-100;await future.refresh();await touch(future);assert.equal(count(future),0,"The gap before a ray retains its existing timing guard");
 const iconPress=await world(ready);iconPress.onCombat=()=>{};await pageTouch(iconPress,iconPress.find("trial-skill-12"));assert.equal(count(iconPress),1,"The selected icon cannot also process the captured press");
 for(const name of [".heal-crit",".pulse"]){const v=await world(read(name));v.time=v.state.combat.skills.starts+(name===".heal-crit"?1600:1200);await v.refresh();v.onCombat=b=>assert.equal(b.action,"skill-hit");await touch(v);assert.equal(count(v),1,name);}
 if(process.argv[3]){
  const legacy=JSON.parse(fs.readFileSync(process.argv[3],"utf8"));
  for(const id of [1,2,3,5]){const s=clone(legacy),k=s.combat.skills;k.phase="timing";k.selected=id;k.actor=s.combat.active;k.starts=1000;k.units.find(u=>u.actor===k.actor).cooldowns[id-1]=0;const v=await world(s);v.context.rpgUi.inspect(k.actor);await v.refresh();v.find("trial-panel").hidden=false;v.context.rpgTrialPanel.render(s,true,false);await v.flush();v.onCombat=b=>assert.equal(b.action,"skill-hit");await touch(v);assert.equal(count(v),1,"Retained legacy skill "+id);}
 }
 if(process.argv[4])for(const id of [1,10]){
  // Component fixtures represent resuming the existing learned Sandbox build into a timing run.
  const s=JSON.parse(fs.readFileSync(process.argv[4],"utf8")),k=s.combat.skills;
  s.sandbox.stage="playing";s.sandbox.canEdit=s.sandbox.canPause=false;s.combat.equipment.canChange=s.combat.equipment.canChangeWeapons=false;k.phase="timing";k.selected=id;k.actor=s.combat.active;k.starts=1000;
  const unit=k.units.find(u=>u.actor===k.actor);unit.availability[id-1]="";unit.cooldowns[id-1]=0;
  const v=await world(s);assert.doesNotThrow(()=>v.context.rpgCombat.validateState(s));v.onCombat=b=>assert.equal(b.action,"skill-hit");await touch(v);assert.equal(count(v),1,"Warrior skill "+id);
 }
 console.log("Full-screen skill input: actual Sun/Mending/Dazzle states, edge taps, correct timestamps/run, ownership, targeting, delayed starts, hold/multitouch, keyboard, offline and trailing-click guards passed");
})().catch(e=>{console.error(e);process.exit(1);});

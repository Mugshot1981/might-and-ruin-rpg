"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment}=require("./live_ui_harness");
const prefix=process.argv[2],read=s=>JSON.parse(fs.readFileSync(prefix+s,"utf8"));
(async()=>{
 for(const name of ["setup","placing","paused","build","hero2","removed","item","active","playing","reset","dungeon","maximum1","maximum4"]){const s=read("."+name),w=environment(s);await w.flush();assert.doesNotThrow(()=>w.context.rpgCombat.validateState(s),name);assert(!w.find("world-title").textContent.includes("DISCONNECTED"),name);}
 for(let id=5;id<=8;++id){const s=read(".monster"+id),w=environment(s);await w.flush();assert.doesNotThrow(()=>w.context.rpgCombat.validateState(s),"active monster "+id);assert(!w.find("world-title").textContent.includes("DISCONNECTED"));}
 const solo=environment(read(".maximum1"));await solo.flush();assert.equal(solo.find("turn-order").children.length,12);assert(!solo.find("turn-order").textContent.includes("NEXT"),"Passive dummies remain inspectable without being announced as the next activation.");
 const setup=environment(read(".setup"));await setup.flush();assert.deepEqual(setup.find("brakk-test-mode").children.map(n=>n.textContent),["Dungeon Test","Sandbox"]);
 setup.find("brakk-test-mode").value="4";await setup.find("brakk-test-mode").emit("change");assert.equal(setup.find("sandbox-monster-0").children.length,setup.state.sandbox.monsters.length);
 await setup.find("sandbox-add-dummy").emit("click");assert(setup.find("sandbox-monster-1"));setup.onSandbox=(path,body)=>{assert.equal(path,"/api/sandbox/start");assert.equal(body.count,"2");assert.equal(body.monster1,"5");assert(!Object.keys(body).some(k=>/pattern|foot|piece|tile/.test(k)));setup.state=read(".placing");return {ok:true};};
 await setup.find("quick-start").emit("click");await setup.flush();assert(!setup.find("world-layer").hidden);assert(setup.find("quick-start").hidden);
 const w=environment(read(".build"));await w.flush();assert(!w.find("menu-sandbox").hidden&&w.find("menu-restart-test").hidden&&w.find("menu-new-test").hidden);
 assert.deepEqual(w.find("brakk-skill-row").children.map(n=>n.id),["trial-skill-1","trial-skill-12","trial-skill-13","trial-skill-14"]);
 await w.find("character-talents").emit("click");await w.find("talent-archetype-dawnweaver").emit("click");await w.find("talent-node-sunlance").emit("click");assert.equal(w.find("talent-points").textContent,"2 talent points");assert.equal(w.find("talent-learn").textContent,"Remove talent");assert(!w.find("talent-learn").disabled);
 w.onSandbox=(path,body)=>{assert.equal(body.action,"talent-remove");assert.equal(body.talent,"8");w.state=read(".removed");return {ok:true};};await w.find("talent-learn").emit("click");await w.flush();assert.equal(w.find("talent-learn").textContent,"Learn");
 await w.find("menu-open").emit("click");await w.find("menu-sandbox").emit("click");assert(!w.find("sandbox-backdrop").hidden);assert.equal(w.find("sandbox-item").children.length,w.state.combat.equipment.items.length);
 w.onSandbox=(path,body)=>{assert.equal(body.action,"item");assert.equal(body.item,"23");w.state=read(".item");return {ok:true};};w.find("sandbox-item").value="23";await w.find("sandbox-give-item").emit("click");await w.flush();assert(w.state.combat.inventory.slots.includes(23));
 w.onSandbox=(path,body)=>{assert.equal(body.action,"resume");w.state=read(".playing");return {ok:true};};await w.find("sandbox-play").emit("click");await w.flush();assert(!w.find("sandbox-give-item").disabled&&w.find("sandbox-active-3").disabled);
 const playing=environment(read(".playing"));await playing.flush();await playing.find("character-talents").emit("click");await playing.find("talent-archetype-dawnweaver").emit("click");await playing.find("talent-node-mending-light").emit("click");assert(!playing.find("talent-learn").disabled);
 const d=environment(read(".dungeon"));await d.flush();assert(d.find("menu-sandbox").hidden&&!d.state.combat.talents.free);assert.equal(d.state.combat.progression.points,0);
 console.log("Sandbox UI: only Dungeon/Sandbox modes, catalogue-driven monsters/items, no chosen foot IDs, automatic setup, free shared talent removal, item grants, paused/live guards and clean Dungeon state passed");
})().catch(error=>{console.error(error);process.exit(1);});

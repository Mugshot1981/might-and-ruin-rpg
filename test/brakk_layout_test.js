"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment,walk,clone}=require("./live_ui_harness");
const base=process.argv[2],read=suffix=>JSON.parse(fs.readFileSync(base+(suffix||""),"utf8"));
(async()=>{
 const w=environment(read());await w.flush();
 // Missing own-character anchoring, accidental target/cast requests and enemy AP leakage fail these checks.
 assert(w.find("character-tabs"),"Combat needs its own character navigation.");
 assert.equal(w.find("character-tabs").hidden,false);
 assert.equal(w.find("character-inventory").disabled,false);assert.equal(w.find("character-talents").disabled,false);
 assert.equal(w.find("brakk-hero-name").textContent,"Brakk");assert.equal(w.find("brakk-hero-hp").textContent,"80 / 80");
 assert.equal(w.find("brakk-ap").textContent,"2 AP");assert.equal(w.find("brakk-portrait").src,"/assets/brakk-01.webp");
 assert.equal(w.find("brakk-enemy-name").textContent,"Raider");assert.equal(w.find("brakk-enemy-hp").textContent,"40 / 40");
 const slots=w.find("brakk-skill-row");assert.equal(slots.children.length,2);
 assert.equal(slots.querySelectorAll("button").length,2,"Unlearned Breach takes no position in the live row.");assert(!w.find("trial-skill-11"));
 assert.notEqual(w.find("trial-end").parentElement,slots,"End Turn is separate from ability positions.");
 const actions=()=>w.requests.filter(r=>r.url==="/api/combat/action");const before=actions().length;
 const enemyButton=walk(w.find("turn-order"),n=>n.dataset.actor==="2");assert(enemyButton);
 assert(enemyButton.children.some(n=>n.tagName==="img"),"The enemy uses a portrait instead of only R1.");
 await enemyButton.emit("click");await w.flush();assert.equal(actions().length,before);assert.equal(w.find("brakk-hero-name").textContent,"Brakk");
 assert.equal(w.find("trial-skill-1").textContent,"");assert.equal(w.find("trial-skill-10").getAttribute("aria-label"),"Faultline");
 await w.find("character-inventory").emit("click");assert.equal(actions().length,before);await w.find("character-combat").emit("click");
 // Inspect a second enemy locally, then automatically return to the enemy whose real intent arrives.
 const c=w.state.combat,k=c.skills,guard=clone(c.enemies[0]),unit=clone(c.units.find(u=>u.kind==="enemy"));
 Object.assign(guard,{id:3,label:"R2",name:"Guard",patternId:9,tile:27,hp:30,maxHp:30});
 Object.assign(unit,{id:3,patternId:9,tile:27,hp:30,maxHp:30});c.enemies.push(guard);c.units.push(unit);c.order.push(3);
 c.units.find(u=>u.kind==="hero").threats.push({enemy:3,value:0});
 c.attacks.push({target:3,damage:0});
 k.units.push({...clone(k.units.find(u=>u.actor===2)),actor:3});Object.assign(w.state.tiles[26],{status:"known",patternId:9,facing:unit.facing});
 w.context.rpgCombat.validateState(w.state);await w.refresh();const other=walk(w.find("turn-order"),n=>n.dataset.actor==="3");assert(other);
 await other.emit("click");await w.flush();assert.equal(w.find("brakk-enemy-name").textContent,"Guard");assert.equal(w.find("brakk-enemy-hp").textContent,"30 / 30");assert.equal(actions().length,before);
 w.state=read(".enemy");await w.refresh();
 assert.equal(w.find("brakk-hero-name").textContent,"Brakk");assert.equal(w.find("brakk-enemy-name").textContent,"Raider");
 assert.equal(w.find("brakk-ap").textContent,"— AP","Enemy AP must not be presented as the hero's AP.");
 assert.equal(w.find("trial-boss-banner").hidden,false);assert.equal(w.find("trial-enemy-skill-icon").alt,"Weapon Strike");
 assert(w.find("brakk-enemy-panel").children.includes(w.find("trial-boss-banner")),"Announced actions belong to their enemy card.");
 const current=walk(w.find("turn-order"),n=>n.getAttribute("aria-current")==="true");assert.equal(current.dataset.actor,"2");assert(current.textContent.includes("NOW"));
 w.offline=true;await w.refresh();assert.equal(w.find("trial-end").disabled,true);assert.equal(w.find("trial-skill-1").getAttribute("aria-disabled"),"true");
 assert.equal(w.find("brakk-hero-name").textContent,"Brakk");assert.equal(w.find("map-shell").hidden,true);
 if(process.argv[3]){
  // Use the real two-hero API fixture to keep shared character ownership in the new presentation.
  const coop=JSON.parse(fs.readFileSync(process.argv[3],"utf8"));coop.combat.scenario="brakk-trial-01";coop.quickTrial.enabled=true;
  coop.combat.skills.definitions=read().combat.skills.definitions;coop.combat.brakk=read().combat.brakk;for(const u of coop.combat.skills.units){u.cooldowns.push(0,0);u.availability=Array(11).fill("");}
  const party=environment(coop);await party.flush();party.context.rpgCombat.validateState(coop);
  assert.equal(party.find("brakk-hero-name").textContent,"Brakk");
  const switcher=walk(party.find("brakk-hero-card"),n=>n.className==="brakk-hero-switch");assert.equal(switcher.children.length,2);
  await switcher.children[1].emit("click");await party.flush();assert.equal(party.find("brakk-hero-name").textContent,"Veyra");assert.equal(party.find("brakk-ap").textContent,"— AP");
  assert.equal(party.find("trial-end").disabled,true);assert.equal(party.find("trial-skill-1").getAttribute("aria-disabled"),"true");
  await walk(party.find("turn-order"),n=>n.dataset.actor==="1").emit("click");await party.flush();assert.equal(party.find("brakk-hero-name").textContent,"Brakk");
  party.state.combat.skills.phase="timing";party.state.combat.skills.actor=1;party.state.combat.skills.selected=10;
  await party.refresh();await walk(party.find("turn-order"),n=>n.dataset.actor==="2").emit("click");await party.flush();
  assert.equal(party.find("brakk-hero-name").textContent,"Brakk","Inspecting another hero must not hide an active SLAM.");
  assert(party.find("trial-skill-10").textContent.includes("SLAM"));assert.equal(party.requests.filter(r=>r.url==="/api/combat/action").length,0);
 }
 console.log("Brakk layout: fixed owner identity, packed unlocked positions, separate End Turn, local enemy inspection, portrait turns, announced actor, AP ownership and offline guard passed");
})().catch(error=>{console.error(error);process.exit(1);});

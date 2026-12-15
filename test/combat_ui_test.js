"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs");
const {environment,clone}=require("./live_ui_harness.js");
(async()=>{
 const raw=JSON.parse(fs.readFileSync(process.argv[2],"utf8")),state=clone(raw),actor=state.combat.units.find(u=>u.id===state.combat.active);
 state.session.me=actor.controller;
 const world=environment(state);await world.flush();await world.enter();const e=world.elements;
 assert.equal(world.context.rpgApp.currentScreen(),"game");assert.equal(e["setup-panel"].hidden,true);assert.equal(e["hud"].hidden,false);assert.equal(e["combat-end"].disabled,false);
 assert.equal(e["world-prompt"].textContent.includes("Tap the marked hex"),false,"Physical movements are never simulated by tapping the UI");
 const activeHero=state.session.heroes.find(h=>h.id===actor.id),ownOther=state.session.heroes.find(h=>h.id!==actor.id&&h.controller===actor.controller),foreign=state.session.heroes.find(h=>h.controller!==actor.controller);
 if(foreign){await world.tile(foreign.tile).emit("click");assert.equal(world.context.rpgUi.inspectedHero(),activeHero.id);}
 if(ownOther){await world.ownHero(ownOther.id).emit("click");assert.equal(world.context.rpgUi.inspectedHero(),ownOther.id);assert.equal(e["combat-end"].disabled,true);await e["attack-skill"].emit("click");assert.equal(world.context.rpgApp.attackSelected(),false);await world.ownHero(activeHero.id).emit("click");}
 const target=state.combat.attacks.find(a=>a.target===6&&a.damage>0);assert(target);const enemy=state.combat.enemies.find(a=>a.id===target.target);
 await world.tile(enemy.tile).emit("click");assert.equal(world.requests.filter(r=>r.url==="/api/combat/action").length,0,"Target inspection alone must not attack");
 await e["attack-skill"].emit("pointerdown");await world.fireTimer(500);await e["attack-skill"].emit("pointerup");await e["attack-skill"].emit("click");assert.equal(e["skill-tooltip"].hidden,false);assert.equal(world.context.rpgApp.attackSelected(),false,"Hold explains without arming");
 await e["attack-skill"].emit("click");assert.equal(world.context.rpgApp.attackSelected(),true);
 world.onCombat=body=>{if(body.action==="attack"){
   assert.equal(Number(body.actor),actor.id);assert.equal(Number(body.target),target.target);
   const after=JSON.parse(fs.readFileSync(process.argv[2]+".afterattack","utf8"));world.state=after;world.state.session.me=actor.controller;
 }};
 await world.tile(enemy.tile).emit("click");await world.flush();assert.equal(world.requests.filter(r=>r.url==="/api/combat/action"&&r.body.action==="attack").length,1);
 assert.equal(e["attack-skill"].getAttribute("aria-disabled"),"true");assert.equal(world.state.combat.enemies.find(u=>u.id===enemy.id).hp,35);
 const damage=e["damage-layer"].children;assert.equal(damage.length,1,"Actual hero hit must create one damage number");assert.match(damage[0].textContent,/25/);
 await world.refresh();assert.equal(e["damage-layer"].children.length,1,"Polling the same hit must not duplicate it");
 const seq=world.state.combat.damageSequence+1;world.state.combat.damageSequence=seq;world.state.combat.damageEvents.push({id:seq,actor:enemy.id,target:actor.id,tile:actor.tile,amount:7});await world.refresh();
 assert.equal(e["damage-layer"].children.length,2,"Actual monster damage must also be displayed");assert.match(e["damage-layer"].children[1].textContent,/7/);
 assert(Number(e["damage-layer"].children[0].children[0].getAttribute("font-size"))>Number(e["damage-layer"].children[1].children[0].getAttribute("font-size")),"Larger damage has a larger number");
 await e["menu-open"].emit("click");assert.equal(e["modal-backdrop"].hidden,false);assert.equal(e["combat-end"].disabled,true);await e["modal-close"].emit("click");
 world.offline=true;await world.refresh();assert.equal(e["combat-end"].disabled,true);assert.equal(e["attack-skill"].getAttribute("aria-disabled"),"true");
 console.log("Live combat UI: native snapshot, own-hero inspection, foreign-owner refusal, physical-only movement, target/hold/attack separation, server damage, menu and offline guards passed");
})().catch(error=>{console.error(error);process.exitCode=1;});

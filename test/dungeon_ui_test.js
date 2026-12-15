"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment,walk}=require("./live_ui_harness");
const prefix=process.argv[2],read=s=>JSON.parse(fs.readFileSync(prefix+s,"utf8"));
const acceptance=s=>JSON.parse(fs.readFileSync(prefix+"-acceptance"+s,"utf8"));
const posts=w=>w.requests.filter(r=>r.method==="POST"&&r.body.action!=="skill-range");
(async()=>{
 for(const suffix of [".placing",".explore",".four-heroes",".hero2",".hero2-changed"]){const s=read(suffix),v=environment(s);await v.flush();assert.doesNotThrow(()=>v.context.rpgCombat.validateState(s),suffix);}
 const setup=environment(read(".placing"));await setup.flush();assert(setup.find("quick-trial").textContent.includes("Karpoort"));assert(setup.find("quick-trial").textContent.includes("Place Brakk"));assert(!setup.find("quick-trial").textContent.includes("T11"));
 const w=environment(read(".explore"));await w.flush();assert(w.find("brakk-status").textContent.includes("Exploring"));assert(w.find("trial-panel").textContent.includes("Karpoort"));assert(w.find("dungeon-next").disabled);
 await w.find("character-inventory").emit("click");assert.equal(w.find("inventory-capacity").textContent,"1 / 10");assert.equal(w.find("inventory-slot-0-count").textContent,"3");assert(!w.find("character-talents").disabled);
 const other=environment(read(".hero2"));await other.flush();other.context.rpgUi.inspect(2);await other.refresh();await other.find("character-inventory").emit("click");assert(other.find("brakk-hero-name").textContent.includes("Veyra"));assert(other.requests.some(r=>r.url==="/api/state?hero=2"));
 const idle=environment(read(".idle"));await idle.flush();idle.find("brakk-test-mode").value="3";await idle.find("brakk-test-mode").emit("change");idle.find("dungeon-heroes").value="4";await idle.find("dungeon-heroes").emit("change");assert(!idle.find("quick-start").disabled);await idle.find("quick-start").emit("click");await idle.flush();const start=posts(idle).at(-1);assert.equal(start.url,"/api/dungeon/start");assert.equal(start.body.heroes,"4");assert.equal(start.body.owner4,"1");
 for(const suffix of [".alarm",".arrival",".arrived",".move",".cleared",".exit",".second",".finish-ready",".complete"]){const s=acceptance(suffix),v=environment(s);await v.flush();assert.doesNotThrow(()=>v.context.rpgCombat.validateState(s),suffix);}
 const arrival=environment(acceptance(".arrival"));await arrival.flush();for(const tab of ["inventory","talents"]){await arrival.find("character-"+tab).emit("click");assert(!arrival.find("physical-enemy-banner").hidden);assert(arrival.find("physical-enemy-banner").textContent.includes("Move Guardian"));assert(!arrival.find("physical-enemy-banner").textContent.includes("face"));}
 const exit=environment(acceptance(".exit"));await exit.flush();assert(!exit.find("dungeon-next").disabled);await exit.find("dungeon-next").emit("click");await exit.flush();assert.equal(posts(exit).at(-1).body.action,"dungeon-next");
 const second=environment(acceptance(".second"));await second.flush();assert(second.find("dungeon-summary").textContent.includes("Sorteernis"));assert(second.find("map-shell").hidden);
 const complete=environment(acceptance(".complete"));await complete.flush();assert(complete.find("trial-panel").textContent.includes("gold looted"));assert(complete.find("dungeon-next").disabled);
 const changed=environment(read(".hero2-changed"));await changed.flush();changed.context.rpgUi.inspect(2);await changed.refresh();await changed.find("character-inventory").emit("click");assert.equal(changed.find("equipment-damage").textContent,"0");assert.equal(changed.find("inventory-capacity").textContent,"2 / 10");
 for(const mutate of [s=>s.combat.dungeon.stage="typo",s=>s.combat.dungeon.gather=[99],s=>s.combat.dungeon.viewActor=12,s=>s.combat.dungeon.room=3]){const s=read(".explore");mutate(s);const v=environment(s);await v.flush();assert.throws(()=>v.context.rpgCombat.validateState(s));}
 console.log("Dungeon UI: actual API snapshot validation, focused placement, room context, safe next gate, stacked stock, selected hero inspection and corrupt data refusal passed");
})().catch(error=>{console.error(error);process.exit(1);});

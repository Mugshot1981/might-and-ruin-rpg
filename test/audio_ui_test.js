"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment}=require("./live_ui_harness");
(async()=>{
 const state=JSON.parse(fs.readFileSync(process.argv[2],"utf8"));const original=state.combat.revision;
 const world=environment(state);await world.flush();const edits=[];
 world.onAudio=body=>{edits.push(body);const version=world.state.audio.volumes.version;assert.equal(Number(body.version),version);const value={ambience:Number(body.ambience),effects:Number(body.effects),version:version+1};world.state.audio.volumes=value;return {ok:true,...value};};
 await world.find("menu-open").emit("click");assert(!world.find("modal-backdrop").hidden);await world.find("menu-volume").emit("click");
 assert(!world.find("audio-settings").hidden&&world.find("board-settings").hidden);
 const bg=world.find("volume-ambience"),fx=world.find("volume-effects");assert.equal(bg.value,"25");assert.equal(fx.value,"75");
 bg.value="0";await bg.emit("input");await world.fireTimer(120);assert.equal(edits.length,1);assert.equal(edits[0].ambience,"0");assert.equal(edits[0].effects,"75");assert.equal(bg.getAttribute("aria-valuetext"),"Muted");
 fx.value="0";await fx.emit("change");await world.flush();assert.equal(edits.length,2);assert.equal(edits[1].ambience,"0");assert.equal(edits[1].effects,"0");
 // A second drag while the first request is in flight must retain the latest setting.
 let release;world.onAudio=body=>{edits.push(body);return new Promise(resolve=>{release=()=>{const value={ambience:Number(body.ambience),effects:Number(body.effects),version:world.state.audio.volumes.version+1};world.state.audio.volumes=value;resolve({ok:true,...value});};});};
 bg.value="40";await bg.emit("change");await world.flush();assert.equal(edits.length,3);
 bg.value="55";await bg.emit("input");await world.fireTimer(120);assert.equal(edits.length,3);release();await world.flush();
 assert.equal(edits.length,4);assert.equal(edits[3].ambience,"55");release();await world.flush();assert.equal(bg.value,"55");
 assert.equal(world.state.combat.revision,original);assert(!world.requests.some(x=>x.url==="/api/combat/action"));
 world.state.audio.volumes={ambience:60,effects:20,version:10};await world.refresh();assert.equal(bg.value,"60");assert.equal(fx.value,"20");
 await world.find("volume-back").emit("click");assert(world.find("audio-settings").hidden&&!world.find("menu-main").hidden);
 world.offline=true;await world.refresh();assert(bg.disabled&&fx.disabled);
 world.offline=false;world.state.session.boot="f".repeat(32);world.state.audio.volumes={ambience:25,effects:75,version:1};await world.refresh();assert.equal(bg.value,"25");assert.equal(fx.value,"75");
 console.log("Audio UI: shared menu, independent mute, rapid edits, current version, remote changes, reconnect defaults and no combat actions passed");
})().catch(error=>{console.error(error);process.exit(1);});

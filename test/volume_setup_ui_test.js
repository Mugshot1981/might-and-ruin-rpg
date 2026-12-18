'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs');
const {environment}=require('./live_ui_harness');
(async()=>{
 const s=JSON.parse(fs.readFileSync(process.argv[2],'utf8')),w=environment(s);await w.flush();
 assert.equal(s.combat.phase,'setup');assert.equal(s.session.me,0);assert(w.find('app').hidden&&!w.find('quick-trial').hidden);
 const volume=w.find('quick-volume');assert(volume&&!volume.disabled,'Dungeon Test must expose usable Volume before starting or joining');
 const mode=w.find('brakk-test-mode'),heroes=w.find('dungeon-heroes');mode.value='3';await mode.emit('change');heroes.value='2';await heroes.emit('change');
 const revision=s.combat.revision,edits=[];
 w.onAudio=body=>{edits.push(body);const value={ambience:Number(body.ambience),effects:Number(body.effects),version:w.state.audio.volumes.version+1};w.state.audio.volumes=value;return {ok:true,...value};};
 await volume.emit('click');await w.flush();assert(!w.find('modal-backdrop').hidden&&!w.find('audio-settings').hidden);assert(w.find('menu-main').hidden);assert.equal(w.find('modal-title').textContent,'Volume');
 const music=w.find('volume-ambience'),fx=w.find('volume-effects');assert(!music.disabled&&!fx.disabled);music.value='0';await music.emit('change');await w.flush();fx.value='0';await fx.emit('change');await w.flush();assert.equal(edits.length,2);assert.equal(edits[1].ambience,'0');assert.equal(edits[1].effects,'0');
 assert.equal(w.state.session.controllers,0);assert.equal(w.state.session.heroCount,0);assert.equal(w.state.combat.revision,revision);
 assert(w.requests.filter(v=>v.method==='POST').every(v=>v.url==='/api/audio/volume'),'Volume must not join a player, start a test or spend an action');
 await w.find('volume-back').emit('click');await w.flush();assert(w.find('modal-backdrop').hidden);assert(!w.find('quick-trial').hidden);assert.equal(mode.value,'3');assert.equal(heroes.value,'2');
 await volume.emit('click');await w.flush();await w.find('modal-close').emit('click');assert(w.find('modal-backdrop').hidden);
 w.offline=true;await w.refresh();assert(volume.disabled&&music.disabled&&fx.disabled);
 console.log('Setup Volume: real guest setup, direct shared sliders, mute before Start, no player/game/actions, retained choices and close/offline guards passed');
})().catch(e=>{console.error(e);process.exit(1);});

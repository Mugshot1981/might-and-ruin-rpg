'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs');
const {environment,walk}=require('./live_ui_harness');
(async()=>{
 const state=JSON.parse(fs.readFileSync(process.argv[2],'utf8'));
 const actor=state.combat.units.find(u=>u.id===state.combat.active);state.session.me=actor.controller;
 state.combat.ap=2;state.combat.attacked=false;state.combat.skills.units.find(u=>u.actor===actor.id).cooldowns[1]=0;
 state.combat.skills.units.find(u=>u.actor===actor.id).cooldowns[4]=4;
 const w=environment(state);await w.flush();await w.enter();w.context.rpgUi.inspect(actor.id);await w.flush();
 assert(w.context.rpgTrialPanel,'The boss encounter has a skill panel');
 assert.equal(w.elements['map-shell'].hidden,true,'No digital board during boss combat');
 assert.equal(w.elements.hud.hidden,true,'Legacy HP and target UI are hidden');
 const panel=w.elements['trial-panel'];assert.equal(panel.hidden,false);
 const buttons=()=>panel.querySelectorAll('button').filter(n=>n.dataset.skill);
 assert.equal(buttons().length,5);
 const skill=id=>buttons().find(n=>n.dataset.skill===String(id));
 assert(!/READY|READY IN/.test(panel.textContent));
 assert.equal(skill(5).getAttribute('aria-disabled'),'true');
 const before=w.requests.filter(r=>r.url==='/api/combat/action').length;
 await skill(1).emit('pointerdown');await w.fireTimer(500);await skill(1).emit('pointerup');await skill(1).emit('click');await w.flush();
 assert.equal(w.find('trial-info').hidden,false);assert.equal(w.requests.filter(r=>r.url==='/api/combat/action').length,before);
 await w.find('trial-info-close').emit('click');
 w.onCombat=body=>{
  const c=w.state.combat,k=c.skills;
  if(body.action==='skill-preview'){k.phase='preview';k.actor=actor.id;k.selected=Number(body.skill);}
  if(body.action==='skill-start'){k.phase='timing';k.starts=w.time+1200;}
  if(body.action==='skill-hit'){k.phase='none';c.attacked=true;c.ap=0;for(const a of c.attacks)a.damage=0;c.damageSequence++;c.damageEvents.push({id:c.damageSequence,actor:actor.id,target:c.enemies[0].id,amount:4,tile:c.enemies[0].tile,critical:true,healing:false});}
  if(body.action==='health')k.health=!k.health;
  ++c.revision;
 };
 await skill(2).emit('click');await w.flush();assert.equal(w.requests.at(-2)?.body.action||w.requests.filter(r=>r.url==='/api/combat/action').at(-1).body.action,'skill-preview');
 assert.equal(w.state.combat.ap,state.combat.ap);
 await skill(2).emit('click');await w.flush();assert.equal(w.state.combat.skills.phase,'timing');
 w.time=w.state.combat.skills.starts+600;
 await skill(2).emit('pointerdown');await skill(2).emit('pointerup');await skill(2).emit('click');await w.flush();
 const hit=w.requests.filter(r=>r.url==='/api/combat/action'&&r.body.action==='skill-hit').at(-1);assert(hit);assert.equal(Number(hit.body.occurred),w.time);
 assert.equal(w.state.combat.ap,0);
 assert.equal(w.find('trial-units').children.length,3);
 assert(/12 \/ 12/.test(panel.textContent),'HP shown for heroes');
 assert(!w.find('trial-health'),'Health button removed');
 assert(/CRITICAL!/.test(w.find('trial-impact').textContent),'Large critical hit feedback');
 assert.equal(w.elements.board.children.length,0,'The hidden board renderer does not draw combat avatars');
 w.offline=true;await w.refresh();assert.equal(skill(1).getAttribute('aria-disabled'),'true');
 console.log('Trial panel: fixed icons, visual cooldowns, preview/start/timing tap, long-press info, visible HP, large crits, no map and offline guard passed');
})().catch(error=>{console.error(error);process.exitCode=1;});

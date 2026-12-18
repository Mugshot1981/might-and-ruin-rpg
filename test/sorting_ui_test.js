"use strict";
const assert=require('node:assert/strict'),fs=require('fs'),{environment}=require('./live_ui_harness');
const prefix=process.argv[2],read=s=>JSON.parse(fs.readFileSync(prefix+s,'utf8'));
(async()=>{
 for(const suffix of ['.food-table','.rope','.secured','.complete']){const s=read(suffix),w=environment(s);await w.flush();assert.doesNotThrow(()=>w.context.rpgCombat.validateState(s),suffix);if(suffix!=='.secured'&&suffix!=='.complete'){assert(!w.find('world-layer').hidden);assert(w.find('world-no').hidden);assert(w.find('world-yes').hidden);assert.equal(w.find('world-skip').textContent,'SKIP');assert(!w.find('world-skip').hidden);assert.equal(w.find('world-copy').textContent,s.combat.dungeon.interaction.text);}}
 const w=environment(read('.second'));await w.flush();w.state=read('.food-table');await w.refresh();assert.equal(w.find('loot-food-line').textContent,'3 food secured');assert(!w.find('loot-notice').hidden);await w.refresh();await w.fireTimer(3000);assert(w.find('loot-notice').hidden);await w.refresh();assert(w.find('loot-notice').hidden,'The same food receipt must not replay on polling');
 const secured=read('.secured').combat.dungeon;assert.equal(secured.food+secured.lostFood,4);assert(secured.rope);assert(read('.complete').combat.dungeon.rope);assert.equal(read('.rope').combat.dungeon.interaction.title,'ROPE FOUND');
 const no=environment(read('.rope'));await no.flush();no.onCombat=body=>{assert.equal(body.action,'world-choice');assert.equal(body.yes,'1');};await no.find('world-skip').emit('click');await no.flush();assert(no.find('world-layer').hidden);await no.refresh();assert(no.find('world-layer').hidden);
 const foreign=read('.rope');foreign.combat.dungeon.interaction.canRespond=false;const other=environment(foreign);await other.flush();assert.equal(other.find('world-copy').textContent,foreign.combat.dungeon.interaction.text);assert(other.find('world-skip').disabled);
 console.log('Sorting UI: actual food/rope receipts, four conserved provisions, retained rope and shared SKIP without poll replay passed');
})().catch(e=>{console.error(e);process.exit(1);});

'use strict';
const assert=require('node:assert/strict');const {environment,fixture,walk}=require('./live_ui_harness');
(async()=>{
 const s=fixture();s.session.lobbyRevision=1;s.session.lobby={active:false,players:0,stage:0,positions:[false,false,false,false],confirmed:[false,false,false,false],owners:[0,0,0,0]};
 const w=environment(s);await w.flush();
 assert.equal(w.requests.filter(r=>r.url==='/api/session/join').length,0,'Opening the page must not reserve a player position');
 const slot=walk(w.elements['flow-content'],n=>n.dataset.position==='1');assert(slot);
 w.onJoin=body=>{assert.equal(body.position,'1');Object.assign(w.state.session,{me:1,host:1,controllers:1});w.state.session.lobby.active=true;w.state.session.lobby.positions[0]=true;};
 await slot.emit('click');await w.flush();assert.equal(w.context.rpgApp.currentScreen(),'players');
 assert.equal(w.elements['flow-next'].disabled,true,'Character choice waits for an explicit player count');
 w.state.session.lobby.players=2;w.state.session.lobbyRevision++;await w.refresh();assert.equal(w.elements['flow-next'].disabled,true);
 w.state.session.controllers=2;w.state.session.lobby.positions[1]=true;await w.refresh();assert.equal(w.elements['flow-next'].disabled,false);
 w.onLobby=body=>{if(body.action==='characters')w.state.session.lobby.stage=1;if(body.action==='choose'){w.state.session.lobby.owners[Number(body.character)-1]=w.state.session.me;}w.state.session.lobbyRevision++;};
 await w.elements['flow-next'].emit('click');await w.flush();assert.equal(w.context.rpgApp.currentScreen(),'party');
 assert.equal(w.profile(1).getAttribute('aria-pressed'),'false','No default Brakk');
 await w.profile(3).emit('click');await w.flush();assert.equal(w.profile(3).getAttribute('aria-pressed'),'true');
 w.state.session.lobby.owners[0]=2;await w.refresh();assert.equal(w.profile(1).disabled,true,'Other players characters cannot be selected');
 w.state.session.me=2;await w.refresh();assert.equal(w.profile(3).disabled,true,'Every browser sees the same character reservation');
 w.state.session.lobby.stage=2;await w.refresh();assert.equal(w.context.rpgApp.currentScreen(),'dungeon');assert.equal(w.elements['flow-next'].disabled,true,'Only Player1 chooses dungeon');
 assert(!walk(w.elements['flow-content'],n=>n.dataset.dungeon==='first'),'Other players see a wait screen, no local dungeon chooser');
 const guest=environment(s);await guest.flush();assert.equal(guest.requests.filter(r=>r.url==='/api/session/join').length,0);
 if(process.argv[4]){
  const actual=JSON.parse(require('node:fs').readFileSync(process.argv[4],'utf8'));
  const native=environment(actual);await native.flush();await native.enter();
  assert.equal(native.context.rpgApp.currentScreen(),'setup');
  assert.match(native.elements['setup-heroes'].textContent,/Goblin Shaman/,'Board Setup must identify Veyra’s required physical piece before it is present');
  assert(!walk(native.elements['setup-heroes'],n=>n.dataset.link),'Fixed heroes must never ask for manual linking');
 }
 console.log('Shared lobby UI: no autojoin/default hero, explicit positions, filled-player gate, own choices and host dungeon passed');
})().catch(e=>{console.error(e);process.exitCode=1;});

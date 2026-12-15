'use strict';
const assert=require('node:assert/strict');const {environment,fixture}=require('./live_ui_harness');
(async()=>{
 const s=fixture();s.session.me=1;s.session.controllers=1;const w=environment(s);await w.flush();
 const d=w.context.document;d.fullscreenEnabled=true;let options;
 d.documentElement={requestFullscreen:async o=>{options=o;d.fullscreenElement=d.documentElement;}};
 await w.elements['home-menu'].emit('click');await w.elements.fullscreen.emit('click');await w.flush();
 assert.equal(options.navigationUI,'hide','Ask Chrome to hide browser navigation in fullscreen');
 assert.equal(w.elements['modal-backdrop'].hidden,true,'Successful fullscreen returns to the game view');
 d.fullscreenElement=null;d.documentElement.requestFullscreen=async()=>{const e=Error('Permissions policy denied fullscreen');e.name='TypeError';throw e;};
 await w.elements['fullscreen-home'].emit('click');await w.flush();
 assert.match(w.elements['flow-status'].textContent,/Permissions policy denied/,'Actual browser refusal must be visible outside the menu');
 console.log('Fullscreen UI: direct user activation, navigation request, return to view and actual refusal message passed');
})().catch(e=>{console.error(e);process.exitCode=1;});

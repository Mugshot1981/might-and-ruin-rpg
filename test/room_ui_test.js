"use strict";
const assert = require("node:assert/strict"),fs = require("node:fs");
const room = require("../phone-ui/room.js");
const {environment,fixture,clone,walk} = require("./live_ui_harness.js");
const length = ([a,b]) => Math.hypot(a.x-b.x,a.y-b.y);
function close(a,b) {assert(Math.abs(a-b)<1e-8,`${a} != ${b}`);}

(async () => {
  const single={id:"one",name:"One hex",floor:[{x:0,y:0}],doors:[]};
  assert.equal(room.create(single).boundary.length,6);
  const pair={id:"pair",name:"Two hexes",floor:[{x:0,y:0},{x:0,y:-2}],doors:[{x:0,y:0,facing:0}]};
  const shared=room.create(pair);assert.equal(shared.boundary.length,10,"A shared edge is a passage, not a wall");
  for(const segment of shared.boundary)close(length(segment),room.radius);
  for(let d=0;d<6;d++) {
    const a=room.edge({x:0,y:0},d),b=room.edge({x:room.dx[d],y:room.dy[d]},(d+3)%6);
    close(a[0].x,b[1].x);close(a[0].y,b[1].y);close(a[1].x,b[0].x);close(a[1].y,b[0].y);
  }
  const l={id:"l",name:"Small room",floor:[{x:0,y:0},{x:0,y:-2},{x:1,y:-1}],doors:[]};
  assert(room.create(l).contains({x:1,y:-1}));assert(!room.create(l).contains({x:0,y:2}));
  const large=fixture().room;large.floor.push({x:0,y:-8},{x:0,y:-10});
  assert.equal(room.create(large).contains({x:0,y:-10}),true,"A room can continue beyond 37 physical tiles");
  for(const broken of [Object.assign({},single,{floor:[]}),Object.assign({},single,{floor:[{x:0,y:0},{x:0,y:0}]}),
      Object.assign({},single,{floor:[{x:0,y:1}]}),Object.assign({},single,{doors:[{x:0,y:0,facing:0}]})])
    assert.throws(()=>room.create(broken));

  const world=environment(fixture(true));await world.flush();await world.enter();
  const image=walk(world.tile(1),n=>n.classList.contains("avatar-image"));
  assert.equal(image.getAttribute("href"),"/assets/brakk-01.webp");assert.equal(image.style.display,"");
  assert.equal(world.piece(1).getAttribute("visibility"),"hidden");
  const facing=walk(world.tile(1),n=>n.classList.contains("facing-mark"));assert.equal(facing.getAttribute("transform"),"rotate(0)");
  world.state.tiles[0].facing=4;world.state.session.heroes[0].facing=4;world.state.session.heroes[0].lastFacing=4;await world.refresh();assert.equal(facing.getAttribute("transform"),"rotate(240)");
  await world.elements["zoom-in"].emit("click");const camera=world.context.rpgBoard.camera.state();assert.equal(camera.zoom,1.25);
  const original=JSON.stringify(world.state.tiles);await world.elements.map.emit("pointerdown",{pointerId:1,button:0,clientX:100,clientY:100});await world.elements.map.emit("pointermove",{pointerId:1,clientX:140,clientY:100});await world.elements.map.emit("pointerup",{pointerId:1,clientX:140,clientY:100});
  assert.notEqual(world.context.rpgBoard.camera.state().x,0);assert.equal(JSON.stringify(world.state.tiles),original,"Panning cannot move physical or logical units");
  await world.elements.overview.emit("click");assert.equal(world.context.rpgBoard.camera.state().zoom,1);
  world.offline=true;await world.refresh();assert(world.tile(1).classList.contains("offline"));
  const nim=fixture(true);nim.session.heroes[0].characterId=3;nim.session.heroes[1].characterId=2;const other=environment(nim);await other.flush();assert.equal(other.context.rpgUi.heroName(1),"Nim");assert.equal(other.context.rpgUi.heroImage(1),"");
  console.log("Live room UI: exact shared hex geometry, avatar identity, sensed facing, independent zoom/pan, offline state and non-Brakk identity passed");
})().catch(error=>{console.error(error);process.exitCode=1;});

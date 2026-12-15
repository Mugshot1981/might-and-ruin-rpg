"use strict";
const assert=require("assert/strict"),fs=require("fs");
const {environment}=require("./live_ui_harness");
const prefix=process.argv[2],read=s=>JSON.parse(fs.readFileSync(prefix+s,"utf8"));
const posts=w=>w.requests.filter(r=>r.method==="POST");
async function key(w,id,value){await w.find(id).emit("keydown",{key:value});await w.flush();}
async function move(w,from,to){await key(w,from," ");await key(w,to,"Enter");}
(async()=>{
 for(const suffix of [".playing",".rest",".moved",".reordered",".returned",".unequipped",".reequipped",".naked",".unarmed",".restart",".reset"]){
  const snapshot=read(suffix),check=environment(snapshot);await check.flush();assert.doesNotThrow(()=>check.context.rpgCombat.validateState(snapshot),suffix);
 }
 for(const field of ["armor","ward"]){const bad=read(".rest");bad.combat.equipment[field]=999;const invalid=environment(bad);await invalid.flush();assert.throws(()=>invalid.context.rpgCombat.validateState(bad),"Reject a total that differs from actual engine stats: "+field);}
 const w=environment(read(".playing"));await w.flush();await w.find("character-inventory").emit("click");
 assert.equal(w.find("equipment-slots").children.length,14);assert.equal(w.find("inventory-slots").children.length,10);
 assert.equal(w.find("equipment-damage").textContent,"20");assert.equal(w.find("equipment-armor").textContent,"10");assert.equal(w.find("equipment-ward").textContent,"0");
 assert.equal(w.find("equipment-figure").src,"/rpg/images/equipment-figure-02.webp");assert(!w.find("equipment-portrait"));assert(!w.find("equipment-item-action"));
 assert(w.find("round").hidden);assert(w.find("brakk-hero-card").hidden);
 await w.find("equipment-slot-chest").emit("click");assert(w.find("equipment-detail").textContent.includes("Armor 5"));
 assert(w.find("equipment-detail").textContent.includes("after combat"));await move(w,"equipment-slot-chest","inventory-slot-8");assert.equal(posts(w).length,0);
 await w.find("equipment-detail-close").emit("click");assert(w.find("equipment-detail").hidden);
 w.state=read(".rest");await w.refresh();await move(w,"equipment-slot-chest","equipment-slot-feet");assert.equal(posts(w).length,0,"No request for incompatible gear");
 await move(w,"equipment-slot-chest","inventory-slot-8");
 let request=posts(w).at(-1);assert.equal(request.body.action,"item-move");assert.equal(request.body.from,"2");assert.equal(request.body.fromBag,"0");assert.equal(request.body.to,"8");assert.equal(request.body.toBag,"1");assert.equal(request.body.actor,"1");
 assert.equal(w.find("equipment-armor").textContent,"10","No optimistic mutation before actual changed board data");
 w.state=read(".moved");await w.refresh();assert.equal(w.find("equipment-armor").textContent,"5");assert.equal(w.find("inventory-slot-8").getAttribute("aria-label"),"Bag slot 9: Simple Tunic");assert.equal(w.find("inventory-slot-0").getAttribute("aria-label"),"Bag slot 1: empty");
 await move(w,"inventory-slot-8","inventory-slot-3");request=posts(w).at(-1);assert.equal(request.body.fromBag,"1");assert.equal(request.body.toBag,"1");assert.equal(request.body.to,"3");
 w.state=read(".reordered");await w.refresh();await move(w,"inventory-slot-3","equipment-slot-chest");request=posts(w).at(-1);assert.equal(request.body.from,"3");assert.equal(request.body.to,"2");assert.equal(request.body.toBag,"0");
 w.state=read(".returned");await w.refresh();assert.equal(w.find("equipment-armor").textContent,"10");assert.equal(w.find("equipment-ward").textContent,"0");
 const count=posts(w).length;
 await key(w,"equipment-slot-chest"," ");w.state.combat.revision++;await w.refresh();await key(w,"inventory-slot-0","Enter");assert.equal(posts(w).length,count,"Cancel selection on revision change");
 await key(w,"equipment-slot-chest"," ");await key(w,"equipment-slot-chest","Escape");await key(w,"inventory-slot-0","Enter");assert.equal(posts(w).length,count,"Escape cancels item movement");
 await key(w,"equipment-slot-chest"," ");await w.find("character-talents").emit("click");await w.find("character-inventory").emit("click");await key(w,"inventory-slot-0","Enter");assert.equal(posts(w).length,count,"Changing tab cancels an item gesture");
 w.offline=true;await w.refresh();await move(w,"equipment-slot-chest","inventory-slot-0");assert.equal(posts(w).length,count);w.offline=false;
 w.state=read(".rest");w.state.session.me=2;await w.refresh();await move(w,"equipment-slot-chest","inventory-slot-0");assert.equal(posts(w).length,count,"Only the item's actual owner may move it");
 w.state=read(".unarmed");await w.refresh();assert.equal(w.find("equipment-damage").textContent,"0");assert.equal(w.find("equipment-armor").textContent,"0");assert.equal(w.find("equipment-ward").textContent,"0");
 w.state=read(".playing");const c=w.state.combat,e=c.units.find(u=>u.kind==="enemy");
 c.active=e.id;c.ap=2;c.attacks.forEach(a=>a.damage=0);c.moves.fill(0);
 c.pending={actor:e.id,kind:"move",tile:1,facing:0,cost:1};c.enemyMotion={actor:e.id,kind:"move",from:e.tile,tile:1,facing:0,lifted:false};
 await w.refresh();assert(!w.find("character-talents").disabled);assert(!w.find("physical-enemy-banner").hidden);assert(w.find("equipment-view").classList.contains("has-physical-task"));
 const banner=w.find("physical-enemy-banner"),title=banner.textContent;assert.equal(banner.parentElement.className,"equipment-instruction-host");
 await w.find("character-talents").emit("click");assert.equal(banner.parentElement,w.find("trial-panel"));assert.equal(banner.textContent,title);
 await w.find("talent-archetype-warrior").emit("click");assert(!banner.hidden);await w.find("talent-node-full-weight").emit("click");
 const detail=w.find("talent-detail").textContent;
 for(const copy of ["Passive upgrade · Improves","Works automatically","One rank","No unspent talent points","Warrior / Breach"])assert(!detail.includes(copy),copy);
 assert(w.find("talent-learn").disabled);assert(w.find("talent-node-full-weight").getAttribute("aria-label").includes("Passive upgrade"));
 await w.find("talent-learn").emit("click");assert.equal(posts(w).length,count);
 await w.find("character-inventory").emit("click");assert(!banner.hidden);assert.equal(banner.parentElement.className,"equipment-instruction-host");
 await move(w,"equipment-slot-chest","inventory-slot-0");assert.equal(posts(w).length,count);
 console.log("Inventory UI: anatomical guide,14gear/10bag slots, actual Armor/Ward, exact destinations/reordering, no optimistic item writes, stale/offline/owner/combat cancellation and unchanged enemy instructions/Talents passed");
})().catch(error=>{console.error(error);process.exit(1);});

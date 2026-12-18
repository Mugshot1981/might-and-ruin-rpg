"use strict";
const assert=require("node:assert/strict"),fs=require("node:fs"),{environment}=require("./live_ui_harness");
const prefix=process.argv[2],read=s=>JSON.parse(fs.readFileSync(prefix+s,"utf8"));
const skips=w=>w.requests.filter(r=>r.url==="/api/dungeon/narration/skip");
(async()=>{
 for(let cue=1;cue<=4;++cue){
  const before=read(".cue"+cue),w=environment(before);await w.flush();
  const button=w.find("world-skip");assert(button&&!button.hidden&&!button.disabled,"Every active narration has an enabled SKIP button");assert.equal(button.textContent,"SKIP");
  w.onNarrationSkip=()=>{w.state=read(".after"+cue);return {ok:true};};
  await button.emit("click");await w.flush();assert.equal(skips(w).length,1);const post=skips(w)[0];assert.equal(post.method,"POST");
  assert.equal(post.body.narration,String(before.combat.dungeon.narration.id));assert.equal(post.body.boot,before.session.boot);assert.equal(post.body.generation,String(before.session.generation));assert.equal(post.body.revision,String(before.combat.revision));
  assert(!w.find("world-layer").classList.contains("is-narrating"));assert(w.find("world-skip").hidden);await w.refresh();assert.equal(skips(w).length,1);
 }
 const w=environment(read(".cue1"));await w.flush();let release;w.onNarrationSkip=()=>new Promise(resolve=>{release=resolve;});
 const pending=w.find("world-skip").emit("click");await w.flush();assert(w.find("world-skip").disabled);await w.find("world-skip").emit("click");assert.equal(skips(w).length,1);assert(w.find("world-layer").classList.contains("is-narrating"));
 release({ok:true});await pending;await w.flush();assert(w.find("world-layer").classList.contains("is-narrating"),"A successful request never hides narration before authoritative board state arrives");
 const offline=environment(read(".cue1"));await offline.flush();offline.offline=true;await offline.refresh();assert(offline.find("world-skip").disabled);await offline.find("world-skip").emit("click");assert(!skips(offline).length);
 const failed=environment(read(".cue1"));await failed.flush();failed.onNarrationSkip=()=>{throw Error("Skip not accepted");};await failed.find("world-skip").emit("click");await failed.flush();assert(failed.find("world-error").textContent.includes("Skip not accepted"));assert(failed.find("world-layer").classList.contains("is-narrating"));assert(!failed.find("world-skip").disabled);
 for(const tab of ["inventory","talents","combat"]){await failed.find("character-"+tab).emit("click");assert(!failed.find("world-skip").hidden);}
 await failed.find("menu-open").emit("click");assert(!failed.find("world-skip").hidden);
 for(const name of ["intro","food","rope"]){
  const before=read(".room2-"+name),w=environment(before);await w.flush();assert(!w.find("world-skip").hidden&&!w.find("world-skip").disabled);assert(w.find("world-yes").hidden&&w.find("world-no").hidden);
  w.onCombat=body=>{assert.equal(body.action,"world-choice");assert.equal(body.interaction,String(before.combat.dungeon.interaction.id));assert.equal(body.yes,"1");w.state=read(".room2-"+name+"-after");};
  await w.find("world-skip").emit("click");await w.flush();assert(!skips(w).length,"Text-only stories use their existing guarded acknowledgement, not an audio command");assert.equal(w.requests.filter(r=>r.method==="POST").length,1);
  const foreign=read(".room2-"+name);foreign.combat.dungeon.interaction.canRespond=false;const other=environment(foreign);await other.flush();assert(other.find("world-skip").disabled);await other.find("world-skip").emit("click");assert(!other.requests.some(r=>r.method==="POST"));
 }
 const search=environment(read(".room2-search"));await search.flush();assert(search.find("world-skip").hidden&&!search.find("world-yes").hidden&&!search.find("world-no").hidden,"Search questions remain choices and cannot be performed by SKIP");
 console.log("Narration skip UI: all room1 speech and room2 intro/food/rope stories, guarded free acknowledgement, ordinary search choices, owner/offline/pending/error controls and no narration-specific hardcoded cue list passed");
})().catch(error=>{console.error(error);process.exit(1);});

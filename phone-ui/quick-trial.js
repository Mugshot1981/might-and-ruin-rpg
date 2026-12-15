(function(){
 "use strict";
 const root=document.getElementById("quick-trial");
 let state=null,online=false,busy=false,pending=false,message="",profileBoot="",profileGeneration=-1,order=[1,11,10,0,0,0];
 function node(tag,text,cls){const n=document.createElement(tag);if(text!==undefined)n.textContent=text;if(cls)n.className=cls;return n;}
 const heading=node("h1","Combat Trial","quick-title"),copy=node("p","Place the indicated pieces on the board.","quick-copy"),cards=node("div",undefined,"quick-cards"),status=node("p","Waiting for the board…","quick-status");
 const actions=node("div",undefined,"quick-actions"),start=node("button","Start","primary"),sd=node("button","SD Files","secondary");
 const full=node("button",document.fullscreenElement?"Exit Full Screen":"Full Screen","secondary");full.type="button";full.id="fullscreen-quick";full.setAttribute("aria-label",full.textContent);full.setAttribute("aria-pressed",String(!!document.fullscreenElement));
 full.addEventListener("click",()=>window.rpgUi.toggleFullscreen());
 start.type=sd.type="button";start.id="quick-start";sd.id="quick-sd";actions.append(start,sd,full);root.append(heading,copy,cards,status,actions);
 const profiles=node("section",undefined,"brakk-profile-options"),profileStats=node("p");profiles.id="brakk-profile-options";profileStats.id="brakk-profile-stats";profiles.hidden=true;
 function choice(id,title,options){const label=node("label",title),select=node("select");select.id=id;
  for(const [value,text] of options){const option=node("option",text);option.value=String(value);select.append(option);}
  label.append(select);profiles.append(label);select.value=String(options[0][0]);return select;
 }
 const mode=choice("brakk-test-mode","Mode",[[2,"Test Arena · waves of 3"],[3,"Dungeon Test · two rooms"],[1,"Skill Practice"],[0,"Combat"]]);
 const heroes=choice("dungeon-heroes","Heroes",[[1,"1 hero"],[2,"2 heroes"],[3,"3 heroes"],[4,"4 heroes"]]);
 const ownerFields=Array.from({length:4},(_,i)=>choice("dungeon-owner-"+(i+1),["Brakk","Veyra","Nim","Orren"][i],[[1,"Player 1"]]));
 const dungeonCard=node("article",undefined,"quick-card"),dungeonTitle=node("h2"),dungeonNote=node("p");dungeonCard.append(dungeonTitle,dungeonNote);
 heroes.addEventListener("change",()=>paint());let ownersStamp="";
 const level=choice("brakk-profile-level","Brakk level",[[1,"Level 1"],[2,"Level 2"],[3,"Level 3"],[4,"Level 4"],[5,"Level 5"],[6,"Level 6"]]);
 const weapon=choice("brakk-profile-weapon","Weapon",[[0,"Starting · 20 WD"],[1,"Upgrade · 22 WD"]]);
 const health=choice("brakk-raider-hp","Raider HP",[[200,"200 HP"],[100,"100 HP"],[40,"40 HP"]]);
 const editSkills=node("button","Edit Skill Bar","secondary"),preview=node("div",undefined,"quick-skill-preview");editSkills.type="button";editSkills.id="quick-edit-skills";preview.id="quick-skill-preview";profiles.append(editSkills,preview);
 editSkills.addEventListener("click",()=>{if(editSkills.disabled)return;window.rpgSkillBar.open({mode:"setup",character:1,breach:mode.value!=="2"&&Number(level.value)>=2,boot:state.session.boot,generation:state.session.generation,order,save(next){order=next;message="";paint();}});});
 profiles.append(profileStats);root.append(profiles);
 for(const field of [level,weapon,health])field.addEventListener("change",()=>{message="";paint();});
 mode.addEventListener("change",()=>{health.value=mode.value==="1"?"200":"40";message="";paint();});
 const art=["brakk","veyra","solar-arcanist"];
 const cardNodes=art.map((name,index)=>{
  const c=node("article",undefined,"quick-card"),img=node("img"),title=node("h2"),note=node("p");img.src="/assets/"+name+"-01.webp";img.alt="";
  img.addEventListener("error",()=>{img.hidden=true;c.classList.add("image-missing");});img.addEventListener("load",()=>{img.hidden=false;c.classList.remove("image-missing");});
  c.append(img,title,note);cards.append(c);return {c,img,title,note,index};
 });
 async function action(path){
  if(pending||!online||busy||!state)return;pending=true;message="";paint();
  try{
   const body={boot:state.session.boot,generation:state.session.generation};
   if(path==="/api/dungeon/start"){Object.assign(body,{revision:state.combat.revision,heroes:heroes.value});ownerFields.forEach((field,i)=>body["owner"+(i+1)]=field.value);}
   if(path==="/api/brakk/start"){Object.assign(body,{level:level.value,weapon:weapon.value,practice:mode.value==="1"?"1":"0",raiderHp:health.value,progression:mode.value==="2"?"1":"0"});order.forEach((id,i)=>body["slot"+(i+1)]=id);}
   await window.rpgBoard.request(path,{method:"POST",body:new URLSearchParams(body)});
   if(path.endsWith("claim"))window.location.href="/maintenance";else await window.rpgBoard.refresh();
  }catch(e){message=e.message||"The board could not start.";}
  finally{pending=false;paint();}
 }
 start.addEventListener("click",()=>action(mode.value==="3"?"/api/dungeon/start":state?.brakkTrial?.enabled?"/api/brakk/start":"/api/trial/start"));sd.addEventListener("click",()=>action("/api/trial/claim"));
 window.addEventListener("rpg:error",event=>{if(!root.hidden){message=event.detail||"Full screen was unavailable.";paint();}});window.addEventListener("rpg:fullscreen",()=>{message="";paint();});
 function paint(){
  if(!state?.quickTrial)return;
  const brakk=!!state.brakkTrial?.enabled,q=brakk?state.brakkTrial:state.quickTrial,legacyForeign=state.session.controllers>1||state.session.me&&state.session.me!==1||state.session.controllers===1&&!state.session.me;
  if(profileBoot!==state.session.boot||profileGeneration!==state.session.generation){profileBoot=state.session.boot;profileGeneration=state.session.generation;const selected=state.brakkTrial?.selected;
   level.value=String(selected?.level||1);weapon.value=selected?.upgraded?"1":"0";mode.value=state.combat.dungeon?"3":selected?.progression?"2":selected?.practice===false?"0":"1";health.value=String(selected?.raiderHp||200);order=window.rpgSkillBar.remembered(1)||selected?.order?.slice()||window.rpgSkillBar.defaults();
  }
  const dungeon=state.combat.dungeon,wantsDungeon=mode.value==="3",foreign=wantsDungeon?!!(state.session.me&&state.session.host&&state.session.me!==state.session.host):legacyForeign;
  root.classList.toggle("dungeon-setup",wantsDungeon&&!dungeon);root.classList.toggle("dungeon-building",!!dungeon);root.classList.toggle("brakk-setup",brakk);profiles.hidden=!brakk||!!dungeon;
  heroes.parentElement.hidden=!wantsDungeon;
  for(const field of [level,weapon,health,editSkills,preview]){(field.parentElement===profiles?field:field.parentElement).hidden=wantsDungeon;}
  const positions=state.session.lobby?.positions||[true,false,false,false],stamp=JSON.stringify(positions);
  if(stamp!==ownersStamp){ownersStamp=stamp;for(const field of ownerFields){const selected=field.value;field.replaceChildren();positions.forEach((joined,i)=>{if(joined||i===0){const option=node("option","Player "+(i+1));option.value=String(i+1);field.append(option);}});field.value=positions[Number(selected)-1]?selected:String(state.session.me||1);}}
  heroes.disabled=!online||busy||pending||foreign;
  for(const [i,field] of ownerFields.entries()){field.parentElement.hidden=!wantsDungeon||i>=Number(heroes.value);field.disabled=heroes.disabled;}
  if(dungeon){cards.hidden=false;cards.replaceChildren(dungeonCard);dungeonTitle.textContent=dungeon.stage==="clear"?"Clear the board":dungeon.expected?"Place "+dungeon.expected.name:"Checking pieces";dungeonNote.textContent=!dungeon.certain?"Wait for steady piece readings.":dungeon.errors?.length?"Remove the extra or duplicate piece indicated on the board.":dungeon.stage==="clear"?"Remove all pieces before building the next room.":dungeon.expected?"Foot "+String(dungeon.expected.pattern).padStart(2,"0")+" · Follow the board lights.":"Wait for the board.";heading.textContent=dungeon.name+" · room "+dungeon.room+" / 2";copy.textContent="Place each indicated piece on its lit hex. The white light marks facing.";status.textContent=message||(!online?"Board disconnected.":"The room starts when every piece is in place.");start.hidden=sd.hidden=true;return;}
  cards.replaceChildren(...cardNodes.map(n=>n.c));start.hidden=sd.hidden=false;
  if(brakk){const profile=state.brakkTrial.profiles.find(p=>p.level===Number(level.value))||state.brakkTrial.profiles[0];
   profileStats.textContent=`${profile.maxHp} HP · ${weapon.value==="1"?state.brakkTrial.upgradeDamage:profile.weaponDamage} Weapon Damage · ${profile.armor} Armor · ${profile.ward} Ward. `+(profile.level>=3?"Breach + Full Weight preset. "+Math.max(0,profile.level-3)+" unspent test points.":profile.level===2?"Breach preset.":"Weapon Strike + Faultline.")+" "+(mode.value==="1"?"Practice: Raider waits. Learn talents during an idle own turn. AP and cooldowns stay normal.":"Combat: Raider uses AI.");
   if(wantsDungeon)profileStats.textContent="Karpoort → Sorteernis · Fresh level 1 heroes, Fighting Stick, starter clothing and 3 stacked healing potions each. No automatic healing between rooms. Workers may call reinforcements.";
   if(mode.value==="2")profileStats.textContent="Waves of 3 · Level up, 1 talent point and full HP after each wave. Rest, loot and choose talents before Next wave. Every enemy drops 1 gold and may drop an item. Test kit: a bow and 3 stacked potions (40 HP, 1 AP). Equip between fights. New Test resets progress and refills the kit.";
   preview.replaceChildren(...order.map(id=>{const slot=node("span");if(id&&!(id===11&&(mode.value==="2"||Number(level.value)<2))){const img=node("img");img.src="/assets/"+({1:"fighting-stick",11:"breach",10:"faultline"})[id]+"-01.webp";img.alt=({1:"Fighting Stick",11:"Breach",10:"Faultline"})[id];slot.append(img);}return slot;}));
   for(const field of [level,weapon,mode,health,editSkills])field.disabled=!online||busy||pending||foreign;
   if(mode.value==="2")for(const field of [level,weapon,health])field.disabled=true;
  }
  heading.textContent=wantsDungeon?"Dungeon Test":brakk?mode.value==="2"?"Brakk — Minion Run":"Brakk — Test Lab":"Solar Arcanist";
  copy.textContent=wantsDungeon?"Choose 1–4 heroes. Start the test, then follow the board lights to build Karpoort.":brakk?"Place Brakk (piece 01) and Raider (piece 10) on any two board hexes.":"Place Brakk, Veyra and Solar Arcanist. One phone controls both heroes.";
  cards.hidden=wantsDungeon;cards.classList.toggle("two-pieces",brakk);
  for(const {c,img,title,note,index} of cardNodes){const p=q.pieces[index];c.hidden=!p;if(!p)continue;
   const portrait=p.pattern===10?"solar-arcanist":p.pattern===3?"veyra":"brakk";
   if(img.dataset.portrait!==portrait){img.dataset.portrait=portrait;img.src="/assets/"+portrait+"-01.webp";}
   title.textContent=p.name;c.classList.toggle("recognized",p.presence==="present");
   const piece=`Piece ${String(p.pattern).padStart(2,"0")}`;
   note.textContent=p.presence==="present"?`${piece} · T${p.tile} · ${window.rpgBoard.facingName(p.facing)}`:`${piece} · ${p.presence}`;
  }
  status.textContent=message||(!online?"Board disconnected.":foreign?"This trial is controlled by another browser.":q.message);
  start.disabled=!online||busy||pending||foreign||(!wantsDungeon&&!q.ready);sd.disabled=!online||busy||pending||foreign;
 }
 window.rpgQuickTrial={render(next,connected,blocked){state=next;online=connected;busy=blocked;paint();}};
}());

(function(){
 "use strict";
 const root=document.getElementById("quick-trial"),names=["Brakk","Veyra","Nim","Orren"];
 let state=null,online=false,busy=false,pending=false,message="",open=false,setupStamp="",ownerStamp="",dummyStamp="",itemStamp="",heroStamp="",openedGeneration="",levelStamp="";
 const dummies=[{monster:5,active:false}];
 function node(tag,text,cls){const n=document.createElement(tag);if(text!==undefined)n.textContent=text;if(cls)n.className=cls;return n;}
 function button(id,text,cls="secondary"){const n=node("button",text,cls);n.id=id;n.type="button";return n;}
 function choice(id,title,options,parent){const label=node("label",title),select=node("select");select.id=id;for(const [value,text] of options){const option=node("option",text);option.value=String(value);select.append(option);}label.append(select);parent.append(label);select.value=String(options[0][0]);return select;}
 const heading=node("h1","Dungeon Test","quick-title"),copy=node("p",undefined,"quick-copy"),profiles=node("section",undefined,"brakk-profile-options"),status=node("p",undefined,"quick-status"),actions=node("div",undefined,"quick-actions");
 profiles.id="brakk-profile-options";
 const mode=choice("brakk-test-mode","Mode",[[3,"Dungeon Test"],[4,"Sandbox"]],profiles);
 const heroes=choice("dungeon-heroes","Heroes",[[1,"1 hero"],[2,"2 heroes"],[3,"3 heroes"],[4,"4 heroes"]],profiles);
 const owners=names.map((name,i)=>choice("dungeon-owner-"+(i+1),name,[[1,"Player 1"]],profiles));
 const dummySection=node("section",undefined,"sandbox-setup-dummies"),dummyHeading=node("h2","Dummies"),dummyRows=node("div"),add=button("sandbox-add-dummy","Add dummy");dummyRows.id="sandbox-dummy-rows";dummySection.append(dummyHeading,dummyRows,add);profiles.append(dummySection);
 const stats=node("p",undefined,"sandbox-setup-note");stats.id="brakk-profile-stats";profiles.append(stats);
 const start=button("quick-start","Start","primary"),cancel=button("quick-cancel","Back to setup"),volume=button("quick-volume","Volume"),sd=button("quick-sd","SD Files"),full=button("fullscreen-quick","Full Screen");
 actions.append(start,cancel,volume,sd,full);root.append(heading,copy,profiles,status,actions);
 const overlay=node("div",undefined,"modal-backdrop sandbox-modal"),panel=node("section",undefined,"modal card"),header=node("div",undefined,"modal-header"),close=button("sandbox-close","Close");overlay.id="sandbox-backdrop";overlay.hidden=true;panel.setAttribute("role","dialog");panel.setAttribute("aria-label","Sandbox controls");header.append(node("h2","Sandbox"),close);panel.append(header);
 const phase=node("p"),note=node("p","Close this window to choose Talents or Inventory. Change level and weapons during the test. Pause to change clothing, dummy activity or physical positions."),controls=node("div",undefined,"menu-grid"),play=button("sandbox-play","Resume test","primary"),reset=button("sandbox-reset","Reset fight"),setup=button("sandbox-new-setup","New setup"),activeRows=node("div",undefined,"sandbox-active-rows");
 reset.setAttribute("title","Replace every configured piece, then restore HP and cooldowns. Keep your talents and equipment.");controls.append(play,reset,setup);panel.append(phase,note,controls,node("h3","Dummies"),activeRows);
 const hero=choice("sandbox-item-hero","Hero",[[1,"Brakk"]],panel);
 const level=choice("sandbox-level","Hero level",Array.from({length:65},(_,n)=>[n+1,"Level "+(n+1)]),panel),setLevel=button("sandbox-set-level","Set level · reset talents");panel.append(setLevel,node("p","Changing level returns this hero’s talent points and clears their choices. HP, AP and cooldowns are preserved."));
 const item=choice("sandbox-item","Test item",[[1,"Fighting Stick"]],panel),give=button("sandbox-give-item","Add to bag"),result=node("p",undefined,"message");panel.append(give,result);overlay.append(panel);document.body.append(overlay);
 function foreign(){return !!state?.session.host&&state.session.me!==state.session.host;}
 function requestBody(){return {boot:state.session.boot,generation:state.session.generation,revision:state.combat.revision};}
 function liveBusy(){return window.rpgSession?.busy()||window.rpgCombat?.busy()||!!state?.sd?.busy;}
 async function request(path,body){if(pending||!online||liveBusy()||!state)return;pending=true;message="";paint();window.dispatchEvent(new CustomEvent("rpg:client"));
  try{await window.rpgBoard.request(path,{method:"POST",body:new URLSearchParams(Object.assign(requestBody(),body))});await window.rpgBoard.refresh();}
  catch(e){message=e.message||"The board could not accept this change.";}
  finally{pending=false;window.dispatchEvent(new CustomEvent("rpg:client"));paint();}
 }
 async function sandboxAction(action,extra={}){return request("/api/sandbox/action",Object.assign({action},extra));}
 function rebuildDummies(){const catalogue=state?.sandbox?.monsters||[],signature=JSON.stringify([catalogue.map(m=>[m.id,m.name]),dummies.map(d=>d.monster)]);if(signature===setupStamp)return;setupStamp=signature;dummyRows.replaceChildren();
  dummies.forEach((value,i)=>{const row=node("div",undefined,"sandbox-dummy-row"),label=node("label","Dummy "+(i+1)),select=node("select"),active=node("label",undefined,"sandbox-check"),toggle=node("input"),remove=button("sandbox-remove-"+i,"Remove");select.id="sandbox-monster-"+i;
   for(const m of catalogue){const option=node("option",m.name);option.value=String(m.id);select.append(option);}select.value=String(value.monster);toggle.type="checkbox";toggle.id="sandbox-enable-"+i;toggle.checked=value.active;active.append(toggle,node("span","Active"));label.append(select);row.append(label,active,remove);dummyRows.append(row);
   select.addEventListener("change",()=>{value.monster=Number(select.value);message="";});toggle.addEventListener("change",()=>{value.active=toggle.checked;});remove.addEventListener("click",()=>{if(dummies.length<=1)return;dummies.splice(i,1);setupStamp="";paint();});
  });
 }
 function paint(){if(!state?.quickTrial)return;const s=state.sandbox,sandbox=mode.value==="4",building=!!state.combat.dungeon||!!s?.active&&s.stage==="place",disabled=!online||busy||pending||foreign();
  root.classList.toggle("dungeon-setup",!building);root.classList.toggle("dungeon-building",building);root.classList.toggle("brakk-setup",true);profiles.hidden=building;dummySection.hidden=!sandbox;
  heading.textContent=building?(s?.active?"Sandbox":"Dungeon Test"):sandbox?"Sandbox":"Dungeon Test";
  copy.textContent=building?"Follow the placement window. Each monster uses the free foot you place.":sandbox?"Choose your heroes and monsters. Place each monster with any free foot, anywhere on the board.":"Cart Gate → Sorting Alcove. Choose your heroes, then follow the board lights.";
  start.hidden=building;cancel.hidden=!building;start.disabled=disabled||sandbox&&!s?.monsters?.length;cancel.disabled=disabled;sd.disabled=disabled;volume.disabled=!online||busy||pending;
  mode.disabled=heroes.disabled=disabled;const limit=Math.max(1,(state.combat.capacity||12)-Number(heroes.value));while(dummies.length>limit)dummies.pop();add.disabled=disabled||dummies.length>=limit;
  const positions=state.session.lobby?.positions||[true,false,false,false],stamp=JSON.stringify(positions);if(stamp!==ownerStamp){ownerStamp=stamp;for(const field of owners){const previous=field.value;field.replaceChildren();positions.forEach((joined,i)=>{if(joined||i===0){const option=node("option","Player "+(i+1));option.value=String(i+1);field.append(option);}});field.value=positions[Number(previous)-1]?previous:"1";}}
  owners.forEach((field,i)=>{field.parentElement.hidden=i>=Number(heroes.value);field.disabled=disabled;});rebuildDummies();for(const n of dummyRows.querySelectorAll("select,input,button"))n.disabled=disabled||n.id.startsWith("sandbox-remove-")&&dummies.length<=1;
  stats.textContent=sandbox?"All dungeon talent trees and items are available. Set your hero level and test the normal AP, cooldowns, damage and AI.":"Fresh level 1 heroes with starter clothing, a Fighting Stick and three stacked potions. HP and inventory carry between rooms.";
  status.textContent=message||(!online?"Board disconnected.":foreign()?"Player 1 controls setup.":building?s?.ambiguous?"Place one free foot at a time; the board will not choose between several feet.":"Recognising the placed pieces…":sandbox?dummies.length+" dumm"+(dummies.length===1?"y":"ies")+" · No foot numbers are assigned in advance.":"Ready to start.");
  overlay.hidden=!open;paintControls();
 }
 function paintControls(){if(!state)return;const s=state.sandbox;if(!s?.active||s.stage==="place"){open=false;overlay.hidden=true;return;}const paused=s.stage==="paused",disabled=!online||liveBusy()||pending,host=!foreign();
  phase.textContent=s.stage==="lost"?"Party defeated — replace the pieces and reset the fight.":paused?"Paused — place pieces wherever you want, then resume.":"Test running — normal combat rules.";
  play.textContent=paused?"Resume test":"Pause test";play.disabled=disabled||!host||s.stage==="lost"||paused&&!s.canEdit||!paused&&!s.canPause;reset.disabled=disabled||!host||!paused&&s.stage!=="lost";setup.disabled=disabled||!host;
  const signature=JSON.stringify(s.dummies.map(d=>[d.actor,d.pattern,d.name,d.active]));if(signature!==dummyStamp){dummyStamp=signature;activeRows.replaceChildren();for(const d of s.dummies){const label=node("label",undefined,"sandbox-check"),check=node("input");check.type="checkbox";check.id="sandbox-active-"+d.actor;check.checked=d.active;label.append(check,node("span",d.name+" · Unit "+d.pattern));activeRows.append(label);check.addEventListener("change",()=>sandboxAction("dummy",{actor:d.actor,active:check.checked?1:0}));}}
  for(const n of activeRows.querySelectorAll("input")){const underground=state.combat.units.find(u=>"sandbox-active-"+u.id===n.id)?.submerged;n.disabled=disabled||!host||!s.canEdit||!!underground;n.title=underground?"Reset fight to return this Burrower before making it passive.":"";}
  const owned=state.session.heroes.filter(h=>h.controller===state.session.me),hs=JSON.stringify(owned.map(h=>[h.id,h.characterId]));if(hs!==heroStamp){heroStamp=hs;hero.replaceChildren();for(const h of owned){const option=node("option",names[h.characterId-1]);option.value=String(h.id);hero.append(option);}}
  const actor=state.combat.talents?.actor;if(owned.some(h=>h.id===actor))hero.value=String(actor);
  const ls=actor+"/"+state.combat.talents?.level;if(ls!==levelStamp){levelStamp=ls;level.value=String(state.combat.talents?.level||1);}level.disabled=setLevel.disabled=disabled||!state.combat.talents?.canLearn||!owned.some(h=>h.id===actor);
  const items=state.combat.equipment?.items||[],is=JSON.stringify(items.map(i=>[i.id,i.name]));if(is!==itemStamp){const previous=item.value;itemStamp=is;item.replaceChildren();for(const i of items){const option=node("option",i.name);option.value=String(i.id);item.append(option);}item.value=items.some(i=>String(i.id)===previous)?previous:String(items[0]?.id||"");}
  hero.disabled=disabled||!owned.length;item.disabled=disabled||!owned.some(h=>h.id===actor);const selectedItem=items.find(i=>String(i.id)===item.value);give.disabled=disabled||!owned.some(h=>h.id===actor)||!s.canEdit&&!(state.combat.equipment?.canChangeWeapons&&["main-hand","off-hand"].includes(selectedItem?.slot));result.textContent=message;result.hidden=!message;
 }
 start.addEventListener("click",()=>{const body={heroes:heroes.value};owners.forEach((f,i)=>body["owner"+(i+1)]=f.value);if(mode.value==="4"){body.count=dummies.length;dummies.forEach((d,i)=>{body["monster"+(i+1)]=d.monster;body["active"+(i+1)]=d.active?1:0;});}request(mode.value==="4"?"/api/sandbox/start":"/api/dungeon/start",body);});
 async function back(){if(pending||!online||foreign())return;try{await window.rpgCombat.action("stop");open=false;await window.rpgBoard.refresh();}catch(e){message=e.message;paint();}}
 cancel.addEventListener("click",back);setup.addEventListener("click",back);mode.addEventListener("change",()=>{message="";paint();});heroes.addEventListener("change",()=>{setupStamp="";paint();});add.addEventListener("click",()=>{if(add.disabled)return;dummies.push({monster:state.sandbox.monsters.find(m=>m.id===5)?.id||state.sandbox.monsters[0].id,active:false});setupStamp="";paint();});
 item.addEventListener("change",paintControls);
 setLevel.addEventListener("click",()=>sandboxAction("level",{actor:state.combat.talents.actor,level:level.value}));
 play.addEventListener("click",async()=>{const resuming=state.sandbox.stage==="paused";await sandboxAction(resuming?"resume":"pause");if(resuming&&state.sandbox.stage==="playing"&&!message){open=false;paint();}});reset.addEventListener("click",()=>sandboxAction("reset"));give.addEventListener("click",()=>sandboxAction("item",{actor:state.combat.talents.actor,item:item.value}));hero.addEventListener("change",()=>{window.rpgUi.inspect(Number(hero.value));window.rpgBoard.refresh();});close.addEventListener("click",()=>{open=false;paint();});overlay.addEventListener("click",e=>{if(e.target===overlay){open=false;paint();}});
 volume.addEventListener("click",()=>window.dispatchEvent(new CustomEvent("rpg:volume-open")));full.addEventListener("click",()=>window.rpgUi.toggleFullscreen());sd.addEventListener("click",async()=>{if(sd.disabled)return;await request("/api/trial/claim",{});if(!message)window.location.href="/maintenance";});
 window.addEventListener("rpg:fullscreen",()=>{full.textContent=document.fullscreenElement?"Exit Full Screen":"Full Screen";full.setAttribute("aria-pressed",String(!!document.fullscreenElement));});
 window.addEventListener("rpg:error",event=>{if(!root.hidden){message=event.detail||"Full screen was unavailable.";paint();}});
 window.rpgSandbox={open(){open=true;message="";paint();},action:sandboxAction,busy:()=>pending};
 window.rpgQuickTrial={render(next,connected,blocked){state=next;online=connected;busy=blocked;if(state.combat.dungeon)mode.value="3";else if(state.sandbox?.active)mode.value="4";paint();}};
 window.addEventListener("rpg:state",e=>{state=e.detail;online=true;const key=state.session.boot+"/"+state.session.generation;if(state.sandbox?.active&&state.sandbox.stage!=="place"&&openedGeneration!==key){openedGeneration=key;open=true;}overlay.hidden=!open;paintControls();});window.addEventListener("rpg:offline",()=>{online=false;paintControls();});
}());

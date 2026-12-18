// Shared touch editor: layout only; casts still belong to the combat panel.
(function(){
 "use strict";
 const $=id=>document.getElementById(id),root=$("skillbar-editor-backdrop"),grid=$("skillbar-edit-grid"),done=$("skillbar-edit-done"),cancel=$("skillbar-edit-cancel"),status=$("skillbar-edit-status"),ghost=$("skillbar-drag-ghost");
 const defaults=[1,11,10,0,0,0],names={1:"Fighting Stick",11:"Breach",10:"Faultline",12:"Solar Beam",13:"Mending Light",14:"Dazzling Light"},art={1:"fighting-stick",11:"warrior-breach",10:"warrior-faultline",12:"dawnweaver-solar-beam",13:"dawnweaver-mending-light",14:"dawnweaver-dazzling-light"};
 let config=null,draft=defaults.slice(),selected=-1,pointer=null,saving=false,suppressClick=false,latest=null,connected=false;
 function valid(order){return Array.isArray(order)&&order.length===6&&order.every(id=>id===0||[1,10,11,12,13,14].includes(id))&&[3,6].includes(order.filter(Boolean).length)&&new Set(order.filter(Boolean)).size===order.filter(Boolean).length;}
 function remembered(character){try{const order=JSON.parse(localStorage.getItem("mr-rpg-skillbar-v1:"+character));return valid(order)?order.slice():null;}catch(_){return null;}}
 function remember(character,order){try{localStorage.setItem("mr-rpg-skillbar-v1:"+character,JSON.stringify(order));return true;}catch(_){return false;}}
 function canEdit(state,online){
  if(!online||!state||state.sd?.busy||state.combat.dungeon?.busy)return false;
  const c=state.combat,k=c.skills,h=state.session.heroes.find(h=>h.id===(window.rpgUi?.inspectedHero?.()||c.active));
  return c.scenario==="brakk-trial-01"&&c.phase!=="setup"&&!!state.session.me&&
   (c.phase!=="playing"||h?.id===c.active&&h?.controller===state.session.me||state.sandbox?.canEdit&&h?.controller===state.session.me)&&c.block==="none"&&!c.pending&&
   k.phase==="none"&&!k.intent&&!k.motion&&!c.talents?.busy;
 }
 function current(){
  if(!config||!latest||!connected||latest.sd?.busy||latest.session.boot!==config.boot||latest.session.generation!==config.generation)return false;
  return config.mode==="setup"?latest.combat.phase==="setup"&&latest.brakkTrial?.enabled&&(!latest.session.me||latest.session.me===1):canEdit(latest,connected);
 }
 function close(){if(saving)return;root.hidden=true;config=null;pointer=null;ghost.hidden=true;selected=-1;window.dispatchEvent(new CustomEvent("rpg:client",{detail:null}));}
 const slots=Array.from({length:6},(_,index)=>{
  const b=document.createElement("button");b.id="skillbar-edit-slot-"+(index+1);b.type="button";b.className="skillbar-edit-slot";
  const icon=document.createElement("img"),number=document.createElement("span"),label=document.createElement("span");icon.alt="";icon.draggable=false;number.className="skillbar-slot-number";number.textContent=String(index+1);label.className="skillbar-slot-name";const frame=document.createElement("span");frame.className="skillbar-edit-art";frame.append(icon);b.append(frame,number,label);grid.append(b);
  b.addEventListener("click",()=>{if(suppressClick){suppressClick=false;return;}if(saving||!current())return;
   if(selected<0){if(visibleId(index))selected=index;}else if(selected===index)selected=-1;else swap(selected,index);paint();
  });
  b.addEventListener("pointerdown",e=>{if(saving||!current()||!visibleId(index)||e.button>0||e.isPrimary===false)return;
   pointer={id:e.pointerId,from:index,x:e.clientX,y:e.clientY,dragged:false,to:index};b.setPointerCapture?.(e.pointerId);
  });
  b.addEventListener("pointermove",e=>{if(!pointer||pointer.id!==e.pointerId||saving)return;
   if(Math.hypot(e.clientX-pointer.x,e.clientY-pointer.y)>8)pointer.dragged=true;
   if(!pointer.dragged)return;e.preventDefault();ghost.src="/assets/"+skillIcon(draft[pointer.from]);ghost.hidden=false;ghost.style.left=e.clientX+"px";ghost.style.top=e.clientY+"px";pointer.to=slotAt(e.clientX,e.clientY);paint();
  });
  b.addEventListener("pointerup",e=>{if(!pointer||pointer.id!==e.pointerId)return;const drag=pointer;pointer=null;ghost.hidden=true;
   if(drag.dragged){e.preventDefault();suppressClick=true;setTimeout(()=>{suppressClick=false;},250);const to=slotAt(e.clientX,e.clientY);if(current()&&to>=0&&to!==drag.from)swap(drag.from,to);selected=-1;}
   paint();
  });
  b.addEventListener("pointercancel",()=>{pointer=null;ghost.hidden=true;suppressClick=true;setTimeout(()=>{suppressClick=false;},250);paint();});
  b.addEventListener("contextmenu",e=>e.preventDefault());
  return {button:b,icon,label};
 });
 function slotAt(x,y){return slots.findIndex(({button})=>{const r=button.getBoundingClientRect();return x>=r.left&&x<r.left+r.width&&y>=r.top&&y<r.top+r.height;});}
 function swap(from,to){[draft[from],draft[to]]=[draft[to],draft[from]];selected=-1;status.textContent="";}
 function visibleId(index){return config?.mode!=="setup"&&latest?.combat.skills?.definitions.find(d=>d.id===draft[index])?.learned===false?0:draft[index]===11&&!(config?.mode==="setup"?config.breach:latest?.combat.brakk?.breach)?0:draft[index];}
 function skillName(id){return config?.mode!=="setup"&&latest?.combat.skills?.definitions.find(d=>d.id===id)?.name||names[id]||"Empty";}
 function skillIcon(id){return config?.mode!=="setup"&&latest?.combat.skills?.definitions.find(d=>d.id===id)?.icon||art[id]+"-01.webp";}
 function paint(){
  const enabled=!!config&&current()&&!saving;
  for(const [i,s] of slots.entries()){
   const id=visibleId(i);s.button.disabled=!enabled;s.button.classList.toggle("selected",selected===i);s.button.classList.toggle("drop-target",!!pointer?.dragged&&pointer.to===i);s.button.classList.toggle("dragging",!!pointer?.dragged&&pointer.from===i);s.button.setAttribute("aria-pressed",String(selected===i));s.button.setAttribute("aria-label",`Slot ${i+1} · ${skillName(id)}`);
   s.icon.hidden=!id;if(id)s.icon.src="/assets/"+skillIcon(id);s.label.textContent=skillName(id);
  }
  done.disabled=!enabled;cancel.disabled=saving;
  if(config&&!current()&&!saving)status.textContent="Board or turn changed. Cancel and reopen the editor when your hero is ready.";
 }
 function open(options){
  if(saving||!valid(options.order))return false;
  config={...options};draft=options.order.slice();selected=-1;pointer=null;suppressClick=false;status.textContent="";root.hidden=false;paint();cancel.focus();return true;
 }
 done.addEventListener("click",async()=>{
  if(!config||saving||!current())return;const active=config;saving=true;status.textContent="Saving layout…";paint();
  try{
   await active.save(draft.slice());const stored=remember(active.character,draft);
   saving=false;close();if(!stored)window.dispatchEvent(new CustomEvent("rpg:error",{detail:"Layout applied. Browser storage is blocked; this phone cannot remember it after a restart."}));
  }catch(e){saving=false;status.textContent=e.message||"Layout was not saved. Retry with current board data.";paint();}
 });
 cancel.addEventListener("click",close);root.addEventListener("click",e=>{if(e.target===root)close();});
 window.addEventListener("keydown",e=>{if(e.key==="Escape"&&!root.hidden){e.preventDefault();close();}});
 window.addEventListener("rpg:state",e=>{latest=e.detail;connected=true;if(config)paint();});
 window.addEventListener("rpg:offline",()=>{connected=false;if(config)paint();});
 window.rpgSkillBar={valid,remembered,defaults:()=>defaults.slice(),canEdit,open,isOpen:()=>!root.hidden};
}());

(function(){
 "use strict";
 const root=document.getElementById("trial-panel"),buttons=new Map();
 const art={1:"sword-strike",2:"breath",3:"push",4:"flame-leap",5:"healing-sparks",10:"warrior-faultline",11:"warrior-breach",12:"sunlance",13:"healing-sparks",14:"dazzling-light"};
 let definitionStamp="",messageContext="";
 const isBrakk=()=>state?.combat.scenario==="brakk-trial-01";
 let state=null,online=false,blocked=false,pending=false,infoOpen=false,message="",externalMessage="",stamp="";
 let clock={offset:0,uncertainty:Infinity,at:-Infinity,boot:""},syncing=null,runStamp=0,runOffset=0;
 const time=()=>performance.now();
 function node(tag,text,cls){const n=document.createElement(tag);if(text!==undefined)n.textContent=text;if(cls)n.className=cls;return n;}
 const skillInput=node("button",undefined,"trial-skill-input");skillInput.id="trial-skill-input";skillInput.type="button";skillInput.hidden=true;document.body.append(skillInput);
 let inputPointer=null,discardInputClick=false;
 const top=node("div",undefined,"trial-heading"),name=node("h2","","trial-hero-name"),owners=node("nav",undefined,"trial-heroes"),ap=node("span","","trial-ap");
 top.append(name,owners,ap);const grid=node("div",undefined,"trial-grid");
 const unitRow=node("div",undefined,"trial-units");unitRow.id="trial-units";
 const footer=node("div",undefined,"trial-footer"),prompt=node("p","","trial-prompt"),end=node("button","End Turn","end-turn");end.type="button";end.id="trial-end";
 footer.append(prompt);root.append(unitRow,top,grid,footer);
 const info=node("section",undefined,"trial-info");info.id="trial-info";info.hidden=true;info.setAttribute("role","dialog");info.setAttribute("aria-modal","true");
 const infoTitle=node("h2"),infoCopy=node("p"),infoTiming=node("p",undefined,"trial-timing-help"),infoLegend=node("div",undefined,"trial-timing-legend"),infoStats=node("p"),close=node("button","Close","secondary");close.type="button";close.id="trial-info-close";
 info.append(infoTitle,infoCopy,infoTiming,infoLegend,infoStats,close);root.append(info);
 close.addEventListener("click",()=>{infoOpen=false;info.hidden=true;paint();});
 const infoRange=node("p",undefined,"trial-range-help");infoRange.id="trial-range-help";infoRange.hidden=true;info.replaceChildren(infoTitle,infoRange,infoCopy,infoTiming,infoLegend,infoStats,close);
 const impact=node("div",undefined,"trial-impact");impact.id="trial-impact";impact.hidden=true;impact.setAttribute("role","status");root.append(impact);
 const bossBanner=node("section",undefined,"trial-boss-banner"),bossTitle=node("span","Solar Arcanist","boss-banner-title"),bossSkill=node("strong"),bossCopy=node("p");
 bossBanner.id="trial-boss-banner";bossBanner.hidden=true;bossBanner.setAttribute("role","status");const bossIcon=node("img",undefined,"boss-skill-icon"),bossAction=node("div",undefined,"boss-banner-action");bossIcon.id="trial-enemy-skill-icon";bossIcon.alt="";bossIcon.hidden=true;bossIcon.addEventListener("error",()=>{bossIconMissing=bossIcon.getAttribute("src")||"";bossIcon.hidden=true;});bossAction.append(bossIcon,bossSkill);bossBanner.append(bossTitle,bossAction,bossCopy);root.append(bossBanner);
 let bossIconMissing="";
 // Brakk's character view is presentation only; the engine still owns actions/targets.
 const shell=node("div",undefined,"brakk-shell"),heroCard=node("section",undefined,"brakk-hero-card"),stage=node("div",undefined,"brakk-stage");
 shell.hidden=true;shell.append(heroCard,stage);root.append(shell);
 heroCard.id="brakk-hero-card";heroCard.setAttribute("aria-label","Your hero");
 const heroHeading=node("div",undefined,"brakk-hero-heading"),heroName=node("h2"),heroSwitch=node("nav",undefined,"brakk-hero-switch");
 const heroEyebrow=node("span","Your hero","eyebrow");
 heroName.id="brakk-hero-name";heroSwitch.setAttribute("aria-label","Your heroes");heroHeading.append(heroEyebrow,heroName,heroSwitch);
 const heroArt=node("div",undefined,"brakk-hero-art"),heroImage=node("img"),heroFallback=node("span",undefined,"brakk-avatar-fallback");
 heroImage.id="brakk-portrait";heroImage.alt="";heroFallback.setAttribute("aria-hidden","true");heroArt.append(heroImage,heroFallback);
 const guardIcon=node("img",undefined,"talent-status-icon");guardIcon.id="brakk-guard-icon";guardIcon.src="/assets/impact-guard-01.webp";guardIcon.alt="Impact Guard";guardIcon.title="Impact Guard: the next direct hit is reduced by 25%.";guardIcon.hidden=true;heroArt.append(guardIcon);
 const heroHealth=node("div",undefined,"brakk-health"),heroHp=node("strong"),heroBar=node("span",undefined,"brakk-health-bar"),heroFill=node("i");
 heroHp.id="brakk-hero-hp";heroBar.setAttribute("role","progressbar");heroBar.setAttribute("aria-label","Hero HP");heroBar.setAttribute("aria-valuemin","0");heroBar.append(heroFill);heroHealth.append(heroHp,heroBar);
 const xp=node("div",undefined,"brakk-xp"),xpLabel=node("span"),xpBar=node("span",undefined,"brakk-xp-bar"),xpFill=node("i"),talentPoints=node("span");
 xp.id="brakk-xp";xp.hidden=true;xpLabel.id="brakk-xp-label";talentPoints.id="brakk-talent-points";xpBar.setAttribute("role","progressbar");xpBar.setAttribute("aria-label","Experience to level 2");xpBar.setAttribute("aria-valuemin","0");xpBar.append(xpFill);xp.append(xpLabel,xpBar,talentPoints);heroHealth.append(xp);
 const points=node("div",undefined,"brakk-points"),pointLabel=node("strong"),pips=node("span",undefined,"brakk-ap-pips");pointLabel.id="brakk-ap";pips.setAttribute("aria-hidden","true");pips.append(node("i"),node("i"));points.append(pointLabel,pips);heroCard.append(heroHeading,heroArt,heroHealth,points);
 const intro=node("div",undefined,"brakk-intro"),status=node("strong",undefined,"brakk-status");status.id="brakk-status";intro.append(status);
 const growthNotice=node("p",undefined,"brakk-growth-notice");growthNotice.id="brakk-growth-notice";growthNotice.hidden=true;growthNotice.setAttribute("role","status");intro.append(growthNotice);
 const arenaControls=node("div",undefined,"arena-controls"),nextWave=node("button","Next wave","primary"),finishRun=node("button","End run","secondary"),arenaSummary=node("p",undefined,"arena-summary"),lootNotice=node("div",undefined,"brakk-growth-notice loot-toast");
 nextWave.type=finishRun.type="button";nextWave.id="arena-next-wave";finishRun.id="arena-finish-run";arenaSummary.id="arena-summary";lootNotice.id="loot-notice";lootNotice.setAttribute("role","status");lootNotice.hidden=true;
 const lootGoldLine=node("div",undefined,"loot-toast-line"),lootItemLine=node("div",undefined,"loot-toast-line loot-item-line item-quality"),lootPouch=node("img"),lootText=node("span"),lootItemIcon=node("img"),lootItemText=node("span");
 lootPouch.src="/rpg/images/loot-pouch-02.webp";lootPouch.alt=lootItemIcon.alt="";lootPouch.draggable=lootItemIcon.draggable=false;lootItemLine.hidden=true;lootGoldLine.append(lootPouch,lootText);lootItemLine.append(lootItemIcon,lootItemText);lootNotice.append(lootGoldLine,lootItemLine);
 arenaControls.append(nextWave,finishRun);intro.append(arenaSummary,arenaControls);root.append(lootNotice);
 nextWave.addEventListener("click",()=>{if(!nextWave.disabled)send("next-wave");});finishRun.addEventListener("click",()=>{if(!finishRun.disabled)send("finish-run");});
 const lootFoodLine=node("div",undefined,"loot-item-line");lootFoodLine.id="loot-food-line";lootFoodLine.hidden=true;lootNotice.append(lootFoodLine);
 let lootFoodSequence=0;
 let lootContext="",lootSequence=0,lootItemSequence=0,lootGold=0,lootTimer=null;
 let growthContext="",growthSequence=0,growthLevel=1,growthTimer=null;
 const enemyPanel=node("section",undefined,"brakk-enemy-panel"),enemySummary=node("div",undefined,"brakk-enemy-summary"),enemyImage=node("img"),enemyFallback=node("span",undefined,"brakk-enemy-fallback"),enemyDetail=node("div",undefined,"brakk-enemy-detail");
 enemyPanel.id="brakk-enemy-panel";enemyPanel.setAttribute("aria-label","Inspected enemy");enemyImage.alt="";enemyFallback.setAttribute("aria-hidden","true");
 const enemyTitle=node("div",undefined,"brakk-enemy-heading"),enemyNameLabel=node("h2"),enemyHp=node("strong"),enemyBar=node("span",undefined,"brakk-health-bar"),enemyFill=node("i");
 enemyNameLabel.id="brakk-enemy-name";enemyHp.id="brakk-enemy-hp";enemyBar.setAttribute("role","progressbar");enemyBar.setAttribute("aria-label","Enemy HP");enemyBar.setAttribute("aria-valuemin","0");enemyBar.append(enemyFill);
 const enemyBadge=node("span","Enemy","brakk-enemy-badge");enemyTitle.append(enemyNameLabel,enemyBadge);enemyDetail.append(enemyTitle,enemyHp,enemyBar);enemySummary.append(enemyImage,enemyFallback,enemyDetail);enemyPanel.append(enemySummary);
 const fractureIcon=node("img",undefined,"talent-status-icon");fractureIcon.id="brakk-fracture-icon";fractureIcon.src="/assets/fracture-01.webp";fractureIcon.alt="Fractured";fractureIcon.title="Fractured: the next friendly direct hit deals 20% more raw damage.";fractureIcon.hidden=true;enemySummary.append(fractureIcon);
 const frenzyIcon=node("img",undefined,"talent-status-icon");frenzyIcon.id="hive-frenzy-icon";frenzyIcon.src="/assets/full-weight-01.webp";frenzyIcon.hidden=true;enemySummary.append(frenzyIcon);
 const dazzleIcon=node("img",undefined,"talent-status-icon");dazzleIcon.id="dazzle-status-icon";dazzleIcon.src="/assets/dawnweaver-dazzling-light-01.webp";dazzleIcon.hidden=true;enemySummary.append(dazzleIcon);
 for(const image of [guardIcon,fractureIcon,frenzyIcon])image.addEventListener("error",()=>{image.dataset.missing="1";image.hidden=true;});
 const controls=node("div",undefined,"brakk-controls");controls.append(node("p","Hold a skill for details.","brakk-hint"));stage.append(intro,enemyPanel,controls);
 const profileView=node("section",undefined,"brakk-profile-view");profileView.id="brakk-profile-view";profileView.hidden=true;stage.append(profileView);
 const physicalBanner=node("section",undefined,"physical-enemy-banner"),physicalPortrait=node("img"),physicalFallback=node("span",undefined,"small-token"),physicalText=node("div",undefined,"physical-enemy-text"),physicalTitle=node("strong"),physicalCopy=node("span");
 physicalBanner.id="physical-enemy-banner";physicalBanner.hidden=true;physicalBanner.setAttribute("role","status");physicalPortrait.id="physical-enemy-portrait";physicalPortrait.alt="";
 const physicalIcon=document.createElementNS("http://www.w3.org/2000/svg","svg"),physicalPath=document.createElementNS("http://www.w3.org/2000/svg","path");physicalIcon.setAttribute("viewBox","0 0 24 24");physicalIcon.setAttribute("aria-hidden","true");physicalIcon.setAttribute("class","physical-enemy-icon");physicalIcon.append(physicalPath);
 physicalText.append(physicalTitle,physicalCopy);physicalBanner.append(physicalIcon,physicalPortrait,physicalFallback,physicalText);root.append(physicalBanner);
 function physicalTask(){
   const c=state.combat,k=c.skills,isEnemy=id=>c.units.some(u=>u.id===id&&u.kind==="enemy");
   if(c.phase!=="playing"||c.hive?.motion)return null;
   if(c.dungeon?.expected?.arrival)return {...c.dungeon.expected,kind:"move"};
   if(k.motion?.forced)return {...k.motion,kind:"move"};
   if(c.enemyMotion)return c.enemyMotion;
   const raw=c.pending&&isEnemy(c.pending.actor)?c.pending:k.motion&&isEnemy(k.motion.actor)?{...k.motion,kind:k.motion.tile===c.units.find(u=>u.id===k.motion.actor)?.tile?"turn":"move"}:null;
   if(raw)return {...raw,from:c.units.find(u=>u.id===raw.actor)?.tile,lifted:c.enemies.find(e=>e.id===raw.actor)?.presence==="missing",deferred:c.enemyMotion===null};
   if(k.intent&&[1,2].includes(k.intent.step)&&isEnemy(c.active))return {actor:c.active,kind:k.intent.step===2?"turn":"move",from:c.units.find(u=>u.id===c.active).tile,tile:k.intent.tile,facing:k.intent.facing,deferred:true};
   return null;
 }
 function paintPhysicalInstruction(){
   const task=physicalTask(),c=state.combat,dock=isBrakk()&&tab==="inventory"&&!!c.equipment;
   const host=dock?equipmentView.instructionHost:root;if(physicalBanner.parentElement!==host)host.append(physicalBanner);
   physicalBanner.hidden=!!c.dungeon||!isBrakk()||!task;root.classList.toggle("has-enemy-instruction",!physicalBanner.hidden&&!dock);equipmentView.setInstruction(dock&&!physicalBanner.hidden);
   if(physicalBanner.hidden)return;const correction=["restore","sensors","remove"].includes(c.block),actor=correction&&c.blockedActor?c.blockedActor:task.actor;
   const enemy=c.enemies.find(e=>e.id===actor),label=task.arrival?task.name:enemy?.name||unitName(actor);
   if(task.arrival){physicalPortrait.hidden=true;physicalFallback.hidden=false;physicalFallback.textContent="G";}else setPortrait(physicalPortrait,physicalFallback,actor,label);physicalPortrait.alt=label;
   physicalPath.setAttribute("d",task.kind==="turn"?"M19 11a7 7 0 1 0-2 6 M19 4v7h-7":"M3 12h18 M15 6l6 6-6 6");
   physicalTitle.textContent=`${correction?(c.block==="restore"?"Restore":c.block==="remove"?"Remove":"Check"):"Move"} ${label}`;
   physicalCopy.textContent=!online?"Board disconnected. Wait for the connection.":c.block==="sensors"||["uncertain","duplicate"].includes(enemy?.presence)?"Wait for steady piece readings.":c.block==="restore"?"Restore the indicated piece and facing. Follow the board lights.":c.block==="remove"?"Remove the defeated piece first.":"";physicalCopy.hidden=!physicalCopy.textContent;
 }
 const tabs=["combat","inventory","talents"].map(key=>[key,document.getElementById("character-"+key)]);let tab="combat",profileStamp="";
 const talentTree=window.rpgTalents.create({close:()=>{tab="combat";paint();document.getElementById("character-talents").focus();},learn:(actor,talent)=>window.rpgCombat.action("talent-learn",{actor,talent}),unlearn:(actor,talent)=>window.rpgSandbox.action("talent-remove",{actor,talent})});
 const equipmentView=window.rpgEquipment.create({action:(name,values)=>window.rpgCombat.action(name,values)});
 for(const [key,button] of tabs)button.addEventListener("click",()=>{if(!button.disabled&&isBrakk()){tab=key;if(key==="talents")talentTree.open();hideHover();infoOpen=false;info.hidden=true;paint();}});
 function paintProfile(){
   const c=state.combat,p=c.brakk,h=inspected(),u=c.units.find(u=>u.id===h?.id),k=c.skills;
   if(c.dungeon)blocked=blocked||!!c.dungeon.interaction;
   const executing=activeTiming()||!!k.intent||!!k.motion||!!c.pending||!!c.talents?.busy||c.block!=="none";
   const enemyBusy=c.units.some(u=>u.id===c.active&&u.kind==="enemy")||c.units.some(u=>u.id===k.motion?.actor&&u.kind==="enemy");
   const inventoryAllowed=!!state.sandbox?.active||(enemyBusy||!!c.dungeon?.busy)&&!activeTiming()&&!["breach","leap"].includes(k.phase)&&!c.talents?.echo;
   if(executing&&(tab==="combat"||!inventoryAllowed))tab="combat";
   for(const [key,button] of tabs){button.disabled=key!=="combat"&&executing&&!inventoryAllowed;button.setAttribute("aria-current",key===tab?"page":"false");}
   profileView.hidden=tab==="combat";intro.hidden=enemyPanel.hidden=grid.hidden=controls.hidden=tab!=="combat";
   const showTree=tab==="talents"&&!!c.talents;
   const showEquipment=tab==="inventory"&&!!c.equipment;
   const wrongHero=(!!c.dungeon||!!state.sandbox?.active)&&c.talents?.actor!==h?.id;
   if(!showEquipment)equipmentView.cancel();
   shell.classList.toggle("showing-talents",showTree);shell.classList.toggle("showing-equipment",showEquipment);heroCard.hidden=showTree||showEquipment;profileView.classList.toggle("has-talent-tree",showTree);profileView.classList.toggle("has-equipment",showEquipment);
   if(wrongHero&&(showEquipment||showTree)){equipmentView.cancel();profileView.replaceChildren(node("p","Loading "+window.rpgUi.heroName(h?.id)+"…","brakk-profile-note"));return;}
   if(showEquipment){
     profileStamp="";
     if(equipmentView.root.parentElement!==profileView)profileView.replaceChildren(equipmentView.root);
     equipmentView.render(state,online,blocked||pending);return;
   }
   if(showTree){
     profileStamp="";
     if(talentTree.root.parentElement!==profileView)profileView.replaceChildren(talentTree.root);
     talentTree.render(state,online,blocked||pending);return;
   }
   if(tab==="combat"){enemyPanel.hidden=!c.enemies.length;
    if(c.minions&&c.phase!=="playing"){enemyPanel.hidden=grid.hidden=controls.hidden=true;}
   }
   const signature=JSON.stringify([tab,p,u?.damage,c.progression,c.inventory]);if(signature===profileStamp)return;profileStamp=signature;
   profileView.replaceChildren();if(tab==="combat")return;
   const heading=node("h2",tab==="inventory"?"Weapon":"Talents"),note=node("p",`Level ${p.level} · ${p.practice?"Skill Practice":"Combat"} · Raider ${p.raiderHp} HP. Choices are fixed for this test.`,"brakk-profile-note"),list=node("div",undefined,"brakk-profile-list");profileView.append(heading,note,list);
   if(p.progression)note.textContent=`Level ${p.level} · ${c.progression.xp} XP · ${c.progression.points} unspent talent point${c.progression.points===1?"":"s"}. Spend talent points in Talents between fights.`;
   function card(title,copy,learned){const item=node("article",undefined,"brakk-profile-card"+(learned?" learned":""));item.append(node("h3",title),node("p",copy));list.append(item);}
   if(tab==="inventory"&&c.inventory){
     list.classList.toggle("inventory-list",true);heading.textContent="Inventory";note.textContent="10 item slots · Gold is carried separately.";
     const gold=node("p",`${c.inventory.gold} gold`,"inventory-gold");gold.id="inventory-gold";const bag=node("div",undefined,"inventory-grid");bag.id="inventory-slots";
     for(let i=0;i<10;++i){const slot=node("div","Empty","inventory-slot");slot.setAttribute("aria-label",`Inventory slot ${i+1}: empty`);bag.append(slot);}
     list.append(gold,bag);card("Equipped weapon",`${u?.damage||20} Weapon Damage`,true);return;
   }
   if(tab==="inventory"){
     card("Starting weapon",`20 Weapon Damage${!p.upgraded?" · EQUIPPED":""}`,!p.upgraded);
     if(!p.progression)card("First weapon upgrade",`22 Weapon Damage${p.upgraded?" · EQUIPPED":""}`,p.upgraded);
     profileView.append(node("p",p.progression?"Starting weapon · 20 Weapon Damage equipped for the minion run.":`${u?.damage||0} Weapon Damage equipped. Change weapon on the placement screen before Start.`,"brakk-profile-note"));
   }else{
     card("Starting skills","Weapon Strike + Faultline · available at level 1.",true);
     card("Breach",(p.breach?"LEARNED":p.progression?"NOT LEARNED":"LEVEL 2")+" · 1 point · 1 AP. Choose any free hex reachable within 3 steps around you; the route may turn. Cooldown: 3 own turns.",p.breach);
     card("Full Weight",(p.fullWeight?"LEARNED":p.progression?"NOT LEARNED":"LEVEL 3")+" · 1 point · requires Breach. After at least 2 Breach steps: +20% raw physical damage on this turn's attack. No extra AP.",p.fullWeight);
     profileView.append(node("p",p.progression?"No talent points spent. A level does not automatically teach Breach.":`${p.level-1} / ${p.level-1} test talent points allocated.`,"brakk-profile-note"));
   }
 }
 let layout="",selectedEnemy=0,enemyContext="",lastEnemyActive=0,lastEnemyIntent=0,heroChoiceStamp="";
 function setPortrait(image,fallback,id,label){
   const source=window.rpgUi.unitImage(id);
   if(!source){image.hidden=true;fallback.textContent=label[0]||"?";fallback.hidden=false;return;}
   if(image.getAttribute("src")!==source){image.setAttribute("src",source);image.src=source;image.dataset.failed="";}
   image.hidden=!source||image.dataset.failed===source;fallback.textContent=label[0]||"?";fallback.hidden=!image.hidden;
 }
 for(const [image,fallback] of [[heroImage,heroFallback],[enemyImage,enemyFallback],[physicalPortrait,physicalFallback]])image.addEventListener("error",()=>{image.dataset.failed=image.getAttribute("src");image.hidden=true;fallback.hidden=false;});
 function configureLayout(){
   const next=isBrakk()?"brakk":"legacy";if(layout===next)return;layout=next;
   const brakk=next==="brakk";shell.hidden=!brakk;unitRow.hidden=top.hidden=brakk;
   grid.id=brakk?"brakk-skill-row":"";
   if(brakk){stage.append(grid);intro.append(footer);enemyPanel.append(bossBanner);controls.append(end);}
   else{root.append(unitRow,top,grid,footer);root.append(bossBanner);}
 }
 function inspectEnemy(id){
   if(!isBrakk()||!state.combat.enemies.some(e=>e.id===id))return false;
   const c=state.combat;if(c.skills.intent||c.pending||c.skills.motion)return false;
   selectedEnemy=id;paint();return true;
 }
 function paintBrakk(){
   const c=state.combat,k=c.skills,h=inspected(),u=c.units.find(u=>u.id===h?.id),mine=state.session.heroes.filter(h=>h.controller===state.session.me);
   const g=c.progression,contextKey=state.session.boot+"/"+state.session.generation+(c.dungeon?"/"+c.dungeon.room+"/"+c.dungeon.viewActor:state.sandbox?.active?"/sandbox/"+c.talents.actor:"");
   const run=c.minions,bag=c.inventory,resting=run?.stage==="rest",ended=["complete","defeat"].includes(run?.stage);
   const d=c.dungeon;
   arenaControls.hidden=!resting;nextWave.disabled=!online||blocked||pending||!run?.certain||!run?.heroPlaced||run?.corpsePending;
   finishRun.disabled=!online||blocked||pending;arenaSummary.hidden=!run;
   arenaSummary.textContent=run?ended?`RUN ${run.stage==="defeat"?"ENDED · DEFEAT":"COMPLETE"} · ${run.kills} enemies defeated · ${bag?.gold||0} gold looted`:`Wave ${run.wave} · ${run.defeated} / 3 defeated · ${bag?.gold||0} gold looted`:"";
   if(bag){
    if(lootContext!==contextKey){lootContext=contextKey;lootSequence=bag.sequence;lootItemSequence=bag.itemSequence||0;lootGold=bag.gold;lootFoodSequence=d?.foodSequence||0;lootNotice.hidden=true;}
    else if(lootSequence!==bag.sequence||lootItemSequence!==(bag.itemSequence||0)||lootFoodSequence!==(d?.foodSequence||0)){
      const foodGain=lootFoodSequence!==(d?.foodSequence||0)?d?.lastFood||0:0;lootFoodLine.hidden=!foodGain;lootFoodLine.textContent=foodGain?foodGain+" food secured":"";lootFoodSequence=d?.foodSequence||0;
      const goldGain=bag.gold-lootGold,itemGain=lootItemSequence!==(bag.itemSequence||0)&&bag.lastCount;
      lootGoldLine.hidden=goldGain<=0;lootText.textContent=`${goldGain} gold looted`;
      const item=c.equipment?.items.find(i=>i.id===bag.lastItem);lootItemLine.hidden=!itemGain||!item;
      if(itemGain&&item){lootItemIcon.src="/rpg/images/"+item.icon;lootItemLine.dataset.quality=item.rarity||"common";lootItemText.textContent=item.name+(bag.lastCount>1?` + ${bag.lastCount-1} more`:"")+" looted";}
      else lootItemText.textContent="";
      lootSequence=bag.sequence;lootItemSequence=bag.itemSequence||0;lootGold=bag.gold;lootNotice.hidden=lootGoldLine.hidden&&lootItemLine.hidden&&lootFoodLine.hidden;
      clearTimeout(lootTimer);if(!lootNotice.hidden)lootTimer=setTimeout(()=>{lootNotice.hidden=true;},3000);
    }
   }

   xp.hidden=!c.brakk.progression||!!state.sandbox?.active;
   document.getElementById("character-talents").setAttribute("data-points",g?.points||0);
   if(c.brakk.progression&&g){
     xpLabel.textContent=g.nextLevelXp===null?`${g.xp} XP · Level ${g.level}`:`${g.xp} / ${g.nextLevelXp} XP`;
     talentPoints.textContent=g.points?`${g.points} unspent talent point${g.points===1?"":"s"}`:"0 talent points";
     const from=g.levelXp||0,to=g.nextLevelXp;
     talentPoints.classList.toggle("has-points",g.points>0);xpFill.style.width=(to===null?100:Math.max(0,Math.min(100,(g.xp-from)/(to-from)*100)))+"%";
     xpBar.setAttribute("aria-valuenow",to===null?1:g.xp-from);xpBar.setAttribute("aria-valuemax",to===null?1:to-from);
     xpBar.setAttribute("aria-label",to===null?"Maximum test level reached":"Experience to level "+(g.level+1));
     if(growthContext!==contextKey){growthContext=contextKey;growthSequence=g.sequence;growthLevel=g.level;growthNotice.hidden=true;clearTimeout(growthTimer);}
     else if(g.sequence!==growthSequence){
       growthNotice.textContent=state.sandbox?.active?`LEVEL ${g.level} · ${g.points} TALENT POINTS`:g.level>growthLevel?`LEVEL UP · LEVEL ${g.level} · +1 TALENT POINT`:`+${g.lastGain} XP`;
       growthNotice.classList.toggle("level-up",g.level>growthLevel);growthNotice.hidden=false;growthSequence=g.sequence;growthLevel=g.level;
       clearTimeout(growthTimer);growthTimer=setTimeout(()=>{growthNotice.hidden=true;},3500);
     }
   }else{growthContext="";growthNotice.hidden=true;clearTimeout(growthTimer);}
   if(c.talents?.firstChoice){growthNotice.textContent=g.level>1?"LEVEL "+g.level+" · CHOOSE YOUR FIRST TALENT":"FIRST HIT · CHOOSE YOUR FIRST TALENT";growthNotice.hidden=false;clearTimeout(growthTimer);growthNotice.classList.toggle("level-up",true);}
   heroEyebrow.textContent="Your hero · Level "+c.brakk.level;
   heroCard.classList.toggle("stale",!online);heroName.textContent=h?window.rpgUi.heroName(h.id):"Your hero";
   if(h)setPortrait(heroImage,heroFallback,h.id,heroName.textContent);
   else{heroImage.hidden=true;heroFallback.textContent="?";heroFallback.hidden=false;}
   heroHp.textContent=u?`${u.hp} / ${u.maxHp}`:"—";heroFill.style.width=(u&&u.maxHp?u.hp/u.maxHp*100:0)+"%";
   heroFill.style.background=window.rpgUi.healthColor(u&&u.maxHp?u.hp/u.maxHp:0);heroBar.setAttribute("aria-valuenow",u?.hp||0);heroBar.setAttribute("aria-valuemax",u?.maxHp||0);
   const ownAp=online&&h&&h.id===c.active&&c.phase==="playing"?c.ap:null;pointLabel.textContent=ownAp===null?"— AP":ownAp+" AP";
   for(const [i,pip] of [...pips.children].entries())pip.classList.toggle("available",ownAp!==null&&i<ownAp);
   const choiceStamp=JSON.stringify([mine.map(h=>[h.id,h.characterId]),h?.id,activeTiming()]);
   if(choiceStamp!==heroChoiceStamp){heroChoiceStamp=choiceStamp;heroSwitch.replaceChildren();heroSwitch.hidden=mine.length<2;
     for(const other of mine){const b=node("button",window.rpgUi.heroName(other.id),"secondary");b.type="button";b.disabled=activeTiming();b.setAttribute("aria-pressed",String(other.id===h?.id));b.addEventListener("click",()=>{if(!activeTiming())window.rpgUi.inspect(other.id);});heroSwitch.append(b);}
   }
   const context=state.session.boot+"/"+state.session.generation;
   if(context!==enemyContext){enemyContext=context;selectedEnemy=lastEnemyActive=lastEnemyIntent=0;tab="combat";}
   const active=c.units.find(u=>u.id===c.active);
   if(active?.kind==="enemy"&&active.id!==lastEnemyActive)selectedEnemy=active.id;
   if(k.intent&&k.intent.sequence!==lastEnemyIntent){selectedEnemy=k.intent.actor;lastEnemyIntent=k.intent.sequence;}
   lastEnemyActive=active?.id||0;
   const enemy=c.enemies.find(e=>e.id===selectedEnemy)||c.enemies.find(e=>e.hp)||c.enemies[0];enemyPanel.hidden=!enemy;
   const statuses=c.talents?.statuses||[],frenzy=c.hive?.buffs.find(b=>b.actor===enemy?.id);frenzyIcon.hidden=!frenzy||!!frenzyIcon.dataset.missing;frenzyIcon.alt=frenzyIcon.title=frenzy?"Hive Frenzy: 20% more damage for "+frenzy.turns+" turns.":"";
   guardIcon.hidden=!statuses.find(s=>s.actor===h?.id)?.guard||!!guardIcon.dataset.missing;
   fractureIcon.hidden=!statuses.find(s=>s.actor===enemy?.id)?.fracturedBy||!!fractureIcon.dataset.missing;
   if(enemy){selectedEnemy=enemy.id;const e=c.units.find(u=>u.id===enemy.id)||enemy;enemyNameLabel.textContent=enemy.name;enemyHp.textContent=`${e.hp} / ${e.maxHp}`;
     setPortrait(enemyImage,enemyFallback,enemy.id,enemy.name);enemyFill.style.width=(e.maxHp?e.hp/e.maxHp*100:0)+"%";enemyFill.style.background=window.rpgUi.healthColor(e.maxHp?e.hp/e.maxHp:0);
     enemyBar.setAttribute("aria-valuenow",e.hp);enemyBar.setAttribute("aria-valuemax",e.maxHp);enemyPanel.dataset.actor=String(enemy.id);
   }
   status.textContent=!online?"Disconnected":c.phase==="won"?"Victory":c.phase==="lost"?"Defeat":active?.id===h?.id?(c.brakk.practice?"Practice · Your turn":"Your turn"):active?unitName(active.id)+"'s turn":"Waiting";
   enemyBadge.textContent=c.units.find(u=>u.id===enemy?.id)?.submerged?"UNDERGROUND":c.brakk.practice?"Passive":"Enemy";const carried=d?.couriers?.find(v=>v.actor===enemy?.id)?.food;if(carried)enemyBadge.textContent="FOOD "+carried;
   const dazzled=statuses.find(v=>v.actor===enemy?.id)?.dazzled||0;dazzleIcon.hidden=!dazzled;dazzleIcon.alt=dazzleIcon.title="Dazzled: "+dazzled+"% less attack and skill damage.";
   if(c.minions){
     const m=c.minions;
     if(online&&(m.stage==="remove"||m.stage==="place"))status.textContent=`Next minion · ${m.defeated} / ${m.total} defeated`;
     if(online&&m.stage==="rest")status.textContent="Rest · Full HP";
     if(online&&m.stage==="complete")status.textContent="Run complete";
     enemyBadge.textContent=m.stage==="fighting"?`Minion ${m.defeated+1} / ${m.total}`:`${m.defeated} / ${m.total} defeated`;
   }
   status.hidden=!!d;
   if(online&&d)status.textContent=d.stage==="complete"?"Dungeon test complete":d.stage==="defeat"?"Defeat":d.expected?.arrival?"Reinforcements":d.exploring?"Exploring":status.textContent;
   if(online&&c.talents?.echo)status.textContent="Aftershock";
   else if(online&&k.motion?.talent===3)status.textContent="Upheaval";
   enemyPanel.classList.toggle("announcing",!!k.intent||!!c.pending||!!k.motion);
 }

 let eventKey="",seen=0,seenEffect=0,impactBusy=false,impactTimer=null,queue=[],unitStamp="",lastIntent="",intentAt=0,impactMoveStamp="";
 function clearImpact(){clearTimeout(impactTimer);impactTimer=null;impactBusy=false;queue=[];impact.hidden=true;}
 function retireDamage(){
  queue=queue.filter(hit=>hit.healing||hit.dazzle||hit.miss);
  if(impact.classList.contains("damage")){clearTimeout(impactTimer);impactTimer=null;impactBusy=false;impact.hidden=true;showImpact();}
 }
 function unitName(id){return state.combat.enemies.find(u=>u.id===id)?.name||window.rpgUi.heroName(id);}
 function enemyName(){return state.combat.enemies.find(u=>u.id===state.combat.active)?.name||state.combat.enemies[0]?.name||"Enemy";}
 function showImpact(){
  if(impactBusy||!queue.length)return;impactBusy=true;
  const hit=queue.shift(),heal=!!hit.healing;
  if(hit.dazzle){impact.className="trial-impact";impact.replaceChildren(node("strong","DAZZLING LIGHT","impact-title"),node("span",hit.amount+"%","impact-number"),node("span","LESS DAMAGE","impact-source"),node("span",unitName(hit.target),"impact-target"));impact.hidden=false;impactTimer=setTimeout(()=>{impact.hidden=true;impactBusy=false;showImpact();},1600);return;}
  impact.className="trial-impact "+(hit.miss?"miss":heal?"healing":"damage")+(hit.critical?" critical":"");
  impact.replaceChildren(node("strong",hit.miss?"SHOT":hit.critical?"CRITICAL!":heal?"HEALED":"HIT","impact-title"),node("span",hit.miss?"MISS":(heal?"+":"−")+hit.amount,"impact-number"),node("span",hit.miss?"":unitName(hit.target),"impact-target"));impact.hidden=false;
  if(hit.talent){const talent=state.combat.talents?.nodes.find(n=>n.id===hit.talent);if(talent)impact.append(node("span",talent.name,"impact-source"));}
  const finish=()=>{impact.hidden=true;impactBusy=false;showImpact();};
  if(!heal&&!hit.miss){
   const hold=Math.max(0,(hit.lightUntil||time())-time())+3000;
   impactTimer=setTimeout(()=>{impact.classList.toggle("fading",true);impactTimer=setTimeout(finish,300);},hold);
  }else impactTimer=setTimeout(finish,1300);
 }
 function damageEvents(){
  const key=state.session.boot+"/"+state.session.generation+(state.combat.dungeon?"/"+state.combat.dungeon.room:"");
  const move=JSON.stringify([state.combat.round,state.combat.last]);
  if(key!==eventKey){eventKey=key;seen=state.combat.damageSequence||0;seenEffect=state.combat.skills.effectSequence||0;impactMoveStamp=move;clearImpact();return;}
  if((state.combat.damageSequence||0)<seen||(state.combat.skills.effectSequence||0)<seenEffect){seen=0;seenEffect=0;clearImpact();}
  if(move!==impactMoveStamp&&state.combat.last.actor===inspected()?.id&&["move","turn"].includes(state.combat.last.kind))retireDamage();
  impactMoveStamp=move;
  for(const hit of state.combat.damageEvents||[])if(hit.id>seen)queue.push({...hit,lightUntil:time()+(hit.lightRemainingMs||0)});
  const k=state.combat.skills;if(k.effectSequence!==seenEffect){if(k.shotMiss)queue.push({miss:true});if(k.effectSkill===14&&k.markTarget&&k.markReduction)queue.push({dazzle:true,target:k.markTarget,amount:k.markReduction});seenEffect=k.effectSequence;}
  seen=Math.max(seen,state.combat.damageSequence||0);showImpact();
 }
 function renderUnits(){
  const c=state.combat,k=c.skills,h=inspected();
  const signature=JSON.stringify([c.active,h?.id,k.phase,k.selected,k.target,c.units.map(u=>[u.id,u.hp,u.maxHp])]);
  if(signature===unitStamp)return;unitStamp=signature;unitRow.replaceChildren();
  for(const u of c.units){
   const healTarget=k.phase==="preview"&&k.selected===5&&u.kind==="hero"&&u.hp>0&&u.hp<u.maxHp&&k.previewTiles.includes(u.tile);
   const card=node("button",undefined,"trial-unit"+(u.id===c.active?" active":"")+(healTarget?" heal-target":"")+(k.target===u.id?" target-selected":""));card.type="button";card.dataset.actor=String(u.id);card.setAttribute("aria-label",unitName(u.id)+` ${u.hp} / ${u.maxHp} HP`);
   const image=node("img"),source=window.rpgUi.unitImage(u.id);image.src=source;image.alt="";if(!source)image.hidden=true;
   image.addEventListener("error",()=>{image.hidden=true;});
   const detail=node("span",undefined,"trial-unit-detail"),hp=node("strong",`${u.hp} / ${u.maxHp}`,"trial-unit-hp"),bar=node("span",undefined,"trial-unit-bar"),fill=node("i");fill.style.width=(u.maxHp?u.hp/u.maxHp*100:0)+"%";bar.append(fill);detail.append(node("span",unitName(u.id),"trial-unit-name"),hp,bar);card.append(image,detail);
   card.classList.toggle("down",u.hp===0);card.addEventListener("click",()=>{
    if(healTarget&&ownTurn())return send("skill-preview",{actor:c.active,skill:5,target:u.id});
    if(k.phase==="timing"||k.phase==="leap")return;
    if(u.kind==="hero"){infoOpen=false;info.hidden=true;window.rpgUi.inspect(u.id);}
   });unitRow.append(card);
  }
 }
 function inspected(){return state&&state.session.heroes.find(h=>h.id===window.rpgUi.inspectedHero());}
 function ownTurn(){const h=inspected(),c=state&&state.combat,u=c&&c.units.find(u=>u.id===c.active);return !!(online&&!blocked&&!window.rpgSkillBar.isOpen()&&!pending&&h&&u&&c.phase==="playing"&&!c.dungeon?.busy&&!state.sandbox?.canEdit&&(!c.dungeon||c.dungeon.viewActor===h.id)&&c.ap&&c.block==="none"&&h.id===u.id&&h.controller===state.session.me);}
 function activeTiming(){return !!(state&&["aim","timing","breach"].includes(state.combat.skills.phase));}
 function shotElapsed(){return ((Math.round(time()+runOffset)>>>0)-state.combat.skills.starts)|0;}
 function dawnElapsed(){const k=state.combat.skills;return ((Math.round(time()+runOffset)>>>0)-k.starts)|0;}
 function timingClockValid(){return state&&clock.boot===state.session.boot&&time()-clock.at<30000&&clock.uncertainty<=35;}
 async function syncClock(){
  if(syncing)return syncing;
  syncing=(async()=>{
   let best=null;
   for(let i=0;i<5;++i){const from=time(),reply=await window.rpgBoard.request("/api/combat/clock"),to=time();
    if(!state||reply.boot!==state.session.boot||!Number.isInteger(reply.now))throw Error("The board changed. Reconnect before using a timing skill.");
    const sample={offset:reply.now-(from+to)/2,uncertainty:(to-from)/2,at:to,boot:reply.boot};if(!best||sample.uncertainty<best.uncertainty)best=sample;
   }
   const previouslyValid=timingClockValid();clock=best;
   if(activeTiming()&&!previouslyValid){runOffset=clock.offset;runStamp=state.combat.skills.starts;}
  })().catch(()=>{clock.uncertainty=Infinity;}).finally(()=>{syncing=null;});
  return syncing;
 }
 let guideSkill=0,rangeWanted=null,rangeTimer=null,rangeQueue=Promise.resolve();
 function queueRange(context,skill){
  rangeQueue=rangeQueue.catch(()=>{}).then(async()=>{
   if(!online||!state||state.session.boot!==context.boot||state.session.generation!==context.generation)return;
   await window.rpgBoard.request("/api/combat/action",{method:"POST",body:new URLSearchParams({action:"skill-range",boot:context.boot,generation:context.generation,revision:state.combat.revision,actor:context.actor,skill})});
  }).catch(()=>{}); // Read-only view: a lost close is bounded by the board's 2s lease.
 }
 function updateRange(){
  const k=state?.combat.skills,h=inspected();
  const wanted=document.visibilityState!=="hidden"&&infoOpen&&!info.hidden&&guideSkill&&isBrakk()&&ownTurn()&&tab==="combat"&&k.phase==="none"&&!k.intent&&!k.motion&&!state.combat.pending?
   {boot:state.session.boot,generation:state.session.generation,actor:h.id,skill:guideSkill}:null;
  const key=wanted?JSON.stringify(wanted):"";
  if((rangeWanted?.key||"")===key)return;
  clearTimeout(rangeTimer);rangeTimer=null;
  if(rangeWanted)queueRange(rangeWanted,0);
  rangeWanted=wanted?{...wanted,key}:null;
  if(!rangeWanted)return;
  const active=rangeWanted;queueRange(active,active.skill);
  const renew=()=>{rangeTimer=null;if(rangeWanted!==active)return;queueRange(active,active.skill);rangeTimer=setTimeout(renew,800);};
  rangeTimer=setTimeout(renew,800);
 }
 window.addEventListener("visibilitychange",updateRange,true);
 function hideHover(){if(info.classList.contains("hover-help")){info.hidden=true;info.classList.toggle("hover-help",false);}}
 function description(def,hover=false){
  if(activeTiming()){hideHover();return;}
  guideSkill=!hover&&isBrakk()?def.id:0;
  infoOpen=!hover;info.classList.toggle("hover-help",hover);info.setAttribute("role",hover?"tooltip":"dialog");info.setAttribute("aria-modal",String(!hover));infoTitle.textContent=def.name;infoCopy.textContent=def.description;
  infoRange.hidden=!isBrakk();
  infoRange.textContent=isBrakk()?`Range: ${def.range} ${def.range===1?"hex":"hexes"} · ${def.ranged?"forward fan with a clear line of sight":def.id===11?"reachable area; routes may turn":def.id===12?"forward fan with clear sight":[13,14].includes(def.id)?"clear sight":"straight line in your facing"}. Board preview on your idle turn: white-blue = reach; red = enemy targets. No AP or cooldown spent.`:"";
  const timed=isBrakk()&&[1,10,12,13,14].includes(def.id);
  infoTiming.hidden=infoLegend.hidden=!timed;infoCopy.hidden=timed&&hover;
  infoTiming.textContent=!timed?"":def.ranged?
   "Lift a highlighted enemy and replace it on the same hex, facing the same way. Follow the light back to your hero. Tap SHOOT as your hero's ring turns bright green. One pass; if you do not press, the shot misses and costs 1 AP.":def.id===1?
   "When you use Weapon Strike, watch the moving light sweep around Brakk, outside his own hex. Tap STRIKE as the green core crosses the enemy. The whole enemy ring turns bright green for a critical hit.":
   "When you use Faultline, watch the pressure pulse travel outward along the three marked hexes, then repeat. Tap SLAM as the green core reaches the enemy you want to hit hardest. The whole ring turns bright green for a critical hit. Each enemy uses its own hex colour; allies are safe.";
  if([12,13,14].includes(def.id))infoTiming.textContent=def.id===12?"Lift and replace a highlighted enemy. Three golden rays arrive at your caster, one at a time. Tap once as each ray arrives. Three perfect taps give a critical beam; missing a ray misses the shot.":def.id===13?"Lift and replace a wounded hero. Watch and listen to two soft heartbeats, then tap MEND on the third. Bright green gives critical healing.":"Lift and replace an enemy. Watch the two wide rings around it. Tap CLOSE when the golden arcs join and both rings flash bright green. The popup shows the actual damage reduction.";
  if(timed&&!def.ranged&&![12,13,14].includes(def.id))infoTiming.textContent+=" You have three full cycles after the preview. If you do not tap in time, the attack uses its lowest power.";
  infoLegend.replaceChildren();if(timed)for(const [kind,text] of [["red","RED · LOW"],["orange","ORANGE · MEDIUM"],["green","GREEN · STRONG"],["critical","BRIGHT GREEN · CRIT"]])infoLegend.append(node("span",text,"timing-key "+kind));
  const unit=state.combat.units.find(u=>u.id===inspected()?.id);
   infoStats.textContent=`${def.ap} AP · ${def.range?`Range ${def.range} · `:""}${def.interval===1?"Available each turn":`Cooldown ${def.interval} own turns`}. ${def.offensive?"One offensive action per turn. ":""}`+(isBrakk()?(def.id===11?"Tap the Breach icon, then lift your hero and place him on a white-blue endpoint. Choose facing physically; return to the original hex and facing to cancel.":`Tap to begin, then tap ${def.ranged?"SHOOT":def.id===10?"SLAM":def.id===12?"TAP":def.id===13?"MEND":def.id===14?"CLOSE":"STRIKE"} at impact. Weapon ${unit?.damage||20} · Armor ${unit?.armor||0} · Ward ${unit?.ward||0}.`):"Tap to preview, tap again to start. Timing skills then need a hit tap.");if([12,13,14].includes(def.id))infoStats.textContent=`${def.ap} AP · Range ${def.range} · ${def.interval===1?"Ready next turn":`Cooldown ${def.interval} own turns`}. `+(def.id===12?`Magic power ${def.power}; critical ${def.criticalPower}. Ward reduces damage.`:def.id===13?`Heal ${def.power} HP; critical ${def.criticalPower}. Combat only; cannot revive.`:`${def.power}% less enemy damage; critical ${def.criticalPower}%. Lasts ${def.duration} enemy turns. One target per caster.`);info.hidden=false;updateRange();
 }
 async function send(action,extra){
  if(pending||!online||blocked)return;
  if(["skill-preview","skill-start","end-turn","trail-finish"].includes(action))retireDamage();
  pending=true;message="";paint();
  try{await window.rpgCombat.action(action,extra||{});}
  catch(error){message=error.message||"The board could not complete this action.";}
  finally{pending=false;paint();}
 }
 function allowed(def){
  if(!ownTurn()||infoOpen||isBrakk()&&(tab!=="combat"||def.learned===false))return false;
  const c=state.combat,k=c.skills,h=inspected(),unit=k.units.find(u=>u.actor===h.id);
  if(!unit||(isBrakk()&&unit.availability?.[def.id-1])||unit.cooldowns[def.id-1]||k.motion||k.phase==="leap"||k.phase==="breach")return false;
  if(k.phase==="aim")return k.actor===h.id&&k.selected===def.id;
  if(k.phase==="timing")return k.actor===h.id&&k.selected===def.id&&([12,13,14].includes(def.id)?dawnElapsed()>=0&&dawnElapsed()<(k.duration||2400):!k.ranged||shotElapsed()>=0&&shotElapsed()<2400);
  return !def.offensive||!c.attacked;
 }
 function skillReason(reason){return ({"combat-only":"Use Mending Light during combat.","no-spell-target":"Choose a visible target in range; Mending Light needs a wounded living ally.","no-weapon":"Equip a weapon in Inventory between fights.","no-bow-target":"Face an enemy within three hexes with a clear line of sight.","level-2":"Breach is learned at level 2.","not-playing":"Start or restart the test first.","not-your-turn":"Wait for your hero's turn.","uncertain-reading":"Wait for certain piece readings.","restore-pieces":"Restore the indicated piece and facing.","remove-defeated":"Remove the defeated piece indicated on the board.","place-hero":"Place Brakk on a highlighted endpoint and choose facing.","no-ap":"No AP remaining. End your turn.","finish-skill":"Finish the active skill first.","cooldown":"This skill is cooling down. Advance your turns.","attack-used":"Your offensive action is already used this turn.","uncertain-path":"Wait for steady readings along the skill path.","no-landing":"No legal Breach landing: choose a free hex reachable by a clear route of at most three steps.","face-enemy":"Face the adjacent enemy for Weapon Strike.","no-target":"Weapon Strike needs an adjacent enemy directly ahead.","no-line-target":"Faultline needs an enemy on the three-hex line ahead.","unavailable":"This skill is unavailable for this unit."})[reason]||"";}
 async function tap(def,pressed){
  if(!allowed(def)){
   const h=inspected(),u=state?.combat.skills.units.find(u=>u.actor===h?.id),reason=u?.availability?.[def.id-1];
   message=reason==="not-learned"?def.name+" has not been learned. Spend a talent point on it in Talents.":reason==="finish-effect"?"Wait for Aftershock or complete the indicated Upheaval placement.":skillReason(reason)||(!online?"Board disconnected.":infoOpen?"Close the skill guide first.":"Wait for your active hero and complete any placement instruction.");paint();return;
  }
  const c=state.combat,k=c.skills,h=inspected();
  if(k.phase==="timing"){
   if(!timingClockValid()){message="Connection unstable. Wait for a steady connection before timing a skill.";paint();return;}
   const occurred=Math.round((pressed===null?time():pressed)+runOffset)>>>0;
   await send("skill-hit",{actor:h.id,occurred,...(k.selected===12?{run:k.starts}:{})});return;
  }
  if(isBrakk()){
   hideHover();
   if(def.id!==11&&!timingClockValid())await syncClock();
   if(def.id!==11&&!timingClockValid()){message="Connection unstable. Wait before starting a timing skill.";paint();return;}
   runOffset=clock.offset;
   await send("skill-preview",{actor:h.id,skill:def.id});return;
  }
  if(k.phase==="preview"&&k.actor===h.id&&k.selected===def.id){
   if(def.id===5&&!k.target){message="Choose a highlighted hero to heal.";paint();return;}
   if(def.id===1||def.id===2||def.id===5){
    if(!timingClockValid())await syncClock();
    if(!timingClockValid()){message="Connection unstable. Wait before starting a timing skill.";paint();return;}
    runOffset=clock.offset;
   }
   await send("skill-start",{actor:h.id,skill:def.id});
  }else await send("skill-preview",{actor:h.id,skill:def.id});
 }
 function inputDefinition(){
  if(!state||!online||root.hidden||document.visibilityState==="hidden"||infoOpen||window.rpgSkillBar.isOpen()||isBrakk()&&tab!=="combat")return null;
  const c=state.combat,k=c.skills,h=inspected();
  if(!k?.enabled||k.phase!=="timing"||c.phase!=="playing"||c.block!=="none"||c.pending||k.motion||!h||h.id!==c.active||k.actor!==h.id||h.controller!==state.session.me)return null;
  return k.definitions.find(def=>def.id===k.selected)||null;
 }
 function paintSkillInput(){
  const def=inputDefinition(),opening=skillInput.hidden;skillInput.hidden=!def;
  if(!def){inputPointer=null;return;}
  skillInput.setAttribute("aria-label",def.name+" timing: tap anywhere");skillInput.setAttribute("aria-disabled",String(!allowed(def)));
  if(opening){hideHover();skillInput.focus();}
 }
 function inputTime(event){const received=time(),stamp=event.timeStamp;return Number.isFinite(stamp)&&Math.abs(stamp-received)<5000?stamp:received;}
 // Keep a finished timing press from clicking a control exposed by its result.
 // A fresh physical press clears the latch even if the browser omitted click.
 window.addEventListener("pointerdown",event=>{
  if(event.isPrimary!==false)discardInputClick=false;
  const def=inputDefinition();if(!def)return;
  event.preventDefault();event.stopPropagation();event.stopImmediatePropagation?.();discardInputClick=true;
  if(event.button>0||event.isPrimary===false||inputPointer!==null)return;
  inputPointer=event.pointerId;
  return tap(def,inputTime(event));
 },{capture:true,passive:false});
 window.addEventListener("keydown",event=>{if(!event.repeat)discardInputClick=false;if(event.key==="Tab"&&inputDefinition()){event.preventDefault();event.stopPropagation();skillInput.focus();}},true);
 window.addEventListener("click",event=>{
  if(!discardInputClick&&!(inputDefinition()&&(event.target!==skillInput||event.detail>0)))return;
  discardInputClick=false;event.preventDefault();event.stopPropagation();event.stopImmediatePropagation?.();
 },true);
 function releaseInput(event){if(event.pointerId===inputPointer)inputPointer=null;}
 window.addEventListener("pointerup",releaseInput,true);window.addEventListener("pointercancel",releaseInput,true);
 window.addEventListener("blur",()=>{inputPointer=null;});
 window.addEventListener("visibilitychange",()=>{inputPointer=null;paintSkillInput();},true);
 skillInput.addEventListener("keydown",event=>{
  if(![" ","Enter"].includes(event.key))return;event.preventDefault();event.stopPropagation();
  if(event.repeat)return;discardInputClick=true;const def=inputDefinition();if(def)return tap(def,time());
 });
 skillInput.addEventListener("click",event=>{event.preventDefault();event.stopPropagation();if(event.detail===0){const def=inputDefinition();if(def)return tap(def,time());}});
 window.addEventListener("contextmenu",event=>{if(inputDefinition()||discardInputClick){event.preventDefault();event.stopPropagation();}},true);
 function build(definitions){
  const order=isBrakk()?state.combat.brakk.order:definitions.map(d=>d.id);
  const arranged=order.map(id=>definitions.find(d=>d.id===id&&(isBrakk()?d.learned!==false:true)));
  const signature=JSON.stringify([isBrakk(),order,definitions.map(d=>[d.id,d.name,d.icon,d.range,d.ranged,d.interval,d.learned])]);
  if(signature===definitionStamp)return;definitionStamp=signature;buttons.clear();grid.replaceChildren();
  for(const def of arranged){
   if(!def)continue;
   const b=node("button",undefined,"trial-skill");b.type="button";b.id="trial-skill-"+def.id;b.dataset.skill=String(def.id);b.setAttribute("aria-label",def.name);
   const frame=node("span",undefined,"trial-art"),base=node("img",undefined,"trial-icon-base"),color=node("img",undefined,"trial-icon-color");
   base.src=color.src="/assets/"+(def.icon||art[def.id]+"-01.webp");base.alt=color.alt="";base.draggable=color.draggable=false;
   base.addEventListener("error",()=>{message="Skill image missing on SD. Upload the image pack into /rpg/images/.";paint();});
   const label=node("span",def.name,"trial-label");frame.append(base,color);b.append(frame,label);grid.append(b);
   let timer=null,held=false,pressed=null;
   b.addEventListener("pointerenter",event=>{if(event.pointerType==="mouse"&&!infoOpen)description(def,true);});
   b.addEventListener("pointerdown",event=>{hideHover();held=false;const received=time(),stamp=event.timeStamp;pressed=Number.isFinite(stamp)&&Math.abs(stamp-received)<5000?stamp:received;clearTimeout(timer);if(def.id===12&&state?.combat.skills.phase==="timing"&&state.combat.skills.selected===12){held=true;return tap(def,pressed);}if(!activeTiming())timer=setTimeout(()=>{held=true;description(def);},500);});
   b.addEventListener("pointerup",()=>{clearTimeout(timer);});b.addEventListener("pointerleave",()=>{clearTimeout(timer);hideHover();});
   b.addEventListener("pointercancel",()=>{clearTimeout(timer);pressed=null;held=true;});
   b.addEventListener("keydown",event=>{if([" ","Enter"].includes(event.key)&&def.id===12&&state?.combat.skills.phase==="timing"){event.preventDefault();if(!event.repeat){held=true;return tap(def,time());}}});
   b.addEventListener("contextmenu",event=>event.preventDefault());
   b.addEventListener("click",()=>{clearTimeout(timer);if(held){held=false;return;}const value=pressed;pressed=null;return tap(def,value);});
   buttons.set(def.id,{button:b,frame,def,label});
  }
  if(!isBrakk())grid.append(end);
 }
 end.addEventListener("click",()=>{
  const k=state?.combat.skills,h=inspected();
  if(k?.phase==="leap"&&k.actor===h?.id&&k.steps&&online&&!blocked&&!pending&&state.combat.block==="none")return send("trail-finish",{actor:h.id});
  if(ownTurn()&&!activeTiming()&&!k.motion&&k.phase!=="leap"&&k.phase!=="breach")return send("end-turn",{actor:state.combat.active});
 });
 function textPrompt(){
  if(!online)return "Board disconnected. Wait for the connection.";
  const c=state.combat,k=c.skills;
  if(c.dungeon?.stage==="complete")return "Dungeon test complete · "+(c.inventory?.gold||0)+" gold looted. Start a new test from Menu.";
  if(c.dungeon?.expected?.arrival)return "Move "+c.dungeon.expected.name;
  if(c.talents?.echo)return "Aftershock is building along the original crack. Hold positions and watch the board.";
  if(c.minions){const m=c.minions;
   if(m.stage==="remove"||m.stage==="place"){
    if(!m.certain)return "Wait for steady readings on all hexes.";
    if(!m.heroPlaced)return "Place Brakk on a free board hex. Wait for steady readings.";
    if(m.stage==="remove")return "Remove the defeated minion (piece 10) from the board. Wait for its next placement signal.";
    return `Move ${state.combat.enemies[0]?.name||"Enemy"}`;
   }
   if(m.stage==="rest")return m.corpsePending?"Wave cleared. Level up and full HP! Remove the defeated piece, then loot the green hexes or choose talents. Start Next wave when ready.":"Resting · Full HP. Walk onto green hexes to loot. Choose talents, then press Next wave when ready.";
   if(m.stage==="complete")return `Run complete · ${c.inventory?.gold||0} gold looted. Menu → Restart Encounter starts another run and keeps your talents.`;
   if(m.stage==="defeat")return "Brakk has fallen. Your gold total is shown above. XP and talents are retained. Place both pieces, then choose Restart Encounter in Menu.";
  }
  if(c.phase==="won")return isBrakk()?"Raider defeated.":"Solar Arcanist defeated.";if(c.phase==="lost")return "Your party has fallen.";
  if(c.block==="restore")return "Restore the indicated piece and facing. Follow the board lights.";
  if(c.block==="sensors")return "Wait for steady piece readings.";
  if(c.block==="remove")return "Remove the defeated piece indicated on the board.";
  if(c.pending){const p=c.pending;return `Move ${unitName(p.actor)}`;}
  if(k.intent){
   const i=k.intent,target=i.target?" → "+unitName(i.target):"";
   if(i.step===1||i.step===2)return `Move ${unitName(c.active)}`;
   return `${enemyName()} ${i.step===4?"charges":i.step===5?"fires":"uses"} ${i.name}${target}.`;
  }
  if(k.motion)return `Move ${unitName(k.motion.actor)}`;
  if(k.phase==="aim"&&[12,13,14].includes(k.selected))return k.target?"Replace the selected piece.":k.selected===13?"Lift and replace a highlighted wounded hero, including yourself.":"Lift and replace a highlighted enemy.";
  if(k.phase==="aim")return k.target?"Replace the target on its original hex, facing the same way.":"Lift a target. Replace it on the same hex to aim. Tap the bow again to cancel.";
  if(k.phase==="timing"&&[12,13,14].includes(k.selected))return k.selected===12?"Tap as each of the three golden rays reaches your caster. Three perfect taps give a critical hit.":k.selected===13?"Listen to two heartbeats. Tap MEND on the third.":"Tap CLOSE when both wide rings join and flash bright green.";
  if(k.phase==="timing")return k.ranged?shotElapsed()<0?"Follow the light back to your hero.":"Tap SHOOT as your ring turns bright green. One pass; no press means a miss.":isBrakk()?`Watch the board. Tap ${k.selected===10?"SLAM":"STRIKE"} when the green core reaches your target. Three cycles, then lowest power.`:"Watch the board. Tap the selected skill at the right moment.";
  if(k.phase==="breach")return "Breach: place Brakk on a white-blue endpoint and choose facing. Return to the original hex and facing to cancel.";
  if(k.phase==="leap")return k.steps?"Choose your second adjacent step, or tap Finish Trail.":"Trace your fire trail: move to one highlighted adjacent hex.";
  if(c.block==="moving")return "Place your hero on a highlighted hex. The board confirms the move.";

  if(k.timingFault===1)return "Timing interrupted by a piece reading. Start again when the board is steady.";
  if(k.timingFault===2)return "Timing connection was unstable. Start the selected skill again.";
  if(k.shotMiss&&c.attacked)return "Shot missed. Move, turn or end your turn.";
  if(k.timingFault===3&&[12,13,14].includes(k.effectSkill||k.selected))return "No tap: the spell had no effect. AP and cooldown were used.";
  if(k.timingFault===3&&isBrakk())return "Three cycles elapsed. Lowest-power hit applied. Move, turn or end your turn.";
  if(k.phase==="preview"&&isBrakk())return "Timing interrupted. Tap the skill to begin again when readings and connection are steady.";
  if(k.phase==="preview")return k.selected===5&&!k.target?"Choose a highlighted hero to heal.":"Preview shown on the board. Tap the selected skill again to start.";
  if(message||externalMessage)return message||externalMessage;
  if(c.dungeon?.exploring&&k.phase==="none"&&!c.pending&&c.block==="none")return "";
  if(ownTurn()&&c.brakk?.fullWeightReady)return "Full Weight active: +20% raw damage on this turn's physical attack.";
  if(lastIntent&&time()-intentAt<2000)return lastIntent;
  if(c.units.find(u=>u.id===c.active)?.kind==="enemy")return unitName(c.active)+"'s turn. Follow the board lights.";
  if(k.sunray)return "Sunray is charging. Watch the marked lanes and choose your action.";
  if(ownTurn()&&c.attacked)return isBrakk()?"Attack used. Move, turn or end your turn.":"Offensive action used. Move, leap, heal or end your turn.";
  return ownTurn()?(isBrakk()?"Move on the board. Tap a skill to begin; hold for details.":"Move on the board. Tap a skill to preview; hold it for details."):"Wait for your hero's turn. You can hold any skill for details.";
 }
 function paint(){
  updateRange();
  if(!state||!state.combat.skills?.enabled){paintSkillInput();return;}
  const c=state.combat,k=c.skills,h=inspected();configureLayout();build(k.definitions);grid.classList.toggle("brakk-grid",isBrakk());root.classList.toggle("brakk-panel",isBrakk());
  if(isBrakk()){paintBrakk();paintProfile();paintPhysicalInstruction();}else renderUnits();
  name.textContent=h?window.rpgUi.heroName(h.id):"Your Heroes";
  ap.textContent=h&&h.id===c.active&&c.phase==="playing"?c.ap+" AP":"";
  const ownerKey=JSON.stringify([state.session.heroes.map(h=>[h.id,h.controller,h.characterId]),h&&h.id]);
  if(ownerKey!==stamp){stamp=ownerKey;owners.replaceChildren();for(const hero of state.session.heroes.filter(h=>h.controller===state.session.me)){
   const b=node("button",window.rpgUi.heroName(hero.id),"secondary");b.type="button";b.setAttribute("aria-pressed",String(hero.id===h?.id));b.addEventListener("click",()=>{infoOpen=false;info.hidden=true;window.rpgUi.inspect(hero.id);});owners.append(b);
  }}
  const unit=h&&k.units.find(u=>u.actor===h.id);
  for(const {button,frame,def,label} of buttons.values()){
   const left=unit?unit.cooldowns[def.id-1]:0,ratio=Math.max(0,Math.min(1,1-left/def.interval));
   frame.style.setProperty("--reveal",ratio*360+"deg");
   const running=k.phase==="timing"&&k.actor===h?.id&&k.selected===def.id;
   label.textContent=isBrakk()?(def.id===11?def.learned||c.talents?"":"LEVEL 2":running?def.ranged?"SHOOT":def.id===10?"SLAM":def.id===12?"TAP "+(k.sunRay||1)+" / 3":def.id===13?"MEND":def.id===14?"CLOSE":"STRIKE":""):def.name;
   button.setAttribute("aria-label",isBrakk()&&running?def.name+": "+label.textContent:def.name);
   button.classList.toggle("selected",k.actor===h?.id&&k.selected===def.id);
   button.classList.toggle("running",k.phase==="timing"&&k.actor===h?.id&&k.selected===def.id);
   button.classList.toggle("locked",!allowed(def));button.setAttribute("aria-disabled",String(!allowed(def)));
  }
  const trace=k.phase==="leap"&&k.actor===h?.id&&k.steps>0;
  end.textContent=trace?"Finish Trail":"End Turn";
  end.disabled=trace?(!online||blocked||pending||c.block!=="none"):!ownTurn()||activeTiming()||!!k.motion||!!c.talents?.busy||k.phase==="leap"||k.phase==="breach";
  root.classList.toggle("boss-announcing",!!k.intent);
  const bossMotion=k.motion&&c.units.find(u=>u.id===c.active)?.kind==="enemy";
  const pendingEnemy=c.pending&&c.units.find(u=>u.id===c.active)?.kind==="enemy";
  const hiveWarning=c.hive?.warnings.find(q=>q.actor===selectedEnemy)||c.hive?.warnings[0];
  const forced=k.motion?.talent===3,echo=c.talents?.echo,charge=(c.dungeon?.charges||state.sandbox?.charges||[]).find(q=>q.actor===selectedEnemy)||(c.dungeon?.charges||state.sandbox?.charges||[])[0];
  bossTitle.textContent=enemyName();
  const icon=hiveWarning?(hiveWarning.kind==="tunnel-strike"?"/rpg/images/burrower-01.webp":"/rpg/images/acidweaver-01.webp"):charge?"/assets/impact-guard-01.webp":echo?"/assets/aftershock-01.webp":forced?"/assets/upheaval-01.webp":k.intent&&art[k.intent.skill]?"/assets/"+art[k.intent.skill]+"-01.webp":"";
  if(icon&&bossIcon.getAttribute("src")!==icon){bossIcon.setAttribute("src",icon);bossIcon.src=icon;}
  bossIcon.hidden=!icon||icon===bossIconMissing;bossIcon.alt=hiveWarning?(hiveWarning.kind==="tunnel-strike"?"Tunnel Strike":"Toxic Pool"):charge?"Shield Bash":echo?"Aftershock":forced?"Upheaval":icon?k.intent.name:"";
  bossBanner.hidden=(!k.intent&&!bossMotion&&!pendingEnemy&&!forced&&!echo&&!charge&&!hiveWarning)||(isBrakk()&&!physicalBanner.hidden&&(pendingEnemy||bossMotion&&!forced));
  if(hiveWarning&&!pendingEnemy&&!bossMotion&&!forced&&!echo&&!k.intent){bossTitle.textContent=unitName(hiveWarning.actor);bossSkill.textContent=hiveWarning.kind==="toxic-pool"?"Toxic Pool":"Tunnel Strike";bossCopy.textContent="The lit hexes are hit next turn.";}
  else if(charge&&!pendingEnemy&&!bossMotion&&!forced&&!echo){bossTitle.textContent=unitName(charge.actor);bossSkill.textContent="Shield Bash";bossCopy.textContent="Strikes the lit hexes next turn.";}
  else if(echo){bossTitle.textContent=unitName(echo.actor);bossSkill.textContent="Aftershock";bossCopy.textContent="The original crack erupts. Hold positions.";}
  else if(forced){bossTitle.textContent=unitName(k.motion.caster);bossSkill.textContent="Upheaval";bossCopy.textContent=`Move ${unitName(k.motion.actor)}`;}
  else if(pendingEnemy){bossSkill.textContent=c.pending.kind==="turn"?"Turn":"Move";bossCopy.textContent=`Move ${unitName(c.active)}`;}
  else if(k.intent){const i=k.intent;bossSkill.textContent=i.name;
   bossCopy.textContent=i.step===4?"Charging — the marked beam fires next turn.":i.step===5?"Firing the marked beam.":i.step===1||i.step===2?`Move ${unitName(c.active)}`:i.target?`Target: ${unitName(i.target)}`:"Watch the marked area.";
  }else if(bossMotion){const m=k.motion;bossSkill.textContent=m.skill===7?"Lightstep":"Move / Turn";bossCopy.textContent=`Move ${unitName(m.actor)}`;}
  if(c.dungeon&&(pendingEnemy||bossMotion||k.intent&&[1,2].includes(k.intent.step)))bossBanner.hidden=true;
  prompt.textContent=c.dungeon?(["aim","timing","preview","breach","leap"].includes(k.phase)?textPrompt():""):textPrompt();
  paintSkillInput();
 }
 function render(next,connected,busy,notice){
  const context=JSON.stringify([next.session.boot,next.session.generation,next.combat.revision,next.combat.skills?.units.map(u=>u.availability)]);
  if(context!==messageContext){message="";messageContext=context;}
  state=next;online=connected;blocked=busy;externalMessage=notice||"";
  const current=state.combat,h=inspected(),runState=current.skills;
  if(infoOpen&&guideSkill&&isBrakk()&&(current.phase!=="playing"||current.active!==h?.id||h?.controller!==state.session.me||current.block!=="none"||current.pending||runState.phase!=="none"||runState.intent||runState.motion)){infoOpen=false;info.hidden=true;guideSkill=0;}
  updateRange();
  if(!state?.combat.skills?.enabled){paintSkillInput();return;}
  if(clock.boot&&clock.boot!==state.session.boot){clock={offset:0,uncertainty:Infinity,at:-Infinity,boot:""};runStamp=0;}
  const run=state.combat.skills;
  if(run.phase==="timing")hideHover();
  if(run.phase==="timing"&&run.starts!==runStamp){runStamp=run.starts;runOffset=clock.offset;}
  if(online&&(!activeTiming()||!timingClockValid())&&time()-clock.at>5000&&!syncing)syncClock();
  if(run.intent){lastIntent=`${enemyName()} — ${run.intent.name}`;intentAt=time();}
  damageEvents();paint();
 }
 window.rpgTrialPanel={render,inspectEnemy,timingDiagnostics:()=>({offsetMs:clock.offset,uncertaintyMs:clock.uncertainty,ageMs:time()-clock.at})};
}());

(function(){
 "use strict";
 const root=document.getElementById("world-layer");
 const make=(tag,id,cls)=>{const e=document.createElement(tag);if(id)e.id=id;if(cls)e.className=cls;return e;};
 const card=make("section","world-card","world-card"),room=make("p","world-room","world-room"),title=make("h2","world-title"),unit=make("strong","world-unit","world-unit"),copy=make("p","world-copy"),error=make("p","world-error","message"),actions=make("div","world-actions","world-actions");
 const no=make("button","world-no","secondary"),yes=make("button","world-yes","primary"),close=make("button","world-close","secondary"),skip=make("button","world-skip","secondary");
 no.type=yes.type=close.type=skip.type="button";no.textContent="NO";yes.textContent="YES";close.textContent="CLOSE";skip.textContent="SKIP";skip.setAttribute("aria-label","Skip narration");actions.append(no,yes,close,skip);card.append(room,title,unit,copy,error,actions);root.append(card);root.hidden=true;
 let state=null,online=false,blocked=false,covered=false,pending=false,message="",answered="",dismissed="",current="",kind="";
 const epoch=()=>state?state.session.boot+"/"+state.session.generation+"/"+state.combat.dungeon?.room:"";
 const questionKey=()=>epoch()+"/"+state?.combat.dungeon?.interaction?.id;
 function name(actor){return state.combat.enemies.find(e=>e.id===actor)?.name||window.rpgUi.heroName(actor);}
 function paint(){
  const c=state?.combat,sandbox=state?.sandbox?.active?state.sandbox:null,d=c?.dungeon||(sandbox?{name:"Sandbox",room:1,rooms:1,certain:sandbox.certain,errors:[],stage:sandbox.stage,expected:sandbox.expected}:null);const narration=d?.narration;skip.hidden=!narration;root.classList.toggle("is-narrating",!!narration);root.hidden=!d||covered&&!narration;if(!d||covered&&!narration)return;
  const q=d.interaction,k=c.skills,p=d.expected,burrow=c.hive?.motion;
  const header=document.getElementById("game-header"),edge=header?.getBoundingClientRect().bottom;
  root.style.setProperty("--world-top",(header&&!header.hidden&&edge>0?edge+8:58)+"px");
  let heading="",role="",detail="",choice=false,closable=false;kind="";
  room.textContent=sandbox?"Sandbox":d.name+" · ROOM "+d.room+" / "+d.rooms;
  root.classList.toggle("is-world-story",!!q?.single);room.hidden=!!narration||!!q?.single;title.hidden=!!narration;
  if(narration){heading="NARRATION";detail=narration.text;}
  else if(!online){heading="BOARD DISCONNECTED";detail="Wait for the connection.";}
  else if(!d.certain||c.block==="sensors"){heading="WAIT FOR THE BOARD";detail="Wait for steady piece readings.";}
  else if(d.errors?.length){heading="REMOVE EXTRA OR DUPLICATE UNITS";detail="Follow the board lights.";}
  else if(burrow){const u=c.units.find(u=>u.id===burrow.actor);heading=(burrow.kind==="place"?"PLACE":burrow.kind==="lift"?"LIFT":"REMOVE")+" UNIT "+u.patternId;role=name(burrow.actor);detail=burrow.kind==="place"?"Follow the lit hex and white facing light.":"Keep this piece off the board while underground.";}
  else if(["restore","remove"].includes(c.block)){
   const actor=c.blockedActor,u=c.units.find(u=>u.id===actor),foot=u?.patternId;
   heading=(c.block==="remove"?"REMOVE":"RESTORE")+(foot?" UNIT "+foot:" THE INDICATED UNIT");role=actor?name(actor):"";detail=c.block==="remove"?(d.couriers?.some(v=>v.actor===actor&&v.escaped)?"The Worker escaped with its food. Remove this piece.":"Remove the defeated piece."):"Follow the board lights for position and facing.";
  }else if(d.stage==="clear"){heading="CLEAR THE BOARD";detail="Remove all pieces before placing this room.";}
  else if(p){heading=p.pattern?"PLACE UNIT "+p.pattern:"PLACE A FREE UNIT";role=p.name;detail=sandbox?(sandbox.ambiguous?"Place one free foot at a time.":"Choose any free hex. The board recognises your foot."):"Follow the lit hex and white facing light.";}
  else if(c.enemyMotion||c.pending||k?.motion){
   const motion=c.enemyMotion||c.pending||k.motion;
   if(c.units.some(u=>u.id===motion.actor&&u.kind==="enemy")||motion.forced){heading="MOVE "+name(motion.actor).toUpperCase();detail="Follow the board lights.";}
  }
  if(!heading&&c.block==="moving"&&k?.phase==="none"){heading="MOVE "+name(c.blockedActor||c.active).toUpperCase();detail="Follow the board lights.";}
  if(!heading&&k?.intent&&[1,2].includes(k.intent.step)){heading="MOVE "+name(c.active).toUpperCase();detail="Follow the board lights.";}
  if(!heading&&k?.phase==="aim"&&[12,13,14].includes(k.selected)){heading="CHOOSE A TARGET";detail=k.selected===13?"Lift and replace a highlighted wounded hero, including yourself.":"Lift and replace a highlighted enemy.";}
  if(!heading&&q&&questionKey()!==answered){kind=q.kind;heading=q.kind==="cart"?"INVESTIGATE THE CART?":q.kind==="door"?(d.room===d.rooms?"FINISH DUNGEON TEST?":"ENTER NEXT ROOM?"):q.title;detail=q.text||(q.canRespond?"":name(q.actor)+"'s player decides.");choice=true;}
  if(!heading&&["complete","defeat"].includes(d.stage)&&dismissed!==epoch()+"/"+d.stage){heading=d.stage==="complete"?"DUNGEON TEST COMPLETE":"PARTY DEFEATED";detail=(c.inventory?.gold||0)+" gold looted · Food "+(d.food||0)+" / "+(d.foodGoal||10)+" secured";closable=true;}
  root.hidden=!heading;if(root.hidden)return;
  root.setAttribute("role",choice?"dialog":"status");root.setAttribute("aria-modal","false");root.setAttribute("aria-labelledby","world-title");
  title.textContent=heading;unit.textContent=role;unit.hidden=!role;copy.textContent=detail;copy.hidden=!detail;error.textContent=message;error.hidden=!message;
  no.hidden=!choice||!!q?.single;yes.hidden=!choice||!!q?.single;yes.textContent="YES";close.hidden=!closable;skip.hidden=!narration&&!(choice&&q?.single);actions.hidden=!choice&&!closable&&!narration;
  no.disabled=yes.disabled=!online||blocked||pending||!q?.canRespond;close.disabled=pending;
  skip.disabled=!online||blocked||pending||(narration?!state.session.me:!q?.canRespond);
 }
 async function respond(value){
  const q=state?.combat.dungeon?.interaction;if(!q||pending||blocked||!online||!q.canRespond)return;
  const key=questionKey();pending=true;message="";paint();
  try{await window.rpgCombat.action("world-choice",{actor:q.actor,interaction:q.id,yes:value?1:0});answered=key;}
  catch(e){message=e.message||"The board could not accept this choice.";}
  finally{pending=false;paint();}
 }
 async function skipNarration(){
  const d=state?.combat.dungeon,speech=d?.narration;
  if(!speech){if(d?.interaction?.single)await respond(true);return;}
  if(pending||blocked||!online||!state.session.me)return;
  pending=true;message="";paint();
  try{
   await window.rpgBoard.request("/api/dungeon/narration/skip",{method:"POST",body:new URLSearchParams({boot:state.session.boot,generation:state.session.generation,revision:state.combat.revision,narration:speech.id})});
   await window.rpgBoard.refresh();
  }catch(e){message=e.message||"The board could not skip this narration.";}
  finally{pending=false;paint();}
 }
 no.addEventListener("click",()=>respond(false));yes.addEventListener("click",()=>respond(true));close.addEventListener("click",()=>{dismissed=epoch()+"/"+state.combat.dungeon.stage;paint();});skip.addEventListener("click",skipNarration);
 window.addEventListener("resize",paint);
 window.rpgWorldLayer={render(next,connected,busy,hidden=false){state=next;online=connected;blocked=busy;covered=hidden;const key=epoch()+"/"+state?.combat.dungeon?.interaction?.id+"/"+state?.combat.dungeon?.narration?.id;if(key!==current){current=key;message="";}paint();},isQuestion:()=>kind!==""&&!root.hidden};
}());

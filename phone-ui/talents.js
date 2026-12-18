(function(){
 "use strict";
 const NS="http://www.w3.org/2000/svg";
 function html(tag,text,cls){const e=document.createElement(tag);if(text!==undefined)e.textContent=text;if(cls)e.className=cls;return e;}
 function svg(tag,attrs){const e=document.createElementNS(NS,tag);for(const [k,v] of Object.entries(attrs||{}))e.setAttribute(k,String(v));return e;}
 function create(options){
  const root=html("section",undefined,"talent-tree");root.id="talent-tree";
  const toolbar=html("header",undefined,"talent-toolbar"),identity=html("div",undefined,"talent-identity"),title=html("strong"),mode=html("span"),points=html("strong",undefined,"talent-point-count"),tools=html("div",undefined,"talent-camera-tools");
  points.id="talent-points";identity.append(title,mode);toolbar.append(identity,points,tools);
  function button(id,text,label){const b=html("button",text,"secondary");b.id=id;b.type="button";b.setAttribute("aria-label",label||text);tools.append(b);return b;}
  const archetype=html("select",undefined,"talent-archetype");archetype.id="talent-archetype";archetype.setAttribute("aria-label","Choose archetype");tools.prepend(archetype);
  const overviewButton=button("talent-archetypes","Archetypes","Choose an archetype; combine talents from any archetype");
  const zoomOut=button("talent-zoom-out","−","Zoom out"),fit=button("talent-fit","Fit","Fit the current talent branches"),zoomIn=button("talent-zoom-in","+","Zoom in");
  const body=html("div",undefined,"talent-body"),viewport=html("div",undefined,"talent-viewport"),canvas=svg("svg",{id:"talent-canvas",role:"group","aria-label":"Talent lines. Large nodes are active skills; small nodes are passive upgrades. Drag to explore; pinch or use the zoom buttons.",tabindex:0,preserveAspectRatio:"xMidYMid meet"});
  const rings=svg("g",{"aria-hidden":"true",class:"talent-rings"}),links=svg("g",{"aria-hidden":"true",class:"talent-links"}),nodes=svg("g");canvas.append(rings,links,nodes);
  const hint=html("span","Drag to explore · pinch to zoom","talent-map-hint");viewport.append(canvas,hint);
  const detail=html("section",undefined,"talent-detail");detail.id="talent-detail";detail.setAttribute("aria-label","Selected talent");
  const detailHead=html("div",undefined,"talent-detail-heading"),icon=html("img"),heading=html("h2"),description=html("p",undefined,"talent-description"),learn=html("button","Learn — 1 point","primary"),error=html("p",undefined,"talent-error");
  icon.alt="";detailHead.append(icon,heading);learn.id="talent-learn";learn.type="button";error.hidden=true;error.setAttribute("role","status");detail.append(detailHead,description,learn,error);body.append(viewport,detail);
  const overview=html("section",undefined,"talent-archetype-overview");overview.id="talent-archetype-overview";
  const overviewTitle=html("h2","Choose an archetype"),overviewNote=html("p","Open a talent line to explore it. You can learn talents from different archetypes with the same pool of points."),archetypeCards=html("div",undefined,"talent-archetype-cards");overview.append(overviewTitle,overviewNote,archetypeCards);body.append(overview);root.append(toolbar,body);
  const close=html("button","Close","secondary");close.type="button";close.id="talent-detail-close";close.setAttribute("aria-label","Close talent details");detailHead.append(close);
  const detailCopy=html("div",undefined,"talent-detail-copy");detailCopy.append(description,error);detail.replaceChildren(detailHead,detailCopy,learn);detail.hidden=true;
  let branchKey="",detailOpen=false;
  function selectBranch(key){branchKey=key;detailOpen=false;selected=key;stamp="";overview.hidden=true;viewport.hidden=false;graph();paint();}
  archetype.addEventListener("change",()=>selectBranch(archetype.value));
  overviewButton.addEventListener("click",()=>{detailOpen=false;detail.hidden=true;overview.hidden=false;viewport.hidden=true;});
  close.addEventListener("click",()=>{detailOpen=false;detail.hidden=true;elements.get(selected)?.g.focus();});
  let state=null,connected=false,blocked=false,selected="warrior",stamp="",context="",pending=false,missing=false;
  let entries=[],byKey=new Map(),elements=new Map(),lines=[],camera={x:0,y:0,zoom:.5},skipClickUntil=0,pointers=new Map(),gesture=null;
  function size(){const r=viewport.getBoundingClientRect();return {w:Math.max(1,r.width||600),h:Math.max(1,r.height||250)};}
  function applyCamera(){const {w,h}=size(),ww=w/camera.zoom,hh=h/camera.zoom;canvas.setAttribute("viewBox",`${camera.x-ww/2} ${camera.y-hh/2} ${ww} ${hh}`);}
  function focusAll(){if(!entries.length)return;const {w,h}=size();const xs=entries.map(e=>e.x),ys=entries.map(e=>e.y),left=Math.min(...xs)-90,right=Math.max(...xs)+90,top=Math.min(...ys)-132,bottom=Math.max(...ys)+132;
   camera={x:(left+right)/2,y:(top+bottom)/2,zoom:Math.max(.36,Math.min(1.4,(w-16)/(right-left),(h-16)/(bottom-top)))};applyCamera();
  }
  function zoom(factor){camera.zoom=Math.max(.36,Math.min(1.8,camera.zoom*factor));applyCamera();}
  fit.addEventListener("click",focusAll);zoomIn.addEventListener("click",()=>zoom(1.2));zoomOut.addEventListener("click",()=>zoom(1/1.2));
  function polar(radius,angle){const a=angle*Math.PI/180;return {x:Math.sin(a)*radius,y:-Math.cos(a)*radius};}
  function graph(){
   const c=state.combat,t=c.talents,h=state.session.heroes.find(h=>h.id===t.actor);
   const next=JSON.stringify([branchKey,h?.characterId,window.rpgUi.heroImage(t.actor),t.branches,t.starters,t.nodes]);if(next===stamp)return;stamp=next;
   entries=[...t.starters,...t.nodes].filter(n=>n.branch===branchKey).map(n=>({...n,free:!n.id,iconUrl:"/assets/"+n.icon}));
   const local=new Map(entries.map(n=>[n.key,n]));
   function rootOf(item){let current=item,seen=new Set();while(current&&!seen.has(current.key)){seen.add(current.key);if(current.skill)return current.key;current=local.get(current.parent);}return null;}
   const active=entries.filter(n=>n.skill),widths=active.map(n=>Math.max(260,entries.filter(p=>!p.skill&&rootOf(p)===n.key).length*190));
   let cursor=-widths.reduce((a,b)=>a+b,0)/2;
   active.forEach((item,index)=>{item.x=cursor+widths[index]/2;item.y=70;cursor+=widths[index];
    const upgrades=entries.filter(n=>!n.skill&&rootOf(n)===item.key);upgrades.forEach((n,i)=>{n.x=item.x+(i-(upgrades.length-1)/2)*190;n.y=-155;});
   });
   entries.filter(n=>!n.skill&&!rootOf(n)).forEach((n,i)=>{n.x=i*190;n.y=70;});
   byKey=new Map(entries.map(e=>[e.key,e]));if(!byKey.has(selected))selected=entries[0]?.key||"";
   rings.replaceChildren();
   links.replaceChildren();lines=[];
   for(const item of entries){if(!item.parent)continue;const parent=byKey.get(item.parent);if(!parent)continue;
    const line=svg("path",{d:`M${parent.x} ${parent.y-62} Q${(parent.x+item.x)/2} ${parent.y-62} ${item.x} ${item.y+48}`});links.append(line);lines.push({line,item});
   }
   nodes.replaceChildren();elements=new Map();
   for(const item of entries){
    const g=svg("g",{id:"talent-node-"+item.key,transform:`translate(${item.x},${item.y})`,role:"button",tabindex:0,"aria-label":item.name,"data-talent-key":item.key,class:"talent-node"});
    const hit=svg("rect",{x:-64,y:-64,width:128,height:128,fill:"transparent",class:"talent-hit"});
    const frame=svg("path",{d:item.skill?"M-48-62 H48 L62-48 V48 L48 62 H-48 L-62 48 V-48 Z":"M0-48 L42-24 V24 L0 48 L-42 24 V-24 Z",class:"talent-node-frame"});
    const art=svg("image",{x:-54,y:-54,width:108,height:108,href:item.iconUrl||"",preserveAspectRatio:"xMidYMid meet"});
    art.addEventListener("error",()=>{missing=true;paintDetail();});
    const badge=svg("circle",{cx:46,cy:-46,r:20,class:"talent-node-badge"}),badgeText=svg("text",{x:46,y:-34,"text-anchor":"middle",class:"talent-node-rank"});
    const label=svg("title");label.textContent=item.name;if(!item.skill){for(const [k,v] of Object.entries({x:-36,y:-36,width:72,height:72}))art.setAttribute(k,String(v));}
    g.setAttribute("data-kind",item.skill?"active":"passive");
    const visibleName=svg("text",{x:0,y:item.skill?91:-75,"text-anchor":"middle",class:"talent-node-name"});visibleName.textContent=item.name;
    const visibleKind=svg("text",{x:0,y:item.skill?120:-108,"text-anchor":"middle",class:"talent-node-type"});visibleKind.textContent=item.skill?"Active skill":"Passive upgrade";
    g.append(hit,frame,art,badge,badgeText,label,visibleName,visibleKind);nodes.append(g);elements.set(item.key,{g,badge,badgeText});
    function choose(){if(Date.now()<skipClickUntil)return;selected=item.key;detailOpen=true;detailCopy.scrollTop=0;paint();}
    g.addEventListener("click",choose);g.addEventListener("keydown",e=>{if(e.key==="Enter"||e.key===" "){e.preventDefault();choose();}});
   }
   focusAll();
  }
  function learned(item){return item.free||state.combat.talents.learned.includes(item.id);}
  function missingRequirements(item){return (item.requires||[]).filter(id=>!state.combat.talents.learned.includes(id)).map(id=>state.combat.talents.nodes.find(n=>n.id===id)?.name||"prerequisite");}
  function nodeState(item){return learned(item)?"learned":missingRequirements(item).length||!state.combat.talents.points?"locked":"available";}
  function mayLearn(item){const t=state.combat.talents,h=state.session.heroes.find(h=>h.id===t.actor);return connected&&!blocked&&!pending&&h?.controller===state.session.me&&t.canLearn&&!item.free&&(t.free&&learned(item)||!learned(item)&&!missingRequirements(item).length&&t.points>0);}
  function paintDetail(){
   if(!state||!entries.length){detail.hidden=true;return;}const item=byKey.get(selected)||entries[0],t=state.combat.talents,needs=missingRequirements(item),known=learned(item);
   detail.hidden=!detailOpen;heading.textContent=item.name;description.textContent=item.description||"";
   if(icon.getAttribute("src")!==item.iconUrl){icon.setAttribute("src",item.iconUrl||"");icon.src=item.iconUrl||"";}
   learn.hidden=item.free;learn.disabled=!mayLearn(item);learn.textContent=pending?"Applying…":t.free&&known?"Remove talent":known?"Learned":needs.length?"Requires "+needs.join(" + "):t.free?"Learn":"Learn — 1 point";
   if(missing&&!error.textContent)error.textContent="Upload the talent images to /rpg/images/ using SD Files.";
   error.hidden=!error.textContent;
  }
  function paint(){
   if(!state)return;const t=state.combat.talents;
   title.textContent=window.rpgUi.heroName(t.actor)+" · Talents";mode.textContent=(t.free?"Sandbox":t.testBuild?"Test build":"Character")+" · Level "+t.level;
   points.textContent=`${t.points} talent point${t.points===1?"":"s"}`;points.classList.toggle("has-points",t.points>0);
   for(const item of entries){const value=elements.get(item.key),stateName=nodeState(item);value.g.setAttribute("data-state",stateName);value.g.setAttribute("aria-pressed",String(selected===item.key));value.g.setAttribute("aria-label",`${item.name} · ${item.skill?"Active skill":"Passive upgrade"} · ${item.free?"starting skill":stateName}${item.free||t.free?"":" · 1 point"}`);value.g.classList.toggle("selected",selected===item.key);value.badge.setAttribute("visibility",item.free?"hidden":"visible");value.badgeText.setAttribute("visibility",item.free?"hidden":"visible");value.badgeText.textContent=learned(item)?"✓":t.free?"+":"1";}
   for(const {line,item} of lines)line.setAttribute("data-state",nodeState(item));paintDetail();
  }
  learn.addEventListener("click",async()=>{const item=byKey.get(selected);if(!item||!mayLearn(item))return;pending=true;error.textContent="";paint();
   try{await (state.combat.talents.free&&learned(item)?options.unlearn:options.learn)(state.combat.talents.actor,item.id);}catch(e){error.textContent=e.message||"The board could not learn this talent.";}
   finally{pending=false;paint();}
  });
  function gestureStart(tapKey=null){const values=[...pointers.values()];if(!values.length){gesture=null;return;}const middle=values.length>1?{x:(values[0].x+values[1].x)/2,y:(values[0].y+values[1].y)/2}:values[0];gesture={...middle,camera:{...camera},distance:values.length>1?Math.hypot(values[1].x-values[0].x,values[1].y-values[0].y):0,moved:false,tapKey:values.length===1?tapKey:null};}
  canvas.addEventListener("pointerdown",e=>{if(e.button!==undefined&&e.button!==0)return;const target=e.target.closest?.("[data-talent-key]");pointers.set(e.pointerId,{x:e.clientX,y:e.clientY});canvas.setPointerCapture?.(e.pointerId);gestureStart(target?.getAttribute("data-talent-key")||null);});
  canvas.addEventListener("pointermove",e=>{if(!pointers.has(e.pointerId)||!gesture)return;pointers.set(e.pointerId,{x:e.clientX,y:e.clientY});const values=[...pointers.values()],middle=values.length>1?{x:(values[0].x+values[1].x)/2,y:(values[0].y+values[1].y)/2}:values[0];const dx=middle.x-gesture.x,dy=middle.y-gesture.y;
   if(Math.hypot(dx,dy)>6)gesture.moved=true;
   if(gesture.distance&&values.length>1){camera.zoom=Math.max(.36,Math.min(1.8,gesture.camera.zoom*Math.hypot(values[1].x-values[0].x,values[1].y-values[0].y)/gesture.distance));gesture.moved=true;}
   camera.x=gesture.camera.x-dx/camera.zoom;camera.y=gesture.camera.y-dy/camera.zoom;applyCamera();if(gesture.moved)e.preventDefault();
  });
  function pointerEnd(e){if(gesture?.moved)skipClickUntil=Date.now()+250;else if(e.type!=="pointercancel"&&gesture?.tapKey&&pointers.size===1){selected=gesture.tapKey;detailOpen=true;detailCopy.scrollTop=0;paint();}pointers.delete(e.pointerId);gestureStart();}
  canvas.addEventListener("pointerup",pointerEnd);canvas.addEventListener("pointercancel",pointerEnd);
  canvas.addEventListener("wheel",e=>{e.preventDefault();zoom(e.deltaY<0?1.12:1/1.12);},{passive:false});
  window.addEventListener("resize",focusAll);
  return {root,render(next,online,busy){state=next;connected=online;blocked=busy;const key=next.session.boot+"/"+next.session.heroes.find(h=>h.id===next.combat.talents.actor)?.characterId;if(key!==context){context=key;stamp="";selected=next.combat.talents.branches[0].key;branchKey=selected;detailOpen=false;error.textContent="";missing=false;
   archetype.replaceChildren();archetypeCards.replaceChildren();
   for(const b of next.combat.talents.branches){const option=html("option",b.name);option.value=b.key;archetype.append(option);
    const card=html("button",undefined,"secondary talent-archetype-card");card.type="button";card.id="talent-archetype-"+b.key;
    const art=html("img");art.src="/assets/"+b.icon;art.alt="";card.append(art,html("strong",b.name),html("span",b.description));card.addEventListener("click",()=>{archetype.value=b.key;selectBranch(b.key);});archetypeCards.append(card);
   }
   archetype.value=branchKey;overview.hidden=false;viewport.hidden=true;}graph();paint();},fit:focusAll};
 }
 window.rpgTalents={create};
}());

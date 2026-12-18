(function(){
 "use strict";
 const NS="http://www.w3.org/2000/svg";
 let sequence=0;
 // Approved archetype art: one SD-only image; these rectangles select only its icons.
 const ARCHETYPES=[
  ["phoenix-guard","Phoenix Guard","#e8792d",95,90,257,230],
  ["sunshield-sentinel","Sunshield Sentinel","#4e83d1",437,89,253,231],
  ["dawnweaver","Dawnweaver","#eedca5",765,89,251,231],
  ["solar-arcanist","Solar Arcanist","#e3b63c",1095,87,259,234],
  ["riftblade","Riftblade","#9669dc",95,405,256,230],
  ["warrior","Warrior","#9da7b7",434,405,255,231],
  ["berserker","Berserker","#c63c3b",765,404,251,231],
  ["shaman","Shaman","#38b1ae",1095,404,259,231],
  ["archer","Archer","#68ac58",95,711,258,240],
  ["wolf-hunter-rider","Wolf Hunter / Wolf Rider","#76cfe3",433,712,255,239],
  ["behemoth","Behemoth","#ae8754",765,712,251,239],
  ["warlock","Warlock","#b0ce44",1095,712,259,239]
 ];
 function html(tag,text,cls){const e=document.createElement(tag);if(text!==undefined)e.textContent=text;if(cls)e.className=cls;return e;}
 function svg(tag,attrs){const e=document.createElementNS(NS,tag);for(const [k,v] of Object.entries(attrs||{}))e.setAttribute(k,String(v));return e;}
 function create(options){
  const root=html("section",undefined,"talent-tree talent-fullscreen");root.id="talent-tree";
  const toolbar=html("header",undefined,"talent-toolbar"),identity=html("div",undefined,"talent-identity"),title=html("strong"),mode=html("span"),points=html("strong",undefined,"talent-point-count"),tools=html("div",undefined,"talent-camera-tools");
  points.id="talent-points";identity.append(title,mode);toolbar.append(identity,points,tools);
  tools.id="talent-camera-tools";
  const exit=html("button","×","secondary talent-close");exit.id="talent-close";exit.type="button";exit.setAttribute("aria-label","Close talents");toolbar.prepend(exit);
  exit.addEventListener("click",()=>options.close?.());
  const bank=html("div",undefined,"talent-point-bank");bank.append(points,html("span","Available"));toolbar.replaceChildren(exit,identity,bank,tools);
  function button(id,text,label){const b=html("button",text,"secondary");b.id=id;b.type="button";b.setAttribute("aria-label",label||text);tools.append(b);return b;}
  const archetype=html("select",undefined,"talent-archetype");archetype.id="talent-archetype";archetype.setAttribute("aria-label","Choose archetype");tools.prepend(archetype);
  const overviewButton=button("talent-archetypes","Archetypes","Choose an archetype; invest in at most two");
  const zoomOut=button("talent-zoom-out","−","Zoom out"),fit=button("talent-fit","Fit","Fit the current talent branches"),zoomIn=button("talent-zoom-in","+","Zoom in");
  const body=html("div",undefined,"talent-body"),viewport=html("div",undefined,"talent-viewport"),canvas=svg("svg",{id:"talent-canvas",role:"group","aria-label":"Talent lines. Large nodes are active skills; small nodes are passive upgrades. Drag to explore; pinch or use the zoom buttons.",tabindex:0,preserveAspectRatio:"xMidYMid meet"});
  const svgId="talent-map-"+(++sequence),defs=svg("defs"),square=svg("clipPath",{id:svgId+"-square"}),hex=svg("clipPath",{id:svgId+"-hex"}),arrow=svg("marker",{id:svgId+"-arrow",viewBox:"0 0 10 10",refX:9,refY:5,markerWidth:6,markerHeight:6,orient:"auto-start-reverse"});
  square.append(svg("rect",{x:-59,y:-59,width:118,height:118}));hex.append(svg("path",{d:"M0-57 L49-28.5 V28.5 L0 57 L-49 28.5 V-28.5 Z"}));arrow.append(svg("path",{d:"M0 0 L10 5 L0 10 Z",fill:"#bc915c"}));defs.append(square,hex,arrow);
  const rings=svg("g",{"aria-hidden":"true",class:"talent-rings"}),links=svg("g",{"aria-hidden":"true",class:"talent-links"}),nodes=svg("g");canvas.append(defs,rings,links,nodes);
  const hint=html("span","Drag to explore · pinch to zoom","talent-map-hint");viewport.append(canvas,hint);
  const detail=html("section",undefined,"talent-detail");detail.id="talent-detail";detail.setAttribute("aria-label","Selected talent");
  const detailHead=html("div",undefined,"talent-detail-heading"),icon=html("img"),heading=html("h2"),description=html("p",undefined,"talent-description"),learn=html("button","Learn — 1 point","primary"),error=html("p",undefined,"talent-error");
  icon.alt="";detailHead.append(icon,heading);learn.id="talent-learn";learn.type="button";error.hidden=true;error.setAttribute("role","status");detail.append(detailHead,description,learn,error);body.append(viewport,detail);
  const overview=html("section",undefined,"talent-archetype-overview");overview.id="talent-archetype-overview";
  const archetypeCards=html("div",undefined,"talent-archetype-cards");archetypeCards.id="talent-archetype-cards";overview.append(archetypeCards);body.append(overview);root.append(toolbar,body);
  const close=html("button","Close","secondary");close.type="button";close.id="talent-detail-close";close.setAttribute("aria-label","Close talent details");detailHead.append(close);
  const detailCopy=html("div",undefined,"talent-detail-copy"),actions=html("div",undefined,"talent-actions"),remove=html("button","Remove point","secondary");remove.id="talent-remove";remove.type="button";remove.hidden=true;actions.append(remove,learn);detailCopy.append(description,error);detail.replaceChildren(detailHead,detailCopy,actions);detail.hidden=true;
  let branchKey="",detailOpen=false,archetypeStamp="",cards=[];
  function showOverview(){detailOpen=false;detail.hidden=true;overview.hidden=false;viewport.hidden=true;tools.hidden=true;root.setAttribute("data-view","overview");if(state)paint();}
  function selectBranch(key){branchKey=key;detailOpen=false;selected=key;stamp="";overview.hidden=true;viewport.hidden=false;tools.hidden=false;root.setAttribute("data-view","tree");graph();paint();}
  archetype.addEventListener("change",()=>selectBranch(archetype.value));
  overviewButton.addEventListener("click",showOverview);
  close.addEventListener("click",()=>{detailOpen=false;detail.hidden=true;elements.get(selected)?.g.focus();});
  let state=null,connected=false,blocked=false,selected="warrior",stamp="",context="",pending=false,missing=false;
  let entries=[],byKey=new Map(),elements=new Map(),lines=[],camera={x:0,y:0,zoom:.5},skipClickUntil=0,pointers=new Map(),gesture=null;
  function size(){const r=viewport.getBoundingClientRect();return {w:Math.max(1,r.width||600),h:Math.max(1,r.height||250)};}
  function applyCamera(){const {w,h}=size(),ww=w/camera.zoom,hh=h/camera.zoom;canvas.setAttribute("viewBox",`${camera.x-ww/2} ${camera.y-hh/2} ${ww} ${hh}`);}
  function focusAll(){if(!entries.length)return;const {w,h}=size();const xs=entries.map(e=>e.x),ys=entries.map(e=>e.y),left=Math.min(...xs)-90,right=Math.max(...xs)+90,top=Math.min(...ys)-132,bottom=Math.max(...ys)+132;
   camera={x:(left+right)/2,y:(top+bottom)/2,zoom:Math.max(.12,Math.min(1.4,(w-16)/(right-left),(h-16)/(bottom-top)))};applyCamera();
  }
  function zoom(factor){camera.zoom=Math.max(.12,Math.min(1.8,camera.zoom*factor));applyCamera();}
  fit.addEventListener("click",focusAll);zoomIn.addEventListener("click",()=>zoom(1.2));zoomOut.addEventListener("click",()=>zoom(1/1.2));
  function polar(radius,angle){const a=angle*Math.PI/180;return {x:Math.sin(a)*radius,y:-Math.cos(a)*radius};}
  function frameRadius(item,ux,uy){
   // Intersect a center ray with the existing square or point-up hex frame.
   const x=Math.abs(ux),y=Math.abs(uy);
   return item.skill?62/Math.max(x,y):Math.min(x?52/x:Infinity,3120/(30*x+52*y));
  }
  function graph(){
   const c=state.combat,t=c.talents,h=state.session.heroes.find(h=>h.id===t.actor);
   const next=JSON.stringify([branchKey,h?.characterId,window.rpgUi.heroImage(t.actor),t.branches,t.starters,t.nodes.map(({rank,...node})=>node)]);if(next===stamp)return;stamp=next;
   entries=[...t.starters,...t.nodes].filter(n=>n.branch===branchKey).map(n=>({...n,free:!n.id,iconUrl:"/assets/"+n.icon}));
   const local=new Map(entries.map(n=>[n.key,n]));
   function rootOf(item){let current=item,seen=new Set();while(current&&!seen.has(current.key)){seen.add(current.key);if(current.skill)return current.key;current=local.get(current.parent);}return null;}
   const vertical=t.branches.find(b=>b.key===branchKey)?.layout==="vertical"&&entries.every(n=>Number.isFinite(n.x)&&Number.isFinite(n.y));
   if(!vertical){const active=entries.filter(n=>n.skill),widths=active.map(n=>Math.max(260,entries.filter(p=>!p.skill&&rootOf(p)===n.key).length*190));
   let cursor=-widths.reduce((a,b)=>a+b,0)/2;
   active.forEach((item,index)=>{item.x=cursor+widths[index]/2;item.y=70;cursor+=widths[index];
    const upgrades=entries.filter(n=>!n.skill&&rootOf(n)===item.key);upgrades.forEach((n,i)=>{n.x=item.x+(i-(upgrades.length-1)/2)*190;n.y=-155;});
   });
   entries.filter(n=>!n.skill&&!rootOf(n)).forEach((n,i)=>{n.x=i*190;n.y=70;});}
   byKey=new Map(entries.map(e=>[e.key,e]));if(!byKey.has(selected))selected=entries[0]?.key||"";
   rings.replaceChildren();
   links.replaceChildren();lines=[];
   for(const item of entries){if(!item.parent)continue;const parent=byKey.get(item.parent);if(!parent)continue;
    const dx=item.x-parent.x,dy=item.y-parent.y,distance=Math.hypot(dx,dy);if(!distance)continue;
    const ux=dx/distance,uy=dy/distance,from=frameRadius(parent,ux,uy)+6,to=frameRadius(item,ux,uy)+6;
    const d=`M${parent.x+ux*from} ${parent.y+uy*from} L${item.x-ux*to} ${item.y-uy*to}`;
    const line=svg("path",{d,"marker-end":`url(#${svgId}-arrow)`});links.append(line);lines.push({line,item});
   }
   nodes.replaceChildren();elements=new Map();
   for(const item of entries){
    const g=svg("g",{id:"talent-node-"+item.key,transform:`translate(${item.x},${item.y})`,role:"button",tabindex:0,"aria-label":item.name,"data-talent-key":item.key,class:"talent-node"});
    const hit=svg("rect",{x:-64,y:-64,width:128,height:128,fill:"transparent",class:"talent-hit"});
    const shape=item.skill?"M-62-62 H62 V62 H-62 Z":"M0-60 L52-30 V30 L0 60 L-52 30 V-30 Z",base=svg("path",{d:shape,class:"talent-node-base"}),frame=svg("path",{d:shape,class:"talent-node-frame"});
    const art=svg("image",{x:-62,y:-62,width:124,height:124,href:item.iconUrl||"",preserveAspectRatio:"xMidYMid slice","clip-path":`url(#${svgId}-${item.skill?"square":"hex"})`});
    art.addEventListener("error",()=>{missing=true;paintDetail();});
    const rankText=svg("text",{x:0,y:115,"text-anchor":"middle",class:"talent-node-rank"});
    const label=svg("title");label.textContent=item.name;
    g.setAttribute("data-kind",item.skill?"active":"passive");
    const visibleName=svg("text",{x:0,y:91,"text-anchor":"middle",class:"talent-node-name"});visibleName.textContent=item.name;
    g.append(hit,base,art,frame,label,visibleName,rankText);nodes.append(g);elements.set(item.key,{g,rankText});
    function choose(){if(Date.now()<skipClickUntil)return;selected=item.key;detailOpen=true;detailCopy.scrollTop=0;paint();}
    g.addEventListener("click",choose);g.addEventListener("keydown",e=>{if(e.key==="Enter"||e.key===" "){e.preventDefault();choose();}});
   }
   if(vertical){const {w,h}=size(),bottom=Math.max(...entries.map(n=>n.y))+145;camera={x:entries.find(n=>n.key==="breach")?.x||0,y:0,zoom:Math.max(.35,Math.min(.8,w/700,h/480))};camera.y=bottom-h/camera.zoom/2;applyCamera();}else focusAll();
  }
  function rankOf(item){return item.free?1:(item.rankIds||[item.id]).filter(id=>state.combat.talents.learned.includes(id)).length;}
  function learned(item){return rankOf(item)>0;}
  function full(item){return rankOf(item)>=(item.ranks||1);}
  function branchAllowed(item){const t=state.combat.talents,invested=new Set(t.nodes.filter(n=>rankOf(n)>0).map(n=>n.branch));return !t.archetypeLimit||invested.has(item.branch)||invested.size<t.archetypeLimit;}
  function missingRequirements(item){return (item.requires||[]).filter(id=>!state.combat.talents.learned.includes(id)).map(id=>{const n=state.combat.talents.nodes.find(n=>(n.rankIds||[n.id]).includes(id));return n?n.name+(n.ranks>1?" "+((n.rankIds||[n.id]).indexOf(id)+1)+"/"+n.ranks:""):"prerequisite";});}
  function nodeState(item){return full(item)?"learned":missingRequirements(item).length||!state.combat.talents.points||!branchAllowed(item)?"locked":"available";}
  function mayEdit(item){const t=state.combat.talents,h=state.session.heroes.find(h=>h.id===t.actor);return connected&&!blocked&&!pending&&h?.controller===state.session.me&&t.canLearn&&!item.free;}
  function mayLearn(item){const t=state.combat.talents;return mayEdit(item)&&(t.free&&item.ranks===1&&learned(item)||!full(item)&&!missingRequirements(item).length&&branchAllowed(item)&&t.points>0);}
  function paintDetail(){
   if(!state||!entries.length){detail.hidden=true;return;}const item=byKey.get(selected)||entries[0],t=state.combat.talents,needs=missingRequirements(item),known=learned(item);
   detail.hidden=!detailOpen;heading.textContent=item.name;description.textContent=item.description||"";
   if(icon.getAttribute("src")!==item.iconUrl){icon.setAttribute("src",item.iconUrl||"");icon.src=item.iconUrl||"";}
   learn.hidden=item.free;learn.disabled=!mayLearn(item);learn.textContent=pending?"Applying…":t.free&&known&&item.ranks===1?"Remove talent":full(item)?"Learned":needs.length||!branchAllowed(item)?"Locked":known?"Upgrade · 1 point":t.free?"Learn":"Learn · 1 point";
   remove.hidden=!t.free||item.free||item.ranks===1;remove.disabled=!mayEdit(item)||!known;
   if(missing&&!error.textContent)error.textContent="Upload the talent images to /rpg/images/ using SD Files.";
   error.hidden=!error.textContent;
  }
  function paint(){
   if(!state)return;const t=state.combat.talents;
   title.textContent=overview.hidden?window.rpgUi.heroName(t.actor)+" · Talents":"Talents";mode.textContent=overview.hidden?(t.free?"Sandbox":t.testBuild?"Test build":"Character")+" · Level "+t.level:window.rpgUi.heroName(t.actor);
   points.textContent=`${t.points} talent point${t.points===1?"":"s"}`;points.classList.toggle("has-points",t.points>0);
   for(const card of cards){const spent=t.nodes.filter(n=>n.branch===card.key).reduce((sum,n)=>sum+rankOf(n)*n.cost,0);card.points.textContent=`${spent} point${spent===1?"":"s"}`;}
   for(const item of entries){const value=elements.get(item.key),stateName=nodeState(item);value.g.setAttribute("data-state",stateName);value.g.setAttribute("aria-pressed",String(selected===item.key));value.g.setAttribute("aria-label",`${item.name} · ${item.skill?"Active skill":"Passive upgrade"} · ${rankOf(item)}/${item.ranks||1} · ${stateName}`);value.g.classList.toggle("selected",selected===item.key);value.rankText.textContent=item.free?"":`${rankOf(item)}/${item.ranks||1}`;}
   for(const {line,item} of lines)line.setAttribute("data-state",nodeState(item));paintDetail();
  }
  learn.addEventListener("click",async()=>{const item=byKey.get(selected);if(!item||!mayLearn(item))return;pending=true;error.textContent="";paint();
   try{await (state.combat.talents.free&&learned(item)&&item.ranks===1?options.unlearn:options.learn)(state.combat.talents.actor,item.id);}catch(e){error.textContent=e.message||"The board could not learn this talent.";}
   finally{pending=false;paint();}
  });
  remove.addEventListener("click",async()=>{const item=byKey.get(selected);if(!item||!state.combat.talents.free||!learned(item)||!mayEdit(item))return;pending=true;error.textContent="";paint();try{await options.unlearn(state.combat.talents.actor,item.id);}catch(e){error.textContent=e.message||"The board could not remove this point.";}finally{pending=false;paint();}});
  function gestureStart(tapKey=null){const values=[...pointers.values()];if(!values.length){gesture=null;return;}const middle=values.length>1?{x:(values[0].x+values[1].x)/2,y:(values[0].y+values[1].y)/2}:values[0];gesture={...middle,camera:{...camera},distance:values.length>1?Math.hypot(values[1].x-values[0].x,values[1].y-values[0].y):0,moved:false,tapKey:values.length===1?tapKey:null};}
  canvas.addEventListener("pointerdown",e=>{if(e.button!==undefined&&e.button!==0)return;const target=e.target.closest?.("[data-talent-key]");pointers.set(e.pointerId,{x:e.clientX,y:e.clientY});canvas.setPointerCapture?.(e.pointerId);gestureStart(target?.getAttribute("data-talent-key")||null);});
  canvas.addEventListener("pointermove",e=>{if(!pointers.has(e.pointerId)||!gesture)return;pointers.set(e.pointerId,{x:e.clientX,y:e.clientY});const values=[...pointers.values()],middle=values.length>1?{x:(values[0].x+values[1].x)/2,y:(values[0].y+values[1].y)/2}:values[0];const dx=middle.x-gesture.x,dy=middle.y-gesture.y;
   if(Math.hypot(dx,dy)>6)gesture.moved=true;
   if(gesture.distance&&values.length>1){camera.zoom=Math.max(.12,Math.min(1.8,gesture.camera.zoom*Math.hypot(values[1].x-values[0].x,values[1].y-values[0].y)/gesture.distance));gesture.moved=true;}
   camera.x=gesture.camera.x-dx/camera.zoom;camera.y=gesture.camera.y-dy/camera.zoom;applyCamera();if(gesture.moved)e.preventDefault();
  });
  function pointerEnd(e){if(gesture?.moved)skipClickUntil=Date.now()+250;else if(e.type!=="pointercancel"&&gesture?.tapKey&&pointers.size===1){selected=gesture.tapKey;detailOpen=true;detailCopy.scrollTop=0;paint();}pointers.delete(e.pointerId);gestureStart();}
  canvas.addEventListener("pointerup",pointerEnd);canvas.addEventListener("pointercancel",pointerEnd);
  canvas.addEventListener("wheel",e=>{e.preventDefault();zoom(e.deltaY<0?1.12:1/1.12);},{passive:false});
  window.addEventListener("resize",focusAll);
  function buildOverview(branches){
   const definitions=new Map(branches.map(b=>[b.key,b])),metadata=ARCHETYPES.map(a=>({key:a[0],name:a[1],color:a[2],crop:a.slice(3)}));
   if(!definitions.has(branchKey)){branchKey=branches[0].key;selected=branchKey;stamp="";showOverview();}
   archetype.replaceChildren();for(const b of branches){const option=html("option",b.name);option.value=b.key;archetype.append(option);}archetype.value=branchKey;
   for(const b of branches)if(!metadata.some(a=>a.key===b.key))metadata.push({...b,color:"#bc915c"});
   archetypeCards.replaceChildren();cards=[];
   for(const a of metadata){
    const b=definitions.get(a.key),card=html("button",undefined,"secondary talent-archetype-card");card.type="button";card.id="talent-archetype-"+a.key;card.disabled=!b;card.style.setProperty("--archetype-color",a.color);
    let art;
    if(a.crop){const [x,y,w,h]=a.crop;art=html("span",undefined,"talent-archetype-art");art.setAttribute("aria-hidden","true");art.style.setProperty("background-size",`${1448/w*100}% ${1086/h*100}%`);art.style.setProperty("background-position",`${x/(1448-w)*100}% ${y/(1086-h)*100}%`);}
    else {art=html("img",undefined,"talent-archetype-art");art.src="/assets/"+b.icon;art.alt="";}
    const count=html("span",undefined,"talent-archetype-invested");count.id=card.id+"-points";
    card.append(art,html("strong",a.name,"talent-archetype-name"),count);
    if(b)card.addEventListener("click",()=>{archetype.value=b.key;selectBranch(b.key);});
    else card.title="This archetype has no talents in the current catalogue.";
    cards.push({key:a.key,points:count});archetypeCards.append(card);
   }
  }
  return {root,open:showOverview,render(next,online,busy){state=next;connected=online;blocked=busy;const key=next.session.boot+"/"+next.session.heroes.find(h=>h.id===next.combat.talents.actor)?.characterId;if(key!==context){context=key;stamp="";selected=next.combat.talents.branches[0].key;branchKey=selected;detailOpen=false;error.textContent="";missing=false;
   archetype.value=branchKey;showOverview();}const nextArchetypes=JSON.stringify(next.combat.talents.branches);if(nextArchetypes!==archetypeStamp){archetypeStamp=nextArchetypes;buildOverview(next.combat.talents.branches);}graph();paint();},fit:focusAll};
 }
 window.rpgTalents={create};
}());

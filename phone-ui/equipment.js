(function () {
  "use strict";
  const NS="http://www.w3.org/2000/svg",symbols={"head":"M14 46V27a18 18 0 0 1 36 0v19l-13 9V35H27v20z M32 9v20 M17 29l10 4 M47 29l-10 4","shoulders":"M29 19 17 12 6 24 4 41l18 7 8-16 M35 19l12-7 11 12 2 17-18 7-8-16 M13 24l9 5 M51 24l-9 5","chest":"M23 10 11 15 4 29l13 7 3-9v28h24V27l3 9 13-7-7-14-12-5 M24 10q8 11 16 0","wrists":"M9 15h17l3 33H6z M38 15h17l3 33H35z M8 23h19 M7 39h21 M37 23h19 M36 39h21","hands":"M17 53 9 38 7 24q4-6 7 0l3 7V14q4-6 7 0v14-17q4-5 7 0v17-13q4-5 7 0v15-8q5-5 7 1v18l-7 12z","waist":"M7 25q25-13 50 0v15q-25-10-50 0z M25 22h15v19H25z M30 27h6v9h-6z","legs":"M15 8h34l-2 46H34l-2-29-2 29H17z M15 16h34 M32 16v9","feet":"M9 15h15v20l8 6v11H5V39z M39 15h15v20l6 6v11H35V39z M5 45h27 M35 45h25","neck":"M10 8q2 25 22 32Q52 33 54 8 M32 40l-9 10 9 10 9-10z","back":"M24 9q8-5 16 0l12 46q-20-10-40 0z M24 10l8 10 8-10 M32 21v29","ring-1":"M15 34a17 17 0 1 0 34 0 17 17 0 1 0-34 0 M22 34a10 10 0 1 0 20 0 10 10 0 1 0-20 0 M24 17l8-9 8 9","ring-2":"M15 34a17 17 0 1 0 34 0 17 17 0 1 0-34 0 M22 34a10 10 0 1 0 20 0 10 10 0 1 0-20 0 M24 17l8-9 8 9","main-hand":"M10 53 46 8l8 6-37 45z M16 45l7 6 M21 39l7 6","off-hand":"M11 13 32 7l21 6v22q-5 15-21 23Q16 50 11 35z M32 12v39 M17 28h30"};
  const positions={head:[0,.09],shoulders:[-.28,.21],neck:[.29,.115],back:[.64,.21],chest:[0,.27],wrists:[.64,.44],hands:[-.64,.44],waist:[0,.47],"main-hand":[-.28,.54],"off-hand":[.28,.54],"ring-1":[-.64,.70],"ring-2":[.64,.70],legs:[0,.71],feet:[0,.91]};
  const order=["head","shoulders","neck","back","chest","wrists","hands","waist","main-hand","off-hand","ring-1","ring-2","legs","feet"];
  const anchors={shoulders:[-.16,.22],neck:[0,.16],back:[.13,.25],wrists:[.28,.47],hands:[-.28,.47],"ring-1":[-.26,.55],"ring-2":[.26,.55]};
  function node(tag,text,cls){const e=document.createElement(tag);if(text!==undefined)e.textContent=text;if(cls)e.className=cls;return e;}
  function drawing(path,cls){const e=document.createElementNS(NS,"svg"),p=document.createElementNS(NS,"path");e.setAttribute("viewBox","0 0 64 64");e.setAttribute("aria-hidden","true");if(cls)e.setAttribute("class",cls);p.setAttribute("d",path);e.append(p);return e;}
  function picture(name,cls){const i=node("img",undefined,cls);i.alt="";i.draggable=false;if(name)i.src="/rpg/images/"+name;return i;}
  function statSymbol(id){const e=document.createElementNS(NS,"svg"),use=document.createElementNS(NS,"use");e.setAttribute("viewBox","0 0 24 24");e.setAttribute("aria-hidden","true");use.setAttribute("href","#"+id);e.append(use);return e;}
  function create(options){
    const root=node("section",undefined,"equipment-view");root.id="equipment-view";
    const body=node("div",undefined,"equipment-body"),worn=node("section",undefined,"equipment-worn"),locations=node("div",undefined,"equipment-locations"),bagPanel=node("section",undefined,"equipment-bag");
    worn.setAttribute("aria-label","Equipment on a neutral body guide");bagPanel.setAttribute("aria-label","Bag and current defenses");locations.id="equipment-slots";
    const figure=picture("equipment-figure-02.webp","equipment-figure"),guides=document.createElementNS(NS,"svg"),guidePaths={};figure.id="equipment-figure";figure.setAttribute("aria-hidden","true");guides.setAttribute("class","equipment-guides");guides.setAttribute("aria-hidden","true");
    for(const key of Object.keys(anchors)){const p=document.createElementNS(NS,"path");guides.append(p);guidePaths[key]=p;}
    worn.append(node("span","Equipment","equipment-section-label"),figure,guides,locations);
    const header=node("header",undefined,"equipment-bag-heading"),capacity=node("span",undefined,"equipment-capacity"),stats=node("div",undefined,"equipment-totals"),bag=node("div",undefined,"inventory-grid equipment-bag-grid"),gold=node("div",undefined,"inventory-gold equipment-gold"),goldText=node("span"),hint=node("p",undefined,"equipment-hint"),error=node("p",undefined,"equipment-error");
    const instructionHost=node("div",undefined,"equipment-instruction-host");instructionHost.hidden=true;
    bag.id="inventory-slots";bag.setAttribute("aria-label","Ten bag slots");capacity.id="inventory-capacity";gold.id="inventory-gold";error.id="equipment-error";error.setAttribute("role","status");error.hidden=true;
    header.append(node("h2","Bag"),capacity);gold.append(picture("loot-pouch-02.webp"),goldText);
    const totals={};
    for(const [key,label,icon] of [["damage","Weapon Damage","i-stick"],["armor","Armor","i-result"],["ward","Ward","i-talents"]]){
      const s=node("div",undefined,"equipment-stat"),value=node("strong"),copy=node("div");value.id="equipment-"+key;totals[key]=value;copy.append(value,node("span",label));s.append(statSymbol(icon),copy);stats.append(s);
    }
    bagPanel.append(header,stats,bag,gold,hint,instructionHost,error);body.append(worn,bagPanel);root.append(body);
    const detail=node("section",undefined,"equipment-detail item-quality"),detailHead=node("header"),detailIcon=picture(),detailTitle=node("h3"),close=node("button","Close","equipment-close"),type=node("p",undefined,"equipment-item-type"),itemStats=node("strong"),copy=node("p"),detailHint=node("p",undefined,"equipment-detail-hint");
    detail.id="equipment-detail";detail.hidden=true;detail.setAttribute("aria-label","Selected item");close.type="button";close.id="equipment-detail-close";close.setAttribute("aria-label","Close item details");detailHead.append(detailIcon,detailTitle,close);const discard=node("button","Discard","equipment-discard secondary");discard.type="button";discard.id="equipment-discard";discard.hidden=true;
    const actions=node("div",undefined,"equipment-item-actions"),drink=node("button","Drink · 1 AP","primary");drink.type="button";drink.id="equipment-drink";drink.hidden=true;actions.append(drink,discard);
    detail.append(detailHead,type,itemStats,copy,detailHint,actions);
    const ghost=node("div",undefined,"equipment-ghost"),ghostImage=picture(),live=node("div",undefined,"equipment-live");ghost.hidden=true;ghost.setAttribute("aria-hidden","true");ghost.append(ghostImage);live.setAttribute("role","status");live.setAttribute("aria-live","polite");root.append(detail,ghost,live);
    const cells=[];
    let state=null,online=false,busy=false,pending=false,selected=null,context="",stamp="",drag=null,keySource=null,skipClick=0;
    function cell(key,index,fromBag){
      const b=node("button",undefined,"equipment-cell item-quality"+(fromBag?" inventory-slot":"")),well=node("span",undefined,"equipment-well"),image=picture("","equipment-item"),rim=picture("inventory-frame-02.webp","equipment-rim"),fallback=node("span",undefined,"equipment-item-fallback");
      b.type="button";b.draggable=false;b.id=fromBag?"inventory-slot-"+index:"equipment-slot-"+key;
      b.dataset.kind=fromBag?"bag":"gear";b.dataset.key=String(fromBag?index:key);
      if(fromBag)b.dataset.bagSlot=String(index);else b.dataset.equipmentSlot=key;
      const symbol=fromBag?null:drawing(symbols[key],"equipment-empty-symbol"),label=fromBag?null:node("span",undefined,"equipment-slot-label");
      b.append(well);if(symbol)b.append(symbol);b.append(image,fallback,rim);if(label)b.append(label);
      const tint=node("span",undefined,"equipment-quality-rim"),count=node("span",undefined,"equipment-count");count.id=b.id+"-count";count.hidden=true;b.append(tint,count);const c={b,key,index,fromBag,image,symbol,label,fallback,tint,count};cells.push(c);
      image.addEventListener("error",()=>{b.classList.toggle("image-missing",true);image.hidden=true;fallback.hidden=false;});
      // Click also supports keyboard activation and older assistive technology.
      b.addEventListener("click",()=>{if(Date.now()>=skipClick)inspect(c);});
      b.addEventListener("keydown",e=>{
        if(e.key==="Escape"){finishDrag();selected=null;detail.hidden=true;e.preventDefault();return;}
        if((e.key===" "||e.key==="Enter")&&keySource){const d=keySource;finishDrag();transfer(d,c);skipClick=Date.now()+350;e.preventDefault();return;}
        if(e.key===" "&&read(c)&&mayChange(c)){finishDrag();keySource=capture(c);detail.hidden=true;highlight(c,null);live.textContent=item(read(c)).name+" picked up. Choose a slot, then press Enter.";e.preventDefault();}
      });
      return c;
    }
    for(const key of order)locations.append(cell(key,0,false).b);
    for(let i=0;i<10;++i)bag.append(cell("",i,true).b);
    function gear(){return state?.combat.equipment;}
    function item(id){return gear()?.items.find(i=>i.id===id)||null;}
    function read(c){return !c||!state?null:c.fromBag?state.combat.inventory.slots[c.index]:gear().slots.find(s=>s.key===c.key)?.item;}
    function quantity(c){return !read(c)?0:c.fromBag?state.combat.inventory.quantities?.[c.index]||1:1;}
    function labelFor(c){return c.fromBag?"Bag slot "+(c.index+1):gear()?.slots.find(s=>s.key===c.key)?.name||c.key;}
    function handItem(value){return !!value&&["main-hand","off-hand"].includes(value.slot);}
    function mayChange(c=null){const e=gear(),h=state?.session.heroes.find(h=>h.id===e?.actor);return !!(online&&!busy&&!pending&&h?.controller===state.session.me&&(e?.canChange||e?.canChangeWeapons&&(!c||handItem(item(read(c))))));}
    function mayDrink(){const e=gear(),h=state?.session.heroes.find(h=>h.id===e?.actor);return !!(online&&!busy&&!pending&&e?.canDrink&&h?.controller===state.session.me);}
    function fits(value,key){return value.slot===key||["ring-1","ring-2"].includes(value.slot)&&["ring-1","ring-2"].includes(key);}
    function canDrop(from,to){
      if(!from||!to||!mayChange(from)||from===to)return false;
      const a=item(read(from)),b=item(read(to));if(!a||!to.fromBag&&!fits(a,to.key)||!from.fromBag&&b&&!fits(b,from.key))return false;
      if(!gear().canChange&&(!handItem(a)||b&&!handItem(b)||!from.fromBag&&!["main-hand","off-hand"].includes(from.key)||!to.fromBag&&!["main-hand","off-hand"].includes(to.key)))return false;
      if(from.fromBag&&to.fromBag&&a.heal&&a.id===b?.id)return quantity(from)+quantity(to)<=65535;
      const after=key=>!from.fromBag&&from.key===key?b:!to.fromBag&&to.key===key?a:item(gear().slots.find(s=>s.key===key)?.item);
      return !(after("main-hand")?.twoHanded&&after("off-hand"));
    }
    function token(){const e=gear();return e?[context,e.actor,e.sequence,state.combat.revision].join("/"):"";}
    function capture(from){return {from,item:read(from),token:token(),revision:state.combat.revision,context};}
    function current(d){return d.token===token()&&d.item===read(d.from)&&mayChange(d.from);}
    function endpoint(c){return c.fromBag?c.index:gear().slots.findIndex(s=>s.key===c.key);}
    async function transfer(d,to){
      if(!current(d)||!canDrop(d.from,to))return;
      const values={actor:gear().actor,from:endpoint(d.from),fromBag:d.from.fromBag?1:0,to:endpoint(to),toBag:to.fromBag?1:0,revision:d.revision};
      const name=item(d.item).name,target=labelFor(to);selected=null;detail.hidden=true;pending=true;error.textContent="";paintStatus();
      try{await options.action("item-move",values);if(d.context===context)live.textContent=name+" moved to "+target+".";}
      catch(err){if(d.context===context)error.textContent=err.message||"The board could not move this item.";}
      finally{pending=false;paintStatus();paintDetail();}
    }
    function selection(element){for(let e=element;e&&e!==root;e=e.parentElement){const found=cells.find(c=>c.b===e);if(found)return found;}return null;}
    function targetAt(x,y){return selection(document.elementFromPoint(x,y));}
    function highlight(from,over){for(const c of cells){c.b.dataset.drop=canDrop(from,c)?c===over?"over":"valid":"";c.b.classList.toggle("drag-source",c===from);}}
    function finishDrag(){
      const previous=drag;drag=null;keySource=null;ghost.hidden=true;root.classList.toggle("dragging",false);
      for(const c of cells){c.b.dataset.drop="";c.b.classList.toggle("drag-source",false);}
      if(previous?.capture)try{previous.capture.releasePointerCapture(previous.pointer);}catch(_){}
    }
    function inspect(c){selected=c;error.textContent="";paintStatus();paintDetail();}
    function paintDetail(){
      detail.hidden=!selected;if(!selected||!state)return;const value=item(read(selected));
      detailTitle.textContent=value?.name||labelFor(selected);detail.dataset.quality=value?.rarity||"common";
      type.textContent=value?(value.rarity&&value.rarity!=="junk"?value.rarity[0].toUpperCase()+value.rarity.slice(1)+" · ":"")+value.type:"Empty slot";
      itemStats.textContent=value?value.heal?"Restores "+value.heal+" HP · "+quantity(selected)+" remaining":[["Weapon Damage",value.damage],["Armor",value.armor],["Ward",value.ward]].filter(v=>v[1]).map(v=>v[0]+" "+v[1]).join(" · ")|| (value.value?"Value "+value.value+" gold":""):"";copy.textContent=value?.description||"";
      const hero=state.combat.units.find(u=>u.id===gear().actor);
      detailHint.textContent=value?.heal?hero?.hp===hero?.maxHp?"HP is already full.":mayDrink()?"Drink on your turn. Uses 1 AP.":"Drink when your hero is ready on your turn.":!mayChange()?"Change equipment after combat.":value?value.slot===null?"Drag to rearrange, or discard.":"Drag this item to move it.":"Drop a matching item here.";
      drink.hidden=!value?.heal||!selected.fromBag;drink.disabled=!mayDrink();
      discard.hidden=!value||!selected.fromBag;discard.disabled=!mayChange(selected);
      detailIcon.hidden=!value;if(value&&detailIcon.getAttribute("src")!=="/rpg/images/"+value.icon)detailIcon.src="/rpg/images/"+value.icon;
    }
    function paintStatus(){root.classList.toggle("stale",!online);root.classList.toggle("in-combat",!mayChange());error.hidden=!error.textContent;const tile=state?.combat.units.find(u=>u.id===gear()?.actor)?.tile,drop=state?.combat.lootTiles?.find(v=>v.tile===tile),full=state?.combat.inventory.slots.every(Boolean)&&drop?.items?.length;
      hint.textContent=pending?"Updating…":!online?"Board disconnected.":full?"Bag full · Items remain on this hex.":mayChange()?gear()?.canChange?"Drag an item to equip or store it.":"Drag a weapon to equip or store it. Pause to change clothing.":"Inspect items. Equipment is locked during combat.";}
    close.addEventListener("click",()=>{selected=null;detail.hidden=true;});
    discard.addEventListener("click",async()=>{
      if(!selected?.fromBag||!read(selected)||!mayChange(selected))return;
      const d=capture(selected),value=item(d.item),actor=gear().actor;
      if(!window.confirm("Discard "+(quantity(selected)>1?quantity(selected)+" × ":"")+value.name+"? This item will be lost.")||!current(d))return;
      selected=null;detail.hidden=true;finishDrag();pending=true;error.textContent="";paintStatus();
      try{await options.action("item-discard",{actor,slot:d.from.index,item:d.item,revision:d.revision});}
      catch(err){if(d.context===context)error.textContent=err.message||"The board could not discard this item.";}
      finally{pending=false;paintStatus();paintDetail();}
    });
    drink.addEventListener("click",async()=>{
      if(!selected?.fromBag||!item(read(selected))?.heal||!mayDrink())return;
      const d=capture(selected),actor=gear().actor;
      if(d.token!==token()||d.item!==read(d.from)||!mayDrink())return;
      pending=true;error.textContent="";paintStatus();paintDetail();
      try{await options.action("item-use",{actor,slot:d.from.index,item:d.item,revision:d.revision});}
      catch(err){if(d.context===context)error.textContent=err.message||"The board could not use this potion.";}
      finally{pending=false;paintStatus();paintDetail();}
    });
    root.addEventListener("pointerdown",e=>{
      const from=selection(e.target);if(!from||e.isPrimary===false||e.button!==undefined&&e.button!==0)return;
      finishDrag();drag={...capture(from),x:e.clientX,y:e.clientY,pointer:e.pointerId,capture:from.b,active:false};
      if(from.b.setPointerCapture)try{from.b.setPointerCapture(e.pointerId);}catch(_){}
      e.preventDefault();from.b.focus({preventScroll:true});
    });
    root.addEventListener("pointermove",e=>{
      if(!drag||drag.pointer!==e.pointerId||!drag.item||!mayChange(drag.from))return;
      if(!drag.active&&Math.hypot(e.clientX-drag.x,e.clientY-drag.y)<7)return;
      if(!current(drag)){finishDrag();return;}
      if(!drag.active){drag.active=true;selected=null;detail.hidden=true;ghostImage.src="/rpg/images/"+item(drag.item).icon;ghost.hidden=false;root.classList.toggle("dragging",true);}
      const r=root.getBoundingClientRect();ghost.style.left=e.clientX-r.left+"px";ghost.style.top=e.clientY-r.top+"px";highlight(drag.from,targetAt(e.clientX,e.clientY));e.preventDefault();
    });
    root.addEventListener("pointerup",e=>{
      if(!drag||drag.pointer!==e.pointerId)return;const d=drag,to=d.active?targetAt(e.clientX,e.clientY):null;finishDrag();skipClick=Date.now()+350;
      if(d.active)return transfer(d,to);inspect(d.from);
    });
    root.addEventListener("pointercancel",finishDrag);root.addEventListener("lostpointercapture",e=>{if(drag?.pointer===e.pointerId)finishDrag();});
    root.addEventListener("dragstart",e=>e.preventDefault());
    root.addEventListener("keydown",e=>{if(e.key==="Escape"){finishDrag();selected=null;detail.hidden=true;}});
    function layout(){
      if(root.isConnected===false||!worn.clientWidth||!worn.clientHeight)return;
      const w=worn.clientWidth,h=worn.clientHeight,padding=parseFloat(window.getComputedStyle(bagPanel).paddingLeft)*2,bagWidth=bagPanel.clientWidth-padding;
      const size=Math.max(44,Math.min(60,Math.floor(h*.177),Math.floor((bagWidth-20)/5))),figureWidth=h*2/3;
      root.style.setProperty("--gear-size",size+"px");
      for(const c of cells)if(!c.fromBag){const p=positions[c.key];c.b.style.left=Math.max(size/2+5,Math.min(w-size/2-5,w/2+p[0]*figureWidth))+"px";c.b.style.top=Math.max(size/2+2,Math.min(h-size/2-2,p[1]*h))+"px";}
      for(const [key,p] of Object.entries(anchors)){
        const c=cells.find(c=>!c.fromBag&&c.key===key),x=parseFloat(c.b.style.left),y=parseFloat(c.b.style.top),endX=w/2+p[0]*figureWidth,endY=p[1]*h,dx=endX-x,dy=endY-y,len=Math.hypot(dx,dy),inset=Math.min(len,size*.48);
        guidePaths[key].setAttribute("d",`M${x+(len?dx/len*inset:0)} ${y+(len?dy/len*inset:0)}L${endX} ${endY}`);
      }
      root.style.setProperty("--equipment-detail-bottom",instructionHost.hidden?"10px":instructionHost.offsetHeight+12+"px");
    }
    if(window.ResizeObserver){const observer=new window.ResizeObserver(layout);observer.observe(worn);observer.observe(bagPanel);observer.observe(instructionHost);}
    window.addEventListener("resize",layout);
    return {root,instructionHost,setInstruction(visible){
      instructionHost.hidden=!visible;root.classList.toggle("has-physical-task",visible);
      if(gold.parentElement!==(visible?header:bagPanel)){if(visible)header.append(gold);else bagPanel.append(gold,hint,instructionHost,error);}
      layout();
    },render(next,connected,blocked){
      state=next;online=connected;busy=blocked;const e=gear(),bagState=state.combat.inventory,key=state.session.boot+"/"+state.session.generation+"/"+e.character;
      if(key!==context){context=key;selected=null;stamp="";error.textContent="";finishDrag();}
      if((drag&&!current(drag))||(keySource&&!current(keySource))||root.isConnected===false)finishDrag();
      const signature=JSON.stringify([e,bagState,state.combat.dungeon?.food,state.combat.dungeon?.rope]);
      if(signature!==stamp){stamp=signature;totals.damage.textContent=e.weaponDamage;totals.armor.textContent=e.armor;totals.ward.textContent=e.ward??state.combat.units.find(u=>u.id===e.actor).ward;capacity.textContent=bagState.slots.filter(Boolean).length+" / 10";goldText.textContent="Gold "+bagState.gold+(state.combat.dungeon?" · Food "+(state.combat.dungeon.food||0)+" / "+(state.combat.dungeon.foodGoal||10)+(state.combat.dungeon.rope?" · Rope 1":""):"");
        for(const c of cells){const value=item(read(c)),label=labelFor(c),amount=quantity(c);c.count.textContent=amount>1?String(amount):"";c.count.hidden=amount<=1;c.b.dataset.quality=value?.rarity||"";c.tint.hidden=!value;c.b.classList.toggle("occupied",!!value);c.b.setAttribute("aria-label",label+": "+(value?value.name+(amount>1?" × "+amount:""):"empty"));c.b.setAttribute("aria-description",value?"Drag to move. Tap for details. Space picks up for keyboard movement.":"Equipment destination");if(c.label)c.label.textContent=label;if(c.symbol)c.symbol.setAttribute("visibility",value?"hidden":"visible");
          c.image.hidden=!value;c.fallback.hidden=true;c.fallback.textContent=value?value.name.split(" ").map(w=>w[0]).join(""):"";
          const url=value?"/rpg/images/"+value.icon:"";if(value&&c.image.getAttribute("src")!==url){c.image.src=url;c.b.classList.toggle("image-missing",false);}else if(c.b.classList.contains("image-missing")){c.image.hidden=true;c.fallback.hidden=!value;}
        }
      }
      paintStatus();paintDetail();layout();
    },cancel:finishDrag};
  }
  window.rpgEquipment={create};
}());

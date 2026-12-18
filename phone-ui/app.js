(function () {
  "use strict";
  const $=id=>document.getElementById(id),ui=window.rpgUi,board=window.rpgBoard;
  document.body.append($("modal-backdrop"));
  let state=null,online=false,pending=false,screen="home",target=0,armed=false,menu=false;
  let boot="",generation=0,noticeText="",noticeTimer=null,orderStamp="",heroStamp="",tooltipTimer=null,held=false;
  function element(tag,text,cls){const n=document.createElement(tag);if(cls)n.className=cls;if(text!==undefined)n.textContent=text;return n;}
  function portrait(hero){const image=ui.heroImage(hero.id);if(image){const n=element("img");n.src=image;n.alt="";return n;}return element("span",ui.heroName(hero.id)[0],"small-token");}
  function busy(){return pending||window.rpgSandbox?.busy()||window.rpgSession.busy()||window.rpgCombat.busy()||!!(state&&state.sd&&state.sd.busy);}
  function canAct(){return online&&!busy()&&!menu&&screen==="game"&&window.rpgCombat.canAct();}
  function hideTooltip(){clearTimeout(tooltipTimer);$("skill-tooltip").hidden=true;}
  function setScreen(next){screen=next;armed=false;target=0;hideTooltip();render();}
  function notice(text){noticeText=text||"";clearTimeout(noticeTimer);noticeTimer=setTimeout(()=>{noticeText="";render();},5000);render();}
  async function run(work){if(pending||!online)return false;pending=true;render();
    try {await work();return true;}catch(error){notice(error.message||"The board rejected this action.");board.refresh();return false;}
    finally {pending=false;render();}}
  const pregame=window.rpgPregame.create({screen:setScreen,current:()=>screen,state:()=>state,run,render});
  function prompt(){
    if(!online)return "No current connection to the board. Actions are unavailable.";
    if(!state)return "Connecting…";
    const c=state.combat;
    if(c.block==="sensors")return "Wait for current board measurements.";
    if(c.block==="restore")return "Restore the last valid positions and facing. Follow the board LEDs.";
    if(c.block==="remove")return "Remove the indicated defeated or unlinked piece. Follow the board LEDs.";
    if(c.pending){const p=c.pending,e=c.enemies.find(e=>e.id===p.actor);return `${p.kind==="turn"?"Turn":"Move"} ${e?e.label:"the indicated piece"}${p.kind==="move"?" to":" on"} T${p.tile} · face ${board.facingName(p.facing)}. Follow the board LEDs.`;}
    if(c.block==="moving")return "Place the lifted piece on a highlighted hex. The sensors confirm the move.";
    if(noticeText)return noticeText;
    if(screen==="setup")return "Link recognized pieces before entering. The board confirms their position and facing.";
    if(c.phase==="won")return c.minions?(c.minions.stage==="rest"?"Rest · Full HP. Choose talents, loot, then start the next wave.":c.minions.stage==="complete"?"Run complete · "+c.inventory.gold+" gold looted.":"Remove the defeated minion and follow the next placement signal."):"Room cleared. All enemies are defeated.";
    if(c.phase==="lost")return "Your party is down.";
    const active=c.units.find(u=>u.id===c.active),view=sHero(ui.inspectedHero());
    if(!active)return "Waiting for the next turn.";
    if(active.kind==="enemy")return "Enemy turn. Follow any movement or facing request on the board.";
    if(active.controller!==state.session.me)return `Waiting for Player ${active.controller}. You can inspect your own heroes.`;
    if(!view||view.id!==active.id)return "Viewing another hero. Select your active hero to act.";
    return armed?"Attack selected. Tap an enemy in reach; move and turn on the physical board.":"Move and turn on the physical board. Select Attack to choose an enemy.";
  }
  let volumeTimer=null,volumePending=false,volumeDirty=false,volumeEpoch=0,volumeBoot="",volumeAck=null;
  function quickSetup(){return !!(state?.quickTrial?.enabled&&state.combat.phase==="setup");}
  function renderVolume(){
    if(state&&volumeBoot!==state.session.boot){volumeBoot=state.session.boot;volumeDirty=false;volumeAck=null;++volumeEpoch;clearTimeout(volumeTimer);}
    const remote=state?.audio?.volumes;
    const levels=volumeAck&&remote&&remote.version<volumeAck.version?volumeAck:remote;
    const enabled=!!(online&&(state?.session.me||quickSetup())&&levels);
    $("menu-volume").disabled=!online;
    for(const kind of ["ambience","effects"]){
      const input=$("volume-"+kind);input.disabled=!enabled;
      if(levels&&!volumeDirty&&!volumePending)input.value=String(levels[kind]);
      $("volume-"+kind+"-value").textContent=input.value+"%";
      input.setAttribute("aria-valuetext",input.value==="0"?"Muted":input.value+" percent");
    }
    $("volume-status").textContent=!online?"Board disconnected.":!state?.session.me&&!quickSetup()?"Start or join a game to change board volume.":state?.combat.phase==="playing"&&state.combat.scenario==="brakk-trial-01"&&!state.audio.ambienceReady?"Ambience file missing or unsupported. Upload dungeon_ambience_01.wav to /rpg/audio/.":"0% mutes that layer. Ambience keeps its place while muted.";
  }
  async function sendVolume(){
    clearTimeout(volumeTimer);if(volumePending||!volumeDirty||!online||(!state?.session.me&&!quickSetup()))return;
    const levels=volumeAck&&volumeAck.version>state.audio.volumes.version?volumeAck:state.audio.volumes;
    const draft={ambience:Number($("volume-ambience").value),effects:Number($("volume-effects").value)},epoch=volumeEpoch,boot=state.session.boot;
    volumePending=true;
    try{
      const reply=await board.request("/api/audio/volume",{method:"POST",body:new URLSearchParams({boot,version:levels.version,...draft})});
      if(state.session.boot===boot){volumeAck=reply;if(epoch===volumeEpoch)volumeDirty=false;await board.refresh();}
    }catch(error){volumeDirty=false;volumeAck=null;notice(error.message||"Could not change board volume.");board.refresh();}
    finally{volumePending=false;renderVolume();if(volumeDirty)sendVolume();}
  }
  for(const kind of ["ambience","effects"]){
    const input=$("volume-"+kind);
    input.addEventListener("input",()=>{volumeDirty=true;++volumeEpoch;renderVolume();clearTimeout(volumeTimer);volumeTimer=setTimeout(sendVolume,120);});
    input.addEventListener("change",()=>{volumeDirty=true;++volumeEpoch;sendVolume();});
  }
  function sHero(id){return state&&state.session.heroes.find(h=>h.id===id);}
  function renderOrder(){const c=state.combat,s=state.session;
    const brakk=c.scenario==="brakk-trial-01"&&c.skills?.enabled;
    const passive=new Set(state.sandbox?.active?state.sandbox.dummies.filter(d=>!d.active).map(d=>d.actor):[]);
    const signature=JSON.stringify([brakk,c.order,[...passive],c.brakk?.practice,c.active,c.units.map(u=>[u.id,u.hp,u.maxHp]),c.enemies.map(e=>[e.id,e.name]),s.heroes.map(h=>[h.id,h.characterId]),ui.inspectedHero()]);
    if(signature===orderStamp)return;orderStamp=signature;
    const nodes=[],living=c.order.filter(id=>c.units.some(u=>u.id===id&&u.hp&&!(brakk&&c.brakk.practice&&u.kind==="enemy"))),scheduled=living.filter(id=>!passive.has(id)),at=scheduled.indexOf(c.active);
    const turns=brakk&&at>=0?scheduled.slice(at).concat(scheduled.slice(0,at)):scheduled,order=turns.concat(living.filter(id=>passive.has(id)));
    for(const [index,id] of order.entries()){const unit=c.units.find(u=>u.id===id);if(!unit||!unit.hp)continue;
      const enemy=c.enemies.find(e=>e.id===id),h=sHero(id),b=element("button",undefined,"order-unit"+(id===c.active?" current":"")+(id===ui.inspectedHero()?" viewing":""));b.type="button";
      const label=(enemy?enemy.label+" · "+enemy.name:ui.heroName(id))+(passive.has(id)?" · passive dummy":"");b.title=`${label} · initiative ${unit.roll}`;b.dataset.actor=String(id);b.setAttribute("aria-label",label+(id===c.active?" · active turn":""));b.setAttribute("aria-current",String(id===c.active));
      if(brakk){
        const fallback=element("span",h?ui.heroName(id)[0]:enemy.label,"small-token"),source=ui.unitImage(id);
        if(source){const image=element("img");image.src=source;image.alt="";fallback.hidden=true;image.addEventListener("error",()=>{image.hidden=true;fallback.hidden=false;});b.append(image);}
        b.append(fallback);if(index<2&&index<turns.length&&at>=0)b.append(element("span",index===0?"NOW":"NEXT","order-position"));
        b.setAttribute("aria-label",label+` · ${unit.hp} / ${unit.maxHp} HP`+(id===c.active?" · active turn":""));
      }else b.append(h?portrait(h):element("span",enemy?enemy.label:"?","small-token"));
      b.addEventListener("click",()=>{
        if(h){if(brakk&&["timing","breach"].includes(state.combat.skills.phase)&&h.id!==state.combat.skills.actor){notice("Finish the active timing skill first.");return;}
          if(!ui.inspect(h.id)){notice(`This hero belongs to Player ${h.controller}.`);return;}target=0;armed=false;
        }else{target=id;if(brakk)window.rpgTrialPanel.inspectEnemy(id);}render();
      });nodes.push(b);
    }
    $("turn-order").replaceChildren(...nodes);
  }
  function renderHeroes(){const heroes=state.session.heroes.filter(h=>h.controller===state.session.me),current=ui.inspectedHero();
    const stamp=JSON.stringify([heroes.map(h=>[h.id,h.characterId]),current]);if(stamp===heroStamp)return;heroStamp=stamp;
    const nodes=heroes.map(h=>{const b=element("button",ui.heroName(h.id),"secondary");b.type="button";b.dataset.hero=String(h.id);b.setAttribute("aria-pressed",String(current===h.id));b.addEventListener("click",()=>{ui.inspect(h.id);armed=false;target=0;render();});return b;});
    $("own-heroes").replaceChildren(...nodes);$("own-heroes").hidden=heroes.length<2;
  }
  function renderGame(){const c=state.combat;
    $("phase").textContent=c.phase==="won"?"Victory":c.phase==="lost"?"Defeat":"Combat";
    $("round").textContent=c.phase==="playing"?(c.scenario==="brakk-trial-01"?`Round ${c.round}`:`Round ${c.round} · ${c.ap} AP`):c.phase==="won"?(c.minions?.stage==="rest"?"Rest · Full HP":c.minions?.stage==="complete"?"Run complete":"Enemy defeated"):"Party defeated";
    renderOrder();renderHeroes();
    if(c.skills?.enabled){
      window.rpgTrialPanel.render(state,online,busy()||menu,noticeText);$("combat-end").disabled=true;return;
    }
    const h=sHero(ui.inspectedHero()),active=c.units.find(u=>u.id===c.active);
    $("hero-ap").textContent=h&&active&&h.id===active.id&&c.phase==="playing"?c.ap+" AP":"";
    $("combat-end").disabled=!canAct();
    const attackReady=canAct()&&!c.attacked;
    $("attack-skill").setAttribute("aria-disabled",String(!attackReady));$("attack-skill").setAttribute("aria-pressed",String(armed));$("attack-skill").classList.toggle("unavailable",!attackReady);
    const enemy=c.enemies.find(e=>e.id===target);$("target-card").hidden=!enemy;
    if(enemy){$("target-name").textContent=enemy.label+" · "+enemy.name;$("target-hp").textContent=enemy.hp.toLocaleString("en-GB")+" / "+enemy.maxHp.toLocaleString("en-GB")+" HP";$("target-health-fill").style.width=(enemy.maxHp?enemy.hp/enemy.maxHp*100:0)+"%";}
  }
  function render(){
    const quick=!!(state&&state.quickTrial&&state.quickTrial.enabled&&state.combat.phase==="setup");
    $("quick-trial").hidden=!quick;$("app").hidden=quick;
    renderVolume();$("modal-backdrop").hidden=!menu;
    if(quick){window.rpgQuickTrial.render(state,online,busy());window.rpgWorldLayer.render(state,online,busy(),menu);return;}
    const pre=["home","players","party","dungeon"].includes(screen),setup=screen==="setup";
    $("app").className="app "+(pre?"mode-flow":setup?"mode-setup":"mode-game");
    $("flow-header").hidden=$("flow-content").hidden=$("flow-footer").hidden=!pre;
    $("board-main").hidden=pre;$("setup-header").hidden=$("setup-panel").hidden=$("setup-footer").hidden=!setup;
    $("game-header").hidden=$("hud").hidden=screen!=="game";
    const boss=screen==="game"&&state&&state.combat.skills?.enabled;
    const brakk=!!(boss&&state.combat.scenario==="brakk-trial-01");
    $("app").classList.toggle("boss-trial",!!boss);$("app").classList.toggle("brakk-ui",brakk);$("app").classList.toggle("dungeon-ui",!!state?.combat.dungeon||!!state?.sandbox?.active);
    $("world-phase").hidden=!state?.combat.dungeon&&!state?.sandbox?.active;$("world-phase").textContent=state?.sandbox?.active?(state.sandbox.stage==="paused"?"PAUSED":"TESTING"):state?.combat.dungeon?(state.combat.dungeon.exploring?"EXPLORING":state.combat.phase==="playing"?"COMBAT":state.combat.phase.toUpperCase()):"";
    $("character-tabs").hidden=!brakk;$("phase").hidden=brakk;$("round").hidden=brakk;
    $("trial-panel").hidden=!boss;$("map-shell").hidden=!!boss;
    if(boss)$("hud").hidden=true;
    if(pre)pregame.renderFlow(screen,state,online,busy());
    else if(state){if(setup)pregame.setup(state,online,busy());else renderGame();}
    $("world-prompt").textContent=prompt();$("world-prompt").classList.toggle("urgent",!!(state&&state.combat.block!=="none")||!!noticeText||!online);
    if(pre&&!window.rpgClient.key())$("flow-status").textContent=window.rpgClient.error();
    if(noticeText&&pre)$("flow-status").textContent=noticeText;
    $("setup-notice").textContent=setup?noticeText:"";$("app-message").textContent=noticeText;
    const host=state&&state.session.me&&state.session.me===state.session.host;
    const test=!!(state?.brakkTrial?.enabled&&state.combat.scenario==="brakk-trial-01"&&state.combat.phase!=="setup");
    $("menu-edit-skills").hidden=!test;$("menu-edit-skills").disabled=busy()||!window.rpgSkillBar.canEdit(state,online);
    $("menu-sandbox").hidden=!state?.sandbox?.active;$("menu-sandbox").disabled=!online||busy();
    $("menu-restart-test").hidden=true;$("menu-restart-test").disabled=!online||busy()||!host||!state?.brakkTrial?.ready;
    const earned=test&&state.combat.brakk.progression;
    $("menu-restart-test").textContent=earned?"Restart Encounter":"Restart Test";
    $("menu-new-test").hidden=!test||!state?.combat.dungeon;$("menu-new-test").disabled=!online||busy()||!host||(!state?.combat.dungeon&&!state?.brakkTrial?.ready);
    $("menu-test-note").hidden=!test;
    $("menu-test-note").textContent=state?.sandbox?.active?"Pause in Sandbox controls to change your build, items, dummy activity or placement.":state?.combat.dungeon?"New Test starts Cart Gate at level 1 with fresh equipment and three potions per hero.":earned?"Restart keeps XP and level. New Test clears growth and starts the minion run at level 1. Place both pieces first. Board power-off clears this trial's progress.":"Restart keeps the selected test profile. New Test starts the minion run at level 1.";
    $("menu-end").disabled=!online||busy()||!host||!state.session.heroCount;
    window.rpgWorldLayer.render(state,online,busy(),menu);
    if(state)window.dispatchEvent(new CustomEvent("rpg:view",{detail:null}));
  }
  function setMenu(open){menu=open;hideTooltip();$("menu-main").hidden=false;$("board-settings").hidden=true;$("audio-settings").hidden=true;$("modal-title").textContent="Menu";render();if(open)$("modal-close").focus();}
  $("flow-next").addEventListener("click",()=>{if(state&&!busy()&&online)pregame.next(state);});
  $("flow-back").addEventListener("click",()=>pregame.back(state));$("setup-back").addEventListener("click",()=>pregame.back(state));
  $("pair-confirm").addEventListener("click",()=>{if(state)pregame.confirm(state);});$("pair-cancel").addEventListener("click",()=>{if(state)pregame.cancel(state);});
  $("enter-dungeon").addEventListener("click",()=>run(async()=>{await window.rpgCombat.action("start");setScreen("game");}));
  $("combat-end").addEventListener("click",()=>{if(canAct())run(()=>window.rpgCombat.action("end-turn",{actor:state.combat.active}));});
  $("attack-skill").addEventListener("click",()=>{if(held){held=false;return;}hideTooltip();if(canAct()&&!state.combat.attacked){armed=!armed;render();}});
  function showTooltip(){held=true;const hero=sHero(ui.inspectedHero()),u=hero&&state.combat.units.find(u=>u.id===hero.id);$("skill-tooltip").textContent=`Attack · Fighting Stick · 1 AP. Base damage ${u?u.damage:state.heroStats.damage}. Facing modifies the result. One attack per turn. Move and turn on the board.`;$("skill-tooltip").hidden=false;}
  $("attack-skill").addEventListener("pointerdown",()=>{held=false;clearTimeout(tooltipTimer);tooltipTimer=setTimeout(()=>{if(state&&screen==="game"&&!menu)showTooltip();},500);});
  $("attack-skill").addEventListener("pointerup",()=>clearTimeout(tooltipTimer));$("attack-skill").addEventListener("pointercancel",hideTooltip);$("attack-skill").addEventListener("pointerleave",()=>clearTimeout(tooltipTimer));
  $("attack-skill").addEventListener("contextmenu",e=>e.preventDefault());
  $("attack-art").addEventListener("error",()=>{$("attack-art").hidden=true;$("attack-fallback").hidden=false;});
  $("attack-art").addEventListener("load",()=>{$("attack-art").hidden=false;$("attack-fallback").hidden=true;});
  $("target-clear").addEventListener("click",()=>{target=0;render();});
  for(const id of ["menu-open","setup-menu","home-menu"])$(id).addEventListener("click",()=>setMenu(true));
  for(const id of ["modal-close","menu-resume"])$(id).addEventListener("click",()=>setMenu(false));
  $("modal-backdrop").addEventListener("click",e=>{if(e.target===$("modal-backdrop"))setMenu(false);});
  $("menu-board").addEventListener("click",()=>{$("menu-main").hidden=true;$("board-settings").hidden=false;$("modal-title").textContent="Board Settings";});
  function openVolume(){menu=true;hideTooltip();$("menu-main").hidden=true;$("board-settings").hidden=true;$("audio-settings").hidden=false;$("modal-title").textContent="Volume";render();$("modal").scrollTop=0;$("volume-effects").focus();}
  $("menu-volume").addEventListener("click",openVolume);window.addEventListener("rpg:volume-open",openVolume);
  $("volume-back").addEventListener("click",()=>setMenu(!quickSetup()));
  $("settings-back").addEventListener("click",()=>setMenu(true));
  $("menu-edit-skills").addEventListener("click",()=>{
    if($("menu-edit-skills").disabled||!state)return;const h=state.session.heroes.find(h=>h.id===ui.inspectedHero()&&h.controller===state.session.me);if(!h)return;
    setMenu(false);window.rpgSkillBar.open({mode:"game",character:h.characterId,boot:state.session.boot,generation:state.session.generation,order:state.combat.brakk.order,async save(next){
      const args={actor:h.id};next.forEach((id,i)=>args["slot"+(i+1)]=id);await window.rpgCombat.action("skill-layout",args);
    }});
  });
  $("menu-sandbox").addEventListener("click",()=>{setMenu(false);window.rpgSandbox.open();});
  $("menu-restart-test").addEventListener("click",()=>{if(!state||$("menu-restart-test").disabled)return;
    run(async()=>{await board.request("/api/brakk/restart",{method:"POST",body:new URLSearchParams({boot:state.session.boot,generation:state.session.generation})});menu=false;await board.refresh();setScreen("game");});});
  $("menu-new-test").addEventListener("click",()=>{if(!state||$("menu-new-test").disabled)return;
    run(async()=>{const body={boot:state.session.boot,generation:state.session.generation,revision:state.combat.revision};if(state.combat.dungeon){body.heroes=state.session.heroCount;for(const h of state.session.heroes)body["owner"+h.id]=h.controller;}await board.request(state.combat.dungeon?"/api/dungeon/start":"/api/brakk/new-test",{method:"POST",body:new URLSearchParams(body)});menu=false;await board.refresh();setScreen("game");});});
  $("menu-end").addEventListener("click",()=>{if(!window.confirm(state.sandbox?.active?"End this sandbox test?":state.combat.inventory?"End this run? Your gold total will be shown. XP and talents stay until the board restarts.":"End this game? Unsaved combat progress will be lost; piece links remain for this board session."))return;
    run(async()=>{const gold=state.combat.inventory?.gold;if(gold!==undefined&&!state.sandbox?.active)window.alert(`Run ended · ${gold} gold looted`);if(state.combat.phase!=="setup")await window.rpgCombat.action("stop");menu=false;setScreen("home");});});
  $("zoom-in").addEventListener("click",()=>board.camera.zoom(1.25));$("zoom-out").addEventListener("click",()=>board.camera.zoom(1/1.25));$("overview").addEventListener("click",()=>board.camera.overview());
  window.addEventListener("rpg:fullscreen",event=>{if(event.detail)setMenu(false);});
  window.addEventListener("keydown",event=>{if(event.key==="Escape"){setMenu(false);hideTooltip();}});
  window.addEventListener("rpg:selection",()=>{
    hideTooltip();if(!state||screen!=="game"||menu)return;
    const hero=board.heroAt(board.selectedTile()),enemy=board.enemyAt(board.selectedTile());
    if(hero){armed=false;target=0;if(hero.controller!==state.session.me)notice(`This hero belongs to Player ${hero.controller}.`);}
    else if(enemy){target=enemy.id;
      const legal=state.combat.attacks.find(a=>a.target===enemy.id);
      if(armed&&canAct()&&!state.combat.attacked){if(legal&&legal.damage)run(async()=>{await window.rpgCombat.action("attack",{actor:state.combat.active,target:enemy.id});armed=false;});else notice("Move or turn on the board to bring this enemy into reach and your front arc.");}
    }render();
  });
  window.addEventListener("rpg:state",event=>{
    try {window.rpgCombat.validateState(event.detail);}catch(_){online=false;render();return;}
    const previous=state;state=event.detail;online=true;
    if(boot&&boot!==state.session.boot){screen="home";armed=false;target=0;menu=false;noticeText="The board restarted. Start or join a new game.";}
    if(generation&&generation!==state.session.generation){armed=false;target=0;if(screen==="game")screen="setup";}
    boot=state.session.boot;generation=state.session.generation;
    if(state.session.lobby&&state.session.lobby.active&&screen!=="home")screen=state.session.me?pregame.route(state):"home";
    if(screen==="setup"&&state.combat.phase!=="setup")screen="game";
    if(screen==="game"&&state.combat.phase==="setup")screen="setup";
    if(state.quickTrial&&state.quickTrial.enabled&&state.combat.phase!=="setup")screen="game";
    if(previous&&previous.combat.active!==state.combat.active)armed=false;
    render();
  });
  window.addEventListener("rpg:inspection",()=>{armed=false;hideTooltip();render();});window.addEventListener("rpg:client",render);
  window.addEventListener("rpg:offline",()=>{online=false;armed=false;hideTooltip();render();});window.addEventListener("rpg:error",event=>notice(event.detail));
  window.rpgApp={currentScreen:()=>screen,selectedTarget:()=>target,attackSelected:()=>armed};
  render();
}());

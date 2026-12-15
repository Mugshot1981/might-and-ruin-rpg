(function(){
 "use strict";
 const $=id=>document.getElementById(id);
 function element(tag,text,cls){const n=document.createElement(tag);if(cls)n.className=cls;if(text!==undefined)n.textContent=text;return n;}
 function button(text,run,cls){const n=element("button",text,cls||"secondary");n.type="button";n.addEventListener("click",run);return n;}
 function create(context){
  let rendered="",setupStamp="",draftPlayers=1,dungeon=false;
  const physical=["Orc Warrior · piece 01","Goblin Shaman · piece 03","Goblin Archer · piece 02","Orc Berserker · piece 04"];
  function portrait(id){if(id===1){const img=element("img");img.src="/assets/brakk-01.webp";img.alt="";return img;}return element("span",window.rpgUi.profileName(id)[0],"profile-token small-token");}
  function route(state){const l=state.session.lobby;return !state.session.me?"home":l&&l.active?["players","party","dungeon","setup"][l.stage]:state.combat.phase==="setup"?"setup":"game";}
  function lobby(name,extra){return context.run(()=>window.rpgSession.lobbyAction(name,extra));}
  function renderFlow(screen,state,online,busy){
   const s=state&&state.session,l=s&&s.lobby,body=$("flow-content"),can=online&&!!s&&!busy,me=s&&s.me||0,host=me===1;
   $("flow-title").textContent=screen==="players"?"Players":screen==="party"?"Choose Your Heroes":screen==="dungeon"?"Choose Dungeon":"Might & Ruin";
   $("flow-path").textContent=me?`Player ${me}${host?" · Host":""}`:"Choose a player position to join";
   const stamp=JSON.stringify([screen,s&&s.generation,s&&s.controllers,me,l,busy,online,dungeon]);
   if(stamp!==rendered){rendered=stamp;body.replaceChildren();
    if(screen==="home"){
     const pane=element("section",undefined,"flow-pane");pane.append(element("h2",me?`Player ${me}`:"Join the game"));
     pane.append(element("p",me?"Your player position is reserved for this browser during this board session.":"Opening this page does not make you a player. Choose an available position to participate.","flow-note"));
     if(!me){const slots=element("div",undefined,"player-positions");for(let p=1;p<=4;++p){
      const taken=l&&l.positions&&l.positions[p-1],allowed=p===1 || l&&l.active&&l.players>=p;
      const b=button(`Player ${p}${p===1?" · Host":""}${taken?" · Taken":""}`,()=>context.run(async()=>{await window.rpgSession.join(p);context.screen(route(context.state()));}));b.dataset.position=String(p);b.disabled=!can||!!taken||!allowed||!!s.heroCount;slots.append(b);
     }pane.append(slots);if(l&&l.players)pane.append(element("p",`Party for ${l.players} player${l.players===1?"":"s"}. Player 1 controls the dungeon choice.`,"flow-note"));}
     else{
      const actions=element("div",undefined,"home-actions"),resume=button(s.heroCount&&state.combat.phase!=="setup"?"Join Game":"Continue",()=>context.screen(s.heroCount&&state.combat.phase!=="setup"?"game":route(state)));
      resume.id="join-game";resume.disabled=!can;actions.append(resume);
      if(host&&s.heroCount&&state.combat.phase==="setup"){const reset=button("New Game",()=>{if(window.confirm("Replace the party and monster links? Fixed hero pieces keep their identity."))lobby("reset");});reset.disabled=!can;actions.append(reset);}
      if(!s.heroCount){const leave=button("Leave player position",()=>lobby("leave"));leave.disabled=!can||(host&&s.controllers>1);actions.append(leave);}
      pane.append(actions);
     }body.append(pane);
    }else if(screen==="players"){
     const settings=element("section",undefined,"flow-pane");settings.append(element("h2",host?"How many players?":"Waiting for Player 1"));
     if(host){const select=element("select");select.id="player-count-choice";select.setAttribute("aria-label","Number of players");for(let p=1;p<=4;++p){const o=element("option",`${p} player${p===1?"":"s"}`);o.value=String(p);select.append(o);}select.value=String(l.players||draftPlayers);select.disabled=!can;select.addEventListener("change",()=>{draftPlayers=Number(select.value);});
      const set=button("Set player count",()=>lobby("players",{count:Number(select.value)}));set.id="set-player-count";set.disabled=!can;settings.append(select,set);
     }settings.append(element("p",l.players?`Waiting for all ${l.players} player positions to be filled.`:"Player 1 sets the number of participating players.","flow-note"));body.append(settings);
     const positions=element("section",undefined,"flow-pane");positions.append(element("h2","Player positions"));for(let p=1;p<=(l.players||1);++p)positions.append(element("p",`Player ${p}${p===me?" · you":""} · ${l.positions[p-1]?"Joined":"Available"}`,"flow-note"));positions.append(element("p","Each participating phone chooses its own position on Home. Positions remain reserved until you leave or restart the board.","flow-note"));body.append(positions);
    }else if(screen==="party"){
     const pane=element("section",undefined,"flow-pane"),grid=element("div",undefined,"hero-choices");pane.append(element("h2","Choose your heroes"));
     window.rpgUi.profiles.forEach((name,i)=>{const owner=l.owners[i],mine=owner===me,card=element("article",undefined,"hero-choice"+(mine?" selected":""));
      const b=button("",()=>lobby("choose",{character:i+1}),"hero-pick");b.dataset.profile=String(i+1);b.setAttribute("aria-label","Choose "+name);b.setAttribute("aria-pressed",String(mine));b.disabled=!can||!me||l.confirmed[me-1]||!!(owner&&!mine);
      const text=element("span");text.append(element("strong",name,"hero-choice-name"),element("span",physical[i],"hero-choice-meta"));b.append(portrait(i+1),text,element("span",mine?"✓":owner?"Taken":"+","hero-check"));card.append(b,element("span",owner?`Player ${owner}${mine?" · you":""}`:"Available","hero-owner-placeholder"));grid.append(card);
     });pane.append(grid);body.append(pane);
     const summary=element("section",undefined,"flow-pane");summary.append(element("h2","Shared party"));for(let p=1;p<=l.players;++p){const names=window.rpgUi.profiles.filter((_,i)=>l.owners[i]===p);summary.append(element("p",`Player ${p}: ${names.join(", ")||"Choosing…"}${l.confirmed[p-1]?" · Ready":""}`,"flow-note"));}
     summary.append(element("p","Choose at least one hero per player, four heroes maximum in total. Other players' choices appear here immediately.","flow-note"));if(l.confirmed[me-1]){const edit=button("Change my selection",()=>lobby("edit"));edit.disabled=!can;summary.append(edit);}body.append(summary);
    }else{
     const pane=element("section",undefined,host?"dungeon-options":"flow-pane");
     if(host){const first=button("",()=>{dungeon=true;rendered="";context.render();},"dungeon-choice");first.dataset.dungeon="solar-arcanist";first.disabled=!can;first.setAttribute("aria-pressed",String(dungeon));first.append(element("strong","Solar Arcanist","dungeon-title"),element("span","Available","dungeon-badge"),element("span","Two heroes against a dangerous light mage.","dungeon-copy"));
      const later=button("Next Dungeon · Locked",()=>{},"dungeon-choice");later.disabled=true;pane.append(first,later);
     }else pane.append(element("h2","Player 1 is choosing the dungeon"),element("p","Your confirmed heroes stay in the shared party.","flow-note"));
     body.append(pane);const summary=element("section",undefined,"flow-pane");summary.append(element("h2","Confirmed party"));for(let p=1;p<=l.players;++p)summary.append(element("p",`Player ${p}: ${window.rpgUi.profiles.filter((_,i)=>l.owners[i]===p).join(", ")}`,"flow-note"));const edit=button("Change my selection",()=>{dungeon=false;lobby("edit");});edit.disabled=!can;summary.append(edit);body.append(summary);
    }
   }
   $("flow-back").hidden=screen==="home";$("flow-back").disabled=busy;
   $("flow-next").hidden=screen==="home";
   $("flow-next").textContent=screen==="players"?"Choose Characters":screen==="party"?l.confirmed[me-1]?"Waiting for players":"Confirm My Heroes":"Board Setup";
   $("flow-next").disabled=!can||!me||screen==="players"&&(!host||!l.players||s.controllers!==l.players)||screen==="party"&&(l.confirmed[me-1]||!l.owners.includes(me))||screen==="dungeon"&&(!host||!dungeon);
   $("flow-summary").textContent=me?`Player ${me}${host?" · Host":""}`:"Not participating";
   $("flow-status").textContent=!online?"Waiting for the board connection.":screen==="party"?"Each player chooses and confirms their own heroes.":screen==="dungeon"?"Player 1 chooses the dungeon.":"Choose a position to participate. Opening a page does not join the game.";
  }
  function next(state){if(context.current()==="players")lobby("characters");else if(context.current()==="party")lobby("confirm");else if(context.current()==="dungeon")lobby("dungeon",{dungeon:"solar-arcanist"});}
  function back(){context.screen("home");}
    function setup(state,online,busy){
      const s=state.session,c=state.combat,host=!!s.me&&s.me===s.host,available=online&&!busy;
      const stamp=JSON.stringify([s,c.enemies,c.bindingEnemy,online,busy]);
      if(stamp!==setupStamp){setupStamp=stamp;
        const make=(u,enemy)=>{
          const row=element("div",undefined,"setup-unit"),info=element("div"),profile=enemy?0:u.characterId||u.id;
          row.append(enemy?element("span",u.label,"small-token"):portrait(profile));info.append(element("h3",enemy?u.label+" · "+u.name:window.rpgUi.profileName(profile)));
          if(!enemy&&s.lobby&&s.lobby.active)info.append(element("p",physical[profile-1],"flow-note"));
          info.append(element("p",u.presence==="present"?`Linked · piece ${String(u.patternId).padStart(2,"0")} · T${u.tile} · ${window.rpgBoard.facingName(u.facing)}`:u.patternId===null?(enemy?"No monster piece linked":"Place the fixed hero piece"):"Waiting for the linked piece",u.presence==="present"?"ready":""));
          if(!enemy)info.append(element("p",u.controller?`Player ${u.controller}${u.controller===s.me?" · you":""}`:"Unassigned"));
          const mine=enemy?host:u.controller===s.me,actions=element("div",undefined,"setup-actions");
          if(mine && (enemy || !s.lobby || !s.lobby.active)){const bind=button(u.patternId===null?"Link piece":"Change piece",()=>context.run(()=>enemy?window.rpgCombat.action("bind-start",{enemy:u.id}):window.rpgSession.action("bind-start",u.id)));
            bind.dataset.link=(enemy?"enemy-":"hero-")+u.id;bind.disabled=!available||!!s.bindingHero||!!c.bindingEnemy;actions.append(bind);
          }else if(!enemy&&!u.controller){const claim=button("Control this hero",()=>context.run(()=>window.rpgSession.action("claim",u.id)));claim.disabled=!available;actions.append(claim);}
          info.append(actions);row.append(info);return row;
        };
        $("setup-heroes").replaceChildren(...s.heroes.map(h=>make(h,false)));$("setup-monsters").replaceChildren(...c.enemies.map(e=>make(e,true)));
      }
      const bindingHero=s.heroes.find(h=>h.id===s.bindingHero),bindingEnemy=c.enemies.find(e=>e.id===c.bindingEnemy);
      const linking=!!bindingHero||!!bindingEnemy,owner=bindingHero?bindingHero.controller:bindingEnemy?s.host:0;
      const candidate=bindingHero?window.rpgSession.candidate():bindingEnemy?window.rpgCombat.candidate():null;
      $("pairing-panel").hidden=!linking;$("pairing-status").textContent=linking?`Player ${owner}: place the piece for ${bindingHero?window.rpgUi.heroName(bindingHero.id):bindingEnemy.label}, tap its hex, and confirm.`:"";
      $("pair-confirm").disabled=!available||owner!==s.me||!candidate;
      $("pair-confirm").textContent=candidate?`Link selected piece on T${candidate.id}`:"Select a recognized piece";
      $("pair-cancel").disabled=!available||(s.me!==owner&&s.me!==s.host);
      const units=[...s.heroes,...c.enemies],ready=units.filter(u=>u.presence==="present").length;
      $("setup-ready").textContent=window.rpgCombat.ready()?"Ready to enter":"Check your pieces";
      $("setup-summary").textContent=`${ready} of ${units.length} pieces present${host?"":" · waiting for the host to enter"}`;
      $("enter-dungeon").disabled=!available||!host||!window.rpgCombat.ready();
      $("setup-back").disabled=!available||linking;
    }
    function confirm(state){const h=state.session.bindingHero,e=state.combat.bindingEnemy,t=h?window.rpgSession.candidate():window.rpgCombat.candidate();
      if(t)context.run(()=>h?window.rpgSession.action("bind-confirm",h,{tile:t.id,pattern:t.patternId}):window.rpgCombat.action("bind-confirm",{enemy:e,tile:t.id,pattern:t.patternId}));}
    function cancel(state){const h=state.session.bindingHero;context.run(()=>h?window.rpgSession.action("bind-cancel",h):window.rpgCombat.action("bind-cancel",{enemy:state.combat.bindingEnemy}));}
    return {renderFlow,next,back,setup,confirm,cancel,route};
 }
 window.rpgPregame={create};
}());

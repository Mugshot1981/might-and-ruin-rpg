(function () {
  "use strict";
  const api = window.rpgBoard, key = window.rpgClient.key();
  const tokenPattern = /^[0-9a-f]{32}$/;
  const presence = new Set(["unbound", "present", "missing", "uncertain", "duplicate"]);
  let state = null, online = false, busy = false;
  function integer(value, low, high) { return Number.isInteger(value) && value >= low && value <= high; }
  function validate(session) {
    if (!session || !tokenPattern.test(session.boot) || !integer(session.generation, 0, 4294967295) ||
        !integer(session.controllers, 0, 4) || !integer(session.me, 0, 4) ||
        !integer(session.host, 0, 4) ||
        ![0, 1, 2, 3, 4].includes(session.heroCount) || !Array.isArray(session.heroes) ||
        session.heroes.length !== session.heroCount ||
        (session.heroCount > 0 && (!session.host || !session.generation)) ||
        (session.heroCount === 0 && !(session.lobby&&session.lobby.active) && (session.host || session.generation)) ||
        !integer(session.bindingHero, 0, session.heroCount) ||
        !integer(session.bindingController, 0, 4)) throw new Error("Onvolledige sessiegegevens.");
    const lobby=session.lobby;
    if(lobby && lobby.active){
      if(!integer(lobby.players,0,4)||!integer(lobby.stage,0,3)||!integer(session.lobbyRevision,1,4294967295)||
         !Array.isArray(lobby.positions)||lobby.positions.length!==4||lobby.positions.some(v=>typeof v!=="boolean")||
         !Array.isArray(lobby.confirmed)||lobby.confirmed.length!==4||lobby.confirmed.some(v=>typeof v!=="boolean")||
         !Array.isArray(lobby.owners)||lobby.owners.length!==4||lobby.owners.some(v=>!integer(v,0,4)||(v&&!lobby.positions[v-1]))||
         lobby.positions.filter(Boolean).length!==session.controllers||!lobby.positions[0]||session.host!==1||
         (session.me&&!lobby.positions[session.me-1])||(lobby.stage===3)!==!!session.heroCount)throw Error("Invalid shared lobby data.");
    }
    const ids = new Set(), profiles = new Set(), patterns = new Set(), positions = new Set();
    for (const hero of session.heroes) {
      if (!hero || !integer(hero.id, 1, session.heroCount) || ids.has(hero.id) ||
          !integer(hero.controller, 0, 4) || !presence.has(hero.presence) ||
          (hero.patternId !== null && (!integer(hero.patternId, 1, 12) || patterns.has(hero.patternId))) ||
          (hero.tile !== null && (!integer(hero.tile, 1, 37) || positions.has(hero.tile))) ||
          (hero.facing !== null && !integer(hero.facing, 0, 5)) ||
          ((hero.lastTile === null) !== (hero.lastFacing === null)) ||
          (hero.lastTile !== null && (!integer(hero.lastTile, 1, 37) || !integer(hero.lastFacing, 0, 5))) ||
          (hero.presence === "present" && (hero.patternId === null || hero.tile === null || hero.facing === null)) ||
          (hero.presence !== "present" && (hero.tile !== null || hero.facing !== null)) ||
          ((hero.presence === "unbound") !== (hero.patternId === null))) throw new Error("Onvolledige herogegevens.");
      const character = hero.characterId === undefined ? hero.id : hero.characterId;
      if (!integer(character, 1, 4) || profiles.has(character)) throw new Error("Invalid character identity.");
      profiles.add(character); ids.add(hero.id);
      if (hero.patternId !== null) patterns.add(hero.patternId);
      if (hero.tile !== null) positions.add(hero.tile);
    }
    if (session.bindingHero) {
      const hero = session.heroes.find(item => item.id === session.bindingHero);
      if (!session.bindingController || hero.controller !== session.bindingController) throw new Error("Ongeldige actieve koppeling.");
    } else if (session.bindingController) throw new Error("Ongeldige actieve koppeling.");
    return session;
  }

  function candidate() {
    if (!state || !state.session.bindingHero) return null;
    const tile = state.tiles.find(t => t.id === api.selectedTile());
    if (!tile || !tile.fresh || tile.status !== "known" || tile.patternId === null ||
        state.tiles.filter(t => t.status === "known" && t.patternId === tile.patternId).length !== 1 ||
        state.session.heroes.some(h => h.id !== state.session.bindingHero && h.patternId === tile.patternId) ||
        state.combat.enemies.some(e => e.patternId === tile.patternId)) return null;
    return tile;
  }
  function changed() {window.dispatchEvent(new CustomEvent("rpg:client", {detail: null}));}
  async function join(position) {
    if (!online || busy || !key || !state) return;
    busy = true; changed();
    try {await api.request("/api/session/join", {method:"POST",body:new URLSearchParams({boot:state.session.boot,generation:state.session.generation,position})});await api.refresh();}
    finally {busy = false; changed();}
  }
  async function lobbyAction(action,extra={}){
    if(!online||busy||!state||!state.session.me||state.combat.phase!=="setup")throw Error("Lobby changes are unavailable.");
    busy=true;changed();
    try {await api.request("/api/lobby/action",{method:"POST",body:new URLSearchParams(Object.assign({boot:state.session.boot,generation:state.session.generation,revision:state.session.lobbyRevision,action},extra))});await api.refresh();}
    finally{busy=false;changed();}
  }
  async function action(name, hero = 0, extra = {}) {
    if (!online || busy || !state || !state.session.me || state.combat.phase !== "setup") throw Error("Session changes are unavailable.");
    busy = true; changed();
    try {
      await api.request("/api/session/action", {method:"POST",body:new URLSearchParams(Object.assign({
        action:name,hero,boot:state.session.boot,generation:state.session.generation},extra))});
      await api.refresh();
    } finally {busy = false; changed();}
  }
  window.rpgSession = {clientKey:()=>key,validateSession:validate,candidate,action,join,lobbyAction,busy:()=>busy,
    configure:(characters,owners)=>action("create",0,{count:characters.length,characters:characters.join(","),owners:owners.join(",")})};
  window.addEventListener("rpg:state", event => {
    try {validate(event.detail.session);state=event.detail;online=true;}
    catch (_) {online=false;return;}

  });
  window.addEventListener("rpg:offline",()=>{online=false;changed();});
}());

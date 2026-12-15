(function () {
  "use strict";
  const get = id => document.getElementById(id);
  const profiles=["Brakk","Veyra","Nim","Orren"];
  function characterId(id) {const h=state && state.session.heroes.find(h=>h.id===id);return h ? h.characterId || h.id : id;}
  const profileName=id=>profiles[id-1] || "Hero";
  const heroName=id=>profileName(characterId(id));
  const heroImage=id=>characterId(id)===1 ? "/assets/brakk-01.webp" : characterId(id)===2 ? "/assets/veyra-01.webp" : "";
  const unitImage=id=>{const enemy=state?.combat.enemies.find(e=>e.id===id);
    if(!enemy)return heroImage(id);
    if(enemy.portrait!==undefined)return enemy.portrait?"/rpg/images/"+enemy.portrait:"";
    return ["training-raider","raider-minion","solar-arcanist"].includes(enemy.type)?"/assets/solar-arcanist-01.webp":"";
  };
  const number = value => Number(value).toLocaleString("en-GB");
  function fraction(hp, maxHp) {
    return Number.isFinite(hp) && Number.isFinite(maxHp) && maxHp > 0 ? Math.max(0, Math.min(1, hp / maxHp)) : null;
  }
  function healthColor(ratio) { return ratio !== null && ratio <= .2 ? "#EEAA56" : "#83C393"; }
  let state = null, online = false, inspected = 0, stamp = "", lastActive = 0;
  function validState(next) {
    if (!next || !next.session || !Array.isArray(next.session.heroes)) return false;
    if (next.combat && !Array.isArray(next.combat.units)) return false;
    try {
      if (window.rpgSession) window.rpgSession.validateSession(next.session);
      if (window.rpgCombat) window.rpgCombat.validateState(next);
    }
    catch (_) { return false; }
    return true;
  }
  function inspect(id) {
    const hero = state && state.session.heroes.find(h => h.id === id && h.controller === state.session.me);
    if (!hero) return false;
    inspected = id; render();
    window.dispatchEvent(new CustomEvent("rpg:inspection", {detail: inspected}));
    return true;
  }
  function render() {
    const section = get("hero-view"), s = state && state.session;
    const hero = s && s.heroes.find(h => h.id === inspected && h.controller === s.me);
    section.hidden = !hero;
    if (!hero) return;
    const c = state.combat, playing = c && c.phase !== "setup";
    const unit = playing && c.units.find(u => u.id === hero.id && u.kind === "hero");
    const stats = unit || (!playing && state.heroStats), hp = unit ? unit.hp : stats ? stats.maxHp : null;
    const ratio = stats ? fraction(hp, stats.maxHp) : null;
    const image = heroImage(hero.id), img = get("hero-portrait");
    img.hidden = !image;
    if (image && img.getAttribute("src") !== image) img.setAttribute("src", image);
    get("hero-avatar-label").hidden = !!image;
    get("hero-avatar-label").textContent = heroName(hero.id)[0];
    get("hero-title").textContent = heroName(hero.id);
    get("hero-owner-label").textContent = !online ? "Offline" :
      c && c.phase === "playing" && c.active === hero.id ? "Your turn" : "Viewing";
    get("hero-health-value").textContent = ratio === null ? "HP unavailable" : `${number(hp)} / ${number(stats.maxHp)}`;
    get("hero-health-fill").style.width = ratio === null ? "0%" : `${ratio * 100}%`;
    get("hero-health-fill").style.background = healthColor(ratio);
    get("hero-health").setAttribute("aria-valuemax", stats ? stats.maxHp : 100);
    get("hero-health").setAttribute("aria-valuenow", hp === null ? 0 : hp);
    get("hero-health").setAttribute("aria-label", `HP of ${heroName(hero.id)}`);
    get("hero-view").classList.toggle("stale", !online);
  }
  window.rpgUi = {heroName, heroImage, unitImage, characterId, profileName, profiles, fraction, healthColor, toggleFullscreen, inspectedHero: () => inspected, inspect};
  window.addEventListener("rpg:state", event => {
    if (!validState(event.detail)) {online = false;render();return;}
    state = event.detail; online = true;
    const s = state.session, c = state.combat, nextStamp = `${s.boot}/${s.generation}`;
    if (stamp !== nextStamp) {stamp = nextStamp;inspected = lastActive = 0;}
    const mine = s.heroes.filter(h => !!s.me && h.controller === s.me);
    const active = c && c.phase === "playing" ? mine.find(h => h.id === c.active) : null;
    if (active && c.active !== lastActive) inspected = active.id;
    if (!mine.some(h => h.id === inspected)) inspected = mine.length ? mine[0].id : 0;
    lastActive = c && c.active || 0; render();
  });
  window.addEventListener("rpg:selection", event => {
    const s = state && state.session;
    const h = s && s.heroes.find(h => h.tile === event.detail && h.presence === "present" && h.controller === s.me);
    if (h) inspect(h.id);
  });
  window.addEventListener("rpg:offline", () => {online = false;render();});
  async function toggleFullscreen(){
    try{
      const root=document.documentElement;
      if(document.fullscreenElement)await document.exitFullscreen();
      else if(root&&root.requestFullscreen)await root.requestFullscreen({navigationUI:"hide"});
      else throw Error("Fullscreen is not supported in this browser window. Open the board directly in Chrome.");
      syncFullscreen();
    }catch(error){window.dispatchEvent(new CustomEvent("rpg:error",{detail:`Full screen: ${error.message||error.name||"the browser rejected this request"}`}));}
  }
  function syncFullscreen(){
    const active=!!document.fullscreenElement;
    for(const id of ["fullscreen","fullscreen-home","fullscreen-setup","fullscreen-game","fullscreen-quick"]){const b=get(id);if(b){b.setAttribute("aria-label",active?"Exit Full Screen":"Full Screen");b.setAttribute("aria-pressed",String(active));if(id==="fullscreen"||id==="fullscreen-quick")b.textContent=active?"Exit Full Screen":"Full Screen";}}
    window.dispatchEvent(new CustomEvent("rpg:fullscreen",{detail:active}));
  }
  for(const id of ["fullscreen","fullscreen-home","fullscreen-setup","fullscreen-game"]){const b=get(id);if(b)b.addEventListener("click",toggleFullscreen);}
  window.addEventListener("fullscreenchange",syncFullscreen);
  render();
})();

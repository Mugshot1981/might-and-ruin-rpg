(function () {
  "use strict";
  const SVG = "http://www.w3.org/2000/svg";
  const directions = ["N", "NE", "SE", "S", "SW", "NW"];
  const board = document.getElementById("board");
  const connection = document.getElementById("connection");
  const counts = document.getElementById("counts");
  const detail = document.getElementById("selection-detail");
  const title = document.getElementById("selection-title");
  const calibration = document.getElementById("calibration");
  const led = document.getElementById("led-test");
  const audio = document.getElementById("audio-test");
  const message = document.getElementById("action-message");
  const ui = window.rpgUi, roomApi = window.rpgRoom;
  const cells = new Map();
  let roomModel = null, roomStamp = "";
  let showNumbers = false;
  let state = null, connected = false, selected = 19, actionBusy = false;
  let pollTimer = null, polling = false, pollAgain = false;
  let damageContext="",damageCursor=0;
  const camera = window.rpgCamera.create(document.getElementById("map"),document.getElementById("map-shell"), zoom=>{
    const label=document.getElementById("zoom-value");if(label)label.textContent=Math.round(zoom*100)+"%";
    const shell=document.getElementById("map-shell"),box=shell.getBoundingClientRect();
    const length=Math.max(9,5.5*500/(zoom*Math.max(1,box.height||500))),half=Math.max(4,length*.42);
    for(const cell of cells.values())cell.facing.setAttribute("d",`M${-half},-29 L0,${-29-length} L${half},-29 L0,-31 Z`);
  });

  function node(name, attributes, text) {
    const element = document.createElementNS(SVG, name);
    Object.entries(attributes || {}).forEach(([key, value]) => element.setAttribute(key, value));
    if (text !== undefined) element.textContent = text;
    return element;
  }
  function selectTile(id) {
    selected = id; render();
    window.dispatchEvent(new CustomEvent("rpg:selection", {detail: id}));
  }
  function heroAt(id) {
    const tile = state && state.tiles.find(t => t.id === id);
    return state && state.session && Array.isArray(state.session.heroes) &&
      state.session.heroes.find(hero => hero && Number.isInteger(hero.id) && hero.id >= 1 && hero.id <= 4 &&
        hero.presence === "present" && hero.tile === id && tile && tile.status === "known" && tile.patternId === hero.patternId);
  }
  function enemyAt(id) {
    const enemies = state && state.combat && state.combat.enemies;
    const tile = state && state.tiles.find(t => t.id === id);
    return Array.isArray(enemies) && tile ? enemies.find(e => e && typeof e.label === "string" && typeof e.name === "string" &&
      e.presence === "present" && e.tile === id && tile.status === "known" && tile.patternId === e.patternId) || null : null;
  }
  function ensureCells() {
    if (cells.size) return;
    const points = roomApi.points(roomApi.vertices({x: 0, y: 0}, .98));
    state.tiles.forEach(tile => {
      const group = node("g", {"class": "hex", "data-tile": tile.id, tabindex: 0, role: "button"});
      group.append(node("polygon", {points, class: "hex-hit"}));
      const piece = node("text", {"class": "piece", y: 5});
      const image = node("image", {class: "avatar-image", x: -29, y: -31, width: 58, height: 58, "aria-hidden": "true"});
      const health = node("g", {class: "token-health", "aria-hidden": "true"});
      const fill = node("rect", {class: "health-fill", x: -16, y: 26.4, width: 0, height: 3.6, rx: .6});
      health.append(node("rect", {class: "health-track", x: -17, y: 25.4, width: 34, height: 5.6, rx: 1.4}), fill);
      const facing = node("path", {class:"facing-mark",d:"M-4,-28L0,-36L4,-28L0,-30Z"});
      group.append(piece, image, facing, health, node("text", {"class": "tile-label", y: 21}, `T${tile.id}`));
      group.addEventListener("click", () => {if(!camera.suppressed())selectTile(tile.id);});
      group.addEventListener("keydown", event => {
        if (event.key === "Enter" || event.key === " ") { event.preventDefault(); selectTile(tile.id); }
      });
      board.append(group);
      cells.set(tile.id, {group, piece, image, health, fill, facing});
    });
  }
  function updateRoom() {
    const signature = JSON.stringify(state.room);
    if (signature !== roomStamp) {
      roomModel = roomApi.create(state.room); roomStamp = signature;
      roomApi.draw(document.getElementById("room-layer"), roomModel, state.tiles, document);
      document.getElementById("board-title").textContent = state.room.name;
    }
  }
  function resize() {camera.draw();}
  function effectiveStatus(tile) { return connected ? tile.status : "offline"; }
  function description(tile) {
    const status = effectiveStatus(tile);
    if (status === "offline") return tile.patternId ? `Laatste waarneming: patroon ${tile.patternId}. No current reading.` : "No current reading.";
    if (status === "calibration-needed") return "Calibration baseline is unavailable.";
    if (status === "settling") return "Measuring piece…";
    if (status === "uncertain") return "Pattern or facing is uncertain.";
    if (status === "empty") return "Empty hex.";
    const hero = heroAt(tile.id);
    const enemy = enemyAt(tile.id);
    const identity = hero ? `${ui.heroName(hero.id)} · ${hero.controller ? `Player ${hero.controller}` : "Unassigned"}` :
      enemy ? `${enemy.label} · ${enemy.name} · AI` : `Patroon ${String(tile.patternId).padStart(2, "0")}`;
    return `${identity} · Facing ${directions[tile.facing]}`;
  }
  function renderDamage(){
    const c=state.combat,context=state.session.boot+"/"+state.session.generation,layer=document.getElementById("damage-layer");
    if(!layer||!Number.isInteger(c.damageSequence)||!Array.isArray(c.damageEvents))return;
    if(context!==damageContext||c.damageSequence<damageCursor){damageContext=context;damageCursor=c.damageSequence;layer.replaceChildren();return;}
    for(const hit of c.damageEvents){
      if(hit.id<=damageCursor)continue;
      const tile=state.tiles.find(t=>t.id===hit.tile);if(!tile)continue;
      const center=roomApi.center(tile),mark=node("g",{transform:`translate(${center.x},${center.y-12})`,"data-damage-id":hit.id});
      const size=20+Math.min(22,Math.sqrt(hit.amount)*2),text=node("text",{class:"floating-damage","font-size":size},String(hit.amount));text.style.fontSize=size+"px";
      mark.append(text);layer.append(mark);
      setTimeout(()=>layer.replaceChildren(...Array.from(layer.children).filter(n=>n!==mark)),1150);
    }
    damageCursor=c.damageSequence;
  }
  function render() {
    connection.textContent = connected ? "Connected" : "Offline";
    connection.classList.toggle("live", connected);
    led.textContent = `Test LEDs on T${selected}`;
    const locked = state && state.combat && ["playing", "won", "lost"].includes(state.combat.phase);
    led.disabled = !connected || actionBusy || !!locked;
    audio.disabled = !connected || actionBusy || !state || !state.audio.ready || state.audio.busy;
    audio.textContent = state && state.audio.busy && connected ? "Sound playing…" : "Test sound";
    if (!state) return;
    if(state.combat.scenario==="solar-arcanist"&&state.combat.phase!=="setup"){
      board.replaceChildren();cells.clear();document.getElementById("room-layer").replaceChildren();document.getElementById("damage-layer").replaceChildren();
      counts.textContent=`${connected?state.tiles.filter(t=>t.fresh).length:0}/37 current`;
      return;
    }
    updateRoom();
    ensureCells();
    renderDamage();
    state.tiles.forEach(tile => {
      const cell = cells.get(tile.id), status = effectiveStatus(tile);
      const center = roomApi.center(tile);
      cell.group.setAttribute("transform", `translate(${center.x},${center.y})`);
      const hero = heroAt(tile.id), enemy = enemyAt(tile.id);
      const c = state.combat;
      const moves = connected && c && c.block === "moving" && !c.pending && Array.isArray(c.moves) ? c.moves : [];
      const step = moves[tile.id - 1];
      const destination = connected && c && c.pending && c.pending.tile === tile.id;
      const unit = c && Array.isArray(c.units) && c.units.find(u => hero ? u.id === hero.id && u.kind === "hero" : enemy && u.id === enemy.id);
      const living = !unit || unit.hp > 0;
      cell.group.setAttribute("class", `hex ${status}${!roomModel.contains(tile) ? " outside" : ""}${hero ? ` hero-${hero.id}` : ""}${enemy ? " enemy" : ""}${enemy && window.rpgApp && window.rpgApp.selectedTarget() === enemy.id ? " target" : ""}${step === 1 ? " move-one" : step === 2 ? " move-two" : ""}${destination ? " ai-destination" : ""}${unit && c.active === unit.id && living ? " active" : ""}${unit && !unit.hp ? " downed" : ""}${tile.id === selected ? " selected" : ""}`);
      cell.group.setAttribute("aria-label", `T${tile.id}: ${description(tile)}`);
      cell.group.setAttribute("aria-pressed", String(tile.id === selected));
      const known = tile.patternId !== null && (status === "known" || status === "offline");
      const avatar = known && hero && ui.heroImage(hero.id);
      cell.facing.style.display=known && (hero||enemy) && tile.facing!==null ? "" : "none";
      if(tile.facing!==null)cell.facing.setAttribute("transform",`rotate(${tile.facing*60})`);
      cell.piece.textContent = known ? hero ? ui.heroName(hero.id) : enemy ? enemy.label : String(tile.patternId).padStart(2, "0") : status === "uncertain" ? "?" : "";
      cell.piece.setAttribute("visibility", avatar ? "hidden" : "visible");
      cell.image.style.display = avatar ? "" : "none";
      if (avatar && cell.image.getAttribute("href") !== avatar) cell.image.setAttribute("href", avatar);
      const stats = unit || (hero ? state.heroStats : enemy), hp = unit ? unit.hp : stats && (hero ? stats.maxHp : stats.hp);
      const ratio = stats && known && (hero || enemy) ? ui.fraction(hp, stats.maxHp) : null;
      cell.health.style.display = ratio === null ? "none" : "";
      cell.fill.setAttribute("width", ratio === null ? 0 : 32 * ratio);
      cell.fill.setAttribute("fill", ui.healthColor(ratio));
    });
    const fresh = connected ? state.tiles.filter(t => t.fresh).length : 0;
    const known = connected ? state.tiles.filter(t => t.status === "known").length : 0;
    counts.textContent = `${fresh}/37 current · ${known} recognized`;
    const tile = state.tiles.find(t => t.id === selected);
    const chosen = heroAt(selected), mob = enemyAt(selected);
    title.textContent = chosen ? `${ui.heroName(chosen.id)} · T${selected}` : mob ? `${mob.label} · T${selected}` : `T${selected}`;
    detail.textContent = `${roomModel.contains(tile) ? "" : "Outside the room · "}${description(tile)}`;
    calibration.textContent = !connected ? "Waiting for board connection." :
      !state.calibration.loaded ? state.calibration.message :
      !state.calibration.baselineReady ? "Calibration baseline is unavailable. Controleer het bord en de bestaande kalibratie." :
      `${state.calibration.patterns} physical patterns available.`;
    const zones = document.getElementById("zones");
    zones.replaceChildren();
    state.zones.forEach(zone => {
      const element = document.createElement("span");
      element.className = `zone${connected && zone.online ? " online" : ""}`;
      element.textContent = `Z${zone.id}`;
      element.title = connected && zone.online ? "Current readings" : "No current readings";
      zones.append(element);
    });
    document.getElementById("map-shell").classList.toggle("show-numbers", showNumbers ||
      !!(state.session && state.session.bindingHero) || !!(state.combat && state.combat.bindingEnemy));
    resize();
  }
  function validate(next) {
    if (!next || next.application !== "might-and-ruin-rpg" || next.schemaVersion !== 1 ||
        !next.calibration || !next.audio || !Array.isArray(next.zones) || next.zones.length !== 7 ||
        !Array.isArray(next.tiles) || next.tiles.length !== 37 || !ui || !roomApi) throw new Error("Onverwachte bordgegevens.");
    roomApi.create(next.room);
    const ids = new Set();
    const validStatus = new Set(["known", "empty", "uncertain", "offline", "settling", "calibration-needed"]);
    for (const tile of next.tiles) {
      if (!Number.isInteger(tile.id) || tile.id < 1 || tile.id > 37 || ids.has(tile.id) ||
          !Number.isFinite(tile.x) || !Number.isFinite(tile.y) || typeof tile.fresh !== "boolean" ||
          !validStatus.has(tile.status) ||
          (tile.patternId !== null && (!Number.isInteger(tile.patternId) || tile.patternId < 1 || tile.patternId > 12)) ||
          (tile.facing !== null && (!Number.isInteger(tile.facing) || tile.facing < 0 || tile.facing > 5)) ||
          (tile.status === "known" && (!tile.fresh || tile.patternId === null || tile.facing === null)))
        throw new Error("Onvolledige tegelgegevens.");
      ids.add(tile.id);
    }
    if(window.rpgSession)window.rpgSession.validateSession(next.session);
    if(window.rpgCombat)window.rpgCombat.validateState(next);
    return next;
  }
  async function request(url, options) {
    const controller = new AbortController();
    const timeout = setTimeout(() => controller.abort(), 3500);
    try {
      const headers = Object.assign({"X-RPG-Request": "1"}, options && options.headers);
      const key = window.rpgSession && window.rpgSession.clientKey();
      if (key) headers["X-RPG-Client"] = key;
      const response = await fetch(url, Object.assign({cache: "no-store", signal: controller.signal}, options, {headers}));
      const json = await response.json();
      if (!response.ok) throw new Error(json.error || "Board request failed.");
      return json;
    } finally { clearTimeout(timeout); }
  }
  async function poll() {
    if (polling) { pollAgain = true; return; }
    clearTimeout(pollTimer); polling = true;
    try { state = validate(await request("/api/state"+((state?.combat?.dungeon||state?.sandbox?.active)&&ui.inspectedHero()?"?hero="+ui.inspectedHero():""))); connected = true; }
    catch (_) { connected = false; }
    window.dispatchEvent(new CustomEvent(connected ? "rpg:state" : "rpg:offline", {detail: state}));
    render();
    polling = false;
    pollTimer = setTimeout(poll, pollAgain ? 0 : connected ? 400 : 1200);
    pollAgain = false;
  }
  async function test(url, body, success) {
    actionBusy = true; message.textContent = "Test wordt gestart…"; render();
    try {
      await request(url, {method: "POST", body});
      message.textContent = success;
    } catch (error) { message.textContent = error.message; }
    finally { actionBusy = false; render(); }
  }
  led.addEventListener("click", () => test("/api/led-test", new URLSearchParams({tile: selected}), `Ledtest gestart op T${selected}. De witte led geeft de richting aan.`));
  audio.addEventListener("click", () => test("/api/audio-test", undefined, "Korte geluidstest gestart."));
  document.getElementById("toggle-numbers").addEventListener("click", () => {
    showNumbers = !showNumbers;
    document.getElementById("toggle-numbers").setAttribute("aria-pressed", String(showNumbers)); render();
  });
  window.rpgBoard = {request, refresh: poll, selectedTile: () => selected, facingName: value => directions[value],
    inspectedHero: () => ui.inspectedHero(), heroAt, enemyAt, selectTile, camera};
  window.addEventListener("resize", resize);
  window.addEventListener("rpg:view",render);
  window.addEventListener("rpg:inspection",()=>{render();if(state?.combat?.dungeon)poll();});
  if (typeof ResizeObserver !== "undefined") new ResizeObserver(resize).observe(document.getElementById("map-shell"));
  poll();
})();

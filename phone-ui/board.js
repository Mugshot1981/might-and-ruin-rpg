(function () {
  "use strict";
  const SVG = "http://www.w3.org/2000/svg";
  const directions = ["N", "NO", "ZO", "Z", "ZW", "NW"];
  const board = document.getElementById("board");
  const connection = document.getElementById("connection");
  const counts = document.getElementById("counts");
  const detail = document.getElementById("selection-detail");
  const title = document.getElementById("selection-title");
  const calibration = document.getElementById("calibration");
  const led = document.getElementById("led-test");
  const audio = document.getElementById("audio-test");
  const message = document.getElementById("action-message");
  const cells = new Map();
  let state = null, connected = false, selected = 19, actionBusy = false;

  function node(name, attributes, text) {
    const element = document.createElementNS(SVG, name);
    Object.entries(attributes || {}).forEach(([key, value]) => element.setAttribute(key, value));
    if (text !== undefined) element.textContent = text;
    return element;
  }
  function selectTile(id) { selected = id; render(); }
  function ensureCells() {
    if (cells.size) return;
    const points = Array.from({length: 6}, (_, i) => {
      const angle = i * Math.PI / 3;
      return `${28 * Math.cos(angle)},${28 * Math.sin(angle)}`;
    }).join(" ");
    state.tiles.forEach(tile => {
      const group = node("g", {"class": "hex", "data-tile": tile.id, tabindex: 0, role: "button"});
      group.append(node("polygon", {points}));
      const piece = node("text", {"class": "piece", y: 4});
      const arrow = node("path", {"class": "direction", d: "M-2,-4 L-2,-12 L-5,-12 L0,-18 L5,-12 L2,-12 L2,-4 Z"});
      group.append(arrow, piece, node("text", {"class": "tile-label", y: 19}, `T${tile.id}`));
      group.addEventListener("click", () => selectTile(tile.id));
      group.addEventListener("keydown", event => {
        if (event.key === "Enter" || event.key === " ") { event.preventDefault(); selectTile(tile.id); }
      });
      board.append(group);
      cells.set(tile.id, {group, piece, arrow});
    });
  }
  function effectiveStatus(tile) { return connected ? tile.status : "offline"; }
  function description(tile) {
    const status = effectiveStatus(tile);
    if (status === "offline") return tile.patternId ? `Laatste waarneming: patroon ${tile.patternId}. Geen actuele meting.` : "Geen actuele meting.";
    if (status === "calibration-needed") return "Meetbasis niet gereed.";
    if (status === "settling") return "Speelstuk wordt gemeten…";
    if (status === "uncertain") return "Patroon of richting is nog onzeker.";
    if (status === "empty") return "Lege tegel.";
    return `Patroon ${String(tile.patternId).padStart(2, "0")} · Facing ${directions[tile.facing]}`;
  }
  function render() {
    connection.textContent = connected ? "Verbonden met bord" : "Geen verbinding";
    connection.classList.toggle("live", connected);
    led.textContent = `Test leds op T${selected}`;
    led.disabled = !connected || actionBusy;
    audio.disabled = !connected || actionBusy || !state || !state.audio.ready || state.audio.busy;
    audio.textContent = state && state.audio.busy && connected ? "Geluid speelt…" : "Test geluid";
    if (!state) return;
    ensureCells();
    state.tiles.forEach(tile => {
      const cell = cells.get(tile.id), status = effectiveStatus(tile);
      cell.group.setAttribute("transform", `translate(${tile.x * 45},${tile.y * 26})`);
      cell.group.setAttribute("class", `hex ${status}${tile.id === selected ? " selected" : ""}`);
      cell.group.setAttribute("aria-label", `T${tile.id}: ${description(tile)}`);
      const known = tile.patternId !== null && (status === "known" || status === "offline");
      cell.piece.textContent = known ? String(tile.patternId).padStart(2, "0") : status === "uncertain" ? "?" : "";
      cell.arrow.style.display = known && Number.isInteger(tile.facing) ? "" : "none";
      cell.arrow.setAttribute("transform", `rotate(${(tile.facing || 0) * 60})`);
    });
    const fresh = connected ? state.tiles.filter(t => t.fresh).length : 0;
    const known = connected ? state.tiles.filter(t => t.status === "known").length : 0;
    counts.textContent = `${fresh}/37 actueel · ${known} herkend`;
    const tile = state.tiles.find(t => t.id === selected);
    title.textContent = `T${selected}`;
    detail.textContent = description(tile);
    calibration.textContent = !connected ? "Wacht op verbinding met het bord." :
      !state.calibration.loaded ? state.calibration.message :
      !state.calibration.baselineReady ? "Meetbasis niet gereed. Controleer het bord en de bestaande kalibratie." :
      `${state.calibration.patterns} fysieke patronen beschikbaar.`;
    const zones = document.getElementById("zones");
    zones.replaceChildren();
    state.zones.forEach(zone => {
      const element = document.createElement("span");
      element.className = `zone${connected && zone.online ? " online" : ""}`;
      element.textContent = `Z${zone.id}`;
      element.title = connected && zone.online ? "Actuele metingen" : "Geen actuele metingen";
      zones.append(element);
    });
  }
  function validate(next) {
    if (!next || next.application !== "might-and-ruin-rpg" || next.schemaVersion !== 1 ||
        !next.calibration || !next.audio || !Array.isArray(next.zones) || next.zones.length !== 7 ||
        !Array.isArray(next.tiles) || next.tiles.length !== 37) throw new Error("Onverwachte bordgegevens.");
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
    return next;
  }
  async function request(url, options) {
    const controller = new AbortController();
    const timeout = setTimeout(() => controller.abort(), 3500);
    try {
      const response = await fetch(url, Object.assign({cache: "no-store", signal: controller.signal}, options));
      const json = await response.json();
      if (!response.ok) throw new Error(json.error || "Bordverzoek mislukt.");
      return json;
    } finally { clearTimeout(timeout); }
  }
  async function poll() {
    try { state = validate(await request("/api/state")); connected = true; }
    catch (_) { connected = false; }
    render();
    setTimeout(poll, connected ? 400 : 1200);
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
  poll();
})();

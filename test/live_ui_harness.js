"use strict";
const assert = require("node:assert/strict");
const fs = require("node:fs"), vm = require("node:vm"), path = require("node:path");
const {webcrypto} = require("node:crypto");
const ROOT = path.resolve(__dirname, "..");
const clone = value => JSON.parse(JSON.stringify(value));

// Test-only DOM/HTTP boundaries. The production board and session scripts run unchanged.
class Element {
  constructor(tag = "div") {
    this.tagName = tag; this.children = []; this.attributes = {}; this.listeners = {};
    this.dataset = {}; this.style = {setProperty(name,value){this[name]=value;}}; this.hidden = false; this.disabled = false;
    this.className = ""; this._text = ""; this.value = "";
    this.classList = {
      toggle: (name, force) => {
        const values = new Set(this.className.split(/\s+/).filter(Boolean));
        const use = force === undefined ? !values.has(name) : force;
        if (use) values.add(name); else values.delete(name);
        this.className = [...values].join(" "); return use;
      },
      contains: name => this.className.split(/\s+/).includes(name)
    };
  }
  set textContent(value) {this._text = String(value);for(const child of this.children)if(child.parentElement===this)child.parentElement=null;this.children = [];}
  get textContent() {return this._text + this.children.map(node => node.textContent).join("");}
  append(...nodes) {for(const node of nodes){if(node.parentElement)node.parentElement.children=node.parentElement.children.filter(child=>child!==node);node.parentElement=this;this.children.push(node);}}
  prepend(...nodes) {for(const node of nodes.reverse()){if(node.parentElement)node.parentElement.children=node.parentElement.children.filter(n=>n!==node);node.parentElement=this;this.children.unshift(node);}}
  focus() {this.focused=true;}
  getBoundingClientRect() {return {left:0,top:0,width:600,height:300};}
  querySelectorAll(selector) {const match=n=>selector.split(',').includes(n.tagName);const found=[];const visit=n=>{for(const child of n.children){if(match(child))found.push(child);visit(child);}};visit(this);return found;}
  setPointerCapture() {this.captured=true;}
  hasPointerCapture() {return false;}
  releasePointerCapture() {}

  replaceChildren(...nodes) {this.textContent="";this.append(...nodes);}
  setAttribute(name, value) {
    this.attributes[name] = String(value);
    if (name === "id") this.id = String(value);
    if (name === "class") this.className = String(value);
    if (name.startsWith("data-")) this.dataset[name.slice(5)] = String(value);
  }
  getAttribute(name) {return this.attributes[name] ?? null;}
  addEventListener(type, handler) {(this.listeners[type] ||= []).push(handler);}
  async emit(type, extra = {}) {
    if (this.disabled) return;
    for (const handler of this.listeners[type] || []) await handler(Object.assign({target:this,preventDefault(){}},extra));
  }
}
function walk(node, predicate) {
  if (predicate(node)) return node;
  for (const child of node.children) {const match = walk(child, predicate); if (match) return match;}
  return null;
}
function fixture(active = false) {
  const geometry = fs.readFileSync(path.join(ROOT, "src/bord.cpp"), "utf8");
  const coords = name => geometry.match(new RegExp(`const int ${name}\\[NUM_TEGELS\\] = \\{([^}]+)\\}`))[1].match(/-?\d+/g).map(Number);
  const xs = coords("bordX"), ys = coords("bordY");
  const state = {
    application: "might-and-ruin-rpg", schemaVersion: 1,
    calibration: {loaded: true, baselineReady: true, patterns: 12}, audio: {ready: true, busy: false},
    zones: Array.from({length: 7}, (_, i) => ({id: i + 1, online: true})),
    tiles: Array.from({length: 37}, (_, i) => ({id: i + 1, x: xs[i], y: ys[i],
      fresh: true, status: "empty", patternId: null, facing: null})),
    session: {boot: "1234567890abcdef1234567890abcdef", generation: 0, me: 0, host: 0,
      controllers: 0, heroCount: 0, bindingHero: 0, bindingController: 0, heroes: []}
  };
  state.room = {id: "board-room-01", name: "De oefenkamer", floor: state.tiles.map(t => ({x:t.x,y:t.y})), doors: []};
  state.heroStats = {maxHp:100,damage:25};
  if (active) {
    Object.assign(state.session, {generation: 1, me: 1, host: 1, controllers: 2, heroCount: 2,
      heroes: [hero(1, 1, 7, 1, 0), hero(2, 2)]});
    Object.assign(state.tiles[0], {status: "known", patternId: 7, facing: 0});
  }
  state.combat={revision:1,phase:"setup",round:0,partySize:0,active:0,ap:0,attacked:false,block:"none",blockedActor:0,target:0,capacity:12,bindingEnemy:0,
    enemies:active?[3,4].map((id,i)=>({id,label:"G"+(i+1),type:"goblin-warrior",name:"Goblin Warrior",patternId:null,presence:"unbound",tile:null,facing:null,maxHp:30,hp:30,damage:10,target:0})):[],
    units:[],order:[],moves:Array(37).fill(0),attacks:active?[{target:3,damage:0},{target:4,damage:0}]:[],pending:null,
    last:{kind:"none",actor:0,target:0,amount:0,from:null,to:null,facing:null}};
  state.sd={ready:true,busy:false,allowed:true};return state;
}
function hero(id, controller = 0, pattern = null, tile = null, facing = null) {
  return {id, controller, patternId: pattern, tile, facing, lastTile: tile, lastFacing: facing,
    presence: pattern === null ? "unbound" : "present"};
}
function environment(state, storage = new Map(), options = {}) {
  const html = fs.readFileSync(path.join(ROOT, "phone-ui/index.html"), "utf8");
  const ids = [...html.matchAll(/\bid="([^"]+)"/g)].map(match => match[1]);
  const elements = Object.fromEntries(ids.map(id => [id, new Element()]));
  for(const match of html.matchAll(/<([a-zA-Z0-9]+)\b([^>]*\bid="([^"]+)"[^>]*)>/g)){
    const n=elements[match[3]];if(!n)continue;n.tagName=match[1];n.id=match[3];
    n.disabled=/\bdisabled(?:\s|=|$)/.test(match[2]);n.hidden=/\bhidden(?:\s|=|$)/.test(match[2]);
    for(const a of match[2].matchAll(/([\w-]+)="([^"]*)"/g))n.setAttribute(a[1],a[2]);
  }
  
  const listeners = {}, captureListeners = {}, timers = new Map(); let timerId = 0;
  const world = {state: clone(state), offline: false, requests: [], elements, storage, onAction: null,time:1000};
  const sandbox = {
    console, URLSearchParams, AbortController, Uint8Array,performance:{now:()=>world.time},
    crypto: webcrypto,
    localStorage: {
      getItem: key => {if (options.blockStorage) throw Error("storage blocked"); return storage.get(key) || null;},
      setItem: (key, value) => {if (options.blockStorage) throw Error("storage blocked"); storage.set(key, value);}
    },
    document: {body:new Element("body"),getElementById: id => elements[id] || Object.values(elements).concat([sandbox.document.body]).map(n=>walk(n,child=>child.id===id)).find(Boolean), createElement: tag => new Element(tag), createElementNS: (_, tag) => new Element(tag)},
    CustomEvent: class {constructor(type, value={}) {this.type = type; this.detail = value.detail;}},
    setTimeout: (callback, delay) => {timers.set(++timerId, {callback, delay,at:world.time+(delay||0)}); return timerId;},
    clearTimeout: id => timers.delete(id),
    confirm: () => true,
    addEventListener: (type, handler, options) => {const list=options===true||options?.capture?captureListeners:listeners;(list[type] ||= []).push(handler);},
    dispatchEvent: event => {for (const handler of listeners[event.type] || []) handler(event);},
    fetch: async (url, request = {}) => {
      const body = request.body ? Object.fromEntries(request.body.entries()) : {};
      world.requests.push({url, method: request.method || "GET", headers: request.headers || {}, body});
      if (world.offline) throw Error("offline");
      let response = {ok: true};
      if (url === "/api/state"||url.startsWith("/api/state?hero=")) response = clone(world.state);
      else if(url === "/api/trial/players"&&world.onPlayers)response=await world.onPlayers(body);
      else if(url === "/api/dungeon/start"&&world.onDungeon)response=await world.onDungeon(body);
      else if((url === "/api/sandbox/start"||url === "/api/sandbox/action")&&world.onSandbox)response=await world.onSandbox(url,body);
      else if(url === "/api/audio/volume" && world.onAudio)response=await world.onAudio(body);
      else if(url === "/api/dungeon/narration/skip" && world.onNarrationSkip)response=await world.onNarrationSkip(body);
      else if(url === "/api/combat/clock")response={now:world.time,boot:world.state.session.boot};
      else if (url === "/api/session/join") {
        if(world.onJoin)world.onJoin(body);else {world.state.session.me = 1; world.state.session.controllers = Math.max(1, world.state.session.controllers);}
        response = {ok: true, controller: 1};
      } else if((url === "/api/brakk/start"||url === "/api/brakk/restart"||url === "/api/brakk/new-test") && world.onBrakk)world.onBrakk(url,body);
      else if(url === "/api/trial/start" && world.onQuick)world.onQuick(body);
      else if(url === "/api/lobby/action" && world.onLobby)world.onLobby(body);
      else if (url === "/api/session/action" && world.onAction) world.onAction(body);
      else if (url === "/api/combat/action" && world.onCombat) world.onCombat(body);
      return {ok: true, json: async () => response};
    }
  };
  sandbox.window = sandbox; const context = vm.createContext(sandbox);
  for(const name of ["room.js","client-identity.js","camera.js","ui.js","board.js","session.js","combat.js","pregame.js","talents.js","equipment.js","quick-trial.js","trial-panel.js","world-layer.js","app.js"])
    vm.runInContext(fs.readFileSync(path.join(ROOT,"phone-ui",name),"utf8"),context,{filename:name});
  world.context = context;
  world.flush = async () => {
    for (let i = 0; i < 10; ++i) {
      await new Promise(resolve => setImmediate(resolve));
      for (const [id, timer] of [...timers]) if (timer.delay === 0) {timers.delete(id); timer.callback();}
    }
  };
  world.refresh = async () => {await context.rpgBoard.refresh(); await world.flush();};
  world.advance = async ms => {
    const until=world.time+ms;
    for(;;){const next=[...timers].filter(([,t])=>t.at<=until).sort((a,b)=>a[1].at-b[1].at)[0];if(!next)break;
      world.time=next[1].at;timers.delete(next[0]);await next[1].callback();await world.flush();}
    world.time=until;await world.flush();
  };
  world.find = (id) => elements[id] || Object.values(elements).concat([sandbox.document.body]).map(e=>walk(e,n=>n.id===id)).find(Boolean);
  // Model the browser boundary needed by full-screen pointer/click interception.
  world.input = async (target,type,extra={}) => {
    let stopped=false;const event=Object.assign({type,target,button:0,isPrimary:true,detail:1,
      preventDefault(){this.defaultPrevented=true;},stopPropagation(){stopped=true;},stopImmediatePropagation(){stopped=true;}},extra);
    for(const handler of captureListeners[type]||[]){await handler(event);if(stopped)break;}
    if(!stopped)await target.emit(type,event);
    return event;
  };
  world.profile = id => walk(elements["flow-content"],n=>n.dataset.profile===String(id));
  world.owner = id => walk(elements["flow-content"],n=>n.dataset.owner===String(id));
  world.ownHero = id => walk(elements["own-heroes"],n=>n.dataset.hero===String(id));
  world.enter = async () => {await world.flush();const b=world.find("join-game");if(b)await b.emit("click");await world.flush();};
  world.fireTimer = async delay => {for(const [id,t] of [...timers])if(t.delay===delay){timers.delete(id);await t.callback();}await world.flush();};
  world.tile = id => walk(elements.board, node => node.dataset.tile === String(id));
  world.piece = id => walk(world.tile(id), node => node.classList.contains("piece"));
  return world;
}


module.exports={environment,fixture,hero,walk,clone};

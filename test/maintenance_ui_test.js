"use strict";
const assert = require("node:assert/strict"), fs = require("node:fs"), vm = require("node:vm"), path = require("node:path");
const {webcrypto} = require("node:crypto");
const root = path.resolve(__dirname, "..");
class Element {
  constructor(tag = "div") {this.tagName = tag; this.children = []; this.listeners = {}; this.dataset = {}; this.attributes = {}; this.disabled = false; this.hidden = false; this.value = ""; this.files = []; this._text = "";}
  set textContent(text) {this._text = String(text); this.children = [];}
  get textContent() {return this._text + this.children.map(node => node.textContent).join("");}
  append(...nodes) {this.children.push(...nodes);}
  replaceChildren(...nodes) {this.children = nodes; this._text = "";}
  setAttribute(name, value) {this.attributes[name] = String(value);}
  addEventListener(name, callback) {(this.listeners[name] ||= []).push(callback);}
  focus() {}
  querySelectorAll(tag) {return this.children.flatMap(child => [...(child.tagName === tag ? [child] : []), ...child.querySelectorAll(tag)]);}
  async emit(name) {if (this.disabled) return; for (const callback of this.listeners[name] || []) await callback({preventDefault() {}, target: this});}
}
function environment(options = {}) {
  const html = fs.readFileSync(path.join(root, "phone-ui/maintenance.html"), "utf8");
  const elements = Object.fromEntries([...html.matchAll(/\bid="([^"]+)"/g)].map(match => [match[1], new Element()]));
  const storage = options.storage || new Map();
  const world = {elements, requests: [], storage, fail: false, onChunk: null, uploads: []};
  const state = {session: {boot: "1234567890abcdef1234567890abcdef", me: options.guest ? 0 : 1, host: 1}, sd: {ready: true, busy: false, allowed: true}};
  if (options.other) {state.session.me = 2; state.session.host = 1; state.sd.allowed = false;}
  const timers = new Map(); let timer = 0;
  const sandbox = {console, URLSearchParams, AbortController, Uint8Array, crypto: webcrypto,
    btoa: value => Buffer.from(value, "binary").toString("base64"),
    localStorage: {getItem: key => storage.get(key) || null, setItem: (key, value) => storage.set(key, value)},
    document: {getElementById: id => elements[id], createElement: tag => new Element(tag), documentElement: {}},
    setTimeout: (callback, delay) => {timers.set(++timer, {callback, delay}); return timer;}, clearTimeout: id => timers.delete(id),
    addEventListener() {},
    fetch: async (url, args = {}) => {
      const parsed = new URL(url, "http://board"), data = Object.fromEntries(args.body ? args.body.entries() : parsed.searchParams.entries());
      world.requests.push({path: parsed.pathname, data, headers: args.headers});
      let body = {ok: true}, status = 200;
      if (parsed.pathname === "/api/state") body = state;
      else if (parsed.pathname === "/api/session/join") {state.session.me = 1; body = {ok: true, controller: 1};}
      else if (parsed.pathname === "/api/sd/list") body = {ok: true, entries: data.path === "/rpg" ? [{name: "images", directory: true, size: 0}] : [], next: 1, more: false, capacity: 10000000, used: 4000};
      else if (parsed.pathname === "/api/sd/upload") {
        if (data.action === "begin") {world.uploads.push({name: data.name, bytes: [], token: world.uploads.length + 1}); body.token = world.uploads.length;}
        if (data.action === "chunk") {
          if (world.fail) {status = 507; body = {ok: false, error: "Disk write failed"};}
          else world.uploads.at(-1).bytes.push(Buffer.from(data.data, "base64"));
          if (world.onChunk) await world.onChunk();
        }
        if (data.action === "finish") world.uploads.at(-1).crc = data.crc;
        if (data.action === "cancel") world.uploads.at(-1).cancelled = true;
      }
      return {ok: status === 200, json: async () => JSON.parse(JSON.stringify(body))};
    }
  };
  sandbox.window = sandbox; const context = vm.createContext(sandbox);
  for (const name of ["client-identity.js", "maintenance.js"]) vm.runInContext(fs.readFileSync(path.join(root, "phone-ui", name), "utf8"), context, {filename: name});
  world.context = context; world.state = state;
  world.flush = async () => {for (let i = 0; i < 10; ++i) await new Promise(resolve => setImmediate(resolve));};
  return world;
}
const file = (name, bytes) => {const blob = new Blob([bytes]); return {name, size: blob.size, slice: (...args) => blob.slice(...args)};};
(async () => {
  const world = environment(); await world.flush(); const e = world.elements;
  assert.equal(e["upload-files"].disabled, false); assert.equal(e["current-path"].textContent, "/rpg");
  assert.equal(world.requests.filter(r => r.path === "/api/session/join").length, 0);
  const guest=environment({guest:true});await guest.flush();assert.equal(guest.requests.some(r=>r.path==="/api/session/join"),false);assert.equal(guest.elements["upload-files"].disabled,true);
  const key = world.context.rpgClient.key(); assert.match(key, /^[0-9a-f]{32}$/);
  await e["file-list"].querySelectorAll("button")[0].emit("click"); assert.equal(e["current-path"].textContent, "/rpg/images");
  e["folder-name"].value = "cards"; await e["folder-form"].emit("submit");
  assert(world.requests.some(r => r.path === "/api/sd/mkdir" && r.data.path === "/rpg/images" && r.data.name === "cards"));
  const binary = Buffer.alloc(9001); for (let n = 0; n < binary.length; ++n) binary[n] = n % 256;
  e["upload-files"].files = [file("binary.wav", binary), file("checksum.txt", Buffer.from("123456789")), file("empty.json", Buffer.alloc(0))];
  await e["upload-files"].emit("change"); await e["upload-start"].emit("click");
  assert.equal(world.uploads.length, 3); assert.deepEqual(Buffer.concat(world.uploads[0].bytes), binary);
  assert.equal(world.uploads[1].crc, String(0xcbf43926)); assert.equal(world.uploads[2].crc, "0");
  const chunks = world.requests.filter(r => r.data.action === "chunk"); assert.deepEqual(chunks.slice(0, 3).map(r => r.data.offset), ["0", "4096", "8192"]);
  assert(chunks.every(r => Buffer.from(r.data.data, "base64").length <= 4096));
  assert(world.requests.filter(r => r.data.action === "begin").every(r => r.data.path === "/rpg/images"));
  assert.match(e["sd-message"].textContent, /3 files uploaded/); assert.equal(e["upload-cancel"].disabled, true);
  assert.equal(e["upload-list"].children[0].dataset.result, "done");
  const refreshed = environment({storage: world.storage}); await refreshed.flush(); assert.equal(refreshed.context.rpgClient.key(), key);
  const other = environment({other: true}); await other.flush(); assert.equal(other.elements["upload-files"].disabled, true); assert.equal(other.requests.some(r => r.path === "/api/sd/list"), false);
  const failed = environment(); await failed.flush(); failed.fail = true;
  failed.elements["upload-files"].files = [file("a.bin", binary), file("b.bin", binary)]; await failed.elements["upload-files"].emit("change");
  await failed.elements["upload-start"].emit("click"); assert.equal(failed.uploads.length, 1); assert.equal(failed.uploads[0].cancelled, true); assert.equal(failed.uploads[0].crc, undefined);
  assert.match(failed.elements["sd-message"].textContent, /Disk write failed/);
  const cancelled = environment(); await cancelled.flush(); cancelled.onChunk = () => cancelled.elements["upload-cancel"].emit("click");
  cancelled.elements["upload-files"].files = [file("a.bin", binary)]; await cancelled.elements["upload-files"].emit("change");
  await cancelled.elements["upload-start"].emit("click"); assert.equal(cancelled.uploads[0].bytes.length, 1); assert.equal(cancelled.uploads[0].cancelled, true); assert.equal(cancelled.uploads[0].crc, undefined);
  console.log("Maintenance UI: shared phone identity, folder navigation/creation, sequential binary uploads, offsets/CRC, zero-length files, ownership, cancellation and failure handling passed");
})().catch(error => {console.error(error); process.exitCode = 1;});

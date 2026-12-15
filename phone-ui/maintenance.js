(function () {
  "use strict";
  const get = id => document.getElementById(id);
  const identity = window.rpgClient, chunkSize = 4096;
  let boot = "", permitted = false, remoteBusy = false, online = false;
  let path = "/rpg", next = 0, more = false, loading = false, uploading = false, cancelled = false;
  let files = [], rows = [], token = 0, uploadBoot = "";

  function message(text) {get("sd-message").textContent = text;}
  function controls() {
    const writable = online && permitted && !remoteBusy && !uploading && !loading;
    for (const id of ["refresh-files", "new-folder", "folder-create", "upload-files"]) get(id).disabled = !writable;
    get("folder-up").disabled = !writable || path === "/rpg";
    get("upload-start").disabled = !writable || !files.length;
    get("upload-cancel").disabled = !uploading || cancelled;
    get("more-files").disabled = !writable;
    get("back-to-game").setAttribute("aria-disabled", String(uploading));
    get("folder-name").disabled = !writable;
    for (const button of get("file-list").querySelectorAll("button")) button.disabled = !writable;
  }
  async function request(url, data, method = "POST") {
    const controller = new AbortController(), timer = setTimeout(() => controller.abort(), 15000);
    try {
      const args = new URLSearchParams(Object.assign({boot}, data));
      const response = await fetch(url + (method === "GET" ? "?" + args : ""), {
        method, cache: "no-store", signal: controller.signal,
        headers: {"X-RPG-Client": identity.key(), "X-RPG-Request": "1"},
        ...(method === "GET" ? {} : {body: args})
      });
      const body = await response.json();
      if (!response.ok || !body.ok) throw new Error(body.error || "The board rejected this request.");
      return body;
    } catch (error) {
      if (error.name === "AbortError" || error instanceof TypeError) throw new Error("Connection lost. The last result is uncertain; refresh before retrying.");
      throw error;
    } finally {clearTimeout(timer);}
  }
  function element(tag, text, className) {
    const node = document.createElement(tag); if (text !== undefined) node.textContent = text;
    if (className) node.className = className; return node;
  }
  function size(bytes) {
    if (bytes < 1024) return `${bytes} B`;
    const units = ["KB", "MB", "GB"]; let value = bytes / 1024, i = 0;
    while (value >= 1024 && i < units.length - 1) {value /= 1024; ++i;}
    return `${value.toFixed(value < 10 ? 1 : 0)} ${units[i]}`;
  }
  async function sync() {
    if (uploading || loading) return;
    try {
      if (!identity.key()) throw new Error("Allow local browser storage and reload this page to identify your phone.");
      const controller = new AbortController(), timer = setTimeout(() => controller.abort(), 10000);
      let state;
      try {
        const response = await fetch("/api/state", {cache: "no-store", signal: controller.signal, headers: {"X-RPG-Client": identity.key()}});
        if (!response.ok) throw new Error("Board unavailable."); state = await response.json();
      } finally {clearTimeout(timer);}
      if (!state.session || !/^[0-9a-f]{32}$/.test(state.session.boot) || !state.sd) throw new Error("This firmware does not provide SD management.");
      const changed = boot !== state.session.boot; boot = state.session.boot;
      online = true; remoteBusy = !!state.sd.busy; permitted = !!state.session.me && !!state.sd.ready && !!state.sd.allowed;
      const who = state.session.host || 1;
      get("sd-status").textContent = !state.sd.ready ? "SD unavailable. Check the card and restart the board." :
        !state.session.me || state.session.me !== who ? (state.quickTrial&&state.quickTrial.enabled?"Open Home and choose SD Files to connect this controlling phone.":"Choose Player 1 on Home to manage SD files. Opening this page does not join the game.") :
        !state.sd.allowed ? "Stop combat and finish piece linking first." :
        remoteBusy ? "An upload is active. Waiting…" : "SD ready · host phone";
      if (permitted && !remoteBusy && (changed || !get("file-list").dataset.loaded)) await loadFolder(false);
    } catch (error) {
      online = false; permitted = false; get("sd-status").textContent = error.message || "No connection to the board.";
    } finally {controls();}
  }
  async function loadFolder(append) {
    loading = true; controls();
    try {
      const listing = await request("/api/sd/list", {path, skip: append ? next : 0}, "GET");
      if (!Array.isArray(listing.entries)) throw new Error("Invalid folder listing.");
      const list = get("file-list"); if (!append) list.replaceChildren();
      for (const entry of listing.entries) {
        const row = element("div", undefined, "file-row");
        row.append(element("span", entry.directory ? "DIR" : "FILE", "file-kind"));
        const name = element(entry.directory ? "button" : "span", entry.name, "entry-name");
        if (entry.directory) {
          name.type = "button"; name.addEventListener("click", async () => {
            if (uploading || loading || !permitted || remoteBusy) return;
            const previous = path; path += "/" + entry.name;
            try {await loadFolder(false); message("");} catch (error) {path = previous; message(error.message);}
          });
        }
        row.append(name, element("span", entry.directory ? "" : size(entry.size), "file-size")); list.append(row);
      }
      if (!list.children.length) list.append(element("p", "This folder is empty.", "muted"));
      list.dataset.loaded = "1"; next = listing.next; more = listing.more;
      get("more-files").hidden = !more; get("current-path").textContent = path;
      get("sd-capacity").textContent = `${size(listing.capacity - listing.used)} free · ${size(listing.capacity)} total`;
    } finally {loading = false; controls();}
  }
  function crc32(state, bytes) {
    for (const byte of bytes) {state ^= byte; for (let bit = 0; bit < 8; ++bit) state = (state >>> 1) ^ (0xedb88320 & -(state & 1));}
    return state >>> 0;
  }
  function base64(bytes) {let text = ""; for (const byte of bytes) text += String.fromCharCode(byte); return btoa(text);}
  function setResult(index, text, result) {
    rows[index].status.textContent = text; rows[index].row.dataset.result = result || "pending";
  }
  function selectFiles() {
    files = Array.from(get("upload-files").files); rows = []; get("upload-list").replaceChildren();
    get("selection-count").textContent = files.length ? `${files.length} file${files.length === 1 ? "" : "s"} · ${size(files.reduce((n, file) => n + file.size, 0))}` : "No files selected";
    for (const file of files) {
      const row = element("li", undefined, "transfer-row"), detail = element("div", undefined, "transfer-status");
      const status = element("span", "Queued"), progress = element("progress");
      progress.max = Math.max(1, file.size); progress.value = 0; progress.setAttribute("aria-label", `Upload ${file.name}`);
      detail.append(status, element("span", size(file.size))); row.append(element("div", file.name, "transfer-name"), detail, progress);
      get("upload-list").append(row); rows.push({row, status, progress});
    }
    message(""); controls();
  }
  async function uploadFiles() {
    if (uploading || !permitted || remoteBusy || !files.length) return;
    uploading = true; cancelled = false; token = 0; uploadBoot = boot; controls(); message("");
    let index = 0;
    try {
      const target = path;
      for (; index < files.length; ++index) {
        if (cancelled) throw new Error("Upload cancelled.");
        const file = files[index]; let offset = 0, crc = 0xffffffff;
        rows[index].progress.value = 0; setResult(index, "Starting…");
        const begin = await request("/api/sd/upload", {action: "begin", path: target, name: file.name, size: file.size});
        if (!Number.isInteger(begin.token) || begin.token < 1 || begin.token > 4294967295) throw new Error("Invalid upload token.");
        token = begin.token;
        while (offset < file.size) {
          if (cancelled) throw new Error("Upload cancelled.");
          const bytes = new Uint8Array(await file.slice(offset, offset + chunkSize).arrayBuffer());
          if (!bytes.length) throw new Error("The selected file could not be read.");
          await request("/api/sd/upload", {action: "chunk", token, offset, data: base64(bytes)});
          crc = crc32(crc, bytes); offset += bytes.length;
          rows[index].progress.value = offset; setResult(index, `${Math.floor(offset / Math.max(1, file.size) * 100)}% · uploading`);
        }
        if (cancelled) throw new Error("Upload cancelled.");
        setResult(index, "Verifying…");
        await request("/api/sd/upload", {action: "finish", token, crc: (crc ^ 0xffffffff) >>> 0});
        token = 0; rows[index].progress.value = Math.max(1, file.size); setResult(index, "Complete · verified", "done");
      }
      message(`${files.length} file${files.length === 1 ? "" : "s"} uploaded to ${target}.`);
    } catch (error) {
      if (index < rows.length) setResult(index, cancelled ? "Cancelled" : "Failed", "error");
      for (let n = index + 1; n < rows.length; ++n) setResult(n, "Not uploaded");
      message(error.message || "Upload failed.");
    } finally {
      if (token && boot === uploadBoot) {try {await request("/api/sd/upload", {action: "cancel", token});} catch (_) {/* Server timeout cleans abandoned transfers. */}}
      token = 0; uploading = false; remoteBusy = false; controls();
      try {await loadFolder(false);} catch (error) {online = false; message(error.message);}
      await sync();
    }
  }
  get("upload-files").addEventListener("change", selectFiles);
  get("upload-start").addEventListener("click", uploadFiles);
  get("upload-cancel").addEventListener("click", () => {cancelled = true; controls();});
  get("refresh-files").addEventListener("click", async () => {try {await sync(); if (permitted && !remoteBusy) await loadFolder(false);} catch (error) {message(error.message);}});
  get("more-files").addEventListener("click", async () => {try {await loadFolder(true);} catch (error) {message(error.message);}});
  get("folder-up").addEventListener("click", async () => {
    const previous = path; path = path.slice(0, path.lastIndexOf("/")) || "/rpg";
    try {await loadFolder(false); message("");} catch (error) {path = previous; message(error.message);}
  });
  get("new-folder").addEventListener("click", () => {get("folder-form").hidden = false; get("folder-name").focus();});
  get("folder-cancel").addEventListener("click", () => {get("folder-form").hidden = true;});
  get("folder-form").addEventListener("submit", async event => {
    event.preventDefault(); if (!permitted || uploading || loading || remoteBusy) return;
    loading = true; controls();
    try {await request("/api/sd/mkdir", {path, name: get("folder-name").value}); get("folder-form").hidden = true; get("folder-name").value = ""; await loadFolder(false); message("Folder created.");}
    catch (error) {message(error.message);} finally {loading = false; controls();}
  });
  get("sd-fullscreen").addEventListener("click", async () => {
    try {if (!document.fullscreenElement && document.documentElement.requestFullscreen) await document.documentElement.requestFullscreen(); else if (document.exitFullscreen) await document.exitFullscreen();} catch (_) {}
  });
  window.addEventListener("beforeunload", event => {if (uploading) {event.preventDefault(); event.returnValue = "";}});
  get("back-to-game").addEventListener("click", event => {if (uploading) event.preventDefault();});
  async function poll() {await sync(); setTimeout(poll, 3000);}
  controls(); poll();
}());

(function () {
  "use strict";
  const storageKey = "might-and-ruin-rpg.client.v1";
  const tokenPattern = /^[0-9a-f]{32}$/;
  let key = "", storageError = "";
  try {
    key = localStorage.getItem(storageKey) || "";
    if (!tokenPattern.test(key) || /^0+$/.test(key)) {
      if (!window.crypto || !window.crypto.getRandomValues) throw new Error("Browser identity is unavailable.");
      do {
        const bytes = new Uint8Array(16); window.crypto.getRandomValues(bytes);
        key = Array.from(bytes, value => value.toString(16).padStart(2, "0")).join("");
      } while (/^0+$/.test(key));
      localStorage.setItem(storageKey, key);
    }
    if (localStorage.getItem(storageKey) !== key) throw new Error("Browser identity could not be saved.");
  } catch (_) {
    key = "";
    storageError = "Allow local browser storage and reload this page so the board can identify this browser.";
  }
  window.rpgClient = {key: () => key, error: () => storageError};
}());

# Boss Trial 02 — Fullscreen correction 01

Reported regression: the simplified placement screen hid the old application header, including its fullscreen button, but had no button of its own. The shared fullscreen function was still present.

The quick placement screen now has Full Screen alongside Start and SD Files. It uses the existing shared fullscreen function directly from the click, requests navigation UI to hide, switches to Exit Full Screen when active and supports exiting. It remains usable without starting the fight or joining a player. Browser refusals are shown in the placement status instead of being hidden with the legacy header. Fullscreen acts on the whole document, so switching from placement to the fight does not intentionally exit it.

The combat/menu fullscreen controls are retained. The UI test boundary now resolves dynamically created element IDs as the actual DOM does; quick placement tests cover entering, exiting, a browser refusal and the absence of network/game actions during fullscreen.

No game rules, source images/SD files, physical recognition, calibration/NVS, CAN, wiring, geometry or firmware identifiers change. Serial identification stays `RPG | UI=BOSS-02 | HEROES=1-4`. No dependency installation, build, upload, commit or push is performed by the installer.

Software verification covers JavaScript syntax, quick placement and existing fullscreen/skill-panel behavior. This is not a real phone/browser or ESP32 test. After applying and rebuilding/flashing normally, refresh the page on the controlling phone and tap Full Screen on the placement screen. Verify that navigation disappears and Exit Full Screen restores the normal view; report any actual refusal shown by the page.

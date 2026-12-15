# Brakk UI01 — turn portrait repair01

13 December 2026. Repair the clipped hero/enemy portraits reported in the real
phone turn strip. Leading source: exact delivered Brakk UI01, 206 known files,
on RPG main `4bfea7aabc3694e2399a3e86511c843cc96d9ca2` plus local patches.
The approved layout, button sizes, NOW/NEXT, tabs, art and all game rules remain.

## Proven cause and repair

The DOM correctly sets the letter token hidden when a portrait is available.
Two CSS declarations in board.css and trial-panel.css used display:grid with
!important. Their stronger selectors overrode the shared [hidden] declaration.
Both portrait and letter occupied a single narrow button. Native browser
measurement reproduced this: the hero image started 7.5px outside its button.
The actual phone photo showed the same overlapping B/R fallback letters.

Remove only those two unnecessary !important flags. Ordinary fallback tokens
keep their existing grid style; genuinely hidden tokens now obey the common
hidden rule. Available images remain centered and contained in their buttons.
On an image error, the existing handler still hides the failed image and shows
only the fallback. No new layout, dimensions, controls or image assets.

## Checks

A real computed-CSS/geometry test failed on the original CSS, then passed at
844×390, 667×320 and 782×306. Both loaded portraits fit within their buttons and
hidden tokens have display:none and zero width. A real 404 image load separately
confirmed that only the fallback remains visible and contained.
The reusable browser assertion is test/turn_portrait_browser_test.js; it does
not change game state and is not embedded in firmware. The test driver uses the
installed QtWebEngine/Chromium83 with the existing test-only replaceChildren
shim; it is not an Android screenshot or a physical phone test.

Existing Node UI checks passed for the Brakk layout/owned heroes, timing/hit
feedback, retained boss panel, audio sliders and fullscreen. C++ game/audio,
recognition, hardware, geometry, CAN, NVS/calibration, SD assets and PlatformIO
are byte-identical to UI01; no new native engine or ESP32 build was run here.
Installer safety checks separately cover source preflight, external backups,
idempotency, interruption/rollback and concurrent changes.

## Install and one physical check

Run might_and_ruin_rpg_brakk_ui_01_turn_fix_01.py from the RPG project root.
It checks every affected file and unchanged source guard before writes, stops
on unexpected contents, verifies backups outside the project and is safe to
rerun. --check is read-only. No dependencies, build/upload, filesystem upload,
SD/NVS writes, commit or push are performed.

After your own Build/Upload, refresh the phone and start the same Brakk trial.
Look only at the NOW/NEXT row: Brakk and Raider must each show the full hex
portrait, without an additional letter token alongside. The startup banner
remains UI=BRAKK-UI-01. No SD upload or recalibration is required.

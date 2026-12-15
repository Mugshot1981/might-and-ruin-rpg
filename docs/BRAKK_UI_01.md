# Brakk UI01 — personal character panel

Approved visual increment, 12 December 2026. Joas approved the final concept
with Combat / Inventory / Talents and asked to implement it in the current Brakk
game. Leading source: exact locally delivered Brakk Timing01 above RPG main
`4bfea7aabc3694e2399a3e86511c843cc96d9ca2`. The installer also accepts the exact
prior Audio Mixer01 and includes the already approved/delivered Timing01 only
where it has not yet been applied. No dependency, native firmware build/upload,
filesystem upload, SD/NVS change, commit or push is performed.

## Approved reference and implementation boundary

The approved concept is preserved unchanged as
[brakk_ui_01.png](style-reference/brakk_ui_01.png). It is a design reference,
not a screenshot of a running phone. Its SHA256 is `8dff6071180a631d826f68139cbfd4af0603e2e5574782f6bc544b9f45eebeec`.
The original style HTML, art masters, portraits, skill images, fonts and SD
paths remain unchanged. The concept PNG is documentation only and is not embedded
in firmware or served as a game image.

Inventory and Talents receive their navigation positions as disabled controls;
their systems have not been built. Four empty ability housings indicate future
capacity. They are noninteractive and do not claim new available skills.
Only Weapon Strike and Faultline exist for this Brakk increment. The existing
Solar portrait remains the explicitly temporary Raider artwork from the concept.
A separate Raider illustration is not part of this implementation.

## Hierarchy and controls

* Your own inspected hero stays in a fixed left card: approved portrait, name,
  current/max HP, HP bar and AP pips. The character is not replaced by an active
  enemy. Outside that hero's activation, AP displays a dash; enemy AP never
  appears as the hero's AP. Missing portraits use a letter fallback without
  treating an unavailable image as a new character identity.
* The compact top strip has Combat, Inventory and Talents, round, the real
  initiative sequence and the existing Full Screen / Menu. No game title or
  duplicate Combat/AP heading in this view. The displayed sequence rotates to
  the active living actor: NOW first, NEXT second. The engine's initiative,
  turns and random values do not change. Longer queues remain scrollable.
* The smaller right card shows an enemy's actual name and HP. Initially it is
  the only/first available enemy. Tapping an enemy portrait in the turn strip
  inspects locally, without an API action, target change in the engine or AP
  cost. A new enemy activation/announcement automatically shows its acting
  enemy. While an intent, motion or placement request is active, that instruction
  retains priority over inspecting a different enemy.
* Six square skill positions remain in one row. The same compact size is used
  with two skills; the first two use their existing SD images. Normal skill
  labels are hidden visually and retained as accessible names. Mouse hover or
  500ms touch hold explains. During timing the selected skill clearly shows
  STRIKE or SLAM. Original press timestamps, clock correction, AP/cooldowns,
  three-cycle expiry, gradients and critical window remain.
* End Turn is separate at lower right. Its touch height is 44px and its area is
  smaller than one skill icon at the checked viewports. Its existing server
  authorization, one offensive action and timing/motion/offline/menu guards
  remain. The action row has a stable vertical position across hero turns,
  enemy announcements and physical placement requests.
* Enemy skill name/icon, intended target and placement/facing commands now
  appear inside that enemy card. The central prompt retains complete recovery
  and placement information. No oversized central enemy announcement obscures
  the skill row. Actual damage/critical popups remain large and use real events.

There is no digital board map during Brakk combat. Physical movement/facing and
uncertain readings retain their existing sensor-confirmed engine behavior.
No on-phone movement controls or manual confirmation bypass is introduced.

## Shared code and retained game paths

`ui.js` remains responsible for character identity and HP presentation and now
provides the shared unit portrait lookup. `app.js` retains the menu/header and
turn inspection. `trial-panel.js` retains skill input, clock handling, costs and
feedback presentation; the new personal layout is selected only for
`brakk-trial-01`. The scoped CSS in `trial-panel.css` leaves retained boss and
legacy layouts intact. All UI resources reuse existing firmware text embedding;
no PlatformIO configuration change or new SD upload is needed.

Owned hero switching remains available with multiple heroes. During an active
Brakk timing skill, hero-switch controls retain the timing actor so the press
button cannot disappear. Foreign heroes cannot be taken over. The general
1–4 hero API and retained multihero/boss UI paths remain covered by regressions.
This increment does not restore a new player-count setup in the quick Brakk trial.

The two audio volumes, mixer, ambient loop and six attack WAVs are unchanged.
The earlier physical confirmation covers concurrent ambience/effects and separate
volumes; the loop seam and this new UI are still physical acceptance items.
CAN, hardware pins, wiring, geometry, calibration/NVS, corrections, recognition
margins, low-level LED code and game rules are preserved.

## Install and identity

Run `might_and_ruin_rpg_brakk_ui_01.py` from the existing RPG project root. Every
affected file and unchanged source guard is checked before writes. Unknown
contents stop the script. Backups are verified outside the project; reruns and
known partial application are safe. `--check` writes nothing.

After your own Build/Upload and refreshing the phone expect:
`RPG | UI=BRAKK-UI-01 | HEROES=1-4`, milestone `brakk-ui-01`.
The combat scenario identifier stays `brakk-trial-01`. Keep the existing SD
images/audio; the reference PNG is only for project documentation.

## Verification boundaries

Host C++/HTTP regressions cover the retained engine, APIs, timing, audio and
recognition. Node DOM tests cover the own-character anchor, six positions,
portrait order, independent enemy inspection, automatic acting-enemy display,
AP ownership, native API damage/HP, help and timestamped SLAM, multiple owned
heroes, timing actor retention, disabled future tabs, offline/menu guards and
existing boss/legacy UI. The test DOM now models native node moves correctly;
reparenting a component no longer duplicates it in test traversal.

Additional geometry checks use an installed QtWebEngine / Chromium83 engine,
real CSS/JS and native API fixtures at 844×390, 667×320 and 782×306. They cover hero,
enemy announcement and physical-placement states, square >=44px skill positions,
loaded SD-export images, a separately smaller >=44px End Turn, stable action-row
position, card spacing and viewport containment. This older engine uses a
test-only shim for the existing replaceChildren API; it is not installed into
the product. Pixel screenshot capture is unavailable in that headless renderer;
these are browser geometry/DOM checks, not a visual Android acceptance.

No native ESP32 build/upload or actual Android/physical-board UI test is claimed.
Installer safety checks separately verify known sources, external backups,
idempotency, partial installation, refusal and rollback/concurrent edits.

## One physical acceptance run

Place only Brakk01 on T19 facing T23 and Raider10 on T23 facing T19. Start the
trial on the phone in landscape and use Full Screen. During Brakk's turn check
his fixed left identity/HP/AP and the six square positions; hold Faultline for
help, close it, then use SLAM once. On the Raider's next activation check that
Brakk remains left, NOW moves to the enemy, the right card announces Weapon
Strike with its icon/target and Brakk's AP shows a dash. Follow any physical
placement/facing instruction before the enemy acts. Return to your turn and
use the separate End Turn button.

Report the most disruptive remaining UI issue: readability, small-screen fit,
turn/owner confusion, input clarity or announcement visibility. Check that the
skill buttons retain their positions and that damage numbers/HP still agree.

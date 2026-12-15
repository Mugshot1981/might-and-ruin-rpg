# Loot01 verification — 14 December 2026

Source basis:299exact delivered Inventory02 files, known RPG main checkpoint
`4bfea7aabc3694e2399a3e86511c843cc96d9ca2` plus the installed local patch chain.
The baseline is checked by SHA256; the new installer guards unchanged baseline
files and checks every affected/new path before its first write.

## Software

`python3 tools/check_host.py` passed on the final production source:56C++11
suites with `-Wall -Wextra -Werror`,22Node behavior suites, JavaScript syntax and
offline/source-art/runtime-asset hash checks. Hardware, network, clock and SD
boundaries use host substitutes. These are host checks, not an ESP32 build.

New checks cover the actual18item pools and the agreed20%extra/1%Rare cascade
with a deterministic million-roll distribution; equal item selection;0starter
Ward; Ward charms and either ring slot; junk refusal; exact-copy discard and
item conservation. Ground loot tests cover full bags, gold collection, retained
rare items, freed space, whole-board certainty, duplicated pieces, once-per-life
rolls and repeated polls, reward/AP/HP/XP preservation, and restart lifecycle.
The dedicated pickup fixture uses a synthetic completed kill to isolate guards;
the real HTTP grind suite resolves six actual combat waves and once-only18gold.

Actual HTTP checks exercise owner/boot/generation/revision and captured item/slot
refusals, combat locks, drag/move/equip/unequip/discard, new-test reset and retained
restart state. Production JavaScript consumes actual HTTP snapshots. Explicit
UI-only bag/receipt fixtures additionally cover qualities, Ward details, confirmed
and cancelled discard, offline and combat guards, full-bag message and real
3000ms receipt configuration. Breach is absent before learning, appears when
learned, remains on cooldown when appropriate and disappears after a fresh reset.
Saved six-slot layouts and level2+ prepared builds remain compatible.

The new trial loot path also passed AddressSanitizer and UndefinedBehaviorSanitizer.
Leak detection was disabled in the host environment. This is not an ESP32 heap
or HTTP-task stack measurement.

## Native browser

Native QtWebEngine Chromium checked844×390 and667×320 CSS pixels with unmodified
production scripts/styles and a test-only loopback bridge to the actual compiled
HTTP API. Real API tests cover chosen-cell mouse/touch PointerEvent drag,
reorder, invalid/outside conservation, combat lock, existing gold receipt,
actual enemy/recovery instruction docking and Talents navigation. Each view has
24separate targets at least44×44px inside the viewport. Direct native clicks
also learn the actual Breach talent and display its skill icon without reload.

Separate, explicitly synthetic UI bag/full-bag/item-receipt fixtures check exact
approved colors and frame masks, all18loaded128px SD WebPs, the Ward item card,
44px Discard/cancel, readable full-bag message and centered once-only rare receipt.
These synthetic views do not prove an actual rare drop. Native render exports
were inspected, including the unchanged anonymous anatomical body and the new
quality frames. Simulated PointerEvents are not a physical Android touch test.

## Delivery

The safe installer is checked for exact package bytes/external backups,
idempotency, unknown/extra/missing/protected/new source refusal, symlinks, wrong
repository/branch/checkpoint, check-only mode, known partial application, early
and late write failures with rollback, concurrent-edit preservation, backup
failure and corrupt payload refusal. The SD ZIP contains only the18new runtime
WebPs and README. Every runtime image is compared byte-for-byte to the tested
source/manifest. Original PNG artwork is retained in project art references,
not embedded in firmware or copied to physical SD.

No dependency installation, ESP32 build, firmware upload, physical SD/NVS write,
Git commit/push or physical-board/Android acceptance test was performed. CAN,
hardware, sensing, calibration/corrections, recognition margins, geometry,
low-level LED driver, audio, AI and skill formulas remain byte-identical to the
baseline. PlatformIO also remains identical. The shared engine core change adds
only the Ward assignment alongside existing earned equipment totals.

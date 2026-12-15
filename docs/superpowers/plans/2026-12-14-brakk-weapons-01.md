# Brakk Weapons01 Implementation Plan

> Execute inline under executing-plans, with self-review. User forbids unapproved agents, commits/pushes/dependencies/ESP32 build/flash/realSD/NVS writes. Their approved scope supersedes repeated skill approval gates.

**Goal:** test the agreed bow and stacked healing potions in the existing earned arena, including loot/prompt fixes.
**Architecture:** shared equipment owns IDs/quantities; engine owns spending/selection/damage; HTTP/UI reflect actual state. Focused bow module plus existing feedback.
**Tech Stack:** existing C++11/Arduino, browser JavaScript/CSS, SD WebP, Python safe installer.
**Spec:** docs/superpowers/specs/2026-12-14-brakk-weapons-01-design.md

## Global Constraints
Exact Loot01 baseline; preserve old melee/skills/prepared/boss/multihero paths. No hardware/CAN/geometry/calibration/NVS/audio-driver/PlatformIO edits. Manual installer/SD delivery. Three logical parts only.

## Review Focus
- Stack moves/discard/consume retain quantities and reject stale/owner/combat requests.
- Target lift cannot accept a wrong piece, duplicates, unknown tile or moved/facing-changed return.
- Bow timeout/late/duplicate presses spend once and preserve actual crit window/defense.
- Switching weapon updates existing bar/help/range without inventing skills or changing learned state.
- Test kit grants once; run restart/waves cannot refill; new validated test resets correctly.

### Task1: Equipment, stack, potion and test kit
Files: include/equipment.h,src/equipment.cpp,src/combat_equipment.cpp,src/combat_engine.cpp,src/combat_http.cpp,src/skill_http.cpp;test/weapons_equipment_test.cpp,test/weapons_http_test.cpp.
Interfaces: itemIDs23Bow/24Potion, bag quantities, consumePotion(controller,actor,slot,item,revision), basicWeapon(actor), rangedAttack(actor).
- [x] RED: real quantity/merge/swap/use/test-kit/fullHP/AP/owner/physical guards.
- [x] Implement shared model, guarded engine/HTTP and JSONv3 quantities/weapon metadata.
- [x] GREEN targeted equipment/HTTP; maintain existing paths.

### Task2: Bow selection/timing/feedback and weapon/potion UI
Files: new src/bow_attack.cpp,include/bow_attack.h; integrate combat_engine/combat_skills/brakk_skills/brakk_feedback/skill_http,phone-ui combat/equipment/trial-panel, quick setup; test/bow_attack_test.cpp,test/weapons_ui_test.js.
Interfaces: same skillID1 with ranged run flag/Aim phase; server-confirmed lift/return, range/trace/timing metadata; SD icons.
- [x] RED: forward cone/LOS and exact physical selection, timing boundaries/crit/timeout/transport/one-action accounting, dynamic UI/stack controls.
- [x] Implement focused bow logic, existing feedback/state/validators/UI.
- [x] GREEN actual host/API and native browser (mouse/touch/read-only instruction preserved).

### Task3: Loot and prompt fixes, assets and delivery
Files: src/loot.cpp,phone-ui/trial-panel.js plus new art/SD manifests/docs; safe Python installer derived reviewed Loot01 helpers.
- [x] RED then GREEN exact changed rarity distribution and Move [name] without coordinate/facing prose.
- [x] Two generated PNGs mechanically export128px RGBA WebP; validate asset routes/hash/SD-only.
- [x] Full host suite, focused memory sanitizer, native browser, self-review; safe installer20+checks, exact package equality and SD ZIP validation.
- [x] Save installer+SD ZIP and report exact execution command/one physical acceptance flow. No native ESP32 or board claims.

## Verification record

- All C++ cases in full_host4 completed successfully; its first Node run exposed an obsolete whole-banner assertion that counted the hidden portrait fallback. The test now checks the actual instruction title. All Node checks then passed against the full_host4 actual HTTP snapshots; C++ sources/headers/stubs were unchanged.
- New bow target/timing guards, potion engine and stack-limit tests pass AddressSanitizer and UndefinedBehaviorSanitizer. LeakSanitizer cannot run under the executor tracer; no leak-check claim.
- Native Qt Chromium passed844×390 and667×320 using the real production API. Test-only replaceChildren and explicit-edge CSS compatibility cover features missing in this older engine; production CSS/assets stay unchanged. Bow/potion art and anatomical inventory were visually inspected in exported browser PDFs.
- Safe installer:20cases, including all-file preflight, wrong repo/branch/commit, external backups, unknown source/symlinks, idempotency, partial application, concurrency and rollback. No ESP32 build or physical-board test.

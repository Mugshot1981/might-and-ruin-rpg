# Brakk Inventory02

Approved14 December2026 after the interactive preview. Base: exact delivered Equipment01 over RPG main `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`. The local patch chain is authoritative; this patch does not imply it has been pushed to GitHub.

## Approved result

Equipment stays left and the ten-slot bag stays right in the existing landscape phone UI. The anonymous faceless pewter body is a universal equipment guide for all heroes. It is not Brakk. The existing actual character portrait/name and turn order remain in the navigation. Slots follow head, chest, waist, legs and feet; hands are near the hands and other accessories have fine location guides. Frames and the body use the exact approved painted assets. The preview is preserved at `docs/style-reference/inventory_preview_02.html` as documentation, not live game data.

Drag an item to move it. Gear to bag uses the exact selected cell; bag to gear checks its gear slot. Bag to bag reorders/swaps. Occupied compatible destinations swap atomically; an incompatible or outside drop leaves everything unchanged. Tap inspects with an explicit Close. The former Equip/Unequip buttons are removed from the UI; the older API actions remain compatible. Keyboard Space picks up, Enter drops and Escape cancels.

The server remains authoritative for ownership, boot, generation, combat revision, item compatibility and action/physical locks. There is no optimistic inventory mutation. A revision/context change, disconnect, tab change or lost pointer cancels the gesture. Equipment can be inspected during combat and enemy activity, but can change only between fights under the existing rules. The same actual physical instruction moves into the bag footer while Inventory is open, preserving its name/portrait/destination/facing and higher-priority recovery text. Other views retain their existing instruction location.

## Stats and shared behavior

Weapon Damage, Armor and Ward show the actual engine values. Existing starter items remain Fighting Stick20WD, Simple Tunic5Armor, Worn Trousers3Armor and Simple Shoes2Armor:20WD/10Armor together. Naked Armor remains0; no new unarmed attack. Ward remains the existing profile value10. These items have no Ward property; this increment adds no item Ward, armor training or balance changes. Prepared Practice/Combat values and non-Brakk/boss/legacy paths remain as in Equipment01.

The shared character bank owns14gear slots and10bag cells separately from per-run gold. Transactions preserve every item and change equipment/combat sequence once on success. HP/AP/cooldowns/XP/talents/gold/Ward do not change through item movement. The previous RAM lifecycle, waves/rest/heal, actual kill rewards and green loot hexes remain unchanged. Reading Talents and all talent rules remain unchanged.

The real gold event now shows the same short notice at the center of the screen with a painted money pouch. Its existing3000ms duration, actual gold delta and once-only sequence tracking remain unchanged. There are no preview/demo controls in the production UI.

## Three implementation parts

1. `phone-ui/equipment.js` and the Inventory section of `trial-panel.css`: anatomical equipment, painted frames, real Armor/Ward, pointer/keyboard drag and inspect. Existing `trial-panel.js` docks the same physical instruction during Inventory only.
2. Shared `equipment.cpp`: exact-source/destination atomic swap. `combat_equipment.cpp`, `combat_http.cpp` and `skill_http.cpp` reuse the existing permission/API/derived-stat path; `combat.js` checks Ward against the actual unit. No physical-board or combat-rule implementation changes.
3. Center the existing loot notice and add the approved pouch. Add only3SD images/routes/manifests, their preserved originals, documentation and tests. Existing image/font assets remain unchanged. PlatformIO and hardware/audio/calibration/CAN/NVS/recognition/geometry/LED-output files are unchanged.

## Installation and physical acceptance

The safe Python installer requires the exact installed Equipment01 source on RPG main at checkpoint4bfea7a. It checks every affected and guarded source before any write, rejects unknown contents, puts backups outside the project, resumes known partial installs and is safely rerunnable. It does not install dependencies, build/flash firmware, write the physical SD/NVS, commit or push.

Run the delivered installer from the RPG project folder. Use your existing Build/Upload process, copy the3new image files from the SD ZIP's `rpg/images/` into the SD's existing `/rpg/images/`, keep existing content, and refresh the phone. Expected startup: `RPG | UI=BRAKK-INVENTORY-02 | HEROES=1-4`; `/api/state` milestone `brakk-inventory-02` identifies the loaded firmware only. Source, compiled build, flashed firmware and SD files remain separate versions until individually checked.

One acceptance check: finish a wave, open Inventory, drag Simple Tunic into any chosen empty bag cell and back onto Chest. The item must use that exact cell, occupancy0→1→0, Armor10→5→10 and Ward10 throughout; gold/talent points must stay unchanged. Report the result before the next change.

## Verification boundary

The delivery report distinguishes source/asset checks, host logic/API/Node tests, native browser DOM/layout/PointerEvent tests and installer safety fixtures. Native pointer events and simulated board observations do not replace a real Android touch or physical board test. No ESP32 build or flash is performed in this step.

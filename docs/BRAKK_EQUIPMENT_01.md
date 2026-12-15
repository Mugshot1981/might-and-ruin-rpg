# Brakk Equipment01

Approved:14 December2026. Source: delivered Feedback01 over RPG main4bfea7a.

## Starting equipment and actual stats

| Slot | Item | Weapon Damage | Armor |
| --- | --- | ---: | ---: |
| Main hand | Fighting Stick |20|0|
| Chest | Simple Tunic |0|5|
| Legs | Worn Trousers |0|3|
| Feet | Simple Shoes |0|2|
| Total | Four equipped items |20|10|

Head, Shoulders, Wrists/Bracers, Hands, Waist, Neck, Back, Ring1, Ring2 and Off hand begin empty. Every character's shared starter bank uses this same set. A physical miniature/name does not supply armor or proficiency. Removing all clothing gives0Armor. The stick's handedness and future armor unlocks remain undesigned. The catalogue labels the starter clothing Light armor without adding a new proficiency system.

The active integration is the earned Brakk Minion Run. Prepared Practice/Combat test profiles retain their existing fixed weapon20/22 and Armor40 statistics; they do not overwrite or use the earned loadout. Their existing inventory/profile presentation remains separate. Current Brakk test Raider/Minion attack power changes20→15. At ordinary frontal strength,15 against Armor10 rounds to14 HP loss; the old20 against Armor40 also rounded to14. Other enemy stats, boss and legacy encounters are preserved. Ward and HP growth are unchanged.

## Ownership, transactions and lifecycle

`equipment.h`/`equipment.cpp` own the shared14slot catalogue,4starter items and character loadout with10 bag cells. `combat_equipment.cpp` applies engine permissions and real stats. The bank is keyed by character-ID1–4, separate from actor/piece/controller and per-run gold. Only equipped items contribute damage/armor; bag items contribute nothing.

Select an occupied slot for details, then choose Equip/Unequip. Changes are permitted between fights after the server verifies owner, boot, session generation, combat revision and action/physical locks. Inspecting the screen makes no game action. No item changes during an enemy turn or an own timing skill. A stale/double request cannot duplicate an item. Unequip needs a free bag cell; equip swaps the previous equipped item into the selected bag cell, even with a full bag. No HP/AP/cooldown/XP/talent effect. Removing the only weapon gives0WD; offensive weapon skills refuse without spending AP. Re-equip before starting a fight if you want to attack.

Loadout/unequipped items remain in RAM across waves, restart and prepared-profile tests. Restart clears only the existing per-run gold/loot. New Test clears earned progress and restores the starter set after a validated start, synchronizing live hero stats immediately. A board reboot clears all RAM progress as before. No new item loot, durability, consumables, sale/spending, proficiency choices or durable saves.

## Existing UI integration

Equipment uses the existing Inventory tab and full personal-panel area. Fourteen equipment slots left, ten bag cells right, gold separate. Existing Brakk256px portrait and Fighting Stick art stay byte-identical. Empty gear slots have subdued native SVG symbols, including distinct wrists and gloves; the neutral silhouette does not claim that Brakk wears equipment absent from the slots. Item frames/focus use the shared bronze/stone style. The compact item card opens only on selection and has an explicit Close. Slots reflow into four columns on short screens or during the existing physical instruction.

The real physical enemy instruction remains visible above both Inventory and Talents. Both views stay inspectable during enemy activity; mandatory own timing/physical hero skill controls retain Combat. Learning retains the existing server permissions. The talent graph, node types, filtering, prerequisites, mixed builds and camera gestures are preserved; the redundant detail type/path/status/cost sentences are removed. Brakk's generic phase/room-status top-bar text is hidden; navigation, actual identity and turn order remain.

## SD images and installer

New images: `/rpg/images/starter-tunic-01.webp`, `/rpg/images/worn-trousers-01.webp`, `/rpg/images/simple-shoes-01.webp`. The small SD ZIP also includes the unchanged `/rpg/images/fighting-stick-01.webp`. Use the four files under rpg/images from the ZIP; retain existing SD content. Runtime art is not embedded. Original generated alpha PNGs and mechanical128px WebP export hashes are in the source/asset manifest.

The safe Python installer requires the exact known Feedback01 source on RPG main at checkpoint4bfea7a. It preflights every affected/guarded source before writes, rejects unexpected changes, stores external backups, supports known partial installs and safe reruns, and rolls back interrupted writes. It performs no dependency install, firmware build/flash, physical SD/NVS write, commit or push. Build/Upload and copying the image files are manual. Expected startup: `RPG | UI=BRAKK-EQUIPMENT-01 | HEROES=1-4`.

## Verification boundary

Host tests cover item conservation, full-bag transactions, actual equipment/engine/API totals, authorization, duplicate requests, XP/gold/wave retention, fresh reset and existing shared behavior. Native browser checks cover target bounds/assets/layout and both reading views during enemy motion; installer fixtures cover safety. Results are recorded with the delivered package. These do not replace an ESP32 build or a real phone/physical board test.

Physical acceptance: after a wave, open Inventory, select Simple Tunic and Unequip, then select it in the bag and Equip. Armor must change10→5→10, bag occupancy0→1→0, while gold and talent points remain unchanged.

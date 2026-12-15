# Brakk Loot01

Agreed scope: Raider item loot with the approved18images and rarity colors,
Breach visible only after learning its talent, and0starting Ward in the earned
Minion Run. This supersedes Inventory02's fixed Ward10 and gold-only loot.

## Install and source

Primary repository: Mugshot1981/might-and-ruin-rpg, main checkpoint
`4bfea7aabc3694e2399a3e86511c843cc96d9ca2`, plus the exact installed local patch
chain through Inventory02. The Git checkpoint alone does not include that chain.
The safe Python installer checks all299known baseline files and all new target
paths before writing. Unknown content stops the entire operation. Backups stay
outside the project; repeat application is safe. No automatic dependencies,
build, flash, physical SD/NVS writes, Git commit or push.

Run from the RPG project folder:

```sh
python3 "$HOME/Downloads/might_and_ruin_rpg_brakk_loot_01.py"
```

Then perform Build/Upload yourself. Copy the18loose WebPs in the separate SD ZIP
into the existing `/rpg/images/` folder; keep the other images and audio.
Refresh the phone page. Expected marker:
`RPG | UI=BRAKK-LOOT-01 | HEROES=1-4`.

## Drops per Raider life

An actual killed Raider always leaves1gold on its death hex. Independently,
there is20% chance of one extra item, at most one per life. The item quality
cascade is Rare5%, otherwise Uncommon20%, otherwise Common40%, otherwise Junk.
These inner chances only run after the20% extra-item roll succeeds.

| Result | Actual chance per Raider |
| --- | ---: |
| No extra item | 80% |
| Junk | 9.12% |
| Common | 6.08% |
| Uncommon | 3.80% |
| Rare | 1.00% |

Items within a quality have equal chances. Epic and Legendary colors are
reserved; this pool contains no such items. No guaranteed drop or pity counter.
Loot uses separate random state; enemy AI randomness and combat rules stay as
before. Polling, moving a corpse, reopening Inventory and retrying an action
cannot create another roll or pay the same ground item twice.

## Items

Numbers are the complete item values. Equipping a22WDclub replaces the20WDstick.
Other stats are zero. No item increases HP, adds an extra attack or unlocks armor
training. Junk cannot be equipped. Its value is information for later selling;
there is no shop, sell action or gold reward for discarding.

| ID | Item | Quality | Slot | WD | Armor | Ward | Junk value |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 5 | Torn Cloth | Junk | — | 0 | 0 | 0 | 1 |
| 6 | Cracked Bone | Junk | — | 0 | 0 | 0 | 1 |
| 7 | Broken Buckle | Junk | — | 0 | 0 | 0 | 1 |
| 8 | Chipped Figurine | Junk | — | 0 | 0 | 0 | 2 |
| 9 | Raider's Club | Common | MainHand | 22 | 0 | 0 | — |
| 10 | Patched Vest | Common | Chest | 0 | 7 | 0 | — |
| 11 | Leather Wraps | Common | Wrists | 0 | 2 | 0 | — |
| 12 | Faded Charm | Common | Neck | 0 | 0 | 4 | — |
| 13 | Ironbound Club | Uncommon | MainHand | 24 | 0 | 0 | — |
| 14 | Reinforced Vest | Uncommon | Chest | 0 | 10 | 0 | — |
| 15 | Stitched Trousers | Uncommon | Legs | 0 | 6 | 0 | — |
| 16 | Raider Boots | Uncommon | Feet | 0 | 5 | 0 | — |
| 17 | Hardened Bracers | Uncommon | Wrists | 0 | 4 | 0 | — |
| 18 | Etched Charm | Uncommon | Neck | 0 | 0 | 10 | — |
| 19 | Splitter | Rare | MainHand | 28 | 0 | 0 | — |
| 20 | Veteran's Vest | Rare | Chest | 0 | 14 | 0 | — |
| 21 | Warding Ring | Rare | Either ring | 0 | 0 | 12 | — |
| 22 | Runebound Charm | Rare | Neck | 0 | 0 | 18 | — |


## Physical pickup, bag and persistence

Pickup follows the existing green six-LED loot hex. Remove the dead piece and
move the hero onto that hex with certain physical position/facing and board
readings. Existing recovery, movement and skill instructions keep priority.
Gold does not use a bag slot. A full bag still collects gold; the item stays on
the hex. Its green ring returns whenever the hex is empty and no higher-priority
instruction occupies it. Free bag space and stay on or return to that hex to
collect it. If several items have accumulated, the highest quality is picked
first. Nothing is auto-equipped or silently destroyed to make room.

Inspect an occupied bag item and choose Discard, then confirm its name. The
server checks the exact captured item/slot as well as owner, boot, generation,
revision and equipment permissions. Discard is permanent for that copy and gives
no gold. Equipping, unequipping and discarding remain locked during combat.
Inventory/Talents reading and the actual enemy placement instruction stay usable.

Items belong to the shared character equipment bank, outside per-run gold. They
remain in RAM through waves, finish/restart and prepared-test switches. Starting
or restarting a run clears old ground items, receipts and run gold. New Test
resets progression and starter equipment only after a validated start. Power-off
clears RAM; this increment adds no durable save. A completed run stops pickup as
before, so collect desired ground loot before End run.

## Ward and Breach

Starting earned gear is the existing Fighting Stick20WD, Simple Tunic5Armor,
Worn Trousers3Armor and Simple Shoes2Armor:20WD/10Armor/0Ward. Naked characters
have0Armor/0Ward. Ward is the sum of equipped Ward items, separate from Armor.
Faded Charm gives4Ward; Etched Charm10; Warding Ring12; Runebound Charm18.
The ring fits either ring slot; no new unique-equipped restriction is invented.
The current Raiders still deal physical damage, so Ward does not reduce their
attacks. Prepared Practice/Combat profiles retain their fixed40Armor/10Ward test
stats; general and boss profiles also stay unchanged.

The earned skill bar contains Weapon Strike and Faultline. Unlearned Breach has
no icon/help/drag source in the bar or its editor, including level1 setup. It
appears immediately after learning Breach, in its remembered position. Canonical
six-slot layout data remains compatible with existing browser preferences.
Prepared level2+ learns Breach as before. The talent tree still shows the talent
before learning it. Existing server-side learning/use checks stay authoritative.

## Presentation

Rarity colors are shared by item names, receipt labels and occupied painted slot
rims. Empty slots retain the approved dark bronze frame. Item artwork contains
no colored baked-in frame. The18approved RGBA128WebPs remain on SD. The neutral
faceless anatomical body,14gear slots,10bag slots, drag behavior, actual Brakk
identity, fonts/materials and enemy-instruction dock remain Inventory02.

| Quality | Color | Hex |
| --- | --- | --- |
| Junk | Gray | #8c9297 |
| Common | White | #f4f4f4 |
| Uncommon | Light green | #a4db83 |
| Rare | Blue | #5d9fea |
| Epic | Crimson | #d64a60 |
| Legendary | Light ivory gold | #f2dfb2 |

Real gold and item pickup receipts appear centrally for the existing3000ms.
Gold uses the approved pouch. Items show their icon/name/quality color. Loading
an already-looted state or polling again does not replay a receipt.

## Control boundary and physical check

Host C++/HTTP/Node, native Chromium layout/pointer and installer checks have
separate evidence in the patch delivery. None proves an ESP32 build, flashed
firmware, installed SD assets or a physical Android/board test. Hardware/CAN,
calibration/NVS, corrections, recognition margins, geometry, low-level LED
output, audio/mixer/volume, AI, skill formulas and PlatformIO stay unchanged.

Physical acceptance flow: start a new Minion Run and inspect0Ward and no Breach
icon. Complete a wave, loot on the actual green hexes, learn Breach and check its
icon appears. With a Ward item later looted, equip it between fights and check
the exact Ward total; at a full bag, gold must collect while the item remains.
Rare is1% per Raider and cannot be guaranteed in one test session.

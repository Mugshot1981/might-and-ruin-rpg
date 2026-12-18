# Warrior talents03

Approved 18 December2026. Source: RPG main `60d9dc8` plus the installed
Archetypes01 and Compact02 patches. This supersedes historical earned-Warrior
starting skills and radial layout; prepared practice profiles remain compatible.

## Shared progression

Every rank costs one talent point. Warrior starts with Breach. Its Full Weight
and Impact Guard upgrades are optional; Breach also leads straight to Armor.
Armor has three ranks, each adding5% of total Armor from currently worn gear.
Sum item Armor first, apply the percentage once and round once to the nearest
integer, halves upward. Three ranks give15%. Changing gear recomputes from raw
item values, so the bonus cannot compound. Ward and Weapon Damage are unchanged.

Armor3/3 unlocks both Health and Faultline. They may both be learned. Health has
four ranks, each adding5% of canonical maximum HP for the actual character level;
four ranks give20%. The same rounding applies. Purchases and level-ups preserve
current HP; reducing maximum HP clamps excess current HP. No free heal or revive.
Faultline retains Fracture, Upheaval and Aftershock with existing effects.

The shared catalogue limits each hero to two archetypes with invested points.
Viewing an archetype consumes no choice. Currently only Warrior and Dawnweaver
have playable talent definitions; the other ten overview entries remain visible.
Character banks remain separate, including multiple heroes on one phone.
Sandbox removes the highest owned rank, cascades dependent refunds and retains
other heroes' effects. Dungeon keeps existing purchase permissions and room carry.

Rank groups use the existing64-bit bank: Armor17–19 and Health20–23. Existing
IDs1–16 are retained. The neutral HTTP catalogue is version3, with rankIds,
current rank and vertical Warrior coordinates. The client also accepts versions1/2.
Equipment reports effective Armor plus baseArmor for strict validation against
actual worn items and rank investment. Every phone must refresh after firmware
replacement; old cached JavaScript cannot understand the version3 catalogue.

## Presentation and art

The compact twelve-archetype overview is retained. The Warrior tree opens at the
bottom, supports drag/pinch/wheel/zoom/Fit and retains camera position when buying.
Active skill frames and image crops are square; upgrades are clipped hexagons.
Only names, ranks and thin arrows appear on the map. Locked nodes are gray;
descriptions and purchase/removal controls appear after selecting a node.

Breach uses the approved left-to-right charge streak, Faultline the square
cracked stone tile. Armor uses hide/cloth and Health an organic crimson heart.
New256px runtime files are warrior-breach-01.webp, warrior-faultline-01.webp,
warrior-armor-01.webp and warrior-health-01.webp. Exact generated masters are in
assets/art-reference/warrior-03; hashes/export settings are in the asset manifest.
Tree and skillbar share the two active images. Weapon Strike remains determined
by the equipped weapon, starting with Fighting Stick; its art is unchanged.

## Delivery and checks

Apply the safe Warrior03 Python patch to the stated local source, then use the
existing separate Build/Upload workflow. Manually copy only the four files from
sd-assets/warrior-03/images to /rpg/images. Preserve every existing SD file and
refresh all game pages. The patch itself performs no build/flash, Git mutation,
dependency installation or physical SD/NVS write.

Native C++11/HTTP tests and production JavaScript cover rank gates/caps/costs,
ownership/stale requests, separate banks, effective stats/gear changes, no heal,
real level-up, fresh reset and room carry without compounding, Sandbox refunds,
legacy skill effects and Dawn timings. API snapshots test ranks/counters, stable
camera, locked paths, square/hex SVG geometry, skillbar/weapon identity, gestures,
offline refusal and strict malformed-state rejection. Installer tests are separate.
These are host/software checks. No rendered browser, real phone, ESP32 firmware
build or physical board/SD/audio test is claimed for this patch.

The old Dungeon acceptance helper now buys Breach and Armor before Faultline.
In its melee route a food courier can escape; XP is checked against actual kills
(24 with escape,32 without), rather than assuming the former early Faultline kill.

On the phone, check Sandbox level20: open Warrior, buy Breach and Armor twice.
Faultline must remain gray until the third Armor point; then it becomes available.
Confirm its square cracked-tile icon and drag the tree upward.

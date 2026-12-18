# Dawnweaver08

Approved 18 December2026. Leading source: RPG main
`60d9dc8198238170df2e05258a3057bedcf742f5` plus the delivered Warrior03,
TalentUI04, SkillInput05/06 and SandboxReadback07 changes. GitHub main was
rechecked at that commit; delivered local changes are the source for this delta.
This does not identify the user's flashed firmware or installed SD files.

## Shared progression

Mending Light is the first Dawnweaver purchase and costs one talent point,
like Breach in Warrior. Viewing an archetype does not choose a permanent class
or grant a free skill. Neutral heroes still start with their equipped weapon.

Mending Light leads to Spell Power: three ranks, one point each. The total
bonus is5%,10%,15% to spell damage and healing. Rank3 unlocks Solar Beam and
Dazzling Light, each costing its own point. Both may be learned; neither
excludes the other. The full root/rank/fork build costs six points.
Existing Warmth/Gentle Reach, Focused Light/Steady Beam and Deep Glare/Lasting
Glare upgrades remain optional and retain their individual prerequisite skill.
The two-archetype investment limit, per-character banks and request permissions
remain shared with Warrior. Purchase does not heal, revive or restore AP.

New rank bits are24–26 in the existing64-bit bank. Existing IDs1–23 are
retained. Removing the highest Spell Power rank in Sandbox cascades refunds
through the two dependent spells and their upgrades; it retains Mending Light
and its upgrades. Reset Fight retains the resulting build. Character-level
reset, clean Dungeon start and existing room carry continue to use shared banks.

## Powers and rounding

Solar Beam is the existing Sunlance spell with the new display name; internal
skill12/talent8, three incoming arrival taps, target selection, AP/CD, timing
windows, output lights and audio filenames remain the existing implementation.
Mending Light and Dazzling Light also retain their timing/input/effect behavior.
Dazzling Light's percentage reduction is a status, not damage/healing, and is
not amplified by Spell Power. Physical weapon/Faultline/Aftershock power is
unchanged.

The bonus multiplies the exact spell result, not a previously rounded power.
Solar Beam reuses `rpgDamage` with an optional percentage parameter: the complete
timing/Fracture/Guard/Ward rational value is rounded once, halves upward, and
saturated as before. Reducing the fraction first keeps percentage multiplication
inside64bits even for maximum integer inputs. Existing calls default to zero
bonus and keep their original result. Mending Light combines its base power,
discrete timing grade and percentage into one rational calculation, then rounds
once and retains the existing maximum-HP cap. Warmth is included in base power.
The API uses the same helpers for current normal/critical power in skill help.

| Spell Power | Normal Heal | Critical Heal |
| --- | ---: | ---: |
| 0% |8|12|
| 5% |8|13|
| 10% |9|13|
| 15% |9|14|

These are the unupgraded current base8HP heal. A small percentage change can
round to the same whole HP. This was explicitly discussed and accepted.

## Tree and art

Dawnweaver now uses the existing bottom-to-top vertical tree layout. Mending
Light is at the bottom, Spell Power above it, then the two fork skills. Existing
optional upgrades sit beside/above their own skill. Active spells remain square,
passive nodes hexagonal; direct arrows, partial-rank art visibility, zoom/pan/Fit,
camera retention and locked gray state reuse the shared renderer. The requirement
caption now resolves grouped ranks such as Spell Power3/3 or Armor3/3 correctly.

Four approved images, exported mechanically to256px WebP, are SD-only:

- `dawnweaver-mending-light-01.webp`: anonymous body enveloped in healing light.
- `dawnweaver-spell-power-01.webp`: concentrated light in a hexagonal frame.
- `dawnweaver-solar-beam-01.webp`: concentrated diagonal light beam.
- `dawnweaver-dazzling-light-01.webp`: anonymous head shielding its eyes.

The exact generated PNG masters remain in `assets/art-reference/dawnweaver-08`.
The asset manifest records master/export hashes and the runtime SD paths. Old
masters, media and routes remain. Tree/bar/status presentation shares the new
images; Weapon Strike continues to follow the actual equipped weapon.
No new generated art is substituted during packaging.

## Delivery and checks

Apply the exact-SandboxReadback07 safe Python patch from the project directory,
then run the existing separate Build/Upload. Manually copy only the four files
from the delivered ZIP's `images` directory into `/rpg/images/` on the existing
SD card, preserving other files. Fully reload every phone page after replacing
firmware/UI. The script performs no build/flash, dependency install, commit/push
or physical SD/NVS operation.

Native tests cover paid prerequisites, ranks/caps, both fork skills, independent
banks/permissions, actual spell results and Ward, unchanged weapon/AP/CD and
Sandbox cascades. HTTP snapshots cover the real catalogue/power/help/refunds;
Node production-UI tests cover bottom opening, rank states/art, both purchases,
stable camera, shared images, pan/Fit/offline and malformed data. Existing actual
Dawn timing/heal/mark, Sandbox/Dungeon parity, Warrior and full-screen input
regressions are separate from installer/art-file checks. Host/Node results do
not prove rendered Samsung layout, acoustic synchronization or physical board
timing, and are not an ESP32 firmware build.

Physical acceptance: Sandbox level10, learn Mending Light, buy Spell Power
twice and verify both fork skills remain locked. Buy the third rank, learn
both skills and confirm their approved images in the tree and skillbar.

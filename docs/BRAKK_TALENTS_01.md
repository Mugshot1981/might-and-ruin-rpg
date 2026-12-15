# Brakk Talents 01

Agreed increment, 13 December 2026: turn earned talent points into real choices
on a radial Warrior tree, with separate SD icons and the first Faultline talents.
This document supersedes the earlier XP trial's level-2 cap, unspendable-point
placeholder and prepared-profile limit of level 3. It does not add bags, loot,
durable character saves, energy or another dungeon.

## What the player sees

Open **Talents**. Brakk is the character core; the Warrior path grows outward.
Weapon Strike and Faultline are starting skills. Breach and the passive talents
are choices, not automatic rewards for reaching a level. The physical piece does
not determine a permanent class.

Tap a node to inspect its icon, effect, requirements and cost. Only the separate
**Learn — 1 point** button purchases it. The board confirms ownership, the current
revision, available points and prerequisites before changing anything. Learned
nodes and their connections light up; other nodes remain available or locked.
All six paid talents currently have one rank and cost one point. Learned talents
may be combined; they are not mutually exclusive.

Drag the tree to explore it; pinch or use +/− to zoom, and Fit to recenter. The
current Warrior sector fits on a landscape phone. Tap targets remain at least
44px at minimum zoom. Details scroll independently of the fixed Learn button.
Combat retains the existing six skill slots, HP, AP, turn portraits and board-first
controls. Passive talents do not occupy skill slots. Missing new images give an
SD upload message rather than silently embedding replacement pictures.

The graph uses branch/node metadata, IDs, angles, radii, parent connections and
prerequisites. Future ranged/caster/healer branches can be added around the core;
this increment adds no purchasable placeholder paths or gameplay for them.

## Tree and exact effects

| Node | Requires | Effect |
| --- | --- | --- |
| Warrior / Weapon Strike | Character core | Starting path and existing timed frontal weapon hit. Free. |
| Faultline | Warrior | Starting three-hex physical crack; existing timing, AP and cooldown. Free. |
| Breach | Warrior | Existing 1 AP / cooldown 3 own turns rush through a clear path of at most 3 steps. The path may turn. |
| Full Weight | Breach | After at least 2 Breach steps, +20% raw damage to the primary enemy targets of the physical attack in that activation. Consumed on resolution; does not strengthen Aftershock. |
| Impact Guard | Breach | Any confirmed Breach grants 25% reduction on the next direct incoming hit. Consumed by that hit; expires at the start of the next own activation. |
| Fracture | Faultline | A green or critical hit marks a surviving enemy. The next friendly direct single-target hit gains +20% raw damage, then consumes the mark. Expires at the end of the caster's next activation. Does not stack. |
| Upheaval | Faultline | A green or critical hit pushes a surviving target one hex farther along the original crack. Preserve its facing. An occupied/off-board destination skips the push; no collision damage. Uncertain readings wait. |
| Aftershock | Faultline | Store the original crack. At the start of the next own activation it builds up for 0.9s and hits enemies still on that line for 50% of a normal green Faultline. No extra AP, offensive action, timing, Full Weight, Fracture consumption or new talent triggers. |

A hit's own timing grade determines whether Fracture and Upheaval trigger. An
orange result never becomes green because another target was timed well. Allies
are safe from Faultline and Aftershock. Upheaval preserves facing and never
commits a logical move before the correct physical placement is observed.
Duplicate patterns and uncertain recognition are not overridden.

The direct damage calculation combines execution, rear bonus, Full Weight,
Fracture, Armor/Ward and Impact Guard before one final rounding. For example,
20 Weapon Damage against 20 Armor gives 17 on a normal frontal green hit,
20 with Fracture, or 24 with both Fracture and Full Weight. A normal Aftershock
from that weapon deals 8 after Armor. Direct hits consume relevant one-hit
statuses; the delayed area hit does not.

A push and an echo can oppose each other spatially: an enemy pushed off the
original three-hex line escapes the echo. The echo stays on the ground; it does
not follow the target. On a two-step push position that remains within the line,
it can still hit. These are intended consequences of combining the talents.

## Board and phone feedback

Fracture adds faint amber accents around the marked enemy; Impact Guard adds
blue accents around Brakk. Both have a compact status icon on the phone.
Ordinary facing feedback remains visible. Aftershock leaves a faint blue trace
on empty crack hexes, builds up cyan-white at the next turn, then produces two
travelling impact pulses with side fragments. Upheaval retains the first crack
impact briefly, then indicates origin, destination and the required facing.
Confirmed placement produces its own arrival pulse.

The phone explicitly names **Upheaval** or **Aftershock** with its icon and actor,
and large Aftershock damage identifies its source. Skill use, range inspection,
End Turn, skill-bar editing and talent buying wait during unresolved effects.
Existing audio is dispatched through the existing effect path: Faultline for the
crack/echo and the existing push cue for Upheaval. This package adds no new sound
recording and leaves the ambience mixer and volume controls unchanged.

## Earned growth and test builds

Only the first level is accelerated. These are **total** XP thresholds:

| Level | Total XP | Total earned talent points before spending | Max HP |
| --- | ---: | ---: | ---: |
| 1 | 0 | 0 | 80 |
| 2 | 24 | 1 | 84 |
| 3 | 800 | 2 | 88 |
| 4 | 1600 | 3 | 92 |
| 5 | 2400 | 4 | 96 |
| 6 | 3200 | 5 | 100 |

A minion still awards 8 XP exactly once. Three kills from zero reach level 2;
level 3 is not three more kills. XP display now fills the interval from the
current level's threshold to the next, while showing the real total XP.
Purchasing a talent neither gives XP nor repeats the last XP reward toast.
Level-up raises Max HP without a free current-HP heal.

Learn between fights, after victory/defeat, or on an idle own activation in
**Skill Practice**. Combat refuses learning during an active encounter.
Restart Encounter and defeat retain earned XP, levels and learned talents.
New Test — Level 1 explicitly clears them. This is still **RAM-only**: a board
restart or power-off clears the prototype's character progress. Browser refresh
and encounter restart do not. Durable saving remains a later increment.

Prepared Practice/Combat profiles are independent of earned progression:

| Prepared level | Preallocated talents | Extra test points |
| --- | --- | ---: |
| 1 | Starting skills | 0 |
| 2 | Breach | 0 |
| 3 | Breach + Full Weight | 0 |
| 4 | Breach + Full Weight | 1 |
| 5 | Breach + Full Weight | 2 |
| 6 | Breach + Full Weight | 3 |

For all three Faultline talents together, choose Skill Practice, level 6 and a
200 HP Raider, then learn Fracture, Upheaval and Aftershock. At level 6 there are
five total points for six paid talents, so not every talent fits the same build.
Restart Test retains that prepared build; a fresh prepared start recreates its
preset. Prepared choices never debit or overwrite the earned character bank.

## Installation and SD images

Baseline: exactly the delivered Brakk XP Trial01, 238 files, RPG main checkpoint
`4bfea7aabc3694e2399a3e86511c843cc96d9ca2` plus its local patch chain. The local
patches are the authority; the installer does not fetch another repository.

From the RPG project folder run exactly:

```bash
python3 ~/Downloads/might_and_ruin_rpg_brakk_talents_01.py
```

All affected and guarded files are checked before any project write. Unknown
contents, extra source files, wrong Git identity and symlinks stop installation.
Backups stay outside the project. Known partial application and reruns are safe;
a write failure restores originals without overwriting concurrent external edits.

Do your own Build/Upload and refresh the phone. Expected startup:
`RPG | UI=BRAKK-TALENTS-01 | HEROES=1-4`; `/api/state` milestone `brakk-talents-01`.
The installer does not build, flash or upload SD files.

Unpack `might_and_ruin_rpg_brakk_talents_sd_01.zip`. In SD Files upload these five
loose WebP files to **/rpg/images/**, not the ZIP:

- fracture-01.webp
- upheaval-01.webp
- aftershock-01.webp
- full-weight-01.webp
- impact-guard-01.webp

The existing Brakk, Sword Strike, Faultline and Breach images stay in use.
All new pictures are SD-only, with `/assets/` HTTP aliases. Original generated
masters and export hashes stay in the source art/asset manifests. PlatformIO
only gains the new text UI module `phone-ui/talents.js` in embed_txtfiles;
no image is embedded and no hardware/build parameter changes.

## Verification boundaries

Host checks compile real C++11 engine/HTTP/feedback code with the Arduino PI macro
and warnings as errors, and exercise actual kill rewards, purchases, prerequisites,
owner/revision/duplicate refusal, defeat/restart/reset, temporary builds, raw-damage
rounding, guarded hits, physical push confirmation, blocked/uncertain/duplicate
readings, delayed hits, friendly safety, AP/cooldowns and once-only echo XP.
The retained audio, boss, legacy, four-hero, SD and calibration tests are included.
Node tests use actual HTTP snapshots for the tree and combined effects.

Native QtWebEngine checks use real DOM/CSS and pointer input at landscape phone
sizes, loaded local copies of SD assets, pan/zoom, inspection, requirements and
tab switching. Chromium 83 needs a test-only replaceChildren shim; production
Chrome Android code gets no such shim. Native DOM geometry is not a screenshot
review, an ESP32 firmware build, an Android test or a physical LED/audio test.
Installer safety is checked separately. No dependency installation, ESP32 build,
flash, filesystem upload, real SD/NVS write, commit or push is performed.

## One physical acceptance run

Begin a fresh Minion Run at level 1. Defeat the three minions, reach 24 XP and
open Talents. Inspect Breach and buy it with the earned point. Check that the
point becomes zero and the node stays learned after Restart Encounter.

Then use a prepared **Skill Practice / level 6 / 200 HP** build and learn all
three Faultline talents. Put the Raider one hex directly ahead, with the next
hex free. Score a green Faultline, follow Upheaval's destination/facing lights,
and confirm that the phone shows Fracture. End Turn: the original line must
announce and deliver Aftershock while your next activation still has 2 AP.
Move one hex closer with the correct facing, then use Weapon Strike against the
marked enemy. The hit must consume Fracture; equal timing gains 20% raw damage
(for example 20 instead of 17 at a 1.0x execution factor, WD20/Armor20).

Report whether the branch choices and their consequences are understandable,
whether the physical placement is unambiguous and whether the echo/impact feels
rewarding while your attention stays on the board. The actual LED readability,
colour calibration, SD/audio timing and Android gestures require this board run.

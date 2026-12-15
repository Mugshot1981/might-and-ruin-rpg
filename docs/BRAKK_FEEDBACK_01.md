# Enemy handling and talent clarity — Feedback01

Agreed by Joas on14December2026 as one patch, limited to three parts below.
Source: exact delivered Grind01, installed and playtested by Joas. RPG `main`
remains on `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`; the known local patch
chain is authoritative. This increment changes presentation and read-only view
availability. It adds no skills, talent effects, rewards, balance or mechanics.

## Inventory while enemies act

Inventory remains accessible during an enemy turn, including announcements,
required movement/turning and displacement of an enemy by a skill. It stays open
when the physical action finishes. Looking in the bag sends no game action,
spends no AP and does not pause or advance an enemy action. The existing engine
still decides what is legal and when a physical action has actually completed.

A compact instruction above the bag identifies the actual actor by its name,
encounter label and portrait, with a move/turn icon, target hex and required
facing. The same instruction is visible during normal Brakk Combat. The name
is not fixed to Raider or Solar Arcanist. During an announcement it says to
wait for the board signal; the move instruction starts with the committed
physical request. If another piece needs restoration, its identity takes
priority. Offline and uncertain readings show a wait/recovery instruction.

Own timing/Breach/Leap controls still need Combat. Talents remains unavailable
while mandatory execution is pending, and the server still refuses learning
in an actual fight. This patch changes neither ownership nor game permissions.

The shared MobDefinition now carries an optional SD portrait filename. The
current Raider/Minion and Solar Arcanist profiles explicitly reuse their existing
prototype portrait. A profile with no portrait shows a label fallback. Future
names and portraits belong to the enemy definition; the view follows those data.
No new art, SD files or embedded image workaround is added.

## Shared board instruction

The shared enemyMotionCue reads the committed enemy actor/source/destination/
facing and certain observations. Both the API and LED overlay use that same cue.
It does not change board observations, logical positions, AP, AI or timing.

- Before lifting: a travelling blue-white identification glow on that enemy's
  current hex. Other enemies retain their normal stationary indication.
- After a certain lift: the source glow disappears; the destination keeps its
  dim pulse. One fixed full-white LED shows the required facing.
- Turn-only: the same fixed white facing pixel; the remaining pixels stay dim.
- Correct physical placement: the normal engine accepts it and the cue ends.
- Uncertain readings, duplicate patterns, wrong pieces/facing and restoration:
  the existing safety/recovery state wins; no destination cue authorizes a move.

The same low-brightness destination/white-facing cue is used for Minion Run
spawn placement. Legacy melee, Brakk melee and boss/displacement paths reuse the
shared cue. The initial approved Upheaval impact keeps its420ms priority before
requesting physical placement. Other skills, effect colors, loot priority,
ambience and audio are retained. The physical LED driver, direction mapping,
CAN, wiring, geometry, calibration, corrections and recognition margins remain
byte-identical.

## Skills and their passive upgrades

The chosen archetype view shows actual abilities. Larger framed nodes are
labelled **Active skill**; smaller hexagonal nodes are labelled **Passive upgrade**.
Weapon Strike has its own explicit free node; it is no longer hidden behind the
Warrior/archetype marker. Connections follow each upgrade's parent skill.

| Active skill | Passive upgrades |
| --- | --- |
| Weapon Strike — free starting skill | None |
| Faultline — free starting skill | Fracture, Upheaval, Aftershock |
| Breach —1point | Full Weight, Impact Guard |

The detail card identifies the type. Passives say which skill they improve and
that they work automatically without a separate skill button. Names and types
are visible on the graph before opening a card. Pan, pinch, zoom/Fit and separate
Learn remain; the focused layout uses catalogue parent relationships. Archetype
selection stays a display filter; it does not restrict mixed builds or create
separate point pools. No additional archetype or talent is introduced.

All costs/prerequisites, six skill slots, existing talent effects, AP/cooldowns,
XP/level progression, three-minion waves/rest and ten-slot inventory/gold rules
from Grind01 are unchanged. This is still a RAM prototype without durable save.

## Install

From the RPG project folder run:

```bash
python3 ~/Downloads/might_and_ruin_rpg_brakk_feedback_01.py
```

The script preflights the exact known Grind01 files plus unchanged prerequisites,
checks RPG origin/main/checkpoint, stops on unknown source, saves external backups,
supports known partial installs and safe reruns, and restores original bytes on
failure without overwriting concurrent edits. It adds no dependencies and runs
no ESP32 build/flash, realSD/NVS write, commit or push.

Do your usual Build/Upload afterward and refresh the phone. Expected startup:
`RPG | UI=BRAKK-FEEDBACK-01 | HEROES=1-4`; milestone `brakk-feedback-01`.
No new SD images/audio are needed.

Verification covers real host C++/HTTP/LED flows, multi-enemy identity, stationary
facing versus moving glow, certain lift/land, sensor/wrong-enemy priority, boss
placement, UI tabs/actions, talent types and native-browser layout. Installer
safety is tested separately. These checks do not prove an ESP32 firmware build,
real Android appearance or physical LED readability.

One physical acceptance: let an enemy request movement, open Inventory, lift the
glowing piece and place/face it according to the pulsing destination and fixed
white LED. Inventory should remain open; the physical instruction must disappear
when the board accepts the placement.

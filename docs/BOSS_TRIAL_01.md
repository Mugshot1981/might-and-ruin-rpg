# Board Boss Trial 01

Source: RPG `main` checkpoint `4bfea7aabc3694e2399a3e86511c843cc96d9ca2` plus the known Interface 02 local patch chain. Runtime identification: `RPG | UI=BOSS-01 | HEROES=1-4`; API milestone `boss-trial-01`.

## Scope and controls

The playable trial is two heroes against one AI Solar Arcanist in the existing open 37-hex room. One person can control both heroes. Existing explicit Player 1–4 positions, personal character selection, fixed hero patterns and generic monster linking remain. Player 1 selects Solar Arcanist. One to four heroes remain supported; these balance values are designed for two.

During this encounter the phone is a character skill panel. It renders no dungeon, moving board avatars, enemy HP or hero HP. Existing material, fonts and visual references remain. No energy, inventory, XP or talent-tree system is added.

- First short tap: select a skill and preview its reach/affected tiles on the board.
- Second short tap on the same skill: start it.
- Sword Strike and Breath then need a third tap for the timing result.
- Flame Leap then waits for the physical hero to land on a valid lit hex.
- Hold any skill: English explanation, including when it is on cooldown. Holding never casts.
- Health toggles HP for all units on the board. Movement/skill selection restores normal board effects. Health cannot hide timing, forced movement or a sensor fault.
- Use physical pieces to move and turn. No phone action simulates those motions.

The five fixed illustrated buttons keep their positions. Cooldowns use a radial grayscale mask, revealing the icon clockwise in steps at each own activation. There are no READY or remaining-turn labels on the buttons.

## Provisional rules

Heroes have 12 HP; the boss has 18. Existing 2 AP, movement/turn rules and the limit of one offensive action remain. All five hero skills cost 1 AP. Sword Strike, Breath and Push are offensive; Flame Leap and Healing Sparks are support/movement actions. Preview has no AP or cooldown cost. A committed miss does consume them.

| Hero skill | Effect | Own-turn interval |
|---|---|---:|
| Sword Strike | Adjacent enemy in the existing front arc; timing gives 1/2/3 base damage | 1 |
| Breath | Timing selects a direction and 1/2/3 damage; a straight two-hex ray in any of six directions | 2 |
| Push | Adjacent enemy one hex directly away, into a free valid destination; facing preserved and physically confirmed | 2 |
| Flame Leap | Jump up to two hexes, over pieces if needed. Departure, intermediate and landing cells burn until the start of round +2. Later entry deals 1 to any unit. The leap's own landing does not burn its caster. | 3 |
| Healing Sparks | Three fixed random free room cells, each restoring 2 HP to a wounded entering unit, including the boss. Three active per caster; recast replaces that caster's remaining points. Full-health units leave sparks in place. | 4 |

Intervals are measured per actor: cast in own activation 1 with interval 3 → ready in activation 4. Previewing a random skill again in the same activation does not reroll its positions. A blocked or uncertain physical placement does not commit the action. Normal turning on a fire hex is not entry and causes no fire damage.

Direct hits preserve the existing 20% rear vulnerability and rounding (1/2/3 base becomes 1/2/4). Breath, Sunray, Nova and fire have explicit area/environment damage. Fire and healing may share a cell after a leap; their resting patterns alternate so the hazard is not hidden.

| Boss skill | Effect | Own-turn interval |
|---|---|---:|
| Bolt of Light | Single target within three hexes; 3 base damage, facing applies; board projectile and sound | 1 |
| Lightstep | Relocate within two hexes and choose facing; physically confirmed before remaining AP can be used | 2 |
| Solar Nova | Same-activation burst, 3 to every adjacent hero | 3 |
| Sunray | Charge this activation and fire next boss activation. A fixed direction to the room edge, with a 6-damage core and 2-damage flanks. | 3 after firing |

The AI uses threat, distance, safe positions and a chance of eligible supers. One ordinary activation separates heavy supers. Lightstep can precede Bolt when AP permits. Ranged Bolt is unavailable while a hero is adjacent. Push moves a charging boss and its warning area together; it does not cancel the charge or change its direction. Core cells normally require two ordinary steps to leave the full marked band; already favorable positioning or Flame Leap can help.

Zero-HP heroes leave this fight; there is no revival. Defeat occurs when all heroes are down; victory when the boss is down. To retry, use the existing End Game/Continue/Board Setup flow and restore the physical pieces.

## HP and effects

HP is shown only on request, with a fixed physical start LED. First fill six red LEDs (one HP each), upgrade them one at a time to orange (two each), then to green (three each). Thus 9 HP is three orange + three red and 15 is three green + three orange. Zero HP is dark. HP mode adds no facing-white LED.

Outside Health, LEDs carry unit/turn cues, movement destinations, skill previews, timing, fire, sparks and boss warnings. Restoration/sensor/removal instructions take priority. Effects return to the ordinary state after their short presentation. Hits and skills use synthesized sounds through the existing I2S output; no new SD audio files are required.

## Timing boundary

The phone synchronizes against a small board clock endpoint using five round-trip samples and the best sample. Hit timestamps use the initial touch time, converted to board time, instead of HTTP arrival time. Starting timing requires estimated uncertainty <=150 ms; server delivery outside -100..750 ms is rejected without AP/cooldown cost. An uncertain piece reading interrupts timing without spending it.

Sword's ideal time is 1800 ms after a 1200 ms warmup, with a +/-300 ms precise window and +/-650 ms normal window. Breath spends 1200 ms per direction, with the bright central +/-300 ms precise window. An uncompleted timing attempt expires after 20 seconds. Last error/transport measurements are available in `/api/state` under `combat.skills`.

Software checks prove timestamp handling, not physical fairness. Actual CAN/LED delay, sound timing, touch behavior and readability on Chrome/Android require the board trial.

## Installation and verification

The installer checks every touched file before writing, rejects unknown source content, makes an external backup, supports a safe rerun and rolls back a failed write. It does not install dependencies, build/flash firmware, change NVS/SD, commit or push.

The five new 128px WebP icons belong in `/rpg/images/` through existing SD Files before combat. Extract the supplied icon ZIP, select the five WebPs together and upload them into that folder. Existing Brakk, stone and Fighting Stick files remain unchanged.

Host verification: `python3 tools/check_host.py`. It runs existing regression checks, new skill/AI/HTTP/LED/audio checks and Node DOM/API checks. The audio check uses I2S/task boundary doubles. The browser launcher in the build environment has no browser binary, and PlatformIO is unavailable; no native ESP32 build or actual browser/phone/physical test is claimed.

One physical acceptance trial: two heroes versus the linked boss; use each skill and Health during one complete fight, ending in victory or defeat. Observe whether players can follow the effects without a phone board, whether timing feels consistent, and whether danger/healing/HP remain distinguishable. These are starting balance values, not a measured win rate.

# Brakk test arena — Grind 01

Agreed by Joas on 14 December 2026. Based on the exact delivered Brakk Talents01
source, confirmed as the latest installed patch. RPG repository main still points
to `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`; the local RPG patch chain is the
authoritative game source. The wargame repository is a hardware reference only.
This document supersedes the earlier three-kill ending, slow later XP thresholds,
no-heal level-up policy and permanent talent detail column for this test arena.

## Playing

Choose **Test Arena · waves of 3** on the existing placement screen. Place Brakk
(piece 01) and the minion (piece 10). The three minions in each wave are three
successive physical enemy lives, as in the previous trial. Their stats, real AI,
AP, facing, skill timing and cooldowns remain the existing game rules.

A completed wave grants exactly one level and one unspent talent point, then
restores Brakk to the new full maximum HP. The rest lasts until **Next wave**.
No timer or automatic next wave. You can loot, inspect inventory, choose talents
and move freely between fights. During an active fight, normal physical movement
and AP still apply. Rest does not reset cooldowns or grant additional actions.

For this test arena, completed waves award 24 XP. Individual kills do not award
partial XP, so defeat/restart cannot shift the next level-up into the middle of
a wave. Total test thresholds are 0,24,48,... up to the technical test cap of
level65 (64 points, matching the existing64-bit talent bank). Waves may continue
at that cap, with full-HP rest but no further level. Six completed waves reach
level7 and make all six currently implemented paid Warrior talents affordable.
No later archetype or talent is invented in this increment.

Talent prerequisites still apply; choose Breach before Full Weight/Impact Guard.
XP/levels/learned talents remain in RAM through encounter restarts and defeat.
**New Test — Level1** explicitly resets the build. Board restart/power-off still
clears RAM; this increment adds no durable save.

## Gold and the first inventory

Every actual defeated minion life leaves 1 gold on its death hex. First remove
the defeated physical piece. A full green six-LED ring marks an empty loot hex.
Walk onto it with Brakk: the board confirms the actual position and the phone
shows **1 gold looted**. The ring disappears. Multiple uncollected drops on the
same hex accumulate; picking those up gives their actual combined amount once.
No taps, client request, stale/partial frame or repeated polling creates gold.

During skill effects, range inspection, sensor recovery and required placements,
the authoritative board instruction has priority over the green loot ring.
Loot remains present and reappears when the instruction finishes. The lighting
uses the existing output overlay; no LED-driver or recognition changes.

**Inventory** shows ten empty item slots and a separate gold counter. The equipped
weapon stays separate. This is the first bag and currency display: no extra item
drops, item generation, equipment operations, shop or gold spending are added.
The run total remains visible during waves and in the completed/defeated summary.
**End run** during rest ends the run without starting another wave. Menu End also
shows the gold total before leaving. Restart Encounter starts a new run with zero
gold and empty slots while retaining earned XP/talent choices; gold is run loot,
not a permanent character currency in this RAM prototype.

## Talent view

Talents opens an archetype overview. Select **Warrior** to see its talent lines
across the whole panel. **Archetypes** returns to the overview; the selector lets
you switch without drawing all archetypes on the same small canvas. All branches
come from the server catalogue; the UI accepts up to64 archetype definitions.
The current production catalogue contains only Warrior.

Archetype selection is a local display filter. It does not purchase a class,
change learned talents, create another point pool or restrict combining talents.
Prerequisites may still reference another archetype; the shared character bank
and server purchase checks remain authoritative.

Pan, pinch, zoom buttons and Fit retain their existing mechanics. Selecting a
node opens a closeable card over the full-width canvas. The complete explanation
starts at the top and scrolls inside the card; Learn remains a separate44px
button. All talent descriptions use direct English instructions. The existing
art, fonts, materials and SD images remain in use; no new SD files are required.

## Installation and verification boundaries

From the RPG project folder:

```bash
python3 ~/Downloads/might_and_ruin_rpg_brakk_grind_01.py
```

The installer checks the repository/branch/checkpoint, every affected file and
unchanged prerequisites before writing. Unknown local edits stop the installer.
Backups stay outside the project. Known partial installs and safe reruns work;
a failed write restores original bytes without overwriting concurrent edits.

Do your usual Build/Upload afterward and refresh the phone. Expected startup:
`RPG | UI=BRAKK-GRIND-01 | HEROES=1-4`; `/api/state` milestone `brakk-grind-01`.
No dependencies, ESP32 build/flash, real SD/NVS write, commits or pushes are run
by the patch. Host compilation/tests and native-browser layout checks are separate
from an ESP32 build, Android rendering and a physical board run.

One physical acceptance run: defeat three minions, remove each piece and collect
its green-ring drop. Check level2,84/84HP, one point and3gold; choose a talent,
then press Next wave and follow the next physical placement signal.

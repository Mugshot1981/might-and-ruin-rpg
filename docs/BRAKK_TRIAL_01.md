# Brakk Trial 01 - Weapon Strike and Faultline

Date: 11 December 2026. RPG source checkpoint: `main` at
`4bfea7aabc3694e2399a3e86511c843cc96d9ca2`, plus the exact known local Boss Trial 02,
with or without the previously supplied fullscreen repair.

## This increment

One phone, one Brakk and one Raider. Place Brakk pattern 01 and the calibrated
Solar Arcanist piece pattern 10, which Joas explicitly selected as the temporary
Raider on 11 December. Pattern 10 remains the Solar Arcanist in the retained boss
encounter; physical identity and encounter role are separate.

This increment implements the level-1 starting kit. Breach, talent purchases,
Full Weight, XP, inventory and the 22-power weapon are later increments. The older
design room used a prepared level-3 build; do not expect those abilities here.

| Unit | Max HP | Weapon Damage | Armor | Ward |
| --- | ---: | ---: | ---: | ---: |
| Brakk | 80 | 20 | 40 | 10 |
| Raider | 40 | 20 | 20 | 10 |

Two AP and at most one offensive action per own activation remain. Current RPG
code charges one AP per traversed normal-movement hex, one AP for rotating on
the same hex, and lets the physical arrival determine facing after a move.
These rules and random initiative are retained. The quick Brakk scenario is solo;
general 1-4-hero APIs and existing legacy/boss behavior remain available.

## Skills and feedback

* Weapon Strike: 1 AP, available each own turn, one adjacent enemy directly ahead
  of the hero's facing. First tap starts a short preview and then the timing
  automatically; the button reads STRIKE. The light swirl uses surrounding hexes
  outside the hero hex. Its starting light direction varies; the physical target
  and hero facing never change through that variation.
* Faultline: 1 AP, cooldown 3 own turns (used on turn 1, ready on turn 4). First
  tap shows the fixed line for 650 ms, then starts the pressure wave; the button
  reads SLAM. The line reaches up to three actual board hexes straight ahead.
  Every enemy uses the color on its own hex at the press timestamp. Allies are safe.
* Skill selection, preview and execution use the shared combat/state modules;
  preview does not create a phone board. The phone retains HP cards, large actual
  damage/critical events and visual cooldown wipes. Hold a skill for details.
* A Raider attack is announced before its light buildup and damage. Physical
  movement and turns are explicit placement requests; the engine waits for the
  indicated recognized position and facing.
* Effects use the existing independent RGB overlay. A preparation sound and
  distinct existing impact/critical cues reuse the audio service. CAN, wiring,
  physical geometry, calibration, recognition thresholds and hardware drivers
  are not changed. This does not claim that CAN/LED/audio delays were measured.

## Damage and timing

Physical damage uses `power * execution * 100 / (100 + target Armor)`. Direct
rear Weapon Strike damage is multiplied by 1.20 before defense. Faultline has no
rear multiplier. Ward is the separate Magic-defense stat; its numeric helper
is checked, but this first Raider uses Physical attacks only.

Execution ankers are 0.50 / 0.75 / 1.00 / 1.50 for red / orange / green / bright
green critical. Interpolation gives intermediate damage values. All factors are
applied before one final rounding to whole HP, halves up. Against Armor 20,
20 power therefore has anchor results 8 / 13 / 17 / 25. HP stops at zero, and
the current shared damage event reports the actual removed HP, so overkill is
not displayed as additional damage.

Initial timing settings are provisional: a 2.4 s sword revolution, 1.2 s outward
Faultline pass, 180 ms total critical center, and a 20 s safety timeout. Color
and damage call the same execution/error helpers. These are first-board-test
settings, not a claim that the final minigames are difficult or fair enough.

The phone estimates server-clock offset from five samples, requires estimated
uncertainty at most 35 ms, freezes the offset during a run, and uses the original
pointer-down event timestamp when available. The engine grades the converted
press time rather than request arrival. A transport delay over 750 ms or an
uncertain affected tile gives a neutral retry without damage, AP or cooldown.
The clock estimate does not measure asymmetric wifi delay, physical LED delivery
or phone display/input latency. Those remain real-board tests.

## Install and SD image

Run the delivered `might_and_ruin_rpg_brakk_01.py` from the existing RPG project
root. It checks every affected file and unchanged source guards before writing,
recognizes the known Boss02 variants, refuses unexpected content and saves
verified backups outside the project. Re-running a completed installation
changes nothing. A write failure attempts to restore exactly the bytes it wrote.

The installer performs no dependency installation, firmware build/upload,
filesystem upload, NVS/SD modification, commit or push.

The new icon is a separate SD file: upload **faultline-01.webp** through SD Files
to **/rpg/images/**. A project copy is in `phone-ui/assets/faultline-01.webp`.
It is not embedded in firmware. The original source and existing approved icons
remain intact. The SD endpoint is `/assets/faultline-01.webp`; a missing SD file
remains an explicit error, never a firmware-image fallback.

After your own build/upload and page refresh the startup line is:
`RPG | UI=BRAKK-01 | HEROES=1-4`. `/api/state` reports milestone `brakk-trial-01`;
the actual combat scenario is `brakk-trial-01` only after Brakk's Start succeeds.

## One physical acceptance check

1. Use only Brakk 01 on T19, facing T23, and piece 10 on T23, facing T19.
   Upload the new SD icon, refresh the root page and tap Start. If initiative
   gives the Raider the first activation, follow its announcement/placement first.
2. On Brakk's turn tap Faultline once. The line T23-T27-T31 should appear and
   automatically turn into a moving gradient; SLAM must be clearly visible.
   Tap SLAM and compare the large damage number with the Raider's HP decrease.
3. End the turn, follow the Raider's action, then try Weapon Strike on Brakk's
   next activation. Note whether the next press is obvious, whether you watch the
   board, and whether impact and a critical hit feel distinct. Faultline should
   become available on Brakk turn 4 when first used on Brakk turn 1.

Record one concrete problem if anything is unclear, preferably with `/api/state`.
This is the first skill/feedback trial, not the complete three-part level-3 room
from the design document. A later update adds Breach before that room is playable.

## Verification boundaries

Host checks cover the real C++ rules/engine/HTTP/LED overlay and Node DOM flows,
including legacy encounters and general 1-4-hero APIs. Installer checks separately
exercise preflight, known variants, idempotency, external backups and rollback.
These checks do not constitute an ESP32 firmware build, a rendered-browser test,
a real Android test or a physical-board test. No host dependency was installed.

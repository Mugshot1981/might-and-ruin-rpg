# Boss Trial 02 — board effects and readable combat

Source: `Mugshot1981/might-and-ruin-rpg`, `main` checkpoint `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`, plus the exact known local Interface 02 and Boss Trial 01 patches. Boss Trial 01 was built and flashed by Joas; the observed serial line was `RPG | UI=BOSS-01 | HEROES=1-4`. This installer requires those exact known source bytes. Its new identification is `RPG | UI=BOSS-02 | HEROES=1-4`.

## Current decisions

One phone controls Brakk and Veyra against the AI Solar Arcanist. Initial screen: place the three calibrated pieces and tap Start. Pattern IDs are Brakk 01, Veyra 03 and Solar Arcanist 10; Joas explicitly confirmed the boss pattern. Every board tile must have a usable reading, all three pieces must be unique, and extra known pieces prevent starting. No recognition margins, calibration, NVS, CAN, pins, geometry or physical LED driver have changed.

Start uses the existing session, fixed-hero, binding and combat modules. It joins the one controlling browser only when Start is tapped. SD Files explicitly claims the same Player 1 position before opening maintenance. Existing general 1–4 hero/player APIs and legacy encounters remain available; the quick trial is the new default presentation. Another controlling browser cannot take over an occupied trial. Existing End Game returns to placement so the fight can be tried again.

All three units have a phone card with actual HP and maximum HP, a bar, name and SD portrait. Damage/healing events animate in very large type with the affected unit's name. Critical events add a gold CRITICAL! presentation, board burst and distinct sound. Exact applied amounts are shown, so healing is capped by missing HP. The Health button is removed from this trial. No digital room or moving board avatars are rendered. Historical Health diagnostics remain in the API for backward compatibility, not in the player flow.

Boss movement, turning and skills have an explicit announcement. The phone names the action and relevant target/destination. There are 1,200 ms to read it, then 600 ms of board buildup before the action executes. Physical movement/facing are still confirmed before further action. Sunray retains its separate charge activation and fire activation; both are announced. The AI and damage remain turn-based, not continuous real-time combat.

## Provisional numbers

Heroes 12 HP each; boss 18 HP. Existing 2 AP and at most one offensive action per activation. Every hero skill costs 1 AP. Cooldowns are own-activation intervals, displayed only with the existing radial grayscale wipe. Cast at own activation 1 with interval 3 becomes available in activation 4.

| Skill | Current trial behavior | Interval |
|---|---|---:|
| Sword Strike | Existing adjacent/front-arc enemy target; a continuous red/orange/green light swirl revolves on the six adjacent physical hexes. Tap judges the enemy hex's position in the swirl. Base 1/2/3, bright-green critical 4. Allies are not hit. | 1 |
| Breath | Rotating cone reaching three hexes, up to 9 cells in a 1/3/5 fan. Tap chooses its direction and timing. 1/2/3 damage, critical 4. Enemies only. | 2 |
| Push | One adjacent enemy one free hex directly away, facing preserved. A traveling effect precedes/ accompanies physical placement; placement commits the action. | 2 |
| Flame Leap | Trace up to two adjacent free hexes, placing the piece on each. Every confirmed visited cell, including departure, becomes fire. The first step spends the single AP and cooldown; the second is part of that same action. Finish Trail can end after the first step. No automatic choice of an intermediate cell; no jumping over an occupied step. | 3 |
| Healing Stream | Preview eligible wounded friendly units (self included) within three hexes. Tap a hero card to select; tap the skill to start. A stream reaches the target, then red/orange/green timing repeats in both directions. 1/2/3 HP; critical 5 HP total. No overload. | 4 |

The 20% rear modifier and existing rounding remain for direct hits: normal green Sword 3 becomes 4 from behind, critical Sword 4 becomes 5. Breath/environment damage has fixed values. Fire still deals 1 on later entry to any unit and lasts until round +2. The caster is not burned while tracing its own route. Preview and sensor-interrupted timing spend no AP or cooldown; a committed poor timing result/timeout does.

Boss numbers remain Bolt range 3/base damage 3 with facing, Lightstep up to 2 hexes, Nova 3 to adjacent heroes, Sunray core 6/flanks 2. At least one ordinary activation separates heavy supers. Correct physical placement always precedes the boss's next action.

## Timing and effects

The sword swirl and Breath revolve every 2,400 ms: each direction takes 400 ms. At a direction's centre the critical window is +/-70 ms (140 ms total); ordinary green is within +/-150 ms; orange within +/-400 ms for Sword; farther timing gives 1. Breath direction is selected from the current 400 ms sector, with the same central critical window. Healing cycles every 1,400 ms, with a bright centre at 700 ms: +/-70 ms critical, +/-150 ms green, +/-350 ms orange, otherwise red. RGB values and brightness interpolate continuously between these positions; quality is quantized to the listed amounts.

There is a 1,200 ms start/stream warmup. Timing ends after 20 seconds if not completed. The phone takes five clock samples, uses the best round trip and timestamps the initial touch, not HTTP arrival. Timing starts only with estimated clock uncertainty <=35 ms. The server rejects delivery outside -100..750 ms without a cost. None of this measures actual physical LED/touch/audio latency. The existing physical RMT LED output and 50 ms board frame cadence are unchanged. Real board testing remains essential before calling the narrower timing fair.

Effects include an off-hero gradient swirl, moving cone, healing stream, per-LED multicolour fire, traveling Push/Bolt/Lightstep and critical bursts. Sensor/restoration/removal instructions retain priority. Short effects expire and restore the normal board cues.

## Art and SD

All image bytes remain on SD. No skill or portrait image is embedded in the firmware. Extract the eight supplied WebPs and upload the individual files to `/rpg/images/` through SD Files. Do not upload the ZIP itself. The five existing skill icons and Brakk remain unchanged; Veyra and Solar Arcanist are new 256px WebP portraits. Healing Stream temporarily reuses the existing green healing icon.

The previous missing-icon symptom was traced with Joas: the direct `/assets/sword-strike-01.webp` route returned `SD file unavailable`, and the five files were not in `/rpg/images/`. Joas is placing them in that folder. Existing asset routes are retained, and host HTTP checks stream the actual seven skill/new-portrait WebPs byte for byte.

The approved Duskborn master was retrieved and its SHA256 matched `093980e7e96fdef9d0f83e3692688d4444a0f4a54c1e434e1016947348f6eaa0`. Veyra preserves the second master's character: blue-gray skin, long swept ears, dark braid, angular adult face and starter clothing. Both new portraits reuse the approved Brakk hex frame/material composition; Veyra has a blue inner rim, the boss a gold one. Original reference files are unchanged. New art is for this trial, not a class/stat assignment.

## Verification and one physical trial

`python3 tools/check_host.py` runs shared legacy regressions plus quick-start/ownership, current skills, critical/healing events, target cards, boss intent delay, stepwise fire, feedback, actual SD routes and Node DOM tests. These are host tests with hardware/HTTP/DOM boundaries. PlatformIO and an operational local browser binary are unavailable here. The cloud browser could not access the local preview server; there is no claimed rendered-browser/phone/ESP32/physical verification for this update.

After installing, Joas builds and flashes the firmware, uploads the eight WebPs to the stated SD folder and refreshes the phone. One physical acceptance run: place Brakk/Veyra/Solar 01/03/10, Start, then play one complete boss fight. Use every hero skill and observe a boss movement and announced attack. Check that the floating number identifies the affected unit, HP matches, the route follows the chosen steps, and a bright-green crit feels both difficult and rewarding. Report timing fairness/readability, clarity of boss intent and whether play is enjoyable; a win or loss is equally valid. These are starting numbers, not a measured win rate.

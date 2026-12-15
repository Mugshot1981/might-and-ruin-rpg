# Brakk Timing 01 — three cycles, then the weakest hit

Approved increment, 12 December 2026: change only the timing deadline for Brakk's
Weapon Strike and Faultline. Source: exact delivered Audio Mixer01, 202 known
files, above RPG main `4bfea7aabc3694e2399a3e86511c843cc96d9ca2` and the known
local Brakk02/PI build repair. The installer checks that source, not a presumed
matching GitHub tree. No Breach, talent, item or other progression is added.

## Player rule

Tap once to begin. The existing 650ms preview does not count. After it, there
are three complete timing cycles:

| Skill | One cycle | Three-cycle input window |
| --- | --- | --- |
| Weapon Strike | One complete 2.4s revolution around Brakk | 7.2s |
| Faultline | One complete 1.2s outward pressure-wave pass | 3.6s |

A timely STRIKE/SLAM uses the existing continuous damage grading. With no valid
press within the window, the engine applies the lowest execution factor, 0.5,
to the same existing targets. This is actual damage with ordinary Armor,
rounding and, for Weapon Strike, the existing rear bonus. It consumes one AP,
the one offensive action and the ordinary skill cooldown exactly once. It
produces the ordinary board impact, sound effect, large phone number and HP
change; there is no additional penalty attack.

Against the front-facing provisional Raider (Armor20), Brakk's WD20 gives
8 actual damage on expiry. A rear Weapon Strike gives 10. Faultline applies the
same lowest factor independently to all enemy targets on its original line;
allies are safe. Existing health values and powers remain unchanged.

After the third cycle, affected tiles stay red: the animation cannot start a
fourth lap. The short connection allowance described below may be visible as
a red hold before impact. Help and the existing phone prompt explain the three
cycles; normal STRIKE/SLAM, HP cards and controls are retained.

## Timing and physical certainty

The existing valid press timestamp and maximum 750ms network-transport allowance
remain. At the end of the visible window the engine stops offering new timing
opportunities. It waits at most those 750ms for a press actually made before the
cutoff; that press retains its timestamp-derived result. A press made at/after
the cutoff always gives the lowest result, even if a fourth-cycle timestamp
would otherwise be green. If no valid press arrives, expiry resolves once at
input-end +750ms. No extra gameplay cycle is added.

Thus a fully unattended attack finishes about 8.6s after selecting Weapon Strike,
or 5.0s after selecting Faultline, including preview and maximum transport hold.
The limit is polled on the existing main loop; actual physical LED/output
cadence remains unchanged. This host verification does not measure phone/wifi
fairness, perceived delays or colour separation on the board.

An uncertain/missing/moved piece retains the existing interruption/recovery
behavior. The full affected path is checked before an automatic hit too. If
uncertain, timing returns to preview without damage/AP cost; restore reliable
readings and restart normally. Clock wrap and duplicate requests must not
produce an extra hit or charge.

The shared engine/feedback path is reused; the three-cycle rule is selected by
Brakk ruleset and applies to its two allowed skills. Retained legacy/boss timing
keeps its previous policy. Revolution/pass speeds, gradients, critical window,
damage factors, AI tempo, facing, target areas, movement and multihero support
remain unchanged. This rule adds time pressure; it does not narrow an easy crit
window. Further difficulty tuning follows the physical test.

## Existing audio and assets

The mixer, its two RAM volume controls and SD media are unchanged. Joas has
physically confirmed simultaneous ambience/effects and independent volume
controls. The ambience loop transition remains untested. All images/audio stay
on SD. No new asset upload is required for this increment.

CAN, pins, wiring, physical geometry, calibration/NVS, empirical corrections,
recognition margins, low-level LED driver and PlatformIO configuration are
unchanged. No dependencies, native firmware build/upload, filesystem upload,
SD/NVS writes, commits or pushes are performed by the installer.

## Install

Run `might_and_ruin_rpg_brakk_timing_01.py` from the RPG project root. Every
affected file and unchanged source guard is checked before writes. Unexpected
contents stop the script; backups are verified outside the project. Known
partial application and reruns are safe. `--check` writes nothing.

After your own Build/Upload and refreshing the phone, expect
`RPG | UI=BRAKK-TIMING-01 | HEROES=1-4`, milestone `brakk-timing-01`.
The existing scenario id remains `brakk-trial-01` for loadout compatibility.

## One physical acceptance run

Place only Brakk01 on T19 facing T23 and Raider10 on T23 facing T19. Start and
follow the Raider's existing instructions first if it wins initiative. On
Brakk's turn select Weapon Strike, then do not press STRIKE. Count three full
revolutions after the preview: no fourth revolution, then one 8-damage hit,
Raider HP 40→32, one AP spent. End turn and follow the Raider. On the next Brakk
turn select Faultline and do not press SLAM. Count three full outward passes:
one 8-damage hit, Raider HP 32→24, one AP spent and the usual Faultline cooldown.

Report whether the cutoff is clear and whether the automatic hit appears once
with matching HP, sound and phone number. This is one short fight checking both
skills. Keep separate any judgement about whether the unchanged crit window
still feels too easy.

## Verification

Host C++ checks exercise both deadlines, preview exclusion, real Armor damage,
one AP/cooldown charge, a third-cycle crit, fourth-cycle timestamps, a timely
press arriving after the cutoff, red cutoff LEDs, uncertain unit/path readings,
ally safety, multiple targets, rear bonus, duplicate input and millis wrap.
The original source was run with the new expiry test first and failed because
it kept waiting rather than applying 8 damage. The repaired behavior then passed.
HTTP/Node DOM checks exercise server-driven expiry through the real API and
large 8-damage feedback/actual HP, alongside existing shared regressions.
Installer safety checks are separate from those source tests.

No native ESP32 build, firmware upload, rendered Android/browser check or
physical timing/LED/audio test is claimed. Do the acceptance fight above before
adding Breach as a separate increment.

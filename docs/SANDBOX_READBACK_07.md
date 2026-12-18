# Sandbox/readback07

Approved 18 December2026. Source: RPG main60d9dc8 with Warrior03, TalentUI04,
SkillInput05 and SkillInput06 installed. This increment adds one practice target
and corrects the damage-reading window after the board result animation.

## Training Dummy

The Sandbox catalogue gains Training Dummy, logical monster ID9. Its maximum HP
is50,000 for each of the1–4 hero profiles; Armor and Ward are0. It uses the
existing label fallback, physical free-foot binding and full-board placement.
It has no new image/SD asset or physical magnetic profile.

Training Dummy is always passive. Setup ignores an activation request, both
activity checkboxes are disabled, and the engine rejects activation. A separate
fixed-passive mask preserves this rule across Reset Fight. Existing monsters
retain their configurable activity and original AI. Dungeon selection still
uses the original Dungeon predicate and excludes this Sandbox-only target.

The existing engine requires a positive internal attack statistic. The profile
retains an unused value1 rather than weakening that shared validation. The
fixed-passive mask prevents the unit from taking an activation or attacking.
It never moves by itself; existing forced movement and physical repositioning
while paused remain the normal rules. Reset Fight restores50,000 HP.

## Damage result and board timing

Damage/HP still change immediately at impact. Each damage-event receipt now
records its board timestamp. The HTTP stream sends `lightRemainingMs` for that
receipt using the same result-envelope duration as the LED renderer:1000ms for
the weapon/Dungeon rules and1100ms for retained legacy trials. Shorter special
effects may finish before that envelope; the reading window never ends early.
Existing animation durations, gameplay, cooldowns and sound stay unchanged.

On the phone, a damage number appears immediately and remains stationary through
the remaining board-result light window. It then stays fully readable for three
seconds before a300ms opacity fade. Queue entries keep their own local light
deadline so delayed delivery, queued hits and repeated polling cannot restart
the light delay. The existing per-target queue remains sequential.

Choosing the next skill, ending the turn or making an actual own physical move/
turn retires displayed/queued old damage. No extra acknowledgement is required.
Healing, missed-shot and Dazzling status receipts retain their former durations.
Boot/session/room changes still clear the whole receipt context. The strict
client accepts an optional bounded0–1100ms field for old-fixture compatibility.
All ordinary Sandbox and Dungeon damage shares this presentation.
Reset Fight also resets the receipt cursors when the board counters restart,
so an old result disappears and the first new hit is displayed again.

## Checks and delivery

Native tests cover1–4 heroes, forced inactivity, disabled activation, normal
turns, no self movement/attacks, reset and Dungeon exclusion. Real HTTP tests
check the catalogue,50,000 HP, immediate damage,1000/500/0ms event deadlines,
physical movement and reset. UI tests advance a simulated clock across repeated
polls to check the complete light+3s hold/fade, late delivery, next action,
physical movement, catalogue choice and retained healing duration. The shared
host-check entry point includes these tests. Existing Sandbox/Dungeon/Dawn/input
regressions are separate from installer safety tests.

Apply the safe standalone Python from the existing project directory. Preflight
checks every affected file before writing; backups remain outside the project;
rerun/partial installation and rollback are supported. Then use the existing
separate Build/Upload and completely reload Samsung Chrome. No new SD files,
dependency installation, Git mutations, firmware build/flash or physical board/
SD/NVS operation is performed by the script. Host/UI checks do not prove real
phone timing, visual layout or physical board acceptance.

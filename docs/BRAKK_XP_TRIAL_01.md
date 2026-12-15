# Brakk XP Trial 01

Approved 13 December 2026: start at level 1 / 0 XP and fight three attacking
minions in succession. A kill gives XP once; three kills reach level 2 and
award one unspent talent point. This is a gameplay trial, not the finished
dungeon or the interactive talent tree.

## Start and controls

The placement screen defaults to **Minion Run · earn XP**. Place Brakk
**piece 01** and the temporary Raider **piece 10** on any two certainly
recognized board hexes, with valid facing. Tap Start. One phone controls Brakk.
There is no digital board on the phone.

Weapon Strike and Faultline use their existing timing, AP, cooldowns, facing,
LED grades and audio. Breach remains on the adjustable six-slot bar as an
unlearned skill: reaching level 2 earns a point without automatically buying
Breach. The prepared level 1–3 profiles, Weapon Damage 20/22 and Raider HP
40/100/200 remain available by selecting Skill Practice or Combat before Start.
Prepared profiles do not change earned XP; Practice targets give no XP.

## Provisional numbers

| Unit / reward | Value |
| --- | --- |
| Brakk start | 80 HP, 20 Weapon Damage, 40 Armor, 10 Ward |
| Each minion | 40 HP, 20 raw attack damage, 20 Armor, 10 Ward; melee AI |
| Kill 1 / 2 / 3 | 8 / 16 / 24 total XP from a fresh test |
| Level 2 | 24 XP, 84 Max Health, one unspent talent point |

The 24 XP boundary supersedes the earlier provisional 100 XP boundary for
this trial. Subsequent level thresholds are not defined here. Level 2 is the
trial's progression limit; XP can still accumulate in repeated encounters.
Current HP stays unchanged on level-up. Increasing Max Health is not a full
heal or revive. With this defense, a frontal green Weapon Strike deals about
17 damage and a critical about 25, so a minion takes roughly two to three good
hits. A normal frontal minion hit deals about 14 damage to Brakk. Timing,
facing and movement therefore matter; survival is not guaranteed.

## Physical sequence

After a kill, remove piece 10 completely. The software must observe its
certain absence. It then lights a free spawn hex two straight steps from
Brakk. Place piece 10 there, facing the indicated direction toward Brakk.
The next minion starts only after all readings are steady and both pieces
match their required positions/facing. Wrong placement, facing, duplicates,
other pieces and uncertain readings cannot advance the sequence or award XP.

Brakk's remaining HP, skill cooldown counters, damage history and earned XP
carry between minions. A new encounter activation grants the normal AP;
the initial initiative order is retained. Ambience continues while placing
the next minion. Physical placement is waiting time, not an extra AI attack.
After minion 3 the trial ends. The phone shows the actual level, XP and unspent
point, with short XP/level-up feedback that does not interrupt the board action.

## Restart and fresh test

| Menu action | Result |
| --- | --- |
| Restart Encounter | Start the three-minion sequence again at the current certain positions. Restore HP/AP/cooldowns; keep earned XP, level and unspent points. |
| New Test — Level 1 | Clear this trial's earned growth; start with level 1, 0 XP, zero points, starting weapon and starting skills. Keep the chosen skill-slot layout. |

Place both pieces with valid facing before either action becomes available.
In prepared profiles Restart Test keeps the selected test settings. New Test
switches to the earned-XP minion run. Boot, generation, owner and fresh-reset
revision checks reject old/foreign requests. A rejected reset does not clear XP.

Defeat keeps XP and level. **Progress is RAM-only in this increment:** refreshing
the phone or restarting an encounter retains it; restarting/powering off the
board clears it. Durable character saving, talent purchases and inventory/bags
are separate next increments. No NVS changes or automatic SD writes are made.
The agreed future rule remains permanent XP/levels/talent choices and unsafe
new loot until success; this increment does not yet create loot.

## Source, installation and boundaries

Source: exact delivered Brakk Range01 (233 files) on RPG main checkpoint
`4bfea7aabc3694e2399a3e86511c843cc96d9ca2` plus its known local patch chain.
The installer checks all changed and guarded files before writing, rejects
unknown contents/extra source files/symlinks, backs up outside the project,
supports reruns, and restores original bytes after a write failure.

From the RPG project folder run exactly:

```bash
python3 ~/Downloads/might_and_ruin_rpg_brakk_xp_trial_01.py
```

Do your own Build/Upload afterward and refresh the phone. Expected startup:
`RPG | UI=BRAKK-XP-01 | HEROES=1-4`; `/api/state` milestone `brakk-xp-trial-01`.
No new SD images/audio are needed. Shared character XP is independent of
physical patterns; the minion count, reward, stats, curve and spawn placement
are trial data. Existing general 1–4 hero, boss and legacy flows remain.

Software verification covers actual C++11/Arduino-PI host compilation, the
real HTTP/AI/damage/LED-grade flow, once-only rewards, all placement guards,
defeat/restart/fresh-reset behavior, prepared profiles, UI actions, native
landscape DOM/CSS and safe installer behavior. These are separate from an
ESP32 firmware build, real Android rendering and a physical board test.
No dependency install, firmware build/upload, filesystem upload, NVS write,
real SD write, commit or push is performed.

## One physical acceptance run

Select Minion Run and start with 0 XP. Fight, follow every removal/placement
signal, and check 8 → 16 → 24 XP after the three kills. Confirm level 2 and
one unspent point; Breach stays unlearned. Then choose Restart Encounter:
level/XP/point must remain. Choose New Test — Level 1: they must return to
1 / 0 / 0. If defeated earlier, confirm XP remains before restarting. Report
whether fighting toward that first level feels rewarding and whether the
physical respawns keep the pace, alongside any incorrect number or placement.

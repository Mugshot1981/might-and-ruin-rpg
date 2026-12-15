> Huidige lokale uitbreiding: **Dungeon01**, boven de werkende Weapons01. Zie [docs/DUNGEON_01.md](docs/DUNGEON_01.md) voor de twee kamers en de fysieke controle. Geen ESP32-build/flash uitgevoerd.

# Might & Ruin RPG

Current increment: **Brakk Loot01**, on the exact locally installed Inventory02
patch chain. Raider deaths leave1gold and have20% chance of one extra item
(1%Rare per Raider).18approved loot items, shared rarity colors and gear Ward.
Earned starter values:20Weapon Damage/10Armor/0Ward. Breach appears in the bar
only after learning its talent. The test arena keeps three-enemy waves, one
level/fullHP per completed wave and manual rest/continue.

Read [values, loot rules, installer, SD files and control boundaries](docs/BRAKK_LOOT_01.md).
Expected startup: `RPG | UI=BRAKK-LOOT-01 | HEROES=1-4`.
Copy the18new loose WebPs from the separate SD ZIP into `/rpg/images/` and keep
the existing files. Host checks: `python3 tools/check_host.py`.

Source: RPG main `4bfea7aabc3694e2399a3e86511c843cc96d9ca2` plus the exact local
patch chain through Inventory02. That chain is not claimed to be on GitHub.
Inventory, progression and gold are RAM-only. Prepared test profiles remain
separate from earned equipment. Current decisions are in [AGENTS.md](AGENTS.md).

## Historical Boss Trial02 baseline

Current playtest: Boss Trial 02. Place Brakk01, Veyra03 and Solar Arcanist10, then Start on one phone. Visible HP, announced boss actions, gradient timing/criticals and SD portraits.

Read [rules, installation, verification and the physical test](docs/BOSS_TRIAL_02.md). Identification: `RPG | UI=BOSS-02 | HEROES=1-4`; PlatformIO environment `rpg_board_basis`.

Extract and upload the eight supplied WebPs to `/rpg/images/` through SD Files. All images remain on SD. The firmware embeds code/fonts only. Existing recognition, calibration/NVS, CAN, wiring, geometry and physical output driver are unchanged.

Source: RPG `main` checkpoint `4bfea7aabc3694e2399a3e86511c843cc96d9ca2` plus the known local patch chain through Boss Trial 01. The Boss02 installer verifies that exact source basis, backs up outside the project, stops on unexpected content and supports reruns. It never builds, flashes, installs dependencies or writes NVS/SD/Git history.

Host checks: `python3 tools/check_host.py`. A passing host suite is separate from an ESP32 build, firmware upload, rendered-browser check and physical board test. Historical decisions remain in their milestone documents; the latest explicit decisions are in [AGENTS.md](AGENTS.md).


## Historical Brakk Trial 01

The default placement is now Brakk 01 versus the temporary Raider piece 10.
Brakk has Weapon Strike and Faultline, 80 HP / 20 Weapon Damage / 40 Armor / 10 Ward.
First tap starts the board preview and timing; press STRIKE or SLAM for impact.
Upload `faultline-01.webp` to `/rpg/images/` through SD Files. Images stay on SD.
See [BRAKK_TRIAL_01.md](docs/BRAKK_TRIAL_01.md) for scope, install, exact controls,
software verification boundaries and the single physical acceptance check.
Breach and the talent/loot progression remain later increments. The general
1-4-hero APIs and retained boss flow are still host-tested.

### Brakk Progression01

Current local increment: level1–3 prepared profiles with Breach, Full Weight
and Weapon Damage20/22. Choose on placement, inspect Inventory/Talents in play.
Rules, controls, software boundaries and one physical comparison:
[docs/BRAKK_PROGRESSION_01.md](docs/BRAKK_PROGRESSION_01.md).
Expected startup: `RPG | UI=BRAKK-PROG-01 | HEROES=1-4`.

### Breach Audio01

Breach now uses its own SD file `/rpg/audio/breach1.wav`. Upload the prepared
export from `sd-assets/brakk-breach-audio-01/audio/` with SD Files, then start a
new trial. Faultline, the five sword effects and ambience keep their own sounds.
Details and one board check: [docs/BRAKK_BREACH_AUDIO_01.md](docs/BRAKK_BREACH_AUDIO_01.md).

### Brakk Test Lab01

The quick setup now defaults to Skill Practice with a passive200HP Raider and
Breach in slot2. Choose level, weapon, mode, enemy HP and skill order before Start.
Menu → Restart Test keeps the settings and uses the current certain placement.
Rules and one physical test: [docs/BRAKK_TEST_LAB_01.md](docs/BRAKK_TEST_LAB_01.md).
Expected startup: `RPG | UI=BRAKK-LAB-01 | HEROES=1-4`.

### Brakk Skill Bar01

Edit Skill Bar rearranges all six positions by drag or tap-swap. Done confirms;
this phone remembers the character's preference. Breach rushes1–3 free straight
hexes in any direction, including retreat, and uses its own SD icon without USE.
Upload `breach-01.webp` to `/rpg/images/`.
Details and one board check: [docs/BRAKK_SKILL_BAR_01.md](docs/BRAKK_SKILL_BAR_01.md).
Expected startup: `RPG | UI=BRAKK-BAR-01 | HEROES=1-4`.

### Brakk Range01

Breach now fills every reachable free hex within3 steps, with turns in its path.
Hold a current Brakk skill for its guide and physical board range; Close restores
normal feedback. Short tap still uses the skill. Range inspection spends no AP
or cooldown and yields to placement, real skills and AI.
See [docs/BRAKK_RANGE_01.md](docs/BRAKK_RANGE_01.md) for the single board test.
Expected startup: `RPG | UI=BRAKK-RANGE-01 | HEROES=1-4`.

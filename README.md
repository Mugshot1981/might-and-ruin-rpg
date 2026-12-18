> Huidige uitbreiding: **Dawn Timing01**, boven exact Sandbox02 op RPG main `42c5ad2b31068d8730cecaad2ec9941d3d331658`. Drie afzonderlijke spelllichtspellen, gedeeld door Sandbox en Dungeon. Zie [docs/DAWN_TIMING_01.md](docs/DAWN_TIMING_01.md).

# Might & Ruin RPG

Current startup: `RPG | UI=DAWN-TIMING-01 | HEROES=1-4`. Kies **Dungeon Test** of **Sandbox**. Bestaande SD-media blijven voldoende. Bron-/hostcontrole: `python3 tools/check_host.py`.

## Historical Brakk Loot01

Historical increment: **Brakk Loot01**, on the exact locally installed Inventory02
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


## Dungeon04 — huidige speeltest

Zie [DUNGEON_04.md](docs/DUNGEON_04.md) voor de installatie en volledige nieuwe werking.
Opstartregel: `RPG | UI=DUNGEON-04 | HEROES=1-4`.
Sorting Alcove bevat de voedselrace, twee zoekbare tafels en een solo-oplosbare touwpuzzel.
Dungeon en Grind starten met alleen de wapenaanval; de eerste treffer geeft één talentpunt
zonder levelwinst. Warrior en Dawnweaver kunnen worden gecombineerd; iedere hero houdt
eigen uitrusting, talenten, cooldowns en skillvolgorde, ook op één telefoon.
De twee testkamers bieden maximaal 6 van de 10 voedselonderdelen voor de volledige dungeon. Een level-6-Dawnweaver
kan via de bestaande Grind-golven worden getest. Nieuwe kamer-2-tekst is nog niet ingesproken.
De patch doet geen automatische build/upload, SD/NVS-write of Git-commit/push.


## Dungeon05 — huidige correctie

Zie [DUNGEON_05.md](docs/DUNGEON_05.md). De mand en touwpuzzel vervallen; de twee testkamers bevatten maximaal 4 voedselonderdelen. Het gevonden touw blijft voor later. De zeven aangeleverde Dawnweaver-effecten spelen per spreuk als varianten via SD. Nieuwe kamer-2-opnameteksten staan in [DUNGEON_05_NARRATION.md](docs/DUNGEON_05_NARRATION.md); de WAVs moeten nog worden aangeleverd. Opstart: `RPG | UI=DUNGEON-05 | HEROES=1-4`.


## Volume01

De startpagina van Dungeon Test heeft een directe Volume-knop. Muziek en effecten kunnen vóór Start worden gedempt, zonder automatisch een speler aan te melden. Installeer volgens [VOLUME_01.md](docs/VOLUME_01.md); geen nieuwe SD-bestanden nodig.

## StateStream01

De gedeelde `/api/state`-uitvoer wordt in kleine HTTP-chunks opgebouwd en verstuurd,
zodat de volledige JSON niet tegelijk in één grote String hoeft te passen.
Alle spelgegevens, UI en SD-media blijven gelijk. Zie
[STATE_STREAM_01.md](docs/STATE_STREAM_01.md) voor de vastgestelde afgebroken
API-uitvoer, bronversies, softwarecontroles en de ene fysieke hertest.

## NarrationSkip01

Iedere dungeonvertelling heeft een SKIP-knop in de bestaande overlay: gesproken
narratie én verhaaltekst, in kamer1, kamer2 en volgende kamers.
Die stopt stem en tekst en laat het spel met dezelfde HP/AP verdergaan.
Zie [NARRATION_SKIP_01.md](docs/NARRATION_SKIP_01.md). Geen nieuwe SD-bestanden nodig.


## Sandbox01 — historische eerste versie

De startpagina biedt uitsluitend **Dungeon Test** en **Sandbox**. Kies in Sandbox
één tot vier heroes en de gewenste monsters; plaats zelf vrije voeten waar je wilt.
De herkenning koppelt iedere voet aan de aangeboden mob. Begin gepauzeerd met vrije
talenten en echte dungeonitems, en hervat om dezelfde gevechtsregels te testen.
Monsters kunnen afzonderlijk passief blijven of hun bestaande AI gebruiken.
Zie [SANDBOX_01.md](docs/SANDBOX_01.md). Opstart:
`RPG | UI=SANDBOX-01 | HEROES=1-4`. Geen nieuwe SD-media nodig.

## Dawn Media02 — huidige spellfeedback

Sunlance gebruikt drie gouden laadstralen met drie aankomsttikken, ook aan de
bordrand, gevolgd door één brede gouden straal. Dazzling Light heeft twee brede
ringen en een popup met de echte schadevermindering. Beide gebruiken hun eigen
goedgekeurde iconen en de nieuwe Explosion/Ghost-opnamen. Gedeeld door Sandbox
en Dungeon; Mending Light en bestaande spellwaarden blijven gelijk.
Zie [DAWN_MEDIA_02.md](docs/DAWN_MEDIA_02.md) voor de veilige patch en de vier
handmatig te uploaden SD-bestanden. Opstart `RPG | UI=DAWN-MEDIA-02 | HEROES=1-4`.

## Dawn Audio03 — huidige voorbereiding

De Dawn-spreuken gebruiken de aangeleverde opnamen in plaats van elektronische
piepjes: Swoosh003 bij iedere Sunlance-laadstraal, drie korte Water-pulsen voor
Mending Light en Shimmers bij de Dazzling-start. Timing, iconen en uitvoerings-
opnamen blijven gelijk. Zie [DAWN_AUDIO_03.md](docs/DAWN_AUDIO_03.md).
Slechts drie nieuwe SD-WAVs nodig; opstart `RPG | UI=DAWN-AUDIO-03 | HEROES=1-4`.

## Disconnect01 — huidige UI-correctie

De gedeelde telefooncontrole accepteert een geldige skillpreview met toegestane
potionactie, zodat de gemelde spelstaat niet ten onrechte "Board disconnected"
veroorzaakt. Serverregels, audio en SD-bestanden blijven gelijk. Zie
[DISCONNECT_01.md](docs/DISCONNECT_01.md). Geen nieuwe SD-upload nodig;
opstart `RPG | UI=DISCONNECT-01 | HEROES=1-4`.

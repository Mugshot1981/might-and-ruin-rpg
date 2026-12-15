# Might & Ruin RPG

Dit project is gescheiden van de bestaande Might & Ruin-wargame.

- De fysieke bordbasis is vastgelegd op commit 4bfea7a. De huidige uitbreiding is interface 02 (docs/INTERFACE_02.md), boven interface 01 (docs/INTERFACE_01.md), op webassets 01, SD-beheer 01 en de bestaande combatproef 02. De lokaal geïnstalleerde sessie-/combatuitbreidingen zijn leidend zolang ze nog niet gepusht zijn.
- Sessies met één tot vier heroes en hun bestuurders bestaan alleen in RAM. Een telefoon onthoudt zijn eigen herkenningssleutel in browseropslag; een herstart van het bord wist de sessie en de hero-koppelingen.
- De bordlaag rapporteert waarnemingen. CombatEngine beheert geldige spelposities en AP/HP; algemene RGB-ledhints veranderen geen waarnemingen. Profielwaarden blijven in combat_profile.cpp.
- Alle heroes zijn bondgenoten ongeacht telefoon-ID. Mobs zijn AI-vijanden en tellen niet mee voor party-schaling. De gekozen partygrootte blijft tijdens combat vast.
- Aantallen en mobtypes komen uit EncounterDefinition en MobDefinition in combat_profile.cpp. Combat, koppeling, API, telefoon en feedback verwerken lijsten zonder vaste G1/G2-logica. De proef bevat twee Goblin Warriors; het beschikbare gedrag is voorlopig melee. De fysieke patrooncapaciteit begrenst de bezetting.
- Behoud de fysieke en logische stand apart: geen AP op basis van een onzekere meting; herstel na een verkeerde handeling; oude/dubbele verzoeken mogen geen extra acties veroorzaken.
- Combatproef 02 is tijdelijk in RAM. XP-balans en reddingsacties zijn voor deze bouwstap uitgesteld. Er wordt niet automatisch gecommit of gepusht.
- Fysieke patrooncodes, een karakter-ID, de menselijke bestuurder en bondgenoot/vijand zijn verschillende begrippen.
- Behoud de fysieke bedrading, tegelgeometrie, CAN-berichten en bestaande NVS-kalibratie-indeling. Deze mijlpaal leest kalibratie alleen.
- Houd hergebruik en bronversies bij in PROVENANCE.json. Algemene bordverbeteringen moeten beschikbaar blijven voor beide projecten.
- Bespreek codewijzigingen vooraf afgebakend met Joas. Eén controleerbaar resultaat per ronde, maximaal drie wijzigingsstappen.
- Lever wijzigingen als veilig, opnieuw uitvoerbaar Python-script. Controleer alle geraakte bestanden vóór schrijven; stop bij onverwachte inhoud; bewaar backups buiten de projectmap.
- Installeer dependencies, flash firmware en voer commits of pushes alleen uit als dat bij de afgesproken stap hoort.
- Houd sourcechecks, hosttests, ESP32-builds en fysieke bordtests uit elkaar. Claim geen hardwarewerking op basis van een hosttest.
- Gebruik meerdere agents alleen na afspraak over nut en kosten.

## Visuele referenties en goedgekeurde RPG-stijl

- De stijl van kamerproef 01 is op 7 december 2026 door Joas goedgekeurd. Lees vóór elk UI-onderdeel docs/STYLE_GUIDE.md én docs/style-reference/REFERENCE_STATUS.md; bekijk docs/style-reference/kamerproef_01.html daadwerkelijk als visuele referentie.
- De bestaande HTML blijft ongewijzigd als stijlreferentie. Twee latere besluiten zijn daarin nog niet geïmplementeerd: kamers bestaan uit volledige aansluitende hexen met muren langs hexranden; aanraken, focus en selectie volgen de hexcontour en tonen geen vierkant blauw vlak. Neem die oude geometrie/focusafhandeling niet blind over.
- Alle pagina’s zijn beeldvullend in landschapsstand. De dungeonruimte met het fysieke 37-tegelbord staat centraal en moet naast de bediening leesbaar blijven. De zichtbare ruimte en de betekenis van vloer, muur, doorgang en object komen uit dezelfde kamerindeling. De canonieke fysieke bordgeometrie blijft behouden.
- Digitale avatarbeelden bevatten geen vast H1-label, richtingspijl of HP-getallen. De interface tekent onder de avatar een dynamische HP-balk zonder cijfers. Exacte HP staan in het grotere heropaneel; voorbeeldwaarden uit de kamerproef leggen geen balans vast. De avatar-PNG blijft zonder vaste pijl. Volgens het latere expliciete besluit tekent de interface een aparte dynamische facingpijl bij heroes en enemies.
- Lees bij personages, avatars of nieuwe illustraties docs/ART_DIRECTION.md. Bekijk assets/art-reference/duskborn_master_01.png en voor Brakk ook assets/art-reference/brakk_avatar_01.png. De alerte Brakk-avatar met rode herkenningsrand is de goedgekeurde avatarreferentie; oudere grijns-, H1- en pijlversies zijn dat niet.
- Behoud de exacte referentiebestanden en controleer bij twijfel hun SHA256 in de gidsen. Afgeleiden krijgen eigen bestanden. Behoud de identiteit van Brakk, Veyra, Nim en Orren; gebruik voor bestaande Duskborn de juiste goedgekeurde afbeelding als bewerkingsbron en voor nieuwe illustraties de master als stijlreferentie.
- Gebruik phone-ui/style.css voor gedeelde stijlwaarden, phone-ui/ui.js voor hero-/HP-presentatie en phone-ui/room.js voor de hexkamer. Introduceer geen eigen kleuren, fonts, kaders of componentvarianten per scherm zonder afgebakende bespreking. Afwijkingen van de goedgekeurde stijl worden vooraf besproken.
- Houd besluiten en voorstellen gescheiden. De overige drie avataruitsneden/kleuren, monsterart, eerste-dungeonthema, spelgetallen en niet ontworpen componenten blijven open. De aanwezige goblins zijn technische proefmobs.
- Bordinterface 01 implementeert de hexkamer en hexselectie in de productiecode. De historische kamerproef blijft ongewijzigd. Kamerweergave en plaatsingsmasker gebruiken dezelfde RoomDefinition. Bespreek verdere UI-/spelcodewijzigingen apart. Rapporteer bron-, browser-, echte-telefoon- en fysieke bordcontroles afzonderlijk.

## SD-beheer 01

- SD via FSPI: CS10, SCK12, MOSI11, MISO13, 4 MHz; bron is de bestaande wargame-aansluiting. De huidige geluidstest gebruikt geen SD-audio.
- Schrijf uitsluitend onder `/rpg/` met `SdService`. `SdHttp` beheert routes/rechten; de beheerpagina hergebruikt de bestaande browseridentiteit. Geen NVS-wijzigingen en geen writes buiten de RPG-root.
- Brakk en het steenmateriaal worden vanaf SD gestreamd; fonts en de afbeeldingsvrije beheerpagina blijven in de firmware. De originele artreferenties in de repository blijven behouden.
- Eén upload tegelijk; uitsluitend host (vóór een sessie de eerste aangemelde telefoon), zonder actieve combat of speelstukkoppeling. Tijdens upload zijn sessie-/combatacties geblokkeerd.
- Gebruik begrensde chunks, correcte offsets, opgegeven grootte en CRC32; publiceer alleen een complete upload. `/rpg/.mr-part`, `.mr-backup` en `.mr-target` zijn gereserveerd voor tijdelijke opslag en herstel. Geen handmatige writes naar deze bestanden vanuit andere modules.
- Dit is bestandsbeheer; hero- of dungeonvoortgang wordt hiermee niet opgeslagen. Geen delete/rename-editor of audio-afspeelfunctie toegevoegd.
- De hosttests gebruiken een gesimuleerde SD en HTTP-server. ESP32-build, echte telefoon, fysieke SD en onderbrekingsproeven blijven afzonderlijke controles. Nog geen fysieke SD-werking claimen.

## Compacte webassets 01

- Gebruik voor de huidige UI `/rpg/images/brakk-01.webp` (256×256, met alpha) en `/rpg/images/stone-02.webp` (1280×720). Gelijke bestandsnamen onder `/assets/` zijn de HTTP-aliassen. Afbeeldingen blijven op SD, niet in de firmware.
- De goedgekeurde PNG `assets/art-reference/brakk_avatar_01.png`, oorspronkelijke `phone-ui/assets/stone-01.webp` en historische stijl-HTML blijven byte-identiek. De WebPs zijn mechanische exports zonder nieuwe beeldgeneratie.
- De bestaande kaderuitsnede was 68 bronpixels bij 1672×941. `board.css` gebruikt voortaan dezelfde relatieve uitsnede (verticaal 7.226355%, horizontaal 4.066986%); kaderbreedte en layout blijven gelijk.
- Bron-/exportchecksums, formaten en instellingen staan in `phone-ui/assets/manifest.json`; zie docs/WEBASSETS_01.md. Ontwerp toekomstige assets op hun werkelijke schermgebruik, maar leg nieuwe resoluties of beeldkeuzes apart vast.

## Werkende interface 01

- Root `/` opent de hoofdpagina. Voorbereiding: party kiezen → dungeonkeuze → bordopstelling. Koppelen verschijnt uitsluitend in de bordopstelling. Tijdens spelen: gedeelde kamer/37 hexen, zoom/pan, gemeten facing, beurtvolgorde en onderste skillbar.
- `SessionHero.id` is het actor-slot; `characterId` is Brakk/Veyra/Nim/Orren (1–4); `controller` is een werkelijk aangemelde browser; `pattern` is de fysieke herkenning. Verwar deze begrippen niet. `createParty` valideert en wijzigt de volledige party atomair.
- De host kan alleen aangemelde browser-ID’s toewijzen. Een browserkey identificeert een browser, geen fysieke telefoon. Deze ronde voegt geen heartbeat of opslag toe; de lijst is een registratie binnen deze bordsessie. Geen gesimuleerde spelerwissel uit het wireframe.
- `session.js` en `combat.js` valideren serverdata en voeren acties uit. `pregame.js` beheert de voorbereiding, `app.js` het spelscherm/menu, `board.js` de bestaande gedeelde bordweergave en API-polling; `camera.js` wijzigt alleen het zicht. `ui.js` blijft de centrale hero-identiteit/inspectie/HP-presentatie.
- Werkelijke acties blijven uitsluitend servergestuurd. Geen Move/Turn-knoppen of klikken om fysieke verplaatsingen te simuleren. Korte tik op Attack selecteert de aanval; een geldig enemy-doel voert de bestaande basisaanval uit. Lang indrukken toont uitleg zonder aanval. Alleen de actieve eigen hero kan handelen.
- Gelijke party en eigenaars bij terugnavigeren behouden de koppelingen. Een gewijzigde party vraagt bevestiging en maakt een nieuwe RAM-sessie; de NVS-kalibratie verandert niet.
- Inventory/Gear/Talents/Save/Load/Volume zijn zichtbaar uitgeschakeld. Geen voorbeeld-XP, voorbeeldtalenten, nieuwe lootregels of verzonnen voortgang uit het prototype. Verkenning/patrouilles blijven een aparte volgende ronde.
- Het bestaande Fighting Stick-icoon uit wireframe02 is mechanisch als 128×128-WebP geëxporteerd naar `/rpg/images/fighting-stick-01.webp`; bronidentiteit staat in het assetmanifest. Het volledige huidige SD-pakket is `might_and_ruin_rpg_sd_startbestanden_03.zip`. Brakk en steenmateriaal zijn ongewijzigd.
- Nieuwe firmware-identificatie: `MIGHT AND RUIN RPG | INTERFACE 01` en `RPG | UI=GAME-01 | HEROES=1-4`; `/api/state` meldt milestone `interface-01`. Na flashen alle spelpagina’s verversen.

## Interface 02 — correcties op de instap

- De expliciete besluiten in docs/INTERFACE_02.md gaan vóór de historische instap van Interface01: geen automatische speler bij openen, bewust Player1–4 kiezen, Player1 bepaalt het aantal spelers en dungeon, iedere speler kiest zijn eigen heroes. Keuzes/ready-status zijn gedeeld en servergestuurd; geen standaard-Brakk per browser.
- Vaste heropatronen: Brakk01 (Warrior), Veyra03 (Shaman), Nim02 (Archer), Orren04 (Berserker). Alle vier zijn gereserveerd; monsters gebruiken andere patronen. Herokalibratie en NVS-opslag wijzigen niet.
- Schadefeedback gebruikt de laatste acht werkelijke engine-events met volgnummer; geen wijziging in balans/actiegedrag. Fullscreen wordt vanuit een klik aangevraagd; geen claim van echte telefoontest op basis van de softwaretest.
- Firmware-identificatie GAME-02 / INTERFACE02. De bestaande SD-assets blijven gelden. SD-beheer neemt geen spelerspositie in: de gebruiker kiest eerst bewust Player1 op Home.

## Board Boss Trial 01 — current explicit decisions

- docs/BOSS_TRIAL_01.md records the agreed five hero skills, four Solar Arcanist skills, provisional values and controls. This later decision takes priority over historical phone-room and phone-HP presentation rules during RPG combat.
- The phone is the English character skill panel: first tap previews on the physical board, second starts, a further timing tap resolves Sword Strike/Breath; hold explains. Cooldowns use radial grayscale masks per own activation, without remaining-turn text. HP is on-demand on the board only.
- Preserve the existing style/assets, player/character selection, fixed patterns and 1–4 hero support. Reuse shared skill execution/feedback; boss profile and AI are encounter data/behavior. No energy, inventory, XP or talents in this trial.
- Physical placement and facing stay sensor-confirmed; unknown readings never become valid through a skill. No CAN/pin/calibration/margin/geometry change.
- No automatic dependency install, build, flash, NVS/SD write, commit or push. Host checks are distinct from an ESP32 build and physical acceptance.

## Boss Trial 02 — explicit playtest revision

- docs/BOSS_TRIAL_02.md supersedes the earlier Boss01 Health/Sparks/lobby trial presentation. One phone, Brakk01/Veyra03/Solar Arcanist10, place and Start; generic multihero APIs remain.
- All units show HP bars and values on the phone; huge damage/healing numbers and critical effects. No Health button or digital board. Boss intentions are announced before physical movement/skills.
- Gradient Sword swirl outside the hero tile; Breath range3 cone; traced adjacent Flame Leap route; selected friendly Healing Stream. Crit4 base damage (Sword rear5), crit5 HP total healing, no overload.
- All icons and portraits stay on SD under /rpg/images/. Never embed them as a workaround for missing SD files. Existing skill icons and approved Brakk/master references stay unchanged.
- Calibrated boss pattern10 was explicitly confirmed by Joas. Preserve all physical recognition, NVS, CAN, wiring, geometry and output-driver code.


## Brakk Trial 01 - current approved increment

- Joas chose incremental implementation after the Brakk design. First increment: one Brakk, Weapon Strike and Faultline, with the provisional Armor/Ward scale. See docs/BRAKK_TRIAL_01.md.
- Pattern 01 is Brakk. Pattern 10 is the temporary Raider piece by explicit user choice on 11 December 2026; it remains Solar Arcanist in the retained boss encounter. The physical piece does not determine the character's eventual build.
- Brakk starts at 80 HP, Weapon Damage 20, Armor 40, Ward 10; Raider 40 HP, damage 20, Armor 20, Ward 10. Normal AP/movement/turn/initiative behavior remains. Breach, talents, levels, loot and the weapon upgrade are subsequent increments.
- The first tap starts the short board preview and automatic timing. The next press is STRIKE or SLAM. Shared timing, damage, API and feedback are reusable; quick solo setup and enemy values are encounter data.
- Keep phone HP/large hit numbers, SD-only images, no digital phone map, and sensor-confirmed actions. Preserve hardware/calibration/CAN/geometry and generic 1-4-hero APIs. The optional known fullscreen repair is included in this delivery.
- No automatic dependency installation, firmware build/upload, filesystem upload, NVS/SD write, commit or push. Host tests and installer tests do not prove physical timing fairness or rendered phone appearance.

## Brakk Trial 02 — approved feedback revision

- Read docs/BRAKK_TRIAL_02.md. Scope: Raider skill icon, mouse hover / touch hold explanation, clearer timing and richer impact, and the six user-provided SD sound effects.
- Preserve all Brakk01 rules, timing windows, cooldowns, movement, AI tempo and generic 1–4 hero / legacy boss paths. No Breach/progression yet.
- Timing pixels use the same engine grade hue on each target; cosmetic brightness motion never changes the damage result. The wargame effecttest.cpp is visual reference only.
- Audio files stay under /rpg/audio/, images under /rpg/images/. Validate and prefix-load on trial start, refill bounded audio buffers on the main thread, use one I2S task with interruptible hit playback. No full-clip cache or PSRAM change.
- Keep existing I2S/SD pins, DMA/rate, calibration, physical geometry, CAN and recognition/output-driver files. Host/installer tests are distinct from an ESP32 build and physical timing/colour/audio tests.


## Brakk Audio Mixer 01 — approved increment

- Read docs/AUDIO_MIXER_01.md. One looping ambient layer during Brakk combat plus two effect voices; shared reusable mixer/API, encounter-specific ambient lifecycle.
- Menu → Volume: Ambience / Sound Effects, defaults 25/75, 0 mutes independently. Joined controllers share RAM settings; reboot resets; no NVS or new save behavior.
- Audio/images remain SD-only. Use /rpg/audio/dungeon_ambience_01.wav and the existing six WAV effects; loop with a short head/tail overlap, bounded streams and prefixes. No new decoder/dependency or full-clip cache.
- The approved buffering change supersedes the earlier Brakk02 DMA-preservation line only for audio queue length: 4×128 frames instead of 16×512. Keep I2S rate/pins, SD pinout/rate, CAN, NVS, geometry, corrections, recognition margins, LED output and game/timing rules unchanged.
- Retain the known Arduino PI macro repair. Host/DSP/API/Node/installer tests are distinct from an ESP32 build and real-board audio/phone measurements. No automatic dependencies, build/upload, SD/NVS writes, commit or push.


## Brakk Timing 01 — approved increment

- Read docs/BRAKK_TIMING_01.md. Weapon Strike/Faultline allow three complete cycles after their existing preview; no timely press resolves the real lowest-power hit, once, with normal AP/cooldown/Armor/facing and feedback.
- Speeds, gradient and crit window are unchanged. Stop timing animation at the cutoff; preserve the existing 750ms transport allowance for a genuinely on-time press. No fourth-cycle crit opportunity.
- Check physical units and the whole affected path before automatic damage. Uncertain readings retain recovery/preview without damage or AP cost; never force recognition.
- Reuse the shared engine/feedback, scoped by Brakk ruleset. Legacy/boss policy, audio mixer/RAM volume controls, SD assets, CAN, hardware, geometry, calibration, corrections and margins remain unchanged. No Breach/progression in this increment.
- Joas confirmed simultaneous ambience/effects and separate volume controls on the real board; the ambience loop boundary remains untested. This is a report of that audio test, not a claim that the new timing was physically tested.
- Deliver a preflighted safe Python installer; no automatic dependencies/build/upload/NVS/SD change/commit/push. Host, installer, native build and physical tests remain separate.


## Brakk UI01 — approved personal-panel hierarchy

- Read docs/BRAKK_UI_01.md and the approved docs/style-reference/brakk_ui_01.png. This later explicit Brakk layout decision supersedes its earlier equal-sized hero/enemy HP tiles and oversized End Turn. Historical style HTML/art masters remain unchanged.
- Your own hero stays left with portrait, HP and own AP. Compact NOW/NEXT portrait order above; inspected/acting enemy and its announcement stay in the smaller right card. Six fixed square skill positions; only two existing skills active. End Turn is separate and smaller, with44px touch height.
- Combat / Inventory / Talents replace branding in this combat header. Inventory/Talents are disabled placeholders until separately designed and authorized. No new inventory/talent/XP system or ability is introduced.
- Preserve hold/hover help and visible STRIKE/SLAM during timing, real HP/damage/crit feedback and no phone map. Local enemy inspection never casts or changes engine targets/AP. During an announced action or placement instruction, that actor keeps priority. Owned hero switches retain ownership and cannot hide active Brakk timing.
- Reuse existing SD assets, glyphs, fonts and shared identity/HP functions. New styling is scoped to Brakk; retained boss/legacy layouts, multihero APIs, audio/mixer/volume controls and approved Timing01 remain. The concept PNG is documentation, not embedded game media.
- Keep hardware, recognition, NVS/calibration, corrections, CAN, physical geometry, low-level LEDs, timing/damage/AI rules and PlatformIO unchanged. Distinguish host/DOM/browser-geometry/installer checks from a native build, rendered Android and physical board test. No automatic dependencies, build/upload, SD/NVS write, commit or push.

## Brakk Progression01 — approved level 1–3 test profiles

- Read docs/BRAKK_PROGRESSION_01.md. Joas authorized Breach, Full Weight and the first weapon upgrade in one safe installer. This supersedes their earlier deferral for this Brakk increment.
- Prepared levels1/2/3: MaxHP80/84/88, Armor40, Ward10; WD20 or22. Level2 has Breach, level3 also Full Weight. Select before Start; fixed during combat. Minimal read-only Inventory/Talents views show those choices; no XP, loot, persistence or full equipment system.
- Breach1AP/CD3, straight1–3 free hexes in any direction, ending beside an enemy. Tap USE then choose position/facing physically. Certain observations of the whole path are mandatory. Returning to the original tile/facing cancels without cost. Preserve ordinary landing entry consequences; no new hazard/engagement rules.
- Full Weight after at least2 Breach steps: +20% raw physical damage to the attack that same activation, all primary enemy targets, no ally damage. Consume on resolution; expire at next activation. Combine rear/execution/defense and round once at the end.
- Keep six icon positions, the corrected portrait turn line, approved UI/timing/audio and shared 1–4 hero/legacy/boss APIs. Reuse SD push art for Breach and existing heavy SD landing sound. No embedded art, new media package, hardware/CAN/geometry/calibration/corrections/recognition/low-level LED/PlatformIO change.
- Check host logic, actual HTTP/Node state, browser geometry and installer safety separately from a native ESP32 build or physical-board acceptance. No automatic dependencies/build/upload/NVS/SD change/commit/push.

## Brakk Breach Audio01 — own SD recording

- Read docs/BRAKK_BREACH_AUDIO_01.md. Joas selected the exported audio_mangler whoosh and authorized an installer for the previously shown manual audio binding. This supersedes temporary use of Faultline's recording for Breach.
- Breach uses /rpg/audio/breach1.wav at the existing confirmed-placement effect. Keep Faultline/sword selection, ambience, mixer/volume/buffering/pins, game/UI/LED/timing rules and all physical recognition/hardware unchanged. Missing Breach uses the existing tone fallback.
- Export the already approved WAV under sd-assets/brakk-breach-audio-01/audio for manual SD upload. Never embed it in firmware or automatically write SD. Preserve the original source recording.
- Safe installer recognizes exact known manual subsets and guards the remaining Progression01 sources. Tests include actual WAV playback, HTTP dispatch and shared host regressions; no native ESP32 build/flash or physical listening claim.

## Brakk Test Lab01 — approved flexible skill test

- Read docs/BRAKK_TEST_LAB_01.md. Defaults: quick setup Skill Practice, Raider200HP, bar Weapon Strike/Breach/Faultline. Choose level1–3, WD20/22, Practice/Combat, Raider40/100/200 and a unique three-skill order before Start. Level1 still locks Breach; level2 learns it and level3 Full Weight.
- Practice skips Raider activations while retaining real AP, offensive limit, turns/cooldowns, timing and physical rules. Combat retains its AI. These settings are Brakk-trial data; generic legacy/boss/1–4-hero behavior stays intact.
- Fix the learned-state cache across level changes. The engine is authoritative for skill availability; disabled taps explain the current cause. Breach help describes physical USE/placement. Orders are server-validated, swapped before Start and fixed in combat; no drag/hold conflict.
- Pattern01/10 are pieces, not T01/T10. Start uses current certain positions/facing on all37 physical hexes. Restart Test preserves settings and resets HP/AP/cooldowns/events at current certain placement, with host/boot/generation protection. Ordinary actions retain revision checks. No forced recognition or calibration change.
- Retain the approved personal UI, six icon slots, corrected turn portraits, SD-only media, Breach own whoosh, ambience/mixer/volume and existing game/timing/damage rules. No NVS, inventory/XP progression, new art, hardware/CAN/geometry/corrections/margin/driver/PlatformIO change.
- Deliver one preflighted installer, recognizing exact prior Progression01 or Breach Audio01 sources and known manual audio subsets. Verify host/API/Node/browser geometry and installer safety separately from an ESP32 build or physical-board test. No automatic dependencies/build/upload/SD/NVS change/commit/push.

## Brakk Skill Bar01 — approved flexible slots and unrestricted rush

- Read docs/BRAKK_SKILL_BAR_01.md. Six slots can be rearranged visually through a dedicated Edit Skill Bar mode before Start or during an idle own activation. Touch drag and tap-then-destination swap occupied positions or move into empties. Done commits; Cancel discards. Ordinary hold still opens help.
- Remember the layout by character-ID in this phone's browser, not NVS/SD or cross-phone character persistence. The server confirms in-game order with regular owner/boot/generation/revision checks. Keep cooldowns, HP/AP, Full Weight and combat events unchanged. Editing is unavailable during skills, physical placement/recovery and offline.
- Breach remains1AP, CD3, level2,1–3 free straight hexes in any of six directions. Remove the adjacent-enemy landing requirement; retreat from adjacency is valid. Occupied tiles/room boundaries and uncertain path/facing still block. Preserve cancellation and Full Weight.
- Use the new character-independent boot/rush icon at /rpg/images/breach-01.webp. No Brakk or recognizable hero on this icon. Remove USE from the button; retain contextual physical-placement instructions and locked-level feedback. Prior Push art remains for its original skill.
- Current implementation is the Brakk test panel; retain general1–4-hero/boss/legacy paths and approved mixer/volume/audio. Keep SD-only art, hardware/CAN/geometry/calibration/NVS/corrections/margins/driver/PlatformIO unchanged. No new progression, energy, art style, dependency, build/upload, automatic SD write, commit or push. Safe installer plus separate manual SD icon; host/API/Node/native-DOM and installer checks are not a physical-board or ESP32-build claim.

## Brakk Range01 — approved filled Breach area and hold range

- Read docs/BRAKK_RANGE_01.md. Breach reaches every free hex via a clear path of at most3 steps; turns are allowed. This supersedes its earlier straight-ray restriction. Reuse combatRoutes with explicit blockAllies for this skill only; ordinary/other encounter routing keeps its default. Recheck the live path at physical landing, preserve uncertain recognition refusal/cancellation,1AP/CD3/Full Weight and existing rush impact along the chosen bent path.
- Long press opens the existing guide plus board range: white-blue reach, red actual enemy tiles. Weapon Strike1 facing tile; Faultline3 straight facing tiles; Breach filled reachable3-step area. Short tap remains the existing action. View requests change no AP, cooldown, Full Weight, events or combat revision. A locked/cooling skill is not unlocked by inspection.
- Only the active owned hero's idle turn can control the preview. Recovery, placement, timing, impacts and AI have priority. Close/hidden page/offline stops renewals; the board view expires after2s. Owner/boot/generation/revision stay authoritative; old previews cannot interrupt real actions. Preserve general1–4/boss/legacy APIs.
- Reuse the exact approved anonymous rush silhouette at /rpg/images/breach-01.webp and source breach_icon_02.png; no new generation, hero face, USE, audio or embedded art. Existing boot master is historical. Keep skill layout/browser preferences, test profiles, Practice200HP and Restart Test.
- Keep hardware/CAN/geometry/calibration/NVS/corrections/margins/driver/PlatformIO and audio/mixer/volume unchanged. Deliver one safe preflighted installer; no dependencies/build/upload/SD/NVS change/commit/push. Host/API/Node/native-DOM and installer checks are distinct from an ESP32 build or physical-board acceptance.


## Brakk XP Trial01 — approved real-kill progression

- Read docs/BRAKK_XP_TRIAL_01.md. Minion Run is the new placement default: one Brakk and three successive active melee minions using piece10,40HP/20 damage/20Armor/10Ward. Prepared Practice/Combat level1–3/WD20–22 profiles remain separate and give no earned XP.
- Trial reward8XP once per actual enemy life; first threshold24XP, level2/84MaxHP and one unspent point after three kills from zero. Current HP is preserved at level-up. Only the level1–2 earned curve is defined here. Earning a level never automatically buys Breach or Full Weight. Preserve six adjustable slots and range help.
- Shared CharacterProgress records use character-ID, not piece/actor/controller identity. Mark each enemy life rewarded once after resolving damage. Retain earned XP/levels/points through defeat, encounter restart, and prepared-profile tests. New Test Level1 explicitly clears earned growth after successful validated setup. Durable saving/talent purchases/inventory are subsequent increments; this prototype remains RAM-only and board power-off clears progress. The user's latest permanent-growth design overrides older wipe-rollback notes; future new loot remains unsafe.
- Scenario sequence requires certain complete removal of the dead piece before selecting a free two-step spawn/facing. Block uncertain, duplicate, foreign or mismatched placement; wait before AI acts. Carry hero HP/cooldowns/events, grant normal new activation AP, preserve original initiative and keep ambience running during placement.
- XP/point display, brief level feedback, clear remove/place prompts and distinct Restart Encounter/New Test reuse the approved personal UI; no digital map or new media. Keep all physical recognition/CAN/wiring/geometry/calibration/NVS/corrections/margins/LED driver/PlatformIO and audio modules unchanged. Installer only, exact Range01 preflight, external backups and safe reruns. No dependencies, ESP32 build/flash, real SD/NVS write, commit, push or extra agents.


## Brakk Talents01 — approved interactive Warrior tree and Faultline talents

- Read docs/BRAKK_TALENTS_01.md. This increment supersedes XP Trial01's unspendable-point/level2-cap placeholder and the prepared level1–3 limit. The earned total thresholds are0,24,800,1600,2400,3200, explicitly retaining the earlier curve after the fast first level. Do not substitute three kills per later level.
- Character core → Warrior → free Weapon Strike/Faultline, paid Breach; Full Weight/Impact Guard require Breach, Fracture/Upheaval/Aftershock attach to free Faultline. Six paid nodes cost1point each, one rank and combinable. Hookstep is not sold: bending the Breach path is already base behavior. Physical piece and character path remain separate concepts.
- The radial SVG UI follows catalogue branch/angle/radius/parent/prerequisite metadata, with pan/pinch/zoom/Fit and a separate inspect-then-Learn action. Extend future paths through the same component, without fake purchasable branches now. Talents uses the full personal-panel area; combat keeps the fixed left hero, six slots, real HP/AP and no phone board. Passive talents do not fill skill slots.
- Server validates ownership/revision/requirements/point balance and changes the character bank once. Buy between fights, or during an idle own Skill Practice activation; actual combat blocks purchases. Talent purchase does not repeat the last XP award. Defeat and encounter restart keep XP/levels/choices; New Test Level1 clears them. RAM-only until a separately authorized durable-save increment; no NVS/SD character save added.
- Prepared profiles1–6 stay separate: level2 preallocates Breach, level3+ also Full Weight, levels4–6 expose1–3 extra test points. A prepared build never overwrites the earned character bank. Current test panel concerns Brakk; do not claim a finished multihero talent-selection product. Preserve shared legacy/boss/general1–4 hero behavior.
- Fracture: green/crit Faultline, +20% raw on the next friendly direct single-target hit, consumed once, expiry at end of caster's next activation. Upheaval: green/crit, surviving target one hex farther along original crack, preserve facing, certain free landing only; blocked skips/no collision, uncertainty waits, no extraAP/CD. Aftershock: original line at start of next own activation,900ms buildup,50% normal-green raw damage, enemy-only, no extraAP/offensive/timing/modifiers/procs. Impact Guard: after any Breach, next direct incoming hit -25%, expires start of next own activation. Combine damage/defense/status multipliers and round once.
- Reuse the production effect/audio path and existing recordings. New status/push/echo LEDs yield to physical certainty and retain facing. The UI announces Upheaval/Aftershock with their own icons/actor and identifies echo damage. Pending effects block skill use, range inspection, bar edits, End Turn and learning.
- Five new generated masters, SD WebPs and hashes are recorded in the source manifests. No image is embedded; runtime files go manually to /rpg/images/. PlatformIO gains only phone-ui/talents.js in embed_txtfiles, with no board/toolchain/pin/partition changes. Keep all physical calibration/NVS/CAN/wiring/geometry/corrections/recognition margins/LED driver and audio mixer/volume unchanged.
- Deliver one exact-XP-Trial01 preflighted Python installer, external backups, known-partial/rerun support and safe rollback, plus a small SD icon ZIP. Host/API/Node/native-DOM and installer checks are distinct from an ESP32 build, Android rendering and a physical board run. No dependencies, ESP32 build/flash, realSD/NVS writes, commits/pushes or extra agents.


## Brakk Grind01 — approved test arena, archetype view and run gold

- Read docs/BRAKK_GRIND_01.md. Joas approved waves of three, one level/point and full HP at the end of each wave, unlimited rest and manual Next wave. This supersedes Talents01's later slow XP curve/no-heal policy for this test arena only. Award24XP once per completed wave; no partial-kill XP. Existing AI, timing, AP, cooldowns and physical removal/placement checks remain.
- The first inventory has ten empty item slots and separate run gold. Each actual minion life drops1gold on its death hex. Only certain physical entry after its removal collects it once; an empty loot hex shows a green six-LED ring beneath higher-priority instructions. Report actual run gold on finish/defeat. No item drops/equipment actions, shops, spending or durable save. A new/restarted run clears its loot/gold; character XP/talents retain the existing RAM rules.
- Archetype selection is presentation only: show the chosen catalogue branch full-width, permit cross-archetype learned builds and prerequisites through the same shared character points. Current catalogue only Warrior; do not fabricate other archetypes. The readable talent card opens on selection and closes explicitly; retain existing pan/pinch/zoom mechanics and SD art/style.
- Preserve shared legacy/boss/general1–4 hero behavior, existing source references, physical calibration/NVS/CAN/wiring/geometry/corrections/recognition margins/LED driver/PlatformIO and audio code. Package one exact-Talents01 safe installer, no extra SD assets/dependencies, ESP32 build/flash, realSD/NVS writes, commits/pushes or extra agents. Host/native-browser/installer checks are distinct from physical acceptance.


## Brakk Feedback01 — approved Inventory, enemy indication and talent hierarchy

- Read docs/BRAKK_FEEDBACK_01.md. One patch with three parts: Inventory remains readable during enemy actions; a persistent actual-name/portrait/target instruction and shared travelling source/dim destination/fixed white facing cue; explicit Active skill vs Passive upgrade hierarchy. No fourth feature or gameplay change.
- The enemy definition supplies identity/optional SD portrait. Do not hardcode a current monster name in shared action prompts. Shared engine observations identify the requested actor; wrong-piece recovery and uncertainty take priority. Wait during announcements, identify the source before lifting, stop its glow after a certain lift and end the cue only when the unchanged engine accepts placement. Reuse this for melee/boss/displacement and spawn-facing feedback; keep initial Upheaval impact priority.
- Reading Inventory sends no game action. Own timing/physical hero skill controls retain Combat; learning and other action permissions stay server-authoritative. The actual physical instruction remains visible above the bag and yields to recovery/offline messages.
- Weapon Strike/Faultline/Breach are explicit larger Active skill nodes. Their existing five passives are smaller Passive upgrade nodes connected to their parent and described as automatic. Archetype filtering, costs, prerequisites, mixed builds, effects, skill slots, pan/pinch/zoom, XP/waves/rest and gold rules are preserved.
- Existing art/fonts/materials and SD-only media remain; no new assets. Keep engine/gameplay implementation, hardware/CAN/geometry/calibration/NVS/corrections/recognition margins/LED driver/PlatformIO and audio code unchanged. One exact-Grind01 preflighted safe Python installer; no dependencies, ESP32 build/flash, realSD/NVS writes, commits/pushes or extra agents. Host/browser/installer results stay separate from physical acceptance.


## Brakk Equipment01 — approved real starter equipment and Inventory

- Read docs/BRAKK_EQUIPMENT_01.md. Extend Feedback01 using the existing UI, art, fonts and navigation. Actual character equipment has14 gear slots and10 separate bag cells in RAM. Starting items: Fighting Stick20 Weapon Damage; Simple Tunic5Armor, Worn Trousers3Armor, Simple Shoes2Armor. Other slots empty. Shared item totals have0nakedArmor; avatar/archetype gives no equipment armor. No new armor-unlock talents or handedness rule.
- The current earned Brakk Minion Run uses these real totals. Prepared test profiles retain their deliberately fixed20/22 weapon/40Armor test values and remain separate from earned equipment. Both Brakk Raider test definitions use15damage; legacy/boss profiles and other stats are unchanged.
- Equip/unequip between fights only. Server checks controller/boot/generation/revision and physical/action locks. Item transactions conserve items; a full bag refuses unequip and accepts a direct same-cell equip swap. Removing the stick gives0WD; Weapon Strike/Faultline cannot start without weapon damage. No invented unarmed attack. Keep HP/AP/cooldowns/XP/talents unchanged by swapping.
- Equipped items stay outside the bag and persist with the character in RAM across waves/encounter restart/prepared tests. Per-run gold keeps its existing lifecycle. New Test resets both earned progress and starter loadout only after a validated start; synchronize the actual live damage/armor after that reset. Board power-off clears RAM. No item drops/shops/spending/durable save in this increment.
- Inventory shows equipment left/bag right, a subtle neutral body silhouette, existing approved Brakk portrait and Fighting Stick, and3new SD-only painted clothing icons. Four equipped/tenempty gear slots at start. Select an item to inspect and explicitly Equip/Unequip; Close dismisses the compact item card. Retain the real enemy-name/portrait/target instruction above Inventory AND Talents.
- Reading Talents is allowed during enemy actions, like Inventory. Preserve server-authoritative purchase permissions, catalogue/archetype filtering/mixed builds/node hierarchy/pan/pinch/zoom. Details show icon/name/effect and existing Learn control/error only; remove redundant type/path/status/cost copy. Brakk top bar hides the generic phase/room-status text and retains identity/turn order/navigation.
- Keep physical calibration/NVS/CAN/wiring/geometry/corrections/recognition margins/LED driver/audio, enemy AI and skill behavior unchanged apart from0weapon refusal. PlatformIO changes only add the equipment.js embedded UI resource; runtime artwork stays on SD. Safe exact-Feedback01 Python installer plus manual SD image ZIP; no automatic dependencies/build/flash/realSD/NVS writes/commit/push/agents. Report host, native DOM/browser layout, installer safety, ESP32 build and physical checks separately.


## Brakk Inventory02 — approved anatomical equipment and drag

- Read docs/BRAKK_INVENTORY_02.md and the approved interactive docs/style-reference/inventory_preview_02.html. Equipment01's table/silhouette and explicit Equip/Unequip UI are superseded by anatomical slots over one anonymous faceless pewter body for all characters. This is not a Brakk illustration. Keep actual character identity/turn order/navigation unchanged.
- Fourteen gear slots left, ten bag cells right. Use the approved SD-only body/frame/pouch, original item icons and shared fonts/materials. No new character art. Main/off hand follow the hands; accessories use fine anatomy guides. Tap opens inspect/Close; pointer drag moves/swaps into the exact compatible destination. Keyboard Space/Enter/Escape provides the same transaction. Invalid/outside/stale drops and interrupted gestures conserve all items.
- Reuse shared character equipment and existing owner/boot/generation/revision and physical/action locks. No optimistic inventory writes. Equipment remains inspectable during combat and only changes between fights. Dock the existing actual enemy/recovery instruction in the bag footer during Inventory so the full body stays visible on short phones; other views keep the existing location. Preserve all instruction identity/target/facing text and board feedback.
- Display actual Weapon Damage/Armor/Ward. Ward stays the existing10; no item Ward field, armor unlock or balance change. Preserve earned versus prepared profiles, all progression/loot/gold/RAM lifecycle and non-Brakk/boss/legacy paths.
- Center the actual gold event with the approved money pouch; retain its existing3000ms duration and once-only sequence. No simulated loot controls in production. Keep calibration/NVS/CAN/wiring/geometry/corrections/recognition/LED driver/PlatformIO/audio/AI/skill rules unchanged.
- Deliver one exact-Equipment01 safe Python installer and3manual SD WebPs. No dependency install, ESP32 build/flash, physical SD/NVS write, commit/push or extra agents. Report source, host/API/Node, native DOM/pointer/layout, installer, ESP32 and physical checks separately.


## Brakk Loot01 — approved item drops, learned Breach and gear Ward

- Read docs/BRAKK_LOOT_01.md. Later user decisions supersede Inventory02's gold-only loot/fixed Ward10: every actual Raider life still drops1gold, plus20% chance of one item. Inside that roll: Rare5%, else Uncommon20%, else Common40%, else Junk. Actual Raider chances are1%Rare/3.8%Uncommon/6.08%Common/9.12%Junk/80%no extra. Uniform items per quality. No Epic/Legendary items yet. Keep independent loot RNG and once-per-life/stable physical pickup guards; no AI/rule change.
- Use the approved18item definitions/art and quality colors: Junkgray #8c9297, Commonwhite #f4f4f4, Uncommonlightgreen #a4db83, Rareblue #5d9fea, Epiccrimson #d64a60, Legendaryivorygold #f2dfb2. Preserve anonymous body/anatomical14gear+10bag, real character identity, pointer/keyboard drag and actual enemy instruction. Color names/occupied painted rims/receipts; keep item art on SD.
- Character gear totals include Ward; earned starter items give20WD/10Armor/0Ward. Ward charms/ring supply their own complete values. Ring fits either slot. Prepared profiles retain40Armor/10Ward; general/boss paths stay separate. No extra stats, armor-training, shop/sale or durable save.
- Full bag collects gold and retains items on the ground, with the existing green empty-hex indication. Highest quality first for accumulated items. Bag-only confirmed exact-copy Discard gives no gold. Reuse shared character bank, owner/boot/generation/revision and physical/action locks; no equipment/discard changes during combat. Reading Inventory/Talents stays available. Character gear persists in RAM across waves/restarts; new run clears ground/run gold, validated New Test resets gear/growth.
- Hide unlearned Breach in the skill bar, setup and editor; learning displays it at the remembered six-slot position without reload. Keep canonical stored layout and server checks. The unlearned talent remains visible in Talents. Prepared level2+ behaves as before.
- One exact-Inventory02 safe Python installer plus18manual SD WebPs. No automatic dependencies/build/flash/realSD/NVS write/commit/push/agents. Preserve CAN/hardware/calibration/corrections/recognition/geometry/low-levelLED/audio/AI/formulas/PlatformIO. Host, native browser, installer, ESP32 and physical evidence remain distinct.


## Brakk Weapons01 — approved incremental test weapons

- Read docs/BRAKK_WEAPONS_01.md. User approved this bounded patch on the delivered Loot01. Existing basic skillID1 follows equipped weapon art/name; retain melee behavior, prepared profiles, other learned skills/talents, canonical layout and boss/general paths.
- Common two-handed Caravan Shortbow20WD: certain clear forward fan range3, exactly one physical target lift/return at original tile/facing, reverse260ms-per-distance trace, one2400ms red/green/red archer-ring pass. Same±90ms crit/1.5multiplier, larger weak zone. No press means0damage,1AP and offensive action used; retain750ms on-time transport allowance. No ammo/new slot. Uncertainty requires a fresh confirmed target; invalid transport never restarts the passage.
- Potion40HP capped at max,1AP own idle turn, one consumed, no offensive/cooldown reset, fullHP no cost. Shared per-character quantities conserve whole stacks through exact swaps/merges/discard; gear remains1copy/cell. Initial earned test/New Test grants Bow+3stacked potions in2cells, stick equipped. Ordinary restart/waves retain remaining stock. Test kit only, no Raider pool/cart/shop/save expansion.
- Supersede Loot01's old20%roll: per actual life Junk50%,Common10%,Uncommon5%,Rare1.5%,none33.5%; always1gold, existing18-item pool and independent RNG. Keep agreed quality palette,0starterWard and learned-only Breach. Normal physical move/turn text is only Move [actual unit name]; LEDs/physical acceptance and recovery/offline priority remain.
- Two new generated masters, SD-only128px WebPs and manifests. Preserve physical geometry/calibration/NVS/CAN/wiring/corrections/recognition/low-levelLED/audio/AI/rules formulas/PlatformIO and original art. Safe exact-Loot01 installer plus2manual SD icons. No dependencies, ESP32 build/flash, realSD/NVS writes, Git mutations or extra agents; distinguish host/browser/installer checks from physical acceptance.


## Dungeon01 — approved Karpoort → Sorteernis trial

- Read docs/DUNGEON_01.md and the dated approved design/plan. Exact delivered and physically confirmed Weapons01 is the leading local baseline, above RPG main4bfea7a. This step adds only two rooms,1–4heroes, physical setup/room transfer, hidden detection, Worker calls and existing agreed Guardian Shield Bash; retain the arena, prepared profiles, boss/general paths and approved equipment/talent UI.
- Room data/routes/scaling/temporary profiles/cart/loot/room lifecycle belong to dungeon_definition/DungeonRun. Shared CombatEngine owns legal AP/HP/motion, reaction order, weapon/talent rules and Worker/GuardianAI. One shared geometric line helper serves both hidden LOS and the bow. Do not fork the engine or turn the dungeon into arena waves.
- Karpoort W1/1/2/3,G0; Sorteernis W1/1/2/2,G1/2/2/3 by heroes1–4. Every alerted surviving Worker calls one Guardian once after all hero reactions. Max5Guardians in room2. Occupied entrance waits outside; pending calls keep combat active. Finish any existing physical action before requesting a new placement; unknown/extra/duplicate pieces cannot be accepted.
- Fresh dungeon test starts each selected hero on neutral starter gear,0Ward and3stacked potions; no free bow. Cart investigate with live Workers alarms before loot, then OOC grants one shared bow, retryable on full bag. Room transfer never heals/refills/auto-levels; preserve HP, banks/gold/XP/talents/cooldown clocks. Down heroes stay down; all-down fails. Temporary existing8XP kill credit/24XP curve and Raider loot are test scaffolding, not final party progression/economy decisions.
- Read Inventory/Talents during enemy actions; purchases/equipment only during idle OOC. Show selected owned hero's actual banks, wait safely during inspection refresh. Normal motion copy remains Move actual-name. No phone dungeon map, generated monster art, new hero skillset, table loot, shop, save or third room.
- Existing12physical patterns are temporary unique feet. Preserve all physical wiring/CAN/geometry/calibration/NVS/recognition/low-levelLED/audio/PlatformIO and original assets. No dependencies, Git mutations, agents, ESP32 build/flash or real SD writes. Deliver a safe exact-Weapons01-source Python installer, with external backups and full preflight; report software/native/installer evidence separately from hardware.

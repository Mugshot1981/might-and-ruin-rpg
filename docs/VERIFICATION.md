# Verificatie bordbasis, sessiestart en combatproef

Stand: 7 december 2026. Bevindingen horen bij de genoemde mijlpaal. Oudere bewijsgrenzen blijven historisch beschreven; bordinterface 01 heeft een afzonderlijke controle hieronder.
Wargamebron: `Mugshot1981/might-and-ruin`, branch `main`, commit `bbfde4713f38811cacac7ccd6df9275e56e1a64e`. Bronbestanden en hun blobhashes staan in `PROVENANCE.json`.

## Hostcontroles

- De hergebruikte bronbestanden zijn op inhoud gecontroleerd tegen hun gepinde GitHub-blobhash.
- C++11-hostcompilatie met `-Wall -Wextra -Werror` voor de fysieke herkenningskern, de NVS-lezer, de tegelcorrecties en hun aansluiting op `updateBoard`.
- Herkenning: patroon en facing, leeg, zwak signaal, ambigu patroon, niet-gekalibreerd patroon, rusttijd, draaien, optillen, verouderde meting, herstel na veroudering en timeromslag.
- Kalibratie: bestaande versie 4 en 3, verkeerde versie, verkeerde opslaglengte, onvolledige lezing en ontbrekende opslag. De Preferences-testvervanger registreert dat de kalibratieopslag uitsluitend read-only wordt geopend.
- Tegelcorrecties: polariteit, afronding, de twee knikpunten, ongeldige invoer en behoud van niet-betrokken tegels. T02 wordt niet nogmaals gecorrigeerd.
- Een gecontroleerd meetvoorbeeld toont vóór het herstel een verkeerd patroon en een verkeerde richting op T1. Na herstel worden alle zeven betrokken tegels via de echte `updateBoard`- en herkenningscode correct beoordeeld in de hosttest; alleen de hardware-I/O is vervangen.
- 578.125 synthetische signaalvectoren over alle 37 tegelindexen geven dezelfde uitkomsten als de oorspronkelijke functie `corrigeerTegelHerkenning` uit de gepinde wargamebron. Dit is een vergelijking van berekeningen, geen fysieke meetserie.
- Node controle van de syntaxis van de telefoon-JavaScript.
- Basisscript: negen geslaagde installatietests, waaronder opnieuw uitvoeren, afwijkende bron/doel, symlinks, verkeerde map/branch, onderbroken schrijven en equivalente HTTPS/SSH-remote.
- Tegelcorrectiescript: vijftien geslaagde tests, waaronder vooraf alle bestanden controleren, opnieuw uitvoeren, externe backups, onderbroken schrijven, terugdraaien en expliciet melden van een mislukte herstelactie.

De projectchecks zijn beschikbaar via `python3 tools/check_host.py`. Zij vervangen geen ESP32-build of fysieke bordtest.

## Sessiestart 01 — hostcontrole

De tijdelijke sessiestart is gebaseerd op RPG-commit `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`.

- De pure sessiemodule wordt zonder Arduino, WiFi, SD of Preferences gecompileerd. Tests controleren vier bestuurders, herhaald aansluiten, capaciteitsgrenzen, twee tot vier heroes, meerdere heroes per telefoon, eigenaarschap en conflicten.
- Koppeling: één actieve koppeling, alleen bediening door de juiste eigenaar, een actueel en uniek waargenomen patroon, geen patroon op twee heroes, loskoppelen en vrijgeven.
- Identiteit: dezelfde hero en bestuurder blijven behouden bij optillen, verplaatsen en zes richtingen. Ontbrekende, verouderde, onzekere en dubbele waarnemingen worden onderscheiden. Een nieuwe sessie weigert acties van een vorige sessie; een bordherstart wist de sessie.
- De echte `phone_service.cpp` wordt in een hosttest gebruikt met vervangers voor Arduino, WiFi, WebServer en de toevalsgenerator. Dit test de geregistreerde routes, verzoekvalidatie, autorisatie, vier clients, herkoppelen na een herstart en behoud van de led- en geluidstest. Het is geen echte netwerk- of ESP32-test.
- De echte telefoon-JavaScript draait in Node met een test-DOM en HTTP-vervanger. Tests controleren hero-labels op het bord, sessie aanmaken, claimen, expliciete tegelkeuze en koppeling, stabiele bediening tijdens polling, verversen, offline blokkeren en herstellen, de rechten van een andere telefoon, dubbele patronen, ongeldige gegevens en geblokkeerde browseropslag. Dit is geen browser-layouttest.
- De bestaande tests voor fysieke herkenning, NVS-kalibratie, T02 en de zeven tegelcorrecties blijven slagen. De betrokken hardwarebronbestanden zijn ongewijzigd.

## Sessiestart 01 — build en bordtest door Joas, 6 december

De aangeleverde uitvoer toont `Processing rpg_board_basis`, compilatie van `game_session.cpp` en embedded `session.js`, een firmware-upload van 812.704 bytes met gecontroleerde hash en een reset. De opstartlog toont `MIGHT AND RUIN RPG | BOARD BASIS 01`, bestaande kalibratie geladen, CAN/led-start en `RPG | AUDIO=OK` / `RPG | WIFI=OK`.

Joas bevestigt dat twee heroes op verschillende telefoons gekoppeld blijven bij optillen, verplaatsen en draaien; beide schermen volgen dezelfde posities/facings. Iedere telefoon houdt zijn eigen hero. Verversen van telefoon 2 behoudt de bestuurder en beide koppelingen. De verwarring tussen H1/H2 en de losse fysieke patroonlabels 01/03 is in de test opgehelderd. Dit bewijst niet dat een volledige fysieke test met drie/vier heroes of vier telefoons al is uitgevoerd.

Deze build- en bordtest horen bij sessiestart 01, niet bij de hierna toegevoegde combatcode.

## ESP32-build en upload op de Mac — bordbasis

Joas heeft de build en upload uitgevoerd voor `rpg_board_basis`, met `espressif32@6.12.0` en `esp32-s3-devkitc-1`.

De laatste aangeleverde uploaduitvoer meldt `SUCCESS`, 787.360 geschreven firmwarebytes op `0x10000`, `Hash of data verified` en een reset via RTS. Deze uitvoer bevestigt de build/uploadstap; de werking daarna is afzonderlijk op het bord gecontroleerd.

## Handmatige bordtest door Joas

- De telefoon bereikt de RPG-interface via wifi `MIGHT_RUIN_RPG` en `http://192.168.4.1/`.
- De ledtest licht de geselecteerde fysieke tegel op.
- De korte I2S-testtoon is hoorbaar.
- Na herstel van T1, T3, T13, T16, T21, T30 en T36 bevestigt Joas dat de plaatsingen goed worden herkend. De bestaande T02-correctie is behouden.

Deze bevindingen zijn gebruikersbevestigingen uit de bordtest. Er is geen afzonderlijk meetverslag voor elke combinatie van speelstuk, tegel en richting.

## Bewijsgrenzen

- Vier gelijktijdige telefoons zijn nog niet getest. De access-pointinstelling bewijst deze werking niet.
- Er is geen geslaagde geautomatiseerde browser-layouttest; een eerdere poging werd geblokkeerd door een ontbrekend browserprogramma. De telefoonpagina is wel handmatig geopend en gebruikt.
- De webpagina is in de firmware ingebed en de testtoon wordt gegenereerd. Voor deze versie zijn geen filesystem- of SD-bestanden geupload.
- Opgeslagen fysieke kalibratie staat in de NVS van HOOFD. Deze repository bevat de lezer en de broncodecorrecties, geen kopie van de kalibratiegegevens op het bord.
- De huidige bron bevat combatproef 02. Eerdere bordresultaten bewijzen de werking van deze nieuwe uitbreiding niet. Talenten, loot, reddingsacties en blijvende karaktervoortgang blijven buiten deze levering.

## Combatproef 01 — softwarecontroles

Bron: exact de 52 bestanden van RPG-checkpoint `4bfea7a` plus de geteste lokale sessiestart 01. Het goedgekeurde ontwerp en het implementatieplan staan onder `docs/superpowers/`.

- De hostopdracht compileert 11 echte C++-suites met C++11 en `-Wall -Wextra -Werror`, en controleert de drie JavaScript-bestanden syntactisch. Twee Node-suites draaien de echte board/session/combat-JavaScript met test-DOM en HTTP-grenzen.
- Nieuwe kerncontroles: 2/3/4-hero-profielen, vaste party-schaling na uitschakeling, 128 initiatiefseeds met unieke complete volgordes, normale/vulnerable schade en afronding, AP en aanvalsbeperking, beweging door bondgenoten maar niet vijanden, herstel na verkeerde plaatsing, behoud bij verouderde metingen, werkelijk HP-verlies als Threat, exact 25% overstapdrempel, directe aanval boven achtervolgen, winst/verlies en herstart.
- Twee extra regressies onderscheiden een tijdelijk onzekere bron/route tijdens een geldige beweging van een bewezen verkeerde plaatsing. Zowel hero- als geplande NPC-beweging wacht op actuele data zonder AP-verlies of onterechte verplichte terugplaatsing.
- De sessie- en NPC-adapter is met twee, drie en vier heroes getest. G1 is een extra vijand, geen hero of telefoon. Unieke patronen, één koppelactie tegelijk, makerrechten, ontbrekende bestuurders, extra stukken, stop/opnieuw en sessiewisseling worden gecontroleerd.
- De echte HTTP-routes worden gebruikt. Tests controleren vier aangemelde telefoons, meerdere heroes per telefoon, G1, sessie-/boot-/revisievalidatie, andere eigenaar, herhaalde beurtverzoeken, setupblokkade tijdens combat, private sleutels afwezig in publieke data en behoud van bestaande API-functionaliteit.
- De geproduceerde JSON wordt met een echte JSON-parser gelezen en daarna aan de echte telefoon-JavaScript gevoerd. De UI-tests controleren G1 versus H1–H4, eigenaarschap, AP-/aanvalsknoppen, koppelbevestiging, stabiele bediening tijdens polling, offline/terugverbinden, corrupte gegevens, AI-plaatsingsinstructies en gewonnen toestand. Dit is geen browser-layout- of fysieke telefoontest.
- De algemene RGB-overlay is met de echte `updateBoard`-renderer getest op de canonieke led-offset; tekenen maakt geen fysieke waarneming. De bestaande tests voor kalibratie, herkenning en alle zeven tegelcorrecties blijven onderdeel van de suite.
- De pure gevechtskern is ook met AddressSanitizer en UndefinedBehaviorSanitizer uitgevoerd. LeakSanitizer is onder de executor-ptrace niet beschikbaar; lekdetectie is bij die run uitgeschakeld. Dit is geen ESP32-geheugenmeting.
- Het patchscript wordt afzonderlijk tegen een fixture op de exacte Git-rootcommit met de ongestagede sessiepatch gecontroleerd: echte CLI, volledige preflight, backup buiten het project, geen Git-mutaties, veilige herhaling, verkeerde bron/branch/remote, symlinks, gedeeltelijke toepassing, backupfout en terugdraaien van een late schrijffout. De volledige hostopdracht wordt ook uit het geïnstalleerde pakket uitgevoerd.

Voor combatproef 01 zijn in deze omgeving geen native ESP32-build, firmware-upload of fysieke combat-/meertelefoontest uitgevoerd. PlatformIO is hier niet geïnstalleerd; er zijn geen dependencies geïnstalleerd. De volgende controles worden op de Mac en het bord uitgevoerd na het toepassen van het script. De interface blijft embedded; er is geen filesystem- of SD-upload nodig.


## Combatproef 01 — ontvangen bordresultaat

Na installatie op de ESP meldde Joas zowel met twee als met vier heroes **Kamer gewonnen**. Het vermoeden van een aanval vóór correcte facing is besproken: de hero stond al in een van de drie geldige voorste hexen. De draai daarna is een aparte actie; er is hiervoor geen regelwijziging gedaan. Deze gebruikersbevestiging is geen volledige test van iedere positie, AI-keuze of schalingswaarde; er is voor deze run geen nieuw volledig build-/flashlog aangeleverd.

## Combatproef 02 — generieke mobverwerking

Bron: exact de 79 lokale bestanden van combatproef 01, bovenop RPG-checkpoint `4bfea7a`. GitHub main is op 6 december opnieuw op deze commit gecontroleerd; de lokale uitbreidingen blijven leidend. Het nieuwe ontwerp en plan staan naast die van proef 01.

- De volledige hostopdracht compileert 13 C++-suites met C++11, `-Wall -Wextra -Werror`. JavaScript-syntaxis, parsebare echte API-output en beide Node-suites slagen.
- Echte falende gevallen vóór herstel: zes units werden geweigerd; mobs namen elkaars onthouden doelwit over; de tweede mobkoppeling verving de eerste; de telefoon toonde patroon `06` in plaats van G2.
- Kern: afzonderlijke HP, Threat en onthouden doelwitten; maximaal één aanval ook na doelwitwisseling; doorgaan en verwijderen na de eerste mobdood; winst na de laatste; bestaande AP/facing/herstel/sensorregels blijven getest.
- Generieke registratie: 2/3/4 heroes, opstellingen met 1/3/10 mobs, drie testprofielen met verschillende stats, en de volledige patrooncapaciteit bij 2+10 en 4+8 units. Ongeldige aantallen en niet-ondersteund AI-gedrag worden geweigerd. De twee extra profielvarianten bestaan uitsluitend in tests.
- Echte HTTP-acties koppelen G1/G2 afzonderlijk, weigeren dubbel gebruikte patronen en controleren eigenaar, boot, sessie, actor en revisie. Een aanval op G2 laat G1 op 60 HP staan en verlaagt G2 naar 35; alleen Threat tegen G2 neemt met 25 toe. Een extra API-geval gebruikt drie mobs met verschillende profielnamen en correct ge-escapete tekst.
- De echte board/session/combat-JavaScript verwerkt die API-output: dynamische mobkaarten en knoppen, keuze van G2, afzonderlijke Threat, stabiele bediening tijdens polling, behoud van de andere koppeling, fysieke instructie voor G2, offline blokkering en winstweergave. Dit blijft een test-DOM, geen browserlayouttest.
- De ledtest gebruikt twee afzonderlijke echte mobwaarnemingen met de bestaande renderer. Alle fysieke herkennings-, NVS-lees- en tegelcorrectietests blijven slagen. De betrokken hardwarebronbestanden zijn bytegelijk aan de vorige levering.

- De generieke encounterkern is met AddressSanitizer en UndefinedBehaviorSanitizer uitgevoerd, ook bij de volledige fysieke capaciteit. Lekdetectie is uitgeschakeld wegens de bestaande ptrace-beperking; dit is geen ESP32-geheugenmeting.
- Zestien patchscriptcontroles slagen: echte CLI vanaf een andere map op de exacte Git-rootcommit met ongestagede lokale uitbreidingen, volledige 79-bestandenpreflight, externe backup, veilige herhaling, weigeren van verkeerde bron/branch/remote, symlinks, gedeeltelijke toepassing, backupfout, volledig herstel na een late schrijffout en expliciete melding bij mislukte herstelactie. De volledige hostchecks zijn ook uit de geïnstalleerde levering uitgevoerd.
- De afsluitende codereview is een afzonderlijke zelfreview; er is geen onafhankelijke agentreview uitgevoerd.

Er is hier geen PlatformIO-installatie en er zijn geen dependencies geïnstalleerd. Voor proef 02 zijn nog geen native ESP32-build, firmware-upload of fysieke bordtest uitgevoerd. Interfacebestanden zijn embedded; er is geen filesystem- of SD-upload nodig. Ververs na upload de telefoonpagina om de nieuwe interface te laden.

## Bordinterface 01 — bron, host en browser

Uitgangspunt: alle 83 bekende bestanden van lokaal geïnstalleerde combatproef 02, aangevuld met de door Joas geïnstalleerde artreferentie 01 en stijlvastlegging 02. Alle 90 uitgangsbestanden zijn vóór wijzigingen op SHA256 gecontroleerd. GitHub RPG-main staat bij deze controle nog op `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`; de lokale uitbreidingen zijn leidend en worden niet als reeds gepusht gepresenteerd.

- `python3 tools/check_host.py` slaagt met 15 C++11-suites (`-Wall -Wextra -Werror`), syntaxcontrole van de vijf productiescripts en drie Node-gedragssuites. Hardware-/netwerkgrenzen gebruiken vervangers. Dit is geen native ESP-build.
- Nieuwe solocontroles: echte sessieaanmaak, eigenaar, koppeling van één hero en twee afzonderlijke mobs, gevechtsstart, mobschaling 15 HP / 5 schade en aanval via de echte host-HTTP-route. De bestaande twee- tot vier-hero-profielen blijven gecontroleerd.
- Kamercontroles: 41 volledige unieke vloerhexen, gedeelde randen in alle zes richtingen, twee geldige openingen, kleinere kamer met plaatsingsbeperking en behoud van de 37 canonieke fysieke posities. De engine weigert plaatsing buiten de gedeelde kamerdefinitie.
- De echte productie-JavaScript verwerkt JSON van de echte host-API. Tests controleren de exacte Brakk-afbeelding, ontbreken van een zichtbaar H1-label op die avatar, dynamische cijferloze HP-balk, grote HP-waarden, hexselectie, eigenaarschap en inspectie, onzekere/afwijkende patronen, corrupte kamerdata en behoud van laatste HP bij verbindingsverlies.
- Assetcontrole: bestanden, SHA256, exacte PNG/WEBP-signaturen, uitpakken van gzip-fonts naar de oorspronkelijke TTF-checksums, lokale URL's en PlatformIO-embedpaden. De serverhosttest controleert binaire antwoorden inclusief nulbytes en gzip-headers. De echte `WebServer.h` van Arduino-ESP32 2.0.17 ondersteunt de gebruikte `send_P`-variant met expliciete byte-lengte; de gepinde bron staat in `PROVENANCE.json`.
- Browsercontrole in Chromium op 844×390 en 667×320 CSS-pixels: 37 tegels, geladen lokale fonts/avatar, geen horizontale pagina-overloop, hexvormige selectie en de eerste aanvalsknop volledig binnen het kleine paneel. Staand 390×844 toont het draaiverzoek. Het rechterpaneel kan afzonderlijk scrollen; het bord blijft staan.
- De browser gebruikt ongewijzigde productiescripts met een afzonderlijk testtransport voor vastgelegde host-API-antwoorden. Aanval toont de vastgelegde nieuwe AP/HP en verwijderopdracht. Inspectie van Hero 3 blokkeert `Einde beurt`; teruggaan naar de actieve Brakk herstelt die bediening. Dat bewijst UI-verwerking, geen echte browser-naar-ESP-verbinding. Het testtransport wordt niet meegeleverd.
- De originele Duskborn-master, Brakk-PNG en historische HTML zijn bytegelijk gebleven. CAN, fysieke geometrie, sensorpad, tegelcorrecties, kalibratielezer, led-/audiodrivers en partitietabel zijn ongewijzigd.

Geen PlatformIO-build, firmware-upload of fysieke bord-/echte telefoontest voor bordinterface 01 is hier uitgevoerd. De eerste laadtijd van de originele grote avatar en de uiteindelijke firmwaregrootte moeten nog op de Mac/ESP worden gecontroleerd. Bron, browserresultaat en geflashte firmware zijn afzonderlijke versies.


## Dungeon04

The full host/API/Node suite passed, including sorting population, AP/puzzle/food conservation,
actual carrier kill and pickup, earned five-wave level-6 Dawnweaver, strongest-mark expiry,
real ordinary/Bash reduction, Ward/upgrades/range 4, uncertainty and independent unequal-level
hero bar checks. Prepared/boss/other modes retain their regression checks.
Native QtChromium at 844×390 and 667×320 passed real API cart/door flow, eight 44px targets,
24 inventory cells, exact narrated text, two owned heroes, earned caster build and rope solution.
Targeted ASan/UBSan checks passed for actual sorting and Dawnweaver HTTP flows; leak detection
was disabled because LeakSanitizer is unsupported under the host tracer. All 24 transactional
installer cases passed: exact known Dungeon01/02/03 sources, mixed known partial versions,
external verified backups, preflight refusal, rollback/concurrent edits, media and idempotency.
These are software checks. No ESP32 build, flash, physical-phone/board test, SD/NVS write or
Git mutation is claimed. Original source versions and media bytes remain verified unchanged.


## Dungeon05

The full host/API/Node suite passed after basket/puzzle removal and the seven actual Dawn WAVs were added. The final identification string and test-only intro pause helper were subsequently checked by the actual two-room HTTP/sanitizer flow and native Chromium at844×390 and667×320. Native tests cover revised large intro/rope text without scrolling, ordinary traversal of former puzzle sites, two owned heroes and the retained earned caster build.

Targeted ASan/UBSan checks passed for the actual Sorting HTTP flow and seven-file audio stream/mixer test, with leak detection disabled because the host tracer does not support LeakSanitizer. These are software checks, not ESP32/realphone/physicalboard or audible-speaker acceptance. The delta SDZIP contains only7newWAVs; original uploads and all earlier media remain byte-identical. Transactional installer checks cover the four exact known source baselines, partial installation, external backups, idempotency, concurrent edits and rollback.


## Volume01

Guest setup HTTP and Node UI checks pass: the real volume endpoint changes shared levels before joining, retains all boot/marker/range/revision guards, does not create players/heroes or spend game actions and still refuses an unjoined browser once playing. Full host/API/Node regressions pass. Native Chromium checks the final responsive modal on844×390 and667×320, actual API music0/effects5, unchanged setup selections, retained values at Start and reopening during placement. Safe-installer checks and source hashes remain separate from any real ESP32/phone/speaker acceptance. No firmwarebuild/flash, physicalSD/NVSwrite, Gitmutation or dependencyinstall.


## StateStream01 — bounded shared API

`CXX=<existing host cache wrapper> python3 tools/check_host.py` passed in full
on the StateStream01 source, with existing combat/AI/SD/audio/volume/inventory/
talent/legacy/prepared/boss checks and the new state-stream HTTP and UI suites.
No dependencies were installed and no ESP32 build or physical test was run.

The regression first failed against the unchanged builder: a simulated maximum
String length4096 left only4096of8723 setup bytes. The fixed route passes20
actual setup/1–4hero intro/ready/individual-inspection/eight-unit cases at that
limit with no failed growth; largest document30230bytes, largest append buffer
1922bytes. Chunk closure occurs once and a failed initial4096-byte reserve gives
small503JSON before successful headers. Existing phone JavaScript parses and
validates all20 documents on repeated polls without offline presentation.
22 fixed-clock snapshots match the unmodified Volume01 runtime byte for byte,
including the real numbered Guardian placement. This does not measure ESP32
heap fragmentation, Wi-Fi behavior or audio underruns under physical load.

27/27 installer safety cases passed: exact Dungeon01–05/Volume01 and known mixed
partial sources, complete preflight refusal, RPG/main/checkpoint guards, external
verified backups, atomic rollback, preservation of concurrent user edits,
missing/changed art refusal, frozen original source/media and idempotent rerun.
Runtime changes are restricted to six shared API header/source files; all UI,
audio/mixer, SD media, game-rule and hardware bytes match delivered Volume01.
See STATE_STREAM_01.md for the single physical acceptance sequence.


## NarrationSkip01

The new HTTP flow uses all four real room1 cues and then carries that same run
into room2. Room2 introduction, food-table receipt and rope receipt all acknowledge
without extra AP, HP, inventory or reward changes. The actual UI uses one SKIP
button for every spoken cue and text-only story notice, independent of room or
cue numbers. Ordinary search questions keep their YES/NO controls. The new
checks cover owner/request identity, exact serial or story context, no replay,
pending/double-click/offline/error states and no optimistic speech dismissal.

Native Chromium at844x390 and667x320 passed actual pointer hit testing of a
visible44px SKIP target inside the viewport. Room1 speech cancels through the
actual host API over Combat/Inventory/Talents/Menu, and room2 introduction
acknowledges through its existing guarded context without HP/AP/food changes
or a disconnect. Native844px prints of both rooms were reviewed visually.

The complete host command includes both new skip suites and the existing
StateStream01 memory/JSON regression, actual narration WAV/mixer cancellation,
combat, audio/volume, talent, equipment and retained-mode checks. Browser and
hardware/audio boundaries are simulated. No physical phone/speaker, ESP32
build/flash, SD/NVS writes, Git mutations or dependencies. See
NARRATION_SKIP_01.md for the single physical acceptance check.

## Sandbox01 — gedeelde testomgeving, 16 december 2026

Bron: exact 484 bestanden van geleverde NarrationSkip01, boven RPG-main
`42c5ad2b31068d8730cecaad2ec9941d3d331658`. De installer accepteert ook de exact
bekende 481-bestandenbron StateStream01 en neemt de altijd-SKIP-uitbreiding mee.
Zie `docs/SANDBOX_01.md` voor de vastgestelde scope en één fysieke controle.

- De volledige bestaande hostopdracht slaagt met de echte C++11-modules en echte
  HTTP-registratie, plus JavaScript-syntaxis en gedragstests op API-snapshots.
  Oude tests voor vervallen setup-keuzes zijn aangepast aan Dungeon/Sandbox;
  hun gevechts-, cooldown-, owner-, timing-, inventory- en dungeoncontroles blijven.
- Nieuwe kerncontroles: één tot vier heroes, volledige capaciteit van twaalf,
  alle zes geregistreerde monsters, zelfgekozen voeten (ook ongebruikte hero-voeten),
  wachten bij meerdere onbekende voeten, alle bestaande talenten zonder level/XP,
  terugnemen met afhankelijke upgrades, echte items/stapels/volle tas, pauze/resume,
  echte actieve Worker en Guardian, reset met behoud van uitrusting, ook ongewapend,
  en een schone nieuwe Dungeon zonder Sandbox-banken.
- Directe vergelijkingen voeren dezelfde Weapon Strike, Faultline+upgrades,
  Sunlance+upgrades, Mending Light+upgrades en Dazzling Light+upgrades uit in de
  echte Dungeon-engine en Sandbox-engine. HP/schade/heal, Ward, AP, timingkwaliteit,
  cooldowns en Guardian-oplading/Bash/gedwongen bestemming zijn gelijk.
- Twaalf echte units met één respectievelijk vier heroes leveren volledige JSON
  van 35.679/35.642 bytes, met maximaal 1.651 bytes tijdelijke Stringgroei binnen
  een opgelegde grens van 4.096 bytes. Alle chunks sluiten éénmaal correct af;
  dezelfde snapshots worden door de echte telefoonvalidator geaccepteerd.
- Native Qt Chromium met echte HTML/CSS/JavaScript en echte host-HTTP-brug op
  844×390 en 667×320: twee setupkeuzes, eigen voeten 12/4, twee heroes op één
  telefoon, werkelijk persoonlijke itemtoevoeging, gratis Sunlance leren en casten,
  AP-verbruik, pauze, Guardian activeren, reset en 14 gear-/10 tasvakken.
  Alle 24 inventoryvakken blijven minimaal 44px en binnen het viewport.
  De oudere testbrowser gebruikt uitsluitend testserver-shims voor `inset` en
  `replaceChildren`; productiecode en rendergeometrie komen uit dezelfde bron.
  Native PDF-renderingen zijn visueel gecontroleerd; dit is geen echte telefoon.
- AddressSanitizer en UndefinedBehaviorSanitizer slagen voor de nieuwe volledige
  Sandbox-kern en Dungeon-pariteitscases, inclusief volle unitbezetting.
  Lekdetectie staat uit vanwege de bestaande executorbeperking; dit meet geen ESP32-RAM.
- Het losse Python-bestand heeft 27 controles: beide exacte uitgangsversies,
  gedeeltelijke bekende toepassing/herhaling, complete preflight, onbekende
  runtimecode/gewijzigde hardware/media/weigering, externe geverifieerde backups,
  schrijf- en backupfouten, rollback/conflicten, kapot payload en echte standalone
  CLI met uitsluitend read-only Git-opdrachten. De geïnstalleerde bron wordt
  bytegelijk met de geteste levering vergeleken.

Geen dependencies geïnstalleerd, geen agents, Git-mutaties, ESP32-build/upload,
fysieke SD/NVS-wijziging of fysieke bord-/Wi-Fi-/audioacceptatie uitgevoerd.
Dungeonregels, Dawnweaverwaarden, room1/room2-vertellingen, alle media en
herkennings-/hardware-/CAN-/kalibratie-/low-levelled-/mixerbestanden blijven behouden.
De gemelde eerste-hit-tutorial en de OOC-healbeperking zijn geen onderdeel van deze patch.


## Sandbox02 — gedeelde levels/wapens/Hive-monsters,16december2026

Bron: exact494bestanden Sandbox01 boven RPG main42c5ad2. Geen bron-/firmware-/SD-overeenstemming met het fysieke bord aangenomen.

- De volledige bijgewerkte hostopdracht slaagt: echte C++11-modules en HTTP-routes, JS-syntaxis en UI-gedrag op werkelijke API-snapshots. De oorspronkelijke Dungeon-, Ward/Armor-, Dawnweaver-, volume-, alle-SKIP-, loot-, ownership- en gerepareerde state-streamcontroles blijven actief.
- Nieuwe tests bewijzen live levels1–65, persoonlijk levelbudget/reset, behoud huidigeHP/AP/cooldowns/andere hero, ongeldige eigenaar/range/revision en een schone nieuwe Dungeon. Een afzonderlijke RED→GREEN-test toont dat talentterugname andere heroes’ actieve effecten bewaart.
- Een echte boogaanval behoudt24kritieke schade tegen25Armor nadat live een sterker wapen wordt gedragen. Ook melee behoudt zijn oorspronkelijke power. Echte UI/API-tests openen Inventory tijdens het timingvenster, wisselen handitems en geven wapens live; kleding blijft geblokkeerd. Geen AP/cooldownreset.
- Venomweaver-tests vergelijken dezelfde Dungeon/Sandbox-uitvoering, echte12magische spit, Ward+ImpactGuard, vaste3hexwaarschuwing/plas, eenmaal perheroactivatie/geen overlapstapel/geen real-time schade, daadwerkelijk+20% bondgenootdamage, sensorwacht en poison-down/laatstehero-defeat. Een ASAN/UBSAN-RED vond toegang tot actor0 bij poison-defeat; de guard is hersteld en de relevante suites slagen.
- Burrower-tests gebruiken dezelfde engine in beide contexts:20gewone power, zekere verwijdering, vrije verlaten hex, ongrijpbaarheid voor echte Faultline/Aftershock, boog/Sunlance-doeluitsluiting, vast waarschuwingstijdstip, echte ontwijking, geblokkeerde opduikhex, kamergrenzen,26power, dezelfde voet/facing, ondergrondse pauze/resume en bovengrondse reset. ASAN+UBSAN slagen, lekdetectie uit vanwege executorbeperking.
- Echte HTTP-snapshots en DOM-tests tonen LIFT UNIT12/PLACE UNIT12 voor de door de speler geplaatste voet, Underground-status, juiste monstertypes en tunnel-/gifwaarschuwingen. De ledtest eist cyan+white opduikfeedback en daadwerkelijk waarschuwing op iedere gifhex. Een mutant zonder echte serverdispatch wordt door de semantische ledtest afgekeurd.
- Native browsercontrole is in deze executor niet gelukt: de Chromium-launcher heeft geen browserbinary, Slicer heeft geen bruikbare display en de beschikbare offscreenQt-plugin is incompatibel. Er zijn geen dependencies geïnstalleerd of productie-shims toegevoegd. De UI gebruikt bestaande componenten; telefoon/landscape-layout is een fysieke acceptatiegrens, geen bewezen native-browserresultaat.

Het installatiescript wordt apart getest op exacte bron, complete preflight, onbekende/gewijzigde bestanden, backups, rollback, idempotentie, tussentoestanden en standaloneCLI; zie het installatierapport van deze levering. Geen ESP32build/flash, echte telefoon/bord/Wi-Fi/audio, fysiekeSD/NVS-write, Gitmutatie of agent uitgevoerd. Eén eerste fysieke controle staat in SANDBOX_02.md.


## Dawn Timing01

Exact512-file Sandbox02 op RPGmain42c5ad2. Nieuwe kerncontrole dawn_timing dekt afwijkende crit-/normale vensters, echt laden/loslaten, eigenaarschap/castidentiteit/duplicaten, geen-invoer/vasthouden tot deadline, onzekere timing, klokoverloop+750mstransport, castercrit, derde hartslag en geometrisch sluitende ring. De bestaande Dawnweaver-upgrade-/Ward-/heal-/debuff-/Dungeon/Sandbox-pariteitstests zijn aangepast aan de nieuwe echte bediening; hun effectwaarden blijven gecontroleerd. De echte HTTP-grind gebruikt nu charge/release en heartbeat-timing, controleert tweemaal een korte cue zonder pollreplay en levert snapshots voor de DOM-test. Die bewijst hold/release, geen click-cast, drukantwoord onderweg, afgebroken input en gevalideerde toestanden.

Geen nieuwe media of driverwijzigingen. Native browser/telefoon/bord/geluidstiming en ESP32build/flash blijven afzonderlijk nodig. De veilige standaloneinstaller gebruikt dezelfde preflight/backups/rollback/herhalingscontroles als Sandbox02. Zie DAWN_TIMING_01.md voor één fysieke controle.

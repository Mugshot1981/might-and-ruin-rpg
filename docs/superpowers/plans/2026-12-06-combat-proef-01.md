# Combatproef 01 Implementation Plan

Uitvoering: zelfstandig in deze sessie, volgens de expliciet goedgekeurde bouwscope. Geen extra agents, afhankelijkheden installeren, commit of push. De reeds goedgekeurde uitvoering vraagt geen tweede toestemming voor interne implementatiekeuzes.

**Goal:** een complete fysieke combatproef voor 2–4 heroes tegen één geschaalde Goblin Warrior.

**Architecture:** een C++11-gevechtskern zonder Arduino-afhankelijkheid, een adapter voor de bestaande sessie/bordwaarnemingen en HTTP, en telefoon- plus ledfeedback. Profielwaarden blijven los van de gevechtsregels.

**Tech Stack:** bestaande ESP32-S3/Arduino/PlatformIO-configuratie, C++11, WebServer, gewone JavaScript/CSS; bestaande hostcompiler en Node voor tests.

**Spec:** `docs/superpowers/specs/2026-12-06-combat-proef-01-design.md`.

## Global Constraints

- Baseline: de 52 bestanden uit checkpoint `4bfea7aabc3694e2399a3e86511c843cc96d9ca2` plus sessiestart 01. De lokale, nog niet gepushte sessiestart is leidend.
- Heroes 100 HP/25 schade/Initiative 0. Goblin bij 2/3/4 heroes: 60/90/120 HP en 20/25/30 schade, Initiative 0. Schaal blijft vast bij uitschakeling.
- 2 AP; maximaal één aanval; één stap 1 AP; draaien 1 AP; vrije facing na beweging; geen pinning; bondgenoten passeren maar niet op elkaar eindigen.
- Vastgelote volgorde per gevecht: 1–6 + Initiative; willekeurige volgorde binnen gelijke uitkomsten. Front Normal, flank/rug Vulnerable; melee in de drie voorste aangrenzende richtingen.
- Threat = werkelijke schade; 25% overstapdrempel; een uitvoerbare aanval krijgt voorrang boven achtervolgen zonder aanval; onbereikbare routes geven een alternatief.
- Geen XP/loot/level/talent/reddingsmechanisme in deze levering. Sessie en proef zijn alleen RAM. Bestaande hardware-, sensor- en kalibratiebestanden blijven behouden.
- Lever een zelfstandig veilig `.py`-bestand met volledige preflight, externe backup, rollback en veilige herhaling. Build, upload en fysieke tests niet verwarren met hostchecks.

## Review Focus

1. Verplaatsing kan voltooid worden zonder apart waargenomen optilmoment; tel AP precies eenmaal na een stabiele geldige eindpositie.
2. Een tijdelijk onzekere of achterlopende sensor is geen geldige move of gratis draai; een bewezen fout moet eerst terug naar de laatst geldige stand.
3. Meerdere heroes op dezelfde telefoon: een dubbel eindebeurtverzoek mag niet de volgende eigen hero overslaan; gebruik actieve actor plus revisie.
4. NPC G1 is geen extra hero; 4 heroes + G1 zijn 5 units met unieke patronen en twee teams, onafhankelijk van telefoon-ID.
5. Bij 0 HP en herstart blijven schaaling en koppelingen correct; geen dubbele schade, verkeerde volgende beurt of hergebruik van oude verzoeken.

## Stap 1 — gevechtsregels en kern

**Create:** `include/combat_rules.h`, `src/combat_rules.cpp`, `include/combat_engine.h`, `src/combat_engine.cpp`, `test/combat_rules_test.cpp`, `test/combat_engine_test.cpp`.

**Interfaces:** `CombatGeometry` verwijst naar de bestaande coördinaten/buren/richtingsvectoren; `CombatSeed` bevat ID, controller, patroon, stats, tegel en facing. `CombatEngine` biedt `start`, `observe`, `attack`, `endTurn`, `stop`, `view`, `moves` en `attackDamage`. Alle acties hebben actor, controller en verwachte revisie; alleen interne AI mag G1 activeren. `observe` krijgt de actuele `TileObservation[37]` en tijd; AP/HP veranderen alleen door een geldige actie. PRNG-seed komt bij start uit de adapter; loting is reproduceerbaar in tests.

- [x] Tests eerst: scale 2/3/4; afgeronde schade en facing; routes door bondgenoot maar niet door vijand; beurt/AP/aanvallimiet; revise/owner; snelle verplaatsing zonder lift; terugplaatsen; staleness; 0 HP/winst/verlies; AI-targetkeuze en precies 25% meer Threat.
- [x] Observeer een echte falende test, implementeer de kern en draai de gerichte tests tot ze slagen.
- [x] Controleer initvolgorde over meerdere seeds, iedere actor eenmaal per ronde, herstart en vaste party-schaling na uitschakeling.

## Stap 2 — fysieke proef en HTTP/led-adapters

**Create:** `include/piece_binding.h`, `src/piece_binding.cpp`, `include/combat_trial.h`, `src/combat_trial.cpp`, `include/phone_http.h`, `src/phone_http.cpp`, `include/combat_http.h`, `src/combat_http.cpp`, `include/combat_feedback.h`, `src/combat_feedback.cpp`, `test/combat_trial_test.cpp`, `test/combat_http_test.cpp`.

**Modify:** `game_session.h/.cpp` voor gedeelde patroonwaarneming met gelijk bestaand gedrag; `board_service.h/.cpp` voor een algemene RGB-overlay zonder gevechtsregels; `phone_service.cpp` voor registratie, state en blokkeren van setup tijdens combat; `main.cpp` uitsluitend herkenbare mijlpaaltekst; `tools/check_host.py` en bestaande API-testcompilebronnen.

**Interfaces:** `CombatTrial` houdt de vijandkoppeling en één `CombatEngine` bij, synchroniseert de sessiegeneratie en maakt seeds uit `GameSession` en bordwaarnemingen. G1 heeft actor-ID 5 en controller 0; heroes houden ID 1–4. `CombatHttp` registreert `/api/combat/action` en voegt een `combat`-object toe aan de bestaande state. Gedeelde `phone_http`-helpers verwerken actuele bootcode, numerieke argumenten en JSON-antwoorden. Mutaties gebruiken generatie/revisie plus actor. Bordoverlay bevat alleen RGB/facing, geproduceerd door `combat_feedback`.

- [x] Test eerst: NPC niet als hero tellen; uniek patroon over beide soorten; één koppelactie tegelijk; geen start met ontbrekende bestuurder of extra stukken; behoud na stop/opnieuw; geen setupwijziging tijdens gevecht.
- [x] Test de echte HTTP-adapter met bestaande WebServer-fake: onbekende/andere telefoon, oude boot/sessie/revisie, dubbel verzoek, 4 heroes, G1, JSON parsebaar, geen privékeys, bestaande sessie- en test-API behouden.
- [x] Implementeer niet-blokkerende AI-uitvoering met zichtbare actiefeedback en wachten op fysieke NPC-verplaatsingen; sensoren en HTTP blijven lopen.
- [x] Draai bestaande herkennings-/kalibratie-/tegelcorrectie-/sessietests plus de nieuwe suites. Controleer dat de beschermde hardwarebestanden exact gelijk blijven aan baseline.

## Stap 3 — telefoonbediening, documentatie en veilige levering

**Create:** `phone-ui/combat.js`, `test/combat_ui_test.js`; buiten het project het leveringsscript en gerichte installatietests.

**Modify:** `phone-ui/index.html`, `board.js`, `session.js`, `board.css`, `platformio.ini` voor embedded combat.js; `README.md`, `AGENTS.md`, `PROVENANCE.json`, `docs/VERIFICATION.md` voor uitsluitend goedgekeurde besluiten en werkelijke teststatus.

**Interfaces:** combat.js gebruikt bestaande `rpg:state`, `rpg:selection`, `rpg:offline` en `rpgBoard.request/refresh/selectedTile`; de API-state is de enige waarheid. G1 verschijnt alleen bij zijn herkende fysieke positie. Session-knoppen blijven vóór de proef werken en zijn tijdens combat geblokkeerd. De combatkaart toont fase, beurtvolgorde, AP/HP, doel/schade en fysieke instructie. Geen wijziging van de bestaande telefoonherkenningssleutel.

- [x] Test eerst met de bestaande Node-DOM-testomgeving: G1/H1–H4 onderscheiden, eigen actorknoppen, foute/offline state, NPC-koppeling, start/stop, dezelfde revisie in verzoek, vaststaande focus tijdens polling.
- [x] Voer een echte C++-API-snapshot door combat.js; controleer UI en API samen naast afzonderlijke unitcases.
- [x] Genereer de standalone Python-patch uit exact de 52 baselinebestanden en de complete gewijzigde set. Weiger verkeerde map/repo/branch/commit, onverwachte of gedeeltelijke inhoud en symlinks. Maak een externe backup vóór schrijven; rollback ook nieuwe directories.
- [x] Test de echte CLI met een fixture op de exacte rootcommit plus ongestagede sessiepatch: correcte installatie, herhaling, herhaling na latere commit, onverwachte inhoud, backupfout en late schrijffout met volledig herstel. Draai de hostchecks uit het geïnstalleerde pakket.
- [ ] Sla het definitieve leveringsscript op en lever één Mac-commando. Wacht vervolgens op de uitvoer van de gebruiker; bouwen/uploaden en fysieke controles volgen afzonderlijk.

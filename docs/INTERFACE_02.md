# Interface 02 — spelers, vaste stukken en feedback

## Afgesproken werking

Een browser openen neemt geen spelerspositie in. Kies bewust Player 1–4; Player 1 is host en kiest het aantal spelers. Wanneer alle gekozen posities zijn bezet kan Player 1 de characterkeuze openen. Iedere speler kiest en bevestigt zijn eigen heroes: minimaal één per speler en maximaal vier gezamenlijk. De keuzes staan gedeeld op het bord; een character kan maar één eigenaar hebben. Houd één character vrij voor iedere speler die nog niets heeft gekozen. Alleen Player 1 kiest de dungeon nadat iedereen heeft bevestigd. De eerste dungeon gebruikt nog de bestaande proefkamer.

| Hero | Vast fysiek patroon | Bestaand speelstuk |
|---|---:|---|
| Brakk | 01 | Orc Warrior |
| Veyra | 03 | Goblin Shaman |
| Nim | 02 | Goblin Archer |
| Orren | 04 | Orc Berserker |

Nummering gecontroleerd in de oorspronkelijke `Mugshot1981/might-and-ruin`, `include/units.h`, main op commit `bbfde4713f38811cacac7ccd6df9275e56e1a64e`, blob `0fe0f40315831b1a950aa3fbcbfceedeb2c217f0`. De NVS-patronen/baselines, sensoren en fysieke correcties worden niet gewijzigd. Een vaste koppeling verandert niet de gemeten identiteit of facing. Ontbrekende/onzekere/dubbele stukken blijven de start blokkeren.

Heroes hoeven niet meer handmatig gekoppeld te worden. De bestaande, generieke monsterkoppeling blijft in Board Setup. Alle vier heropatronen zijn gereserveerd, ook als niet alle heroes meedoen; monsters gebruiken de overige patronen 05–12. Monsterrol en fysiek patroon blijven verschillende zaken.

## Spelers en hervatten

De browserkey is een browseridentiteit; de gekozen spelerspositie is een expliciete rol. Posities en party blijven in RAM zolang het bord aanstaat. Een pagina verversen behoudt de positie via dezelfde key. Er is geen heartbeat: Joined betekent gereserveerd, niet gegarandeerd op dit moment online. Op Home kan een speler vóór de aangemaakte party zijn positie vrijgeven. Player 1 kan zijn positie pas vrijgeven wanneer de andere spelers vertrokken zijn. De host kan na het stoppen van een game een nieuwe party samenstellen met dezelfde gereserveerde posities. Dit is geen save/load.

De oude sessie-API blijft aanwezig voor compatibiliteit met eerdere softwarechecks, met een expliciete `position=next`-aanvraag. Aanmelden zonder positie wordt geweigerd, zodat oude openstaande paginas geen speler reserveren; de actuele spel- en SD-pagina roepen geen automatische join meer aan. Na het expliciet kiezen van een positie blokkeert de server de oude join-/party-/hero-linkroute. De gedeelde lobby heeft eigen revisies voor concurrente keuzes. Partygeneraties blijven de bestaande koppelingen en combat begrenzen.

## Schadecijfers en fullscreen

De gevechtsmotor bewaart de laatste acht daadwerkelijke schade-events met volgnummer, aanvaller, doelwit, schade en tegel. Dit wijzigt de schadeformule, AP, AI, facingregels of actievolgorde niet. De UI toont ieder nieuw event eenmaal; grotere schade geeft een groter cijfer. Geen achteraf herhalen na een paginaverversing. De lijst is begrensde feedback, geen combatlog. Geen nieuwe crit-/healingregels toegevoegd.

Full Screen is rechtstreeks beschikbaar op de headers en in Menu. De aanroep gebeurt vanuit de klik, met `navigationUI: hide`. Na slagen sluit Menu. Browserafwijzingen worden met de werkelijke melding getoond, ook buiten Menu. Het opvragen van fullscreen geeft geen garantie dat Chrome ieder onderdeel van de Android-systeembalken verbergt. De exacte oorspronkelijke oorzaak op Joas' telefoon is nog niet vastgesteld. De echte Chrome-/telefoontest volgt na flashen; de knoppaden en acceptatie/weigering zijn alleen in de DOM/API-softwaretest gecontroleerd.

## Versies en controlegrens

Uitgangspunt is de door Joas geïnstalleerde Interface01:130 bekende projectbestanden op RPG main-checkpoint `4bfea7aabc3694e2399a3e86511c843cc96d9ca2` plus de bekende lokale patches. De veilige installer controleert alle uitgangsbestanden en maakt externe backups; geen Git-synchronisatie, installatie van dependencies, build, flash, filesystemupload of NVS-/SD-write. De bestaande SD-afbeeldingen blijven voldoende.

Opstartidentificatie: `MIGHT AND RUIN RPG | INTERFACE 02`, `RPG | UI=GAME-02 | HEROES=1-4`. De state meldt milestone `interface-02`. Na flashen alle geopende spel- en beheerpagina’s verversen, zodat geen oude scripts blijven draaien.

Controles: bestaande hardware-/kalibratie-/combat-/HTTP-/SD-hostchecks, nieuwe lobby- en feedbackchecks en Node-DOM/API-tests. Hierbij horen slotvolgorde, bezette posities, reload, stale en gelijktijdige keuzes, eigen heroes, minimale vrije characters, host-dungeon, vaste patronen, gereserveerde monsterpatronen, daadwerkelijke schade en geen dubbel getoonde schade. De testhelper voor solo-state zoekt combatvelden voortaan binnen combat; de lobby heeft ook een eigen active-vlag.

Geen native ESP32-build of fysieke bord-/SD-/Chrome-telefoontest tijdens levering. De lokale Chromium-installatie bevatte alleen de launcher zonder browserbinary; geen browser-layouttest geclaimd. Geen agents, commits of pushes uitgevoerd.

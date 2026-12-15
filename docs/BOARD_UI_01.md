# Bordinterface 01

Stand: 7 december 2026. Deze ronde maakt het bestaande technische gevecht speelbaar in de goedgekeurde landscape-stijl. Er is één productie-interface; de afzonderlijke kamerproef blijft ongewijzigd als historische stijlreferentie.

## Werking

- Eén speler kan één, twee, drie of vier heroes besturen. Meerdere telefoons verdelen samen maximaal vier heroes. Dit vervangt het eerdere minimum van twee.
- Het bord blijft zichtbaar links. Voorbereiding, speelstukkoppeling en bestaande gevechtsacties staan rechts in een afzonderlijk scrollbaar paneel. Staand toont de pagina een draaiverzoek. De browser bepaalt of volledig scherm beschikbaar is.
- De actieve eigen hero opent automatisch. Tik een andere eigen hero op het bord aan om die te bekijken; buiten diens beurt blijven de acties geblokkeerd. Tik de actieve hero aan om terug te gaan.
- Hero 1 gebruikt de goedgekeurde Brakk-avatar. Andere heroes en mobs hebben tijdelijke tekstlabels totdat hun art apart is ontworpen. Dit legt hun kleuren of definitieve avatar niet vast.
- Onder units staat een dynamische HP-balk zonder cijfers. Exacte HP staan in het grotere heropaneel. De afbeelding bevat geen H1, HP-getallen of richtingspijl. Facing blijft zichtbaar in tegelinformatie en fysieke bordopdrachten.
- Selectie en toetsenbordfocus gebruiken de hexcontour. `Tegelnummers` schakelt aanvullende nummering aan; tijdens koppelen verschijnt die automatisch.
- Bij verbindingsverlies blijven laatst bekende stukken/HP gedimd zichtbaar; bediening wordt geblokkeerd. Een onzekere of afwijkende fysieke waarneming wordt niet door de avatar of spelpositie overschreven.
- Actieknoppen staan vóór algemene uitleg. Verplichte bordhandelingen, zoals een mob verwijderen of een AI-stuk verplaatsen, krijgen voorrang boven die knoppen.

## Kamer als gedeelde gegevens

`RoomDefinition` in `include/room_definition.h` beschrijft volledige vloerhexen en openingen. `src/room_definition.cpp` bevat de tijdelijke oefenkamer. Dezelfde vloer levert zowel het toegestane fysieke plaatsingsmasker voor CombatEngine als de kamerdata in `/api/state`.

De renderer `phone-ui/room.js` tekent vloer, buitenmuren en deurposten op het bestaande fysieke raster. Binnenranden tussen vloerhexen worden geen muur. De proef houdt alle 37 fysieke tegels beschikbaar en voegt twee vloerhexen voorbij de noordelijke en zuidelijke doorgang toe. De uiteinden lopen buiten het actuele zichtvenster door. Deze context maakt geen verplaatsing buiten het fysieke bord of kamerwissel mogelijk.

Deze oefenkamer legt geen dungeonindeling of eerste dungeonthema vast. De aanwezige twee Goblin Warriors zijn bestaande technische proefmobs.

## Schaling voor de proef

De partygrootte blijft tijdens combat vast. Nieuwe solowaarden zijn voorlopige testwaarden; bestaande waarden voor twee tot vier heroes blijven behouden.

| Heroes | HP per Goblin Warrior | Basisschade per goblin |
| --- | --- | --- |
| 1 | 15 | 5 |
| 2 | 30 | 10 |
| 3 | 45 | 12 |
| 4 | 60 | 15 |

De hero heeft voorlopig 100 HP en 25 basisschade. Dit is geen definitieve RPG-balans; skills, talents, schadevariatie en kritieke treffers volgen afzonderlijk.

## Gedeelde vormgeving en offline bestanden

- `phone-ui/style.css`: fonts, materialen, kleuren, basiscomponenten.
- `phone-ui/board.css`: landscape-indeling, kamer-, hex- en bordtoestanden.
- `phone-ui/ui.js`: hero-identiteit, HP-presentatie en inspectie van eigen heroes.
- `phone-ui/room.js`: herbruikbare hexgeometrie en kamerweergave.
- Bestaande `board.js`, `session.js` en `combat.js` blijven verantwoordelijk voor bordmetingen, sessiebediening en combatbediening.

De originele Brakk-PNG en steenreferentie worden rechtstreeks ingebed. Cinzel en Alegreya Sans gebruiken dezelfde oorspronkelijke TTF-bestanden als de goedgekeurde referentie; gzip verkleint alleen de opslag/overdracht. Licenties worden lokaal aangeboden. `phone-ui/assets/manifest.json` koppelt URL, bronbestand, MIME, encoding en SHA256. `platformio.ini` embedt deze bestanden; `phone_service.cpp` serveert binaire bestanden met expliciete byte-lengte en fonts met de juiste gzip-header. Hiervoor is geen filesystem- of SD-upload nodig.

De offline assets zijn samen 2.517.011 bytes, waarvan de originele avatar 1.952.836 bytes inneemt. Dat is geen firmwaregrootte. De echte ESP32-build moet het resultaat tegen de bestaande apppartitie controleren. De eerste laadtijd en gelijktijdige bediening op echte telefoons moeten nog op het bord worden gecontroleerd.

De historische master, Brakk-PNG en `docs/style-reference/kamerproef_01.html` blijven bytegelijk. Nieuwe UI-onderdelen gebruiken deze gedeelde bestanden en de afspraken in `STYLE_GUIDE.md`; open art- en componentbesluiten worden niet stilzwijgend ingevuld.

## Versie en controlegrens

GitHub `Mugshot1981/might-and-ruin-rpg`, `main`, is gecontroleerd op `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`. De bekende lokale combatproef 02, artreferentie 01 en stijlvastlegging 02 zijn de uitgangsbestanden. Het patchscript controleert alle 90 bekende uitgangsbestanden en de nieuw toegevoegde doelpaden voordat het schrijft.

Hostchecks controleren echte sessie-/combatlogica en HTTP-routes met vervangers op hardwaregrenzen; de Node-tests gebruiken de productie-JavaScript met een test-DOM. De browsercontrole gebruikt dezelfde productiebestanden met vastgelegde JSON-antwoorden uit die host-API. Dat is geen ESP- of netwerkverbinding.

De bron voegt een herkenbare seriële regel toe: `RPG | UI=BOARD-01 | HEROES=1-4`. Het bestaande firmware-opstartlabel van combatproef 02 blijft bestaan. Pas na build/upload en die nieuwe regel is opstart van deze UI-versie aantoonbaar; alleen de gewijzigde bron bewijst niet welke firmware op de ESP staat.

Zie `VERIFICATION.md` voor controles. Er is hier geen PlatformIO-build, firmware-upload, echte telefoontest of fysieke bordtest voor deze versie uitgevoerd. De installer past uitsluitend projectbestanden aan en maakt een externe reservekopie; hij installeert niets en voert geen Git-mutaties uit.

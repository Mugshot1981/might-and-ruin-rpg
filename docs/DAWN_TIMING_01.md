# Dawn Timing01

16 december2026. Exacte uitgangsbron:512bestanden van geleverde Sandbox02 boven RPG `main` op `42c5ad2b31068d8730cecaad2ec9941d3d331658`. De GitHub-maincommit is opnieuw gecontroleerd; de lokale patchketen is leidend. Broncode, build, geflashte firmware en geïnstalleerde UI/SD zijn afzonderlijke versies.

## Bediening

Kies zoals eerder de skill en til het gewenste doel op en zet het terug. Daarna volgt het lichtspel op het fysieke bord.

- **Sunlance:** houd de eigen skillknop vast om gouden licht rond je caster te verzamelen. Laat los op de felgroene flits. Te vroeg of na de piek geeft een zwakkere treffer. HOLD verandert in RELEASE. De eerste druk start één laadpoging; een tweede druk herstart de klok niet.
- **Mending Light:** op de gekozen hero verschijnen twee zachte pulsen met de bestaande korte cueklank. Tik MEND op de derde hartslag. Gewone healing heeft een ruimer venster; de felgroene kern geeft de bestaande kritieke healing.
- **Dazzling Light:** op het gekozen doel staat een gouden halve ring; een tweede lichtboog beweegt naar de ontbrekende helft. Tik CLOSE wanneer de ring aansluit. Bij perfecte aansluiting wordt de hele ring felgroen.

Op desktop werkt Sunlance ook met Enter/Spatie ingedrukt houden en loslaten. Een afgebroken aanraking, tabwissel naar een andere app of verdwenen verbinding geeft geen uitgestelde automatische klik. De server sluit de ene poging af. Lang indrukken voor uitleg blijft beschikbaar buiten een actief lichtspel.

## Timing en bestaande regels

| Skill | Eén timingpassage | Piek | Critvenster | Gewoon venster |
| --- | ---: | ---: | ---: | ---: |
| Sunlance |2400ms na indrukken|1800ms|±60ms|±150ms|
| Mending Light |2400ms|1600ms, na cues op400/1000ms|±80ms|±260ms|
| Dazzling Light |2400ms|1200ms|±60ms|±180ms|

Sunlance wacht maximaal3000ms op de eerste druk na de korte doeltrace. Een gestarte laadpoging kent vervolgens één passage. Geen druk/loslaten of geen timingtik geeft geen effect met de gewone1AP/cooldown. Een losgelaten Sunlance binnen de passage gebruikt de bestaande zwakke/normale/kritieke krachtschaal. De bestaande750ms transportmarge geldt voor aantoonbaar op tijd gegeven invoer, niet als extra critkans. Onzekere verbinding of bordmetingen herstellen de preview zonder AP/cooldown te verbruiken.

Sunlance blijft14power/21crit, Focused Light17/26 en Steady Beam minimaal75% bij een zwakke treffer. Ward en Fracture blijven gelden. Mending Light blijft8/12HP of10/15metWarmth, bereik3of4metGentleReach, cooldown3, geen revive en de bestaande combatbeperking. Dazzling Light blijft20%/25% of25%/30%metDeepGlare,2of3doelbeurtenmetLastingGlare, één doel per caster. Cooldowns, AP, offensive action, target-lift/LOS/facing, HP/gear/levels en vijanden veranderen niet.

De gedeelde serverklok bepaalt zowel score als licht. Het runnummer voorkomt dat een oude loslaatmelding een nieuwe Sunlance afvuurt. De werkelijke loslaattijd wordt vastgehouden als het antwoord op indrukken nog onderweg is. Herhaalde of afgebroken invoer geeft geen tweede poging.

## Installatie

Download het Python-bestand naar Downloads en voer vanuit de RPG-projectmap uit:

```sh
python3 ~/Downloads/might_and_ruin_rpg_dawn_timing_01.py
```

Het script controleert de volledige512bestandenbron, alle nieuwe paden, RPG-origin, branch main en de afgesproken commit vóór schrijven. Onverwachte inhoud stopt de installatie. Externe backups staan in `~/MightAndRuinBackups/rpg_dawn_timing_01/`; herhalen is veilig en schrijffouten worden teruggedraaid.

Doe daarna zelf Build/Upload en ververs de telefoon volledig. Opstart: `RPG | UI=DAWN-TIMING-01 | HEROES=1-4`; `/api/state` meldt `dawn-timing-01`. Geen SD-upload nodig: bestaande media en korte cueklanken worden hergebruikt.

## Controlegrenzen

De C++-/HTTP-/DOM-tests gebruiken werkelijke engine-events, schade/healing/cooldowns, fysieke doelselectie en inputtijdstempels. ASAN/UBSAN controleren de nieuwe timingkern. De installatie krijgt afzonderlijke controles op exacte bron, preflight, backups, rollback en herhaling. Native browsercontrole is in deze executor niet beschikbaar; DOM-tests bewijzen geen echte telefoon-touch, timinggevoel, leds of luidspreker. Geen dependencies, agents, commits/pushes, ESP32build/flash, fysiekeSD/NVS-write of bordacceptatie uitgevoerd.

**Eerste fysieke controle:** kies Sunlance in Sandbox, til het doel op en zet het terug. Houd daarna de knop vast: hij mag tijdens vasthouden niet raken. Laat los op de felgroene casterflits; dan moet de treffer komen.

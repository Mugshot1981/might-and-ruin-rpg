# Might & Ruin RPG — bordbasis 01

Zelfstandig project voor de eerste technische RPG-mijlpaal: het bestaande bord uitlezen, fysieke patronen met positie en facing tonen en leds en I2S-geluid testen.

Geteste stand van 4 december 2026: build en upload van `rpg_board_basis` zijn op het bord uitgevoerd. Joas bevestigt dat de telefooninterface, de ledtest, de testtoon en de plaatsingsherkenning werken na herstel van de zeven ontbrekende tegelcorrecties. Testomvang en beperkingen staan in `docs/VERIFICATION.md`.

## Installeren en openen

Repository: https://github.com/Mugshot1981/might-and-ruin-rpg, branch `main`. Open de hoofdmap met `platformio.ini` als afzonderlijk VS Code-venster.

Het oorspronkelijke installatiescript heeft de zelfstandige RPG-map naast de wargame aangemaakt. Dit checkpoint bevat de bordbasis en het herstel uit `might_and_ruin_rpg_tegelcorrecties_01.py`. De wargame blijft een afzonderlijk project.

## Build en upload

PlatformIO-omgeving: `rpg_board_basis`. ESP32-S3-bord, platformversie, FastLED-versie, pinnen en partitietabel zijn gebaseerd op de gecontroleerde wargamebron. De webpagina wordt in de firmware ingebed; voor dit uitleesscherm is geen filesystem- of SD-upload nodig.

Bij een later afgesproken upload verandert de hoofd-firmware op het fysieke bord. Schakelen tussen spellen vraagt passende firmware. Wis de flash niet om tussen deze projecten te wisselen.

## Gebruik na upload

- Verbind de telefoon met wifi `MIGHT_RUIN_RPG`, wachtwoord `RuinBoard37`.
- Open `http://192.168.4.1/` of het adres dat de seriële monitor meldt.
- Plaats een bestaand gekalibreerd speelstuk. Geef het 500 ms rust na plaatsen of draaien.
- Tik een tegel aan om de bijbehorende leds 1,5 seconde te testen.
- Gebruik `Test geluid` voor een korte toon op de bestaande MAX98357A-aansluiting.

Het bord toont fysieke patroonnummers. Deze zijn nog niet aan RPG-karakters gekoppeld. Dezelfde herkenbare magnetische code kan op meerdere tegels voorkomen; een patroonnummer onderscheidt die fysieke exemplaren niet blijvend van elkaar.

## Kalibratie en ontbrekende data

De bestaande NVS-kalibratie wordt alleen gelezen. Versie 4 voor twaalf patronen en versie 3 voor zes patronen worden ondersteund, met dezelfde 37-tegelindeling. Er is geen kalibratie-wis- of schrijffunctie. Bij een ongeldige meetbasis wordt geen betrouwbare patroonherkenning gemeld. Bij een herstart van een zone verklaart de bestaande CAN-driver de meetbasis ongeldig; een herstelprocedure valt buiten deze eerste versie.

Grijze tegels melden ontbrekende of verouderde metingen. Eventuele laatst bekende posities blijven herkenbaar als verouderd. Onzekere magnetische matches worden niet als bekende speelstukken gepresenteerd.

## Controles

Hostchecks: `python3 tools/check_host.py`. Vereist een bestaande C++-compiler en Node; het script installeert niets. Deze tests vervangen geen PlatformIO-build, een test met vier telefoons of een fysieke bordtest.

Bronnen en modulegrenzen staan in `PROVENANCE.json` en `docs/BOARD_BASIS.md`. Algemene verbeteringen in hergebruikte bordcode moeten bewust beschikbaar worden gemaakt voor beide projecten.

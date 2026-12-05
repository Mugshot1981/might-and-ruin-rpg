# Verificatie bordbasis 01

Stand: 4 december 2026, inclusief het herstel van de tegelcorrecties.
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

## ESP32-build en upload op de Mac

Joas heeft de build en upload uitgevoerd voor `rpg_board_basis`, met `espressif32@6.12.0` en `esp32-s3-devkitc-1`.

De laatste aangeleverde uploaduitvoer meldt `SUCCESS`, 787.360 geschreven firmwarebytes op `0x10000`, `Hash of data verified` en een reset via RTS. Deze uitvoer bevestigt de build/uploadstap; de werking daarna is afzonderlijk op het bord gecontroleerd.

## Handmatige bordtest door Joas

- De telefoon bereikt de RPG-interface via wifi `MIGHT_RUIN_RPG` en `http://192.168.4.1/`.
- De ledtest licht de geselecteerde fysieke tegel op.
- De korte I2S-testtoon is hoorbaar.
- Na herstel van T1, T3, T13, T16, T21, T30 en T36 bevestigt Joas dat de plaatsingen goed worden herkend. De bestaande T02-correctie is behouden.

Deze bevindingen zijn gebruikersbevestigingen uit de bordtest. Er is geen afzonderlijk meetverslag voor elke combinatie van speelstuk, tegel en richting.

## Grenzen van dit checkpoint

- Vier gelijktijdige telefoons zijn nog niet getest. De access-pointinstelling bewijst deze werking niet.
- Er is geen geslaagde geautomatiseerde browser-layouttest; een eerdere poging werd geblokkeerd door een ontbrekend browserprogramma. De telefoonpagina is wel handmatig geopend en gebruikt.
- De webpagina is in de firmware ingebed en de testtoon wordt gegenereerd. Voor deze versie zijn geen filesystem- of SD-bestanden geupload.
- Opgeslagen fysieke kalibratie staat in de NVS van HOOFD. Deze repository bevat de lezer en de broncodecorrecties, geen kopie van de kalibratiegegevens op het bord.
- Dit checkpoint bevat fysieke bordwaarnemingen en hardwaretests. RPG-gevechtsregels, eigendom van karakters en voortgang worden later toegevoegd.

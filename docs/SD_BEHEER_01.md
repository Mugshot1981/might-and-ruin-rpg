# SD-beheer 01

Goedgekeurde scope: via de bord-wifi mappen/submappen aanmaken en meerdere bestanden uploaden binnen `/rpg/`, inclusief afbeeldingen, audio en kaart-/speldata. Brakk en steenmateriaal komen voortaan van SD. Het huidige spelscherm en de RAM-combat blijven verder behouden; dit is geen omzetting van wireframe 02 en geen save/load van heroes of dungeons.

## Gebruik na de firmware-upload

1. Verbind met `MIGHT_RUIN_RPG` en open `http://192.168.4.1/maintenance` in landscape. Gebruik dezelfde browser als bij het spel: de browseridentiteit wordt gedeeld. Alleen de host kan beheren; vóór een game is dat de eerste aangemelde telefoon. Stop combat, ook na winst/verlies, en rond koppelingen af.
2. Open `/rpg/images`. Pak `might_and_ruin_rpg_sd_startbestanden_02.zip` uit en selecteer **brakk-01.webp** en **stone-02.webp** samen. Upload en wacht tot beide **Complete · verified** melden. Dit zijn compacte afgeleiden van de ongewijzigde goedgekeurde bronbeelden; checksums staan in `phone-ui/assets/manifest.json`. De repository houdt deze originelen.
3. Ga terug naar het spel en ververs de pagina. Voor nieuwe content kun je bijvoorbeeld `/rpg/images/items`, `/rpg/audio` en `/rpg/cards` zelf maken en vullen. Deze voorbeeldmappen worden niet automatisch aangemaakt.

Bij de eerste bruikbare mount maakt de firmware alleen `/rpg` en `/rpg/images` aan. Er is geen filesystemupload of handmatige SD-demontage nodig voor nieuwe RPG-bestanden. Nieuwe firmware wordt nog via de bestaande USB-upload geplaatst; deze onderhoudsfunctie uploadt geen firmware.

De beheerpagina gebruikt gedeelde lettertypen, kleuren en kaders uit `style.css`, met een imagevrije ondergrond. Zij werkt dus ook als de RPG-afbeeldingen ontbreken. De originele gameplay-ui kan dan zonder Brakk-/steenafbeelding verschijnen totdat die geüpload zijn. Fontbestanden blijven in de firmware.

## Verantwoordelijkheden

| Onderdeel | Verantwoordelijkheid |
| --- | --- |
| `sd_service` | FSPI-mount, uitsluitend `/rpg`, bestandslijst, mappen, reads en één uploadtransactie. |
| `sd_http` | Host-/bootcontrole, begrensde base64-decoder, API en gestreamde bestanden. |
| `client-identity.js` | Bestaande browserkey, gedeeld door spel en beheer; geen nieuwe speleridentiteit. |
| `maintenance.*` | Mapnavigatie, formulier voor submap, meervoudige selectie, voortgang en annuleren. |
| `phone_service` | Routes, SD-status, mount en timeout in de bestaande bordlus. |
| `combat_http` | Bestaande sessie-/combatacties tijdelijk weigeren tijdens een upload. |

CS10 / SCK12 / MOSI11 / MISO13, FSPI op 4 MHz, overgenomen van de bestaande fysieke wargame-aansluiting. Geen wijzigingen in CAN, Hall-metingen, tegelcorrecties, kalibratie, partities of SD-bestanden buiten `/rpg/`. De huidige gegenereerde geluidspiep heeft geen SD nodig. Bij een latere SD-audiotaak moet gedeeld SD-gebruik eerst op gelijktijdigheid worden beoordeeld; die taak bestaat in deze RPG nog niet.

## Upload en herstel

- Eén bestand tegelijk; een selectie wordt na elkaar verwerkt. De volgende upload begint na volledige afronding van de vorige. Een fout stopt de wachtrij.
- 4.096 bytes per chunk, URL-gecodeerd als base64. De bestaande Arduino WebServer 2.0.17 behandelt een ruwe body als een nulbeëindigde string; raw-binary POST zou bytes kunnen verliezen. Uploads gebruiken daarom uitsluitend teksttransport met strikte decoding.
- Browser en server berekenen CRC32 over dezelfde bytes. Server controleert token, eigenaar, offset, ontvangen grootte en CRC; controleert ook de gesloten tijdelijke bestandsgrootte. Geen automatische retry van een chunk: bij verloren respons kan de write al uitgevoerd zijn.
- Het oude doelbestand blijft beschikbaar tijdens ontvangst in `/rpg/.mr-part`. Pas na verificatie wordt de bestandsnaam omgezet. Het oude bestand staat dan tijdelijk in `.mr-backup`, met de bedoelde doelnaam in `.mr-target`. Herstel bij opnieuw opstarten maakt deze toestand af of zet de oude versie terug. Deze drie namen zijn intern gereserveerd en worden niet getoond in de lijst.
- Verkeerde grootte/checksum, schrijfproblemen vóór publicatie, annuleren en 60 seconden zonder chunk beëindigen de tijdelijke upload. Bij een niet herstelbare journaaltoestand blijft de SD-laag geblokkeerd en worden bestanden behouden voor onderzoek.
- De verificatie bewijst ontvangst en de uitgevoerde bestandshandelingen; zij is geen volledige readback van de SD en geen garantie tegen een defecte kaart of beschadigde FAT bij stroomuitval. Onderbreek de voeding niet tijdens schrijven.
- Bij verbindingsverlies na de laatste aanvraag kan de commit al geslaagd zijn. De pagina meldt daarom dat het resultaat onzeker is; ververs de map vóór een nieuwe poging. Reeds afgeronde bestanden blijven staan wanneer een volgend bestand wordt geannuleerd.

Vrije ruimte moet een volledige nieuwe kopie plus enige overhead kunnen bevatten. Een bestand mag maximaal 2.147.483.647 bytes zijn; grote bestanden zijn door deze eerste chunkimplementatie mogelijk traag. Werkelijke uploadsnelheid is nog niet op hardware gemeten. De lijst toont maximaal 50 items per aanvraag met **Load more**.

Map-/bestandsnamen zijn maximaal 80 UTF-8 bytes per component, met maximaal 192 bytes voor het gehele pad. Gewone spaties, accenten en haakjes zijn toegestaan; controltekens, traversal, backslashes, FAT-reservetekens, procenttekens, tildes, namen beginnend met punt en namen eindigend met spatie/punt worden geweigerd. Verborgen/ongeldige namen worden niet getoond. Dit voorkomt padontsnapping en verwarring met tijdelijke bestanden/FAT-aliasen. Er zijn geen delete-, verplaats- of hernoemknoppen.

## Bron, build, firmware en SD

De bekende lokale basis bestaat uit bordinterface 01 op combatproef 02, artreferentie 01 en stijlvastlegging 02, boven RPG `main` op `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`. Latere lokale wijzigingen zijn nog niet automatisch op GitHub aanwezig. Het installatiescript controleert de exacte uitgangsbestanden en weigert onverwachte code.

De patch wijzigt bronbestanden. Een geslaagde hostcheck is geen ESP32-build. Een geslaagde build is nog geen firmware-upload. Afbeeldingen op SD worden pas gewijzigd wanneer de gebruiker ze na het flashen via de onderhoudspagina uploadt. Het installatiescript raakt de SD, NVS en Git-geschiedenis niet.

Hostcontroles dekken padgrenzen, mappen/paginering, binaire chunks, foutieve offsets, checksum/grootte, afgebroken uploads, geselecteerde rename-/schrijffouten, gesimuleerd herstart-herstel, hostrechten en uitsluiting van combat-/sessiemutaties tijdens upload. De browserlogica is onder Node met DOM-/HTTP-grenzen getest. Bestaande herkennings-, combat- en telefoonchecks slagen. Geen echte browserweergave, native ESP32-build, vier-telefoontest of fysieke SD-test in deze levering. De volgende controle na installatie is de ESP-build en daarna uploaden naar het bord; vervolgens SD- en beeldcontrole via wifi.

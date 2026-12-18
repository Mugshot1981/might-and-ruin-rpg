# Dawn Audio03 — opgenomen voorbereiding in plaats van piepjes

Joas heeft de drie aangeleverde opnamen toegewezen en expliciet een korte Water
Whoosh toegestaan zodat de bestaande timing behouden blijft. Deze wijziging
geldt gedeeld voor Sandbox en Dungeon boven de exact geleverde DawnMedia02.

| Spreuk | Moment | Nieuw SD-bestand |
| --- | --- | --- |
| Sunlance | eenmaal bij de start van iedere laadstraal | `/rpg/audio/sunlance-charge-01.wav` |
| Mending Light | iedere hartslag, op 400/1000/1600 ms | `/rpg/audio/mending-heartbeat-01.wav` |
| Dazzling Light | eenmaal bij de start van de ringen | `/rpg/audio/dazzling-start-01.wav` |

Swoosh003 en Shimmers zijn volledig behouden, alleen omgezet naar PCM16 mono
22050 Hz. Water gebruikt een door Joas goedgekeurde uitsnede van 450 ms rond de
duidelijke inzet, met 5 ms fade-in en 40 ms fade-out. Zo blijven de drie pulsen
los hoorbaar met dezelfde 600 ms tussenruimte. De oorspronkelijke uploads zijn
ongewijzigd. Exacte uitsnede, hashes, sampleaantallen en pieken staan in
`sd-assets/dawn-audio-03/manifest.json`.

Een vroege MEND binnen het bestaande goede/kritieke venster kan net vóór de
geplande derde hartslag afhandelen. Als de eerste twee hartslagen al zijn
geweest, klinkt de derde Water-puls daarom eenmaal bij die afhandeling. Dezelfde
puls wordt niet nog eens door polling gestart. Vertraagd overgeslagen
voorbereiding wordt niet later als een reeks geluiden ingehaald.

De uitvoeringsopnamen blijven Explosion voor Sunlance, Ghost voor Dazzling en
de drie afwisselende heal-opnamen voor Mending. Voor deze drie spreuken vervallen
de extra elektronische crittoon en synthetische fallback: ontbrekende WAVs
worden niet door een piepje vervangen. Ontbrekende voorbereidingsbestanden worden
bij het laden met hun pad gemeld. Gewone wapens, vijanden en overige bestaande
geluiden veranderen niet.

Voorbereiding heeft lagere prioriteit dan treffers en narratie. Zij gebruikt de
bestaande begrensde SD-streams en kleine prefixes, dezelfde twee effectstemmen,
ambience en Sound Effects-volumeregeling. Geen decoder, volledige WAV-cache,
extra audio-outputtaak, pin-/DMA-/driver- of gameplaywijziging. Kritieke
schade/healing, AP, cooldowns, alle lichtspellen en de iconen blijven gelijk.

## Installatie

Sla de Pythonpatch in Downloads op. Vanuit de RPG-projectmap:

```sh
python3 ~/Downloads/might_and_ruin_rpg_dawn_audio_03.py
```

De installer vereist de exact bekende 528-bestandenbron van DawnMedia02 op
RPG main, commit 42c5ad2b31068d8730cecaad2ec9941d3d331658. Alle geraakte en
ongewijzigde uitgangsbestanden worden vooraf gecontroleerd. Hij stopt bij
afwijkingen, bewaart geverifieerde backups buiten het project onder
`~/MightAndRuinBackups/rpg_dawn_audio_03/`, herkent reeds aangebrachte wijzigingen
en draait schrijffouten terug. Geen automatische build/flash of echte SD-write.

Doe zelf Build/Upload. Pak het aparte SD-pakket uit en upload uitsluitend de
drie nieuwe WAVs naar `/rpg/audio/`, buiten een actief spel. Laat bestaande
bestanden staan. Ververs de telefoon volledig en start het spel opnieuw om de
audiocatalogus te laden. Verwachte opstartregel:
`RPG | UI=DAWN-AUDIO-03 | HEROES=1-4`; API milestone `dawn-audio-03`.

## Verificatie en één fysieke controle

Softwaretests controleren de werkelijke WAV-streams, alle drie hartslagen,
een cue per laadstraal/start, vroege derde hartslag, geen dubbele polling,
behoud van healvarianten, mute/voorrang en het ontbreken van crit/fallbackpiepjes.
Installercontroles zijn afzonderlijk van C++/HTTP/DOM-/DSP-tests. Dit is geen
ESP32-build, fysieke SD-write of luidspreker-/telefoontest.

**Eén luistercontrole in Sandbox:** gebruik achtereenvolgens Sunlance, Mending
Light en Dazzling Light. Controleer drie laad-whooshes, drie waterpulsen en één
Shimmers-start, met dezelfde licht-/tikmomenten en zonder elektronische piepjes.

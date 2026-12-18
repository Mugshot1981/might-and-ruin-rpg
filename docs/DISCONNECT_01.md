# Disconnect01 — geldige preview onterecht als offline gemeld

Joas heeft deze gerichte reparatie goedgekeurd na de analyse van zijn actuele
API-uitvoer uit DawnAudio03. De bron is exact de geleverde 534-bestandenversie
boven RPG main 42c5ad2b31068d8730cecaad2ec9941d3d331658.

## Aangetoonde oorzaak

De complete JSON bevatte Brakk op 84/104 HP, drie potions, `canDrink: true` en
`skills.phase: "preview"`. Er was geen potionconsumptie nodig. De server staat
een potion toe tijdens een gewone skillpreview; er loopt dan nog geen skill.
De telefooncontrole stond bij die toestemming uitsluitend `none` toe. Daardoor
gooide zij een validatiefout, waarna de algemene polling-afhandeling de
interface als offline markeerde en "Board disconnected" toonde.

Dit is met dezelfde telefooncode en de aangeleverde JSON gereproduceerd. De
staat wordt zowel anoniem als met de eigen controller afgewezen. Alleen de
toestemming op false zetten maakte dezelfde gegevens wel acceptabel. Het
anonieme `session.me: 0` van rechtstreeks openen in de browser is niet de oorzaak.

## Wijziging

De gedeelde clientvalidatie accepteert bij `canDrink: true` voortaan zowel
`none` als `preview`, overeenkomstig de bestaande serverregels. Alle andere
voorwaarden blijven gelden: eigen actieve levende gewonde hero, AP,
fysieke zekerheid en geen lopende skill, doelselectie, verplaatsing of intentie.
De server blijft alle echte potionacties controleren. Een statuspoll drinkt
geen potion en kost geen AP.

Dit geldt voor Sandbox, Dungeon en de behouden gedeelde testpaden. De enige
overige runtimewijziging is de herkenbare bronidentificatie DISCONNECT-01.
Spelregels, fysieke herkenning, HP/AP, potions, geluiden, SD-assets en hardware
veranderen niet. Deze patch meet geen ESP32-belasting en verklaart niet
automatisch alle eerder gemelde disconnects.

## Installatie

Sla het Pythonbestand op in Downloads en voer vanuit de RPG-projectmap uit:

```sh
python3 ~/Downloads/might_and_ruin_rpg_disconnect_01.py
```

De installer controleert alle bekende uitgangsbestanden en nieuwe paden vóór
schrijven, stopt bij onverwachte inhoud en bewaart geverifieerde backups buiten
het project onder `~/MightAndRuinBackups/rpg_disconnect_01/`. Reeds aangebrachte
wijzigingen worden herkend; schrijffouten worden teruggedraaid. Geen build,
flash, fysieke SD/NVS-write, dependencies, agents, commit of push door het script.

Doe zelf Build/Upload en ververs de telefoon volledig. Er zijn geen nieuwe
SD-bestanden. Opstart `RPG | UI=DISCONNECT-01 | HEROES=1-4`; API milestone
`disconnect-01`.

## Verificatie

De echte gemelde staat staat als regressie in
`test/fixtures/disconnect-preview-potion.json`. De test controleert afwijzing
vóór de reparatie, daarna aanhoudende online-events bij herhaald ophalen,
beide controllerweergaven, behoud van de drie potions en blijvende afwijzing
van ongeldige drinktoestemming tijdens timing/aim, zonder AP, bij volle HP,
sensoronzekerheid of verkeerd type. De bestaande engine wordt afzonderlijk
gecontroleerd op toegestane Preview, geweigerde actieve skills en de gewone
eenmalige potiontransactie. De test draait mee in `tools/check_host.py`.

Host-/DOM- en installatiecontroles bewijzen geen firmwarebuild, echte
telefoonverbinding of fysieke bordwerking.

**Eén fysieke controle:** herhaal het spelen met gewonde Brakk en het kiezen
van een aanval, zonder een potion te drinken. Controleer dat de telefoon
verbonden blijft. Als de melding opnieuw verschijnt, bewaar de nieuwe API-staat.

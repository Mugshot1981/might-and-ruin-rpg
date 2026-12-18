# Sandbox02

Datum:16 december2026. Bron: exact494-file Sandbox01 boven RPG `main` op `42c5ad2b31068d8730cecaad2ec9941d3d331658`. De lokale patchketen is leidend; dit document claimt geen commit, build of geïnstalleerde firmware.

## Level, talenten en wapens

Menu → Sandbox bevat Hero level en Set level · reset talents. Kies tijdens de test level1–65 voor de bekeken eigen hero. Een werkelijk ander level wist alleen diens talentkeuzes en geeft opnieuw de punten van dat level: level6 heeft6punten, inclusief het bestaande eerste talentpunt. Dezelfde levelkeuze verandert niets. Huidige HP blijven behouden en worden alleen begrensd door een lager maximum; AP en cooldowns worden niet aangevuld. Andere heroes behouden hun build en actieve effecten. Tijdens een lopende skill of fysieke opdracht wacht de levelbediening tot die handeling klaar is.

Talenten kunnen tijdens een vrije gevechtsfase worden geleerd en teruggenomen. Upgrades zonder hun vereiste talent worden mee teruggenomen. Geen test-XP of permanent voordeel gaat naar een nieuwe Dungeon.

Open Inventory en verwissel handitems ook tijdens combat of je eigen timingvenster. Een reeds gestarte aanval behoudt het oorspronkelijke wapen, schade en boog-/melee-uitvoering. De volgende aanval gebruikt het nieuwe wapen. Add to bag kan tijdens combat wapens toevoegen; tasruimte en eigenaarschap blijven gelden. Kleding wisselen/toevoegen vraagt nog steeds Pause test. Deze uitzondering geldt alleen voor Sandbox.

## Gedeelde vijanden

| Monster | HP | Armor | Ward | Voorlopig gedrag |
| --- | ---: | ---: | ---: | --- |
| Worker |20|0|0|Bestaand alarm en gewone aanval.|
| Guardian |60|25|0|Bestaande gewone aanval en aangekondigde Shield Bash.|
| Burrower |40|5|0|20gewone fysieke power;26power tunneluitval.|
| Venomweaver |32|0|15|12magische power/range3, aangekondigde gifplas en bondgenootbuff.|

De Worker/Guardian-waarden blijven ongewijzigd in de centrale profielen staan. De nieuwe Burrower/Venomweaver-getallen zijn bewust een eerste speeltestversie, gelijk per partygrootte. Geen balansclaim voor een volledige dungeon. Legacy Goblin/Arcanist/Raider-profielen blijven intern bestaan voor bestaande regressietests, maar staan niet in de Sandbox-keuze.

### Burrower

De eerste activatie gebruikt de gewone aanval. Vanaf de volgende activatie verschijnt **LIFT UNIT n** met de daadwerkelijke voet en naam. Haal die voet van het bord. Pas een volledig zekere lege meting maakt hem ondergronds. Ondergronds kan hij niet worden geraakt of gekozen, ook niet door Faultline, Aftershock, boog of Sunlance. Zijn verlaten hex is vrije vloer.

Hij volgt een hero onder de vloer, maximaal3hexen per eigen activatie, binnen de echte kamergrenzen en buiten obstakels. Een kort bruin ledspoor en bestaande grondcue tonen activiteit. Zodra hij kan opduiken waarschuwen vaste lichthexen voor de opduikplek en de bedreigde plek. Daarna krijgen heroes een volledige beurt om te reageren.

Zijn volgende activatie vraagt **PLACE UNIT n**. Plaats dezelfde voet op de cyan verlichte hex met de witte facing-led. Onzekere, dubbele, verkeerde plaatsing of verkeerde facing voert geen aanval uit. Een bezette opduikplek stelt de uitval uit; hij blijft zo nodig meer activaties ondergronds. Weglopen van de vast gewaarschuwde herohex voorkomt de26power-aanval. Daarna gebruikt hij weer gewone aanvallen tot de tunnelcooldown van3eigen activaties afloopt.

Een per ongeluk te vroeg teruggezette ondergrondse voet moet weer van het bord. Pauze/resume bewaart zijn ondergrondse toestand. Om hem passief te maken gebruik je eerst Reset fight, waarvoor alle geconfigureerde voeten op het bord moeten staan; Reset zet hem bovengronds terug.

### Venomweaver

Venom Spit is een gewone magische afstandsaanval met12power, bereik3 en vrij zicht. Ward en Impact Guard gelden. Hij moet fysiek naar zijn doel kijken.

Toxic Pool kondigt drie vloerhexen aan. De volgende eigen activatie ontstaat de plas. Die blijft twee volledige toekomstige herorondes bestaan. Een hero krijgt bij begin/betreden hoogstens eenmaal4magische power per eigen activatie; overlappende plassen stapelen dat niet. Ward geldt. Tijd nemen om na te denken geeft geen extra schade. Cooldown4eigen activaties.

Hive Frenzy geeft één zichtbare bondgenoot binnen3hexen20% meer schade voor diens volgende2activaties. Cooldown4eigen activaties; de buff stapelt niet met zichzelf. Bestaande Dazzling Light-verzwakking blijft gelden.

## Eén uitvoering voor beide modes

De gedeelde engine voert AI, damage, timing, zekerheid, vaardigheden, cooldowns, fysieke opdrachten, leds en bestaande audio uit. Sandbox plaatst en activeert deze echte monsters. Dungeon kan dezelfde centrale profielen gebruiken; deze patch verandert de bezetting van Cart Gate of Sorting Alcove niet en bouwt geen nieuwe kamer.

Nieuwe media zijn niet nodig. Burrower/Acidweaver-portretten en insectgeluiden komen uit de bestaande Dungeon03-media. De nieuwe naam Venomweaver gebruikt het reeds aanwezige Acidweaver-portret. Hardwaregeometrie, patroonherkenning, CAN, kalibratie/NVS, pins, PlatformIO, drivers en mixer blijven byte-identiek.

## Installatie

Download het Python-bestand naar Downloads. Voer vanuit de RPG-projectmap uit:

```sh
python3 ~/Downloads/might_and_ruin_rpg_sandbox_02.py
```

Het script controleert eerst alle494uitgangsbestanden, nieuwe paden, RPG-origin, branch main en de afgesproken commit. Alleen de exacte Sandbox01-keten, bekende doelbestanden en veilige bekende tussentoestanden zijn toegestaan. Het stopt bij onverwachte inhoud vóór schrijven. Backups staan buiten het project in `~/MightAndRuinBackups/rpg_sandbox_02/`; herhalen is veilig en schrijffouten worden teruggedraaid.

Doe daarna zelf Build/Upload en ververs de telefoon volledig. Opstart: `RPG | UI=SANDBOX-02 | HEROES=1-4`; `/api/state` meldt `sandbox-02`. Geen nieuwe SD-upload.

## Eerste fysieke controle

Start Sandbox met één hero en één actieve Burrower. Plaats zelf een vrije voet. Laat de Burrower zijn gewone aanval doen, haal zijn voet eraf bij LIFT en plaats dezelfde voet bij PLACE op de verlichte hex met de witte facing. Controleer dat combat daarna verdergaat. Dit is de eerste fysieke controle; hosttests bewijzen geen bordherkenning, ledkleur, geluid, Wi-Fi-latency of spelbalans.

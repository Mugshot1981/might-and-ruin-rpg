# Brakk Test Lab01

Goedgekeurd op 13 december 2026: een flexibele Brakk-proef met Skill Practice
als standaard, een passieve Raider op 200 HP, Breach op plek 2 en één veilige
Python-installer. Dit vervangt de oude vaste proefopstelling en de beperking
waarbij de skillbalk een eerder level bleef onthouden.

## Voor Start

| Instelling | Keuzes en standaard |
| --- | --- |
| Mode | **Skill Practice**; daarnaast Combat met de bestaande actieve AI |
| Brakk level | 1, 2 of 3; standaard 1 |
| Weapon | Starting: 20 WD; upgrade: 22 WD |
| Raider HP | 40, 100 of **200**; Practice start op 200, omschakelen naar Combat stelt 40 voor |
| Skill slots | Standaard **Weapon Strike, Breach, Faultline**, gevolgd door drie lege posities |

Selecteer **level 2 of 3 om Breach te gebruiken**. Level 1 heeft Weapon Strike en
Faultline. Level 2 voegt Breach toe; level 3 ook Full Weight. Hero Health blijft
80/84/88, Armor40 en Ward10. Raider damage20, Armor20 en Ward10 blijven gelijk.
De 200 HP is een oefenwaarde, geen nieuw balansbesluit.

Met de drie slotkeuzes stel je vóór Start de volgorde in. Een wijziging wisselt
twee skills om, zodat er geen dubbele skill ontstaat. De knopposities blijven
tijdens het spelen vast. Het serverprofiel bevestigt de gekozen volgorde.
Lang indrukken blijft uitleg tonen; er is geen sleepgebaar over de skillknoppen.

**Piece 01 en Piece 10 zijn stukpatronen, geen tegelnummers.** Zet Brakk en Raider
op twee vrije, geldige fysieke tegels met zekere facing. De herkende T-nummers
staan naast het stuknummer op de plaatsingskaarten. Er is geen vaste starttegel.
Onzekere herkenning blijft blokkeren; deze patch wijzigt geen kalibratie of marges.

## Practice en Combat

Practice gebruikt de gewone 2 AP, één offensieve actie per eigen activatie,
bestaande timingvensters, drie omlopen en cooldowns. Alleen de Raider-activatie
wordt overgeslagen: hij beweegt en valt niet aan. End Turn gaat door naar je
volgende activatie. Als je AP op is, begint die volgende activatie automatisch;
daarom kan er direct weer 2 AP staan, met een hoger rondenummer. Cooldowns tellen
mee met die echte beurtwisseling. De passieve Raider staat niet als NEXT in de
beurtlijn; hij blijft met 200 HP in de vijandkaart zichtbaar.

Combat gebruikt de bestaande initiatiefworp en AI. Verplaats en draai de Raider
alleen volgens de bordopdracht. HP kan ook hier op 100/200 worden gezet; dat maakt
het gevecht zwaarder en is geen indicatie van een gebalanceerde oefenstrijd.

Keuzes liggen vanaf Start vast. Inventory en Talents blijven het actieve
proefprofiel tonen. Nieuwe keuzes maak je via End Game en de plaatsingspagina.
De laatst gestarte keuzes blijven in RAM beschikbaar; er is geen NVS-opslag,
XP, loot of permanente karaktergroei toegevoegd.

## Breach en beschikbaarheid

Breach kost 1 AP, gaat 1–3 vrije rechte stappen en eindigt naast een vijand.
Tik USE en kies fysiek een witblauwe eindtegel en facing. Geen STRIKE-timingdruk.
Bij level 3 activeert minstens twee stappen Full Weight voor de aanval in dezelfde
activatie; de eerder afgesproken schadeberekening blijft gelijk.

De engine levert de werkelijke blokkadereden voor de skills: niet geleerd,
andere beurt, cooldown, AP, plaatsing/herstel, onzekere route, geen doel,
verkeerde facing of geen geldige Breach-eindtegel. Een tik op een niet beschikbare
skill geeft die uitleg zonder een actie af te boeken. Cooldown blijft normaal
met de cirkelwiper weergegeven; er is geen permanente afteltekst toegevoegd.

De levelwisselfout was reproduceerbaar: een level-1-knop bewaarde learned=false
bij herstart op een hoger level. De balk wordt nu ook op learned en volgorde
vernieuwd. Waarschuwingen verdwijnen zodra de relevante speltoestand of
routebeschikbaarheid verandert, ook zonder wijziging van de combat-revisie.

## Restart Test

Open **Menu → Restart Test**. Dit behoudt level, wapen, mode, Raider-HP en
skillvolgorde, geeft volle HP, 2 AP en herstelde cooldowns, wist de oude
schadegebeurtenissen en start vanaf de **actuele zeker herkende plaatsing**.
Je mag voor deze nieuwe proef beide stukken elders neerzetten. De gekozen
facing wordt opnieuw gemeten. Bij een opgetild, dubbel of onzeker herkend stuk
wacht de proef op correcte plaatsing.

De request vereist de huidige boot, sessiegeneratie en host. Een dubbele of oude
herstart wordt geweigerd. De combat-revisie is voor dit expliciete resetverzoek
niet nodig: herstelindicaties kunnen nog wijzigen terwijl beide stukken voor
de nieuwe start worden geplaatst. Normale spelacties behouden hun revisiecheck.

## Bron en installatie

RPG main `4bfea7aabc3694e2399a3e86511c843cc96d9ca2` met exact bekende lokale
Brakk Progression01 of Breach Audio01. De installer neemt de reeds goedgekeurde
Breach-audiokoppeling mee als die nog ontbreekt, inclusief de bestaande WAV-export
voor handmatige SD-upload. Exact bekende gedeeltelijke handmatige audio-edits
worden herkend. Onverwachte inhoud of extra broncode is een stopvoorwaarde.

Alle invoerbestanden worden vóór schrijven gecontroleerd. Backups staan buiten
de projectmap; bekende gedeeltelijke toepassing en opnieuw uitvoeren zijn veilig.
Geen dependencies, firmwarebuild/upload, echte SD/NVS-write, commit of push.
Na eigen Build/Upload en telefoonverversing:
`RPG | UI=BRAKK-LAB-01 | HEROES=1-4`.

De telefoon blijft het persoonlijke paneel; er komt geen digitale bordkaart.
Er zijn geen nieuwe media nodig als de eerdere SD-afbeeldingen, effecten en
breach1.wav al aanwezig zijn. Audio blijft op SD en de bestaande mixer/volumes
blijven beschikbaar. Hardware, CAN, geometrie, kalibratie, correcties,
herkenningsmarges, lage LED-uitvoerlaag en PlatformIO blijven ongewijzigd.
Algemene 1–4-hero-, legacy- en bossroutes blijven behouden; de nieuwe instellingen
horen uitsluitend bij de Brakk-testomgeving.

## Controles

Host C++11/Arduino-PI/Werror, echte HTTP-JSON en Node testen Practice/Combat,
AP/cooldowns, een echte treffer, profielgrenzen, slots zonder duplicaten,
levelwisseling zonder reload, blokkaderedenen en Restart vanuit alle 37 tegel-
posities. Onzekere plaatsing, verkeerde eigenaar en oude/dubbele requests worden
geweigerd. De gedeelde suite bewaakt ook herkenning, andere encounters en audio.

Browsercontroles meten echte DOM/CSS, geladen assets, 44px skill/keuzeknoppen,
scrollbare instellingen en het menu bij 844×390, 667×320 en 782×306. Het aanwezige
Chromium83 krijgt alleen in de test een replaceChildren-polyfill. Dit is geen
pixelbeoordeling van Android. Installerveiligheid wordt afzonderlijk gecontroleerd.
Er is geen native ESP32-build, firmware-upload of fysieke speltest uitgevoerd.

## Eén fysieke proef

Kies **Skill Practice, level 2, starting weapon, Raider 200 HP**. Zet Brakk op
T33 en Raider op T23, met een zekere facing. Start. Breach hoort op plek 2.
Tik USE, verplaats Brakk naar T19 en richt hem op T23. Controleer de verlichting,
whoosh en 1 AP over. Gebruik Faultline of Weapon Strike en bekijk de HP-afname.
Raider hoort geen tegenactie te doen; na een volledige eigen beurt krijg je
weer 2 AP. Gebruik End Turn om een cooldown verder te laten herstellen.

Zet daarna beide stukken op twee andere zeker herkende tegels en kies
Menu → Restart Test. De HP en cooldowns herstellen, de stukken blijven op hun
nieuwe plaats en level/weapon/mode/volgorde blijven behouden. Beoordeel of je
zonder paginaverversing begrijpt wat beschikbaar is en waarom iets blokkeert.

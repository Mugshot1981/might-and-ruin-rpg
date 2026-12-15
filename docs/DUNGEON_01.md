# Dungeon01 — Karpoort naar Sorteernis

Goedgekeurde proef boven de werkende Brakk Weapons01. RPG-repository
`Mugshot1981/might-and-ruin-rpg`, branch `main`, checkpoint
`4bfea7aabc3694e2399a3e86511c843cc96d9ca2` met de exact bekende lokale patches.
De fysieke bevestiging van Weapons01 geldt als uitgangspunt; Dungeon01 moet nog
op het echte bord worden gebouwd, geflasht en gespeeld.

## Starten en doorgaan

Kies **Dungeon Test · two rooms**, daarna één tot vier heroes. Eén telefoon kan
ze allemaal besturen. De ownerkeuzes gebruiken al geregistreerde spelers; deze
proef voegt geen nieuw multiplayer-aanmeldscherm toe. Start bouwt Karpoort op:
maak het bord leeg en plaats daarna elk aangegeven speelstuk volgens de leds.
De witte led op de bestemming geeft de vereiste facing aan. Heroes mogen bij
hun eerste plaatsing hun eigen facing kiezen. Extra/dubbele stukken blokkeren
de opbouw en worden rood aangegeven. Onzekere metingen accepteren niets.

Iedere hero start op level1 met Fighting Stick20WD, startkleding10Armor,
0Ward en drie gestapelde40HP-potions in één tasvak. Geen gratis boog in deze
modus. De bestaande Test Arena, Skill Practice en Combat blijven beschikbaar.

Verkennen kost2AP per hero; daarna volgen de Workers. Beurt wisselen gaat via
End Turn. Wachten/lezen kost geen wereldtijd. De kar en tafels blokkeren lopen
en zicht. Workers wisselen een werkronde en één routestap af. De 5%-opruimklus
wordt één keer bij binnenkomst in Karpoort bepaald; daarna twee routestappen,
drie werkrondes en de omgekeerde terugweg. Bezette stappen wachten.

Verborgen detectie: voorwaartse120°kegel tot3hexen, plus alle aangrenzende
flank-/rughexen. Bij ontdekking stopt de werkcyclus en geeft het bord een korte
ripple. Iedere hero krijgt een volledige reactieactivatie vóór oproepen.
Een openingsaanval gebruikt1AP en de offensieve actie van die reactie.
Iedere overlevende Worker roept tijdens zijn eerste combatactivatie één extra
Guardian op. Daarna blijft hij ter plaatse en doet alleen een zwakke
buuraanval. De oproep kan niet opnieuw worden gedaan.

Een Guardian komt bij de einddeur binnen, nadat lopende fysieke acties zijn
afgerond. Een bezette entree laat hem buiten wachten; combat blijft actief.
Plaats het gevraagde stuk volgens de leds. Hij handelt pas in de volgende
vijandronde, zonder aankomstaanval. Normale opdrachttekst: **Move [unitnaam]**.
Inventory en Talents blijven tijdens enemy-acties te bekijken. Uitrusting en
talenten wijzigen alleen tijdens vrije verkenning; een potion kost1AP op de
eigen vrije beurt en herstelt maximaal40HP.

Onderzoek de kar wanneer een actieve hero er OOC naast staat. Levende Workers
starten eerst het alarm: dan verschijnt nog geen loot. Onderzoek de kar na het
gevecht opnieuw voor één gezamenlijke Common Caravan Shortbow20WD, tweehandig,
bereik3. Een volle tas laat de claim beschikbaar; de boog wordt eenmaal gegeven.
Tafels leveren in deze patch geen aanvullende interactie of loot.

De groene uitgangshexen wijzen de verzamelplek aan. Alleen OOC, zonder oproep,
herstelactie of actief effect, kunnen alle levende heroes samen door. Daarna
moet het oude bord leeg en volgt de nieuwe fysieke opstelling. Kamerwissel geeft
geen genezing, potionvoorraad of gratis level: huidigeHP, gear, goud, XP,
talenten en hero-cooldownklokken blijven behouden. Down heroes blijven down en
hoeven niet opnieuw geplaatst te worden; alleen een volledig gevallen party
verliest. Geen revive-systeem toegevoegd.

De tweede deur sluit de tweekamerproef expliciet af en toont het werkelijk
opgeraapte goud. Er wordt geen derde kamer verzonnen. Menu → New Test start
opnieuw in Karpoort, op level1 met een verse set en drie potions per hero.
Voortgang is tijdelijk in RAM, zoals de bestaande proef. Geen duurzame save of
volledig dungeon-verlies-/expeditiesysteem toegevoegd.

## Aantallen en voorlopige waarden

| Heroes | Karpoort Workers | Sorteernis Workers | Sorteernis Guardians bij start | Max Guardians na oproepen |
|---|---:|---:|---:|---:|
| 1 | 1 | 1 | 1 | 2 |
| 2 | 1 | 1 | 2 | 3 |
| 3 | 2 | 2 | 2 | 4 |
| 4 | 3 | 2 | 3 | 5 |

Karpoort begint zonder Guardians; elke overlevende Worker kan daar eveneens
één Guardian oproepen. Worker:20HP,0Armor,0Ward,5WD. Guardian:60HP,25Armor,
0Ward,15WD. Shield Bash markeert maximaal drie voorste aangrenzende begaanbare
hexen; hij raakt bij de volgende eigen activatie op de oorspronkelijke
standplaats/facing.30raw fysieke schade, daarna een vrije zekere éénhex-duw,
met behoud van de facing van de hero. Geblokkeerd: geen duw/botsingsschade.
Onzeker: wachten vóór de treffer. Cooldown3eigen activaties, ook na een misser.
Een verplaatste/gedraaide Guardian schuift de oude markering niet mee.

Tijdelijke testbeloning: bestaande8XP per enemy naar het karakter dat de kill
krijgt, bestaande24XP/level-curve. Geen nieuwe definitieve dungeonbalans of
verdeling van party-XP besloten. Level verhoogt maxHP4; huidigeHP blijft staan.
Ieder verslagen enemy laat1gold achter op zijn echte doodshex. De bestaande
Raider-testloot wordt hergebruikt: Junk50%,Common10%,Uncommon5%,Rare1,5%,
geen item33,5%; bestaande18items. Kleuren blijven grijs/wit/lichtgroen/blauw.
Dit is een tijdelijke dungeonpool, zonder nieuwe tafel-/bossloot of winkel.
Loop op een groene loothex om op te rapen; een volle tas laat items liggen.

## Fysieke voeten en kaart

| Rol | Tijdelijke unieke patrooncodes |
|---|---|
| Brakk / Veyra / Nim / Orren | 01 / 03 / 02 / 04 |
| Worker1 / Worker2 / Worker3 | 10 / 06 / 07 |
| Guardian1 / 2 / 3 / 4 / 5 | 05 / 08 / 09 / 11 / 12 |

Dit zijn reeds bestaande herkenningsprofielen, geen nieuwe kalibraties of
nieuwe karakter-/monsterillustraties. W/G-fallbacks gebruiken de echte naam.
Bordgeometrie, CAN, bedrading, kalibratie en NVS blijven behouden.

Karpoort heeft19vloerhexen, kar op ontwerplabel10/11, starts17/18/19/13,
Workers05/06/07, deur03 en verzamelhexen03/07/12/16. Bij één Worker wordt de
middelste route gebruikt; bij twee de buitenste routes. Sorteernis heeft
23vloerhexen, tafels06/08/11/13, starts20/21/22/23, Workers05/09, Guardians
07/02/03, deur02 en verzamelhexen01–04. Ontwerplabels zijn geen fysiekeT-ID's.
De software gebruikt de bestaande fysieke coördinaten; de telefoon toont geen
digitale dungeonkaart. Mapping: ontwerpas(q,r) → bord(x=q,y=q+2r).

## Bestanden en controles

`dungeon_definition` bezit kamerdata en zicht; `DungeonRun` de opbouw,
werkcyclus, kar, drops, versterkingswachtrij en OOC-overgang. De gedeelde
CombatEngine beheert AP/HP, legale fysieke bewegingen, reacties en vijandgedrag.
De geometrische lijnberekening wordt gedeeld met de bestaande boog. Geen
gekopieerde combat-engine, extra skill-ID's of gewijzigde timingformules.

`python3 tools/check_host.py` controleert actuele geometrie, engine, API en UI,
inclusief de bestaande arena/boss/algemene paden. De tweekamertest loopt via de
echte telefoon-API met gesimuleerde sensorinput, echte timingtreffers, AI,
versterkingen, lootclaim en fysieke kamerwissel. Gerichte randtests isoleren
onder meer volledige reacties voor1–4heroes, volle tas, bezette entree,
uitgestelde plaatsing tijdens beweging, dubbele/onverwachte stukken, downcarry,
Guardian-duw en onzekere bestemming. Dat is geen firmware- of fysieke bordtest.

De aflevernotitie vermeldt de daadwerkelijk uitgevoerde host-, browser-,
sanitizer- en installertests. De patch voert zelf geen dependency-installatie,
ESP32-build/flash, SD/NVS-write, commit of push uit. De bestaande SD-assets zijn
voldoende; er zijn geen nieuwe media om te kopiëren.

**Eerste fysieke controle:** kies1hero en Dungeon Test; plaats volgens de leds,
onderzoek de kar, laat de Worker één Guardian oproepen en speel het gevecht uit.
Haal de boog, verzamel bij de deur en ga naar Sorteernis. Controleer dat HP,
resterende potions en tasinhoud vóór en na de kamerwissel gelijk zijn. Meld de
opstartregel en de eerste afwijking; daarna pas verder testen met meer heroes.

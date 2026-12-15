# Brakk Progression 01

Goedgekeurde proefuitbreiding, 13 december 2026. Bron: RPG main
`4bfea7aabc3694e2399a3e86511c843cc96d9ca2` met de bekende lokale Brakk UI01
én de reparatie van de beurtportretten. Dit document vervangt voor deze proef
het eerdere uitstel van Breach, Full Weight, Inventory en Talents.

## Eén resultaat, drie onderdelen

1. Breach: fysieke, door herkenning bevestigde verplaatsing.
2. Full Weight: de aanval na een voldoende lange Breach versterken.
3. Voorbereide levelprofielen en de eerste wapenkeuze via de persoonlijke UI.

De plaatsingspagina laat level en wapen kiezen. De keuze wordt bij Start op het
bord gevalideerd en voor het hele gevecht vastgezet. Inventory en Talents tonen
het gekozen profiel tijdens het spelen. Bij level 2 is het testpunt al in Breach
geïnvesteerd; bij level 3 is ook Full Weight geleerd. Er is geen XP-toekenning,
lootdrop of opslag van karaktervoortgang in deze proef. Voor een andere keuze:
beëindig de proef via het bestaande Menu, kies een profiel en start opnieuw.

## Tijdelijke proefwaarden

| Profiel | Max Health | Weapon Damage | Armor | Ward | Geleerd |
| --- | ---: | ---: | ---: | ---: | --- |
| Level 1 | 80 | 20 | 40 | 10 | Weapon Strike, Faultline |
| Level 2 | 84 | 20 | 40 | 10 | + Breach |
| Level 3 | 88 | 20 | 40 | 10 | + Full Weight |

Het eerste verbeterde wapen geeft **22 Weapon Damage** in elk profiel; alle
andere waarden blijven gelijk. Iedere start geeft volle HP en herstelde skills.
Breach blijft op de derde van zes vaste skillposities staan; bij level 1 is die
positie geblokkeerd en toont zij LEVEL 2. Bestaande timingvensters, de limiet van
drie omlopen en de achteraanvalbonus blijven gelden. Geen energie/mana.

## Breach

- 1 AP, maximaal drie rechte stappen in één van de zes richtingen. De route
  moet vrij zijn; je eindigt naast een levende vijand. Geen eigen schade en
  geen offensieve actie. Geen sprong over een unit of buiten de kamervloer.
- Eén tik op USE toont de geldige eindtegels witblauw. Til Brakk op, plaats hem
  op één daarvan en kies fysiek zijn facing. Een extra bevestiging is niet nodig.
- Het bord bevestigt de nieuwe positie, facing, AP en cooldown uitsluitend na
  zekere herkenning van de unit en alle routevelden. Onzekere, dubbele of
  ontbrekende metingen kosten geen AP en geven geen Full Weight.
- Na optillen terug naar de oorspronkelijke tegel **en facing** annuleert.
  Een ongeldige bestemming vraagt herstel naar diezelfde uitgangspositie.
  Een andere facing op de begintegel geeft geen gratis draai.
- Pas bij voltooiing: 1 AP afboeken en cooldown vastleggen. Bij gebruik in eigen
  beurt N is Breach weer beschikbaar in N+3: niet in N+1 of N+2.
- Witblauwe routeflits, uitlopende landingsgolf en het bestaande zware
  Faultline-SD-geluid. Daarna keert de gewone bordtoestand terug.
- Gewone gevolgen van het betreden van de eindtegel gebruiken `skillEntry`,
  hetzelfde als bestaande gewone beweging. De huidige Brakk-kamer bevat geen
  vuur/valvelden; een onderbrekende val halverwege een toekomstige route blijft
  buiten deze proef. Geen nieuwe hazard-, engagement- of withdrawalregels.

De tijdelijke Breach-afbeelding hergebruikt de bestaande `push-01.webp` op SD.
Er zijn geen nieuwe media nodig en er worden geen afbeeldingen ingebakken.

## Full Weight

Na een voltooide Breach van minstens twee stappen in het level-3-profiel:
**+20% ruwe schade voor de Physical-aanval in dezelfde beurt**. De UI noemt
Full Weight zolang die bonus beschikbaar is. Eén stap activeert de bonus niet.
Hij geldt voor alle vijandelijke primaire doelen van Weapon Strike of Faultline;
bondgenoten blijven veilig. Hij vervalt na de aanval of bij einde van de beurt,
stapelt niet, en kost geen extra AP. Een afgebroken timingpoging verbruikt hem
niet zolang er nog geen aanval is uitgevoerd.

Alle factoren worden vóór één afronding gecombineerd:

`Weapon Damage × uitvoering × Full Weight × achteraanval × 100/(100+Armor)`

Weapon Strike gebruikt bij een achteraanval ×1,20; Faultline niet. Full Weight
gebruikt ×1,20. De bestaande uitvoering blijft continu van ×0,50 tot ×1,50;
exact normaal groen is ×1,00. Rond één keer op het einde af, halve waarden omhoog.

| Exact groen tegen Armor 20 | WD 20 | WD 22 |
| --- | ---: | ---: |
| Gewone treffer van voren | 17 | 18 |
| Full Weight van voren | 20 | 22 |
| Full Weight + Weapon Strike van achteren | 24 | 26 |

Bij timing tussen twee ankerpunten kan een ander schadegetal terecht zijn.
De telefoon toont de werkelijke toegebrachte schade, begrensd door resterende HP.

## UI en gedeelde spelbasis

De goedgekeurde linker hero-kaart, NOW/NEXT-portretten, kleinere vijandkaart,
grote schadecijfers en zes skillposities blijven behouden. Inventory toont de
twee proefwapens en markeert het uitgeruste wapen. Talents toont startskills,
Breach en Full Weight met hun vereisten. Tijdens timing, Breach, herstel of een
aangekondigde vijandactie keert het scherm naar Combat terug en worden de
andere tabs tijdelijk geblokkeerd. Lokale inzage voert geen spelactie uit.

Stats blijven in `combat_profile.cpp`; Brakk-regels in `brakk_rules.cpp` en
`brakk_skills.cpp`. CombatEngine blijft autoriteit voor positie, AP en HP.
Quick setup en de Raider zijn proefspecifiek; de gedeelde sessie, 1–4 heroes,
legacy-/bossroutes, audio/mixer/volume en SD-beheer blijven behouden.
Geen wijzigingen aan CAN, bedrading, kalibratie/NVS, correcties, geometrie,
herkenningsmarges, de lage LED-uitvoerlaag of PlatformIO.

## Softwarecontroles en grenzen

De hostcontroles compileren met C++11, waarschuwingen als fouten en de Arduino
PI-macro. Gerichte regels-/engine-/HTTP-tests controleren zes profielcombinaties,
alle bordorigins, routeafstand en richting, eigen AP/cooldown, zekere facing,
annuleren/herstel, dubbele en onbevoegde verzoeken, ontbrekende metingen,
Full Weight per doel en eenmaal afronden. Node-tests gebruiken echte JSON uit
de API voor selectie, tabs, timing, eigen HP, skillblokkades en gedeelde UI.
De bestaande suites bewaken ook calibratie, andere encounters en audio.

Browsercontroles meten echte DOM/CSS, geladen assets, knopmaten en positie op
844×390, 667×320 en 782×306. Het aanwezige Chromium83 gebruikt alleen in de
proefomgeving een replaceChildren-polyfill; die staat niet in de gamecode.
Dit is geen pixelbeoordeling van Android en geen meting van bordlatentie.

De installer wordt afzonderlijk getest op vooraf controleren, onbekende bron,
externe backups, opnieuw uitvoeren, gedeeltelijke toepassing, symlinks,
rollback en gelijktijdige wijzigingen. Geen dependencies-installatie,
ESP32-build, firmware-upload, NVS-/echte SD-write, commit of push uitgevoerd.

## Eén fysieke vergelijking

Gebruik alleen Brakk **01 op T33** en Raider **10 op T23**. Raider kijkt naar
T19. Open de plaatsingspagina horizontaal en kies **Level 3, WD 20**. Start;
gebruik voor deze vaste vergelijking een start waarin **Brakk als eerste** in
de beurtlijn staat. Krijgt de Raider initiatief, beëindig en herstart zonder
stukken te verplaatsen. De bestaande initiatiefworp blijft behouden.

Tik Breach/USE, verplaats Brakk rechtstreeks naar **T19** (route via T26) en
richt hem op T23. Controleer witblauwe eindtegels, landingslicht/geluid,
precies 1 AP over en de melding Full Weight. Gebruik vervolgens Weapon Strike
of Faultline met de bestaande timing. Bekijk werkelijk schadegetal en HP.
Beëindig de proef en herhaal dezelfde opening met **WD 22**; vergelijk ook
Inventory en Talents. Laat bij één herhaling de drie timingomlopen verstrijken:
de zwakste uitvoering met Full Weight geeft van voren **10 versus 11 schade**,
zodat een reproduceerbare vergelijking mogelijk is zonder exact groen te raken.

Beoordeel vooral: begrijp je de Breach-keuze zonder kaart, voelt de landing
krachtig, herken je Full Weight en blijft je aandacht bij het bord? De fysieke
leesbaarheid, sfeer en eerlijkheid van de timing moeten hier blijken.

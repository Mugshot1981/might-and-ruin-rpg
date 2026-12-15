# Brakk Weapons01 — boog, stapelbare potions en testloot

Goedgekeurd door Joas op 14 december 2026. Installeer uitsluitend boven de bekende,
werkende Loot01. RPG-repository `Mugshot1981/might-and-ruin-rpg`, branch `main`,
checkpoint `4bfea7aabc3694e2399a3e86511c843cc96d9ca2` met de bekende lokale patches.
De dungeon/Karpoort en Guardian-regels worden hiermee nog niet gebouwd.

## Werkende bediening

De bestaande basisaanval (skill-ID1) volgt het uitgeruste wapen. Fighting Stick
en andere bestaande melee-wapens behouden hun oude gevechtswerking en timing.
Het icoon toont het echte wapen. De canonical zes opgeslagen skillposities,
Breach-unlock, Faultline, talenten en voorbereide testprofielen blijven behouden.

Caravan Shortbow is Common (wit), tweehandig, 20 Weapon Damage en bereik3 in een
waaier voor de hero. Tussenliggende hexen moeten zeker, begaanbaar en vrij zijn.
Bij een lijn langs een hexrand moeten beide aangrenzende hexen vrij zijn.
Een gevuld offhand-slot blokkeert equip; er wordt niets automatisch verplaatst.

1. Tik de boog. Geldige doelen lichten op. Een tweede tik annuleert vóór selecteren.
2. Til één geldig enemy-speelstuk op en zet het op dezelfde hex met dezelfde facing
   terug. Een verkeerd, dubbel of verplaatst stuk wordt niet als doel geaccepteerd.
3. Licht loopt terug van het doel naar de schutter: 260ms per afstandsstap.
4. De ring van de schutter gaat één keer rood → groen → rood in2400ms. Tik SHOOT.
   Het critvenster blijft ±90ms rond het midden met dezelfde1,5× schade. De zwakke
   trefzone is breder dan bij melee. Geen druk in de passage: MISS,0schade,1AP en
   de offensieve actie verbruikt. Een tijdige druk houdt750ms transportmarge.

Onzekere metingen stoppen het richten/timen zonder schade of AP-verbruik. Een
nieuw schot vraagt opnieuw een bevestigd doel. Een foutieve/vertraagde timestamp
herstart de lopende passage niet. Geen pijlenvoorraad of nieuw skillslot.

Healing Potion herstelt40HP tot het actuele maximum. Drink kost1AP op een vrije
actieve eigen beurt, verbruikt één potion en verandert de offensieve actievlag of
cooldowns niet. Volle HP, verkeerde eigenaar, oude verzoeken en actieve fysieke
opdrachten weigeren de actie. De tas blijft tijdens enemy-acties leesbaar.

Potions stapelen in één van de10tasvakken. Het aantal staat op het vak. Sleep de
hele stapel; twee gelijke stapels worden samengevoegd (max65535). Geen splitsknop.
Weggooien blijft buiten gevechten, vraagt bevestiging en verwijdert de hele stapel.
Kleding/wapens wisselen blijft uitsluitend buiten gevechten.

## Tijdelijke testkit en loot

De eerste earned Minion Run krijgt een boog en drie potions in twee tasvakken;
de Fighting Stick blijft uitgerust. Gewone encounter-herstart en volgende golven
behouden de resterende voorraad. Alleen New Test reset voortgang/uitrusting en
vult de kit opnieuw. Een bordherstart wist de bestaande RAM-voortgang. Geen
per-wave/per-room refill, potiondrops, dungeon-cart-loot, winkel of durable save.

Iedere werkelijke Raider-life geeft nog steeds1gold en maximaal één extra item:

| Uitkomst | Kans per Raider |
| --- | ---: |
| Junk, grijs | 50% |
| Common, wit | 10% |
| Uncommon, lichtgroen | 5% |
| Rare, blauw | 1,5% |
| Geen item | 33,5% |

Deze kansen vervangen Loot01. Het bestaande18-item-aanbod en onafhankelijke
loot-RNG blijven gelden. Boog en potion horen uitsluitend bij de testkit en komen
niet in de Raider-pool. Volle tas: gold oppakken, items op de hex laten liggen.
Startkleding blijft10Armor/0Ward; Ward volgt de bestaande gedragen lootitems.

De normale fysieke enemy-opdracht luidt alleen **Move [werkelijke unitnaam]**,
ook bij draaien. Geen tegelnummer, windroos of extra optiltekst. De bestaande
bewegende gloed, bestemming en facingfeedback blijven de fysieke instructie.
Herstel-, verwijder- en verbindingsfouten houden voorrang.

## Installatie

Voer het downloadbare Python-script uit vanuit de RPG-projectmap. Het controleert
alle bekende bronbestanden vóór schrijven, weigert onbekende inhoud, bewaart
reservekopieën buiten het project en herkent reeds toegepaste bestanden. Geen
dependencies, build, flash, echte SD/NVS-write, commit of push door het script.

Doe daarna zelf Build/Upload. Kopieer alleen `caravan-shortbow-01.webp` en
`healing-potion-01.webp` uit de SD-zip naar de bestaande `/rpg/images/` op SD.
Behoud alle bestaande afbeeldingen en audio. Ververs de telefoon.

Verwachte opstartregel: `RPG | UI=BRAKK-WEAPONS-01 | HEROES=1-4`.
`/api/state` meldt milestone `brakk-weapons-01`; equipment-JSON versie3 voegt
hoeveelheden en wapen/potionmetadata toe. De telefoon accepteert ook de oudere
versie1/2 voor de bestaande afgebakende fixtures. Afbeeldingen blijven SD-only.

## Controles en grens

De hosttests gebruiken echte productie-engine/HTTP/feedback met gesimuleerde
sensoren. De nieuwe tests controleren stapelbehoud, potion/HP/AP/eigenaarschap,
herstartvoorraad, boogbereik/facing/LOS, fysieke selectie, verkeerde/dubbele
stukken, onzekerheid, timinggrenzen, late/dubbele druk en éénmalige timeout.
Bestaande melee, talenten, generieke1–4heroes, boss, loot, audio en bordtests
blijven onderdeel van `python3 tools/check_host.py`.

Node gebruikt werkelijke API-snapshots. Native Chromium controleert op844×390 en
667×320 de bestaande anatomische inventory,44px bedienvlakken, assets, drag,
potionknop en boogbediening via de productie-API. Dit is geen ESP32-build,
Android-test of fysieke bordtest; gevoel en zichtbaarheid van de boogtiming moeten
op het echte bord worden beoordeeld. De installer krijgt afzonderlijke tests
voor preflight, herhaling, gedeeltelijke toepassing, backup en herstel.

De native testbrowser gebruikt uitsluitend in de testtransportlaag twee
compatibiliteitscorrecties voor zijn oudere engine (replaceChildren en expliciete
CSS-randen in plaats van inset). Productiecode, assetbytes en API blijven echt;
dit verandert de grens met een Android- en fysieke bordtest niet. Alle20
installergevallen en gerichte Address/UndefinedBehaviorSanitizer-controles
slagen; een leakcheck onder de executor-tracer is niet mogelijk.

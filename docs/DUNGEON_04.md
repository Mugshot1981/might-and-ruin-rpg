# Dungeon04 — Sorting Alcove, voedsel en Dawnweaver

Dit is een speeltestpatch boven de exact geleverde Dungeon03, met veilige installatie vanaf de bekende Dungeon01/02/03-bronnen op RPG `main` commit `42c5ad2b31068d8730cecaad2ec9941d3d331658`. De installer bevat de ontbrekende eerdere stappen wanneer die nog niet zijn toegepast. Nieuwe waarden hieronder zijn voorlopige speeltestwaarden binnen de afgesproken opdracht.

## Installeren

Download `might_and_ruin_rpg_dungeon_04.py` naar Downloads. Voer vanuit de hoofdmap van **might-and-ruin-rpg** uit:

```bash
python3 "$HOME/Downloads/might_and_ruin_rpg_dungeon_04.py"
```

De installer controleert alle bekende bronbestanden vóór schrijven, weigert afwijkende inhoud/branch/repository/commit en bewaart een reservekopie buiten de projectmap. Veilig opnieuw uitvoeren is mogelijk. Onverwachte aanvullende bronbestanden worden geweigerd. Lokale `.vscode`-instellingen worden niet meegenomen.

Voeg daarna `rpg/` uit `might_and_ruin_rpg_dungeon_04_sd.zip` samen met de bestaande SD-map. Dit pakket bevat 25 mediabestanden: 18 Dungeon03-WAVs, 4 monsterportretten en 3 hergebruikte castericonen. Andere bestaande RPG-assets blijven nodig. Doe zelf Build/Upload en ververs de telefoon volledig. De opstartregel wordt:

```text
RPG | UI=DUNGEON-04 | HEROES=1-4
```

Kies **Dungeon Test · two rooms**, bijvoorbeeld **2 heroes**, beide bij **Player 1**. Wissel via de heronamen of portretten. HP, tas, talenten, cooldowns en skillvolgorde zijn per hero; voedsel en goud zijn gedeeld. Een nieuwe test wist de voortgang van die test.

## Eerste talentkeuze

Een normale progressiehero begint met zijn wapenaanval. Faultline is voortaan een gekocht talent. Na de eerste werkelijk toegebrachte vijandelijke schade krijgt die hero eenmalig één gratis talentpunt. Dit geeft zelf geen XP, level of genezing; normale kill-XP blijft gelden. Het punt komt niet opnieuw bij een kamerwissel of encounterherstart. New Test begint opnieuw.

Deze eerste keuze mag ook tijdens combat worden besteed zodra geen beweging of skill meer afgewikkeld wordt. Daarna kunnen gewone levelpunten tussen gevechten worden besteed. De archetypekeuze in Talents is een weergave: iedere hero kan Warrior en Dawnweaver combineren.

Dit geldt voor Dungeon en de bestaande Grind-progressietest. De vaste Level Test/Practice-builds behouden hun oude vaardigheden als vergelijkingsmateriaal. Je kunt daar niet de nieuwe Dawnweaver-progressie testen.

**Eerste controle op het bord:** begin met twee heroes op Player 1. Controleer dat ieder alleen een wapenaanval heeft, dat zijn eerste treffer één punt oplevert terwijl hij level 1 blijft, en dat de gekozen skill uitsluitend in zijn eigen bar verschijnt.

## Kamer 2 — Sorting Alcove

De bestaande 23 vloerhexen en vier geblokkeerde tafelhexen zijn behouden. Er zijn geen nieuwe magneetcodes of kalibraties nodig.

| Heroes | Guardians aanwezig | Workers na ontdekking |
|---|---:|---:|
| 1 | 1 | 1 |
| 2 | 2 | 1 |
| 3 | 2 | 2 |
| 4 | 3 | 2 |

De kamertekst verschijnt eerst als groot venster. Na CONTINUE kan de bestaande zichtdetectie combat starten. Alle heroes krijgen hun reactie; er is geen aftellende klok. De Workers komen via de bestaande uitgang binnen. Het scherm noemt het **nummer van de voet** en zijn actuele rol. Deze Workers voeren voedsel af en roepen geen extra Guardians op.

Op tafel A liggen drie voedselonderdelen. Workers lopen er fysiek naartoe en laden maximaal één onderdeel per eigen beurt. Zolang er voedsel op tafel ligt, blijven ze laden; daarna gaan ze met hun lading naar de uitgang. Een afgesloten route kan hen tot aanvallen dwingen. Ontsnapt voedsel is weg voor die poging. Een gedode drager laat zijn voedsel op de tegel achter. Verwijder zijn voet en stap op de groene tegel om het voedsel veilig te stellen. Ontsnappen geeft geen XP, goud of gewone corpse-loot.

Guardians houden hun bestaande gewone aanval en aangekondigde Shield Bash. Bash behoudt zijn cooldown, schade, duw en witte bestemmings-/facingled. Een effect van Dazzling Light verlaagt de schade, niet de duw.

## Tafels en touwpuzzel

Na combat verschijnt naast een tafel **SEARCH THE TABLE**. Iedere zoekactie kost 1 AP, kan eenmaal en werkt alleen buiten combat.

- Voedseltafel: je stelt het overgebleven voedsel veilig.
- Materiaaltafel: de groep krijgt een touw en het diagram van de hijsinrichting.

Het touw is een gedeeld hulpmiddel voor deze kamer, geen kledingstuk of persoonlijk tasvak. Een hangende voorraadmand bevat nog twee voedselonderdelen. De aanwijzing beschrijft de route: **blauwe hoge ring → amberkleurige lage haak → bleke windas**. De drie plekken lichten op. Je loopt fysiek naar een plek en bevestigt de betreffende handeling. Iedere poging kost 1 AP en kan uitsluitend buiten combat.

Een verkeerde volgorde maakt de constructie los. Je behoudt het touw en kunt opnieuw beginnen; er gaat geen voedsel verloren. Een juiste voltooiing verbruikt het touw en geeft eenmaal twee voedselonderdelen. Eén hero kan alles uitvoeren. De deur blijft één fysieke deurhex met de bestaande Yes/No-vraag. Je kunt vertrekken met onveiliggestelde voorraad; het venster waarschuwt daarvoor.

Interne schetslabels voor ontwikkeling: voedseltafel 6/11, materiaaltafel 8/13, ring 4, haak 1, windas 12. Dit zijn geen fysieke T-tegel-ID's en worden niet aan de spelers getoond.

De eerste twee kamers bevatten samen maximaal **6 voedselonderdelen**: kar 1, tafel 3 en mand 2. Het doel voor de volledige eerste dungeon blijft 10; verdere kamers worden hier niet toegevoegd. Veiliggesteld voedsel blijft bij een kamerwissel behouden en heeft geen tasvak nodig. Dezelfde korte centrale lootmelding toont ontvangen voedsel. Kamerinformatie, aanwijzingen en afloop staan boven de UI.

## Dawnweaver tot level 6

Iedere actieve spreuk kost één talentpunt en 1 AP. Op level 6 kun je zes punten verdiend hebben: het eerste gratis punt plus vijf levelpunten. Je krijgt de drie spreuken niet automatisch. Naast de drie roots zijn er zes upgrades, zodat je keuzes blijft maken. Alle cooldowns tellen **eigen hero-beurten**.

| Root | Normaal op groen | Crit | Bereik | Cooldown |
|---|---|---|---|---|
| Sunlance | 14 magische kracht | 21 kracht | 3 hexen voorwaartse waaier, vrij zicht | 1 beurt |
| Mending Light | 8 HP | 12 HP | 3 hexen, vrij zicht, ook jezelf | 3 beurten |
| Dazzling Light | 20% minder vijandelijke schade | 25% minder | 3 hexen, vrij zicht | 3 beurten |

Sunlance gebruikt **Ward**, geen Armor, en krijgt geen rugbonus. Het kan de bestaande Fracture-markering gebruiken. Eén offensieve actie per beurt blijft gelden; ook Dazzling Light telt daarvoor. Healing kan daarnaast met een overgebleven AP worden gebruikt.

Mending Light werkt alleen in combat, geneest hoogstens tot de bestaande maximale HP en kan geen gevallen hero doen herleven. Zo levert buiten combat beurtjes overslaan geen gratis volle HP op. Potions behouden hun bestaande werking.

Dazzling Light werkt gedurende de volgende twee beurten van het doel. Eén doel per caster; een nieuwe markering vervangt zijn oude. Meerdere casters stapelen de percentages niet: alleen de sterkste aanwezige vermindering geldt. Gewone aanvallen én aanvallende skills worden verzwakt. Bij 20% wordt een berekende treffer van 5 schade teruggebracht tot 4; een treffer van 15 wordt 12. Slechte timing geeft 10–15%, geen blinde miss-kans.

| Upgrade | Vereist | Effect voor één extra punt |
|---|---|---|
| Focused Light | Sunlance | Kracht 17, kritieke kracht 26 vóór Ward |
| Steady Beam | Sunlance | Slechte timing behoudt minstens 75% kracht; niet drukken mist nog steeds |
| Warmth | Mending Light | 10 HP op groen, 15 HP bij crit; cooldown blijft 3 |
| Gentle Reach | Mending Light | Bereik 4, vrij zicht blijft nodig |
| Deep Glare | Dazzling Light | 25% op groen, 30% bij crit; slechte timing 15–20% |
| Lasting Glare | Dazzling Light | Drie vijandelijke beurten in plaats van twee |

Voorbeeld met zes punten: Sunlance → Mending Light → Dazzling Light → Focused Light → Warmth → Deep Glare. Je kunt punten in plaats daarvan aan Warrior besteden. Voor Faultline-upgrades moet je in normale progressie eerst Faultline zelf kopen. Breach blijft een afzonderlijke keuze.

## Bediening, verlichting en timing

Tik de spreuk aan. De geldige doelen lichten op binnen de kamer. Til het doel op en zet het op dezelfde plek terug. Voor healing kan dat ook je eigen hero zijn. Andere verkeerde verplaatsingen blijven herstel vragen; onzekere metingen geven geen schade of AP-uitgave.

Licht loopt in 120 ms per hex naar het gekozen doel. Daarna pulseert zijn ring één keer in 2400 ms van rood via groen en terug. Druk **CAST**, **MEND** of **DAZZLE** op het juiste moment. Het maximum ligt na 1200 ms. De felgroene critkern is 120 ms breed; het bredere goede venster is 300 ms breed. Oranje en rood geven een zwakker resultaat. De kleur en berekening gebruiken dezelfde klok.

Helemaal niet drukken geeft geen effect, maar gebruikt wel de AP en cooldown. Er volgt geen tweede passage. De bestaande 750 ms transportmarge blijft voor een werkelijk op tijd geregistreerde druk gelden. Een onderbroken meting vraagt eerst herstel. Normale skillinspectie, lang indrukken en cooldownmaskers blijven bestaan.

De castericonen hergebruiken voorlopig de bestaande Breath-, Healing Stream- en Push-art vanaf SD. Voorbereidings-/crittonen gebruiken de bestaande magische cues. Nieuwe opnames voor kamer 2 zijn niet aangeleverd: de nieuwe introductie en puzzel gebruiken tekstvensters. Kamer 1 behoudt de vier gesproken teksten, Assault 6 en insectaanvallen uit Dungeon03.

## Verder testen

Met **Grind / earned progression** kun je door bestaande golven van drie vijanden tot level 6 spelen. Een voltooide golf geeft het bestaande level en rust met volle HP. De eerste gratis keuze blijft éénmalig. De dungeon houdt zijn normale XP en geneest niet gratis bij een kamerwissel. XP volgt nog het bestaande killing-blow-beleid; er is geen nieuwe gedeelde XP-regel toegevoegd.

Inventory en Talents blijven tijdens vijandelijke acties te bekijken. Kleding wisselen tijdens combat blijft geblokkeerd. Iedere hero heeft eigen HP, potions, tas, skillvolgorde en talenten. Je mag een andere eigen hero bekijken zonder buiten diens beurt te casten.

## Controlegrenzen

De levering bevat host-/API-/Node-tests, echte QtChromium-weergaven op 844×390 en 667×320, gerichte ASan/UBSan-controles en installatietests met preflight, rollback en veilige herhaling. De twee kamers en een level-6-Dawnweaver zijn met geldige software-acties doorlopen. Tests die scèneposities rechtstreeks vastleggen zijn afzonderlijke unitfixtures; de HTTP-acceptatie voert het lopen, plaatsen en timen via de werkelijke regels uit.

Dit is **geen ESP32-build, flash, echte telefoon- of fysieke bordtest**. Timinggevoel, kleur op de echte leds, Wi-Fi-gedrag, audiobalans en de uiteindelijke gevechtsbalans moeten op het bord worden beoordeeld. De eerder eenmaal gemelde disconnect is niet als opgelost aangemerkt. Hardware, CAN, NVS-kalibratie, herkenning, geometrie en lage led-/audio-uitvoer zijn behouden. De installer voert geen dependencies, Git-commit/push, build/flash of fysieke SD-write uit.

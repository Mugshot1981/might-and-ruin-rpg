# Sandbox01

Datum: 16 december 2026. Bron: RPG `main` op `42c5ad2b31068d8730cecaad2ec9941d3d331658`, plus de lokaal geleverde StateStream01/NarrationSkip01-keten. Deze lokale uitbreidingen zijn niet als reeds gecommit of geflasht beschouwd.

## Resultaat

De gewone startpagina heeft twee keuzes: **Dungeon Test** en **Sandbox**. De oude Waves/Minion Run, Skill Practice en losse Boss/Brakk-opstellingen staan niet meer in de bediening. Hun bestaande API-adapters en regressietests blijven intern bewaard: het verwijderen van die gedeelde code zou bestaande monster-AI en regressiedekking raken.

Sandbox gebruikt het hele fysieke bord met 37 hexen, één tot vier heroes en één of meer gekozen monsters. De bestaande enginecapaciteit is twaalf units: bij één hero maximaal elf dummies; bij vier heroes maximaal acht. De huidige centrale monsterlijst bevat Goblin Warrior, Solar Arcanist, Raider, Raider Minion, Worker en Guardian. Burrower en Acidweaver hebben alleen afbeeldingen en nog geen spelgedrag; ze zijn daarom geen testbare monsters.

## Zo werkt het

1. Kies Sandbox, het aantal heroes en per dummy het monstertype. Active bepaalt of die dummy zijn gewone AI-beurten uitvoert. Standaard zijn dummies passief.
2. Plaats de geselecteerde heroes met hun bestaande herkenning. Voor iedere aangeboden dummy zet je **zelf een vrije, gekalibreerde voet op een vrije hex**. De software herkent de voet en koppelt die aan de aangeboden mob. Er wordt geen voetnummer gekozen, gereserveerd of meegestuurd door de setup. Zet nieuwe voeten één voor één neer; bij meerdere nog onbekende voeten tegelijk wacht de koppeling. Een voet die bij een geselecteerde hero of een al gekoppelde dummy hoort, is bezet. Een voet van een niet geselecteerde hero mag in Sandbox een monster zijn. Na herkenning toont de bediening het werkelijke voetnummer alleen ter informatie.
3. Het gevecht begint gepauzeerd. Sluit het Sandbox-venster om Inventory of Talents te openen. Open de instellingen later via Menu → Sandbox. Kies Resume test om met gewone AP, beweging, timing, cooldowns, HP en AI te testen.

Talentkeuze is in de gepauzeerde Sandbox vrij: alle bestaande Warrior- en Dawnweaver-talenten en upgrades gebruiken dezelfde definities als Dungeon. Learn leert het gekozen talent; Remove talent neemt het terug en verwijdert ook upgrades die ervan afhankelijk zijn. De hero blijft werkelijk level1 en krijgt geen test-XP of permanent extra talentpunt. De bestaande zes-slot-volgorde blijft behouden; alleen geleerde skills verschijnen op de balk. Er wordt geen nieuwe talentlayout of Dawnweaver-balans ingevoerd.

Bij meerdere eigen heroes kun je op één telefoon tussen hun panelen wisselen. Iedere hero houdt zijn eigen uitrusting, tas, talenten, HP en cooldowns. Andere telefoons kunnen uitsluitend hun eigen heroes wijzigen. De host beheert de dummyactivatie, pauze en reset.

De itemkeuze komt uit de echte Dungeon-itemcatalogus. Add to bag geeft één exemplaar aan de geselecteerde eigen hero via de bestaande tastransactie, met de echte tien vakken, stapelregels en volle-tasweigering. Gebruik de bestaande Inventory-bediening om gear te dragen, te verwisselen of weg te gooien. Gear wisselen en talenten aanpassen kan in Sandbox alleen tijdens pauze. Tijdens de test gelden de normale regels voor aanvallen en potions.

Pause test wacht tot een lopende skill, fysieke opdracht of impact klaar is. Tijdens pauze mag je de gekoppelde stukken opnieuw neerzetten; Resume neemt hun zekere actuele positie en facing over, zonder AP/HP/cooldowns te herstellen. Reset fight herstelt HP en cooldowns en bewaart de gekozen talenten, uitrusting en resterende tasinhoud. Plaats hiervoor alle gekoppelde stukken terug op het bord, ook verslagen dummies. New setup stopt deze test en gaat terug naar de startkeuze.

## Gedeelde uitvoering

- `combat_profile.cpp`: één centrale monsterlijst; DungeonRun gebruikt dezelfde Worker/Guardian-profielen en houdt eigen kamerbenamingen/aantallen.
- `sandbox.cpp`: testopstelling en fysieke voetkoppeling; `sandbox_engine.cpp`: expliciete testbewerkingen en pauze/reset.
- `CombatEngine`, Brakk/Dawnweaver, equipment, talents, timing, range, feedback en audio blijven de uitvoerders voor beide omgevingen. Geen tweede damageformule, nagemaakte spell of apart sandbox-item.
- Actieve dummies gebruiken het bestaande gedrag van hun monstertype. Alleen kamerorkestratie blijft Dungeon-specifiek: een Worker-oproep maakt in Sandbox niet ongevraagd een nieuwe Guardian aan; de ingestelde dummybezetting blijft leidend. Introverhalen, kar, tafels, voedselrace en deuren horen bij Dungeon.
- Nieuwe algemene monsters moeten in de centrale lijst worden geregistreerd; nieuwe itemdefinities lopen via de bestaande itemcatalogus. Daarna verschijnen ze ook in de Sandbox-keuze. Nieuw gedrag hoort in de gedeelde engine/AI, niet in de setup-UI.
- Het stoppen van een Sandbox en starten van een nieuwe Dungeon geeft de gewone schone dungeonstart. Vrije testtalenten/items gaan niet mee. De bestaande dungeonovergang tussen kamers bewaart juist wel de echte banks.

## Installatie

Download `might_and_ruin_rpg_sandbox_01.py` naar Downloads en voer vanuit de RPG-projectmap uit:

```sh
python3 ~/Downloads/might_and_ruin_rpg_sandbox_01.py
```

Het script controleert eerst alle bekende bronbestanden en de afgesproken RPG-repository/branch/commit. Het accepteert uitsluitend exact bekende StateStream01- of NarrationSkip01-bestanden, doelbestanden en veilige bekende tussentoestanden. Afwijkende inhoud stopt vóór schrijven. Backups komen buiten de projectmap in `~/MightAndRuinBackups/rpg_sandbox_01/`; opnieuw uitvoeren is veilig. De eerdere API-streamingfix, pregame Volume en SKIP voor alle vertellingen blijven aanwezig.

Doe daarna zelf Build/Upload en ververs de telefoon volledig. Opstartregel: `RPG | UI=SANDBOX-01 | HEROES=1-4`; `/api/state` meldt `sandbox-01`. Alle nieuwe UI is embedded tekst. Er zijn geen nieuwe SD-afbeeldingen of geluiden nodig; gebruik de reeds geïnstalleerde media. Het script installeert geen dependencies en doet geen build, flash, fysieke SD/NVS-write, commit of push.

## Eén eerste fysieke controle

Start Sandbox met één hero en één passieve Worker. Plaats de hero en daarna een zelfgekozen vrije voet. Controleer dat de Worker juist aan die voet wordt gekoppeld. Leer Sunlance gratis in Talents en hervat. De skill moet vanaf de gewone balk via het echte optillen/terugplaatsen, leds, timing en geluid werken. De fysieke bordtest en balans worden door Joas uitgevoerd; softwaretests bewijzen geen fysieke herkenning, ledkleur of Wi-Fi-latency.

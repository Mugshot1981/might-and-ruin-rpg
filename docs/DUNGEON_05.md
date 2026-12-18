# Dungeon05 — kamer 2 zonder mand, Dawnweaver-geluiden

Correctie op de exact geleverde Dungeon04 (464 bestanden), boven RPG main `42c5ad2b31068d8730cecaad2ec9941d3d331658`. De veilige installer kan ook de exact bekende Dungeon01/02/03-bronnen rechtstreeks bijwerken. Andere lokale bronwijzigingen worden geweigerd.

## Drie afgesproken onderdelen

1. De hangende mand, twee voedselonderdelen, touwpuzzel, drie puzzelacties, bijbehorende leds en actieve teksten zijn verwijderd. De materiaaltafel geeft nog steeds eenmaal een gedeeld touw voor een latere kamer. Het blijft bewaard tot het einde van deze poging; er wordt nu geen andere touwkamer gebouwd. Tafels doorzoeken blijft alleen buiten combat en kost 1 AP. Workers, Guardians en voedsel meenemen, verliezen en terugpakken behouden hun werking.
2. De zeven aangeleverde effecten zijn als varianten aan Dawnweaver gekoppeld. Alleen de echte uitvoering speelt het effect af; voorbereiding houdt de korte timingtoon en een gemist schot krijgt geen effectgeluid. Mending Light wisselt heal1/2/3 af, Sunlance breath1/2 en Dazzling Light dazzling1/2. Varianten rouleren binnen hun eigen spreuk. Crits houden het bestaande korte accent. Ontbrekende bestanden vallen terug op de bestaande toon. Legacy-spreuken, waarden, cooldowns, timingvensters, narratorprioriteit, mixer en uitvoerhardware blijven behouden.
3. Zes nieuwe Engelse opnameteksten staan in [DUNGEON_05_NARRATION.md](DUNGEON_05_NARRATION.md). Intro, voedsel- en touwtekst worden al in de bestaande grote vensters gebruikt. De nieuwe WAV-narratie wordt pas gekoppeld na aanlevering van de opnames; ontdekking en voedselverlies krijgen dan ook die gesproken passage en dezelfde schermtekst. Kamer 1 behoudt zijn vier bestaande opnames.

De twee testkamers bevatten nu maximaal **4 voedselonderdelen**: kar 1 plus voedseltafel 3. Er wordt geen vervangend voedsel toegevoegd. Het doel voor de volledige dungeon blijft 10; de latere kamers zijn nog niet gebouwd. Het touw gebruikt geen persoonlijk tasvak.

## Installatie

Download het script naar Downloads en voer vanuit de hoofdmap van **might-and-ruin-rpg** uit:

```bash
python3 "$HOME/Downloads/might_and_ruin_rpg_dungeon_05.py"
```

Alle bekende bronbestanden worden vooraf gecontroleerd. De installer bewaart externe reservekopieën en is veilig opnieuw uitvoerbaar. Hij voert geen dependencies, Git-commit/push, build/flash of fysieke SD/NVS-write uit.

Voeg daarna **alleen de zeven WAV-bestanden** uit de map `rpg/audio/` van de nieuwe SD-ZIP toe aan dezelfde bestaande SD-map. De ZIP herhaalt geen eerdere geluiden, afbeeldingen of iconen. Doe zelf Build/Upload en ververs de telefoon volledig. Verwachte opstartregel:

```text
RPG | UI=DUNGEON-05 | HEROES=1-4
```

De WAVs zijn omgezet naar het bestaande bordformaat: PCM 16-bit, mono, 22050 Hz. De originelen blijven ongewijzigd. Hun volledige duur is behouden; de twee Sunlance-effecten duren ongeveer 5,1 en 5,4 seconden. Alleen voor deze nieuwe effecten accepteert de lezer maximaal 6 seconden. Gewone bestaande effecten behouden hun 4-secondenlimiet; opnames blijven maximaal 120 seconden. Streaming en korte prefixes blijven begrensd; geen volledige clipcache of nieuwe decoder.

## Eerste fysieke controle

Gebruik eenmaal **Mending Light** op een gewonde hero. Bij de geslaagde uitvoering moet een aangeleverd heal-geluid spelen; voorbereiding gebruikt nog de korte timingtoon. De softwarecontrole heeft alle zeven WAVs, de varianten en de kamerwijziging al afzonderlijk gecontroleerd.

## Wat is gecontroleerd

Host-/API-/Node-regressies voor bestaande spelvormen en de aangepaste Sorting Alcove. Software-acties doorlopen beide gevechten, zoeken beide tafels, lopen over de voormalige puzzelplekken en vertrekken met maximaal vier veiliggestelde voedselonderdelen en het behouden touw. De audiotest verwerkt de zeven werkelijke geconverteerde WAVs via de bestaande SD-lezer, streams en mixer, inclusief volledige langere Sunlance-bestanden, varianten, korte voorbereiding, narratorbescherming en ontbrekende-bestandfallback. Native QtChromium controleert 844×390 en 667×320, waaronder grote nieuwe teksten en twee heroes op één telefoon.

Installerchecks, geheugencontroles, bron-/mediahashes en geslaagde controles worden afzonderlijk bijgehouden. Dit is geen ESP32-build, flash, echte telefoontest of fysieke bord-/audiotest. De nieuwe balans wordt hiermee niet bewezen en de eerder eenmaal gemelde disconnect blijft onverklaard. Hardware, herkenning, kalibratie, CAN, geometrie en lage led-/audio-uitvoer zijn ongewijzigd.

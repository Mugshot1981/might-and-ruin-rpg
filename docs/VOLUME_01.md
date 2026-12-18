# Volume01 — geluid aanpassen vóór Dungeon Test

De Dungeon Test-/Test Lab-startpagina heeft nu een **Volume**-knop naast Start. Deze opent dezelfde bestaande schuiven als Menu → Volume. Ambience regelt achtergrondmuziek; Sound Effects regelt effecten en gesproken narratie. Beide kunnen naar 0% om die laag te dempen.

Dit werkt vóór Start, zonder automatisch een speler aan te melden. Back of het kruisje sluit het venster en behoudt de gekozen modus/heroes. De knop blijft beschikbaar tijdens het plaatsen van de kamer. In een lopend spel blijft Menu → Volume werken zoals voorheen. Waarden zijn gedeeld op het bord en blijven geldig totdat het bord opnieuw start; er is geen nieuwe NVS-opslag.

De bestaande dialoog staat nu buiten de verborgen spelpagina en past binnen korte landscapeschermen. De server accepteert volume voor een browser zonder speler alleen tijdens quick setup. De bestaande request-/boot-/bereik-/versiecontroles blijven actief; tijdens een lopende test blijft een aangemelde speler nodig. Volume wijzigen start geen spel, maakt geen speler of hero aan en verandert geen AP of spelvoortgang.

## Installatie

Download het script naar Downloads en voer vanuit de RPG-projectmap uit:

```bash
python3 "$HOME/Downloads/might_and_ruin_rpg_volume_01.py"
```

De installer controleert alle bekende bestanden vooraf, bewaart reservekopieën buiten de projectmap en is veilig opnieuw uitvoerbaar. De exact bekende Dungeon01–05-bronnen worden herkend; ontbrekende eerdere goedgekeurde stappen worden in dezelfde installatie meegenomen. Onbekende lokale bronwijzigingen worden geweigerd.

Doe daarna zelf Build/Upload en ververs de telefoon volledig. Voor deze volumeknop zijn geen nieuwe SD-bestanden nodig. Ga vóór Start naar **Dungeon Test → Volume** en zet desgewenst beide schuiven op **0%**. Back keert terug naar het startscherm.

## Eerste controle

Open Volume vóór Start en zet Ambience en Sound Effects op 0%. Controleer dat je daarna kunt terugkeren zonder dat een test is gestart.

## Controlegrenzen

Gerichte HTTP-tests controleren volume vóór aanmelden en de bestaande fout-/rechtencontroles; de UI-test controleert de gedeelde schuiven, dempen zonder spelacties, behouden keuzes, sluiten en offlinegedrag. De volledige host-/API-/Node-regressies worden uitgevoerd. Native QtChromium controleert de echte dialoog op 844×390 en 667×320, inclusief zichtbaarheid boven de verborgen app en daadwerkelijke API-volumeverzoeken. Dit zijn softwarecontroles, geen ESP32-build, flash, fysieke speaker- of telefoontest.

Talentuitleg, het gemelde vastlopen en de koppeling van de nieuwe kamer-2-opnames worden in deze correctie niet aangepast. Er worden geen dependencies, Git-commits/pushes, NVS-writes of fysieke SD-wijzigingen uitgevoerd.

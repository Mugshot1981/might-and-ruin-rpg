# Brakk Range01

Goedgekeurd: Breach krijgt het hele bereikbare gebied binnen drie stappen,
naast bereik bekijken door lang indrukken. Dit vervangt de eerdere zes rechte
Breach-lijnen. Kort tikken blijft direct de bestaande skillbediening starten.

## Bereik bekijken

Houd Weapon Strike, Faultline of Breach ongeveer een halve seconde ingedrukt.
De bestaande uitleg opent met het aantal hexstappen en de vorm. Tijdens je
eigen vrije activatie toont het fysieke bord witblauw het bereik, met rood
voor vijanden die binnen het aanvalsgebied liggen. Er komt geen digitale kaart.

- Weapon Strike: de ene tegel direct in de kijkrichting.
- Faultline: maximaal drie tegels in een rechte lijn in de kijkrichting.
- Breach: iedere vrije bestemming bereikbaar via een vrij pad van maximaal
  drie hexstappen, ook wanneer dat pad bochten maakt.

Een andere hero of vijand krijgt geen rood doelmarkering voor Breach: deze
skill doet geen schade en bezette tegels zijn obstakels. Bondgenoten worden
nooit als vijand gemarkeerd. Onzekere tegels zijn geen geldig pad.

Sluit de uitleg met Close om de gewone verlichting te herstellen. Lang
indrukken start geen aanval of verplaatsing en kost geen AP, cooldown of
Full Weight. Ook een afkoelende/vergrendelde skill blijft inspecteerbaar;
inspecteren speelt niets vrij. Sluit de uitleg en tik daarna kort op de skill
om hem echt te gebruiken. Fysiek bewegen terwijl alleen de uitleg openstaat
volgt de normale bewegingsregels; een bereikvoorbeeld activeert geen Breach.

Tijdens timing, een vijandactie, beweging of herstel krijgen die opdrachten
voorrang. Een open bereikgids sluit wanneer een echte opdracht begint, zodat
plaatsings- en vijandinstructies zichtbaar blijven. Buiten je eigen vrije activatie blijft de uitleg beschikbaar, met
bordbereik zodra je weer aan de beurt bent. Normaal muishover blijft lokale
uitleg; de bordweergave start uitsluitend bij bewust lang indrukken.

De telefoon vernieuwt alleen zolang de uitleg open is, de pagina zichtbaar en
de verbinding actief is. Een losse weergave vervalt op het bord na twee
seconden zonder vernieuwing. Een nieuwe echte skill, beurt, reset of herstart
kan daardoor geen oud bereik over zijn eigen effecten houden. Bereikrequests
gebruiken dezelfde eigenaar-, boot-, generatie- en revisiecontrole als acties,
maar veranderen de combat-revisie en spelgetallen niet.

## Breach uitvoeren

Breach blijft level2,1AP, cooldown3 eigen beurten. Tik het icoon, til de hero op
en plaats hem direct op een gemarkeerd eindpunt. De software kiest een kortste
vrij pad van maximaal drie stappen; tussenstappen hoef je niet fysiek te zetten.
Je mag naar, langs of van een vijand af bewegen. Iedere bezette tegel blokkeert
de route, ook een bondgenoot. Een pad mag geen onbekende/onzekere tegel passeren.
De toegestane kamervloer en fysieke geometrie blijven leidend.

De bestemming wordt bij plaatsing opnieuw gecontroleerd. Een weer zeker
herkende, nu gemarkeerde bestemming is echt geldig; een onzekere bestemming
of route blijft blokkeren zonder AP-kosten. Er wordt nooit herkenning geforceerd.
Kies facing fysiek. Terugzetten op het oorspronkelijke hex én de facing
annuleert zoals eerder. De bestaande blauwe rush volgt nu ook het gekozen
pad met bochten. Full Weight op level3 blijft na minstens twee echte stappen
voor de aanval in dezelfde activatie beschikbaar; schade/timing blijven gelijk.

De gedeelde routefunctie is hergebruikt met een expliciete blokkade op alle
stukken voor Breach. Gewoon bewegen behoudt zijn bestaande mogelijkheid om
langs/door bondgenoten te plannen; andere encounters veranderen niet.

## Assets, installatie en controles

De door Joas goedgekeurde anonieme rush-afbeelding is als exacte SD-export
opgenomen onder `phone-ui/assets/breach-01.webp`, met nieuwe bronreferentie
`assets/art-reference/breach_icon_02.png`. De afgewezen eerdere bron blijft
historisch behouden. De bestandsnaam op SD blijft `/rpg/images/breach-01.webp`.
Wie de laatste afbeelding al heeft geüpload hoeft die niet opnieuw te plaatsen.
Afbeeldingen blijven op SD; geen nieuwe audio of embedded afbeeldingen.

De veilige installer accepteert exact bekende Skill Bar01, Test Lab01,
Breach Audio01 en Progression01 boven RPG main
`4bfea7aabc3694e2399a3e86511c843cc96d9ca2`, plus bekende handmatige audiosubsets.
Ontbrekende al goedgekeurde updates worden meegenomen. Alle geraakte bestanden
worden vooraf gecontroleerd, met externe backups en veilige herhaling/herstel.
Onverwachte broninhoud, extra broncode of verkeerde Git-identiteit stopt de patch.

Doe zelf Build/Upload en ververs de telefoon. Nieuwe identificatie:
`RPG | UI=BRAKK-RANGE-01 | HEROES=1-4`.

Host C++11/Arduino-PI/Werror, werkelijke HTTP-JSON en Node testen het gevulde
bereik vanaf alle37 tegels, paden met bochten, bezette/onzekere routes en
herstelde herkenning, Full Weight, read-only viewrechten en geen AP/CD/revisie-
mutatie, sluiten/vernieuwen/vervallen, klokomslag, tab/offline cleanup en
voorrang voor echte skills en AI. De gedeelde regressiesuite blijft gelden.
Native DOM/CSS-controles gebruiken geladen assets op drie landscapeformaten;
het aanwezige Chromium83 krijgt uitsluitend een testmatige replaceChildren-
polyfill. Dat is geen Android-pixelbeoordeling of fysieke LED-waarneming.
Installerveiligheid wordt afzonderlijk getest. Geen ESP32-build/upload,
dependencies, echte SD/NVS-write, commit of push uitgevoerd.

Hardware, CAN, bedrading, kalibratie/NVS, correcties, herkenningsmarges,
fysieke geometrie, LED-driver, PlatformIO, audiomixer/volumes en gewone
AP-, cooldown-, damage- en AI-regels blijven behouden. De nieuwe bereikvormen
zijn aangesloten op de drie huidige Brakk-skills; retained boss/legacy en
algemene1–4-hero-API's behouden hun bestaande gedrag.

## Eén fysieke proef

Kies Skill Practice, level2, starting weapon, Raider200HP. Zet Brakk op T19
(midden), gericht op Raider op T23. Start. Houd Weapon Strike vast: T23 hoort
rood te zijn; Close herstelt het gewone bord. Houd Breach vast: ook T8 moet
witblauw oplichten, twee stappen met een bocht vanaf T19. Controleer nog2AP.
Sluit de uitleg. Tik Breach kort en zet Brakk direct op T8, met zekere facing.
Dit hoort te slagen met1AP over en de normale cooldown. Beoordeel of bereik
bekijken en een echte skill gebruiken duidelijk van elkaar te onderscheiden zijn.

# Brakk Skill Bar01

Goedgekeurd op 13 december 2026: visueel indelen van de zes skillposities,
een karakteronafhankelijk Breach-icoon, geen USE op die knop en Breach ook
van een vijand af kunnen gebruiken. Deze besluiten vervangen de betreffende
beperkingen uit Progression01 en Test Lab01. De overige proefregels blijven.

## Bediening

Vóór Start: kies **Edit Skill Bar** in de testinstellingen. Tijdens spelen:
**Menu → Edit Skill Bar**, wanneer je eigen hero aan de beurt is en er geen
skill of plaatsingsopdracht loopt.

Sleep een skill naar een andere positie. Je kunt ook eerst de skill aantikken
en daarna de bestemming. Twee bezette posities wisselen; een lege positie
neemt de skill over. **Done** bevestigt; **Cancel** behoudt de oude indeling.
Alle zes posities zijn bruikbaar, ook de drie aanvankelijk lege. Iedere
bestaande skill blijft precies één keer aanwezig. Een vergrendelde skill mag
worden verplaatst, maar wordt daardoor niet vrijgespeeld.

Het aanpassen start geen skill en kost geen AP. De engine bewaart de echte
cooldowns, HP, beurt, schadegebeurtenissen en Full Weight. Tijdens een lopende
skill of fysieke herstelopdracht is aanpassen geblokkeerd. Offline of bij een
gewijzigde beurt kan de indeling niet worden bevestigd. Een geweigerde
serveractie verandert de bestaande balk en de opgeslagen voorkeur niet.

De voorkeur wordt per character-ID bewaard in de browser van deze telefoon;
nu is alleen Brakks testpaneel aangesloten. Na een paginaverversing of een
herstart van het bord gebruikt de plaatsingspagina die voorkeur. De actieve
balk blijft de door de server bevestigde indeling volgen. Browseropslag is
geen opgeslagen karaktervoortgang en synchroniseert niet tussen telefoons.
Geblokkeerde browseropslag verhindert spelen niet, maar onthoudt de voorkeur
niet na een nieuwe sessie. NVS en SD worden hiervoor niet beschreven.

Normaal lang indrukken blijft skilluitleg tonen. Slepen werkt uitsluitend in
de aparte indelingsstand. Menu → Restart Test behoudt ook de nieuwe indeling.
De bestaande keuzes voor level, wapen, Practice/Combat en Raider-HP blijven.

## Breach

- **1 AP**, beschikbaar vanaf level 2, bestaande cooldown van 3 eigen beurten.
- **1–3 vrije hexstappen in één rechte lijn**, in elk van de zes richtingen.
- Je mag naar een vijand toe, langs een vijand of van een vijand af rushen.
- Een eindpunt hoeft niet meer naast een vijand te liggen. Er is geen aanval
  of schade aan Breach toegevoegd.
- Je kunt niet door een bezet hex of buiten de toegestane kamervloer. Onzekere
  metingen op het pad of onzekere facing blokkeren de uitvoering.
- Tik het Breach-icoon aan, verplaats het stuk naar een gemarkeerd witblauw
  eindpunt en kies de facing fysiek. Er is geen tweede USE-druk nodig en de
  knop toont geen USE-tekst.
- Terugzetten op het oorspronkelijke hex én de oorspronkelijke facing
  annuleert zonder kosten, zoals eerder afgesproken.
- Full Weight op level 3 blijft na minstens twee Breach-stappen +20% ruwe
  fysieke schade voor de aanval in dezelfde activatie geven. Geen wijziging
  in timing, schadeformule, rear bonus, Armor, Ward of buffverbruik.

## Eigen icoon op SD

`/assets/breach-01.webp` leest `/rpg/images/breach-01.webp` op de SD.
Upload de losse WebP via **SD Files** vóór Start. De installer levert dezelfde
export ook onder `phone-ui/assets/` aan. Het bestand is 128×128, 7.770 bytes.

Het icoon toont een universele laars die zich afzet met bewegingssporen. Er
staat geen Brakk of ander herkenbaar personage op. Het kan later door andere
heroes met dezelfde vaardigheid worden gebruikt; dit voegt die heroes nog
niet aan de huidige Brakk-proef toe. De eerdere Push-afbeelding blijft voor
de retained bossproef behouden.

De oorspronkelijke nieuwe PNG en generatieopdracht staan onder
`assets/art-reference/breach_icon_01.*`; checksums/exportinstellingen staan in
het assetmanifest. Afbeeldingen blijven op SD. Er is geen afbeelding of
sound in de firmware ingebed en geen automatische SD-upload toegevoegd.

## Installatie en grenzen

De veilige installer accepteert de exact bekende lokale Test Lab01,
Breach Audio01 en Progression01 boven RPG main
`4bfea7aabc3694e2399a3e86511c843cc96d9ca2`, plus de bekende handmatige
Breach-audiosubsets. Ontbrekende eerder goedgekeurde uitbreidingen worden
meegenomen. Alle geraakte bestanden en ongewijzigde voorwaarden worden
vooraf gecontroleerd; onverwachte inhoud of extra broncode stopt de patch.
Backups staan buiten de projectmap. Opnieuw uitvoeren is veilig.

Na eigen Build/Upload en telefoonverversing:
`RPG | UI=BRAKK-BAR-01 | HEROES=1-4`.

Hardware, CAN, bedrading, fysieke geometrie, kalibratie/NVS, tegelcorrecties,
herkenningsmarges, LED-driver, PlatformIO en audio/mixer/volume blijven gelijk.
De slotbediening is voor het huidige Brakk-testpaneel; retained boss/legacy en
algemene 1–4-hero-API's behouden hun bestaande gedrag. Geen nieuwe skills,
XP, inventory, talentboom, energie of permanente karakteropslag.

Host C++11/Arduino-PI/Werror, werkelijke HTTP-JSON en Node testen alle zes slots,
raakvlak tussen requests/ownership/boot/generation/revision, echte cooldowns
bij verplaatsen, Full Weight/AP-behoud, touch-slepen, tik-wisselen, annuleren,
herladen en foutafhandeling. Breach wordt vanaf alle 37 oorsprongstegels en
alle zes rechte richtingen gecontroleerd, inclusief terugtrekken naast een
vijand, bezetting en onzekere routes. De bestaande gedeelde suite blijft gelden.
Native DOM/CSS-controles gebruiken Chromium83 op drie landscapeformaten,
met een uitsluitend testmatige replaceChildren-polyfill, geladen proefassets
en echte browser-pointerevents. Dit is geen Android-pixelbeoordeling.
Installercontroles zijn afzonderlijk. Geen ESP32-build/upload, echte SD/NVS-write,
commit, push of fysieke bordtest uitgevoerd.

## Eén fysieke controle

Upload het icoon naar `/rpg/images/`. Kies Practice, level 2, starting weapon en
Raider 200 HP. Plaats Brakk op T19 en Raider op T23. Open Edit Skill Bar, sleep
Breach van plek 2 naar plek 6 en bevestig met Done. Start: de balk moet deze
indeling tonen, met het eigen icoon zonder USE. Tik Breach en rush weg van de
Raider naar T12 of T5; dit zijn één respectievelijk twee rechte stappen.
Kies facing fysiek. Controleer 1 AP over en de whoosh.

Verplaats daarna via Menu → Edit Skill Bar de afkoelende Breach naar plek 2.
De cooldown mag niet verdwijnen. Ververs de pagina: plek 2 blijft behouden.
Beoordeel vooral of verplaatsen vanzelfsprekend werkt en Breach als vrije
verplaatsingsskill begrijpelijk is.

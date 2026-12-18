# Dawn Media02 — Sunlance en Dazzling Light

Expliciet goedgekeurd op 16 december 2026: de twee getoonde iconen, Ghost Fantasy
voor Dazzling Light, Explosion voor Sunlance, drie laadstralen met drie tikken,
twee brede Dazzling-ringen en een popup met de werkelijke schadevermindering.
De caster mag aan een bordrand staan. Dit vervangt DawnTiming01's Sunlance
vasthouden/loslaten en kleine Dazzling-ring. Sandbox en Dungeon delen alle code.

## Bediening

**Sunlance:** kies de skill, til het doel op en zet het terug. Kijk vervolgens
naar de caster. Een gouden straal loopt naar hem toe: tik wanneer het licht hem
bereikt. Doe dat nog twee keer. De knop telt TAP 1 / 3, 2 / 3, 3 / 3. Daarna
vuurt één brede gouden straal naar het oorspronkelijke doel, met de Explosion.
Ingedrukt houden is niet nodig en loslaten geeft geen extra tik.

Iedere laadstraal heeft één passage van 1800 ms; aankomst is op 1200 ms,
kritiek ±100 ms en het gewone venster ±220 ms. Tussen stralen zit 400 ms rust.
De drie uitvoeringssterktes worden gemiddeld; drie kritieke tikken geven de
kritieke aanval. Eén hele passage zonder tik mist de aanval, ook na twee eerdere
goede tikken. Alleen de eindafhandeling gebruikt eenmaal AP en cooldown.
De bestaande transportmarge van 750 ms blijft gelden. Elke straal heeft een
nieuwe invoercontext: oude, dubbele of te vroege tikken schuiven niets door.

Lichtroutes bestaan uit maximaal drie aansluitende kamerhexen plus de caster.
De langste beschikbare richtingen worden gebruikt; bij te weinig richtingen
wordt een geldige route hergebruikt. Een kortere baan heeft hetzelfde
aankomstmoment. Er wordt nooit een bron buiten bord of kamer gekozen.

**Dazzling Light:** kies een vijand door optillen/terugzetten. Rond het doel
staan twee brede ringen van kamerhexen. De gouden helften sluiten; tik CLOSE
wanneer beide ringen felgroen worden. Het bestaande venster blijft 1200 ms,
kritiek ±60 ms, gewoon ±180 ms, binnen één passage van 2400 ms. Daarna verschijnt
kort bijvoorbeeld DAZZLING LIGHT / 25% / LESS DAMAGE / WORKER 1. Dit is de echte
toegepaste sterkste markering, inclusief talenten en eventuele andere caster.
De Ghost-opname speelt eenmaal bij de succesvolle markering.

Cosmetische effecten gebruiken de volledige kamervloer, ook tafel-/objecthexen.
Loopruimte, fysieke herkenning, bereik, LOS en targetlegaliteit blijven op de
bestaande spelgegevens gebaseerd. Het uitgaande straaleffect past de actieve
Zenith Beam-geometrie uit de oude wargame aan naar goud/wit: brede kern,
bewegende punt, zijlinten en impactfragmenten. Het oude uitvoerstuurprogramma
wordt niet overgenomen. Alle pixels zijn begrensd door de kamervloer.

## Bestaande waarden

Sunlance blijft 14 power / 21 kritisch, Focused Light 17 / 26, Steady Beam
minimaal 75% bij een zwakke treffer; Ward, Fracture en cooldown 1 blijven gelden.
Dazzle blijft 20% / 25%, of 25% / 30% met Deep Glare; 2 of 3 doelbeurten,
cooldown 3 en maximaal één doel per caster. Mending Light, de talentindeling,
wapens, vijanden en dungeoninhoud veranderen niet. Alle drie blijven 1 AP.

## Installatie

Vanuit de RPG-projectmap:

```sh
python3 ~/Downloads/might_and_ruin_rpg_dawn_media_02.py
```

Het script vereist de exact bekende 516-bestandenbron van DawnTiming01 op RPG
main, commit 42c5ad2b31068d8730cecaad2ec9941d3d331658. Alle betrokken bestanden,
nieuwe paden en ongewijzigde uitgangsbestanden worden vooraf gecontroleerd.
Onverwachte inhoud stopt zonder overschrijven. Backups staan buiten het project
onder `~/MightAndRuinBackups/rpg_dawn_media_02/`. Herhalen is veilig; een mislukte
schrijfactie wordt teruggedraaid. Geen build/upload of echte SD-write door het script.

Doe zelf Build/Upload. Pak het aparte SD-pakket uit en upload uitsluitend:

- `rpg/images/sunlance-01.webp`
- `rpg/images/dazzling-light-01.webp`
- `rpg/audio/sunlance-impact-01.wav`
- `rpg/audio/dazzling-light-01.wav`

Gebruik de bestaande SD Files-pagina buiten een actief spel, met de overeenkomstige
doelmap onder `/rpg/`. De overige SD-bestanden blijven staan. Ververs de telefoon
volledig en start daarna het spel zodat de audiocatalogus opnieuw wordt geladen.
Opstart: `RPG | UI=DAWN-MEDIA-02 | HEROES=1-4`; API milestone `dawn-media-02`.

De iconen zijn mechanische 128px WebP-exports van de goedgekeurde nieuwe PNG's;
oude Breath/Push-afbeeldingen blijven intact voor hun oorspronkelijke skills.
De WAVs zijn volledig behouden PCM16 mono 22050 Hz: Ghost 3,901 s, Explosion
6,648 s. Alleen de Sunlance-readergrens stijgt naar 7 s; overige Dawn-effects
blijven 6 s en gewone effecten 4 s. Prefixes en streambuffers blijven begrensd,
er is geen volledige WAV-cache. Heal1/2/3 blijven afwisselen. Missen krijgen
geen impactopname. Bestaande volume-/narratorprioriteit en ontbrekend-bestandtoon
blijven behouden. Runtime-media staan uitsluitend op SD, niet in de firmware.

## Controlegrenzen

Gerichte C++-, API-, DOM- en audiotests controleren de gedeelde uitvoering,
invoercontexten, randroutes, ringen, debuffreceipt en volledige WAVs. De veilige
installer heeft aparte controles op preflight, backups, rollback en herhaling.
Deze softwarecontroles bewijzen geen ESP32-build, echte telefoon-touch,
lichtleesbaarheid of akoestische synchronisatie op het fysieke bord.

**Eén fysieke controle:** plaats in Sandbox de caster aan een bordrand en een
passieve dummy met voldoende HP in bereik. Leer beide skills. Voer de drie
Sunlance-tikken uit en gebruik daarna Dazzling Light: controleer de routes,
één uitgaande straal/Explosion en de brede ringen/Ghost met de juiste %-popup.

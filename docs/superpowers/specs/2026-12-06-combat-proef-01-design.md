# Combatproef 01 — goedgekeurd ontwerp

Status: op 6 december 2026 door Joas goedgekeurd voor implementatie en levering als veilig Python-patchscript. De expliciete opdracht is de afgebakende combatproef te bouwen. Geen commit of push; geen extra agents. Een ESP32-build en bordtest volgen afzonderlijk.

## Uitgangspunt en resultaat

We werken verder op de geteste lokale RPG-versie: repository `Mugshot1981/might-and-ruin-rpg`, branch `main`, checkpoint `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`, plus `might_and_ruin_rpg_sessiestart_01.py`. De 52 bronbestanden zijn gecontroleerd tegen die levering. De gebruiker heeft een ESP32-build, firmware-upload en fysieke test met twee gekoppelde heroes en twee telefoons bevestigd, inclusief behoud na verversen. Dit bewijst nog geen combatwerking of volledige fysieke werking met drie of vier heroes.

Het volgende resultaat is één complete gevechtsproef: twee, drie of vier heroes tegen één door software bestuurde Goblin Warrior. We willen kunnen starten, bewegen, draaien, aanvallen en winnen of verliezen. Daarmee toetsen we de bediening en het tempo van de eerste RPG-combat.

De RPG blijft een zelfstandig project. De wargame op commit `bbfde4713f38811cacac7ccd6df9275e56e1a64e` is alleen een referentie voor bestaande regels en fysieke interactie.

## Afgesproken waarden en regels

Iedere hero begint met 100 HP, 25 basisschade en Initiative 0. De gekozen partygrootte, niet het aantal telefoons, bepaalt de goblinwaarden:

| Heroes | Goblin HP | Goblin basisschade | Goblin Initiative |
| --- | ---: | ---: | ---: |
| 2 | 60 | 20 | 0 |
| 3 | 90 | 25 | 0 |
| 4 | 120 | 30 | 0 |

Deze schaal staat gedurende het gevecht vast, ook wanneer een hero wordt uitgeschakeld. Het is een eerste testprofiel, geen bewezen gelijkwaardige moeilijkheid voor iedere partygrootte.

- Bij gevechtsstart krijgt iedere unit een softwareworp van 1–6 plus Initiative. Hoogste uitkomst begint; gelijke uitkomsten worden binnen de gelijke groep opnieuw geloot. De volgorde blijft tijdens het gevecht staan.
- Iedere levende unit krijgt eenmaal per ronde een activatie met 2 AP. Ongebruikte AP vervallen aan het einde daarvan.
- Eén tegel bewegen kost 1 AP. Na beweging is de facing vrij. Draaien zonder verplaatsing kost 1 AP.
- Een basisaanval kost 1 AP; maximaal één offensieve actie per activatie.
- Alle heroes zijn bondgenoten, ongeacht welke telefoon hen bestuurt of welk fysiek herkenningspatroon zij gebruiken. De Goblin Warrior is een vijandelijke AI-unit; bestuurder en bondgenootschap zijn verschillende gegevens.
- Geen pinning. Bondgenoten mogen als tussenstap gepasseerd worden; een eindtegel moet vrij zijn. Vijanden mogen niet gepasseerd worden.
- Protected vermindert schade met 20%, Normal verandert niets en Vulnerable verhoogt schade met 20%. De uiteindelijke schade wordt afgerond op een geheel getal; dat gehele getal wordt van HP afgetrokken. Bij halve waarden wordt naar boven afgerond. Een geslaagde schadelijke aanval doet minimaal 1 schade.
- Een goblin op 0 HP is verslagen. Een hero op 0 HP is uitgeschakeld en krijgt geen activaties. Alle heroes uitgeschakeld betekent verlies. De proef kan opnieuw worden gestart.
- De reddingsactie en de XP-balans worden later uitgewerkt. In deze bouwstap worden geen XP-, level- of talentmechanismen toegevoegd.

## Afgesproken Goblin-AI

Iedere werkelijk toegebrachte schade geeft 1 Threat bij de goblin. De goblin kiest in beginsel de levende hero met de hoogste Threat. Bij gelijke Threat houdt hij zijn huidige geldige doelwit; zonder doelwit kiest hij de dichtstbijzijnde bereikbare hero.

Tussen vergelijkbaar bereikbare doelwitten wisselt hij pas bij minstens 25% meer Threat. Een uitvoerbare aanval krijgt voorrang wanneer het favoriete doelwit deze activatie niet geraakt kan worden, maar een andere hero wel. Een volledig geblokkeerde route leidt tot een bereikbaar alternatief. Als niemand deze activatie geraakt kan worden, beweegt hij richting een bereikbaar doelwit volgens deze prioriteiten.

De aanvalsmogelijkheid wordt op de volledige resterende activatie beoordeeld: een noodzakelijke draai of stap kost ook AP. Alleen nabijheid is dus onvoldoende om een aanval mogelijk te noemen.

## Aanpak en afbakening

De gekozen richting is een afzonderlijke RPG-gevechtskern bovenop de bestaande bordwaarnemingen. De bestaande wargamecontroller is verweven met twee vijandelijke spelers, facties en scenario's; die als geheel overnemen past niet bij de afgesproken scheiding en het hero-eigenaarschap.

We onderscheiden drie onderdelen:

1. **Algemene RPG-gevechtsregels:** HP, AP, unitactivaties, aanval en verdediging, Threat, AI-keuze, uitschakeling en validatie van fysieke acties. Deze zijn onafhankelijk van een specifieke dungeon.
2. **Profiel van de testkamer:** één Goblin Warrior, bovenstaande startwaarden en party-schaling. De zaal gebruikt de bestaande 37-tegelgeometrie zonder extra muren of kamerobjecten. De monsterwaarden en de bruikbare tegels blijven gegevens van het profiel.
3. **Bediening en feedback:** aansluiten op de bestaande sessie, telefoon-API, bordweergave en ledweergave. De bestaande sensoruitlezing, herkenningsdrempels, kalibratie-indeling en tegelcorrecties blijven behouden. De bordlaag ontvangt algemene weergave-aanwijzingen; zij krijgt geen goblin- of schaderegels.

## Voorstel voor de concrete uitvoering

Dit vult de afgesproken regels aan en valt onder de gevraagde goedkeuring:

- De maker koppelt een extra, bestaand gekalibreerd speelstuk aan **Goblin Warrior G1**. G1 is geen extra hero en telt niet mee voor party-schaling. Alle deelnemende stukken gebruiken verschillende herkenningspatronen.
- Het gevecht begint met **Start gevecht**, nadat alle heroes een bestuurder hebben en alle deelnemende stukken stabiel en eenduidig herkend zijn. Voor deze proef worden overige ongekoppelde stukken van de zaal gehaald. Iedere geldige beginpositie en facing is toegestaan.
- Voor de vanilla-profielen geldt Front = Normal, flank/rug = Vulnerable. Een melee-aanval heeft bereik 1 en gebruikt, zoals de bestaande basisaanval, de drie aangrenzende richtingen vóór de aanvaller. Dit maakt zowel de facing van aanvaller als verdediger relevant.
- Optillen van de actieve hero toont bereikbare bestemmingen en AP-kosten via telefoon en leds. Een stabiele geldige plaatsing legt de beweging en haar kosten vast. Optillen en ongewijzigd terugzetten kost niets.
- Een verkeerde verplaatsing of draaiing wijzigt de geldige spelpositie niet. De interface begeleidt terugplaatsen; andere spelacties wachten op herstel. Een onzekere of verouderde meting wordt niet als geldige actie gebruikt. Niet-actuele tegels zijn geen geldige route of bestemming.
- De software kiest de goblinactie. Bij verplaatsen of draaien tonen telefoon en leds de verlangde uitvoering en wacht het spel op de fysieke plaatsing. Aanval en schade worden door de software verwerkt; de speler kiest geen goblindoelwit. De goblin volgt dezelfde AP- en aanvalsbeperkingen.
- Na een aanval mag resterende AP voor een legale draai richting het doelwit worden gebruikt; anders eindigt de goblinactivatie. Hij krijgt geen gratis draai buiten een verplaatsing en geen tweede aanval.
- Beide telefoons zien dezelfde combatstatus, met actieve unit, volgorde, ronde, AP, HP en laatste actie. Alleen de bestuurder van de actieve hero kan diens telefoonacties uitvoeren. Oude of dubbel verstuurde acties mogen geen extra aanval of beurtwissel veroorzaken.
- Een hero-aanval wordt op de telefoon gekozen met zichtbaar doelwit, verwachte schade en AP-kosten. De software controleert de actuele positie, facing, beurt en kosten opnieuw voordat de aanval wordt uitgevoerd.
- Een uitgeschakeld stuk wordt fysiek verwijderd; de unit en zijn koppeling blijven als uitgeschakeld geregistreerd. De interface geeft aan welk stuk verwijderd moet worden. Het verslaan van de enige goblin betekent winst; alle heroes uitgeschakeld betekent verlies.
- De maker kan de proef stoppen en opnieuw voorbereiden. De bestaande telefoonidentiteiten en speelstukkoppelingen blijven daarbij behouden. Een nieuwe gevechtsstart herstelt HP, wist Threat en loot een nieuwe beurtvolgorde. Tijdens een lopend gevecht wordt de setup niet gewijzigd.
- Zoals de huidige sessie blijft deze proef tijdelijk in RAM. Een ESP-herstart wist de sessie. Er worden geen NVS- of SD-opslagwijzigingen toegevoegd.

## Controle en levering na goedkeuring

De softwarechecks richten zich op werkelijk gedrag: party-schaling en de vaste schaal na uitschakeling; beurtvolgorde en AP; beweging langs bondgenoten en blokkade door vijanden; facing en afgeronde schade; Threat en de 25%-grens; de voorkeur voor een uitvoerbare aanval; fysiek herstel zonder dubbele kosten; winst/verlies en herstart; eigenaarschap en herhaalde/verouderde telefoonverzoeken. Bestaande herkennings- en tegelcorrectietests blijven van toepassing.

De wijziging wordt als veilig opnieuw uitvoerbaar Python-script geleverd. Het controleert de bestaande bronbestanden vóór schrijven en bewaart een reservekopie buiten de projectmap. ESP32-build en fysieke bordtest volgen afzonderlijk; hosttests bewijzen die werking niet. Er wordt voor deze stap niet gecommit of gepusht.

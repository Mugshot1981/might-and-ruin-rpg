# Tijdelijke sessiestart 01

## Afgesproken resultaat

Een sessie bevat twee, drie of vier heroes. Eén tot vier spelers kunnen die heroes vanaf hun telefoon verdelen; één telefoon kan meerdere heroes besturen. Alle heroes hebben in deze technische mijlpaal dezelfde mogelijkheden: koppelen aan een speelstuk en hun waargenomen positie en richting volgen.

De startvolgorde is: sessie maken, bestuurders toewijzen, speelstukken één voor één koppelen. Daarna behoudt iedere hero zijn identiteit en bestuurder bij optillen, verplaatsen en draaien.

Sessies en koppelingen bestaan in het werkgeheugen van het bord. Een herstart wist deze gegevens. De bordkalibratie wordt uitsluitend gelezen en wordt niet gewist of veranderd.

## Verschillende identiteiten

- De fysieke patrooncode is de herkenbare magneetopbouw.
- De hero is een karakterrecord binnen deze sessie, met een eigen ID en bestuurder.
- De bestuurder is de aangemelde browser op een telefoon. Hij kan meerdere heroes besturen.
- Een archetype of spelprofiel wordt later aan het karakter toegevoegd en is niet vastgelegd door de fysieke patrooncode.

Voor deze stap gebruiken heroes verschillende bestaande, gekalibreerde patronen. Een patroon kan aan één hero worden gekoppeld. Als hetzelfde patroon op meerdere tegels verschijnt, wordt geen actuele hero-positie gegokt.

## Bediening

De eerste speler die een sessie maakt, wordt de maker. Andere telefoons sluiten bij dezelfde sessie aan. Iedere vrije hero kan door één bestuurder worden gekozen. Een andere telefoon kan een bezette hero niet overnemen. De eigenaar kan hem vrijgeven; de fysieke koppeling blijft daarbij bestaan.

Na `Koppel speelstuk` plaatst de eigenaar het stuk en selecteert de tegel op de bordweergave. Bevestigen vereist een actuele, stabiele en eenduidige herkenning. De bevestiging controleert opnieuw de gekozen patrooncode. Er kan maar één hero tegelijk worden gekoppeld. De eigenaar of de maker kan een vastgelopen koppelstap annuleren.

`Speelstuk loskoppelen` maakt een andere koppeling mogelijk zonder de hero of zijn bestuurder te vervangen. De maker kan na een bevestiging een nieuwe sessie maken; daarmee worden alle tijdelijke heroes en hun koppelingen vervangen.

## Telefoon opnieuw verbinden

De browser bewaart vóór het aansluiten een willekeurige herkenningssleutel van 128 bits in lokale browseropslag. Daardoor gebruikt een herhaald aansluitverzoek dezelfde sleutel, ook wanneer het eerdere antwoord verloren ging. De sleutel wordt alleen met het betreffende bord gedeeld en komt niet in de publieke statusgegevens terug.

Verversen en opnieuw verbinden in dezelfde browser behouden de bestuurder en zijn heroes zolang het bord aanstaat. Een andere browser, privémodus of gewiste browsergegevens kan een nieuwe identiteit opleveren. Er zijn maximaal vier geregistreerde browseridentiteiten tot de volgende bordherstart; deze eerste versie heeft geen accounts of beheerfunctie om een verloren telefoonidentiteit te herstellen.

Een nieuwe bordstart krijgt een andere startcode. Schrijfverzoeken bevatten deze code en het huidige sessienummer. Daardoor worden oude acties na een herstart of nieuwe sessie geweigerd.

## Modulegrenzen

- `game_session.h/.cpp`: begrensde sessiegegevens, bestuurders, eigenaarschap, koppelvolgorde en interpretatie van fysieke waarnemingen. Geen Arduino- of opslagafhankelijkheid.
- `phone_service.cpp`: HTTP, verificatie van de telefoon, de actuele bordstart en sessie, en de vertaling naar de sessiemodule. Leest een begrensde momentopname van het bord.
- `session.js`: sessiebediening en telefoonidentiteit. Gebruikt de bestaande gedeelde HTTP- en pollingfunctie in `board.js`.
- `board.js`: blijft het fysieke bord tonen en toont waar mogelijk de gekoppelde hero in plaats van alleen een patroonnummer.
- De bestaande sensoruitlezing, kalibratielezer, fysieke herkenningskern en tegelcorrecties veranderen niet.

Dit is algemene RPG-functionaliteit; er zijn geen dungeon- of scenariospecifieke regels toegevoegd. Bewegingen zijn in deze test fysieke waarnemingen, geen acties die AP kosten of op spelregels worden getoetst.

## Controle na build en upload

Maak een sessie met twee heroes. Kies ze eerst op verschillende telefoons, koppel twee verschillende gekalibreerde stukken en verplaats en draai die. Controleer dat beide schermen dezelfde heroes en posities tonen en iedere telefoon zijn eigen hero kan bedienen. Ververs daarna één telefoon: dezelfde bestuurder en hero moeten blijven toegewezen. Test de ondersteuning voor drie en vier heroes/telefoons vervolgens afzonderlijk.

Hostchecks staan in `tools/check_host.py`. Native build, echte telefoons en fysieke bordwerking moeten apart worden gecontroleerd; zie `docs/VERIFICATION.md`.

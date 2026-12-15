# Combatproef 02 — generieke mobverwerking

Op 6 december 2026 goedgekeurd: twee Goblin Warriors als volgende speelbare proef. Joas verduidelijkte expliciet dat aantallen en mobtypes gegevens moeten zijn; de code mag geen afzonderlijke gevechtslogica voor G1/G2 krijgen.

## Resultaat en bron

Eén oefenkamer met 2–4 heroes en twee afzonderlijk gekoppelde AI Goblin Warriors. Iedere mob heeft eigen HP, Threat, onthouden doelwit en activatie. Heroes kunnen een geldig doelwit kiezen. Alleen het verslaan van alle mobs wint de kamer.

Bron: exact de 79 bestanden van de lokaal geïnstalleerde combatproef 01. GitHub `Mugshot1981/might-and-ruin-rpg`, `main`, blijft op `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`; de nog niet gepushte sessie-/combatuitbreidingen zijn leidend. Joas heeft de vorige proef met twee en vier heroes uitgespeeld. Dit bevestigt niet ieder AI- of bewegingspad.

## Verantwoordelijkheden

- `EncounterDefinition` bepaalt de lijst aanwezige mobs. Alleen `trialEncounter()` vult de proef met twee Warriors; de verwerkingscode kent dat aantal niet.
- `MobDefinition` bepaalt type, naam, labelprefix, stats per partygrootte en AI-profiel. Meerdere instanties kunnen hetzelfde profiel gebruiken zonder dezelfde identiteit of hetzelfde fysieke patroon te delen.
- `CombatTrial` koppelt iedere instantie aan een uniek bestaand magneetpatroon. Hero-ID's zijn 1..heroCount, mob-ID's volgen daarna; een label zoals G1 is geen vaste actor-ID of patroonnummers.
- `CombatEngine` kent teams, units en ondersteund gedrag, geen goblinnamen of kamerindeling. Turn Order, AP, HP, routes en Threat verwerken alle units. Iedere mob onthoudt zijn eigen doelwit.
- HTTP, telefoonweergave en ledfeedback verwerken lijsten. Namen, koppelingen, aanvalsknoppen, HP, Threat en fysieke instructies worden uit die lijst opgebouwd.

De maximale gelijktijdige bezetting volgt uit de twaalf fysiek onderscheidbare patronen, mits die gekalibreerd zijn. Minstens twee heroes betekent maximaal tien mobs. De daadwerkelijke beschikbaarheid kan lager zijn bij de bestaande zes-patronenkalibratie. De limiet staat niet op twee vijanden.

Het beschikbare AI-profiel in deze proef is melee. Nieuwe namen, stats en aantallen vragen geen nieuwe registratie of beurtverwerking. Nieuwe aanvalsvormen of gedrag, zoals ranged, spells en detectie, worden later afzonderlijk ontwikkeld; deze levering implementeert die nog niet.

## Testwaarden en behouden regels

Heroes: 100 HP, 25 basisschade, Initiative 0. Startwaarden per Goblin Warrior:

| Heroes | HP per mob | Basisschade per mob | Totale mob-HP |
| --- | ---: | ---: | ---: |
| 2 | 30 | 10 | 60 |
| 3 | 45 | 12 | 90 |
| 4 | 60 | 15 | 120 |

De gekozen partygrootte staat vast gedurende het gevecht. Dit zijn testwaarden; gelijke totale HP bewijst geen gelijke moeilijkheid. Twee mobs hebben samen meer acties en kunnen van verschillende kanten aanvallen.

De regels uit proef 01 blijven van toepassing: 2 AP, één offensieve actie, stap 1 AP, draai 1 AP, vrije facing na beweging, melee naar de drie voorste aangrenzende hexen, bondgenoten passeren maar niet op elkaar eindigen, vijanden blokkeren, geen pinning. Front Normal, flank/rug Vulnerable; afgeronde werkelijke schade en de bestaande 25%-Threat-drempel blijven gelden. Een geldige aanval kan vóór een resterende draai plaatsvinden; er komt geen strengere eis om exact recht naar het doelwit te kijken.

Een verslagen mob wordt verwijderd en overgeslagen. Als er nog vijanden leven, blijft de kamer actief. Verkeerde fysieke handelingen vragen herstel; onzekerheid wacht zonder AP-verlies. De maker kan stoppen; koppelingen blijven behouden. Een nieuwe sessie of bordherstart wist de tijdelijke mobregistratie.

## Afbakening en controle

Geen XP, loot, talenten, reddingsactie, extra productiemonstertypes, detectie of dungeonbouw. Geen wijzigingen in CAN, tegelgeometrie, kalibratie-indeling of de zeven tegelcorrecties. Alles blijft RAM; geen NVS-/SD-writes. Geen automatische dependency-installatie, firmware-upload, commit of push.

Gerichte controles: aantallen/profielen als data; 2/3/4 heroes; fysieke capaciteit; afzonderlijke HP/Threat/doelwit; eigenaar/revisie; unieke koppelingen; maximaal één aanval ook bij wisselen van doelwit; correcte verwijdering en winst na de laatste vijand. De echte API-output gaat door de echte telefoon-JavaScript in Node. De hostchecks bewijzen geen ESP32-build, browserlayout of fysieke bordwerking.

Levering: een nieuw, zelfstandig en herhaalbaar Python-script met volledige preflight, externe backup en rollback. Eerst de installatie-uitvoer controleren; daarna volgt de afzonderlijke build/upload- en bordcontrole.

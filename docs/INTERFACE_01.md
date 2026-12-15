# Werkende interface 01 — afbakening

Door Joas goedgekeurd: voorbereiding (hoofdpagina → 1–4 heroes en echte telefoons → dungeonkeuze → bordopstelling), goedgekeurd spelscherm met zoom/pan, facing, beurtvolgorde en onderste skillbar, plus menu/panelen met onbeschikbare functies uitgeschakeld. Bestaande combat blijft; verkenning, patrouilles, XP/talents, save/load en nieuwe inventory-/equipmentregels worden niet uit het prototype gekopieerd. Wireframe02 revisie2 is de vormgevingsbron.

De schermen en partygegevens zijn algemeen; RoomDefinition/EncounterDefinition blijven de bestaande kamer/mobs bepalen. Hero-slot, karakteridentiteit, telefoonbestuurder en fysiek patroon zijn afzonderlijke begrippen. NVS-kalibratie, CAN/Hall, fysieke regels, damage/AP/Threat/initiative en SD-protocol blijven behouden. Koppelen gebeurt buiten gameplay; de sensoren bevestigen echte plaatsing. Geen simulatie van telefoons of fysieke verplaatsingen. De host verdeelt heroes alleen over aangemelde browsers.

Ongeïmplementeerde inventory/gear/talents/save/load staan zichtbaar uitgeschakeld; geen verzonnen HP/XP/progressie. De huidige proef ondersteunt alleen Attack en End Turn, met echte waarden uit de API. Aanvallen vinden pas plaats na een geldige selectie en serveracceptatie. De initiatiefvolgorde verschijnt automatisch bij het bestaande combat-starten; geen nieuwe detectieregel.

Uitvoering: één veilige Python-patch op de bekende122-bestandenbasis (webassets01 boven SD-beheer01, hoofdcommit4bfea7a/main), externe reservekopie, exacte broncontroles en herhaalbaar. Geen dependencies, firmware-upload, commit/push of agents in deze ronde. Host/JS-/installerchecks gescheiden van ESP/telefoon/bordtest.

## Bestanden en verantwoordelijkheden

| Onderdeel | Werking |
| --- | --- |
| `GameSession` en sessie-API | Karakter-ID los van actor-ID, unieke selectie van 1–4 heroes en geregistreerde eigenaren; volledige validatie vóór wijzigen. |
| `session.js` / `combat.js` | Bestaande statevalidatie en echte HTTP-acties, zonder de oude technische panelen. |
| `pregame.js` | Hoofdpagina, party- en dungeonkeuze, koppelscherm en behoud van gelijke party bij teruggaan. |
| `app.js` | Live header/HUD/target/Attack, eigen-hero-selector, menu en uitleg bij lang indrukken. |
| `board.js` / `camera.js` | Gedeelde hexkamer, echte waarnemingen/HP/facing, zoom/pan zonder spelposities te veranderen. |

## Gebruik na installeren en flashen

1. Open op elke deelnemende browser `/` op de bord-wifi en ververs de pagina. De browser meldt zich aan met dezelfde bestaande lokale key als SD-beheer. Iedere browser krijgt Player 1–4; de host ziet de aangemelde spelers in de partykeuze. De registratie is RAM-only en bewijst niet dat iedere geregistreerde browser op dit moment online is.
2. New Game → kies 1–4 van Brakk/Veyra/Nim/Orren → wijs iedere gekozen hero aan een aangemelde Player toe → Choose Dungeon → First Dungeon → Board Setup. De eerste dungeon gebruikt deze ronde de bestaande proefkamer; Next Dungeon is niet beschikbaar. Een tweede browser kiest Join Game / Continue Setup en koppelt de eigen toegewezen heroes. Een browser kan meerdere heroes bedienen.
3. Link de heroes en monsterstukken met de bestaande herkenning: Link piece, fysiek plaatsen, tegel selecteren, bevestigen. De host koppelt de monsters. Enter Dungeon blijft geblokkeerd bij onzekere/ontbrekende/dubbele of extra stukken. De host start de bestaande combat, inclusief de bestaande initiatiefworp.

Op het spelscherm kies je een eigen hero via het bord of de naamknoppen boven de skillbar. Je mag een andere eigen hero bekijken; alleen de actieve hero kan handelen. De beurtvolgorde gebruikt iconen bovenaan. Facing volgt de echte meting. Fysieke beweging en draaien blijven op het bord; er zijn geen Move/Turn-knoppen. Een korte tik op Attack selecteert deze; daarna valt een tik op een geldig enemy-doel aan. Lang indrukken geeft uitleg en voert geen aanval uit. Schade/AP/defence/Threat/initiative/AI blijven uit de bestaande motor komen.

Menu bevat Return, Full Screen, Board Settings, End Game en SD Files. Board Settings bevat de bestaande read-only kalibratiestatus en eenvoudige LED-/pieptests, buiten de speelweergave. Save/Load/Volume en Inventory/Gear/Talents zijn uitgeschakeld omdat hun achterliggende systemen nog niet bestaan. Menu pauzeert de gedeelde servercombat niet; andere spelers en de server kunnen doorgaan.

De nieuwe sprite `fighting-stick-01.webp` is 4.088 bytes, 128×128, uit het bestaande goedgekeurde Fighting Stick-beeld. Upload het bestand uit SD-pakket03 via `/maintenance` naar `/rpg/images`. Pakket03 bevat ook de ongewijzigde compacte Brakk en achtergrond, zodat één selectie voldoende is. Alle afbeeldingen blijven op SD; geen filesystemupload of nieuwe generatie. De oorspronkelijke Fighting Stick-PNG staat bewaard bij het goedgekeurde wireframe en als opgeslagen bronbeeld; manifest vermeldt bron-SHA en Library-ID. Bij ontbreken van de sprite blijft een eenvoudig bestaand stick-symbool zichtbaar.

## Versie- en controlegrens

Bronbasis: de bekende lokale webassets01 boven SD-beheer01, bordinterface01 en combatproef02 op RPG main-checkpoint `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`. Het installatiescript controleert alle 122 bekende uitgangsbestanden. Het voert geen Git-synchronisatie, build, flash, SD- of NVS-write uit.

Voor deze ronde worden native host-/API-tests en Node-UI-tests gebruikt met de echte native API-snapshots. De tests dekken arbitraire karakterkeuze, eigenaarschap, strikte invoer, stale verzoeken, fysiek bevestigd bewegen/draaien, hero-inspectie zonder acties buiten de beurt, target versus aanval, lang indrukken, offline blokkering en terugnavigatie zonder verlies van links. Een aparte installertest controleert weigeren bij onverwachte bron, backups, rollback en herhaalbaarheid. Geen native ESP32-build, echte browserlayout-/multitouchtest of fysieke bordtest voor interface01 uitgevoerd tijdens deze levering; die volgen op het apparaat van Joas. De bestaande SD-mount en meervoudige upload zijn eerder door Joas bevestigd.

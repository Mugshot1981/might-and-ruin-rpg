# Kamerproef 01 — referentiestatus

Vastgelegd op 7 december 2026 na Joas' expliciete goedkeuring van de stijl.

## Wat is goedgekeurd?

De materialen, kleurstelling, lettertypen, metalen kaders en landscape-compositie van [kamerproef 01](kamerproef_01.html) vormen de vaste visuele basis voor de RPG-interface. De kamerweergave is de hoofdweergave op de telefoon. Het skillpaneel en het bord moeten samen leesbaar blijven.

De goedgekeurde [Brakk-avatar](../../assets/art-reference/brakk_avatar_01.png) gebruikt de rustige, alerte expressie, het bestaande hexkader en de rode herkenningsrand. Een dynamische HP-balk zonder cijfers hoort onder de digitale avatar. De exacte waarden staan in het grotere heropaneel.

## Twee uitzonderingen — niet overnemen uit deze HTML

1. **Kamergeometrie:** de HTML tekent nog een vrij gevormde, grotendeels rechthoekige kamer met een raster daaroverheen. Besloten is dat volledige vloerhexen de kamer vormen, met buitenmuren langs de hexranden en openingen op de aansluitingen. Een kamer kan minder of meer dan 37 hexen bevatten en blijft op hetzelfde raster aansluiten.
2. **Tegelmarkering:** Joas meldde een vierkant blauw vlak bij aanraken/aanklikken. Focus en selectie moeten de zeshoek volgen. De precieze oorzaak en de oplossing zijn nog niet getest.

Deze HTML blijft exact bewaard als versie 01. De uitzonderingen zijn afspraken voor de volgende implementatie; dit pakket bouwt of repareert ze niet. Gebruik daarom altijd samen met [STYLE_GUIDE.md](../STYLE_GUIDE.md).

## Bestandidentiteit

| Bestand | Grootte | SHA256 |
| --- | --- | --- |
| `kamerproef_01.html` | 6.699.952 bytes | `e364b51eec267f81c82b2d5e3978e74a0cd53bdee6e2a20eaa5b58cd6b7a6042` |
| `../../assets/art-reference/brakk_avatar_01.png` | 1.952.836 bytes | `fb4e453fc8e33085d2658ffe8f61e249d88e61226ca2c10c4aea482e15a93810` |

De HTML bevat de avatar en benodigde beelden/fonts al ingesloten. De aparte PNG is dezelfde ongewijzigde afbeelding, bedoeld als visuele artreferentie. Originele lettertypen en hun OFL-licenties zijn in de HTML opgenomen. Bij een afwijkende checksum eerst vaststellen welke versie bedoeld is; geen stilzwijgende vervanging van de referentie.

## Wat legt deze proef niet vast?

- Het definitieve thema, de lore of de indeling van dungeon 1.
- HP-schaal, damage, XP of andere voorbeeldgetallen als spelregels.
- De overige drie avataruitsneden, hun exacte herkenningskleuren of monsterart.
- Definitieve energy-, inventory-, talentboom- of andere nog niet ontworpen componenten.
- Een werkende ESP-interface of een correctie van de draaiende firmware.

Het bestand is een losse weergaveproef zonder ESP-verbinding. Er wordt geen gamevoortgang opgeslagen.

## Herkomst en controles

De Brakk-avatar is na de oorspronkelijke Duskborn-master afgeleid, vervolgens ontdaan van pijl en H1-plaatje en aangepast naar een alerte uitdrukking. Joas bevestigde deze versie met “ja beter”. De brede grijnsvariant en oudere H1-/pijlversies zijn geen huidige Brakk-avatarreferentie.

De tegelcoördinaten in de HTML zijn afgeleid van `src/bord.cpp` in de lokaal geleverde combatproef 02 op basis van GitHub-checkpoint `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`. De fysieke bordgeometrie is niet gewijzigd.

Tijdens voorbereiding van de proef zijn acht bron-/modelcontroles uitgevoerd. Browsercontrole toonde de kamer en HP-weergave en bevestigde tegelinformatie en HP-wisseling. Landscape-weergaven van 844×390 en 667×320 CSS-pixels zijn visueel gecontroleerd. De onderste tegel en beide skillvoorbeelden bleven zichtbaar na aanpassing van de proefindeling. Dit zijn browsercontroles; de twee later afgesproken correcties en de werking op een echte telefoon/fysiek bord zijn hiermee niet getest.

Dit referentiepakket is documentatie, geen firmware- of UI-installatie. De installer voert geen build, upload, commit of push uit.

## Latere productie-implementatie: bordinterface 01

De historische HTML en de checksums hierboven zijn behouden. De hexkamer en hexvormige selectie zijn nu afzonderlijk geïmplementeerd in de productie-UI. De gedeelde bestanden en controlegrenzen staan in [BOARD_UI_01.md](../BOARD_UI_01.md). Dit is nog geen bewijs dat deze firmware op het fysieke bord draait.


## Later approved Brakk UI01 reference

[brakk_ui_01.png](brakk_ui_01.png) is Joas's approved personal skill-panel concept
from 12 December 2026, with the three top tabs, fixed own hero, compact turn order,
contextual enemy card, six icon positions and separate End Turn. Read
[the scope](../BRAKK_UI_01.md) and the latest Style Guide section. It supersedes
the earlier Brakk combat layout only. The original HTML/master identities above
are unchanged; the new concept is documentation, not embedded runtime media.

SHA256: `8dff6071180a631d826f68139cbfd4af0603e2e5574782f6bc544b9f45eebeec`.


## Approved Inventory02 interactive reference

[inventory_preview_02.html](inventory_preview_02.html) was approved by Joas on14 December2026 after correcting the background to a universal anonymous body guide. SHA256: `6e8f30530f986a70a1360c279be618d155e2a525dd9555732949520c40814a24`. This is the visual/interaction reference for [Inventory02](../BRAKK_INVENTORY_02.md), with anatomical14gear slots,10bag cells, painted rims, drag, Ward and a centered money pouch notice. It does not replace Brakk's avatar or the historical room reference; its local model and review buttons are not production features. Runtime uses real engine state/transactions and the existing app chrome.

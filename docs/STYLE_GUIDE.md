# Might & Ruin RPG — stijloverzicht

Vastlegging 02 · 7 december 2026 · goedgekeurde visuele basis.

Joas heeft de stijl van kamerproef 01 goedgekeurd: “de weergave is heel goed alles is in orde in deze stijl”, gevolgd door “ja deze stijl is goedgekeurd”. De precieze grens tussen goedgekeurde vormgeving en nog te corrigeren gedrag staat hieronder. Deze vastlegging past de draaiende telefooninterface niet automatisch aan.

## Verplichte referenties

| Referentie | Gebruik |
| --- | --- |
| [Kamerproef 01](style-reference/kamerproef_01.html) | Exacte referentie voor de goedgekeurde materialen, kleuren, lettertypen, kaders en landscape-compositie. |
| [Status en uitzonderingen](style-reference/REFERENCE_STATUS.md) | Lees vóór overname van de proef: kamergrenzen en tegelmarkering vragen de afgesproken correcties. |
| [Artgids](ART_DIRECTION.md) | Identiteit en beeldstijl van de vier Duskborn en de goedgekeurde Brakk-avatar. |
| [Brakk-avatar 01](../assets/art-reference/brakk_avatar_01.png) | Exact goedgekeurde alerte Brakk, zonder vaste tekst of pijl. |
| [Duskborn-master 01](../assets/art-reference/duskborn_master_01.png) | Goedgekeurde gezamenlijke karakterreferentie; blijft behouden. |

De HTML is een zelfstandig, offline referentiebestand. Beelden, lettertypen en fontlicenties zitten erin. Het is geen nieuwe productie-interface. De PNG en HTML worden ongewijzigd bewaard; hun controlesommen staan bij de referentiestatus.

## Landscape en schermindeling

- Alle pagina’s benutten de beschikbare telefoonruimte in landschapsstand.
- Tijdens spelen is de dungeonruimte met het fysieke bord de hoofdweergave. Spelers moeten de kamer, doorgangen, obstakels en zichtbare objecten op de telefoon kunnen begrijpen.
- Het skillpaneel laat voldoende ruimte over om het bord te bekijken. De actieve eigen hero toont zijn skills; andere eigen heroes kunnen worden bekeken zonder buiten hun beurt te handelen.
- De getoonde kamerproef is de visuele maatstaf voor deze samenhang. Een nieuwe pagina gebruikt dezelfde vormtaal, ook als zij een andere functie heeft.
- Onderbreek de ruimteweergave niet met onnodige lagen of extra handelingen. Nieuw gedrag en nieuwe schermen worden eerst afgebakend besproken.

## Materialen en vormtaal

- Donkere blauwgrijze steen en leer vormen de ondergrond.
- Staal/ijzer, koper en brons vormen de kaders en accenten.
- Warme lichte tekst blijft leesbaar op de donkere ondergronden.
- Kaders hebben duidelijke binnenranden, afgeschuinde details en terughoudende bevestigingen. Volg de exacte referentie bij twijfel over de afwerking.
- Het gezicht, de ruimte en spelinformatie moeten op de gebruikte schaal herkenbaar blijven. Decoratie mag die informatie niet verdringen.

## Kamers bestaan uit hexen

Het hexraster bepaalt de vorm van de dungeonruimte. Een willekeurige rechthoekige kamer met een later toegevoegd raster is niet het afgesproken kamerontwerp.

- Bouw de begaanbare ruimte op uit volledige aansluitende vloerhexen.
- Laat de buitenmuren de buitenranden van deze hexen volgen.
- Plaats deuropeningen op de aansluitingen tussen hexen.
- Een kamer kan minder of meer dan 37 hexen bevatten. Buiten het actuele fysieke bord loopt hetzelfde raster door.
- De 37 weergegeven bordtegels blijven gekoppeld aan de canonieke geometrie en tegelnummering van het fysieke bord. Verander de fysieke bordgeometrie niet om een afbeelding passend te maken.
- Tekening, plaatsingsinformatie en de betekenis van vloer/muur/object moeten dezelfde kamerindeling gebruiken. Een getekende muur of opening mag geen andere plek suggereren dan de bijbehorende spelinformatie.

De precieze verplaatsing naar volgende bordgedeelten valt buiten deze stijlvastlegging. Het eerste dungeonthema staat open.

## Aanklikken, focus en selectie

Een tegelmarkering volgt uitsluitend de zeshoek van die tegel. Dit geldt ook voor toetsenbordfocus en de markering die een telefoonbrowser na aanraken toont. Een vierkant blauw vlak of rechthoekige focusrand rond een hex is afgekeurd.

Kamerproef 01 is ouder dan dit besluit. Joas meldde daarin de vierkante blauwe klikmarkering. De precieze browseroorzaak en de oplossing zijn nog niet getest. Kopieer de betreffende focus-/selectieafhandeling niet blind uit het referentiebestand.

## Digitale avatars en HP

- Gebruik het hoofd en bovenlichaam in een herkenbaar hexkader. Brakk-avatar 01 is hiervoor de goedgekeurde concrete referentie.
- De rode herkenningsrand van deze Brakk-uitwerking is goedgekeurd. De overige drie avatars en hun exacte herkenningskleuren moeten nog worden uitgewerkt.
- De digitale avatar bevat geen ingebakken H1-label, richtingspijl of HP-getallen. De bronafbeelding blijft zonder vaste pijl; de interface tekent volgens het latere expliciete besluit een aparte dynamische facingpijl uit de metingen.
- Onder de avatar tekent de interface een dynamische HP-balk zonder cijfers. De balk is een apart UI-element en geen onderdeel van de PNG.
- Exacte huidige/maximale HP staan in het grotere heropaneel. Het bordtegelontwerp is daardoor onafhankelijk van het aantal cijfers in de HP-waarden.
- De voorbeeldwaarden 1.250 / 2.000 en 240 uit de proef leggen geen HP-schaal of spelbalans vast.
- Brakk heeft een alerte, rustige en vastberaden uitdrukking. Zijn eerdere brede ontspannen grijns is voor deze avatar vervangen; de oorspronkelijke gezamenlijke master blijft als historisch goedgekeurde karakterreferentie bestaan.

## Lettertypen en referentiematen

De combinatie uit de goedgekeurde kamerproef is de basis:

| Functie | Lettertype | Gewicht / referentie |
| --- | --- | --- |
| Titels en hero-naam | Cinzel | Titels 700; het ingesloten bestand ondersteunt 400–900. |
| Leestekst en bediening | Alegreya Sans | Regulier 400, nadruk/bediening 700. |
| Basis leestekst | Alegreya Sans | 18 px in de referentie. |
| Labels en aanvullende uitleg | Alegreya Sans | 14 px in de referentie. |
| Skillnamen | Alegreya Sans | 17 px, gewicht 700 in de referentie. |
| Scherm-/hero-titels | Cinzel | Contextafhankelijk; onder meer 17–25 px in de referentie, aangepast aan schermhoogte. |

De HTML bevat de originele TTF-bestanden en SIL Open Font License 1.1. Voor de app moeten dezelfde fonts lokaal worden meegeleverd, zonder afhankelijkheid van internet. Deze vastlegging installeert ze nog niet in de app.

Gebruik de referentiematen als gezamenlijke basis. Nieuw schermgedrag of een afwijkende schaal vraagt controle op de daadwerkelijk gebruikte telefoons. De optioneel zichtbare kleine tegelnummering uit de proef is aanvullende bordmetadata, geen standaardmaat voor bedieningstekst.

## Gedeelde kleurwaarden

Deze waarden komen letterlijk uit de goedgekeurde kamerproef:

| Functie in deze referentie | Waarde |
| --- | --- |
| Primaire tekst | `#EEE7D9` |
| Gedempte tekst | `#C0B5A3` |
| Brons | `#BC915C` |
| Warm licht accent | `#E4C185` |
| Donker ijzer | `#172126` |
| Donkere basisachtergrond | `#0B1216` |
| Brakk-identiteitsaccent in de UI | `#F13E32` |
| HP-balk, gezond/gewond | `#83C393` |
| HP-balk, kritieke voorbeeldstand | `#EEAA56` |

De geschilderde rode rand zelf is onderdeel van de exacte avatar-PNG en bevat kleurnuances. De genoemde UI-accentwaarde vervangt het beeld niet.

Identiteit, actieve beurt, selectie, geldig doel, waarschuwing en fout zijn verschillende betekenissen. De volledige kleur-/symbooltoewijzing hiervoor is nog niet uitgewerkt. Maak de nog open kleuren niet definitief op basis van oude stijlproef 01. Een herkenningskleur bepaalt geen archetype of talentrichting.

## Componenten en gedeeld gebruik

De goedgekeurde proef bepaalt de visuele basis voor nieuwe UI-onderdelen. Skills, inventory, talentboom, energyweergave, foutvensters en andere nog niet uitgewerkte toestanden moeten apart worden uitgewerkt binnen deze stijl.

Bij de latere app-implementatie gebruiken pagina’s één gedeeld stylesheet en herbruikbare componenten voor de afgesproken vormgeving. Kleuren, lettertypen, kaders en componenttoestanden worden daar gezamenlijk beheerd. Deze documentatiestap maakt die productiecomponenten nog niet en verandert de bestaande technische proefinterface niet.

Werkwijze vóór iedere UI-wijziging:

1. Lees deze gids en de status/uitzonderingen van de kamerproef. Bekijk de visuele referentie op de relevante schaal.
2. Gebruik de bestaande gedeelde stijlwaarden en onderdelen. Lees bij art ook de artgids en bekijk de juiste master/avatar.
3. Bespreek een noodzakelijke afwijking vóór uitwerking; een nieuw voorstel is geen stilzwijgende nieuwe standaard.
4. Controleer het resultaat tegen de referentie in landschapsstand, inclusief de ruimte die overblijft voor het bord en de bediening.
5. Vermeld afzonderlijk wat is gecontroleerd in broncode, browser, echte telefoon en fysiek bord.

## Bronnen en versiegrens

De eerder gebruikte wargamebeelden staan in de aangewezen [Drive-map](https://drive.google.com/drive/folders/1ZCjhmKZhpXFIKwB68KnQJxD8-utBkok8?usp=drive_link). `target_background.webp`, `button_frame.webp` en `mission_frame.webp` blijven materiaalreferenties. Voor karakterillustraties zijn de goedgekeurde Duskborn-master en Brakk-avatar leidend.

GitHub `Mugshot1981/might-and-ruin-rpg`, branch `main`, is bij voorbereiding van deze vastlegging gecontroleerd op `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`. De daarna lokaal geïnstalleerde combatproef 02 en artreferentie 01 zijn leidend voor de bekende lokale projectafspraken. Dit document maakt geen uitspraak dat de lokaal gewijzigde code al op GitHub staat.

De kamerproef is in de browser bekeken op 844×390 en 667×320 CSS-pixels en daarna door Joas op stijl goedgekeurd. Daarmee is geen volledige test op iedere telefoon of een fysieke bordtest aangetoond. De gemelde tegelmarkering en nieuwe kamergeometrie moeten bij implementatie nog worden gecontroleerd.

## Implementatiestatus — bordinterface 01

De oorspronkelijke vastlegging hierboven beschrijft de referentieversie. Bordinterface 01 implementeert deze vormtaal nu in `phone-ui/style.css`, de landscape-indeling in `board.css`, de gedeelde kamerweergave in `room.js` en hero-/HP-presentatie in `ui.js`. Originele fonts, steenmateriaal en Brakk-avatar worden offline ingebed. Gebruik deze gedeelde bestanden bij volgende schermen.

De kamer bestaat in de productiecode uit volledige hexen; vloer en plaatsingsmasker komen uit dezelfde `RoomDefinition`. Selectie/focus gebruiken een hexpolygoon en de standaard rechthoekige tap-/focusmarkering is daar onderdrukt. Browsercontrole op 844×390 en 667×320 is uitgevoerd; controle op de echte telefoon en het bord volgt nog. De bewaarde `kamerproef_01.html` is niet aangepast en blijft de twee historische uitzonderingen bevatten. Zie [BOARD_UI_01.md](BOARD_UI_01.md).

## Compacte productie-assets 01

De goedgekeurde bronafbeeldingen blijven ongewijzigd. De UI gebruikt nu Brakk als transparante WebP van 256×256 en het steenmateriaal als WebP van 1280×720, beide vanaf SD. De bron, exportinstellingen en checksums staan in `phone-ui/assets/manifest.json`. Dit is technische optimalisatie van bestaande beelden, geen nieuwe art- of stijlafspraak. De uitsnede voor het metalen schermkader gebruikt dezelfde relatieve bronpositie; de zichtbare kaderbreedte en schermindeling veranderen niet. Zie [WEBASSETS_01.md](WEBASSETS_01.md) voor de maten, bestanden en controlegrenzen.

## Huidige interface 01

De door Joas goedgekeurde layout van wireframe02 revisie2 wordt nu gebruikt voor de werkende interface: voorbereiding vóór spelen, de kamer als hoofdweergave, compacte beurtvolgorde en onderste skillbar, met menu en instellingen op aanvraag. Dit verandert de artreferenties, kleuren of personage-identiteiten niet. Dynamic facing is een afzonderlijk UI-element, geen wijziging in de goedgekeurde PNG. Niet geïmplementeerde ontwikkeling/inventory/save-functies worden niet gevuld met voorbeeldgegevens. Zie [INTERFACE_01.md](INTERFACE_01.md) voor de functionele grens en controleversies.

## Interface 02 — correcties

De gedeelde spelers-/characterkeuze hergebruikt de bestaande flowpanelen, hero-kaarten, knoppen en lettertypen. De vaste fysieke heropatronen bepalen geen talentrichting of nieuwe avatarstijl. Schadecijfers verschijnen als bestaande floating-damage-tekst bij de getroffen hex, met grootte naar werkelijk schadebedrag. Fullscreen is rechtstreeks bereikbaar op de headers; dit wijzigt de kamerindeling niet. Zie [INTERFACE_02.md](INTERFACE_02.md) voor de besluiten en testgrens.

## Board Boss Trial 01 — later presentation decision

For the RPG boss trial, the phone is a personal skill panel and displays no dungeon board, moving avatars or HP. HP appears on all physical unit hexes only when Health is requested. Skill icons and English labels remain fixed; cooldowns are radial grayscale reveals without countdown text. Hold opens skill details. Materials, palette, fonts and original reference assets above remain the visual basis. This explicit later decision supersedes the historical room-centric gameplay layout for this trial; the historical HTML stays unchanged.

## Boss Trial 02 — later explicit playtest decision

All three units now have fixed phone HP cards with numbers and bars. Large floating damage/healing and a gold critical treatment are part of the feedback; no digital board is restored. The Health button is removed. One-phone quick placement replaces the lobby in this trial. Veyra and Solar portraits match the approved hex framing and painterly references. Every portrait/skill image remains on SD, never embedded in firmware. This later explicit user decision supersedes Boss01 presentation rules above. Materials, fonts, baseline palette and historical reference HTML remain unchanged. See BOSS_TRIAL_02.md.


## Brakk UI01 — later approved character-panel layout

Joas approved the six-icon personal panel with Combat / Inventory / Talents on
12 December 2026. See [BRAKK_UI_01.md](BRAKK_UI_01.md) and the exact
[approved concept](style-reference/brakk_ui_01.png). For Brakk combat the own hero
has the fixed left anchor, round/NOW/NEXT order stays above, enemy HP/announced
skill stays in a smaller right card, and End Turn is a separate compact button.
Six equally sized icon positions replace expanding text cards. Normal names
are in help/accessibility; active STRIKE/SLAM remain visible. Branding is omitted
from this combat header. Inventory/Talents are disabled until separately built.

Materials, palette, local fonts, art identity and SD-only game media are
unchanged. This decision is scoped to the current Brakk presentation; the
historical HTML and other game layouts stay available. The concept is a visual
reference, not proof of rendered phone appearance. Its SHA256 is
`8dff6071180a631d826f68139cbfd4af0603e2e5574782f6bc544b9f45eebeec`.


## Inventory02 — later approved equipment view

Joas approved the interactive Inventory02 on14 December2026. See [the decision](BRAKK_INVENTORY_02.md) and [the exact approved preview](style-reference/inventory_preview_02.html), SHA256 `6e8f30530f986a70a1360c279be618d155e2a525dd9555732949520c40814a24`. This supersedes Equipment01's inventory table and block silhouette. Equipment left and bag right use anatomical slots over a universal anonymous faceless pewter body, painted dark bronze rims, original item icons, shared stone/colors/fonts and actual stats. The body is not a hero portrait. Character identity remains in the existing navigation.

Tap inspects; drag moves to the exact compatible destination with a warm valid-target light. The actual enemy/recovery instruction docks beneath the bag during Inventory so the full equipment guide remains visible. The same brief real gold notice is centered with a money pouch. The saved preview's local model, fake review controls and mock navigation are documentation only. Production keeps existing navigation and server authority. The historical room/avatar references remain unchanged.


## Loot01 — later approved rarity palette

The approved18loot icons and Junkgray/Commonwhite/Uncommonlightgreen/Rareblue/
Epiccrimson/Legendaryivorygold override earlier proposed copper/teal quality
colors. Exact hex values: #8c9297/#f4f4f4/#a4db83/#5d9fea/#d64a60/#f2dfb2.
Use shared quality variables on names, occupied painted rims and actual item
receipts. Empty slots keep dark bronze. Art stays unframed, original painterly
RGBA128WebP on SD; keep the approved anatomical Inventory02 body/layout. See
BRAKK_LOOT_01.md and assets/art-reference/raider-loot-01/manifest.json.

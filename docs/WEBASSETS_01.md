# Compacte webassets 01

Joas heeft de kleinere WebP-avatar en optimalisatie van de achtergrond goedgekeurd. Dit is een mechanische formaat-/resolutieconversie. Gezicht, uitsnede, tekenstijl, transparantie en de bestaande compositie blijven afkomstig van dezelfde goedgekeurde beelden; er is geen nieuwe generatie uitgevoerd.

## Bestanden

| Gebruik | Bewaarde originele bron | UI-export op SD | Resolutie export | Bestandsgrootte |
| --- | --- | --- | --- | --- |
| Brakk | `assets/art-reference/brakk_avatar_01.png`, 1254×1254, 1.952.836 bytes | `/rpg/images/brakk-01.webp` | 256×256, met alpha | 24.934 bytes |
| Steen/kader | `phone-ui/assets/stone-01.webp`, 1672×941, 244.560 bytes | `/rpg/images/stone-02.webp` | 1280×720 | 148.068 bytes |

Samen: van 2.197.396 naar 173.002 bytes, 92,13% minder. Dit zijn bestandsmaten; daadwerkelijke Wi-Fi-overdracht en browserweergave zijn aparte controles. Brakk wordt in de huidige hero-info op maximaal 51 CSS-pixels getoond en als avatar op de hexen. De scherpte bij toekomstige grotere portretten of sterke zoom moet opnieuw worden beoordeeld; daarvoor blijft de originele PNG beschikbaar.

De nieuwe exports staan onder `phone-ui/assets/`. De actuele HTTP-aliassen zijn `/assets/brakk-01.webp` en `/assets/stone-02.webp`. Beide worden uit `/rpg/images/` gestreamd; zij worden niet in de firmware ingebed. De bestaande SD-beheerpagina, uploadcontrole, fonts, spelregels en herkenning wijzigen niet.

## Metalen schermrand

De achtergrond wordt door `board.css` ook gebruikt als CSS border-image met middenvulling. De oude uitsnede was 68 bronpixels bij een bestand van 1672×941 pixels. Na verkleinen mag niet opnieuw blind 68 worden afgesneden: dat zou de zichtbare kaders veranderen.

Dezelfde bronverhouding is daarom uitgedrukt als `7.226355% 4.066986%` (verticaal/horizontaal). De bestaande zichtbare kaderbreedtes van 9/7/6 CSS-pixels blijven ongewijzigd. Het formaat, de verhouding en de resolutie van het fysieke 37-tegelbord veranderen niet.

## Export en controle

Brakk: ImageMagick, Lanczos naar 256×256, WebP quality90, method6, alpha-quality100, sharp-yuv. Achtergrond: Lanczos naar maximaal 1280 pixels breed, WebP quality78, method6. Bestanden zijn ontdaan van niet benodigde metadata. Brongegevens, exportinstellingen en exacte SHA256 staan in `phone-ui/assets/manifest.json`.

De bronbeelden, Duskborn-master en historische kamerproef zijn byte-identiek gecontroleerd. De WebPs zijn geopend en visueel bekeken. Afmetingen en alpha zijn apart gedecodeerd; de transparantierand blijft behouden. Deze checks vervangen geen weergavecontrole op de telefoon. API-checks controleren de nieuwe bestandsroutes en `image/webp`; bestaande bord-/combat-/UI-checks blijven aanwezig. Geen nieuwe ESP32-build of flash in deze levering.

## Installatievolgorde

1. Pas `might_and_ruin_rpg_webassets_01.py` toe op de bekende RPG-bron met geïnstalleerd SD-beheer 01. Het script controleert de 119 bekende uitgangsbestanden, bewaart vervangingen buiten de projectmap en voert geen build, flash, SD-write, commit of push uit.
2. Bouw en upload de firmware via de bestaande RPG-configuratie. Er is geen filesystemupload nodig.
3. Pak `might_and_ruin_rpg_sd_startbestanden_02.zip` uit, open `/maintenance` op de bord-wifi en upload **brakk-01.webp** en **stone-02.webp** samen naar `/rpg/images`. Wacht op **Complete · verified** en ververs daarna het spelscherm. Gebruik het nieuwe pakket; het oude pakket 01 bevat de grote PNG en wordt niet meer door deze UI gebruikt.

Eerder geüploade bestanden worden niet automatisch verwijderd. De patch verandert uitsluitend de actieve assetverwijzingen en voegt de compacte bestanden toe aan de repository. De overige art, toekomstige heroes en spelinhoud blijven buiten deze stap.

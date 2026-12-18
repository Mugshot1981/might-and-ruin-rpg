# Sandbox02 — verificatie van de levering

16 december2026. Exacte uitgangsbron:494bestanden Sandbox01 op RPG main
`42c5ad2b31068d8730cecaad2ec9941d3d331658`; alle494SHA256waarden zijn vooraf
vergeleken met de geïsoleerde onveranderde uitgangskopie.

## Software

`python3 tools/check_host.py` slaagt met de echte productiemodules, C++11,
`-Wall -Wextra -Werror`, de gesimuleerde sensor-/HTTP-grens en Node op werkelijke
API-snapshots. De tests voeren de nieuwe vijanden via de gedeelde Dungeon-engine uit;
er is geen tweede Sandbox-damage- of spellimplementatie.

De nieuwe controles staan in sandbox_levels_http/ui, sandbox_level_effects,
sandbox_weapons_http/ui, venomweaver_http/ui, hive_combat en burrower/http/ui.
Zij bewijzen persoonlijke levelbudgetten en talentreset, live wapentransacties
met oorspronkelijke aanvalspower, alle vier zichtbare monstertypes,
Venom-spit/plas/buff en de echte Burrower-voetcyclus. De bestaande tests voor
Dungeon, alle heldenskills, equipregels, eerste hit, loot, audio/volume, SKIP,
streaming, ontbrekende/onjuiste sensoren en behouden interne spelvormen blijven.

AddressSanitizer en UndefinedBehaviorSanitizer slagen voor de Hive- en
Burrower-kerncases. Een aangetoonde actor0-fout bij de laatste hero die door gif
neerging is opgelost. Werkelijke Faultline/Aftershock raakt een ondergrondse
Burrower niet; diens oude hex is beloopbaar, boog/Sunlance kiezen hem niet,
een bezette opduikhex stelt uit en echt wegbewegen voorkomt de uitval.
Lekdetectie staat uit vanwege de executorbeperking; dit meet geen ESP32-RAM.

De ledtest faalt als de echte waarschuwingdispatch bewust uit een testkopie wordt
weggelaten. De aanvalsgeluidtest faalt als een gewone Burrower-hit zowel de
insect-plus-hitketen als een tweede standaardhit afspeelt. Deze productiefout
is verholpen zonder audio-driver/mixer/media te veranderen.

## Veilig installatiescript

26 afzonderlijke controles slagen: payloadinhoud, read-only preflight,
complete installatie/geverifieerde externe backups/behoud van bestandsrechten,
idempotentie, bekende gedeeltelijke toepassing, onverwacht laatste doelbestand,
gewijzigde hardware, onbekende runtimecode, nieuwbestandconflict, symlinks,
map in plaats van bestand, verkeerde branch/commit/repository, backup binnen
het project, schrijffout met rollback, backupfout vóór projectwrites,
concurrente wijziging tijdens backup, conflictveilig herstel, kapot payload,
ontbrekende Git-identiteit, SSH-origin, echte standaloneCLI met uitsluitend
read-only Git-antwoorden, ontbrekend hardwarebestand en beschadigde backup.
De geïnstalleerde doelbestanden worden bytegelijk met de geteste bron vergeleken;
alle ongewijzigde uitgangsbestanden behouden hun SHA256.

## Grenzen

Native browsercontrole is in deze executor niet beschikbaar: de Chromium-launcher
verwijst naar een ontbrekende browserbinary en Slicer heeft geen bruikbare display;
de aanwezige offscreenQt-plugin is incompatibel. De echte productie-JavaScript
is getest met de bestaande DOM/HTTP-harness. Landscape-weergave en touchgedrag op
de telefoon vragen fysieke acceptatie; er is geen nieuwe native-layoutclaim.

Geen dependencies, agents, commits/pushes, ESP32build/flash, fysiekeSD/NVS-writes
of echte bord-/telefoon-/Wi-Fi-/audioacceptatie uitgevoerd. Alle oorspronkelijke
media, hardware, herkenning, geometrie, CAN, kalibratie en laagste drivers blijven
byte-identiek. Bestaande Dungeon03-media zijn voldoende.

Eerste fysieke controle: de actieve Burrower geeft LIFT voor de werkelijk
geplaatste voet en later PLACE met een cyan doelhex en witte facing-led; na
terugplaatsen van diezelfde voet gaat het gevecht verder. Zie SANDBOX_02.md.

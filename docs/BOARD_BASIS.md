# RPG-bordbasis 01

## Afgesproken resultaat

Een zelfstandig PlatformIO-project naast de bestaande wargame. Het leest de bestaande 37-tegelhardware uit, toont fysieke patronen, tegel en facing op de telefoon en biedt een ledtest en een korte geluidstest. Spelregels en karakterontwikkeling worden later op deze waarnemingen aangesloten.

De bordlaag bepaalt wat fysiek is waargenomen. Zij bepaalt geen AP, eigendom, bondgenootschap, toegestane spelbeweging of schade.

## Bron en behoud

Bron: Mugshot1981/might-and-ruin, main, bbfde4713f38811cacac7ccd6df9275e56e1a64e.
Het bestaande CAN-protocol, de bedrading, tegelgeometrie, ledvolgorde, meetcorrectie voor T02 en herkenningsdrempels blijven behouden. De aanwezige MINI-firmware blijft het uitgangspunt; deze levering bevat geen MINI-firmware.

Herstel tegelcorrecties 01: de correcties voor T1, T3, T13, T16, T21, T30 en T36 uit `src/spelcontroller.cpp::corrigeerTegelHerkenning` ontbraken in de eerste bordbasis. Dezelfde berekeningen staan nu in `src/tile_corrections.cpp` en worden na `leesTegelDelta` en vóór rustdetectie en patroonherkenning toegepast. Dit zijn algemene fysieke bordcorrecties. T02 blijft uitsluitend in `src/sensoren.cpp` gecorrigeerd. NVS-gegevens worden hierbij niet gewijzigd. De werking op het fysieke bord moet na build en upload worden gecontroleerd.

Kalibratie wordt uitsluitend gelezen uit hexcal37. Versie 4 (twaalf patronen) en versie 3 (zes patronen) worden herkend. Het project schrijft of wist geen NVS-kalibratie. RPG-karakters zullen later apart aan fysieke patronen worden gekoppeld. Een patroonnummer is geen uniek karakter-ID.

## Eerste controle

Na een later afgesproken build/upload: zet een bestaand gekalibreerd speelstuk neer, draai het en verplaats het. Het uitleesscherm moet na de bestaande rusttijd van 500 ms hetzelfde patroon op de juiste tegel en met de juiste facing tonen. Verouderde CAN-metingen moeten zichtbaar als verouderd worden gemarkeerd.

## Bewijsgrenzen

Hosttests controleren patroonherkenning, rusttijd, optillen, verouderde metingen en veilige installatie. Een hosttest bewijst geen ESP32-build, vier-telefoonwerking of fysieke bordwerking. De geluidstest gebruikt rechtstreeks de bestaande I2S-aansluiting en vereist geen nieuwe SD-bestanden.


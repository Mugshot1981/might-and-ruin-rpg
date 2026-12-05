# Might & Ruin RPG

Dit project is gescheiden van de bestaande Might & Ruin-wargame.

- De eerste mijlpaal is uitsluitend de fysieke bordbasis zoals beschreven in docs/BOARD_BASIS.md.
- De bordlaag rapporteert waarnemingen. RPG-regels, karakterprofielen en controllers bepalen later de betekenis daarvan.
- Fysieke patrooncodes, een karakter-ID, de menselijke bestuurder en bondgenoot/vijand zijn verschillende begrippen.
- Behoud de fysieke bedrading, tegelgeometrie, CAN-berichten en bestaande NVS-kalibratie-indeling. Deze mijlpaal leest kalibratie alleen.
- Houd hergebruik en bronversies bij in PROVENANCE.json. Algemene bordverbeteringen moeten beschikbaar blijven voor beide projecten.
- Bespreek codewijzigingen vooraf afgebakend met Joas. Eén controleerbaar resultaat per ronde, maximaal drie wijzigingsstappen.
- Lever wijzigingen als veilig, opnieuw uitvoerbaar Python-script. Controleer alle geraakte bestanden vóór schrijven; stop bij onverwachte inhoud; bewaar backups buiten de projectmap.
- Installeer dependencies, flash firmware en voer commits of pushes alleen uit als dat bij de afgesproken stap hoort.
- Houd sourcechecks, hosttests, ESP32-builds en fysieke bordtests uit elkaar. Claim geen hardwarewerking op basis van een hosttest.
- Gebruik meerdere agents alleen na afspraak over nut en kosten.

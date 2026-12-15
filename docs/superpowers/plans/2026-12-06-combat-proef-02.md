# Combatproef 02 — uitvoering

Spec: `docs/superpowers/specs/2026-12-06-combat-proef-02-design.md`. Uitvoering zonder extra agents, dependencies, flash, commit of push. Basis: exacte lokale combatproef 01, 79 bestanden. Eén resultaat: oefengevecht tegen twee mobs via generieke registratie en verwerking.

1. **Kern en profielen.** Capaciteit afleiden van herkenbare patronen; eigen doelwit per mob; generieke encounter-/mobgegevens, koppelingen en party-schaling. Gerichte tests vóór implementatie. Controleer ook meer dan twee mobs en afwijkende profielgegevens.
2. **Integratie en bediening.** API-lijsten, doelwitkeuze, afzonderlijke Threat/HP, generieke labels/kaarten en ledinstructies. Controleer echte API-output en de bestaande board/session/combat-JavaScript samen. Behoud eigenaarschap en herstel bij fysieke fouten of oude verzoeken.
3. **Controle en levering.** Volledige hostchecks, afzonderlijke zelfreview, actuele documentatie en herhaalbaar Python-script. Test echte installatie, veilige herhaling, onverwachte bron, externe backups en herstel. Lever één uitvoercommando; wacht op de installatie-uitvoer.

Reviewfocus: geen telling van mobs als heroes; geen gedeeld NPC-doelwit; geen vaste G1/G2-ID's; andere mobprofielen krijgen eigen data; na eerste vijandelijke dood doorgaan, na laatste winnen; verouderde acties mogen niet opnieuw uitvoeren; UI-bediening blijft stabiel tijdens polling. Hardware en kalibratiebron moeten bytegelijk blijven.

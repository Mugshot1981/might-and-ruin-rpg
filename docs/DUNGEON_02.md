# Dungeon02 — one door and room windows

Source: `Mugshot1981/might-and-ruin-rpg`, branch `main`, commit
`42c5ad2b31068d8730cecaad2ec9941d3d331658` (410 committed files).
The user committed and pushed the tested Dungeon01 chain before this patch.
The patch changes source files; it does not establish which firmware or UI is
currently installed on the board or phone.

## Behaviour

- **Cart Gate** and **Sorting Alcove** replace the Dutch display names. Each
  room has one gold-lit door hex. The old four turquoise gathering markers are
  removed. Board geometry, wiring and physical tile IDs stay unchanged.
- Any living, certainly recognised hero standing on the door outside combat
  receives **ENTER NEXT ROOM?** with **YES / NO**. That hero's player answers.
  One hero is enough to move the entire party. NO closes the question until
  physical departure and reentry; polling, turning and lifting/returning do
  not reopen it. Another hero entering can receive a new question. The last
  room asks **FINISH DUNGEON TEST?**.
- Room questions, **INVESTIGATE THE CART?**, numbered placement and physical
  recovery instructions appear in a separate window above the personal UI.
  **PLACE UNIT 5 / GUARDIAN 1** identifies the required foot. Board lights
  continue to show its position and facing. Normal motion says **MOVE** and
  the actual unit name. Inventory, Talents and Menu remain accessible.
- **EXPLORING / COMBAT** has a fixed header position. Eight unit buttons fit
  at 844×390 and 667×320, with at least44px touch targets. On narrow screens
  navigation becomes icons; additional unit cards are reachable by scrolling.
  The current room can contain up to11actors. This is not a new spawning rule.
- The live skill bar packs unlocked skills to the left without empty locked
  Breach placeholders. Saved six-position layouts and the separate editor
  remain intact. Unlocking a skill places it in the appropriate displayed order.

The server owns each question's actor, ID and eligibility. Existing controller,
boot, generation and revision checks apply; stale/replayed responses cannot
advance a room. Automatic Worker exploration steps wait during a question.
Legal physical movement remains engine-validated; stepping away invalidates
the question. This adds no real-time penalty or recognition shortcut.

HP, remaining potion quantities, gear, bag, gold, XP, talents and cooldown
clocks carry across rooms. No heal/refill occurs. Existing scaling, Worker
calls, Guardian Shield Bash, cart alarm/one bow reward, loot, audio and arena
remain unchanged. Current temporary physical bindings, including5and6, stay.
Unique numbered feet are a separate future increment.

## Installeren en één fysieke controle

Voer vanuit de RPG-projectmap uit:

```sh
python3 "$HOME/Downloads/might_and_ruin_rpg_dungeon_02.py"
```

Het script controleert eerst alle geraakte bestanden en bewaakt de ongewijzigde
bestanden van de uitgangsversie met410bestanden. Het stopt bij afwijkingen en bewaart reservekopieën buiten de
projectmap in `~/MightAndRuinBackups/rpg_dungeon_02/`. Opnieuw uitvoeren is veilig;
bekende reeds toegepaste bestanden worden overgeslagen. `.vscode/` blijft buiten
de patch. Met `--check` controleert het uitsluitend en schrijft het niets.

Doe daarna zelf Build/Upload en ververs de telefoon volledig. Verwachte regel:
`RPG | UI=DUNGEON-02 | HEROES=1-4`. Kies **Dungeon Test · two rooms**.
Bestaande SD-assets zijn voldoende; geen nieuwe afbeeldingen of geluiden.

Controle: speel Cart Gate tot buiten combat. Stap op de goud verlichte deur,
kies NO, stap eraf en weer erop: dezelfde vraag verschijnt opnieuw. Kies YES;
Sorting Alcove vraagt de fysieke kameropbouw. Controleer dat HP, resterende
potions en tasinhoud gelijk blijven. Een plaatsingsvenster moet het voetnummer
tonen; Inventory/Talents blijven bereikbaar.

## Verification boundaries

- Full current C++11/HTTP/Node host suite passed, including retained arena,
  boss/general paths and actual timed two-room engine/API acceptance.
- Door context cases cover one hero sufficient, owner, stale/replay, uncertain
  reading, NO/polls/turning, real physical reentry, another hero and party carry.
  Cart cases cover NO/replay, the existing alarm and once-only reward.
- ASan+UBSan passed on context, world HTTP and timed two-room acceptance.
  LeakSanitizer is disabled because the executor tracer does not support it.
- Native Chromium at844×390 and667×320 passed actual API-driven questions,
  numbered Unit5 placement above Inventory/Talents, Menu hide/restore,24separate
  44px equipment/bag slots and eight actual unit targets. Eleven-card overflow
  is a CSS-only stress with cloned cards; real game state remains eight actors.
  Old Qt needs a test-only replaceChildren polyfill and explicit CSS edges;
  production source is unchanged by those compatibility helpers.
- Twenty standalone installer cases passed separately for preflight, unexpected
  files, external backups, idempotency, partial reruns and rollback. Its payload
  matches the tested source byte for byte (33 changed/new files,383 unchanged
  baseline guards).

No ESP32 firmware build/upload, physical-board acceptance, new SD/NVS data,
dependency install, commit or push is performed by this patch. Host/native
checks do not prove physical timing, recognition or LED visibility on the board.

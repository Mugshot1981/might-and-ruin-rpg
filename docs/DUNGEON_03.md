# Dungeon03 — spoken room1 and insect feedback

Leading source: the exact delivered Dungeon02 (416files) on RPG repository
`Mugshot1981/might-and-ruin-rpg`, branch `main`, commit
`42c5ad2b31068d8730cecaad2ec9941d3d331658`. The remote checkpoint was rechecked.
The source patch does not establish the installed firmware or SD/UI version.

## Room1 events

| Event | Recording | Behaviour |
|---|---|---|
| Cart Gate fully placed | room1-intro.wav | One room description before free play. |
| Group discovered or cart alarm | room1-detected.wav | Once; Assault6 starts after the recording finishes. |
| First actual Worker Guardian call | room1-guardian.wav | Separate from discovery; no call narration when the Worker is killed before calling. |
| Successful OOC cart claim | room1-cart.wav | Existing bow plus one food sack, once for the party. Full bag retains the entire claim for retry. |

Joas explicitly confirmed that all four supplied recordings contain the last
agreed scripts. The exact text is in dungeon_narration.cpp and travels in the
authoritative API state. No transcription was invented. There is no separate
exterior/story-intro recording in this increment.

The whole text remains in large bold English above Combat, Inventory, Talents
and Menu for the actual playback interval. It uses the existing fonts, bronze
frame and shared world-window layer. This is a whole-paragraph caption, not
word-level timing. Reconnect/polling do not replay speech. Game actions wait
while speech plays; a running skill, physical move or impact finishes before
speech can start, preserving its timing/AP. Missing speech files log their cue
and skip safely rather than trapping the game.

The food sack counts as one shared objective unit (Food1/10) alongside run gold;
it is not a new wearable item or an extra equipment stat. Inventory and the run
result show the count. It carries across rooms and resets with New Test, in RAM.
The later ten-food dungeon objective and room2 table/theft design are retained
decisions, but this patch does not implement those later room2 interactions.

## Audio and portraits

The existing PCM reader, I2S output, three bounded streams, mixer, pins, rate
and DMA stay in use. Speech may be up to120s; ordinary FX retain their4s limit.
No decoder, dependency, full-recording RAM cache or additional audio task.
Narration gets effect priority; ordinary hits cannot replace it. Prefixes are
bounded (512frames for insect clips,2048for speech, existing bounded loop head
for music). A read error ends the affected stream without an indefinite lock.

Assault6 replaces the ambient background during combat after detection speech,
loops with the existing short boundary blend and returns to ambience outside
combat. Existing Ambience volume controls the music; Sound Effects also controls
speech. Muting speech keeps the captions and playback clock. Existing arena,
prepared tests and boss paths retain their original audio.

Real Worker/Guardian damage events choose one of13insect chirps, avoid immediate
repeats and then play the existing standard hit sound. Selection uses audio RNG,
independent of game outcomes. Polling does not duplicate attack sounds. One
multi-target hit creates one insect attack cue, not one per damaged hero.

The provided Worker and Guardian hex art supplies their portraits, independent
of physical codes. Burrower/Acidweaver exports are included for later use; no
new units, skills or physical profiles are added. Existing feet, including5/6,
are unchanged.

## Earlier room1 feedback included

- After its once-only alarm, a Worker uses the existing shared melee movement,
  facing and attack path instead of waiting for a hero to become adjacent.
- Guardian push feedback paints its actual accepted destination, preserving the
  hero's facing and existing uncertainty/collision rules. Its ordinary attack
  during Bash cooldown is verified; damage, cooldown and windup values stay.
- Range inspection takes visual priority over ground loot and door decoration,
  within the existing room mask. Legal paths/targets and object collision stay
  authoritative; no casting through walls or board-boundary extension.

The one observed disconnect remains a report to watch, not a diagnosed network
failure or a claimed fix.

## Installeren

Vanuit de RPG-projectmap:

```sh
python3 "$HOME/Downloads/might_and_ruin_rpg_dungeon_03.py"
```

De installer controleert alle416bekende Dungeon02-uitgangsbestanden en alle
nieuwe/geraakte bestanden vóór schrijven. Onverwachte inhoud stopt de patch.
Reservekopieën staan buiten het project in
`~/MightAndRuinBackups/rpg_dungeon_03/`. Herhalen en bekende gedeeltelijke
installaties zijn veilig. `--check` controleert alleen. `.vscode/` blijft buiten
de patch. Media staan na de bronpatch ook onder `sd-assets/dungeon-03/`.

Kopieer daarnaast de rpg-map uit het losse SD-pakket naar de SD, samenvoegen met
de bestaande bestanden. Of upload de18WAVs en4WebPs via SD Files naar hun juiste
map, buiten een actieve run. Doe zelf Build/Upload en ververs de telefoon.
Verwachte opstartregel: `RPG | UI=DUNGEON-03 | HEROES=1-4`.

Eén fysieke controle: start Cart Gate. Controleer intro plus grote tekst;
laat de groep ontdekken en luister of Assault6 pas na de detectieopname begint.
Speel het gevecht uit, volg een eventuele verlichte Guardian-duw en onderzoek
de kar OOC. Eén boog/voedselzak met bijbehorende tekst en opname, zonder herhaling.

## Verification boundaries

The current host suite includes retained arena/boss/general paths, actual
two-room timed combat and HTTP, room/event/ownership/certainty/full-bag/replay
guards, shared inventory and exact narration text. New audio tests read the
actual18WAV exports through the production reader/mixer. Guardian cooldown,
forced destination, Worker approach and range-over-loot have regression cases.

The former scripted fighter idled at ranged cooldowns and ignored Workers. With
active Workers it could lose in room2. The test-only strategy now approaches
when ranged skills cool and prioritizes Workers; HP, damage, loot and the real
three-potion supply are unchanged. Complete two-room carry remains tested with
real actions, not manufactured HP or stage shortcuts.

Native Chromium checks844×390 and667×320 using the real API bridge: caption
font at least22px without clipping, exact text above all tabs/Menu,24distinct
44px inventory targets, eight visible unit targets and scrollable overflow.
Old Qt needs test-only replaceChildren/explicit-edge CSS helpers; production
source has neither workaround. Test-only narration uses actual duration with
a mocked speaker; separate C++ tests cover actual PCM completion.

ASan/UBSan cover actual audio, new physical actions, narration/API and timed
two-room acceptance. LeakSanitizer is disabled under the executor tracer.
Installer safety is checked separately, including external backups, unknown
input refusal, idempotency, concurrent edits and transactional rollback.

No ESP32 build/flash, physical SD/NVS write, speaker/LED/phone acceptance,
dependency install, commit or push was performed. Host and native checks do not
prove physical audio latency, loop quality, WiFi resilience or board visibility.

# Brakk Trial 02 — readable timing and audiovisual impact

Approved scope, 11 December 2026: Raider skill icon and timing help, richer Brakk
light patterns inspired by the wargame, and Joas's six SD sound effects.
Source: exact local Brakk Trial 01 on RPG main
`4bfea7aabc3694e2399a3e86511c843cc96d9ca2`. The wargame is a visual/audio reference,
not the RPG firmware source: main `bbfde4713f38811cacac7ccd6df9275e56e1a64e`,
`src/effecttest.cpp` (Axe Strike/Smash, per-pixel palettes, moving cuts and seams)
and `src/audio.cpp` (the established PCM WAV and I2S approach).

## Controls and LEDs

The Raider shows the existing SD Weapon Strike icon with its skill name and
intended target before the attack. Movement and facing retain their existing
separate placement requests. No additional confirmation or waiting is added.

Hover a skill with a mouse for its guide. On Android hold it for 500 ms, then
close the explanation. Viewing help never casts. During active timing, hovering
or holding cannot open a dialog over STRIKE/SLAM; the original press timestamp
continues to determine the hit. No phone board is introduced.

* Weapon Strike: one tap previews the enemy directly ahead, then the light sweep
  rotates around Brakk over the six adjacent physical hexes. Tap STRIKE as the
  green core reaches the enemy. The whole target ring turns bright green during the critical window. All LEDs of a
  timing hex retain its engine-derived grade hue; a critical window lights the complete ring at full brightness; moving per-pixel brightness
  makes the sweep visible. The hero's own hex is not the timing dial.
* Faultline: one tap previews the three-hex line ahead. A pressure pulse travels
  along it and repeats. Tap SLAM as it reaches the desired enemy. Each enemy is
  graded by its own hex at that same press time. Allies remain safe.
* Preview uses violet/ivory; timing uses red/orange/green/bright green. Actual
  impact switches to a warm steel/amber cut or a cyan/blue/white ground rupture,
  with short peripheral fragments and a stronger critical accent. Peripheral
  fragments do not add targets or damage. Ordinary state is rebuilt after the
  existing one-second effect; sensor/restore warnings retain priority. A kill
  receives up to 400 ms impact before the removal indication.

The 650 ms preview, 2.4 s sword revolution, 1.2 s Faultline pass, 180 ms total
critical centre, damage factors/rounding, 2 AP, cooldowns, AI and initiative are
unchanged. This increment improves interpretation before further difficulty
adjustment. HP, armor, ward, movement, facing and target rules are unchanged.
Breach and progression remain later increments. General 1–4 hero support and
legacy/boss encounters remain available.

## SD audio

Unzip the separate audio package. In SD Files, create `audio` under `/rpg` if it
is missing, open `/rpg/audio/`, and upload the six loose WAV files:

| File | Used for |
| --- | --- |
| sword_attack1.wav through sword_attack5.wav | A randomly selected weapon sound for Weapon Strike and the Raider attack |
| faultline1.wav | Faultline |

Use the prepared exports, not the original MP3. They are PCM signed 16-bit mono,
22050 Hz. The source recordings remain unchanged. The exports remove 72–256 ms
of low-level lead-in, retain the remaining tails, use 2 ms cut-edge fades and
matched digital levels with peak headroom. Faultline is reduced by about 12 dB.
The manifest records original/export hashes and exact processing values.
The detected waveform onset is not proof of perceptual hit synchronization.

Images remain on SD as before. In particular `/rpg/images/sword-strike-01.webp`
is used for the Raider announcement and `/rpg/images/faultline-01.webp` for Brakk.
No sound or image is embedded into firmware.

Start a new trial after uploading audio. The service validates headers and
loads a short prefix per file before the fight. A bounded ring buffer is refilled
in at most 2048-byte reads on the main thread; only the audio task writes I2S.
The complete clips are not held in RAM. No PSRAM or PlatformIO configuration
change is required. A newer hit interrupts the earlier sound rather than waiting
for its tail. A critical hit adds a short generated accent.

Serial should report `RPG | ATTACK_AUDIO=6` on Start. `/api/state` exposes
`audio.attackFiles`. Missing or unsupported files produce a serial filename and
use the existing short tone for that attack. An SD read failure ends playback
without blocking combat and reports `RPG | AUDIO_READ_ERROR`.

These six files and only their RPG playback are added. No music, audio browser,
volume menu, inventory, talents, extra skills or game-rule changes are introduced.
The existing MAX98357A pins, sample rate, DMA configuration, SD pinout, SD upload
transactions, CAN, recognition margins, NVS and physical geometry are retained.

## Install and identity

Run `might_and_ruin_rpg_brakk_02.py` from the existing RPG project root. It accepts
only the exact known Brakk01 bytes (or its own already-applied bytes), checks all
affected files and unchanged source guards before writing, rejects unknown
source/symlinks and stores verified backups outside the project. Its ordinary
execution does not build, upload, install dependencies, change NVS/SD, commit or
push. Project copies of the sound exports are in `sd-assets/brakk-02/audio/`.

After your own firmware build/upload and page refresh expect:
`RPG | UI=BRAKK-02 | HEROES=1-4`, milestone `brakk-trial-02`.
The combat scenario identifier remains `brakk-trial-01` for loadout compatibility.
The SD manager is `http://192.168.4.1/maintenance`.

## One physical acceptance run

Place only Brakk01 on T19 facing T23 and Raider10 on T23 facing T19. Upload the
six prepared WAVs to `/rpg/audio/`, refresh the phone, and Start. Follow the Raider
first if it wins initiative. Read its skill icon/name, then watch and listen for
the actual attack. During Brakk's turn hold Faultline to read its guide, close
it, tap once and watch T23–T27–T31. Tap SLAM when the green pulse reaches T23.
On the next Brakk turn use Weapon Strike and aim for bright green on T23.

Judge this as one run: can you predict the good moment from the guide, keep
looking at the board, distinguish the two attacks, recognize the Raider's skill,
and hear each hit without extra waiting? Compare the large damage with actual
HP lost. Report the single most disruptive remaining problem. If sound is
missing, include `audio.attackFiles` from `/api/state` or the serial filename.

## Verification boundaries

Host checks exercise real C++ rules, engine, API and LED overlays, including
legacy/boss and 1–4 hero paths; Node DOM checks exercise hover/touch help without
casting, unobstructed timestamped timing, the Raider SD icon, HP and fullscreen.
Audio checks exercise the actual six exports through the production WAV reader,
bounded streaming, stereo expansion, preemption, critical accent and invalid /
missing / truncated files and read failure. Installer tests separately cover
preflight refusal, backups, idempotency, interruption and concurrent edits.

These checks are not an ESP32 firmware build, a rendered-browser/Android check,
or a physical CAN/LED/audio latency measurement. The existing physical LED output
cadence remains 50 ms. SD stalls, wifi asymmetry, speaker loudness, visible colour
separation and perceptual sound/light alignment require the board test above.

# Brakk Breach Audio01

Approved 13 December 2026: connect Joas's chosen whoosh to Breach, delivered as
one safe Python installer after the manual edit instructions. Baseline is RPG
main `4bfea7aabc3694e2399a3e86511c843cc96d9ca2` plus exact local Brakk
Progression01. The installer also recognizes exact subsets of those previously
provided manual edits. Unexpected content remains a stop condition.

## Behavior

Breach uses `/rpg/audio/breach1.wav` when its existing confirmed-placement effect
is emitted. Faultline retains `faultline1.wav`, Weapon Strike retains its five
random sword files, and ambience keeps its existing catalog slot and loop.
The shared player receives an optional Breach selector; existing callers retain
their default behavior. The mixer, volumes, I2S and SD pins/rate, buffer sizes,
physical recognition, timing, light effects, game rules and phone UI are unchanged.
Missing/invalid Breach audio uses the existing generated fallback cue. It does
not substitute Faultline's recording or prevent other clips from loading.

This is one Breach cue, matching the supplied whoosh. No separate landing sound
or new sound-timing system is introduced.

## SD upload and check

The installer exports the already prepared WAV to
`sd-assets/brakk-breach-audio-01/audio/breach1.wav` inside the project. Its bytes
match the separately delivered `breach1.wav`: PCM signed16 mono22050Hz,
36337 frames, 1.648 seconds, 72718 bytes, SHA256
`356e72b2611ef30d45ed091a5f0d5da96b7ff523c9436aa2ea8b1c43676b53d7`.
The original recording remains untouched. Conversion details are next to the
export in manifest.json; this file is an SD asset, not embedded firmware media.

Build/upload the firmware yourself. Open SD Files before combat and upload the
loose `breach1.wav` to `/rpg/audio/`. Start a new trial to load the file catalog.
When all seven effect files are valid, Serial reports `RPG | ATTACK_AUDIO=7`.
Ambience remains separate and can report `RPG | AMBIENCE=OK`. Startup remains
`RPG | UI=BRAKK-PROG-01 | HEROES=1-4`.

One physical acceptance: select level2 or3, use Breach to a legal white-blue
endpoint and confirm that the chosen whoosh accompanies its light effect. Use
Faultline next and hear its original recording. Ambience should continue during
both. This checks identity, relative volume and physical synchronization.

## Checks and boundaries

Host C++ audio checks exercise the actual exported WAV through the production
reader/stream/mixer, independent catalog selection, absent-Breach isolation,
retained sword/Faultline playback and ambience. HTTP regressions check that the
real Breach and Faultline effects dispatch the corresponding selectors. Shared
host suites cover legacy/boss/session/UI/audio behavior. These are not an ESP32
build or a listening/timing test on the real board.

Installer checks separately cover all-input preflight, external verified
backups, known manual subsets, idempotency, unknown-content/symlink refusal,
corrupt packages, rollback and concurrent edits. No dependencies are installed;
no firmware build/upload, real SD/NVS write, commit or push is performed.

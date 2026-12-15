# Brakk Audio Mixer 01

Approved increment, 12 December 2026: add a looping ambient layer, overlapping
sound effects and two volume sliders to the existing Brakk trial. The local
Brakk02 source, including the known Arduino PI build repair, is the leading
baseline above RPG main `4bfea7aabc3694e2399a3e86511c843cc96d9ca2`.
The installer accepts both exact delivered Brakk02 variants and retains/applies
only that previously delivered PI repair where needed.

## Player behavior

Menu → Volume provides **Ambience** and **Sound Effects**, each 0–100%.
Defaults after a board restart are 25% and 75%. Any joined controller can change
the shared board volume. These are RAM settings: ending/restarting a trial
retains them; rebooting the board restores defaults. No NVS writes.
0% mutes that layer. Muted ambience keeps playing silently at its current
position; raising its slider does not restart the recording. Volume requests
have their own version and never consume AP or change combat revision.

Ambience starts when a Brakk encounter enters Playing and continues across turns,
movement requests, skill timing and the existing menu. At victory, defeat or
Stop it fades out in about half a second. This increment does not add a pause
function or begin ambience in other encounters; the mixer and volume API are
shared. The existing skill help, fullscreen and phone-only HP/hit numbers remain.

## SD files and looping

Keep the six existing effects in `/rpg/audio/`. Upload the separately prepared
`dungeon_ambience_01.wav` to that same directory using the existing SD Files page
at `http://192.168.4.1/maintenance`, outside active combat. Restart the trial
after uploading, so the file is checked before playback. No audio or image data
is embedded in the firmware and the installer does not write to the real SD.

The prepared ambience is 82.963 seconds, 3,658,720 bytes, PCM signed 16-bit mono
at 22050 Hz. SHA256:
`204deb5ae2470d5fe86960cea8a841f896aff8d72da0896364f83f44adc6b9fc`.
It is a smaller mono/rate/bit-depth export of Joas's Zapsplat recording, not an
MP3 decoder addition. The full original is not loaded into RAM.

The mixer overlaps the last and first approximately 250 ms, then continues
after the overlapped head. Steady loop period is therefore about 82.71 seconds.
This softens the boundary without a deliberate silent gap. Whether a change in
the recording remains noticeable must be judged on the real speaker.

## Audio processing and limits

One ambient stream and two effect streams feed the existing I2S output. Hits
and important warning cues briefly reduce ambience by half; it recovers after
the foreground event. Muted effects do not duck the ambient layer. Slider
changes and the ambient start/stop are ramped. A block limiter leaves digital
headroom and prevents integer wrap when streams add together. It does not
establish a safe or pleasant acoustic loudness: judge that on the board.

When both effect voices are occupied, an equal/higher priority new effect can
replace the oldest eligible voice. Warnings have higher priority than hits;
preparation tones have lower priority. Foreground effects never replace the
ambient voice. Existing short-tone fallbacks and critical accents remain.

WAV headers are validated before the trial. Effects are limited to four seconds,
ambience to fifteen minutes, all PCM16 mono/22050. Three 4096-frame ring buffers
are refilled on the main thread in reads of at most 2048 bytes per stream per
update. Only the audio task writes I2S. Prefix caches are bounded; no full-clip
cache, new dependency or PSRAM/PlatformIO configuration change.

The existing I2S rate, 16-bit stereo output, BCLK14 / WS15 / DATA21, SD pins and
4 MHz SD rate remain. One intentional audio setting changes: DMA becomes
4 × 128 frames, nominally 23.2 ms, replacing 16 × 512 frames / 371.5 ms. A
continuous ambient stream would otherwise queue attacks far behind their hit.
Actual end-to-end delay and resilience to SD stalls are unmeasured on hardware.
CAN, calibration, empirical corrections, sensor margins, geometry, LED output,
combat/AI, damage and timing windows remain byte-identical to the fixed baseline.

Serial on Start should report `RPG | ATTACK_AUDIO=6` and `RPG | AMBIENCE=OK`.
Missing/unsupported files log their exact path. `/api/state` exposes
`audio.ambienceReady`, `ambiencePlaying`, `loops`, `underruns`, `readErrors` and
`volumes` (ambience, effects, version). Loop/read counters restart when the
catalog is loaded; underruns count since boot. A read/output failure stops the
affected audio without waiting in combat. These diagnostics are not proof that
sound has reached the speaker.

## Install and identity

Run `might_and_ruin_rpg_audio_mixer_01.py` from the existing RPG project root.
It checks every affected file and the unchanged source guards before writing,
rejects unexpected content, verifies backups outside the project and supports
safe reruns. `--check` is read-only. No dependencies, firmware build/upload,
filesystem upload, NVS/SD change, commit or push are performed.

After your own Build/Upload and refreshing the phone, expect
`RPG | UI=BRAKK-AUDIO-01 | HEROES=1-4`, milestone `brakk-audio-01`.
The existing combat scenario stays `brakk-trial-01` for loadout compatibility.

## One physical acceptance run

Place only Brakk01 on T19 facing T23 and Raider10 on T23 facing T19. Upload the
prepared ambient WAV alongside the six existing attack WAVs and start. If the
Raider wins initiative, follow its requested movement/facing first. On Brakk's
turn, leave the game idle without starting a timing skill for about 90 seconds
to hear one complete loop. Then use Weapon Strike and Faultline over successive
turns: ambience should continue beneath both hits without extra action delay.
During the same run open Menu → Volume, mute Ambience and restore it, then mute
Sound Effects and restore it. Each slider must affect only its own layer. Finish
or stop the trial and listen for the ambient fade-out.

Report the most disruptive sound issue, or confirm that loop, overlap and the
two volumes are understandable. If it stutters or is silent, include the audio
object from `/api/state` and any `AUDIO_*ERROR` serial line.

## Software verification boundaries

Host C++ tests cover DSP mixing, independent mute, fades/ducking, summed peaks,
the six actual effects, two loops of the actual prepared ambience, bounded
streaming, loop-boundary ramps, malformed/truncated files and failure handling.
HTTP/Node DOM tests cover authorization, stale volume writes, shared RAM values,
rapid slider edits, reconnect/reboot behavior and unchanged combat revision.
The shared engine/API/LED/UI regression suite also covers retained boss and
multihero paths. Installer tests separately cover preflight, backups, known
variants, safe reruns, partial application, rollback and concurrent edits.

No native ESP32 firmware build, rendered Android/browser check or physical
SD/CAN/audio latency/loop/loudness test has been performed here. The fake I2S
checks do not simulate real SD stalls or CPU scheduling. Judge those in the
physical run above before expanding the audio system.

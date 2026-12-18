# Skill input05

Approved 18 December2026. Leading source: RPG main60d9dc8 plus installed
Warrior03 and TalentUI04. One shared input change and the supplied Mending audio.

## Shared phone input

During an owned active Timing run, a transparent button covers the browser
viewport. Every primary pointer-down delegates to the existing selected-skill
tap handler with its original event timestamp. Selection/start, physical aim,
Breach/Leap placement and normal controls retain their existing handling.
Timing windows, target checks, ownership, AP/CD and the authoritative engine
remain unchanged. The same panel serves Sandbox, Dungeon and retained trials.

SkillInput06 corrects the pointer entry point after the phone report that only
the Sunlance icon reacted. The window now captures pointer-down before the
target's handlers and delegates the selected timing skill regardless of whether
the event targets the transparent button, page background, headers or an icon.
The transparent button remains for focus and gesture handling; pointer delivery
does not depend on its CSS hit area. The regression sends the three Sunlance
presses to three different actual target types rather than directly to the
transparent button. This reproduces the reported input pattern at the software
boundary; it does not establish which UI version or layout was on the phone.

One press gives one action. Holding, secondary fingers, pointer release,
generated clicks and keyboard repeats cannot submit another action. A press
begun before the timing phase does not turn into a hit. Pending requests and
the Sunlance gaps retain existing guards while the surface absorbs controls.
The finishing click cannot reach a newly exposed control; the next fresh press
works normally. The surface disappears after resolution, interruption, loss of
ownership, offline state, disabled skills or leaving the visible panel.

## Mending audio

Only the first two Mending Light pulses,400ms and1000ms, select preparation
variant1: `/rpg/audio/mending-heartbeat-02.wav`. The1600ms third pulse and the
existing early-MEND third-pulse receipt retain variant0 and their old recording.
Actual heal recordings, rotation, volumes, priorities and no-tone fallback stay.
The loader uses the existing512-frame prefix and bounded stream; no new decoder,
full-recording cache, driver, hardware, timing or gameplay change.

The new WAV is a560ms full lub-dub from1.24s in the supplied
`human_heart_beat.wav`, mono PCM16 at22050Hz,5ms fade-in and40ms fade-out.
Source Library ID, source/output hashes and export values are recorded in
`sd-assets/skill-input-05/manifest.json`. The original recording is unchanged.

## Delivery and verification boundary

Apply the safe Python source patch from the project directory. It preflights
every affected file and the linked source versions, makes verified external
backups and supports rerun/partial recovery/rollback. Copy only the supplied
`mending-heartbeat-02.wav` to physical `/rpg/audio/`. Then use the existing
separate Build/Upload workflow and fully refresh every phone page.

Focused UI tests exercise actual Dawn API states and representative Warrior/
retained-trial timing fixtures, timestamps, state/ownership guards, screen-edge
input, repeated/secondary input, normal-control return and click suppression.
The HTTP test checks one new heartbeat at each of the first two pulses and the
unchanged third/early-MEND pulse. The audio test decodes and plays the actual
new WAV through the production loader/mixer and checks stream bounds, separate
old third pulse, heal rotation, mute/priority and missing-file handling.
The existing host check includes both new tests. Installer checks are separate.
These are software/host checks; no rendered browser, real phone, firmware build,
physical SD/bord/audio synchronization or acoustic acceptance is claimed.

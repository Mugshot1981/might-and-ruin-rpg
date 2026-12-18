# NarrationSkip01

Every dungeon narration, spoken or text-only, now shows a44px-minimum **SKIP** button
at the top right of the existing large-text overlay. It remains reachable over
Combat, Inventory, Talents and Menu, including short landscape screens. Long
text remains scrollable. Existing artwork, fonts and controls are reused.

A registered player may skip the current shared spoken narration. The server validates
the existing request marker, boot, session generation, combat revision and exact
narration serial. Old/repeated clicks cannot stop a later narration. The button
is disabled offline and while a request is pending. Rejected requests retain
the narration and show an error; the browser never hides it optimistically.

Text-only story windows, including every room2 intro/food/rope narration, use
the same SKIP button and their existing guarded acknowledgement. Only the
existing story owner may acknowledge them. Search questions keep YES/NO and
are never executed by SKIP. This is general behavior for current and future
stories using the shared overlay; it does not select specific cues or rooms.

Skipping spoken narration cancels only the narrator voice and finishes its cue.
The normal board update resumes play with existing physical-certainty checks;
no AP, HP, XP, talent point or reward is spent or granted by skipping. Queued
later narrations remain queued. Discovery still starts Assault6 after speech;
Guardian calls and the cart's bow/food receipt are preserved. No new narration
recordings or room2 audio event bindings are included.

Leading source: the481-file StateStream01 that Joas installed and confirmed
working, above`Mugshot1981/might-and-ruin-rpg`, branch`main`, commit
`42c5ad2b31068d8730cecaad2ec9941d3d331658`; remote main was rechecked.
Only phone_service.cpp, world-layer.js and trial-panel.css change at runtime.
The complete JSON streaming fix, volume controls, game rules, healing restriction,
first-hit tutorial behavior, audio engine, SD media, calibration and hardware
are preserved. This is a small delta installer; older source is refused.

The Python installer preflights every affected file, guards every unchanged
known source/media file, skips already installed bytes and backs up changed
files outside the project. Errors roll back; concurrent user edits are retained
and reported. No dependencies, Git writes, ESP32build/flash, physical SD/NVS
writes or extra agents are used.

After running it from the RPG project directory, perform Build/Upload and fully
refresh the phone. No new SD upload is needed. The existing DUNGEON-05 startup
and API milestone are retained.

**One physical check:** start one-hero Dungeon Test. During the first room
narration, tap SKIP. Both voice and large text should stop, and the same hero
should continue with unchanged HP/AP. These changes have not been tested on
the physical ESP32/phone/speaker here.

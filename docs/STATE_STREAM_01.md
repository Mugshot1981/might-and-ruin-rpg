# StateStream01 — complete board state without one large text buffer

## Observed failure and scope

Joas reported a repeatable `BOARD DISCONNECTED` after placing the first-room
Worker with one hero, after muting the two audio controls. The board still served
`/api/state`, but the actual response ended inside an equipment description
(`Leather p`). That is invalid JSON. The existing phone polling code treats a
JSON parsing failure as offline. The supplied snapshot also contained volume3/3;
zero-volume arithmetic has not been demonstrated as the cause.

Confirmed: the state response was incomplete. A failed large contiguous String
allocation is consistent with the old builder and Arduino String's silent failed
concatenation behavior. The exact free heap/transport conditions on the ESP32
have not been measured. This correction removes the whole-document allocation;
it is not a claim that every possible Wi-Fi disconnect has been diagnosed.

## Result

The shared `/api/state` route reserves one4096-byte String before sending any
successful response. Existing serializers drain it at structural checkpoints
using HTTP chunks, generally after1024bytes. The final zero-length chunk ends
the response once. If the initial reserve fails, the route returns a small503
JSON error before starting a200. There is no full-document cache or second pass.

All JSON fields, catalogues, order and schema remain unchanged. Combat and skill
appenders retain an optional callback; callers without one behave as before.
This applies to the shared API, including Dungeon, Grind, prepared Brakk and
retained boss/general paths. No scenario rules are added.

No UI, tutorial/turn behavior, skill unlock, damage, loot, audio/mixer, media,
hardware, PlatformIO, SD, calibration or NVS changes. The first-hit tutorial and
reported Veyra freeze remain separate unresolved feedback. No extra agents.

## Source and installation

Leading local source: exact478-file Volume01, above RPG repository
`Mugshot1981/might-and-ruin-rpg`, branch`main`, commit
`42c5ad2b31068d8730cecaad2ec9941d3d331658`; remote main was rechecked.
The installer accepts only exact known Dungeon01–05/Volume01 file versions,
checks every affected file before writing, skips already installed content and
guards unchanged source/media. Unexpected content stops the transaction.
Verified backups are stored outside the project. Interrupted writes roll back;
concurrent user edits are retained and explicitly reported.

Run the supplied Python installer from the RPG project directory, then perform
Build/Upload yourself and fully refresh the phone. No new SD upload is needed
for this correction. The existing startup marker remains
`RPG | UI=DUNGEON-05 | HEROES=1-4`; this repair preserves the API milestone.

## Software evidence and one physical check

The old builder failed the regression with a simulated4096-byte maximum String:
4096of8723bytes survived even in setup. After the change,20 actual API snapshots
(1–4heroes, active intro, individual hero inspection and eight units) survive
that limit with no failed growth; the largest measured String length in these
host cases is1922bytes, for a29787-byte document. This is a per-String host
measurement, not ESP32 heap usage.22 reference snapshots, including numbered
Guardian arrival, match unchanged Volume01 byte for byte at fixed clocks.
Actual phone JavaScript parses, validates and repeatedly polls the20 snapshots
without an offline state. A failed initial4096-byte reserve returns503 safely.

The protocol was checked against Arduino-ESP322.0.17 WebServer/WString source,
the framework pinned by espressif32 6.12.0. The host server simulates its empty
initial-body and final-chunk behavior; this is not a real ESP32 transport test.

**One board check:** choose Dungeon Test with one hero; set both volumes to0%,
Start, and place the requested hero and Worker. The phone must stay connected
through the room intro and show the playable room afterwards. Report whether
that exact sequence works. Do not restart the test to hide another failure.

No ESP32 build, flash, physical board/phone acceptance, real SD/NVS write,
dependency installation, commit or push was performed here.

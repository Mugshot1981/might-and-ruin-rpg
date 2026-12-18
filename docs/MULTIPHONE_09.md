# MultiPhone09 — personal heroes in Dungeon Test and Sandbox

Joas explicitly requested two phones, each with its own hero and skill panel,
in both Dungeon Test and Sandbox. This is the current priority; Guardian's
Shielded Front and enemy cards remain paused and are not part of this patch.

## Source and scope

Leading source is the exact delivered Dawnweaver08 above
`Mugshot1981/might-and-ruin-rpg`, `main`, commit
`60d9dc8198238170df2e05258a3057bedcf742f5`.
The upstream commit was verified before this work; local delivered patches
above that commit remain authoritative. This does not claim that those patches
are committed, flashed or installed on the physical board.

The existing GameSession already has player positions, browser identities and
hero ownership. The quick Dungeon/Sandbox start screen did not expose joining
those positions. This patch connects that screen to those existing operations.
Combat rules, skills, talents, equipment, physical recognition and monster
definitions are unchanged. Existing one-to-four player/hero limits remain.

## Use

1. Both phones open the same board address in their own browsers. On phone 1,
   choose `Players → 2 phones` and press `Set players`. This registers Player 1
   and opens Player 2. On phone 2, press `Player 2 · Join`.
2. Player 1 chooses Dungeon Test or Sandbox and at least two heroes. The
   first two heroes default to Player 1 and Player 2 respectively. Existing
   owner selectors can assign additional heroes; each joined player must
   receive at least one hero before Start becomes available.
3. Player 1 presses Start. Follow existing physical placement. Each phone
   displays its owned hero's skill panel, gear and talent bank. Only the owner
   of the active hero can perform its actions or full-screen timing taps.

One phone can still press Start directly and control multiple heroes. Opening
the page does not itself claim a player position. Reloading the same browser
at the same address retains its existing browser key and player position.
Browser storage must remain enabled; another browser/origin has another key.
Board restart still clears the RAM session. No account or save system is added.

Player count, setup, Start and shared Sandbox controls remain host operations.
Each owner retains the existing controls for its own build and gear. A joined
guest cannot start or alter another hero. Joining/reassignment is preparation
only: no late new browser identity or transfer during placement/combat.

After returning to New setup, Player 1 can use Set players with the current
count to clear the stopped party and reopen registration, retaining joined
positions. A guest can then leave its position. Reduce the count after the
extra guests have left; failed reductions leave the previous party intact.

## Implementation

- Shared quick setup: `phone-ui/quick-trial.js`, with a compact registration
  section inside the existing scrollable setup and existing style values.
- `POST /api/trial/players`: validates the request marker, boot, generation,
  lobby revision, idle trial/SD/binding state and existing GameSession rights.
  Count/reset/registration changes use a copy and commit only on success.
  Existing legacy lobby routes and GameSession implementation stay unchanged.
- New quick starts include `players`. Both Dungeon and Sandbox validate that
  the declared slots are registered and every participant owns a hero before
  launch. Legacy API clients without this field retain their earlier owner
  validation. Actual action ownership remains enforced by the existing engine.
- Personal actor selection, client keys, skill input and per-character banks
  reuse the existing shared implementation. No game-specific ownership layer.

## Validation and delivery boundary

Native HTTP tests exercise two separate browser keys, count/join/occupied
positions, stale lobby/boot requests, host restrictions, incomplete registration
and owner assignments, real placement/turns in both modes, separate builds and
three actual Sunlance timing taps. Forged cross-owner requests are refused.
Reopening, failed count reduction without partial reset, leaving and one phone
with two heroes are also covered.

Node tests run the production client scripts against actual API snapshots.
They exercise the registration buttons, default/editable owner assignments,
Start gates, Dungeon/Sandbox launch, personal bars/turn controls, full-screen
timing ownership, reload identity, guest leave and offline controls.

Related native/API and Node regressions cover Dungeon completion, Sandbox,
level editing, Dawnweaver progression and damage readback. The new tests are
included in `tools/check_host.py`. These are scoped host checks, not a claim
that the entire repository suite was run.

The installer checks every target and unchanged coupled source before any
write, stops on unexpected bytes, makes verified backups outside the project,
supports partial/rerun installation and rolls back interrupted writes. No
dependencies, Git writes, builds, flashes or SD/NVS operations are performed.
There are no new media files. Build/Upload and full reload of both phones are
separate user operations. Rendered browser layout, ESP32 build and two real
phones on the physical board remain acceptance checks.

Physical acceptance: start a two-hero Sandbox from two phones, with one hero
assigned to each. Verify different personal panels and that each can act only
on its own hero's turn. The same registration flow serves Dungeon Test.

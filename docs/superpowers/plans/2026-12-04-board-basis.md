# RPG board basis implementation plan

Goal: deliver the approved independent board-observation milestone as one safe Python bootstrap, with no modification of the wargame project.

Architecture: retain the existing board geometry, CAN acquisition and low-level LED driver. Keep physical pattern matching independent of characters and game rules. An ESP32 adapter reads calibration and exposes observations over HTTP to a small browser view.

Tech stack: the source project's pinned ESP32 Arduino/PlatformIO and FastLED versions; standard-library Python for delivery; C++ host tests and Node syntax checks without dependency installation.

Spec: docs/BOARD_BASIS.md.

Constraints: preserve the existing wiring and calibration layout; NVS reads only; 37 tiles; twelve physical calibration slots; no wargame rules; no dependency install, flash, commit or push in the bootstrap. Implement directly, without agents, in accordance with the user's workflow and cost preference.

Review focus: ambiguous magnetic signatures; interrupted or stale sensor data; malformed/old calibration storage; modified local source or destination files; interrupted installation.

## Task 1: Physical observation core

- [ ] Copy the source hardware tables and drivers with provenance.
- [ ] Implement pure pattern matching and per-tile settling behind physical_core.h.
- [ ] Verify exact, uncertain and ambiguous matches, rotation, lifting, freshness recovery and time wraparound with a C++ host test.

## Task 2: Standalone firmware and phone view

- [ ] Read NVS calibration with the existing layout and without write access.
- [ ] Connect observations, low-level LED output and the existing I2S pins to a small HTTP application.
- [ ] Show the canonical 37-tile layout, facing and freshness in a responsive browser view.
- [ ] Check JavaScript syntax and firmware interfaces; run an ESP32 build only if the existing toolchain is available.

## Task 3: Safe delivery

- [ ] Generate a self-contained Python installer that verifies all reused source files before creating the sibling project.
- [ ] Test creation, idempotency, unexpected source/destination rejection, symlinks and rollback on write failure.
- [ ] Deliver the script with one command and one next check. Report host checks separately from unperformed build/upload/board checks.


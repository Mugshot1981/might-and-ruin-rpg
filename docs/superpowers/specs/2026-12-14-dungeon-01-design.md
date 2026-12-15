# Dungeon01 — approved two-room trial

Joas approved Karpoort → physical room transition → Sorteernis on Weapons01, including1–4hero scaling and possible Worker reinforcement in both rooms. Current exported Weapons01 is the exact384-file delivered/played baseline; GitHub RPG main remains4bfea7aabc3694e2399a3e86511c843cc96d9ca2. No Git mutations, agents, dependencies, ESP32 build/flash, realSD/NVS writes.

## Result and boundaries

One playable two-room test through the existing phone skill panel and physical board. Keep Test Arena/Practice/Combat and boss/general paths. No phone dungeon map. Reuse equipment, talents, skills, timing, physical certainty, exact item transactions and existing SD media. No new hero classes, dungeon editor, village/economy, durable save, extra rooms or new art.

Start populations by heroes1/2/3/4: Karpoort Workers1/1/2/3, Guardians0; Sorteernis Workers1/1/2/2, Guardians1/2/2/3. Every alerted surviving Worker completes one call for one extra Guardian, then remains at work with a weak adjacent attack. Full hero reaction activations precede enemy call completion; an opening attack occupies1AP and that hero's offensive action in this first reaction. Max5Guardians in Sorteernis. No real-time penalty for reading/planning.

Worker trial profile20HP/0Armor/0Ward/5WD; Guardian60HP/25Armor/0Ward/15WD. Existing agreed Guardian Shield Bash: fixed3front adjacent hexes telegraphed until its next activation,30raw physical damage plus certain free1hex push, preserving victim facing; blocked push skips; cooldown3own activations after resolution including miss. Moving the charging Guardian away invalidates the old stance rather than moving its telegraph secretly. No free arrival attack.

## Geometry and exploration

Room data maps design cells to existing physical coordinates without changing board/CAN/calibration. Karpoort19floor, cart10/11, starts17/18/19/13, Workers5/6/7; one exit03 and gather03/07/12/16 per discussed one-door preview. Work routes and facing from handoff. Sorteernis23floor, table cells06/08/11/13, hero starts20/21/22/23, Workers05/09, first Guardian07; extra starting guards behind tables. One exit by02, gather01–04. Numbers here are design labels, never firmwareT IDs.

Each hero gets2explorationAP; after the heroes, Workers alternate work and one-step route movement. Physical placement/facing must match before advancing. Hidden120degree/3hex LOS and all rear/flank adjacent hexes; cart/tables/walls block. A short LED ripple announces discovery without showing the detection border. All room enemies become alerted. Undetected surviving Workers do not prevent an OOC exit.

The approved rare cleanup window is rolled once at Karpoort entry (5%). Workers follow05→04→08,06→05→09,07→06→05, work three rounds, then return along the reverse route before resuming the ordinary cycle. Occupied steps wait rather than skipping the route; detection interrupts it normally. Reverse return and serial occupied-step handling resolve the handoff’s unspecified restart mechanics.

The cart gives an adjacent OOC Investigate action. With Workers alive it interrupts before loot and starts alarm; after combat, investigating again yields the one shared Common two-handed20WD range3bow. Full bag retains the claim for retry; no duplicate reward. Tables are obstacles/content reference only; additional table loot was not agreed.

## Shared flow / state

Use data-only room definitions plus a focused DungeonRun owned by CombatTrial. CombatEngine gains narrow dungeon lifecycle and Worker/GuardianAI integration; rules/timing/equipment remain shared. A Dungeon ruleset uses existing weapon/talent rules while avoiding arena kit/wave heal/auto-level behavior. The phone/API expose real run stage, expected physical placement, selected hero's real equipment/talents and context actions. A1–4hero trial can be driven by one phone; existing registered controller ownership is retained where supplied. Every action validates boot/generation/revision/owner and certain placement.

New dungeon test is explicitly fresh: starter gear and3stacked potions per selected hero; no pre-equipped/test-kit bow. Existing8XP per enemy and character award hooks are reused as provisional test progression, without invented final dungeon economy or full heals. Room change itself awards no XP, restores noHP/potions and preserves equipment/gold/talents/cooldown clocks. Physical transition requires OOC, all living heroes in distinct gather cells, no unresolved effects/removals/queue, then clear old board and confirm new placement. Incoming guards at an occupied entrance wait outside and hold combat active; reservations prevent duplicate arrivals. End of room2 is an explicit test finish, not a fictional third room. Defeat ends the trial; New dungeon test resets it explicitly.

## Implementation choices and tradeoffs

Extend the existing engine with a Dungeon ruleset and a room controller, rather than fork combat or imitate dungeon as arena waves. This preserves tested skill/equipment behavior and keeps room layout/routes/populations out of shared combat rules. Unique existing patterns are temporary feet: heroes01/03/02/04 by character, Workers10/06/07, Guardians05/08/09/11/12. Maximum active count11 fits the existing12-pattern limit. No calibration change. Names/neutral fallback portraits and existing shield art avoid inventing creature art.

## Verification

Meaningful geometry/LOS, real physical turn/alarm/arrival/push/transition/conservation tests for1–4heroes; current production HTTP snapshots and UI validation; existing arena/boss/shared host regressions; native landscape view if available; safe installer preflight/rerun/partial/rollback tests. Host/native evidence remains distinct from ESP32 and physical acceptance.

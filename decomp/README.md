# The functional decomp: how a module is decompiled

Plan and rules: `docs/STRUCTURE.md`. This folder holds the C; the game's own bytes never enter the repo.

## Layout

| Path | |
|---|---|
| `include/sf3.h` | types, `ORIG(addr)`, fixed-address memory and call macros, engine entry points used so far |
| `s3/<module>.c` | decompiled functions of a Scenario 3 module, each marked `ORIG(0x...)` with the original's address |

## Workflow (one function at a time; the game stays playable throughout)

1. **Boundary.** What calls into the module and what it touches: export table, callers from the traces
   (`Work/runs/trace/*.json`, `emu/sf3trace.py`), literals elsewhere pointing into it, its variables after the
   file's end. A module reached only through its export table can change its inside freely.
2. **Write C** from the disassembly (`tools/sh2/disasm.py`) with Ghidra's draft beside it (`Work/decomp/full`).
   Watch for what Ghidra hides: sign extension of byte loads, calls that always happen, the value left in r0
   (Ghidra may call a function void that returns its callee's result), and above all **arguments passed on
   untouched**: when the original calls with r6/r7 (or r4/r5) not set, the callee gets the caller's own
   arguments; the C must take them as parameters and pass them on explicitly (X015 0x0609FB94).
3. **Hybrid build:** `python -I tools/decomp/hybrid.py ORIGINAL.BIN BASE decomp/s3/<module>.c OUT.BIN`. Each
   function is linked at its original address and must fit the original's slot (code + literal pool); the rest
   of the module stays the original bytes. `-Os` (shared epilogues, like the original's) fits more often; if a
   function doesn't fit, restructure the C (e.g. one call site instead of two).
4. **Function test:** `emu/capture.py` records real arguments of the replaced functions during play (tracing core,
   argument capture) with the state of each frame; `emu/funcdiff.py` runs original and C in sh2emu on a grid of
   arguments and on every captured call: result, memory writes and calls out must be identical. A deliberately
   wrong C function is caught (checked: `id > 58` for `id > 59`). Work-RAM writes are compared as the final bytes
   (store order is the compiler's), hardware writes in order, stack addresses as equal (frame sizes differ).
   `--random START-END,...` adds runs with random bytes written into those ranges first (state the saved states rarely
hold, such as a unit's statuses): boundary values (14-16, 99-100, 0x7F-0x80, 0xFF) or any byte; `--random-words`
writes 32-bit values (-2..5, 15, 16, 50, 98-101, 150, 255, 256, 599, 600, 999) into word variables. Mutation-test each new check with a change that
alters behaviour (clamping 99 to 99 is no change): a byte set of only 0-3/0x80/0xFF missed an off-by-one at 15,
and a mutation that isn't caught can mean the random ranges miss the state (a record offset added twice). A function the C declares `void` has its r0 at return ignored. Every run starts from the same memory, including sh2emu's store of writes to unmapped addresses (`sparse`):
   before that was restored too, writes through invalid grid pointers in one run changed what the next read,
   which looked like a C difference (26 Oct 2026). Captured calls are the realistic cases; the grid adds edges.
5. **Game test:** `emu/lockstep.py` plays states with both modules (`--auto` for AI-vs-AI battles): the sequence
   of game-logic states (records, game state, flags) must be identical. All-RAM equality isn't expected: the C
   takes different cycles, so interrupts land elsewhere and timing-driven presentation drifts by a frame. Game logic
   can move by a frame too, once the C is the battle logic itself: X013 on battle 85 cleared flag 0x246 a frame
   later, and the original's intermediate state merged with the next change. lockstep reports that as "identical
   apart from timing" (each differing frame shows the other run's state of a frame or two before or after, and the
   runs agree again); anything else differs (`--show` prints the frames and bytes). lockstep writes only the
   replaced code, only where the state holds the original: a state can hold the module partly overwritten (X013's
   first 4 KB is combat data during a combat scene, `GS-9203_V1.001.state7`; the game reloads X013 afterwards and
   lockstep writes the whole hybrid then), and a state saved inside a replaced function (a message waiting for
   frames: `state6`, inside X013 0x060810B8) has return addresses that only fit the original's code, so a range a
   master-stack word points into stays the original ("saved inside, so left original: ..."): only that function,
   from the disassembler's start before the word to the next (a resident module almost all replaced is one merged
   range, and X002's main loop is on the stack in every state).
   **Speed.** A C module much faster than the original (X002: fewer CPU-bound frames) moves a battle by whole turns
   over thousands of frames; the frame-sampled states then never line up, and each run shows intermediate values
   that the other passes between frames. lockstep then compares each logic byte's sequence of values (repeats
   merged; event-flag bytes bit by bit): one run's must be part of the other's, which a wrong value breaks ("the same
   values apart from speed"); a value written wrong and then corrected stays invisible to it (funcdiff compares
   those writes). Battles need `--freeze-rng` too: 1ST's seed (0x060FFF3C) advances with time (21 values in 40
   idle frames), so an attack resolved a few frames earlier rolls other numbers; the option writes the seed back
   after every frame in both runs, so a roll no longer depends on the frame it falls in.
6. **Boot test** (`emu/bootstep.py ORIGINAL.cue HYBRID_IMAGE.cue --ovl HYBRID.BIN --auto`): a module resident from
   boot runs its own start only from power-on: the hybrid is written into a copy of the image
   (`tools/disc/quick_patch.py`), both boot with the same input (confirm taps through the logos, title, file menu,
   name entry and new game), and the logic is compared as lockstep's. No seed freeze there: new-game creation
   draws random numbers over ten frames, one chain whatever the speed, which a per-frame reset would break.
   `--save FRAME OUT` saves a boot state (for captures of what happens then).

## Status

| Module | Functions in C | Checked |
|---|---|---|
| X015 (S3 combat-scene helpers, 0x0609D800) | **25 of 25, complete (27 Oct 2026)** (24 the disassembler finds + 0x0609F0D0): 0x0609D890, 0x0609D918, 0x0609D940, 0x0609DD44, 0x0609DF20, 0x0609E438, 0x0609E570, 0x0609E434, 0x0609E56C, 0x0609E8A4, 0x0609E8BC, 0x0609E980, 0x0609F0D0, 0x0609F1C0, 0x0609F214, 0x0609F384, 0x0609F3C0, 0x0609F610, 0x0609F6E8, 0x0609F748, 0x0609F898, 0x0609F8DC, 0x0609FA14, 0x0609FB94, 0x0609FBE4 | funcdiff: 12 grid sets + 303 captured calls (battles 1, 3, 4, 5), all identical (0x0609E8A4, 0x0609F6E8, 0x0609F898 never called there: grid only); lockstep: 10 battle states (battles 1-5) x 4,000 frames AI vs AI, logic identical (26 Oct 2026). 0x0609D890 (export 8, a developer test that never returns; nothing calls it): grid, its step-limit stops compared; 0x0609DD44 (export 1, opens a side's HUD) and 0x0609FB94: grid + 9 captured calls (battles 3 and 5), all 13 changed functions identical; lockstep 5 battle states x 4,000 frames, logic identical; 0x0609F748 (a side's three HUD icons): grid + 9 captured calls identical; lockstep 7 battle states (with the Defenda battle) x 4,000 frames, logic identical; 0x0609FA14 (a unit's status icons): 750 runs with random status bytes in unit 0x80's record (`funcdiff --random 0603133E-06031349,060B4400-060B440B`; a mutated icon id caught), lockstep 3 battles identical; 0x0609F214 (a side's name-window width): grid + 9 captured calls; 0x0609F8DC (the icons redrawn) and 0x0609E438 (export 10: side 0's HP gauge from its HP, the gauge task restarted; not called in the captured battles): grid + 240 / 200 runs with random status, HP and state bytes; with all 20 in C, every captured call identical and lockstep on 5 battle states (with the Defenda battle) x 4,000 frames, logic identical (26 Oct). 0x0609E570 (export 2, the HP gauges' per-frame task; void): 80 captured calls + 400 runs with random gauge state (`--random-words` on its word variables; a tick limit off by one caught) (27 Oct). 0x0609F3C0 (a side's window text): grid + 17 captured calls + 300 runs with random flags and HP values; 0x0609D940 (export 0, a combat scene's HUD state): 9 captured calls + 450 runs with random HP words; lockstep 3 battles identical with 22 in C (27 Oct). 0x0609DF20 (export 4, both sides' HP changed): 4 captured calls + 500 runs with random HP, shown values, hundreds and records (a mutation in the rising-hundreds branch caught; the first try wrote the HP bytes to the wrong address and never reached it); lockstep 5 battle states with 24 in C, logic identical (27 Oct). 0x0609E980 (the HP gauge's picture, 1,872 bytes; from Ghidra's draft checked against the disassembly): all six modes on a battle state (the mode is the fifth, stack, argument: `--args` takes a fifth value) + 480 runs with random gauge state, two mutations caught. With all 25 in C: every capture folder (14) and the grid identical, lockstep on 5 battle states (with the Defenda battle) x 4,000 frames, logic identical (27 Oct) |
| X013 (S3 battle results, 0x06080000) | **146 of 146, complete (27 Oct 2026)**: the disassembler finds 125, the traces' call edges and the code no found function covers (scratch gaps.py) 21 more (0x060823C4 shares an uncovered range with two others: check every prologue in a gap). In C: the combat-script writers (0x06081508-0x060815C4), the snapshot (find, HP change), regeneration (HP / MP due, amount, the turn-end messages), side and team tests, element and weapon tables (exports 8, 9), barrier nibbles, the luck level and death roll, support (friendship) types, bands, levels (export 11), best partner, bonuses, pair values (export 6), partners (export 3), reach, pair rate, KO loss, Soulmate roll, the spell power formulas (export 2 and its five), effect codes (spells 0x06086978, specials 0x060869CC), status commands 51, 52, 58, 59, 64, status turn ticks, poison at the turn's end, a lost turn, a hit (0x06083934), the target down, stat and max HP/MP raises, the height modifiers, the HP-change messages, Cure, instant-death damage, a unit down, weapon-skill EXP and points for damage and healing, status commands 53, 54, 57, 60, move/luck raises, the other-spells handler, EXP for healing and spells and its jitter, level-up, cast and use messages, sure-hit, critical spell roll, the two empty functions (Titan's after-hit, an empty effect). 8 in the overflow area | funcdiff: the grid (plain S3 battle-1 state), 1,000+ captured calls from 5 battles of the owner's unified128 states (with the plain X013 written in; the captures watch the hidden entries too), 360-480 runs per function with random record, action, friendship and snapshot bytes from a mid-combat frame (`x013b_u128_110/f48.state`) and the plain state, 20 mutations caught (five only after targeted arguments, a character target or a random PRNG seed); 0x0608687C differs in 1 of 40 random runs where a random target count runs the hit list (0x06087EBA) over code and both versions crash differently; lockstep with all 111 in C: battles 44, 61, 110 x 4,000 frames AI vs AI, logic identical; battle 85 identical apart from timing (flag 0x246 cleared a frame later at frame 2672, the original's intermediate state merged with the next change). unified128.state96 hangs in both runs once the plain X013 replaces SF3X's (not usable). **Plain S3 (27 Oct)**: the owner's states on the plain translated image (`GS-9203_V1.001.state4`-`9`: battle 1, mid-combat and the poison message; `state15`: battle 3), 5,550 captured calls (71-88 functions a state), all 109 tested functions identical in every capture folder (and the unified128 ones again) once captured stack buffers were compared properly; lockstep on all 7 x 4,000 frames AI vs AI, logic identical (state6 with 0x060810B8 left original, saved inside it). The town states (`state11`-`14`: shop, church, special deal) called no X013 function in 4,000 frames. **The other 35 (27 Oct)**: the attack (rolls, damage, specials shown, script, statuses, items given up), casts and items, the status spells, results and friendship, the turn start, the snapshot and export 0. Captures from the earlier folders and new ones with spell loadouts (`emu/capture.py --spells/--monster-spells/--statuses`; the AI still cast no status spell in 6,000 frames, so those are tested on random state); funcdiff identical on every captured call and 600-1,600 random runs a function (two plain-S3 and unified128 mid-combat frames); mutations caught, three only with targeted state (the last status message, Blessing on a side-8 target, the MP-short message: random state reached them too rarely, `MUT_R` fixes the rest of the state; the same state unmutated is identical), except boundary ones a random run can't reach (a 1-in-100 roll at 69, a flier at movement type 7, support types 13/14), each checked in the disassembly. Lockstep with all 146 in C: the 7 plain states and unified128 44, 61, 85, 110, 4,000 frames each AI vs AI, logic identical on all 11 (state6 and state7 were saved inside 0x06080F20 / 0x060810B8 and 0x0608009C, which stay original there). The use-item function's default grid (unit 0, zero arguments) on 15 capture states starts a garbage-length loop that runs past 20 million steps in both versions: their calls agree as far as the slower original gets (scratch `x013grid.py`); every captured call of it is identical. |
| X002 (S3 data library, 0x0602A000, resident from boot) | **88 of 88, complete (27 Oct 2026)**: the 82 the disassembler finds and 6 reached only by calls (0x0602B14C, 0x0602B1A4, 0x0602BC60, 0x0602C140, 0x0602C1A0, 0x0602D1A8). Records, flags, the force, friendship, saves and carried-over saves, items, deals and depot, spells, the stat recompute and stat changes, portraits, scenes (warps, the file loader, per-front rows, area flags), the opening and the main loop (export 0). 12 in the overflow area (0x026F6000) | funcdiff: the captured calls of the 11 plain states (`x002p_s3_*`: battles 4-9 and 15, towns 11-14) and of the boot's new-game window (`x002_boot760`, 1,929 calls) identical; 20-2,100 random runs a function per argument shape (records, flags, the force, friendship, counts, item rows and tables in the module's own data), identical; new game (X033's character creation: 11,326 X002 calls) compared to completion: every call, result and the logic memory at each return identical; 25 mutations caught, 12 only with targeted state (class 31 and 71, sex, a count of 9, a 106th rare item, scene 93, a synthetic warp table, the per-front table's last row), each with its unmutated control the same. lockstep with all 88 in C, the 11 plain states x 4,000 frames, `--freeze-rng`: towns identical, battle 7 identical apart from timing, the other five battles the same values apart from speed (one event-flag byte's short pulses at other times). The main loop (saved inside in every state) on the boot test, 6,000 frames from power-on through the logos, title, file menu, name entry and new game: the same 24 states in order, apart from 6 bytes whose intermediate values during new-game creation (frames 781-788) each run catches at other points, equal again from there |
| X012 (S3 battle library, 0x06070000; X022 takes its place in cutscenes) | **206 of 206, complete (27 Oct 2026)**: the 181 the disassembler finds and 25 reached only by calls. Map cells and range maps, record fields, the AI word and slot bytes, battle tables and slots, the flood fill (export 0) and its height factors, move ranges, the path search and its wrappers, weapon and spell reach (the range collector), spell areas, attack positions, unit lists by side, occupancy and blocked cells, regions and triggers, placement, deployment and reinforcements (exports 8, 10, 24), castable spells and usable items, the attack scores, routes, the AI turn (export 22) and every strategy (exports 35, 39, 45, 47-51, 53, 60, 61, 63; the action slots, a force member's turn, the target pick, wandering, healing). 26 in the overflow area (0x026F7800) | funcdiff on frames of battle ids 81 (the owner's plain `state4`-`9`) and 83 (`state15`): the grid, 2-600 random runs a function, and the capture folders' calls (`x012p_s3_4`-`9`, `15`, every function start watched; calls of functions with more than four parameters are skipped, their stack arguments aren't captured), identical apart from the documented artifacts (garbage-pointer and invalid-value random runs, ENGINE_NOTES "Testing X012"). Where the original reads stack slots it never set (wandering's weights, magic's empty lists, a force member's plan record) the C uses the stand-in 0x0607, the word the captured calls found there most often: with `funcdiff --stack-fill 0607` all 73 captured calls of the AI points and the strategies' grid runs are identical, and the AI turn for a force member differs only in its plan record's unset act bytes. 29 mutations caught (each control the same; targeted state for healing, paths, type-2 spells, spawn groups); 5 equivalent. Battle 83's spawn tables showed unit_move_to_group reading the side twice (fixed). lockstep with all 206 in C on the 7 states x 4,000 frames AI vs AI, `--freeze-rng`: logic identical apart from timing (states 5, 7, 8) or the same values apart from speed (4, 6, 9, 15) (28 Oct 2026) |
| X007 (S3 battle module, 0x06054500; X008 takes its place in the field) | **107 of 107, complete (28 Oct 2026)**: the battle's main loop (export 0: start, rounds, reinforcements, loss and victory checks, each turn, the combat scene with the heap over X011-X013, the key characters' defeats, Egress, the end), the turn order and fronts, the player's turn (steering, the command and item menus, give, equip, drop, magic), the AI turn on the map, target picks, the free-look map and the map menu, searching chests and events, items received, unit and map objects, sprite sheets, markers, the ground marker, textures, statics, the HUD icons and value windows. 12 in the overflow area (0x026FA000) | funcdiff on the plain states' captures (`x007p_s3_4`-`9`, `15`) and grids on a mid-battle frame (P7) with what the interactive code waits on stubbed (`--set`), menus answering in turn (`--stub`) and the pad changing per frame (`--per-frame`); each grid run checked to reach its path's end (scratch fdend.py). The battle: 18 paths, the player's turn 23, the free-look map 13, items received 4, all identical; the attack path found a wrong argument to X014 export 33 (the original reads its slot after pushing the fifth argument), fixed. 17 of 18 mutations caught (the glide's speed acts only through X005's frames). Artifacts: X012's stale act bytes in the AI turn (with `--stack-fill 0607` only act +0x65..+0x87), a texture copy's hardware-write order and the debug sheet register's crash on garbage grid arguments, calls into X012 while the combat heap or the field holds its area (state 8, state 15). lockstep with all 107 in C on the 7 plain states x 4,000 frames AI vs AI, `--freeze-rng`: logic identical (4, 5 apart from timing; 15 the same values apart from speed); state 15 loads X007 at frame 682, so battle 83 runs in C from its start (also 15,000 frames). The player's turn and the menus aren't reached in `--auto` play: funcdiff only (28 Oct 2026) |
| X011 (S3 battle menus, 0x06068000; X021 takes its place in the field) | **54 of 54, complete (28 Oct 2026)** (the 54th, 0x0606B120, a dead copy of export 12 the first C had overwritten, added with X021): the icon menus (export 16 and the record export 17 makes: windows, the slide, the pulse, the pad, the description window, the labels), the command menu (18), the spell menu and its level pick (8), the item menu (9), the map and item command menus (21, 11) and export 10, the yes/no question (12-14), the status windows (19, 20: snapshot, width, name plate, gauges drawn per pixel, readout, status icons; 22 the statuses' icons), the land effect window and its task (25, 26), export 23's test loop, the icon composer (15). The icon tables are read through data words 4 and 5 (the original's literal words lie inside the C's code; the translated disc rewrites word 5). 8 in the overflow area (0x026FC000) | funcdiff on captures from the owner's plain states with random input (`emu/capture.py --monkey`, 8 folders): the 41 functions that don't wait on the pad, 7,765 captured calls and the grid, identical. The menus and the question with the pad changing per frame (`--per-frame`, the GS button masks set): 27 paths, identical, each run to its end. 13 mutations caught (three with targeted state). lockstep with all 53 in C on the 7 plain states x 4,000 frames, `--freeze-rng`: AI vs AI logic identical on all 7; with random input on the player's side (`--monkey 1`, `2`, following the game's frame counter; random play calls the command menu, the map menu, the spell and item menus and the question: 132, 98, 55, 19 and 2 times in the capture folders) identical on 13 of 14, the 14th apart from the play time a save stored (a V-blank count). Input tied to V-blanks parted on state 4: one game frame took 3 V-blanks in the original and 2 in the C (ENGINE_NOTES "Testing X011") (28 Oct 2026) |
| X021 (S3 field menus, 0x06068000; X011 takes its place in battle) | **34 of 34, complete (28 Oct 2026)**: X011 without the battle's parts, every function the same instructions as an X011 one apart from addresses (scratch twins.py, twindiff.py), so the C was made from `x011.c` (scratch make_x021.py: the address map, the X011-only functions left out) and each body checked against its twin's text (check_x021.py: only the spell pick, the item pick, the command menu and the renamed main menu differ). The icon menus (16, 17), the spell and item picks (8, 9), the field's main menu (10), the item menu (11), the question (12-14), the icon composer (15), the command menu (18); a dead copy of export 12 after export 9 (X011 has one too). 6 in the overflow area (`--ovl 026FF000`, X011's base) | funcdiff on captures from the owner's town states 11-14 and 15 with random input (8 folders; three re-run alone after running out of memory in parallel): the 23 functions that don't wait on the pad, 15,123 captured calls and the grids, identical except 0x060689D8 (the level marks) on three junk grid sets (window 1, -1 or 7: X003 linking into garbage until the step limit, or writing into X021's own code, which differs). The menus with the pad per frame: 29 paths (each spell and item pick path, a first spell or item missing, the main, item and command menus, the question and its callers), identical, each run to its end; they caught the one generator slip (`FREE_ICONS` cut to an empty macro). 7 mutations caught (the X021-only differences). lockstep with all 34 in C on states 11-15 x 5,000 frames, `--monkey 1`, `2`, `--freeze-rng`: logic identical on 6 of 10, the other 4 the same values at different frames (the field menu's remembered choice, game state +0xFC, with `--show`) (28 Oct 2026) |
| X026 (S3 HQ menu, party screen, depot, 0x06078000; X023, X025, X027, X033, X044 take its place) | **65 of 65, complete (28 Oct 2026)**: the 54 the disassembler finds and 11 it doesn't (0x06078038, 0x0607808C, 0x060780C8, 0x060780DC, 0x060780F0, 0x0607A3F8, 0x0607A6C4, 0x0607BC38, 0x0607BDC0, 0x0607C8D0, 0x0607C8F8). The HQ menu (export 1), the party screen (0: lists, grid, FACE32 pictures, the member's window, the cursor, swaps), the depot's withdraw (2) and deposit (3) with their pickers (the depot in pages, the members with a portrait and three panels, a member's six slots), the merge sort of the depot's equipment, the icon records; the unused ones (a debug error line, record getters, the gold change, a count window, X023's promotion panel). 15 in the overflow area (0x02700000) | No state has X026 loaded but an SF3X one (the owner's state 2: extension characters hang the vanilla screen), and no vanilla HQ state: no captures, no lockstep. funcdiff on the owner's state 15 with X026 written in (it loads the module itself), FACE32C at 0x06090000 and ITEM_CG.DAT at 0x002D0000 (`funcdiff --load`, new), the button masks set, X003's say and X017's portrait (export 7, a CD wait) stubbed, the depot filled with `--set` (9 kinds, two pages): the grid on the 56 functions that don't wait on the pad, identical except two junk sets: the icon list (0x0607C5F0) with window 7 and the stack's junk as its count and mode, and the merge sort (0x0607CC54) on ranges the game never passes (7 to 0x060B4400, -1 to 0), each running past its frame until both versions crash at different points; on real arguments (item lists in both modes and both layouts, depot ranges whole, empty and partial) both identical; pad paths (`--per-frame`, each run to its end), 39: the party screen's moves, swaps both ways and twice, the hero's and Gracia's refusals, through export 0 (its X002 export 26 makes state 15's 7 + 7 a 12 + 2) and through the screen itself (7 + 7: the jump right into the reserve, the walk back) (12); the HQ menu's four answers; the withdraw (13: an empty depot, cancel, a full bag, equipment worn or not and the old piece kept or sent back, equipment the member can't wear given or taken back, usable items, the second page, the depot's paging, the member list's scrolling) and the deposit (7: an item, the slots, the key item, a full kind, a hand item, the list), the question (3: yes, no, left and right): identical. X003's 12 windows aren't freed under funcdiff (their close ends in X003's frame task), so a path keeps to one round of windows and the depot paths answer X026's question with `--stub`. Coverage of the paths in the original (scratch x026_cover.py): 53 of 65 functions reached; the other 12 are the 9 unused ones, the class panel (mode 6, which no caller passes), the gold window (only the unused gold change calls it) and 0x0607D584 (an icon record remade), all in the grid. 15 mutations caught (`mutmod.py` env MUT_ONLY: an internal function mutated, its export run; three first missed showed paths that didn't reach them: export 0's refill, a cursor offset only the hands use, a value overwritten later) (28 Oct 2026) |
| X017 (S3 member list and status pages, 0x06088000; X014, X018, X032, X035 take its place) | **48 of 48, complete (28 Oct 2026)**: the 41 the disassembler finds and 7 it doesn't (0x0608A260, 0x0608A4C4, 0x0608A918, 0x0608CFAC, 0x0608D050, 0x0608D078, 0x0608D60C). The member list (export 0: windows, the list's three pages, scrolling, arrows, the input), a unit's summary (2) and the test loop (4), summary then pages (3), the status pages (1: four tabs, the cursor and descriptions, the friendship page, turning to the member before / after), icons, level marks (5), the spell, worn-item, item and status views, the portraits (6, 7: files, offsets, FACE64M groups, the load callback). 4 in the overflow area (0x026FD000) | funcdiff on captures from the owner's plain states with random input (7 folders; towns and battles): the 43 functions that don't wait on the pad, 2,023 captured calls and the grids (5,371 runs), identical except grid runs with junk window pointers (X003 writing through them until the step limit) and with the status page's cursor variables as stale states hold them (PAGE_MODE 0x99: indexes far outside the four-entry arrays; a status page zeroes them first); the same functions with real windows and in-range cursors identical. Functions with 5+ arguments (icons, sprites, the cursor, portraits) through their callers' captures and the pad paths. The screens with the pad changing per frame (`--per-frame`): 32 paths (the list: confirm, cancel, down, up, scroll, pages, a unit not listed; the status pages: each tab, the cursor on each, left, member before / after; the summary of a character and a monster; summary then pages; the test loop) plus the list's rows on each page and mode with a real window (24), identical, each run to its end; they caught one bug the captures didn't (the page cursor's row height, a branch read backwards). 13 mutations caught. lockstep with all 48 in C on states 11-15, 4, 5 x 5,000 frames, `--monkey 1`, `2`, `--freeze-rng`: logic identical on all 14; random play reaches 30-31 of the functions in the towns (the trace core's coverage, counted while X017 is loaded) (28 Oct 2026) |

Calls out are compared by the arguments the callee reads: `ARGS_READ` in funcdiff lists callees that read fewer than
four, each checked in its disassembly (the 1ST decompressor 0x06012FF8: r4, r5; text-handle free 0x060139F8: r4; task
add 0x06010C64: r4, r5; task remove 0x06010D14: r4; X002 getter 0x0602A084: r4; X003 exports 6, 29 (a message's
width) and 34: r4, 22 and 24: none, 25 and 28: r4;
1ST random 0x060137BC and sound command 0x060128E8: r4, debug print 0x060142E8: r4-r6, DMA copy 0x06016E04: r4-r6; X002
exports 28: r4, r5, 39, 41 and 53: r4, 24, 66, 73 and 75: r4, 45 and 74: r4, r5; X003 exports 0: r4, 39: none; X013 export 6: r4-r6; X021 exports 14: r4, r5, 16: r4-r6, 17: r4; X022 exports 97 and 104: none; X008 exports 11 and 12: none, 18: r4, r5; X017 export 6: none; 1ST's VDP copy queue 0x0601700C: r4-r6), so the C needn't reproduce what earlier calls left in the rest. A void function's r0 isn't compared
(its callers checked not to read it), in the verdict or in the difference funcdiff prints. The functions funcdiff
stubs itself (frame and load waits, file loads, sounds) are recorded as calls too when the module makes them (28 Oct
2026: before, a frame count or a sound id could differ unseen). The battle file's slots that X007's main loop calls
(4-11, 17, 18) read r4 only: each S3 battle file's slot sets what it passes on before its own calls (scratch
`hookregs.py`, `hkdis.py`).

**Interactive functions** (X007's turns, menus, the map) are driven by stubbing what they wait on: `--set
ADDR=000B0009` (`rts`) or `E0kk000B0009` (return k) over a callee's entry (X003's say, X011's menus, the load-queue
flush that waits on the CD hardware, X014's exports, the battle file's slots), the pad words (0x060214AC held,
0x060214AE pressed, 0x060214B0) and game-state flags. A function of the module itself can be stubbed the same way
over its slot when the hybrid links it there; one in the overflow area is called by the C at its overflow address,
so a stub over its slot reaches the original only. A fixed answer often loops (the player's turn goes back to its
menu after a cancelled choice): `--stub ADDR=V/V/...` answers in turn (the last from then on), and `--per-frame
ADDR=HEX/HEX/...` writes the next value at each frame wait (the pad: the next unit, a pick, then cancel). X005's
object create never returns for a character whose sheet isn't loaded, and its wait-move never ends (the harness runs
no frames): answer them (`--set 0603C918=D001000B00090009<pointer>` for a zeroed object, `--stub 0603C9F0=0`).
scratch `fdend.py` shows where the original's run ends (its result and last calls): check every grid run gets
through the path it is meant for, since two runs stopped at the step limit compare only as far as both got (RAM
writes equal, calls and hardware writes one a prefix of the other); `--steps N` raises the limit for long paths.
X011's menus read the pad through the game state's button masks (GS +0x104 confirm, +0x106 cancel, +0x10E the
description key: set them with `--set`) and move on the repeating word 0x060214B4; a menu path is the pad per frame,
with a few empty frames first for the icons to slide out. To find which functions real play calls, `emu/capture.py
--monkey SEED` drives the player's side with random input (every 8 frames a direction held, confirm or cancel
tapped), and `emu/lockstep.py --monkey SEED` gives both runs the same input at the same game frames (1ST's counter
0x06029A18): C that takes another number of cycles can end a game frame on another V-blank, so input tied to V-blanks
meets the two runs at different points. A town's menus wait on the pad without that counter, so after 8 V-blanks with
no game frame the input counts one every 2 V-blanks (before that, lockstep's random input never pressed anything in a
town). Whether the C ran at all in such a run: scratch lscover.py (the trace core's coverage, counted only on frames that
end with the module loaded, since other modules share its address). A path through a screen that waits on the pad
(`--per-frame`) repeats its last value, so end it on confirm or cancel; in X017 these paths caught a bug that 2,000
captured calls didn't.

**Re-check (28 Oct 2026).** The finished modules' capture folders and grids again with funcdiff as it now is (its own
stubs' calls compared, step-limit stops reported; scratch `recheck.py`, X012 under its own settings: the owner's state N
for the grid, state 15's last frame, `--stack-fill 0607`). No C changed. X015: 19 folders identical. X013: identical
apart from the use-item function's grid on the unified128 frames (the documented garbage-length loop). X002: the new
game's grid on battle and town frames, where 0x06078000 holds another module than X033 (both run its code and stop
at other points), and export 26 (the force resize) asked for -1 on the boot frame: its 21 passes end in the debug
print, which outside debug mode leaves r0 as the caller had it (no caller reads export 26's r0: 21 plain calls, and
X003 0x0603AEF6 writes r0 first). X012: grid arguments only, garbage counts and pointers (the 0x4400 table read
into the module, the AI turn and plan writing through a null act, stack lists overrun past RAM's end by a count of
0x4400, a sort over garbage, deployment calling X019 where it isn't loaded, the occupancy mark of size 1 returning
the caller's r0, the cost fill's fifth argument a stack-fill pointer into X012's code). Found and fixed in funcdiff:
two step-limit stops that made no calls never agreed (X012's path reversal); ARGS_READ for X002 export 25 and X003
exports 29 and 34.

**Stack slots after a push.** The original passes a fifth argument by pushing it (`mov.l r1,@-r15`) and then reads
locals with the displacement 4 higher: X007's main loop reads @(0xA0, r15) after the push, which is the slot at 0x9C
(the attacker's stage), not the heap word stored at 0xA0 just before. Count the pushes before naming a slot.

**Stack arguments and unset stack slots.** Captures hold r4-r7 only, so funcdiff skips the captured calls of a
function the C declares with more than four parameters (their stack arguments would be the test stack's leftover
words; in X012 those pointed into the module's own code, which the hybrid changes): test such functions with
`--args` (a fifth value on goes on the stack). Some original functions read stack slots they never set (X012's
wandering weights, magic's empty score lists, a force member's plan record): the C uses a fixed stand-in (X012:
0x0607, the word the captured calls found there most often), and `funcdiff --stack-fill WORD` fills the test stack
with that word so both versions read the same; without it such runs differ by the stale words alone.

**A library's results.** A function the C declares `void` must have callers that don't read r0. For a module
called from everywhere (X002: about 250 code files and every scene) the C returns what the original leaves in r0,
even where it is incidental (a flag's bit mask, the end of a copy, a callee's result): a scan of every S3 code file
(scratch `r0use.py`) found no call site reading r0 after a void X002 function, but scene event handlers end with
such calls and return that r0 to a dispatcher that may test it. funcdiff then compares it.

**Long functions.** funcdiff's step limit stops both runs of a function that does a lot (X002's new game runs X033's
character creation: 11,326 X002 calls), and a faster C stops at another point: the bytes differ. Such a function
is run to completion instead (scratch `x002split.py`): every entry to a module function with its argument and
result, and the logic memory at every return, logged in both versions and compared, then the final memory. For shorter
ones funcdiff itself runs a disagreeing pair again with ten times the steps when one of them stopped at the limit
(X013's friendship gain and KO friendship on random state).

**State in the module's own data** (X002's item rows, the per-front table): funcdiff writes the module's bytes into
every run, so random and `--set` bytes inside the module's range are written again after it (before 27 Oct 2026 the
module's own bytes replaced them and such ranges tested nothing). Keep code out of those ranges.

A call is any jump out of the module that isn't a return (PR's address): the C's tail jumps (`return f(...)` as `jmp`)
count as the original's `jsr` (X015 0x0609E438's task add).

A function that never returns ends both runs at funcdiff's step limit: they agree when their writes do and one's calls
out begin the other's (the loops may take different numbers of steps). A deliberately wrong constant in 0x0609D890 is
caught at its byte.

Big functions: start from Ghidra's draft (`Work/decomp/full/S3/<module>/<addr>_FUN_*.c`) and check it against the
disassembly (it hides leftover registers and some unsigned compares; its `bVar1` tricks fold away). Read values
that nothing in the function changes once (X015 0x0609E980's buffer pointer and colours) to fit the slot, and
mark a function `__attribute__((optimize("no-bit-tests")))` when GCC turns `y == 0 || y == 9` into a variable shift
(a libgcc call on the SH-2 that the hybrid build doesn't link).

Random state that the game never holds can only make both versions crash alike, or read the module's own code
(which differs): keep ids in range. X013's specials shown (0x06087EB4/6 and the debug 0x06087F44/6) get random low
bytes only (`--set ADDR=00` for the high ones), else a negative id indexes the special table back into the code;
`funcdiff` counts the random runs that end in a fault or the step limit (they test nothing past it). `--set
ADDR=HEX` writes fixed bytes in every grid and random run (a list of ids a check needs). GCC options that a slot
may need: `no-tree-switch-conversion` (a ternary chain or switch made into a table in .rodata, which the hybrid can't
link), `no-optimize-sibling-calls` (each tail call copies the epilogue), `no-bit-tests`.

`hybrid.py` and `funcdiff.py --c` take every ORIG address as a function start: the disassembler misses functions
reached only through a register that don't begin with a prologue (X015 0x0609F0D0 inside 0x0609E980's range).
Such a function that isn't decompiled yet is declared `ENTRY(0x...)` (sf3.h, expands to nothing) so the slot before
it ends there: a decompiled neighbour's slot would otherwise run over it and nop it out. Find them from the traces'
call edges (`Work/runs/trace/*.json`, edges of kind 0-2 into the module that aren't disassembler starts; kind 3 into
the middle of a function are jump-table targets): X013 has 21 (the command-queue writers 0x06081508-0x060815C4, the
healer and specials-list checks 0x060825CC / 0x06082608, 0x06083D44, 0x06086978 ...). Watch them in captures too.

**Overflow area** (27 Oct 2026). GCC's code is sometimes a few bytes longer than the original's, and a slot can't
grow: such a function is linked at 0x026F4800 on (cartridge RAM free in the plain game and in SF3X) with a 10-12
byte jump in its slot (`mov.l @(disp,pc),r0; jmp @r0`), written to `OUT.ovl`; funcdiff and lockstep load that file
with the hybrid and count the area as part of the module. The usual causes, worth a try before overflowing:
- GCC never puts the instruction that sets r0 in `rts`'s delay slot (its `(use r0)` blocks the move), so a function
  ending in a load (`return table[i]`) costs 2-4 bytes more (X013 0x06083D64, 0x060825B0).
- GCC keeps volatile loads out of delay slots: module variables are read through plain pointers (x013.c `VAR32`),
  `MEM32` (volatile) only for hardware and shared state.
- GCC uses what it knows about a callee in the same file (a result of 0 or 1) and may keep it in a register across
  a call, spilling to the stack: call that function by its address instead (x013.c `X013_GIVES_SUPPORT`).
- `out[i] = f(i)` compiles shorter than `*out++ = f(i)` in a call loop (X013 0x060860B4).
- Identical functions are folded into a jump (`-fno-ipa-icf` in hybrid.py keeps each its own).

funcdiff calls a function with SP at 0x060FF400 and treats 0x4000 below and 0x400 above as the stack (stack
addresses compare equal): with random state X013's specials list (export 10) overran its caller's buffer upward,
and the C's different frame size moved which entries crossed a narrower window (27 Oct 2026). A captured call
can pass a buffer in its caller's frame (X013 0x060816E0's out, 0x060FF3E8 on the plain S3 states): the test frame
then starts 0x420 below the lowest such argument, so the function's own frame can't overlap the buffer (the
original's saved registers were overwritten there, and its return crashed) and the buffer's bytes are compared;
before, writes to such buffers fell inside the stack window and weren't compared. Random unit ids
that aren't units (-1, 599) make the record getter return garbage pointers, so reads reach memory that differs
between the runs (frames): keep `--random-words` for unit variables to the state's real ids.

Functions with a random roll (1ST 0x060137BC) need the seed randomised too, or every run rolls the same number:
1ST's seed is at GBR + 0x33C = 0x060FFF3C (`--random 060FFF3C-060FFF3F`; X013 0x06081360's off-by-one at 5 % vs
3 % was caught only that way).

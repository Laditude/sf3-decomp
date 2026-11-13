# The functional decomp: how a module is decompiled

Plan and rules: `docs/STRUCTURE.md`. This folder holds the C; the game's own bytes never enter the repo.

## Layout

| Path | |
|---|---|
| `include/sf3.h` | types, `ORIG(addr)`, fixed-address memory and call macros, engine entry points used so far |
| `s3/<module>.c` | decompiled functions of a Scenario 3 module, each marked `ORIG(0x...)` with the original's address |
| `s3/scenes/` | the scene files (X1*.BIN): `lib*.c` the code most scenes share, `x1<name>.c` a scene's own (below) |
| `include/options.h` | the named build options (fixes, improvements), each off unless a build profile turns it on |
| `profiles/<name>.txt` | build profiles: the options a build turns on (`reference`: none; `definitive`) |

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
   **Late or behind.** A hybrid that reaches the original's logic states only later is given half the window again:
   up to 60 frames later (`LATE_MAX`) is speed; more is DIFFERS with the delay (9 Nov 2026, the user: a few hundred
   frames is very noticeable to a player). A run still late or behind is played again, both runs, with `--auto`'s B
   held 6 frames in 20 instead of 3 (`input_phase()`): the combat scene's level-up text reads the pad less often
   than every 3 frames, so a 3-frame press counts or not by the frame's phase, and X007's C, one frame earlier from
   frame 339 of battle 301, lost 117 frames there (original against C with 4 or 6-frame presses: within a frame).
   Within `LATE_MAX` with the longer presses is speed, noted "input phase".
6. **Boot test** (`emu/bootstep.py ORIGINAL.cue HYBRID_IMAGE.cue --ovl HYBRID.BIN --auto`): a module resident from
   boot runs its own start only from power-on: the hybrid is written into a copy of the image
   (`tools/disc/quick_patch.py`), both boot with the same input, and the logic is compared as lockstep's. `--auto`
   taps confirm only, which goes through the logos to the title and its attract but no further (the title wants
   Start); `--title` adds Start every 120 frames (story_run's boot input): into Gabriel's room, X032's file menu,
   the name entry and the new game. `--saves DIR` boots with that backup RAM (each run on its own copy; else an
   empty one). No seed freeze there: new-game creation draws random numbers over ten frames, one chain whatever the
   speed, which a per-frame reset would break. The Begin new game's stat rolls also follow the seed's advance with
   time, so a hybrid running then at another speed ends with other stats: the original's own records differ as much
   with Start pressed a frame later (30 Oct 2026), so compare that new game's logic in funcdiff instead. `--save FRAME OUT` saves a boot state (for captures of what happens
   then).

## How the work runs (revised 9 Nov 2026, from the 8-9 Nov night)

- **Rounds per disc, small and often.** A round is: every file of the disc rebuilt (packed), then
  `verify_cache.py test`, then `verify_cache.py lockstep --impact`, then a commit of exactly the files that round
  built. Never test after a partial rebuild (a library edit changes every file that includes it: round 2 of 8 Nov
  tested 166 stale S3 hybrids). Since the cache keys narrowed (8 Nov) a round after a few fixes takes minutes (S3
  round 5: 4 files retested in under a minute, 2 replayed in lockstep), so a disc can be verified and committed
  after each fixer batch instead of after a night's worth.
  **Since 9 Nov evening a round is**: rebuild (packed) -> `verify_cache.py test`; relink --all -> `decomp_image.py
  --test` -> the pre-load test of every relinked file; then `verify_cache.py lockstep --packed-only` (after the
  pre-load test: only the files an image takes packed, i.e. no relinked build whose pre-load test passed; round 8:
  S3 44 of 169 files, S1 91 of 159, PD 19 of 28). The packed lockstep of a file that ships relinked only guarded a
  build no image used.
- **Whole-image checks after a round** (9 Nov 2026): what a scene's lockstep can't see, since it runs with the engine
  modules original: (1) `system_lockstep.py` (every module's packed C with the scene's; its verdict has the stall rule
  since 9 Nov, and its 8 Nov "0 differences" predates it. With the rule, every file's system run stopped at 2-3
  logic states: a packed 1ST installed under a running game hangs it, the 8 Nov set's 1ST too, so that run tested
  nothing. 1ST is now left out (`--leave`, default 1ST; without it X1A_RM01's run is identical, 49/49 states) and
  tested from power-on. Two harness faults found by battle 301's stalls (9 Nov evening): the reload check wrote the
  whole C over functions kept original (battles froze: fixed with probes of what the install wrote), and a module
  the game loads during the run went in half-loaded (X014 streams in over 15 frames; its probes matched mid-load and
  the rest of the load wrote original code over the C: the combat scene hung at its start). A load now goes in when
  the whole module equals the file, as lockstep.py's rule; one never equal is reported); (2) `bootstep.py --title --auto` from power-on, 12,000 frames (input in game frames since 9 Nov:
  by V-blank, code of another speed met the menus elsewhere and runs went other ways); compare the state sequences
  (both images end in the same state; S3 round 8's image: 54/51 states, two passing windows, the new-game stat
  set-up and one later, equal on 11,964 of 12,000 frames, as the earlier image). **Since 12 Nov 2026 against the original disc**: `decomp_image.py` builds on S3JP and `bootstep.py S3JP.cue IMAGE.cue --title --auto --quiet 600` compares with it (`--quiet 600`: the JP BIOS opens its CD player on a press in its intro); the first image (modules rebuilt from S3JP's, `Work/build/decomp_S3_orig`): 526/523 states, the first difference the new game's stat set-up (character 0's stat bytes at another speed, the known class), equal on 3,133 of 12,000 frames. (3) Stale calls: scenes calling into
  the middle of a module function (an older module's entry) need the original's bytes there, which a module's C
  replaces: `tools/decomp/stale_calls.py [SCENE_DIR]` lists calls from scene files and modules into no entry of a decompiled module;
  S3: X1RYUTA (X006 0x06044538, 0x06044550) and X1KANSHO (X006 0x06044144, 0x0604415C; X007/X008 0x0605480C,
  0x06054818), and about 40 addresses inside 1ST's C from the same two. Both are debug-only test scenes (rows 168 and
  165, beside X1SAMPLE and X1SHOP_T; developer viewer text; reached only by the debug menu's Scn) built against an
  older engine: documented exceptions, which don't play as on the disc in decomp images (the S3 image of round 8 had
  `KEEP()`s for the module addresses, dropped again the same night: they'd have needed some 20 of 1ST's functions
  kept original too). Ports: none in the shipped bank files (S1 159, S2 190, PD 28 scene files; scan those, not the
  retarget stage, whose S1 slot addresses port_scenes.py maps or transplants).
- **Sources frozen per disc while its round builds**; fixers work on the other discs. Shared sources span discs:
  S3's library files (lib_*.c in decomp/s3/scenes) are compiled into S1/S2/PD files too, and `lib_xdisc.c` is used
  by every port: edit them only when no disc's rebuild is pending, and verify every disc with a copy.
- **Fix bug classes at the source first, fixers for what is left.** The night's fixes were mostly classes a tool
  finds by itself: missing arguments (`call_args.py`, from the original's registers by data flow), junk stack
  arguments (`--trim`), register placeholders read as values (`--placeholders`), SHC's shift helpers and Ghidra's
  multiply-and-shift divisions (plain `>> N` and `/ N`), a pointer typed with the wrong element size (the camera
  object). Run these on every new draft before it is tested; fixers get lists of what they can't settle, each
  source file in one list (`shrink_list.py`, the regs/args lists), two at a time.
- **Where fixer time pays**: functions whose test differs (DIFF lists: 8 of 8 battle functions on S1/S2 fixed or
  explained), shared library blocks (one fix, many copies), and register placeholders. Not: shrinking a scene's own
  functions to fit the packed layout (about 1 in 6 per list; GCC's code generation, not the C, is what's left):
  F2b removes those limits.
- **Small fixes by hand** when the cause is already known (S2 X1ENDING's lost shift: one disassembly read), a fixer
  when it needs a search.
- **Known limits of the tools** (to fix when the tool is next changed anyway, since a change invalidates the
  results it keys): funcdiff's retries at 20,000,000 steps can run for hours on one function (scene_test now stops
  a run after 30 minutes: S3 X1BTL321 0x0605E544); lockstep's call check takes an extra sound call in the last
  frames of a run as a difference when the logic drifted by a few frames (S1 X1BOCHIM, X1BTL24, S2 X1BTL214, PD
  X1OPPREM: the "known" differences); call_args's data flow stops at a switch's jump table.

- **Normal linking (F2b), 9 Nov 2026: `python -I tools/decomp/relink.py FILE [--disc D]`** for a scene file that is
  entirely C (no ENTRY(), nothing kept) and whose C names nothing inside the file by number: its functions are linked
  one after another from the start of the code region (no slots, no original code); the header, the data after the
  code and the data islands between functions (strings, small tables the C names through symbols at fixed addresses)
  keep the original's bytes at their addresses; the header's code entries (jump trampolines `d001 402b 0009 0009
  ADDR`) and any word outside the code naming a function's start get the new address. Output `<build>/relink/FILE`
  (the original's size: a drop-in file) and `FILE.map`. Test: scene_lockstep with `SCENES_OUT=<build>/relink` (the
  whole file is written over the original at a load state). First results: the 41 eligible files (S3 9, S1 7, S2 22,
  PD 3) all play with no logic difference; 23,928 bytes of code freed (7.2%). Function tests (funcdiff) don't apply
  yet: they call a function at the same address in both builds. `--all [--disc D]` relinks every fully-C file of a
  disc and lists those that can't be yet, with the reason. A function the packed build keeps original is linked as
  C here (only the code region's total counts). Output is rewritten only when it changes. **A lockstep of a relinked
  file only counts when the state installs the whole file**: a state saved with the file's code running (its words
  on the stack: "saved inside, so left original") keeps that function's range original, which in the relinked layout
  is other functions' code. All of S2's load states are like that (the scene's first function is running), so S2's
  relinked results (77 passes, 2 differences: X12BAL_4, X1BTL213) are provisional until a test starts before the file
  is loaded; S3, S1 and PD's load states install the whole file.
  **9 Nov 2026: those whole-install passes didn't hold either.** (1) A library name for one of the file's functions
  (a LIBSYM the library calls, `sc_lists_start`) whose C the file defines under another name (its own or the disc
  library's variant, `s1_ascasl_0605FE84`) was linked at the function's old address: relink.py now gives such names
  the new address (S3 102 of 117 relinked files changed, S1 61 of 61, S2 78 of 80, PD 5 of 8). (2) lockstep's speed
  rule passed runs that had stopped (S1 X1BAL_7's relinked run: 5 logic states to the original's 87, 4 calls to 513;
  207 relinked results were like that): lockstep.py's stalled() now makes them DIFFERS (11 Nov 2026: behind(), judged in frames, not in counts of logic states: the frame each run reaches the same whole-logic state, and a run that stops changing). The relinked files are tested
  again with **scene_lockstep `--preload`**: each row asked for from a field state, the original run reading the disc
  and the other a test image with the builds (`decomp_image.py --test [--disc D]`), so the game loads the file and
  runs it from its start, nothing installed (no "saved inside" either: S2 included).
  **TAIL() (sf3.h), 9 Nov 2026**: SHC's block move's 16-word copy (68 bytes, in 126 S3 files, 144 on all discs) is
  entered only from inside `sc_movmem` and `sc_movmem_tail` (a computed jump), whose C copies those words itself;
  `LIBTAIL(X1AHIRU, 0x06060D8C, sc_movmem, sc_movmem_tail)` (lib_field2.c) declares it, scenes.py's tails() checks
  each copy (its owners linked, nothing else refers into it) and writes TAIL() beside its ENTRY(); cover and relink
  count it as C and relink.py drops its bytes and the owners' code outside their slots (80 bytes a file). Packed
  builds and test keys unchanged (verify_cache's test key leaves TAIL lines out). Fully-C files: S3 26 -> 119.
- **Disc images: `python -I tools/decomp/decomp_image.py [--disc D] [--out PREFIX] [--no-relinked] [--original
  NAMES] [--test] [--stage-only]`** (9 Nov 2026; --disc, --test, --original later that day): S3: the player's S3 disc with
  1ST, the 31 modules (packed) and the 169 scene files replaced; S1, S2, PD: the unified image with that disc's
  scene files (bank files) replaced. A scene file is the relinked one where its pre-load lockstep
  (`<build>/relink/lockstep_preload/FILE.txt`) is newer than it and passed, else the packed hybrid; `--test` takes
  every relinked file and replaces no module (the image `--preload` tests on). Every file keeps the original's size
  (S3's 201 originals match the disc's files byte for byte). The image given for play on 9 Nov had relinked files
  passed by the old rules: rebuilt the same afternoon with packed scene files only (`--no-relinked --original X1RYUTA`, whose
  packed build's run also stops: 145 of 1,403 states).
- **FN(0xADDR) (sf3.h), 9 Nov 2026**: a number in a scene's C that names one of the file's own functions (a script
  pointer, a task, a callback). `tools/decomp/symbolize.py [--apply]` wrote it for 2,638 numbers in 410 files
  (S3 984, S1 568, S2 983, PD 103). In a slotted build it is the number itself, so packed builds are byte-identical
  (all four discs checked); relink.py compiles with `-DFN_LINKED`, where it is a symbol at the function's new
  address. Numbers inside a function (not at its start) are listed, not changed. verify_cache's test key reads
  FN(0xADDR) as 0xADDR. FN() takes a number only: around a symbol (`FN((u32)&name)`) the relinked compile fails, and
  a symbol moves with its function anyway (lib_xdisc.c's X1BTL329 blocks had three, 11 Nov 2026).
- **What round 12's relink refused, 11 Nov 2026** (relink.py `--all` on all four discs; fully-C files relinked: S3
  147 -> 166 of 167, S1 123 -> 154 of 159, S2 144 -> 193 of 194, PD 19 -> 25 of 25):
  - *Numbers naming the file's code* (S3 14 files, S1 22, S2 42, PD 6): C written since symbolize.py's run of 9 Nov.
    `symbolize.py --apply` on those files (233 numbers in 82 files; packed builds byte-identical), and FN() by hand
    where the block move's main entry became a function (below: S3 X1BTL91, X1DESUTO, S1 X1BTL102, X1INKA00, X1RINO,
    X1S_RM04, S2 X1SUWAN, X1SWND, X1S_DECK, X1S_ROYA). Two numbers weren't addresses: S3 X1DLMAN2/X1DLMANT's
    `x022_actor_walk_to(7, 0x39c0000, 0x6060000)`, a 16.16 position, now `0x606 << 16`, and S2 X1BTL219's record
    table base 0x06063C48 (inside 0x06063BC8's code; ids 224-229 only, whose records are data at 0x060646C8),
    now `B219_TBL` written from there. Both had also ended a slot (hybrid.py's CKEEP): those slots are whole again,
    so the packed builds' layout changed (X1BTL219: 4 functions kept original before now fit as C; their code and
    every other function's is the same, function tests the same or better).
  - *Original code branching into C that moves* (S3 4, S1 4, S2 4): SHC's block move's main entry, which the finder
    now takes (analysis VERSION 5, `_branches_into()`): `sc_movmem` is C there in 31 files. relink.py's check now
    also follows names (`hidden_code(..., named)`): where the C called `sc_movmem` by name and the file had no linked
    copy, the name was the original routine, which a relink left where it was with its `bf` into the moved
    remainder. 14 S3 files and PD X1PD_MAP had been relinked so in round 12 (the routine sits in debug code such as
    X1BUBBLE's camera, so the pre-load tests never ran it); relinked again with it in C.
  - *Code named as a LIBSYM plus an offset* (S3 X1BTL399, X1YSKI00; S2 X1BTL226, X1MGMA02 behind the numbers): a
    LIBSYM at the function (`scs_btl399_0605E6A0`, `s2s_btl226_06061138`, `sc_wave_apply`/`sc_wave_scroll` there).
  - *The code needs more than the region* (S1 10, S2 4 in round 12; now S1 10, S2 6, S3 1 with X1BTL91, X1BTL228
    and X1SWND behind the other refusals). The C is already `-Os` (hybrid.CFLAGS); `-O2` is 3-8% bigger, `-Oz` the
    same as `-Os`, single flags at most 0.6% smaller. Most of the shortfall was relink.py's placement in the
    original's order, which leaves the gap before an island empty when the next function doesn't fit it: where that
    order fails, relink.py now places the functions largest first into the lowest gap each fits (`first_fit()`; the
    map says "first-fit"), so every file the order fits keeps its layout. That relinks 10 of the 17 (S1
    X1BTL104/106/108/113/198, S2 X1BTL202/222/56/228, X1SWND). **The other 7 stay packed** (S1 X1BTL02, 101, 103,
    107, 109, S2 X1BTL209, S3 X1BTL91: 188-1,116 bytes short, each with one large function the packed build keeps
    original whose C is 25-45% bigger) until the whole-game link, where the data after the code can move with
    symbols: growing the file into its last CD sector would hold all but X1BTL02, but every file's own variables
    start right at its end, so they move too (symbols for every number naming them, pointer words in the data
    relocated).
  Checked: the packed builds of all four discs rebuilt and compared with round 12's, byte-identical but for the
  new `sc_movmem` slots (31 files, that slot only), X1DLMAN2/X1DLMANT/X1BTL219's slot layout (every function's code
  the same) and other sessions' edits; function tests of the changed files the same or better (`sc_movmem` against
  the original main entry on counts 0-100: the same; the grid's negative counts run the original into the bytes
  before its 16-word copy, the remainder's entry contract); pre-load lockstep of the 111 newly or differently
  relinked files: all pass but S1 X1DREAM row 4 (the new game's stat rolls, as its packed build since 8 Nov) and S2
  X1BTL220 row 26 (logic the same apart from speed, a flag set and clear a frame apart in the call order, as its
  packed build). With first-fit, relink `--all` again on the four discs: every file relinked before byte-identical
  (S3 166, S1 149, S2 188, PD 25), the 10 new ones' pre-load lockstep all pass (5 identical, 5 the same apart from
  speed).
- **Data after a function's code, inside its slot** (strings, a literal pool another function reads) is lost when
  the slot's C is written there: `KEEP(0xADDR)` at the data's start ends the slot so the original bytes stay. Found 9
  Nov 2026 by looking at numbers that point inside a slot: PD X1SEWIN's two sound-test labels were blank
  in the packed build. The S1 X1SARA3 / S2 X1SAR_W twins read literal-pool constants as bytes (Ghidra's DAT_ for an
  unfolded pool word): the flag 0x433 test and the store to 0x06023B04 were wrong.
- **Normal linking of the engine modules (F2b), 11 Nov 2026: `python -I tools/decomp/relink_modules.py scan | build
  [MODULE...]`** (output `Work/decomp_build/S3/modules_relinked`: each module at the original's size, its `.map`,
  `manifest.json` in modules12p's shape with `relinked`, the code region and the old -> new map). **scan** first:
  everything that names a module's code by address (`scan.txt`, `scan.json`): numbers in all the C (decomp/s3, every
  disc's scene C, the headers), words in the S3 files' data and in the literal pools of code that stays original
  (modules, 1ST, scene files, X5 banks), branches of a module's own original code into its C. Each reading is FIX (the
  relink handles it), KEEP (original code that stays put), INFO (a module's variable past its file's end over
  another's code, a coincidence: not a code reference), PIN (another file names a C function's start: it keeps its
  address) or STALE (the middle of code: only the developer-test scenes). **build**: the module's C (and its "..."
  includes) copied with every number naming one of its own C function starts written `FN(0x...)` (no repo change;
  the scan's FIX own C: tasks, callbacks, CALLF wrappers, 1-184 a module), compiled with `-DFN_LINKED` (SAVEMAC
  wrappers as hybrid.py's), the functions laid out in the original's order from the code region's start, each at its
  section's alignment, around the islands (every byte of the region outside a C slot of the packed build: data
  between functions, KEEP/POOL/CKEEP remainders, original code that stays) and the PINs (at their own addresses; a
  PIN whose C exceeds its slot fails the build); a function only goes where the files that overwrite the module
  there (hybrid.pack_parts: X012's end under X023 and the other 0x06078000 overlays, X005's under X046, X013's head
  under combat data) are among those that overwrite its own slot. Then the export stubs and every 4-aligned word
  outside the new code naming a C function's start (data, islands, the header) get the new address; one at 2 mod 4
  or naming the middle of code is listed in the map, not changed. The packed build's KEPT functions are linked as C.
  The relinked file is a drop-in: the code region less what the C needs is free (nops) at the end and between zones.
  **Results (11 Nov):** 34 of 35 modules relink in their windows (none overruns; 497 KB of code in 587 KB of code
  regions, the rest free at the regions' ends and between zones); every function's code is the packed build's but
  for own-function addresses, except 35 that compile differently once a number is a symbol (register choice, a
  branch's length: X007 1, X008 1, X009 9, X014 1, X025 1, X039 14, X049 8). Those 35 and the 24 the packed build
  keeps original (so its tests never ran their C in place) were tested by funcdiff on the relinked build
  (`emu/relink_funcdiff.py`: each function called where the relink put it; the state's RAM pointers to the module's
  moved functions given the new layout first, as an install does; the outcome read at the original's layout, a value
  equal to a moved function's new start counting as its old one, an old start marked): captures and the grid, 59
  functions, identical but for differences the packed build shows too (X039 0x060C398C's restored SR, X049
  0x06049690's r0 from the void error report, 0x0604DA2C's r7 on a junk-pointer call) and X035 0x060889B4, an
  interactive pick that stops at the step limit elsewhere in each (identical with X021's pick answered, `--stub
  0606806C=2/1/0/3/-1 --stub-captured`). Two harness lessons: X007 0x06056138 stores its callback (0x06056070, now
  0x06055DA4) in an object, the same function; X039 0x060C113C's captured call jumped through the PCM handle's
  callback, which the state holds at the old address, into freed space. Power-on (`bootstep.py --title --auto`,
  12,000 frames, an image with the 34 relinked modules and the packed 1ST against the original disc): the same result
  as the image with the 35 packed modules, byte for byte in the verdict (54/52 states, the new game's 441 stat bytes
  drawn at another speed, equal on 803 frames); `--auto` alone, 6,000 frames: 28/28 states in order, equal on 803
  frames, 331 stat bytes (packed 330). Whole-system lockstep with the 34 relinked modules installed whole
  (`system_lockstep.py --modules .../modules_relinked`, all 169 files' states, `--freeze-rng --no-scene`, as
  syslock12p): 21 files with different logic, as the packed baseline (syslock12p + syslock12p_rest: 21); 17 the
  same files, all AI battles; X1BTL311, X1BTL322, X1BTL328 one logic byte each in an AI battle (X1BTL330, X1BTL331
  the other way round), the runs parting from the original at the same frame as the packed ones: the AI-timing
  class; X1DAIDAI's story state sc133_s0607 254 frames late where the packed run passed, but the relinked run keeps
  within 13 frames of the packed one over 3,600 frames and both are ~250 behind the original from frame ~1,550 (the
  packed verdict passed by the combined-states rule); X1RYUTA (developer test, its stale calls into X006's middle)
  stalls packed and not relinked, by chance. Installed whole in 135-463 of the 463 states each (X003, X005, X006,
  X008, X013, X015, X017, X021, X022, X023, X039 as the states load; X007, X011, X012, X014, X019, X031, X045 at a
  battle's or combat's loads; X018, X024, X032, X033, X049 a few), X001 and X002 in 2 (running in the rest: power-on
  covers them). With `--image` (the system run on a disc with the 34 relinked modules, the game loading them itself:
  X007/X011/X012/X014 in 135 states, X045 113, X031 102, X019 76, X033 20, X024 11, X032 9, X009 and X049 2, and
  X019 and X022's battle loads, which run in the frame their load ends, now covered): the same 21 files, the same
  differences. Open: X1DAIDAI sc133_s0607 (packed and relinked both ~250 frames behind the original from frame
  ~1,550; `Work/decomp_build/S3/modules_relinked/x1daidai_sc133_s0607_timeline.txt`).
  PINs: X022 0x06072C3C (S2 X1BTL221 calls it directly; X1BTL304 now calls 0x06071A10 through export 96), X048/X049 0x06048D0C (S1/S2 X1ENDING's task: the first function, in place
  anyway). The X011/X017/X021 strings marked ENTRY are KEEP now (packed builds byte-identical).
  **1ST doesn't relink on its own** (`scan.txt`'s first section): it has no export table, so everything calls it by
  address; 207 of its C functions are named from outside (2,870 numbers in the modules' and scenes' C, 227 literal
  words in original code that stays, 33 data words, one branch of its own hand-written code), and 100 of those have C
  larger than their slot (2,942 bytes over), so they can't keep their addresses. Its relink is the whole-system link
  (the next stage): every module's and scene's C built against one symbol map, 1ST's callers included, and those
  original code and data words relinked or rewritten. Until then 1ST stays packed.
  **Tests.** `emu/system_lockstep.py --modules .../modules_relinked --log-dir ...` installs a relinked module whole
  (`emu/relink_norm.py`): only when nothing runs inside its code (no word of either CPU's live stack, PC, PR or a
  register in it, from the save state's SH-2 sections) and RAM holds the original's code; pointers elsewhere in RAM
  naming one of its function starts move to the new address (code regions skipped: a literal there can equal a start
  by chance, X002's 0x06037000); tried as the state loads, after each load from the disc and every 30 frames while it
  runs. The logic comparison maps only the code pointers of X005's 80 objects (+0x58, +0x70): a new start read as the
  function's old start, an old start of a moved function marked (a stale pointer differs). A planted fault (the
  relinked X005's VM made to return at once) is caught: DIFFERS on 3,000 frames. X001 and X002 run in every state
  (their exports are the main loop), so they are tested from power-on (bootstep on an image with the modules).

## Scene files (S3's 169 X1*.BIN, loaded at 0x0605E000; 2 Nov 2026)

Sega linked the same object files into most scenes: scene objects, the debug displays, battle helpers... About 12,700
functions sit in the 169 files, but only about 2,300 distinct ones: 278 shared by three files or more (43 KB of
code, about 11,000 copies) and about 2,100 that belong to one scene or a pair. The C follows that split:

- **The library** (`s3/scenes/lib*.c`): each shared function once, marked `LIB(X1AHIRU, 0x0605EE14)` (the file and
  address of the copy it was written from; the block runs to the next line that is `}`). `tools/decomp/scenes.py`
  finds its copies in every file by signature (instructions, literals inside the scene area masked, other values
  exact) and links each at its own address. The variables and scene functions it uses are declared
  `LIBSYM(X1AHIRU, 0x06062260) extern SceneList *sc_lists;`: their addresses in the other files come from lining up
  the literal pools of the two copies, and every literal inside the scene area must resolve to a `LIB` or a
  `LIBSYM`, so no file's address lands in another's code. A copy that calls a different function where the library
  calls one of its own (two files' variants) is left original and reported.
- **A scene's own code** (`s3/scenes/x1<name>.c`): ordinary `ORIG()` functions of that file.
- **`s3/scenes/scene.h`**: the engine calls scenes make, by SCENE_API.md's names (`x022_say`, `x005_obj_alloc`,
  `s1st_...`; unprototyped, so every argument the original sets must be passed, those handed on in r4-r7 too), and
  the types the library files share (each lib file declares the LIBSYMs it uses itself: they are compiled one after
  another).
- **Working side by side**: `SCENES_OUT` (a build folder of one's own; the analysis cache stays shared),
  `SCENES_LIBS` (the lib files to compile, comma-separated) and `SCENES_OWN` (the scene files to take, or `none`)
  keep one batch's half-written C out of another's builds; `emu/scene_test.py` reads `SCENES_OUT` too.
- **Build**: `python -I tools/decomp/scenes.py build [FILE...]`: one generated source per file
  (`Work/decomp_build/S3/scenes/src/<FILE>.c`: the library prelude and the blocks present, the scene's C, `ENTRY()`
  for every other function start and `MIDDLE()` for false ones), then `hybrid.py` into
  `Work/decomp_build/S3/scenes/<FILE>`; overflow area 0x025C0000 (one scene is loaded at a time). `scan` lists the
  clusters (`scan.txt`: files, size, copies, in C or not, the first copy); `where FILE:ADDR|NAME` every copy;
  `links [FILE...]` compares every built library copy with the copy it was written from, word by word: each address
  inside the scene area must be the same object in both files (where the two originals' literals line up), so a
  LIBSYM resolved to the wrong variable in one file, or one file's address written into the C as a number, shows
  without running anything (10,273 copies in a few seconds). Two blocks of one signature in a file with one copy
  (twins told apart by an address they use) link it once.
  The finder also searches the gaps between functions (code after debug strings, functions reached only through
  tables) and drops starts in a branch's delay slot (SHC puts a prologue's `sts.l pr` there).
  Since 10 Nov 2026 (analysis cache VERSION 4) it also leaves out what only looked like code: tables (`tables()`: no
  code calls or branches to the start, and its bytes read as a table by scene_lint.py's data rules, or code reads
  through its address; a start whose first instruction is invalid whatever calls it), the header's own jump stubs,
  and words inside code or a switch table as pointers (`inner_words()`); the search runs again without them, so the
  starts they hid are found (S3 X1BTL309 0x06060594, S2 X1FED45 0x06060E6C). 70 starts went (S3 36: X1BTL99's 22
  header targets, the battle files' s16 lists and pointer tables, X1BTL308's `rts` with a multiply in its delay slot;
  S1 14, S2 19, PD 1), none in C but S3 X1BTL304's 0x06064EF4, whose empty C had written `rts; nop` over the first
  record of a table its other functions read.
  Since 11 Nov 2026 (VERSION 5) a start whose walk touches known code only by branching to whole functions at their
  start is taken too (`_branches_into()`): SHC's block move, whose main entry ends with `bf` to its remainder routine
  0x60 before it. Where the remainder was found first (a gap's first word: S3 X1ASBRK3 0x06062580, the library's
  `sc_movmem_tail`), the main entry was left out, so its bytes stayed original and the C's calls to `sc_movmem` went
  to them. 31 starts came in (S3 22, S1 4, S2 4, PD 1; the code/data register's 30 "sc_movmem entries" and S3's
  unused X1BTL399), each with `sc_movmem`'s signature (it includes the remainder's code, as X1AHIRU 0x06060DDC's
  does), so the library links `sc_movmem` there; no other start changed on the four discs. `sc_movmem_tail`'s C is
  now entered by nothing (only the original main entry branched to it).
  Since 11 Nov 2026 (VERSION 6) a talk table is data too (`_talk_table()`, docs/ENGINE_NOTES.md "Field scene header"): a
  start whose bytes are 12-byte records {key, condition, 0, action} (the halfword at +6 is 0, which is no instruction)
  ended by a record with the key 0xFFFF0000, at least two before it, and that nothing calls. S3 X1FNKA01 0x06063C04
  (the late story's table, X022 export 10 under flag 0x3D2) had a first key 0x000BC801, which reads as `rts` with a
  clean delay slot; its empty C had written `rts; nop` over the record, and relinked, the pointer moved with the
  "function" into code (relink refused the file, "functions not in C"). The only start to go on the four discs; packed
  builds of all 169 + 159 + 196 + 28 files byte-identical, X1FNKA01 now relinks (115 functions).
  `SCENES_CACHE=FOLDER` keeps a session's analysis cache apart from the shared one (a subfolder per disc). Since 11
  Nov 2026 a cache file is written whole and then put in place, so a process reading it meanwhile never sees half
  of one (several rebuild at once after a VERSION change). It doesn't explain S1 X1INKA00's one packed build of
  that morning whose literal named a moved function's code instead of its slot (0x060609D4 for 0x06061B28): that
  build read only a private cache nothing was writing, its slots and generated C were those of every later build,
  and only hybrid.py's relocation fix had not happened; three rebuilds since gave the right bytes (unexplained). A scene's
  own C may mark original code that its C makes unreachable `TAIL(0x...)` (S3 X1DREAM's far blocks): tails() counts it.
- **States**: `python -I emu/scene_states.py [ROWS]` makes `Work/runs/scenes/sc<N>_load.state` and `sc<N>_end.state`
  for every row of S3's scene table through the debug scene select (169 rows; 25 s each). `--save FILE:RECORD`
  applies a save's story progress first (game state, event flags, force, records, as X002's loader does), so the
  scene runs the branches its flags gate: `python -I emu/story_states.py SAVES_DIR [--complete FILE:RECORD]` makes
  `sc<N>_s<minutes>_*` for the first and last save made in each scene and `sc<N>_complete_*` for every row (242
  states from the user's chapter saves, 2 Nov 2026).
- **Tests**: `python -I emu/scene_test.py [FILE...] [--jobs N] [--all-states] [-- FUNCDIFF OPTIONS]` runs funcdiff
  on each built file in its own scene's end state (the six files no row loads run in another state of their kind;
  `--all-states`: in each of its states, story ones included), logs in `Work/decomp_build/S3/scenes/test/`. A pass
  over every file uses `-- --quick --steps 500000`: grid runs on junk pointers loop until the step limit, and
  funcdiff's longer second runs of those took 45 minutes a file.
- **Pipeline** (3 Nov 2026): `python -I tools/decomp/scene_pipe.py FILE [FILE...] [--jobs 2]` does a batch's method
  without an agent for the files' functions not yet in C: Ghidra's drafts through `ghidra2c.py`, built and tested
  (the grid and captured calls from the file's load states) in `Work/decomp_build/S3/scenes_pipe/<FILE>/`, the
  passed ones appended to `x1<name>.c` (OWN) or to `s3/scenes/lib_scnpipe.c` (PAIR/LIB blocks, its own lib file:
  `sc_<file>_<address>`, in-file addresses through `scs_<file>_<address>` LIBSYMs), then built with the default
  folders and checked with `links`. Each function that doesn't pass gets a packet,
  `Work/decomp_build/S3/scenes/todo/<FILE>_<ADDR>.md` (failure, draft, disassembly, commands) and `.c` (the draft
  to fix; `scene_pipe.py FILE --only ADDR` takes it from there). Its docstring has the details. A block takes the
  name a lib file already declares at its address (a LIBSYM), so earlier references keep resolving. A capture run
  is stopped after 900 s and counts as no captures from that state (5 Nov 2026: S2 X1LINE_C's from sc95_load ran
  6.5 hours and stalled the disc's pass).
- **Draft fixes** (4 Nov 2026). The faults the 19 fixer lists corrected by hand are now corrected in the pipeline's
  preparation of Ghidra's text (`Original.prepare` and after):
  - globals typed and signed from the disassembly's loads and stores (mov.w/mov.b sign-extend; access sizes);
  - byte offsets on struct pointers instead of Ghidra's scaled `u32 *` arithmetic;
  - arguments Ghidra's import dropped, such as x033_set_class's and x033_level_to's message ids in r6/r7, taken
    from the call's block;
  - engine labels read as data, such as `_x008_field_levelup` = `*(s16 **)0x060545E4`;
  - SHC's shift helpers (1ST 0x06020DC0-0x06020E0C: result in r4, r0 untouched);
  - Ghidra's SUB/ZEXT/SEXT macros, and `SUB14` = movt;
  - switches compiled without a jump table (`no-jump-tables`: the hybrid refuses `.rodata`);
  - void wrappers, and calls that don't fit a declaration.
  Measured on 139 functions the fixers had fixed: 17 passed from the draft before, 130 after. Of 62 drafts that
  passed before, 58 still pass (the other 4 had nothing to test).
  Second round (5 Nov 2026, before S1's and S2's fixer rounds), from the PD fixers' 25 merged functions, S3's 192
  and the open packets (S1 251, S2 352); `scene_pipe.py`'s `reg_kinds`, `call_args`, `entry_values`,
  `stack_params`, `shift_idiom`:
  - each call's argument registers followed from the entry through the branches: the function's own value at entry,
    what a call left (r0-r7, less those the callee's code never writes: the engine module's or the scene file's,
    three calls deep), or an instruction's. Ghidra's import takes r4-r7 for kept across calls, so it passes the
    value a register had before the last call. Ghidra's stack arguments that are the function's own saved registers
    (`in_pr`, `unaff_r8`..`r14`: a battle file's cutscene calls X022's `wait(10)` at 0x06070000, which the import
    knows as X012's 6-parameter `cost_fill`) are dropped, then its last register arguments that hold what the
    previous call left (the C leaves them as that call did, as the original does: PD X1BTLP05's
    `x012_e19(0x86, 0x80, param_3, param_4)`, X022's `say`, becomes `x012_e19(0x86, 0x80)`); registers never written
    since the entry are passed on as `param_N` up to the callee's parameter count (S3 X1Z_AS 0x0605E3A8 hands its r7
    to `x022_actor_set_pos`, PD X1SEWIN 0x0605E3A0 its r4 to f_0605E620);
  - constants the call's block sets appended up to the larger of funcdiff's count and the parameters the function
    takes in either module at a shared base (X022 beside X012 in battle files: `x022_cutscene_start(table)` where
    the import has `x012_battle_deploy()`, X022's export 71 with 3 arguments); calls through a raw address (port
    thunks, cart code) too;
  - `in_pr`, `unaff_r8`..`r14`, `unaff_gbr` read as the values at entry (`__builtin_return_address(0)`, an asm copy
    of the register, `__builtin_thread_pointer()`), `in_r4`..`r7` as parameters, `in_stack_0000NN` as parameters
    `param_5`..;
  - SHC's signed division with the helper called bare (`if (v < 0) v += 0x7f; FUN_06020dfe();`), and Ghidra's
    `extraout_rN` after it as the register's value from the call's block (the value before the adjustment, a
    constant, a global read: PD X1BTLP01 0x0605ECE0).
  Measured with `process()` itself (no merge; the merged functions taken out of a scratch copy of the C, captures
  shared by both runs), on the drafts the rules change (an unchanged draft keeps its verdict): PD, 20 of the 33
  fixer-list drafts changed, 0 -> 12 passing (its 25 merged functions' drafts: 2 -> 14 passing untouched, one not
  measurable apart from its block's partner); S3, 40 of the 213 fixer-list and 62 pipeline-merged drafts changed (13
  of the 139 above, 6 of the 62), 30 -> 36 passing; S1, 151 of the 251 open packets' drafts changed (249 of the 251
  were the current converter's draft, so failing), a sample of 63 in 15 files: 36 pass (1 with captures, 10 on the
  grid, 25 on a grid whose original runs never return: compared as far as both got, the merge plays them in
  lockstep); S2, 147 of 352 changed, a sample of 54 in 10 files: 29 pass (3, 4, 22). No draft that passed before
  fails. Left for the fixers in those samples (S1 27, S2 25 failing): cutscene scripts whose original never returns
  in the grid and that no capture reaches ("apart", 17 and 16: test coverage more than C); calls through a raw
  address (port thunks, cart code, the overlay at 0x0028C000: 54 of S1's 251 drafts, 40 of S2's 352); Ghidra's stack
  layouts (`pipe_frame`, 39 and 77); calls through a function pointer, whose arguments nothing repairs (11, 21); bare
  shift-helper calls without the division idiom (8, 22) and `extraout_rN` (a register a callee left: 7, 17);
  registers a callee left that the next call reads (PD X1EPILOG's port-thunk calls get the
  r6/r7 f_0605E418 left, X1BTLP01 0x0605E968 the r6 of rand16), a stack argument a wrapper passes on (PD X1BTLP02
  0x06060A2C), a value kept in r12 across calls for callees that read r12 (PD X1BTLP05 0x0605E8D0), X022's
  cutscene table set in each branch before a shared call (S1, S2 one each), returns Ghidra declares void (PD
  X1ILLUST 0x0605E1B4: 0/1); and test options (an overlay to load, valid structures).
  Battle files' Ghidra import failed before 4 Nov: X012 and X033 overlap, and `SF3Setup.java` stopped at the second
  block, so those files had no names or signatures. Since then it maps the later block from the end of the earlier
  one, and the 53 battle files were exported again. The import steps are `tools/ghidra/scenes_import.py prep |
  import | export`.
- **Scene lockstep** (4 Nov 2026): `python -I emu/scene_lockstep.py [FILE...] [--jobs 3]` plays each file's scene
  in every load state of its rows (debug, story and complete-save states) for 3,000 frames with confirm tapped and
  battles played by the AI, original against hybrid (`emu/lockstep.py --watch`: the records, game state and flags,
  plus X005's object pool and the current message id), logs in `Work/decomp_build/S3/scenes/lockstep/`. The function
  tests call each function alone, many only on grid arguments; this runs them as the game does.
- **Quick checks, result cache, coverage** (5 Nov 2026), from what got past the tests so far:
  - `python -I tools/decomp/scene_lint.py [--disc D] [FILE...] | --todo | --packet DRAFT.c... [--fix]`: static checks
    in seconds, no emulator (S3's 2,249 C functions in 27 s). `data`: a "function" nothing calls whose bytes are a
    table (invalid or unused instructions, file addresses, small numbers); the 29 known DATA lines all flagged, 24
    more on the four discs (marked DATA in the batches, none in C). `inner`: a start inside another function's code
    (X1DREAM's 0x060603D4 was the case that suggested it, and turned out to be a far block reached by a long jump
    rather than an entry: check the jump before holding one). `entries`: the other way round, code entered past the function's start (another start, a call's
    target, an aligned pointer outside the code to a prologue there): its C would overwrite those entries (PD
    X1ILLUST 0x0605E084, which 0x0605E9E0 calls at +8; words alone were coincidences every time: coordinates,
    pixels, return addresses left in data). `sign`: a global compared or shifted with the other signedness than the code's (the 64 compares
    of 849238c); the converter's C on S1, S2 and the PD has none, S3's older C 29 (byte and halfword corners,
    counters), fixed after the S1/S2 runs.
  - `python -I tools/decomp/call_args.py [--disc D] [FILE...] [--apply] | --placeholders` (8 Nov 2026): registers
    the C never sets. Engine calls (unprototyped, scene.h) passing fewer arguments than the engine function reads
    (its C's parameters; X012's or X022's at the export slots), checked against the original's registers at the
    paired call: where the original sets each missing one to a constant, `--apply` writes it in (481 calls on 8 Nov:
    S3 98 incl. two library sites, S1 169, S2 213, PD 1). `--placeholders`: reads of Ghidra's register placeholders
    (`extraout_rN`, `in_rN`, `unaff_rN`, `in_stack_...`) other than as arguments past what the callee reads (273 in
    76 functions). Both kinds pass or fail by which register GCC happens to use, and flip when nearby code changes:
    the S2 round after the turn_to fixes had 19 functions go from passing to differing that way. `--trim [--apply]`:
    arguments past the fourth (the drafts' `in_pr`, `unaff_r14`) dropped from engine calls in functions whose original
    can't pass a stack argument: no frame, no push of r0-r7 after the prologue, no store through r15 (pushes alone
    missed X003 print_number's fifth, stored at `@r15`). Each costs a push and the stack's adjustment, so the C
    shrinks where packing needs it (PD's shared 0x0606000C 752 -> 700 bytes); 8 Nov: S3 206 sites, PD 21, S1 836,
    S2 442. Since 9 Nov the original's registers come from a data flow over the function's branches, from the code
    reachable from its start (a straight pass forgot every value at a branch and read literal pools as code):
    unpaired calls S3 3,412 -> 601, S2 1,879 -> 212, and 67 more arguments filled (S1 X1BTL112's actor_turn_to(0,
    -0x8000), set before a branch). `--own` (13 Nov 2026): the same for calls to the file's own functions (its C, a
    library copy, or code kept original through `FN()`), which the engine scan never looked at; the callee's count
    is its C's parameters capped by the argument registers its original code reads before writing them. Listed only
    (the missing values are mostly the caller's variables: Ghidra computes them into a variable just before the call
    and leaves them out of it). Found S1 10 (all fixed by hand, 13 Nov: x1btl103, 107, 108 x3, 111, 114, 118 x3),
    S2 4, S3 2 (fixed 13 Nov, the values the original's code sets: S2 X1BTL203 sc_ruins_close(0x1F, 0x29) and
    X1BTL209 sc_ruins_open(0x17, 0x1E), the y in the delay slot of the flag test's branch; X1BTL52's fade loop
    sc_palette_shift(-16 - i, -13 - i, -13), the two variables Ghidra set and left out; X1SWA_RM 0x0605E1C4 hands its
    own (s8) argument to 0x0605E338; S3 X1KANSHO sc_hq_class_x(the record's +0x22 - 200), X1LECHA
    sc_promo_weapon(the class id it then sets)), PD 0: none left on the four discs' C (S1's on a build of its fixed
    C). The tests' own states reach only X1SWA_RM's call (its captured call too); the others were shown with forced
    paths (funcdiff `--stub` on the flag test or the callee, `--set` a record), where a planted wrong value differs and
    the fix doesn't. The worst kind are dropped out-pointers: S1 X1BTL118's `f_06060C48(iVar12)` (sc_unit_home's
    `s16 *x, *y`) wrote the unit's x through whatever r5 held, in Complete S1's battle 0x12 X005's END script word
    (0x060415A8): object 16 later ran op 48 and 1ST stopped on an undefined instruction (SCENARIO_BANKS 13.12).
  - **What the shrink and register rounds found** (9 Nov 2026; `Work/decomp_build/BRIEF_SHRINK.md`, `BRIEF_REGS.md`,
    the fix ledger):
    - The camera object pointer `*(0x0603CA80)` was typed `u8 *` in 10 S1/S2 files while its angle fields are
      `s16` (pitch +0, yaw +2, roll +4): `[1] = 0xA000` wrote one byte at +1. Retyped `s16 *`; X1BTL112, X1BTL203,
      X1TAID00 went to 0 differ. S3 X1BORO stored the angles into X005's CAMERA_ANGLES (0x060418C0, through
      `*(0x0603CA20)`) as 32-bit words where the original stores 16-bit ones (two functions). A test difference at
      0x060418C0-C5 points here.
    - SHC's runtime helpers at 0x06020DC0-0x06020E0C are arithmetic shifts right of r4 (result in r4, other
      registers kept: DDA >>23, DDE >>21, DEE >>15, DF0 >>14, DF2 >>13, DF4 >>12, DFC >>8, DFE >>7, E00 >>6). Ghidra
      drafts call them with no argument and read the result from a placeholder; the C is the plain shift.
    - Shrinking: a global the original loads once but the draft reads twice (each volatile read is a load), the
      draft's extra register and stack arguments, dead copies, Ghidra's magic-number remainders (`i % 3`). What
      plain C can't fix: GCC's tail call of a final `cutscene_end()` (a second epilogue; `-fno-optimize-sibling-calls`
      measured on all of S3 makes the C 6.5 KB bigger overall), function addresses cached in registers then spilled,
      two pool words where the original adds 4 to a base. `volatile` on an ordinary scene global stops GCC filling a
      call's delay slot with its load as the original does: the converter makes every global volatile; only hardware
      and interrupt-shared ones need it (a converter change to make with a classification of the globals).
    - Lockstep drift after the trims (S2 X1BTL52 3,000 -> 1,036 equal frames, the logic sequence identical) comes
      from the C being faster overall, not from one function: bisected with `HYBRID_KEEP` (hybrid.py: functions left
      the original's code in any build), each half alone plays 3,000/3,000.
  - `python -I emu/verify_cache.py test|lockstep [--disc D] [FILE...] [--full] [-- TOOL ARGUMENTS]`: scene_test or
    scene_lockstep again only for the files whose inputs changed (hybrid, overflow, generated C, original, states,
    image, test tools, arguments); each new result compared with the file's last one (`same`, `CHANGED` with both
    logs kept). A cached file answers in a fraction of a second; `--full` before a disc's commit. Since 8 Nov the key
    is narrower: a tool by its code (comments and docstrings left out), a file by its own scene rows' states (or its
    host's), not every state of the disc; exit status 1 only when a result got worse (`WORSE`) or a state drifted.
  - `python -I emu/scene_cover.py [--disc D] [FILE...] | --report`: each file's original played as scene_lockstep
    plays it, the tracing core marking the instructions run while the file is resident: which C lockstep vouches for
    and which has only the function tests. First measurement: X1AHIRU (the Ark Hill mountain road: exits only, nobody
    to talk to) 9 of 56 functions run, X1BTL304 (a battle) 60 of 114. Since 5 Nov its JSON also has `per_state`
    (the functions each state ran; earlier results have only the union). PD: 600 of its 1,734 C functions run.
  - **Impact mode** `scene_lockstep.py --impact` (5 Nov 2026): only the states a change can affect are played again.
    Each state's result is kept in `<logs>/<FILE>.states/` with the hybrid's hash per function span (start to next
    start), the `.ovl`'s hash, the spans the hybrid's own run executed (`lockstep.py --impact-out`: the tracing core's
    coverage, results unchanged) and what decided its install. A state is played again when a span it ran changed
    (or scene_cover's `per_state` says the original ran it), when its key changed (original, state file,
    verify_cache's lockstep TOOLS, core, image, options) or the `.ovl` did, or when the change would alter what the
    install writes elsewhere; else its result is reused, marked `(reused)` in the log, which verify_cache ignores when
    it compares (`verify_cache.py lockstep -- --freeze-rng --impact` works as before). Measured on the PD (one
    emulator, busy machine): all 30 states 57 min; one function changed that both X1PD_MAP states run, 3.4 min (2
    played, 28 reused); one that none runs, 1 s (none played; the full run of the changed file gave the same log);
    an X1DREAM span only one of its states runs, 1 of 2 played. Every result equalled a full run's.
  - **Visit mode** `--visit` (scene_cover.py, scene_lockstep.py, lockstep.py; `emu/npc_visit.py`): --auto's taps
    press Saturn A, the field's menu button, so they never talked to anyone (the menu opens, its first icon searches).
    With --visit, once a field room idles the player is put beside each talk target in turn, as an arrival would put
    it there (the leader's place, facing and ground, game state +28..+40), on a spot it could walk to from where it
    stands or from one of the scene's entry points (no wall crossed, no exit or step-on cell): the people in the
    current talk table (0x06023AB0) and the examined cells (the counters behind which the shops, the smithy and the
    church services sit; bookcases, drawers, chests). The talk button (Saturn C) starts it, the text is held through
    and paged, X021's icon menus (buy/sell, raise/cure/promote/save) are cancelled; until the room idles, and in
    battles, --auto's taps. Results in `cover_visit/` (whose report puts each file's count without visits beside it)
    and `lockstep_visit/`. 3,000 frames a state: X1FUTTIN (Foothill indoors) 27 -> 46 of its 89 C functions, X1FUTT_C
    (the church) 16 -> 16 (the priest's talk gained; the raise service that --auto's menu confirm reached is lost,
    since visits cancel the service menu), X1AHIRU 9 -> 9. scene_lockstep --freeze-rng --visit: X1AHIRU, X1FUTTIN,
    X1FUTT_C 0 with different logic, the same visits in both runs (X1FUTTIN's complete-save state "the same values
    apart from speed": the hybrid was later at the smithy). The debug select's load states leave the leader at 400,400
    outside every room, hence the entry points; a full pass over a busy room (21 targets) takes about 3,800 frames, so
    give such rooms `--frames`. verify_cache.py keeps `lockstep -- --visit` results apart (`lockstep_visit.json`).
  - **Synthetic states** (`emu/state_variants.py KIND [ROW|FILE...] [--disc D]`): variants of a row's load states
    written beside them as `sc<N>[_<base>]_syn<kind>_load.state`, which the tests take as they take the others. The
    rule (the user's, 5 Nov 2026): only what the game itself could produce, so a difference found in one is one a
    player could meet; a fault of the original in one is noise, and "identical in real play" stays the headline.
    `boost`: a battle's deployed player units with HP 400, attack, defence and agility 200, move 9 (bases and
    current), message speed Fastest. Measured at 20,000 frames: X1BTL304 60 -> 61 functions run (its debug force wins
    anyway; the boosted battle ends at 5,420 frames instead of 7,560), X1BTL328 (the three-front shrines, 60 enemies)
    52 -> 62, still not over: what's left there is outcome dialogue (whose reinforcements got away), so the story
    flags matter more than strength.
    `story` (S3, 6 Nov 2026; the table `emu/story_points.json` gives each point's reasoning): most of the C no state
    ran is story events a scene runs by the entry it is entered at (game state +0x12: after a battle is won, on a
    first arrival), a few under story flags. Which scene sends which entry: the warp tables (header +0x18, words
    `entry << 27 | guard flag << 15 | exit << 9 | scene`, a guard skipping its word while set) and the scenes'
    scripted exits; a battle's exit 1 is the won end. A point is one of the user's chapter saves just before the
    event with only what the game does in between applied to its data: for a save inside the battle before, X007's
    end (won: flag 0x380 + battle, the rounds byte GS +0x120 + battle, GS +0x101 = +0x102; or Egress with the
    battle's egress hook); the flags the story sets in between (the scenes' own constant flag_set calls, in story
    order); nothing else. Each point is checked against the next real save, whose extra flags are the event's own,
    later scenes', the battle-won flag or flag bytes the event doesn't test. The row is then entered as
    scene_states.py enters it, the debug select's entry column set to the entry: `sc<row>_s<minute>_synstory<entry>`
    (a screenshot 600 frames on in Work/runs/synstory/). 46 points in 25 files (the after-battle scenes of battles
    1-27 and 31, first arrivals, Maya's morning after, battle 6's three endings, battle 27's lost-leader ending).
    `scene_cover.py --visit --frames 6000`: S3 36.3% -> 41.6% of the C's bytes run (4,149 -> 4,361 functions); 212
    functions newly run, all by these states (X1BTLAHL 17% -> 85%, X1DESUTO 25% -> 77%, X1DORA 20% -> 70%, X1SINKO
    22% -> 67%, X1LEMON 13% -> 52%; per point `Work/runs/synstory/points_newly_run.txt`). X1LEMON's entry 5 and
    X1Z_AS's entry 1 are cutscenes longer than 6,000 frames (14.7 KB of C still waiting in them). scene_lockstep
    --freeze-rng on X1BTLAHL, X1LEMON, X1DORA, X1DESUTO: the plain states' verdicts unchanged, the new ones 0 with
    different logic but X1BTLAHL's entries 1, 4 and 6: its start event (0x0605E06C) is wrong in C, reading GS +0x18
    for the entry (the original's `add #18` is decimal) and pairing the cutscenes with the wrong entries (the
    original's compares sit in delay slots: 1 -> 0x0605F628, 4 -> 0x0605E244 under 0xC6B, 5 -> 0x0605EB54, 6 ->
    0x0605F9E4); the plain states, entry 0 with GS +0x18 = 0, could not tell. Not reachable this way: what needs an
    answer or a menu choice (X1LECHA's "Are you prepared for the final battle?" behind the depot menu), scenario 2's data
    (flag 0x81B: X1BTL91, X1HNSNOP; 0x46D/0x8F3: X1ASBRK3's Justice Sword), a new game (X1HNSNOP entry 4), battle
    28's three fronts (X1KUNIEI, X1NISI, X1HIGASI). The chapter-7 save image's first header copy is damaged
    (story_states.py never read its 17 saves); state_variants.py reads the second copy.
  - **The whole system** (`tools/decomp/build_modules.py`, `emu/system_lockstep.py`, 5 Nov 2026): every module's
    hybrid built at once with a check that no two overflow areas overlap (the first build found three: X022 on
    X012's area, X031 and X033 on X026's; each has its own now), then the scene states played with all 32 hybrids,
    1ST's game code and the scene's own installed together against the pure original (modules the game loads again
    are reinstalled each frame). First runs: X1AHIRU and X1BTL304 0 with different logic (the battle "the same values
    apart from speed": everything in C runs faster, 258 of 3,000 frames equal). Sizes from the build reports: GCC's
    code for the 2,417 module functions is 88.1% of the original's bytes (each module 79-94%); 363 functions are
    larger than their own slot, which is all the overflow is.
  - **Packed modules, no overflow area** (`hybrid.py --pack`, `build_modules.py --pack` into
    `Work/decomp_build/S3/modules_packed`, 5 Nov 2026), so that real hardware runs them without a RAM cartridge. The
    slots of a module's C functions are the pool: a function that fits stays at its address; one that doesn't (or
    sits at 2 mod 4) goes into the free part of another slot (the tails GCC's shorter code leaves), its own slot
    keeping a jump (a 4-byte `bra` where the code is within its 4 KB reach, else `stub()`'s 12 bytes). Where no free
    part is big enough, a function that fits its slot moves too, leaving its jump, so that its slot opens (the shortest
    chain of such moves, breadth first): every original entry still works, and 32-bit relocations naming a moved
    function point at its slot, as with the overflow area. Code only moves where it stays resident whenever its own
    slot is: a file loaded inside a module's range overwrites the module's end while the head stays in use (X012
    loads X023 and X027 at 0x06078000, over its own end; X046 covers X005's end; the movie player X009 at 0x06037000
    covers X003's body; X013's first 4 KB is combat data during a combat scene), so such a part takes only its own
    functions' code (`S3_FILES`, `S3_DATA` in hybrid.py). Default builds (no `--pack`) are byte-identical to before
    (the 32 modules and 4 scene files compared). **23 of the 32 pack** (209 functions moved, 130 of their jumps a
    `bra`; the free bytes left are in each report's first line and the manifest: X012 8,628, X007 4,252, X032 3,128
    ...). **Since 9 Nov all 32 pack** with `build_modules.py --pack --pack-keep` (hybrid.py KEPT, below): 29 functions
    stay the original's code (1ST 13, X014 4, X003 3, X045 2, X005/X006/X016/X024/X026/X035 1 each), none carrying
    build option code. Whole-system lockstep with all 32 packed modules and the packed S3 scenes installed together
    (`system_lockstep.py --modules .../modules_packed --states load --freeze-rng`): 169 files, 0 with different logic,
    as before packing: the engine and every scene's C run together with no cartridge RAM. On 5 Nov **9 couldn't**:
    1ST, X003, X005, X006, X014, X016, X024, X035, X045. In each, a function's C is a few bytes over
    its slot and every slot that would hold it once emptied holds a function bigger still, so no chain of moves ends
    in a free part. The failed build names C that, shortened to fit its own slot, lets the module pack (a sufficient
    set, found one at a time): X006 0x06045504, X016 0x06088954, X024 0x0028C72C by 4 bytes; X005 0x06040BFC and
    0x0603EF04 by 4 each; X035 0x060889B4 by 8; X045 0x060A0018 by 12 and 0x060A024C by 8; X003 0x06036DB0 by 12,
    0x06036EB0 by 4, 0x06036FA8 by 2 (X003's first 2 KB, before X009's base, holds only its own code); X014
    0x0608B32C by 60, 0x06090F5C by 40, 0x06090C54 and 0x06099628 by 4; 1ST ten functions, 308 bytes (0x06015174 76,
    0x06014948 64, 0x060130F0 60, ...). `emu/system_lockstep.py` installs a packed module (its manifest entry lists
    every function's slot and code) a slot at a time (`install_packed`): a slot left original (saved inside, or not
    the original in RAM) keeps the functions whose code it holds original too. `emu/lockstep.py` installs packed
    hybrids too since 8 Nov 2026 (install_funcs(), below; before, a moved function's jump could go to original bytes).
    Tests (5 Nov): funcdiff `--quick --steps 500000` on the packed and the unpacked hybrid, the same state each: X011
    (b10 state5, 54 functions), X013 (state5, 144), X021 and X023 (`runs/x023/field12.state`, 34 and 62) give the same
    verdict for every function (X011's 2 grid differences, junk-pointer calls, in both); the only other lines are
    step-limit stops (`--quick`'s "apart", not counted), where the jumps' other lengths move the stopping point: one
    more such run for X023 0x0607C168, the same in all 12 without `--quick`. system_lockstep `--states load
    --freeze-rng` with the 23 packed modules and the other 9 unpacked: X1AHIRU and X1BTL304 0 with different logic,
    the same figures as all unpacked (47 states, 108 of 3,000 frames equal; 1,637 states, 258), three X002 functions
    left original with the saved-inside slots that hold their code. `tools/test_tools.py` has a case for each.
  - **Packed scenes** (`scenes.py build --pack` or `SCENES_PACK=1`: `hybrid.py --pack --pack-keep`, 8 Nov 2026), so
    that the scene C runs from the scene area as the original does (no cartridge RAM; an S1/S2 port's actor lookup
    tells scene code by its address, 0x0605E000-0x06067FFF, and code at 0x025C0000 isn't). A function no place is
    found for stays the original's code (**KEPT**, `-> kept original (no place)` in the report): the first that finds
    none (the biggest not fitting, pack_slots()'s order) is kept and the file packed again until it packs; the C is
    then compiled again with the kept functions as `ORIG_KEPT()` (sf3.h, `noipa`: the C calling one assumes nothing
    GCC learned from its C, such as the registers IPA-RA would keep live across the call) and packed again until no
    more are kept. Their 32-bit relocations point at their own addresses, where the original's code stays. A kept
    function runs the original's code, so a change its C makes on purpose would silently not happen: one carrying
    build option code (`OPT_`) fails the build. The kept list moves with every edit (a fix that adds an argument
    can push a function out): check the report's count after each round. The test
    tools follow: `lockstep.py` installs a packed hybrid a slot at a time (`install_funcs()`, from the report's
    `-> moved` lines, as system_lockstep's `install_packed`), `scene_lockstep --impact` reuses a state's result only
    for the same layout, `system_lockstep` installs a packed scene the same way, `funcdiff`'s `jump_target` knows the
    `bra` jump, and `scene_test` leaves out the kept functions ("N kept original" after the result). First file
    (X1BTL319): 114 functions, 5 moved, 1 kept (768 bytes of C for a 732-byte slot; 1,936 bytes free in 240-byte
    parts at most); function tests: the 5 moved the same as the original, the differing set a subset of the
    unpacked build's. All of S3 (9 Nov, round 3: packed, with the turn_to fixes and call_args): 169 files, no
    overflow, 12,900 of 12,969 C functions used (525 moved, 69 kept, 66 after the stack-argument trims); function
    tests 18 files with differences (21 unpacked before; 11 files better, the 4 worse explained: a sign bug fixed,
    a deeper cutscene reached by the automatic stubs, junk-argument table reads, a funcdiff run without end);
    lockstep 169 files, none worse, the one file with a difference as before (X1BTL311, AI timing). Projected from
    the reports: S1 133 kept, S2 89, PD 11 (10 after the trims).
  - **Planted faults** (6 Nov 2026, S3 X1BTL304's C, one at a time in a scratch build; the function tests, then
    lockstep on its 8 states): a flag id changed (0xC0F for 0xC10) and a sound effect changed (0xF0 for 0xF1) were
    each caught by the function tests (3 and 4 functions differ) and by neither lockstep run. The flag's branch runs
    only for unit 0x8E's event, past every state's 3,000 frames (the coverage file saying it runs was a 20,000-frame
    measurement; only X1BTL304's and X1BTL328's are). The sound command runs at frame 1015 of sc7_s0203, but lockstep
    watched no sound. Since then:
    - **Watched calls** (`lockstep.py --calls ADDR=N,...`; scene_lockstep passes 1ST's sound command 0x060128E8 and
      X002's flag set and clear, 0x0602A09C and 0x0602A0A8, each by r4): the tracing core captures r4..r7 at each
      watched entry; the two runs' sequences must be equal with identical logic, else one a subsequence of the other,
      or the state DIFFERS. On the clean build the sound commands of sc7_load and sc7_s0203 agreed (109 and 43
      calls); with the planted sound, call 19 at frame 1015 differs. In a battle the AI's timing takes apart
      (sc7_s0194, sc7_synboost: 2,225 and 2,568 of 3,000 frames equal) the calls part with the logic on the clean
      build too, so with logic that isn't identical a call difference counts only where the logic still agreed on
      99% of the frames before it and hadn't yet parted for good (30 frames in a row) within 2 frames: calls that
      part before the logic does, a fault the logic can't see (the planted sound). Calls parting with the logic are
      the speed rule's, logged as `part after the logic did, as speed`.
    - **The speed rule's blind spot**: a third planted fault, X1BTL304's flag_set(0x11A) left out of the function
      that plays that sound, changed the battle (48 logic bytes differing in time instead of 3, the runs equal on
      1,282 of 3,000 frames instead of 2,997) and still passed as "the same values apart from speed": a run that
      skips an event looks like a run that is behind. Its calls part at frame 1075 (the original sets 0x11A where the
      C goes on to clear 0x10D), but so does the logic, for good, the way an AI-timing battle's does on the clean
      build (sc7_synboost, frame 2562): lockstep can't tell those apart, and passes it; the function tests catch it.
      The log line also says whether the shorter run's calls are the start of the longer's (`prefix yes` / `prefix
      NO:`), reported only.
    - **All seven planted faults**, function by function against the clean log (X1BTL304 has 3 artefact differences
      of its own): the function tests caught 3 (the sound, the left-out flag_set, a wait 0x1E -> 0x1D), lockstep with
      the call watch 1 (the sound); nothing caught a flag id in a branch for unit 0x8E or a compare `< 2` -> `< 3` on
      `param - 0x81` (no grid row is 0x8E or 0x83, and no state reaches them), nor two faults inside 0x0605ED64, a
      function that already differs as an artefact (its first difference hides the rest). So: the grid should add
      the values a function compares its arguments with; artefacts should be settled with directives so their
      functions stay meaningful; and a state whose logic went from nearly identical to far apart against its last
      result (the flag_set and the wait faults: 2,997 -> about 1,300 of 3,000 frames) is worth a flag.
    - **Real calls in the regression tests** (`scene_test.py --captures`): after the grid, the calls the merge check
      captured in play (`Work/runs/capture/scenes_*`) are replayed on the current build, each from its frame's state.
      The pipeline keeps only the states its failed functions need, so a set without them is captured again from its
      load state with the settings in its pipe.json (capture.py is deterministic from a state; a median 5 s) into
      `Work/tmp/recapture/`. The summary line counts their differences with the grid's: `N functions, D differ; real
      calls: M functions, E differ`. Before this, scene_test vouched for merged C with the grid's made-up arguments
      only. S2 X1BTL218 and X1BTL52: 7 functions on real calls, 49 s for both files.
    - **Evidence per function** (`tools/decomp/evidence.py --disc D [--files]`, no emulator): each function in C (a
      library block once) by what vouches for it: lockstep runs it and real calls agreed, lockstep only, real calls
      only, the grid only, a grid difference, or nothing (base-library copies, tested by the library's own tests).
      6 Nov: S3 2,265 functions: 7% played with real calls, 31% played, 54% grid only, 2% differ (the documented
      artifacts), 6% untested; the PD 309: 13%, 41%, 29% grid only; S1 1,624 and S2 2,220: 20% and 22% real calls,
      71% and 73% grid only (no coverage measured for S1 and S2 yet, so "played" is unknown there).
  - **The constant grid by default** (6 Nov 2026): scene_test passes funcdiff `--const-grid` (`--no-const-grid`
    leaves it out; runs with `--args` never take it): up to 6 more grid rows a function, the values it compares its
    arguments with and their neighbours. It caught the two planted faults the plain grid missed; on all of S3's
    clean build it found no new difference (46 functions differ with it, 47 without, every one documented).
  - **Variables declared with their alignment** (`scenes.py aligned_syms`, 6 Nov 2026): a generated source declares
    each `extern u8 NAME[]` variable first with the alignment its address has in that file (4 or 2; the address
    is the linker's, so it is the true one). Declared as bytes, `*(volatile u32 *)&NAME` compiled to four byte
    loads, shifts and ORs (16 instructions for one `mov.l`), which also made the read tearable by an interrupt.
    S3's scene C in the overflow area: 190,492 -> 158,924 bytes (all 169 files built); S1 X1MY_BAR 8,548 -> 1,120.
    S1 X1MY_BAR, X1BTL102, X1ASPI_H built so: function tests 0 differ, lockstep 0 different.
  - **Calls short of their stack arguments** (6 Nov 2026, a scan of every disc's merged C: each original call
    whose pushed words are popped after it, against the C's call of the same target): Ghidra drops r7 and the
    pushed fifth argument of calls to unprototyped in-file functions. Found and fixed: S1 X1MY_BAR 0x06061240
    (5 files), PD X1BTLP06 0x06060BA4 (3 files) and X1BTLP08 0x06060C44, each passing an event handler's five
    arguments on; S3 none.
  - **The AI-timing battles** (S3 X1BTL308/311/325/336, S2 X1BTL230_R38): holding the random seed per game frame
    instead of per V-blank leaves X1BTL308's s0512 state differing the same way (the same two bytes), so the AI's
    work crosses game frames, not only V-blanks; proving these the same needs random draws independent of timing.
  - funcdiff compares a call through a module's export slot (`mov.l @(d,pc),r0; jmp @r0`) as a call of the code it
    jumps to: the ported S1 scenes call X005's code at 0x0603DBD4 directly, their C the export x005_obj_set_script
    (0x0603C93C), 15 of S1's first 57 packets.
  - `scene_pipe.py` runs the quick checks on every draft and packet before building (data and second entries never
    built, their packets say why; a compared global's signedness put right), its grid at 500,000 steps (S1's scene
    loops took 60 s a function at 2,000,000), and the converter casts an argument the code cuts right before a call
    (`extu.b`, `exts.w`; r8-r14 followed across calls): Ghidra leaves the cut out where its stub's parameter is
    narrower (S1 X1ASPI_C 0x0605E964's halfword item id passed whole to x002_item_data; 29 of the PD's 161 drafts
    gain casts). On X1ASPI_C, 3 of 5 drafts pass that failed before. Every merge is played in lockstep (the
    grid-only drafts taken out first when the scene differs): PD X1F3BKUP's start-up passed its one captured call
    with the frame waits stubbed and changed row 24.
  - **A function's own test options**: a comment `/* funcdiff: OPTIONS */` as the first line of a function's body
    makes scene_test and the pipeline test it with those funcdiff options too, in a run of its own (`--nargs`,
    `--load ADDR=WORK/...`, `--args`, `--set`, `--stub`, `--stack-fill`, `--per-frame`, `--steps`, `--nargs-default`;
    nothing else is taken), with a second comment saying why. For differences that are the test's own: an engine
    function's real argument count (PD X1BTLP02: x012_unit_move_range reads r4-r6, the grid's r7 differs), the
    overlay a scene loads, a valid structure instead of junk grid pointers. Test data built for it lives in
    `Work/decomp_build/<D>/scenes/testdata/`. The PD's fixers (5 Sonnet lists, 33 packets, 5 Nov) merged 19 and
    showed most of the rest equal only with such options.
  - **The kept functions tested unpacked** (11 Nov 2026). The C of functions a packed build keeps original
    (`kept original (no place)`) never runs there, so the files holding them (S3 26, S1 54, S2 34, PD 2) were built
    unpacked into `scenes_unpacked/` (overflow in cartridge RAM) and tested; 21 faults in 14 files, most in kept
    functions. What changed in the tools:
    - scene_test's automatic stubs (`auto_directive`) read a function's body with the macros it names and the bodies
      of the file's functions it calls, by name or address, those again likewise (`reached()`): X022 calls inside a
      macro (S3 X1BTL319's `SWITCH_TURN`, X1BTL328/329's `b8_cut_begin`) or behind an in-file wrapper (X1BTL319's nine
      `switch_N`) had run X012's code at X022's slots on leftover registers. X022's slot table covers its 107 slots
      (it stopped at 96: `unit_sync_grid` is 96). A slot the C declares itself, `CALLF(addr, type, (params))`, and
      names by no scene.h name is compared by those parameters (X1BTL329's AI hooks call X012's occ_get, two, where
      X022's camera_rotate has four). Test options changed for 1,420 functions of the four discs' own C, 373 newly
      stubbed. A function whose test only ever reached the step limit, or a junk path before, can now differ: the
      new differences were real bugs (S3 X1BTL306's growl counter, S2 X1BTL228's rows) or a call needing its own
      directive (S3 X1RYUTA 0x0601296C, the middle of 1ST's sound pump). After the FN1ST() wraps (round 13) scene.h's
      names are read through `FN1ST(0x...)`/`FN(0x...)` too: unread, the 1ST waits (`s1st_wait_frames`, `fade_wait`
      ...) went unstubbed in every function calling them by name (S3 X1BTL320 0x06061A14 ran past its wait into junk).
      Reaching further found real C faults (PD X1BTLP02 0x0605E28C: one deployment table for the three branches; the
      drafts' `(s16)((int)(short)(v >> 16) << 16)`, always 0, for an actor's z passed to camera_move or walk_to, where
      the original passes the whole `swap.w; exts.w; shll16`: S2 X1GURABI, X1SAR_E5 twice, S1 X1HOME) and
      two test artefacts: X1DREAM 0x0605E714 (S3, PD) calls X032 and X033, which it loads itself (loads stubbed: the
      state's bytes ran), so its directive stubs their exports; the port's cart hooks 0x02718428 and 0x027180E0 read
      two registers (funcdiff ARGS_READ; S1 X1BTL114, X1BTL119, X1OP103 compared leftover r7s); the battle AI's target
      pickers (S1 X1BTL123, X1BTL128, S2 X1BTL217, PD X1BTLP06/08/09/10), whose only wait is a debug print's under flag
      0x11e, reach X012's occ_get through an in-file helper, and the automatic rule compares X022's counts: they have
      directives with X012's (a rule by the C's x012_ names would be wrong: the drafts give X012 names to X022's
      cutscene calls, `x012_unit_slot_param` for `actor_turn_to`, `x012_e19` for `say`).
    - verify_cache's test key includes the `/* funcdiff: */` directives (a directive added to C whose code didn't
      change kept the old result). Its WORSE for a file with no earlier result means only "new, with differences".
    - **Ghidra's frame arrays never stored**, the class most of the bugs were: a list the original builds in its
      prologue at r15+0.. (actor ids walked or scripted together, X022 0x06070030's character list, a grid of rows)
      reached the draft as stack-argument variables (`a4 = 0x1f; a5 = 0x3d; ...`) or as separate `asStackY_*`
      arrays, while the call passes `&pipe_frame[0]`, which nothing wrote: the callee read stack junk. Found in S3
      X1BTL91 (2), X1BTL92 (2), X1BTL95 (2), X1BTL96 (2; 0x0605E6CC was placed C in the packed build), S1 X1BTL101
      (2), X1BTL103, S2 X1BTL228 0x0605F788 (as S2 X1BTL214 before). Look for it in every draft with `pipe_frame`:
      the original's constant stores between `add #-N,r15` and its first call against the C's writes to pipe_frame.
      Other faults found: a camera pointer typed `u32 *` (X1HNEND2: the yaw read from +4, the pitch stored as a word),
      an argument read through a pointer Ghidra never set (S1 X1BTL108 `pbVar5`), a callee's dropped arguments (S1
      X1BTL111 `f_060602C8(id, x, z)`, X1BTL117 the port's hook `0x027180E0(id, 1)`), s16 table entries read as bytes (S2 X1BTL228), an engine export called at its
      code address instead of its slot (S3 X1BTL304, `x022_unit_sync_grid`), and a leftover register the original
      passes (S1 X1BTL102: 1ST's frame wait leaves r5 = 3, which reaches `x007_unit_obj_replace`).
    - The unpacked lockstep is not a reference for long cutscenes in the overflow: S1 X1BTL101 0x0605E2E0 (its battle's
      opening) drifts from frame 239 (X003's text window opens about 66 frames earlier, sound 0x203 vs 0x201), and the
      original's own code copied to the same cartridge address drifts the same way, to the frame: code in cartridge
      RAM runs slower, and the engine's frame timing shows it. The same for the nine other battle openings whose
      unpacked lockstep differed (S1 X1BTL105, 112, 115, 126; S2 X1BTL202, 203, 204, 209, 214): each verdict line
      repeated exactly with the original's code in the kept functions' overflow places (the check is a scratch tool,
      orig_in_cart.py: the hybrid's `.ovl` with each kept function's slot bytes of the original written at its
      overflow address). The packed build keeps these functions original, so it is unaffected.
- **The other discs** (4 Nov 2026): `scenes.py --disc S1|S2|PD` (or `SCENES_DISC`) builds the scene files the
  unified build carries for Scenario 1, 2 and the Premium Disc from the same library. Its originals are
  `port_scenes.py`'s bank files (`Work/port/<D>bank/mod/<prefix>S<id>.BIN`: retargeted to S3's engine, message ids
  and file loads moved, same size, loaded at 0x0605E000; equal to unified131's), copied by X1 name to
  `Work/decomp_build/<D>/originals` (`index.json`: bank file and scene rows; S2 X1BTL230's per-row copies are
  `X1BTL230_R37`-`_R42`); each disc is a namespace of its own, cache and build in `Work/decomp_build/<D>/scenes`. The
  LIBSYMs (which name S3 files) resolve against the block's S3 model; a copy whose variables lie otherwise than the
  model's (`sc_view_rect_task`'s fields in 8 S1 and 6 S2 rooms, S2 X1BTL219's twin `sc_slot5_run`) stays original
  there instead of failing the file. `links` checks each copy against the model as S3's build has it
  (`SCENES_MODEL_OUT`); a copy of the same size with other instructions (a callee the file's C defines changes
  GCC's register use) is left to the tests. `cover` counts per file the functions and code bytes in C, the library
  copies left original, and on another disc those whose only C is an S3 scene's own (`cover_s3own.txt`). With the
  C of 4 Nov evening and `lib_xdisc.c` (below): S1 159 files, 4,813 of 8,592 functions in C (25.0% of the code
  bytes; 4,745 before the promotion); S2 196 files, 8,808 of 12,821 (49.3%; 8,706); PD 28 files, 1,473 of 1,792
  (71.5%; 1,412); `links` 0 problems on all three against S3's model copies; S3's 169 builds byte-identical with
  the new `scenes.py`.
- **Promotion** (`tools/decomp/scene_promote.py`): an S3 function in C only as one scene's own ORIG, with copies on
  the other discs, made a LIB block in `lib_xdisc.c` without an agent: the x1 file's macros applied (cpp), every
  in-file address through a LIBSYM as `resolve()` lines the literals up (a new one only where it moves no other
  block's literal off its LIBSYM), the file's functions it calls by name and the candidates its literals name
  promoted with it as one group (GCC compiles a call to a function the file defines with that function's registers
  in mind), library functions called by name through a LIBSYM naming them at the literal. A group is kept where the
  S3 file built with its blocks and its ORIGs taken out is byte-identical to the build with the own C, or (`--test`)
  where it isn't (GCC treats the own C's numbers and the block's symbol plus offset differently) and
  `scene_test.py` finds the functions the same as the original. A group that would link into another S3 file where
  the function isn't C yet is left out. The ORIGs stay in `x1<name>.c` meanwhile (an own function takes the place
  of a library copy at its address, so S3's builds don't change) until `scene_promote.py unown --apply` takes them
  out, once no session is appending to the x1 files. 4 Nov: 86 of the 94 candidates and 2 functions they call by
  name, 88 blocks from 30 S3 files (44 byte-identical, 44 in 27 groups other bytes and the same in scene_test); not
  made: 2 at addresses a lib file already names (`sc_wait_flag_task`, `sc_slot5_place`), 1 whose new LIBSYM would
  move another block's literal, 5 of X1DREAM grouped with one that calls an address no literal holds. S3 checks
  (169 files from one snapshot): with `lib_xdisc.c` every hybrid, overflow and report byte-identical to the build
  without it, `links` 0 problems; with the ORIGs taken out (what `unown` will do) 155 identical and 14 with other
  bytes whose `scene_test.py -- --quick` results are the same line for line, `links` 0 problems (575 functions).
  5 Nov: `unown --apply` done (36 files; S3 checks as above).
- **The other discs' own code** (5 Nov 2026). What S3 has no copy of: S1 3,723 functions (858 KB), S2 3,839
  (1,018 KB), the PD 296 (67 KB); S1 and S2 share little of it with each other (108 small functions), but within a
  disc a few hundred functions have copies in many files (S1: 285 functions, 2,306 copies, 62% of those bytes;
  X1ASCASL 0x0605F528, 1,250 bytes, in 157 files). So each disc has its own library beside S3's, in
  `decomp/<d>/scenes`: `lib*.c` whose LIB and LIBSYM lines name the disc's files (compiled after S3's library;
  `scenes.py` checks those blocks against their model copy on the disc, as S3's), and `x1<name>.c` for each file's
  own. `scene_pipe.py --disc D` runs the pipeline there (Ghidra drafts of `scenes_import.py --disc D`, states of
  `scene_states.py --disc D`, the unified image): `--plan` writes the disc's batches (`Work/decomp_build/<D>/scenes/
  batches`: S1 285 LIB + 1,417 OWN lines, S2 371 + 1,924, the PD 42 + 121), the shared ones become blocks of
  `lib_scnpipe_<d>.c` (`<d>_<file>_<ADDR>`, LIBSYMs `<d>s_...`), packets go to `Work/decomp_build/<D>/scenes/todo`.
  The PD (5 Nov): 122 of its 163 functions merged (32 blocks, 90 own), 41 packets; the PD at 1,679 of 1,792
  functions in C (87.1% of the code bytes, from 71.5%), `links` 0 problems, `scene_lockstep.py --disc PD
  --freeze-rng` 28 of 28 files identical (X1F3BKUP's new-game cutscene, a grid-only pass that never returned, made
  row 24 differ: back to the original, and the pipeline now plays a file in lockstep after merging such a draft);
  `scene_test.py --disc PD` the baseline's differences plus junk-argument ones in library C (`sc_hq_talk_start`
  under the actor id 1 reaches a PD block whose call Ghidra gave the function's own r6/r7, where the original passes
  what `x002_flag_test` left: X022's `say`, which reads two; `sc_map_set_heights` reading code bytes through a junk
  pointer).
- **Testing the other discs** (5 Nov 2026). Their scenes run only in the unified image (`Work/images/unified131`:
  4 MB cart, scenario banks, portals), each in its bank under its own scene numbers.
  - **States**: `python -I emu/scene_states.py --disc S1|S2|PD [ROWS] [--start STATE [--portal P] [--join IDS]]
    [--story DIR]` gives each row of `originals/index.json` a `sc<N>_load.state` and `sc<N>_end.state` in
    `Work/decomp_build/<D>/scenes/states` (each run's results appended to `states.txt`). Every row starts from
    `base.state`, a state in the bank where X008's field loop takes a scene request on the next frame: `--start` makes
    it from a state of the image (after the portal, if any), confirm tapped every 40 frames (cancel while the field
    menu is open) until a probe request is taken within 3 frames; `--join` then benches the active members and joins
    those character ids (`smoke_scenes.join_force`). A row is requested as `smoke_scenes.py` does (game state
    +0x10/+0x12 = row and entry 0, field state +4 = 999); the load state is saved once the request was taken and the
    row's file is at 0x0605E000 (header exact, 90%; about 30 frames on), the end state 2,400 frames later (confirm
    every 40 frames). A row whose file is the base scene's own (the area holds it on every frame) gets its load state
    25 frames after the request, before the reload. `--story DIR` makes `sc<N>_st<NNN>_load/end` from `story_run.py
    --states`' states (the row in the story's own force, flags and entry). 12-25 s a row. Bases (5 Nov): S1 from
    story_run's state 004 (`Work/runs/scenes_ports/s1_story`: X1SARA1, Synbios and Dantares), S2 from its state 005
    (`s2_story`: X1SAR_W, Medion's force), the PD from S1's base through the new-game portal 0x1CD with `--join 0`:
    with Dantares in the force every PD battle faults in X005's sprite directory (0x0603D200) about 350 frames in,
    with Synbios alone they play. Made: S1 171 of 173 rows and 11 story states, S2 203 of 204 and 10, the PD 30 of
    30. The rows that never load are those `cart/banks.c` redirects: S1 row 2 (X1OPMOV: a scenario bank's title is
    S3's; scene_test runs the file in X1SAMPLE's state, lockstep has none), S1 row 160 and S2 row 5 (X1DREAM after
    the scenario's COMPLETE save: the next scenario's new game; both files have row 4 too). End states in 1ST's
    fault handlers (the original's own fault in the port, not the C): PD X1KANSHO (the viewer, known), X1BTLPRE
    (calls 0x06088148, an engine address no field module holds: undefined instruction) and X1SEWIN (undefined
    instruction at 0x060C25B4, from SF3X's cart code 0x0243677C).
  - **Tests**: `scene_test.py --disc D` and `scene_lockstep.py --disc D [--image IMAGE]` (or `SCENES_DISC`) take
    originals, hybrids (`SCENES_OUT` as for S3), rows and states from the disc's namespace
    (`scene_states.disc_setup`); scene_test runs a file in the first of its rows that has a state, else in the first
    state of another file of its kind (battle or not), marked "(host scN, FILE)"; logs in the build's `test/` and
    `lockstep/`.
  - **Results** (5 Nov; S1, S2 and the PD built against the library after S3's merge pass, before the discs' own
    pipeline: 4,813, 8,810 and 1,473 functions in C, `links` 0 problems). funcdiff `-- --quick --steps 500000` (1 min
    an S1 file, about 3 an S2 or PD one): S1 159 files, 14 with a difference (14 functions); S2 196, 24 (30); the PD
    28, 7 (8). Scene lockstep `--freeze-rng`, 3,000 frames: S1 158 files, 182 states, 0 with other logic (166
    identical, 3 apart from timing, 13 the same values apart from speed); S2 196, 213, 1 (180, 12, 20); the PD 28, 30,
    0 (22, 1, 7). Every funcdiff difference but one is a test artifact, each reproduced (the same function with valid
    input agrees) or explained:
    - a junk grid pointer writing over the scene file's own code (read-modify-write of bytes that differ between
      original and hybrid, after which the runs part): the map editors `sc_map_set_terrain`, `sc_map_fill_terrain`,
      `sc_map_set_heights` and `sc_map_tiles_set` once the map header has bit 1 (battles, some towns), with a grid
      value such as 0x06030C50 taken as their cell list or range (S1 9, S2 16, the PD 7); with a real list or range
      (`--set`/`--args`) the same;
    - a junk pointer reading the file's code: `sc_light_gouraud` (S2 X1BTL51A: `sc_light`, never set in that state,
      points into the file; S3's X1SD_30 alike), `sc_list_obj` (S2 X1SAR_W, X1SAR_W5: list 59, past the scene's
      table), `sc_hq_sheet_add` (S1 X1SHOP_T: the game state as a sprite sheet, X005 turning its "offsets" into
      pointers in place; both versions end on an illegal opcode, another one each);
    - an entry contract: `sc_movmem_tail`, SHC's block move entered at its tail with -16..0 (grid counts above 0 run
      the original into data; S3's copies differ alike; with -16..0 the same): S1 4, S2 4, the PD 1;
    - stack junk shown: `sc_dma_test_frame`/`sc_dma_test_start` (S2 X1DREAM, X1ENDING, X1SAMPLE; S3's X1DREAM alike)
      print GFS's third figure, which the call may leave unset (the block's comment): with `--stack-fill` the same.
    No port differences: `port_scenes.py`'s patches change literals, so those copies don't match a signature, and
    `resolve()` leaves copies with other variables original. Lockstep: S2 X1BTL230_R38 (row 38) differs in the turn
    order of its second round (game state +0x33..+0x3F), the AI-timing class of S3's 308/311/325/336: the first
    round's order (frame 350) is the same, the original's next round comes at frame 1057 and the hybrid's later, and
    of its 55 C functions exactly two together reproduce it (`sc_lists_frame`, every frame, and `sc_land_effect`, the
    AI's terrain score; either alone gives the original's logic): their saved cycles move the AI's work across a frame
    boundary, and with the seed frozen per frame the next order draws other numbers. Where a "speed" verdict's change
    counts part (S1 X1BTL119: 198 against 498) it is a one-frame shift from `sc_mobjs_init` at scene start, after
    which `--auto`'s V-blank-tied confirm taps meet the dialogue at other points. (Both found by restoring function
    slots to the original's bytes in a copy of the hybrid and playing it again.)
    **The real fault**: S2 X1HNEND's `sc_hnend2_0605E938` (`lib_xdisc.c`, X1HNEND2's): six counters cycling from
    -300 to 300 read as `volatile u32` where the original compares them signed (cmp/gt); after the first wrap the C
    kept them at -300 and wrote 3 into the actors' +0x5C where the original writes 0. S2's state, its counters junk
    negatives, showed it; S3's lockstep (3,000 frames) never reaches the wrap. Fixed (`volatile s32`), with the same
    class in `sc_dream_0605E424` (`< 1` where the original has cmp/pl; S1, S2 and PD X1DREAM), `sc_epilog_0605E2A4`
    (`< 0`, never true unsigned; cmp/pz; PD X1EPILOG) and `sc_ending_0605EBE4` (`99 <`, cmp/gt): S3's X1HNEND2,
    X1DREAM, X1EPILOG and X1ENDING with the fix test the same (scene_test logs identical line for line, lockstep 0
    with other logic), S2 X1HNEND 0 differ. The class in `lib_scnpipe.c` and the x1 files (S3 only) went to the
    pipeline's converter (a 32-bit global compared with cmp/gt/ge/pl/pz is s32).
  - The states belong to unified131: a new port (`port_scenes.py`) changes the bank files, the originals
    (`scenes.py` copies them anew), the hybrids and the states. The first proof (4 Nov: S2 X1BTL201, X1SNIOKI,
    X1S2SRM2 from story_run's states, `Work/runs/scenes_s2`) is the same method by hand.

## Build options (F3, the Definitive build)

A change to the engine's behaviour (a bug fix, an improvement, a capacity change) is written into the module's C
under a named option, never instead of the original's code: `include/options.h` defines each one (off) with what it
changes and the `docs/BUGS_AND_FIXES.md` row it implements, and the C tests it as a plain constant,
`if (OPT_FIX_EXP_TIERS) ... else <the original's>`. A build profile (`profiles/<name>.txt`, one name a line) turns
options on: `hybrid.py ... --profile decomp/profiles/definitive.txt` (or `--opt NAME`) compiles with
`-DOPT_<NAME>=1`; an unknown name is refused. Checks for each option:

1. The Reference build (`--profile decomp/profiles/reference.txt`, nothing on) is byte-identical to the module's
   tested hybrid, so the option leaves the original's behaviour and every earlier test standing.
2. The Definitive build differs only in the option's function, and funcdiff shows the new behaviour: against the
   original module it differs, against a reference for the fix (SF3X's patch of the original where there is one)
   it is the same, on captured calls and random state chosen to reach the changed path.

| Option | Module, function | Fix | Checked |
|---|---|---|---|
| `FIX_ITEM_COUNTER` | X002 0x0602AB00 (x002_recompute) | item trait 20 (counter bonus) adds to record +0xAB, as trait 19 does to +0xAA; the original has no case for it, so "Counter +N" items did nothing (BUGS_AND_FIXES §1, 11 Nov 2026) | Reference build byte-identical (X002 equal to modules12p); funcdiff with a Counter Sword on character 0: only +0xAB differs (0 vs 20); characters 7 and 20 the same |
| `FIX_CD_STALL` | 1ST 0x06011CA0 (s1st_load_job) and `s1st_load_unstall`, a static function after s1st_sound_pump in its slot (0x0601293C: 272 bytes free; the job's slot has 36) | the CD load queue paused 31 frames with a read pending: the load slots open for read-ahead only dropped (as `s1st_load_drop`) and the pause lifted, SF3X build 55's watchdog; the paused frames counted in the high half of the read's frame count 0x06021554 (BUGS_AND_FIXES §1, 12 Nov 2026) | Reference build byte-identical (the 35 packed modules and manifest); the packed 1ST with it: the job 716 bytes in place, the pump's section 1,628 (the pump's 1,452 bytes first, equal to the option-off build's); S3 battles 301-329 (6 rows, emu/game_lockstep.py, images differing in 1ST's option only): the same values (3 identical, 3 apart from speed); Complete S1 battles 107-109 to their end |
| `FIX_KRAKEN_SLOW` | X019's monster records (data, 0x060A0EB0): `x019.c` writes records 0xA4 and 0xCA +0x3E/+0x3F by `DATA_AT` (sf3.h: a const array in section `.data_at.<addr>`, written over the original's data by hybrid.py and relink_modules.py, refused over code); S2's and the PD's records in their scenario X019 builds (`tools/decomp/banks_build.py` KRAKEN_SLOW) | the Kraken parts whose Slow and Support are 0 and 0 take 20 and 20 (the user's decision; BUGS_AND_FIXES §1, 12 Nov 2026) | Reference build byte-identical (X019 packed = modules_packed's, relinked = the banks' relinked); on: exactly the 4 bytes of the two S3 records (packed and relinked), and in Complete S2's X019 build S2's two records (`Work/runs/sf3x_cleanup_notes.md`) |
| `FIX_BLAZE_THAW` | X013 0x0608443C (x013_spell_hit) | Blaze (spell 1) hit: a target with record +0xA9 (frozen feet) set has it cleared and message 0x904 shown, as S1 (X013 0x06084644, message 0x7D7) and S2 (0x06084808, 0x86B) do (BUGS_AND_FIXES §1, 12 Nov 2026) | Reference build byte-identical to the X013 hybrid (code and overflow); Blaze build differs in that function only (380 bytes, 12 over its slot: the unpacked build puts it in the overflow area, `--pack` moves it into free space); funcdiff `--c`: the captured call (`x013p_s3_15`) and 13 runs the same; planted spell 1 with +0xA9 = 3 differs (byte +0xA9 written 0, commands 31 and 0x904 queued); +0xA9 = 0 or spell 2 the same; 200 random +0xA9 values differ only where non-zero; planted faults (message 0x905, spell id 2) show in a direct run's queue and record (12 Nov 2026) |
| `FIX_EXP_TIERS` | X013 0x06082268 (damage EXP) | the attacker's effective level by S3's tiers (+10 above class 31, 20 more above 71, as X002 0x0602A7F8) instead of S1/S2's boundary 63 (BUGS_AND_FIXES §1) | Reference build byte-identical to the X013 hybrid; Definitive differs in two bytes (the two constants); funcdiff Definitive against X013 with SF3X build 42's two-constant patch: the same on the 31 captured calls (`x013p_s3_*`) and 3,600 runs with the attacker's class random (character 7, state 7), against the original X013 different (30 Oct 2026) |
| `FIX_BOSS_RULES` | X013 0x0608030C (the snapshot), 0x06083AAC (the special a side shows) | the bosses' rules (classes 86, 106, 164) for enemy units only (id bit 0x80), not for party units with those class ids | Reference build byte-identical; funcdiff against X013 with SF3X build 42's two patches: the same for party character 7 in classes 86, 106 and 164 and an enemy in 86 and 164, with and without flag 0x135, against the original different for the party cases and the same for the enemies; the captured calls of the 7 battle folders the same (30 Oct 2026) |
| `PD_FLYERS_STATUS40` | X013 0x06085D00 (status 0x40) | movement types 5 and 6 immune, not 6 alone (the PD's) | against X013 with SF3X build 52's patches: the same for movement types 4, 5, 6 and 400 random ones; against the original different for type 5 only (30 Oct 2026) |
| `PD_SPELL68_CHECK` | X013 0x0608443C (a spell's hit) | spell 68's status 0x40 through that check with no terrain test, not set unconditionally (the PD's) | the same as SF3X's patch with the target's movement type 4, 5, 6 and 2,400 random runs; against the original different (30 Oct 2026) |
| `PD_CONFUSE_LEVELS` | X013 0x06085458 (the Confuse family) | the level tests "above 0", so levels 3-4 act as level 2 (the PD's) | the same as SF3X's patch on 600 runs with the level random; against the original different (30 Oct 2026) |
| `FIX_STAFF_SPARKS` | X014 0x060907B0 (a model's weapon kind) | item types 60-63 by one range test, so the Elbesem Staff (type 63: items 256 and 298) gets the staves' sparks | Reference build byte-identical; Definitive one byte other (the function was already in the overflow area at the same size); against X014 with SF3X build 42's patch the same for items 47, 55, 256, 298 and 300 random; against the original different for 256 and 298 only (30 Oct 2026) |
| `SCENARIO_BANKS` | the scenario layer, `s3/banks.c` and `include/banks.h` (`docs/SCENARIO_BANKS.md` §13): its own file (`tools/decomp/banks_build.py layer`, at 0x06024620, 1ST's old directory table; the other builds name it through `banks_map.h`); hooks in 1ST `s1st_cd_init` (the directory table to work RAM-L) and `s1st_load_job` (12 Nov 2026: while the CD queue is paused, the layer's stall watch `bank_cd_stall`, SF3X build 55's watchdog, when `FIX_CD_STALL` is off; the Complete S1 builds have that fix on; SCENARIO_BANKS.md 13.8.8); X002 `x002_item_row` (ids 300-317, the scenarios' own items, from rows the builder puts at X002's code region's end, `BANK_ITEM_ROWS`; the S1 scene C's item sites `BANK_ITEM_S1`: 13.8.9); their names and descriptions through X003's message openings (`BANK_ITEM_NAME_MSG` marks at 29 sites in X003, X008, X011, X017, X021, X023, X026, X027, X032, X035; the text in X003's relinked region), their icons (X026's tables, `BANK_X026_*`; X011's and X021's moved by the builder), their depot and deals counts (X002 `x002_count`, `x002_count_set`; the lists in X023, X026, X027 to `BANK_ITEM_LAST`): 13.8.10 and X002 (`x002_main`, `x002_front_row`, `x002_portrait`, `x002_new_game`, `x002_load`) and X008 (S1's numbering of a scene's actors: `x008_statics_place`, `x008_static_entry`); 12 Nov 2026, S1's battles (§13.8): a bank's battle block in its X007 build (`BANK_BATTLE`) read by X005 export 39, X007 (sounds, extra monsters, front mode 2 sheets, the key characters' defeat checks, S1's actor numbering: most through the layer), X014 (model pairs, own models), X012 (front mode 2 deployment), X013 (S1's Titan), X006 (the S1 battle backdrop bit); the S1/S2/PD scene C rewritten by `tools/decomp/unthunk.py --apply` (555 sites, 12 Nov 2026) | four scene sets on one engine: the bank switch, per-force stores, the S1/S2/PD scene C's file loads without the cartridge's thunks | off in every profile. Off, every build byte-identical to HEAD's (12 Nov 2026: the 35 packed modules and their manifest, the packed scene builds of S3 169, S1 159, S2 196, PD 28). On: the image "Complete S1" (`banks_build.py image`; the modules relinked, `banks_build.py relink`: the packed X002 has no room for the hooks) runs S1's opening without the cartridge (`emu/banks_s1test.py`); 12 Nov: S1's battles to their end against unified131, Save / Continue in an S1 church |

## Status

| Module | Functions in C | Checked |
|---|---|---|
| X015 (S3 combat-scene helpers, 0x0609D800) | **25 of 25, complete (27 Oct 2026)** (24 the disassembler finds + 0x0609F0D0): 0x0609D890, 0x0609D918, 0x0609D940, 0x0609DD44, 0x0609DF20, 0x0609E438, 0x0609E570, 0x0609E434, 0x0609E56C, 0x0609E8A4, 0x0609E8BC, 0x0609E980, 0x0609F0D0, 0x0609F1C0, 0x0609F214, 0x0609F384, 0x0609F3C0, 0x0609F610, 0x0609F6E8, 0x0609F748, 0x0609F898, 0x0609F8DC, 0x0609FA14, 0x0609FB94, 0x0609FBE4 | funcdiff: 12 grid sets + 303 captured calls (battles 1, 3, 4, 5), all identical (0x0609E8A4, 0x0609F6E8, 0x0609F898 never called there: grid only); lockstep: 10 battle states (battles 1-5) x 4,000 frames AI vs AI, logic identical (26 Oct 2026). 0x0609D890 (export 8, a developer test that never returns; nothing calls it): grid, its step-limit stops compared; 0x0609DD44 (export 1, opens a side's HUD) and 0x0609FB94: grid + 9 captured calls (battles 3 and 5), all 13 changed functions identical; lockstep 5 battle states x 4,000 frames, logic identical; 0x0609F748 (a side's three HUD icons): grid + 9 captured calls identical; lockstep 7 battle states (with the Defenda battle) x 4,000 frames, logic identical; 0x0609FA14 (a unit's status icons): 750 runs with random status bytes in unit 0x80's record (`funcdiff --random 0603133E-06031349,060B4400-060B440B`; a mutated icon id caught), lockstep 3 battles identical; 0x0609F214 (a side's name-window width): grid + 9 captured calls; 0x0609F8DC (the icons redrawn) and 0x0609E438 (export 10: side 0's HP gauge from its HP, the gauge task restarted; not called in the captured battles): grid + 240 / 200 runs with random status, HP and state bytes; with all 20 in C, every captured call identical and lockstep on 5 battle states (with the Defenda battle) x 4,000 frames, logic identical (26 Oct). 0x0609E570 (export 2, the HP gauges' per-frame task; void): 80 captured calls + 400 runs with random gauge state (`--random-words` on its word variables; a tick limit off by one caught) (27 Oct). 0x0609F3C0 (a side's window text): grid + 17 captured calls + 300 runs with random flags and HP values; 0x0609D940 (export 0, a combat scene's HUD state): 9 captured calls + 450 runs with random HP words; lockstep 3 battles identical with 22 in C (27 Oct). 0x0609DF20 (export 4, both sides' HP changed): 4 captured calls + 500 runs with random HP, shown values, hundreds and records (a mutation in the rising-hundreds branch caught; the first try wrote the HP bytes to the wrong address and never reached it); lockstep 5 battle states with 24 in C, logic identical (27 Oct). 0x0609E980 (the HP gauge's picture, 1,872 bytes; from Ghidra's draft checked against the disassembly): all six modes on a battle state (the mode is the fifth, stack, argument: `--args` takes a fifth value) + 480 runs with random gauge state, two mutations caught. With all 25 in C: every capture folder (14) and the grid identical, lockstep on 5 battle states (with the Defenda battle) x 4,000 frames, logic identical (27 Oct) |
| X013 (S3 battle results, 0x06080000) | **146 of 146, complete (27 Oct 2026)**: the disassembler finds 125, the traces' call edges and the code no found function covers (scratch gaps.py) 21 more (0x060823C4 shares an uncovered range with two others: check every prologue in a gap). In C: the combat-script writers (0x06081508-0x060815C4), the snapshot (find, HP change), regeneration (HP / MP due, amount, the turn-end messages), side and team tests, element and weapon tables (exports 8, 9), barrier nibbles, the luck level and death roll, support (friendship) types, bands, levels (export 11), best partner, bonuses, pair values (export 6), partners (export 3), reach, pair rate, KO loss, Soulmate roll, the spell power formulas (export 2 and its five), effect codes (spells 0x06086978, specials 0x060869CC), status commands 51, 52, 58, 59, 64, status turn ticks, poison at the turn's end, a lost turn, a hit (0x06083934), the target down, stat and max HP/MP raises, the height modifiers, the HP-change messages, Cure, instant-death damage, a unit down, weapon-skill EXP and points for damage and healing, status commands 53, 54, 57, 60, move/luck raises, the other-spells handler, EXP for healing and spells and its jitter, level-up, cast and use messages, sure-hit, critical spell roll, the two empty functions (Titan's after-hit, an empty effect). 8 in the overflow area | funcdiff: the grid (plain S3 battle-1 state), 1,000+ captured calls from 5 battles of the owner's unified128 states (with the plain X013 written in; the captures watch the hidden entries too), 360-480 runs per function with random record, action, friendship and snapshot bytes from a mid-combat frame (`x013b_u128_110/f48.state`) and the plain state, 20 mutations caught (five only after targeted arguments, a character target or a random PRNG seed); 0x0608687C differs in 1 of 40 random runs where a random target count runs the hit list (0x06087EBA) over code and both versions crash differently; lockstep with all 111 in C: battles 44, 61, 110 x 4,000 frames AI vs AI, logic identical; battle 85 identical apart from timing (flag 0x246 cleared a frame later at frame 2672, the original's intermediate state merged with the next change). unified128.state96 hangs in both runs once the plain X013 replaces SF3X's (not usable). **Plain S3 (27 Oct)**: the owner's states on the plain translated image (`GS-9203_V1.001.state4`-`9`: battle 1, mid-combat and the poison message; `state15`: battle 3), 5,550 captured calls (71-88 functions a state), all 109 tested functions identical in every capture folder (and the unified128 ones again) once captured stack buffers were compared properly; lockstep on all 7 x 4,000 frames AI vs AI, logic identical (state6 with 0x060810B8 left original, saved inside it). The town states (`state11`-`14`: shop, church, special deal) called no X013 function in 4,000 frames. **The other 35 (27 Oct)**: the attack (rolls, damage, specials shown, script, statuses, items given up), casts and items, the status spells, results and friendship, the turn start, the snapshot and export 0. Captures from the earlier folders and new ones with spell loadouts (`emu/capture.py --spells/--monster-spells/--statuses`; the AI still cast no status spell in 6,000 frames, so those are tested on random state); funcdiff identical on every captured call and 600-1,600 random runs a function (two plain-S3 and unified128 mid-combat frames); mutations caught, three only with targeted state (the last status message, Blessing on a side-8 target, the MP-short message: random state reached them too rarely, `MUT_R` fixes the rest of the state; the same state unmutated is identical), except boundary ones a random run can't reach (a 1-in-100 roll at 69, a flier at movement type 7, support types 13/14), each checked in the disassembly. Lockstep with all 146 in C: the 7 plain states and unified128 44, 61, 85, 110, 4,000 frames each AI vs AI, logic identical on all 11 (state6 and state7 were saved inside 0x06080F20 / 0x060810B8 and 0x0608009C, which stay original there). The use-item function's default grid (unit 0, zero arguments) on 15 capture states starts a garbage-length loop that runs past 20 million steps in both versions: their calls agree as far as the slower original gets (scratch `x013grid.py`); every captured call of it is identical. |
| X002 (S3 data library, 0x0602A000, resident from boot) | **88 of 88, complete (27 Oct 2026)**: the 82 the disassembler finds and 6 reached only by calls (0x0602B14C, 0x0602B1A4, 0x0602BC60, 0x0602C140, 0x0602C1A0, 0x0602D1A8). Records, flags, the force, friendship, saves and carried-over saves, items, deals and depot, spells, the stat recompute and stat changes, portraits, scenes (warps, the file loader, per-front rows, area flags), the opening and the main loop (export 0). 12 in the overflow area (0x026F6000) | funcdiff: the captured calls of the 11 plain states (`x002p_s3_*`: battles 4-9 and 15, towns 11-14) and of the boot's new-game window (`x002_boot760`, 1,929 calls) identical; 20-2,100 random runs a function per argument shape (records, flags, the force, friendship, counts, item rows and tables in the module's own data), identical; new game (X033's character creation: 11,326 X002 calls) compared to completion: every call, result and the logic memory at each return identical; 25 mutations caught, 12 only with targeted state (class 31 and 71, sex, a count of 9, a 106th rare item, scene 93, a synthetic warp table, the per-front table's last row), each with its unmutated control the same. lockstep with all 88 in C, the 11 plain states x 4,000 frames, `--freeze-rng`: towns identical, battle 7 identical apart from timing, the other five battles the same values apart from speed (one event-flag byte's short pulses at other times). The main loop (saved inside in every state) on the boot test, 6,000 frames from power-on through the logos and the title's attract (the `--auto` input never pressed Start, so the file menu and name entry weren't reached; corrected 30 Oct 2026; with `--title` on to Begin, the name entry and the new game, 8,000 frames: the stat rolls of that new game follow 1ST's time-advanced seed, so the records end with 372 other bytes, as the original's own do (about 350) with Start pressed a frame or two later: timing): the same 24 states in order, apart from 6 bytes whose intermediate values during new-game creation (frames 781-788) each run catches at other points, equal again from there |
| X012 (S3 battle library, 0x06070000; X022 takes its place in cutscenes) | **206 of 206, complete (27 Oct 2026)**: the 181 the disassembler finds and 25 reached only by calls. Map cells and range maps, record fields, the AI word and slot bytes, battle tables and slots, the flood fill (export 0) and its height factors, move ranges, the path search and its wrappers, weapon and spell reach (the range collector), spell areas, attack positions, unit lists by side, occupancy and blocked cells, regions and triggers, placement, deployment and reinforcements (exports 8, 10, 24), castable spells and usable items, the attack scores, routes, the AI turn (export 22) and every strategy (exports 35, 39, 45, 47-51, 53, 60, 61, 63; the action slots, a force member's turn, the target pick, wandering, healing). 26 in the overflow area (0x026F7800) | funcdiff on frames of battle ids 81 (the owner's plain `state4`-`9`) and 83 (`state15`): the grid, 2-600 random runs a function, and the capture folders' calls (`x012p_s3_4`-`9`, `15`, every function start watched; calls of functions with more than four parameters are skipped, their stack arguments aren't captured), identical apart from the documented artifacts (garbage-pointer and invalid-value random runs, ENGINE_NOTES "Testing X012"). Where the original reads stack slots it never set (wandering's weights, magic's empty lists, a force member's plan record) the C uses the stand-in 0x0607, the word the captured calls found there most often: with `funcdiff --stack-fill 0607` all 73 captured calls of the AI points and the strategies' grid runs are identical, and the AI turn for a force member differs only in its plan record's unset act bytes. 29 mutations caught (each control the same; targeted state for healing, paths, type-2 spells, spawn groups); 5 equivalent. Battle 83's spawn tables showed unit_move_to_group reading the side twice (fixed). lockstep with all 206 in C on the 7 states x 4,000 frames AI vs AI, `--freeze-rng`: logic identical apart from timing (states 5, 7, 8) or the same values apart from speed (4, 6, 9, 15) (28 Oct 2026) |
| X007 (S3 battle module, 0x06054500; X008 takes its place in the field) | **107 of 107, complete (28 Oct 2026)**: the battle's main loop (export 0: start, rounds, reinforcements, loss and victory checks, each turn, the combat scene with the heap over X011-X013, the key characters' defeats, Egress, the end), the turn order and fronts, the player's turn (steering, the command and item menus, give, equip, drop, magic), the AI turn on the map, target picks, the free-look map and the map menu, searching chests and events, items received, unit and map objects, sprite sheets, markers, the ground marker, textures, statics, the HUD icons and value windows. 12 in the overflow area (0x026FA000) | funcdiff on the plain states' captures (`x007p_s3_4`-`9`, `15`) and grids on a mid-battle frame (P7) with what the interactive code waits on stubbed (`--set`), menus answering in turn (`--stub`) and the pad changing per frame (`--per-frame`); each grid run checked to reach its path's end (scratch fdend.py). The battle: 18 paths, the player's turn 23, the free-look map 13, items received 4, all identical; the attack path found a wrong argument to X014 export 33 (the original reads its slot after pushing the fifth argument), fixed. 17 of 18 mutations caught (the glide's speed acts only through X005's frames). Artifacts: X012's stale act bytes in the AI turn (with `--stack-fill 0607` only act +0x65..+0x87), a texture copy's hardware-write order and the debug sheet register's crash on garbage grid arguments, calls into X012 while the combat heap or the field holds its area (state 8, state 15). lockstep with all 107 in C on the 7 plain states x 4,000 frames AI vs AI, `--freeze-rng`: logic identical (4, 5 apart from timing; 15 the same values apart from speed); state 15 loads X007 at frame 682, so battle 83 runs in C from its start (also 15,000 frames). The player's turn and the menus aren't reached in `--auto` play: funcdiff only (28 Oct 2026) |
| X011 (S3 battle menus, 0x06068000; X021 takes its place in the field) | **54 of 54, complete (28 Oct 2026)** (the 54th, 0x0606B120, a dead copy of export 12 the first C had overwritten, added with X021): the icon menus (export 16 and the record export 17 makes: windows, the slide, the pulse, the pad, the description window, the labels), the command menu (18), the spell menu and its level pick (8), the item menu (9), the map and item command menus (21, 11) and export 10, the yes/no question (12-14), the status windows (19, 20: snapshot, width, name plate, gauges drawn per pixel, readout, status icons; 22 the statuses' icons), the land effect window and its task (25, 26), export 23's test loop, the icon composer (15). The icon tables are read through data words 4 and 5 (the original's literal words lie inside the C's code; the translated disc rewrites word 5). 8 in the overflow area (0x026FC000) | funcdiff on captures from the owner's plain states with random input (`emu/capture.py --monkey`, 8 folders): the 41 functions that don't wait on the pad, 7,765 captured calls and the grid, identical. The menus and the question with the pad changing per frame (`--per-frame`, the GS button masks set): 27 paths, identical, each run to its end. 13 mutations caught (three with targeted state). lockstep with all 53 in C on the 7 plain states x 4,000 frames, `--freeze-rng`: AI vs AI logic identical on all 7; with random input on the player's side (`--monkey 1`, `2`, following the game's frame counter; random play calls the command menu, the map menu, the spell and item menus and the question: 132, 98, 55, 19 and 2 times in the capture folders) identical on 13 of 14, the 14th apart from the play time a save stored (a V-blank count). Input tied to V-blanks parted on state 4: one game frame took 3 V-blanks in the original and 2 in the C (ENGINE_NOTES "Testing X011") (28 Oct 2026) **12 Nov 2026: from the original disc (S3JP).** Until then the C followed the fan translation's patched image (`docs/TRANSLATION_CHANGES.md`), different in `x011_readout` (the level's digits, 3 for the original's 2); now the original's values, hybrids built from S3JP's module (`Work/S3/`; every byte outside the C slots equal to it; Reference profile = default build). Tested on S3JP states (`Work/states/s3jp`: power-on with `bootstep`'s input, battle 1; captures `--monkey 1` / `--auto` there): funcdiff of `x011_readout` on 31 captured calls and the grid: same; the translation's value: DIFFERS; lockstep on 2 battle states `--auto` and `--monkey 1`: identical |
| X021 (S3 field menus, 0x06068000; X011 takes its place in battle) | **34 of 34, complete (28 Oct 2026)**: X011 without the battle's parts, every function the same instructions as an X011 one apart from addresses (scratch twins.py, twindiff.py), so the C was made from `x011.c` (scratch make_x021.py: the address map, the X011-only functions left out) and each body checked against its twin's text (check_x021.py: only the spell pick, the item pick, the command menu and the renamed main menu differ). The icon menus (16, 17), the spell and item picks (8, 9), the field's main menu (10), the item menu (11), the question (12-14), the icon composer (15), the command menu (18); a dead copy of export 12 after export 9 (X011 has one too). 6 in the overflow area (`--ovl 026FF000`, X011's base) | funcdiff on captures from the owner's town states 11-14 and 15 with random input (8 folders; three re-run alone after running out of memory in parallel): the 23 functions that don't wait on the pad, 15,123 captured calls and the grids, identical except 0x060689D8 (the level marks) on three junk grid sets (window 1, -1 or 7: X003 linking into garbage until the step limit, or writing into X021's own code, which differs). The menus with the pad per frame: 29 paths (each spell and item pick path, a first spell or item missing, the main, item and command menus, the question and its callers), identical, each run to its end; they caught the one generator slip (`FREE_ICONS` cut to an empty macro). 7 mutations caught (the X021-only differences). lockstep with all 34 in C on states 11-15 x 5,000 frames, `--monkey 1`, `2`, `--freeze-rng`: logic identical on 6 of 10, the other 4 the same values at different frames (the field menu's remembered choice, game state +0xFC, with `--show`) (28 Oct 2026) |
| X026 (S3 HQ menu, party screen, depot, 0x06078000; X023, X025, X027, X033, X044 take its place) | **65 of 65, complete (28 Oct 2026)**: the 54 the disassembler finds and 11 it doesn't (0x06078038, 0x0607808C, 0x060780C8, 0x060780DC, 0x060780F0, 0x0607A3F8, 0x0607A6C4, 0x0607BC38, 0x0607BDC0, 0x0607C8D0, 0x0607C8F8). The HQ menu (export 1), the party screen (0: lists, grid, FACE32 pictures, the member's window, the cursor, swaps), the depot's withdraw (2) and deposit (3) with their pickers (the depot in pages, the members with a portrait and three panels, a member's six slots), the merge sort of the depot's equipment, the icon records; the unused ones (a debug error line, record getters, the gold change, a count window, X023's promotion panel). 15 in the overflow area (0x02700000) | No state has X026 loaded but an SF3X one (the owner's state 2: extension characters hang the vanilla screen), and no vanilla HQ state: no captures, no lockstep. funcdiff on the owner's state 15 with X026 written in (it loads the module itself), FACE32C at 0x06090000 and ITEM_CG.DAT at 0x002D0000 (`funcdiff --load`, new), the button masks set, X003's say and X017's portrait (export 7, a CD wait) stubbed, the depot filled with `--set` (9 kinds, two pages): the grid on the 56 functions that don't wait on the pad, identical except two junk sets: the icon list (0x0607C5F0) with window 7 and the stack's junk as its count and mode, and the merge sort (0x0607CC54) on ranges the game never passes (7 to 0x060B4400, -1 to 0), each running past its frame until both versions crash at different points; on real arguments (item lists in both modes and both layouts, depot ranges whole, empty and partial) both identical; pad paths (`--per-frame`, each run to its end), 39: the party screen's moves, swaps both ways and twice, the hero's and Gracia's refusals, through export 0 (its X002 export 26 makes state 15's 7 + 7 a 12 + 2) and through the screen itself (7 + 7: the jump right into the reserve, the walk back) (12); the HQ menu's four answers; the withdraw (13: an empty depot, cancel, a full bag, equipment worn or not and the old piece kept or sent back, equipment the member can't wear given or taken back, usable items, the second page, the depot's paging, the member list's scrolling) and the deposit (7: an item, the slots, the key item, a full kind, a hand item, the list), the question (3: yes, no, left and right): identical. X003's 12 windows aren't freed under funcdiff (their close ends in X003's frame task), so a path keeps to one round of windows and the depot paths answer X026's question with `--stub`. Coverage of the paths in the original (scratch x026_cover.py): 53 of 65 functions reached; the other 12 are the 9 unused ones, the class panel (mode 6, which no caller passes), the gold window (only the unused gold change calls it) and 0x0607D584 (an icon record remade), all in the grid. 15 mutations caught (`mutmod.py` env MUT_ONLY: an internal function mutated, its export run; three first missed showed paths that didn't reach them: export 0's refill, a cursor offset only the hands use, a value overwritten later) (28 Oct 2026) |
| X017 (S3 member list and status pages, 0x06088000; X014, X018, X032, X035 take its place) | **48 of 48, complete (28 Oct 2026)**: the 41 the disassembler finds and 7 it doesn't (0x0608A260, 0x0608A4C4, 0x0608A918, 0x0608CFAC, 0x0608D050, 0x0608D078, 0x0608D60C). The member list (export 0: windows, the list's three pages, scrolling, arrows, the input), a unit's summary (2) and the test loop (4), summary then pages (3), the status pages (1: four tabs, the cursor and descriptions, the friendship page, turning to the member before / after), icons, level marks (5), the spell, worn-item, item and status views, the portraits (6, 7: files, offsets, FACE64M groups, the load callback). 4 in the overflow area (0x026FD000) | funcdiff on captures from the owner's plain states with random input (7 folders; towns and battles): the 43 functions that don't wait on the pad, 2,023 captured calls and the grids (5,371 runs), identical except grid runs with junk window pointers (X003 writing through them until the step limit) and with the status page's cursor variables as stale states hold them (PAGE_MODE 0x99: indexes far outside the four-entry arrays; a status page zeroes them first); the same functions with real windows and in-range cursors identical. Functions with 5+ arguments (icons, sprites, the cursor, portraits) through their callers' captures and the pad paths. The screens with the pad changing per frame (`--per-frame`): 32 paths (the list: confirm, cancel, down, up, scroll, pages, a unit not listed; the status pages: each tab, the cursor on each, left, member before / after; the summary of a character and a monster; summary then pages; the test loop) plus the list's rows on each page and mode with a real window (24), identical, each run to its end; they caught one bug the captures didn't (the page cursor's row height, a branch read backwards). 13 mutations caught. lockstep with all 48 in C on states 11-15, 4, 5 x 5,000 frames, `--monkey 1`, `2`, `--freeze-rng`: logic identical on all 14; random play reaches 30-31 of the functions in the towns (the trace core's coverage, counted while X017 is loaded) (28 Oct 2026) **12 Nov 2026: from the original disc (S3JP).** Until then the C followed the fan translation's patched image (`docs/TRANSLATION_CHANGES.md`), different in `x017_list_draw` (the third page's columns), `x017_page_part` (the tabs), `x017_page_friends` and `x017_page_desc` (y -1 for 0); now the original's values, hybrids built from S3JP's module (`Work/S3/`; every byte outside the C slots equal to it; Reference profile = default build). Tested on S3JP states (`Work/states/s3jp`: power-on with `bootstep`'s input, battle 1; captures `--monkey 1` / `--auto` there): funcdiff on 511 captured calls and the grids: `page_part`, `page_friends`, `page_desc` same in all; `list_draw` same but 2 captured calls where the original stops at the step limit (the old C against the translated module the same, so the harness's); the translation's values: all four DIFFER; lockstep on 2 battle states `--monkey 1`, `2`: identical |
| X003 (S3 text and windows, 0x06036800, resident in the field and in battle) | **83 of 83, complete (29 Oct 2026)**: the 67 the disassembler finds and 16 it doesn't. Windows (12 at 0x0603BEC0: open, close, size, scale, turn, layers), their elements (a pool of 48-byte records, each with a VDP1 texture slot), messages (Huffman-coded by the character before, expanded into 16-bit codes), the characters (8-, 16- and 24-byte glyphs, outline and shadow), the typing task (three text streams, waits, the speaker's mouth), the shade task, cursors, dimming, numbers and names, the debug menu. 14 in the overflow area (0x02706800, 1,332 bytes) | funcdiff on captures from the owner's plain states (`x003_s3_*`: battles 4, 6, 8, towns 11-14, 15; AI play on 4, random input on the rest, `--monkey 1`, `2`; 71,841 calls, every function start watched) and the grid, identical apart from two artifacts, each traced: 0x060390B0, 0x06039D0C, 0x06039D44 and 0x06039E04 on grid sets whose message id is really a pointer (0x060B4400, 0x06030C50) decode garbage until the step limit and stop at other points (stopped at the same progress, equal at 20 step counts); the typing task's replays on battle 4 crash into the exception screen in both versions at the same call, which prints a return address that differs only by the C's layout. Functions with 5+ arguments: 7,038 captured calls with their stack words (`x003k_s3_*`, the 8 states), identical. 15 mutations, 14 caught in 14 functions (each control the same, but for the line break's step, caught through its caller 0x060390B0 on messages 7 and 60, whose control differs only on the pointer ids), one not (the typing task's wait limit for code 5, never reached in the captures). lockstep with all 83 in C (resident: in C from the first frame) on the 8 states x 5,000 frames, `--freeze-rng`, `--auto` on 4, 6, 8, 15 and `--monkey 1` on 11-14: logic identical on 8 and on 6 apart from timing, the other six the same values apart from speed; none with different logic. Found: text code 14 sets x twice, a waiting stream stalls those after it, a glyph's outline reads before its buffer (BUGS_AND_FIXES, candidates) (29 Oct 2026) **12 Nov 2026: from the original disc (S3JP).** Until then the C followed the fan translation's patched image (`docs/TRANSLATION_CHANGES.md`), different in `x003_expand`'s code 26 (2 + 2 + 3 name characters, the original's 2 + 1 + 2); now the original's values, hybrids built from S3JP's module (`Work/S3/`; every byte outside the C slots equal to it; Reference profile = default build). Tested on S3JP states (`Work/states/s3jp`: power-on with `bootstep`'s input, battle 1; captures `--monkey 1` / `--auto` there): funcdiff of `x003_msg_width` and `x003_expand` on 9 code-26 messages of X5Z_AS (S3JP's bank loaded at 0x00200000) and 3 others: same in all 12; the translation's values: DIFFERS (widths 202 vs 227 ...); lockstep on 2 battle states `--auto`: identical (one apart from timing); `--monkey 1` on one state parts at frame 414 (flag 0x109) with the old C alike: not this change (open) |
| X008 (S3 field, 0x06054500; X007 takes its place in battle) | **101 of 101, complete (29 Oct 2026)**: the 86 the disassembler finds and 15 it doesn't (0x060551FC, 0x06055218, 0x060552F0, 0x060561B8, 0x0605637C, 0x060563E4, 0x06056684, 0x06056DA8, 0x06057034, 0x06057B74, 0x0605A1F0, 0x0605ADA0, 0x0605AE80, 0x0605AEC4, 0x0605AEF8). The field (export 0: set-up, the loop, the regions), the walk and its walls, the scene's events (talk, examining, chests, step-on, exits, items and spells used), the guide, the field effects of items and spells, the field level-up, the menus (magic; items: use, give, drop, equip through X035; the member list's four pages, the picker, portraits, the icon panel, the info windows), export 15 (the shops' "who for this"). 23 are X007's twins, the C made from `x007.c` (scratch make_x008.py: the address map, X008's own messages). 9 in the overflow area (`--ovl 02708000`, 1,912 bytes) | funcdiff on captures from the owner's town states 11-14 (random input, `--monkey 1`, `2`) and 15 (`x008_s3_*`, 9 folders) and the grid: 86 functions on 9 folders (each on 3 to 9), 9,657 captured calls, 13,761 runs, 41 of the functions reached by the captures, identical apart from three artifacts, each traced: the debug wall line (0x06054608) leaves the VDP1 line command's points C and D as the stack holds them (the C's frame holds other words there); the member list (0x06059940) with a junk start of -1 reads the halfword before its array, which the original keeps at the bottom of its frame and the C above window_new's fifth-argument slot; the menu panels (0x06057930) with window 7 and a pointer as the page decode garbage until the step limit (stopped at the same write, all 18,605 bytes written equal). The field loop (export 0) once on the grid, the same to the step limit. 3 functions compile to the original's bytes (0x06057B74, 0x0605A50C, 0x0605ADA0). The wall test (export 14, called only for pushed objects, which no capture has) on 24 points built on the walls of the leader's cell (on a wall, 15 and 17 units across, past an end): identical. The field effects (no capture or grid run reaches 20-29) on real units: every effect, cure with statuses set, move at 9, a level gained with X033 loaded, return with no church kept: identical. The interactive functions with the pad per frame (`--per-frame`, X003's say stubbed, X035 or X033 loaded where needed): 37 paths through the magic menu (cancels, members without spells), the item menu and its use, give, drop and equip (X035: a slot, an item, a worn item used), the field level-up (none gained, a level), the button wait and export 15 (cancel, confirm, moving, scrolling, not a member): identical, each run to its end. The magic menu past a spell's confirm doesn't end in the original under funcdiff (5 paths: the icon menu then closes a window that X003 frees only in its frame task, the limit X026's paths met), so its field effects were run directly (above). 16 mutations caught in 16 functions, each control the same (5 only with targeted state or arguments: an event's id, region byte 35 set, a type-5 cell, the objects A scans, the wall test's points; the captures' town has none of these). lockstep with all 101 in C on states 11-14 (`--monkey 1`, `2`) and 15 (`--monkey 1`) x 5,000 frames, `--freeze-rng`: logic identical on 8 of 9, state 11 with monkey 1 the same values apart from speed; the field loop and examining are on the stack in all of them (left original), so battle 1's state 9 ran on (`--auto`, 12,000 frames) into the field X008 is loaded for afresh at frame 3,648, whole, and the hybrid with it: logic identical on all 12,000 frames (95 states); state 15 likewise on through battle 3 into the field, X008 loaded afresh and whole at frame 24,654 (36,000 frames, 796 states): identical. The tool on the way: GCC's arithmetic shifts by 16-31 linked to 1ST's (`hybrid.py` LIBGCC), switch tables kept out of .rodata (`NO_TABLES`), X002's stubs called as the original does (0x0602A084, not the function behind it), ARGS_READ for X002, X021 and X022 calls and through export jumps. Found: the equip screen's use of a worn item looks up the wrong item's event, and writes the message speed back unchanged (BUGS_AND_FIXES, candidates); X007's and X008's exports 7 and 8 shut and open a chest's lid, named the other way round before (29 Oct 2026) |
| X014 (S3 combat scenes, 0x06088000; X017, X018, X032, X035 take its place) | **406 of 406, complete (29 Oct 2026)**: the 329 the disassembler finds less its false start 0x06090B0C, and 78 it doesn't. Export 33 (X007's call with the two sides: the models and scenery loaded, X013's command script run, the outro), the script runner and its commands' game changes (attacks, spells' hits, drains, deaths, statuses, EXP and gold, level-ups), the message window and the HUD calls, the two models' places, the camera (three records, its paths, the fit of exports 87-90), the stage, the backdrop and the horizon, the scenery, the floor of a stage-less side, the sprite effects, the ribbon, the pulses, the models (parts and points, bounds, part streams, status effects, the vanishing, items, animations: keys, the quaternion tween, the packed tracks), the debug display. 88 in the overflow area (`--ovl 02702000`, 16,492 bytes); 13 compile to the original's bytes | funcdiff on captures from the owner's plain battle states 4, 6, 8 and 15 (`x014a_s3_*`: 16,617 / 14,929 / 17,387 / 15,771 calls, every function start watched, stack words for 5+ parameters) and the grid: 393 functions tested (the 13 that compile to the original's bytes need none), 272 of them reached by the captures, 62,302 captured calls, 80,902 runs, identical apart from these, each traced: export 33 with junk sides waits on a CD load that never comes (the poll counter at 0x06022697 differs by the 4 polls more one version fits in the step limit; stopped at the same poll, all 167,591 bytes written equal); 0x06089250 writes `p[1] = 0xFE` twice where GCC drops the dead first store (RAM equal; seen only as one hardware write fewer when a junk model lies in unmapped space, also through 0x060975DC, a junk model's animation direction); 0x0608B0F4 and 0x0608B128 on the grid call the effect section the state hasn't loaded and crash in different garbage; 0x0608F970 on junk stages loops forever (stopped at the same write, all 65 bytes written equal); the parts parser 0x060946D4 on a junk part stream likewise (stopped at the same write to 0x0609CF8B, all bytes written equal); 0x06094854 with a junk file id (0x060B4400): 1ST's file lookup leaves its size outputs unwritten, so each version goes on with its own stack leftovers; 0x060982B8 with a junk function pointer runs data as code and stops at other points; the gouraud numbering 0x0609623C on junk polygon lists writes until the step limit (stopped at the same write, all 170,038 bytes written equal); the horizon 0x06090630 (and the frame task 0x0608AC48 that calls it) on `x014a_s3_15`'s first frame (1188) reads its unwritten screen point, where the original finds two registers 1ST 0x06014354 pushed just before and the C (its frame laid out otherwise) older leftovers, so the line-scroll table differs, with or without `--stack-fill`. The pass found one slip of the C's: a model moved (0x0609566C) read the list's pointer once where the original reads it again for each word, which differs only when an entry overlaps the list (junk grid pointers); fixed, and identical on all four folders. The tool caught its own gaps on the way: 1ST's look-at 0x06009BF8 reads r4-r6 (ARGS_READ), and a run's writes are now folded into the RAM image and a capped list of hardware writes as they come (a list of them all ran out of memory on loops retried at 20,000,000 steps). 15 mutations caught in 13 functions (each control the same; the quaternion's two through its caller 0x06095950). lockstep with all 406 in C on the 7 plain states (battle 1: 4-9; 15) x 4,000 frames AI vs AI, `--freeze-rng`: logic identical on all 7 (6 apart from timing; 7 and 8 saved inside a scene, the functions on their stacks left original); after the model-move fix again on 4 and 15: identical. Found: a part's turn between keys ignores the quaternions' sign, the horizon set from a register on a scene's first frame (BUGS_AND_FIXES, candidates) (29 Oct 2026) |
| X005 (S3 objects, sprites and the camera, 0x0603C900, resident in the field and in battle) | **130 of 130, complete (29 Oct 2026)**: the 79 the disassembler finds, the 39 field accessors of script ops 21-23 (table 0x06041780) and 12 others it doesn't. The sprite directory and instances (animation scripts, facings, frame uploads), the VRAM sheets, the object pool (create, free, scripts), the draw task (sprites and their shadows, models, ground quads, X006's map objects), the colour cycle, the script VM (47 ops: waits, moves, wandering, following, the pad walk, flags, fields, labels written back) and its movement (steering, ground, gravity, arrival), the turns, the camera (modes, the debug camera, the pitch over the ground, the shake). 11 in the overflow area (`0x02709000`, 2,648 bytes) | funcdiff on captures from the owner's plain states (`x005_s3_*`: battles 4 and 8 with AI play, towns 11, 13 and 15 with `--monkey 1`, `2`, `--auto`) and the grid, with `--stack-fill 0607` (the camera's and the sprites' screen points behind the near plane leave 1ST's output unwritten): 126 functions tested (the 4 empty stubs compile to the original's bytes), 79 reached by the captures, 24,485 captured calls, 31,853 runs, identical apart from artifacts, each traced: the directory's register, unregister and VRAM load and unload (0x0603D258, 0x0603D28C, 0x0603D2F0, 0x0603D4A4) on grid sheets that are junk pointers (0, 1, 0x06030C50) write ids and handles into garbage (0x0603D258 the same on all 471 captured calls, the others on real sheets); the VRAM load's junk sheet asks 1ST's texture layout for a texture 16 x 0xFFFFDF43 from address 0, which reads on through memory, the module's own code included, so its length differs (RAM equal at 1,000,000 steps); the script VM (0x0603E2C8) in debug mode (0x06023AC2, set in these states) ends its frame by printing 1ST 0x0601B2D0's memory figures from a buffer that call leaves partly unwritten (the debug text and the decimal print's divider writes differ), and hands its object callbacks (+0x70, op 34) leftover registers beyond the object: with debug mode off in every run (`--set 06023AC2=00 --set-captured`) and the callbacks compared by their one argument (`--nargs-default 1`) identical on all five folders (1,000 captured calls); under the stack fill a scene's object callback jumps through a fill word in both versions. lockstep with all 130 in C (resident: in C from the first frame, the functions on a saved stack left original until it unwinds) on 4, 8 (`--auto`), 11, 13 (`--monkey 1`, `2`) and 15 x 5,000 frames, `--freeze-rng`: logic identical on four, the fifth the same values apart from speed. 14 mutations caught in 14 functions (each control the same), two of them script ops (follow, loop) through the VM: an op's captured call replays from its frame's start, where the current object (0x06042AE4) isn't its own. Found: a VRAM sheet's unload frees only its first entry's slot (BUGS_AND_FIXES, candidate) (29 Oct 2026) |
| X006 (S3 map, 0x06043D00, resident in the field and in battle) | **86 of 86, complete (29 Oct 2026)**: the 74 the disassembler finds and 12 it doesn't (0x06043E98, 0x06043EA4, 0x06043FF0, 0x06044688, 0x06044E34, 0x06044E38, 0x06045AEC, 0x06045B24, 0x06046090, 0x06046418, 0x06046908, 0x06046E14). The map's set-up (the header and the map file, the texture handles, the screens) and frame, the polygon map (the grid of blocks and tiles, the view window, the block models, the one-quad models for raised tiles, their attributes and turns), its light and colours (the light table and tint, Gouraud colours from the light against each corner, the tile shading, the light pulse, map models as point lights, the streaming copy), the scenery (levels of detail, octants, the flag-switched groups), the backdrops (the gradient, the sequence, the scrolling one) and the sky, the texture animations, the map objects' models (exports 31, 32), the walls (export 7). 12 in the overflow area (`0x0270C000`, 2,656 bytes) | funcdiff on captures from the owner's plain states (`x006_s3_*`: battles 4 and 8 with AI play, towns 11, 13 and 15 with `--monkey 1`, `2`, `--auto`) and the grid: 84 functions tested (the 2 empty ones compile to the original's bytes), 56 reached by the captures, 20,417 captured calls, 25,385 runs, identical apart from artifacts, each traced: export 3 (0x060444AC) on grid hook lists that are junk pointers writes through junk indexes (its 8 captured calls the same); the map's colours (0x06046920) on battle 8's first frame, inside a combat scene whose data fills the shade table (0x002CA200, 4,908 bytes that read as negative shades), look colours up before their 20-entry table, in the module's own code, which differs between the builds (its 200 captured calls the same); the map's frame and its task (0x06044E44, 0x06043EEC) hand a scene's per-frame hook (hook 7, no parameters) other leftover registers: compared by none (`--nargs-default 0`) identical, on battle 8 stopping in both at the same wait for the slave SH-2 (which doesn't run under funcdiff). The C's CALLF declarations give funcdiff its argument counts for X006's forty 1ST calls. 17 mutations caught in 17 functions (each control the same; the flag groups' with a group's state flipped, `--set`, as no flag changes in the captures). lockstep with all 86 in C (resident: in C from the first frame) on 4, 8 (`--auto`), 11, 13 (`--monkey 1`, `2`) and 15 x 5,000 frames, `--freeze-rng`: logic identical on one, the other four the same values apart from speed; none with different logic. Found: raised tiles' flips written to the wrong attribute (BUGS_AND_FIXES, candidate); two helpers (0x0604661C, 0x06046660) take arguments they only hand on to 1ST's dot product, which the first C had dropped (scratch argcheck.py now checks every function's registers against its C signature) (29 Oct 2026) |
| X022 (S3 cutscene library, 0x06070000; resident in towns and the field, at X012's address in battle only for a cutscene) | **125 of 125, complete (29 Oct 2026)**: the 107 export slots (8 the disassembler misses), the cutscene task and 17 internal functions. Dialogue (say, the speaker's window placement), joins and items with their messages and jingles, the yes/no question, actors (scripts, moves, turns, hops, squash and stretch, balloons, the vanishing, sprite modes, tints), raw, scene and map objects, the camera (follow, moves, the accelerated rotation and the short-way turn, the camera info rig), screen colour and flashes, set-up and loading; the portraits (three at most: faces unpacked into VRAM with their eye and mouth frames, colour banks, the 0x6000-byte budget and its frame dropping, the blink and lip-flap task) and the debug face tester. 27 in the overflow area (`0x0270F000`, 2,120 bytes); `#pragma GCC optimize("no-tree-switch-conversion")` in its head (a choice of constants made a .rodata table), remainders through 1ST's divide (0x06020E14) | funcdiff on captures from the owner's plain town states 11-15 (`x022_s3_*`, `--auto` and `--monkey`) and from a cold-boot story run of the plain disc (`emu/story_run.py --vanilla --states`: S3's opening cutscene, 22,500 frames, and the scene after battle 1), and the grid on states 11 and 15: 121 functions tested (the 4 empty ones compile to the original's bytes), 66 reached by the captures, 6,835 captured calls, about 28,500 runs, identical apart from artifacts, each traced: sheet_register (0x06071D14) on a junk grid sheet (0x06030C50) has X005 write through it into X022's own code, which differs between the builds (its real captured calls the same); make_room (0x06074450) on the first frame after battle 1, whose portrait table still holds leftovers (a count of 50), loops past both versions' stack arrays (unreachable: export 101 calls it only with two portraits or fewer; on sane tables with random frames, modes 0-3, identical in 1,505 runs). The dialogue and question functions are compared up to their waits (step limits). 15 mutations caught in 15 functions (one first placed on a path the captured call doesn't take, moved). lockstep with all 125 in C on 11, 12 (`--auto`), 13, 14 (`--monkey 1`, `2`) and 15 x 5,000 frames and on the opening x 20,000 frames, `--freeze-rng`: logic identical on all six. Found: the teleports leave the move target's z, so a wait afterwards can run out; a 33rd tinted actor overwrites the tint table's VRAM address (BUGS_AND_FIXES, candidates) (29 Oct 2026) |
| X031 (S3 character rules, 0x0604C800; loaded by X014 for a combat scene) | **14 of 14, complete (30 Oct 2026)**: a level from 100 EXP (7/10 of the rest kept), the stat gains from the class rows' curves (promoted and unpromoted bands, two random 0-127 in 1/256, caps 999 and 250), the spell learnt, levels set, the weapon skills (steps 70, 150, 250), a class set (level 1 regained: a new character's first values or a promotion's bonuses), the promotion bonuses, the new game (names, the starting force, the game state's defaults, the first joins) and the earlier scenarios' members and flags. 1 in the overflow area (`0x0270F900`) | funcdiff on states 11 (town) and 4 (battle 1): the grid and targeted runs (a level for each of the 60 characters, with random level, class, HP, stat and spell bytes; set_class and the bonuses over all 142 class rows; levels set; the weapon skills with random skill bytes; EXP), and the captures of four battles with forced level-ups (`emu/capture.py --levelup`, new: EXP 99 every 30 frames): 115 captured calls, about 34,000 runs, identical (the first build had read set_class's call of the level-up as X002's recompute; the grid found it). 13 mutations caught in 13 functions (seven first missed their path: a wrong record address and arguments that didn't separate the mutant, re-aimed). lockstep with all 14 in C on battles 4, 5, 8 and 9 x 6,000 frames `--auto --freeze-rng`: logic identical (X031 swapped in when each combat scene loads it). Found: the unpromoted gain clamps to the excess past a cap instead of what is left (BUGS_AND_FIXES, candidate; unreachable in S3) (30 Oct 2026) |
| X033 (S3 character rules, 0x06078000; one of the overlays there: Gabriel's room, the churches) | **14 of 14, complete (30 Oct 2026)**: X031's twin, the same code and data with 7 export slots (2 in X031), every address inside moved by 0x0002B83C; `x033.c` made from `x031.c` by scratch make_x033.py. 1 in the overflow area (`0x02706100`) | funcdiff on states 11 and 4 with X033 written at its base: the same grid and targeted runs as X031 at X033's addresses, about 33,200 runs, identical. No state here runs it (the new game and the churches): the twin's captures, mutations and lockstep stand for its code (30 Oct 2026) |
| X032 (S3 saves, 0x06088000; X014, X017, X018, X035 take its place) | **118 of 118, complete (30 Oct 2026)**: the 100 the disassembler finds and 18 it doesn't (the leaf call targets 0x060884F8, 0x0608AF00, 0x0608CA78, 0x0608CB8C, 0x0608D4E0, 0x0608D64C, 0x0608D808, 0x0608DBA0, 0x0608DBB4, 0x0608DBC8; the starts after literal pools 0x06089334, 0x060898D0, 0x0608BF00, 0x0608BF14, 0x0608D0F0, 0x0608D1F0, 0x0608DE70, 0x0608DEE4; 0x0608A920 is no function but the file menu's second half after a pool inside it). The backup library's wrappers (SBL's, unoptimised), the files (names, sums, writing, reading, loading, deleting, verifying, the free name, the secret file), the list and its counts, the file menu (set-up, the list's windows, rows, details, faces, device icons, input, acting on a pick: load, carry over, save, copy, delete), device problems and their messages, the save and load menus and the debug loop, the name entry, and a copy of X021's icon-menu library (twins made from `x021.c`/`x011.c` by scratch make_x032_twins.py; the question, the level marks, spell MP and pad edges the same code; the menu runner, label, input, level pick, levels, blink, layout, icon builder, description and enabled test reworked). 16 in the overflow area (`--ovl 025A1000`, 2,168 bytes); `#pragma GCC optimize("no-tree-switch-conversion")`, SR read and set through inline asm, 1ST's arithmetic shift by 8 (0x06020DFC) as x007's | No saved state holds X032 (it runs only while its menus are open): boot states at Gabriel's file menu (`emu/bootstep.py --title --saves`, new: Start through the title; empty backup RAM, a plain S3 save from the owner's Premium Disc backup RAM, their S1 save marked complete) and the owner's church state 13 at the priest's Save (its backup RAM as it is, full with an SF3X save, and emptied). Captures (`emu/capture.py --title`, new; `--auto` and `--monkey`): 14 folders, 9,371 calls with X032 loaded, 92 functions reached. funcdiff with the backup RAM now mapped in sh2emu (`emu/beetle.py`, new), the backup library's argument counts (`--nargs`) and the BIOS's BUP_Init stubbed (`--stub 0007D600=0`, `--stub-captured`, new: the ROM isn't mapped), on a frame with the library set up: the captured calls (89 functions, 9,584 runs) identical apart from two artifacts: the menus waiting for the pad stop at the step limit with a frame counter on another value (the icon spin 0x0609074B, the question's pulse 0x060900B1, an X003 counter), and calls from frames before the library was first set up meet its unset table (BUP_Init skipped) and call a junk address with other leftover registers; the grid on the 94 functions that don't wait for the pad: identical; 38 pad-driven paths (`--per-frame` on 0x060214AE, B0, B4): the icon menus, the name entry, Continue, Copy, Delete (no and yes), Save (a new file, over one), the carry-over, the save menu (no slot; a slot: yes, no), the load menu, the 15 messages, the question, save_now, load and verify, the device checks, the secret file, the set-up and the device pick: identical (those that wait in X003's message windows compared through 8,000,000 steps, the new game's three names, export 1, through 20,000,000). 26 mutations, 20 caught in 20 functions, each control the same (5 first missed lines only data the captures lack would reach: an S3 complete save, 999 hours, a force of 13 or more, a broken complete file, five typed characters; re-aimed, one with a force of 14 written in, and caught; imask_set's SR isn't modelled in sh2emu, imask_get's caught). lockstep: the boot (`--title`, 8,000 frames) with the empty, S3 and S1-complete backup RAMs: logic identical (50, 35 and 51 states); the church's save (scratch bramcmp.py: one input on the original disc and on a copy with the hybrid, the logic compared each frame and the backup RAM at the end) onto the emptied backup RAM, 3,000, 5,988 and 9,000 frames: logic identical and the SFORCE33_01 written byte-identical; onto the full one: the same "no room" (message 4). Found: the save list's fifth face column takes its class tiers from members 5 and 9 (BUGS_AND_FIXES, candidate); the unused menu (0x06089334) unpacks its icons to 0x060BE000 but builds them from 0x060B9000 (dead code); the first build had that destination wrong, which its pad path caught (30 Oct 2026) **12 Nov 2026: from the original disc (S3JP).** Until then the C followed the fan translation's patched image (`docs/TRANSLATION_CHANGES.md`), different in `x032_fm_detail` (an S1 save's "Lv" and level 16 pixels right); now the original's values, hybrids built from S3JP's module (`Work/S3/`; every byte outside the C slots equal to it; Reference profile = default build). Tested on S3JP states (`Work/states/s3jp`: power-on with `bootstep`'s input, battle 1; captures `--monkey 1` / `--auto` there): funcdiff of `x032_fm_detail` on 4 captured calls at Gabriel's file menu with Work/runs/x032/bram_s1c's S1 save (the 0xF310 branch) and the grid: same; the translation's values: DIFFERS; no state holds X032 unstarted (lockstep leaves it original), so the whole module from power-on (`bootstep`, the image check below) |
| X023 (S3 shops, 0x06078000; X025, X026, X027, X033, X044 take its place) | **63 of 63, complete (30 Oct 2026)**: the 51 the disassembler finds and 12 it doesn't (starts after literal pools: 0x0607892C, 0x06078AB0, 0x06078B80, 0x06079B60, 0x0607B9BC, 0x0607BF10, 0x0607CA1C, 0x0607CA7C; leaf call targets: 0x0607BC1C, 0x0607CA04, 0x0607CDD8, 0x0607CE30; 0x0607CA6C-0x0607CA7C after a pool are the strings "MAXHP" and "MAXMP", not functions). Exports 0 (the shop's icon menu), 1 and 2 (a weapon or item shop); buying, selling, repairs, the deals, the rare item offered on leaving, the item picker with price tags, and code copied from X008 (the four-icon helpers, 7) and X026 (the member list and its panels, the item windows, the slot picker, the icon list, the promotion panel: 25 found by scratch twins.py and written from x008.c/x026.c, checked against X023's own disassembly). The shop lists' pointer, a literal scenes and SF3X rewrite (0x0607AF70), stays where it is: `KEEP(0x0607AF70)` (sf3.h, new; hybrid.py ends that function's slot at the word). 9 in the overflow area (`--ovl 025A2000`, 2,176 bytes) | The owner's town states 11 and 12 hold X023 inside the offer on leaving (the shop, the offer and the export on the stack stay original): lockstep, 4 monkey seeds each, logic identical. From state 12 two states were made: Work/runs/x023/field12.state (cancel taps out of the shop: the field, X023 resident) and talk1.state (B at the counter: inside the shop's menu, so buying, selling, repairs and the deals run in C); lockstep from talk1, 6 seeds: 5 identical, 1 "the same values apart from speed" (the member list's redraw is about 2 V-blanks quicker in C, so a short Up press the original misses is taken: town menus stop the game-frame counter, so the monkey's input there follows V-blanks; scratch x023_ls4.py); captures of those seeds: 33 functions ran. funcdiff on field12.state with the button masks set and X003's say, X017's face and X022's portrait exports stubbed: the default grid on the 47 functions that don't wait on the pad, identical except two junk sets where both versions run past the step limit (0x0607C5E0 freeing ~10^8 records, 0x0607C724 with window 7 and the stack's junk as its count; real counts identical); the captures (11, 12, talk1: 7 folders) identical; 68 targeted runs (the carried-item searches on the party's items, the uniques with flag 0x3EB, the deal lists unlocked from shops 0-15 and 101-115, each town's rare item for both kinds of shop) identical; 63 pad paths through exports 1 and 2 (`--per-frame`, the menu through slot 0, the 1-in-8 and X023's question stubbed; each original run ends): buying (equipment worn with the old piece sold or kept, declined, members who can't wear it, gold short, a full bag with and without a piece worn, the picker's moves, wraps and rows, the member list), consumables and rings, selling (an item, refused, a worn weapon, the key item worth nothing, a rare item, a member's last items, shop 101), repairs (not broken, broken yes, no and gold short, cursed, cancelled, a bag item), the deals (none, bought, moves, the last one, items, gold short), the offer (town 6's weapon and the item shops' item: taken, the old piece kept, refused, cancelled, gold short, can't wear, full bag), the menu's four answers, the question: identical. Coverage of the paths (scratch x023_cover.py): 46 of 63; the rest are the unused functions and the two searches only flag 0x3EB reaches, all in the grid or the targeted runs. A second purchase in one path runs out of X003's 12 windows under funcdiff (both versions loop), so each path buys once. 25 mutations caught (five first missed showed paths that didn't reach them: town 4 has no rare item left, two Left presses skip the hero's sword, (n - 1) / 6 = / 7 for 16 items) (30 Oct 2026) |
| X024 (S3 churches' library, 0x0028C000 in work RAM-L; the 16 church scenes) | **37 of 37, complete (30 Oct 2026)**: the 20 the disassembler finds and 17 it doesn't (after pools 0x0028C1A8, 0x0028C32C, 0x0028C3FC, 0x0028C664, 0x0028CA5C, 0x0028CF88, 0x0028CFD8, 0x0028D018, 0x0028D040, 0x0028D170, 0x0028D1F0, 0x0028D298, 0x0028D29C, 0x0028D6DC; call targets 0x0028D03C, 0x0028D32C, 0x0028D610). 27 are X023's code at X024's addresses: scratch twinmap.py compares a pair's instructions with the literals masked (same code apart from literals for all 27) and lists the literal changes; make_x024.py generates them from `x023.c` with x024_own.c (the head and X024's own: the menu's messages and rows, the panel dispatcher (modes 1 and 6), the class panel and export 7 (can promote) with the second-promotion table on character and class, the empty item-window details and the usable test that returns 0, two unreferenced returns, the next class, export 5 = X023's promotion panel with export 7's new class). 8 in the overflow area (`--ovl 025A3000`, 1,936 bytes) | capture.py can't see X024 (the tracing core watches high work RAM only): scratch x024_ran.py samples the stack's return addresses into the C instead. The owner's church states 13 (the priest's check, then the cure question) and 14 (the question): lockstep, 4 monkey seeds each, logic identical (the question runs in C from frame ~64). States made from 13 (Work/runs/x024: the cure declined, the menu, promotion chosen with Gracia made eligible by flag 0x15F and level 20: promo0 just after the choice, promo1 in the member list, promo2 at the promotion question): 3 seeds each, logic identical (exports 1, 2, 5 and 7 in C). funcdiff on state 13 with the member list set (7, 31, 32, 40, 42): the default grid on the 33 functions that don't wait on the pad, identical except the icon list's junk set (window 7, the stack's junk as its count: both run past the step limit, as in X023); 10 targeted runs (export 7 now, with the flag, at level 20, low levels and class 5, above class 71 and no row; the promotion screen now and promotable; the class panel; the next class) identical; 16 pad paths (the member list in modes 1, 6 and 0, moves, from row 3, a member down and one ailing; the question; the menu's five answers), each original run ending: identical. Coverage of the paths and targets: 16 of 37; the rest are the window set-up and close exports, the windows' helpers and the unused ones, all in the grid. 15 mutations caught (one first missed: no member down) (30 Oct 2026) |
| X025 (S3 HQ bookcase, 0x06078000; X023, X026, X027, X033, X044 take its place) | **9 of 9, complete (30 Oct 2026)**: the 6 the disassembler finds, 0x0607800C (between the export slot and the first function the disassembler finds; inv.py took the slot table to run to there, and 0x06078054, after its pool, is its exit, not a function) and the call targets 0x06078A38, 0x06078A7C. The bookcase (export 0: the entries filtered by condition, the sections, the list, the cursor and section moves), the entry's page, the windows' close, the section search; X008's icon maker and 8 KB buffer clear and copy (same code), its portrait loader and face file with X025's files and tables. 1 in the overflow area (`--ovl 025A4000`, 120 bytes) | No state has X025 loaded (the HQ scenes load it for the bookcase only): funcdiff writes the module into Work/runs/x023/field12.state, X025's windows and portrait record cleared (its BSS holds X023's), X003's say stubbed. 10 pad paths through export 0 (cancel, down, down and up, the sections right and left, R and L, then with story flag 0x170 (every entry, 187 in 11 sections against 89): down, every section and back, mixed, the end of the last full section; and an empty section made by a second section mark in the source rows), each original run ending: identical. The default grid on the other 7 functions and targeted runs (the face file on ids 0-80 and 0x1000+; the portrait on characters, 0x1000 portraits and modes 0, 1, 2, -1; the section search on set tables) identical. 14 mutations caught (two first missed: no empty section in the state's list, and the down arrow's limit only differs at the list's end) (30 Oct 2026) |
| X027 (S3 blacksmith, 0x06078000; X023, X025, X026, X033, X044 take its place) | **55 of 55, complete (30 Oct 2026)**: the 39 the disassembler finds and 16 it doesn't (after literal pools or reached only by calls: 0x06078914, 0x06078A98, 0x06078B68, 0x06078CFC, 0x0607A088, 0x0607A2E8, 0x0607A5DC, 0x0607A70C, 0x0607B0D0, 0x0607B0E8, 0x0607B148, 0x0607B4A4, 0x0607B4FC, 0x0607B5DC, 0x0607C1B4, 0x0607C3F8). 42 are X023's code at X027's addresses (scratch twinmap.py: the same instructions apart from literals; make_x027.py generates them from `x023.c` with x027_own.c, as X024's), 19 of them unused here. X027's own 13: export 0 (the blacksmith), the order kept in and read from story flag bytes 0x600/0x610, the gold change, the new order, the material lookup (the table at 0x0607D830), the weapon chosen for a member (worn kinds, then weapon types, a retry with the weapons a promotion would allow, a weighted random pick), the forge, the delivery and its offer to put the weapon on, not ready, two unused. 10 in the overflow area (`--ovl 025A5000`, 2,276 bytes) | No state has X027 loaded (the blacksmith rooms load it in X023's place): funcdiff writes the module into Work/runs/x023/field12.state, the button masks set, X003's say, X017's face and X022's portrait exports stubbed, the gold 50,000. 35 pad paths through export 0 (`--per-frame`, 30 idle frames after each confirm while a picker opens; X027's question answering in turn by `--stub`; each original run ending): the new order (cancelled, a member without items, the slot picker cancelled, not a material), the forge (yes, no, gold short, no member, flag 0x3DF with materials 101 and 103, members 32, 40 and 31 (nothing to make, and 102's accessories), materials 102, 103 and 286, no weapon worn (the second pass), the material in the hand, debug flag 0x128 with its 30-frame waits), the delivery (handed over and put on or kept, every bag full, the member's bag full, cancelled, flag 0x310, can't equip yes and no, wearable after a promotion, member 32, the old piece cursed or fixed, a cursed new one, a weapon id above 255), not ready: identical. The question (yes, no, left and right) and the unused item picker (3 paths, two of them stopping at the step limit in both) identical. The default grid on the 44 functions that don't wait on the pad (0x0607C3F8 compiles to the original's bytes), identical except X023's two junk sets (the icons' release with ~10^8 records, the icon list with window 7) and X008's four-icon cursor (0x06078A98): the original's loop sets back the icon under the cursor, not the others, and the C of all four copies (X008 0x0605A1F0, X023, X024, X027) had it the other way round; corrected in the four files and their grids identical (`BUGS_AND_FIXES.md`; unused everywhere). 11 targeted runs (the weapon choice on every member with materials 101, 102, 103, 286, a non-material and junk members, unarmed, classes 1, 5, 72 and 73, the retry at class 40, the debug flag; the material lookup; the gold with its clamps; the order kept and read back) identical. Coverage of the paths and targets in the original (scratch x027_cover.py): every instruction of X027's own code but the literal pools, the kind-3 call x027_material never answers and the two unused functions. 20 mutations caught (three first missed: an equivalent clamp, a random draw that never hit the weight boundary, and class 72, which never reaches the retry on this party) (30 Oct 2026) |
| X018 (S3 options and the debug tools, 0x06088000; X014, X017, X032, X035 take its place) | **12 of 12, complete (30 Oct 2026)**: the 11 the disassembler finds and 0x060894CC (a call target). Export 0 the options menu (the sliders, the game-state writes, the palette, transparence and sound commands, the sound test below the last item), exports 1-5 the debug menu's flag editor, sound test, character tool (X033 exports 1, 3, 4), item tool and scene select; the sliders' frame task, set-up, free, new and move; the labels. The task is passed by its slot address (0x060891DC), which stays in place. 2 in the overflow area (`--ovl 025A6000`, 820 bytes) | No plain state has X018 loaded. Setting the field's options word (region word 4) in Work/runs/x023/field12.state, a debug-mode state, opens X003's debug menu with X018 loaded (the debug byte can't be patched instead: the SH-2's data cache keeps the old value); states with its cursor on Scn, Flg, Prm, Itm, Snd and Cfg (Work/runs/x018/dbg_*.state, scratch x018_mkstate2.py): lockstep with seeds whose first input confirms (6, 10, 38, 86), 3,000 frames each, `--freeze-rng`: logic identical on all 24; captures of 18 such runs reached all 12 functions. funcdiff on field12.state with X018 written in, X033 loaded (`--load`), X039's exports and X003's palette export stubbed (the chapter file's part never arrives under funcdiff, so the palette would decode junk): 49 pad paths on the raw pad words (every option changed both ways, its limits, the shadow's redraw, sound, transparence, auto camera, the difficulty and the sound test with 0x060214D1 set, other buttons; the flag editor's moves, edges, pages and jumps, set and clear, Start; the sound test's four rows, steps, clamps and X/Y/Z; the character tool's team (and held), class (unpromoted, promoted, 31, 47), level (and held), skill, pages; the item tool's three rows and clamps; the scene select's moves, leaving and going), each original run ending: identical; the sliders' grid and the captured calls of the task and sliders replayed: identical. Coverage of the paths (scratch x018_cover.py): every instruction but literal pools, the window-failure returns, all 16 sliders taken, a weapon kind without a skill entry and the wait for the pad's release (the game's pad handler rewrites the held word under funcdiff; lockstep runs it). 33 mutations: 32 caught (the slider task's on a capture folder, where the task runs), the release wait's missed for the same reason (30 Oct 2026) |
| X019 (S3 extra deployment and the monster records, 0x060A0000) | **9 of 9, complete (31 Oct 2026)**: the 8 the disassembler finds (0x060A05B8 and 0x060A0640 as call targets) and 0x060A0EA8 (an unreferenced *p = -1, after a pool; compiles to the original's bytes). Export 1 (the "Ally Dragon" spots, battle 98's extra pass first), export 2 (the "Monster" spots), the battle-98 pass, the table lookups (flag 0x244's table 5), the current-stats copy, the force-2 count. Exports 1 and 2 are void: they end with whatever r0 holds and X012 ignores it. 2 in the overflow area (`--ovl 025A7000`, 96 bytes) | The owner's state 21 (the cave before battle 6) with `--auto`: X012 loads X019 at frame 3,701 and both exports run twice, placing seven units; lockstep 6,000 frames: logic identical; its captures replayed with the default grid: identical (calls at 0x060A05B8 while another module sits there skipped). State 15 starts inside battle 3 and never reaches a set-up. funcdiff on battle 81 (state 9, X012 loaded, X019 written in), whose table 3 has no such spots, with the rows, records, stored-ally flag bytes, force nibbles and battle number edited: 44 targeted runs (the tables as they are and missing, "Ally Dragon" and "Monster" spots placed, kind 4, battles 108 and 98, room 0 and room 12, a cell held by the hero, no record, the stat clamps and item marks, the debug flag, flag 0x244, the small functions) and the default grid: identical. Coverage of the targets (scratch x019_cover.py): every instruction but literal pools, tables of no rows, a spot with no x and one compare (the record already on the cell). 19 mutations caught (one first chosen was equivalent: the kind-4 clause of the "hidden" test is redundant, those spots always end as a plain 0xB7) (31 Oct 2026) |
| X035 (S3 equip screen, 0x06088000; X014, X017, X018, X032 take its place) | **11 of 11, complete (31 Oct 2026)**: the 8 the disassembler finds, 0x06088030 and 0x06088118 (between the export slots and its first start: X008's icon helpers, 100% twins of X008 0x06059F24 and 0x0605A00C, copied from `x008.c`) and 0x06088294 (an unused older item menu; inv.py's 0x0608826C-0x0608828C are its debug strings). The equip menu (export 0) and its highlight, the panel (stats now and with the item), the worn item's lines, the item pick (export 1), the "nothing" entry (exports 2 and 3). The two callbacks are passed by their slot addresses. 3 in the overflow area (`--ovl 025A8000`, 336 bytes) | The owner's states 22 and 23 (the town's field menu on EQUIP): lockstep with seeds whose first input confirms (6, 10, 38, 86), 3,000 frames, `--freeze-rng`: logic identical on all 8; captures of the same: every live function reached, their calls replayed (119 panel calls in one folder alone): identical. funcdiff on a captured frame (x035_22_6 f110: the hero's equip screen, X035 loaded): 11 pad paths (the menu's answers and moves; the pick cancelled, the wrong slot, the item that fits, can't equip, a cursed worn piece, the "nothing" entry, a ring) and 16 targeted runs (the panel's verdicts with the bag and item rows edited: wrong slot, can't, not yet, fits with a two-number range, nothing, the worn piece fixed, the accessory, no window, a monster; the item lines in one and two windows; exports 2 and 3; the highlight): identical. The default grid on the unused three found one error (the old menu's slot cases read as 0-1 / 2-3; they are 0, 2 / 1, 3), fixed, then identical. Coverage (scratch x035_cover.py): every instruction of the live functions but literal pools. 18 mutations caught (three first missed: an icon answer that can't tell > 1 from > 2, writing 0xFF for 0 where item 0xFF has no stats, a range whose nibbles differ) (31 Oct 2026) |
| X001 (S3 boot module, 0x060F6000) | **2 of 2, complete (31 Oct 2026)**: the boot export (X002's main loop, then the debug starts by the button held: X039, the battle modules, the X022 and X026 tests, the debug new game, X046's combat test) and the sprite viewer (kept from dropping its null test with `no-delete-null-pointer-checks`, as X023 and X027). Nothing in the overflow area (`--ovl 025A9000`) | funcdiff on a town state (Work/runs/x023/field12.state) with X002's main loop and the entries the starts call stubbed and the held pad per frame; the loops never end, so runs are compared to a step limit: 18 paths (nothing held; R, Z, C, X with X or Y, A, Start, B; Y alone and other values that pick nothing; the same with the file loads and X003's graphics load stubbed so they run past them; the sprite viewer with Y and Z pressed and with every object create failing): identical (the new game pressed for one frame only: it isn't idempotent, so held it left the two runs at different points of a pass). The failing-create run found GCC dropping the original's second null test, fixed. Coverage (scratch x001_cover.py): every instruction but literal pools, the jump after the never-returning viewer, a rounding for negative counts and the 32-object exit (fewer sheets in the test state). 13 mutations caught (31 Oct 2026) |
| X016 (S3 battle map overview, 0x06088000; X014, X017, X018, X032, X035 take its place) | **11 of 11, complete (31 Oct 2026)**: the 10 the disassembler finds and 0x06088604 (an empty function). Export 0 (the bounds, the window's zoom, the image built four rows a frame, the VDP1 layout or the big-map relayout, the view, scrolling, the exit), the tile colours, the palette, the markers' image and placement, the camera arrow. 2 in the overflow area (`--ovl 025AA000`, 332 bytes) | funcdiff on the owner's state 5 (battle 81 under way: the map 128 x 216, so it scrolls) and state 20 (battle 85, the dark forest), the held pad per frame: 26 export runs (closed with A, B or C; Up, Down and both; the free VDP1 memory cut for the big-map path and its height clamp; no attribute map, sprite command, handle or room; no units; the camera moved to each clamp and the arrow off each side; markers at the map's edges; the camera's bounds below 0; and with the window close and handle free stubbed, so the last frame's sprite data stays to compare): all identical to their ends. Coverage (scratch x016_cover.py): every instruction but literal pools and three clamps sane maps can't reach. 23 mutations caught (six first missed: a scroll limit masked by the scroll back, a clamp equivalent at those numbers, two per-frame values the window's close wipes, two off-window ys the next check re-clamps to 9999; re-pointed) (31 Oct 2026) |
| X045 (S3 combat voices, 0x060A0000; X019 takes its place at a battle's start) | **8 of 8, complete (31 Oct 2026)**: the two exports (an action's and a special's clip), the voice id, the per-character and per-model pickers. 2 in the overflow area (`--ovl 025AC000`, 200 bytes) | funcdiff on the owner's state 5 (the unit records) with X014's model export stubbed per path and its two pointers set to a scratch area: 145 paths, 12,320 calls (every character and model id in the action table with each of its actions and five animations, the far/boss flag off and on; the four special models by HP, monster byte and pose; monsters 0x70, 0x80, 0xA7, 0x9C and another; every id in the special table with its kinds, the 0xC1 ranges, spells and four values of the third argument; characters 14 and 38; no model): identical. Coverage (scratch x045_cover.py): every instruction but literal pools. 16 mutations caught (31 Oct 2026) |
| X044 (S3 combat-scene model viewer, 0x06078000; X023, X025, X026, X027, X033 take its place) | **148 of 148, complete (1 Nov 2026)**: 126 copies of X014's functions at other addresses with X044's own variables (one with a limit one lower) and 8 near-copies (the model step, model load, animation start, seek, part seek and load, the model animation, the metal), generated from x014.c (X014's addresses mapped as the two originals map them, the near-copies' differences patched in), and X044's own 14 (the two exports, the viewer and its frame task, the model picker and its list, the render, helpers); 67 of the starts come after literal pools or are reached only by calls. 20 in the overflow area (`--ovl 025AD000`, 3,268 bytes) | Compile check (scratch x044_twincheck.py): x014.c and x044.c compiled, 119 of the 126 copies are X014's code byte for byte under the address map; the other 7 differ only in how GCC builds those constants (a table base kept / 4, base - d with a displacement d, a register) on the same C. funcdiff (GFS's open / size / close stubbed, no CD in sh2emu; X044's file size stubbed for its callers, since the stubbed size call leaves the size words unwritten and each version would read its own stack leftovers): captured calls from a monkey session, a scripted one through every key and two picks (`emu/capture.py --script`) and the model load mid-way (`--max-frame 1`: frame-start states with the load step at 2, 4, 5, 6), 84 functions and 7,428 calls; explicit arguments on three viewer states (a character's model, two monsters' playing) for the functions play doesn't reach or loops past (the animation, event, point, bound, list, effect, aura and lookup functions, the callbacks on real parts and items, the picker's list over its wrap and error paths), 2,241 runs; and the viewer and picker with the pad per frame (`--per-frame`; the state's model kept by stubbing the model set-up and load, the animation load done by the next frame): 11 paths (every key on a character and a monster model, no model, the camera and spin to their clamps, Y held on animation 80, the picker's pages both ways, a character and two monster picks): all identical. Six tiny functions compile to the original bytes. The part-stream parser (only the load's parse state calls it, within a frame) runs in that state set again on the state after the load: identical, 164 of its 192 halfwords reached; model_move has no model header to work on in any state (the step limit in both) and rests on the compile check. The hold an animation event sets (no animation the viewer plays has one) set directly on a playing model: identical. Coverage (scratch x044_cover.py, on the captures, the explicit runs and the pad paths): 8,124 instructions, every function but the part-stream parser, run as above. 18 mutations, 15 caught; not caught: the picker's error test (unreachable with the game's page tables), its pick's write into the old model's unit record (freed by then: the write lands in unmapped memory in sh2emu) and the animation fallback chooser nothing calls (no model in the states lacks 64 but has 80); four first hidden by the paths (a camera reset and an idle frame after the keys, an equal value written) were re-pointed (1 Nov 2026) |
| X046 (S3 combat-scene test, 0x06040000) | **45 of 45, complete (1 Nov 2026)**: the 34 the disassembler finds and 11 it doesn't (after string tables and literal pools: the character record lookup 0x060413EC, the four halfword stream writers 0x06041484-0x060414DC, the pad stepper 0x0604150C, the scene lookup 0x060421C8 and the four lookups 0x06042D48-0x06042E28). The seven exports (the combat test; the model, action and effect tests X014's debug viewer opens; the pad-2 camera and view; the target's marker), the windows' rows, the steppers, the lookups. 1 in the overflow area (`--ovl 025AE000`, 164 bytes) | funcdiff (scratch x046_tests.py, 62 jobs) on the combat test's debug viewer state (Work/runs/x046/p1_f500: Medion and the Assassin), GFS and X014's file size stubbed, X014's load flags its frame task clears written 0 at each frame wait: 29 window paths with the pad per frame (the model test's rows, model and monster loads, animation, side switch and free, window B; the action test's rows, fill, cancel and runs with damage 0, 2, 3 and Z held; the effect test's every row acted on, firing, a running effect ended), export 0 into the scene (Voice off) and into X044's viewer to a step limit, the pad-2 exports and the marker under 22 pad values, explicit arguments for the steppers, records, stream writers, kinds, lookups and the side set-up (1,056 runs), and 339 captured calls of 18 functions from a scripted session: all identical. Found: the order of a record call and the weapon lookup in one assignment (GCC took the item first; split), and the stage row reading X014's stage table through one pointer too many. Coverage (scratch x046_cover.py): every function, 4,567 instructions. 18 mutations caught (two first missed on paths that didn't reach them; re-pointed) (1 Nov 2026) |
| 1ST (S3 program, 0x06004000: its game code) | **152 of 152 game functions, complete (2 Nov 2026)**: the boot, the hardware set-up and the exception screens, the jobs run each frame, the frame interrupt and wait, the pad, the frame buffer copy, the CD loader (records, load slots, the frame job, the queue and waits), the sound requests and their pump, the two decompressors (hand-written assembly in the original: the C makes the same stores, by longs where it does), the texture handles and VRAM map, the gouraud tables, fades and fade scripts, the debug prints and stack check, the SCU DSP jobs (WaveMania, TexMan, TransMix: parameters, program loads, chains, the frame task, the end interrupt), the transfer queue and the glue in front of the sound library. Hidden starts found by following branches (scratch cdis.py now lists code by flow; its old literal-pool rule dropped two real instructions, in functions already right): 0x060127B0, 0x060128DC, 0x060137FC, 0x060139A8, 0x06013CB0, 0x06013D34, 0x06013D4C, 0x06013DBC, 0x06013DD4, 0x06013DEC, 0x06013E50, 0x06013E64, 0x0601420C, 0x060142A8, 0x060143EC, 0x060144B0, 0x060144EC, 0x06014550, 0x06014594, 0x060145D8, 0x0601478C, 0x060147FC, 0x06014C98, 0x06014FE8, 0x06015254, 0x06016FAC, 0x060172C8, 0x06017308. Left as they are, as libraries (ENGINE_NOTES "The program, 1ST"): SGL and its assembly blocks (GBR work area), the real-time gouraud library (0x06013224-0x060137BB), the sound-driver library (0x06017338-0x060192CB: self-contained, compiled like CDC and GFS), CDC, GFS, the compiler's helpers, ZSYS. The DSP end interrupt (0x060103EC, called by a dispatcher that saves nothing) is an assembly wrapper saving r0-r7, MACH, MACL and SR around a C body in the same slot; `KEEPR0()` (sf3.h, hybrid.py) makes the overflow jump keep r0. 34 in the overflow area (`--ovl 025B0000`, 4,276 bytes; boot-path functions among them: a real build loads that area first or builds 1ST whole) | funcdiff: the grid on all 152; captured calls of a town and a battle (st_town, st_battle: 2,502 calls over 53 function and folder pairs) identical; planted scenarios (scratch st_*_test.py: tables in cartridge RAM and flags by `--set`, GFS and the sound library answered by `--stub`): the CD loader 18 scenarios x 18 functions (reading, done, failing, opens, 999 retries, full records and slots, the init's retries), the sound queue and pump 66 (every command 0xF0-0xFF, music in group 0, a loaded or another group, TON loads, overlay mode, jingles and their timer, effects and the slot rotation, the queue's wrap), the DSP jobs 9 scenarios x 19 functions with valid and broken WaveMania / TexMan / TransMix blocks, textures on 5 VRAM maps, fades and scripts 9; the decompressors on 120 captured calls; random() on 3,015 seeds and ranges; the pad functions 1,812 random runs each: identical apart from grid artifacts, each traced (the soft reset pushes a return address into its new stack; the frame buffer copy and the byte decompressor on junk arguments run on into 1ST's own code; the CD start-up spins on the absent drive, the C's writes a prefix of the original's at the step limit; leftover registers at callback calls). The tool on the way: funcdiff stubbed 1ST's frame wait, loader and sound command for every module, the function under test too (those passes compared stub with stub): the tested function now runs, and a C call that reaches a stubbed function's overflow copy directly is stubbed too. lockstep (all 152 in C, those on a saved stack left original): towns 11 and 13 (`--monkey 1`) and battles 8 and 15 (`--auto --freeze-rng`) the same values apart from speed; battle 4 had one damage roll a point apart (an enemy's HP 0x18 vs 0x19, change 53 of 191), bisected with partial hybrids to the sound half (its library calls wait on the 68K, so its speed moves every later frame): the same C pump with a delay added gives the original's values, so the per-frame frozen seed met the attack on another frame (timing-only controls elsewhere: the same values). 18 mutations caught (loader, queue, pump, both decompressors, textures, fades, DSP checks and jobs, gouraud, random), each control the same; 4 first missed on setups that masked them (a byte count, a queue index, a size, a target), re-pointed (2 Nov 2026) |
| Scene files (S3's 169 X1*.BIN, 0x0605E000; "Scene files" above) | **12,932 of 13,249 functions in C (5 Nov 2026)**: the shared library (`lib_objects.c`, `lib_field1/2.c`, `lib_battle1/2.c`, `lib_town1/2/3.c`), the shared blocks (`lib_scn01-07.c`, `lib_scnpipe.c`, `lib_xdisc.c`: 88 promoted for the other discs) and each scene's own code (`x1<name>.c`); 628 in the overflow area. Left: 14 story-scene functions with a packet in `Work/decomp_build/S3/scenes/todo/` (twins in X1GUILD with other variables, stack leftovers in never-returning functions, two long cutscenes with no draft) and 65 in debug files no story row loads (X1RYUTA 30, X1KANSHO 17, X1BTL99/91/92/95/96 18); 26 addresses the finder took for code are data (DATA in the batches: four records, and 22 tables X1BTL99's header points at, where Ghidra's drafts stop at `halt_baddata`). S1, S2 and the PD build from the same library: 4,813 / 8,808 / 1,473 functions in C | `scenes.py links`: 0 problems (582 functions; also 0 on S1, S2 and the PD). Function tests of the scenes' own C (`scene_test.py --own -- --quick`): 146 files identical; in the other 23 every difference explained (the test state lacks the module a call goes to, arguments the callee doesn't read, junk grid pointers). **Whole scenes** (`emu/scene_lockstep.py --freeze-rng`, every debug, story and complete-save state): 159 of 163 files identical; X1BTL308, 311, 325 and 336 differ in one battle state each in the AI's moves (the bisect needs two library functions in C together, one empty: CPU-time sensitivity). It caught a data record the finder had taken for a function (X1BTL305 0x06063C44: the reinforcements weren't placed), and (5 Nov) a second entry into X1DREAM's dream menu that runs in that function's frame (0x060603D4, back to the original: row 163 stalled; 5 Nov evening: not an entry at all, a far block of 0x0605E714 that SHC reaches with a long jump, `mov.l r13,@-r15; mov.l @(d,pc),r13; jmp @r13; mov.l @r15+,r13`, which the finder took for a start: 0x0605E714 written by hand as one function, its far blocks plain branches, 0 different in lockstep on rows 1, 2 and 163; 15 such long jumps on the four discs, the others early returns or the same dream). Signed globals (5 Nov): 64 compares of a 32-bit global the C read as u32 where the code compares it signed (cmp/gt/ge/pl/pz), written before the converter typed them (S2 X1HNEND's counters wrap to -300): volatile s32, found by the converter's own Flow.scalar_type; 22 + 4 files rebuilt, scene_test and lockstep as before. S2 on the unified image: X1BTL201, X1SNIOKI, X1S2SRM2 identical in lockstep. The library's own pass (3 Nov): every difference explained (X1KANSHO's debug light editor and X1RYUTA can't be identical in C) |
| X048 (S3 debug action editor, 0x06048D00) | **5 of 5, complete (31 Oct 2026)**: the 4 the disassembler finds and 0x06048DD4 (the field stepper, after a literal pool). Export 0 (the editor X013 runs before an action with flag 0x128: the fields, the pad, the write-back to the action and X013's debug words 0x06087F40-0x06087F48), the number formatter and the two name lookups. Nothing in the overflow area (`--ovl 025AB000`) | funcdiff on the owner's state 5 (battle 81, X013 resident) with the action record set per path and the pad per frame: 15 export runs (cancel; A, C and Start writing back; kind 3 and kind 4; values wrapped at both ends; tens with X held; targets changed, cut short and six long; the cursor over all ten fields both ways; negative values; a unit of seven digits and a negative one) and the formatter called directly with the digit counts no caller uses (0, below 0, above 11, INT_MIN): identical. Coverage (scratch x048_cover.py): every instruction but literal pools. 17 mutations caught (one first missed: a minus sign written before the digits shown, overwritten by later calls; caught on the direct runs) (31 Oct 2026) |
| 1ST's sound library (0x06017338-0x060192CB, the SH-2 side; `decomp/s3/1st_sound.c`, included by 1st.c) | **46 of 46, complete (9 Nov 2026; the user asked for it ahead of the other libraries).** Sega's library compiled without optimisation, linked whole: 26 functions called on S3 (1ST's start-up and pump, X039, X009/X049), 20 by nothing (ENGINE_NOTES "1ST: the sound library"). Function starts by the frame set-up (`mov r15,r14`); the drafts from a headless Ghidra run that creates them (scratch MakeExport.java). The C keeps the original's order of sound-RAM writes (parameters, then the command word) and its sound-RAM reads (volatile); all 46 fit their slots. Packed (`build_modules.py --pack`), the library's freed space let 12 more of 1ST's game functions in (1 kept original, 13 before); placed, they turn a power-on run (bootstep `--title --auto`, 12,000 frames) away from the original's states from state 36 for good, the random seed frozen too, where the earlier 1ST and the library alone come back to them: build_modules.py's `KEEP_ORIGINAL` keeps those 12 original (060142E8 06011740 060119B8 060130F0 060137BC 060138C4 06013C0C 0601431C 06014550 06014820 06014948 06015174), as in the images so far. Bisected to 0x060130F0 (`s1st_decompress2`): its output is the original's on the 200 calls captured through a new game and on 600 random streams with the stack filled alike (unfilled, streams that use dictionary entries the original never wrote read stack leftovers), so its speed moves the new game's stat rolls (the AI battles' timing class), not its result. In the S3 image from round 8 | funcdiff (sh2emu has no sound RAM: its low 4 KB from a state by `--load 05A00000=...`; SGL's system command and synch stubbed): the grid on all 46 identical but 0x0601755C on an area the map lacks (the original copies through an address never set: its stack junk). In the emulator (scratch snd_lock.py: lockstep's play with the audio and the driver's queue recorded every frame), 1ST with only the library in C from GS-9203_V1.001 states 11 and 13 (`--monkey 1`), 8, 15 and 4 (`--auto --freeze-rng`), 3,000 frames: logic identical, the same commands in the same order (192, 197, 57, 62, 57 queue states); from power-on (scratch snd_boot.py, the title input): logic identical on all 3,600 frames, the same 19 commands, the library's variables the same. Audio not bit-identical: the driver takes a command a tick earlier (its tick count two bytes apart) as the C reaches the command word sooner; the control, 1ST's packed game code with the library original, moves the audio as much (correlation per 2,048-sample window 0.54-0.92 vs 0.70-0.997). The whole packed 1ST (game code + library) installed into state 11 by lockstep's `install_funcs` hangs, and so does the packed 1ST already in the images (system_lockstep's `install_packed` runs packed 1ST from load states: an installer limit, not the build); from power-on through the title its logic is the same as the old packed 1ST's (the new-game stat set-up passing through other values for 9-18 frames, the old one too, the end values equal) |
| EFFECT.BIN (S3's 69 spell and special effect blocks, 32 KB each at 0x06048D00; `tools/decomp/effects.py`, `decomp/s3/effect/`) | **in progress (12 Nov 2026): 5,577 of 5,710 functions in C, 98.4% of the code bytes; blocks 0 (Chant, Antidote), 6 (Blaze), 28 (Freeze), 32 (Heal/Aura), 33 (Tornado), 38 (item heals, Egress), 48 (Bolt), 1 (the status spells) and the specials' blocks 50 (type 2: Cross Break, Mirage Dance, Air Dance, ...), 7 (type 6: Rainbow Edge, Meteor, Earthquake, ...), 51 (type 23: Shadow Edge, Soul Eater, ...), 3 (type 8: Heat Wave, Vortex, ...), 29 (type 27: Triangle, Power Slash, ...), 4 (type 14: Soul Shot, Light Sphere, Planet Dance, ...), 44 (type 0: Sonic Wave, Dazzle Edge, Force Edge, ...), 43 (type 24: Twin Slash, Poison Blade, Rocket Punch, ...), 10 (type 20: Mirage Fist, Centurion, Helical Spin, ...), 47 (type 15: Soul Blast, Dragon Breath, Volcano, ...), 26 (type 19: Flash Gazer, Poison Arrow, Explode, ...), 39 (Negative Flash; type 13: Hypno Arrow, Flash Kill, Heavenly Light, ...), 25 (type 26: Dark Raven, Apocalypse, Umi Zato, ...), 53 (type 10: Lightning, Thunder Storm, ...), 54 (type 9: Kamaitachi, Desert Storm, Hell Wind, ...), 5 (type 17: Bloody Spin, Geo Spark, Stardust, ...) 2 (type 22: Ragnarok, Corona Wheel, Heat Cyclone, ...; its copy of SGL's Gouraud extension stays binary, Sega's library code) 27 (the breaths: Fire, Blizzard, Bubble, Acid Breath, Breath Geyser; its 47 functions of GCC's software floating point stay binary, the compiler's runtime) 31 (type 7: Judgement, Jewel Palm, Light Cross, Apostle Descent) 36 (type 18: Ice Breaker, Ice Arrow, Frost Blade) 63 (type 32: Phase Inversion, Gold Rush, Gorgon Buster, Absolute Zero) 12 (type 12: Lance Charge, Super Charge, Mega Charge) 17 (type 28: Destruction, Instant Kill, Blood Sucker) 41 (type 25: Rune Magic, Dominion Ray, Ninth Gate) 11 (Captured by Whip, Fake Charm; type 21: Butterfly Dance, Fairy Soul) and 42 (Panic; type 30: Panic, Pendolf Vacuum) and 64 (draws nothing; no spell or special uses it) and 35 (a punch effect no spell uses; its start and end shared with 8, its orbit with 66) and 8 (block 35's twin) and 66 (a camera-only effect) and 14 (a launch, no spell uses it) and 15 (block 14's twin) and 49 (the specials' type 16: Sniper Bolt, Drill Smash) and 67 (Thunder Breath) and 9 (Bubble Breath, Black Breath) and 45 (Sleep) and 55 (an unused spell slot: block 44's background alone) and 56 (falling flakes with a glow) and 13 (flickering strips with a glow) and 18 (Tremor: rings and a shaken camera) and 60 (sparks and flashes over block 44's background) and 34 (block 31's beam kit with another frame task) and 46 (sparks falling through three ribbon rings, with a glow) and 37 (a cone of light and eight orbiting quads trailing ribbons, with block 6's glow kit) and 68 (a 17-ring mesh cone and a ring of eight spinning quads, in a 128-colour ramp) and 65 (block 68's kin: a 16-ring mesh, a ring train and a second ring in two flickering textures; the wave table function is shared with 68) and 61 (a ring of light with sparks: a 96-quad burst, 12 turning arcs and a ring of 33 points; fx_pal256 and fx_ring33 shared with 57) and 16 (a 10 x 10 grid of lit quads over a cone of six rings of eight; NO spell or type uses it, the game never fires it) and 40 (block 4's chain kit with nine rings of two points drawn through twenty random turns; NO spell or type uses it, the game never fires it) and 62 (a summon: a ring that raises the creature's model, then rays or a spiral ribbon; stage machine of 12), 59 (Penko and Penn, a summon: the creature drops in and bounces, six stacked rings; 7 own functions 0 differ on 4 captured fires of the effect test (not battle casts) and 44 `--set` runs, 5 planted faults caught; lockstep 4 states identical; fx_obj_vis and fx_vis_slice, the quad-visibility pass shared by the ten summons, now in lib_fx.c) and 30 (Golem, a stone summon: three rings, a disc, a shock of rings, 12 stages; 5 own functions plus 7 shared in lib_fx.c (fx_obj_skin4, fx_ramp_stone, the item-attribute save/restore, fx_summon_end ...) 0 differ on 2 captured fires of the effect test (not battle casts) and 69 `--set` runs, 7 planted faults caught; lockstep 2 states identical) and 58 (Proserpina, a summon: a grid of 168 quads under the creature, its model burst into triangles, rings of sprites; 14 own functions, none shared, 0 differ on 2 captured fires of the effect test (not battle casts) and 86 `--set` runs, 16 planted faults caught; lockstep 2 states identical), 22 (Thanatos, a summon: 32 sparks flying out of the creature's place, three rings of quads under flickering texture jobs, four wavy curves; 5 own functions, none shared, 0 differ on 2 captured fires of the effect test (not battle casts) and 69 `--set` runs with sgl_atan2, x014_preload, x014_side_new, x014_anim_load and x014_anim_b stubbed where the harness never returns, 21 planted faults caught; lockstep 2 states identical), and 24 (Zephyrus, a summon: a full-screen overlay and a flash of four screen quads at a model point, 32 wind sparks, three flickering rings, the stone grow; 10 own functions, none shared, 0 differ on 2 captured fires of the effect test (not battle casts) and 86 `--set` runs, 32 planted faults caught; lockstep 2 states identical), and 20 (Wendigo, a summon: a 16 x 16 grid of heights lit per quad by Gouraud entries, a column of 8 rings and two small rings round the creature's model swap, nine parts that turn on sines and are brought together; 11 own functions, `fx_job_sparkle` shared with block 19; 0 differ on 2 captured fires of the effect test (not battle casts) and 98 `--set` runs, 50 planted faults caught; lockstep 2 states identical), and 19 (Phoenix, a summon: block 20's grid scene with a ring of light and a creature flying in down a z axis, a camera that fits it (e19_fit, e19_cam_move); 13 own functions, `fx_job_sparkle` shared; 0 differ on 2 captured fires and 111 `--set` runs, 63 planted faults caught; lockstep 2 states identical), and 23 (Thor, a summon: block 24's overlay and flash of four screen quads, lightning (four jagged bolts of nine segments made from random points every frame and drawn as ribbon objects turned about the creature, four wavy ribbons of sines of the frame count in stages 9-10), three flickering rings, the stone grow; 14 own functions, none shared (`e23_pal_cyan` is `fx_pal_cyan` with another second half; the 32 sparks are moved but this block never draws them); 0 differ on 2 captured fires of the effect test (not battle casts) and 129 `--set` runs (the main task with `--nargs 060155F0=0`: a no-argument engine call whose jump register GCC takes from r4-r7 shows as a difference on junk), 92 planted faults caught; lockstep 2 states identical), and 21 (Tiamat and Hell Dragon, summons: block 22's sparks, rings and textures with six stacked circles of eight points bent by a cosine every frame under a 64 x 124 textured column, a model colour ramp and a white fade for the variants above 4, which also take block 24's overlay and flash; 13 own functions plus 12 of the effect library's copies that name this block's variables beyond the area end (written as lib_effect.c's text at this block's addresses) and the twin fx_tree_skin copy 0x0604C1D8 (lib_fx.c's fx_tree_skin4 walk with this block's own object function e21_obj_skin); 0 differ on 4 captured fires of the effect test (not battle casts) and 161 `--set` runs, 121 of 124 planted faults caught; fire lockstep 4 states logic identical, calls the same, scene matrix calls apart from the circle's start a frame later (file-load timing)), and 57 (the Demon King, summon: a flat ring of 32 quads whose two radii the frame task writes each frame, a second ring on a coloured strip drawn by a short shock task from the creature's parts 16 and 17, block 22's sparks launched from a circle, up to 40 billboard puffs from four unpacked 80 x 80 pictures, two bent ribbons between the creature's parts 34 and 35, a 10-stage frame task; 12 own functions plus the same 12 library copies as block 21 (naming variables beyond the area end; block 21's text at this block's addresses); 0 differ on 2 captured fires of the effect test (not battle casts; 88 functions) and 132 `--set` runs, plus 5 runs with the engine calls' stack arguments and the stack-built colour strip compared as well (the test tools compare r4-r7 only), 181 of 182 planted faults caught (the one left is invisible in the harness); fire lockstep 2 states logic identical, calls the same, scene matrix calls the same) wholly.** The scene files' scheme: a library every block carries at the same addresses (`lib_effect.c`, 68 functions, written from block 6, each copy naming its own block's variables: LIB/LIBSYM, lined up by literal pools, twins by a vote), the code a few blocks share (`lib_fx.c`), each block's own (`e<nn>.c`); SHC's shift helper in each block stays binary (the compiler's runtime). Packed builds (`--pack --pack-keep`), 0 kept in all 69; `effects.py image` rebuilds EFFECT.BIN (unbuilt blocks byte-identical); `links` 0 problems on 4,861 copies. Handover: `Work/runs/effect_decomp_notes.md` | funcdiff (`emu/effect_test.py`) on calls captured while X046's effect test fired every spell and level of the block (`emu/effect_capture.py`, the tracing core; a call kept only while the block's code is resident) and the grid: the library in blocks 0, 1, 6, 28, 32, 33, 38, 48, blocks 0, 1, 2, 3, 4, 5, 6, 7, 10, 11, 12, 17, 25, 26, 27, 28, 29, 31, 32, 33, 36, 38, 39, 41, 42, 43, 44, 47, 48, 50, 51, 53, 54, 60, 63 whole, 0 differ (specials fired as synthetic type/variant codes; the specials' later paths by random runs on later states, probe builds showing each reached) (two library functions' grid runs stop at --quick's step limit; block 48's glow set-up apart on the grid only, where the variant is outside 1-4 and the original keeps a caller's register); one fix found (`ef_tex_part`'s store order); planted faults caught. Lockstep (`emu/effect_lockstep.py`: the disc against a copy with the rebuilt EFFECT.BIN, the game loading the blocks itself, sound commands, effect starts and the effect area's matrix and VDP1 calls compared): story battle sc22_s1699 4,000 frames logic identical, calls and 13,640 matrix calls the same; the user's battle states 4 and 15: logic identical, one effect each with matrix calls apart (state 4: E32's random beam lengths, the per-frame frozen seed meeting other code a frame shifted: it differs the same way with E32 left original; state 15: E37's, the same: the same draws by the same callers in the same order, one moved across a V-blank by the faster library C). Fired effects with the block installed (X046's test, 1,400 frames each): E06 4, E28 6, E32 12, E00 4, E01 11, E33 6, E38 22, E48 10, E50 12, E07 9, E51 8, E03 6, E29 6, E04 7, E43 3, E10 5, E47 8, E26 5, E39 8, E25 5, E53 2, E54 3, E05 5, E02 4, E27 14, E31 4, E36 1, E63 4, E12 1, E17 3, E41 2, E11 4, E42 3 identical, E60 1 identical but for timing (55,034 of 55,037 matrix calls), E34 1 identical (20,926 matrix calls), E46 2 identical (10,996 matrix calls), E37 3 identical (18,964 to 30,612 matrix calls), E44 6 logic identical with every engine call's arguments the same (sgl_atan2, sin, sqrt, div16: 125,594 calls in 400 frames of Force Edge) but one blade's roll apart in 4 fires: sgl_atan2(0, 0), a divide by zero in the divide unit, returns another value after other code, matrix calls the same (E06 levels 3-4 apart from timing); block 16 only on SYNTHETIC fires (spell 1 remapped to block 16, `effect_capture.py 16 --fire 1:0 --remap 1`; the game never fires it): its 8 functions 0 differ (171 captured calls + 5 `--set` runs), 5 planted faults caught, fire lockstep 1 state 1,400 frames identical (scene matrix calls the same); block 40 likewise only on SYNTHETIC fires (spell 1 remapped to block 40): its 6 functions 0 differ (511 captured calls of 45 functions in the capture; 6 run in full against the original's results, 6 `--set` runs), 8 planted faults caught, fire lockstep 1 state 1,400 frames identical (70,724 scene matrix calls the same) |
| Libraries (decompiled last, low priority: the user, 5 Nov 2026; docs/STRUCTURE.md §3) | **the sound library done (row above); the rest not started.** Inventory (5 Nov): in 1ST about 92 KB in three ranges outside its game code: 0x06004440-0x06010004 (48 KB, 57 functions: SGL and its hand-written assembly, the slave CPU's routines), 0x060156F0-0x06016220 (2.9 KB, 7), 0x06017338-0x06021362 (41 KB, 281: the sound library, CDC, GFS, ZSYS); X039 (PCM voice library, 29 KB), X009 and X049 (Cinepak movie players with their game code, 25.5 KB and 26 KB); the 68000 sound driver (its file not yet extracted; a 68000 toolchain and decomp of its own). The BIOS is in the console, not on the disc: its calls are documented, not decompiled | - |

Calls out are compared by the arguments the callee reads: `ARGS_READ` in funcdiff lists callees that read fewer than
four, each checked in its disassembly (the 1ST decompressor 0x06012FF8: r4, r5; text-handle free 0x060139F8: r4; task
add 0x06010C64: r4, r5; task remove 0x06010D14: r4; X002 getter 0x0602A084: r4; X003 exports 6, 29 (a message's
width) and 34: r4, 22 and 24: none, 25 and 28: r4;
1ST random 0x060137BC and sound command 0x060128E8: r4, debug print 0x060142E8: r4-r6, DMA copy 0x06016E04: r4-r6; X002
exports 28: r4, r5, 39, 41 and 53: r4, 24, 66, 73 and 75: r4, 45 and 74: r4, r5; X003 exports 0: r4, 39: none; X013 export 6: r4-r6; X021 exports 14: r4, r5, 16: r4-r6, 17: r4; X022 exports 97 and 104: none; X008 exports 11 and 12: none, 18: r4, r5; X017 export 6: none; 1ST's VDP copy queue 0x0601700C: r4-r6; for X014: X003 export 5 (a window closed): r4, 1ST's sprite command at a depth 0x06005544 and divider quotient 0x06005530: r4, r5, DMA copy 0x06016ED4: r4-r6, points to the screen 0x0600CA84 and 0x0600C9F4: r4, r5, matrix product 0x0600C7F0, matrix load 0x0600CC60, BCD digits 0x0600E8B0, the light's colour table 0x06013424, a file opened 0x06011AA8, a sprite slot's address 0x06013BEC, tangent 0x060170A4 and a group's texture handles freed 0x06013814: r4, colour offset 0x0601417C and memcpy 0x06020F08: r4-r6, translation stored 0x0600D198: r4, point through the matrix 0x06013224 and lit polygon list 0x06013374: r4, r5, translate 0x060142CC: r4-r6, text cell 0x06013C7C and hex digits 0x0600D2B4: r4, r5, identity matrix 0x0601568A: r4, look-at 0x06009BF8: r4-r6; for X003: a GBR-area byte set 0x06009D0C and a sprite command queued 0x060171C4: r4, r5, the SCU DSP's programs loaded 0x06014720: none; for X008: X002 export 67 (a portrait): r4, X021's icon composer (export 15) 0x060680B4: r4-r6, X022 exports 16 (a portrait loaded ahead) and 28 (an actor): r4, 18 and 19 (say), 43 and 44 (actors turned): r4, r5), so the C needn't reproduce what earlier calls left in the rest. A call to an export's jump (`mov.l @(disp,pc),r0` then `jmp @r0`) counts the registers its target reads (29 Oct 2026). Calls to SHC's fixed shifts of r4 (1ST 0x06020DC0-0x06020E0F) aren't recorded: they touch registers only, and the original calls them where GCC shifts in line (X014 0x06092D48). A void function's r0 isn't compared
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

**Stack arguments and unset stack slots.** Since 29 Oct 2026 the tracing core also captures the 8 words at r15 on
a watched function's entry (`retro_sf3trace_captures_ex`, tools/tracecore), and funcdiff replays a function the C
declares with more than four parameters with its fifth argument on from them (X003's windows, numbers, the hand and
box: 7,038 captured calls). Older capture folders hold r4-r7 only: there such calls are skipped (their stack
arguments would be the test stack's leftover words; in X012 those pointed into the module's own code, which the
hybrid changes), so capture again or test with `--args` (a fifth value on goes on the stack). Some original functions read stack slots they never set (X012's
wandering weights, magic's empty score lists, a force member's plan record): the C uses a fixed stand-in (X012:
0x0607, the word the captured calls found there most often), and `funcdiff --stack-fill WORD` fills the test stack
with that word so both versions read the same; without it such runs differ by the stale words alone.

**The SH-2's own divider and DMA.** funcdiff's emulator (tools/sh2emu.py) had neither until 29 Oct 2026: SGL's
slDivFX (1ST 0x06005530) read its dividend back as the quotient, the same wrong value in both versions, and 1ST's
sprite command 0x06005544 (a DMA of the command, then a wait for its end) waited for ever, so a drawing function was
compared only up to its first sprite. Both now run at once (no cycles). X014 and X003 were tested with them; the
modules finished before are to be checked again with them.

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

A word of the original that other code rewrites at run time (a literal that scenes or patches point elsewhere: X023's
shop lists pointer 0x0607AF70, SDK `X023_SHOP_LISTS`) is declared `KEEP(0x...)` (sf3.h, expands to nothing; 30 Oct
2026): hybrid.py ends the slot of the function holding it at that word and leaves the original bytes from there on, and
the C reads the word at its address. The function's C must fit before the word, or it goes to the overflow area.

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

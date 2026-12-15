# Spare work RAM used by mods and Extensions (allocation register)

Every switch-on feature that keeps data resident in work RAM-H must take its range from this register, so two mods never
overlap. Add a row before using a range; keep the rows sorted by address.

## Above X005's object pool: 0x060FC440 - 0x060FEC5F (the safe area, 17 Nov 2026)

- Owner: nothing. Below it X005's object pool, 80 objects of 0x74 bytes from 0x060FA000 (X005 clears exactly 0x910 words
  and walks exactly 80: it ends at 0x060FC43F); above it the master SH-2's stack, which grows down from the top of work
  RAM-H (frame waits at about 0x060FFAE0, SGL's work area at 0x060FFC00).
- Why it is safe where the area below is not: what grows into it is the stack, whose depth is bounded by the code's call
  depth (no recursion deep enough to matter), not by what a scene draws. The draw-job queue reaches it only by first
  running over SGL's matrix stack and X005's whole object pool, which no game survives (Definitive S2's battle 77 ran to
  0x060FD894 that way before its fix, below, and ended in the exception handler). Stack memory keeps what was pushed and
  only 1ST's boot marks (0x19670704 every 256 bytes) were there before, so a saved state shows the stack's deepest word
  since power-on (the blocks below now overwrite some marks: a state's lowest non-mark word there is a block's).
- The stack's deepest word: 0x060FEC60 in 1,622 saved states of S3's engine (17 Nov 2026, `Work/tmp/magicfault/scan_low.py`:
  the S3 scene states of `Work/runs/scenes`, S3 JP's battle 301 captures, the Definitive S1 / S2 test states of
  `Work/banks/test`, the Definitive S2 battle runs of `Work/tmp/s2rules`, the user's S3 V25.1 and PD states; most states
  0x060FEC00-0x060FF5FF; only the states of a crash reach lower). The deepest path is the V-blank's CD load job
  (1ST `s1st_load_job` into GFS, 0x060195xx-0x0601Fxxx) on top of nested interrupt frames: in the user's S3 state 18 the
  words from 0x060FEC74 up are GFS return addresses under two SGL interrupt entries (0x06000900 / 0x06000928), about
  400 bytes a level. The write watches below saw 0x060FECC0-0x060FECCC (GFS, PC 0x0601BECC) as their deepest.
- Writes there (the tracing core's write log, every write by either SH-2, the SH-2 and SCU DMAs and the DSP):
  - 17 Nov 2026 (`Work/tmp/magicfault/s3test.py`, the S3 image with the Magic Range Display's X006 / X007 / X012, over
    0x060FC440-0x060FEC60): the user's S3 battle states 9 (battle 81, 8,000 frames AI-led, synthetic EXP 99: 3 level-ups,
    combat scenes, X022 loaded for an event) and 20 (battle 85, 8,000 frames, rounds 5-7), towns 11 and 22 (5,000 frames
    each), story state sc7_end with the C display then 6,000 frames: no writer but X006's and X012's code for the Magic
    Range block, none at all in the rest.
  - 17 Nov 2026, the register's new layout (`Work/tmp/drawq/watch.py`, the translated S3 image's own engine, 0x060EE228 up
    to SGL's work area): states 9 (10,000 frames AI-led, synthetic EXP 99) and 20 (10,000 frames AI-led), towns 11 and 22
    (6,000 frames each): no write in 0x060FC440-0x060FEC5F; queue peaks 0x060F0778, 0x060F1578, 0x060EF7C0, 0x060F0900;
    the stack's deepest 0x060FECCC, 0x060FECC0, 0x060FF59C, 0x060FF4D8.
  - 17 Nov 2026, Definitive S2 with the new layout (`Work/tmp/drawq`: s2r's 57 switches and EXTENDED_SPECIALS, the image's
    own power-on, new game and battle 201): battle 201 from the end of the boot, 12,000 frames AI-led with combat scenes
    (`watch.py`): no write in the specials block, the monster blocks, the free 192 B or the margin; X006's own writes in
    the Magic Range block (its state and masks at each map start); queue peak 0x060F2588, the stack's deepest 0x060FEC7C.
    Battle 77's victory cutscene (`s2run.py`; SYNTHETIC: row 43 asked for with S2 state 125's progress, the monsters put
    to 0 HP at the deployment): 2,490 frames, the same, the cutscene's queue at most 0x060F3A88 as on the S2 disc. The
    specials block equals the disc's `_SPBK.BIN` in the states after the boot, after battle 201, in the cutscene and
    after it (`blockcheck.py`).
- Keep allocations together near the pool's end, far from the stack: the blocks below end at 0x060FE207, 2,648 bytes
  (about six interrupt levels of the deepest path) below the deepest stack word seen. Do not allocate 0x060FE208-0x060FEC5F:
  it is the stack's margin.

## Not free: 0x060F6000 - 0x060F9DA7 (SGL's draw-job queue)

- Until 17 Nov 2026 this register called 0x060F6700-0x060F9DA7 proven unused (commit 68b54d9: no write over about 100,000
  battle frames, zero in every battle state checked). It is the draw-job queue's: the queue (from 0x060EE228, unbounded:
  SGL's job writers, `sgl_cmd_queue_obj` 1ST 0x06015740 for a model, `sgl_slave_call` for a call; ENGINE_NOTES "The
  draw-job queue") grows up into it whenever a frame draws enough, and only SGL's matrix stack (0x060F9DA8) bounds it in
  the original game. The highest seen in play: 0x060F6E40 (S3's X1DESU02, 35,864 bytes).
- **What SGL does when it is full:** nothing. No job writer compares the write pointer (GBR + 0x48) with an end. The only
  limit is the polygon window: `sgl_cmd_queue_obj` refuses a model (returns 0, the model not drawn) whose polygon or
  vertex count would pass the limits at GBR + 136 (1,500 polygons in S3) from the frame's running count at GBR + 116
  (reset by `sgl_frame_synch`); that bounds polygons, not bytes (a model of one polygon costs 72 bytes of queue, a call
  job 12, and call jobs are never refused), so a long enough frame runs the queue over the matrix stack, X005's pool and
  everything above. A bound in the job writers (a limit below the matrix stack, models dropped past it as the polygon
  window drops them) would be an engine change of 1ST's SGL code under a switch; it is not done: the blocks below are out
  of the queue's reach without it, and the only overflow seen was a port bug (below), fixed at its cause.
- Found 16 Nov 2026: Definitive S2's battle 77 (X1BTL237), its victory cutscene (X022 in X012's place): one game frame ran
  over several V-blanks without `sgl_frame_synch` and kept drawing X006's scenery (PR 0x06044952), so the queue ran from
  0x060EE228 over X001, the then Extended specials block (0x060F7600), the Magic Range Display's old block (0x060F8400),
  the matrix stack and X005's pool to 0x060FD894, and the game faulted. **Cause (17 Nov 2026):** a port error in the
  cutscene's frame task (S3's X022 `say_at` called for S2's actor getter; its portrait load waits frames inside the
  frame's task pass, which re-entered itself every V-blank), fixed in `tools/port/retarget.py` and the scene's C
  (`ENGINE_NOTES.md` "The draw-job queue overflows in a battle cutscene", BUGS_AND_FIXES section 3). With the fix the
  cutscene's queue stays at 0x060F3A88 (22,624 bytes), as on the S2 disc to the byte.
- **Moved out (17 Nov 2026):** the Extended specials block (was 0x060F7600-0x060F83FF) and the Extended monster list's
  look and name blocks (were 0x060F9000-0x060F9CC7) now live above X005's object pool (the rows below).
- Known content: X001 (boot only, to 0x060F66E8); 1ST's stack-check marks every 256 bytes from 0x060F7000 (written once at
  boot, read only from 0x060FA000 up by the debug check). No mod's data may live from 0x060EE228 to 0x060FC43F.
- **The translated discs' engine changes put nothing here (checked 19 Nov 2026).** Suspected: the translation moves
  X011's / X021's item icon table to 0x060F8CC0 (MODULES.md said so until 19 Nov). It does not; that move is SF3X's
  (`patches/sf3x/dfr/X011.BIN.DFR`, `X021.BIN.DFR`, `X026.BIN.DFR`: "item icon table pointer -> 0x060F8CC0 (400
  entries)"), and SF3X is in no build. The table: u32 offsets by item id into the item icons that 0x002D0000 holds,
  reached through the module's data word 5 (+0x3C, also the literal at X011 +0x111C / X021 +0x10BC);
  `x011_icons_build` (0x06068F9C) reads it when the battle menu builds an item icon (`s1st_decompress(ITEM_ICONS[id] +
  0x2D0000, 0x060BE480)`). In the original and every one of our builds it stays inside the module, loaded with it at
  0x06068000: 0x0606BAAC (X011) / 0x0606A124 (X021) on the translated S3 and S3JP discs and in the Definitive S3 and
  all-switches images, 0x0606BA64 / 0x0606A0DC in the Definitive S1 and S2 images (the other discs' own addresses
  likewise inside their modules). Evidence (`Work/tmp/icontable`): (1) `discchk.py`:
  slot 5 and the literal equal the original's on S1, S2, S3 and PD translated; no code file of any translated disc holds
  the word 0x060F8CC0. (2) `transwords.py`: in the 17 code files the translation changes (S3 4, S2 4, PD 6, S1 3) no
  changed word points into 0x060EE000-0x060FFFFF. (3) `imgchk.py`: no file of the nightly 2026-11-19b images (Definitive
  S1, S2, S3, all-switches on and off) holds 0x060F8CC0. (4) `statechk.py`: of the user's 30 S3 states named for the
  V25.1 image, the 11 with 0x060F8CC0 in slot 5 (`state`, `state1`-`3`, `state564`-`566`, the four `b10`) all have SF3X's
  block 0x060F8840-0x060F9CF4 filled (2,263-2,317 non-zero bytes besides the stack marks; the table's first words
  0, 0x26, 0x9C, 0x116): SF3X images under the same product code. The 19 clean ones hold the disc's word with that block
  zero. No queue measurement was needed: no build has a table in the queue's room. (The queue's known peaks on the
  translated S3 image are above: battles 0x060F0778 / 0x060F1578, towns 0x060EF7C0 / 0x060F0900; highest ever
  0x060F6E40, X1DESU02.)

## Work RAM-L (0x00200000 - 0x002FFFFF): no stable range (17 Nov 2026)

- Looked for: a home for the larger specials block (the optional Tweak: 45 more named rows, about 1,890 B more;
  `EXTENDED_SPECIALS.md` 3.5), in S3's engine as S3, Definitive S1 and Definitive S2 run it.
- Method: 1ST's start clears all of work RAM-L, so a byte that is not zero in a saved state was written since power-on.
  `Work/tmp/raml/lscan.py` (64-byte blocks, the scene) and `lscan2.py` (each 256-byte block's content) over 1,708 states
  of S3's engine, no SF3X state: the 879 scene states of the translated S3 (`Work/runs/scenes`), 364 of S3JP
  (`Work/states/s3jp`), 354 Definitive S1 / S2 states (`Work/banks/test` without the unified reference), 55 of
  `Work/tmp/s2rules`, 30 of `Work/tmp/drawq`, the user's 26 S3 V25.1 states.
- **Result: no 256-byte run is zero in all of them**, and no block holds one content in all (nothing written once at
  boot and kept). Zero in every state of S3's own play only: 0x0020B400-0x0020FFFF, past the translation's text banks,
  which is GFS's directory table in every build with the scenario layer (Definitive S1 from 0x0020B400, Definitive S2
  from 0x0020B800, the PD Standalone) and the Japanese banks' in a build on that text (`SCENARIO_BANKS.md` 13.5, 13.11);
  and 0x00201D00-0x00201FFF, inside every text bank (written with each). The least used run, 0x00291440-0x00291FFF
  (non-zero in 33 states), is the map file's header area: each map load writes 0x00290000-0x00291FFF (`DATA_FORMATS.md`
  6e.1). The places between known areas are busy: 0x002CF200-0x002CFFFF (after the tile-attribute map) non-zero in
  1,615 states, 0x002E7880-0x002E7FFF (after ITEM_CG.DAT) 1,492, 0x002FD200-0x002FFFFF 1,437, 0x0028E600-0x0028FFFF
  (under the party's sprite sets) 1,391, 0x0024A680-0x0024AFFF 1,269.
- No write watch was run: a watch can only add writers, and every candidate already has some.
- So a block past the 75 named specials has no resident place without the cartridge; the other ways are names loaded
  when needed or a smaller name form (`EXTENDED_SPECIALS.md` 3.5: the user's choice).

## The scenario layer's own area: 0x06024620 - 0x0602830F (15,600 B; not spare)

1ST's old directory table, given to the scenario layer (`SCENARIO_BANKS.md` 13.5): its code, the resident bank buffer
and the campaign block. A switch that adds state to the layer registers its use here (19 Nov 2026):

| Build | S1 / S2 layers | PD Standalone's layer |
|---|---|---|
| no switch | 15,520 B | 15,544 B |
| OPT_BANK_BATTLES = 1 (campaign block 2,300 B) | 15,180 B | 15,204 B |
| OPT_BANK_BATTLES = 2 (campaign block 2,684 B) | 15,580 B | 15,604 B: does not fit |

## X039's file: 0x060C0100 - 0x060C7EF3 (the PCM voice library; its own register, 23 Nov 2026)

X039 is resident from `x002_main`'s first load to the ending (X1ENDING decompresses its font over it and loads it again),
so its dead code bytes host our code (the HELPERs of SAVE_UNIFIED and TURN_ORDER_STRIP) and, in the relinked builds, one
data block: the waiting battle's continuation record, 1,604 B at 0x060C6D4C - 0x060C738F (SAVE_FORMAT.md 11.1.2, stage
g). Its own register is `tools/decomp/x039_map.json` (`x039_map.py check`): the islands inside the code region that the PCM
player reads (0x060C4AB8, 0x060C54F8, 0x060C5954, 0x060C5CEC ...), its data words 0x060C7390 - 0x060C73DB and BSS
0x060C73DC - 0x060C7EF3 (the stream object, the 2 KB header buffer 0x060C75F4) are not free.
`Work/analysis/x039_scrutiny_2026-11-23.md` has the evidence.

## Allocations

| Range | Size | Owner (switch) | Lives | Commit / status |
|---|---|---|---|---|
| 0x0603C864 - 0x0603C867 | 4 B | Name headings once (OPT_INTRO_ONCE, `decomp/include/intro_once.h` IO_PENDING): the mark of the name heading x003_expand kept in the message it just expanded (-1 none), set as a story flag by x003_msg_window after its own expansion (X022 measures a message first, export 30, which must not mark it). In X003's variables between 0x0603C860 (the windows' redraw state) and 0x0603C870's table: no literal for 0x0603C864-0x0603C86F in X003 or any other file of R4's image, no displacement from 0x0603C860 (static check; not watched in a run) | written and read within one message window | 13 Dec 2026 (intro-once; SF3Sync r4-config) |
| 0x060FC442 - 0x060FC443 | 2 B | First-person view (OPT_FIRST_PERSON_VIEW, `decomp/include/first_person_view.h`): FPV_STATE (0x060FC442) the player's wish, 0x5A on (B held + Y in the field, X005 x005_fp_input), anything else off; FPV_ACTIVE (0x060FC443) 1 while first person is in force this frame (written by x005_fp_input every frame of X005's VM task, read by x005_fp_view and X006 x006_view_window). Not in any save; the boot's logo copy (s1st_fb_copy, 0x060FC000-0x060FCAAF) writes over both at every power-on, so the view starts off; a soft reset skips the logo, so 1ST s1st_frame_irq clears FPV_STATE there (fpv2) | from the first field frame after a boot | 4 Dec 2026 (fpv, branch first-person-view; this register listed both bytes free: 0x060FC441 is CAMPSEL_IMPORT, 0x060FC444 on SG_RAM) |
| 0x06020B04 - 0x06020C6B | 360 B | Spell slots' record extension (OPT_SPELL_SLOTS, `decomp/include/spell_slots.h` SS_EXT_AT): 60 characters x 3 pairs {u8 id, u8 level} for slots 5 (accessory, rebuilt by `x002_recompute`), 6 (Merchant) and 7 (Skill), unit * 6 + (k - 5) * 2. In 1ST's relinked room, not spare RAM: `banks_build.spell_slots_ext()` gives it to `relink_modules.HOLE['1ST']` (kept out of the layout, zero-filled in the file); the build stops when 1ST does not relink (the packed 1ST has code there). Ends at 1ST's island 0x06020C6C. First chosen at 0x060211BC, where the Definitive keeps `sys_irq_handler_set` pinned (fit1, 5 Dec) | the whole game (1ST loads once) | 5 Dec 2026 (spell-slots-1) |
| 0x060FC460 - 0x060FC48B | 44 B | Battle preparation screen's pick list (OPT_BATTLE_PREP, `decomp/include/battle_prep.h` BPREP_PICKS; BP22; 9 Dec 2026, round 99 BPR5: 32 -> 44 B for 36 ids, the biggest battles' deployment slots over three records of 2 + n bytes): +0 u16 magic 0x4250, then from +2 a record {table, n, n ids in the order picked} for each front whose screen wrote one, ended by a table byte 0 or the area's end (the battle id at +2 is gone). X002's x002_main clears the magic at every battle's load (before the screen), the overlay writes it only when the player changed the force the game would deploy, X012's x012_deploy_members reads it for that battle's table (the picks first in their order) | a battle's load to its deployment | 27 Nov 2026 (bprep2) |
| 0x060FC48C - 0x060FC4B7 | 44 B | Scene Re-read Skip (OPT_SCENE_REREAD_SKIP, `decomp/s3/1st.c` RR_*; RR_TAB moved 0x060FC480 -> 0x060FC48C on 9 Dec 2026 for the pick list's 12 bytes: the table is 20 B and RR_CNT 0x060FC4A0 follows it at once, 44 B in all, so the old 56 B held 12 unused; the evidence below covers the whole 0x060FC480-0x060FC4B7 window): RR_TAB 0x060FC48C, one entry of 20 bytes for the destination 0x002E8000 (the leader's field sprite sheet): +0 the key of the last sheet read into it (the file's directory entry words, byte offset and bytes folded to 32 bits), +4 and +8 a Fletcher pair over all its bytes, +12 the state (0, a load record's address while that read is under way, 2 valid), +16 a folded sample sum; RR_CNT 0x060FC4A0: four halfwords (skipped reads, skipped read-aheads, passes that differed, reads summed) and four words (FRT ticks and number of sample passes, of whole passes: the cost counters). Written by s1st_load_cb (the key, the state) and s1st_load_job (the sums, the counters), read by s1st_load_cb; nothing else touches it | the whole game; the entry is valid only while its sums still match the bytes, so a stale or never-written entry only means "read the file" | 2 Dec 2026 (scene-reread). Evidence for the range: the tracing core's marks from run call 1500 (the boot's logo copy, `s1st_fb_copy`, writes and DMA-reads 0x060FC000-0x060FCAAF in run calls 200-360 and nothing after) over the Definitive all-in-one's story runs of S1 (90,000 run calls), S2 and S3 (50,000 each; `emu/range_watch.py 0x060FC440 0x060FC500 --from=1500`, `Work/tmp/reread/probe/watch2_*.txt`): master reads only at 0x060FC440, 0x060FC444-0x060FC447 and 0x060FC4B8-0x060FC4BB, no slave or DMA read, writes only at 0x060FC440 (x3), 0x060FC441 (x1) and 0x060FC4B8 (the first three rows' owners): nothing read or written in 0x060FC480-0x060FC4B7 |
| 0x060FC4B8 - 0x060FC4FD | 70 B | Colour-blind colours' scope (OPT_COLOUR_BLIND_PALETTE, `decomp/include/magic_range.h`): CB_STATE (0x060FC4B8), a token word, CB_FRESH written by x007_map_look just before the C display's refresh, CB_SHOW from x006_request_refresh until the next refresh, 0 otherwise and at a map's start (x006_stream_init); CB_RGB (0x060FC4BC, 33 u16), the palette's glow colours x007_map_look makes with the mark, which x006_map_colours reads only while CB_SHOW | battle (the state word also written in the field, by X006's refresh requests and map starts) | 23 Nov 2026 (playtest P5) |
| 0x060FC4FE - 0x060FC4FF | 2 B | First-person view's held yaw (OPT_FIRST_PERSON_VIEW, `first_person_view.h` FPV_YAW, the owner's FP3): the camera's yaw (0x060418C2) copied by X005 x005_fp_view each frame first person is in force, written back to the camera each frame of a message talk (FPV_ACTIVE 2) and when it ends, so the talk's own camera doesn't turn the view. Written before it is read (the boot's logo copy writes over it at power-on: harmless) | the field, while first person is on | 4 Dec 2026 (fpv2) |
| 0x060FC500 - 0x060FC73F | 576 B | Magic Range Display (OPT_MAGIC_RANGE_DISPLAY, `decomp/include/magic_range.h`): the spell-reach bitmap (0x060FC500, 528 B), a state word (0x060FC710), 8 masks (0x060FC714), 16 glow colours (0x060FC71C), X012's key (0x060FC73C) | battle; the state, masks and key are also written in the field (x006_stream_init at a map's start, x006_request_refresh) and the masks read every frame by x006_map_colours' step (x006_ring_step) | 17 Nov 2026 (moved from 0x060F8400-0x060F863B, which the draw-job queue reaches); the write watches above |
| 0x060FC740 - 0x060FD53F | 3,584 B (8 Dec 2026: 1,088 B to 0x060FCB7F with `OPT_SPECIALS_RAM` 1, 1,600 B to 0x060FCD7F with 2: the 16-named steps, EXTENDED_SPECIALS.md 3.9; the rest of the range free then) | Extended specials list (OPT_EXTENDED_SPECIALS; automatic in the campaigns and standalones): the specials block (`registry_specials.h` `SPEC_BLOCK_ADDR`, `tools/data/specials_block.py`): header 0x060FC740, the rows of the specials past 255 from 0x060FC760 (8 B each), their names right after the rows (34 B each, 16 characters; with names the block holds 75 specials, without 396; X003's openings read them), the weapon specials after them (item modifier kind 22's rows, u16 each; read by `x002_recompute`), the attack animations to come (phase 4), the characters' class-special high bits 0x060FD3C0-0x060FD53F (3 B per unit id 0-0x7F). Static data: `x002_main` loads it from the disc builder's `_SPBK.BIN` (or clears it) at each start | from boot: field and battle (read by X003's helpers for X013, X033 / X031's weapon-skill level-up, X003's openings for the names, X002's recompute for kind 22) | 17 Nov 2026 (moved from 0x060F7600-0x060F83FF, which the draw-job queue reached in Definitive S2's battle 77; the same file, loader and offsets; the range checked at compile time); the write watches above. A larger block (about 45 more named rows, 1,890 B, the optional Tweak) would end about 0x060FE96A, 760 B below the deepest stack word: it does not fit here, nor anywhere in work RAM-L (above; EXTENDED_SPECIALS.md 3.5) |
| 0x060FD540 - 0x060FDB3F | 1,536 B | Extended monster list (OPT_WIDE_MONSTER_IDS): the resident look block (`registry_monsters.h` `MON_LOOK_ADDR`; 8 + 75 rows of 20 B = 1,508 used; `mon_bank_load`'s first read, a 2,048-byte sector to check the bank's magic, also covers the name block's first 512 B, both rewritten at once) | battle | 17 Nov 2026 (moved from 0x060F9000-0x060F95FF, the draw-job queue's space; 68b54d9) |
| 0x060FDB40 - 0x060FE207 | 1,736 B | Extended monster list (OPT_WIDE_MONSTER_IDS): the name block (`MON_NAME_ADDR`; 8 + 48 entries of 36 B) | battle | 17 Nov 2026 (moved from 0x060F9600-0x060F9CC7; f879668) |
| 0x060B2000 - 0x060B3A3F | 6,720 B | Polygon Defeat (OPT_POLYGON_DEFEAT, `decomp/include/polygon_defeat.h` PD_AT): the breaking model's part records (64 x 104 B, PD_PARTS) and its variables (64 B at 0x060B3A00, PD_V), written by X014's `x014_pd_start` / `x014_pd_step` from a defeat's break to the scene's end. **Combat scenes only, not spare elsewhere**: it is the battle map's height map (64 x 64 cells of 4 B, 0x060B2000-0x060B5FFF; X006 `x006_map_init` decompresses map chunk 40 there, X005 / X006 / X007 read it on the map), whose upper part X014 already uses for its own status effect records (*0x0609A550 = 0x060B3B00, 32 x 40 B) in every combat scene, so the map has to write it again after each scene | combat scenes | 6 Dec 2026 (gt1, branch polygon-defeat). Evidence: `emu/polygon_defeat_watch.py` on the original S3 disc from the user's battle state 20 (tracing core, 8 combat scenes, 11,836 frames): no master, slave or DMA read and no write in the range during any scene; the map's first write after each scene by `s1st_decompress` (PC 0x060130D6 / 0x060130DE), in the same frame as its reads (the decompressor reading back its own output); a control range 0x060B3B00-0x060B3FFF shows X014's record writes. `emu/polygon_defeat_poison.py` (the same state, 6 scenes, 9,000 frames): the range filled with 0xA5 on every combat frame (SYNTHETIC) left work RAM outside it and low work RAM equal at all 300 checks, the range equal again once the map wrote it after each scene, and the last picture the same |
| 0x060B5B40 - 0x060B5BFF, 0x060BC678 - 0x060BC7FF, 0x060BFFC8 - 0x060BFFFF | 640 B (192 + 392 + 56) | Combat models up to 552 polygons a side (OPT_COMBAT_POLYS_552, `decomp/include/combat_polys.h`): X014's spare bytes inside its own combat pools (rows 240-255 of the line-scroll table, after the part pool, after the sprite effects), used by packing its pools from row 240 to 0x060C0000 by their words (*0x0609A51C shade 0x060B5B40, *0x0609A520 records 0x060B5F40 = 2 x 552 x 8 B, *0x0609A554 parts 0x060B81C0, *0x0609A36C sprite effects 0x060BC838), set in `x014_models_init`. **Combat scenes only**: the battle map's, written again by X006 after each scene (as the Polygon Defeat row above) | combat scenes | 15 Dec 2026 (branch combat-polys-552; evidence ENGINE_NOTES "Combat models up to 552 polygons a side": after each scene the map reads none of 0x060B3A40-0x060BFFFF before writing it) |

Free: (0x060FC442-0x060FC443 the First-person view's two bytes since 4 Dec 2026; 0x060FC441 is the one Gabriel's room's import byte since 28 Nov 2026, `campsel.h` CAMPSEL_IMPORT: 1 once the room carried a Scenario 1 record into Scenario 2's new game, cleared at each Begin, read by `bank_new_game`), (0x060FC480-0x060FC4B7 the Scene Re-read Skip's table and counters since 2 Dec 2026; 0x060FC460-0x060FC48B the battle preparation screen's pick list since 27 Nov 2026 (44 B since 9 Dec 2026); 0x060FC440 is the Campaign select's choice byte, `campsel.h` CAMPSEL_CHOICE; 0x060FC444-0x060FC45F SF3GLOBAL's resident copy, `save_global.h` SG_RAM: 20 B on 24 Nov 2026, 28 B since the same day's second config page, its options block 12 -> 20 B) (0x060FC4FE-0x060FC4FF the First-person view's held yaw since 4 Dec 2026, fpv2). 0x060FE208-0x060FEC5F is the stack's margin, not free (above).

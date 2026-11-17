# Spare work RAM used by mods and Extensions (allocation register)

Every switch-on feature that keeps data resident in work RAM-H must take its range from this register, so two mods never
overlap. Add a row before using a range; keep the rows sorted by address.

## Above X005's object pool: 0x060FC440 - 0x060FEC5F (the safe area, 17 Nov 2026)

- Owner: nothing. Below it X005's object pool, 80 objects of 0x74 bytes from 0x060FA000 (X005 clears exactly 0x910 words
  and walks exactly 80: it ends at 0x060FC43F); above it the master SH-2's stack, which grows down from the top of work
  RAM-H (frame waits at about 0x060FFAE0, SGL's work area at 0x060FFC00).
- Why it is safe where the area below is not: what grows into it is the stack, whose depth is bounded by the code's call
  depth (no recursion deep enough to matter), not by what a scene draws. The draw-job queue reaches it only by first
  running over SGL's matrix stack and X005's whole object pool, which no game survives (Definitive S2's battle 77, below,
  ran to 0x060FD894 that way and ended in the exception handler with or without anything here). Stack memory keeps what
  was pushed and only 1ST's boot marks (0x19670704 every 256 bytes) were there before, so a saved state shows the stack's
  deepest word since power-on.
- Evidence (17 Nov 2026, `Work/tmp/magicfault/scan_low.py`): in 1,622 saved states of S3's engine (the S3 scene states
  of `Work/runs/scenes`, S3 JP's battle 301 captures, the Definitive S1 / S2 test states of `Work/banks/test`, the
  Definitive S2 battle runs of `Work/tmp/s2rules`, the user's S3 V25.1 and PD states) the deepest stack word is
  0x060FEC60 (most states 0x060FEC00-0x060FF5FF); nothing else is ever written between the pool's end and it (only the
  states of a crash, a runaway interrupt stack in scene 77, reach lower). Write watches (the tracing core's write log
  over 0x060FC440-0x060FEC60, every writer): 17 Nov 2026 (`Work/tmp/magicfault/s3test.py`, the S3 image with the Magic
  Range Display's X006 / X007 / X012): the user's S3 battle states 9 (battle 81, 8,000 frames AI-led, synthetic EXP 99:
  3 level-ups, combat scenes, X022 loaded for an event) and 20 (battle 85, 8,000 frames, rounds 5-7), towns 11 and 22
  (5,000 frames each), story state sc7_end with the C display then 6,000 frames: no writer but X006's and X012's code
  for the block, none at all in the rest. Definitive S2's battle 77 (the f77 run's inputs on the fixed image, 26,400
  frames to the overflow): X006's writes only, until the overflow frame, which writes the block and
  0x060FC440-0x060FD894 after the matrix stack and the object pool; the switch-off image's run overflows the same way.
- Keep allocations near the pool's end, far from the stack: the block below leaves 9.5 KB between it and the deepest
  stack word seen.

## Not free: 0x060F6000 - 0x060F9DA7 (SGL's draw-job queue)

- Until 17 Nov 2026 this register called 0x060F6700-0x060F9DA7 proven unused (commit 68b54d9: no write over about 100,000
  battle frames, zero in every battle state checked). It is the draw-job queue's: the queue (from 0x060EE228, unbounded:
  SGL's job writer 1ST 0x06015770, ENGINE_NOTES "The draw-job queue") grows up into it whenever a frame draws enough, and
  only SGL's matrix stack (0x060F9DA8) bounds it in the original game.
- Found 16 Nov 2026: Definitive S2's battle 77 (X1BTL237), round 7, a battle cutscene (X022 in X012's place): one game
  frame ran over several V-blanks without `sgl_frame_synch` and kept drawing X006's scenery (PR 0x06044952), so the queue
  ran from 0x060EE228 over X001, the Extended specials block's range and the Magic Range Display's old block (0x060F8400),
  whose masks it wrote non-zero: X006 called X012's helper while X022 was there and the game faulted at 0x060F899C. With
  the block moved and X006's check the same frame runs on to 0x060FD894 and still faults (`ENGINE_NOTES.md` "The draw-job
  queue overflows in a battle cutscene"; `Work/tmp/magicfault`). The earlier peaks (0x060F6E40 in S3's X1DESU02,
  0x060F55F8 in battles) were AI play, which doesn't reach every scripted moment.
- **At risk** (the rows below; neither switch is in the Definitive preset yet): the Extended specials block 0x060F7600-
  0x060F83FF (written in that frame: the specials past 255 and the class-special high bits would read garbage until the
  next start reloads it) and the Extended monster list's blocks 0x060F9000-0x060F9CC7 (not reached in that run; 2.6 KB
  above the peak). Each needs a place outside the queue's reach, as the Magic Range Display's took.
- Known content: X001 (boot only, to 0x060F66E8); 1ST's stack-check marks every 256 bytes from 0x060F7000 (written once at
  boot, read only from 0x060FA000 up by the debug check).

## Allocations

| Range | Size | Owner (switch) | Lives | Commit / status |
|---|---|---|---|---|
| 0x060F7600 - 0x060F83FF | 3,584 B | Extended specials list (OPT_EXTENDED_SPECIALS): the specials block (`registry_specials.h`, `tools/data/specials_block.py`): header 0x060F7600, the rows of the specials past 255 from 0x060F7620 (8 B each), their names right after the rows (34 B each, 16 characters: phase 5, 16 Nov 2026; with names the block holds 75 specials, without 396; X003's openings read them), the weapon specials after them (item modifier kind 22's rows, u16 each: phase 3, 16 Nov 2026; read by `x002_recompute`), the attack animations to come (phase 4), the characters' class-special high bits 0x060F8280-0x060F83FF (3 B per unit id 0-0x7F). Static data: `x002_main` loads it from the disc builder's `_SPBK.BIN` (or clears it) at each start | from boot: field and battle (read by X003's helpers for X013, X033 / X031's weapon-skill level-up, X003's openings for the names, X002's recompute for kind 22) | the class-specials commit (16 Nov 2026; EXTENDED_SPECIALS.md 3.5): zero but for 1ST's stack marks in all clean S3 V25.1 states of the user's (battles and towns); no write in 40,000 frames of town and HQ play (write watch, random input). **At risk (17 Nov 2026): inside the draw-job queue's reach, which wrote all of it in Definitive S2's battle 77 (above)** |
| 0x060F9000 - 0x060F95FF | 1,536 B | Extended monster list (OPT_WIDE_MONSTER_IDS): the resident look block | battle | 68b54d9. **At risk (17 Nov 2026): inside the draw-job queue's reach (above)** |
| 0x060F9600 - 0x060F9CC7 | 1,736 B | Extended monster list (OPT_WIDE_MONSTER_IDS): the name block | battle | f879668. **At risk (17 Nov 2026): as above** |
| 0x060FC500 - 0x060FC73F | 576 B | Magic Range Display (OPT_MAGIC_RANGE_DISPLAY, `decomp/include/magic_range.h`): the spell-reach bitmap (0x060FC500, 528 B), a state word (0x060FC710), 8 masks (0x060FC714), 16 glow colours (0x060FC71C), X012's key (0x060FC73C) | battle; the state, masks and key are also written in the field (x006_stream_init at a map's start, x006_request_refresh) and the masks read every frame by x006_map_colours' step (x006_ring_step) | 17 Nov 2026 (moved from 0x060F8400-0x060F863B, which the draw-job queue reaches); the write watches above |

Free: 0x060FC440-0x060FC4FF and 0x060FC740-0x060FEC5F (keep to the low end: the stack grows down towards it).

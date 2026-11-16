# Spare work RAM used by mods and Extensions (allocation register)

Every switch-on feature that keeps data resident in work RAM-H must take its range from this register, so two mods never
overlap. Add a row before using a range; keep the rows sorted by address.

## The proven-unused area: 0x060F6700 - 0x060F9DA7

- Owner: nothing. X001 (boot only) ends at 0x060F66E8; SGL's matrix stack starts at 0x060F9DA8 and grows upward.
- Evidence (commit 68b54d9, `tools/decomp/look_addr_watch.py`, `look_addr_scan.py`): no write by either SH-2, SH-2 DMA, SCU DMA
  or DSP into 0x060F6700-0x060F9DA8 over about 100,000 battle frames (S3, S3 JP, S2, S1; 27 combat scenes in S3), and the range
  is zero in every battle state checked (S1 USA 748, S1 JP 33, S2 T24 302, S2 JP 114, the clean S3 states).
- Not covered: the Premium Disc in battle; combat scenes on the original S1/S2 engines; field/town scenes were not watched
  (a block that must live outside battle needs its own check). Done for 0x060F7600-0x060F83FF (16 Nov 2026, the specials
  block): `look_addr_watch.py --mash` over 0x060F5000-0x060F9DA8 in five S3 town and HQ states (V25.1 states 11, 17, 19,
  22, 24), 8,000 frames each: no write (a control from 0x060EE000 sees the draw queue's, to 0x060EF8B0 in that town). The
  cutscenes and the opening / ending movies were not watched: the deepest draw queue known (X1DESU02, 0x060F6E40) ends
  1,984 B below 0x060F7600.
- Known content: 1ST's stack-check marks, one word every 256 bytes from 0x060F7000, written once at boot and read only from
  0x060FA000 up by the debug check (harmless to overwrite).
- The draw-job queue (from 0x060EE228) grows upward to at most 0x060F6E40 (cutscene X1DESU02; battle peak 0x060F55F8): keep
  allocations at 0x060F7000 and above for margin.

## Allocations

| Range | Size | Owner (switch) | Lives | Commit / status |
|---|---|---|---|---|
| 0x060F7600 - 0x060F83FF | 3,584 B | Extended specials list (OPT_EXTENDED_SPECIALS): the specials block (`registry_specials.h`, `tools/data/specials_block.py`): header 0x060F7600, the rows of the specials past 255 from 0x060F7620 (8 B each), their names right after the rows (34 B each, 16 characters: phase 5, 16 Nov 2026; with names the block holds 75 specials, without 396; X003's openings read them), the weapon specials after them (item modifier kind 22's rows, u16 each: phase 3, 16 Nov 2026; read by `x002_recompute`), the attack animations to come (phase 4), the characters' class-special high bits 0x060F8280-0x060F83FF (3 B per unit id 0-0x7F). Static data: `x002_main` loads it from the disc builder's `_SPBK.BIN` (or clears it) at each start | from boot: field and battle (read by X003's helpers for X013, X033 / X031's weapon-skill level-up, X003's openings for the names, X002's recompute for kind 22) | the class-specials commit (16 Nov 2026; EXTENDED_SPECIALS.md 3.5): zero but for 1ST's stack marks in all clean S3 V25.1 states of the user's (battles and towns); no write in 40,000 frames of town and HQ play (write watch, random input) |
| 0x060F8400 - 0x060F863B | 572 B | Magic Range Display (OPT_MAGIC_RANGE_DISPLAY, `decomp/include/magic_range.h`): the spell-reach bitmap (0x060F8400, 528 B), a state word (0x060F8610), 8 masks (0x060F8614), 16 glow colours (0x060F861C) | battle; the state and masks (0x060F8610-0x060F861B) are also written zero in the field (x006_stream_init at a map's start, x006_request_refresh) and the masks read every frame by x006_map_colours (zero in the field states scanned: the user's English S3 states 11, 13, 22) | the Magic Range Display commit (16 Nov 2026) |
| 0x060F9000 - 0x060F95FF | 1,536 B | Extended monster list (OPT_WIDE_MONSTER_IDS): the resident look block | battle | 68b54d9 |
| 0x060F9600 - 0x060F9CC7 | 1,736 B | Extended monster list (OPT_WIDE_MONSTER_IDS): the name block | battle | f879668 |

Free: 0x060F7000-0x060F75FF, 0x060F863C-0x060F8FFF, 0x060F9CC8-0x060F9DA7 (the last only 224 B, below the matrix stack: keep a
margin).

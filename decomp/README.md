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
   Every run starts from the same memory, including sh2emu's store of writes to unmapped addresses (`sparse`):
   before that was restored too, writes through invalid grid pointers in one run changed what the next read,
   which looked like a C difference (26 Oct 2026). Captured calls are the realistic cases; the grid adds edges.
5. **Game test:** `emu/lockstep.py` plays states with both modules (`--auto` for AI-vs-AI battles): the sequence
   of game-logic states (records, game state, flags) must be identical. All-RAM equality isn't expected: the C
   takes different cycles, so interrupts land elsewhere and timing-driven presentation drifts by a frame.

## Status

| Module | Functions in C | Checked |
|---|---|---|
| X015 (S3 combat-scene helpers, 0x0609D800) | 13 of 25 (24 the disassembler finds + 0x0609F0D0): 0x0609D918, 0x0609E434, 0x0609E56C, 0x0609E8A4, 0x0609E8BC, 0x0609F0D0, 0x0609F1C0, 0x0609F384, 0x0609F610, 0x0609F6E8, 0x0609F898, 0x0609FB94, 0x0609FBE4 | funcdiff: 12 grid sets + 303 captured calls (battles 1, 3, 4, 5), all identical (0x0609E8A4, 0x0609F6E8, 0x0609F898 never called there: grid only); lockstep: 10 battle states (battles 1-5) x 4,000 frames AI vs AI, logic identical (26 Oct 2026) |

`hybrid.py` and `funcdiff.py --c` take every ORIG address as a function start: the disassembler misses functions
reached only through a register that don't begin with a prologue (X015 0x0609F0D0 inside 0x0609E980's range).

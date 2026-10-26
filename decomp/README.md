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
   Watch for what Ghidra hides: arguments passed on untouched in r4..r7, sign extension of byte loads, the
   order of memory writes and of calls that always happen.
3. **Hybrid build:** `python -I tools/decomp/hybrid.py ORIGINAL.BIN BASE decomp/s3/<module>.c OUT.BIN`. Each
   function is linked at its original address and must fit the original's slot (code + literal pool); the rest
   of the module stays the original bytes. `-Os` (shared epilogues, like the original's) fits more often; if a
   function doesn't fit, restructure the C (e.g. one call site instead of two).
4. **Function test:** `emu/capture.py` records real arguments of the replaced functions during play (tracing core,
   argument capture) with the state of each frame; `emu/funcdiff.py` runs original and C in sh2emu on a grid of
   arguments and on every captured call: result, memory writes and calls out must be identical. A deliberately
   wrong C function is caught (checked: `id > 58` for `id > 59`).
5. **Game test:** `emu/lockstep.py` plays states with both modules (`--auto` for AI-vs-AI battles): the sequence
   of game-logic states (records, game state, flags) must be identical. All-RAM equality isn't expected: the C
   takes different cycles, so interrupts land elsewhere and timing-driven presentation drifts by a frame.

## Status

| Module | Functions in C | Checked |
|---|---|---|
| X015 (S3 combat-scene helpers, 0x0609D800) | 6 of 24: 0x0609D918, 0x0609E434, 0x0609E56C, 0x0609E8A4, 0x0609F384, 0x0609FBE4 | funcdiff: 12 grid sets + 63 captured calls (battle 1), identical; lockstep: 4 battle states x 4,000 frames AI vs AI, logic identical on every frame (26 Oct 2026) |

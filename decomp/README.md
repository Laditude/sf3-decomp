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
   master-stack word points into stays the original ("saved inside, so left original: ...").

## Status

| Module | Functions in C | Checked |
|---|---|---|
| X015 (S3 combat-scene helpers, 0x0609D800) | **25 of 25, complete (27 Oct 2026)** (24 the disassembler finds + 0x0609F0D0): 0x0609D890, 0x0609D918, 0x0609D940, 0x0609DD44, 0x0609DF20, 0x0609E438, 0x0609E570, 0x0609E434, 0x0609E56C, 0x0609E8A4, 0x0609E8BC, 0x0609E980, 0x0609F0D0, 0x0609F1C0, 0x0609F214, 0x0609F384, 0x0609F3C0, 0x0609F610, 0x0609F6E8, 0x0609F748, 0x0609F898, 0x0609F8DC, 0x0609FA14, 0x0609FB94, 0x0609FBE4 | funcdiff: 12 grid sets + 303 captured calls (battles 1, 3, 4, 5), all identical (0x0609E8A4, 0x0609F6E8, 0x0609F898 never called there: grid only); lockstep: 10 battle states (battles 1-5) x 4,000 frames AI vs AI, logic identical (26 Oct 2026). 0x0609D890 (export 8, a developer test that never returns; nothing calls it): grid, its step-limit stops compared; 0x0609DD44 (export 1, opens a side's HUD) and 0x0609FB94: grid + 9 captured calls (battles 3 and 5), all 13 changed functions identical; lockstep 5 battle states x 4,000 frames, logic identical; 0x0609F748 (a side's three HUD icons): grid + 9 captured calls identical; lockstep 7 battle states (with the Defenda battle) x 4,000 frames, logic identical; 0x0609FA14 (a unit's status icons): 750 runs with random status bytes in unit 0x80's record (`funcdiff --random 0603133E-06031349,060B4400-060B440B`; a mutated icon id caught), lockstep 3 battles identical; 0x0609F214 (a side's name-window width): grid + 9 captured calls; 0x0609F8DC (the icons redrawn) and 0x0609E438 (export 10: side 0's HP gauge from its HP, the gauge task restarted; not called in the captured battles): grid + 240 / 200 runs with random status, HP and state bytes; with all 20 in C, every captured call identical and lockstep on 5 battle states (with the Defenda battle) x 4,000 frames, logic identical (26 Oct). 0x0609E570 (export 2, the HP gauges' per-frame task; void): 80 captured calls + 400 runs with random gauge state (`--random-words` on its word variables; a tick limit off by one caught) (27 Oct). 0x0609F3C0 (a side's window text): grid + 17 captured calls + 300 runs with random flags and HP values; 0x0609D940 (export 0, a combat scene's HUD state): 9 captured calls + 450 runs with random HP words; lockstep 3 battles identical with 22 in C (27 Oct). 0x0609DF20 (export 4, both sides' HP changed): 4 captured calls + 500 runs with random HP, shown values, hundreds and records (a mutation in the rising-hundreds branch caught; the first try wrote the HP bytes to the wrong address and never reached it); lockstep 5 battle states with 24 in C, logic identical (27 Oct). 0x0609E980 (the HP gauge's picture, 1,872 bytes; from Ghidra's draft checked against the disassembly): all six modes on a battle state (the mode is the fifth, stack, argument: `--args` takes a fifth value) + 480 runs with random gauge state, two mutations caught. With all 25 in C: every capture folder (14) and the grid identical, lockstep on 5 battle states (with the Defenda battle) x 4,000 frames, logic identical (27 Oct) |
| X013 (S3 battle results, 0x06080000) | **111 of about 146 (27 Oct 2026)**: the disassembler finds 125, the traces' call edges and the code no found function covers (scratch gaps.py) 21 more (0x060823C4 shares an uncovered range with two others: check every prologue in a gap). In C: the combat-script writers (0x06081508-0x060815C4), the snapshot (find, HP change), regeneration (HP / MP due, amount, the turn-end messages), side and team tests, element and weapon tables (exports 8, 9), barrier nibbles, the luck level and death roll, support (friendship) types, bands, levels (export 11), best partner, bonuses, pair values (export 6), partners (export 3), reach, pair rate, KO loss, Soulmate roll, the spell power formulas (export 2 and its five), effect codes (spells 0x06086978, specials 0x060869CC), status commands 51, 52, 58, 59, 64, status turn ticks, poison at the turn's end, a lost turn, a hit (0x06083934), the target down, stat and max HP/MP raises, the height modifiers, the HP-change messages, Cure, instant-death damage, a unit down, weapon-skill EXP and points for damage and healing, status commands 53, 54, 57, 60, move/luck raises, the other-spells handler, EXP for healing and spells and its jitter, level-up, cast and use messages, sure-hit, critical spell roll, the two empty functions (Titan's after-hit, an empty effect). 8 in the overflow area | funcdiff: the grid (plain S3 battle-1 state), 1,000+ captured calls from 5 battles of the owner's unified128 states (with the plain X013 written in; the captures watch the hidden entries too), 360-480 runs per function with random record, action, friendship and snapshot bytes from a mid-combat frame (`x013b_u128_110/f48.state`) and the plain state, 20 mutations caught (five only after targeted arguments, a character target or a random PRNG seed); 0x0608687C differs in 1 of 40 random runs where a random target count runs the hit list (0x06087EBA) over code and both versions crash differently; lockstep with all 111 in C: battles 44, 61, 110 x 4,000 frames AI vs AI, logic identical; battle 85 identical apart from timing (flag 0x246 cleared a frame later at frame 2672, the original's intermediate state merged with the next change). unified128.state96 hangs in both runs once the plain X013 replaces SF3X's (not usable). **Plain S3 (27 Oct)**: the owner's states on the plain translated image (`GS-9203_V1.001.state4`-`9`: battle 1, mid-combat and the poison message; `state15`: battle 3), 5,550 captured calls (71-88 functions a state), all 109 tested functions identical in every capture folder (and the unified128 ones again) once captured stack buffers were compared properly; lockstep on all 7 x 4,000 frames AI vs AI, logic identical (state6 with 0x060810B8 left original, saved inside it). The town states (`state11`-`14`: shop, church, special deal) called no X013 function in 4,000 frames |

Calls out are compared by the arguments the callee reads: `ARGS_READ` in funcdiff lists callees that read fewer than
four, each checked in its disassembly (the 1ST decompressor 0x06012FF8: r4, r5; text-handle free 0x060139F8: r4; task
add 0x06010C64: r4, r5; task remove 0x06010D14: r4; X002 getter 0x0602A084: r4; X003 exports 6: r4, 22 and 24: none;
1ST random 0x060137BC and sound command 0x060128E8: r4, debug print 0x060142E8: r4-r6; X002 exports 28: r4, r5, 39, 41
and 53: r4), so the C needn't reproduce what earlier calls left in the rest. A void function's r0 isn't compared
(its callers checked not to read it), in the verdict or in the difference funcdiff prints.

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

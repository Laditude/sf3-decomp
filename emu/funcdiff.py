"""Differential test of decompiled functions: the original module and a hybrid build (tools/decomp/hybrid.py) run in
sh2emu from the same save state with the same arguments; results, memory writes and calls out of the module must
agree.

    python -I emu/funcdiff.py STATE ORIGINAL.BIN HYBRID.BIN BASE [--only 0609F384,...] [--args "1,2;60,0;..."]
                              [--captures DIR] [--random START-END[,START-END...] [--random-runs 200]]

--stack-fill WORD: the 16 KB stack window below the test frame filled with that 16-bit word (hex) before every run,
for functions that read stack slots they never set (the C uses a fixed stand-in value; check it with that value).

--set ADDR=HEX[,ADDR=HEX...]: those bytes written in every grid and random run (before the random ones): values a
function needs to meet that random bytes rarely make (a list of special ids). Captured calls run as recorded, unless
--set-captured (29 Oct 2026: X005's VM prints 1ST's memory figures in debug mode, 0x06023AC2, from a buffer that call
leaves partly unwritten; --set 06023AC2=00 --set-captured turns that off); --stub-captured likewise for --stub (30 Oct
2026: the BIOS isn't mapped, so X032's backup-library set-up, BUP_Init at 0x0007D600, stops a run unless stubbed;
the states hold the library set up). --nargs ADDR=N[,...]: ARGS_READ entries
for this run (a scene's object callbacks, one register); --nargs-default N for every callee nothing names
(ARGS_READ, the C's CALLF declarations): X005's VM calls only object callbacks so (one register).

Stack arguments (13 Nov 2026): at a call out to a function whose argument count is known and above 4 (its C in
decomp/s3, a CALLF in --c, --nargs ADDR=N) the 5th..Nth words at r15 are compared as well (--no-stack-args: off);
unknown counts change nothing. --buf CALLEE=ARGn:LEN[,...]: the LEN bytes an argument (1-based; 5th on from the
stack) points to inside the caller's frame, compared at calls to CALLEE (a colour strip built on the stack).

--load ADDR=FILE[,...]: a file's bytes written at ADDR before every run (a disc file the stubbed loads would have
read: X026's FACE32C at 0x06090000; 28 Oct 2026).

--stub ADDR=V[/V...][,ADDR=...]: in the grid and random runs the function at ADDR doesn't run but answers V in r0,
with several values the next on each call and the last from then on, counted from the first again in every run: a
menu or a question answered in turn, so that an interactive function gets through a path a fixed answer would loop
on (X007's player turn: the command menu, then the item menu; 28 Oct 2026). Its calls are compared as the stubbed
waits' are.

--per-frame ADDR=HEX[/HEX...][,...]: at each call of 1ST's frame wait (stubbed) the next value is written at ADDR,
the last from then on: the pad (0x060214AC held, 0x060214AE pressed, 0x060214B0) changing from frame to frame for a
function that reads it in a loop (X007's free-look map: the next unit, a pick, then cancel). --steps N: the first
run's step limit (default 2,000,000; a disagreement at the limit is run again with ten times it, 20M at least, and
when both still stop there, 5% further). --quick: no second runs when both versions stopped at the limit (one that
returned is still run again, as the other may only be slower), and grid runs where both stopped and disagree are listed under the function's line ("apart at the step limit") instead of
counted as differences: for passes over many copies of functions tested before (the scene files' library copies,
where junk grid pointers loop until the limit; a full pass took about 45 minutes a file with the second runs, 2 Nov
2026).
A function's grid and captured runs whose original didn't return (the step limit, a fault) are counted under its
line ("original ended without returning"): such a run is compared only as far as both versions got, so a grid
meant to test a path should end (28 Oct 2026: several of X007's stopped at their first object create).

--random RANGES: per argument set, --random-runs more runs with random bytes (BYTE_VALUES' boundaries or any byte)
written into the address ranges (hex, inclusive) first, the same for both versions; --random-words RANGES writes
32-bit values from WORD_VALUES (small counts, percentages, -1) into word variables: for functions that read state the
states rarely hold (X015 0x0609FA14: a unit's status bytes, record +0x9E..+0xA9).

--captures DIR (emu/capture.py): every captured call of a replaced function is replayed with its real arguments on
the state from the start of its frame (STATE is then only the fallback), after the grid. Skipped: calls where another
module had the function's address. A function --c declares with more than four parameters gets the rest from the
capture's stack words (captures since 29 Oct 2026); in older captures (r4-r7 only) its calls are skipped.

Functions tested: those whose bytes differ between ORIGINAL and HYBRID (the hybrid's replaced slots; function
starts from tools/sh2/disasm.py). Argument sets: --args (';'-separated, comma-separated values for r4..r7 and,
from the fifth, the stack arguments) or a default grid of small numbers, unit ids and pointers into RAM. Per run: the state's memory is restored,
the module written at BASE, the function called; recorded are r0, the bytes written outside the stack (work RAM
and cartridge compared as the final memory, since store order is the compiler's choice; anything else, i.e.
hardware, in order), and every call that leaves the module, tail jumps included (target and r4..r7 on arrival; values pointing into the stack count as equal, since the C
may use a different frame size). A fault or a step-limit stop is an outcome too: both
versions must end the same way (two step-limit stops agree when their writes do and one's calls begin the other's). Waits, CD and sound (emu/harness.py COMMON_STUBS) return at once, except the function under test itself
(1ST's own).
"""
import os, sys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'sh2'))
from beetle import load
from disasm import Module
from harness import COMMON_STUBS
from sh2emu import StopEmu

M32 = 0xFFFFFFFF
MASTER_STACK = (0x060FE000, 0x060FFC00)  # the master CPU's frames in play (ENGINE_NOTES "Stacks"), below 1ST's GBR area
# SHC's fixed arithmetic shifts of r4 (1ST 0x06020DC0-0x06020E0F, ___ashiftrt_r4_N): register-only, so a call to one
# isn't recorded; the original calls them where GCC shifts in line or the other way round (X014 0x06092D48's >> 10,
# 28 Oct 2026). Their results still show in what follows
PURE_SHIFTS = (0x06020DC0, 0x06020E10)
FOLD_STACK_WRITES = [True]                # --raw-writes turns it off: a word that only looks like a stack address (packed bytes)
PURE_EXTRA = set()                        # --pure: entries of other register-only callees (the C may shift in line)
RAM = [(0x06000000, 0x06100000), (0x00200000, 0x00300000), (0x02400000, 0x02800000),   # work RAM H/L, cartridge,
       (0x00000000, 0x00100000)]          # and the BIOS ROM range (not writable; reached through invalid pointers)
IO_MAX = 1_000_000                        # hardware writes recorded per run (in order, compared as prefixes)
DEFAULT_ARGS = [(0, 0, 0, 0), (1, 1, 1, 1), (2, 0, 1, 0), (59, 1, 0, 0), (60, 0, 2, 0), (0x80, 1, 2, 3), (0x85, 3, 0, 1),
                (0x060B4400, 0, 0, 0), (0x060B4400, 1, 0x40, 2), (0x06030C50, 2, 1, 0), (7, 0x060B4400, 0, 0),
                (0xFFFFFFFF, 0, 0, 0)]
# callees that read fewer than four register arguments: only those are compared (the rest is whatever the caller's
# earlier calls left there, which the C needn't reproduce)
# --random: bytes from these (boundaries a counter or a percentage meets) or any byte; --random-words: 32-bit values
BYTE_VALUES = (0, 0, 1, 2, 3, 14, 15, 16, 99, 100, 0x7F, 0x80, 0xFF)
WORD_VALUES = (-2, -1, 0, 0, 1, 1, 2, 3, 4, 5, 15, 16, 50, 98, 99, 100, 101, 150, 255, 256, 599, 600, 999)
ARGS_READ = {0x0602A084: 1,     # X002 unit-record getter (export stub -> 0x0602A3F8): r4 only
             0x0600E59C: 2,     # 1ST system byte set: mov.b r5,@(r0,r4) (scene files, 2 Nov 2026)
             0x0600E590: 1,     # 1ST: r4 to a byte at 0x060FFDAD (scene files, 2 Nov 2026)
             0x0600CD5C: 1,     # 1ST: r4 to GBR+224 (scene files, 2 Nov 2026)
             0x0600DEC0: 1,     # 1ST: GBR+224's word | r4, less r4's high half: r4 (scene files' slot 16 and set-ups,
                                # 3 Nov 2026)
             0x0600E06C: 1,     # 1ST: r4 << 2 into GBR+250's bits 2-3: r4 (X1BTL324's and X1SINKO's own set-up
                                # calls it with leftovers in r5-r7, 3 Nov 2026)
             0x0600A234: 2,     # 1ST: r4 to GBR+304, r5 to GBR+308 (X1EPILOG's set-up: leftovers in r6, r7)
             0x06012FF8: 2,     # 1ST decompressor (source, destination); reads neither r6 nor r7 (disassembly)
             0x060139F8: 1,     # 1ST text-handle free: r4 only (its helper 0x060139A8 too; the error path's debug
                                # print gets r5/r6 set)
             0x06010C64: 2,     # 1ST task add (function, priority): sets r6/r7 before use
             0x06010D14: 1,     # 1ST task remove (function): sets r5-r7 before use
             0x06036848: 1,     # X003 export 6 -> 0x060373C8 (a window's text freed): r4; its helpers 0x06037608
                                # (r4, r5 set by it) and 0x06037550 (r4)
             0x06036920: 0,     # X003 export 24 -> 0x060388FC (text style reset): reads no register
             0x06036908: 0,     # X003 export 22 -> 0x060397D4 (message parameters cleared): sets r6/r7, reads none
             0x060137BC: 1,     # 1ST random(n): r4 (its divide gets r4/r5 set)
             0x060128E8: 1,     # 1ST sound command (id): r4
             0x060142E8: 3,     # 1ST debug print (text, x, y): r4-r6
             0x0601431C: 3,     # 1ST debug prints of a value (value, x, y; 0x06014354 signed decimal): r4-r6
             0x06014354: 3,
             0x0602A090: 1,     # X002 export 12 -> 0x0602A4BC (an event flag set?): r4
             0x0602A150: 2,     # X002 export 28 -> 0x0602B074 (a pair's friendship points): r4, r5 (its helpers
                                # 0x0602B0FC and 0x0602A630 too)
             0x0602A1D4: 1,     # X002 export 39 -> 0x0602C3C0 (a spell's row): r4
             0x0602A1EC: 1,     # X002 export 41 -> 0x0602BC48 (an item's row): r4
             0x0602A27C: 1,     # X002 export 53 -> 0x0602C008 (the weapon-skill entry): r4 (record getter, export 41)
             0x0602A300: 1,     # X002 export 64 -> 0x0602B79C (the weapon's slot): r4 (getter, item row export 41)
             0x0602A228: 2,     # X002 export 46 -> 0x0602BF18: r4, r5 (sets r6, r7 before use)
             0x0602A234: 2,     # X002 export 47 -> 0x0602BF84 (a carried item marked broken): r4, r5
             0x060883FC: 1,     # X014 export 85 -> 0x06098F98 (an effect code's slot is 38): r4 (0x06098F28 too)
             0x0602A15C: 3,     # X002 export 29 -> 0x0602B0F0 (a pair's points changed): r4-r6
             0x06036914: 2,     # X003 export 23 -> 0x060397F8 (a message parameter): r4, r5 (sets r6, r7)
             0x0602A0F0: 2,     # X002 export 20 -> 0x0602A9AC (the force's ids): r4, r5
             0x06074388: 3,     # X012 export 11 -> 0x06074388 (terrain at x, z): r4-r6
             0x060731D4: 2,     # X012 export 56 -> 0x060731D4 (the unit on a cell): r4, r5 (X022's export 56,
                                # camera_rotate, reads four: decomp_nargs takes the larger)
             0x06072984: 2,     # X012 export 21 -> 0x06072984 (can a reach b): r4, r5 (sets r6, r7 before use)
             0x060883C0: 1,     # X014 export 80 -> 0x06098E3C (a target's miss message kind): r4 (its helper 0x06098AC8
                                # too)
             0x06020E14: 2,     # 1ST signed divide r4 / r5
             0x0601293C: 0,     # 1ST sound pump: saves r8-r13, reads no argument register
             0x060146C4: 0,     # 1ST debug text window: sets r4-r7 before use
             0x06020C6C: 2,     # 1ST shift left r4 << r5 (a jump table by r5 into shifts of r0 = r4)
             0x06020D3C: 2,     # 1ST shift right r4 >> r5, the same way
             0x0601706C: 2,     # 1ST n words cleared (address, n)
             0x0605450C: 1,     # the map module's export 1 (X007 0x0605B9F4, X008 0x06056360: a unit's map object): r4
             0x0602A1B0: 1,     # X002 export 36 -> 0x0602AB00 (stats recomputed): r4
             0x0602A2C4: 2,     # X002 exports 59-61 -> 0x0602C584 / C5CC / C614 (base attack, defence, agility
             0x0602A2D0: 2,     # + n): r4, r5
             0x0602A2DC: 2,
             0x0602A2B8: 2,     # X002 export 58 -> 0x0602C53C (max MP + n): r4, r5
             0x0602A288: 2,     # X002 export 54 -> 0x0602C060 (weapon-skill points + n): r4, r5
             0x0602A2E8: 2,     # X002 exports 62, 63 -> 0x0602C65C / C6A4 (base move, luck + n): r4, r5
             0x0602A2F4: 2,
             0x0605E1C8: 2,     # a battle scene file's land-effect export (slot 38 of 0x0605E000; S3 battle 1:
                                # 0x06062314): unit r4, terrain r5
             0x0605E204: 2,     # battle scene hook 43 (a monster's alternate slot): r4, r5 at most in every S3
                                # X1BTL3xx (most return -1 and read none; 328 reads both)
             0x0605E210: 1,     # battle scene hook 44 (a unit id remapped): r4 in every S3 X1BTL3xx (324 and 327
                                # look the id up through X002 export 11, r4 too)
             0x0605E1EC: 3,     # battle scene hook 41 (a side's unit list: out, side, front): r4-r6 at most in every
                                # S3 X1BTL3xx (most read none; 310 and 313 test flags first)
             0x0605E1A4: 3,     # battle scene hook 35 (around a move range: unit, attr, phase): 24 S3 scenes read none;
                                # the others call helpers with r4-r6 set (302 and 320 read by hand: r4-r6 only)
             0x0605E1BC: 2,     # battle scene hook 37 (a unit's terrain costs: unit, table): the helper compiled into
                                # each S3 battle reads r4, r5 and calls X002 export 11 (301, 309 read by hand)
             0x0605E1E0: 2,     # battle scene hook 40 (a score bonus: attacker, victim): the same code in every S3
                                # X1BTL3xx, reads r4, r5 and calls X002 export 11
             0x0605E1D4: 2,     # battle scene hook 39 (a tied target's rank: unit, target): the same code in every
                                # S3 X1BTL3xx, r4 and r5
             0x0605E174: 3,     # battle scene hook 31 (the round hook: list, cost, attr): 27 S3 scenes read none,
                                # the others r4 at most before their calls (315, 318, 328, 330, 331, 337 read by hand)
             0x0602A1C8: 0,     # X002 export 38 -> 0x0602B788 (the leader, game state +0x100): reads no register
             0x0602A0FC: 1,     # X002 export 21 -> 0x0602A630 (a flag byte's nibble): r4
             0x0602A12C: 1,     # X002 export 25 -> 0x0602A784 (a character into the reserve): r4 (it sets r4, r5
                                # for 0x0602A630 and 0x0602A678)
             0x0602A1BC: 1,     # X002 export 37 -> 0x0602B044 (a unit's class tier): r4
             0x0602A204: 2,     # X002 export 43 -> 0x0602BD6C (an item into the first free slot): r4, r5
             0x0603C990: 1,     # X005 export 12 -> 0x0603D904 (obj_free): r4
             0x0603C948: 2,     # X005 export 6 -> 0x0603DC4C (obj_set_anim): r4, then r5 passed on to 0x0603D5BC
             0x0603C954: 2,     # X005 export 7 -> 0x0603DC74 (obj_set_sprite): r4, r5
             0x0603C96C: 1,     # X005 export 9 -> 0x0603D258 (sprite_register_sheet): r4
             0x0603CAD4: 1,     # X005 export 39 -> 0x060413FC (a monster's sprite row, a pairs table): r4
             0x0600E820: 0,     # 1ST rand16: no register (its seed is in the GBR area)
             0x06013C38: 0,     # 1ST sprite-handle allocator: no register (its helper 0x06013BEC gets r4 set)
             0x06020DDE: 1,     # 1ST libgcc r4 >> 21 (arithmetic): r4 in and out
             0x06015676: 0,     # 1ST matrix push (identity): no register (r4 set to 0 before its test)
             0x06015650: 0,     # 1ST matrix pop: no register
             0x06015620: 0,     # 1ST matrix push (a copy): no register (r1-r5, r7 set)
             0x060055BC: 3,     # 1ST matrix translate (x, y, z)
             0x060156F0: 3,     # 1ST matrix scale (x, y, z)
             0x06009B54: 1,     # 1ST matrix rotations (an angle; 0x06009BC8 makes its sine and cosine): r4
             0x06009ADC: 1,
             0x06009A64: 1,
             0x06015740: 1,     # 1ST polygon list drawn: r4 (r5-r7 set from GBR)
             0x0600A6B8: 1,     # 1ST square root: r4
             0x0600A6F0: 2,     # 1ST angle of (dz, dx): r4, r5
             0x0600A6AC: 2,     # 1ST 16.16 multiply: r4, r5
             0x06005804: 1,     # 1ST sine (SGL slSin): r4
             0x060057E0: 1,     # 1ST sine table lookup: r4
             0x060137BC: 1,     # 1ST 0x060137BC (n): r4
             0x060152A0: 3,     # 1ST 0x060152A0 (34, list, 0): r4-r6 (r7 set before its inner call)
             0x06011560: 0,     # 1ST 0x06011560: an empty function (rts)
             0x06011F7C: 0,     # 1ST load-queue flush: no register (r6, r7 set)
             0x06014090: 0,     # 1ST fade wait: no register (r4 set for its frame waits)
             0x0601423C: 2,     # 1ST fade to black (0x060140D0 (r4, r5, its own r6)): r4, r5
             0x06014284: 2,     # 1ST fade to white: the same
             0x060128C8: 0,     # 1ST 0x060128C8 (a word copied): no register
             0x0605E0B4: 1,     # battle file slot 15 (may a unit stop here): X007 passes the unit only
             0x0605E030: 1,     # battle file slots 4-11, 17 and 18, called by X007's main loop with r4 only; the
             0x0605E03C: 1,     # battle files' slots set r5-r7 before their own calls (scratch hookregs.py, hkdis.py
             0x0605E048: 1,     # on battles 19, 24, 89, 301, 303, 307, 330)
             0x0605E054: 1,
             0x0605E060: 1,
             0x0605E06C: 1,
             0x0605E078: 1,
             0x0605E084: 1,
             0x0605E0CC: 1,
             0x0605E0D8: 1,
             0x0605E0A8: 1,     # slot 14 (X007's map menu, entry 1): the same (hkdis.py on battles 303, 330)
             0x0608806C: 2,     # the overlay's export 9: X014's (0x06098410) reads r4, r5; X032's (0x0608A340, the
                                # map menu's quit screen, file 0x1DE) none
             0x0608839C: 2,     # X014 export 77 -> 0x060904AC (map key, terrain): r4, r5 (X007 also sets r6)
             0x0608836C: 1,     # X014 export 73 -> 0x06098AC8 (unit): r4
             0x06088378: 1,     # X014 export 74 -> 0x06098CC4 (model id): r4
             0x060881C8: 2,     # X014 export 38 -> 0x0608F48C (two stage files queued): r4, r5
             0x06088000: 1,     # X014 export 0 -> 0x06094854 (model id): r4
             0x0602A30C: 1,     # X002 export 65 -> 0x0602B7FC (force_restore(which)): r4
             0x06010BA8: 0,     # 1ST frame callbacks cleared: no register (sets r4-r7 itself)
             0x0602A3CC: 1,     # X002 export 81 -> 0x0602A958 (out): r4
             0x060680F0: 1,     # X011 export 20 -> 0x06069EDC: r4 (exts.b)
             0x060680E4: 2,     # X011 export 19 -> 0x06069B60: r4, r5 (r7 set from the record)
             0x060680FC: 0,     # X011 export 21 -> 0x060699E8 (the battle map's menu): no register (sets r4, r5)
             0x06036878: 0,     # X003 export 10 -> 0x0603757C (a free sprite command): no register
             0x06036830: 1,     # X003 export 4 -> 0x06037324 (a window closed with its sound): r4 (its callees
                                # 0x06037348, 0x06037608, 0x0603A970 get r4, r5 set and read no r6, r7)
             0x06036884: 3,     # X003 export 11 -> 0x0603752C (a command linked into a list): r4-r6
             0x0603695C: 1,     # X003 export 29 -> 0x06039D0C (a message's width): r4 (0x060392F0 sets r7; the
                                # layout 0x060398B4 sets r5 before each call of 0x06039C94, its other callees r4)
             0x06036998: 1,     # X003 export 34 -> 0x0603A958 (a window's arrows cleared: 8 words at r4): r4
             0x0603692C: 1,     # X003 export 25 -> 0x0603893C (the text colour, 0x0603C614 = r4): r4
             0x06036950: 1,     # X003 export 28 -> 0x06038960 (0x0603C608 = r4): r4
             0x06080048: 3,     # X013 export 6 -> 0x06086524 (friendship, supports into r6): r4, r5 to 0x06085EC0,
                                # r6 kept, r7 set at 0x06086540
             0x06016E04: 3,     # 1ST's DMA copy (destination, source, bytes): r4-r6 (r7 set at 0x06016E3A)
             0x0601700C: 3,     # 1ST's VDP copy queue (source, destination, bytes): r4-r6 (r7 set at 0x06017012)
             0x0602A138: 1,     # X002 export 26 -> 0x0602A7B4 -> 0x0602A840 (party_resize(n)): r4 (r5 set to r15)
             0x06036800: 1,     # X003 export 0 -> 0x06036A70: r4 (kept in r9; r4, r5 set for its callees)
             0x06074358: 0,     # X022 export 104 -> 0x06074358 (portraits_close_all): no register (r4 set for
                                # 1ST's task remove)
             0x06072CA8: 0,     # X022 export 97 -> 0x06072CA8 (portraits_reset): no register (r4-r7 set first)
             0x0602A120: 1,     # X002 export 24 -> 0x0602A730 (reserve_leave(id)): r4
             0x0602A21C: 2,     # X002 export 45 -> 0x0602BE80 (equip(unit, slot)): r4, r5
             0x0602A318: 1,     # X002 export 66 -> 0x0602BE40 (equip_slot(item)): r4
             0x0602A36C: 1,     # X002 export 73 -> 0x0602C2F8 (depot_add(item)): r4
             0x0602A378: 2,     # X002 export 74 -> 0x0602C32C (depot_count(item, mode)): r4, r5
             0x0602A384: 1,     # X002 export 75 -> 0x0602C38C (depot_take(item)): r4
             0x060680A8: 2,     # X021 export 14 -> 0x060699A8 (question(mode, pos)): r4, r5
             0x060680C0: 3,     # X021 export 16 -> 0x060680E4 (icon_menu(m, sel, cb)): r4-r6
             0x060680CC: 1,     # X021 export 17 -> 0x06068B00 (menu_open(m)): r4
             0x060369D4: 0,     # X003 export 39 -> 0x06037698 (the message windows closed): no register
             0x0605A5D8: 0,     # X008 export 11 -> 0x0605A5D8 (icons_load): no register (r4, r5 set first)
             0x0605A5A8: 0,     # X008 export 12 -> 0x0605A5A8 (icons_free): no register
             0x0605A454: 2,     # X008 export 18 -> 0x0605A454 (char_count_item(id, item)): r4, r5
             0x06088048: 0,     # X017 export 6 -> 0x0608D5C8 (the portrait table cleared): no register
             0x0609D800: 2,     # X015 (the combat HUD, decomp/s3/x015.c) exports as X014 calls them: 0 scene_start(u0,
             0x0609D80C: 1,     # u1), 1 open_side(side), 3 close_side(side), 4 hp_update(void), 5 state_is_1(void),
             0x0609D824: 1,     # 6 reset_state(void), 10 gauge_start(void)
             0x0609D830: 0,
             0x0609D83C: 0,
             0x0609D848: 0,
             0x0609D878: 0,
             0x06048D18: 0,     # the spell effect section's clean-up (X014 0x0608B128; code loaded from file 0xBF):
             0x06048D00: 0,     # and its entry (0x0608B108): called with no arguments, X014 leaves r6/r7 as they were
             0x0603683C: 1,     # X003 export 5 -> 0x06037348 (a window closed): r4 (its helpers r4, r5 set)
             0x06005544: 2,     # 1ST: a sprite command queued at a depth: r4, r5 (its helper 0x06016F6C sets r7)
             0x06016ED4: 3,     # 1ST DMA copy (destination, source, bytes): r4-r6
             0x0600CA84: 2,     # 1ST point to screen (point, out): r4, r5 (sets r6, r7 itself)
             0x0600C9F4: 2,     # 1ST point to screen, another (point, out): r4, r5 (the same)
             0x0600C7F0: 1,     # 1ST matrix multiplied by a 3 x 4 (its address): r4 (r5-r7 set)
             0x0600D198: 1,     # 1ST matrix's translation stored (out): r4
             0x06013224: 2,     # 1ST point through the matrix (point, out): r4, r5
             0x06013374: 2,     # 1ST polygon list drawn lit (list, light): r4, r5
             0x060142CC: 3,     # 1ST matrix translate, another (x, y, z)
             0x06013C7C: 2,     # 1ST text cell (x, y): r4, r5
             0x0600D2B4: 2,     # 1ST eight hex digits into text cells (value, cell): r4, r5 (sets r7)
             0x06013424: 1,     # 1ST the light's colour table (table): r4
             0x06011AA8: 1,     # 1ST a file opened (id) -> 0x06019BE8: r4 (its callees' arguments set)
             0x06005530: 2,     # 1ST (b << 16) / a by the divider: r4, r5
             0x0600E8B0: 1,     # 1ST a number as BCD digits: r4 (sets r6)
             0x0600CC60: 1,     # 1ST a 3 x 4 matrix loaded (its address): r4 (sets r7)
             0x06013BEC: 1,     # 1ST a sprite slot's VDP1 address: r4
             0x0601417C: 3,     # 1ST a colour offset set (id, frames, rgb) -> 0x060140D0: r4-r6 (sets r7)
             0x060170A4: 1,     # 1ST tangent (SGL slTan): r4 (sine, cosine, divide)
             0x06013814: 1,     # 1ST a group's texture handles freed (-1 all): r4 (sets r5-r7; 0x060139F8 r4)
             0x06020F08: 3,     # 1ST memcpy (destination, source, bytes): r4-r6 (sets r7)
             0x06009D0C: 2,     # 1ST a byte of the GBR area set (0x060FFDB8 + r4 = r5): r4, r5
             0x0601568A: 1,     # 1ST identity matrix (SGL slUnitMatrix: r4, 0 the current matrix): r4
             0x06014720: 0,     # 1ST SCU DSP programs loaded (blocks marked 0x19670704 at 0x060FA000-0x060FF5FF): none
             0x060171C4: 2,     # 1ST a sprite command queued (r4 its 30 bytes, r5 the depth): r4, r5 (sets r6/r7)
             0x06009BF8: 3,     # 1ST the matrix turned to look from point r4 at point r5, r6 about z: r4-r6 (sets r7)
             0x0600CC7C: 1,     # 1ST the projection's distance (r4; GBR +104 and 0x060FFE54): r4
             0x060130F0: 2,     # 1ST a decompressor (source, destination; r6, r7 set before use): r4, r5
             0x0600C91C: 2,     # 1ST a point and radius on screen (r6, r7 pushed and restored): r4, r5
             0x0602A324: 1,     # X002 export 67 -> 0x0602B918 (portrait(unit)): r4
             0x060680B4: 3,     # X021 / X011 export 15 (an icon composed: a, b, mode): r4-r6
             0x060714D8: 1,     # X022 export 28's code (actor_get: X008 export 1 of r4): r4. By its code, not its
                                # slot 0x06070150, which is X012's 6-argument path search where X012 is loaded
             0x06070CC8: 1,     # X022 export 16's code (portrait_preload: X002 export 67 of r4): r4
             0x06070E54: 2,     # X022 export 18's code (say, portrait left open: who, flags): r4, r5
             0x0607101C: 2,     # X022 export 19's code (say: export 18 with r4-r7 as they come): r4, r5
             0x060717F0: 2,     # X022 export 43's code (two actors face each other): r4, r5
             0x06071828: 2,     # X022 export 44's code (an actor turned to an angle): r4, r5
             0x06075A7C: 1,     # X012 export 57 -> 0x06075A7C (a boss): r4
             0x06043D48: 1,     # X006 export 6 -> 0x060463B8: r4
             0x06070E3C: 1,     # X012 export 1 -> 0x06070E3C (range_clear(range)): r4
             0x06074BF8: 0,     # X012 export 8 -> 0x06074BF8 (battle_deploy(void)): no register
             0x0602A1F8: 2,     # X002 export 42 -> 0x0602BC84 (can_equip(id, kind)): r4, r5
             0x06020DFC: 1,     # 1ST libgcc r4 >> 8 (arithmetic): r4 in and out
             0x0603C93C: 2,     # X005 export 5 -> 0x0603DBD4 (set_script(obj, script)): r4, r5
             0x0603CA08: 1,     # X005 export 22 -> 0x0603DCC0 (export 5 with the script 0x060415A8): r4
             0x06080024: 2,     # X013 export 3 -> 0x0608648C (support_partners(unit, out)): r4, r5
             0x0603C984: 0,     # X005 export 11 -> 0x0603D8E0 (obj_alloc: a free slot of 80): no register
             0x0603CA38: 0,     # X005 export 26 -> 0x0603FB04: no register (r7 set; game state and pad read)
             0x0600A6E4: 1,     # 1ST square root << 8: r4
             0x0602A3E4: 1,     # X002 export 83 -> 0x0602BB1C (scenario(s)): r4
             0x0603C90C: 1,     # X005 export 1 -> 0x0603D158 (a code's sheet, by its table 0x06042AF0): r4
             0x06075ECC: 1,     # X012 export 34 -> 0x06075ECC (slot_flags(unit)): r4
             0x0602A00C: 1,     # X002 export 1 -> 0x0602CE78 (scene_files(mode)): r4
             0x0602A024: 0,     # X002 export 3 -> 0x0602D120 (scene_music()): no register
             0x0602A030: 0,     # X002 export 4 -> 0x0602D02C (prefetch_map()): no register
             0x0602A03C: 0,     # X002 export 5 -> 0x0602CDC0 (front_row()): no register
             0x060882E8: 1,     # the 0x06088000 overlay's export 62 when it is X014 (-> 0x0609050C, 0x06090468): r4
             0x060882F4: 1,     # X014 export 63 -> 0x06090524: r4 (r5-r7 set before its call)
             0x06088300: 0,     # X014 export 64 -> 0x06090550: no register
             0x0602A09C: 1,     # X002 exports 13, 14 -> 0x0602A4FC / 0x0602A530 (a flag set / cleared): r4
             0x0602A0A8: 1,
             # read off their code (4 Nov 2026): scene fixers had passed the original's r5-r7 leftovers to these
             0x0600CB1C: 1,     # 1ST: r4's top bit rotated into GBR +408 (scene.h s1st_CB1C): r4
             0x0600E580: 1,     # 1ST: r4 or'ed into GBR +428 under a mask (s1st_E580): r4
             0x060C0140: 2,     # X039 export 0 (0x060C0100, a voice clip: file, clip): r4, r5 (r6 set before use)
             # the S1/S2 port's cart hooks, read off their code in the unified image (11 Nov 2026: S1 X1BTL114 and
             # X1BTL119 cutscenes, newly stubbed through, compared their r7 leftovers; fixers had given them --nargs)
             0x02718428: 2,     # r4 to the map export 1 (0x0605450C), r5 kept in r8: an actor's +0x58 record set
             0x027180E0: 2,     # r4 to X002's unit getter (0x0602A084) and on, r5 kept in r11; r6, r7 set before use
             # 1ST's stubbed functions (harness.py COMMON_STUBS), recorded since 28 Oct 2026
             0x060111C0: 1,     # frames waited: r4 (kept at @(4,r15))
             0x060120D8: 0,     # the load queue waited for: no register
             0x060124F4: 2,     # a file loaded (id, address): r4, r5 to 0x060124BC, which sets r6, r7
             0x060124BC: 2,     # a file queued (id, address): r4, r5
             0x060124DC: 4,     # part of a file (id, address, offset, size): passed to 0x06012238
             0x06012238: 4,     # part of a file queued: r4-r7 (and two stack words, not compared)
             0x06012510: 4}     # part of a file loaded: r4-r7 to 0x060124DC


# ARGS_READ entries for exports of modules that share a base (X007/X008 0x06054500, X012/X022 0x06070000) are keyed
# by the export's code, not its slot: nargs() follows the slot to whichever module is loaded (2 Nov 2026: the slot keys
# gave a field scene's x022_cutscene_start(script) X012 export 8's count, 0, so its argument went unchecked)


def decomp_nargs(full=False):
    """{address: parameter count} of every engine function the decomp has in C (decomp/s3/*.c ORIG definitions):
    a call to one (or through an export slot to one) is compared by that many registers when ARGS_READ has no entry
    (2 Nov 2026: scene files call X002's cutscene begin/end and 1ST's fades with leftovers in r4-r7, which no version
    reads). Modules sharing a base (X012/X022, X007/X008, ...) can give one address two counts: the larger is taken."""
    import re
    out, seen = {}, {}
    d = os.path.join(HERE, '..', 'decomp', 's3')
    for fn in sorted(os.listdir(d)) if os.path.isdir(d) else []:
        if not fn.endswith('.c'): continue
        src = open(os.path.join(d, fn), encoding='utf-8').read()
        for m in re.finditer(r'^ORIG\((0x[0-9A-Fa-f]+)\)[^(;{]*\(', src, re.M):
            depth, k, commas = 1, m.end(), 0
            while depth and k < len(src):
                ch = src[k]; k += 1
                depth += (ch == '(') - (ch == ')')
                commas += ch == ',' and depth == 1
            body = src[m.end():k - 1].strip()
            n = 0 if body in ('', 'void') else commas + 1
            a = int(m.group(1), 16)
            seen.setdefault(a, set()).add(n)
            out[a] = max(out.get(a, 0), min(4, n))
    if full:
        # the true counts, for the stack words; an address two modules define with other counts (the overlays share
        # addresses) has no known count above four: nothing past r7 is compared there
        for a, ns in seen.items():
            if len(ns) == 1: out[a] = max(ns)
    return out


LIST_OPTS = ('--stub', '--nargs', '--set', '--load', '--per-frame', '--random', '--random-words', '--buf')


def merge_lists(argv):
    """the comma-list options given more than once joined into one (6 Nov 2026: a directive's second --stub replaced
    the first, so a fixer's grid ran to the step limit): --stub A=0 --stub B=0 -> --stub A=0,B=0"""
    out, at, i = [], {}, 0
    while i < len(argv):
        x = argv[i]
        name, val = (x.split('=', 1) if x.startswith('--') and '=' in x and x.split('=', 1)[0] in LIST_OPTS
                     else (x, None))
        if name in LIST_OPTS:
            if val is None:
                if i + 1 >= len(argv): out.append(x); break
                val = argv[i + 1]; i += 1
            if name in at:
                k = at[name]; out[k] = out[k] + ',' + val if out[k] else val
            else:
                out += [name, val]; at[name] = len(out) - 1
        else:
            out.append(x)
        i += 1
    return out


def const_rows(code, start, limit=6, have=()):
    """--const-grid: grid rows from the values the function's code compares with (6 Nov 2026: planted faults in S3
    X1BTL304 went unseen in branches the grid never takes, `param == 0x8E` and `(u16)(param - 0x81) < 2`, as no row
    holds 0x8E or 0x83). Collected in code order: cmp/eq #imm; tst #imm; a constant loaded into a register (mov #imm,
    mov.w/mov.l from the literal pool, not an address) that a register compare then uses; and add #-imm, a base taken
    off before a compare. Each value with its neighbours (c-1, c, c+1; a base: base, +1, +2), at most `limit`, those
    in the grid already left out; a row is the value in all four registers."""
    rd16 = lambda o: int.from_bytes(code[o:o + 2], 'big') if 0 <= o and o + 2 <= len(code) else None
    rd32 = lambda o: int.from_bytes(code[o:o + 4], 'big') if 0 <= o and o + 4 <= len(code) else None
    sx8 = lambda v: v - 0x100 if v & 0x80 else v
    sx16 = lambda v: v - 0x10000 if v & 0x8000 else v
    regs, vals = {}, []
    def add(vs):
        for v in vs:
            v &= 0xFFFFFFFF
            if v not in vals and v not in have: vals.append(v)
    for o in range(0, len(code) - 1, 2):
        w = rd16(o); n, m = w >> 8 & 15, w >> 4 & 15
        if w >> 8 == 0x88 or w >> 8 == 0xC8:                         # cmp/eq #imm,r0; tst #imm,r0
            c = sx8(w & 0xFF) if w >> 8 == 0x88 else w & 0xFF
            add([c, c - 1, c + 1] if w >> 8 == 0x88 else [c])
        elif w >> 12 == 0xE: regs[n] = sx8(w & 0xFF)                 # mov #imm,Rn
        elif w >> 12 == 0x9:                                         # mov.w @(disp,pc),Rn
            v = rd16(o + 4 + (w & 0xFF) * 2)
            if v is not None: regs[n] = sx16(v)
        elif w >> 12 == 0xD:                                         # mov.l @(disp,pc),Rn: a number, not an address
            v = rd32(((start + o + 4) & ~3) - start + (w & 0xFF) * 4)
            if v is not None and (v < 0x10000 or v >= 0xFFFF0000): regs[n] = sx16(v & 0xFFFF) if v >= 0xFFFF0000 else v
            else: regs.pop(n, None)
        elif w >> 12 == 0x7 and w & 0x80:                            # add #-imm,Rn: a base taken off
            b = -sx8(w & 0xFF); add([b, b + 1, b + 2])
        elif w >> 12 == 0x3 and w & 15 in (0xC, 0x8) and m in regs:  # add Rm,Rn with Rm = -c; sub Rm,Rn with Rm = c
            b = -regs[m] if w & 15 == 0xC else regs[m]               # (X1BTL304 0x06062344: mov.w 0xFF7F; add)
            if b > 0: add([b, b + 1, b + 2])
        elif w >> 12 == 0x3 and w & 15 in (0, 2, 3, 6, 7):           # cmp/eq, cmp/hs, cmp/ge, cmp/hi, cmp/gt Rm,Rn
            for r in (m, n):
                if r in regs: c = regs[r]; add([c, c - 1, c + 1])
        if len(vals) >= limit * 3: break
    return [(v, v, v, v) for v in vals[:limit]]


def slot_target(c, pc):
    """the code a module's export slot at pc jumps to (mov.l @(d,pc),r0; jmp @r0), else pc: a call through the slot
    and a direct call of its code are the same call (5 Nov 2026: S1's ported scenes call X005's code at 0x0603DBD4,
    their C the export x005_obj_set_script at 0x0603C93C, whose slot jumps there)"""
    w = c.rd(pc, 2)
    if w & 0xFF00 == 0xD000 and c.rd(pc + 2, 2) == 0x402B:
        return c.rd(((pc + 4) & ~3) + (w & 0xFF) * 4, 4)
    return pc


def nargs(c, pc):
    """the registers a call to pc is compared by: ARGS_READ's for pc, else for the code a module's export slot there
    jumps to (mov.l @(d,pc),r0; jmp @r0): the module at a shared base decides (29 Oct 2026), else 4"""
    # the slot's target first: a count registered on the slot (a CALLF in some lib file: X012 export 33, region_check,
    # 5 parameters) would otherwise apply to the other module at that base too (X022 export 33, actor_walk_to, 3:
    # every field scene's walk compared on r7, 4 Nov 2026)
    n = None
    w = c.rd(pc, 2)
    if w & 0xFF00 == 0xD000 and c.rd(pc + 2, 2) == 0x402B:
        n = ARGS_READ.get(c.rd(((pc + 4) & ~3) + (w & 0xFF) * 4, 4))
    if n is None:
        n = ARGS_READ.get(pc)
    return NARGS_DEFAULT[0] if n is None else n


NARGS_DEFAULT = [4]                          # --nargs-default

# stack arguments (13 Nov 2026): the 5th argument on of a call out goes to the stack (SH-2 GCC / Hitachi convention: the
# 5th at r15, the 6th at r15 + 4 ...). Compared at a call to a function whose total count is known and above 4 (STK_N:
# the callee's own C in decomp/s3, the C's CALLF declarations, --nargs ADDR=N with N > 4); where the count is unknown
# nothing is read. --no-stack-args turns it off. Before this the 5th word on and the bytes of a frame buffer given to a
# call were never compared (EFFECT.BIN block 57: ten plants on s1st_tex_set's, x014_billboard's and x014_side_new's
# fifth words and a colour strip survived).
STK_N = {}                                   # callee address -> its total argument count (> 4)
STK_ON = [True]                              # off with --no-stack-args
BUFS = {}                                    # --buf: callee -> [(argument number from 1, bytes)]


def arg_note(addr, n, force=False):
    """the argument count n of a callee: the registers (at most 4) and, above 4, the stack words. An explicit count
    (--nargs) replaces what is known; the C's and the CALLF declarations only fill what nothing named"""
    if force or addr not in ARGS_READ:
        ARGS_READ[addr] = min(4, n)
        if n > 4: STK_N[addr] = n
        else: STK_N.pop(addr, None)


def stack_extra(c, pc, tgt, stack):
    """what a call out adds to its compared registers: the stack words (5th on) of a callee with a known count, and
    the bytes behind an argument that points into the caller's frame (--buf CALLEE=ARGn:LEN)"""
    out = ()
    if STK_ON[0]:
        n = STK_N.get(tgt) or STK_N.get(pc, 0)
        out = tuple(stack(c.rl(c.r[15] + 4 * k)) for k in range(n - 4))
    for k, ln in BUFS.get(tgt, BUFS.get(pc, ())):
        v = c.r[4 + k - 1] if k <= 4 else c.rl(c.r[15] + 4 * (k - 5))
        if stack(v) == 'stack':
            out += ('bytes ' + bytes(c.rb((v + i) & M32) for i in range(ln)).hex(),)
    return out
LIB_NARGS = {0x0600FF80: 1}                  # 1ST library routines without C: the registers each reads
PORT_THUNKS = 0x02431200                     # the unified build's file-load thunks (main(): their argument counts)
PORT_LOADERS = [0x06012238, 0x0601249C, 0x060124BC, 0x060124DC, 0x060124F4, 0x06012510]   # 1ST, port_scenes' order


def jump_target(module, base, a):
    """where the jump hybrid.py puts in an overflowed function's slot at a goes (tools/decomp/hybrid.py stub(): mov.l
    @(d,pc),r0; jmp @r0, or with r0 kept: mov.l r0,@-r15 first, mov.l @r15+,r0 in the delay slot; a packed build's
    moved function: that, or bra and a nop where the code is near), or None"""
    o = a - base
    if not 0 <= o <= len(module) - 4: return None
    w = lambda k: int.from_bytes(module[o + k:o + k + 2], 'big')
    if w(0) & 0xF000 == 0xA000 and w(2) == 0x0009:            # --pack's near jump (hybrid.py pack_stub): bra; nop
        d = w(0) & 0xFFF
        return a + 4 + (d - 0x1000 if d & 0x800 else d) * 2
    if o > len(module) - 8: return None
    if w(0) & 0xFF00 == 0xD000 and w(2) == 0x402B: pc, d = a, w(0) & 0xFF
    elif w(0) == 0x2F06 and w(2) & 0xFF00 == 0xD000 and w(4) == 0x402B and w(6) == 0x60F6: pc, d = a + 2, w(2) & 0xFF
    else: return None
    lit = (pc & ~3) + 4 + d * 4 - base
    return int.from_bytes(module[lit:lit + 4], 'big') if 0 <= lit <= len(module) - 4 else None


def overflow(hybrid):
    """the hybrid's overflow code (tools/decomp/hybrid.py, HYBRID.ovl: 'OVL1', u32 address, bytes): [(address,
    bytes)], or [] when every function fit its slot"""
    p = hybrid + '.ovl'
    if not os.path.exists(p): return []
    d = open(p, 'rb').read()
    assert d[:4] == b'OVL1', p
    return [(int.from_bytes(d[4:8], 'big'), d[8:])]


class Runner:
    def __init__(self, state, base, size, extra=()):
        self.c, _ = load(state)
        self.base, self.end = base, base + size
        self.extra = list(extra)                 # [(address, bytes)]: the hybrid's overflow code, in every run
        self.c.stubs.update(COMMON_STUBS)
        self.snap = [bytes(r.b) for r in self.c.regions]
        self.sparse = dict(self.c.sparse)        # sh2emu keeps writes to unmapped addresses here
        self.regs = (list(self.c.r), self.c.pc, self.c.pr, self.c.sr, self.c.gbr, self.c.vbr, self.c.mach, self.c.macl)
        self.pokes = []                          # (address, byte) written after every restore (--random)
        self.fixed = []                          # (address, byte) written before those (--set)
        self.loads = []                          # (address, bytes) written before every run (--load)
        self.stack_fill = None                   # --stack-fill: a 16-bit word repeated over the stack window
        self.resets = []                         # --stub: each answer sequence's count, back to 0 for every run
        self.steps = 2_000_000                   # --steps: the first run's limit (pair retries with ten times it)

    def stub(self, addr, values):
        """the function at addr answers values in turn (the last from then on), from the first in every run"""
        n = [0]
        def f(cpu):
            cpu.r[0] = values[min(n[0], len(values) - 1)] & M32
            n[0] += 1
        self.c.stubs[addr] = f
        self.resets.append(lambda: n.__setitem__(0, 0))

    def per_frame(self, addr, values):
        """each call of 1ST's frame wait (0x060111C0, stubbed) writes the next of values (bytes) at addr, the last from
        then on: the pad changing from frame to frame"""
        n, prev = [0], self.c.stubs[0x060111C0]
        def f(cpu):
            for i, b in enumerate(values[min(n[0], len(values) - 1)]): cpu.wb(addr + i, b)
            n[0] += 1
            prev(cpu)
        self.c.stubs[0x060111C0] = f
        self.resets.append(lambda: n.__setitem__(0, 0))

    def restore(self):
        for r in self.resets: r()
        c = self.c
        for r, s in zip(c.regions, self.snap): r.b[:] = s
        c.sparse = dict(self.sparse)
        for a, d in self.loads: c.write_bytes(a, d)
        for a, v in self.fixed + self.pokes: c.wb(a, v)
        c.r[:], c.pc, c.pr, c.sr, c.gbr, c.vbr, c.mach, c.macl = list(self.regs[0]), *self.regs[1:]
        c.steps = 0

    def run(self, module, fn, args, steps=None):
        c = self.restore() or self.c
        steps = steps or self.steps
        c.write_bytes(self.base, module)
        for a, d in self.extra: c.write_bytes(a, d)
        for a, v in self.fixed + self.pokes:     # state inside the module's own data (X002's item rows and tables):
            if self.base <= a < self.end: c.wb(a, v)   # written over by the module above (before 27 Oct 2026 unused)
        inside = lambda pc: self.base <= pc < self.end or any(a <= pc < a + len(d) for a, d in self.extra)
        # the stack: 0x4000 below the start and 0x400 above it (a callee overrunning a buffer in its caller's frame, as
        # X013's specials list 0x060839D4 does with random state, writes there; the frames' sizes differ). Below 1ST's
        # GBR area (0x060FFC00), whose variables are compared. A captured call may pass a buffer in its caller's frame
        # (X013 0x060816E0's out, 0x060FF3E8): the test frame then starts below it, so that the function's own frame
        # can't overlap the buffer and the buffer's bytes are compared
        sp = 0x060FF400
        low = [v & M32 for v in args[:4] if MASTER_STACK[0] <= v & M32 < MASTER_STACK[1]]
        if low: sp = min(sp, (min(low) - 0x420) & ~3)
        # --stack-fill: the window below sp holds one word repeated, so a function that reads stack slots it never set
        # (X012's wander weights, a force member's plan record) sees the same stale words in both versions, whatever
        # their frame sizes; the C's fixed stand-in value can then be checked (28 Oct 2026)
        if self.stack_fill is not None:
            c.write_bytes(sp - 0x4000, self.stack_fill.to_bytes(2, 'big') * 0x2000)
        c.r[15] = sp
        mem, io, calls, last = {}, [], [], [None]
        stack = lambda v: 'stack' if sp - 0x4000 <= v < sp + 0x400 else v    # frame sizes may differ
        # the writes folded as they come: RAM as its final bytes (store order is the compiler's business), anything
        # else (hardware) in order, the first IO_MAX. A list of every write until the end ran out of memory on a loop
        # that never ends, run again at 20,000,000 steps (X014 0x0608F308's grid runs, 29 Oct 2026)
        def wh(a, n, v):
            if sp - 0x4000 <= a < sp + 0x400: return
            v &= M32
            if any(lo <= a < hi for lo, hi in RAM):
                if n == 4 and FOLD_STACK_WRITES[0] and stack(v) == 'stack':  # a pointer into a frame kept in RAM counts as equal, as in calls
                    for k in range(4): mem[a + k] = 'stack'      # (X014 keeps one to its caller's light vector at
                    return                                       # 0x0609CF64, 28 Oct 2026)
                for k in range(n): mem[a + k] = (v >> (8 * (n - 1 - k))) & 0xFF
            elif len(io) < IO_MAX:                # a stack address written to hardware counts as equal, as in calls
                io.append((a, n, stack(v)))      # (X026's icon buffer in its frame as a DMA source, 28 Oct 2026)
        def eh(pc):
            lp = last[0]; last[0] = pc
            if lp is not None and inside(lp) and not inside(pc) \
                    and pc != c.pr and not PURE_SHIFTS[0] <= pc < PURE_SHIFTS[1] and pc not in PURE_EXTRA:  # a call or a tail jump out
                                                                                    # (a return lands on PR)
                tg = slot_target(c, pc)
                calls.append((tg, tuple(stack(v) for v in c.r[4:4 + nargs(c, pc)]) + stack_extra(c, pc, tg, stack)))
        c.write_hook, c.exec_hook, c.max_steps = wh, eh, steps
        # the stubbed waits, loads and sounds (COMMON_STUBS) run before the exec hook, so their calls were never
        # compared (a sound id or a frame count could differ unseen); a stub reached from the module is recorded
        # here (28 Oct 2026)
        stubs = c.stubs
        def recorded(addr, f):
            def g(cpu):
                if last[0] is not None and inside(last[0]):
                    calls.append((addr, tuple(stack(v) for v in cpu.r[4:4 + ARGS_READ.get(addr, 4)])
                                  + stack_extra(cpu, addr, addr, stack)))
                f(cpu)
            return g
        # the function under test runs even when it is one of the stubbed (1ST's own frame wait, loader and sound
        # command, 1 Nov 2026); its calls to the others stay stubbed, also where the hybrid's C calls a stubbed
        # function's C directly in the overflow area, past the jump in its slot (recorded as a call to the slot)
        c.stubs = {}
        for a, f in stubs.items():
            if a == fn: continue
            c.stubs[a] = recorded(a, f)
            t = jump_target(module, self.base, a)
            if t is not None and t != fn: c.stubs.setdefault(t, recorded(a, f))
        try:
            r0 = ('ret', c.call(fn, *args[:4], stack_args=tuple(args[4:])) & M32)   # a fifth value on: stack
        except StopEmu as e:
            r0 = ('stop', str(e).split(' at ')[0])
        except Exception as e:
            r0 = ('fault', type(e).__name__)
        c.stubs = stubs
        c.write_hook = c.exec_hook = None
        return r0, (mem, io), calls


QUICK = [False]                               # --quick


def pair(runner, orig, hyb, fn, args, void):
    """both versions run; when they disagree and one stopped at the step limit, both again with ten times the steps: a
    long function (X013's friendship gain on random state) stops at another point in a faster C, with other writes
    (27 Oct 2026)"""
    ro, rh = runner.run(orig, fn, args), runner.run(hyb, fn, args)
    if not same(ro, rh, void) and ('stop', 'step limit') in (ro[0], rh[0]) and not (QUICK[0] and ro[0] == rh[0]):
        n = max(20_000_000, 10 * runner.steps)
        ro, rh = runner.run(orig, fn, args, n), runner.run(hyb, fn, args, n)
        # both still stopped, their RAM apart: a loop that never ends (a junk pointer's list) stops mid-way through a
        # callee's writes at another point in each, so 5% further on as well (X014 0x0608F970's grid runs: apart at
        # 2,000,000 steps, the C 100 calls behind, equal at 2,100,000; 28 Oct 2026)
        if not same(ro, rh, void) and ro[0] == rh[0] == ('stop', 'step limit'):
            n += n // 20
            ro, rh = runner.run(orig, fn, args, n), runner.run(hyb, fn, args, n)
    return ro, rh


def same(ro, rh, void=False):
    """equal outcomes. With void (the C declares the function void, its callers ignore r0) a return's r0 isn't
    compared. Two runs stopped by the step limit (a function that never returns, like X015's test loop) agree
    when their RAM writes agree and one's calls out and hardware writes begin the other's: the C may take more or
    fewer steps per loop (X007's sheets registered on a field state stop inside the same VRAM copy, one 3 of 450,000
    writes further; hardware writes as a prefix since 28 Oct 2026). Runs that make no calls agree on that too (X012's
    path reversal on a garbage list overflows its stack buffer past RAM's end in both versions, no calls)."""
    if void and ro[0][0] == rh[0][0] == 'ret': ro, rh = (('ret', 0),) + ro[1:], (('ret', 0),) + rh[1:]
    if ro == rh: return True
    prefix = lambda x, y: x[:min(len(x), len(y))] == y[:min(len(x), len(y))]
    return ro[0] == rh[0] == ('stop', 'step limit') and ro[1][0] == rh[1][0] and prefix(ro[1][1], rh[1][1]) \
        and prefix(ro[2], rh[2])


def detail(ro, rh, void=False):
    """the first difference, readable (r0 not for a void function)"""
    if ro[0] != rh[0] and not (void and ro[0][0] == rh[0][0] == 'ret'): return f'result {ro[0]} vs {rh[0]}'
    (mo, io_o), (mh, io_h) = ro[1], rh[1]
    if mo != mh:
        a = min(x for x in set(mo) | set(mh) if mo.get(x) != mh.get(x))
        return f'byte {a:08X}: {mo.get(a)} vs {mh.get(a)} ({len(mo)} vs {len(mh)} bytes written)'
    if io_o != io_h:
        k = next((i for i, (x, y) in enumerate(zip(io_o, io_h)) if x != y), min(len(io_o), len(io_h)))
        return f'hardware write {k}: {io_o[k:k + 3]} vs {io_h[k:k + 3]} ({len(io_o)} vs {len(io_h)} writes)'
    k = next((i for i, (x, y) in enumerate(zip(ro[2], rh[2])) if x != y), min(len(ro[2]), len(rh[2])))
    f = lambda c: f'{c[0]:08X}({", ".join(x if isinstance(x, str) else hex(x) for x in c[1])})' if c else '-'
    return f'call {k}: {f(ro[2][k] if k < len(ro[2]) else None)} vs {f(rh[2][k] if k < len(rh[2]) else None)}'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('state'); ap.add_argument('original'); ap.add_argument('hybrid')
    ap.add_argument('base', type=lambda v: int(v, 16)); ap.add_argument('--only'); ap.add_argument('--args')
    ap.add_argument('--captures'); ap.add_argument('--c', help='the C file: its ORIG and ENTRY addresses are function starts too')
    ap.add_argument('--random', default=''); ap.add_argument('--random-words', default='')
    ap.add_argument('--random-runs', type=int, default=200); ap.add_argument('--set', default='')
    ap.add_argument('--stub', default='', help='ADDR=V[/V...][,...]: answers in turn instead of the function')
    ap.add_argument('--steps', type=int, default=2_000_000, help='the first run step limit (grid and random runs)')
    ap.add_argument('--quick', action='store_true', help='no second runs when both stopped at the step limit; grid runs apart there listed, not counted')
    ap.add_argument('--per-frame', default='', help='ADDR=HEX[/HEX...][,...]: written at each frame wait in turn')
    ap.add_argument('--stack-fill', type=lambda x: int(x, 16), help='a 16-bit word (hex) repeated over the stack window')
    ap.add_argument('--load', default='', help='ADDR=FILE[,...]: a file written at ADDR before every run')
    ap.add_argument('--set-captured', action='store_true',
                    help='--set in the captured calls too (a debug mode the states were saved with, turned off)')
    ap.add_argument('--stub-captured', action='store_true',
                    help='--stub in the captured calls too (the BIOS, not mapped here: X032 0x0007D600, BUP_Init)')
    ap.add_argument('--load-captured', action='store_true',
                    help='--load in the captured calls too (their states stub the loads as well: PD X1OPPREM calls X032, '
                         'which its stubbed load never brought in)')
    ap.add_argument('--nargs-default', type=int, default=4,
                    help='registers compared for a call whose callee nothing names (an object callback: 1)')
    ap.add_argument('--nargs', default='',
                    help='ADDR=N[,...]: calls to ADDR compared by N registers (ARGS_READ for this run: scene callbacks)')
    ap.add_argument('--no-stack-args', action='store_true',
                    help='do not compare the 5th..Nth argument words (stack) of calls out to functions with a known count above 4')
    ap.add_argument('--buf', default='',
                    help='CALLEE=ARGn:LEN[,...]: the LEN bytes an argument points to in the frame of the function under test, compared at calls to CALLEE')
    ap.add_argument('--pure', default='',
                    help='ADDR[,...]: entries of callees that only compute from r4..r7 (1ST 0x06020C6C shl, 0x06020D3C shr): a call to one is not recorded, the C may do it in line (15 Nov 2026, OPT_FIX_SLOWDOWN)')
    ap.add_argument('--raw-writes', action='store_true',
                    help='4-byte writes of values in the stack window are compared as written, not as equal (a function packing four bytes into one word)')
    ap.add_argument('--const-grid', action='store_true',
                    help="grid rows from the values each function compares with (const_rows), without --args")
    a = ap.parse_args(merge_lists(sys.argv[1:]))
    NARGS_DEFAULT[0] = a.nargs_default
    for kv in filter(None, a.nargs.split(',')):
        k, v = kv.split('=')
        arg_note(int(k, 16), int(v), True)
    STK_ON[0] = not a.no_stack_args
    FOLD_STACK_WRITES[0] = not a.raw_writes
    PURE_EXTRA.update(int(x, 16) for x in filter(None, a.pure.split(',')))
    for item in filter(None, a.buf.split(',')):
        cal, spec = item.split('=')
        kk, ln = spec.upper().replace('ARG', '').split(':')
        BUFS.setdefault(int(cal, 16), []).append((int(kk), int(ln, 0)))
    for k, v in decomp_nargs(True).items():    # the callee's own C before the caller's CALLF declarations
        arg_note(k, v)
    # 1ST's library routines with no C of their own (the libraries stay binary), by what they read (6 Nov 2026:
    # S1 fixers gave 0x0600FF80 --nargs 0600FF80=1 by hand in four functions; it only sets the SR mask from r4)
    for k, v in LIB_NARGS.items():
        ARGS_READ.setdefault(k, v)
    # the unified build's port thunks (cart/hooks.s port_load, tools/port/port_scenes.py PORT_THUNKS): entry
    # 0x02431200 + 8 * (8 * source + i) maps the file id in r4 and jumps to 1ST loader i with r5-r7 as they are, so a
    # call is compared by what that loader reads (5 Nov 2026: PD X1SEWIN's queue_load (id, address) through its thunk
    # had a leftover in r7 the C doesn't keep)
    for i, ld in enumerate(PORT_LOADERS):
        for src in range(4):
            ARGS_READ.setdefault(PORT_THUNKS + 8 * (8 * src + i), ARGS_READ.get(ld, 4))
    # entries 6 and 7 (tools/port/port_scenes.py redirect_loads): the capped force list (mode, out) and the voice clip
    # (file id, sector offset), two registers each (6 Nov 2026: S2 X1BTL218's 0x06061D3C, still assembly, reached
    # entry 6 with a leftover r6 the C caller doesn't keep)
    for src in range(4):
        for e in (6, 7):
            ARGS_READ.setdefault(PORT_THUNKS + 8 * (8 * src + e), 2)
    orig, hyb = open(a.original, 'rb').read(), open(a.hybrid, 'rb').read()
    starts = set(Module(orig, a.base).find_functions())
    voids = set()                              # functions the C declares void: their r0 at return isn't compared
    nparams = {}                               # how many parameters the C declares (a fifth on is on the stack)
    if a.c:
        import re
        src = open(a.c, encoding='utf-8').read()
        starts |= {int(x, 16) for x in re.findall(r'(?:ORIG|ENTRY)\((0x[0-9A-Fa-f]+)\)', src)}
        starts -= {int(x, 16) for x in re.findall(r'^\s*MIDDLE\((0x[0-9A-Fa-f]+)\)', src, re.M)}
        voids = {int(x, 16) for x in re.findall(      # attributes or a macro (NO_TABLES) may stand before void
            r'ORIG\((0x[0-9A-Fa-f]+)\)\s+(?:[A-Z_]+\s+|__attribute__\(\(.*?\)\)\s+)*void\s', src)}
        for m in re.finditer(r'ORIG\((0x[0-9A-Fa-f]+)\)[^(;{]*\(', src):
            depth, k, commas = 1, m.end(), 0
            while depth:
                ch = src[k]; k += 1
                depth += (ch == '(') - (ch == ')')
                commas += ch == ',' and depth == 1
            body = src[m.end():k - 1].strip()
            nparams[int(m.group(1), 16)] = 0 if body in ('', 'void') else commas + 1
        # a call out the C makes through CALLF(addr, type, (params)) is compared by the registers it declares when
        # ARGS_READ has no entry (29 Oct 2026, X006's forty 1ST calls): the original's leftovers beyond them aren't
        # arguments, and a declaration too short still shows, as the callee reads the hybrid's other leftovers
        for m in re.finditer(r'CALLF\(0x([0-9A-Fa-f]{8}),\s*[^,()]+(?:\([^)]*\))?[^,()]*,\s*\(([^)]*)\)\)', src):
            ps = m.group(2).strip()
            nn = 0 if ps in ('', 'void') else ps.count(',') + 1
            arg_note(int(m.group(1), 16), nn)
    starts = sorted(starts)
    changed = sorted({max((s for s in starts if s <= a.base + o), default=0) for o in range(len(orig)) if orig[o] != hyb[o]} - {0})   # (bytes before the first function start belong to none)
    if a.only: changed = [f for f in changed if f'{f:08X}' in a.only.upper().split(',')]
    sets = [tuple(int(x, 0) for x in s.split(',')) for s in a.args.split(';')] if a.args else DEFAULT_ARGS
    ovl = overflow(a.hybrid)
    R = Runner(a.state, a.base, len(orig), ovl)
    R.stack_fill = a.stack_fill
    R.steps = a.steps
    QUICK[0] = a.quick
    for item in filter(None, a.set.split(',')):          # ADDR=HEX: fixed bytes in the grid and random runs
        at, hx = item.split('=')
        R.fixed += [(int(at, 16) + i, b) for i, b in enumerate(bytes.fromhex(hx))]
    for item in filter(None, a.load.split(',')):         # ADDR=FILE: a file the stubbed loads would have read
        at, path = item.split('=', 1)
        R.loads.append((int(at, 16), open(path, 'rb').read()))
    for item in filter(None, a.stub.split(',')):         # ADDR=V/V/...: answers in turn
        at, vs = item.split('=')
        R.stub(int(at, 16), [int(v, 0) for v in vs.split('/')])
    for item in filter(None, a.per_frame.split(',')):    # ADDR=HEX/HEX/...: one per frame wait
        at, vs = item.split('=')
        R.per_frame(int(at, 16), [bytes.fromhex(v) for v in vs.split('/')])
    bad = apart_only = 0
    end_of = lambda r: None if r[0][0] == 'ret' else 'step limit' if r[0] == ('stop', 'step limit') else r[0][0]
    for fn in changed:
        diffs, apart = [], []
        stops = {}                               # how the original's grid and captured runs ended without returning
        fsets = sets
        if a.const_grid and not a.args:
            nxt = min([s for s in starts if s > fn] + [a.base + len(orig)])
            fsets = sets + const_rows(orig[fn - a.base:nxt - a.base], fn, have={x for s in sets for x in s})
        for args in fsets:
            ro, rh = pair(R, orig, hyb, fn, args, fn in voids)
            if end_of(ro): stops['grid ' + end_of(ro)] = stops.get('grid ' + end_of(ro), 0) + 1
            if not same(ro, rh, fn in voids):
                d = f'args {tuple(hex(x) for x in args)}: {detail(ro, rh, fn in voids)}'
                (apart if a.quick and ro[0] == rh[0] == ('stop', 'step limit') else diffs).append(d)
        n = len(fsets); ncap = nrand = foreign = stacked = 0
        if a.random or a.random_words:
            import random
            rnd = random.Random(fn)
            rng = [tuple(int(x, 16) for x in r.split('-')) for r in a.random.split(',') if r]
            wrng = [tuple(int(x, 16) for x in r.split('-')) for r in (a.random_words or '').split(',') if r]
            ends = {}                            # how the original's random runs ended: faults and step-limit stops
            for args in sets:                    # test nothing past the fault, so they are counted
                for k in range(a.random_runs):
                    R.pokes = [(x, rnd.choice(BYTE_VALUES) if rnd.random() < 0.75 else rnd.randrange(256))
                               for lo, hi in rng for x in range(lo, hi + 1)]
                    for lo, hi in wrng:
                        for x in range(lo, hi + 1, 4):
                            v = rnd.choice(WORD_VALUES) & 0xFFFFFFFF
                            R.pokes += [(x + i, v >> (24 - 8 * i) & 0xFF) for i in range(4)]
                    ro, rh = pair(R, orig, hyb, fn, args, fn in voids)
                    if ro[0][0] != 'ret': ends[ro[0][0]] = ends.get(ro[0][0], 0) + 1
                    if not same(ro, rh, fn in voids):
                        diffs.append(f'args {tuple(hex(x) for x in args)}, bytes {[hex(v) for _, v in R.pokes][:16]}: {detail(ro, rh, fn in voids)}')
            R.pokes = []
            nrand = len(sets) * a.random_runs; n += nrand
        if a.captures:
            import json
            caps = [c for c in json.load(open(os.path.join(a.captures, 'captures.json'), encoding='utf-8'))
                    if int(c['pc'], 16) == fn]
            # one state loaded at a time, in frame order: a folder of a thousand frames kept every state's emulator
            # and ran out of memory (X014's captures, 28 Oct 2026)
            caps.sort(key=lambda c: c['frame'])
            runners = {}
            for c in caps:
                st = os.path.join(a.captures, c['state'])
                if st not in runners:
                    runners.clear()
                    runners[st] = Runner(st, a.base, len(orig), ovl)
                    runners[st].stack_fill = a.stack_fill
                    if a.set_captured: runners[st].fixed = R.fixed
                    if a.load_captured: runners[st].loads = R.loads
                    if a.stub_captured:
                        for item in filter(None, a.stub.split(',')):
                            at, vs = item.split('=')
                            runners[st].stub(int(at, 16), [int(v, 0) for v in vs.split('/')])
                # another module at the same base (X022 in X012's place during a battle cutscene) was loaded when the
                # call was captured: the address was its code, so the call is skipped (27 Oct 2026)
                runners[st].restore()
                if runners[st].c.read_bytes(fn, 16) != orig[fn - a.base:fn - a.base + 16]:
                    foreign += 1
                    continue
                # a fifth argument on is on the stack: captures made since 29 Oct 2026 hold the 8 words at r15 on
                # entry ('stack'); older ones r4-r7 only, where those arguments would be the test stack's leftover
                # words (X012's pointers into its own code, which the hybrid changes), so such calls are left to the
                # grid, the random runs and lockstep (27 Oct 2026)
                args = tuple(c['args'])
                if nparams.get(fn, 0) > 4:
                    if 'stack' not in c:
                        stacked += 1
                        continue
                    args += tuple(c['stack'][:nparams[fn] - 4])
                ro, rh = pair(runners[st], orig, hyb, fn, args, fn in voids)
                if end_of(ro): stops['captured ' + end_of(ro)] = stops.get('captured ' + end_of(ro), 0) + 1
                if not same(ro, rh, fn in voids):
                    diffs.append(f'captured call (frame {c["frame"]}, args {[hex(x) for x in args]}): '
                                 f'{detail(ro, rh, fn in voids)}')
            ncap = len(caps) - foreign - stacked; n += ncap
        bad += bool(diffs)
        apart_only += bool(apart) and not diffs
        ended = ''.join(f', {v} {k}' + ('s' if v > 1 else '') for k, v in sorted(ends.items())) if nrand else ''
        skipped = f', {foreign} skipped: another module loaded' if foreign else ''
        skipped += f', {stacked} skipped: stack arguments not captured' if stacked else ''
        same_in = f'same in {n - len(apart)} of {n} runs' if apart else f'same in all {n} runs'
        print(f'{fn:08X}: ' + (f'{same_in} ({ncap} captured calls{skipped}'
                               + (f', {nrand} with random bytes{ended})' if nrand else ')')
                               if not diffs else 'DIFFERS' + (f' (random runs: {ended[2:]})' if ended else '')), flush=True)
        if stops:                                # a run that never got through its path only compared a prefix
            print('    original ended without returning: ' + ', '.join(f'{k} {v}' for k, v in sorted(stops.items())),
                  flush=True)
        for d in diffs[:6]: print('   ', d)
        if apart:
            print(f'    apart at the step limit in {len(apart)} grid run' + 's' * (len(apart) > 1) + ' (--quick: not counted)')
            for d in apart[:2]: print('       ', d)
    print(f'{len(changed)} functions, {bad} differ' + (f', {apart_only} apart only at the step limit' if apart_only else ''))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()

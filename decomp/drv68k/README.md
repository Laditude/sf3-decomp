# The 68000 sound driver in C

The sound CPU's driver (SOUND.ENV's first 0x7E00 bytes, `Ver-2.2.0`, byte-identical on S2, S3 and the PD; S1 has
2.08) rewritten in C. It is Sega's standard driver, hand-written 68000 assembly, so the C is a rewrite with ordinary
C conventions rather than a function-by-function hybrid. The base version keeps shipping the disc's driver. The C
is the fallback, and the core of a native PC version's sound player (driven against a software model of the sound
chip instead of the real one).

## How it's checked

Nothing outside the driver calls into it: the SH-2 writes command blocks into sound RAM and the driver works
through them. So it is tested as a black box:

- `tools/m68kemu.py`: our 68000 interpreter. It runs the original driver's start-up into its main loop. The music
  runs in the timer B interrupt (0x16E0 -> 0x4852: the 32 slots, the 8 song players 0x48D6); the main loop plays
  the queued MIDI messages (0x29C2, while +0x1842 of the work area hasn't caught up with +0x1840: command 09 queues
  them), works through the command blocks and does timer A's work. Both timers can be stepped by hand, so a run is
  repeatable without real interrupts.
- The tick bench (`tools/drv68k/tickbench.py`): the original image and the C build run side by side in the interpreter from the same
  sound RAM (taken from a game state), with the same command blocks, and compared tick by tick on every write to the
  sound chip's registers and on the work area.
- Single routines: their register interfaces come from `tools/drv68k/reginfo.py`, and each one's C is called with
  inputs captured from the original.
- Last, in Beetle: the C build placed in SOUND.ENV on a disc image and played (by ear, and by the sound RAM the
  driver keeps).

Tools: `tools/drv68k/survey.py` (Ghidra 68000 import, jump tables, listing, draft C), `jumptables.py`,
`reginfo.py`, `build_toolchain.sh` (m68k-elf GCC 14.2 for 68000). Notes: docs/ENGINE_NOTES.md "The 68000 sound
driver: survey". Sega's System Interface manual (ST-166, v3.03) and Implementation Manual (ST-241) are leads only;
the names here are our own.

## Layout

Sound RAM 0 is the image's 0.

| Range | What |
|---|---|
| 0x0000-0x00FF | 68000 vectors: stack 0xA000, reset 0x1000, timer interrupt 0x16E0 |
| 0x0100-0x0FFF | host interface: system information, the current area map at 0x500, 8 command blocks of 16 bytes at 0x700 (+0 code, +1 reserved, +2.. 14 parameter bytes; the driver clears the code when it has done it). Its first 0x300 bytes are the 68000's vectors 64-255 (all 0x1A26); nothing else uses them |
| 0x1000-0x6255 | code and its tables; 'SEGA' at 0x6252 is checked at start-up |
| 0x61C8-0x7DFF | data |
| 0x7000-0x9FFF | work area (A6 = 0x7000 throughout); its data ends at 0x9D80 (the note records), the stack is below 0xA000 |
| 0xA000-0xAFFF | the area lists (the SH-2 copies SOUND.ENV's last 0x200 bytes here) |

The header at 0x400 says the same: the area table at 0x440 lists (0x1000, 0x6000) code, (0xA000, 0x1000), (0x7000,
0x3000). The SH-2 side (decomp/s3/1st_sound.c, X009/X039/X049's sound pollers) reads only the host interface (0x400-
0x418, 0x4E0/0x4E1, the map at 0x500, the queue and its tables 0x700-0x7BF, the mixer block 0x480) and the areas from
0xB000: nothing in 0x1000-0x6FFF. 1ST copies the driver's 0x7E00 bytes to sound RAM 0 at start-up.
| A5 | the sound chip's registers (0x100000) |

## The driver patches itself

(The C keeps the decision in a variable instead, `drv_midi_log`: "The whole driver" below.)

At start-up (0x1714, from the reset routine) the driver reads the host's option byte 0x4E1. With its bit 6 clear it
writes two `nop`s over 0x29DC, a `bsr 0x2A3A` in the sequence tick. SF3's games leave the bit clear, so in every
game state that call is gone (seen in battle 301's sound RAM). The C needs that as an option flag. The driver also
fills tables inside its code range as it runs (0x37A1, 0x5261-0x5357, 0x6250), so a game's sound RAM differs from
SOUND.ENV there too.

## Build switches (14 Nov 2026)

drv.h includes ../include/options.h: the driver's bug fixes are `OPT_FIX_SND_*` (command 10 with the mixer load, event IRQ,
command 06, 33rd layer, pan controller, hold pedal, slot choice: `FIX_SND_SLOT_LRU`, 29 Nov), all 0 = the original's behaviour, the build byte for byte. A disc
reaches the C driver through tools/drv68k/build_driver.py (`--opt NAMES` or `--preset FILE`), which decomp_image.py
(`--sound-switches`, passed by the builder's recipes.py with the plan's FIX_SND_* switches since d242624) and banks_build.py
(since 34b6525) call: with a FIX_SND_* switch on, the built disc's SOUND.ENV is the C driver's; with none, the disc's own.
tools/drv68k/snd_fix_test.py checks them on the tick bench.

## Timers

Timer B is the interrupt (0x16E0 reloads it with 0x01D4: 88 samples, about 501 Hz at 44.1 kHz). Timer A is polled
by the main loop (pending bit 6 of 0x420; reloaded with 0x004E: 178 samples, about 248 Hz). `tools/drv68k/
tickbench.py` runs both on a sample clock.

## Host commands

Dispatched at 0x1A30 through two tables of jumps: 0x1B06 for codes 0x00-0x1F, 0x1AC6 for 0x80-0x8F. The names are
ours.

| Code | Handler | Name | What it does |
|---|---|---|---|
| 01 | 0x1B86 | `cmd_song_start` | start a song: slot 0-7, sequence bank, song, priority |
| 02 | 0x1C42 | `cmd_song_stop` | stop a slot's song |
| 03 | 0x1C90 | `cmd_song_pause` | pause a slot's song |
| 04 | 0x1CC0 | `cmd_song_resume` | resume it |
| 05 | 0x1CF8 | `cmd_song_volume` | a slot's volume, with a fade rate |
| 06 | 0x1DE4 | `cmd_06` | not in the 1995 manual: to read |
| 07 | 0x1DF4 | `cmd_song_tempo` | tempo relative to the song's own (0x1000 doubles it) |
| 08 | 0x1858 | `cmd_area_select` | make another area map current (sound RAM layout) |
| 09 | 0x1E02 | `cmd_midi_direct` | a MIDI message straight to the sequencer |
| 0A / 0B | 0x1E28 / 0x1E36 | `cmd_level_watch_on/off` | start / stop reporting output levels |
| 0C, 0D | 0x1AC2 | (none) | DSP stop and all-off in the manual: an empty handler here; to check whether 0x1A30 handles them before the table |
| 0E | 0x1E44 | `cmd_song_pan` | a slot's pan override |
| 10-15 | 0x1ECC, 0x2004, 0x2010, 0x201A, 0x2020, 0x202C | `cmd_10`..`cmd_15` | not in the 1995 manual: to read |
| 80 | 0x203A | `cmd_cd_level` | CD audio level, left and right |
| 81 | 0x207E | `cmd_cd_pan` | CD audio pan |
| 82 | 0x20C2 | `cmd_master_volume` | overall volume, 16 steps |
| 83 | 0x20D2 | `cmd_effect_bank` | load an effect (DSP) bank |
| 84 | 0x20DA | `cmd_84` | not in the manual (2 bytes: likely empty) |
| 85 | 0x20DC | `cmd_stream_start` | start a PCM stream: mono/stereo, 8/16-bit, buffer, size, pitch, sends |
| 86 | 0x239C | `cmd_stream_stop` | stop a PCM stream |
| 87 | 0x1758 | `cmd_mixer_select` | a tone bank's mixer setting |
| 88 | 0x23E2 | `cmd_mixer_set` | an effect return's level and pan |
| 89 | 0x2400 | `cmd_hw_check` | hardware self-tests (RAM, MIDI, outputs) |
| 8A | 0x22E6 | `cmd_stream_params` | change a running stream's level, pan, pitch, sends |
| 8B, 8C | 0x2584, 0x25FA | `cmd_8B`, `cmd_8C` | not in the 1995 manual: to read |

## The whole driver (10 Nov 2026)

`top.c` is the top level: the reset (0x1000: chip and work-area set-up, the 'SEGA' check, the start-up decisions,
interrupts on), the main loop (0x10BA-0x1166, a pass at a time: `main_loop_pass`), the timer B interrupt (0x16E0,
GCC's `interrupt_handler`), the other handlers and the 256 vectors. `start.S` is the only assembly: SR 0x2700, SP
0xA000, then `drv_reset` (the reset vector and the fault handlers' "start again" come here; C can't set the stack).

`tools/drv68k/build_driver.py SOUND.ENV OUT.ENV` builds a complete SOUND.ENV from the player's own: every C file and
start.S, **-Os -flto** (-O2 -flto is 3.4 KB too big for 0x1000-0x6FFF, -Os alone 0.7 KB; -O2 isn't faster either:
"Speed" below), linked as:

| Range | What |
|---|---|
| 0x0000-0x03FF | the vectors (top.c): 26 the timer interrupt, 29 an empty one, 30 the original's rts quirk, 2/3/the rest the fault handlers |
| 0x0400-0x0FFF | the host interface, SOUND.ENV's bytes |
| 0x1000-0x6FFF | start.S, the code (about 18.5 KB), the tables the original keeps in its code range, the variables, the 'SEGA' tag last; about 1.4 KB free |
| 0x7000-0x7DFF | SOUND.ENV's bytes (zeros) |
| 0x7E00-0x7FFF | SOUND.ENV's area map |

The tables and cells the original keeps inside its code (`tools/drv68k/drvdata.py`: the pitch tables, the squares,
the curve, the mixer presets, the mixer fade tables, the sequence streams at 0x5260, the note cells at 0x37A0, ...)
are symbols the C reads through `DATA()` (drv.h). build_driver.py makes them C data from SOUND.ENV in its build folder
(Sega's tables stay out of the repo); rtest.py puts the symbols at the original's addresses, so the routine tests read
and scramble the same memory. Four tables are worked out instead (with them the image was 112 bytes too big): the
mixer fade's triangles (lv0_b.c `fade_triangle`, the original's bytes for 0..0x87; past that the original reads its
own code, so the tests that scramble the mixer fade record keep its current values 0-0x7F, as the driver does: rtest's
`fix`). The original's self-patch at 0x29DC is `drv_midi_log`
(lv0_a.c): on in the image, turned off at start-up when 0x4E1 bit 6 is clear, and never on again, like the nops.
build_driver.py also walks the image's disassembly for the deepest stack (the main loop plus the timer interrupt on
top: 0xA000 - 352 - 6 - 252 = 0x9D9E, above the note records' end 0x9D80; the body of `player_tick` stays out of
line for that).

**Checked:** the routine tests (rtest.py, every file; also built with `--cflags=-Os`), the tick bench from game states and from
a cold reset (`tickbench.py STATE --against OUT.ENV`, `--boot`), and Beetle (`tools/drv68k/beetle_check.py`: a state
given the C driver against the same state on the original). On the bench the C is the original exactly: chip writes,
host interface, work area. The one known difference: the song stop (0x1C42) looks a song up with a leftover D2 as
the bank, which only sets or clears host bits 0x421.2, 0x422.0, 0x423.6; the C looks up bank 0.

**Timer A depends on the main loop's speed** (seen in Beetle): the main loop polls timer A once a pass and reloads it
when its work starts, so the period is 178 samples plus the wait for the poll; and the timer B interrupt resets both
timers' pending bits (0x422 = 0xC0), so a timer A tick that comes just before it is lost. Timer A runs the players'
fades and the slots' pitch modulation and envelopes. In Beetle (4 music states, 600 frames each, nominal 2478 ticks)
the original gets 66-71% of the nominal rate as it is and 90-96% with the interrupt resetting timer B's bit only
(beetle_check.py --no-race, a diagnostic). The C as first written was slower (on the bench 1.30x the original's
instructions in the interrupt, 1.53x in the main loop) and got 87-101% of the original's ticks as it is, 82-93%
without the loss. Made faster ("Speed" below; on the bench, 14 states, 0.83x the original's cycles in the interrupt,
1.01x in the main loop with its MIDI work, an idle pass 0.78x) it gets 103-116% as it is and 96-98% without the
loss (the race costs the original more ticks than the C):

| State | original | C before | C after | without the loss: original, C before, C after |
|---|---|---|---|---|
| sc4_end | 1641 | 1655 (101%) | 1899 (116%) | 2310, 2084 (90%), 2264 (98%) |
| sc30_end | 1649 | 1432 (87%) | 1697 (103%) | 2219, 1820 (82%), 2123 (96%) |
| sc60_end | 1768 | 1719 (97%) | 1978 (112%) | 2378, 2211 (93%), 2341 (98%) |
| sc168_end | 1704 | 1643 (96%) | 1895 (111%) | 2296, 2052 (89%), 2249 (98%) |

The C's timer A effects (fades, vibrato, envelopes) then ran up to 16% faster than the original's. How many ticks the
race loses depends on how timer A's phase moves against timer B's (178 samples is close to two of timer B's 88), not
simply on the speed (the reloads below). The C, faster everywhere (an idle pass 406 cycles against 522, the interrupt
about 0.85x), polls more often and loses fewer. So the C's main loop is paced to lose
ticks about as often as the original's: drv.h `DRV_IDLE_PAD_READS`, 20 volatile host reads at the start of every pass
(an idle pass of 928 cycles; work is not slowed, only started up to about 520 cycles later). Over 20 s (1200 frames):

| State | original | C without the pad | C with it |
|---|---|---|---|
| sc4_end | 3378 | 3875 (114.7%) | 3469 (102.7%) |
| sc30_end | 3294 | 3621 (109.9%) | 3169 (96.2%) |
| sc60_end | 3505 | 3927 (112.0%) | 3468 (98.9%) |
| sc168_end | 3441 | 3742 (108.7%) | 3420 (99.4%) |
| all 4 | 13618 | 111.4% | 99.3% |

The pad moves the count steadily (4 reads 110.5%, 12 105.3%, 20 99.3%, 30 95.5%, the states in the same order). A
different timer A reload doesn't: every one tried from 176 to 216 samples gave the C more ticks than 178 (0x32, 206
samples, 99.0%, but 104-108% next to it), so the reload stays the original's. The pad only matches the original's
race; a build without that race (a PC version, the Definitive build with it fixed) sets it to 0. The two runs' work
areas part from the first frames on for these timing reasons (and frame ends falling at different points of the
interrupt), not from what the C does: the bench, which has no such timing, keeps them alike.

**Timer B, the songs' tempo, depends on the interrupt's length** (seen in Beetle, `beetle_check.py --wav`): the
interrupt reloads timer B as it starts, so one that runs past the next 88-sample period delays the next and the song
falls behind. Over 20 s (1200 frames, the same 4 states) the original's interrupt ran 10,017-10,036 times (about
10,043 nominal). The C as first written ran 0.33-0.60% fewer; made faster on the whole, still 0.17-0.31% fewer (its
songs 35-60 ms behind after 20 s): its interrupt was faster on most ticks but slower on the busiest (several players'
events in one tick: `seq_step` 2.7x the original's cycles, `midi_enqueue_event` 1.7x), and those are the ones that
overrun. With the per-event path made faster too ("Speed") the C runs +0.03% (sc4, sc30, sc60: 3 interrupts more in
10,000) and +0.06% (sc168, 6 more): its busiest ticks are now shorter than the original's, so it overruns a little
less. A delay of 36 cycles before the C's reload changes none of these counts. On the bench (14 states, 3,000 ticks)
the C's 99th-percentile and longest interrupt are below the original's in every state, and so are the periods lost
to overruns (the original 0.00-0.16%, the C 0.00-0.14%). In the A/B recordings (Work/sound_driver/ab) the C is now
1.5-7 ms ahead of the original after 20 s (it was 36-60 ms behind).

## Volatile or plain (10 Nov 2026)

drv.h has two kinds of access by address: `V8/V16/V32` volatile, `M8/M16/M32` plain (both `may_alias`: the driver
reads the same bytes as bytes, words and longs). Volatile is for what something outside the C can see or change
meanwhile; the timer B interrupt can't be interrupted by the main loop, so its own side is plain throughout, and so is
anything done with interrupts masked (`sr_set` has a "memory" clobber: nothing moves across it). Each case:

| What | Who touches it | Access |
|---|---|---|
| the chip's registers (0x100000-) | both sides | V |
| the host interface 0x400-0xFFF: command blocks 0x700, option bytes 0x4E0/0x4E1, host flags 0x416-0x423, 0x418 results, the area map 0x500, the mixer block (0x480, through the pointer at 0x412), player status 0x780-0x78F, the counters 0x7B0-, levels 0x790-0x7AF, 0x7F4, 0x7F6, the command log 0x800- | the SH-2, both sides | V |
| MIDI queue put index +0x1840 | put by the interrupt's queueing (0x505A) and command 09, both with interrupts masked; read by the main loop | V where the main loop reads it, plain in the masked stretches |
| MIDI queue entries +0x1A00 | written as above; the main loop plays them | V where the main loop reads them (0x29C2) |
| MIDI queue get index +0x1842 | main loop | M |
| +0x1838 (timer B tick count, the command log's last word) | the interrupt counts it; the main loop's command log takes and clears it | V on the main loop's side |
| song player records 0x9900 | the interrupt (player tick, pending notes); the main loop's commands 01-08, 10, 14, 15 and timer A's fade (+0x40-+0x4C) | interrupt M; commands V (a start publishes +0 last, a stop clears it first: the interrupt runs a player only with +0 bit 7); the fade M (the interrupt writes +0x40-+0x4A only on its stop path, after the fade has cleared its step and set +0x4A = 0x8000) |
| the note table 0x9C00 | the interrupt adds, ticks and plays them; the commands release a player's notes (0x4F6E, also the interrupt's) | interrupt M; 0x4F6E V |
| level report record 0x9800 | +2 bit 7 set and cleared by commands 0A/0B, read by the interrupt; +3, +4 interrupt only | V in the commands, else M |
| sequence streams (drvdata `drv_seq_streams`) | the interrupt's player tick; a song start in the main loop, for a player the interrupt isn't running | M |
| stream table +0x1890 | written by the stream commands, read by the interrupt's level poll | M (a stale read changes one level report at most) |
| slot records +0x1000, channel records +0x0000, +0x1800 (current player, channel), layer list +0x1900, voice states +0x1E00, MIDI-out ring +0x2000, mixer levels +0x187E, timer A count +0x1827, mono flag +0x1831, pass counters, the code-range cells (note cells, note counter, mixer cells), `drv_midi_log` | main loop only | M |
| timer B tick counts +0x181A, +0x183C | interrupt only | M |
| tables (drvdata), sound data (banks, sequences, the area lists at 0xA000) | read only | M |
| the start-up checks of the image's own bytes ('SEGA', 0D 0A 0D 0A); the RAM test (command 89); the slot wait of 0x4E28 | | V (every read has to happen) |

## Speed (10 Nov 2026)

The C was slower than the original, so it got fewer timer A ticks in Beetle ("Timer A" above). On the bench (14 game
states, 3,000 ticks each, without commands; `tickbench.py` now also counts cycles: `tools/m68kemu.py`'s estimate from
the 68000's timing tables), as the original's multiple:

| | instructions before | after | cycles before | after |
|---|---|---|---|---|
| timer B interrupt | 1.30 | 0.97 | 1.29 | 0.84 (0.70-0.92 by state) |
| main-loop passes | 1.53 | 1.08 | 1.27 | 1.01 (0.98-1.04) |
| an idle pass (the C / the original) | 74 / 52 | 36 / 52 | 720 / 522 | 406 / 522 (928 with the timer A pad) |

(With each state's own commands: the interrupt 0.84, the main loop 1.06. The main-loop figures are without the timer
A pad; with it the main loop is 1.17 here, the pad's reads, "Timer A" above.) The rest of the main loop's excess is the
MIDI note-on and voice start. What made the difference:

- **Plain accesses** (above): every access had been volatile, and GCC's m68k port won't put an offset into a volatile
  operand (each became `lea d(An),A0` + `(A0)`) nor use an instruction that works on memory (`addq.w #2,abs`, `tst.b
  d(An)`, `clr.w`); also no single-instruction read-modify-writes, which the original's are (and so interrupt-proof).
  The chip's registers keep the `lea`. (Loops over plain memory would become memset/memcpy calls: build_driver.py and
  rtest.py compile with -fno-tree-loop-distribute-patterns.)
- **No frame for a stopped player:** GCC doesn't shrink-wrap on m68k (the registers are saved before the first test), so
  `player_tick`'s two tests are inlined into the main tick and the body (`player_tick_running`) is out of line: the 8
  calls a tick had cost about 250 cycles each.
- **The main loop's pass** saves no registers (the 8 command blocks' codes are tested in line, the loop that takes them
  is out of line): an idle pass is 406 cycles (36 instructions) against the original's 522 (52); it was 720 (74).
  (The timer A pad then adds 522 on purpose, "Timer A" above: a faster pass would make timer A faster.)
- **Word reads of the code-range data:** the symbols are declared aligned (`EVEN`, drv.h); as byte arrays GCC read
  their words and longs byte by byte.
- **The note-on's slot search** keeps its four candidates as four words instead of the halves of two longs.
- **The per-event path** (what makes the busiest interrupts long, "Timer B" above): `player_tick_running` and
  `pending_event_fire` are `flatten`ed, so the sequence reader, the queueing and the note table's routines are inlined
  there with their arguments and results in registers (each event had cost a call, a frame and an `out[]` array); the
  queue entry is four byte stores, as the original's (a long put together with 24-bit shifts before); the sequence
  reader tests its commonest control bytes (0x88-0x8F, add a constant) first; `divu16` (the 68000's 32/16 divu) is
  one libgcc division and a 16-bit multiply (it had been a division, a second one for the remainder and libgcc's
  32-bit multiply), and the tempo's product a `mulu`. The 20 longest interrupts of sc4, sc30, sc168 went from about
  1.28x the original's cycles to 0.93x; 366 bytes.

Tried and not kept:
- **-O2** on the hot routines (`__attribute__((optimize("O2")))`): on the interrupt's 0.3% faster for 504 bytes; on
  timer A's slot loop 8% slower (it walks six pointers instead of one). An optimize attribute also stops LTO inlining
  across it (`no-ivopts` on four loops: the interrupt 1.36x the original). -O2 throughout doesn't fit (3.4 KB over).
- **Base + offset addressing** for the work area (the original's d16(A6)): a struct or a local pointer at a constant
  address folds back into absolute addresses; an opaque base (a pointer the compiler can't see through) gives d16(An)
  but costs a load (20 cycles) and a register per function. A global register variable (measured only): A6 can't be
  one, it is GCC's frame pointer ("frame pointer required, but reserved" in 7 routines); in A4 it saves 0.4% in the
  interrupt and 1.2% in the main loop (72 bytes). Not worth tying the C to a register; 102 absolute-long work-area
  references (204 bytes) remain.

## Order of work

1. The compiler (`build_toolchain.sh`) and a C start-up for the 68000: vectors, stack, the work area at 0x7000.
2. The tick bench (above), on the original against itself first, then against the interpreter's runs of Beetle states.
3. The routines named and their interfaces written down (reginfo), group by group: commands, the MIDI message
   player (0x29C2 and its status table 0x2AC8), the song players (0x48D6), voices and envelopes, streams, effects and
   the mixer, the interrupt.
4. The C, group by group on the bench; then the whole driver; then Beetle.

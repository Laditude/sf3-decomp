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
start.S, **-Os -flto** (-O2 is 6 KB too big for 0x1000-0x6FFF; -Os alone about 2 KB), linked as:

| Range | What |
|---|---|
| 0x0000-0x03FF | the vectors (top.c): 26 the timer interrupt, 29 an empty one, 30 the original's rts quirk, 2/3/the rest the fault handlers |
| 0x0400-0x0FFF | the host interface, SOUND.ENV's bytes |
| 0x1000-0x6FFF | start.S, the code (about 19.7 KB), the tables the original keeps in its code range, the variables, the 'SEGA' tag last; about 250 bytes free |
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
top: about 0xA000 - 620 = 0x9D92, above the note records' end 0x9D80; `player_tick` stays out of line for that).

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
(beetle_check.py --no-race, a diagnostic); the C, slower (on the bench about 1.3x the instructions in the interrupt,
1.55x in the main loop), gets 87-101% of the original's ticks as it is and 82-93% without the loss. So the C's
timer A effects run up to about 10-15% slower than the original's in places. The two runs' work areas part from the
first frames on for that reason (and frame ends falling at different points of the slower interrupt), not from what
the C does: the bench, which has no such timing, keeps them alike.

## Order of work

1. The compiler (`build_toolchain.sh`) and a C start-up for the 68000: vectors, stack, the work area at 0x7000.
2. The tick bench (above), on the original against itself first, then against the interpreter's runs of Beetle states.
3. The routines named and their interfaces written down (reginfo), group by group: commands, the MIDI message
   player (0x29C2 and its status table 0x2AC8), the song players (0x48D6), voices and envelopes, streams, effects and
   the mixer, the interrupt.
4. The C, group by group on the bench; then the whole driver; then Beetle.

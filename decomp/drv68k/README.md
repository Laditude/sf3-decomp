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
| 0x0100-0x0FFF | host interface: system information, the current area map at 0x500, 8 command blocks of 16 bytes at 0x700 (+0 code, +1 reserved, +2.. 14 parameter bytes; the driver clears the code when it has done it) |
| 0x1000-0x6255 | code and its tables; 'SEGA' at 0x6252 is checked at start-up |
| 0x61C8-0x7DFF | data |
| 0x7000-0x9FFF | work area (A6 = 0x7000 throughout) |
| A5 | the sound chip's registers (0x100000) |

## The driver patches itself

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

## Order of work

1. The compiler (`build_toolchain.sh`) and a C start-up for the 68000: vectors, stack, the work area at 0x7000.
2. The tick bench (above), on the original against itself first, then against the interpreter's runs of Beetle states.
3. The routines named and their interfaces written down (reginfo), group by group: commands, the MIDI message
   player (0x29C2 and its status table 0x2AC8), the song players (0x48D6), voices and envelopes, streams, effects and
   the mixer, the interrupt.
4. The C, group by group on the bench; then the whole driver; then Beetle.

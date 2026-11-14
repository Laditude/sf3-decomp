/* The 68000 sound driver in C (decomp/drv68k/README.md): types, the sound RAM layout and the chip.
 * m68k-elf GCC 14.2, -m68000; ordinary C conventions throughout (the original's per-routine registers are gone). */
#ifndef DRV_H
#define DRV_H

#include "../include/options.h"      /* the build switches (OPT_FIX_SND_*): all 0 = the original driver */

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

/* sound RAM and the chip's registers by address (README "Volatile or plain"). V8/V16/V32 are volatile: the chip's
 * registers, the host interface (0x100-0xFFF, which the SH-2 reads and writes whenever it likes) and, on the main
 * loop's side, the work-area cells it shares with the timer B interrupt where a re-read or the order of the stores
 * matters. M8/M16/M32 are plain: everything else (data one side owns, or the other can't touch meanwhile; the
 * interrupt's own side, which the main loop can't interrupt). Both may alias anything: the driver reads the same
 * bytes as bytes, words and longs */
typedef u16 __attribute__((may_alias)) u16_any;
typedef u32 __attribute__((may_alias)) u32_any;
#define M8(a)   (*(u8 *)(a))
#define M16(a)  (*(u16_any *)(a))
#define M32(a)  (*(u32_any *)(a))
#define V8(a)   (*(volatile u8 *)(a))
#define V16(a)  (*(volatile u16_any *)(a))
#define V32(a)  (*(volatile u32_any *)(a))

/* the sound chip's registers as the sound CPU sees them */
#define CHIP            0x100000

/* the host interface (sound RAM 0x100-0xFFF) */
#define HOST_OPTIONS    0x04E0          /* two option bytes the game sets; 0x4E1 bit 6 set at start-up: the MIDI
                                         * player logs its messages (drv_midi_log; the original nops its call to
                                         * 0x2A3A at 0x29DC otherwise) */
#define CMD_BLOCKS      0x0700          /* 8 command blocks of 16 bytes: +0 code, +2.. parameters */

/* the work area (A6 = 0x7000 in the original) */
#define WORK            0x7000
#define MIDI_QUEUE      (WORK + 0x1A00) /* 256 four-byte MIDI messages, a ring */
#define MIDI_PUT        (WORK + 0x1840) /* u8: the next free entry */
#define MIDI_GET        (WORK + 0x1842) /* u8: the next entry to play (the main loop catches up with MIDI_PUT) */
#define PLAYERS         0x9900          /* the 8 song players, 96 bytes each */
#define PLAYER(n)       (PLAYERS + (n) * 96)

/* the data the original keeps inside its own code range (0x1000-0x6FFF), as symbols (tools/drv68k/drvdata.py: what
 * each is). The driver image has them as C data made from SOUND.ENV at build time (tools/drv68k/build_driver.py); the
 * routine tests (rtest.py) put the symbols at the original's addresses. The C uses their addresses (DATA()) like the
 * other sound RAM addresses */
#define DATA(sym)       ((u32)(sym))
/* every one starts at an even address (as at the original's), so the C reads their words and longs whole: without
 * the alignment GCC takes a byte array's word for two bytes */
#define EVEN __attribute__((aligned(2)))
extern const u8 drv_marker[] EVEN, drv_test_tone[] EVEN, drv_chip_setup[] EVEN, drv_pitch_octave[] EVEN,
    drv_pitch_step[] EVEN, drv_squares[] EVEN, drv_curve[] EVEN, drv_mixer_presets[] EVEN, drv_seq_add[] EVEN,
    drv_tab_58f8[] EVEN, drv_tab_599a[] EVEN, drv_tab_5a6a[] EVEN, drv_tab_5eac[] EVEN, drv_tab_61c8[] EVEN,
    drv_sega_tag[] EVEN;
extern u8 drv_mixer_cells[] EVEN, drv_note_cells[] EVEN, drv_seq_streams[] EVEN, drv_note_counter[] EVEN;

/* the main loop's pace: this many volatile reads of a host byte at the start of every pass (top.c main_loop_pass).
 * The C's passes and timer B interrupt are faster than the original's, so its main loop polls timer A more often and
 * loses fewer ticks to the timer A race (README "Timer A": the interrupt clears timer A's pending bit), and its timer
 * A effects ran fast: 111.4% of the original's ticks in Beetle over 4 music states. With 20 reads (an idle pass of 928
 * cycles: the original's is 522, the C's own 406) the race loses ticks about as often as the original's does: 99.3%
 * overall, -3.8 to +2.7% by state (README "Timer A"). Real work is not slowed, only started up to about 520 cycles
 * later. 0 turns it off: a build with no such race to match (a PC version, the Definitive build with the race fixed)
 * won't want it */
#define DRV_IDLE_PAD_READS  20

/* start-up's decision (0x1714) whether the MIDI player copies each message to the log (lv0_a.c, lv3.c) */
extern u8 drv_midi_log;

/* kept out of line in the driver image (tools/drv68k/build_driver.py's stack check): inlined into the timer interrupt,
 * its locals would sit in the interrupt's frame on every path, and the deepest one (the mixer fade, 0x5842, in the
 * interrupt on top of the same in the main loop) would reach the note records at 0x9D74. (player_tick itself, the
 * two tests in front of it, is small and inlined into the main tick: a stopped player costs no frame) */
void player_tick_running(u32 rec) __attribute__((noinline));     /* lv2_a.c 0x48E2.. */

/* the status register: one instruction each (the project's rule for SR access). Setting it is also where the
 * compiler may not move memory accesses across (the "memory" clobber): what is done with interrupts masked stays
 * inside the masked stretch, plain accesses included */
static inline u16 sr_get(void) { u16 v; __asm__ volatile ("move.w %%sr,%0" : "=d"(v)); return v; }
static inline void sr_set(u16 v) { __asm__ volatile ("move.w %0,%%sr" : : "d"(v) : "cc", "memory"); }

#endif

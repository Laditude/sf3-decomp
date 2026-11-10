/* The 68000 sound driver in C (decomp/drv68k/README.md): types, the sound RAM layout and the chip.
 * m68k-elf GCC 14.2, -m68000; ordinary C conventions throughout (the original's per-routine registers are gone). */
#ifndef DRV_H
#define DRV_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define M8(a)   (*(volatile u8 *)(a))
#define M16(a)  (*(volatile u16 *)(a))
#define M32(a)  (*(volatile u32 *)(a))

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
extern const u8 drv_marker[], drv_test_tone[], drv_chip_setup[], drv_pitch_octave[], drv_pitch_step[], drv_squares[],
    drv_curve[], drv_mixer_presets[], drv_seq_add[], drv_tab_58f8[], drv_tab_599a[], drv_tab_5a6a[], drv_tab_5eac[],
    drv_tab_61c8[], drv_sega_tag[];
extern u8 drv_mixer_cells[], drv_note_cells[], drv_seq_streams[], drv_note_counter[];

/* start-up's decision (0x1714) whether the MIDI player copies each message to the log (lv0_a.c, lv3.c) */
extern u8 drv_midi_log;

/* kept out of line in the driver image (tools/drv68k/build_driver.py's stack check): inlined into the timer interrupt,
 * its locals would sit in the interrupt's frame on every path, and the deepest one (the mixer fade, 0x5842, in the
 * interrupt on top of the same in the main loop) would reach the note records at 0x9D74 */
void player_tick(u32 rec) __attribute__((noinline));     /* lv2_a.c 0x48D6 */

/* the status register: one instruction each (the project's rule for SR access) */
static inline u16 sr_get(void) { u16 v; __asm__ volatile ("move.w %%sr,%0" : "=d"(v)); return v; }
static inline void sr_set(u16 v) { __asm__ volatile ("move.w %0,%%sr" : : "d"(v) : "cc"); }

#endif

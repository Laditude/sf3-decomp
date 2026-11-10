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
#define HOST_OPTIONS    0x04E0          /* two option bytes the game sets; 0x4E1 bit 6 set: keep the MIDI player's
                                         * call to 0x2A3A (0x29DC), else the driver nops it at start-up */
#define CMD_BLOCKS      0x0700          /* 8 command blocks of 16 bytes: +0 code, +2.. parameters */

/* the work area (A6 = 0x7000 in the original) */
#define WORK            0x7000
#define MIDI_QUEUE      (WORK + 0x1A00) /* 256 four-byte MIDI messages, a ring */
#define MIDI_PUT        (WORK + 0x1840) /* u8: the next free entry */
#define MIDI_GET        (WORK + 0x1842) /* u8: the next entry to play (the main loop catches up with MIDI_PUT) */
#define PLAYERS         0x9900          /* the 8 song players, 96 bytes each */
#define PLAYER(n)       (PLAYERS + (n) * 96)

/* the status register: one instruction each (the project's rule for SR access) */
static inline u16 sr_get(void) { u16 v; __asm__ volatile ("move.w %%sr,%0" : "=d"(v)); return v; }
static inline void sr_set(u16 v) { __asm__ volatile ("move.w %0,%%sr" : : "d"(v) : "cc"); }

#endif

/* The sound driver's top level (decomp/drv68k/README.md "The whole driver"; brief: Work/sound_driver/BRIEF_DRVTOP.md):
 * the reset (0x1000), the main loop (0x10BA-0x1166), the timer B interrupt (0x16E0), the other exception handlers and
 * the vector table. The rest of the driver is in the batches' files; start.S sets the stack and calls drv_reset. */
#include "drv.h"

/* host and player areas sit at sound RAM addresses under 0x1000: GCC takes them for null-pointer use */
#pragma GCC diagnostic ignored "-Warray-bounds"
#pragma GCC diagnostic ignored "-Wnull-dereference"

#define HOST_FLAGS_416  0x0416          /* host bit 3: a command block changed while its command ran */
#define HOST_FLAGS_417  0x0417          /* host bit 1: the level 6 interrupt came */
#define HOST_FAULTS     0x0420          /* host bits 4-6: an address error, another exception, a bus error came */
#define HOST_OUT_MODE   0x0483          /* host byte: the output mode the host asks for (bit 7: mono) */
#define MONO_FLAG       (WORK + 0x1831) /* u8: the output mode the driver has applied */
#define TIMER_A_COUNT   (WORK + 0x1827) /* u8: timer A's ticks (the effect fade and the output mode every other one) */
#define LOOP_COUNT_2    (WORK + 0x185C) /* u16: += 2 per main-loop pass */
#define LOOP_COUNT_1    (WORK + 0x1844) /* u16: += 1 per main-loop pass */
#define TICK_COUNT_C0   (WORK + 0x181A) /* u16: += 0xC0 per timer B tick */
#define TICK_COUNT_DA   (WORK + 0x183C) /* u16: += 0xDA per timer B tick */
#define TICK_COUNT_1    (WORK + 0x1838) /* u16: += 1 per timer B tick (the command log takes and clears it, lv2_b.c) */

extern void drv_start(void) __attribute__((noreturn));              /* start.S: SR 0x2700, SP 0xA000, drv_reset */
extern void chip_init(void);                                         /* lv1_a.c 0x39FA */
extern void work_area_init(void);                                    /* lv0_c.c 0x3B4A */
extern void driver_self_patch(void);                                 /* lv0_a.c 0x1714 */
extern void host_marker_check(void);                                 /* lv0_b.c 0x1728 */
extern void midi_message_play(u32 d0);                               /* lv3.c 0x29C2 */
extern void midi_out_flush(void);                                    /* lv0_a.c 0x116A */
extern void cmd_dispatch(const u8 *blk, u32 d0);                     /* lv2_b.c 0x1A30 */
extern void player_fade_tick(void);                                  /* lv1_a.c 0x119C */
extern void slots_pitch_tick(void);                                  /* lv2_b.c 0x14CE */
extern void effect_fade_tick(void);                                  /* lv1_c.c 0x126C */
extern void output_mode_apply(u32 d0);                               /* lv2_a.c 0x1212 */
extern void music_tick(void);                                        /* lv3.c 0x4852 */

/* one pass of the main loop and the loop itself stay functions of their own (no inlining into the reset): the tick
 * bench (tools/drv68k/tickbench.py) runs the C a pass at a time, and a Beetle state given the C driver resumes it at
 * the loop (tools/drv68k/beetle_check.py) */
__attribute__((noinline, used, externally_visible)) void main_loop_pass(void);
__attribute__((noinline, used, externally_visible, noreturn)) void main_loop(void);

/* 0x1000 (from start.S, with interrupts off and SP = 0xA000): the chip's start-up setup (0x39FA) and the work area's
 * (0x3B4A); the image's 'SEGA' tag checked (not there: start again, as the original does with its 0x6252); chip
 * byte 0x400 = 2; the start-up decisions of 0x1714 (the MIDI log option) and 0x1728 (the marker check); interrupts
 * on; then the main loop for good */
void drv_reset(void)
{
    chip_init();
    work_area_init();
    if (V32(DATA(drv_sega_tag)) != 0x53454741) drv_start();
    V8(CHIP + 0x400) = 2;
    driver_self_patch();
    host_marker_check();
    sr_set(0x2000);
    main_loop();
}

/* the main loop (0x10BA-0x1166): its passes, for good */
void main_loop(void)
{
    for (;;) main_loop_pass();
}

/* The main loop's pass is kept short when there is nothing to do (the queued MIDI messages, the command blocks and
 * timer A's work are functions of their own, out of line): timer A is polled once a pass and reloaded when its work
 * starts, so a slow pass slows timer A down (and the timer B interrupt resets timer A's pending bit too, 0x16E0: a
 * tick that comes just before it is lost unless a pass has polled it first). See README "The whole driver" */
static void midi_queue_play(void) __attribute__((noinline));
static void command_blocks(void) __attribute__((noinline));
static void timer_a_work(void) __attribute__((noinline));

/* 0x10BA-0x1166: one pass of the main loop. Two pass counters; the MIDI messages queued by command 09; the MIDI-out
 * ring sent (0x116A); the 8 command blocks at 0x700, each with a code taken (unless the host's option byte 0x4E1 has
 * bit 7 and 0x4E0 bit 7 is clear: the host is still filling them), then 0x4E0 bit 7 cleared; timer A's work when it
 * has come (the chip's word 0x420 bit 6). Nothing is kept across the calls, so the pass saves no registers; the
 * blocks' codes are looked at here first (eight tests) and the loop that takes them runs when one has a code. First
 * the pad that keeps the pass as slow as timer A's ticks need (drv.h DRV_IDLE_PAD_READS) */
void main_loop_pass(void)
{
    u16 i;
    for (i = DRV_IDLE_PAD_READS; i != 0; i--) (void)V16(HOST_OPTIONS);
    M16(LOOP_COUNT_2) += 2;
    M16(LOOP_COUNT_1) += 1;
    if (M8(MIDI_GET) != V8(MIDI_PUT)) midi_queue_play();
    midi_out_flush();
    if (!(V8(HOST_OPTIONS + 1) & 0x80) || (V8(HOST_OPTIONS) & 0x80)) {
        if (V8(CMD_BLOCKS + 0x00) || V8(CMD_BLOCKS + 0x10) || V8(CMD_BLOCKS + 0x20) || V8(CMD_BLOCKS + 0x30)
            || V8(CMD_BLOCKS + 0x40) || V8(CMD_BLOCKS + 0x50) || V8(CMD_BLOCKS + 0x60) || V8(CMD_BLOCKS + 0x70))
            command_blocks();
        V8(HOST_OPTIONS) &= 0x7F;
    }
    if (V16(CHIP + 0x420) & 0x40) timer_a_work();
}

/* 0x10C2-0x10D4: the MIDI messages queued by command 09 (and the song players) played until the get index catches up
 * with the put index (0x29C2) */
static void midi_queue_play(void)
{
    while (M8(MIDI_GET) != V8(MIDI_PUT)) midi_message_play(M8(MIDI_GET));
}

/* 0x10F6-0x1112 (the main loop takes the 8 command blocks at 0x700 in turn, and 0x4E0 bit 7 is cleared afterwards):
 * a block with a code goes to the dispatcher (0x1A30); then, if its first long is what it was before, its first word
 * (the code) is cleared to say "done", else host bit 0x416.3 is raised (the host wrote a new command meanwhile, which
 * stays) */
static void command_block(u32 blk)
{
    u32 first = V32(blk);
    cmd_dispatch((const u8 *)blk, first >> 24);
    if (V32(blk) == first)
        V16(blk) = 0;
    else
        V8(HOST_FLAGS_416) |= 0x08;
}

/* 0x10E8-0x111A: the 8 blocks in turn, each with a code taken */
static void command_blocks(void)
{
    u32 blk;
    for (blk = CMD_BLOCKS; blk < CMD_BLOCKS + 8 * 16; blk += 16)
        if (V8(blk) != 0) command_block(blk);
}

/* 0x112E-0x1166: timer A's work: the timer reloaded (0x418 = 0x4E) and its bit reset (0x422 = 0x40), its tick count
 * up, the players' fades (0x119C) and the slots' pitch (0x14CE); on even counts the effect fade (0x126C) and, when the
 * host's output mode 0x483 differs from the one applied, the new mode (0x1212) */
static void timer_a_work(void)
{
    V16(CHIP + 0x418) = 0x4E;
    V16(CHIP + 0x422) = 0x40;
    M8(TIMER_A_COUNT) += 1;
    player_fade_tick();
    slots_pitch_tick();
    if (M8(TIMER_A_COUNT) & 1) return;
    effect_fade_tick();
    if (V8(HOST_OUT_MODE) != M8(MONO_FLAG)) output_mode_apply(V8(HOST_OUT_MODE));
}

/* 0x16E0, vector 26 (level 2: the chip's timer B, about 501 times a second): the timer reloaded (0x41A = 0x1D4) and
 * its bits reset (0x422 = 0xC0), three tick counters, then the music (0x4852). GCC's interrupt_handler saves the
 * registers it uses and returns with rte (the original saves all of D0-D7/A0-A6) */
__attribute__((interrupt_handler)) void timer_b_interrupt(void)
{
    V16(CHIP + 0x41A) = 0x1D4;
    V16(CHIP + 0x422) = 0xC0;
    M16(TICK_COUNT_C0) += 0xC0;
    M16(TICK_COUNT_DA) += 0xDA;
    M16(TICK_COUNT_1) += 1;
    music_tick();
}

/* 0x16DC, vector 29 (level 5): nothing */
__attribute__((interrupt_handler)) void irq_level5(void)
{
}

/* 0x1A1E, vector 30 (level 6): raises host bit 0x417.1 and returns with rts, as the original does. As a real
 * interrupt that would misbehave (rts takes the pushed SR and the PC's high word as the return address); the chip
 * isn't set up to raise level 6, so it never runs: kept as the original has it */
void irq_level6(void)
{
    V8(HOST_FLAGS_417) |= 0x02;
}

/* 0x1A02, vector 2 (bus error): host bit 0x420.6, then start again */
void fault_bus(void)
{
    V8(HOST_FAULTS) |= 0x40;
    drv_start();
}

/* 0x1A0C, vector 3 (address error): host bit 0x420.4, then start again */
void fault_address(void)
{
    V8(HOST_FAULTS) |= 0x10;
    drv_start();
}

/* 0x1A26, every other vector: host bit 0x420.5, then start again */
void fault_other(void)
{
    V8(HOST_FAULTS) |= 0x20;
    drv_start();
}

/* the 256 vectors (0x000-0x3FF; 64-255 are the host interface's first 0x300 bytes, which the original fills with its
 * 0x1A26 too): 0 the initial stack, 1 the reset */
typedef void (*vector)(void);
#define F4      fault_other, fault_other, fault_other, fault_other
#define F16     F4, F4, F4, F4
#define F64     F16, F16, F16, F16
__attribute__((section(".vectors"), used)) const vector drv_vectors[256] = {
    (vector)0xA000, drv_start, fault_bus, fault_address,             /* 0-3 */
    F16, F4, fault_other, fault_other,                                /* 4-25 */
    timer_b_interrupt, fault_other, fault_other, irq_level5,          /* 26-29 */
    irq_level6, fault_other,                                          /* 30-31 */
    F16, F16,                                                         /* 32-63 */
    F64, F64, F64,                                                    /* 64-255 */
};

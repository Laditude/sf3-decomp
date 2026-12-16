/* 1ST (S3 V1.001, base 0x06004000, file 2, 124,272 bytes): the program the BIOS boots. This file is its game code,
 * all 152 functions: the boot, the hardware set-up and the exception screens, the jobs run each frame, the frame
 * interrupt and wait, the CD loader and its queue, the sound requests and their pump, the two decompressors, the
 * texture handles and gouraud tables, fades, debug prints, the SCU DSP jobs and their interrupt, and the glue in front
 * of the sound library. The sound library itself (0x06017338-0x060192CB) is 1st_sound.c, included at the end (9 Nov
 * 2026). The other libraries stay as they are (ENGINE_NOTES "The program, 1ST"): SGL (0x06004000-0x0601015F, its
 * assembly at 0x060153D8-0x06016F6B and 0x060170F0-0x06017277), the real-time gouraud library (0x06013224-
 * 0x060137BB), CDC, GFS, the compiler's helpers and ZSYS. Functions too big for their slots go to the cartridge at 0x025B0000 (hybrid.py --ovl 025B0000). */
#include "sf3.h"
#include "banks.h"         /* OPT_SCENARIO_BANKS: the directory table's place (s1st_cd_init) */
#include "config_page.h"   /* OPT_CONFIG_PAGE: Walcuray's level in the game state (CFG_WALCURAY) */
#include "widescreen.h"    /* OPT_WIDESCREEN_352: the TV mode, the window, VDP2 W0, the frame-buffer store */
#include "first_person_view.h"  /* OPT_FIRST_PERSON_VIEW: the wish FPV_STATE off at a soft reset */
#include "spell_slots.h"   /* OPT_SPELL_SLOTS: s1st_ss_slot, s1st_ss_list (the accessor's HELPERs) */
#include "blacksmith.h"    /* OPT_BLACKSMITH: s1st_bs_sparkle (the Temper sparkle's HELPER) */
#include "sync_emblem.h"   /* OPT_SYNC_EMBLEM: the dong's ring and fade (s1st_sound_pump, emb_rings) */

#define s1st_print_str      CALLF(FN(0x0600D298), void, (u32, u32))    /* SGL: a string at a text cell */
#define s1st_print_hex      CALLF(FN(0x0600D2B4), void, (u32, u32))    /* SGL: a number in hex there */
#define s1st_shr            CALLF(0x06020D3C, u32, (u32, s32))     /* r4 >> r5, unsigned (the compiler's helper) */
#define s1st_19304          CALLF(FN(0x06019304), u32, (void))         /* CDC: the interrupt flags (HIRQ) */

/* the jobs run each frame: 20 records {function, state (-1 running, 0 paused), level (high byte) and priority} */
#define JOBS                0x06024340
#define JOBS_OPEN           MEMS8(0x06021520)       /* -1 when the table may be run */
#define JOBS_SYNC           MEM8(0x06021521)        /* in the level-0x100 (sync) pass */
#define JOB_FN(i)           MEM32(JOBS + (i) * 8)
#define JOB_STATE(i)        MEMS16(JOBS + (i) * 8 + 4)
#define JOB_LEVEL(i)        MEMS16(JOBS + (i) * 8 + 6)
#define DEBUG_ON            DEBUG_ONLY(MEM8(0x06023A1E))   /* the debug byte (reads; OPT_STRIP_DEBUG: 0) */
#define FRAMES              MEM32(0x060214CC)
#define PAD_HOLD            MEM16(0x060214AC)

ORIG(0x06013C7C) u32 s1st_text_cell(s32, s32);      /* the debug text layer's cell (x, y) */
ORIG(0x0601293C) void s1st_sound_pump(void);           /* the sound queue sent to the sound CPU */

/* every job cleared (state 0, level -1), the table opened */
ORIG(0x06010BA8) void s1st_callbacks_reset(void)
{
    s32 i;
    JOBS_OPEN = 0;
    JOBS_SYNC = 0;
    for (i = 0; i <= 19; i++) {
        JOB_FN(i) = 0;
        MEM16(JOBS + i * 8 + 4) = 0;
        MEM16(JOBS + i * 8 + 6) = -1;
    }
    JOBS_OPEN = -1;
}

/* the jobs sorted by level, highest first (a bubble sort whose passes also compare the last record with the word
 * pair after the table, as the original does) */
ORIG(0x06010BEC) void s1st_jobs_sort(void)
{
    s32 n, i;
    u32 t0, t1;
    for (n = 19; n > 1; n--)
        for (i = 0; i <= n; i++)
            if (MEMS16(JOBS + i * 8 + 14) > MEMS16(JOBS + i * 8 + 6)) {
                t0 = MEM32(JOBS + i * 8);
                t1 = MEM32(JOBS + i * 8 + 4);
                MEM32(JOBS + i * 8) = MEM32(JOBS + i * 8 + 8);
                MEM32(JOBS + i * 8 + 4) = MEM32(JOBS + i * 8 + 12);
                MEM32(JOBS + i * 8 + 8) = t0;
                MEM32(JOBS + i * 8 + 12) = t1;
            }
}

/* a job added (or, already there, restarted) running at a level; the table sorted. 0, or -1 when it is full ("Intjob
 * over" on the debug layer) */
ORIG(0x06010C64) s32 s1st_task_add(u32 fn, s32 level)
{
    s32 r = -1, i;
    JOBS_OPEN = 0;
    for (i = 0; i <= 19; i++)
        if (JOB_FN(i) == fn) {
            MEM16(JOBS + i * 8 + 4) = -1;
            MEM16(JOBS + i * 8 + 6) = level;
            r = 0;
            break;
        }
    if (r == -1)
        for (i = 0; i <= 19; i++)
            if (!JOB_FN(i)) {
                JOB_FN(i) = fn;
                MEM16(JOBS + i * 8 + 4) = -1;
                MEM16(JOBS + i * 8 + 6) = level;
                r = 0;
                break;
            }
    s1st_jobs_sort();
    JOBS_OPEN = -1;
    if (r < 0)
        s1st_print_str(0x06010C58, s1st_text_cell(27, 27));
    return r;
}

/* a job removed (level 0x7FFF); 0, or -1 when it isn't there. The table's open flag is kept as it was */
ORIG(0x06010D14) s32 s1st_task_remove(u32 fn)
{
    s32 r = -1, i;
    s8 open = JOBS_OPEN;
    JOBS_OPEN = 0;
    for (i = 0; i <= 19; i++)
        if (JOB_FN(i) == fn) {
            JOB_FN(i) = 0;
            MEM16(JOBS + i * 8 + 4) = 0;
            MEM16(JOBS + i * 8 + 6) = 0x7FFF;
            r = 0;
            break;
        }
    JOBS_OPEN = open;
    return r;
}

/* a job (0: every job) paused; 0, or -1 when none matched */
ORIG(0x06010D68) s32 s1st_task_pause(u32 fn)
{
    s32 r = -1, i;
    JOBS_OPEN = 0;
    for (i = 0; i <= 19; i++)
        if (!fn || JOB_FN(i) == fn) {
            MEM16(JOBS + i * 8 + 4) = 0;
            r = 0;
        }
    JOBS_OPEN = -1;
    return r;
}

/* a job (0: every job) running again */
ORIG(0x06010DA4) s32 s1st_task_resume(u32 fn)
{
    s32 r = -1, i;
    JOBS_OPEN = 0;
    for (i = 0; i <= 19; i++)
        if (!fn || JOB_FN(i) == fn) {
            MEM16(JOBS + i * 8 + 4) = -1;
            r = 0;
        }
    JOBS_OPEN = -1;
    return r;
}

/* the running jobs of a level (the level byte of their priority) called in order. Level 0x100 is the sync pass:
 * entered again while running, in debug mode it stops with "Caution!! Re-Entry SyncJob!!" and the job's address */
ORIG(0x06010E00) void s1st_jobs_run(s32 level)
{
    s32 i;
    if (level == 0x100) {
        if (JOBS_SYNC && DEBUG_ON) {
            s1st_print_str(0x06010DE0, s1st_text_cell(10, 12));
            s1st_print_hex(MEM32(0x06022574), s1st_text_cell(10, 13));
            for (;;)
                ;
        }
        JOBS_SYNC = 1;
    }
    if (JOBS_OPEN == -1)
        for (i = 0; i <= 19; i++)
            if (JOB_FN(i) && (JOB_LEVEL(i) & 0xFF00) == level && JOB_STATE(i) == -1) {
                if (level == 0x100)
                    MEM32(0x06022574) = JOB_FN(i);
                ((void (*)(void))JOB_FN(i))();
            }
    if (level == 0x100)
        JOBS_SYNC = 0;
}

#define s1st_114E4          CALLF(FN(0x060114E4), void, (void))        /* the pad's edges and repeat */
ORIG(0x06013EB0) void s1st_fade_job(void);
#define s1st_13EB0          s1st_fade_job
ORIG(0x06013E7C) void s1st_gou_flush(void);
#define s1st_13E7C          s1st_gou_flush
ORIG(0x06016FB8) void s1st_dmaq_flush(void);
#define s1st_16FB8          s1st_dmaq_flush
#define s1st_17CA8          CALLF(FN(0x06017CA8), void, (s32))         /* a sound channel stopped */
ORIG(0x06014FE8) void s1st_dsp_halt(void);
#define s1st_14FE8          s1st_dsp_halt

/* the frame's interrupt work: the frame count up; the pad from SGL's first peripheral record (a digital pad or the
 * 3D pad, whose stick gives the directions when none is pressed; its raw bytes kept at 0x06023AC1, 0x06023A90,
 * 0x06023AC0, 0x06023B14), the second pad from port 2; the pad's edges (0x060114E4), the level-0 jobs, the texture
 * and VDP queues, the sound every other frame; the scroll values from SGL's work area; the CD's interrupt; A+B+C+
 * Start held after A+B+C ... a soft reset (the sound channels stopped, the game's reset function or the BIOS's) */
ORIG(0x06010EDC) void s1st_frame_irq(void)
{
    u8 *p;
    u16 pad = 0;
    u32 sh, v;
    u32 (*fn)(void);
    s32 i;
    FRAMES++;
    MEM8(0x06023AC3) = 0;
    p = (u8 *)MEM32(0x06004F18);
    if (p[0] == 2 || p[0] == 22) {
        pad = (u16)~MEM16(p + 2);
        MEM8(0x06023AC1) = p[8];
        MEM8(0x06023A90) = p[9];
        MEM8(0x06023AC0) = p[10];
        MEM8(0x06023B14) = p[11];
        if (p[0] == 22) {
            MEM8(0x06023AC3) = 1;
            if (!(pad & 0xF000)) {
                if (p[8] <= 63)
                    pad |= 0x4000;
                else if (p[8] > 0xC0)
                    pad |= 0x8000;
                if (p[9] <= 63)
                    pad |= 0x1000;
                else if (p[9] > 0xC0)
                    pad |= 0x2000;
            }
        }
        MEM16(0x06022578) = ~MEM16(p + 2);
    }
    PAD_HOLD = pad;
    MEM16(0x060214BA) = ~MEM16(MEM32(0x06004F18) + 0x16A);
    s1st_114E4();
    s1st_jobs_run(0);
    s1st_13EB0();
    s1st_13E7C();
    s1st_16FB8();
    if (FRAMES & 1)
        s1st_sound_pump();
    sh = MEM8(0x060FFCAC);
    MEM32(0x06023A18) = s1st_shr(MEM32(0x060FFC68), sh) + 0x1000;
    v = MEM32(0x060FFC68);
    MEM32(0x06023A20) = s1st_shr(v, sh) + 0x10000;
    MEM32(0x06023A14) = (MEMS16(0x060FFC70) << 16) + s1st_shr(v, sh);
    MEM32(0x06023AEC) = v;
    if (s1st_19304() & 32)
        ((void (*)(void))MEM32(0x0600026C))();
    if (MEM32(0x0602152C) && MEM8(0x06021525)) {
        if (PAD_HOLD == 0x0F00) {
            if (MEM8(0x06024600) != 1) {
#if OPT_FIRST_PERSON_VIEW
                MEM8(FPV_STATE) = 0;        /* the field's first person off: a soft reset skips the logo copy that clears it */
#endif
                for (i = 0; i <= 7; i++)
                    s1st_17CA8((u8)i);
                s1st_14FE8();
                fn = (u32 (*)(void))MEM32(0x060214C8);
                if (!fn)
                    ((void (*)(void))MEM32(0x0600026C))();
                else {
                    MEM32(0x060214C8) = 0;
                    MEM8(0x060214D0) = 1;
                    fn();
                }
            }
        } else if (PAD_HOLD != 0x0700)
            MEM32(0x0602152C) = 0;
    } else if (PAD_HOLD == 0x0700)
        MEM32(0x0602152C) = 1;
    if (!MEM32(0x0600433C))
        MEM32(0x0600433C) = FN(0x06011CA0);
}

#define s1st_05544          CALLF(FN(0x06005544), void, (u32, u32))    /* SGL */
#define s1st_20D14          CALLF(FN(0x06020D14), void, (void))
ORIG(0x06012724) void s1st_sound_lock(void);
#define s1st_12724          s1st_sound_lock
ORIG(0x0601706C) void s1st_clear_words(u32, s32);   /* n longs cleared */
ORIG(0x06010758) void s1st_hw_init(void);
#define s1st_10758          s1st_hw_init
ORIG(0x06010844) void s1st_display_init(void);
#define s1st_10844          s1st_display_init
ORIG(0x06011B54) s32 s1st_cd_init(void);
#define s1st_11B54          s1st_cd_init
#define s1st_int_func       CALLF(FN(0x0600D288), void, (u32))         /* SGL: the frame interrupt's function */
ORIG(0x0601249C) s32 s1st_load_cb_file(s32, u32, u32, u32);
ORIG(0x060124BC) s32 s1st_queue_load(s32, u32);
ORIG(0x0601252C) s32 s1st_sound_init(void);
#define s1st_1252C          s1st_sound_init
ORIG(0x060124F4) s32 s1st_load_file(s32, u32);
#define x002_reset          CALLF(0x0602A078, void, (void))        /* X002: the game state reset */

/* the level-0x100 job the boot adds: SGL's scroll for 0x060214D4 from 0x06023A18 */
ORIG(0x06010160) void s1st_10160(void)
{
    s1st_05544(0x060214D4, MEM32(0x06023A18));
}

/* the callback of the boot's first file (0x19E into VDP1 RAM): the job above added */
ORIG(0x06010180) void s1st_10180(void)
{
    s1st_task_add(FN(0x06010160), 0x100);
}

/* the program's main: the BSS (0x06022570-0x06029E2F) cleared, the debug byte and two flags off, 0x06021525 on;
 * the sound set up, X002's area (to 0x060C0000) and low RAM's first 1 MB cleared, the hardware and the CD set up,
 * the jobs cleared and the frame interrupt set (0x06010EDC); file 0x19E to VDP1 RAM (adding the scroll job when
 * loaded), 0xB2 to VDP2 RAM, the resident modules queued (X002, X003, X005, X006, 0x1DF at 0x06078000), 0x314 loaded
 * to low RAM, the game state reset; X001 loaded and run. The soft reset comes here too (s1st_restart jumps to the entry
 * 0x06004000, which jumps here). OPT DEBUG_PAD1 (the Tweak Retail debug mode; the owner, 15 Dec 2026): the debug byte and
 * the load display set to 1 where the original clears them, as the pad code in Gabriel's room sets them (its SGL call and
 * sound not made), so debug mode is on from power-on and after every reset with no code entered */
ORIG(0x0601019C) void s1st_main(void)
{
    u8 *p;
    s1st_20D14();
    for (p = (u8 *)0x06022570; p < (u8 *)0x06029E30; p++)
        *p = 0;
    MEM8(0x06023A1E) = OPT(DEBUG_PAD1) ? 1 : 0;         /* the debug byte (options.h DEBUG_PAD1: on from power-on) */
    MEM8(0x06023B15) = 0;
    MEM8(0x06023AC2) = OPT(DEBUG_PAD1) ? 1 : 0;         /* the load display (DEBUG_PAD1: on, as the pad code sets it) */
    MEM8(0x06021525) = 1;
    s1st_12724();
    s1st_clear_words(0x0602A000, (0x060C0000 - 0x0602A000) / 4);
    s1st_clear_words(0x00200000, 0x40000);
    s1st_10758();
    s1st_10844();
    s1st_11B54();
    s1st_callbacks_reset();
    s1st_int_func(FN(0x06010EDC));
    s1st_load_cb_file(0x19E, 0x25C20000, FN(0x06010180), 0);
    s1st_queue_load(0xB2, 0x25E40000);
    s1st_1252C();
    s1st_queue_load(0x1C5, 0x0602A000);
    s1st_queue_load(0x1C6, 0x06036800);
    s1st_queue_load(0x1C8, 0x0603C900);
    s1st_queue_load(0x1C9, 0x06043D00);
    s1st_queue_load(0x1DF, 0x06078000);
    s1st_load_file(0x314, 0x00200000);
    x002_reset();
    s1st_load_file(0x1C4, 0x060F6000);
    ((void (*)(void))0x060F6000)();
}

/* its argument */
ORIG(0x06010328) s32 s1st_identity(s32 v)
{
    return v;
}

/* 0x06024332 up by 0x100 */
ORIG(0x0601032C) void s1st_1032C(void)
{
    MEM16(0x06024332) += 0x100;
}

/* SCSP's 0x25F80002 read; 0x06024330 = 0x06024332 | the low byte of SCSP's 0x25F8000A */
ORIG(0x06010340) void s1st_10340(void)
{
    volatile u16 t = MEM16(0x25F80002);
    (void)t;
    MEM16(0x06024330) = MEM16(0x06024332) | (u8)MEM16(0x25F8000A);
}

/* the SCU DSP stopped, its program filled with END (0xF0000000) and its data RAM cleared; its control word kept at
 * 0x06022570; 0x06021518 cleared, 0x06014FE8 run, 0x06021516 cleared */
ORIG(0x06010370) void s1st_dsp_reset(void)
{
    s32 i;
    MEM32(0x25FE0080) = 0;
    for (i = 0; i <= 0xFF; i++)
        MEM32(0x25FE0084) = 0xF0000000;
    for (i = 0; i <= 0xFF; i++) {
        MEM32(0x25FE0088) = i;
        MEM32(0x25FE008C) = 0;
    }
    MEM32(0x06022570) = MEM32(0x25FE0080);
    MEM32(0x06021518) = 0;
    s1st_14FE8();
    MEM16(0x06021516) = 0;
}

/* 0x06021518 replaced; its old value */
ORIG(0x060103E0) u32 s1st_103E0(u32 v)
{
    u32 old = MEM32(0x06021518);
    MEM32(0x06021518) = v;
    return old;
}

#define s1st_20B18          CALLF(FN(0x06020B18), void, (s32, u32, s32))
ORIG(0x06016FAC) void s1st_dmaq_reset(void);
#define s1st_16FAC          s1st_dmaq_reset
ORIG(0x060172DC) s32 s1st_int_set(s32, u32);   /* an interrupt's function set */
#define BIOS_SCU_MASK       (*(void (**)(s32, s32))0x06000344)     /* the BIOS: SCU interrupt mask changed */
#define BIOS_SET_VECTOR     (*(void (**)(s32, u32))0x06000310)     /* the BIOS: an exception's handler set */

/* the SCU DSP started on a program address (unless one runs, 0x06021516: 1); "What's ?" on the debug layer while
 * it is still busy; 0 */
ORIG(0x060104E4) s32 s1st_dsp_start(u32 pc)
{
    if (MEM16(0x06021516))
        return 1;
    while (MEM32(0x25FE0080) & 0x08010000)
        s1st_print_str(0x060104D8, s1st_text_cell(10, 12));
    MEM32(0x25FE0080) = pc | 0x8000;
    MEM16(0x06021516) = 1;
    MEM32(0x25FE0080) = 0x10000;
    return 0;
}

/* the exception screens: the return address in hex, the message, a stop */
__attribute__((noreturn)) ORIG(0x0601056C) void s1st_exc_address(void)
{
    s1st_print_hex((u32)__builtin_return_address(0), s1st_text_cell(32, 2));
    s1st_print_str(0x0601055C, s1st_text_cell(0, 2));
    for (;;)
        ;
}

__attribute__((noreturn)) ORIG(0x060105B8) void s1st_exc_dma(void)
{
    s1st_print_hex((u32)__builtin_return_address(0), s1st_text_cell(32, 2));
    s1st_print_str(0x060105A4, s1st_text_cell(0, 2));
    for (;;)
        ;
}

__attribute__((noreturn)) ORIG(0x06010610) void s1st_exc_general(void)
{
    s1st_print_hex((u32)__builtin_return_address(0), s1st_text_cell(32, 2));
    s1st_print_str(0x060105F0, s1st_text_cell(0, 2));
    for (;;)
        ;
}

__attribute__((noreturn)) ORIG(0x06010664) void s1st_exc_slot(void)
{
    s1st_print_hex((u32)__builtin_return_address(0), s1st_text_cell(32, 2));
    s1st_print_str(0x06010648, s1st_text_cell(0, 2));
    for (;;)
        ;
}

__attribute__((noreturn)) ORIG(0x060106B4) void s1st_exc_matrix(void)
{
    s1st_print_hex((u32)__builtin_return_address(0), s1st_text_cell(32, 2));
    s1st_print_str(0x0601069C, s1st_text_cell(0, 2));
    for (;;)
        ;
}

/* the slave code's hook (the word at 0x06015A70) replaced, its first value kept at 0x0602151C */
ORIG(0x060106EC) void s1st_hook_set(u32 v)
{
    if (!MEM32(0x0602151C))
        MEM32(0x0602151C) = MEM32(0x06015A70);
    MEM32(0x06015A70) = v;
}

/* the hook's first value put back */
ORIG(0x06010708) void s1st_hook_reset(void)
{
    if (MEM32(0x0602151C))
        MEM32(0x06015A70) = MEM32(0x0602151C);
}

/* two words of the slave code set (0x06015BB4 0x179E, 0x06015BB0 0x0868) and VDP1 RAM 0x25C0BCF0-0x25C0BCFF
 * filled with v in both halves */
ORIG(0x06010724) void s1st_10724(u32 v)
{
    u32 w = v << 16 | v;
    MEM16(0x06015BB4) = 0x179E;
    MEM16(0x06015BB0) = 0x0868;
    MEM32(0x25C0BCF0) = w;
    MEM32(0x25C0BCF4) = w;
    MEM32(0x25C0BCF8) = w;
    MEM32(0x25C0BCFC) = w;
}

/* the hardware set up: an SGL word, 0x06020B18, the DSP reset, 0x06016FAC, the slave code's words and hook; the
 * interrupt functions (67: 0x0601032C, 77: 0x06010340, 69: 0x060103EC), the SCU timers, the SCU interrupt mask, and
 * the exception screens on vectors 4, 6, 9, 10 and 32 */
ORIG(0x06010758) void s1st_hw_init(void)
{
    MEM32(0x0600D788) = 0x80008000;
    s1st_20B18(WIDE_MODE, MEM32(0x06021924), -2);       /* OPT_WIDESCREEN_352: mode 5, 352 x 240 (widescreen.h) */
    s1st_dsp_reset();
    s1st_16FAC();
    s1st_10724(0);
    s1st_hook_reset();
    s1st_int_set(67, FN(0x0601032C));
    MEM32(0x25FE0090) = 0;
    MEM32(0x25FE0098) = 0x101;
    BIOS_SCU_MASK(-9, 0);
    s1st_int_set(77, FN(0x06010340));
    s1st_int_set(69, FN(0x060103EC));
    BIOS_SCU_MASK((s16)0xDFDF, 0);
    BIOS_SET_VECTOR(4, FN(0x06010610));
    BIOS_SET_VECTOR(6, FN(0x06010664));
    BIOS_SET_VECTOR(9, FN(0x0601056C));
    BIOS_SET_VECTOR(10, FN(0x060105B8));
    BIOS_SET_VECTOR(32, FN(0x060106B4));
}

/* SGL's display functions the set-up calls (some are entries partway into SGL's routines) */
#define s1st_DEC0           CALLF(FN(0x0600DEC0), void, (u32))
#define s1st_DED0           CALLF(FN(0x0600DED0), void, (u32, s32))
#define s1st_dma            CALLF(FN(0x0600DEDC), void, (u32, u32, u32, s32))
#define s1st_16ED4          CALLF(FN(0x06016ED4), void, (u32, u32, s32))
#define s1st_CFA8           CALLF(FN(0x0600CFA8), void, (s32, s32, u32))
#define s1st_DF7C           CALLF(FN(0x0600DF7C), void, (u32))
#define s1st_DFEC           CALLF(FN(0x0600DFEC), void, (u32))
#define s1st_E06C           CALLF(FN(0x0600E06C), void, (s32))
#define s1st_E078           CALLF(FN(0x0600E078), void, (u32, s32))
#define s1st_E0EC           CALLF(FN(0x0600E0EC), void, (s32))
#define s1st_E0FC           CALLF(FN(0x0600E0FC), void, (u32, s32))
#define s1st_E158           CALLF(FN(0x0600E158), void, (s32))
#define s1st_E16C           CALLF(FN(0x0600E16C), void, (s32, s32))
#define s1st_E178           CALLF(FN(0x0600E178), void, (s32, s32))
#define s1st_E184           CALLF(FN(0x0600E184), void, (s32, s32))
#define s1st_E19A           CALLF(FN(0x0600E19A), void, (s32, s32))
#define s1st_E274           CALLF(FN(0x0600E274), void, (s32))
#define s1st_E280           CALLF(FN(0x0600E280), void, (s32))
#define s1st_E28C           CALLF(FN(0x0600E28C), void, (s32))
#define s1st_E29C           CALLF(FN(0x0600E29C), void, (s32))
#define s1st_E2AC           CALLF(FN(0x0600E2AC), void, (s32))
#define s1st_E2B8           CALLF(FN(0x0600E2B8), void, (u32, u32, u32, u32))
#define s1st_E368           CALLF(FN(0x0600E368), void, (u32, u32, u32, u32))
#define s1st_E41C           CALLF(FN(0x0600E41C), void, (u32, u32, u32, u32))
#define s1st_E4CC           CALLF(FN(0x0600E4CC), void, (u32, u32, u32, u32))
#define s1st_E1C8           CALLF(FN(0x0600E1C8), void, (u32, s32, s32))
#define s1st_E1D0           CALLF(FN(0x0600E1D0), void, (u32, s32, s32))
#define s1st_E1D8           CALLF(FN(0x0600E1D8), void, (u32, s32, s32))
#define s1st_E1E4           CALLF(FN(0x0600E1E4), void, (u32, s32, s32))
#define s1st_E580           CALLF(FN(0x0600E580), void, (s32))
#define s1st_E590           CALLF(FN(0x0600E590), void, (s32))
#define s1st_E59C           CALLF(FN(0x0600E59C), void, (s32, s32))
#define s1st_E5A8           CALLF(FN(0x0600E5A8), void, (s32))
#define s1st_E5BC           CALLF(FN(0x0600E5BC), void, (s32))
#define s1st_E5CC           CALLF(FN(0x0600E5CC), void, (s32, s32))
#define s1st_E5DC           CALLF(FN(0x0600E5DC), void, (s32, s32))
#define s1st_A2A0           CALLF(FN(0x0600A2A0), void, (s32))
#define s1st_E5EC           CALLF(FN(0x0600E5EC), void, (s32, s32, s32, s32, s32, u32, u32))   /* the projection window */
#define s1st_CCD4           CALLF(FN(0x0600CCD4), void, (s32, s32, u32, u32))   /* the 3D window (x0, y0, x1, y1) */
#define s1st_CB28           CALLF(FN(0x0600CB28), void, (s32, s32))
#define s1st_E6BC           CALLF(FN(0x0600E6BC), void, (s32))
#define s1st_E6E8           CALLF(FN(0x0600E6E8), void, (void))
ORIG(0x06013814) void s1st_tex_reset(s32);
#define s1st_13814          s1st_tex_reset
ORIG(0x06014260) void s1st_fade_in(u32, s32);

/* the display set up through SGL: VDP2's colour RAM and VRAM cleared (DMA from a zero word at 0x060B0000), VDP1's
 * VRAM after its first command, 0x060214F4's 34 words to colour RAM; the scroll screens' maps, character and
 * priority settings, the line and back screens, the window (0, 8)-(0x13F, 0xE7), the debug text's colours, a fade in */
ORIG(0x06010844) void s1st_display_init(void)
{
    s1st_DEC0(0x001F0000);
    s1st_DED0(0x25E59E00, 0);
    MEM32(0x060B0000) = 0;
    s1st_dma(0x060B0000, 0x25F00000, 0x1000, 17);
    s1st_dma(0x060B0000, 0x25E00000, 0x80000, 17);
    s1st_dma(0x060B0000, 0x25C00100, 0x7FF00, 17);
    s1st_16ED4(0x060214F4, 0x25F00000, 34);
    MEM16(0x060FFCCE) = 0x1307;
    s1st_CFA8(16, 2, 0);
    s1st_DF7C(0x25E3FE00);
    s1st_DFEC(0x25E20000);
    s1st_E06C(0);
    s1st_E078(0x25E20000, 97);
    s1st_E0EC(0);
    s1st_E0FC(0x25E20000, 97);
    s1st_E158(2);
    s1st_E16C(16, 0);
    s1st_E178(16, 0);
    s1st_E184(16, 0);
    s1st_E19A(16, 0);
    s1st_E274(0);
    s1st_E280(0);
    s1st_E28C(0);
    s1st_E29C(0);
    s1st_E2AC(4);
    s1st_E2B8(0x5C000, 0x5C000, 0x5C000, 0x5C000);
    s1st_E368(0x5A000, 0x5A000, 0x5A000, 0x5A000);
    s1st_E41C(0x58000, 0x58000, 0x58000, 0x58000);
    s1st_E4CC(0x58000, 0x58000, 0x58000, 0x58000);
    s1st_E1E4(0x60000, 0, 0xC000);
    s1st_E1C8(0x42000, 0, 0xC000);
    s1st_E1D0(0x40000, 0, 0xC000);
    s1st_E1D8(0x40000, 0, 0xC000);
    s1st_E580(0x400);
    s1st_E590(82);
    s1st_E59C(0, 8);
    s1st_E59C(-8, 24);
    s1st_E5A8(2);
    s1st_E5BC(0);
    s1st_E5CC(0, 0xFFFC0000);
    s1st_E5DC(0xFFFF0000, 0xFFFB0000);
    MEM16(0x060FFDAE) = 0x3F0;
    MEM16(0x060FFDA4) = 0x7000;
    MEM32(0x060FFDB0) = 0x04020303;
    MEM32(0x060FFDB4) = 0;
    MEM32(0x060FFDB8) = 0x04010005;
    MEM32(0x060FFDBC) = 0x10000;
    s1st_A2A0(23);
    s1st_13814(-1);
    s1st_E5EC(0, 8, WIDE_X1, 0xE7, 0x1000, WIDE_CX, 120);     /* 0x13F, 0xA0; OPT_WIDESCREEN_352 0x15F, 0xB0 */
    s1st_CCD4(0, 8, WIDE_X1, 0xE7);
    if (WIDE_352)
        MEM16(0x060FFD84) = WIDE_SPAN_MAX - 2;              /* VDP2 W0's end (SGL's register image +0xC4): 638 -> 702 */
    s1st_CB28(5, 12);
    s1st_CB28(1, 12);
    s1st_E6BC(2);
    MEM32(0x0601621C) = 0;
    s1st_DEC0(31);
    MEM16(0x0602194C) = 0;
    MEM16(0x0602194E) = 0;
    MEM16(0x06021950) = 0;
    MEM16(0x06021952) = 0;
    MEM16(0x06021954) = 0;
    MEM16(0x06021956) = 0;
    s1st_fade_in(31, 1);
    MEM8(0x06023B15) = 0;
    s1st_E6E8();
}

#define s1st_09D0C          CALLF(FN(0x06009D0C), void, (s32, s32))    /* SGL */
#define s1st_E722           CALLF(FN(0x0600E722), void, (void))        /* SGL: the frame's synch */
#define s1st_slave_func     CALLF(FN(0x0600E86C), void, (u32, s32))    /* SGL: a function run on the slave CPU */
#define s1st_11564          CALLF(FN(0x06011564), void, (void))
#define PAD_RAW             MEM16(0x06022578)       /* the pad as read, every button */
#define LOAD_SHOW           MEM8(0x06023AC2)        /* the debug load display on */
#define PAUSED              MEM8(0x06023B15)        /* the debug frame-step pause */

/* the slave CPU's start: its status register cleared but for the interrupt mask */
ORIG(0x06011188) void s1st_slave_sr(void)
{
    u32 sr;
    SF3_SR_GET(sr);
    sr &= 0xF0;
    SF3_SR_SET_PLAIN(sr);
}

/* SGL's work byte 0x060FFC13 */
ORIG(0x06011198) void s1st_11198(u8 v)
{
    MEM8(0x060FFC13) = v;
}

/* nothing (the frame wait's delay) */
ORIG(0x060111A4) void s1st_nothing(void)
{
}

/* the SCSP's two status words shown in hex at a debug cell (the first only read) */
static inline __attribute__((always_inline)) void s1st_show_scsp(u32 cell)
{
    volatile u16 t = MEM16(0x25F80002);
    (void)t;
    s1st_print_hex((u16)(MEM16(0x06024332) | (u8)MEM16(0x25F8000A)), cell);
}

/* n frames waited. Each: in debug mode X+Y+Z pauses (0x06023B15) and while paused the frame waits for a button (X,
 * Y, Z released first): Start goes on, L / R turn the load display (0x06023AC2) on / off; without debug mode L+R
 * held calls SGL 0x06009D0C(3, 0); the level-0x100 jobs; with the load display the SCSP's words and the master's
 * and slave's times ("M:", "s:", "M+S:", "V:", "D:"); the slave CPU waited for; SGL's frame synch; the slave's next
 * pass started (0x06011188), its counter kept at 0x06021530; 0x06011564; both pads' edges (0x060214B0, 0x060214BE) */
ORIG(0x060111C0) void s1st_frame_wait(s32 n)
{
    s32 i, k;
    u16 p;
    for (i = 0; i < n; i++) {
        if (DEBUG_ON) {
            if (PAUSED) {
                MEM8(0x06021970) = 1;
                while (PAD_RAW & 0x70)
                    ;
                while (!MEMS16(0x06022578))
                    ;
                if (PAD_RAW & 0x800)
                    PAUSED = 0;
                if (PAD_RAW & 0x08) {
                    LOAD_SHOW = 1;
                    s1st_09D0C(3, 5);
                }
                if (PAD_RAW & 0x80) {
                    LOAD_SHOW = 0;
                    s1st_09D0C(3, 0);
                }
            } else if ((PAD_RAW & 0x70) == 0x70 && DK_ON(CFG_F_DK_PAUSE))
                PAUSED = 1;
#if CFG_HAS_DK                                      /* (fu3) the forgiving window's count: one of X, Y, Z alone, the frames so far */
            {                                       /* (ag2a) up to DK_WINDOW in flag byte 0x2E's high nibble, the low one kept */
                u32 q = PAD_HOLD & 0x70;
                u8 *c = &CFG_FLAGS[CFG_FB_DKC];
                if (q && !(q & (q - 1))) {
                    if (*c < DK_WINDOW << 4) *c += 0x10;
                } else if (*c & 0xF0)
                    *c &= 0x0F;
            }
#endif
        }
        MEM8(0x06021970) = 0;
        if (!DEBUG_ON && PAD_HOLD == 0x88)
            s1st_09D0C(3, 0);
#ifdef PLATFORM_PC
        sf3_pc_caller_r13 = i;   /* PLATFORM_PC: what effects 31 / 34 read as their caller's r13 (this wait's counter) */
#endif
        s1st_jobs_run(0x100);
        if (LOAD_SHOW) {
            s1st_show_scsp(s1st_text_cell(0, 1));
            s1st_print_str(0x060111A8, s1st_text_cell(3, 1));
            s1st_print_hex((MEM32(0x0601583C | 0x20000000) - MEM32(0x06021530)) >> 7, 0x25E58280);
            s1st_print_str(0x060111AC, 0x25E58286);
        }
        while (MEM32(0x260FFC44) != MEM32(0x260FFC48))
            for (k = 0; k <= 15; k++)
                s1st_nothing();
        if (LOAD_SHOW) {
            s1st_show_scsp(s1st_text_cell(0, 2));
            s1st_print_str(0x060111B0, s1st_text_cell(1, 2));
        }
        MEM16(0x060243E4) = MEM16(0x060FFC74);
        MEM16(0x060243E0) = MEM16(0x060FFC76);
        MEM16(0x060243E2) = MEM16(0x060FFCA4);
#ifdef PLATFORM_PC
        MEM16(0x060FFC88) = (u16)sgl_cap_polys;   /* PLATFORM_PC: the polygon cap variable, not the word */
#else
        MEM16(0x060FFC88) = MEM16(0x06010152);
#endif
        s1st_E722();
        s1st_11198(1);
        s1st_slave_func(FN(0x06011188), 0);
        MEM32(0x06021530) = MEM32(0x0601583C | 0x20000000);
        if (LOAD_SHOW) {
            s1st_print_hex(MEM16(0x06024330), s1st_text_cell(0, 3));
            s1st_print_str(0x060111B8, s1st_text_cell(3, 3));
            s1st_print_hex(MEM16(0x06023B20), s1st_text_cell(0, 4));
            s1st_print_str(0x060111BC, s1st_text_cell(3, 4));
        }
        MEM16(0x06024332) = 0;
        s1st_11564();
        p = PAD_HOLD;
        MEM16(0x060214B0) = (MEM16(0x06021534) ^ p) & p;
        MEM16(0x06021534) = p;
        p = MEM16(0x060214BA);
        MEM16(0x060214BE) = (MEM16(0x06021536) ^ p) & p;
        MEM16(0x06021536) = p;
    }
}

#define PAD_PRESS           MEM16(0x060214AE)       /* the pad: pressed this frame, with repeat */
#define PAD_LAST            MEM16(0x060214B2)       /* the held word last frame */
#define PAD_DIR             MEM16(0x060214B4)       /* the pressed word with one direction kept */
#define PAD_AXIS            MEM16(0x060214B6)       /* the axis that direction came from (0xC000 left/right,
                                                       0x3000 up/down) */
#define PAD_REPEAT          MEMS16(0x060214B8)      /* frames to the next repeat */
#define s1st_17AF8          CALLF(FN(0x06017AF8), void, (void))
ORIG(0x060150CC) void s1st_task_off(void);
#define s1st_C90C           CALLF(FN(0x0600C90C), void, (void))        /* SGL */

/* the pad's press word from the interrupt: a new set of buttons at once (repeat -1), none (repeat 20); the held word
 * kept; the second pad's words copied */
ORIG(0x060114E4) void s1st_pad_press(void)
{
    u16 p = PAD_HOLD;
    s16 t;
    if (!p) {
        MEM16(0x060214B8) = 20;
        PAD_PRESS = p;
    } else if (p == PAD_LAST) {
        t = PAD_REPEAT;
        if (t > 0)
            MEM16(0x060214B8) = t - 1;
    } else {
        MEM16(0x060214B8) = -1;
        PAD_PRESS = p;
    }
    PAD_LAST = PAD_HOLD;
    MEM16(0x060214BC) = MEM16(0x060214BE);
    MEM16(0x060214C2) = MEM16(0x060214BE);
    MEM16(0x060214C0) = MEM16(0x060214BA);
}

/* nothing */
ORIG(0x06011560) void s1st_11560(void)
{
}

/* the pad's repeat after the frame: the press word is the held one when the count runs out (then 6 frames to the
 * next, 20 after a fresh press), else nothing; one direction kept of two pressed (the axis not pressed before), the
 * first axis of three, none of four */
ORIG(0x06011564) void s1st_pad_repeat(void)
{
    s16 t = PAD_REPEAT;
    u16 press, v, keep = 0;
    s32 n;
    if (t > 0)
        PAD_PRESS = 0;
    else {
        PAD_PRESS = PAD_HOLD;
        MEM16(0x060214B8) = t ? 20 : 6;
    }
    press = PAD_PRESS;
    if (!press) {
        PAD_DIR = 0;
        return;
    }
    n = (press & 0x1000) ? 1 : 0;
    if (press & 0x2000)
        n++;
    if (press & 0x4000)
        n++;
    if (press & 0x8000)
        n++;
    PAD_DIR = press;
    switch (n) {
    case 0:
        PAD_AXIS = 0xC000;
        return;
    case 1:
        PAD_AXIS = PAD_PRESS & 0xF000;
        return;
    case 2:
        v = PAD_DIR;
        if (!(PAD_AXIS & v))
            PAD_AXIS = 0xC000;
        PAD_DIR = ~PAD_AXIS & v;
        return;
    case 3:
        v = PAD_AXIS;
        if (v & 0xC000)
            keep = 0xC000;
        if (v & 0x3000)
            keep = 0x3000;
        PAD_AXIS = ~keep & PAD_PRESS;
        PAD_DIR = ~keep & PAD_DIR;
        return;
    }
    PAD_AXIS = 0xC000;
    PAD_DIR = press & 0x0FFF;
}

/* a restart: the jobs cleared, the SCU's interrupts masked, interrupt 69's function cleared, the sound system and
 * the jobs off, the DSP stopped, VDP1's VRAM cleared, SGL's 0x0600C90C; the DSP waited for; the boot entry run */
ORIG(0x06011684) void s1st_restart(void)
{
    volatile u32 t;
    s1st_callbacks_reset();
    BIOS_SCU_MASK(-1, 32);
    s1st_int_set(69, 0);
    s1st_17AF8();
    s1st_task_off();
    MEM32(0x25FE0080) = 0;
    MEM32(0x060B0000) = 0;
    s1st_dma(0x060B0000, 0x25C80000, 0x3C000, 17);
    s1st_C90C();
    do
        t = MEM32(0x25FE0080);
    while (t & 0x08010000);
    ((void (*)(void))0x06004000)();
}

/* VDP1's frame-buffer word 0x25CBC408 0xFB00 for a frame, then 0xFB01 */
ORIG(0x06011718) void s1st_11718(void)
{
    MEM16(0x25CBC408) = 0xFB00;
    s1st_frame_wait(1);
    MEM16(0x25CBC408) = 0xFB01;
}

ORIG(0x060142E8) void s1st_debug_print(u32, s32, s32);   /* (text, x, y); only in debug mode */
#define FB_PAGE             MEM16(0x25CBC408)       /* VDP1's frame buffer page word: 0xFB00 or 0xFB01 */
#define FBC_OFF0            MEM32(0x06021538)       /* the copy: its first part's offset, buffer, size */
#define FBC_BUF0            MEM32(0x06021540)
#define FBC_SIZE0           MEM32(0x0602257C)
#define FBC_OFF1            MEM32(0x0602153C)       /* its second part's */
#define FBC_BUF1            MEM32(0x06021544)
#define FBC_SIZE1           MEM32(0x06022580)
#define FBC_LEFT            MEMS32(0x06022584)      /* parts still to copy */
#define FBC_DIR             MEM32(0x06022588)       /* 0: into the frame buffer, else out of it */

/* size bytes between a buffer and VDP1's frame buffer (from 0x25C80280 + offset: rows of 0x180 bytes, 0x400
 * apart), in words: into the frame buffer, or out of it when to_ram; 0. OPT_WIDESCREEN_352: the screen is drawn to x 351,
 * so the store is x 352-511 (from 0x25C802C0: rows of WIDE_FB_ROW = 0x140 bytes; the 352 study's layout, tools/cc_fb.py) */
ORIG(0x06011740) s32 s1st_fb_copy(s32 off, u32 *buf, s32 size, s32 to_ram)
{
    u32 *fb = (u32 *)(off + 0x25C80280);
    s32 col = off - ((off / 6) >> 6) * 0x180;
    u32 i, n;
    if (WIDE_352) {
        for (col = off % WIDE_FB_ROW, off /= WIDE_FB_ROW; size > 0; size -= n, off++, col = 0) {
            fb = (u32 *)(0x25C80000 + WIDE_W * 2 + off * 0x400 + col);
            n = WIDE_FB_ROW - col;
            if ((s32)n > size)
                n = size;
            for (i = 0; i < n / 4; i++)
                if (to_ram)
                    *buf++ = *fb++;
                else
                    *fb++ = *buf++;
        }
        return 0;
    }
    if (!to_ram) {
        if (col) {
            n = (u32)(0x180 - col) >> 2;
            for (i = 0; i < n; i++)
                *fb++ = *buf++;
            size = size - 0x180 + col;
            fb = (u32 *)((u32)fb + 0x280);
        }
        for (; size > 0x17F; size -= 0x180, fb = (u32 *)((u32)fb + 0x280))
            for (i = 0; i <= 95; i++)
                *fb++ = *buf++;
        if (size)
            for (i = 0, n = size / 4; i < n; i++)
                *fb++ = *buf++;
    } else {
        if (col) {
            n = (u32)(0x180 - col) >> 2;
            for (i = 0; i < n; i++)
                *buf++ = *fb++;
            size = size - 0x180 + col;
            fb = (u32 *)((u32)fb + 0x280);
        }
        for (; size > 0x17F; size -= 0x180, fb = (u32 *)((u32)fb + 0x280))
            for (i = 0; i <= 95; i++)
                *buf++ = *fb++;
        if (size)
            for (i = 0, n = size / 4; i < n; i++)
                *buf++ = *fb++;
    }
    return 0;
}

/* a copy between a buffer and the frame buffer (offset + size up to 0x30000; -1 past it) done over the frames: the
 * part below 0x18000 while page 0xFB00 shows, the rest while 0xFB01 shows (the job 0x060119B8), waited for 30 frames
 * at most; 0, or -1 when it didn't finish */
ORIG(0x06011878) s32 s1st_fb_copy_start(s32 off, u32 buf, s32 size, u32 dir)
{
    s32 frames = 0, r = 0, first;
    if (off + size > WIDE_FB_PAGE * 2)                   /* 0x30000; OPT_WIDESCREEN_352: pages of 0x14000 (x 352-511) */
        return -1;
    if (off > WIDE_FB_PAGE - 1) {
        FBC_SIZE0 = 0;
        FBC_OFF1 = off - WIDE_FB_PAGE;
        FBC_BUF1 = buf;
        FBC_SIZE1 = size;
        MEM32(0x06022584) = 1;
    } else if (off + size <= WIDE_FB_PAGE) {
        FBC_SIZE1 = 0;
        FBC_OFF0 = off;
        FBC_BUF0 = buf;
        FBC_SIZE0 = size;
        MEM32(0x06022584) = 1;
    } else {
        FBC_OFF0 = off;
        FBC_BUF0 = buf;
        first = WIDE_FB_PAGE - off;
        FBC_SIZE0 = first;
        FBC_OFF1 = 0;
        FBC_BUF1 = buf + first;
        FBC_SIZE1 = size - first;
        MEM32(0x06022584) = 2;
    }
    FBC_DIR = dir;
    s1st_task_add(FN(0x060119B8), 120);
    while (FBC_LEFT > 0) {
        s1st_frame_wait(1);
        if (++frames > 30) {
            r = -1;
            break;
        }
    }
    s1st_task_remove(FN(0x060119B8));
    return r;
}

/* the copy's job: the part for the page showing copied ("PageChanged fb00!" / "fb01!" when the page changed during
 * it, "FBCOPY PID ERROR" for neither page), that part marked done; the job removed when none is left */
ORIG(0x060119B8) void s1st_fb_copy_job(void)
{
    s32 r;
    if (FB_PAGE == 0xFB00) {
        if (!FBC_SIZE0)
            goto end;
        r = s1st_fb_copy(FBC_OFF0, (u32 *)FBC_BUF0, FBC_SIZE0, FBC_DIR);
        if (FB_PAGE != 0xFB00) {
            s1st_debug_print(0x0601197C, 10, 7);
            goto end;
        }
        if (!r) {
            FBC_SIZE0 = 0;
            MEM32(0x06022584) = FBC_LEFT - 1;
        }
    } else if (FB_PAGE == 0xFB01) {
        if (!FBC_SIZE1)
            goto end;
        r = s1st_fb_copy(FBC_OFF1, (u32 *)FBC_BUF1, FBC_SIZE1, FBC_DIR);
        if (FB_PAGE != 0xFB01) {
            s1st_debug_print(0x06011990, 10, 8);
            goto end;
        }
        if (!r) {
            FBC_SIZE1 = 0;
            MEM32(0x06022584) = FBC_LEFT - 1;
        }
    } else
        s1st_debug_print(0x060119A4, 10, 10);
end:
    if (FBC_LEFT <= 0)
        s1st_task_remove(FN(0x060119B8));
}

#define gfs_open            CALLF(FN(0x06019BE8), s32, (s32))          /* GFS: a file opened by id, its handle */
#define gfs_close           CALLF(FN(0x06019C98), void, (s32))         /* GFS: a file closed */
#define gfs_init            CALLF(FN(0x06019828), s32, (s32, u32, u32))   /* GFS: the file system set up */
#define gfs_1A344           CALLF(FN(0x0601A344), void, (s32))         /* GFS: a file's reading stopped */
#define BIOS_RESET          (*(void (**)(void))0x0600026C)          /* the BIOS: back to the system menu */

/* a file opened by its id: GFS's handle */
ORIG(0x06011AA8) s32 s1st_11AA8(s32 id)
{
    return gfs_open(id);
}

/* the CD error screen: the debug text layer cleared, "CD READ ERROR!" and "PLEASE CHECK CD AND PICKUP LENS.", the
 * layer shown; 0x06021550 set */
ORIG(0x06011AF0) void s1st_cd_error(void)
{
    MEM8(0x06021550) = 1;
    s1st_clear_words(0x25E58000, 0x800);
    s1st_print_str(0x06011ABC, s1st_text_cell(2, 2));
    s1st_print_str(0x06011ACC, s1st_text_cell(2, 4));
    s1st_09D0C(3, 5);
}

/* THE CARTRIDGE'S SET-UP, shared (6 Dec 2026, cart2): every cartridge user (RAMCART_CACHE, SPECIALS_CART, BANK_DIR_ON_CART,
 * CART_CODE) is made ready by one routine, once at the boot (s1st_cd_init, before GFS: the directory table may sit there too).
 * Sega's Saturn Technical Bulletin 47, "Extended RAM cartridge": the ID byte at 0x24FFFFFF reads 0x5C for the 4 MB one (0x5A
 * the 1 MB, anything else none: then NOTHING more is read or written, the empty A-bus is left alone), 1 written as a word to
 * the initialisation address 0x257EFFFE, the A-bus set register 0x25FE00B0 = 0x23301FF0 (CS0 and CS1 only), the refresh
 * register 0x25FE00B8 = 0x13, then a write and read-back at both ends of the map's free top (0x227F0000, 0x227FFFFC: the map
 * of cart_map.h ends there). Returns 1 when the cartridge is ready. The users that cannot work without it check the ID before
 * their own use (BANK_DIR_ON_CART below: the system menu; spec_block_load: no load; CART_CODE_LOAD: no load) and the builder
 * refuses them on the no-cartridge target. UNVERIFIED ON REAL HARDWARE (Beetle needs none of it) */
#define CART_USERS      (OPT_RAMCART_CACHE || OPT_SPECIALS_CART || BANK_DIR_ON_CART || OPT_CART_CODE)
#if CART_USERS
#include "cart_map.h"
/* cart_setup(): cart_map.h */
#endif

#if OPT_RAMCART_CACHE
/* RAMCART_CACHE (options.h; "4MB only"): the CD reads of the load queue served from the 4 MB RAM cartridge after the first
 * time. The cartridge is at A-bus CS0, cache-through 0x22400000-0x227FFFFF; 0x22400000-0x2243FFFF stay the other cartridge
 * users' (BANK_DIR_CART, the Extended specials block); the cache is 0x22440000-0x227EFFFF:
 *   header 0x22440000: +0 magic, +4 next data address (the write point), +8 next entry slot, +12 the cached read being
 *     copied (its record's address, 0 none), +16 its source, +20 its destination, +24 bytes left, +28 its total,
 *     +32 hits, +36 fills, +40 bytes served, +44 bytes filled (counters, for the measurements), +0x60 the pending
 *     read-ahead of each load slot {byte offset, bytes asked, -} x 8 (12 bytes each, to 0xC0)
 *   entries 0x22440100: 128 x 32 bytes {dir word 0, dir word 1, offset, bytes asked, length, cartridge address, valid, -}
 *   data 0x22442000-0x227EFFFF, written round the ring: a new file goes at the write point (to the start when it does not
 *     fit) and the entries it overwrites are dropped (first in, first out; none over 512 KB; none that a queued read holds)
 * The key is the file's directory entry (its first two words, the disc address and the size: a scenario bank's directory
 * gives other files other extents, so a switch needs no flush) with the read's byte offset and bytes asked. Only reads into
 * work RAM, 4-byte aligned. Not on the cartridge (the ID byte is not 0x5C) or not set up: nothing here runs */
#define RC_ID           MEM8(0x24FFFFFF)           /* the cartridge's ID byte: 0x5A 1 MB, 0x5C 4 MB, else none (Sega ST-TECH 47) */
#define RC_HDR          0x22440000
#define RC_MAGIC        0x52434331                 /* 'RCC1' */
#define RC_W(o)         MEM32(RC_HDR + (o))
#define RC_ENT          (RC_HDR + 0x100)
#define RC_NENT         128
#define RC_DATA         0x22442000
#define RC_END          CART_RC_END                /* 0x227F0000; 0x227DC000 with OPT_EXTENDED_CHARS (cart_map.h: its 80 KB are the characters') */
#define RC_MAXLEN       0x80000
#define RC_CHUNK        0x10000                    /* bytes copied from the cartridge a frame */
#define RC_PF(slot)     (RC_HDR + 0x60 + (slot) - RC_SLOT0)   /* a load slot's pending read-ahead, at the slot's own offset (12 bytes each: no division) */
#define RC_VS           (RC_HDR + 0x1200)          /* 16 virtual read-aheads of 16 bytes: file id + 1, position (bytes), sectors left (-1: to the file's end), the file's disc address */
#define RC_REC(i)       (0x06024400 + (i) * 32)    /* 1ST's read records (the loader's, below) */
#define RC_SLOT0        0x060237E4
#define RC_READY()      (RC_ID == 0x5C && RC_W(0) == RC_MAGIC)
#include "cart_map.h"
_Static_assert(RC_HDR == CART_RC_ADDR && RC_END == CART_RC_END, "the read cache left its range in cart_map.h");

/* the cache emptied, once at the boot after the shared cartridge set-up (cart_setup above) has made the cartridge ready */
static inline __attribute__((always_inline)) void rc_init(void)
{
    u32 i;
    for (i = 0; i < 0x1300; i += 4)
        RC_W(i) = 0;
    RC_W(4) = RC_DATA;
    RC_W(0) = RC_MAGIC;
}
#endif

/* the cartridge made ready (cart_setup), then each user's own start: the read cache emptied. A user that cannot work without
 * the cartridge (CART_ONLY_USERS) cannot go on without it: back to the system menu, as GFS's own failure does (BANK_DIR_ON_CART:
 * GFS's directory table is on the cartridge; the others: their readers would read the empty A-bus, ca4 / skn1: an address error
 * at a special's name mark). CART_ONLY_USERS = the builder's CART_USER_SWITCHES (catalog.py: CART_CODE, CART_CODE_TEST,
 * SPECIALS_CART, BANK_DIR_ON_CART; the Skill Tree, Extended Spells and the test bring CART_CODE in options.h). The read cache
 * alone is NOT one: it checks the ID byte and works without the cartridge */
#define CART_ONLY_USERS (OPT_SPECIALS_CART || BANK_DIR_ON_CART || OPT_CART_CODE || OPT_EXTENDED_CHARS)   /* (the last brings OPT_CART_CODE, options.h; named for the reader: its records are on the cartridge) */
/* (8 Dec 2026, PC Native's report from the PC build of 6697646e) the PC (PLATFORM_PC) has no cartridge hardware and no
 * cart_setup (cart_map.h defines it for the Saturn only): its cartridge users run from ordinary memory (CART_CALL, a plain
 * call), so nothing is set up at the boot and nothing resets */
#if CART_USERS && !defined(PLATFORM_PC)
#define CART_BOOT_CALL  do { if (cart_setup()) { CART_RC_INIT(); CART_SS_INIT(); } else if (CART_ONLY_USERS) BIOS_RESET(); } while (0)
#if OPT_SPELL_SLOTS && OPT_CART_CODE && !defined(PLATFORM_PC)   /* (the PC has no cartridge: its extension is the sidecar plane) */
/* Spell Slots' record extension is on the cartridge in a build with the code block (spell_slots.h SS_EXT_ADDR): zero at every boot, as 1ST's
 * reservation is zero in the file (the cartridge keeps what was in it over a reset, and powers up with anything) */
#define CART_SS_INIT()  do { s32 ss_k; for (ss_k = 0; ss_k < SS_EXT_BYTES; ss_k += 4) MEM32(SS_EXT_ADDR + ss_k) = 0; } while (0)
#else
#define CART_SS_INIT()  ((void)0)
#endif
#if OPT_RAMCART_CACHE
#define CART_RC_INIT()  rc_init()
#else
#define CART_RC_INIT()  ((void)0)
#endif
#else
#define CART_BOOT_CALL  ((void)0)
#endif

/* the loader set up: its queues and the 16 read records cleared, the 8 load slots emptied, GFS set up (9 open files,
 * the directory at 0x06024620, 0x514 entries) until it succeeds (error -23: back to the BIOS's menu); 0.
 * OPT_SCENARIO_BANKS: the directory at BANK_DIR_TABLE (1,621 entries: S3's files and a scenario's; work RAM-L, or the
 * RAM cartridge with BANK_DIR_ON_CART when the disc's text banks leave no room: banks.h), its old place the scenario
 * layer's */
ORIG(0x06011B54) s32 s1st_cd_init(void)
{
    s32 i;
    CART_BOOT_CALL;
    MEM32(0x06021548) = 1;
    MEM32(0x060237DC) = 0;
    MEM32(0x060237D8) = 0;
    MEM32(0x06024604) = 0;
    MEM32(0x06028310) = 0;
    for (i = 0; i <= 15; i++)
        MEM32(0x06024400 + i * 32 + 24) = 0;
    MEM32(0x060237D4) = 0;
    for (i = 0; i <= 7; i++) {
        MEM32(0x060237E4 + i * 12 + 8) = 0;
        MEM32(0x060237E4 + i * 12) = 0;
        MEM32(0x060237E4 + i * 12 + 4) = 0;
    }
    MEM32(0x06024610) = 0;
    MEM32(0x06024614) = OPT_SCENARIO_BANKS ? BANK_DIR_ENTRIES : 0x514;
    MEM32(0x06024618) = OPT_SCENARIO_BANKS ? BANK_DIR_TABLE : 0x06024620;
    do {
        MEM32(0x060243F0) = gfs_init(9, 0x0602258C, 0x06024610);
        if ((s32)MEM32(0x060243F0) == -23)
            BIOS_RESET();
    } while ((s32)MEM32(0x060243F0) < 0);
    MEM8(0x06024600) = 0;
    MEM32(0x0602154C) = 0;
    MEM32(0x06021548) = 0;
    return 0;
}

/* the file being read (0x060237D8) stopped and closed */
ORIG(0x06011C28) void s1st_cd_close(void)
{
    if (MEM32(0x060237D8)) {
        gfs_1A344(MEM32(0x060237D8));
        gfs_close(MEM32(0x060237D8));
        MEM32(0x060237D8) = 0;
        MEM32(0x060237DC) = 0;
    }
}

#define gfs_1A51C           CALLF(FN(0x0601A51C), void, (s32 *))       /* GFS: the reading served (one out) */
#define gfs_1B2D0           CALLF(FN(0x0601B2D0), void, (s32 *, s32 *, s32 *))   /* GFS: three figures; the third 0 stops the loader */
#define gfs_1A3B0           CALLF(FN(0x0601A3B0), void, (s32, s32 *, s32 *))     /* GFS: a file's read state (status, bytes) */
#define gfs_1A188           CALLF(FN(0x0601A188), s32, (s32, s32, u32, s32))     /* GFS: a file's read started (sectors, to, bytes) */
#define s1st_E884           CALLF(FN(0x0600E884), void, (s32, u32))    /* a number as eight full-width digit codes */
#define s1st_to_bcd         CALLF(FN(0x0600E8B0), u32, (s32))          /* a number as 8 BCD digits */
#define LOAD_BUSY           MEM32(0x06021548)      /* the loader's records being changed: its job skips the frame */
#define LOAD_STOP           MEM32(0x0602154C)      /* the loader stopped (GFS's third figure 0) until a read starts */
#define LOAD_ERRSHOWN       MEM8(0x06021550)       /* the CD error screen shown */
#define LOAD_FRAMES         MEM32(0x06021554)      /* frames the current read has taken: over 300, the CD error */
#define LOAD_FILE           MEM32(0x060237D8)      /* GFS's handle of the file being read */
#define LOAD_SLOT           MEM32(0x06023844)      /* the load slot being read */
#define LOAD_INDEX          MEM32(0x06028310)      /* the read record being served (0-15) */
#define LOAD_REC(i)         (0x06024400 + (i) * 32)   /* read record: +0 file id, +4 to, +12 bytes, +16 callback, +20 its
                                                   * argument, +24 state (2 to open, 1 reading) */
#define LOAD_SLOTS(i)       (0x060237E4 + (i) * 12)   /* load slot: +0 file id, +4 sectors left, +8 GFS handle */

#if OPT_RAMCART_CACHE
/* a read's bytes asked as the cache keys it (more than 0xFFFFF: the whole file) */
#define RC_REQ(b)           ((s32)(b) > 0xFFFFF ? 0x01000000u : (u32)(b))
/* a destination the cache serves: work RAM-L or -H, 4-byte aligned */
#define RC_DEST_OK(to)      (!((to) & 3) && ((((u32)(to)) >> 20) == 0x002 || (((u32)(to)) >> 20) == 0x060))

/* n bytes (a multiple of 4 on the cartridge side; the destination's last 1-3 bytes are written singly) between the
 * cartridge and work RAM by long words (the cartridge is read and written whole words only). The callers pass the
 * cartridge and a finished read's RAM as cache-through addresses; a cache hit's work-RAM destination is passed at its
 * CACHED address (RC_JOB_HIT, rcx1) */
static inline __attribute__((always_inline)) void rc_copy_in(u32 d, u32 s, u32 n)
{
    for (; n >= 4; n -= 4, d += 4, s += 4)
        MEM32(d) = MEM32(s);
    if (n) {
        u32 v = MEM32(s);
        for (; n; n--, d++, v <<= 8)
            MEM8(d) = v >> 24;
    }
}

/* the entry (address) of the file's read in the cache, else 0. A HELPER, not inlined at its three calls (ca2, 7 Dec 2026: with every
 * cartridge switch on 1ST had no free part for one 10-byte function; the inlined copies of rc_find and rc_vs cost the bytes). It sits in
 * the dead tail of the slot of the function at 0x06018000 (the spell slots' helpers 0x06018090 and 0x06018108 are in it too) */
HELPER(0x06018120)
ORIG(0x06018120) u32 rc_find(u32 id, u32 off, u32 req)
{
    u32 d = MEM32(0x06024618) + id * 12, k0 = MEM32(d), k1 = MEM32(d + 4), e, i;
    for (i = 0; i < RC_NENT; i++) {
        e = RC_ENT + i * 32;
        if (MEM32(e + 24) && MEM32(e) == k0 && MEM32(e + 4) == k1 && MEM32(e + 8) == off && (req == 0xFFFFFFFF || MEM32(e + 12) == req))
            return e;
    }
    return 0;
}

/* a file's virtual read-ahead (its address in the table), else 0 (see rc_lookup) */
HELPER(0x06018130)
ORIG(0x06018130) u32 rc_vs(u32 id)
{
    u32 i, v, dw = id + 1 ? MEM32(MEM32(0x06024618) + id * 12) : 0;
    for (i = 0; i < 16; i++) {
        v = RC_VS + i * 16;
        if (MEM32(v) == id + 1 && (!(id + 1) || MEM32(v + 12) == dw))
            return v;
    }
    return 0;
}

/* the file's virtual read-ahead dropped (id + 1 given, 0: every one) */
static inline __attribute__((always_inline)) void rc_vs_drop(u32 id1)
{
    u32 i, v;
    for (i = 0; i < 16; i++) {
        v = RC_VS + i * 16;
        if (!id1 || MEM32(v) == id1)
            MEM32(v) = 0;
    }
}

/* s1st_load_cb's decisions for a read of file id (its directory entry in range) into `to` (0: a read-ahead), the file's
 * load slot (0: none; its sectors left +4), the byte offset, bytes asked (rcr: as keyed: 0x01000000 the whole file).
 * A read-ahead is followed by the reads that take the file's stream in order, their offsets ignored by the file system
 * while sectors are left; so a stream is keyed by its position (the read-ahead's offset, then the sectors the reads
 * took), not by the offsets given. First time (a real stream): each read is kept under its stream position (rec +8 set
 * to it) while the position is known. Later: a read-ahead of a file whose first read is in the cache gets no file system
 * call; it leaves a "virtual read-ahead" {id, position, sectors left}, and each following read is served from the cache
 * at the position. A read that is not in the cache starts the real read-ahead there (rcm; rcp the position, rcl the
 * sectors left, -1 to the file's end) and goes on as the stream's read. *rce: the entry served; *rcf: kept when it ends */
static inline __attribute__((always_inline)) void rc_lookup(u32 id, u32 to, u32 offset, u32 bytes, u32 rcr, u32 rec, u32 slot,
                                                            u32 *rce, u32 *rcf, u32 *rcm, u32 *rcp, u32 *rcl)
{
    u32 v = rc_vs(id), e, n, pf, ok = !to || RC_DEST_OK(to);
    if (!to) {                                  /* a read-ahead: a real one, or the cache's */
        if (v)
            MEM32(v) = 0;
        if (!(offset & 0x7FF) && (e = rc_find(id, offset, 0xFFFFFFFF)) && (v = rc_vs(0xFFFFFFFF))) {          /* (a free one: id + 1 wraps to 0) */
            *rce = e;
            MEM32(v) = id + 1;
            MEM32(v + 12) = MEM32(MEM32(0x06024618) + id * 12);
            MEM32(v + 4) = offset;
            MEM32(v + 8) = rcr == 0x01000000 ? 0xFFFFFFFF : (rcr + 0x7FF) >> 11;
            if (slot)
                MEM32(slot + 4) = 0;
        }
        return;
    }
    if (v) {                                    /* the stream is the cache's */
        n = MEM32(v + 4);
        e = ok ? rc_find(id, n, rcr) : 0;
        if (e) {
            *rce = e;
            n = (MEM32(e + 16) + 0x7FF) >> 11;
            MEM32(v + 4) += n << 11;
            if (MEM32(v + 8) != 0xFFFFFFFF) {
                if (MEM32(v + 8) <= n)
                    MEM32(v) = 0;
                else
                    MEM32(v + 8) -= n;
            }
            return;
        }
        *rcm = 1;
        *rcp = n;
        *rcl = MEM32(v + 8);
        MEM32(rec + 8) = n;
        MEM32(v) = 0;
        if (slot)
            MEM32(slot + 4) = 0;
        *rcf = ok;
        return;
    }
    if (slot && MEM32(slot + 4)) {              /* a real stream under way */
        pf = RC_PF(slot);
        if (rcr == 0x01000000) {
            if (ok && MEM32(pf) == offset && MEM32(pf + 4) == rcr)
                *rcf = 1;
        } else if (MEM32(pf + 8) != 0xFFFFFFFF) {
            MEM32(rec + 8) = MEM32(pf + 8);
            MEM32(pf + 8) = bytes & 0x7FF ? 0xFFFFFFFF : MEM32(pf + 8) + bytes;
            *rcf = ok;
        }
        return;
    }
    if (ok) {
        *rce = rc_find(id, offset, rcr);
        *rcf = !*rce;
    }
}

/* a read's file kept: the record's bytes (just read into its address) copied to the cache's write point. Skipped when it
 * would overwrite an entry that a queued read holds */
static inline __attribute__((always_inline)) void rc_store(u32 rec)
{
    u32 id = MEM32(rec), to = MEM32(rec + 4), len = MEM32(rec + 12), n = (len + 3) & ~3u, wp = RC_W(4), d, i, j, e, slot;
    u32 req = MEM32(rec + 28) == 2 ? 0x01000000u : len;
    if (!len || len > RC_MAXLEN)
        return;
    if (wp + n > RC_END)
        wp = RC_DATA;
    slot = RC_ENT + (RC_W(8) % RC_NENT) * 32;
    d = MEM32(0x06024618) + id * 12;
#define RC_VICTIM(e)    (MEM32((e) + 24) && ((e) == slot || !(MEM32((e) + 20) >= wp + n || MEM32((e) + 20) + ((MEM32((e) + 16) + 3) & ~3u) <= wp)                          || (MEM32(e) == MEM32(d) && MEM32((e) + 4) == MEM32(d + 4) && MEM32((e) + 8) == MEM32(rec + 8) && MEM32((e) + 12) == req)))
    for (i = 0; i < RC_NENT; i++) {
        e = RC_ENT + i * 32;
        if (RC_VICTIM(e))
            for (j = 0; j < 16; j++)
                if (MEM32(RC_REC(j) + 24) && MEM32(RC_REC(j) + 28) == e)
                    return;
    }
    for (i = 0; i < RC_NENT; i++) {
        e = RC_ENT + i * 32;
        if (RC_VICTIM(e))
            MEM32(e + 24) = 0;
    }
    RC_W(8) = RC_W(8) + 1;
    rc_copy_in(wp, (to & 0x0FFFFFFF) | 0x20000000, n);
    MEM32(slot) = MEM32(d);
    MEM32(slot + 4) = MEM32(d + 4);
    MEM32(slot + 8) = MEM32(rec + 8);
    MEM32(slot + 12) = req;
    MEM32(slot + 16) = len;
    MEM32(slot + 20) = wp;
    MEM32(slot + 24) = 1;
    RC_W(4) = wp + n;
    RC_W(36) = RC_W(36) + 1;
    RC_W(44) = RC_W(44) + len;
}
/* the load queue's statements (the cache's code is in these macros, so that a function the packed build keeps as the original's code
 * carries no OPT_ text: hybrid.py kept_with_options; the relinked build, which has the switches on, expands them) */
#define RC_JOB_DECL       u32 rcok = RC_READY(), rcact = 0, rcdone = 0, rchit = 0      /* s1st_load_job: the cache set up; the cached read being copied (its record); it ended; one begins */
#define RC_ACT            rcact
#define RC_JOB_ACTIVE     if (rcok && RC_W(12)) {                   /* a cached read under way: only if it is this record's and still reading */ \
        if (RC_W(12) == LOAD_REC(LOAD_INDEX) && MEM32(RC_W(12) + 24) == 1) \
            rcact = RC_W(12); \
        else \
            RC_W(12) = 0; \
    }
#define RC_GFS_STATE(c)   if (rcact) {                              /* the cartridge's copy, RC_CHUNK bytes a frame */ \
            u32 n = RC_W(24) > RC_CHUNK ? RC_CHUNK : RC_W(24); \
            rc_copy_in(RC_W(20), RC_W(16), n); \
            RC_W(16) += n; \
            RC_W(20) += n; \
            RC_W(24) -= n; \
            if (RC_W(24)) { \
                stat = 1; \
                bytes = 0; \
            } else { \
                stat = 0; \
                bytes = RC_W(28); \
                rcdone = 1; \
            } \
        } else c
#define RC_JOB_DONE       if (rcdone) { \
            RC_W(12) = 0; \
            RC_W(32) += 1; \
            RC_W(40) += bytes; \
        } else if (rcok && (MEM32(rec + 28) == 1 || MEM32(rec + 28) == 2) && bytes >= (s32)MEM32(rec + 12)) \
            rc_store(rec)                    /* a first read: kept before its callback may change it */
#define RC_UNLESS_CACHED  if (!rcdone)
/* THE COPY'S DESTINATION IS WRITTEN AT ITS CACHED ADDRESS (rcx1, 7 Dec 2026), not through the cache-through mirror (0x20000000 +) that the
 * cartridge side and rc_store's reads use. The SH-2's 4 KB cache is write-through and does not allocate on a write miss: a store at the
 * cached address updates a line the CPU holds and goes on to memory, so the CPU sees what was copied, as it does after GFS's own CPU
 * copy. A store through the mirror leaves any line the CPU still holds for the destination stale: X014's model header (file 880
 * at 0x060A0000, whose first 16-byte line the CPU held from an earlier read of that buffer) was parsed as 0x14, 3, 0x2400 instead of
 * 0x800, 0x30C, 0x800, the first part was asked 0x2400 bytes and the stream fell out of step ("CD READ ERROR" 300 frames later). */
#define RC_JOB_HIT        if (rcok && MEM32(rec + 28) >= RC_ENT) {  /* a file in the cache: copied from the cartridge, no disc read */ \
            u32 e = MEM32(rec + 28); \
            RC_W(12) = rec; \
            RC_W(16) = MEM32(e + 20); \
            RC_W(20) = MEM32(rec + 4) & 0x0FFFFFFF; \
            RC_W(24) = MEM32(e + 16); \
            RC_W(28) = MEM32(e + 16); \
            rchit = 1; \
        }
#define RC_IF_NOT_HIT     if (!rchit)
#define RC_FLUSH          if (RC_READY()) { RC_W(12) = 0; rc_vs_drop(0); }
#define RC_DROP(id)       if (RC_READY()) { if (RC_W(12) && MEM32(RC_W(12)) == (u32)(id)) RC_W(12) = 0; rc_vs_drop((u32)(id) + 1); }
#define RC_VDROP(id)      if (RC_READY()) rc_vs_drop((u32)(id) + 1)         /* (SCENE_REREAD_SKIP: a read-ahead not started: the file's virtual one dropped) */
/* s1st_load_cb: the cache set up and the file's directory entry in range; the file's entry in the cache; the read to be kept when it ends; the bytes asked */
#define RC_CB_DECL        u32 rcok = RC_READY() && (u32)id < MEM32(0x06024614), rce = 0, rcf = 0, rcr = RC_REQ(bytes), rcm = 0, rcp = 0, rcl = 0
#define RC_CB_LOOKUP      if (!RR_SKIPPED) MEM32(rec + 28) = 0; \
    if (rcok && !RR_SKIPPED) { \
        rc_lookup(id, to, offset, bytes, rcr, rec, slot, &rce, &rcf, &rcm, &rcp, &rcl); \
        if (rcm) \
            offset = rcp; \
    } \
    if (rce) {                                    /* in the cache: no slot, no file system */ \
        MEM32(rec + 12) = MEM32(rce + 16); \
        if (to) \
            MEM32(rec + 28) = rce; \
    }
#define RC_IF_MISS        if (!rce)
#define RC_CB_NSCT        if (rcm) {                                /* the cache's read-ahead starts here: the sectors left */ \
        if (rcl == 0xFFFFFFFF) { \
            gfs_19E84(h, &ssize, &nsct, &last); \
            nsct -= rcp >> 11; \
        } else \
            nsct = rcl; \
    }
#define RC_CB_SEEKED      if (rcok) {                               /* this read positions the file: the read-ahead's key and stream position */ \
        MEM32(RC_PF(slot)) = offset; \
        MEM32(RC_PF(slot) + 4) = rcr; \
        MEM32(RC_PF(slot) + 8) = rcm ? ((MEM32(rec + 12) & 0x7FF) || rcr == 0x01000000 ? 0xFFFFFFFF : offset + MEM32(rec + 12)) \
                                     : (!to && !(offset & 0x7FF) ? offset : 0xFFFFFFFF); \
    }
#define RC_CB_KEEP        if (rcf) MEM32(rec + 28) = rcr == 0x01000000 ? 2 : 1       /* a read into RAM that the file system serves: kept when it ends */

#else
#define RC_JOB_DECL
#define RC_ACT            0
#define RC_JOB_ACTIVE
#define RC_GFS_STATE(c)   c
#define RC_JOB_DONE
#define RC_UNLESS_CACHED
#define RC_JOB_HIT
#define RC_IF_NOT_HIT
#define RC_FLUSH
#define RC_DROP(id)
#define RC_VDROP(id)
#define RC_CB_DECL
#define RC_CB_LOOKUP
#define RC_CB_NSCT
#define RC_IF_MISS
#define RC_CB_SEEKED
#define RC_CB_KEEP
#endif

#if OPT_SCENE_REREAD_SKIP
/* SCENE_REREAD_SKIP (options.h): a read whose destination still holds the file's bytes is not read. The state, for the one destination below (the
 * leader's field sprite sheet, 0x002E8000) at RR_TAB (0x060FC48C, 20 bytes): +0 the key of the last read of the sheet into it, +4 and +8 a Fletcher
 * pair over ALL its bytes, +12 the state, +16 a Fletcher pair of a sample folded to one word. They are taken when that read had finished (in the job,
 * after its callback: the sheet's callback, X008 0x060559D0, relocates the sheet in place, so the bytes that stay are the callback's result). Only a
 * read with that callback is kept (a combat's packs, read into the same place, cost no pass); any other read into the place ends the entry. The state:
 * 0 none, a record's address (0x06024400-0x060245FF): that read is under way and will be summed (an earlier read of the destination finishing
 * meanwhile leaves it alone), 2 valid.
 * The key is the file's directory entry (its two words: the disc address and the size, so another bank's file never matches), the byte offset and the
 * bytes (a whole-file read: the directory's size). The Fletcher pair of the longwords (a += w; b += a, started at the length) detects any single
 * change and any swap of two words. The sample (the first 512 bytes, where X005 writes, then every 16th longword) is compared first: a read-ahead is
 * decided by it alone, a read goes on to the whole pass only when it agrees.
 * Cost (counted by the engine in FRT ticks, RR_CNT +8..+23; Beetle, `Work/tmp/reread/cnt_*.txt`): a sample of 1,500 uncached longwords takes about 1 ms, a pass over
 * the 86 KB sheet about 15 ms (extrapolated: 21,600 longwords at the same 20 cycles), against a read of 300 to 450 ms. The reads go through the cache-through
 * mirror (0x20000000 +): no cache purge, no stale line (a cached pass after CCR = 0x11 read old bytes in Beetle: the first versions skipped read-aheads that
 * they should not).
 * Why this is safe where a pass cannot see: the tracing core's write log over the Definitive all-in-one's story runs (`emu/range_watch.py 0x002E8000
 * 0x002FD000`) shows only the loader's copy loop (1ST 0x0601E874) and X005's relocation (0x0603D1xx, the callback) writing the sheet's place in field
 * scenes (s1st_decompress and X014's code write there in combat windows only), and every loader read passes through s1st_load_cb, where any read that touches
 * the place (to .. to + length over 0x002E8000-0x002FFFFF) ends the entry (rr_touch).
 * RR_CNT (0x060FC4A0): four halfwords: skipped reads, skipped read-aheads, passes that differed, reads summed; then words: the ticks and the number of sample
 * passes (+8, +12), of whole passes (+16, +20). */
#define RR_TAB              0x060FC48C                 /* (0x060FC480 until 9 Dec 2026: the battle preparation's pick list took 0x060FC460-0x060FC48B; RR_CNT stays) */
#define RR_CNT              0x060FC4A0
#define RR_MARK             3                          /* rec +28 of a record that is "read" by doing nothing (RAMCART_CACHE's values are 1, 2 and cartridge addresses) */
#define RR_MAXLEN           0x18000                    /* the longest sheet kept (the place is 0x002E8000-0x002FFFFF) */
#define RR_E(i)             (RR_TAB + (i) * 20)
#define RR_BUMP(n)          MEM16(RR_CNT + (n) * 2) = MEM16(RR_CNT + (n) * 2) + 1
#define RR_N                1
#define RR_SHEET_CB         0x060559D0                 /* X008 x008_sheet_register: the callback of the leader's sheet read */
#define RR_FRC()            ((MEM8(0xFFFFFE12) << 8) | MEM8(0xFFFFFE13))      /* the free-running timer (SGL_FRC; SGL sets it to phi / 128) */

/* a destination's entry, else -1: the leader's field sprite sheet (X008 0x060559E4, 0x002E8000). (The item pictures, 0x002D0000, are read after
 * the screen lights: skipping them saves no black screen.) */
static inline __attribute__((always_inline)) s32 rr_idx(u32 to)
{
    return to == 0x002E8000 ? 0 : -1;
}

static inline __attribute__((always_inline)) u32 rr_dest(s32 i)
{
    return 0x002E8000 + i * 0;
}

/* a read's key: the file's directory entry, the offset and the bytes */
static inline __attribute__((always_inline)) u32 rr_key(u32 d, u32 off, u32 len)
{
    u32 k = MEM32(d);
    k = (k * 0x01000193) ^ MEM32(d + 4);
    k = (k * 0x01000193) ^ off;
    k = (k * 0x01000193) ^ len;
    return k ? k : 1;
}

/* the Fletcher pair of len bytes at `to` (work RAM, 4-byte aligned), every longword (the last partial one masked) or, with `sample`, the first 128 longwords
 * and every 16th after them (folded: *h1 ^ *h2 is the sample's word). Read through the cache-through mirror; the cost is counted */
static inline __attribute__((always_inline)) void rr_sum(u32 to, u32 len, u32 sample, u32 *h1, u32 *h2)
{
    u32 p = (to & 0x0FFFFFFF) | 0x20000000, a = len, b = 0, n = len >> 2, k, w, t0 = RR_FRC(), c = RR_CNT + (sample ? 8 : 16);
    if (sample) {
        for (k = 0; k < 128 && n; k++, n--, p += 4) {
            a += MEM32(p);
            b += a;
        }
        for (; n; n = n > 16 ? n - 16 : 0, p += 64) {
            a += MEM32(p);
            b += a;
        }
    } else {
        for (; n >= 4; n -= 4, p += 16) {
            a += MEM32(p);
            b += a;
            a += MEM32(p + 4);
            b += a;
            a += MEM32(p + 8);
            b += a;
            a += MEM32(p + 12);
            b += a;
        }
        for (; n; n--, p += 4) {
            a += MEM32(p);
            b += a;
        }
        if (len & 3) {
            w = MEM32(p) & ((len & 3) == 1 ? 0xFF000000u : (len & 3) == 2 ? 0xFFFF0000u : 0xFFFFFF00u);
            a += w;
            b += a;
        }
    }
    *h1 = a;
    *h2 = b;
    MEM32(c) = MEM32(c) + ((RR_FRC() - t0) & 0xFFFF);
    MEM32(c + 4) = MEM32(c + 4) + 1;
}

/* a read of file d / offset / length touching the sheet's place (0x002E8000-0x002FFFFF) ends the entry, whatever it is */
static inline __attribute__((always_inline)) void rr_touch(u32 to, u32 len)
{
    if (to < 0x00300000 && to + len > 0x002E8000)
        MEM32(RR_E(0) + 12) = 0;
}

/* the bytes asked as a length: a whole-file read (more than 0xFFFFF) is the directory's size */
static inline __attribute__((always_inline)) u32 rr_len(u32 d, s32 bytes)
{
    return bytes > 0xFFFFF ? MEM32(d + 4) : (u32)bytes;
}

/* entry i holds the file of key `key` and its destination still gives its sample (and, with `full`, every longword's pair) */
static inline __attribute__((always_inline)) u32 rr_intact(s32 i, u32 key, u32 len, u32 full)
{
    u32 e = RR_E(i), h1, h2;
    if (MEM32(e) != key || MEM32(e + 12) != 2 || !len || len > RR_MAXLEN)
        return 0;
    rr_sum(rr_dest(i), len, 1, &h1, &h2);
    if ((h1 ^ h2) != MEM32(e + 16)) {
        RR_BUMP(2);
        return 0;
    }
    if (!full)
        return 1;
    rr_sum(rr_dest(i), len, 0, &h1, &h2);
    if (h1 == MEM32(e + 4) && h2 == MEM32(e + 8))
        return 1;
    RR_BUMP(2);
    return 0;
}

/* a read-ahead (no address) of a file whose bytes a destination still holds: not started. If they did change in a place the sample missed, the
 * read that follows is made on its own, as every read without a read-ahead is */
static inline __attribute__((always_inline)) u32 rr_ahead(s32 id, s32 offset, s32 bytes)
{
    u32 d, key, len;
    s32 i;
    if ((u32)id >= MEM32(0x06024614))
        return 0;
    d = MEM32(0x06024618) + id * 12;
    len = rr_len(d, bytes);
    key = rr_key(d, offset, len);
    for (i = 0; i < RR_N; i++)
        if (rr_intact(i, key, len, 0)) {
            RR_BUMP(1);
            return 1;
        }
    return 0;
}

/* a read into a destination of the table (rec: its record, just set; slot: the file's load slot, 0 none): 1 when it is not to be read. The skip
 * needs the key and checksums to agree and no other queued read of the file or touching the region; it closes the read-ahead that the file's slot may
 * hold. Not skipped: the entry takes this read's key, pending on this record (the job fills in its checksums when the read has finished) */
static inline __attribute__((always_inline)) u32 rr_decide(s32 id, u32 to, s32 offset, s32 bytes, u32 rec, u32 slot, u32 cb)
{
    u32 d, key, len, r, rt, rl, e;
    s32 i = rr_idx(to);
    if ((u32)id >= MEM32(0x06024614))
        return 0;
    if (i < 0) {                                   /* another destination: a read that reaches the sheet's place ends its entry */
        d = MEM32(0x06024618) + id * 12;
        rr_touch(to, rr_len(d, bytes));
        return 0;
    }
    if (cb != RR_SHEET_CB) {                       /* not the sheet's read: whatever it brings, the destination is not known by any key now (X008's sheet
                                                    * register 0x060559D0 relocates a sheet's lists once, +16 still below 0x200000: run again on its result it only
                                                    * enters the sheet's slots again) */
        MEM32(RR_E(i) + 12) = 0;
        MEM32(RR_E(i)) = 0;
        return 0;
    }
    d = MEM32(0x06024618) + id * 12;
    len = rr_len(d, bytes);
    key = rr_key(d, offset, len);
    e = RR_E(i);
    if (rr_intact(i, key, len, 1)) {
        for (i = 0; i <= 15; i++) {
            r = LOAD_REC(i);
            if (r == rec || !MEM32(r + 24))
                continue;
            rt = MEM32(r + 4);
            rl = MEM32(r + 12) > 0xFFFFF ? 0x100000 : MEM32(r + 12);
            if (MEM32(r) == (u32)id || (rt < to + len && to < rt + rl))
                break;
        }
        if (i > 15 && (!slot || !MEM32(slot + 4) || MEM32(slot + 4) == ((len + 0x7FF) >> 11))) {      /* (a stream under way in the file's slot must be this read's own read-ahead: its sectors) */
            if (slot && MEM32(slot + 4)) {
                gfs_1A344(MEM32(slot + 8));
                gfs_close(MEM32(slot + 8));
                MEM32(slot + 4) = 0;
                MEM32(slot + 8) = 0;
                MEM32(slot) = 0;
            }
            MEM32(rec + 12) = len;
            RR_BUMP(0);
            return 1;
        }
    }
    MEM32(e + 12) = rec;
    MEM32(e) = key;
    return 0;
}

/* a finished read's destination (record rec, its bytes in): the entry whose pending read it is gets its checksums and state 2 */
static inline __attribute__((always_inline)) void rr_done(u32 rec)
{
    u32 h1, h2, e, len = MEM32(rec + 12);
    s32 i = rr_idx(MEM32(rec + 4));
    if (i < 0 || !len || len > RR_MAXLEN)
        return;
    e = RR_E(i);
    if (MEM32(e + 12) != rec)
        return;
    rr_sum(MEM32(rec + 4), len, 0, &h1, &h2);
    MEM32(e + 4) = h1;
    MEM32(e + 8) = h2;
    rr_sum(MEM32(rec + 4), len, 1, &h1, &h2);
    MEM32(e + 16) = h1 ^ h2;
    MEM32(e + 12) = 2;
    RR_BUMP(3);
}
#define RR_JOB_DECL         u32 rrdone = 0
#define RR_SKIPPED          rrskip
#define RR_ACT              (MEM32(LOAD_REC(LOAD_INDEX) + 24) && MEM32(LOAD_REC(LOAD_INDEX) + 28) == RR_MARK)     /* a skipped read is in the job's hands: GFS idle is no reason to stop */
#define RR_GFS_STATE(c)     if (MEM32(rec + 28) == RR_MARK) { \
            stat = 0; \
            bytes = MEM32(rec + 12); \
            rrdone = 1; \
        } else c
#define RR_JOB_DONE         if (!rrdone && bytes >= (s32)MEM32(rec + 12)) \
            rr_done(rec)
#define RR_UNLESS_SKIP      if (!rrdone)
#define RR_IF_NOT_SKIP      if (MEM32(rec + 28) != RR_MARK)
#define RR_CB_DECL          u32 rrskip = 0
#define RR_CB_EARLY         if (!to && rr_ahead(id, offset, bytes)) { \
        RC_VDROP(id); \
        return 99; \
    }
#define RR_CB_CHECK         MEM32(rec + 28) = 0; \
    if (to && (rrskip = rr_decide(id, to, offset, bytes, rec, slot, cb))) \
        MEM32(rec + 28) = RR_MARK
#define RR_IF_MISS          if (!rrskip)
#else
#define RR_JOB_DECL
#define RR_SKIPPED          0
#define RR_ACT              0
#define RR_GFS_STATE(c)     c
#define RR_JOB_DONE
#define RR_UNLESS_SKIP
#define RR_IF_NOT_SKIP
#define RR_CB_DECL
#define RR_CB_EARLY
#define RR_CB_CHECK
#define RR_IF_MISS
#endif

#if OPT_FIX_CD_STALL
/* the stall watch (options.h OPT_FIX_CD_STALL), after s1st_sound_pump in its slot (the load job's slot has no room
 * for it in the packed build); no_reorder keeps the two in this order, the pump first */
#define CD_STALL_ORDER      __attribute__((no_reorder))
static void s1st_load_unstall(void) __attribute__((section(".orig.0x0601293C"), noinline, used, no_reorder));
#elif defined(PLATFORM_PC) || OPT_UNBROKEN_MUSIC || OPT_UNBROKEN_MUSIC_BATTLE || OPT_SYNC_EMBLEM
#define CD_STALL_ORDER      __attribute__((no_reorder))   /* Unbroken Music's and the emblem's helpers follow the pump in its slot */
#else
#define CD_STALL_ORDER
#endif

#if OPT_SYNC_EMBLEM && !defined(PLATFORM_PC)
/* (OPT_SYNC_EMBLEM, the owner's EM14 A of 14 Dec 2026: "Fade the dong out over about 0.3 s first") the switch emblem's dong
 * (sync_emblem.h EMBLEM_RING) faded on slot 0 before the next music; the helpers in the pump's slot after it. The pump takes the
 * music request at once (a song's read keeps its place in the read queue) but leaves slot 0 to the fade (EMB_STOP,
 * EMB_UNLESS_RINGS); a song that would start at once (no SEQ read) waits for the fade's end in the queue (EMB_HELD); the load
 * job starts no read during the fade (EMB_NO_HOLD), at most EMBLEM_HOLD V-blanks. Off, or on the PC (EM12 A, its own black
 * wait): the code as before */
static void emb_fade(void) __attribute__((section(".orig.0x0601293C"), noinline, used, no_reorder));
static s32 emb_rings(void) __attribute__((section(".orig.0x0601293C"), noinline, used, no_reorder));
static void emb_stop(s32 s) __attribute__((section(".orig.0x0601293C"), noinline, used, no_reorder));
static s32 emb_holds(void) __attribute__((section(".orig.0x0601293C"), noinline, used, no_reorder));
#define EMB_STEP            emb_fade()                         /* the pump, at its end: the fade's next level, or its end */
#define EMB_STOP(s)         emb_stop(s)                        /* the pump: slot s stopped, unless it is slot 0 and the dong
                                                                * rings there (its fade started, slot 0 left to it) */
#define EMB_UNLESS_RINGS    if (!emb_rings())                  /* the pump (0xF0): slot 0's fade-out, as EMB_STOP */
#define EMB_HELD(g)         if (!((g) && SND_GROUP != (u32)(g)) && emb_rings()) goto out;   /* a song started at once: it
                                                                * waits in the queue while the dong fades */
#define EMB_NO_HOLD         && !emb_holds()                    /* the load job: no read started during the fade */
#else
#define EMB_STEP
#define EMB_STOP(s)         snd_stop(s)
#define EMB_UNLESS_RINGS
#define EMB_HELD(g)
#define EMB_NO_HOLD
#endif

/* the loader's frame job: GFS served; the current record's read checked (done: its callback, the slot's sectors
 * taken off, the next record; the CD error after 300 frames) and the next record's file read started (999 tries,
 * then the CD error and "Cannot OPEN") */
ORIG(0x06011CA0) void s1st_load_job(void)
{
    s32 out[3], stat, bytes, i;
    u32 rec, cell;
    RC_JOB_DECL;
    RR_JOB_DECL;
#if OPT_FIX_CD_STALL
    if (LOAD_STOP)
        s1st_load_unstall();                /* the stall watch: may lift the pause (options.h); without the fix the
                                             * original stall stays, with OPT_SCENARIO_BANKS too (the layer's own watch
                                             * was retired 12 Nov 2026) */
#endif
    if (LOAD_BUSY || MEM8(0x06024600) || LOAD_STOP)
        return;
    LOAD_BUSY = 1;
    gfs_1A51C(&out[0]);
    gfs_1B2D0(&out[1], &out[2], &stat);
    RC_JOB_ACTIVE;
    if (stat == 0 && !RC_ACT && !RR_ACT)
        LOAD_STOP = 1;
    rec = LOAD_REC(LOAD_INDEX);
    if (MEM32(rec + 24) == 1) {
        RC_GFS_STATE(RR_GFS_STATE(gfs_1A3B0(LOAD_FILE, &stat, &bytes)));
        if (DEBUG_ON && stat < 0) {
            s1st_print_str(0x06011C60, s1st_text_cell(23, 1));
            s1st_print_hex(stat, s1st_text_cell(32, 1));
            s1st_print_hex(MEM32(0x060237D4), s1st_text_cell(32, 2));
            s1st_print_hex(LOAD_FILE, s1st_text_cell(32, 3));
        }
        if (stat == 0 || bytes >= (s32)MEM32(rec + 12)) {
            if (DEBUG_ON)
                s1st_print_str(0x06011C6C, s1st_text_cell(1, 27));
            RC_JOB_DONE;
            if (MEM32(rec + 16))
                ((void (*)(u32))MEM32(rec + 16))(MEM32(rec + 20));
            RR_JOB_DONE;
            MEM32(rec + 24) = 0;
            RC_UNLESS_CACHED
            RR_UNLESS_SKIP
            MEM32(LOAD_SLOT + 4) -= (bytes + 0x7FF) / 0x800;
            if ((s32)++LOAD_INDEX > 15)
                LOAD_INDEX = 0;
            if (LOAD_ERRSHOWN && !DEBUG_ON) {
                s1st_09D0C(3, 0);
                LOAD_ERRSHOWN = 0;
            }
        }
#if OPT_FIX_CD_STALL
        if ((s32)(LOAD_FRAMES = (u16)LOAD_FRAMES + 1) > 300) {   /* the paused frames (the high half) dropped */
#else
        if ((s32)++LOAD_FRAMES > 300) {
#endif
            s1st_cd_error();
            LOAD_FRAMES = 0;
        }
    }
    rec = LOAD_REC(LOAD_INDEX);
    if (MEM32(rec + 24) == 2 EMB_NO_HOLD) {
        RC_JOB_HIT;
        RC_IF_NOT_HIT
        RR_IF_NOT_SKIP
        {
        if (DEBUG_ON) {
            s1st_E884(MEM32(rec + 4), s1st_text_cell(16, 27));
            cell = s1st_text_cell(7, 27);
            s1st_print_hex(s1st_to_bcd(MEM32(rec)), cell);
            s1st_print_str(0x06011C88, s1st_text_cell(1, 27));
        }
        for (i = 0; i <= 7; i++)
            if (MEM32(LOAD_SLOTS(i)) == MEM32(rec)) {
                LOAD_SLOT = LOAD_SLOTS(i);
                LOAD_FILE = MEM32(LOAD_SLOTS(i) + 8);
                break;
            }
        for (i = 0; ; ) {
            s32 n = MEM32(rec + 12);
            if (gfs_1A188(LOAD_FILE, (n + 0x7FF) / 0x800, MEM32(rec + 4), n) >= 0)
                break;
            if (++i > 998)
                break;
        }
        if (i == 999) {
            s1st_cd_error();
            s1st_debug_print(0x06011C94, 26, 1);
        }
        }
        MEM32(rec + 24) = 1;
        LOAD_STOP = 0;
        LOAD_FRAMES = 0;
    }
    LOAD_BUSY = 0;
}

/* the loader emptied: the records dropped, the open load slots' files closed and the slots emptied */
ORIG(0x06011F7C) void s1st_load_flush(void)
{
    s16 i;
    LOAD_BUSY = 1;
    RC_FLUSH;
    MEM32(0x06024604) = 0;
    LOAD_INDEX = 0;
    for (i = 0; i <= 15; i++)
        MEM32(LOAD_REC(i) + 24) = 0;
    for (i = 0; i <= 7; i++) {
        u32 s = LOAD_SLOTS(i);
        if (MEM32(s + 8) && MEM32(s + 4)) {
            gfs_close(MEM32(s + 8));
            MEM32(s + 4) = 0;
            MEM32(s + 8) = 0;
            MEM32(s) = 0;
        }
    }
    LOAD_STOP = 0;
    LOAD_BUSY = 0;
}

#define gfs_1A6C4           CALLF(FN(0x0601A6C4), void, (s32, s32))    /* GFS: a file setting (32 at open) */
#define gfs_1A5F4           CALLF(FN(0x0601A5F4), void, (s32, s32))    /* GFS: a file setting (3 at open) */
#define gfs_19E84           CALLF(FN(0x06019E84), void, (s32, s32 *, s32 *, s32 *))   /* GFS: a file's sector size, sectors, last bytes */
#define gfs_19CD0           CALLF(FN(0x06019CD0), void, (s32, s32, s32))   /* GFS: a file sought (sector, 0) */
#define gfs_1A294           CALLF(FN(0x0601A294), void, (s32, s32))    /* GFS: a file's reading length (sectors) */
#define snd_17380           CALLF(FN(0x06017380), void, (void *))      /* sound: the 68K driver and area map handed over */
#define snd_175F8           CALLF(FN(0x060175F8), void, (s32))
#define snd_1755C           CALLF(FN(0x0601755C), void, (u32, s32, s32, s32))
#define snd_177E0           CALLF(FN(0x060177E0), void, (s32, s32))    /* sound: a tone bank registered */
#define snd_17754           CALLF(FN(0x06017754), void, (s32))
#define snd_18824           CALLF(FN(0x06018824), void, (s32, s32))
#define snd_188F8           CALLF(FN(0x060188F8), void, (s32, s32))
#define snd_176C8           CALLF(FN(0x060176C8), void, (s32))
#define snd_master          CALLF(FN(0x060176C8), s32, (s32))  /* sound: the driver's master volume (command 0x82; 1: refused) */
#define snd_slot_volume     CALLF(FN(0x06017E4C), void, (s32, s32, s32))   /* sound: a slot's volume (slot, volume, fade) */
#define SND_LOCK            MEM32(0x060238C4)      /* the request queues locked: the pump skips them */

/* one file's reads dropped: its queued records and, when open, its load slot's file stopped and closed; 0 */
ORIG(0x06012020) s32 s1st_load_drop(s32 id)
{
    s16 i;
    LOAD_BUSY = 1;
    RC_DROP(id);
    for (i = 0; i <= 15; i++)
        if (MEM32(LOAD_REC(i)) == (u32)id)
            MEM32(LOAD_REC(i) + 24) = 0;
    for (i = 0; i <= 7; i++) {
        u32 s = LOAD_SLOTS(i);
        s32 h = MEM32(s + 8);
        if (MEM32(s) == (u32)id && h && MEM32(s + 4)) {
            gfs_1A344(h);
            gfs_close(h);
            MEM32(s + 4) = 0;
            MEM32(s + 8) = 0;
            MEM32(s) = 0;
        }
    }
    LOAD_STOP = 0;
    LOAD_BUSY = 0;
    return 0;
}

/* the records still queued or reading */
ORIG(0x060121D8) s32 s1st_load_count(void)
{
    s32 n = 0, i;
    for (i = 0; i <= 15; i++)
        if (MEM32(LOAD_REC(i) + 24))
            n++;
    return n;
}

/* until the load queue is empty (frames waited unless 0x06021971 is 0xFF; a 600-frame mark is taken again, nothing
 * else done); 0 */
ORIG(0x060120D8) s32 s1st_load_wait(void)
{
    u32 start = FRAMES, now;
    for (;;) {
        s32 n = 0, i;
        for (i = 0; i <= 15; i++)
            if (MEM32(LOAD_REC(i) + 24))
                n++;
        if (!n)
            return 0;
        if (MEM8(0x06021971) != 0xFF)
            s1st_frame_wait(1);
        now = FRAMES;
        if (now - start > 599)
            start = now;
    }
}

/* until record i is done (as s1st_load_wait); -1 for a record past 15, else 0 */
ORIG(0x06012144) s32 s1st_load_wait_one(u32 i)
{
    u32 start = FRAMES, now;
    if (i > 15)
        return -1;
    for (;;) {
        if (!MEM32(LOAD_REC(i) + 24))
            return 0;
        if (MEM8(0x06021971) != 0xFF)
            s1st_frame_wait(1);
        now = FRAMES;
        if (now - start > 599)
            start = now;
    }
}

/* record i's state (0 for a record past 15) */
ORIG(0x060121B8) s32 s1st_load_state(u32 i)
{
    if (i > 15)
        return 0;
    return MEM32(LOAD_REC(i) + 24);
}

/* the state of the first record queued or reading for a file, else 0 */
ORIG(0x060121F8) s32 s1st_file_busy(s32 id)
{
    s32 i, k = -1;
    for (i = 0; i <= 15; i++)
        if (MEM32(LOAD_REC(i) + 24) && MEM32(LOAD_REC(i)) == (u32)id) {
            k = i;
            break;
        }
    if (k == -1)
        return 0;
    return MEM32(LOAD_REC(k) + 24);
}

/* a read queued: (file id, to, byte offset, bytes, callback, its argument). Waits for a free record and a free load
 * slot (running the loader job when jobs run in sync, else frames); the file's slot, or a new one (the next with no
 * sectors left, its old file closed, the file opened - the CD error after 1,000 tries - with GFS's settings 32 and 3);
 * bytes over 0xFFFFF read the whole file (its size from GFS); with no address or an empty slot the file is sought to
 * the offset and, with bytes, its reading length set; with an address the record goes ahead and the loader job runs.
 * The record's index, or 99 without an address (the record dropped) */
ORIG(0x06012238) s32 s1st_load_cb(s32 id, u32 to, s32 offset, s32 bytes, u32 cb, u32 arg)
{
    s32 ssize, nsct, last, n, i, k;
    s32 h = 0;
    u32 slot = 0, rec;
    RC_CB_DECL;
    RR_CB_DECL;
    for (;;) {
        for (n = 0, i = 0; i <= 15; i++)
            if (MEM32(LOAD_REC(i) + 24))
                n++;
        if (n != 16)
            break;
        if (JOBS_SYNC)
            s1st_load_job();
        else
            s1st_frame_wait(1);
    }
    for (;;) {
        for (n = 0, i = 0; i <= 7; i++)
            if (MEM32(LOAD_SLOTS(i) + 4))
                n++;
        if (n != 8)
            break;
        if (JOBS_SYNC)
            s1st_load_job();
        else
            s1st_frame_wait(1);
    }
    for (k = 0; k <= 7; k++)
        if (MEM32(LOAD_SLOTS(k)) == (u32)id) {
            slot = LOAD_SLOTS(k);
            h = MEM32(slot + 8);
            break;
        }
    RR_CB_EARLY;
    LOAD_BUSY = 1;
    rec = LOAD_REC(MEM32(0x06024604));
    MEM32(rec) = id;
    MEM32(rec + 4) = to;
    MEM32(rec + 12) = bytes;
    MEM32(rec + 24) = 2;
    MEM32(rec + 16) = cb;
    MEM32(rec + 20) = arg;
    MEM32(rec + 8) = offset;
    RR_CB_CHECK;
    RC_CB_LOOKUP;
    RC_IF_MISS
    RR_IF_MISS
    {
    if (k == 8) {
        do {
            MEM32(0x060237D4) = (MEM32(0x060237D4) + 1) & 7;
            slot = LOAD_SLOTS(MEM32(0x060237D4));
        } while (MEM32(slot + 4));
        h = MEM32(slot + 8);
        if (h) {
            gfs_1A344(h);
            gfs_close(h);
        }
        for (i = 0; !(h = gfs_open(MEM32(rec))); )
            if (i++ == 999)
                s1st_cd_error();
        MEM32(slot + 8) = h;
        MEM32(slot) = MEM32(rec);
        MEM32(slot + 4) = 0;
        gfs_1A6C4(h, 32);
        gfs_1A5F4(h, 3);
    }
    if ((s32)MEM32(rec + 12) > 0xFFFFF) {
        gfs_19E84(h, &ssize, &nsct, &last);
        MEM32(rec + 12) = (nsct - 1) * ssize + last;
    } else
        nsct = ((s32)MEM32(rec + 12) + 0x7FF) / 0x800;
    RC_CB_NSCT;
    if (!MEM32(rec + 4) || !MEM32(slot + 4)) {
        gfs_19CD0(h, (s32)MEM32(rec + 8) / 0x800, 0);
        if (MEM32(rec + 12)) {
            gfs_1A294(h, nsct);
            MEM32(slot + 4) = nsct;
        }
        RC_CB_SEEKED;
    }
    RC_CB_KEEP;
    }
    if (MEM32(rec + 4)) {
        k = MEM32(0x06024604);
        MEM32(0x06024604) = k + 1;
        if (k + 1 > 15)
            MEM32(0x06024604) = 0;
        LOAD_STOP = 0;
    } else {
        k = 99;
        MEM32(rec + 24) = 0;
    }
    LOAD_BUSY = 0;
    if (MEM32(rec + 4))
        s1st_load_job();
    return k;
}

/* a whole file queued with a callback (id, to, callback, its argument) */
ORIG(0x0601249C) s32 s1st_load_cb_file(s32 id, u32 to, u32 cb, u32 arg)
{
    return s1st_load_cb(id, to, 0, 0x01000000, cb, arg);
}

/* a whole file queued (id, to) */
ORIG(0x060124BC) s32 s1st_queue_load(s32 id, u32 to)
{
    return s1st_load_cb(id, to, 0, 0x01000000, 0, 0);
}

/* part of a file queued (id, to, byte offset, bytes) */
ORIG(0x060124DC) s32 s1st_load_part(s32 id, u32 to, s32 offset, s32 bytes)
{
    return s1st_load_cb(id, to, offset, bytes, 0, 0);
}

/* a whole file loaded now (queued and waited for); 16 */
ORIG(0x060124F4) s32 s1st_load_file(s32 id, u32 to)
{
    s1st_queue_load(id, to);
    s1st_load_wait();
    return 16;
}

/* part of a file loaded now; 16 */
ORIG(0x06012510) s32 s1st_load_at(s32 id, u32 to, s32 offset, s32 bytes)
{
    s1st_load_part(id, to, offset, bytes);
    s1st_load_wait();
    return 16;
}

/* the sound system started: SOUND.ENV (0x1B4) loaded to 0x060A0000 and its driver and area map handed over, eight
 * settings from 0x060A8000, SOUND.TON (0x1B5) to tone bank 0 and SOUND.DAT (0x1B3) to 0x25A4E040, tone banks 0-1
 * registered, slots 2-7 at volume 127; the request queues emptied, no group or tone loaded, every slot's current id
 * -1, the next song started at once (mode 1), the SMPC setting's bit 0x100 copied to 0x06029D84's flag byte (0x80),
 * the overlay mode off, the queues unlocked; 0 */
/* Unpromoted Audio (OPT_FIX_UNPROMOTED_MUSIC, X007 x007_unit_sound) plays 0x01 / 0x03, STAFF.SEQ's songs #0 / #1, which
 * S3's sound layout has in a loaded group (28, with F_HONE.TON) where S2's had them resident: each such combat read
 * STAFF.SEQ (and F_HONE.TON) at its start and the battle map's group back at its end (P12, +92 frames). With the switch
 * the two songs are resident as SEQ bank 4: STAFF.SEQ's first 2,744 bytes (its header, the count made 2, and songs #0
 * and #1, which use tone bank 0 only) copied at the start-up to sound RAM 0xA500-0xAFB7, in the driver's area-list
 * room 0xA000-0xAFFF, of which the driver reads only the first 256 bytes (command 08's list 0, the one map it is sent)
 * and the start-up writes 0x404 (the map copy); zero in 1,321 saved states of S3's engine (ENGINE_NOTES "Unpromoted
 * themes resident") */
#define UNPROM_GROUP        28                     /* STAFF.SEQ's group (0x01 #0, 0x03 #1, 0x46 #2, 0x47 #3) */
#define UNPROM_AT           0xA500                 /* SEQ bank 4 in sound RAM */
#define UNPROM_BYTES        2744                   /* STAFF.SEQ's header and songs #0-#1: where song #2 starts */
#define UNPROM_BUF          0x060A0000             /* SOUND.ENV's buffer, free once the driver has it */
#define UNPROM_READY        (MEM16(0x25A00000 + UNPROM_AT) == 2)   /* bank 4 made (its count word; 0 after the start-up) */
ORIG(0x0601252C) s32 s1st_sound_init(void)
{
    struct { u32 drv; u16 drv_size; u32 map; u16 map_size; } env;
    s32 i;
#if OPT_FIX_UNPROMOTED_MUSIC
    u32 *m;
#endif
    s1st_load_file(0x1B4, 0x060A0000);
#if OPT_FIX_UNPROMOTED_MUSIC
    /* SEQ bank 4 (kind 1, id 4) added to the area map before its end entry (bit 7 of the first byte) */
    for (m = (u32 *)0x060A7E00; !(*m & 0x80000000); m += 2)
        ;
    m[2] = m[0];
    m[3] = m[1];
    m[0] = 0x14000000 | UNPROM_AT;
    m[1] = UNPROM_BYTES;
#endif
    env.drv = 0x060A0000;
    env.drv_size = 0x7E00;
    env.map = 0x060A7E00;
    env.map_size = 0x200;
    snd_17380(&env);
    snd_175F8(0);
    snd_1755C(0x060A8000, 4, 0, 0);
    snd_1755C(0x060A8004, 4, 0, 1);
    snd_1755C(0x060A8008, 4, 0, 2);
    snd_1755C(0x060A800C, 4, 1, 0);
    snd_1755C(0x060A8010, 4, 1, 1);
    snd_1755C(0x060A8014, 4, 1, 2);
    snd_1755C(0x060A8018, 4, 1, 3);
    snd_1755C(0x060A801C, 4, 2, 0);
    s1st_queue_load(0x1B5, 0x25A0B000);
    s1st_load_file(0x1B3, 0x25A4E040);
    snd_177E0(0, 0);
    snd_177E0(1, 0);
    snd_17754(0);
    snd_18824(7, 7);
    snd_188F8(0, 0);
    snd_176C8(15);
    for (i = 2; i <= 7; i++)
        snd_slot_volume((u8)i, 127, 0);
    MEM32(0x0602831C) = -1;
    MEM32(0x06028314) = -1;
    MEM32(0x0602387C) = 0;
    MEM32(0x06023878) = 0;
    MEM32(0x06023874) = 0;
    MEM32(0x06023870) = 0;
    MEM32(0x060238C0) = 1;
    for (i = 0; i <= 7; i++)
        MEM32(0x06023850 + i * 4) = -1;
    MEM32(0x06028318) = 0;
    MEM32(0x060238C8) = 0;
    if (MEM32(MEM32(0x06004F10) + 16) & 0x100)
        MEM8(MEM32(0x06029D84) + 3) = 0x80;
    MEM32(0x06021910) = 0;
    SND_LOCK = 0;
    MEM32(0x06021914) = 1;
#if OPT_FIX_UNPROMOTED_MUSIC
    /* bank 4 filled from STAFF.SEQ's first two sectors (when song #2 starts where expected: offset table entry 2, at +10)
     * and marked loaded (sl_area_load sets its size word's bit 31) */
    s1st_load_at(MEM32(0x06021558 + UNPROM_GROUP * 8), UNPROM_BUF, 0, UNPROM_BYTES);
    if (!MEM16(UNPROM_BUF + 10) && MEM16(UNPROM_BUF + 12) == UNPROM_BYTES) {
        MEM16(UNPROM_BUF) = 2;
        snd_1755C(UNPROM_BUF, UNPROM_BYTES, 1, 4);
    }
#endif
    return 0;
}

/* the sound request queues locked (the pump skips them) */
ORIG(0x06012724) void s1st_sound_lock(void)
{
    SND_LOCK = 1;
}

#define snd_start           CALLF(FN(0x06017BA8), void, (s32, s32, s32, s32))   /* sound: a song started (slot, SEQ bank, song, priority) */
#define snd_stop            CALLF(FN(0x06017CA8), void, (s32))         /* sound: a slot stopped */
#define snd_hold            CALLF(FN(0x06017D34), void, (s32))         /* sound: a slot held (the music, while a jingle plays) */
#define snd_release         CALLF(FN(0x06017DC0), void, (s32))         /* sound: a held slot let go */
#define snd_17A48           CALLF(FN(0x06017A48), void, (void))        /* sound: reset (with 0x06017AF8) */
#define snd_17AF8           CALLF(FN(0x06017AF8), void, (void))
#define snd_189C0           CALLF(FN(0x060189C0), void, (void *, s32)) /* sound: a slot's state (u16 flags & 0xFF00, a byte) */
#define cdc_1B6C0           CALLF(FN(0x0601B6C0), void, (void *))      /* CDC: CD audio played (from, to, mode) */
#define SND_JINGLE          MEM32(0x06028318)      /* frames left of the jingle: at 5 slot 1 stopped, at 1 the music let go */
#define SND_JWATCH          MEM32(0x060238C8)      /* the jingle's slot watched: when it ends early the timer drops to 3 */
#define SND_CUR(s)          MEM32(0x06023850 + (s) * 4)   /* a slot's current id (-1: none) */
#define SND_MODE            MEM32(0x060238C0)      /* how the next song starts: 1 at once, 2 faded in */
#define SND_SONG_MODE       MEM32(0x06023848)      /* SND_MODE when the current song was asked for */
#define SND_VOLUME          MEM32(0x0602384C)      /* the current song's volume (from 0x0602182C) */
#define SND_OVERLAY         MEM32(0x06021910)      /* songs on slot 1 over the held music (0xF6 / 0xF7) */
#define SND_SAVED           MEM32(0x0602190C)      /* the id 0xFA saved and 0xF9 plays */
#define SND_GROUP           MEM32(0x0602831C)      /* the group whose SEQ is loaded (bank 3) */
#define SND_TONE            MEM32(0x06028314)      /* the TON loaded (tone bank 2) */
#define SND_MR              MEM32(0x06023870)      /* the music queue (0x06023880, 8): read */
#define SND_MW              MEM32(0x06023874)      /*  and write */
#define SND_ER              MEM32(0x06023878)      /* the effect queue (0x060238A0, 8): read */
#define SND_EW              MEM32(0x0602387C)      /*  and write */
#define SND_MQ(i)           MEM32(0x06023880 + (i) * 4)
#define SND_EQ(i)           MEM32(0x060238A0 + (i) * 4)
#define SND_GROUPS          0x06021558             /* per group {SEQ file id, TON index (99: none)} */
#define SND_TONS            0x06021650             /* TON file ids */
#define SND_IDMAP           0x06021680             /* s16: per group (-1 ends) its {id, song} pairs (-1 ends) */
#define SND_VOLS            0x0602182C             /* s8 per music id: its volume */
#define SND_EFSLOT          0x06021674             /* s8 per effect id (0x200 up): its slot; 8 and up rotate 5-7 */
/* Quiet Walcuray (OPT_QUIET_WALCURAY, options.h): his hum, the driver's song player 2 level (sound RAM 0x9900 + 2 x 96
 * + 0x48; 127, WQ_NORMAL, as the start-up s1st_sound_init sets players 2-7), and that level for the switch's volume
 * (1 + quarters, round 39; 1 mute: 0): 25 % 32 steps, 50 % 16, 75 % 7 (20 log10(100 / volume) / 0.375, rounded) */
#define WQ_SE               0x284
#define WQ_NORMAL           127
#define WQ_LEVEL_NOW        MEM16(0x25A09A08)
#define WQ_STEPS(v)         ((v) == 2 ? 32 : (v) == 3 ? 16 : (v) == 4 ? 7 : 0)
#define WQ_LEVEL            (OPT_QUIET_WALCURAY == 1 ? 0 : WQ_NORMAL - WQ_STEPS(OPT_QUIET_WALCURAY))
#if CFG_HAS_WALCURAY
ORIG(0x06017EB8) s32 s1st_wq_level(s32 id);
#endif
/* Unbroken Music (options.h OPT_UNBROKEN_MUSIC, OPT_UNBROKEN_MUSIC_BATTLE): X007's UM_BEGIN, UM_END and UM_OVER around each
 * combat scene; the state between them in sound RAM's area-list room (0xA404-0xA4FF: past the 0x404 bytes the start-up
 * copies to 0xA000, below P12's bank 4 at 0xA500; zero in every saved state, read by nothing else: ENGINE_NOTES
 * "Unbroken Music"), so the start-up's clear of 0xB000 bytes of sound RAM sets it to none */
#define UM_ANY              (OPT(UNBROKEN_MUSIC) || OPT(UNBROKEN_MUSIC_BATTLE))
#ifdef PLATFORM_PC
/* PLATFORM_PC (12 Dec 2026, the owner's MS1 A: "let the last notes ring at every song change, as on the disc"): a song let go (stopped, held,
 * faded) rings on from the tone bank at 0x25A70800 until the next song's bank is read over it, or its score is in and starts. On the discs a read takes about 26
 * frames; here the file is there at once and cut the notes after 3. So a music-queue entry that reads a bank or a score waits in the queue, the effects
 * and the loads going on: SONG_OUT() as a song is let go, song_rings() before such a read (1: not yet). sf3_pc_song_out: 1ST's frame count + 1
 * at that moment, 0 none (the program's own variable: SF3PC p0/src/game_abi.cpp) */
#define SONG_RING           23              /* frames, and about 3 until the new bank is in */
extern u32 sf3_pc_song_out;
#define SONG_OUT()          (sf3_pc_song_out = MEM32(0x060214CC) + 1)
#define SONG_ON()           (sf3_pc_song_out = 0)
#define SONG_GOES(s)        do { if (SND_CUR(s) <= 0xFF) SONG_OUT(); } while (0)   /* (a music id plays there, no jingle) */
#define SONG_WAITS(n)       ((n) == 2)
#define SONG_READS(tone, group) ((SND_TONE != (u32)(tone) && (tone) != 99) || ((group) && SND_GROUP != (u32)(group)))
static s32 song_rings(s32 tone, s32 group)
{
    if (!SONG_READS(tone, group) || !sf3_pc_song_out) return 0;
    if (MEM32(0x060214CC) + 1 - sf3_pc_song_out < SONG_RING) return 1;
    SONG_ON();
    return 0;
}
#else
#define SONG_OUT()          ((void)0)
#define SONG_ON()           ((void)0)
#define SONG_GOES(s)        ((void)0)
#define SONG_WAITS(n)       0
#define song_rings(tone, group) 0
#endif
#define UM_STATE            MEM16(0x25A0A4F0)      /* UM_NONE .. UM_THROUGH */
#define UM_GROUP            MEM16(0x25A0A4F2)      /* SND_GROUP at UM_BEGIN (0xFFFF: none) */
#define UM_NONE             0
#define UM_ARMED            1                      /* a combat scene begun: its first song (or stop) holds the map's song */
#define UM_HELD             2                      /* the map's song paused on player 0, the scene's music on player 1 */
#define UM_LINGER           3                      /* UM_OVER: the combat song plays on (player 1) until the next music */
#define UM_THROUGH          4                      /* the component: the scene plays no music; the map's song goes on */
#if defined(PLATFORM_PC) || OPT_UNBROKEN_MUSIC || OPT_UNBROKEN_MUSIC_BATTLE
static s32 um_request(s32 id) __attribute__((section(".orig.0x0601293C"), noinline, used, no_reorder));
static s32 um_song(s32 id, s32 group, s32 song, s32 bank) __attribute__((section(".orig.0x0601293C"), noinline, used, no_reorder));
static void um_loaded(s32 arg) __attribute__((section(".orig.0x0601293C"), noinline, used, no_reorder));
#else
s32 um_request(s32 id);                                /* (not built: the calls are dropped with the switches off) */
s32 um_song(s32 id, s32 group, s32 song, s32 bank);
void um_loaded(s32 arg);
#endif
#define UM_GO_ON            0xFF                   /* um_loaded's argument's top byte: the map's song goes on (else the id
                                                    * started on player 1); 0 in every load the original queues */
#define SMPC_IREG(i)        MEM8(0x20100001 + (i) * 2)
#define SMPC_COMREG         MEM8(0x2010001F)
#define SMPC_SF             MEM8(0x20100063)
/* SMPC SETSMEM (0x17): SGL's copy of the saved setting (0x06004F10's +16), its bit 0x200 changed by OP, written back */
#define SMPC_SETSMEM(OP)                                                                                            \
    do {                                                                                                            \
        u32 smem;                                                                                                   \
        while (SMPC_SF & 1)                                                                                         \
            ;                                                                                                       \
        SMPC_SF = 1;                                                                                                \
        smem = MEM32(0x06004F10);                                                                                   \
        SMPC_IREG(0) = MEM32(smem + 16) >> 24;                                                                      \
        SMPC_IREG(1) = MEM32(smem + 16) >> 16;                                                                      \
        SMPC_IREG(2) = (MEM32(smem + 16) OP) >> 8;                                                                  \
        SMPC_IREG(3) = MEM32(smem + 16) OP;                                                                         \
        SMPC_COMREG = 0x17;                                                                                         \
        while (SMPC_SF & 1)                                                                                         \
            ;                                                                                                       \
    } while (0)

/* until the music queue is empty */
ORIG(0x06012730) void s1st_sound_flush(void)
{
    while (SND_MR != SND_MW)
        s1st_frame_wait(1);
}

/* frames waited for the jingle to end: at most 300, after 30 any held button ends the wait */
ORIG(0x0601276C) void s1st_sound_wait(void)
{
    s32 i = 0;
    do {
        s1st_frame_wait(1);
        if (!SND_JINGLE)
            return;
        if (i > 30 && PAD_HOLD)
            return;
    } while (++i <= 299);
}

/* (nothing calls it) CD audio: track t played whole, repeated (mode 15) when rep, after the music queue and the loads
 * are done; 0 */
ORIG(0x060127B0) s32 s1st_cd_track(s32 t, s32 rep)
{
    struct pos { s32 type; u8 track, index; };
    struct { struct pos from, to; u8 mode; } ply;
    s1st_sound_flush();
    s1st_load_wait();
    ply.from.type = 2;
    ply.from.track = t;
    ply.from.index = 0;
    ply.to.type = 2;
    ply.to.track = t;
    ply.to.index = 0;
    ply.mode = rep ? 15 : 0;
    cdc_1B6C0(&ply);
    return 0;
}

/* a group's SEQ loaded (its callback; arg = SEQ bank << 16 | song): the song started on slot 0, faded in from volume
 * 1 when it was asked for in mode 2; held again while a jingle plays */
ORIG(0x06012814) void s1st_song_start(s32 arg)
{
    if (UM_ANY && (u32)arg >> 24) {             /* (Unbroken Music) um_song's and um_map_on's loads, marked in the top byte */
        um_loaded(arg);
        return;
    }
    if (SND_SONG_MODE == 2) {
        snd_slot_volume(0, 1, 0);
        snd_start(0, (u8)(arg / 0x10000), (u8)arg, 3);
        snd_slot_volume(0, (u8)SND_VOLUME, 1);
    } else {
        snd_start(0, (u8)(arg / 0x10000), (u8)arg, 3);
        snd_slot_volume(0, (u8)SND_VOLUME, 0);
    }
    SONG_ON();
    if (SND_JINGLE)
        snd_hold(0);
}

/* a group's TON loaded (its callback): tone bank 2 registered */
ORIG(0x060128B4) void s1st_tone_loaded(void)
{
    snd_177E0(2, 0);
}

/* the current music id saved (for 0xF9) */
ORIG(0x060128C8) void s1st_sound_save(void)
{
    SND_SAVED = SND_CUR(0);
}

/* (nothing calls it) the saved music id set */
ORIG(0x060128DC) void s1st_sound_set_saved(s32 id)
{
    SND_SAVED = id;
}

#if defined(PLATFORM_PC) || CFG_HAS_BSOUNDS || CFG_HAS_MSOUNDS || CFG_HAS_MAPSOUNDS
/* (options2a, 27 Nov 2026; options.h OPT_MENU_BATTLE_SOUNDS, OPT_MENU_MENU_SOUNDS, OPT_MENU_MAP_SOUNDS) whether a jingle or an
 * effect (ID 0x100 up) is left out by its options row turned Off (config_page.h CFG_F_*_SOUNDS, flag byte 0x3A): a jingle
 * by Battle Map Sounds (round 40 S2 "B)"); while a combat scene runs (0x0601621C: X014's scene set-up sets it, its end
 * clears it) any effect by Battle Sounds; the four interface effects (0x200 cursor, 0x201 choose / advance, 0x202 refused,
 * 0x203 a window) by Menu Sounds; in a battle (flag 0x103) any other effect by Battle Map Sounds (S1 "A)"); else none. In
 * s1st_sound's section, after it (no_reorder: the section's start stays s1st_sound) */
ORIG(0x060128E8) __attribute__((no_reorder)) void s1st_sound(s32 id);      /* (declared first: GCC orders by declaration) */
static s32 s1st_sound_off(s32 id) __attribute__((section(".orig.0x060128E8"), noinline, used, no_reorder));
#define SOUND_ORDER         __attribute__((no_reorder))
#else
s32 s1st_sound_off(s32 id);                            /* (not built: the call is dropped with the switches off) */
#define SOUND_ORDER
#endif
#if CFG_HAS_TOWNS && !(defined(PLATFORM_PC) || CFG_HAS_BSOUNDS || CFG_HAS_MSOUNDS || CFG_HAS_MAPSOUNDS)
ORIG(0x060128E8) __attribute__((no_reorder)) void s1st_sound(s32 id);      /* (declared before s1st_town_keep: it stays the section's start) */
#undef SOUND_ORDER
#define SOUND_ORDER         __attribute__((no_reorder))
#endif
#if CFG_HAS_TOWNS
static s32 s1st_town_keep(s32 id) __attribute__((section(".orig.0x060128E8"), noinline, used, no_reorder));
#else
s32 s1st_town_keep(s32 id);                            /* (not built: the call is dropped with the places off) */
#endif

/* a sound command queued: up to 0xFF on the music queue (dropped when it is the current music), the rest (jingles
 * 0x100-0x1FF, effects 0x200 up) on the effect queue; the queues locked meanwhile. (options2a) With a sound row's item, a
 * jingle or effect its row turns off is not queued (s1st_sound_off). (OPT_FIX_WINDOW_SOUND_REPEAT) The window sound 0x203
 * is not queued while one waits in the effect queue (between its read and write indexes) */
ORIG(0x060128E8) SOUND_ORDER void s1st_sound(s32 id)
{
    u32 w, q, i;
    if ((CFG_ON(BATTLE_SOUNDS) || CFG_ON(MENU_SOUNDS) || CFG_ON(MAP_SOUNDS)) && id > 0xFF && s1st_sound_off(id))
        return;
    SND_LOCK = 1;
    if (id > 0xFF) {
        w = 0x0602387C;
        q = 0x060238A0;
        if (OPT(FIX_WINDOW_SOUND_REPEAT) && id == 0x203)       /* (options.h) a window sound already waiting: not again */
            for (i = SND_ER; i != SND_EW; i = (i + 1) & 7)
                if (SND_EQ(i) == 0x203)
                    goto out;
    } else {
        if ((u32)id == SND_CUR(0))
            goto out;
        if (CFG_HAS_TOWNS && s1st_town_keep(id))
            goto out;
        w = 0x06023874;
        q = 0x06023880;
    }
    i = MEM32(w);
    MEM32(q + i * 4) = id;
    MEM32(w) = (i + 1) & 7;
out:
    SND_LOCK = 0;
}

#if CFG_HAS_TOWNS
/* (Unbroken Music, Continues in towns; the owner, 3 Dec 2026, round 84 TM1 "anywhere that plays them": one rule for the rows
 * and the scripts) a request for a place's song (0x1C HQ, 0x1D Blacksmith, 0x1E Pub, 0x13 Church) is dropped when that place
 * is on (its bit of the options nibble, GS +0x118 high, differs from the build's default), another song plays on slot 0 and
 * no battle runs (flag 0x103: a battle's cutscene keeps its own request); so a script's start of the song (a scene's
 * s1st_sound_cmd, S1 X1MY_RM / X1RINOIN / X1RINO / X1YAKA3, S2 X1B_ROYA, ...) keeps the town's song like the arrival's
 * row (X002 x002_town_song). Nothing playing (SND_CUR -1) plays it */
static s32 s1st_town_keep(s32 id)
{
    s32 p = 0, x1;
    u8 *g = (u8 *)MEM32(0x0602A054);
    if (id == 0x1D)
        p = 2;
    else if (id == 0x1E)
        p = 4;
    else if (id == 0x1C)
        p = 1;
    else if (id == 0x13)
        p = 8;
    if (!(p & CFG_TOWNS_PRESENT) || SND_CUR(0) == (u32)-1)
        return 0;
    if (!((g[CFG_B_D] >> 4 ^ CFG_TOWNS_DEF) & p))
        return 0;
    if (CFG_FLAGS[0x103 >> 3] & 1 << (0x103 & 7))
        return 0;
    x1 = *(s16 *)(MEM32(0x06030260) + 16 * *(s16 *)(g + 16) + 2);
    return !CFG_TOWN_EXEMPT_SCRIPT(x1);       /* (r85 TM5: a scene that is no building within a town keeps its own song) */
}
#endif

#if defined(PLATFORM_PC) || CFG_HAS_BSOUNDS || CFG_HAS_MSOUNDS || CFG_HAS_MAPSOUNDS
static s32 s1st_sound_off(s32 id)
{
    if (id <= 0x1FF)
        return CFG_ON(MAP_SOUNDS) && !CFG_F_GET(CFG_F_MAP_SOUNDS, CFG_DEF_SOUNDS, CFG_LAST_ONOFF);
    if (MEM32(0x0601621C))
        return CFG_ON(BATTLE_SOUNDS) && !CFG_F_GET(CFG_F_BATTLE_SOUNDS, CFG_DEF_SOUNDS, CFG_LAST_ONOFF);
    if (id <= 0x203)
        return CFG_ON(MENU_SOUNDS) && !CFG_F_GET(CFG_F_MENU_SOUNDS, CFG_DEF_SOUNDS, CFG_LAST_ONOFF);
    if (CFG_FLAGS[0x103 >> 3] & 1 << (0x103 & 7))
        return CFG_ON(MAP_SOUNDS) && !CFG_F_GET(CFG_F_MAP_SOUNDS, CFG_DEF_SOUNDS, CFG_LAST_ONOFF);
    return 0;
}
#endif

/* the sound pump (unless the queues are locked): the jingle timer first (an early end of the jingle drops it to 3;
 * at 5 slot 1 stopped, at 1 the music let go, slot 1 and the overlay mode cleared), then one effect-queue entry
 * (jingle: the music held, slot 1 at 105, 0x1C2 frames; effect: on its slot, priority 2 on slot 2, else 1), else one
 * music-queue entry: 0 stop slots 0-1, 0xF0 fade out, 0xF1 fade the next song in, 0xF2/0xF3 volume to 3/4 / back,
 * 0xF4/0xF5 the SMPC setting's bit 0x200 cleared/set (and 0x06029D84's flag byte), 0xF6 overlay on (the music at
 * volume 1), 0xF7 overlay off (slot 1 faded, the music back in 30 frames; not in overlay: as 0xF9) (with banks.h
 * BANK_PD_MUSIC_PAUSE, the Premium Disc's: 0xF6 holds slot 0, 0xF7 lets it go), 0xF8 nothing,
 * 0xF9 the saved id played, 0xFA the current id saved, 0xFB/0xFC/0xFD/0xFE slots 2/3/4-7/1 stopped, 0xFF reset; any
 * other id is music: its song found in group 0 or the loaded group, else any group, else resident song 0; in
 * overlay mode it plays on slot 1 when its group is resident or loaded (else overlay mode ends); otherwise on slot
 * 0: the group's TON and SEQ loaded first when they differ (their callbacks start it), else started now */
ORIG(0x0601293C) CD_STALL_ORDER void s1st_sound_pump(void)
{
    struct { u16 flags; u8 b; } st;
    s32 n, id, slot, group, song, bank, tone, i;
    s16 *p;
    if (SND_LOCK)
        return;
    SND_LOCK = 1;
    if (SND_JINGLE) {
        n = 0;
        if (SND_JWATCH && (s32)SND_JINGLE <= 0x1A3) {
            snd_189C0(&st, 1);
            if (st.flags == 0) {
                SND_JINGLE = 3;
                SND_JWATCH = 0;
            }
        }
        if (SND_JINGLE == 5) {
            snd_stop(1);
            n++;
        }
        if (SND_JINGLE == 1) {
            /* (Unbroken Music) a jingle in a combat scene leaves the map's song held for UM_END */
            if (SND_CUR(0) != (u32)-1 && !(UM_ANY && UM_STATE == UM_HELD)) {
                snd_release(0);
                n++;
            }
            SND_CUR(1) = -1;
            SND_JINGLE = 0;
            SND_OVERLAY = 0;
        } else
            SND_JINGLE--;
        if (n)
            goto out;
    }
    if (SND_EW != SND_ER) {
        id = SND_EQ(SND_ER);
        if (id <= 0x1FF) {
            if (UM_ANY && UM_STATE == UM_LINGER)
                UM_STATE = UM_NONE;                 /* (Unbroken Music) the jingle takes player 1 from the combat song */
            snd_hold(0);
            snd_slot_volume(1, 105, 0);
            snd_start(1, 1, (u8)SND_EQ(SND_ER), 2);
            SND_JINGLE = 0x1C2;
            SND_JWATCH = 1;
            SND_CUR(1) = SND_EQ(SND_ER);
        } else {
            slot = MEMS8(SND_EFSLOT + id);
            if (slot > 7) {
                slot = MEM32(0x06021918);
                MEM32(0x06021918) = slot + 1;
                if (slot + 1 == 8)
                    MEM32(0x06021918) = 5;
            }
            song = SND_EQ(SND_ER) - 0x200;
#if OPT_QUIET_WALCURAY
            /* Quiet Walcuray (options.h): player 2's level set for Walcuray's hum in S3's scenes, back to 127 for
             * any other effect there; muted, player 2 stopped instead */
            n = WQ_NORMAL;
#if CFG_HAS_WALCURAY
            if (slot == 2)
                n = s1st_wq_level(id);              /* (OPT_CONFIG_PAGE: the game state's level; the helper below) */
#else
            if (slot == 2 && id == WQ_SE && BANK_ACTIVE == BANK_S3)
                n = WQ_LEVEL;
#endif
            if (slot == 2 && n && WQ_LEVEL_NOW != (u32)n)
                snd_slot_volume(2, n, 0);
            if (!n)
                snd_stop(2);
            else
#endif
            if (slot == 2)
                snd_start((u8)slot, 0, (u8)song, 2);
            else
                snd_start((u8)slot, 0, (u8)song, 1);
            SND_CUR(slot) = SND_EQ(SND_ER);
        }
        SND_ER = (SND_ER + 1) & 7;
        goto out;
    }
    if (SND_MW == SND_MR)
        goto out;
    id = SND_MQ(SND_MR);
    if (UM_ANY && (n = um_request(id))) {
        if (SONG_WAITS(n)) goto out;                       /* (PLATFORM_PC, song_rings: not yet) */
        id = 0xF8;                                  /* (Unbroken Music) taken: the entry done as "nothing" */
    }
    switch (id) {
    case 0x00:
        SONG_GOES(0);
        for (i = 0; i <= 1; i++) {
            EMB_STOP((u8)i);                        /* (OPT_SYNC_EMBLEM, EM14 A: slot 0's dong faded first) */
            SND_CUR(i) = -1;
        }
        break;
    case 0xF0:
        SONG_GOES(0);
        EMB_UNLESS_RINGS
        snd_slot_volume(0, 0, 1);
        SND_CUR(0) = -1;
        break;
    case 0xF1:
        SND_MODE = 2;
        break;
    case 0xF2:
        snd_slot_volume(0, (s32)SND_VOLUME * 3 / 4 & 0xFF, 1);
        break;
    case 0xF3:
        snd_slot_volume(0, (u8)SND_VOLUME, 1);
        break;
    case 0xF4:
        MEM8(MEM32(0x06029D84) + 3) = 0;
        SMPC_SETSMEM(& ~0x200);
        /* (options2a, OPT_MENU_SOUND_MUTE) Sound Channel's Mute (+0xFD 2, sent as 0xF4): the driver's master volume 0,
         * else 15 (the start-up's); a refused command (the driver's queue full) is tried again at the next pump */
        if (CFG_ON(SOUND_MUTE) && snd_master(CFG_STATE[0xFD] == 2 ? 0 : 15))
            goto out;
        break;
    case 0xF5:
        MEM8(MEM32(0x06029D84) + 3) = 0x80;
        SMPC_SETSMEM(| 0x200);
        if (CFG_ON(SOUND_MUTE) && snd_master(15))
            goto out;
        break;
    case 0xF6:
        if (BANK_PD_MUSIC_PAUSE) {              /* (banks.h) the PD's: the music paused (PD 0x06012DB6) */
            snd_hold(0);
            break;
        }
        if (!SND_OVERLAY) {
            snd_slot_volume(0, 1, 0);
            SND_OVERLAY = 1;
        }
        break;
    case 0xF7:
        if (BANK_PD_MUSIC_PAUSE) {              /* the PD's: the music resumed (PD 0x06012DBC) */
            snd_release(0);
            break;
        }
        if (SND_OVERLAY == 1) {
            snd_slot_volume(1, 0, 1);
            SND_JINGLE = 30;
            SND_JWATCH = 0;
            break;
        }
        id = SND_SAVED;
        goto music;
    case 0xF8:
        break;
    case 0xF9:
        id = SND_SAVED;
        goto music;
    case 0xFA:
        SND_SAVED = SND_CUR(0);
        break;
    case 0xFB:
        snd_stop(2);
        break;
    case 0xFC:
        snd_stop(3);
        break;
    case 0xFD:
        snd_stop(4);
        snd_stop(5);
        snd_stop(6);
        snd_stop(7);
        break;
    case 0xFE:
        snd_stop(1);
        break;
    case 0xFF:
        snd_17A48();
        snd_17AF8();
        SND_ER = 0;
        SND_EW = 0;
        SND_MR = 0;
        SND_MW = 0;
        for (i = 0; i <= 7; i++)
            SND_CUR(i) = -1;
        SONG_ON();
        break;
    default:
    music:
        /* group 0 and the loaded group first */
        group = 999;
        song = 0;
        p = (s16 *)SND_IDMAP;
        for (;;) {
            s32 g = *p++;
            if (g == -1)
                break;
            if (g == 0 || g == (s32)SND_GROUP) {
                for (; *p != -1; p += 2)
                    if (*p == id) {
                        song = p[1];
                        group = g;
                        goto found;
                    }
                p++;
            } else if (*p++ != -1)
                while (*p++ != -1)
                    ;
        }
    found:
        if (group == 999) {
            /* then any group, else resident song 0 */
            group = 0;
            song = 0;
            p = (s16 *)SND_IDMAP;
            for (;;) {
                s32 g = *p++;
                if (g == -1)
                    break;
                for (; *p != -1; p += 2)
                    if (*p == id) {
                        group = g;
                        song = p[1];
                        goto found2;
                    }
                p++;
            }
        }
    found2:
        bank = group ? 3 : 2;
#if OPT_FIX_UNPROMOTED_MUSIC
        /* STAFF.SEQ's songs #0-#1 (0x01, 0x03) from the resident bank 4: started at once, the loaded group and TON kept */
        if (group == UNPROM_GROUP && song <= 1 && UNPROM_READY) {
            group = 0;
            bank = 4;
        }
#endif
        if (UM_ANY && (n = um_song(id, group, song, bank))) {
            if (SONG_WAITS(n)) goto out;                   /* (PLATFORM_PC, song_rings: not yet) */
            break;                                  /* (Unbroken Music) a combat scene's music on player 1 */
        }
        if (SND_OVERLAY) {
            if (group && SND_GROUP != (u32)group) {
                SND_OVERLAY = 0;
            } else {
                if (SND_CUR(1) == (u32)id)
                    break;
                snd_slot_volume(1, (u8)MEMS8(SND_VOLS + id), 0);
                snd_start(1, (u8)bank, (u8)song, 2);
                SND_CUR(1) = id;
                break;
            }
        }
        if (SND_CUR(0) == (u32)id)
            break;
        EMB_HELD(group)                             /* (OPT_SYNC_EMBLEM, EM14 A: a song started at once waits for the fade) */
#ifdef PLATFORM_PC
        tone = MEM32(SND_GROUPS + group * 8 + 4);
        if (SONG_READS(tone, group) && SND_CUR(0) != (u32)-1) {
            snd_stop(0);                            /* (as the read below does; the same request comes back at the next pump) */
            SND_CUR(0) = -1;
            SONG_OUT();
        }
        if (song_rings(tone, group)) goto out;
#endif
        SND_SONG_MODE = SND_MODE;
        SND_VOLUME = MEMS8(SND_VOLS + id);
        SND_MODE = 1;
        tone = MEM32(SND_GROUPS + group * 8 + 4);
        if (SND_TONE != (u32)tone && tone != 99) {
            EMB_STOP(0);                            /* (OPT_SYNC_EMBLEM, EM14 A: the read queued now, started after the fade) */
            s1st_load_cb_file(MEM32(SND_TONS + tone * 4), 0x25A70800, FN(0x060128B4), 0);
            SND_TONE = tone;
        }
        if (group && SND_GROUP != (u32)group) {
            EMB_STOP(0);
            s1st_load_cb_file(MEM32(SND_GROUPS + group * 8), 0x25A6A800, FN(0x06012814), bank << 16 | song);
            SND_GROUP = group;
        } else
            s1st_song_start(bank << 16 | song);
        SND_CUR(0) = id;
        break;
    }
    SND_MR = (SND_MR + 1) & 7;
out:
    EMB_STEP;                                       /* (OPT_SYNC_EMBLEM, EM14 A: the dong's fade, its next level or its end) */
    SND_LOCK = 0;
}

#if OPT_FIX_CD_STALL
/* (options.h OPT_FIX_CD_STALL; in s1st_sound_pump's slot) the load job paused (LOAD_STOP) with a read pending: the
 * paused frames counted in LOAD_FRAMES's high half (the job drops it when it next counts); at 31, every load slot open
 * for read-ahead only (sectors left, no queued read of its file) dropped as s1st_load_drop drops a file (stopped,
 * closed: a later read opens it again) and the pause lifted. SF3X build 55's watchdog (cart/boot.c cd_queue_tick)
 * did the same; files with a queued read stay open (closing one under transfer overwrote work RAM in build 54) */
static void s1st_load_unstall(void)
{
    u32 s, r, i;
    if (LOAD_BUSY || !MEM32(LOAD_REC(LOAD_INDEX) + 24) || (LOAD_FRAMES += 0x10000) < 31 << 16)
        return;
    for (i = 0; i <= 7; i++) {
        s = LOAD_SLOTS(i);
        if (!MEM32(s + 8) || !MEM32(s + 4))
            continue;
        for (r = 0; r <= 15 && !(MEM32(LOAD_REC(r) + 24) && MEM32(LOAD_REC(r)) == MEM32(s)); r++)
            ;
        if (r > 15)
            s1st_load_drop(MEM32(s));
    }
    LOAD_FRAMES = (u16)LOAD_FRAMES;
    LOAD_STOP = 0;
}
#endif

#if OPT_SYNC_EMBLEM && !defined(PLATFORM_PC)
/* (OPT_SYNC_EMBLEM, the owner's EM14 A of 14 Dec 2026: "Fade the dong out over about 0.3 s first"; in the pump's slot after
 * it) at the end of each pump, while a fade is under way (sync_emblem.h EMBLEM_FADE_AT, its first V-blank): slot 0's level for
 * the fade's V-blank t (counted from its start + 2): EMBLEM_VOLUME less 7 levels a V-blank, 1 at EMBLEM_FADE (about 2.6 dB a
 * V-blank, set at once at the pump's frames, the odd V-blanks); after it slot 0 stopped (the dong ends 47 dB down) and the ring
 * and the fade forgotten, which lets the load job start its next read */
static void emb_fade(void)
{
    u32 t;
    if (!EMBLEM_FADE_AT)
        return;
    t = FRAMES - EMBLEM_FADE_AT + 2;
    if (t <= EMBLEM_FADE) {
        snd_slot_volume(0, EMBLEM_VOLUME - (EMBLEM_VOLUME - 1) / EMBLEM_FADE * t, 0);
        return;
    }
    snd_stop(0);
    EMBLEM_FADE_AT = 0;
    EMBLEM_RING = 0;
}

/* for a music-queue request that would end what slot 0 plays (0x00, 0xF0, a song on slot 0): 1 while the switch emblem's dong
 * rings there (EMBLEM_RING ahead, 1ST's own id on slot 0 still -1: the fade started now, its first level set at the pump's end)
 * or its fade is under way: slot 0 is left to emb_fade. 0, the ring forgotten, once the dong has ended or the fade is over: as
 * before. (The pump runs on odd V-blanks, so a start is never 0) */
static s32 emb_rings(void)
{
    u32 now = FRAMES;
    if (EMBLEM_FADE_AT)
        return 1;
    if (!EMBLEM_RING)
        return 0;
    if (SND_CUR(0) == (u32)-1 && (s32)(EMBLEM_RING - now) > 0) {
        EMBLEM_FADE_AT = now;
        return 1;
    }
    EMBLEM_RING = 0;
    return 0;
}

/* (the pump's snd_stop for slots 0 and 1 in 0x00 and before a song's read) slot s stopped, but not slot 0 while the dong rings
 * there or fades (emb_rings) */
static void emb_stop(s32 s)
{
    if (s || !emb_rings())
        snd_stop(s);
}

/* (the load job, before it starts a queued read) 1 while the fade is under way, for at most EMBLEM_HOLD V-blanks from its start
 * (the pump ends it after EMBLEM_FADE; the limit only if the pump has not come): no read started, so a song's file queued at the
 * request (into SEQ bank 3 or tone bank 2, where the dong's own banks are) is read once slot 0 is stopped, still ahead of the
 * reads queued after it. The job's stop (LOAD_STOP, set with GFS idle) is lifted, as a started read lifts it, so the job comes
 * back at its next call */
static s32 emb_holds(void)
{
    u32 at = EMBLEM_FADE_AT;
    if (!at || FRAMES - at >= EMBLEM_HOLD)
        return 0;
    LOAD_STOP = 0;
    return 1;
}
#endif

#if defined(PLATFORM_PC) || OPT_UNBROKEN_MUSIC || OPT_UNBROKEN_MUSIC_BATTLE
/* (Unbroken Music, in the pump's slot after it) 1 when the id map lists ID in group G */
static s32 um_listed(s32 id, s32 g) __attribute__((section(".orig.0x0601293C"), noinline, used, no_reorder));
static s32 um_listed(s32 id, s32 g)
{
    s16 *p = (s16 *)SND_IDMAP;
    for (;;) {
        s32 k = *p++;
        if (k == -1)
            return 0;
        for (; *p != -1; p += 2)
            if (k == g && *p == id)
                return 1;
        p++;
    }
}

/* (s1st_song_start, the callback of um_song's and um_map_on's loads; also called by them when no load is needed) ARG's top
 * byte UM_GO_ON: the map's song goes on, from level 1 faded up to its volume as 0xF1 fades a song in (s1st_song_start),
 * held again while a jingle plays. Otherwise ARG = id << 24 | SEQ bank << 16 | song: that song started on player 1 as
 * s1st_song_start starts one on player 0 (priority 3, then its volume), unless player 1 was stopped or given another song
 * meanwhile */
static void um_loaded(s32 arg)
{
    u32 id = (u32)arg >> 24;
    if (id == UM_GO_ON) {
        snd_slot_volume(0, 1, 0);
        snd_release(0);
        snd_slot_volume(0, (u8)SND_VOLUME, 1);
        SONG_ON();
        if (SND_JINGLE)
            snd_hold(0);
        return;
    }
    if (SND_CUR(1) != id)
        return;
    snd_start(1, (u8)(arg >> 16), (u8)arg, 3);
    snd_slot_volume(1, (u8)MEMS8(SND_VOLS + id), 0);
    SONG_ON();
}

/* UM_END: player 1 stopped; the map's song (SND_CUR(0)) goes on where it was paused. When the scene's song took SEQ bank 3
 * or tone bank 2 from it (its group, the one loaded at UM_BEGIN, or its TON), they are read back to the same addresses
 * first, as 0xF9 reads them in the original, and it goes on from the load's callback: the paused player's place (its
 * record and channel records, untouched while paused) points into the same bytes again. (PLATFORM_PC) 1: not yet (song_rings) */
static s32 um_map_on(void) __attribute__((section(".orig.0x0601293C"), noinline, used, no_reorder));
static s32 um_map_on(void)
{
    s32 g = (s16)UM_GROUP, t;
    SONG_GOES(1);
    snd_stop(1);
    SND_CUR(1) = -1;
    if (g <= 0 || !um_listed(SND_CUR(0), g))
        g = 0;
    t = MEM32(SND_GROUPS + g * 8 + 4);
    if (song_rings(t, g)) return 1;
    if (SND_TONE != (u32)t && t != 99) {
        s1st_load_cb_file(MEM32(SND_TONS + t * 4), 0x25A70800, FN(0x060128B4), 0);
        SND_TONE = t;
    }
    if (g && SND_GROUP != (u32)g) {
        s1st_load_cb_file(MEM32(SND_GROUPS + g * 8), 0x25A6A800, FN(0x06012814), (u32)UM_GO_ON << 24);
        SND_GROUP = g;
    } else
        um_loaded((s32)((u32)UM_GO_ON << 24));
    return 0;
}

/* player 1's music (a music id there, not a jingle): 0xF2 to 3/4 of its volume, 0xF3 back (faded), 0xF0 faded out */
static void um_volume1(s32 id) __attribute__((section(".orig.0x0601293C"), noinline, used, no_reorder));
static void um_volume1(s32 id)
{
    u32 c = SND_CUR(1);
    s32 v;
    if (c > 0xFF)
        return;
    v = MEMS8(SND_VOLS + c);
    if (id == 0xF0) {
        snd_slot_volume(1, 0, 1);
        SND_CUR(1) = -1;
    } else
        snd_slot_volume(1, id == 0xF2 ? v * 3 / 4 & 0xFF : (u8)v, 1);
}

/* a music-queue entry in Unbroken Music's states, before the pump's own handling: 1 when it is taken here.
 * UM_BEGIN arms (the component: UM_THROUGH); UM_END lets the map's song go on; UM_OVER drops it (the combat ended the
 * battle: the combat song plays on until the next music, as the original's does). Armed or held, a stop (0x00, a monster's
 * silent turn or X014's level-up) holds the map's song and stops player 1 only; held, 0xF0 / 0xF2 / 0xF3 work on player 1
 * and 0xF9 is UM_END. Lingering, the next music first stops player 1. Through, the music ids and 0xF2 / 0xF3 are dropped
 * and a stop stops player 1 only. The rest go on to the pump (a music id to um_song after its lookup) */
static s32 um_request(s32 id)
{
    s32 st = UM_STATE;
    if (id == UM_BEGIN) {
        UM_GROUP = (u16)SND_GROUP;
        UM_STATE = OPT(UNBROKEN_MUSIC_BATTLE) ? UM_THROUGH : UM_ARMED;
        return 1;
    }
    if (id == UM_END || (id == 0xF9 && st == UM_HELD)) {
        if (st == UM_HELD && um_map_on()) return 2;
        UM_STATE = UM_NONE;
        return 1;
    }
    if (id == UM_OVER) {
        UM_STATE = UM_NONE;
        if (st == UM_HELD) {
            snd_stop(0);
            SND_CUR(0) = -1;
            UM_STATE = UM_LINGER;
        }
        return 1;
    }
    if (st == UM_NONE)
        return 0;
    if (id == 0xFF) {
        UM_STATE = UM_NONE;
        return 0;
    }
    if (st == UM_THROUGH) {
        if (id == 0x00) {
            snd_stop(1);
            SND_CUR(1) = -1;
            return 1;
        }
        return id < 0xF0 || id == 0xF2 || id == 0xF3;
    }
    if ((st == UM_HELD || st == UM_LINGER) && (id == 0xF0 || id == 0xF2 || id == 0xF3)) {
        um_volume1(id);
        return 1;
    }
    if (st == UM_LINGER) {
        if (id < 0xF0 || id == 0xF7 || id == 0xF9 || id == 0x00) {
            SONG_GOES(1);
            snd_stop(1);
            SND_CUR(1) = -1;
            UM_STATE = UM_NONE;
        }
        return 0;
    }
    if (id == 0x00) {
        if (SND_CUR(0) != (u32)-1) {
            snd_hold(0);
            if (st == UM_ARMED) SONG_OUT();
        }
        snd_stop(1);
        SND_CUR(1) = -1;
        UM_STATE = UM_HELD;
        return 1;
    }
    return 0;
}

/* a combat scene's music (armed or held; not the map's own id, which the original leaves playing): the map's song held
 * on player 0 (the driver's pause: its sequence position kept) and this one started on player 1 at its volume; from a
 * group that isn't loaded, its TON and SEQ read first as the pump reads them for player 0 (player 1 stopped meanwhile),
 * and started by the load's callback. 1 when taken (PLATFORM_PC: 2, not yet: song_rings) */
static s32 um_song(s32 id, s32 group, s32 song, s32 bank)
{
    s32 tone, st = UM_STATE;
    if ((st != UM_ARMED && st != UM_HELD) || (u32)id == SND_CUR(0))
        return 0;
    if (SND_CUR(0) != (u32)-1) {
        snd_hold(0);
        if (st == UM_ARMED) SONG_OUT();
    }
    UM_STATE = UM_HELD;
    if (SND_CUR(1) == (u32)id)
        return 1;
#ifdef PLATFORM_PC
    tone = MEM32(SND_GROUPS + group * 8 + 4);
    if (SONG_READS(tone, group) && SND_CUR(1) <= 0xFF) {
        snd_stop(1);
        SND_CUR(1) = -1;
        SONG_OUT();
    }
    if (song_rings(tone, group)) return 2;
#endif
    SND_CUR(1) = id;
    tone = MEM32(SND_GROUPS + group * 8 + 4);
    if (SND_TONE != (u32)tone && tone != 99) {
        snd_stop(1);
        s1st_load_cb_file(MEM32(SND_TONS + tone * 4), 0x25A70800, FN(0x060128B4), 0);
        SND_TONE = tone;
    }
    if (group && SND_GROUP != (u32)group) {
        snd_stop(1);
        s1st_load_cb_file(MEM32(SND_GROUPS + group * 8), 0x25A6A800, FN(0x06012814), (u32)id << 24 | bank << 16 | song);
        SND_GROUP = group;
    } else
        um_loaded((s32)((u32)id << 24 | bank << 16 | song));
    return 1;
}
#endif

#if CFG_HAS_WALCURAY
/* (OPT_CONFIG_PAGE, 24 Nov 2026) Quiet Walcuray's level for an effect started on song player 2 (s1st_sound_pump): his hum
 * (WQ_SE) in S3's scenes at the game state's level (config_page.h CFG_WALCURAY: the level + 1; 0 the switch's, WQ_LEVEL),
 * any other effect at 127. In sl_seq_volume's dead tail: the pump's slot has no room for the read */
HELPER(0x06017EB8)
ORIG(0x06017EB8) s32 s1st_wq_level(s32 id)
{
    s32 n;
    if (id != WQ_SE || BANK_ACTIVE != BANK_S3)
        return WQ_NORMAL;
    n = CFG_STATE[CFG_B_C] - 1;
    return n < 0 ? WQ_LEVEL : n;
}
#endif

#if OPT_SPELL_SLOTS && (!OPT_CART_CODE || defined(PLATFORM_PC))   /* the PC: SS_GET / SS_LIST always call these by address (spell_slots.h has no cartridge arm there), and a gated ORIG would otherwise run sl_cmd09's middle (review rev3 P1) */
/* OPT_SPELL_SLOTS (spell_slots.h): the accessor every reader of a unit's spells calls. In 1ST (5 Dec 2026; X003 until then, +248
 * bytes that left FIRST_PERSON no room there): 1ST is loaded once at boot and resident for the whole game, wherever a reader runs
 * (battle, field, HQ, the battle skip's overlay, the PD's X026). Slot k (0-7) of a unit: id | level << 16, 0 empty: the record's
 * four (+0x24-+0x2B) for any unit, the class table's (4) and the record's extension (5 accessory, 6 Merchant, 7 Skill) for a
 * character. In sl_cmd09's dead tail (the sound library's command 0x09, 0x06018000: slot 344 bytes, its C 144; the original is one
 * function with no entry inside it, slot_refs finds no pointer into the slot): x002_record is X002's export 11, resident with
 * every reader as with X003. A helper longer than its room goes to a free part with a jump here (hybrid.py --pack, the relink) */
#define s1st_x002_record    CALLF(0x0602A084, u8 *, (s32))             /* X002 export 11: a unit's record */

HELPER(0x06018090)
__attribute__((noinline, noclone, optimize("no-tree-switch-conversion", "no-jump-tables")))
ORIG(0x06018090) u32 s1st_ss_slot(s32 unit, s32 k)
{
    return ss_slot(unit, s1st_x002_record(unit), k);
}

/* the 8-entry list (spell_slots.h ss_list): list[k] = slot k {id, level} of a unit, 0 when empty; the number filled. The
 * phase-2 menus draw their 2 x 4 boxes from it. Next to s1st_ss_slot in the same tail */
HELPER(0x06018108)
__attribute__((noinline, noclone, optimize("no-tree-switch-conversion", "no-jump-tables")))
ORIG(0x06018108) s32 s1st_ss_list(s32 unit, ss_entry_t *list)
{
    s32 k, n = 0;
    u32 v;
    for (k = 0; k < 8; k++) {
        v = s1st_ss_slot(unit, k);          /* the slot helper next to it: ss_list's eight inlined slots were 128 bytes */
        list[k].id = (spell_t)v;
        list[k].lv = (u8)(v >> 16);
        if ((spell_t)v)
            n++;
    }
    return n;
}
#endif

/* the word LZ decompressor (hand-written assembly in the original): flag words give 16 flags from the top (0: a
 * literal word, 1: a command word: offset in words << 5 | count - 2, copied from the output behind; 0 ends). A flag
 * word of 0 means 16 literal words, which the original copies by longs where both pointers allow it (the same
 * stores here, for VRAM). 0 */
ORIG(0x06012FF8) s32 s1st_decompress(u32 src, u32 dst)
{
    const u16 *s = (const u16 *)src;
    volatile u16 *d = (volatile u16 *)dst;
    u32 flags = 0x80000000;
    for (;;) {
        u32 bit = flags >> 31;
        u16 w;
        s32 n, off;
        flags <<= 1;
        w = *s++;
        if (!bit) {
            *d++ = w;
            continue;
        }
        if (flags) {
            if (!w)
                return 0;
            off = w >> 5;
            n = (w & 31) + 2;
#if OPT_COMBAT_FAST_LOAD
            /* the same words, with the reads of the output (about 9 cycles a halfword, the stores 1) cut: an offset of 1 repeats the word before, read once; else
             * pairs read as one long from a 4-aligned source (a first single word when it is not: the source is then a word behind the output, so a pair
             * read is only ever of words already stored) */
            if (off == 1) {
                u16 v = d[-1];
                do {
                    *d++ = v;
                } while (--n);
                continue;
            }
            if (off > 1) {
                const volatile u16 *sp = d - off;
                if ((u32)sp & 2) {
                    *d++ = *sp++;
                    n--;
                }
                while (n >= 2) {
                    u32 x = *(const volatile u32 *)sp;
                    d[0] = (u16)(x >> 16);
                    d[1] = (u16)x;
                    sp += 2;
                    d += 2;
                    n -= 2;
                }
                if (n)
                    *d++ = *sp;
                continue;
            }
#endif
            do {
                *d = d[-off];
                d++;
            } while (--n);
            continue;
        }
        while (!w) {
            if (!((u32)s & 2) && !((u32)d & 2)) {
                for (n = 0; n < 8; n++)
                    ((volatile u32 *)d)[n] = ((const u32 *)s)[n];
            } else if ((u32)s & 2 && (u32)d & 2) {
                d[0] = s[0];
                for (n = 0; n < 7; n++)
                    ((volatile u32 *)(d + 1))[n] = ((const u32 *)(s + 1))[n];
                d[15] = s[15];
            } else
                for (n = 0; n < 16; n++)
                    d[n] = s[n];
            s += 16;
            d += 16;
            w = *s++;
        }
        flags = (u32)w << 16 | 0x8000;
    }
}

#if OPT_BLACKSMITH
/* OPT_BLACKSMITH (blacksmith.h BS_SPARKLE; the owner's round 93 BS16, 6 Dec 2026: "the sparkle everywhere ... drawn over the icon"):
 * a tempered item word's sparkle over its 24 x 24 icon at buf (24 bytes a row), on every screen that draws an item's icon from its
 * word (X008, X011, X017, X021, X023, X024, X026, X027, the battle preparation). S3's Confuse spell icon (BS_SPARKLE_SPELL; the item
 * icons' palette) unpacked from ITEM_CG.DAT at cg through the menus module's spell table (X021 / X011 data word 4, loaded wherever
 * an item icon is drawn) into a buffer on the stack, its top-left 8 x 8's drawn pixels laid over the icon's top left, after the
 * icon's own marks, in gold (BS_SPARKLE_GILD: the owner's XI5, round 85; its silvery-blue entries 0x50-0x52 drawn as the game's gold
 * 0x5A-0x5C). An untempered word: nothing. In the dead tail of the sound library's sl_cmd10 (command 0x10, never called on
 * S3; 0x06018D78: slot 360 bytes, its C 52; the original is one function with one rts, no word of any S3 module or scene file or
 * of the S1, S2 and PD originals points inside the slot) */
HELPER(0x06018DB0)
__attribute__((noinline, noclone, optimize("no-tree-loop-distribute-patterns")))
ORIG(0x06018DB0) void s1st_bs_sparkle(u8 *buf, s32 item, u32 cg)
{
    u8 spk[576];
    u8 *s = spk;
    s32 r, c;
    if (!BS_TEMPERED(item)) return;
    s1st_decompress(((const u32 *)MEM32(0x06068030))[BS_SPARKLE_SPELL] + 0x12A48 + cg, (u32)spk);
    for (r = 0; r <= 7; r++, buf += 16, s += 16)
        for (c = 0; c <= 7; c++, buf++, s++)
            if (*s) *buf = BS_SPARKLE_GILD(*s);
}
#endif

#if OPT_DEBUG_ROOM && !OPT_STRIP_DEBUG && !OPT_CART_CODE && !defined(PLATFORM_PC)
/* Retail debug mode without the cartridge (dbg8, 15 Dec 2026; debug_room.h dbg_menu_resident): the debug menu's part that must outlive
 * X018 (Sav and Lod load X032 over it), called by X003's x003_debug_menu by address (DBG_AT_MENU): X003 had no room for the menu
 * (200 bytes over with the owner's Definitive set). 1ST is loaded once at boot and resident, wherever the menu opens (the field's
 * x008_field, the battle map's x007_map_look). In the dead tail of the sound library's sl_cmd85 (command 0x85, 0x06018270: slot 436
 * bytes, its C 184; one function with one entry, slot_refs finds no pointer into the slot); a helper longer than its room goes to
 * a free part with a jump here (hybrid.py --pack, the relink). The calls to 1ST are by name (DBG_1ST_NAMES) */
#define DBG_1ST_NAMES 1
#define DBG_LOAD_WAIT       s1st_load_wait
#define DBG_FRAME_WAIT      s1st_frame_wait
#define DBG_LOAD_FILE       s1st_load_file
#define DBG_QUEUE_LOAD      s1st_queue_load
#include "debug_room.h"
HELPER(0x06018330)
__attribute__((noinline, noclone))
ORIG(0x06018330) void s1st_debug_menu(void)
{
    dbg_menu_resident();
}
#endif

/* the next bit of s1st_decompress2's bit stream (16-bit words, a 0x8000 marker under the bits left) */
static inline __attribute__((always_inline)) u32 dc2_bit(u32 *bits, const u16 **bp)
{
    u32 b = *bits >> 31;
    *bits <<= 1;
    if (b && !*bits) {
        *bits = (u32)*(*bp)++ << 16 | 0x8000;
        b = *bits >> 31;
        *bits <<= 1;
    }
    return b;
}

/* the byte LZ decompressor (hand-written assembly in the original): a u32 at the source gives where the bit stream
 * starts (after the byte stream; a first odd byte holds 8 bits). Per item a byte: 0x80 up, with the next byte a new
 * word (kept in a ring of 125 entries), else entry n (125-127: 0, 0x8000, 0x7FFF); then a bit: 0 one word, 1 a
 * count (gamma: k = 1 + the 1 bits before a 0, then k bits under a 1) of it, stored by longs where aligned. Ends when
 * the byte stream does */
ORIG(0x060130F0) void s1st_decompress2(u32 src, u32 dst)
{
    u16 dict[128];
    const u8 *p = (const u8 *)src + 4;
    const u8 *end = (const u8 *)(src + ((u32)MEM16(src) << 16 | MEM16(src + 2)));
    volatile u16 *d = (volatile u16 *)dst;
    const u16 *bp;
    u16 *ring = dict;
    u32 bits;
    s32 b, k, n;
    u16 v;
    if ((u32)end & 1) {
        bits = (u32)*end << 24 | 0x00800000;
        bp = (const u16 *)(end + 1);
    } else {
        bits = 0x80000000;
        bp = (const u16 *)end;
    }
    dict[125] = 0;
    dict[126] = 0x8000;
    dict[127] = 0x7FFF;
    for (;;) {
        b = *(const s8 *)p++;
        if (b < 0) {
            v = (u16)((u32)b << 8 | *p++);
            *ring = v;
            if (ring == &dict[124])
                ring = dict;
            else
                ring++;
        } else
            v = dict[b];
        if (!dc2_bit(&bits, &bp)) {
            *d++ = v;
        } else {
            k = 1;
            while (dc2_bit(&bits, &bp))
                k++;
            n = 1;
            while (k--)
                n = n * 2 + dc2_bit(&bits, &bp);
            if ((u32)d & 2) {
                *d++ = v;
                n--;
            }
            if (n >= 2) {
                u32 vv = (u32)v << 16 | v;
                if (n & 2) {
                    *(volatile u32 *)d = vv;
                    d += 2;
                }
                for (k = n >> 2; k; k--) {
                    ((volatile u32 *)d)[0] = vv;
                    ((volatile u32 *)d)[1] = vv;
                    d += 4;
                }
            }
            if (n & 1)
                *d++ = v;
        }
        if (p >= end)
            return;
    }
}

#define s1st_rand16         CALLF(FN(0x0600E820), s32, (void))         /* SGL: a 16-bit random number */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* signed a / b (the compiler's helper) */
#define s1st_dma_copy       CALLF(FN(0x06016E04), void, (u32, u32, s32))   /* (to, from, bytes) */
#define s1st_dma_fill       CALLF(FN(0x06016DFC), void, (u32, u32, s32))   /* (to, the address of a fill word, bytes) */
ORIG(0x0601700C) s32 s1st_vdp_queue(u32, u32, u32);
#define s1st_print_number   CALLF(FN(0x0600CB34), void, (s32, u32))    /* SGL: a fixed-point number at a text cell */
#define s1st_E950           CALLF(FN(0x0600E950), u32, (s32))          /* SGL: an angle converted for printing */
#define s1st_cos            CALLF(FN(0x060057E0), s32, (s32))          /* SGL: cosine of an angle (16.16) */
#define s1st_sin            CALLF(FN(0x06005804), s32, (s32))          /* SGL: sine */
#define s1st_mulfx          CALLF(FN(0x0600A6AC), s32, (s32, s32))     /* SGL: 16.16 product */
#define s1st_isqrt          CALLF(FN(0x0600A6B8), s32, (s32))          /* SGL: integer square root */
#define s1st_055BC          CALLF(FN(0x060055BC), void, (s32, s32, s32))
#define s1st_color_mode     CALLF(FN(0x0600E938), void, (u32))         /* SGL: colour offset use (the fade's mode) */
#define s1st_color_offset   CALLF(FN(0x0600E940), void, (s32, s32, s32))   /* SGL: colour offset (r, g, b) */
#define TEX_TABLE           MEM32(0x06021924)      /* SGL's texture table: per handle {width, height, CG address / 8,
                                                    * width / 8 << 8 | height}, 640 handles */
#define TEX_KIND            MEM32(0x0602191C)      /* s8 per handle: its kind (-1: free) */
#define TEX_CG              MEM32(0x06021920)      /* u16 per handle: its CG address / 8 */
#define TEX_MAP(i)          MEMS16(0x06028320 + (i) * 2)   /* per 256 bytes of VDP1 VRAM from 0x25C0C300 (0x70D):
                                                            * the handle owning them, -1 free */
#define GOU_TABLE           0x06029140             /* 279 gouraud tables of 4 colours (handles 0xFF00 up), sent to VDP1
                                                    * VRAM 0x25C7F800; a first colour 0 is free */
#define GOU_DIRTY           MEM32(0x06021928)
#define FADE_START(i)       MEMS16(0x0602192C + (i) * 2)   /* the colour offset (r, g, b) the fade goes from */
#define FADE_TARGET(i)      MEMS16(0x06021932 + (i) * 2)   /*  to */
#define FADE_CUR(i)         MEMS16(0x06021938 + (i) * 2)   /*  and is at */
#define FADE_STEP           MEM16(0x0602193E)      /* frames done */
#define FADE_LEN            MEM16(0x06021940)      /* frames in all (0: no fade) */
#define FADE_SEQ            MEM32(0x06021944)      /* a fade script: {frames, r, g, b} rows (999: as before), -1 then
                                                    * a repeat count ends it */
#define FADE_POS            MEMS16(0x06021948)     /* its halfword index */
#define FADE_LOOPS          MEMS16(0x0602194A)     /* repeats left (-1: not counted yet) */
#define FADE_MODE           MEM32(0x06023B18)      /* the colour offset use passed to SGL */
#define FADE_DONE           MEM8(0x06021971)       /* 1 after a fade to black or white, 0xFF once it is there */
#define DIV_DVSR            MEM32(0xFFFFFF00)      /* the SH-2 divider: divisor, */
#define DIV_DVDNT           MEM32(0xFFFFFF04)      /*  32-bit dividend (starts it), */
#define DIV_DVDNTL          MEM32(0xFFFFFF14)      /*  quotient */

/* a random number from 0 to n - 1 (0 for n under 1): SGL's random >> 4, modulo n */
ORIG(0x060137BC) s32 s1st_random(s32 n)
{
    s32 v, r;
    if (n <= 0)
        return 0;
    do {
        v = s1st_rand16() >> 4;
        r = v - s1st_div(v, n) * n;
    } while (r == n);
    return r;
}

/* (nothing calls it) n (n + 1) / 2 */
ORIG(0x060137FC) s32 s1st_triangle(s32 n)
{
    return n * (n + 1) / 2;
}

ORIG(0x060139F8) s32 s1st_tex_free(u32 h);

/* the texture handles: kind -1 sets them all up (the VRAM map free, every handle 8 x 8 at CG 0 with no kind or
 * offset); any other kind: its handles freed */
ORIG(0x06013814) void s1st_tex_reset(s32 kind)
{
    s32 i;
    u16 *t;
    if (kind == -1) {
        for (i = 0; i <= 0x70C; i++)
            TEX_MAP(i) = -1;
        t = (u16 *)TEX_TABLE;
        for (i = 0; i <= 0x27F; i++) {
            t[0] = 8;
            t[1] = 8;
            t[2] = 0;
            t[3] = 0x808;
            t += 4;
            MEM8(TEX_KIND + i) = 0xFF;
            MEM16(TEX_CG + i * 2) = 0;
        }
        return;
    }
    for (i = 0; i <= 0x27F; i++)
        if (MEMS8(TEX_KIND + i) == kind)
            s1st_tex_free(i);
}

/* OPT_FIX_SLOWDOWN: the first-fit search of s1st_tex_alloc along the map with a pointer (an occupied run skipped, a free run counted from its
 * start, the entries past the table's end read as the original's inner loop reads them) and the same marks. A macro, as the function's C
 * is too long for its slot (280 bytes in 228) and stays the original's code in a packed build unless the shorter search lets it be placed:
 * with the switch off it is the original's code as before; the guard against option code in a kept function (hybrid.py --pack-keep) would
 * refuse the off build for an option that only makes a function quicker */
/* OPT_COMBAT_FAST_LOAD: the search's walk along an occupied run, four entries a test (the same first free entry or the table's end: the loop leaves a group at the
 * first entry of -1 and the single steps after it settle the exact place; entries past the end are read as the single walk would read them, never used). The
 * texture map's first 1,500 entries are usually the walk, about 12 cycles an entry as single steps (87,000 steps and 2.1 V at a combat's start) */
/* (3 Dec) one definition, the switch as a constant if: the PC build turns an #if around statements into an expression (?:) and failed */
#define TEX_SKIP_OCCUPIED   { if (OPT_COMBAT_FAST_LOAD) while (p + 4 <= e && p[0] != -1 && p[1] != -1 && p[2] != -1 && p[3] != -1) p += 4; while (p < e && *p != -1) p++; }
#if OPT_FIX_SLOWDOWN
#define TEX_ALLOC_FIRST_FIT     {                                                                                                                  s16 *m = (s16 *)0x06028320, *p = m, *q, *e = m + 0x70D;                                                        for (;;) {                                                                                                         TEX_SKIP_OCCUPIED                                                                                                       if (p >= e)                                                                                                        return -1;                                                                                                 start = p - m;                                                                                                 if (n <= 0)                                                                                                        return start << 8;                                                                                         for (q = p; *q == -1; ) {                                                                                          q++;                                                                                                           if ((q - m) - start >= n) {                                                                                        for (p = m + start; p < q; p++)                                                                                    *p = h;                                                                                                    return start << 8;                                                                                         }                                                                                                          }                                                                                                              p = q + 1;                                                                                                 }                                                                                                          }
#else
#define TEX_ALLOC_FIRST_FIT
#endif

/* VDP1 VRAM for handle h (bytes): kind 17 just under the free space at the top (whatever is there when there is
 * none), else the first free run from the bottom; marked as h's. Its offset from 0x25C0C300, or -1 */
ORIG(0x060138C4) s32 s1st_tex_alloc(s32 h, s32 bytes, s32 kind)
{
    s32 n, i, j, start;
    if (h > 0x27F)
        return -1;
    n = (bytes + 0xFF) / 0x100;
    if (kind == 17) {
        start = 0;
        for (i = 0x70C; i >= 0; i--) {
            if (TEX_MAP(i) != -1)
                break;
            start = i;
        }
        n += start;
        if (n > 0x70C)
            return -1;
        for (i = start; i < n; i++)
            TEX_MAP(i) = h;
        return start << 8;
    }
    TEX_ALLOC_FIRST_FIT
    for (i = 0; ; i++) {
        if (i > 0x70C)
            return -1;
        if (TEX_MAP(i) != -1)
            continue;
        start = i;
        if (n <= 0)
            return start << 8;
        for (;;) {
            if (TEX_MAP(i) != -1)
                break;
            i++;
            if (i - start >= n) {
                for (j = start; j < i; j++)
                    TEX_MAP(j) = h;
                return start << 8;
            }
        }
    }
}

/* handle h's VRAM blocks freed: -1 when it had any, else 0 (-1 for a handle past 639) */
ORIG(0x060139A8) s32 s1st_tex_unmark(s32 h)
{
    s32 i, n = 0;
    if (h > 0x27F)
        return -1;
    for (i = 0; i <= 0x70C; i++)
        if (TEX_MAP(i) == h) {
            TEX_MAP(i) = -1;
            n++;
        }
    return n ? -1 : 0;
}

/* a texture handle freed (its VRAM, its entry back to 8 x 8 at 0, no kind); "TexNoError FreeTex" past 639 */
ORIG(0x060139F8) s32 s1st_tex_free(u32 h)
{
    u16 *t = (u16 *)(TEX_TABLE + h * 8);
    if (h > 0x27F) {
        s1st_debug_print(0x060139E4, 10, 8);
        return -1;
    }
    s1st_tex_unmark(h);
    t[0] = 8;
    t[1] = 8;
    t[2] = 0;
    t[3] = 0x808;
    MEM8(TEX_KIND + h) = 0xFF;
    MEM16(TEX_CG + h * 2) = 0;
    return 0;
}

/* texture handle i set to w x h pixels of (w h 4 >> shift) bytes: its VRAM kept when the size is the same, else
 * freed and allocated (kind); its entry filled; the data copied from src (-1: zeroes; 0: none). Its VRAM address,
 * or 0 */
ORIG(0x06013A80) u32 s1st_tex_set(s32 i, s32 w, s32 h, s32 shift, u32 src, s32 kind)
{
    u16 *t = (u16 *)(TEX_TABLE + i * 8);
    s32 bytes = s1st_shr(w * h << 2, shift);
    s32 off, cg;
    u32 vram, zero;
    if (i > 0x27F || w <= 0 || h <= 0)
        return 0;
    if (t[2] && t[0] == w && t[1] == h)
        off = MEM16(TEX_CG + i * 2) * 8 - 0xC300;
    else {
        if (t[2])
            s1st_tex_free(i);
        off = s1st_tex_alloc(i, bytes, kind);
    }
    if (off == -1)
        return 0;
    cg = (off + 0xC300) / 8;
    MEM16(TEX_CG + i * 2) = cg;
    t[0] = w;
    t[1] = h;
    t[2] = cg;
    t[3] = (w / 8) << 8 | h;
    vram = off + 0x25C0C300;
    if (src) {
        if (src == (u32)-1) {
            zero = 0;
            s1st_dma_fill(vram, (u32)&zero, bytes);
        } else
            s1st_dma_copy(vram, src, bytes);
    }
    MEM8(TEX_KIND + i) = kind;
    return vram;
}

/* handle i's VRAM address */
ORIG(0x06013BEC) u32 s1st_tex_addr(s32 i)
{
    return 0x25C00000 + MEM16(TEX_CG + i * 2) * 8;
}

/* where the free space at the top of the texture VRAM starts */
ORIG(0x06013C0C) u32 s1st_tex_top(void)
{
    s32 i, k = 0x70C;
    for (i = 0x70C; i >= 0; i--) {
        if (TEX_MAP(i) != -1)
            break;
        k = i;
    }
    return 0x25C0C300 + (k << 8);
}

/* the first unused texture handle (640 when none is) */
ORIG(0x06013C38) s32 s1st_handle_alloc(void)
{
    s32 i;
    for (i = 0; i <= 0x27F; i++)
        if (s1st_tex_addr(i) == 0x25C00000)
            return i;
    return 0x280;
}

/* the debug text layer's cell (x, y) */
ORIG(0x06013C7C) u32 s1st_text_cell(s32 x, s32 y)
{
    return 0x25E58000 + y * 128 + x * 2;
}

/* every gouraud table free */
ORIG(0x06013C94) void s1st_gou_clear(void)
{
    s32 i;
    for (i = 0; i <= 0x45B; i++)
        MEM16(GOU_TABLE + i * 2) = 0;
}

/* the first free gouraud table's handle (0xFF16 when none is) */
ORIG(0x06013CB0) s32 s1st_gou_find(void)
{
    s32 i;
    for (i = 0; i <= 0x457; i += 4)
        if (!MEM16(GOU_TABLE + i * 2))
            break;
    return i / 4 + 0xFF00;
}

/* gouraud table h's four colours set (bit 15 on), to be sent; h */
ORIG(0x06013CE4) s32 s1st_gou_set(s32 h, u32 a, u32 b, u32 c, u32 d)
{
    u32 i = (h - 0xFF00) * 4;
    MEM16(GOU_TABLE + i * 2) = a | 0x8000;
    MEM16(GOU_TABLE + (i + 1) * 2) = b | 0x8000;
    MEM16(GOU_TABLE + (i + 2) * 2) = c | 0x8000;
    MEM16(GOU_TABLE + (i + 3) * 2) = d | 0x8000;
    GOU_DIRTY = 1;
    return h;
}

/* (nothing calls it) colours a, a, b, b */
ORIG(0x06013D34) s32 s1st_gou_set2(s32 h, u32 a, u32 b)
{
    return s1st_gou_set(h, a, a, b, b);
}

/* (nothing calls it) one colour */
ORIG(0x06013D4C) s32 s1st_gou_set1(s32 h, u32 a)
{
    return s1st_gou_set(h, a, a, a, a);
}

/* a new gouraud table of four colours: its handle */
ORIG(0x06013D64) s32 s1st_gou_new(u32 a, u32 b, u32 c, u32 d)
{
    s32 h = s1st_gou_find();
    s1st_gou_set(h, a, b, c, d);
    return h;
}

ORIG(0x06013DA8) s32 s1st_gouraud(u32 a, u32 b, u32 c, u32 d)
{
    return s1st_gou_new(a, b, c, d);
}

/* (nothing calls it) a new table of colours a, a, b, b */
ORIG(0x06013DBC) s32 s1st_gou_new2(u32 a, u32 b)
{
    return s1st_gou_new(a, a, b, b);
}

/* (nothing calls it) of one colour */
ORIG(0x06013DD4) s32 s1st_gou_new1(u32 a)
{
    return s1st_gou_new(a, a, a, a);
}

/* (nothing calls it) n new tables from a list of four colours each, their handles to out unless it is 0 */
ORIG(0x06013DEC) void s1st_gou_new_list(u32 *list, s32 n, s32 *out)
{
    s32 i;
    if (!out) {
        for (i = 0; i < n; i++, list += 4)
            s1st_gou_new(list[0], list[1], list[2], list[3]);
    } else
        for (i = 0; i < n; i++, list += 4)
            out[i] = s1st_gou_new(list[0], list[1], list[2], list[3]);
}

/* (nothing calls it) gouraud table h freed */
ORIG(0x06013E50) void s1st_gou_free(s32 h)
{
    MEM16(GOU_TABLE + (h - 0xFF00) * 8) = 0;
}

/* (nothing calls it) gouraud table h's address */
ORIG(0x06013E64) u32 s1st_gou_ptr(s32 h)
{
    return GOU_TABLE + (h - 0xFF00) * 8;
}

/* the gouraud tables sent to VDP1 when changed */
ORIG(0x06013E7C) void s1st_gou_flush(void)
{
    if (GOU_DIRTY) {
        s1st_dma_copy(0x25C7F800, GOU_TABLE, 0x8B8);
        GOU_DIRTY = 0;
    }
}

ORIG(0x060140D0) void s1st_fade_start(u32 mode, s32 len, s16 *rgb);

/* the fade job (not while the frame-step pause holds): the colour offset moved a step towards the target (when it
 * gets there: no fade, a pending black/white fade marked 0xFF); then, when no fade runs, the next script row */
ORIG(0x06013EB0) void s1st_fade_job(void)
{
    s16 rgb[3];
    u32 seq;
    s16 *p;
    s32 n, step, i;
    if (MEMS8(0x06021970))
        return;
    n = FADE_LEN;
    if (n) {
        step = (u16)++FADE_STEP;
        for (i = 0; i < 3; i++)
            FADE_CUR(i) = FADE_START(i) + s1st_div((FADE_TARGET(i) - FADE_START(i)) * step, n);
        s1st_color_mode((u16)FADE_MODE);
        s1st_color_offset(FADE_CUR(0), FADE_CUR(1), FADE_CUR(2));
        if (FADE_STEP == FADE_LEN) {
            FADE_STEP = 0;
            FADE_LEN = 0;
            if (FADE_DONE)
                FADE_DONE = 0xFF;
        }
    }
    seq = FADE_SEQ;
    if (!seq || FADE_STEP != FADE_LEN)
        return;
    p = (s16 *)(seq + FADE_POS * 2);
    if (*p == -1) {
        if (FADE_LOOPS == -1)
            FADE_LOOPS = p[1];
        if (FADE_LOOPS != -1) {
            FADE_LOOPS = FADE_LOOPS - 1;
            if (FADE_LOOPS == 0) {
                FADE_SEQ = 0;
                FADE_LOOPS = -1;
            }
        }
        FADE_POS = 0;
    }
    if (!FADE_SEQ)
        return;
    p = (s16 *)(FADE_SEQ + FADE_POS * 2);
    rgb[0] = p[1];
    rgb[1] = p[2];
    rgb[2] = p[3];
    if (p[1] == 999)
        rgb[0] = MEM16(0x06021952);
    if (p[2] == 999)
        rgb[1] = MEM16(0x06021954);
    if (p[3] == 999)
        rgb[2] = MEM16(0x06021956);
    s1st_fade_start(FADE_MODE, p[0], rgb);
    FADE_POS += 4;
}

/* until the fade is over (at most 300 frames) */
ORIG(0x06014090) void s1st_fade_wait(void)
{
    s32 i = 0;
    if (!FADE_LEN)
        return;
    while (i <= 299) {
        s1st_frame_wait(1);
        if (!FADE_LEN)
            return;
        i++;
    }
}

/* a fade started from the last target to rgb (999: the colour kept at 0x0602194C-50) over len frames, unless it is
 * the target already */
ORIG(0x060140D0) void s1st_fade_start(u32 mode, s32 len, s16 *rgb)
{
    s32 r = rgb[0], g = rgb[1], b = rgb[2];
    if (r == 999)
        r = MEMS16(0x0602194C);
    if (g == 999)
        g = MEMS16(0x0602194E);
    if (b == 999)
        b = MEMS16(0x06021950);
    if (FADE_TARGET(0) == r && FADE_TARGET(1) == g && FADE_TARGET(2) == b)
        return;
    FADE_LEN = 0;
    FADE_START(0) = FADE_TARGET(0);
    FADE_START(1) = FADE_TARGET(1);
    FADE_START(2) = FADE_TARGET(2);
    FADE_TARGET(0) = r;
    FADE_TARGET(1) = g;
    FADE_TARGET(2) = b;
    FADE_STEP = 0;
    FADE_LEN = len;
    FADE_MODE = mode;
}

/* a fade, any script stopped */
ORIG(0x0601417C) void s1st_fade(u32 mode, s32 len, s16 *rgb)
{
    s1st_fade_start(mode, len, rgb);
    FADE_SEQ = 0;
    FADE_LOOPS = -1;
}

/* a fade script started (from the current colour when none ran) */
ORIG(0x060141A4) void s1st_sequence(u32 mode, u32 seq)
{
    FADE_DONE = 0;
    if (!FADE_SEQ) {
        MEM16(0x06021952) = FADE_CUR(0);
        MEM16(0x06021954) = FADE_CUR(1);
        MEM16(0x06021956) = FADE_CUR(2);
    }
    FADE_SEQ = seq;
    FADE_POS = 0;
    FADE_LOOPS = -1;
    FADE_STEP = 0;
    FADE_LEN = 0;
    FADE_MODE = mode;
}

/* (nothing calls it) a fade to grey level v */
ORIG(0x0601420C) void s1st_fade_grey(u32 mode, s32 len, s32 v)
{
    s16 rgb[3];
    FADE_DONE = 0;
    rgb[0] = v;
    rgb[1] = v;
    rgb[2] = v;
    s1st_fade(mode, len, rgb);
}

/* a fade to black (0x0602195E), marked */
ORIG(0x0601423C) void s1st_fade_black(u32 mode, s32 len)
{
    s1st_fade(mode, len, (s16 *)0x0602195E);
    FADE_DONE = 1;
}

/* a fade back to normal (0x06021958) */
ORIG(0x06014260) void s1st_fade_in(u32 mode, s32 len)
{
    FADE_DONE = 0;
    s1st_fade(mode, len, (s16 *)0x06021958);
}

/* a fade to white (0x06021964), marked */
ORIG(0x06014284) void s1st_fade_white(u32 mode, s32 len)
{
    s1st_fade(mode, len, (s16 *)0x06021964);
    FADE_DONE = 1;
}

/* (nothing calls it) a fade to 0x0602196A's colour */
ORIG(0x060142A8) void s1st_fade_142A8(u32 mode, s32 len)
{
    FADE_DONE = 0;
    s1st_fade(mode, len, (s16 *)0x0602196A);
}

/* SGL 0x060055BC with (a, b, c) unless all three are 0 */
ORIG(0x060142CC) void s1st_142CC(s32 a, s32 b, s32 c)
{
    if (a | b | c)
        s1st_055BC(a, b, c);
}

/* in debug mode: a string at text cell (x, y) */
ORIG(0x060142E8) void s1st_debug_print(u32 s, s32 x, s32 y)
{
    if (DEBUG_ON)
        s1st_print_str(s, s1st_text_cell(x, y));
}

/* in debug mode: a value in hex */
ORIG(0x0601431C) void s1st_debug_value(u32 v, s32 x, s32 y)
{
    if (DEBUG_ON)
        s1st_print_hex(v, s1st_text_cell(x, y));
}

/* in debug mode: a number in decimal (a '-' over the first digit when negative) */
ORIG(0x06014354) void s1st_debug_number(s32 v, s32 x, s32 y)
{
    u32 cell;
    if (!DEBUG_ON)
        return;
    cell = s1st_text_cell(x, y);
    if (v >= 0) {
        s1st_print_hex(s1st_to_bcd(v), cell);
        return;
    }
    s1st_print_hex(s1st_to_bcd(-v), cell);
    s1st_print_str(0x06014350, s1st_text_cell(x, y));
}

/* (nothing calls it) a stop point: sound 0x202, the number at (24, 1) with a '?', then (debug mode) a button
 * released and pressed, else 10 frames; the line cleared */
ORIG(0x060143EC) void s1st_debug_stop(s32 v)
{
    u32 cell;
    s1st_sound(0x202);
    cell = s1st_text_cell(24, 1);
    s1st_print_hex(s1st_to_bcd(v), cell);
    s1st_print_str(0x060143D8, s1st_text_cell(24, 1));
    if (DEBUG_ON) {
        if (PAD_HOLD)
            do
                s1st_frame_wait(1);
            while (PAD_HOLD);
        if (!PAD_HOLD)
            do
                s1st_frame_wait(1);
            while (!PAD_HOLD);
    } else
        s1st_frame_wait(10);
    s1st_print_str(0x060143DC, s1st_text_cell(1, 1));
}

/* (nothing calls it) in debug mode: a vector of three 16.16 numbers at a cell (z, y 22 and x 44 bytes on) */
ORIG(0x060144B0) void s1st_debug_vector(s32 *v, u32 cell)
{
    if (DEBUG_ON) {
        s1st_print_number(v[2], cell + 44);
        s1st_print_number(v[1], cell + 22);
        s1st_print_number(v[0], cell);
    }
}

/* (nothing calls it) in debug mode: three angles, converted, in hex */
ORIG(0x060144EC) void s1st_debug_angles(s16 *a, u32 cell)
{
    if (DEBUG_ON) {
        s1st_print_hex((u16)s1st_E950(a[2]), cell + 44);
        s1st_print_hex((u16)s1st_E950(a[1]), cell + 22);
        s1st_print_hex((u16)s1st_E950(a[0]), cell);
    }
}

/* (nothing calls it) in debug mode: three halfwords in hex */
ORIG(0x06014550) void s1st_debug_halves(s16 *a, u32 cell)
{
    if (DEBUG_ON) {
        s1st_print_hex(a[2], cell + 44);
        s1st_print_hex(a[1], cell + 22);
        s1st_print_hex(a[0], cell);
    }
}

/* (nothing calls it) in debug mode: an integer as a 16.16 number */
ORIG(0x06014594) void s1st_debug_int(s32 v, u32 cell)
{
    if (DEBUG_ON)
        s1st_print_number(v << 16, cell);
}

/* colours (n) queued for colour RAM entry i. OPT_FX_SHARED_HOOK (effect/fx_hook.h): while an effect with a look runs (X014
 * sets the cartridge block's state word, FXH_STATE) the colours go through the cartridge block's fxh_cram first (it recolours
 * them in place when the look names this bank). Saturn only, as X014's FXH_SET (the PC never sets the state word, and 1ST's unit has no
 * body of fxh_cram for the PC's plain call: ag2b, the R7 merge) */
ORIG(0x060145B4) s32 s1st_cram_queue(u32 src, s32 i, s32 n)
{
#if OPT_FX_SHARED_HOOK && !defined(PLATFORM_PC)
    if (CART_CODE_READY() && MEM32(CART_CODE_ADDR + 16 + 4 * 11))
        src = CART_CALL(fxh_cram, u32, (u32, s32, s32))(src, i, n);
#endif
    return s1st_vdp_queue(src, 0x25F00000 + (s16)i * 2, (u16)((s16)n * 2));
}

/* (nothing calls it) out = a + (x, y, z) */
ORIG(0x060145D8) void s1st_vec_add(s32 *a, s32 x, s32 y, s32 z, s32 *out)
{
    out[0] = a[0] + x;
    out[1] = a[1] + y;
    out[2] = a[2] + z;
}

/* out = pos moved dist along the ground at an angle (x by its cosine, z by its sine) */
ORIG(0x060145F0) void s1st_move_angle(s32 *pos, s32 angle, s32 dist, s32 *out)
{
    s32 c = s1st_cos((s16)angle);
    out[0] = pos[0] + s1st_mulfx(c, dist);
    out[1] = pos[1];
    out[2] = pos[2] + s1st_mulfx(s1st_sin((s16)angle), dist);
}

/* out = the unit vector (16.16) from a to b, by whole units and the CPU's divider */
ORIG(0x0601464C) void s1st_direction(s32 *a, s32 *b, s32 *out)
{
    s32 dx = (s16)((b[0] - a[0]) >> 16);
    s32 dy = (s16)((b[1] - a[1]) >> 16);
    s32 dz = (s16)((b[2] - a[2]) >> 16);
    s32 q;
    DIV_DVSR = s1st_isqrt(dx * dx + dy * dy + dz * dz);
    DIV_DVDNT = 0x10000;
    q = DIV_DVDNTL;
    out[0] = dx * q;
    out[1] = dy * q;
    out[2] = dz * q;
}

/* the debug text layer cleared: SGL's DMA (0x0600DEDC, the SH-2's own DMAC) with mode 10, a fixed source (the zero word
 * at 0x06021974) written over 28 rows of 128 bytes, 0xE00 bytes; OPT_FIX_TEXT_LAYER_ROWS: 32 rows, 0x1000 bytes, as the
 * Premium Disc's 0x06014698 does */
ORIG(0x060146C4) void s1st_debug_mark(void)
{
    s1st_dma(0x06021974, s1st_text_cell(0, 0), OPT_FIX_TEXT_LAYER_ROWS ? 0x1000 : 0xE00, 10);
}

/* the stack area 0x060F7000-0x060FF5FF marked every 256 bytes (0x19670704), for the stack check */
ORIG(0x060146F4) void s1st_stack_mark(void)
{
    u32 p;
    MEM32(0x06021978) = 1;
    for (p = 0x060F7000; p <= 0x060FF5FF; p += 0x100)
        MEM32(p) = 0x19670704;
}

/* in debug mode, once marked: the first mark from 0x060FA000 and the last one after it before a used word, at
 * (32, 26) and (32, 27) */
ORIG(0x06014720) void s1st_stack_check(void)
{
    u32 p;
    if (!MEM32(0x06021978))
        return;
    for (p = 0x060FA000; MEM32(p) != 0x19670704; ) {
        p += 0x100;
        if ((s32)p > 0x060FF5FF)
            break;
    }
    s1st_debug_value(p, 32, 26);
    if ((s32)p <= 0x060FF5FF)
        while (MEM32(p) == 0x19670704) {
            p += 0x100;
            if ((s32)p > 0x060FF5FF)
                break;
        }
    s1st_debug_value(p - 0x100, 32, 27);
}

/* an SCU DSP program loaded: n words at program address a */
ORIG(0x0601478C) void s1st_dsp_load(u32 *prog, u32 n, u32 a)
{
    u32 i;
    MEM32(0x25FE0080) = a | 0x8000;
    for (i = 0; i < n; i++)
        MEM32(0x25FE0084) = *prog++;
}

#define SCU_PPAF            MEM32(0x25FE0080)      /* SCU DSP: program control */
#define SCU_PDA             MEM32(0x25FE0088)      /*  data RAM address */
#define SCU_PDD             MEM32(0x25FE008C)      /*  data RAM data */
#define DSP_BUSY            MEMS16(0x06021516)     /* a DSP program runs */
#define DSP_OFF             MEMS16(0x060224C8)     /* the DSP jobs stopped */
#define DSP_WATCH           MEM16(0x060224CA)      /* frames the DSP has been busy */
#define DSP_PROG            MEM32(0x060224CC)      /* the program loaded: 17 WaveMania, 34 TexMan, 51 TransMix, 0 */
#define DSP_CUR             MEMS16(0x06029D82)     /* the job running (-1: none) */
#define DSP_SERIAL          MEMS16(0x06029D80)     /* the next job id's serial (7 bits) */
#define DSP_LAST            MEM32(0x060224E0)      /* the last job made (-1: none) */
#define DSP_JOB(i)          (0x06029A00 + (i) * 28)   /* 32 jobs: +0 s16 id (serial << 8 | slot; -1 free), +2 s16 the
                                                    * job chained after it, +4 program, +8 state (0 free, 1 queued,
                                                    * 2 waiting for the DSP, 3 running, 4 stopping), +12 its
                                                    * parameters, +16 a callback (parameters, calls so far), +20 u16
                                                    * period in frames (0: once), +22 u16 frames left, +24 calls */
#define DSP_RANGE(v)        ((v) >= 0x06004000 && (v) < 0x060CC000)   /* a work-RAM H address a job may use */

static inline __attribute__((always_inline)) u32 sr_get(void)
{
    u32 sr;
    SF3_SR_GET(sr);
    return sr;
}

static inline __attribute__((always_inline)) void sr_set(u32 sr)
{
    SF3_SR_SET(sr);
}

/* a DSP program loaded and started: the loader at program address 0xFC (4 words from 0x06022148) told where it is
 * (data RAM 62: its address / 4, then n); s1st_dsp_start's answer */
ORIG(0x060147BC) s32 s1st_dsp_run(u32 prog, u32 n)
{
    SCU_PDA = 62;
    SCU_PDD = prog >> 2;
    SCU_PDD = n;
    s1st_dsp_load((u32 *)0x06022148, 4, 0xFC);
    return s1st_dsp_start(0xFC);
}

/* a DSP program runs */
ORIG(0x060147FC) s32 s1st_dsp_busy(void)
{
    return DSP_BUSY;
}

/* a parameter error: "Illegal ... Param" (1, 10) and the word's index (10, 11) in debug mode; 1 */
#define DSP_PARAM_ERROR(TEXT)                                                                                       \
    do {                                                                                                            \
        if (DEBUG_ON) {                                                                                             \
            s1st_print_str(TEXT, s1st_text_cell(1, 10));                                                            \
            s1st_print_hex(((s32)((u32)p - (u32)params) >> 2) - 1, s1st_text_cell(10, 11));                         \
        }                                                                                                           \
        return 1;                                                                                                   \
    } while (0)

/* WaveMania's parameters to DSP data RAM 0 (checked as they go: addresses in work RAM H, the second and third may
 * be 0; word 4 up to 2, 8 up to 32, 9 up to 0x1000); 1 when the DSP is busy or a word is wrong */
ORIG(0x06014820) s32 s1st_wavemania(u32 *params)
{
    u32 *p, v;
    if (s1st_dsp_busy())
        return 1;
    SCU_PDA = 0;
    p = params;
    v = *p++ & 0x0FFFFFFF;
    if (!DSP_RANGE(v))
        goto bad;
    SCU_PDD = v >> 2;
    v = *p++ & 0x0FFFFFFF;
    if (v && !DSP_RANGE(v))
        goto bad;
    SCU_PDD = v >> 2;
    v = *p++ & 0x0FFFFFFF;
    if (v && !DSP_RANGE(v))
        goto bad;
    SCU_PDD = v >> 2;
    SCU_PDD = *p++;
    v = *p++;
    if (v > 2)
        goto bad;
    SCU_PDD = v;
    v = *p++ & 0x0FFFFFFF;
    if (!DSP_RANGE(v))
        goto bad;
    SCU_PDD = v >> 2;
    SCU_PDD = *p++;
    SCU_PDD = *p++;
    v = *p++;
    if (v > 32)
        goto bad;
    SCU_PDD = v;
    v = *p++;
    if (v > 0x1000)
        goto bad;
    SCU_PDD = v;
    return 0;
bad:
    DSP_PARAM_ERROR(0x06014808);
}

/* TexMan's parameters to DSP data RAM 98 (two addresses, an optional third; 3: up to 2; 4: w up to 32; 5: h up to
 * 0x1000; 6, 7: x, y under them; 8, 9: x + width, y + height within them; 10 up to 7; 11 up to 0x80; 12 a VDP1 VRAM
 * address; 13 up to 0x1000; 14 up to 0x10000); 1 when the DSP is busy or a word is wrong */
ORIG(0x06014948) s32 s1st_texman(u32 *params)
{
    u32 *p, v, w, h, x, y;
    if (s1st_dsp_busy())
        return 1;
    SCU_PDA = 98;
    p = params;
    v = *p++ & 0x0FFFFFFF;
    if (!DSP_RANGE(v))
        goto bad;
    SCU_PDD = v >> 2;
    v = *p++ & 0x0FFFFFFF;
    if (!DSP_RANGE(v))
        goto bad;
    SCU_PDD = v >> 2;
    v = *p++ & 0x0FFFFFFF;
    if (v && !DSP_RANGE(v))
        goto bad;
    SCU_PDD = v >> 2;
    v = *p++;
    if (v > 2)
        goto bad;
    SCU_PDD = v;
    w = *p++;
    if (w > 32)
        goto bad;
    SCU_PDD = w;
    h = *p++;
    if (h > 0x1000)
        goto bad;
    SCU_PDD = h;
    x = *p++;
    if (x >= w)
        goto bad;
    SCU_PDD = x;
    y = *p++;
    if (y >= h)
        goto bad;
    SCU_PDD = y;
    v = *p++;
    if (x + v > w)
        goto bad;
    SCU_PDD = v;
    v = *p++;
    if (y + v > h)
        goto bad;
    SCU_PDD = v;
    v = *p++;
    if (v > 7)
        goto bad;
    SCU_PDD = v;
    v = *p++;
    if (v > 0x80)
        goto bad;
    SCU_PDD = v;
    v = *p++;
    if (v - 0x25C00000 > 0x3FFFFE)
        goto bad;
    SCU_PDD = v >> 2;
    v = *p++;
    if (v > 0x1000)
        goto bad;
    SCU_PDD = v;
    v = *p++;
    if (v > 0x10000)
        goto bad;
    SCU_PDD = v;
    return 0;
bad:
    DSP_PARAM_ERROR(0x06014930);
}

/* TransMix's parameters to DSP data RAM 96 (three addresses / 4, a count / 2, word 4 up to 4, word 5); 1 when the
 * DSP is busy or word 4 is wrong */
ORIG(0x06014AC8) s32 s1st_transmix(u32 *params)
{
    u32 *p, v;
    if (s1st_dsp_busy())
        return 1;
    SCU_PDA = 96;
    p = params;
    SCU_PDD = (*p++ & 0x0FFFFFFF) >> 2;
    SCU_PDD = (*p++ & 0x0FFFFFFF) >> 2;
    SCU_PDD = (*p++ & 0x0FFFFFFF) >> 2;
    SCU_PDD = *p++ >> 1;
    v = *p++;
    if (v > 4)
        goto bad;
    SCU_PDD = v;
    SCU_PDD = *p;
    return 0;
bad:
    DSP_PARAM_ERROR(0x06014AB0);
}

/* the current job started: its parameters written (2 when wrong), its program loaded unless it is (1 when the DSP
 * won't take it), running (state 3); else started at once (1 when it won't). 0 for another program */
ORIG(0x06014B88) s32 s1st_dsp_job_start(void)
{
    u32 job = DSP_JOB(DSP_CUR & 31);
    u32 kind = MEM32(job + 4);
    u32 prog, n;
    if (kind == 34) {
        if (s1st_texman((u32 *)MEM32(job + 12)))
            return 2;
        if (DSP_PROG == 34)
            goto start;
        prog = 0x06021D48;
        n = 0x100;
    } else if (kind > 34) {
        if (kind != 51)
            return 0;
        if (s1st_transmix((u32 *)MEM32(job + 12)))
            return 2;
        if (DSP_PROG == 51)
            goto start;
        prog = 0x06022158;
        n = 0xDC;
    } else {
        if (kind != 17)
            return 0;
        if (s1st_wavemania((u32 *)MEM32(job + 12)))
            return 2;
        if (DSP_PROG == 17)
            goto start;
        prog = 0x0602197C;
        n = 0xF3;
    }
    if (s1st_dsp_run(prog, n))
        return 1;
    DSP_PROG = kind;
    MEM32(job + 8) = 3;
    return 0;
start:
    if (s1st_dsp_start(0))
        return 1;
    MEM32(job + 8) = 3;
    return 0;
}

/* (s1st_dsp_end's) a string at a text cell in the text palette (0x060FFC21) */
ORIG(0x06014C98) void s1st_print_pal(const u8 *s, u16 *cell)
{
    s32 pal = MEMS8(0x060FFC21) << 8;
    u32 c;
    while ((c = *s++))
        *cell++ = pal | c * 2;
}

/* the DSP's end interrupt (when the jobs run): "DSP- " and the job's letter at (2, 15); a stopping job freed, else
 * (SGL's status at 0x060042CC) 1: counted at (2, 14) and started again with its program reloaded, 2: counted at
 * (2, 13); the job back to queued. Then the job chained after it, when queued, or the first one waiting starts */
ORIG(0x06014CC4) void s1st_dsp_end(void)
{
    s32 slot = DSP_CUR & 31, i, next;
    u32 job;
    u16 v;
    DSP_WATCH = 0;
    if (DSP_OFF)
        return;
    for (i = 0; i <= 2; i++) {
        MEM8(MEM32(0x060224DC) + 4) = 'A' + slot;
        s1st_print_pal((const u8 *)MEM32(0x060224DC), (u16 *)s1st_text_cell(2, 15));
    }
    job = DSP_JOB(slot);
    if (MEM32(job + 8) == 4)
        MEM32(job + 8) = 0;
    else {
        v = MEM16(0x060042CC);
        if (v == 1) {
            MEM32(0x060224D4) = MEM32(0x060224D4) + 1;
            s1st_print_hex(MEM32(0x060224D4), s1st_text_cell(2, 14));
            DSP_PROG = 0;
            s1st_dsp_job_start();
            return;
        }
        if (v == 2) {
            MEM32(0x060224D8) = MEM32(0x060224D8) + 1;
            s1st_print_hex(MEM32(0x060224D8), s1st_text_cell(2, 13));
        }
        MEM32(job + 8) = 1;
    }
    DSP_CUR = -1;
    next = MEMS16(DSP_JOB(slot) + 2);
    if (next != -1) {
        DSP_CUR = next;
        if (MEM32(DSP_JOB(DSP_CUR & 31) + 8) == 1)
            s1st_dsp_job_start();
        return;
    }
    for (i = 0; i <= 31; i++)
        if (MEM32(DSP_JOB(i) + 8) == 2)
            break;
    if (i == 32)
        return;
    DSP_CUR = MEMS16(DSP_JOB(i));
    s1st_dsp_job_start();
}

/* job id's callbacks (it and the once-only jobs chained after it) called, then (interrupts masked) it started, or
 * when the DSP is busy marked waiting (0x060224D0 set when it wasn't queued); -1 for a stale id, else 0 */
ORIG(0x06014E20) s32 s1st_dsp_tick(s32 id)
{
    s32 slot = id & 31, n;
    u32 job = DSP_JOB(slot), sr;
    if (MEMS16(job) != id)
        return -1;
    for (;;) {
        if (MEM32(job + 16)) {
            n = MEM32(job + 24);
            MEM32(job + 24) = n + 1;
            ((void (*)(u32, s32))MEM32(job + 16))(MEM32(job + 12), n);
        }
        n = MEMS16(job + 2);
        if (n == -1)
            break;
        job = DSP_JOB(n & 31);
        if (MEM16(job + 20))
            break;
    }
    sr_set(sr_get() | 0xF0);
    if (s1st_dsp_busy()) {
        job = DSP_JOB(slot);
        if (MEM32(job + 8) == 1)
            MEM32(job + 8) = 2;
        else
            MEM32(0x060224D0) = 1;
        sr = sr_get() & 0xFF0F;
    } else {
        DSP_CUR = MEMS16(DSP_JOB(slot));
        s1st_dsp_job_start();
        sr = sr_get() & 0xFF0F;
    }
    sr_set(sr);
    return 0;
}

/* the DSP jobs' frame task: a DSP busy for 10 frames with no end flag lost ("Lost DSP Int." at (10, 10), the
 * running jobs back to queued); every periodic job's countdown, ticked when it runs out */
ORIG(0x06014F04) void s1st_dsp_timer(void)
{
    s32 i;
    u32 job;
    if (s1st_dsp_busy()) {
        u16 w = ++DSP_WATCH;
        if (w > 9 && !(SCU_PPAF & 0x10000)) {
            u32 v;
            DSP_BUSY = 0;
            v = SCU_PPAF;
            s1st_mulfx(v, v);
            for (i = 0; i <= 31; i++)
                if (MEM32(DSP_JOB(i) + 8) == 3)
                    MEM32(DSP_JOB(i) + 8) = 1;
            DSP_WATCH = 0;
            s1st_print_str(0x06014EF4, s1st_text_cell(10, 10));
        }
    }
    for (i = 0; i <= 31; i++) {
        job = DSP_JOB(i);
        if (MEM16(job + 20)) {
            MEM16(job + 22) = MEM16(job + 22) - 1;
            if (!MEM16(job + 22)) {
                MEM16(job + 22) = MEM16(job + 20);
                s1st_dsp_tick(MEMS16(job));
            }
        }
    }
}

/* the DSP jobs stopped and the DSP halted (the soft reset) */
ORIG(0x06014FE8) void s1st_dsp_halt(void)
{
    DSP_OFF = 1;
    while (SCU_PPAF & 0x08010000)
        SCU_PPAF = 0;
}

/* the DSP jobs set up (only while stopped and the DSP idle, else 1): every job free, no program, the end interrupt
 * and the frame task (level 0x100) set; 0 */
ORIG(0x06015018) s32 s1st_dsp_init(void)
{
    s32 i;
    u32 job;
    if (s1st_dsp_busy() || !DSP_OFF)
        return 1;
    DSP_PROG = 0;
    for (i = 0; i <= 31; i++) {
        job = DSP_JOB(i);
        MEM16(job) = -1;
        MEM16(job + 2) = -1;
        MEM32(job + 8) = 0;
        MEM32(job + 16) = 0;
        MEM16(job + 20) = 0;
        MEM16(job + 22) = 0;
        MEM32(job + 24) = 0;
    }
    MEM16(0x060042CC) = 0;
    DSP_OFF = 0;
    DSP_CUR = -1;
    DSP_SERIAL = 0;
    DSP_WATCH = 0;
    s1st_103E0(FN(0x06014CC4));
    s1st_task_add(FN(0x06014F04), 0x100);
    return 0;
}

/* the DSP jobs stopped: their frame task removed */
ORIG(0x060150CC) void s1st_task_off(void)
{
    DSP_OFF = 1;
    s1st_task_remove(FN(0x06014F04));
}

/* up to 10 frames waited for the DSP, then it is taken as idle and its end interrupt cleared */
ORIG(0x060150F0) void s1st_dsp_release(void)
{
    s32 i = 0;
    u32 v;
    while (s1st_dsp_busy()) {
        s1st_frame_wait(1);
        if (++i > 9)
            break;
    }
    DSP_BUSY = 0;
    v = SCU_PPAF;
    s1st_mulfx(v, v);
    s1st_103E0(0);
}

/* the DSP jobs shut down */
ORIG(0x0601514C) void s1st_dsp_shutdown(void)
{
    s1st_task_off();
    s1st_dsp_release();
}

/* a DSP job made (program, parameters, callback, period; interrupts masked while a slot is taken) and its callback
 * called once: its id (also kept as the last), or -1 with "DSPJOB FULL" (10, 10) in debug mode */
ORIG(0x06015174) s32 s1st_dsp_job_new(u32 kind, u32 params, u32 cb, u32 period)
{
    s32 i, s, n;
    u32 job;
    sr_set(sr_get() | 0xF0);
    for (i = 0; i <= 31; i++) {
        job = DSP_JOB(i);
        if (!MEM32(job + 8)) {
            s = DSP_SERIAL;
            MEM16(job) = s << 8 | i;
            DSP_SERIAL = (s + 1) & 127;
            MEM16(job + 2) = -1;
            MEM32(job + 4) = kind;
            MEM32(job + 8) = 1;
            MEM32(job + 12) = params;
            MEM32(job + 16) = cb;
            MEM16(job + 20) = period;
            MEM16(job + 22) = MEM16(job + 20);
            MEM32(job + 24) = 0;
            break;
        }
    }
    sr_set(sr_get() & 0xFF0F);
    if (i == 32) {
        if (DEBUG_ON)
            s1st_print_str(0x06015168, s1st_text_cell(10, 10));
        DSP_LAST = -1;
        return -1;
    }
    job = DSP_JOB(i);
    if (MEM32(job + 16)) {
        n = MEM32(job + 24);
        MEM32(job + 24) = n + 1;
        ((void (*)(u32, s32))MEM32(job + 16))(MEM32(job + 12), n);
    }
    DSP_LAST = MEMS16(job);
    return MEMS16(job);
}

/* job b chained after job a (both current ids); 1 when either is stale or -1, else 0 */
ORIG(0x06015254) s32 s1st_dsp_job_link(s32 a, s32 b)
{
    u32 ja = DSP_JOB(a & 31);
    if (MEMS16(ja) != a || a == -1)
        return 1;
    if (MEMS16(DSP_JOB(b & 31)) != b || b == -1)
        return 1;
    MEM16(ja + 2) = b;
    return 0;
}

/* a job made and chained after the last one: its id, or -1 */
ORIG(0x060152A0) s32 s1st_dsp_job_chain(u32 kind, u32 params, u32 cb)
{
    s32 prev = DSP_LAST, n;
    if (prev == -1)
        return -1;
    n = s1st_dsp_job_new(kind, params, cb, 0);
    if (n == -1)
        return -1;
    if (s1st_dsp_job_link(prev, n))
        return -1;
    return n;
}

/* a job and the jobs chained after it ended (interrupts masked): while the DSP is busy a running one is marked
 * stopping, the others freed; else all freed. 1 for a stale id, else 0 */
ORIG(0x060152E8) s32 s1st_dsp_job_kill(s32 id)
{
    s32 slot = id & 31;
    u32 job = DSP_JOB(slot), j = job;
    s32 next;
    sr_set(sr_get() | 0xF0);
    if (MEMS16(job) != id) {
        sr_set(sr_get() & 0xFF0F);
        return 1;
    }
    if (s1st_dsp_busy()) {
        for (;;) {
            j = DSP_JOB(slot);
            if (MEM32(j + 8) == 3) {
                MEM32(j + 8) = 4;
                MEM16(j + 20) = 0;
            } else {
                MEM32(j + 8) = 0;
                MEM16(j) = -1;
                MEM16(j + 20) = 0;
            }
            next = MEMS16(DSP_JOB(slot) + 2);
            if (next == -1)
                break;
            slot = next & 31;
        }
        sr_set(sr_get() & 0xFF0F);
        return 0;
    }
    sr_set(sr_get() & 0xFF0F);
    MEM32(job + 8) = 0;
    MEM16(job) = -1;
    MEM16(job + 20) = 0;
    for (next = MEMS16(job + 2); next != -1; next = MEMS16(j + 2)) {
        j = DSP_JOB(next & 31);
        MEM32(j + 8) = 0;
        MEM16(j) = -1;
        MEM16(j + 20) = 0;
    }
    return 0;
}

#define s1st_divfx          CALLF(FN(0x06005530), s32, (s32, s32))     /* SGL: (b << 16) / a */
#define s1st_15740          CALLF(FN(0x06015740), s32, (u32))          /* SGL (assembly, its GBR area) */
#define zsys_211BC          CALLF(FN(0x060211BC), s32, (s32, u32))     /* ZSYS: an interrupt's function set */
#define zsys_21248          CALLF(FN(0x06021248), s32, (s32))
#define DMAQ_N              MEM32(0x060224E4)      /* transfers queued for the next frame (up to 20): */
#define DMAQ_SRC(i)         MEM32(0x060238CC + (i) * 4)   /*  from, */
#define DMAQ_DST(i)         MEM32(0x0602391C + (i) * 4)   /*  to, */
#define DMAQ_SIZE(i)        MEM32(0x0602396C + (i) * 4)   /*  bytes */

/* the DSP's interrupt (int 69 through a dispatcher that saves nothing, so every register is kept): r0-r7, MACH,
 * MACL and SR saved around s1st_dsp_irq_body, which follows it in the same slot */
#ifdef PLATFORM_PC
static void s1st_dsp_irq_body(void);
ORIG(0x060103EC) void s1st_dsp_irq(void)
{
    s1st_dsp_irq_body();   /* PLATFORM_PC: no register save (the host does it), the body is the interrupt */
}
#else
KEEPR0(0x060103EC)
ORIG(0x060103EC) void s1st_dsp_irq(void)
{
    __asm__ volatile("mov.l r0,@-r15\n\tmov.l r1,@-r15\n\tmov.l r2,@-r15\n\tmov.l r3,@-r15\n\t"
                     "mov.l r4,@-r15\n\tmov.l r5,@-r15\n\tmov.l r6,@-r15\n\tmov.l r7,@-r15\n\t"
                     "sts.l macl,@-r15\n\tsts.l mach,@-r15\n\tstc.l sr,@-r15\n\t"
                     "mov.l 1f,r0\n\tjsr @r0\n\tnop\n\t"
                     "ldc.l @r15+,sr\n\tlds.l @r15+,mach\n\tlds.l @r15+,macl\n\tmov.l @r15+,r7\n\t"
                     "mov.l @r15+,r6\n\tmov.l @r15+,r5\n\tmov.l @r15+,r4\n\tmov.l @r15+,r3\n\t"
                     "mov.l @r15+,r2\n\tmov.l @r15+,r1\n\tbra 2f\n\tmov.l @r15+,r0\n\t"
                     ".align 2\n1:\t.long _s1st_dsp_irq_body\n2:" ::: "memory", "pr");
}
#endif

/* its body (interrupts masked): VDP2's TVSTAT and the VCNT low byte (| 0x06024332) kept; with the DSP marked
 * running (0x06021516): the first interrupt (2) marks it 1, the next ends it: PPAF read (kept at 0x06022570) and,
 * while the DSP still runs or has ended, cleared with 0x060042CC = 1; the end function (0x06021518) called;
 * 0x060042CC = 0 */
__attribute__((section(".orig.0x060103EC"), noinline, used)) static void s1st_dsp_irq_body(void)
{
    u32 mask = (sr_get() & 0xF0) >> 4, v;
    sr_set(sr_get() | 0xF0);
    MEM16(0x06023B22) = MEM16(0x25F80002);
    MEM16(0x06023B20) = MEMS16(0x06024332) | (u8)MEM16(0x25F8000A);
    if (DSP_BUSY) {
        if (DSP_BUSY != 1)
            DSP_BUSY = 1;
        else {
            DSP_BUSY = 0;
            v = SCU_PPAF;
            MEM32(0x06022570) = v;
            while (v & 0x08010000) {
                SCU_PPAF = 0;
                MEM16(0x060042CC) = 1;
                v = SCU_PPAF;
                MEM32(0x06022570) = v;
            }
            if (MEM32(0x06021518))
                ((void (*)(void))MEM32(0x06021518))();
            MEM16(0x060042CC) = 0;
        }
    }
    sr_set((sr_get() & 0xFF0F) | mask << 4);
}

/* the transfer queue emptied */
ORIG(0x06016FAC) void s1st_dmaq_reset(void)
{
    DMAQ_N = 0;
}

/* the queued transfers made (SGL's DMA), the queue emptied (the frame interrupt) */
ORIG(0x06016FB8) void s1st_dmaq_flush(void)
{
    s32 i;
    for (i = 0; i < (s32)DMAQ_N; i++)
        s1st_dma_copy(DMAQ_DST(i), DMAQ_SRC(i), DMAQ_SIZE(i));
    DMAQ_N = 0;
}

/* a transfer queued (from, to, bytes up to 0xFFFF), interrupts masked meanwhile: 1, or 0 when 20 are queued */
ORIG(0x0601700C) s32 s1st_vdp_queue(u32 src, u32 dst, u32 n)
{
    u32 mask = (sr_get() & 0xF0) >> 4;
    s32 k, r;
    n = (u16)n;
    sr_set(sr_get() | 0xF0);
    k = DMAQ_N;
    if (k > 19)
        r = 0;
    else {
        DMAQ_SRC(k) = src;
        DMAQ_DST(k) = dst;
        DMAQ_SIZE(k) = n;
        DMAQ_N = k + 1;
        r = 1;
    }
    sr_set((sr_get() & 0xFF0F) | mask << 4);
    return r;
}

/* n longs cleared (one, then pairs) */
ORIG(0x0601706C) void s1st_clear_words(u32 a, s32 n)
{
    volatile u32 *p = (volatile u32 *)a;
    s32 k = n >> 1;
    if (n & 1)
        *p++ = 0;
    while (k) {
        p[0] = 0;
        p[1] = 0;
        p += 2;
        k--;
    }
}

/* SGL's divide of an angle's cosine by its sine (16.16) */
ORIG(0x060170A4) s32 s1st_tan(s32 a)
{
    s32 c = s1st_cos((s16)a);
    return s1st_divfx(s1st_sin((s16)a), c);
}

/* SGL 0x06015740 called through */
ORIG(0x060170DC) s32 s1st_170DC(u32 a)
{
    return s1st_15740(a);
}

/* "Unsupported Feature" and "Please report to Kodera" at text cells (1, 5) and (1, 6) */
ORIG(0x06017278) void s1st_unsupported(void)
{
    s1st_print_pal((const u8 *)0x0601724C, (u16 *)s1st_text_cell(1, 5));
    s1st_print_pal((const u8 *)0x06017260, (u16 *)s1st_text_cell(1, 6));
}

/* the same, as SGL's hook for a feature it lacks */
ORIG(0x060172B4) void s1st_unsupported2(void)
{
    s1st_unsupported();
}

/* (nothing calls it) the same */
ORIG(0x060172C8) void s1st_unsupported3(void)
{
    s1st_unsupported();
}

/* an interrupt's function set (through ZSYS) */
ORIG(0x060172DC) s32 s1st_int_set(s32 n, u32 fn)
{
    return zsys_211BC(n, fn);
}

/* (nothing calls it) ZSYS 0x06021248 called through */
ORIG(0x06017308) s32 s1st_17308(s32 n)
{
    return zsys_21248(n);
}

/* the sound library (0x06017338-0x060192CB), in its own file */
#include "1st_sound.c"

/* the CD access library (0x060192CC), the file system (0x06019808, five parts) and the system library (0x06021190),
 * in their own files (10 Nov 2026); the compiler's helpers (0x06020C6C, 0x06020D3C-0x0602111B) stay the original's
 * code on the Saturn, conventions SHC's code relies on (1st_rt.c: their C for PLATFORM_PC, 26 Nov 2026), and so do the
 * interrupt stubs (0x06021364-0x0602147F) */
#include "1st_cd.c"
#include "1st_fs1.c"
#include "1st_fs2.c"
#include "1st_fs3.c"
#include "1st_fs4.c"
#include "1st_fs5.c"
#include "1st_rt.c"
#include "1st_sys.c"

/* the graphics library (SGL, 0x06004000-0x0601000F, mostly hand-written) and 1ST's other hand-written pieces, in
 * five parts (10 Nov 2026; their shared header 1st_sgl.h): each part's own names end after it. Starts with
 * register conventions C can't keep (the polygon command dispatcher and its handlers, the clipper, the slave CPU
 * entry, a few 8-10 byte entries) are left as they are: the parts list them */
#include "1st_sgl1.c"
/* the part's own names end here */
#undef DMA1_CHCR
#undef DMA1_DAR
#undef DMA1_DRCR
#undef DMA1_SAR
#undef DMA1_TCR
#undef DMA_DMAOR
#undef SCU_D1AD
#undef SCU_D1EN
#undef SCU_D1MD
#undef SCU_D1W
#undef SCU_D2AD
#undef SCU_D2EN
#undef SCU_D2MD
#undef SCU_D2W
#undef SCU_IST
#undef SCU_PPAF
#undef SGA16
#undef SGA32
#undef SGA8
#undef SGL_BUF
#undef SGL_CMD_BYTE
#undef SGL_CNT_A
#undef SGL_CNT_B
#undef SGL_DSP_STATUS
#undef SGL_DST
#undef SGL_FLAGS
#undef SGL_FRC
#undef SGL_HOOK
#undef SGL_LOCK
#undef SGL_PENDING
#undef SGL_REC_COUNT
#undef SGL_RING
#undef SGL_RING_HEAD
#undef SGL_RING_TAIL
#undef SGL_SHADOW_DDR1
#undef SGL_SHADOW_DDR2
#undef SGL_SHADOW_EX
#undef SGL_SHADOW_IO
#undef SGL_SHADOW_MODE
#undef SGL_STATUS
#undef SGL_STRIDE
#undef SGL_TICKS
#undef SGL_VT
#undef SMPC_COMREG
#undef SMPC_DDR1
#undef SMPC_DDR2
#undef SMPC_EXLE
#undef SMPC_IOSEL
#undef SMPC_PDR1
#undef SMPC_PDR2
#undef SMPC_SF
#undef SMPC_SR
#undef VDP1_EDSR
#undef VDP1_FBCR
#undef VDP2_HCNT
#undef VDP2_TVSTAT
#undef VDP2_VCNT
#undef sgl_dsp_irq
#undef sgl_f5488
#undef sgl_irq_set
#undef sgl_sound_poll
#include "1st_sgl2.c"
/* the part's own names end here */
#undef G1_16
#undef G1_8
#undef G2_16
#undef G2_32
#undef SGL_CMD_END
#undef SGL_DIVQ
#undef SGL_DIV_START
#undef SGL_ENTRY_A5D6
#undef SGL_ENTRY_A60E
#undef SGL_ENTRY_A642
#undef SGL_FX
#undef SGL_M
#undef SGL_QUAD_SC
#undef SGL_RESERVE
#undef SGL_ROW
#undef SGL_SINCOS
#undef SMPC_BYTE_FFC4
#undef SMPC_CMD_NO
#undef SMPC_CMD_NO2
#undef SMPC_OUT_WORD
#undef SMPC_WORD_FFA8
#undef SMPC_WORD_FFAC
#undef SMPC_WORD_FFB0
#undef SMPC_WORD_FFB4
#undef TB
#undef sgl_matrix_prep
#undef sgl_smpc_busy
#undef sgl_smpc_check_a
#undef sgl_smpc_check_b
#undef sgl_smpc_cmd_bits
#undef sgl_smpc_flag_set
#undef sgl_smpc_lock_free
#undef sgl_smpc_lock_take
#undef sgl_smpc_queue_put
#undef sgl_smpc_row
#undef sgl_smpc_run
#undef sgl_sqrt64
#include "1st_sgl3.c"
/* the part's own names end here */
#undef SGL_CACHE_CR
#undef SGL_DMA_CHCR
#undef SGL_DMA_DAR
#undef SGL_DMA_OR
#undef SGL_DMA_RS
#undef SGL_DMA_SAR
#undef SGL_DMA_START
#undef SGL_DMA_TCR
#undef SGL_DMA_WAIT
#undef SGL_DOT3
#undef SGL_DVDNTH
#undef SGL_DVDNTL
#undef SGL_DVQ
#undef SGL_DVSR
#undef SGL_MATRIX
#undef SGL_MULFX
#undef SGL_MULHI
#undef SGL_PAL_COPY
#undef SGL_Q_FINISH
#undef SGL_SHIFT_WAIT
#undef SGL_SHR
#undef sgl_cram_load
#undef sgl_df_init
#undef sgl_dma_cfg
#undef sgl_dma_copy
#undef sgl_dma_copy_ln
#undef sgl_font_1bpp
#undef sgl_font_4bpp
#undef sgl_isqrt64
#undef sgl_mask_set
#undef sgl_pal_set_a
#undef sgl_pal_set_b
#undef sgl_tan
#include "1st_sgl4.c"
/* the part's own names end here */
#undef SGL4_QUEUE
#undef SGL4_REG
#undef SGL4_RGB
#undef SGL4_SHL
#undef SGL4_SHR
#undef SGL4_SLAVE_GO
#undef SGL4_SWPW
#undef SGL4_TAB
#undef SGL4_TAIL
#undef SGL4_XTR
#undef sgl4_rate_set
#include "1st_sgl5.c"
/* the part's own names end here */
#undef DIVU_DVDNTH
#undef DIVU_DVDNTL
#undef DIVU_DVSR
#undef DIVU_Q
#undef DIV_MAC
#undef DIV_SET
#undef DIV_SH16
#undef DMA0_CHCR
#undef DMA0_DAR
#undef DMA0_DRCR
#undef DMA0_SAR
#undef DMA0_TCR
#undef DMA_DMAOR
#undef SCU_IST
#undef SGL_ABS
#undef SGL_CCR_PURGE
#undef SGL_DMA_BLOCK
#undef SGL_DMA_ENDBIT
#undef SGL_DMA_IDX
#undef SGL_IN
#undef SGL_MAC8
#undef SGL_PER_TAIL
#undef SH_CCR
#undef SMPC_IREG
#undef sgl_per_reset
/* SGL part 6 (22 Nov 2026): the real-time Gouraud library 0x06013224-0x060137BB */
#include "1st_sgl6.c"
#undef SGLG
#undef SGLG_VDP1_TABLE
#undef SGL_PUSH_MATRIX
#undef SGL_POP_MATRIX
/* SGL part 7 (27 Nov 2026): the slave CPU's dispatcher and command handlers 0x060157E4-0x06016DFB, 0x0600E984-0x0600EF3B */
#include "1st_sgl7.c"
#undef SLV_CCR
#undef SLV_CCR_PURGE
#undef SLV_DVDNTH
#undef SLV_DVDNTL
#undef SLV_DVQ
#undef SLV_DVSR
#undef SLV_EMIT
#undef SLV_FAR
#undef SLV_FTCSR
#undef SLV_HI
#undef SLV_IDLE
#undef SLV_LIGHT
#undef SLV_MAC3
#undef SLV_MID
#undef SLV_MODES
#undef SLV_MUL64
#undef SLV_NLISTS
#undef SLV_PURGE
#undef SLV_QABS
#undef SLV_RAMP
#undef SLV_START
#undef SLV_SWPB
#undef SLV_SWPW
#undef SLV_TABLE
#undef SLV_TPL
#undef SLV_UNLINK
#undef SLV_WIN
#undef SLV_WIN_USED
#undef SLV_WR
#undef SLV_X8
#undef SLV_XTR
#undef SLV_ZHI

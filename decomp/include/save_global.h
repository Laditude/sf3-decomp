/* SF3GLOBAL, the global file (OPT_SAVE_UNIFIED; docs/SAVE_FORMAT.md 11.1.3, stage i; the user, 23 Nov 2026: "another
 * small save ... that reflects the options selected in the main menu Options section, which then serve as the defaults
 * for any campaign started", "SF3GLOBAL would be sufficient"; round 25: "global is only set from the main menu, never in
 * game. Actions during any campaign shouldn't be writing anything to global for now", and the Sound follows the Saturn's
 * own setting until it is set in the main menu). One file in backup memory, shared by every Definitive build:
 *
 *   +0   4  the size - 8 (x032_save_write)        +4   4  the byte sum from +8 (x032_save_write)
 *   +8   4  the word SG_WORD (x032_save_write's size case for it)
 *   +12 12  "SF3GLOBAL" and zeros: the file's mark and its directory comment
 *   +24  1  the format (2; 1 until 24 Nov 2026: a 12-byte options block, read as no file since)
 *   +25  1  the blocks present: 1 the options, 2 the challenge block
 *   +26  2  the challenge block's offset (0: none; Challenge Battles, not built: SAVE_FORMAT.md 11.1.3 keeps its design)
 *   +28 20  the options block (SG_O_*): X018's options menu's values (ENGINE_NOTES "The options menu (X018) and the config
 *           bytes"), then its second page's (config_page.h: 5 game-state bytes as they are, 0 the build's default), the
 *           difficulty, and (options1, 26 Nov 2026) the options pages' new rows (3 event flag bytes, SG_O_NEW), as the main
 *           menu's Options left them in the game state
 *   +48     the challenge block will follow here (its offset at +26)
 *
 * 48 bytes, 2 internal-memory blocks. Written only by X032's export 2 op SG_WRITE (the main menu's Options: the Campaign
 * select's, its caller), read at boot (x002_main, op SG_READ) into a resident copy; a new campaign's game state takes it
 * (X033's new game: sg_apply) in place of the hard-wired values. Nothing in a campaign writes it. */
#ifndef SAVE_GLOBAL_H
#define SAVE_GLOBAL_H

#include "config_page.h"    /* the second page's bytes (CFG_B_*) */

#define SG_WORD         0xF3A0          /* MEMS32(+8) / 16 - 0xF31 = 9: x032_save_write's case */
#define SG_FORMAT       2               /* (1, the 12-byte block of 24 Nov 2026's first builds, is read as no file) */
#define SG_HAS_OPTIONS  1
#define SG_HAS_CHALLENGE 2              /* (reserved: Challenge Battles) */
#define SG_NAME_AT      12
#define SG_FORMAT_AT    24
#define SG_HAS_AT       25
#define SG_CHAL_AT      26
#define SG_OPT_AT       28
#define SG_OPT_BYTES    20
#define SG_BYTES        48              /* the file without the challenge block */

/* the options block */
#define SG_O_SET        0               /* 1 written by the main menu's Options; 2 its Sound set there (else the Saturn's) */
#define SG_O_SPEED      1               /* Message Speed, game state +0xFC */
#define SG_O_SHADOW     2               /* Message Shadow +0xF8 */
#define SG_O_COLOUR     3               /* Window Colour +0xF5 */
#define SG_O_BRIGHT     4               /* Brightness +0xF6 */
#define SG_O_TRANS      5               /* Transparence +0xF9 */
#define SG_O_SOUND      6               /* Sound +0xFD (0 mono, 1 stereo) */
#define SG_O_VOICE      7               /* Voice +0xFA */
#define SG_O_CAMERA     8               /* Auto Camera +0x11B (off: flag 0x125, X018's rule) */
#define SG_O_GUIDE      9               /* Battle Guide +0x11D */
#define SG_O_MESSAGE    10              /* Battle Message +0xFB */
#define SG_O_CFG        11              /* 11-15 the second page's CFG_BYTES (config_page.h: game state +0x112, +0x113,
                                         * +0x11A, +0x118, +0xF7), in every build with the file, so a build without the page
                                         * keeps them as the main menu left them */
#define SG_O_DIFF       16              /* Battle Difficulty: flags 0x11C and 0x11D as they are (their byte 0x23, bits 4-5);
                                         * 11 in format 1 */
#define SG_O_NEW        17              /* (options1, 26 Nov 2026) 17-19 the options pages' new rows: event flag bytes
                                         * 0x38-0x3A as they are (config_page.h CFG_FB_A .. CFG_FB_C; 0 the defaults, as a
                                         * file written before has them). Into the flags by sg_apply; from them by the
                                         * Campaign select's Options before SG_WRITE (campsel.c options_run: sg_prep's
                                         * slot is full), which writes the block whole */
#define SG_NEW_AT       0x38
#define SG_NEW_BYTES    3

/* the resident copy (docs/RAM_SLACK.md: the free run above X005's object pool, after the Campaign select's choice byte):
 * u32 SG_MAGIC once the file was read or written, the options block, the device it was found on (0, 1; else none) */
#define SG_RAM          0x060FC444
#define SG_MAGIC        0x53473031      /* 'SG01' */
#define SG_RAM_OPT      (SG_RAM + 4)
#define SG_RAM_DEV      (SG_RAM + 4 + SG_OPT_BYTES)
#define SG_RAM_BYTES    28              /* to 0x060FC460 (20 until 24 Nov 2026) */

/* X032's export 2 with the option (x032_global; the debug loop it replaces runs only from the retail debug menu): */
#define SG_READ         0               /* boot: the file into the resident copy, then into the game state */
#define SG_SHOW         1               /* before the main menu's Options: the resident copy into the game state, its Sound
                                         * as shown kept (to tell whether the menu set it) */
#define SG_WRITE        2               /* after it: the game state's options into the resident copy and the file (on the
                                         * device it was found on, else the Saturn's memory, else the cartridge); the
                                         * library's result. The save slot is cleared (99): no game is running */
#define SG_CALL(op)     CALLF(0x06088018, s32, (s32))(op)   /* X032 export 2 (X032 loaded, its export 11 run) */

#define SG_GS           ((u8 *)MEM32(0x0602A054))
#define SG_FLAGS        ((u8 *)0x06030FA0)

/* The helpers live in X039 (resident from x002_main's first load; HELPERs in X039's dead tails, x039.c), called by
 * address (relink pins: tools/decomp/x039_map.json): X032 and X033 have no packed room for their bytes */
#define SG_AT_APPLY     0x060C4DB4                      /* (pcm_free_run's dead tail: 220 bytes; 0x060C15A8 until 24 Nov
                                                           2026, the second config page's bytes) */
#define SG_AT_DONE      0x060C2E5C                      /* (pcm_channel_open's dead tail, after su_rebuild: 208) */
#define SG_AT_PREP      0x060C2F2C                      /* (the same, to the slot's end: 252) */
#define SG_X039_STUB    0xD001402B                      /* X039's first export stub's first word (0x060C0100): X039 is in
                                                           memory (the BIOS clears its range at a boot, before x002_main) */
#ifdef SG_HELPERS
s32 sg_prep(s32 op, u8 *buf, u8 *name);
s32 sg_done(s32 op, u8 *buf, s32 r, s32 dev);
void sg_apply(void);
#else
#define sg_prep         CALLF(SG_AT_PREP, s32, (s32, u8 *, u8 *))
#define sg_done         CALLF(SG_AT_DONE, s32, (s32, u8 *, s32, s32))
#define sg_apply        CALLF(SG_AT_APPLY, void, (void))
#endif

#ifdef SG_HELPERS
/* each byte's game-state offset from 0xF5, by its place in the block: 1-10 (SG_O_SPEED .. SG_O_MESSAGE) +0xFC, +0xF8,
 * +0xF5, +0xF6, +0xF9, +0xFD, +0xFA, +0x11B, +0x11D, +0xFB; 11-15 the second page's (config_page.h CFG_B_A .. CFG_B_E).
 * Stores, not a .rodata block (the modules link none) */
#define SG_T(k, b)          ((u32)((b) - 0xF5) << (24 - 8 * ((k) & 3)))
#define SG_OFFSETS(t)       do { t[0] = 0x00070300; t[1] = 0x01040805; t[2] = 0x26280600 | SG_T(11, CFG_B_A);           \
                                 t[3] = SG_T(12, CFG_B_B) | SG_T(13, CFG_B_C) | SG_T(14, CFG_B_D) | SG_T(15, CFG_B_E);  \
                                 __asm__("" ::: "memory"); } while (0)
#define SG_O_LAST           (SG_O_CFG + CFG_BYTES - 1)
/* the second page's bytes from the block B into the game state G */
#define SG_CFG_IN(G, B)     do { (G)[CFG_B_A] = (B)[0]; (G)[CFG_B_B] = (B)[1]; (G)[CFG_B_C] = (B)[2];                       \
                                 (G)[CFG_B_D] = (B)[3]; (G)[CFG_B_E] = (B)[4]; } while (0)

/* sg_apply: the resident copy into the game state (a new campaign: X033's new game; SG_READ, SG_SHOW): each option, the
 * Sound only once the main menu set it, flag 0x125 by the Auto Camera (X018: off sets it), the difficulty flags as stored,
 * the second page's bytes (0: the build's default). Nothing when no file was read or written */
static inline __attribute__((always_inline)) void sg_apply_body(void)
{
    u8 *o = (u8 *)SG_RAM_OPT, *g = SG_GS, *f = SG_FLAGS;
    if (MEM32(SG_RAM) != SG_MAGIC)
        return;
    g[0xFC] = o[SG_O_SPEED];
    g[0xF8] = o[SG_O_SHADOW];
    g[0xF5] = o[SG_O_COLOUR];
    g[0xF6] = o[SG_O_BRIGHT];
    g[0xF9] = o[SG_O_TRANS];
    if (o[SG_O_SET] & 2)
        g[0xFD] = o[SG_O_SOUND];
    g[0xFA] = o[SG_O_VOICE];
    g[0x11B] = o[SG_O_CAMERA];
    g[0x11D] = o[SG_O_GUIDE];
    g[0xFB] = o[SG_O_MESSAGE];
    f[0x23] = (f[0x23] & 0xCF) | (o[SG_O_DIFF] & 0x30);
    f[0x24] = (f[0x24] & 0xDF) | (o[SG_O_CAMERA] ? 0 : 0x20);
    SG_CFG_IN(g, o + SG_O_CFG);
    f[SG_NEW_AT] = o[SG_O_NEW];                 /* (options1) the pages' new rows */
    f[SG_NEW_AT + 1] = o[SG_O_NEW + 1];
    f[SG_NEW_AT + 2] = o[SG_O_NEW + 2];
}

/* sg_prep: "SF3GLOBAL" into NAME (12 bytes); for SG_WRITE the game state's options into the resident copy (the Sound
 * marked set when the menu changed it from the value SG_SHOW showed, or it was set before) and the file into BUF. The
 * device to try first: SG_WRITE the one the file was found on (the cartridge: 1), else the Saturn's memory (0) */
static inline __attribute__((always_inline)) s32 sg_prep_body(s32 op, u8 *buf, u8 *name)
{
    u8 *o = (u8 *)SG_RAM_OPT, *g = SG_GS + 0xF5;
    u32 t[4];
    s32 k;
    MEM32(name) = 0x53463347;           /* "SF3G" (word stores: the modules link no .rodata) */
    MEM32(name + 4) = 0x4C4F4241;       /* "LOBA" */
    MEM32(name + 8) = 0x4C000000;       /* "L" */
    if (op != SG_WRITE)
        return 0;
    SG_OFFSETS(t);
    o[SG_O_SET] |= 1 | (g[0xFD - 0xF5] != o[SG_O_SOUND] ? 2 : 0);
    for (k = SG_O_SPEED; k <= SG_O_LAST; k++)
        o[k] = g[((u8 *)t)[k]];                 /* the options and the second page's bytes */
    o[SG_O_DIFF] = SG_FLAGS[0x23] & 0x30;
    MEM32(SG_RAM) = SG_MAGIC;
    for (k = 0; k < SG_OPT_AT; k += 4)
        MEM32(buf + k) = k - SG_NAME_AT < 12 ? MEM32(name + k - SG_NAME_AT) : 0;
    MEM32(buf + 8) = SG_WORD;
    MEM32(buf + SG_FORMAT_AT) = SG_FORMAT << 24 | SG_HAS_OPTIONS << 16;   /* +24 format, +25 blocks, +26 no challenge */
    for (k = 0; k < SG_OPT_BYTES; k++)
        buf[SG_OPT_AT + k] = o[k];
    return ((u8 *)SG_RAM_DEV)[0] == 1;
}

/* sg_done: SG_READ the file read into BUF (R the read's result: 0 read and its sum right) taken into the resident copy
 * with its device DEV, or none; SG_SHOW with none, the copy's options cleared (the Sound as shown follows); then for both
 * the resident copy into the game state (sg_apply), the Sound as shown kept (SG_WRITE compares) and the sound output sent
 * (+0xFD: 0xF4 stereo, 0xF5 mono). R returned */
static inline __attribute__((always_inline)) s32 sg_done_body(s32 op, u8 *buf, s32 r, s32 dev)
{
    u8 *o = (u8 *)SG_RAM_OPT;
    s32 k;
    if (op == SG_WRITE)
        return r;
    if (op == SG_READ) {
        MEM32(SG_RAM) = 0;
        ((u8 *)SG_RAM_DEV)[0] = 0xFF;
        if (!r && MEM32(buf + 8) == SG_WORD && MEM32(buf + SG_NAME_AT) == 0x53463347 && buf[SG_FORMAT_AT] == SG_FORMAT) {
            /* (format 2 always has the options block; a format-1 file, 24 Nov 2026's first builds, reads as none) */
            for (k = 0; k < SG_OPT_BYTES; k++)
                o[k] = buf[SG_OPT_AT + k];
            ((u8 *)SG_RAM_DEV)[0] = dev;
            MEM32(SG_RAM) = SG_MAGIC;
        }
    }
    if (MEM32(SG_RAM) != SG_MAGIC)
        for (k = 0; k < SG_OPT_BYTES; k++)
            o[k] = 0;
    sg_apply();
    o[SG_O_SOUND] = SG_GS[0xFD];
    CALLF(FN1ST(0x060128E8), s32, (s32))(SG_GS[0xFD] ? 0xF4 : 0xF5);   /* 1ST: a sound command queued */
    return r;
}
#endif

#endif

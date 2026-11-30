/* magic_range.h: the Magic Range Display (option MAGIC_RANGE_DISPLAY): the spell ring of the free cursor's C display,
 * kept apart from the shared range map (0x060B9000: 0xFF none, 1 move, 2 reach), which other code reads and clears.
 * X012's helper x012_spell_ring (decomp/s3/x012.c; x007_map_look calls it after x012_attack_overlay) marks the cells a
 * damage spell of the unit reaches beyond its move and attack range in a bitmap, sets the masks when it marked any (else
 * clears them) and writes MR_FRESH. X006's refresh request (x006_request_refresh, the call that shows any new range)
 * turns MR_FRESH into MR_TAKE (X012's key, below) and clears the masks when it finds anything else, so the ring shows from
 * the C display's own refresh until the next range is drawn, as long as the move and attack range it belongs to;
 * x006_stream_init (a map's start) clears them too. While the masks are set (shown), X006's readers of the range map take a
 * cell the map leaves 0xFF with its bit set as tile kind 3: x006_view_attrs draws it as an attack reach tile,
 * x006_map_colours hands the tile shading's steps to X012's helper x012_ring_shade (x006_shade_tiles' steps with a third
 * kind) and colours shades 20-29 from MR_RGB.
 *
 * X012 IN MEMORY (17 Nov 2026): X006 calls x012_ring_shade only while X012's code is the code that marked the ring. The
 * key (MR_KEY): the first MR_SIG_WORDS words of x012_ring_shade (MR_SHADE_AT) and of x012_ring_counts (MR_COUNTS_AT, which
 * it calls) rotated into one word. x006_request_refresh turns MR_FRESH into MR_TAKE; X006's shading step (x006_ring_step,
 * each frame of the map) takes the key when it finds MR_TAKE with the masks set, i.e. at the first step after the C
 * display's refresh, which x007_map_look waits for right after X012 marked the ring; every step calls X012 only with the
 * key equal, and otherwise drops the ring (masks 0) and shades with x006_shade_tiles. A block written by anything else
 * can't make the call either (the take mark is a 32-bit token, the key a 32-bit word). A battle cutscene loads X022 over
 * X012 (X002 export 68) and, inside one, X023-X044 at 0x06078000 over X012's end; a combat scene fills X012's space with
 * its own data; Definitive S2's battle 77 called X022's bytes at 0x06075218 when the masks read non-zero (16 Nov 2026,
 * below). Both addresses are named here by number, so the S1 / S2 relink pins both helpers (relink_modules.helper_pins).
 *
 * WHERE (17 Nov 2026; the register of spare work RAM, docs/RAM_SLACK.md): 0x060FC500-0x060FC73F, above X005's object pool
 * (80 x 0x74 bytes from 0x060FA000, ends 0x060FC440; X005 clears and walks exactly those 80) and below the master stack
 * (from 0x060FFC00 down; its deepest word in 1,600 saved states of S3's engine 0x060FEC60: stack memory keeps what was
 * pushed and only 1ST's boot marks were there before, so a state shows the deepest point since power-on), 9.5 KB below
 * that; the Extended specials and monster list blocks follow it (to 0x060FE208, RAM_SLACK.md's register). Until 17 Nov the
 * block was at 0x060F8400, inside the draw-job queue's reach: the queue (from 0x060EE228, up to
 * SGL's matrix stack at 0x060F9DA8) reached 0x060F899C in Definitive S2's battle 77, round 7 (a battle cutscene, X022 in
 * X012's place), wrote the masks non-zero and X006 called 0x06075218 inside X022. The state and masks are written in the
 * field too, by X006 at a map's start and at each refresh request. */
#ifndef MAGIC_RANGE_H
#define MAGIC_RANGE_H

#include "sf3.h"

#define MR_BITS             0x060FC500     /* cell i = z * 64 + x: byte i >> 3, bit MR_MASKS[i & 7]; cells 4096-4223 (the
                                              row X006's counts read past the map, and the cell after) stay 0 */
#define MR_BITS_SIZE        528
#define MR_STATE            (MR_BITS + MR_BITS_SIZE)      /* u32: MR_FRESH, MR_TAKE, or anything else */
#define MR_MASKS            (MR_STATE + 4)                /* u8[8]: 1, 2, 4, ... 0x80 while the ring is shown (the SH-2 has no
                                                             variable shift), else 0 */
#define MR_RGB              (MR_MASKS + 8)                /* u16[16]: the ring's glow colour at each pulse level 0-15 */
#define MR_KEY              (MR_RGB + 32)                 /* u32: the key of X012's code (above; X006 writes it) */
#define MR_END              (MR_KEY + 4)                  /* 0x060FC740 */
#define MR_FRESH            0x4D524631u    /* 'MRF1': the bits just written, their refresh not yet asked for */
#define MR_TAKE             0x4D524B31u    /* 'MRK1': the C display's refresh asked for, X012's key not yet taken */
#define MR_KIND             3              /* the tile kind X006 gives a spell ring cell */

/* the two X012 helpers X006's frame runs while the ring is shown (x012.c's HELPER() marks; named here by number, so the
 * S1 / S2 relink keeps both at these addresses) and how many words of each the key reads */
#define MR_SHADE_AT         0x060793B0     /* x012_ring_shade (in x012_ai_magic's slot; x012_deploy_monsters' 0x06075218 until 23 Nov 2026) */
#define MR_COUNTS_AT        0x06079848     /* x012_ring_counts (in x012_ai_item's slot), which x012_ring_shade calls */
#define MR_SIG_WORDS        8

/* the ring's glow: its peak offsets from the Gouraud neutral 16 (of 31) at pulse level 15, as COLOUR_BLIND_PALETTE's attack
 * glow is drawn (16 + offset x level / 15; the mock-ups' final values, Work/analysis/mockups_2026-11-15h/magic_range.html):
 * orange, or brown with any colour-blind palette */
#if OPT_COLOUR_BLIND_PALETTE
#define MR_SPELL_R          5
#define MR_SPELL_G          (-2)
#define MR_SPELL_B          (-9)
#else
#define MR_SPELL_R          14
#define MR_SPELL_G          10
#define MR_SPELL_B          7
#endif

/* COLOUR_BLIND_PALETTE's scope (23 Nov 2026, the user, playtest P5: "The colour blind mode should only affect when you
 * select someone with the cursor, the default move distance colour for a unit whose turn it is should remain default"):
 * the palette colours only a range of the free cursor's C display (x007_map_look's unit picked with the cursor, or stepped
 * to on the turn order strip), the same way the spell ring above is scoped. x007_map_look makes the palette's colours
 * (CB_RGB) and writes CB_FRESH just before the refresh that shows the picked unit's range; X006's refresh request
 * (x006_request_refresh) turns CB_FRESH into CB_SHOW and anything else into 0, so the palette shows from the C display's
 * refresh until the next range is drawn (the turn unit's move range, its attack or spell targets, an enemy's turn: the
 * original colours, the red glow of flag 0x158 included); x006_stream_init clears it at a map's start; x006_map_colours
 * takes CB_RGB's colours only while it reads CB_SHOW. X006 only reads the table (its packed room has none for the
 * palette's arithmetic beside the original glow). 70 bytes in the free run above X005's object pool (docs/RAM_SLACK.md),
 * a 32-bit token as MR_STATE */
#define CB_STATE            0x060FC4B8     /* u32: CB_FRESH, CB_SHOW, or anything else (the original colours) */
#define CB_RGB              0x060FC4BC     /* u16[33]: the palette's move glow at pulse levels 0-15, then its attack glow at
                                              0-16 (each channel 16 + the peak offset x the level / the peak, held to 0-31;
                                              the peak 12 for the move glow, the highest level its shades hold, 15 for the
                                              attack glow, whose second level is held to 15: level 16 has 15's colour) */
#define CB_COLOURS          33
#define CB_END              (CB_RGB + 2 * CB_COLOURS)   /* 0x060FC4FE: the Magic Range Display's block from 0x060FC500 */
#define CB_FRESH            0x43424631u    /* 'CBF1': a picked unit's range marked, its refresh not yet asked for */
#define CB_SHOW             0x43425331u    /* 'CBS1': the shown range is the picked unit's: the palette's colours */

#if OPT_COLOUR_BLIND_PALETTE
/* the palettes' peak offsets of a shade colour's channels from the Gouraud neutral 16 (of 31), the move glow's and the attack
 * glow's (the mock-ups' values, Work/analysis/mockups_2026-11-15/scripts/make_colours.py), palette N: 1 blue / orange, 2 white /
 * red, 3 white / dark (the switch's value, or with OPT_CONFIG_PAGE the game state's CFG_PALETTE + 1); the three channels in the
 * bytes of a word, B in the low byte (taken B, G, R: no variable shift) */
#define CB_PEAKS(R, G, B)   ((u32)((B) & 0xFF) | (u32)((G) & 0xFF) << 8 | (u32)((R) & 0xFF) << 16)
#define CB_PK_MOVE(n)       ((n) == 1 ? CB_PEAKS(1, 6, 15) : CB_PEAKS(12, 12, 12))
#define CB_PK_REACH(n)      ((n) == 1 ? CB_PEAKS(15, 7, -5) : (n) == 2 ? CB_PEAKS(15, -3, -3) : CB_PEAKS(-7, -7, -4))

/* the palette's colours into CB_RGB (23 Nov 2026, playtest P5; here since 30 Nov 2026, x007-room: x007_cb_make's in X007, or
 * x039_cb_make's in X039): the move glow at levels 0-15 over its peak 12, the
 * attack glow at 0-16 over 15, held to 15; each channel 16 + the peak offset x the level / the peak, held to 0-31; PM, PR the
 * move and attack glows' peak offsets (CB_PEAKS) */
#define CB_FILL(PM, PR)                                                                                                \
    do {                                                                                                               \
        s32 l_, w_, f_, ch_, v_, c_;                                                                                   \
        u32 pk_;                                                                                                       \
        u16 *t_ = (u16 *)CB_RGB;                                                                                       \
        for (l_ = 0; l_ < CB_COLOURS; l_++) {                                                                          \
            w_ = l_, f_ = 5461, pk_ = (PM);                                                                            \
            if (l_ >= 16)                                                                                              \
                w_ = l_ > 31 ? 15 : l_ - 16, f_ = 4369, pk_ = (PR);                                                    \
            for (c_ = 0, ch_ = 3; ch_; ch_--, pk_ >>= 8) {                                                             \
                v_ = 16 + (((s8)pk_ * w_ * f_ + 32768) >> 16);                                                         \
                c_ = c_ << 5 | (v_ < 0 ? 0 : v_ > 31 ? 31 : v_);                                                       \
            }                                                                                                          \
            *t_++ = c_;                                                                                                \
        }                                                                                                              \
    } while (0)
#endif

/* X012's helpers, for X007 and X006 (x012.c, which defines MAGIC_RANGE_X012, has them as functions) */
#ifndef MAGIC_RANGE_X012
#define x012_spell_ring     CALLF(0x06077790, void, (s32, u32, u32))   /* (unit, range map, attribute map) */
#define x012_ring_shade     CALLF(MR_SHADE_AT, s32, (void))            /* x006_shade_tiles' step (0x0604898C) with kind 3 */
#endif

#endif

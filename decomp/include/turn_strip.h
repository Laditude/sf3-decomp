/* turn_strip.h: the Turn order strip (option TURN_ORDER_STRIP): the state X007's free-look cursor (x007_map_look) keeps
 * on its stack, and the helpers that draw and step it, HELPER() functions in dead slot tails of modules in memory
 * whenever the battle map runs: X012 (decomp/s3/x012.c: x012_ts_head, x012_ts_table, x012_ts_open, in the tails of its AI
 * functions) and X039 (decomp/s3/x039.c: x039_ts_show with x039_ts_marks, x039_ts_select, x039_ts_step, X007's entries; in X012's AI
 * functions' tails until 23 Nov 2026, moved so that x012_ai_magic and x012_ai_wander have their slots for the original's
 * frames). Their addresses here and in the HELPER() marks are the same. The heads' offsets are in turn_strip_offsets.h
 * (generated from data/turn_order_offsets.csv). */
#ifndef TURN_STRIP_H
#define TURN_STRIP_H

#include "sf3.h"

#define TS_CELLS            13                     /* cells in a full strip */
#define TS_TOP              193                    /* the cells' top row on screen (the window's 37 rows end 4 above the bottom) */
#define TS_BYTES            864                    /* a cell's texture: 24 x 18 RGB */
#define TS_HIDE             2000                   /* a mark's row: below the screen */
/* the window's elements, in the order X003 draws them: the box's shade, the body's two half-transparent polygons (the
 * strip's window is drawn without X003's shading, a VDP2 layer over every RGB sprite below it, which would darken the
 * heads: two VDP1 half-transparent passes in the window palette's body colour give a quarter of the map and three of the
 * colour, as that layer's 23:9 blend nearly does), the 13 cells, the box's two lines, the corner arrows */
#define TS_SHADE            0
#define TS_BODY             1
#define TS_HEAD             3
#define TS_LINES            16
#define TS_ARROWS           18
#define TS_ELEMENTS         19

typedef struct {
    u32 win;                                       /* the window (X003 export 3), 0: none (closed, or for a menu) */
    u8 *el[TS_ELEMENTS];                           /* its elements (above; 0: none) */
    u8 *g;                                         /* the free cursor's ground marker (Z / X glide it to the unit) */
    u32 vram;                                      /* the cells' texture (0: none) */
    s16 tex;                                       /* its slot */
    s16 len, n, cur, sel, ref, first;              /* entries, cells, the turn unit's place, the selected place (-1: none),
                                                      the place Z / X step from, the first place shown (-1: none yet) */
    u16 xmask;                                     /* while a unit is selected, the camera-mode button (GS +0x10A's mask,
                                                      0 there then); else 0 */
    u8 id[100];                                    /* the round's units in turn order */
#if OPT_TURN_STRIP_ANIM || defined(PLATFORM_PC)   /* (on the PC the build's runtime flag decides: the fields always) */
    u32 at;                                        /* TURN_STRIP_ANIM: 1ST's frame count when the marks were last made */
    u8 pa, pb;                                     /* the selection box's pulse (0-21: X003's cursor cycle of 11 steps of 2 frames) and the corner arrows'
                                                      flash (0-19) phases */
#endif
} TS;

/* the helpers' addresses (HELPER() marks: X012's in the tails of x012_ai_move_and_act and x012_ai_heal; X039's in the
 * tails of 0x060C4AC0, 0x060C20C0 and 0x060C29A4, x039_ts_marks in 0x060C6200's: x039.c) */
#define TS_AT_HEAD          0x0607A7D4
#define TS_AT_OPEN          0x0607B2D0
#define TS_AT_SHOW          0x060C4C20
#define TS_AT_SELECT        0x060C2230
#define TS_AT_STEP          0x060C2A08
#define TS_AT_MARKS         0x060C6320

/* X012's helpers, for X039's (x012.c, which defines TURN_STRIP_X012, has them as functions) */
#ifndef TURN_STRIP_X012
#define x012_ts_head        CALLF(TS_AT_HEAD, void, (u16 *, s32))  /* a cell's head into its texture */
#define x012_ts_open        CALLF(TS_AT_OPEN, void, (TS *))        /* the round's list, the window, its elements */
#endif

/* X039's helpers, for X007 (x039.c, which defines TURN_STRIP_X039, has them as functions) */
#ifndef TURN_STRIP_X039
#define x039_ts_show        CALLF(TS_AT_SHOW, void, (TS *))        /* shown: opened when it isn't, scrolled, marked */
#define x039_ts_select      CALLF(TS_AT_SELECT, void, (TS *, s32, s32))  /* op 0 none, 1 a unit, 2 the stepped place,
                                                                      3 closed */
#define x039_ts_step        CALLF(TS_AT_STEP, s32, (TS *, s32))    /* a step (Z 1, X -1), the marker glided; the unit */
#define x039_ts_marks       CALLF(TS_AT_MARKS, void, (TS *, s32))  /* the marks again, from place f (TURN_STRIP_ANIM: each frame) */
#endif

#if defined(TURN_STRIP_X012) || defined(TURN_STRIP_X039)
/* a mark's four corners (screen pixels x0..x1, y0..y1) into its command (X003 queues type 3 as it stands) */
static inline __attribute__((always_inline)) void ts_quad(u8 *e, s32 x0, s32 y0, s32 x1, s32 y1)
{
    s16 *c = (s16 *)(e + 28);
    if (!e)
        return;
    x0 -= 160;
    x1 -= 160;
    y0 -= 120;
    y1 -= 120;
    c[0] = x0;
    c[1] = y0;
    c[2] = x1;
    c[3] = y0;
    c[4] = x1;
    c[5] = y1;
    c[6] = x0;
    c[7] = y1;
}
#endif

#endif

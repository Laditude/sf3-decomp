/* turn_strip.h: the Turn order strip (option TURN_ORDER_STRIP): the state X007's free-look cursor (x007_map_look) keeps
 * on its stack, and the helpers in X012 that draw and step it (decomp/s3/x012.c, in the dead tails of X012's AI
 * functions: X012 is in memory whenever the battle map runs; their addresses here and in x012.c's HELPER() marks are the
 * same). The heads' offsets are in turn_strip_offsets.h (generated from data/turn_order_offsets.csv). */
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
} TS;

/* X012's helpers, for X007 (x012.c, which defines TURN_STRIP_X012, has them as functions) */
#ifndef TURN_STRIP_X012
#define x012_ts_show        CALLF(0x06079340, void, (TS *))        /* shown: opened when it isn't, scrolled, marked */
#define x012_ts_select      CALLF(0x060776E8, void, (TS *, s32, s32))  /* op 0 none, 1 a unit, 2 the stepped place,
                                                                      3 closed */
#define x012_ts_step        CALLF(0x06078648, s32, (TS *, s32))    /* a step (Z 1, X -1), the marker glided; the unit */
#endif

#endif

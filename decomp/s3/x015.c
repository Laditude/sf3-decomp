/* X015 (S3 V1.001, base 0x0609D800, 9,636 bytes + variables to 0x0609FF5C): combat-scene helpers. X014 (combat
 * scenes) calls exports 0, 1, 3, 4, 5, 6 and 10; 1ST calls export 2 every frame of a combat scene (docs/MODULES.md).
 * Functions not in this file are still the original machine code (tools/decomp/hybrid.py). */
#include "sf3.h"
#include "hp_display.h"   /* OPT_SHOW_HIGH_HP, OPT_HIDDEN_HP: the HP numbers of the combat HUD */
#include "widescreen.h"   /* the PC's widescreen (W1): the HUD's windows at the wide corners (WIDE_LEFT, WIDE_RIGHT) */

/* variables after the file's end (nothing outside X015 refers to them) */
#define X015_FF00 MEM32(0x0609FF00)
#define X015_FF05 MEMS8(0x0609FF05)
#define X015_FF08 MEM32(0x0609FF08)
#define X015_FF0C MEM32(0x0609FF0C)
#define X015_FF10 MEM32(0x0609FF10)

/* X003 (text and windows, base 0x06036800): export 22 resets the message parameters, export 23 sets one
 * (value, kind) (ENGINE_NOTES "X003's text parameters") */
#define x003_text_params_reset CALLF(0x06036908, void, (u32, s32))
#define x003_text_param        CALLF(0x06036914, void, (u32, s32))

/* 1ST text-sprite routines (names to come): 0x06013A80 lays out a text sprite (handle, x, y, 2, arg, 64) and
 * returns its width; 0x060139F8 frees a handle; 0x06013C38 allocates one. 0x06012FF8 decompresses (source,
 * destination) and reads no other argument. */
#define s1st_text_layout   CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, s32, s32))
#define s1st_text_free     CALLF(FN1ST(0x060139F8), s32, (s32))
#define s1st_text_alloc    CALLF(FN1ST(0x06013C38), s32, (void))
#define s1st_text_alloc4   CALLF(FN1ST(0x06013C38), s32, (s32, s32 *, u32, s32))   /* as called with r4..r7 passed on */
#define s1st_decompress    CALLF(FN1ST(0x06012FF8), void, (u32, u32))
#define s1st_wait_frames   CALLF(FN1ST(0x060111C0), void, (s32))
#define s1st_task_add      CALLF(FN1ST(0x06010C64), s32, (u32, s32))          /* (function, priority) */
#define s1st_task_remove   CALLF(FN1ST(0x06010D14), void, (u32))

/* X003 exports used for the HUD windows (roles to confirm) */
#define x003_export3  CALLF(0x06036824, u32, (s32, s32, s32, s32, s32)) /* opens a window (x, y, w, h, 0): its handle */
#define x003_export5  CALLF(0x0603683C, void, (u32))                 /* with a window handle: closes it */
#define x003_export10 CALLF(0x06036878, u8 *, (void))                /* returns a sprite command (0: none) */
#define x003_export11 CALLF(0x06036884, void, (s32, u8 *, s32, u8 *))
#define x003_export29 CALLF(0x0603695C, s32, (u32))                 /* a message's width as laid out */
#define x003_export6  CALLF(0x06036848, void, (u32))                 /* a window's text freed (reads r4 only) */
#define x003_export24 CALLF(0x06036920, void, (void))                /* text style back to the default (no args) */
#define x003_export16 CALLF(0x060368C0, s32, (u32, u32, s32, s32))   /* a string at (x, y) in a window */
#define x003_export17 CALLF(0x060368CC, s32, (u32, u32, s32, s32))   /* a string at (x, y), another style */
#define x003_export18 CALLF(0x060368D8, s32, (u32, u32, s32, s32))   /* a message at (x, y) in a window */
#define x003_export19 CALLF(0x060368E4, s32, (u32, s32, u32, s32, s32)) /* a number, n digits, at (x, y) */
#define x003_export20 CALLF(0x060368F0, s32, (s32, s32, u32, s32, s32)) /* a number, n digits, another style */

/* X015's own functions not decompiled yet */
s32 x015_scene_start(s32 u0, s32 u1);
s32 x015_hp_update(void);
s32 x015_side_icons_redraw(s32 side);
s32 x015_name_width(u32 unit, s32 side);
s32 x015_side_text(u32 w, s32 width, u32 unit, s32 side);
s32 x015_gauge_draw(u32 w, s32 *p, u8 *pix, u32 unit, s32 mode);
#define x015_E980(w, p, pix, unit, mode) x015_gauge_draw((w), (s32 *)(p), (u8 *)(pix), (unit), (mode))
s32 x015_unit_icons(u32 unit, s32 *out, s32 one);
s32 x015_side_icons(s32 side);
s32 x015_open_side(s32 side);
s32 x015_text_default(s32 a, s32 *p);

#define X015_EXPORT2 0x0609D818u            /* export 2's entry (the per-frame gauge task) */
/* the HP gauges' animation (exports 2, 4, 10): side 0's shown hundreds-and-rest value and target, side 1's */
#define G_SIDE  MEMS32(0x0609FDA4)          /* the side moving this frame: 1 = side 0, 2 = side 1, 0 = none */
#define G_STATE MEMS32(0x0609FDA8)          /* 0 idle, 1 started, 2 going down, 3 going up */
#define G_CUR0  MEMS32(0x0609FDAC)
#define G_CUR1  MEMS32(0x0609FDB0)
#define G_TGT0  MEMS32(0x0609FDB4)
#define G_TGT1  MEMS32(0x0609FDB8)
#define G_DIR   MEM8(0x0609FDBC)            /* 1 down, 2 up */
#define G_MOVE  MEMS32(0x0609FC58)          /* 1 while a gauge moves this frame */
#define G_HOLD  MEM8(0x0609FE68)            /* set after a step: the next frames wait */
#define G_TICK  MEMS8(0x0609FF58)           /* frames counted while waiting (to 16) */
#define X015_FC50 MEM32(0x0609FC50)         /* side 0's and side 1's name window widths */
#define X015_FC54 MEM32(0x0609FC54)

#define X015_TEXT_BUF 0x060B4400u           /* work buffer the HUD text is built in */

/* A HUD text item: [0] its sprite command (u16 +0x18 width / 8, u16 +0x1A x / 8 << 8 | y), [1] text handle,
 * [2] width, [3], [4], [5] x, [6] y. */
#define TI_CMD(p) ((u8 *)(p)[0])

/* export 8: a test left in by the developers (nothing calls it): units 0 and 1 get HP 290 of 300 and 340 of 390
 * (record +0x82, +0x10), the scene starts (export 0 with sides 0 and 1), both HUDs open (export 1), after 35 frames
 * the HP drop to 120 and 60 and export 4 runs; then it waits forever */
ORIG(0x0609D890) void x015_test(void)
{
    s32 hp = 0x82;                  /* the offset kept in a register (indexed stores, as the original): fits the slot */
    __asm__("" : "+r"(hp));
    *(s16 *)(s3_unit_record(0) + hp) = 0x122;
    *(s16 *)(s3_unit_record(0) + 0x10) = 0x12C;
    *(s16 *)(s3_unit_record(1) + hp) = 0x154;
    *(s16 *)(s3_unit_record(1) + 0x10) = 0x186;
    x015_scene_start(0, 1);
    x015_open_side(0);
    x015_open_side(1);
    s1st_wait_frames(35);
    *(s16 *)(s3_unit_record(0) + hp) = 120;
    *(s16 *)(s3_unit_record(1) + hp) = 60;
    x015_hp_update();
    for (;;) s1st_wait_frames(1);
}

/* export 6: reset the scene's state words */
ORIG(0x0609D918) s32 x015_reset_state(void)
{
    X015_FF10 = 0;
    X015_FF0C = 0;
    X015_FF08 = 0xFFFFFFFF;
    X015_FF00 = 0xFFFFFFFF;
    return 0;
}

/* export 9: empty */
ORIG(0x0609E434) void x015_nothing_9(void)
{
}

/* export 11: empty */
ORIG(0x0609E56C) void x015_nothing_11(void)
{
}

/* export 3: close side 0's or side 1's HUD window (handle in 0x0609FF10 / 0x0609FF0C) and free its text
 * handles. r0 as the original leaves it: `side`, except after side 1's frees (the last free's result). */
ORIG(0x0609E8BC) s32 x015_close_side(s32 side)
{
    volatile u32 *hp;
    volatile s32 *f1, *f2;
    s32 *t, r;
    u32 h;
    if (side == 0) { hp = (volatile u32 *)0x0609FF10; f1 = (volatile s32 *)0x0609FE74; f2 = (volatile s32 *)0x0609FF24; }
    else if (side == 1) { hp = (volatile u32 *)0x0609FF0C; f1 = (volatile s32 *)0x0609FEA4; f2 = (volatile s32 *)0x0609FF40; }
    else return side;
    h = *hp;
    if (!h) return side;
    x003_export5(h);
    s1st_wait_frames(1);
    s1st_text_free(*f1);
    s1st_text_free(*f2);
    t = (s32 *)(0x0609FDC0 + 84 * side);
    s1st_text_free(t[1]);
    s1st_text_free(t[8]);
    r = s1st_text_free(t[15]);
    *hp = 0;
    return side == 0 ? 0 : r;
}

/* sprite numbers for a side's HUD from its state byte (side 0: 0x0609FE98, side 1: 0x0609FE69, signed):
 * 0 -> a 1..3, b 8..10; k = 1..4 -> a 48 + 3(k-1).., b (k = 1: 1..3, else 48 + 3(k-2)..); anything else
 * (negative or above 4) -> a 60..62, b 57..59. Another side: -1. */
ORIG(0x0609F0D0) s32 x015_side_sprites(s32 *a, s32 *b, s32 side)
{
    s32 k, x, y;
    if (side == 0) k = MEMS8(0x0609FE98);
    else if (side == 1) k = MEMS8(0x0609FE69);
    else return -1;
#if OPT_SHOW_HIGH_HP
    if (k >= 5 && k <= 9) {             /* bands 5-8 (orange, purple, teal, white): indices 0x40 + 3 (k - 5); band 9 = grey, the original band 5's (60); the empty part = the band below's */
        x = k == 9 ? 60 : 0x40 + 3 * (k - 5);
        y = k == 5 ? 57 : k == 9 ? 0x49 : x - 3;
        a[0] = x; a[1] = x + 1; a[2] = x + 2;
        b[0] = y; b[1] = y + 1; b[2] = y + 2;
        return 0;
    }
#endif
    if ((u32)k > 4) { x = 60; y = 57; }
    else if (k == 0) { x = 1; y = 8; }
    else { x = 48 + 3 * (k - 1); y = k == 1 ? 1 : 48 + 3 * (k - 2); }
    a[0] = x; a[1] = x + 1; a[2] = x + 2;
    b[0] = y; b[1] = y + 1; b[2] = y + 2;
    return 0;
}

/* a new HUD text item: handle (allocated with this function's own r4..r7 passed on), laid out, a sprite command
 * from X003 (none: -1) set up at (p[3], p[4]) with flags 0x2000 | d, then handed to X003 export 11 */
ORIG(0x0609F610) s32 x015_text_make(s32 a, s32 *p, u32 c, s32 d)
{
    u8 *cmd;
    p[1] = s1st_text_alloc4(a, p, c, d);
    p[2] = s1st_text_layout(p[1], p[5], p[6], 2, c, 64);
    cmd = x003_export10();
    p[0] = (s32)cmd;
    if (!cmd) return -1;
    *(u16 *)(cmd + 8) = (u16)p[3];
    *(u16 *)(cmd + 10) = (u16)p[4];
    *(u32 *)(cmd + 12) = 0x00010000;
    *(u16 *)(cmd + 16) = 2;
    *(u16 *)(cmd + 20) = 0xA0;
    *(u16 *)(cmd + 22) = (u16)(0x2000 | d);
    *(u16 *)(cmd + 26) = (u16)(((p[5] / 8) << 8) | p[6]);
    *(u16 *)(cmd + 24) = (u16)(p[2] >> 3);
    *(u16 *)(cmd + 44) = 0;
    *(u16 *)(cmd + 46) = 0;
    x003_export11(a, cmd, 2, cmd + 26);
    return 0;
}

/* export 5: 1 while the state byte 0x0609FF05 is 1 */
ORIG(0x0609E8A4) s32 x015_state_is_1(void)
{
    return X015_FF05 == 1;
}

/* 1 for a monster (id 60 and up) or a character not on the player's side (record +0x97); the record is looked
 * up first in every case, as the original does */
ORIG(0x0609F384) s32 x015_is_enemy_side(s32 id)
{
    u8 *r = s3_unit_record(id);
    if (id > 59) return 1;
    return r[0x97] != 0;
}

/* lay out a HUD text item at its position; returns the width (as the original leaves it in r0) */
ORIG(0x0609F1C0) s32 x015_text_place(s32 *p, s32 arg)
{
    s32 w = s1st_text_layout(p[1], p[5], p[6], 2, arg, 64);
    p[2] = w;
    *(u16 *)(TI_CMD(p) + 0x1A) = (u16)(((p[5] / 8) << 8) | p[6]);
    *(u16 *)(TI_CMD(p) + 0x18) = (u16)(p[2] >> 3);
    return w;
}

/* a HUD text item with a new handle: the old one freed, laid out, its command's +12 set to `c` */
ORIG(0x0609F6E8) s32 x015_text_renew(s32 *p, s32 arg, s32 c)
{
    s32 w;
    s1st_text_free(p[1]);
    p[1] = s1st_text_alloc();
    w = s1st_text_layout(p[1], p[5], p[6], 2, arg, 64);
    p[2] = w;
    *(u16 *)(TI_CMD(p) + 0x18) = (u16)(w >> 3);
    *(s32 *)(TI_CMD(p) + 12) = c;
    return 0;
}

/* export 7: redraw side 0 or 1 when its state word is set */
ORIG(0x0609F898) s32 x015_redraw_side(s32 side)
{
    if (side == 0) {
        if (X015_FF10) x015_side_icons_redraw(0);
    } else if (side == 1) {
        if (X015_FF0C) x015_side_icons_redraw(1);
    }
    return 0;
}

/* a HUD text item set to 16 x 8 at (10, 18) from the compressed text at 0x0609FC5C, unpacked into the text buffer */
ORIG(0x0609FB94) s32 x015_text_default(s32 a, s32 *p)
{
    p[5] = 16;
    p[6] = 8;
    p[3] = 10;
    p[4] = 18;
    s1st_decompress(0x0609FC5C, X015_TEXT_BUF);
    x015_text_make(a, p, X015_TEXT_BUF, 0);
    return 0;
}

/* message parameters: value `a` as kind 1 (b = 0) or kind 3 (b = 1); other b: only the reset */
ORIG(0x0609FBE4) s32 x015_text_param(u32 a, s32 b)
{
    s32 kind;
    x003_text_params_reset(a, b);
    if (b == 0) kind = 1;
    else if (b == 1) kind = 3;
    else return 0;
    x003_text_param(a, kind);
    return 0;
}

/* export 1: open side 0's or side 1's HUD: its name window (side 0 at the right, x = 0x130 - width / 2, y = 32;
 * side 1 at x = width / 2 + 12, y = 0xD0), the HUD text in it, then 0x0609F3C0, the picture unpacked from the
 * pointer at 0x06068120 into 0x0609FEC0, 0x0609E980 and 0x0609F748 for the side. -1 when no window could be
 * opened; 0 otherwise (also when 0x0609E980 fails) */
ORIG(0x0609DD44) s32 x015_open_side(s32 side)
{
    s32 w;
    if (side == 0 && !X015_FF10) {
        X015_FC50 = w = x015_name_width(X015_FF08, 0);
        if (!(X015_FF10 = x003_export3(WIDE_RIGHT(0x130 - w / 2), 32, w, 22, 0))) return -1;   /* (W1: the PC's out by its pad) */
        x015_text_default(X015_FF10, (s32 *)0x0609FF20);
    }
    if (side == 1 && !X015_FF0C) {
        X015_FC54 = w = x015_name_width(X015_FF00, 1);
        if (!(X015_FF0C = x003_export3(WIDE_LEFT(w / 2 + 12), 0xD0, w, 22, 0))) return -1;
        x015_text_default(X015_FF0C, (s32 *)0x0609FF3C);
    }
    if (side == 0 && X015_FF10) x015_side_text(X015_FF10, X015_FC50, X015_FF08, 0);
    if (side == 1 && X015_FF0C) x015_side_text(X015_FF0C, X015_FC54, X015_FF00, 1);
    s1st_decompress(MEM32(0x06068120), 0x0609FEC0);
    if (side == 0 && X015_FF10 && x015_E980(X015_FF10, 0x0609FE70, 0x0609FEC0, X015_FF08, 0) == -1) return 0;
    if (side == 1 && X015_FF0C && x015_E980(X015_FF0C, 0x0609FEA0, 0x0609FEC0, X015_FF00, 2) == -1) return 0;
    if (side == 0 && X015_FF10) x015_side_icons(0);
    if (side == 1 && X015_FF0C) x015_side_icons(1);
    return 0;
}

/* side 0's or side 1's three HUD icons (side clamped to 0..1): their ids from 0x0609FA14 for the side's unit, each
 * unpacked into the text buffer from the data at *0x06068018 + the offset table *0x06068048, and made a 16 x 16 HUD
 * item at x = width - 8 - 12 i, y = 8. An id with no table entry clears 256 bytes instead, through a pointer the
 * original never resets: a second empty icon clears the buffer's next 256 bytes, not its start (kept). 0 always. */
ORIG(0x0609F748) s32 x015_side_icons(s32 side)
{
    s32 ids[3] = {0, 0, 0}, width, i;
    u8 *z = (u8 *)X015_TEXT_BUF;
    if (side < 0) side = 0;
    if (side > 1) side = 1;
    width = side == 0 ? X015_FC50 : X015_FC54;
    if (side == 0) x015_unit_icons(X015_FF08, ids, 0);
    if (side == 1) x015_unit_icons(X015_FF00, ids, 0);
    for (i = 0; i < 3; i++) {
        s32 *item = (s32 *)(0x0609FDC0 + 84 * side + 28 * i);
        u32 off;
        item[5] = 16;
        item[6] = 16;
        item[4] = 8;
        item[3] = width - 8 - 12 * i;
        off = ((u32 *)MEM32(0x06068048))[ids[i]];
        if (!off) { s32 k; for (k = 0; k < 256; k++) *z++ = 0; }
        else s1st_decompress(MEM32(0x06068018) + off, X015_TEXT_BUF);
        if (x015_text_make(side == 0 ? X015_FF10 : X015_FF0C, item, X015_TEXT_BUF, 0) == -1) return 0;
    }
    return 0;
}

/* a unit's status icons into out[0..2] (the caller zeroes it): one of sleep (record +0x9E: icon 1), paralysis
 * (+0xA2: 5), +0xA4 (7), confusion (+0x9F: 2), +0xA8 (9), +0xA9 (10) - only the first found, since the original
 * tests out[0] for these rather than the next entry (kept) - then, while there's room, +0xA6 bit 0 (8), poison
 * (+0xA3: 6), silence (+0xA1: 4), +0xA0 (3). With one = 1 it stops at the first icon and returns 1; otherwise 0. */
ORIG(0x0609FA14) s32 x015_unit_icons(u32 unit, s32 *out, s32 one)
{
    u8 *r = s3_unit_record(unit);
    s32 n = 0;
#define ICON(cond, v) if (cond) { out[n] = (v); if (one == 1) return 1; n++; }
    if ((s8)r[0x9E] > 0) { out[0] = 1; n = 1; if (one == 1) return 1; }
    ICON((s8)r[0xA2] > 0 && !out[0], 5)
    ICON((s8)r[0xA4] > 0 && !out[0], 7)
    ICON((s8)r[0x9F] > 0 && !out[0], 2)
    ICON((s8)r[0xA8] > 0 && !out[0], 9)
    ICON((s8)r[0xA9] > 0 && !out[0], 10)
    ICON((r[0xA6] & 1) && n <= 2, 8)
    ICON((s8)r[0xA3] > 0 && n <= 2, 6)
    ICON((s8)r[0xA1] > 0 && n <= 2, 4)
#undef ICON
    if ((s8)r[0xA0] > 0 && n <= 2) { out[n] = 3; if (one == 1) return 1; }
    return 0;
}

/* side 0's or side 1's three HUD icons again (export 7's redraw): as 0x0609F748, but each item gets a new text handle
 * (0x0609F6E8, command +12 = 0x10000) instead of being made, and nothing stops the loop; the same never-reset clearing
 * pointer for empty icons. 0 always. */
ORIG(0x0609F8DC) s32 x015_side_icons_redraw(s32 side)
{
    s32 ids[3] = {0, 0, 0}, width, i;
    u8 *z = (u8 *)X015_TEXT_BUF;
    if (side < 0) side = 0;
    if (side > 1) side = 1;
    width = side == 0 ? X015_FC50 : X015_FC54;
    if (side == 0) x015_unit_icons(X015_FF08, ids, 0);
    if (side == 1) x015_unit_icons(X015_FF00, ids, 0);
    for (i = 0; i < 3; i++) {
        s32 *item = (s32 *)(0x0609FDC0 + 84 * side + 28 * i);
        u32 off;
        item[5] = 16;
        item[6] = 16;
        item[4] = 8;
        item[3] = width - 8 - 12 * i;
        off = ((u32 *)MEM32(0x06068048))[ids[i]];
        if (!off) { s32 k; for (k = 0; k < 256; k++) *z++ = 0; }
        else s1st_decompress(MEM32(0x06068018) + off, X015_TEXT_BUF);
        x015_text_renew(item, (s32)X015_TEXT_BUF, 0x10000);
    }
    return 0;
}

/* export 10: side 0's HP gauge set from its unit's current HP (record +0x82): the hundreds (capped at 5) at
 * 0x0609FE98 (not written for negative HP), the rest at 0x0609FDAC and 0x0609FDB4 (0 below 0, HP - 100 x hundreds
 * from 100 to 599, 99 above 599), the HP at 0x0609FE90; state 1 at 0x0609FDA4 becomes 2 (0x0609FDA8 cleared); then
 * 0x0609E980 for side 0 and the per-frame task (export 2) restarted. Returns the task add's result. */
ORIG(0x0609E438) s32 x015_gauge_start(void)
{
    s32 hp = *(s16 *)(s3_unit_record(X015_FF08) + 0x82), t = hp / 100, v = hp < 0 ? 0 : hp;
    if (t >= 0) MEM8(0x0609FE98) = HPD_TIER(hp, t);
    if ((u32)(hp - 100) <= HPD_CAP - 100) v = hp - 100 * t;
    if (hp > HPD_CAP) v = 99;
    MEM32(0x0609FDAC) = v;
    MEM32(0x0609FDB4) = v;
    MEM16(0x0609FE90) = hp;
    if (MEM32(0x0609FDA4) == 1) { MEM32(0x0609FDA4) = 2; MEM32(0x0609FDA8) = 0; }
    s1st_task_remove(X015_EXPORT2);
    x015_E980(X015_FF10, 0x0609FE70, 0x0609FEC0, X015_FF08, 0);
    return s1st_task_add(X015_EXPORT2, 0x100);
}

/* the width of a side's name window for `unit`: the larger of the side's minimum (0x0609FC28 / 0x0609FC3C, + 94) and
 * the text's: message 0x137's width with the unit's name as parameter (and, when the side's flag 0x0609FC4C /
 * 0x0609FC4D is 0, the class name's instead: message 0x19F + class), + 66, + 14 per status icon, - 48 for an enemy,
 * else - 8 below level 10. With the flag at 1 the unit's record is fetched first and unused (kept); the flag is read
 * again after those calls, as the original does. Another side: minimum 94, text 0. */
ORIG(0x0609F214) s32 x015_name_width(u32 unit, s32 side)
{
    s32 ids[3] = {0, 0, 0}, wmin = 0, text = 0, w, n = 0, i;
    if (side == 0 || side == 1) {
        volatile u8 *flag = &MEM8(side == 0 ? 0x0609FC4C : 0x0609FC4D);
        u32 who = side == 0 ? 0x0609FF08 : 0x0609FF00, base = side == 0 ? 0x0609FC28 : 0x0609FC3C;
        if (*flag == 1) {
            wmin = MEM32(base);
            s3_unit_record(MEM32(who));
            x015_text_param(MEM32(who), 0);
            text = x003_export29(0x137);
        }
        if (*flag == 0) {
            wmin = MEM32(base);
            x015_text_param(MEM32(who), 0);
            text = x003_export29(0x137);
            text = x003_export29(MON_CLASS_MSG(MON_ID(s3_unit_record(MEM32(who)))));
        }
    }
    wmin += 94;
    w = text + 66;
    x015_unit_icons(unit, ids, 0);
    for (i = 0; i < 3; i++) if (ids[i]) n++;
    w += 14 * n;
    if (x015_is_enemy_side(unit) == 1) w -= 48;
    else if (s3_unit_record(unit)[0x13] <= 9) w -= 8;
    return wmin >= w ? wmin : w;
}

/* export 2, the per-frame task of the HP gauges (added by export 10, removed when done): when not waiting, the side
 * whose shown value is above its target (side 0 first) steps down, else the one below steps up; 0x0609E980 redraws
 * it (with 4 / 5 first while the state is 1, then 1 / 3). When the shown value reaches the target the side's record
 * at 0x0609FC20 / 0x0609FC34 gets the target, the target is clamped to 0..99 and to that record's third word, and
 * at the end of a drop or a rise (or with 0x0609FF04 = 1) the task removes itself and 0x0609FF05 = 1. After a step it
 * waits until its frame counter passes 15. Returns nothing (r0 is whatever the last instruction left). */
ORIG(0x0609E570) void x015_gauge_task(void)
{
    s32 step = 0, side;
    G_SIDE = 0;
    G_MOVE = 0;
    G_DIR = 0;
    if (!G_HOLD) {
        if (G_TGT0 < G_CUR0 && G_CUR0 >= 0) side = 1;
        else if (G_TGT1 < G_CUR1 && G_CUR1 >= 0) side = 2;
        else side = 0;
        if (side) step = -1;
        else if (G_TGT0 > G_CUR0) side = 1, step = 1;
        else if (G_TGT1 > G_CUR1) side = 2, step = 1;
        if (side) {
            G_SIDE = side;
            if (G_STATE == 1) G_STATE = step < 0 ? 2 : 3;
            if (G_STATE == 0) G_STATE = 1;
            G_MOVE = 1;
            G_DIR = step < 0 ? 1 : 2;
        }
        if (G_MOVE == 1) {
            if (G_SIDE == 1 && X015_FF10) {
                G_CUR0 += step;
                if (G_STATE == 1) x015_E980(X015_FF10, 0x0609FE70, 0x0609FEC0, X015_FF08, 4);
                x015_E980(X015_FF10, 0x0609FE70, 0x0609FEC0, X015_FF08, 1);
            }
            if (G_SIDE == 2 && X015_FF0C) {
                G_CUR1 += step;
                if (G_STATE == 1) x015_E980(X015_FF0C, 0x0609FEA0, 0x0609FEC0, X015_FF00, 5);
                x015_E980(X015_FF0C, 0x0609FEA0, 0x0609FEC0, X015_FF00, 3);
            }
            if ((((G_CUR0 <= G_TGT0 && G_SIDE == 1) || (G_CUR1 <= G_TGT1 && G_SIDE == 2)) && G_DIR == 1)
                || (G_CUR0 >= G_TGT0 && G_SIDE == 1 && G_DIR == 2) || (G_CUR1 >= G_TGT1 && G_SIDE == 2 && G_DIR == 2)) {
                if (G_SIDE == 1) {
                    s32 t = G_TGT0;
                    MEMS32(0x0609FC20) = t;
                    G_CUR0 = t;
                    if (t < 0) G_TGT0 = 0;
                    if (G_TGT0 > 99) G_TGT0 = 99;
                    if (G_TGT0 > MEMS32(0x0609FC28)) G_TGT0 = MEMS32(0x0609FC28);
                    G_CUR0 = t;
                }
                if (G_SIDE == 2) {
                    s32 t = G_TGT1;
                    MEMS32(0x0609FC34) = t;
                    G_CUR1 = t;
                    if (t < 0) G_TGT1 = 0;
                    if (G_TGT1 > 99) G_TGT1 = 99;
                    if (G_TGT1 > MEMS32(0x0609FC3C)) G_TGT1 = MEMS32(0x0609FC3C);
                    G_CUR1 = t;
                }
                G_MOVE = 0;
                G_SIDE = 0;
                G_DIR = 0;
                if ((u32)(G_STATE - 2) <= 1 || MEMS8(0x0609FF04) == 1) {
                    s1st_task_remove(X015_EXPORT2);
                    G_STATE = 0;
                    X015_FF05 = 1;
                }
            }
        }
        G_HOLD = 1;
    }
    if (G_TICK <= 15) G_TICK = G_TICK + 1;
    if (G_TICK > 15) G_HOLD = 0;
}

/* a side's window text: the window's text freed and the style reset, then for side 0 / 1 the name line (message
 * 0x137 with the unit's name at (4, -2); its width + 16 kept); with the side's flag 0x0609FC4C / 0x0609FC4D at 0
 * the level line (string 0x0609F3B4 at that width + 8, the level in 2 digits after it, 8 further for two-digit
 * levels); with the flag at 1 the unit's record is fetched first and unused (kept). Then the string 0x0609F3B8 at
 * width - 38 and the side's two values (0x0609FE90 / 0x0609FE92, side 1 0x0609FE9C / 0x0609FE9E) in 3 digits at
 * width - 72 and width - 37, or the string 0x0609F3BC at width - 64 / - 29 for a value above 599. Returns the last
 * text call's result. */
ORIG(0x0609F3C0) s32 x015_side_text(u32 w, s32 width, u32 unit, s32 side)
{
    s32 tw = 0, a = 0, b = 0;
    LVL_L_DECL;                                 /* outside the #if: the PC turns option blocks into if blocks */
    x003_export6(w);
    x003_export24();
    if (side == 0 || side == 1) {
        volatile u8 *flag = &MEM8(side == 0 ? 0x0609FC4C : 0x0609FC4D);
        u32 who = side == 0 ? 0x0609FF08 : 0x0609FF00;
        if (*flag == 1) {
            s3_unit_record(MEM32(who));
            x015_text_param(MEM32(who), 0);
            tw = x003_export29(0x137) + 16;
            x015_text_param(MEM32(who), 0);
            x003_export18(0x137, w, 4, -2);
        }
        if (*flag == 0) {
            x015_text_param(MEM32(who), 0);
            tw = x003_export29(0x137) + 16;
            x015_text_param(MEM32(who), 0);
            x003_export18(0x137, w, 4, -2);
        }
        a = MEMS16(side == 0 ? 0x0609FE90 : 0x0609FE9C);
        b = MEMS16(side == 0 ? 0x0609FE92 : 0x0609FE9E);
        if (HPD_ENEMY(s3_unit_record(unit))) a = b = 0x7FFF;      /* Hidden HP: an enemy's two numbers print as ??? */
        if (*flag == 0) {
            s32 x;
#if OPT_FIX_LEVEL_LABEL                         /* "LV" on the disc: an "L" built here (FIX_LEVEL_LABEL) */
            LVL_L_SET();
            x003_export16(LVL_L_STR, w, tw + 8, -2);
#else
            x003_export16(0x0609F3B4, w, tw + 8, -2);
#endif
            x = tw + (s3_unit_record(unit)[0x13] > 9 ? 20 : 12);
            x003_export19(s3_unit_record(unit)[0x13], 2, w, x, -2);
        }
    }
    x003_export17(0x0609F3B8, w, width - 38, 11);
    if (a > HPD_MAX) x003_export17(0x0609F3BC, w, width - 64, 11);
    else x003_export20(a, 3, w, width - 72, 11);
    if (b > HPD_MAX) return x003_export17(0x0609F3BC, w, width - 29, 11);
    return x003_export20(b, 3, w, width - 37, 11);
}

/* one side's HP for export 0: current and maximum (record +0x82, +0x10, each fetched with its own call) as words, the
 * shown HP clamped to 0..max, the hundreds (capped at 5; not written for negative HP) */
#define HP_SIDE(u, cur, max, shown, tier) do {                                  s32 t_;                                                                 cur = *(s16 *)(s3_unit_record(u) + 0x82);                               max = *(s16 *)(s3_unit_record(u) + 0x10);                               MEM16(shown) = cur;                                                     MEM16((shown) + 2) = max;                                               if ((s16)cur < 0) MEM16(shown) = 0;                                     if (MEMS16(shown) > (s16)max) MEM16(shown) = max;                       t_ = cur / 100;                                                         if (t_ >= 0) MEM8(tier) = HPD_TIER(cur, t_);                          } while (0)
/* then the value kept below 100 (0 below 0, the rest from 100 to 599, 99 above), the maximum clamped to 0..99 and
 * the value to the maximum */
#define HP_CLAMP(cur, max) do {                                                 s32 v_;                                                                 if (cur < 0) cur = 0;                                                   v_ = cur;                                                               if ((u32)(v_ - 100) <= HPD_CAP - 100) cur = v_ - v_ / 100 * 100;       if (cur > HPD_CAP) cur = 99;                                              if (max < 0) max = 0;                                                   if (max > 99) max = 99;                                                 if (cur > max) cur = max;                                           } while (0)

/* export 0: a combat scene's HUD state for its two units (-1 leaves that side as it is): the side's handle cleared,
 * the gauges' state reset, the units kept (0x0609FF08 / 0x0609FF00) with their enemy flags (0x0609FC4C / 0x0609FC4D),
 * each side's HP (HP_SIDE: 0x0609FC20 / 0x0609FC28, words 0x0609FE90 / 0x0609FE92, hundreds 0x0609FE98; side 1
 * 0x0609FC34 / 0x0609FC3C, 0x0609FE9C / 0x0609FE9E, 0x0609FE69), then both sides' values clamped (HP_CLAMP) and the
 * gauges' shown and target values set to them. 0. */
ORIG(0x0609D940) s32 x015_scene_start(s32 u0, s32 u1)
{
    HPD_CRAM();
    if (u0 != -1) X015_FF10 = 0;
    if (u1 != -1) X015_FF0C = 0;
    G_SIDE = 0;
    G_STATE = 0;
    G_MOVE = 0;
    G_DIR = 0;
    if (u0 != -1) X015_FF08 = u0;
    if (u1 != -1) X015_FF00 = u1;
    X015_FF05 = 0;
    if (u0 != -1) MEM8(0x0609FC4C) = x015_is_enemy_side(X015_FF08);
    if (u1 != -1) MEM8(0x0609FC4D) = x015_is_enemy_side(X015_FF00);
    if (u0 != -1) HP_SIDE(u0, MEMS32(0x0609FC20), MEMS32(0x0609FC28), 0x0609FE90, 0x0609FE98);
    if (u1 != -1) HP_SIDE(u1, MEMS32(0x0609FC34), MEMS32(0x0609FC3C), 0x0609FE9C, 0x0609FE69);
    HP_CLAMP(MEMS32(0x0609FC20), MEMS32(0x0609FC28));
    HP_CLAMP(MEMS32(0x0609FC34), MEMS32(0x0609FC3C));
    G_CUR0 = MEMS32(0x0609FC20);
    G_CUR1 = MEMS32(0x0609FC34);
    G_TGT0 = MEMS32(0x0609FC20);
    G_TGT1 = MEMS32(0x0609FC34);
    return 0;
}

/* one side's new HP for export 4: the target is the unit's HP (record +0x82) capped at the shown maximum; when it
 * differs from the shown HP, the shown HP takes it (0 below 0, at most the maximum) and for hundreds 0..5 the gauge
 * value and the side's record start at 99 when the hundreds fell (a full digit to run down), at 0 when they rose,
 * as they are when they stayed; above 599 everything is 99 */
#define HP_UPDATE(unit, tgt, shown, tier, cur, rec) do { s32 m_ = MEMS16((shown) + 2), t_, o_; tgt = *(s16 *)(s3_unit_record(unit) + 0x82); if (tgt > m_) tgt = m_; if (MEMS16(shown) != tgt) { o_ = HPD_WAS_OVER(shown); MEM16(shown) = tgt; if ((s16)tgt < 0) MEM16(shown) = 0; if (MEMS16(shown) > m_) MEM16(shown) = m_; t_ = tgt / 100; if (t_ >= 0 && t_ <= HPD_TMAX) { if (MEMS8(tier) > t_ || o_) { cur = 99; rec = 99; } else if (t_ && MEMS8(tier) <= t_ - 1) { cur = 0; rec = 0; } MEM8(tier) = t_; } else if (tgt > HPD_CAP) { cur = 99; tgt = 99; rec = 99; if (OPT_SHOW_HIGH_HP) MEM8(tier) = HPD_OVER_TIER; } } if (tgt > HPD_CAP) { cur = 99; tgt = 99; rec = 99; } } while (0)
/* then the target kept below 100 (0 below 0, the rest above 99) and at most the side's maximum */
#define HP_REST(tgt, max) do {                                                  s32 v_;                                                                 if (tgt < 0) tgt = 0;                                                   v_ = tgt;                                                               if (v_ > 99) tgt = v_ - v_ / 100 * 100;                                 if (tgt > max) tgt = max;                                           } while (0)

/* export 4: both sides' HP changed (after a hit or a heal): the gauges' state and wait cleared, each open side's
 * target and starting value (HP_UPDATE, HP_REST), 0x0609FF04 set when a target is one off its record (a last step
 * to show), both sides' text redrawn and the per-frame task (export 2) added; returns the task add's result */
ORIG(0x0609DF20) s32 x015_hp_update(void)
{
    G_STATE = 0;
    MEM8(0x0609FF04) = 0;
    G_TICK = 0;
    G_HOLD = 0;
    if (X015_FF10) HP_UPDATE(X015_FF08, G_TGT0, 0x0609FE90, 0x0609FE98, G_CUR0, MEMS32(0x0609FC20));
    if (X015_FF0C) HP_UPDATE(X015_FF00, G_TGT1, 0x0609FE9C, 0x0609FE69, G_CUR1, MEMS32(0x0609FC34));
    HP_REST(G_TGT0, MEMS32(0x0609FC28));
    HP_REST(G_TGT1, MEMS32(0x0609FC3C));
    if (MEMS32(0x0609FC20) - G_TGT0 == 1) MEM8(0x0609FF04) = 1;
    if (MEMS32(0x0609FC34) - G_TGT1 == 1) MEM8(0x0609FF04) = 1;
    if (G_TGT0 - MEMS32(0x0609FC20) == 1) MEM8(0x0609FF04) = 1;
    if (G_TGT1 - MEMS32(0x0609FC34) == 1) MEM8(0x0609FF04) = 1;
    if (X015_FF10) x015_side_text(X015_FF10, X015_FC50, X015_FF08, 0);
    if (X015_FF0C) x015_side_text(X015_FF0C, X015_FC54, X015_FF00, 1);
    return s1st_task_add(X015_EXPORT2, 0x100);
}

/* the HP gauge's picture, 10 rows into the buffer at *0x0609FC48 (0x400 bytes, cleared for modes 0 and 2), with
 * the colours at pix (the unpacked table at 0x0609FEC0): mode 0/1/4 side 0, 2/3/5 side 1 (other modes draw with the
 * sprite rows unset, as the original). The bar runs from 0 to the side's maximum + 5 (0x0609FC28 / 0x0609FC3C):
 * the part below the target (0x0609FDB4 / 0x0609FDB8) in the side's sprite colours (0x0609F0D0), the part between
 * target and shown value (0x0609FDAC / 0x0609FDB0) in the moving colours, then the frame. The HUD item p gets the
 * width (rounded up to 8 with 4 more), height 10 and its position. Modes 0 and 2 draw the whole bar and make the
 * item from the buffer (-1 if that fails); 1 and 3 redraw only the moving part (by 0x0609FDBC's direction and
 * 0x0609FDA8's state) and lay the item out again while a gauge moves; 4 and 5 draw the whole bar only. */
#define GBUF (*(u8 *volatile *)0x0609FC48)
#define PUT(v) (buf[i] = (v))
#if OPT_SHOW_HIGH_HP
#define PV(n) pv[n]
#else
#define PV(n) pix[s[n]]
#endif
/* the buffer pointer and the colours are read once (the original reads them at each store; nothing here changes
 * them); no bit tests: GCC would turn `y == 0 || y == 9` into a variable shift (a libgcc call on the SH-2) */
__attribute__((optimize("no-bit-tests")))
ORIG(0x0609E980) s32 x015_gauge_draw(u32 w, s32 *p, u8 *pix, u32 unit, s32 mode)
{
    s32 s[6];                                   /* the side's sprite rows: s[0..2], s[3..5] */
    s32 tgt = 0, cur = 0, max = 0, xs = 0, xstart = 0, skip = 0, pad, xend, xclr, x, y, i;
    u32 m4 = mode - 4;
    u8 *buf = GBUF, c4 = pix[4], c22 = pix[0x22], c23 = pix[0x23], c24 = pix[0x24];
#if OPT_SHOW_HIGH_HP
    u8 pv[6];                                   /* the six colours as pixels (the new bands' indices are not in the table: hp_display.h) */
#endif
    (void)unit;
    if (mode == 0 || mode == 2) for (i = 0; i <= 0x3FF; i++) buf[i] = 0;
    if ((u32)mode <= 5) {
        s32 side = mode == 2 || mode == 3 || mode == 5;
        tgt = (side ? G_TGT1 : G_TGT0) + 5;
        cur = (side ? G_CUR1 : G_CUR0) + 5;
        max = MEMS32(side ? 0x0609FC3C : 0x0609FC28) + 5;
        xs = max;
        x015_side_sprites(s, s + 3, side);
#if OPT_SHOW_HIGH_HP
        for (i = 0; i < 6; i++) pv[i] = HPD_PIX(pix, s[i]);
#endif
    }
    pad = (xs + 4) % 8;
    if (pad > 0) pad = 8 - pad;
    p[5] = pad + 4 + xs;
    p[6] = 10;
    p[3] = (pad + 4 + xs) / 2 + 20;
    p[4] = 18;
    if (mode == 1 || mode == 3) {
        if (G_DIR == 1) {
            xstart = G_STATE == 2 ? cur : tgt;
            xs = cur + 2;
            skip = max + pad - 2 - cur;
        }
        if (G_DIR == 2) {
            s32 st = G_STATE;
            if (st == 1) { skip = max + pad - tgt; xs = tgt; xstart = cur; }
            if (st == 3) { xstart = cur < 4 ? cur - 5 : cur - 4; skip = max + pad - cur; xs = cur; }
        }
        pad = 0;
    }
    xend = xs + pad + 4;
    xclr = pad + 4 + max;
    i = 0;
    for (y = 0; y <= 9; y++) {
        u32 ym4 = y - 4, ym3 = y - 3, ym2 = y - 2;
        i += xstart;
        for (x = xstart; x < xend; x++, i++) {
            /* below the target: the sprite colours (rows 3-8) */
            if ((((x < tgt) && (mode == 0 || mode == 2 || m4 < 2 || G_STATE == 1)) || (x < cur && G_STATE == 3))
                && ym3 < 6) {
                if (y == 3 || y == 6) PUT(PV(2));
                else if (ym4 < 2) PUT(PV(1));
                else if (y == 5) PUT(PV(0));
                if (x == 5 && ym3 < 4) PUT(PV(0));
                if (G_STATE != 3 && x == tgt - 1 && (y == 4 || y == 6)) PUT(PV(2));
            }
            /* between the target and the shown value: the moving colours */
            if ((tgt <= x && x < xs && G_DIR == 1) || (G_DIR == 2 && x < tgt && cur < x)
                || ((mode == 0 || mode == 2 || m4 < 2) && tgt <= x && x < xs)) {
                if ((G_STATE == 1 && x < cur && G_DIR == 1) || (G_STATE == 1 && x < tgt && G_DIR == 2)) {
                    if (y == 3 || y == 6) PUT(pix[0x11]);
                    else if (ym4 < 2) PUT(pix[0x12]);
                    else if (y == 5) PUT(pix[0]);
                } else if (!(((mode != 0 && mode != 2 && m4 > 1) && (x < cur || cur + 2 < x)) || G_STATE == 3)) {
                    if (y == 3 || y == 6) PUT(PV(5));
                    else if (ym4 < 2) PUT(PV(4));
                    if (x == tgt && x != 1) PUT(PV(4));
                    if (x == max - 2 && ym3 < 3) PUT(PV(5));
                    if (x == max - 1) PUT(c4);
                    if (tgt == 0 && x == 1 && (u32)(y - 5) <= 1) PUT(PV(3));
                }
            }
            /* the frame */
            if (x == 0 || x == max + 3) PUT(ym2 < 6 ? c4 : 0);
            if (x == 1 || x == max + 2) {
                if (y == 0 || y == 9) PUT(0);
                if (y == 1 || y == 8) PUT(c4);
                if (y == 2 || y == 7) PUT(c24);
                if (ym3 < 4) PUT(c23);
            }
            if (x == 2) {
                if (y == 0 || y == 9) PUT(c4);
                if (y == 1 || y == 8) PUT(c24);
                if (ym2 < 6) PUT(c22);
            }
            if (x == max + 1) {
                if (y == 0 || y == 9) PUT(c4);
                if (y == 1 || y == 8) PUT(c24);
                if (ym2 < 6) PUT(c23);
            }
            if (x == 3) {
                if (y == 0 || y == 9) PUT(c4);
                if (y == 1) PUT(c22);
                if (y == 2 || y == 9) PUT(c24);
                if (y == 8) PUT(c23);
                if (ym3 < 4) PUT(c4);
            }
            if (x == max) {
                if (y == 0 || y == 9) PUT(c4);
                if (y == 1 || y == 8) PUT(c23);
                if (ym2 < 6) PUT(c24);
            }
            if (x == 4) {
                if (y == 0 || y == 9) PUT(c4);
                if (y == 1) PUT(c22);
                if (ym2 < 5) PUT(c4);
                if (y == 7) PUT(c24);
                if (y == 8) PUT(c23);
            }
            if (4 < x && x < max) {
                if (y == 0 || y == 9) PUT(c4);
                if (y == 1) PUT(c22);
                if (y == 8) PUT(c23);
                if (y == 2) PUT(c4);
                if (y == 7) PUT(c24);
            }
            if (max + 3 < x && x < xclr) PUT(0);
            if (x == 3 && y == 9) PUT(c4);
        }
        i += skip;
    }
    if (mode == 0 || mode == 2) return x015_text_make(w, p, (u32)buf, 0) == -1 ? -1 : 0;
    if ((mode == 1 || mode == 3) && (u32)(G_SIDE - 1) <= 1) x015_text_place(p, (s32)buf);
    return 0;
}
#undef PUT

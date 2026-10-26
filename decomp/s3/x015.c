/* X015 (S3 V1.001, base 0x0609D800, 9,636 bytes + variables to 0x0609FF5C): combat-scene helpers. X014 (combat
 * scenes) calls exports 0, 1, 3, 4, 5, 6 and 10; 1ST calls export 2 every frame of a combat scene (docs/MODULES.md).
 * Functions not in this file are still the original machine code (tools/decomp/hybrid.py). */
#include "sf3.h"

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
 * returns its width; 0x060139F8 frees a handle; 0x06013C38 allocates one; 0x06012FF8 (template, buffer) */
#define s1st_text_layout   CALLF(0x06013A80, s32, (s32, s32, s32, s32, s32, s32))
#define s1st_text_free     CALLF(0x060139F8, void, (s32))
#define s1st_text_alloc    CALLF(0x06013C38, s32, (void))
#define s1st_text_template CALLF(0x06012FF8, void, (u32, u32, u32, u32))

/* X015's own functions not decompiled yet */
#define x015_F610 CALLF(0x0609F610, s32, (s32, s32 *, u32, s32))
#define x015_F8DC CALLF(0x0609F8DC, s32, (s32))

#define X015_TEXT_BUF 0x060B4400u           /* work buffer the HUD text is built in */

/* A HUD text item: [0] its sprite command (u16 +0x18 width / 8, u16 +0x1A x / 8 << 8 | y), [1] text handle,
 * [2] width, [3], [4], [5] x, [6] y. */
#define TI_CMD(p) ((u8 *)(p)[0])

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
        if (X015_FF10) x015_F8DC(0);
    } else if (side == 1) {
        if (X015_FF0C) x015_F8DC(1);
    }
    return 0;
}

/* a HUD text item set to 16 x 8 at (10, 18) from the template at 0x0609FC5C, built in the text buffer. The
 * original calls the template routine with r6/r7 untouched, so it gets this function's own third and fourth
 * arguments: passed on explicitly. */
ORIG(0x0609FB94) s32 x015_text_default(s32 a, s32 *p, u32 r6, u32 r7)
{
    p[5] = 16;
    p[6] = 8;
    p[3] = 10;
    p[4] = 18;
    s1st_text_template(0x0609FC5C, X015_TEXT_BUF, r6, r7);
    x015_F610(a, p, X015_TEXT_BUF, 0);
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

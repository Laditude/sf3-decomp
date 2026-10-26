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

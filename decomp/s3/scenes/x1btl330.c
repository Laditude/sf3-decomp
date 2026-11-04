/* X1BTL330.BIN: the scene's own code (S3 battle scene; tools/decomp/scenes.py) */
#include "scene.h"

#define B330_GS             ((u8 *)MEM32(0x0602A054))   /* the game state: +0x101 the front */
#define b330_unit_record    CALLF(0x0602A084, u8 *, (s32))
#define b330_unit_recalc    CALLF(0x0602A1B0, s32, (s32))

/* every monster (0x80-0xBB): +5 set to 0xFF; one on the field on the enemy side of this front loses its held item
 * (+0x4A, +0x4C) and gains 12 levels, its record recalculated. Returns 1 (the loop's last test) */
ORIG(0x0606210C) s32 monsters_boost(void)
{
    s32 k;
    u8 *rec;

    for (k = 0; k <= 59; k = (s16)(k + 1)) {
        rec = b330_unit_record(k + 0x80);
        rec[5] = 0xFF;
        if (rec[0x97] == 1 && rec[0x98] == B330_GS[0x101] && rec[0x99] == 1) {
            *(u16 *)(rec + 0x4A) = 0;
            *(u16 *)(rec + 0x4C) = 0;
            rec[0x13] += 12;
            b330_unit_recalc(k + 0x80);
        }
    }
    return 1;
}

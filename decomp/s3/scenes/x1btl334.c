/* X1BTL334.BIN: the scene's own code (S3 battle scene; tools/decomp/scenes.py) */
#include "scene.h"

#define b334_unit_record    CALLF(0x0602A084, u8 *, (s32))
#define b334_unit_recalc    CALLF(0x0602A1B0, s32, (s32))

/* every monster (0x80-0xBB): +5 set to 0xFF; one on the field loses its held item (+0x4A, +0x4C) and gains 20
 * levels, its record recalculated. Returns 1 (the loop's last test) */
ORIG(0x06060B10) s32 monsters_boost(void)
{
    s32 k;
    u8 *rec;

    for (k = 0; k <= 59; k = (s16)(k + 1)) {
        rec = b334_unit_record(k + 0x80);
        rec[5] = 0xFF;
        if (rec[0x99] == 1) {
            *(u16 *)(rec + 0x4A) = 0;
            *(u16 *)(rec + 0x4C) = 0;
            rec[0x13] += 20;
            b334_unit_recalc(k + 0x80);
        }
    }
    return 1;
}

/* header hook: unit's movement costs (16 terrain types, 0xFFFF impassable): unit 0x80 crosses terrain 7, units
 * 0x81-0x83 terrain 5, 0x84-0x8D terrain 9, every other unit terrains 2-9, each at cost 64 */
ORIG(0x06060C48) void terrain_costs(s32 unit, u16 *cost)
{
    s32 k;

    unit = (s16)unit;
    b334_unit_record(unit);
    for (k = 0; k <= 15; k++)
        cost[k] = 0xFFFF;
    if (unit == 0x80)
        cost[7] = 64;
    else if ((u32)(unit - 0x81) <= 1 || unit == 0x83)
        cost[5] = 64;
    else if ((u32)(unit - 0x84) <= 9)
        cost[9] = 64;
    else
        for (k = 2; k <= 9; k++)            /* the original runs 1-9 and skips 1 */
            cost[k] = 64;
}

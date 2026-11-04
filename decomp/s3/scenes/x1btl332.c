/* X1BTL332.BIN: the scene's own code (S3 battle scene; tools/decomp/scenes.py) */
#include "scene.h"

#define b332_unit_record    CALLF(0x0602A084, u8 *, (s32))

/* header hook: unit's movement costs (16 terrain types, 0xFFFF impassable): unit 0x80 crosses terrain 7, units
 * 0x81-0x82 terrain 5, 0x83-0x8C terrain 9, every other unit terrains 2-9, each at cost 64 */
ORIG(0x06060C48) void terrain_costs(s32 unit, u16 *cost)
{
    s32 k;

    unit = (s16)unit;
    b332_unit_record(unit);
    for (k = 0; k <= 15; k++)
        cost[k] = 0xFFFF;
    if (unit == 0x80)
        cost[7] = 64;
    else if ((u32)(unit - 0x81) <= 1)
        cost[5] = 64;
    else if ((u32)(unit - 0x83) <= 9)
        cost[9] = 64;
    else
        for (k = 2; k <= 9; k++)            /* the original runs 1-9 and skips 1 */
            cost[k] = 64;
}

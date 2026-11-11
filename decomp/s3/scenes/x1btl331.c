/* X1BTL331.BIN: the scene's own code (S3 battle scene; tools/decomp/scenes.py) */
#include "scene.h"

#define b331_flag_test      CALLF(0x0602A090, s32, (s32))
#define b331_unit_record    CALLF(0x0602A084, u8 *, (s32))
#define b331_unit_recalc    CALLF(0x0602A1B0, s32, (s32))
#define b331_rand_n         CALLF(FN1ST(0x060137BC), s32, (s32))
#define b331_follow_order   CALLF(0x06070264, s32, (s32, s32, s32, s16 *, s16 *))  /* X012 51: ai_follow_order */
#define b331_ring_units     CALLF(FN(0x06060E60), s32, (s32, s32, s32, s32, s32, s16 *, u8 *))  /* sc_ring_units */
#define b331_act_wait       CALLF(FN(0x06060E38), void, (s16 *, s16 *))                /* sc_act_wait */

#define FLAG_NO_SPECIAL     0x244

/* AI hook: unless flag 0x244 is set, unit 0x80 on a coin toss uses action 49 (level 1) on every unit 1-3 cells
 * away (act: {1, 49, 1, count, targets...}, no path) and answers 1; otherwise it follows its orders (1 when they
 * gave an action, else it waits and answers 0). Other units answer 0 */
ORIG(0x06060ACC) s32 ai_hook(s32 unit, s32 a1, s32 a2, s16 *act, s16 *path)
{
    s16 near[74];
    u8 *rec;
    s32 n, k;

    unit = (s16)unit;
    if (b331_flag_test(FLAG_NO_SPECIAL))
        return 0;
    if (unit != 0x80)
        return 0;
    rec = b331_unit_record(unit);
    if (b331_rand_n(2)) {
        n = (s16)b331_ring_units(unit, rec[0x7C], rec[0x7E], 3, 1, near, 0);
        act[0] = 1;
        act[2] = 1;
        act[1] = 49;
        for (k = 0; k < n; k = (s16)(k + 1))
            act[4 + k] = near[k];
        act[3] = n;
        path[0] = -1;
        path[1] = -1;
        return 1;
    }
    if ((s16)b331_follow_order(unit, a1, a2, act, path) == 1)
        return 1;
    b331_act_wait(act, path);
    return 0;
}

/* every monster (0x80-0xBB): +5 set to 0xFF; one on the field loses its held item (+0x4A, +0x4C) and gains 14
 * levels, its record recalculated. Returns 1 (the loop's last test) */
ORIG(0x06060C44) s32 monsters_boost(void)
{
    s32 k;
    u8 *rec;

    for (k = 0; k <= 59; k = (s16)(k + 1)) {
        rec = b331_unit_record(k + 0x80);
        rec[5] = 0xFF;
        if (rec[0x99] == 1) {
            *(u16 *)(rec + 0x4A) = 0;
            *(u16 *)(rec + 0x4C) = 0;
            rec[0x13] += 14;
            b331_unit_recalc(k + 0x80);
        }
    }
    return 1;
}

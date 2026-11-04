/* X1BTL302.BIN: the scene's own code (battle). Header hooks: monster 60 speaks (message 0x986); X012's per-unit AI
 * override: the leader 0x80 holds until hurt or until 0x81 and 0x82 are both down (then +5 marks it roused), 0x83 and
 * 0x84 hold while unhurt and 0x80 is not roused (once it is they switch to AI mode 0); the leader's mark cleared
 * after deployment; and around 0x81's move range, while flag 0x248 is set and 0x252 is not, the whole map blocked but
 * a 4 x 4 square at (27, 23). */
#include "scene.h"

#define SAY_MSG             MEM32(0x06023B04)                   /* the message base x022_say counts on from */
#define x012_set_ai_mode    CALLF(0x060701BC, s32, (s32, s32))     /* X012 export 37 (battle): a unit's AI mode */

/* a battle script's call: monster 60 says message 0x986; 0 */
ORIG(0x0605E2A4) s32 btl302_say_60(void)
{
    x002_cutscene_begin();
    SAY_MSG = 0x986;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 19, X012's per-unit AI override (unit, cost, attr, act, ctx): 1 when the unit holds (act: 99, 0, -1;
 * ctx: -1, -1) */
ORIG(0x06060F34) s32 btl302_ai_override(s32 unit, s32 cost, s32 attr, s16 *act, s16 *ctx)
{
    u8 *rec, *lead;

    unit = (s16)unit;
    if (unit == 0x80) {
        rec = (u8 *)x002_get_unit_record(0x80);
        if (MEMS16(rec + 16) != MEMS16(rec + 0x82)
            || (MEMS16(x002_get_unit_record(0x81) + 0x82) <= 0 && MEMS16(x002_get_unit_record(0x82) + 0x82) <= 0)) {
            rec[5] = 1;                         /* hurt, or its guards down: roused */
            return 0;
        }
    } else {
        if (unit < 0x80 || unit > 0x84 || unit < 0x83)
            return 0;
        if (MEM8(x002_get_unit_record(0x80) + 5) == 1)
            x012_set_ai_mode(unit, 0);
        rec = (u8 *)x002_get_unit_record(unit);
        lead = (u8 *)x002_get_unit_record(0x80);
        if (lead[5] == 1)
            return 0;
        if (MEMS16(rec + 16) != MEMS16(rec + 0x82))
            return 0;
    }
    act[0] = 99;
    act[3] = 0;
    act[4] = -1;
    ctx[0] = -1;
    ctx[1] = -1;
    return 1;
}

/* header slot 27 (after deployment): the leader's roused mark cleared; 1 */
ORIG(0x06061060) s32 btl302_deployed(void)
{
    MEM8(x002_get_unit_record(0x80) + 5) = 0;
    return 1;
}

/* header slot 35, around a move range (unit, attr, 1 before / 0 after; X012 ignores its result): for 0x81 while flag
 * 0x248 is set and 0x252 is not, before: the whole map blocked but the square (27, 23) 4 x 4; after: unblocked again */
ORIG(0x06061090) void btl302_move_hook(s32 unit, u16 *attr, s32 before)
{
    unit = (s16)unit;
    before = (s16)before;
    if (!x002_flag_test(0x248) || unit != 0x81 || x002_flag_test(0x252))
        return;
    if (before == 1) {
        sc_attr_rect_block(attr, 0, 0, 64, 64);
        sc_attr_rect_unblock(attr, 27, 23, 4, 4);
    } else {
        sc_attr_rect_unblock(attr, 0, 0, 64, 64);
    }
}

/* X1BTL322.BIN: battle scene (scene row 25) where unit 31 carries item 0x12A (record +44) only for the battle, the
 * boss (0x80) holds back until the second round, monsters 0x81-0x84 arrive one per round (or when down on the
 * field), and from flag 0x248 the boss keeps to four areas and the others stay out of them. */
#include "scene.h"

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x11F the round */
#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say (the fade block's +20) */
#define BOSS_AREAS          ((s16 *)0x06062F6C)     /* four rectangles {x, y, w, h} */
#define UNIT31_ITEM         MEM16(x002_get_unit_record(31) + 44)

/* the r0 the call leaves (the library's area functions are void) */
#define RECT_BLOCK          ((s32 (*)(u16 *, s32, s32, s32, s32))sc_attr_rect_block)
#define RECT_UNBLOCK        ((s32 (*)(u16 *, s32, s32, s32, s32))sc_attr_rect_unblock)

/* header slot 4: unit 31's item 0 again */
ORIG(0x0605E21C) s32 hdr_4(void)
{
    UNIT31_ITEM = 0;
    x002_unit_recalc(31);
    return 0;
}

/* header slot 8, a unit down: a defeated monster may ask to join; the boss down leaves the field */
ORIG(0x0605E24C) s32 hdr_unit_down(s32 unit)
{
    sc_join_ask(unit);
    if (MEMS16(x002_get_unit_record(0x80) + 0x82) <= 0 && ((u8 *)x002_get_unit_record(0x80))[0x99])
        ((u8 *)x002_get_unit_record(0x80))[0x99] = 0;
    return 0;
}

/* header slot 9: flag 0x11A, unit 31 holds item 0x12A */
ORIG(0x0605E29C) s32 hdr_9(void)
{
    x002_flag_set(0x11A);
    UNIT31_ITEM = 0x12A;
    x002_unit_recalc(31);
    return 0;
}

/* header slots 10 and 11: unit 31 holds item 0x12A */
ORIG(0x0605E2D0) s32 hdr_10(void)
{
    UNIT31_ITEM = 0x12A;
    x002_unit_recalc(31);
    return 0;
}

ORIG(0x0605E2F8) s32 hdr_11(void)
{
    UNIT31_ITEM = 0x12A;
    x002_unit_recalc(31);
    return 0;
}

/* header slot 14: message 0x9CE */
ORIG(0x0605E328) s32 hdr_14(void)
{
    x002_cutscene_begin();
    SAY_MSG = 0x9CE;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 19 (AI hook): the boss on orders 15 from the second round */
ORIG(0x06060E80) s32 hook_ai(s16 unit)
{
    if (unit == 0x80 && GS[0x11F])
        x012_unit_set_ai_mode(unit, 15);
    return 0;
}

/* header slot 22 (arrival): monster 0x80 + k (k 1-4) arrives after round k, or at once when down on the field */
ORIG(0x06060EB4) s32 hook_arrival(s16 unit)
{
    u32 k = unit - 0x81;

    if (k > 3)
        return 0;
    if (((u8 *)x002_get_unit_record(unit))[0x98] > 127)
        return GS[0x11F] > k + 1;
    return MEMS16(x002_get_unit_record(unit) + 0x82) <= 0;
}

/* header slot 35 (around a move range), from flag 0x248: the boss only inside its four areas, 0x81-0x84 only
 * outside them, the map unblocked again after; the answer is the r0 its last call leaves */
ORIG(0x06060FD8) s32 hook_move_range(s16 unit, u16 *attr, s16 phase)
{
    s32 r = x002_flag_test(0x248);
    s16 k;
    s16 *a;

    if (!r)
        return r;
    if (phase == 0)
        return RECT_UNBLOCK(attr, 0, 0, 64, 64);
    if (unit == 0x80) {
        sc_attr_rect_block(attr, 0, 0, 64, 64);
        for (k = 0; k <= 3; k++) {
            a = BOSS_AREAS + 4 * k;
            r = RECT_UNBLOCK(attr, a[0], a[1], a[2], a[3]);
        }
        return r;
    }
    if (unit < 0x80 || unit > 0x84)
        return r;
    sc_attr_rect_unblock(attr, 0, 0, 64, 64);
    for (k = 0; k <= 3; k++) {
        a = BOSS_AREAS + 4 * k;
        r = RECT_BLOCK(attr, a[0], a[1], a[2], a[3]);
    }
    return r;
}

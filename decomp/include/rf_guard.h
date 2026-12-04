/* rf_guard.h: OPT_RESTORED_FRIENDSHIPS, Guard (support type 13; decided 2 Dec 2026: "a chance to swap places with the target and defend in
 * the combat scene, at the Critical support's values"), included by decomp/s3/x007.c (the game) and by emu/restored_friends_test.py's wrapper
 * (which defines the same five macros over the state's own functions). The includer defines:
 *   RF_REC(id)            a unit's record (X002 export 11)
 *   RF_TARGET             the action's first target (ACTION word 4, an s16 lvalue)
 *   RF_RANDOM(n)          1ST's random 0 .. n-1 (0x060137BC)
 *   RF_PAIR(a, b, out)    X013 export 6 (0x06080048): a's friendship level with b; {type, value at that level} pairs of b's support types
 *   RF_OBJ(id)            a unit's map object (X007 0x0605B9F4), 0 for none
 * Always inline: a new function would need a slot of its own. */
#ifndef RF_GUARD_H
#define RF_GUARD_H

#include "sf3.h"

/* Before an attack's scene is set up: when a hostile unit (record side +0x97 not 0) attacks a party character (side 0) that has a living party
 * partner giving type 13 within its support reach (the cell distance X013's x013_in_reach uses: 1, 2 at friendship level 4; same battle
 * group +0x98, heights +0x7D within 64), the chance is that partner's value of the type at the pair's level (15 / 17 / 20 / 25 %), the best
 * level when there are several (a partner that is asleep +0x9E, paralysed +0xA2, charmed +0xA4, berserk +0xA8 or has frozen feet +0xA9 does not
 * count: the user's RF6, 2 Dec 2026); a roll under it swaps the two units' cells (+0x7C, +0x7D, +0x7E) and puts the partner as the action's
 * target, so X013's combat, the scene's models and its terrain are the partner's. Returns the partner, else -1 (no roll without a partner) */
static inline __attribute__((always_inline)) s32 rf_guard_pick(s32 sub, s32 t)
{
    u8 *rs = RF_REC(sub), *rt = RF_REC(t), *rj;
    s32 j, lv, best = 0, bj = -1, v = 0, w[4], dx, dz, dy, i, c;
    if ((u32)t > 59 || !rs || !rt || !rs[0x97] || rt[0x97]) return -1;
    for (j = 0; j <= 59; j++) {
        rj = RF_REC(j);
        if (j == t || !rj || rj[0x97] || *(s16 *)(rj + 0x82) <= 0 || rj[0x98] != rt[0x98]) continue;
        if (rj[0x9E] | rj[0xA2] | rj[0xA4] | rj[0xA8] | rj[0xA9]) continue;     /* RF6: asleep, paralysed, charmed, berserk, frozen feet: no guard */
        w[0] = w[2] = 0;
        lv = RF_PAIR(t, j, w);
        if (lv <= best || (w[0] != 13 && w[2] != 13)) continue;
        dx = rt[0x7C] - rj[0x7C];
        dz = rt[0x7E] - rj[0x7E];
        dy = rt[0x7D] - rj[0x7D];
        if (dx < 0) dx = -dx;
        if (dz < 0) dz = -dz;
        if (dx + dz > (lv == 4 ? 2 : 1) || (u32)(dy + 64) > 128) continue;      /* (|dy| > 64 as one unsigned compare) */
        best = lv;
        bj = j;
        v = w[0] == 13 ? w[1] : w[3];
    }
    if (bj < 0 || RF_RANDOM(100) >= v) return -1;
    rj = RF_REC(bj);
    for (i = 0x7C; i <= 0x7E; i++) {
        c = rt[i];
        rt[i] = rj[i];
        rj[i] = c;
    }
    RF_TARGET = bj;
    return bj;
}

/* the two units' objects (X005's: +12 x, +16 height, +20 z) exchanged, no move left pending (+60, +68 as the instant move leaves them);
 * after the scene's fade has darkened the screen */
static inline __attribute__((always_inline)) void rf_guard_sprites(s32 a, s32 b)
{
    u8 *oa = RF_OBJ(a), *ob = RF_OBJ(b);
    s32 i, c;
    if (!oa || !ob) return;
    for (i = 12; i <= 20; i += 4) {
        c = *(s32 *)(oa + i);
        *(s32 *)(oa + i) = *(s32 *)(ob + i);
        *(s32 *)(ob + i) = c;
    }
    *(u32 *)(oa + 60) = *(u32 *)(oa + 68) = *(u32 *)(ob + 60) = *(u32 *)(ob + 68) = 0x80000000;
}

#endif

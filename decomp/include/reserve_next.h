/* OPT_RESERVES_ALWAYS: the deployment limit of the next battle the story's flags lead to (the user, round 41, R2 a): in bank b's opening run
 * of battles below 12 (reserve_limits.h, tools/decomp/gen_reserve_limits.py; the PD and other banks have none), the first whose won flag
 * (0x380 + id) is clear; 12 when every one is won, or when the controlled force (game state +0x102) is not the scenario's own
 * group. X002's x002_force_fit_export on the PC; on the Saturn X039's x039_reserve_next, called by address (12 Dec 2026: X002 had no
 * room for it beside the merged mods). The run is picked by compares (no switch tables: .rodata the hybrid linker refuses) */
#ifndef RESERVE_NEXT_H
#define RESERVE_NEXT_H
#include "reserve_limits.h"

#define RL_AT_NEXT          0x060C5108      /* X039's x039_reserve_next (tools/decomp/x039_map.json holds it) */
#ifdef RL_DEFINE_NEXT
#define RL_ATTR             optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests")
static inline __attribute__((always_inline, RL_ATTR)) s32 reserve_next(u32 bank)
{
    u32 first, grp, n, w, w1, i;
    u8 *gs = (u8 *)MEM32(0x0602A054);
    if (bank == 0) first = RL_FIRST_0, grp = RL_GROUP_0, n = RL_N_0, w = RL_W0_0, w1 = RL_W1_0;
    else if (bank == 1) first = RL_FIRST_1, grp = RL_GROUP_1, n = RL_N_1, w = RL_W0_1, w1 = RL_W1_1;
    else if (bank == 2) first = RL_FIRST_2, grp = RL_GROUP_2, n = RL_N_2, w = RL_W0_2, w1 = RL_W1_2;
    else return 12;
    if (gs[0x102] != grp) return 12;
    for (i = 0; i < n; i++) {
        u32 f = 0x380 + first + i, b = MEM8(0x06030FA0 + (f >> 3)), k;
        if (i == 8) w = w1;
        for (k = f & 7; k; k--) b >>= 1;                    /* (a shift by a variable is a library call X039 does not link) */
        if (!(b & 1)) return w & 15;
        w >>= 4;
    }
    return 12;
}
#endif

#endif

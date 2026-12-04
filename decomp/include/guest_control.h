/* Control Tweaks (options.h OPT_CONTROL_*, OPT_GUEST_CHAR_*): which units the build gives to the player, shared by X007 (the
 * turn) and X013 (x013_ko, the drop of a monster the unit defeats; r85 CT1). Moved out of x007.c with its text unchanged. */
#ifndef GUEST_CONTROL_H
#define GUEST_CONTROL_H
#include "registry_monsters.h"      /* MON_LEGACY */
#define GC_GS ((u8 *)MEM32(0x0602A054))

/* (26 Nov 2026, the user, round 37) OPT_CONTROL_DOMARIC, _GUARDS, _ROGAN, _MELINDA, (3 Dec, round 84) _DONHORT, _KAHN and OPT_GUEST_CHAR_* (options.h): 1 when
 * unit u (record q) is a guest the build gives to the player. Monster units by side (+0x97) and legacy monster id (+0x78,
 * MON_LEGACY): S2's side-6 allies in an S2 battle (Domaric 0x59 / 0x73, Rogan 0xB2 / 0xB9, the Royal Guards 0x0B / 0x83),
 * S3's Melinda (0x76, side 0) anywhere but an S1 or S2 battle; a character a mod adds for one of them, by its id */
#define GUEST_CONTROL_ANY (OPT(CONTROL_DOMARIC) || OPT(CONTROL_GUARDS) || OPT(CONTROL_ROGAN) || OPT(CONTROL_MELINDA) \
                           || OPT(CONTROL_DONHORT) || OPT(CONTROL_KAHN) \
                           || OPT(GUEST_CHAR_DOMARIC) || OPT(GUEST_CHAR_ROGAN) || OPT(GUEST_CHAR_MELINDA) \
                           || OPT(GUEST_CHAR_DONHORT) || OPT(GUEST_CHAR_KAHN))
static inline __attribute__((always_inline)) s32 x007_guest_control(s32 u, const u8 *q)
{
    s32 m;
    if (u < 0x80)
        /* (3 Dec 2026, round 84 DK1) the characters that are guests, on side 0: Donhort (32) in S2's battles, Kahn (10) in S1's
         * battle 11 (game state +0x18, s16, the bank's own battle id) */
        return (OPT(CONTROL_DONHORT) && u == 32 && !q[0x97] && BANK_BATTLE_S2)
               || (OPT(CONTROL_KAHN) && u == 10 && !q[0x97] && BANK_BATTLE_S1 && *(s16 *)(GC_GS + 24) == 11)
               || (OPT(GUEST_CHAR_DOMARIC) && u == OPT(GUEST_CHAR_DOMARIC) - 1) || (OPT(GUEST_CHAR_ROGAN) && u == OPT(GUEST_CHAR_ROGAN) - 1)
               || (OPT(GUEST_CHAR_MELINDA) && u == OPT(GUEST_CHAR_MELINDA) - 1)
               || (OPT(GUEST_CHAR_DONHORT) && u == OPT(GUEST_CHAR_DONHORT) - 1) || (OPT(GUEST_CHAR_KAHN) && u == OPT(GUEST_CHAR_KAHN) - 1);
    m = MON_LEGACY(q);
    if ((OPT(CONTROL_DOMARIC) || OPT(CONTROL_GUARDS) || OPT(CONTROL_ROGAN)) && q[0x97] == 6 && BANK_BATTLE_S2)
        return (OPT(CONTROL_DOMARIC) && (m == 0x59 || m == 0x73)) || (OPT(CONTROL_ROGAN) && (m == 0xB2 || m == 0xB9))
               || (OPT(CONTROL_GUARDS) && (m == 0x0B || m == 0x83));
    return OPT(CONTROL_MELINDA) && !q[0x97] && m == 0x76 && !BANK_BATTLE_S1S2;
}
#endif

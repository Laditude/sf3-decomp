/* The Synchronology's waterfall retry (27 Nov 2026, sync5; docs/SYNC_BATTLES.md "Phase 3", "The waterfall's retry"). The user,
 * round 45, "A resumed waterfall battle that is lost": "b)", "The whole waterfall again from the first cut (both battles
 * and their switches)". The losing battle's defeat hook (X007 runs slot 10 at a result 2: S1 X1BTL115's for battle B15, S2
 * X1BTL210's for B10) calls sync_fall_retry when its battle had come back from its record (a switch of the group done that
 * only a continuation follows), and the waterfall then plays again from its first cut, as the first time:
 * - the group's switches (sync_cuts.h SYNC_FALL_FIRST..LAST, from the table) not done: switch FIRST is the next again (S1's
 *   move into battle B15, W1, in the owner's order of 22 Dec 2026), and the ends' bits (SYNC_FALL_END1, END2);
 * - both records and the arming byte cleared (split.h): every battle of the group starts fresh, with its intro;
 * - S2's resume point back at the group's first entry into S2 (102.1, part A; it is there already unless B10 was won);
 * - the cut mark set to the first cut's (SYNC_FALL_FIRST + 1): S2's scene 102 (X1EV210's dispatcher) clears part A-C's
 *   flags (0x854-0x856) and B10's won flag when S2 comes back there (S2's flags are in its slot while S1 plays);
 * - the waiting force (the other scenario's, cut without healing: split.h's flag 0x10B) healed as a battle's end heals it
 *   (X002 export 65: the living to their maxima); the losing force has X007's own loss handling.
 * (28 Nov 2026, sync6; the user, round 48 WF4 "B)": "No: keep battle 10 won and retry only battle 15's parts") B15 lost in
 * its third part, after battle B10 was won (switch SYNC_FALL_WON done; only S1's hook, other 2, can see it): the switches
 * stay done, so no cut is armed and B15 is fought again whole (its intro, ambush and bridge scenes shown); S2's resume
 * point (103.1) and the mark stay, so S2 comes back at scene 103 after scene 97's cut (switch 28) and plays part D; only
 * the records and the arming byte are cleared and the waiting force healed (round 48 WF5 "A)").
 * B15 lost: S1 takes its own way back to the battle (its defeat exit, Vagabond). B10 lost: the retry switch (the table's
 * `retry`, done bit SYNC_FALL_RETRY: B10's defeat exit 16 -> 93 into S1, S2 held at 102.1) is armed here (its bit cleared,
 * its arming bit SYNC_FALL_ARM set: no switch sets it), so S1 comes back to battle B15 at once.
 * 0 (no code) in every build without BANK_SYNC */
#ifndef SYNC_FALL_H
#define SYNC_FALL_H
#include "banks.h"
#include "split.h"

#if BANK_SYNC && OPT_SCENARIO_BANKS && !defined(BANKS_SELF)
#define BANK_DONE_CLR(k)    (BANK_DONE_BYTE(k) &= ~(1 << ((k) & 7)))
#define BANK_DONE_SET(k)    (BANK_DONE_BYTE(k) |= 1 << ((k) & 7))
/* switch k done, in the Synchronology's mode */
#define bank_done(k)        ((k) < BANK_TRANSITIONS && BANK_CAMP8(2) == BANK_MODE_CUT && BANK_DONE_BIT(k))
#define BANK_RESUME16(b, i) (*(volatile u16 *)(BANKSYM_bank_campaign + __builtin_offsetof(BankCampaign, resume) + 4 * (b) + 2 * (i)))
/* the group's bits in done byte i (constants: the SH-2 has no shift by a register, a variable shift is a libgcc call) */
#define SYNC_FALL_LO(i)     (SYNC_FALL_FIRST > 8 * (i) ? SYNC_FALL_FIRST - 8 * (i) : 0)
#define SYNC_FALL_HI(i)     (SYNC_FALL_LAST < 8 * (i) + 7 ? SYNC_FALL_LAST - 8 * (i) : 7)
#define SYNC_FALL_MASK(i)   ((0xFF << SYNC_FALL_LO(i)) & (0xFF >> (7 - SYNC_FALL_HI(i))) & 0xFF)
#define SYNC_FALL_CLR(n)    do { if ((SYNC_FALL_FIRST >> 3) + (n) <= (SYNC_FALL_LAST >> 3)) \
                                 BANK_CAMP8(__builtin_offsetof(BankCampaign, done) + (SYNC_FALL_FIRST >> 3) + (n)) &= \
                                     ~SYNC_FALL_MASK((SYNC_FALL_FIRST >> 3) + (n)); } while (0)
_Static_assert((SYNC_FALL_LAST >> 3) - (SYNC_FALL_FIRST >> 3) <= 2, "the waterfall's group spans more than 3 done bytes");

static inline __attribute__((always_inline)) void sync_fall_retry(u32 other)
{
    u8 *g = (u8 *)MEM32(0x0602A054), f;
    if (!(other == 2 && BANK_DONE_BIT(SYNC_FALL_WON))) {
        SYNC_FALL_CLR(0);
        SYNC_FALL_CLR(1);
        SYNC_FALL_CLR(2);
        BANK_CUT_MARK = SYNC_FALL_FIRST + 1;
        BANK_RESUME16(BANK_S2, 0) = SYNC_FALL_S2_SCENE + 1;
        BANK_RESUME16(BANK_S2, 1) = SYNC_FALL_S2_ENTRY;
#ifdef SYNC_FALL_END1
        BANK_DONE_CLR(SYNC_FALL_END1);              /* (22 Dec 2026, wfp1) the ends' bits too (out of the chain) */
        BANK_DONE_CLR(SYNC_FALL_END2);
#endif
    }
    SPLIT_REC[0] = 0;
    SPLIT_TMP[0] = 0;
    SPLIT_ARM = 0;
    f = g[0x102];                                   /* the waiting force's members (X002 export 20 mode 0: the controlled */
    g[0x102] = other;                               /* force's) healed by export 65, then the controlled force back */
    ((s32 (*)(s32))0x0602A30C)(-1);
    g[0x102] = f;
}
/* B10's loss: the retry switch armed (its own bit cleared, the bit its `after` names set) */
#define sync_fall_arm()     (BANK_DONE_CLR(SYNC_FALL_RETRY), BANK_DONE_SET(SYNC_FALL_ARM))
#else
#define bank_done(k)        0
#define sync_fall_retry(o)  ((void)0)
#define sync_fall_arm()     ((void)0)
#endif

#endif

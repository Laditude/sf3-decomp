/* (History: sections up to 28 Nov 2026 describe the retry of the old order; the restart of 22 Dec 2026, wfp3, below replaces
 * it: no done bit is cleared, the restart copy and B10's start.) The Synchronology's waterfall retry (27 Nov 2026, sync5; docs/SYNC_BATTLES.md "Phase 3", "The waterfall's retry"). The user,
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
/* (22 Dec 2026, wfp3: the owner's new order, WO3 "B)": "a leader falls while both battles are on -> both battles start again
 * from the start of the alternation, both forces healed"; WO4r "A)", WO6 "A)", WO9 "A)"; docs/SYNC_BATTLES.md "The waterfall's
 * restart, Egress and old saves") The fallen battle's defeat hook (X007 runs slot 10 at a result 2) calls sync_fall_retry while both battles are
 * on (switch W4 done, SYNC_FALL_BOTH; no end yet, SYNC_FALL_END1). No done bit changes: the alternation goes on after it.
 * - the home takes the restart copy (split.h SPLIT_RST: Synbios's battle B15 as it stood right after the ambush's tail,
 *   taken by sync_rst_take at its resume after W4; since 22 Dec 2026, wfw1, the owner's WX3 "A)", kept in every save with
 *   the record, save_unified.h su_cont, so a save made while both battles are on restarts the same way after a Continue);
 *   none (a file made before that, or a carry-over): the home cleared, so B15 starts from its beginning (its pre-battle
 *   scene as the game has it after a defeat, the ambush whole: no cut, the bits are done), and the alternation goes on
 *   from its first round's end;
 * - the second place and the arming byte cleared (Medion's battle's record dropped: B10 starts from its beginning);
 * - S2's resume point 16.0 (battle B10's start, the retry's hold);
 * - the restart's mark, the retry's own (SYNC_FALL_RETRY + 1): B15's slot 16 takes it at the battle's next set-up (from
 *   the copy, or fresh) and calls sync_restart_forces.
 * The fallen side keeps the game's own defeat (the owner's WX4 "A)": EXP, levels and items stay, the fallen leader's force
 * loses half its gold, both forces healed): X007's "has fallen", the keys at 1 HP, half the gold (game state +12: the live
 * gold, the fallen force's own; the other force's is in its store), the living healed, the defeat exit. Synbios's: Vagabond (98.6), then S1's own way back to the bridge, where B15
 * comes back from the copy. Medion's: the retry switch (its bit cleared and its arming bit set here, sync_fall_arm), so
 * the exit 16 -> 93 goes to S1 at its resume point (20.1: B15 from the copy) and S2 is held at 16.0.
 * (28 Nov 2026, sync6; the user, round 48 WF4 "B)") B15 lost after battle B10 was won (E1's bit, SYNC_FALL_WON: one battle
 * left, so not "both on"; only S1's hook, other 2, can see it): B15 is fought again whole, the records cleared.
 * The scenes inside the battles play again when their triggers are reached (WO4r A): B15's bridge scene by the copy's flags
 * (0x281 / 0x282 as they were after the ambush); B10's parts B and C by its fresh start (flags 0x200-0x2FF cleared by X002;
 * 0x855 / 0x856 by X1BTL210's slot 18 in the Synchronology) */
static inline __attribute__((always_inline)) void sync_fall_retry(u32 other)
{
    s32 i;
    (void)other;
    SPLIT_TMP[0] = 0;
    SPLIT_ARM = 0;
    if (BANK_DONE_BIT(SYNC_FALL_WON)) {
        SPLIT_REC[0] = 0;
        return;
    }
    SPLIT_REC[0] = 0;
    if (SPLIT_RST[0] == SPLIT_VERSION && SPLIT_RST[4] == SYNC_ALT_S1_BATTLE)
        for (i = ((SPLIT_RST[2] << 8) | SPLIT_RST[3]) - 1; i >= 0; i--) SPLIT_REC[i] = SPLIT_RST[i];
    BANK_RESUME16(BANK_S2, 0) = SYNC_FALL_S2_SCENE + 1;
    BANK_RESUME16(BANK_S2, 1) = SYNC_FALL_S2_ENTRY;
    BANK_CUT_MARK = SYNC_FALL_RETRY + 1;
}
/* B10's loss: the retry switch armed (its own bit cleared, the bit its `after` names set) */
#define sync_fall_arm()     (BANK_DONE_CLR(SYNC_FALL_RETRY), BANK_DONE_SET(SYNC_FALL_ARM))

/* (wfp3) the restart's forces: the ONE place of what the forces keep and get at a restart. (22 Dec 2026, wfw1: the owner's
 * WX4 "A)", checked: "Each force keeps what it gained in the alternation (EXP, levels, items, gold). Only the battles start
 * again, with everyone healed", by the game's own defeat rule) Nothing here takes EXP, levels, items or gold: the record and
 * the restart copy hold none of them (splitbtl.c: a unit's place, facing, HP, MP and statuses), and the fallen force's half
 * of its gold is X007's own defeat (x007.c `done:`, the live gold only). Both forces (1 Synbios's, 2 Medion's) healed as the
 * game's defeat and a battle's end heal the controlled one: X002 export 65 (the living to their maxima, statuses cleared:
 * X002 export 20 mode 0's members of force GS +0x102). A member down when the copy was taken (before the alternation began)
 * stays down in B15, as the battle had it then; B10 starts fresh, its fallen members as after any lost or won battle */
static inline __attribute__((always_inline)) void sync_restart_forces(void)
{
    u8 *g = (u8 *)MEM32(0x0602A054), f = g[0x102];
    g[0x102] = 1;
    ((s32 (*)(s32))0x0602A30C)(-1);
    g[0x102] = 2;
    ((s32 (*)(s32))0x0602A30C)(-1);
    g[0x102] = f;
}

/* (wfp3) the restart copy taken (X1BTL115 slot 6 at B15's resume after W4, the ambush's tail played): X039's capture as at a
 * cut (x039_split_cut, armed for it: the record into the home, free since B15's record was applied, or the second place)
 * copied to SPLIT_RST, and the place it went to cleared again (no battle waits there) */
static inline __attribute__((always_inline)) void sync_rst_take(void)
{
    u8 *r = SPLIT_REC[0] == SPLIT_VERSION ? SPLIT_TMP : SPLIT_REC;
    s32 i;
    split_arm();
    x039_split_cut();
    if (r[0] != SPLIT_VERSION) return;
    for (i = ((r[2] << 8) | r[3]) - 1; i >= 0; i--) SPLIT_RST[i] = r[i];
    r[0] = 0;
}

/* (wfp3: WO9 "A)": "saves made inside the old waterfall load and play on") the old saves' rule, at the battle's set-up after a
 * load (slot 16, X007's map set-up; each test fails once it has run). The old orders' done bits 23-26 named other switches
 * (R8: 24 Synbios's cut at "flanked", 25 part C's cut, 26 the bridge's cut, 27 B10 won); R7 had none of them. In battle B15
 * (X1BTL115):
 * - switch 23 done, W1 not, the ambush not played (`ambushed`: its flag 0x280 clear; R7, or R8 before its switch 24: inside
 *   B15 before the ambush): W1 and W2 counted as played (the first half of Medion's pre-battle scene), and SYNC_OLD_PARTA,
 *   so Medion's whole scene (Edmund hidden, Zero's line out) shows after the ambush's cut W3 (an R7 save made after the
 *   ambush is left as phase 1 built it: B15 alone to its end, no cut);
 * - W1 and W2 done, W3 not, the home holding battle B10's record (R8 after its switch 25: B15 resumed, its ambush and tail
 *   played; B10 cut at part C's trigger): W3 and W4 counted (both battles on), S2's resume point 16.0 (B10 comes back from
 *   its record at B15's round end), the mark cleared (R8's part C cut-in: none in this order);
 * - W4 done, no end, S2's resume point 103.1 (R8 after its switch 27, B10 won: R8's switch 27 is this order's E1): E1's bit */
static inline __attribute__((always_inline)) void sync_old_s1(u32 ambushed)
{
    if (!bank_sync_on() || !BANK_DONE_BIT(SYNC_FALL_FIRST - 1)) return;
    if (!BANK_DONE_BIT(SYNC_FALL_FIRST)) {
        if (ambushed) return;
        BANK_DONE_SET(SYNC_FALL_FIRST);
        BANK_DONE_SET(SYNC_CUT_S2_PARTA);
        BANK_DONE_SET(SYNC_OLD_PARTA);
    } else if (BANK_DONE_BIT(SYNC_CUT_S2_PARTA) && !BANK_DONE_BIT(SYNC_CUT_S1_EDMUND)) {
        if (SPLIT_REC[0] == SPLIT_VERSION && SPLIT_REC[4] == SYNC_ALT_S2_BATTLE) {
            BANK_DONE_SET(SYNC_CUT_S1_EDMUND);
            BANK_DONE_SET(SYNC_FALL_BOTH);
            BANK_RESUME16(BANK_S2, 0) = SYNC_FALL_S2_SCENE + 1;
            BANK_RESUME16(BANK_S2, 1) = SYNC_FALL_S2_ENTRY;
            BANK_CUT_MARK = 0;
        }
    } else if (BANK_DONE_BIT(SYNC_FALL_BOTH) && !BANK_DONE_BIT(SYNC_FALL_END1) && BANK_RESUME16(BANK_S2, 0) == SYNC_FALL_E1_SCENE + 1)
        BANK_DONE_SET(SYNC_FALL_END1);
}
/* in battle B10 (X1BTL210): W1 done, W2 not (R8 after its switch 24: Synbios's battle cut at "flanked", where this order's W3
 * cuts it, its record in the home): W2-W4 counted (both battles on) and the ambush's tail due at B15's resume (the mark of
 * W3's cut: slot 16 hides Edmund's men, slot 6 plays the tail and takes the restart copy); W1-W3 done, W4 not (R8 after its
 * switch 26: B15 cut after the bridge scene, its record in the home): W4 counted, the mark cleared */
static inline __attribute__((always_inline)) void sync_old_s2(void)
{
    if (!bank_sync_on() || !BANK_DONE_BIT(SYNC_FALL_FIRST) || BANK_DONE_BIT(SYNC_FALL_BOTH)) return;
    if (!BANK_DONE_BIT(SYNC_CUT_S2_PARTA)) {
        BANK_DONE_SET(SYNC_CUT_S2_PARTA);
        BANK_DONE_SET(SYNC_CUT_S1_EDMUND);
        BANK_CUT_MARK = SPLIT_REC[0] == SPLIT_VERSION && SPLIT_REC[4] == SYNC_ALT_S1_BATTLE ? SYNC_CUT_S1_EDMUND + 1 : 0;
    } else if (BANK_DONE_BIT(SYNC_CUT_S1_EDMUND))
        BANK_CUT_MARK = 0;
    else
        return;
    BANK_DONE_SET(SYNC_FALL_BOTH);
}
#else
#define bank_done(k)        0
#define sync_fall_retry(o)  ((void)0)
#define sync_fall_arm()     ((void)0)
#define sync_restart_forces() ((void)0)
#define sync_rst_take()     ((void)0)
#define sync_old_s1(a)      ((void)0)
#define sync_old_s2()       ((void)0)
#endif

#endif

/* The Skill Tree's state (OPT_SKILL_TREE; Skill Tree phase 2, st2, 6 Dec 2026; skill tree spec v2 sections 5 and 9.2 / 10,
 * Work/runs/agents/2026-12-04_skill_tree_spec_v2.md; the owner's rounds 85-93, docs/DECISIONS.md): what each character has
 * bought and the points they have left, kept in the 4 MB RAM cartridge's SKILL_STATE range (cart_map.h) and saved as block 4 of
 * the unified save (save_unified.h su_skill).
 *
 *   +0      u32 SK_HEAD_WORD   'S' 'K', version 1, 60 characters (a cartridge that was never written, or another game's, reads
 *                              otherwise: the state is cleared before it is used)
 *   +4      60 x 9 bytes       character c at +4 + 9 c:
 *             +0..+6           the first 14 steps, a nibble each (slot 2 k = high nibble of byte k, slot 2 k + 1 = low nibble):
 *                              a levelled step's level 0-4, a choice step's picked options (bit n = option n + 1); the slots are
 *                              data/skills/steps.csv's (0-2 Friendship, 3-5 Magic, 6-8 Physical, 9-11 Personal / Class, 12-14
 *                              tree 5 = columns I, J, K)
 *             +7               high nibble: slot 14; low nibble: bit 0 SK_STARTED (the character's points have been set: from
 *                              the first level gained, a load or a join; clear = never, so the points follow level and class)
 *             +8               the points left, 0-255 (one pool: any open step, any time; SK1, SK2)
 *   +544    (the HQ abilities' once-per-battle flags, phase 6: not here yet)
 * The block in the save is the 540 bytes from +4 (the head is the build's). Points spent are not stored: a later phase works
 * them out from the nibbles and the cost rows.
 *
 * Points (ST4, SK3): 1 for each level a character gains through EXP (sk_gained, from x031_exp_check / x033_exp_check). A
 * character whose points have not been set (joined above level 1, a game saved before the skill tree, a character who has not
 * levelled yet in this game) gets level - 1 in the current class, +9 once promoted and +19 after the second promotion
 * (the owner's figures), at the first of: a load (su_skill op 2 for the force), a join (x033_set_level), a level gained, and
 * later the SKILL tab; after that +1 a level. The level-ups X033 runs to build a joining character (set_level) and a promotion's
 * level-1 step (set_class) give no points of their own: their level is what the rule above counts. SKILL_JOIN_RANDOM (options.h)
 * is the setting the points are spent at random with: not before the tab (phase 4).
 *
 * All accesses go through the cartridge's cache-through mirror (the SH-2's cache is not coherent with the CD's copy or DMA; the
 * state is plain data, written by the CPU only). No cartridge (CART_PRESENT() false): nothing is read or written; the builder
 * offers the Skill Tree with the cartridge target only. NOT VERIFIED ON REAL HARDWARE. */
#ifndef SKILL_STATE_H
#define SKILL_STATE_H

#include "cart_map.h"
#if defined(__has_include) && __has_include("skill_tree_gen.h")
#include "skill_tree_gen.h"                             /* the build's own (tools/builder/skill_tree.py, recipes.with_skill_tree) */
#else
#include "skill_tree.h"                                 /* the committed one: steps.csv's kinds, the cost rows */
#endif

#define SK_CHARS        60
#define SK_REC          9                               /* a character's bytes */
#define SK_HEAD         4
#define SK_DATA         (SK_CHARS * SK_REC)             /* 540: the save block's data */
#define SK_BYTES        (SK_HEAD + SK_DATA)             /* 544: the resident state */
#define SK_VERSION      1
#define SK_HEAD_WORD    ((0x53u << 24) | (0x4Bu << 16) | (SK_VERSION << 8) | SK_CHARS)
#define SK_STARTED      1                               /* byte 7's low nibble: the points are set */
#define SK_P1_POINTS    9                               /* the points of the first promotion's tier (SK3) */
#define SK_P2_POINTS    19                              /* ... and of the second, level 1 of it included */
#if OPT_SKILL_JOIN_RANDOM                                /* the join setting (SK3): read by the SKILL tab's first purchase (phase 4); */
#define SK_JOIN_RANDOM  1                               /* phase 2 keeps the points unspent either way */
#else
#define SK_JOIN_RANDOM  0
#endif

_Static_assert(SK_BYTES + 60 <= CART_SKILL_STATE_BYTES, "skill state: past the cartridge map's range");
/* the owner's cost rows (ST6, round 88): a whole levelled step costs 6, 8 and 11 points by tier; the 15 steps are the 5 trees' 3 */
_Static_assert(SKT_STEPS == 15 && SKT_COST(0, 1) + SKT_COST(0, 2) + SKT_COST(0, 3) + SKT_COST(0, 4) == 6 &&
               SKT_COST(1, 1) + SKT_COST(1, 2) + SKT_COST(1, 3) + SKT_COST(1, 4) == 8 &&
               SKT_COST(2, 1) + SKT_COST(2, 2) + SKT_COST(2, 3) + SKT_COST(2, 4) == 11, "skill tree: the cost rows");
_Static_assert(SK_BYTES == 544 && SK_REC == 9 && SK_DATA == 540, "skill state: spec v2 9.2's sizes");

#define SK_ADDR         CART_SKILL_STATE_ADDR           /* cache-through */
#define SK_CHAR(c)      ((u8 *)(SK_ADDR + SK_HEAD + SK_REC * (c)))
#define SK_TIER(c)      CALLF(0x0602A1BC, s32, (s32))(c)  /* X002 export 37, x002_class_tier: 2 above class 71, 1 above 31, else 0 */

/* the state cleared: the head and 540 zero bytes (a new game; a load of a file without the block) */
static inline __attribute__((always_inline)) void sk_clear(void)
{
    s32 i;
    for (i = SK_HEAD; i < SK_BYTES; i += 4) MEM32(SK_ADDR + i) = 0;
    MEM32(SK_ADDR) = SK_HEAD_WORD;
}

/* x002_new_game's clear (with the cartridge present: nothing is written to the empty A-bus) as a call of the cartridge code block's
 * cart_sk_clear (cart_map.h CART_FUNCS; cart_code.c compiles sk_clear into it): X002 had no room for the loop inline with the cartridge
 * switches and Spell Slots together (8 Dec 2026, ssr1, ssr2). The Skill Tree brings CART_CODE (options.h): the block is loaded by x002_main
 * before any new game. The PC has it inline */
#ifdef PLATFORM_PC
#define SK_CLEAR_CALL()     do { if (CART_PRESENT()) sk_clear(); } while (0)
#else
#define SK_CLEAR_CALL()     do { if (CART_CODE_READY()) CART_CALL(cart_sk_clear, void, (void))(); } while (0)
#endif

/* the state valid before it is read: a cartridge never written (or written by another program) is cleared */
static inline __attribute__((always_inline)) void sk_valid(void)
{
    if (MEM32(SK_ADDR) != SK_HEAD_WORD) sk_clear();
}

/* the points a character who has none set starts with: level - 1 in the class, then the promotions' (SK3), from the record R
 * (+19 the level) */
static inline __attribute__((always_inline)) s32 sk_start_points(s32 c, const u8 *r)
{
    s32 t = SK_TIER(c), n = r[19] - 1;
    if (n < 0) n = 0;
    return n + (t >= 2 ? SK_P2_POINTS : t >= 1 ? SK_P1_POINTS : 0);
}

/* character c's points set if they are not (record R): the join / load / first level rule; returns the character's bytes, or 0
 * (no cartridge, or c past the 60) */
static inline __attribute__((always_inline)) u8 *sk_ensure(s32 c, const u8 *r)
{
    u8 *s;
    s32 n;
    if ((u32)c >= SK_CHARS || !CART_PRESENT()) return 0;
    sk_valid();
    s = SK_CHAR(c);
    if (!(s[7] & SK_STARTED)) {
        (void)SK_JOIN_RANDOM;                           /* (Random spends these at the tab's first visit: phase 4; unspent until then) */
        s[7] |= SK_STARTED;
        n = sk_start_points(c, r);
        s[8] = n > 255 ? 255 : n;
    }
    return s;
}

/* a character gained a level through EXP (the record R has the new level): 1 point, or, if the points were never set, the
 * points the rule above gives for the level reached (which counts this one) */
static inline __attribute__((always_inline)) void sk_gained(s32 c, const u8 *r)
{
    u8 *s;
    s32 n;
    if ((u32)c >= SK_CHARS || !CART_PRESENT()) return;
    sk_valid();
    s = SK_CHAR(c);
    if (s[7] & SK_STARTED) {
        n = s[8] + 1;
        s[8] = n > 255 ? 255 : n;
    } else {
        sk_ensure(c, r);
    }
}

#endif

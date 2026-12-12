/* Rogan joins Medion's force (OPT_ROGAN_JOINS, options.h; the user, 9 Dec 2026, docs/DECISIONS.md "Rogan joins"): what the
 * Scenario 2 scenes share. Rogan is character id 41 (0x29) of the 60-slot table (S3's row: class 0x35 Commander, promotes to
 * 0x5E General, which is not his class here; CBP41/CBF41, KAO041; the S2 bank's X033 holds his class rows, X007/X022/X014 his art rows); S2's own scenes
 * know him only as an NPC (sprite 0x17A) and as Domaric's guest (monsters 0xB2, 0xB9, battles 23-26), both shown only while
 * event flag 0x518 (S1's ship key) is set. */
#ifndef ROGAN_JOINS_H
#define ROGAN_JOINS_H
#include "options.h"

#define ROGAN_ID            41              /* his character id */
#define ROGAN_JOINED_FLAG   0xFBD           /* new, set when he joins: read and written by no scene, module or table of any disc (docs/ENGINE_NOTES.md "Rogan joins") */

/* the saved branch's test of the three hide sites and the four guest setups: V (x002_flag_test(0x518)'s result) becomes 0, "not
 * saved", also when he has joined the force; off, nothing is compiled */
#if OPT_ROGAN_JOINS
#define ROGAN_ABSENT(V)     do { if (V) (V) = !x002_flag_test(ROGAN_JOINED_FLAG); } while (0)
#else
#define ROGAN_ABSENT(V)     do { } while (0)
#endif

#if OPT_ROGAN_JOINS
#include "rogan_joins_row.h"                /* data/rogan_joins.csv: the record he joins with */
/* the project's two lines in the S2 text bank X5BTL63 (the port's _2T02D5.BIN, 0x9B9 strings: the next ids): Domaric's, then Rogan's
 * reply (data/text/added_lines.csv rogan_domaric, rogan_reply; tools/text/added_lines.py adds them in a build with the switch) */
#define ROGAN_LINE_DOMARIC  0x9B9
#define ROGAN_LINE_REPLY    0x9BA
/* a weapon of each of his types, for the weapon experience (X033 export 4 raises the skill of the equipped weapon's type): S3's ids,
 * the unified item table's (Broad Sword 0x05 Sword 0x0B, Iron Blade 0x0B Blade 0x0D, Mace 0x22 Mace 0x20) */
#define RJ_ITEM_OF(T)       ((T) == 0x0B ? 0x05 : (T) == 0x0D ? 0x0B : (T) == 0x20 ? 0x22 : 0)
#define RJ_REC16(O)         (*(volatile u16 *)(rj_r + (O)))
/* one skill slot K: its type, the level 0 and the points, then raised by X033's own routine (export 4: a level a call when the points
 * reach 70, 150, 250; the special of the level into the record as the class row says, EXTENDED_SPECIALS too) with a weapon of that type
 * in the hand: three calls */
#define RJ_SKILL(K, T, P)   do { rj_r[98 + 4 * (K)] = (T); rj_r[99 + 4 * (K)] = 0; RJ_REC16(100 + 4 * (K)) = (P); \
                                 if (T) { RJ_REC16(44) = RJ_ITEM_OF(T); x033_weapon_exp(ROGAN_ID); x033_weapon_exp(ROGAN_ID); x033_weapon_exp(ROGAN_ID); } } while (0)

/* Rogan's record, made by the game as X033's new game makes a start row's member above level 1 (rgn5, 9 Dec 2026; the owner: set his level-1
 * stats and let the game level him up): the record cleared but for the name (the record of an original save holds S3's start row, a fresh
 * S2 game only the name: both end the same), class 0x35 Commander set from its class row (export 1: level 1 = the row's first values,
 * move, luck, regeneration, resistances, slow, boost), the game's own level-ups to the row's level (export 2: four, random as for every
 * member created above level 1), the weapon skills (export 4, RJ_SKILL), the gear, X002 export 36 (current stats from the base ones and
 * the gear) and HP and MP full. His class row's curves are shifted by tools/data/rogan_curves.py so that level 5 averages the Saraband
 * guest's base stats (data/rogan_curves.csv). X033 is loaded over 0x06078000 as the S2 scenes load it (file 0x17A of S2's numbering: the
 * bank's X033, the engine's character rules; 0x174 is X023, the promotion screen: rgn4), whatever is there: in the real path it is
 * that same module already (rgn5 proof, docs/ENGINE_NOTES.md "Rogan joins"). Call it in a cutscene, before x022_join_force (the message
 * shows his class) */
/* the record made, X033 already in place (S3's X033, resident at 0x06078000, is always the engine's: RG2 B, x033_earlier_force) */
#define ROGAN_BUILD_RECORD() do { \
    volatile u32 *rj_w; u8 *rj_r; s32 rj_i; \
    rj_r = (u8 *)x002_get_unit_record(ROGAN_ID); rj_w = (volatile u32 *)rj_r; \
    for (rj_i = 4; rj_i < 44; rj_i++) rj_w[rj_i] = 0;                                         /* +0x10 .. +0xAF; the name (+0 .. +0xD) stays */ \
    rj_r[15] = ROGAN_ROW_SEX; \
    x033_set_class(ROGAN_ID, ROGAN_ROW_CLASS);                                                /* export 1: level 1 */ \
    x033_level_to(ROGAN_ID, ROGAN_ROW_LEVEL);                                                 /* export 2: the game's level-ups, then the recompute */ \
    RJ_SKILL(0, ROGAN_ROW_SKILL1_TYPE, ROGAN_ROW_SKILL1_POINTS); \
    RJ_SKILL(1, ROGAN_ROW_SKILL2_TYPE, ROGAN_ROW_SKILL2_POINTS); \
    RJ_SKILL(2, ROGAN_ROW_SKILL3_TYPE, ROGAN_ROW_SKILL3_POINTS); \
    RJ_REC16(44) = ROGAN_ROW_WEAPON; RJ_REC16(46) = ROGAN_ROW_ACCESSORY; RJ_REC16(48) = ROGAN_ROW_ITEM1; RJ_REC16(50) = ROGAN_ROW_ITEM2; \
    RJ_REC16(52) = ROGAN_ROW_ITEM3; RJ_REC16(54) = ROGAN_ROW_ITEM4; \
    ((void (*)(s32))0x0602A1B0)(ROGAN_ID);                                                    /* X002 export 36: the current stats from the base ones and the gear */ \
    RJ_REC16(0x82) = RJ_REC16(16); rj_r[0x84] = rj_r[18];                                     /* HP and MP full */ \
} while (0)
/* the same with X033 loaded over 0x06078000 first (the S2 scenes) */
#define ROGAN_MAKE_MEMBER() do { \
    bank_s2_file_load(0x17A, 0x6078000); s1st_load_wait();                                    /* X033 over 0x06078000, as the S2 scenes load it */ \
    ROGAN_BUILD_RECORD(); \
} while (0)
#endif
#endif

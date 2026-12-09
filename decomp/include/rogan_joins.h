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
/* the record is written directly: S2's X033 (file 0x174 at 0x06078000: 3 exports, the promotion screen, not S3's character rules) has no
 * set-class-from-row and no weapon-experience export (rgn4: calling S3's export 1 and 4 there ran the promotion screen with r6/r7 as
 * messages and then data as code: the departure never ended, record 41 left cleared). His record already exists with class 0x35
 * Commander from the new game's start row (S2's X033 export 0, saves of all four games), so the class, its resistances and its first
 * values stay; this sets what the row changes: the level (EXP 0), the stats, the gear, the three weapon skills and the specials they
 * unlock. A weapon skill's level is what X033's weapon skill raise gives at its points (70, 150, 250: levels 1, 2, 3); the special of
 * slot j (the class row's weapon_type order Sword 0, Blade 1, Mace 2: Work/data/S3/character_classes.csv (41, 0x35) and (41, 0x5E),
 * identical) at level L is record +56 + 3 j + L - 1, the ids 0x19.., 0x27.., 0x4A.. that row names (Sword/Blade/Mace). Change the
 * row's skill types, change these two macros with them (tools/decomp/gen_rogan_joins.py --check says when the CSV and this differ) */
#define RJ_LEVEL_OF(P)      ((P) >= 250 ? 3 : (P) >= 150 ? 2 : (P) >= 70 ? 1 : 0)
#define RJ_SLOT_OF(T)       ((T) == 0x0B ? 0 : (T) == 0x0D ? 1 : 2)
#define RJ_SPECIAL_OF(T)    ((T) == 0x0B ? 0x19 : (T) == 0x0D ? 0x27 : 0x4A)
#define RJ_REC16(O)         (*(volatile u16 *)(rj_r + (O)))
/* one skill slot K: its type, level and points, and the specials of the levels reached */
#define RJ_SKILL(K, T, P)   do { rj_r[98 + 4 * (K)] = (T); rj_r[99 + 4 * (K)] = RJ_LEVEL_OF(P); RJ_REC16(100 + 4 * (K)) = (P);                                  if (T) for (rj_i = 0; rj_i < RJ_LEVEL_OF(P); rj_i++) rj_r[56 + 3 * RJ_SLOT_OF(T) + rj_i] = RJ_SPECIAL_OF(T) + rj_i; } while (0)

/* Rogan's record: the row's level (EXP 0), stats, gear and weapon experience put into the record he already has (see above), then
 * X002 export 36 (the current stats from the base ones and the gear) and HP and MP full. Call it in a cutscene, before
 * x022_join_force (the message shows his class). No module is loaded and no X033 function is called */
#define ROGAN_MAKE_MEMBER() do {     u8 *rj_r; s32 rj_i;     rj_r = (u8 *)x002_get_unit_record(ROGAN_ID);     rj_r[15] = ROGAN_ROW_SEX;     rj_r[19] = ROGAN_ROW_LEVEL; rj_r[0x95] = 0; RJ_REC16(16) = ROGAN_ROW_HP; rj_r[18] = ROGAN_ROW_MP;     rj_r[20] = ROGAN_ROW_ATTACK; rj_r[21] = ROGAN_ROW_DEFENCE; rj_r[22] = ROGAN_ROW_AGILITY; rj_r[23] = ROGAN_ROW_MOVE; rj_r[24] = ROGAN_ROW_LUCK;     RJ_REC16(44) = ROGAN_ROW_WEAPON; RJ_REC16(46) = ROGAN_ROW_ACCESSORY; RJ_REC16(48) = ROGAN_ROW_ITEM1; RJ_REC16(50) = ROGAN_ROW_ITEM2;     RJ_REC16(52) = ROGAN_ROW_ITEM3; RJ_REC16(54) = ROGAN_ROW_ITEM4;     for (rj_i = 56; rj_i < 68; rj_i++) rj_r[rj_i] = 0;     RJ_SKILL(0, ROGAN_ROW_SKILL1_TYPE, ROGAN_ROW_SKILL1_POINTS);     RJ_SKILL(1, ROGAN_ROW_SKILL2_TYPE, ROGAN_ROW_SKILL2_POINTS);     RJ_SKILL(2, ROGAN_ROW_SKILL3_TYPE, ROGAN_ROW_SKILL3_POINTS);     ((void (*)(s32))0x0602A1B0)(ROGAN_ID);                                                    /* X002 export 36 */     RJ_REC16(0x82) = RJ_REC16(16); rj_r[0x84] = rj_r[18];                                     /* HP and MP full */ } while (0)
#endif
#endif

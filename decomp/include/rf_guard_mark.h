/* rf_guard_mark.h: OPT_RESTORED_FRIENDSHIPS, Guard (support type 13): the two numbers X007 (decomp/s3/x007.c x007_rf_guard) and X013
 * (x013_counter_roll) share. 2 Dec 2026 (round 81, RF4 B and RF5 B). */
#ifndef RF_GUARD_MARK_H
#define RF_GUARD_MARK_H

/* The action buffer (0x0605DC00, s16 words: +0 kind, +3 target count, +4 the targets, ended by -1): an attack (kind 0) has one target, so word 8 is
 * unused; x007_rf_guard writes RF_GUARD_MARK there when a friend steps in (and 0 for every other attack), and X013's counter roll gives no counter
 * to an attack that carries it: the friend only takes the hit, so there is no counter and no EXP for it (EXP and weapon-skill points of the defender
 * come only from a counter, x013_damage_exp / x013_weapon_exp). Compared as a whole word: no unit id or buffer leftover is this number. */
#define RF_GUARD_MARK_WORD  8
#define RF_GUARD_MARK       0x4752

/* The line "<guard> is guarding <defender>" (two {0012} unit names, set with x003_msg_arg_set(unit, 1) in that order) is the weapon-type name
 * 0x81B + 119 ("?" in every bank that has the range: nothing is called by that type) rewritten at build time by tools/text/shared_lines.py
 * from data/text/shared_lines.csv (key rf_guard) */
#define RF_GUARD_MSG        0x892

#endif

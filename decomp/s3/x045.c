/* X045 (S3 V1.001, base 0x060A0000, file 0x1E3, 5,848 bytes): the combat scenes' voices. X014 loads it when Voice is
 * on (game state +0xFA) and asks export 0 (an action) or export 1 (a special) for the clip of the acting unit: two
 * numbers, -1 and 0 for none, that X014 keeps at 0x0609D11C and 0x0609D120 for its voice player. Two export slots,
 * the code (0x060A0018-0x060A05C8), small tables for a few characters and models, then the action table (0x060A0660,
 * 321 rows) and the special table (0x060A1068, 206 rows). 8 functions, all in C. */
#include "sf3.h"
#include "banks.h"         /* OPT_FIX_BANK_VOICES: the active bank's monster list (bank_monster_chr) */

#define NO_BIT_TESTS        __attribute__((optimize("no-bit-tests")))   /* a set of values tested as such (GCC's bit
                                                       test needs libgcc's __lshrsi3_r0, not linked; as x005.c) */

#define s1st_random         CALLF(FN1ST(0x060137BC), s32, (s32))          /* 0 .. n-1 */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_spell          CALLF(0x0602A1D4, u8 *, (s32))         /* export 39: a spell's 20-byte row */
#define x014_model          CALLF(0x0608836C, s32, (s32))          /* X014 export 73: a unit's combat model */

/* the tables: two s16 a clip */
#define T_14                ((s16 *)0x060A05C8)     /* character 14's nine (any action) */
#define T_38                ((s16 *)0x060A05EC)     /* character 38's six */
#define T_58                ((s16 *)0x060A0604)     /* character 58's six (attacks only) */
#define T_203F              ((s16 *)0x060A061C)     /* model 0x203F's four: HP above half or not, attack or not */
#define T_2090              ((s16 *)0x060A062C)     /* model 0x2090's four: monster 0x90 or not, attack or not */
#define T_208D              ((s16 *)0x060A063C)     /* models 0x208D-0x208F's three each */
#define ACTIONS             ((s16 *)0x060A0660)     /* {id, action (bits 0-11; bit 14: far or boss scenes only), clip} */
#define SPECIALS            ((u8 *)0x060A1068)      /* {s16 id, u8 kind, u8 n + 1 (99 any), clip} */
#define X014_FLAG_PTR       MEM32(0x06088510)       /* X014's flag byte, through a pointer: set by X013 for a far or a
                                                       boss scene (x013.c 0x06080B5C's snapshot) */
#define X014_SIDE_PTR       MEM32(0x06088480)       /* X014's pointer to a side's record pointer (+68: its pose) */
/* the far side's pose. A scene with one fighter only has no far side: the record pointer is 0 and the original reads the
 * BIOS's word at 0x44, 0x2000 on every Saturn BIOS ("other poses" in x045_model_208D). The PC answers 0 there, a pose of its
 * own (its spell run, 13 Dec 2026), so it is given the Saturn's number */
#ifdef PLATFORM_PC
#define X045_POSE           (MEM32(X014_SIDE_PTR) ? *(s16 *)(MEM32(X014_SIDE_PTR) + 68) : 0x2000)
#else
#define X045_POSE           (*(s16 *)(MEM32(X014_SIDE_PTR) + 68))
#endif

/* characters 14 and 38: a random clip of their own, each number drawn on its own */
ORIG(0x060A0018) void x045_random_voice(s32 unit, s32 *a, s32 *b)
{
    if (unit == 14) {
        *a = T_14[s1st_random(9) * 2];
        *b = T_14[s1st_random(9) * 2 + 1];
    } else if (unit == 38) {
        *a = T_38[s1st_random(6) * 2];
        *b = T_38[s1st_random(6) * 2 + 1];
    }
}

/* character 58's attacks: a random clip of its own */
ORIG(0x060A0078) void x045_unit58(s32 unit, s32 *a, s32 *b, s32 action)
{
    if (unit == 58 && !action) {
        *a = T_58[s1st_random(6) * 2];
        *b = T_58[s1st_random(6) * 2 + 1];
    }
}

/* model 0x203F: by its HP (record +0x82 above half of +16) and whether the action is an attack */
ORIG(0x060A00C4) void x045_model_203F(s32 unit, s32 *a, s32 *b, s32 action)
{
    s16 *hp;
    s32 k;
    if (x014_model(unit) != 0x203F) return;
    hp = (s16 *)(x002_record(unit) + 0x82);
    if (*hp > *(s16 *)(x002_record(unit) + 16) / 2)
        k = action ? 0 : 2;
    else
        k = action ? 1 : 3;
    *a = T_203F[k * 2];
    *b = T_203F[k * 2 + 1];
}

/* model 0x2090: by the monster (record +0x78 0x90) and whether the action is an attack */
ORIG(0x060A0148) void x045_model_2090(s32 unit, s32 *a, s32 *b, s32 action)
{
    s32 k;
    if (x014_model(unit) != 0x2090) return;
    if (MON_LEGACY(x002_record(unit)) == 0x90)
        k = action == 0;
    else
        k = action ? 2 : 3;
    *a = T_2090[k * 2];
    *b = T_2090[k * 2 + 1];
}

/* models 0x208D-0x208F: three clips each, by the side's pose (7, 0 or 20, other). The last case's second number is
 * read from the next clip (0x208D: 3200 for 2944, 0x208F: 3712 for 2944; 0x208E's two are equal) */
ORIG(0x060A01B0) void x045_model_208D(s32 unit, s32 *a, s32 *b, s32 pose)
{
    s32 m = x014_model(unit), k = -1;
    s16 *t;
    if (m == 0x208D) k = 0;
    if (m == 0x208E) k = 1;
    if (m == 0x208F) k = 2;
    if (k == -1) return;
    if (pose == 7) {
        t = T_208D + (k * 3 + 1) * 2;
        *a = t[0];
        *b = t[1];
    } else if (pose == 0 || pose == 20) {
        t = T_208D + (k * 3 + 2) * 2;
        *a = t[0];
        *b = t[1];
    } else {
        *a = T_208D[k * 3 * 2];
#if OPT_FIX_VOICE_TIMING
        *b = T_208D[k * 3 * 2 + 1];
#else
        *b = T_208D[(k * 3 + 1) * 2 + 1];
#endif
    }
}

/* the id the tables know a unit by: a monster (unit bit 7) with monster id 0x70, 0x80, 0xA7 or 0x9C (record +0x78)
 * 0x2000 + it, else its model */
ORIG(0x060A024C) s32 x045_voice_id(s32 unit, s32 model)
{
    s32 m;
    if (unit & 0x80) {
        m = MON_LEGACY(x002_record(unit));
        if (m == 0x70) model = 0x2070;
        if (m == 0x80) model = 0x2080;
        if (m == 0xA7) model = 0x20A7;
        if (m == 0x9C) model = 0x209C;
    }
    return model;
}

#if OPT_FIX_BANK_VOICES
/* (22 Nov 2026) S1's and S2's battles (banks.h BANK_VOICE_CHR): of the monsters x045_voice_id keys, the bank's list only; the
 * others have no voice (-1), S1's Spiriel speaks as character 0x35 (a key past 0xFFFF marks a character's, not a model's):
 * monster 0x80 and (23 Nov 2026, the user's list names Spiriel) her level-18 entry 0x54, read as 0x80 (S2's 0x54, never
 * fielded, gets -1 as S2's 0x80 does; the compare costs 8 bytes, X045's relinked region had 12 free).
 * A helper function in the dead tail of x045_special's slot (HELPER), beside x045_voice_id, not in it: that function (92 bytes, a slot of 84) stays the original's code in a packed build, which
 * a function carrying an option can't. One copy, not inlined (x045_action and x045_special call it; as two inline copies the
 * layer's battle-block tests made X045 outgrow its room in the relinked layout, 22 Nov 2026). unit: the call's; returns
 * x045_voice_id's answer for it (x014_model(unit) its model), changed as above */
HELPER(0x060A0598)
ORIG(0x060A0598) s32 x045_bank_key(s32 unit)
{
    s32 m, v;
    v = x045_voice_id(unit, x014_model(unit));
    if (!BANK_BATTLE_S1S2 || !(unit & 0x80)) return v;
    m = MON_ID(x002_record(unit));
    if (m == 0x70 || m == 0x9C) return -1;  /* BANK_VOICE_CHR is -1 for these two on both discs */
    if (m == 0x54) m = 0x80;                /* (23 Nov 2026) Spiriel's other S1 entry: as 0x80 (S2's: no voice) */
    if (BANK_BATTLE_S1) return m == 0x80 ? 0x10035 : m == 0xA7 ? -1 : v;
    return m == 0x80 ? -1 : v;              /* S2: 0xA7 keeps its model's voice (character 0x32) */
}
#endif

/* export 0: an action's clip (action 0 an attack, else the spell or item; anim the side's animation) into *a and *b
 * (-1 and 0: none): characters 14, 38 and 58 and models 0x203F, 0x2090 and 0x208D-0x208F first, then the action
 * table by the unit's id (a model below 0x2000 and no monster override: the unit itself). Action rows 0x3DD-0x3E5 are
 * kinds: 0x3E5 any action, 0x3DE-0x3E4 by the animation (0x80, 0x90, 0xA0, 0xF0 and pairs), 0x3DD actions 225-249;
 * a row with bit 14 only in a far or boss scene */
ORIG(0x060A02A0) void x045_action(s32 unit, s32 action, s32 anim, s32 *a, s32 *b)
{
    s32 v, k, i;
    s16 *row;
    *a = -1;
    *b = 0;
    x045_random_voice(unit, a, b);
    x045_unit58(unit, a, b, action);
    x045_model_203F(unit, a, b, action);
    x045_model_2090(unit, a, b, action);
    x045_model_208D(unit, a, b, X045_POSE);
    if (*a != -1) return;
#if OPT_FIX_BANK_VOICES
    v = x045_bank_key(unit);
#else
    v = x045_voice_id(unit, x014_model(unit));
#endif
    if (v == -1) return;
#if OPT_FIX_BANK_VOICES
    if (v & 0x10000) v &= 0xFFFF;                        /* a character's key (S1's Spiriel) */
    else
#endif
    if (v <= 0x1FFF) v = unit;
    for (i = 0, row = ACTIONS; i <= 0x140; i++, row += 4) {
        if (row[0] != v) continue;
        k = row[1] & 0x0FFF;
        if ((row[1] & 0x4000) && !*(u8 *)X014_FLAG_PTR) continue;
        if (action) {
            if (k == 0x3E5) break;
            if (k == 0x3DE) {
                if (anim == 0x80) break;
            } else if (k == 0x3DF) {
                if (anim == 0x90) break;
            } else if (k == 0x3E0) {
                if (anim == 0xA0) break;
            } else if (k == 0x3E1) {
                if (anim == 0x80 || anim == 0x90) break;
            } else if (k == 0x3E2) {
                if (anim == 0x90 || anim == 0xA0) break;
            } else if (k == 0x3E3) {
                if (anim == 0x80 || anim == 0x90 || anim == 0xA0) break;
            } else if (k == 0x3E4) {
                if (anim == 0xF0) break;
            } else if (k == 0x3DD) {
                if ((u32)(action - 225) <= 24) break;
            }
        }
        if (k == action) break;
    }
    if (i == 0x141) return;
    *a = row[2];
    *b = row[3];
}

/* export 1: a special's clip (sp the special, n X014's 0x0609D0B6) into *a and *b: characters 14 and 38 first, then the
 * special table by the unit's id. A row's kind: 99 any special; 0xC1 specials 38-41, 52-55, 62-65; 0xBE a spell
 * whose row +1 is 0, 0xBF 1, 0xC0 2 (or special 20); else that special. Its other byte: n + 1 or 99 */
NO_BIT_TESTS ORIG(0x060A0468) void x045_special(s32 unit, s32 sp, s32 n, s32 *a, s32 *b)
{
    s32 v, k, t, i;
    u8 *row;
    *a = -1;
    *b = 0;
    x045_random_voice(unit, a, b);
    if (*a != -1) return;
#if OPT_FIX_BANK_VOICES
    v = x045_bank_key(unit);
#else
    v = x045_voice_id(unit, x014_model(unit));
#endif
    if (v == -1) return;
#if OPT_FIX_BANK_VOICES
    if (v & 0x10000) v &= 0xFFFF;                        /* a character's key (S1's Spiriel) */
    else
#endif
    if (v <= 0x1FFF) v = unit;
    for (i = 0, row = SPECIALS; i <= 0xCD; i++, row += 8) {
        if (*(s16 *)row != v) continue;
        k = row[2];
        if (k == 99) break;
        t = row[3];
        if (t != n + 1 && t != 99) continue;
        if (k == 0xC1) {
            if ((u32)(sp - 38) <= 3 || (u32)(sp - 52) <= 3 || (u32)(sp - 62) <= 3) break;
            continue;
        }
        if (k == 0xBE) {
            if (!x002_spell((s16)sp)[1]) break;
            continue;
        }
        if (k == 0xBF) {
            if (x002_spell((s16)sp)[1] == 1) break;
            continue;
        }
        if (k == 0xC0) {
            if (x002_spell((s16)sp)[1] == 2) break;
            if (sp == 20) break;
            continue;
        }
        if (sp == k) break;
    }
    if (i == 0xCE) return;
    *a = *(s16 *)(row + 4);
    *b = *(s16 *)(row + 6);
}

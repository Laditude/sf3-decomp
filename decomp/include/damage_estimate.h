#ifndef DAMAGE_ESTIMATE_H
#define DAMAGE_ESTIMATE_H
#include "registry_spells.h"    /* SPX_BEH, SPX_SPLIT (OPT_EXTENDED_SPELLS) */
/* OPT_DAMAGE_ESTIMATE (the owner, 12 Dec 2026; catalog damage-estimate, Quality of life): while the player picks a target in
 * battle, the target's status window (X011 export 19, side 1) shows on its HP bar what the action would do: the damage of
 * a plain attack or an attack spell, without the random +- 15 % and without a critical or a special, as a red section over
 * the HP it would take off, and a heal as a green section over the part of the bar it would fill (at most to the most HP).
 * The section fades between the bar's own colours and red / green, 88 frames a round.
 *
 * How: X007 x007_target_pick works the amount out (de_amount: X013 export 1 for an attack, export 2 for a spell, with
 * X013's own barrier, split and heal rules) and leaves it at DE_SLOT before it calls X011 export 19; X011 x011_gauge (the
 * HP bar of side 1 only) gives the section's pixels five colour RAM entries of their own (de_paint), whose colours the
 * pick's frame loop moves each frame (de_pulse). The slot counts only with DE_KEY set, which de_paint clears as it reads it
 * and X007 once export 19 returns, so no other window paints.
 *
 * The colour RAM: entries 193-197 are the section's colours (the bar's light, main and dark, then the empty part's main
 * and dark), 198-202 the colours under the section (what the bar shows there), 203-207 red or green. Entries 192-208 are
 * black in all seven battle states measured (Work/states, S3's battle 10) and no VDP1 command there uses them (docs/
 * ENGINE_NOTES.md "Show High HP: the gauge": every pixel is 0-16, 23 or the gauge table's); VDP2's screens weren't measured.
 * The red is the enemy name plate's main red (gauge table byte 43) with a pure red edge (the mock-up's); the green is the
 * player name plate's (bytes 40 and 41: (64, 192, 64) and (0, 120, 16)), the owner's "same shade of green as appears under
 * the character name". OPT(): a runtime flag on the PC. */

#define DE_SLOT             0x0606FBDE      /* s16: X011's side 1 record +0x106 (unused): > 0 damage, < 0 a heal, 0 none */
#define DE_KEY              0x0606FBDD      /* u8: +0x105 (unused), DE_MAGIC while the slot is X007's: the record is past the end of
                                             * X011's file, so neither byte is cleared when X011 loads (another module's leftovers) */
#define DE_MAGIC            0xDE
#define DE_SET(v)           (*(volatile s16 *)DE_SLOT = (s16)(v), *(volatile u8 *)DE_KEY = DE_MAGIC)
#define DE_CLEAR()          (*(volatile u8 *)DE_KEY = 0)
#define DE_CRAM(n)          (*(volatile u16 *)(0x25F00000 + 2 * (n)))
#define DE_C0               193             /* the section's five entries; + 5 under, + 10 red / green */
#define DE_PERIOD           88

/* X011: the HP bar of side 1 just drawn into buf (x011_gauge's columns: the fill is 5 .. c + 4, the empty part to m + 4;
 * rows 3-6 the bar), the section's pixels moved to the entries, the entries set to the colours under them */
static __attribute__((always_inline, unused)) inline void de_paint(u8 *buf, s32 w, s32 c, s32 m, const u8 *img, const s32 *ga, const s32 *gb)
{
    s32 est, row, col, lo, hi, e0, i;
    u8 *o;
    u16 tg[5], red = DE_CRAM(img[43]);
    if (*(volatile u8 *)DE_KEY != DE_MAGIC) return;
    DE_CLEAR();
    est = *(volatile s16 *)DE_SLOT;
    if (!est) return;
    for (i = 0; i < 3; i++) DE_CRAM(DE_C0 + 5 + i) = DE_CRAM(img[ga[i]]);
    DE_CRAM(DE_C0 + 8) = DE_CRAM(DE_C0 + 9) = gb[0] ? DE_CRAM(img[gb[1]]) : 0;
    if (est > 0) {
        tg[0] = 0x4A3F;                     /* (248, 136, 144): the end cap */
        tg[1] = tg[3] = red;                /* (248, 104, 96) */
        tg[2] = tg[4] = 0x001F;             /* (248, 0, 0) */
    } else {
        tg[0] = tg[1] = tg[3] = DE_CRAM(img[40]);
        tg[2] = tg[4] = DE_CRAM(img[41]);
    }
    for (i = 0; i < 5; i++) {
        DE_CRAM(DE_C0 + 10 + i) = tg[i];
        DE_CRAM(DE_C0 + i) = DE_CRAM(DE_C0 + 5 + i);
    }
    if (est > 0) {                          /* the fill's last est columns; past it the empty part's top (the band below) */
        lo = c - est;
        for (row = 3; row <= 6; row++)
            for (col = (lo > 0 ? lo : 0) + 5; col < c + 5; col++) {
                o = buf + row * w + col;
                if (*o == img[ga[0]]) *o = DE_C0;
                else if (*o == img[ga[1]]) *o = DE_C0 + 1;
                else if (*o == img[ga[2]]) *o = DE_C0 + 2;
            }
        if (lo >= 0 || !gb[0]) return;
        e0 = m + lo;
        if (e0 < c) e0 = c;
        hi = m;
    } else {                                /* the empty part from the fill on */
        e0 = c;
        hi = c - est;
        if (hi > m) hi = m;
    }
    for (row = 3; row <= 6; row++)
        for (col = e0 + 5; col < hi + 5; col++) buf[row * w + col] = (row == 3 || row == 6) ? DE_C0 + 4 : DE_C0 + 3;
}

/* one 5-bit field (mask m) of a colour moved from u's toward g's by t / 256 (no shifts but SHLR8: the SH-2 build has no
 * shift helpers) */
static __attribute__((always_inline, unused)) inline u32 de_mix(u32 u, u32 g, u32 m, u32 t)
{
    u &= m;
    g &= m;
    return g >= u ? u + (((g - u) * t >> 8) & m) : u - (((u - g) * t >> 8) & m);
}

/* X007, each frame of the pick: the section's colours between the ones under it and red / green (a triangle, 0-256,
 * DE_PERIOD frames a round; *f the frame, moved on) */
static __attribute__((always_inline, unused)) inline void de_pulse(s32 *f)
{
    s32 ph = *f, i;
    u32 t, u, g;
    if (++*f >= DE_PERIOD) *f = 0;
    t = (u32)(ph < DE_PERIOD / 2 ? ph : DE_PERIOD - ph) * 1490 >> 8;     /* 0-44 -> 0-256 */
    if (t > 256) t = 256;
    for (i = 0; i < 5; i++) {
        u = DE_CRAM(DE_C0 + 5 + i);
        g = DE_CRAM(DE_C0 + 10 + i);
        DE_CRAM(DE_C0 + i) = (u16)((0x8000 & (u | g)) | de_mix(u, g, 0x1F, t) | de_mix(u, g, 0x3E0, t) | de_mix(u, g, 0x7C00, t));
    }
}

#ifdef DE_PICK
/* X007: what act (x007_target_pick's: +0 kind 0 attack, 1 spell (+1 id, +2 level from 1), 2 item (+2 id), 3 the equipped
 * item's spell (+1 slot)) would do to t, n the targets it catches: damage > 0, a heal < 0, else 0 */
#define DE_X013_DAMAGE      CALLF(0x0608000C, s32, (s32, s32))             /* X013 export 1: an attack's damage, no variance */
#define DE_X013_POWER       CALLF(0x06080018, s32, (s32, s32, s32, s32))   /* X013 export 2: a spell's power (kind 0 / 2) */
#ifndef s1st_div
#define s1st_div CALLF(0x06020E14, s32, (s32, s32))        /* 1ST's signed a / b */
#endif
#define DE_NO_BONUS         (*(s16 *)0x06087F3E)    /* X013: the item whose spell is used (no element / weapon bonus) */
static __attribute__((always_inline, unused)) inline s32 de_amount(s32 unit, s32 t, const s16 *act, s32 n)
{
    u8 *rt = x002_record_stub(t), *row, *sp;
    s32 k = act[0], d, spell, lv, item = 0, beh, b, hp, keep, b33, b43, b45;
    hp = *(s16 *)(rt + 0x82);
    b = rt[0x9A] & 15;
    if (b > 7) b -= 8;
    if (k == 0) {
        d = DE_X013_DAMAGE(unit, t);
    } else {
        if (k == 1) {
            spell = act[1];
            lv = act[2] - 1;
        } else if (k == 2 || k == 3) {
            item = k == 2 ? act[2] : *(s16 *)(x002_record_stub(unit) + 44 + act[1] * 2) & ITEM_ID_MASK;
            row = x002_item_row_stub(item);
            spell = SPELL_ITEM(row, item);
            lv = row[23] - 1;
        } else
            return 0;
        sp = x002_spell_row_stub(spell);
        beh = OPT(EXTENDED_SPELLS) ? SPX_BEH(spell) : spell;
        keep = DE_NO_BONUS;
        DE_NO_BONUS = item;
        d = DE_X013_POWER(spell, lv & 3, unit, t);
        DE_NO_BONUS = keep;
        if (sp[1] == 2) {                   /* a heal (x013_heal_amount): HP for these, at most what is missing */
            if (!(beh == 22 || (u32)(beh - 17) <= 1 || beh == 70 || beh == 43 || beh == 51)) return 0;
            if (d == 0xFF) d = *(s16 *)(rt + 0x10);
            if (d > *(s16 *)(rt + 0x10) - hp) d = *(s16 *)(rt + 0x10) - hp;
            return d > 0 ? -d : 0;
        }
        if (sp[1] != 0) return 0;
        b33 = b43 = b45 = beh;              /* each compare its own register: GCC would make a bit test of them, which needs */
#ifndef PLATFORM_PC
        __asm__("" : "+r"(b33));            /* libgcc's shift helper, which the SH-2 build doesn't link */
        __asm__("" : "+r"(b43));
        __asm__("" : "+r"(b45));
#endif
        if ((u32)(beh - 38) <= 3 || b45 == 45 || b33 == 33 || b43 == 43 || (u32)(beh - 52) <= 3 || (u32)(beh - 62) <= 3 ||
            SPX_SPLIT(spell))
            d = n > 1 ? s1st_div(d, n) : d;  /* x013_spell_damage: split among the targets */
        if (beh == 9) d += *(s16 *)(x002_record_stub(unit) + 0x84);   /* Shining: + the caster's MP */
        if (beh == 16 && (lv & 1)) return 0;                            /* Drain's MP levels */
    }
    if (rt[0x45] & 2) return 0;             /* can't be hit */
    if (b == 2) d /= 2;                     /* the barrier, as x013_damage and x013_spell_damage */
    else if (b == 6) d = 1;
    if (b == 7) d = 0;
    if (d >= hp - 1 && b == 3) d = hp - 1;
    if (d > hp) d = hp;
    return d > 0 ? d : 0;
}
#endif

#endif

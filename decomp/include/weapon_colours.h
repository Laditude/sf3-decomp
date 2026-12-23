/* weapon_colours.h: OPT_WEAPON_COLOURS (Quality of life: each weapon drawn in the colours of the item the unit wears; the owner, 4 Dec 2026).
 * Included by x014.c (the hook and the role table, a HELPER data section at 0x06096E14) and x039.c (the head, the item rows and the small
 * tables: below). tools/builder/weapon_colours.py writes the data from
 * data/weapon_models/item_colours.json (the project's own) and the player's discs (roles by Weapon.roles(); game data: not in the
 * repository) into weapon_colours_gen.h; without that file the hook is not compiled and the switch changes nothing.
 *
 * What the hook does (docs/WEAPON_MODELS.md "Handover to the decomp"): x014_model_step's last step (state 8: the model's data is in
 * RAM, its offsets made addresses by state 5, the textures not yet moved to their slots by x014_model_textures) reads the item the
 * unit wears (record +0x2C, id in the low 9 bits) and the weapon part's records (the list the pose names: m +0x4A, from list 1 on;
 * 6 words each: points, count, polygons, count, attributes, normals), finds the part's role table by a hash of the record's points,
 * polygon corners and attribute words (the same bytes on every disc that has the model: no disc read, no model id), and writes the
 * item's colour for each polygon's role into the attribute's colour halfword (+6: 0x8000 | b << 10 | g << 5 | r, lit by the
 * polygon's Gouraud table). Phase 1 changes no polygon and no shape: flat polygons only (a textured polygon's role code is 0);
 * a model the table does not know, an item with no spec, a monster (unit above 59) keep the model's own colours.
 * Items: wc_items[] rows {id & 0xFF, id >> 8 | mask << 1, blade, guard, grip, then the optional colours the mask's bits 0-5 name
 * (blade2, tip, fuller, jewel, pommel, inner)}, palette indices into wh->pal[]; ended by two zero bytes. Roles: a blob per model
 * {polygon count, runs (role code << 4 | run - 1)}, codes in weapon_colours.py. */
#ifndef WEAPON_COLOURS_H
#define WEAPON_COLOURS_H
#include "registry_items.h"     /* ITEM_ID_MASK */

#if OPT_WEAPON_COLOURS && defined(__has_include)
#if __has_include("weapon_colours_gen.h")
#include "weapon_colours_gen.h"
#define WC_ON 1

/* (4 Dec 2026, wcr) The data lives in X039, not X014: X014's room went to it (a real Definitive build stopped in banks: S2's stage lists
 * found 0 bytes left after the code). X039 is resident from x002_main's first load to the ending, with the most room of any module that
 * is loaded in a combat (tools/decomp/x039_map.json). x039.c defines the data (WC_DEFINE_DATA) as three HELPER sections that the relinked
 * layout places freely, and x039_wc_head (a pin, 0x060C0584, 12 bytes: it returns &wc_head); x014's wc_apply asks it once. The head holds
 * the other two sections' addresses (the layout moves the sections; nothing else names them), then the small tables. On the PC the data is
 * defined in the includer's own file (no addresses).
 * (22 Dec 2026, xr1) The role table (wc_roles, the largest part: about 2 KB) is X014's own again: wc_apply, its only reader, is X014's
 * code, so X014 is in memory whenever it is read, and X014 has the most room of the modules a combat has (the all-in-one's relinked X014
 * 3,538 bytes spare with the developer options, X039 246 in parts; S2's stage lists keep their 640 bytes: banks_build.py S2_X014_ROOM, the
 * reservation that answered 4 Dec's stop). x014.c defines it (WC_DEFINE_ROLES) as a HELPER data section (0x06096E14, its mark before
 * 4 Dec) that the relinked layout places freely in X014; wc_apply reads it directly, not through the head. Work/runs/agents/
 * 2026-12-22_xr1_review.md. */
#define WC_AT_HEAD 0x060C0584      /* X039's x039_wc_head (the table tools/decomp/x039_map.json holds it) */
struct wc_head {
    const u8 *items, *roles;       /* +0: wc_items[]; +4: 0 since 22 Dec 2026 (xr1: wc_roles[] is X014's, below). The word stays so that the
                                    * offsets stay: SF3PC's installer and program write hash / idx / t0 at +16 (tools/installer/wcdata.py
                                    * HEAD_AT, p0/src/wcdata.cpp head_member) */
    const u16 *pal, *off;          /* +8, +12: wc_pal[], wc_off[] (no size macro of their own: the gen header's names are unchanged) */
    u16 hash[WC_MODELS];           /* +16: the hash's high halfword */
    u8 idx[WC_MODELS];             /* +16 + 2 * WC_MODELS */
    u8 t0[WC_TEXN];                /* +16 + 3 * WC_MODELS (the models with textures come first in hash[]) */
};
#if defined(WC_DEFINE_DATA) || defined(PLATFORM_PC)
#define WC_DATA_ITEMS __attribute__((section(".orig.0x" "060C0590"), used, no_reorder))
#define WC_DATA __attribute__((section(".orig.0x" "060C0598"), used, no_reorder))
static const u8 wc_items[] WC_DATA_ITEMS = { WC_ITEMS_INIT };
static const u16 wc_pal[] WC_DATA = { WC_PAL_INIT };
static const u16 wc_off[] WC_DATA = { WC_OFF_INIT };
static const struct wc_head wc_head WC_DATA = { wc_items, 0, wc_pal, wc_off, { WC_HASH_INIT }, { WC_IDX_INIT }, { WC_T0_INIT } };
#endif
#if defined(WC_DEFINE_ROLES) || defined(PLATFORM_PC)
#define WC_ROLES_ON 1
#define WC_DATA_ROLES __attribute__((section(".orig.0x" "06096E14"), used, no_reorder))
static const u8 wc_roles[] WC_DATA_ROLES = { WC_ROLES_INIT };
#endif
#ifndef WC_HEAD
#ifdef PLATFORM_PC
#define WC_HEAD() (&wc_head)
#else
#define WC_HEAD() CALLF(WC_AT_HEAD, const struct wc_head *, (void))()
#endif
#endif

#ifndef s1st_div
#define s1st_div CALLF(0x06020E14, s32, (s32, s32))        /* 1ST's signed a / b (x014.c has it too) */
#endif

/* one channel (5 bits at SH) of the colour word C at brightness Y (1/256): C * Y, at most 31 (constant shifts: the hybrid has no variable ones) */
#define WC_CH(C, Y, SH) ({ u32 q_ = ((((C) >> (SH)) & 31) * (Y) + 128) >> 8; (q_ > 31 ? 31 : q_) << (SH); })

#ifdef WC_ROLES_ON
/* the model step's last state, for the model m: the weapon part's colours by the worn item (phase 2: its textures tinted too, and
 * the body weapons': Turk's anchor, found in the body list at his model numbers). Only where the role table is defined (x014.c, the
 * PC, the test): x039.c defines the rest of the data and never calls it */
static inline __attribute__((always_inline)) void wc_apply(u8 *m)
{
    u32 *lt, *e, h, a, t, n, mask, opt[6], i, j, nt, v, x, y, z, c;
    const u8 *r, *o, *b;
    const struct wc_head *wh = WC_HEAD();
    u16 col[11];
    s32 unit = MEMS16(m + 68), k = MEMS16(m + 74), id = MEMS16(m + 70), body = 0;
    if (id == WC_BODY_ID_A || id == WC_BODY_ID_B)
        body = 1;
    if ((u32)unit > 59 || (k <= 0 && !body))
        return;
    t = MEM16(s3_unit_record(unit) + 0x2C) & ITEM_ID_MASK;
    for (r = wh->items; r[0] | r[1]; r += 5 + n) {
        mask = r[1] >> 1;
        for (n = 0; mask; mask &= mask - 1)
            n++;
        if ((u32)(r[0] | (r[1] & 1) << 8) == t)
            break;
    }
    if (!(r[0] | r[1]))
        return;
    mask = r[1] >> 1;
    for (o = r + 5, j = 0; j < 6; j++, mask >>= 1)
        opt[j] = (mask & 1) ? wh->pal[*o++] : 0;
    col[0] = 0;
    col[1] = wh->pal[r[2]];
    col[2] = opt[0] ? opt[0] : col[1];
    col[3] = opt[1] ? opt[1] : col[1];
    col[4] = opt[1] ? opt[1] : col[2];
    col[5] = opt[2] ? opt[2] : col[1];
    col[6] = wh->pal[r[4]];
    col[7] = wh->pal[r[3]];
    col[8] = opt[3] ? opt[3] : col[7];
    col[9] = opt[4] ? opt[4] : col[7];
    col[10] = opt[5] ? opt[5] : col[1];
    lt = (u32 *)MEM32(MEM32(m));
    for (e = body ? (u32 *)lt[0] : (u32 *)lt[k]; e[0] != 0xFFFFFFFF; e += 6) {
        h = e[1] | e[3] << 16;
        for (i = 0; i < e[1] * 3; i++)
            h = (h ^ MEM32(e[0] + 4 * i)) * 16777619u;
        for (i = 0; i < e[3]; i++) {
            h = (h ^ MEM32(e[2] + 20 * i + 12)) * 16777619u;
            h = (h ^ MEM32(e[2] + 20 * i + 16)) * 16777619u;
            h = (h ^ (MEM16(e[4] + 12 * i + 2) << 16 | MEM16(e[4] + 12 * i + 6))) * 16777619u;
            h = (h ^ MEM16(e[4] + 12 * i + 10)) * 16777619u;
        }
        for (j = 0, h >>= 16; j < WC_MODELS && wh->hash[j] != h; j++)
            ;
        b = j == WC_MODELS ? 0 : wc_roles + wh->off[wh->idx[j]];
        if (b && b[0] == e[3]) {
            a = e[4];
            for (b++, n = e[3]; n; b++)
                for (i = (*b & 15) + 1; i && n; i--, n--, a += 12)
                    if (*b >> 4)
                        MEM16(a + 6) = col[*b >> 4];
            /* the textures (the list: count, then step, role << 12 | inverse reference): each texel's brightness against the
             * texture's reference (k, in 1/256, at most 1.3) times the role's colour, as weaponcolour._tint does for the
             * builder's models; the texel copy in VDP1's VRAM (the entry state 3 made for the slot state 8's next call moves
             * the polygon's number to); transparent texels and 0x8000 stay */
            nt = *b++;
            while (nt && (MEM32(0xFFFFFF8C) & 3) == 1)    /* the texture copy of state 4 (1ST's DMA at 0x06016ED4, SH-2 channel 0, started and not waited for) */
                ;
            for (t = wh->t0[j]; nt; nt--, b += 2) {
                t += b[0] >> 4;
                if (!(b[0] & 15))
                    continue;                                 /* (a filler: a step past 15) */
                v = b[0] & 15;
                z = s1st_div(33693, b[1]);                    /* the inverse of the texture's reference brightness (b[1] / 255), * 132.13 */
                a = MEM32(0x06021924) + 8 * (t > 0xC6 ? t + 0x12B : MEMS16(m + 80) + t + 1);
                n = MEM16(a) * MEM16(a + 2);
                a = 0x25C00000 + 8 * MEM16(a + 4);
                for (i = 0; i < n; i++, a += 2) {
                    x = MEM16(a);
                    if (x <= 0x8000)                                  /* (transparent: bit 15 clear; 0x8000 stays) */
                        continue;
                    y = ((x & 31) * 77 + (x >> 5 & 31) * 151 + (x >> 10 & 31) * 28) * z >> 12;
                    if (y > 333)
                        y = 333;
                    c = col[v];
                    x = 0x8000 | WC_CH(c, y, 0) | WC_CH(c, y, 5) | WC_CH(c, y, 10);
                    MEM16(a) = x;
                }
            }
        }
    }
}
#endif
#endif
#endif

#endif

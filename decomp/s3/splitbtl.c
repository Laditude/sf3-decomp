/* Split battles: the continuation record (22 Nov 2026; OPT_SPLIT_BATTLE, docs/SYNC_BATTLES.md "The continuation record").
 *
 * What a battle changes after its set-up, and nothing else (measured on S3 battles 1 and 2, S2 battle 10 and S1 battle
 * 15, emu/split_battle_test.py): per unit the 41 bytes split_next names, the 16 current-stat bytes when a status is on, the
 * turn order (game state +0x2A, +0x2C), the round, the leader and fronts, the camera, the scene-local flags 0x200-0x2FF
 * and the battle's system flags, the joining list, and the variables the battle file names. The unit records,
 * monsters (0x060312A0, 60 x 176) and characters (0x06033BE0, 60 x 176), are rebuilt by the set-up that comes first
 * (deployment, X012 export 8: the same placement, stats and boosts), so only the fields above are written over them.
 * Absent means zero: a kept byte that is zero costs a bit in the unit's bitmap, a non-zero one the bit and itself.
 * Not kept: the random seed (1ST 0x060FFF3C advances with time and nothing depends on its value), gold, play time, the
 * save's own tables (the per-bank flags and rounds: the layer), the map objects (X007 rebuilds them from the records'
 * cells, x007_map_return), the sprite and sound state.
 *
 * Layout (big-endian; bytes):
 *   +0  version (SPLIT_VERSION)     +1  variable count     +2  size (u16)     +4  the battle id (game state +0x18's low
 *   byte: the battle the record is of; 27 Nov 2026, version 2)
 *   game state: round (+0x11F), leader and fronts (+0x100..+0x103), camera (+0x114..+0x117), turn index (+0x2B),
 *     the turn list's length and its entries (ids, one byte each: units 0-0xBB, 60 = the round's end mark)
 *   flags: a bitmap of which of the bytes 0x40-0x5F (flags 0x200-0x2FF) are set (4 bytes), those bytes; one byte of the
 *     system flags (bit 0: 0x10B, bit 1: 0x114)
 *   joining list (0x060C8000, s16 entries: an id, +0x800 when it walks in; -1 ends): its length and its entries, 2 bytes each
 *   the variables: their bytes, in the caller's table's order
 *   characters present, monsters present: a 60-bit map each (8 bytes), then each present unit: a 6-byte bitmap (bit i
 *     for the i-th kept byte, bit 41 for the 16 current-stat bytes +0x85..+0x94) and the bytes the bits name
 * A character is present when +0x98 or +0x99 is set, a monster when its maximum HP (+0x10) is.
 *
 * Built two ways (27 Nov 2026): alone (emu/split_battle_test.py compiles this file with SPLIT_SELF, the functions of their
 * own), or included by decomp/s3/x039.c with OPT_SPLIT_BATTLE (static and inlined into its HELPERs x039_split_cut and
 * x039_split_resume, which X007 calls by address: split.h; sync4b, 27 Nov 2026: in X007 they left no room). */
#ifndef SPLIT_IN_X039
#define SPLIT_SELF
#endif
#include "split.h"


#define SPLIT_GS    ((u8 *)MEM32(0x0602A054))
#define SPLIT_FLAGS ((u8 *)0x06030FA0)
#define SPLIT_CHARS ((u8 *)0x06033BE0)
#define SPLIT_MONS  ((u8 *)0x060312A0)
#define SPLIT_JOIN  ((s16 *)0x060C8000)
#define REC         176
#define NUNIT       60
#define ND          41          /* the kept bytes (split_next); bit ND is the stats block */
#define STAT_FIRST  0x85
#define STAT_N      16
#ifdef SPLIT_SELF
#define SPLIT_FN    __attribute__((noinline, used))
#else
#define SPLIT_FN    static inline __attribute__((always_inline))
#endif
/* No tables (27 Nov 2026): a module's C may have no .rodata (hybrid.py: data outside ORIG sections), so the bitmaps are
 * walked with a running mask (a variable shift would be a call into libgcc, which a module doesn't link) and the kept
 * bytes come from split_next. The record is the same as with the 22 Nov tables. */
#define BIT_STEP(m, b)  do { if (!((m) = (u8)((m) << 1))) { (m) = 1; (b)++; } } while (0)

/* the record bytes a battle changes, in order: +0x01 (the monster's state), +0x45, +0x47 (flags, reinforcement bits), the
 * AI word +0x74-+0x77, the cell +0x7C-+0x7E, facing +0x80-+0x81, HP and MP +0x82-+0x84, AI-controlled, side, group, on
 * the field, barrier +0x96-+0x9A, the statuses and counters +0x9B-+0xAF (41 bytes): the one after o */
static inline __attribute__((always_inline)) s32 split_next(s32 o)
{
    if (o == 0x01) return 0x45;
    if (o == 0x45) return 0x47;
    if (o == 0x47) return 0x74;
    if (o == 0x77) return 0x7C;
    if (o == 0x7E) return 0x80;
    if (o == 0x84) return 0x96;
    return o + 1;
}

static inline __attribute__((always_inline)) u8 *split_units(s32 mon) { return mon ? SPLIT_MONS : SPLIT_CHARS; }

static inline __attribute__((always_inline)) s32 split_present(s32 mon, const u8 *r)
{
    return mon ? (r[0x10] | r[0x11]) != 0 : (r[0x98] | r[0x99]) != 0;
}

/* a status that changes the current stats (+0x85..+0x94) is on: +0x9B-+0xA2, +0xA4, +0xA5, +0xA7-+0xA9, +0xAC (with none
 * the stats are the set-up's: the class's, the level's and the equipment's) */
static inline __attribute__((always_inline)) s32 split_stats_on(const u8 *r)
{
    s32 o;
    for (o = 0x9B; o <= 0xAC; o++)
        if (o != 0xA3 && o != 0xA6 && o != 0xAA && o != 0xAB && r[o]) return 1;
    return 0;
}

SPLIT_FN s32 split_capture(u8 *rec, const SplitVar *vars, s32 nvars)
{
    u8 *p = rec + 5, *g = SPLIT_GS, *q, *map, m;
    s32 i, k, n, mon, v, o;
    rec[0] = SPLIT_VERSION;
    rec[1] = (u8)nvars;
    rec[4] = g[0x19];                                   /* the battle id (s16 +0x18: its low byte) */
    *p++ = g[0x11F];
    for (i = 0; i < 4; i++) *p++ = g[0x100 + i];
    for (i = 0; i < 4; i++) *p++ = g[0x114 + i];
    *p++ = g[0x2B];
    for (n = 0; n < 127 && g[0x2C + 2 * n] != 0xFF; n++) ;
    *p++ = (u8)n;
    for (i = 0; i < n; i++) *p++ = g[0x2D + 2 * i];
    q = p;
    p += 4;
    q[0] = q[1] = q[2] = q[3] = 0;
    for (i = 0, m = 1; i < 32; i++) {
        if (SPLIT_FLAGS[0x40 + i]) {
            *q |= m;
            *p++ = SPLIT_FLAGS[0x40 + i];
        }
        BIT_STEP(m, q);
    }
    *p++ = ((SPLIT_FLAGS[0x21] >> 3) & 1) | (((SPLIT_FLAGS[0x22] >> 4) & 1) << 1);
    for (n = 0; n < 60 && SPLIT_JOIN[n] != -1; n++) ;
    *p++ = (u8)n;
    for (i = 0; i < n; i++) {
        *p++ = (u8)((u16)SPLIT_JOIN[i] >> 8);
        *p++ = (u8)SPLIT_JOIN[i];
    }
    for (v = 0; v < nvars; v++)
        for (i = 0; i < (s32)vars[v].len; i++) *p++ = *(volatile u8 *)(vars[v].addr + i);
    for (mon = 0; mon < 2; mon++) {
        u8 *mp, mm;
        map = p;
        for (i = 0; i < 8; i++) *p++ = 0;
        for (i = 0, mp = map, mm = 1; i < NUNIT; i++, ({ BIT_STEP(mm, mp); })) {
            u8 *r = split_units(mon) + REC * i;
            if (!split_present(mon, r)) continue;
            if (p - rec > SPLIT_REC_MAX - 63) {         /* a unit takes 63 bytes at most: no room, no record */
                rec[0] = 0;
                return -1;
            }
            *mp |= mm;
            q = p;
            p += 6;
            for (k = 0; k < 6; k++) q[k] = 0;
            for (k = 0, o = 0x01, m = 1; k < ND; k++, o = split_next(o)) {
                if (r[o]) {
                    *q |= m;
                    *p++ = r[o];
                }
                BIT_STEP(m, q);
            }
            if (split_stats_on(r)) {                    /* bit ND: q and m are past the 41 bits here */
                *q |= m;
                for (k = 0; k < STAT_N; k++) *p++ = r[STAT_FIRST + k];
            }
        }
    }
    k = (s32)(p - rec);
    rec[2] = (u8)((u32)k >> 8);
    rec[3] = (u8)k;
    n = k;
    return n;
}

SPLIT_FN s32 split_apply(u8 *rec, const SplitVar *vars, s32 nvars)
{
    const u8 *p = rec + 5, *map, *bm;
    u8 *g = SPLIT_GS, m;
    s32 i, k, n, mon, v, total, o;
    if (rec[0] != SPLIT_VERSION || rec[1] != nvars) return -1;
    total = ((s32)rec[2] << 8) | rec[3];
    g[0x11F] = *p++;
    for (i = 0; i < 4; i++) g[0x100 + i] = *p++;
    for (i = 0; i < 4; i++) g[0x114 + i] = *p++;
    g[0x2A] = 0;
    g[0x2B] = *p++;
    n = *p++;
    for (i = 0; i < n; i++) {
        g[0x2C + 2 * i] = 0;
        g[0x2D + 2 * i] = *p++;
    }
    g[0x2C + 2 * n] = 0xFF;
    g[0x2D + 2 * n] = 0xFF;
    map = p;
    p += 4;
    for (i = 0, m = 1; i < 32; i++) {
        SPLIT_FLAGS[0x40 + i] = (*map & m) ? *p++ : 0;
        BIT_STEP(m, map);
    }
    v = *p++;
    SPLIT_FLAGS[0x21] = (SPLIT_FLAGS[0x21] & ~8) | ((v & 1) << 3);
    SPLIT_FLAGS[0x22] = (SPLIT_FLAGS[0x22] & ~0x10) | (((v >> 1) & 1) << 4);
    n = *p++;
    for (i = 0; i < n; i++, p += 2) SPLIT_JOIN[i] = (s16)((p[0] << 8) | p[1]);
    SPLIT_JOIN[n] = -1;
    for (v = 0; v < nvars; v++)
        for (i = 0; i < (s32)vars[v].len; i++) *(volatile u8 *)(vars[v].addr + i) = *p++;
    for (mon = 0; mon < 2; mon++) {
        const u8 *mp;
        u8 mm;
        map = p;
        p += 8;
        for (i = 0, mp = map, mm = 1; i < NUNIT; i++, ({ BIT_STEP(mm, mp); })) {
            u8 *r = split_units(mon) + REC * i;
            if (!(*mp & mm)) continue;
            bm = p;
            p += 6;
            for (k = 0, o = 0x01, m = 1; k < ND; k++, o = split_next(o)) {
                r[o] = (*bm & m) ? *p++ : 0;
                BIT_STEP(m, bm);
            }
            if (*bm & m)                                /* bit ND */
                for (k = 0; k < STAT_N; k++) r[STAT_FIRST + k] = *p++;
        }
    }
    rec[0] = 0;
    return total;
}

#undef REC
#undef NUNIT
#undef ND
#undef STAT_FIRST
#undef STAT_N
#undef BIT_STEP

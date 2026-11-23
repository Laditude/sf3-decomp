/* The unified Definitive save (OPT_SAVE_UNIFIED; docs/SAVE_FORMAT.md section 11, the user's decisions of 23 Nov 2026,
 * rounds 21-23): one layout for every Definitive save, each scenario keeping its own version word (S1 0xF310, S2 0xF321,
 * S3 0xF331, the PD's Special Battle games 0xF332), compacted, not compressed: every field that is static disc data or
 * that the stat recompute writes is left out and rebuilt on load. The model, the census against the user's saves and
 * the builder's sizes: tools/save_unified.py (keep the two equal).
 *
 *   +0x0000  S3's layout as it is: the head (size - 8, the byte sum from +8, the word), the game state (0x1A0), the
 *            flags (0x200), the depot and deals (0x100 each), the friendship (0x6EA), 2 spare, the 60 monster records
 *            (0x2940, verbatim: a battle save's enemies)
 *   +0x35D8  60 character records of 83 bytes: each record's kept and battle bytes and its sex, in record order (su_runs)
 *   +0x494C  the mark, 32 bytes: "SF3D", format 1, layout 1, the scenario (the word's digit), bits (0 a battle save),
 *            8 Extension steps and 16 bytes of content bits (all 0 until those are built)
 *   +0x496C  the leader's name (14: the file menu's row and the directory comment), then the heroes' names (0, 7, 20:
 *            14 each; the only names a player gives)
 *   +0x49A4  the build's blocks (none yet: SU_BLOCK_BYTES): 18,852 bytes, 326 internal-memory blocks (S3's 421)
 *
 * Left out of each record (93 bytes) and rebuilt on load (su_load): +0x19-+0x23 (the class row's), the name (the text's, message 0x13A + id, as X033's new
 * game writes it; a hero's from the save), the specials +0x38-+0x43 (the class row's, for
 * each weapon skill's levels: x033_weapon_skill's rule), the class row's block +0x4E-+0x61, the zero fields (+0x44,
 * +0x46, +0x48-+0x4D, +0x72, +0x73, +0x7F, +0x9A, +0xAD) and, by X002's recompute, +0x2A, +0x2B, +0x85-+0x94, +0xA6,
 * +0xAA, +0xAB, +0xAE. The class rows come from X033's file (id 0x1DF, the active bank's build after X002's load has
 * switched the bank), read into the save buffer once its records are in RAM. Sex (+0x0F) is static too but kept: a
 * bank's X033 build holds only its own scenario's start rows (S1's 21: banks_build.py), so in the S1 and S2 banks
 * characters 21-59 have no start row to rebuild it from (their sex comes from S3's new game, run first).
 * An original S3 file (24,344 bytes, no mark) still loads as it is; an original S1 or S2 file (its own layout) is refused
 * in the list until the conversions are built (SAVE_FORMAT.md 11.3). */
#ifndef SAVE_UNIFIED_H
#define SAVE_UNIFIED_H

#define SU_S3_BYTES     0x5F18                          /* the original S3 layout */
#define SU_CHARS_AT     0x35D8                          /* the character records (S3's place) */
#define SU_REC          0xB0
#define SU_CREC         83                              /* a record's kept and battle bytes, and its sex */
#define SU_C_LEVEL      4                               /* +0x13 in the 83 bytes (the file menu's reads) */
#define SU_C_CLASS      50                              /* +0x78 */
#define SU_MARK_AT      (SU_CHARS_AT + 60 * SU_CREC)    /* 0x494C */
#define SU_MARK         0x53463344                      /* "SF3D" */
#define SU_FORMAT       1
#define SU_LAYOUT       1                               /* the unified layout, 60 characters */
#define SU_NAME         14                              /* a name's bytes (+14 is always 0) */
#define SU_LEADER_AT    (SU_MARK_AT + 32)
#define SU_HERO_AT      (SU_LEADER_AT + SU_NAME)        /* characters 0, 7, 20 */
#define SU_BLOCKS_AT    (SU_HERO_AT + 3 * SU_NAME)      /* 0x49A4 */
#ifndef SU_BLOCK_BYTES
#define SU_BLOCK_BYTES  0                               /* the build's blocks (campaign, continuation): not yet */
#endif
#define SU_BYTES        (SU_BLOCKS_AT + SU_BLOCK_BYTES) /* the file: 18,852 bytes */
#define SU_BLOCKS       ((SU_BYTES + 30 + 57) / 58)     /* internal memory's blocks for it: a 30-byte entry, 2 bytes a
                                                           block in its list, 58 of each 64 (S3's 24,344: 421) */
#define SU_X033         0x1DF                           /* X033's file (the bank's build through its swap) */
#define SU_X033_FROM    0x1000                          /* read from here (a sector): the class rows at +0x30 */
#define SU_X033_ROWS    (0x06079030 - 0x06078000 - SU_X033_FROM)   /* X033's CLASS_ROWS: 123-byte rows, 0xFF ends */
#define SU_X033_BYTES   (0x0607D4E6 - 0x06078000 - SU_X033_FROM)   /* to START_FORCE (not needed: sex is kept) */

#define SU_X002_SAVE    CALLF(0x0602A168, s32, (u8 *))  /* X002 export 30: the game into the buffer, S3's layout */
#define SU_X002_LOAD    CALLF(0x0602A174, s32, (u8 *))  /* export 31: the buffer (S3's layout) into the game */
#define SU_RECORD       CALLF(0x0602A084, u8 *, (s32))  /* export 11: a character's record */
#define SU_RECOMPUTE    CALLF(0x0602A1B0, void, (s32))  /* export 36: the current stats recomputed */
#define SU_FLAG         CALLF(0x0602A090, s32, (u32))   /* export 12 */
#define SU_DECODE       CALLF(0x06036974, s32, (u32, u16 *))   /* X003 export 31: a message decoded into codes */
#define SU_LOAD_AT      CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* 1ST: part of a file loaded now */

#define SU_MEMCPY       CALLF(0x06020F08, void, (void *, const void *, u32))   /* 1ST's library: memcpy, memset */
#define SU_MEMSET       CALLF(0x06020EB4, void *, (void *, s32, u32))


/* The helpers live in X039 (decomp/s3/x039.c, HELPER() in the dead tails of pcm_feed_a's and pcm_channel_open's slots):
 * X039 is loaded by x002_main before any scene and stays (measured 23 Nov 2026, SAVE_FORMAT.md 11.5: written by nothing
 * from its load through the title, the file menu and a new game), so it is there whenever X032 runs, the PD's X032 too;
 * X032 has no packed room for them (its free bytes are pieces of 84 at most once its own changes are in). Keep the
 * addresses equal to x039.c's HELPER marks */
#define SU_AT_SAVE      0x060C141C
#define SU_AT_RUNS      0x060C1530
#define SU_AT_FIX       0x060C15A8
#define SU_AT_LOAD      0x060C2DB0
#define SU_AT_FIX_ROW   0x060C2EB0
#define SU_AT_PREFIX    0x060C1650
#define SU_AT_SUM_ADD   0x060C16A0
#ifdef SU_HELPERS                                       /* X039: the helpers' own C */
void su_runs(u8 *rec, u8 *cmp, s32 pack);
void su_fix(s32 c, u8 *buf, u8 *names);
void su_fix_row(s32 c, u8 *r, u8 *buf);
void su_prefix(u8 *name, s32 n, s32 orig);
u32 su_sum_add(const u8 *s);
#else                                                   /* X032: by address */
#define su_save         CALLF(SU_AT_SAVE, s32, (u8 *))
#define su_load         CALLF(SU_AT_LOAD, s32, (u8 *))
#define su_prefix       CALLF(SU_AT_PREFIX, void, (u8 *, s32, s32))
#define su_sum_add      CALLF(SU_AT_SUM_ADD, u32, (const u8 *))
#endif

/* a file in the save buffer in the unified layout (an original S3 file has character 28's item words 3 and 4 there) */
static inline __attribute__((always_inline)) s32 su_is_unified(const u8 *s)
{
    return MEM32(s + SU_MARK_AT) == SU_MARK;
}

/* an original S1 or S2 file (their own layouts), which the unified build's X002 would read as S3's: refused for now */
#define SU_REFUSED(s)   ((MEM32((s) + 8) >> 4) - 0xF31 <= 1 && !su_is_unified(s))

/* the Definitive's own sum for the PD's Special Battle saves (SF3_PREM_nn, word 0xF332; round 22: the original PD
 * refuses them): the byte sum from +8 plus "SF3D", for a unified file of that word only; an original SF3_PREM file
 * (no mark) keeps the original's sum, so the Definitive still reads it, and the original PD finds a unified one's sum
 * wrong (its broken entry) */
#define SU_SUM_ADD(s)   su_sum_add(s)                   /* (X039: X032's own room is short) */
#define SU_SUM_ADD_BODY(s) (MEM32((s) + 8) == 0xF332 && su_is_unified(s) ? SU_MARK : 0)

#ifdef SU_HELPERS                                       /* the helpers' bodies (X039) */
/* su_prefix: a file name's prefix into NAME (stage c, names by game; SAVE_FORMAT.md 11.1.1): ORIG 0 the Definitive's
 * "SF3DEF", 1 the originals' "SFORCE3", then the scenario digit N (none for 0: every scenario's), ended. A byte at a
 * time (no string: the modules link no .rodata) */
static inline __attribute__((always_inline)) void su_prefix_body(u8 *name, s32 n, s32 orig)
{
    u8 *p = name;
    *p++ = 'S';
    *p++ = 'F';
    if (orig) {
        *p++ = 'O'; *p++ = 'R'; *p++ = 'C'; *p++ = 'E'; *p++ = '3';
    } else {
        *p++ = '3'; *p++ = 'D'; *p++ = 'E'; *p++ = 'F';
    }
    if (n) *p++ = n + '0';
    *p = 0;
}

/* su_runs: one record's kept and battle bytes and its sex (SAVE_FORMAT.md section 2 and 11.1: the bits of the six words
 * below, byte o of the record bit o) between the record and its 83 bytes: PACK 1 into cmp, 0 out of it. The words go through the stack, a
 * bit at a time (no variable shift: the SH-2's needs a libgcc helper the modules don't link) */
static inline __attribute__((always_inline)) void su_runs_body(u8 *rec, u8 *cmp, s32 pack)
{
    u32 bm[6], w = 0;
    s32 o;
    bm[0] = 0x01FF8000; __asm__("" ::: "memory");       /* (stores, not a .rodata block) */
    bm[1] = 0x00FFF3F0; __asm__("" ::: "memory");
    bm[2] = 0x000000A0; __asm__("" ::: "memory");
    bm[3] = 0x7FF3FFFC; __asm__("" ::: "memory");
    bm[4] = 0xFBE0001F; __asm__("" ::: "memory");
    bm[5] = 0x000093BF; __asm__("" ::: "memory");
    for (o = 0; o < SU_REC; o++, w >>= 1) {
        if (!(o & 31)) w = bm[o >> 5];
        if (w & 1) {
            if (pack) *cmp++ = rec[o];
            else rec[o] = *cmp++;
        }
    }
}

/* su_save: the game saved into buf (X002 export 30, S3's layout for every word with the option) and packed: the
 * leader's and the heroes' names kept, each record's 93 bytes after the first 0x35D8 (in place: each lands at or below
 * where it was read), the mark, the names. X002's result (-1: a word it doesn't know, nothing packed) */
static inline __attribute__((always_inline)) s32 su_save_body(u8 *buf)
{
    u8 names[4 * SU_NAME], *d = buf + SU_CHARS_AT;
    s32 res = SU_X002_SAVE(buf), c;
    if (res) return res;
    SU_MEMCPY(names, d + SU_REC * buf[12 + 0x100], SU_NAME);   /* the leader (one of the 60) */
    SU_MEMCPY(names + SU_NAME, d, SU_NAME);
    SU_MEMCPY(names + 2 * SU_NAME, d + SU_REC * 7, SU_NAME);
    SU_MEMCPY(names + 3 * SU_NAME, d + SU_REC * 20, SU_NAME);
    for (c = 0; c < 60; c++) su_runs(buf + SU_CHARS_AT + SU_REC * c, d + SU_CREC * c, 1);
    d = buf + SU_MARK_AT;
    SU_MEMSET(d, 0, 32);
    MEM32(d) = SU_MARK;
    d[4] = SU_FORMAT;
    d[5] = SU_LAYOUT;
    d[6] = (MEM32(buf + 8) >> 4) & 15;                  /* the scenario */
    d[7] = SU_FLAG(0x103) ? 1 : 0;                      /* a battle save */
    SU_MEMCPY(d + 32, names, 4 * SU_NAME);
    return 0;
}

/* su_load: a file in buf loaded into the game: an original S3 file as it is (X002 export 31); a unified one unpacked
 * into S3's layout in place, from the last record down (each record's 93 bytes to the stack first: the record's place
 * covers its own 93 and later ones only), loaded, then each character's left-out bytes rebuilt (su_fix) from X033's
 * class rows and start force, read into the buffer. X002's result */
static inline __attribute__((always_inline)) s32 su_load_body(u8 *buf)
{
    u8 names[4 * SU_NAME], tmp[SU_CREC], *r;
    s32 res, c;
    if (!su_is_unified(buf)) return SU_X002_LOAD(buf);
    SU_MEMCPY(names, buf + SU_LEADER_AT, 4 * SU_NAME);
    for (c = 59; c >= 0; c--) {
        SU_MEMCPY(tmp, buf + SU_CHARS_AT + SU_CREC * c, SU_CREC);
        r = buf + SU_CHARS_AT + SU_REC * c;
        SU_MEMSET(r, 0, SU_REC);
        su_runs(r, tmp, 0);
    }
    res = SU_X002_LOAD(buf);
    SU_LOAD_AT(SU_X033, (u32)buf, SU_X033_FROM, SU_X033_BYTES);
    for (c = 0; c < 60; c++) su_fix(c, buf, names);
    return res;
}

/* su_fix: character c's left-out bytes: its name (a hero's from the save, else the text's, message 0x13A + c, as X033's
 * new game writes it), then su_fix_row, then its stats recomputed (X002 export 36: +0x2A, +0x2B, +0x85-+0x94, +0xA6,
 * +0xAA, +0xAB, +0xAE) */
static inline __attribute__((always_inline)) void su_fix_body(s32 c, u8 *buf, u8 *names)
{
    u8 *r = SU_RECORD(c);
    u16 txt[16];
    s32 k = c == 0 ? 1 : c == 7 ? 2 : c == 20 ? 3 : 0, o;
    if (k) {
        SU_MEMCPY(r, names + k * SU_NAME, SU_NAME);
    } else {
        SU_DECODE(c + 0x13A, txt);
        for (o = 0; o <= 13; o++) {
            r[o] = txt[o];
            if (!txt[o]) break;
        }
    }
    su_fix_row(c, r, buf);
    SU_RECOMPUTE(c);
}

/* su_fix_row: the character's class row (none: nothing): +0x19-+0x23 from the row's +0x5C-+0x66, +0x4E-+0x61 from the
 * row's +0x67-+0x7A, the specials of each weapon skill up to its level (x033_weapon_skill's rule: the row's slot j of the
 * skill's type, +0x38 + 3 j + level - 1 from the row's +0x4E + 3 j + level - 1) */
static inline __attribute__((always_inline)) void su_fix_row_body(s32 c, u8 *r, u8 *buf)
{
    u8 *w;
    s32 k, j, l, t;
    for (w = buf + SU_X033_ROWS; w[0] != c || w[1] != r[0x78]; w += 123)
        if (w[0] == 0xFF) return;
    SU_MEMCPY(r + 0x19, w + 0x5C, 11);                 /* turns, HP and MP regeneration, the 8 resistances (set-class's) */
    SU_MEMCPY(r + 0x4E, w + 0x67, 20);
    for (k = 0; k < 4; k++) {
        t = r[0x62 + 4 * k];
        for (j = 0; j < 4 && w[0x73 + j] != t; j++);
        if (j == 4) continue;
        for (l = 0; l < r[0x63 + 4 * k] && l < 3; l++) r[0x38 + 3 * j + l] = w[0x4E + 3 * j + l];
    }
}

#endif                                                  /* SU_HELPERS */

#endif

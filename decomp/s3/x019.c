/* X019 (S3 V1.001, base 0x060A0000, file 0x1D5, 19,872 bytes): the monster records and the extra deployment. X012
 * loads it at a battle's start and, for each placement table, calls exports 1 and 2 after its own deployment (X012
 * 0x06074BF8, with its next monster id 0x0607FF30). Slot 0 is the records' address (0x060A0EB0: 76-byte rows by
 * monster id, which X012 export 70 copies into a unit), slots 1 and 2 jump to the exports, then the debug labels
 * "D01"-"D04". The code is 0x060A0034-0x060A0EB0, the records after it. Debug lines (1ST's text layer) only with story
 * flag 0x11E. 9 functions, all in C. */
#include "sf3.h"
#include "banks.h"         /* BANK_S3_RULES: S3's battle-id rules with per-bank battle numbering */

/* 1ST */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_text_cell      CALLF(FN1ST(0x06013C7C), u32, (s32, s32))     /* the debug text layer's cell (x, y) */
#define s1st_print_str      CALLF(FN1ST(0x0600D298), void, (u32, u32))    /* an ASCII string into text cells */
#define s1st_print_hex      CALLF(FN1ST(0x0600D2B4), void, (u32, u32))    /* a number in hex there, right-aligned */

/* X002 (0x0602A000) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag           CALLF(0x0602A090, s32, (u32))          /* export 12: a story flag */
#define x002_flag_byte      CALLF(0x0602A0C0, u32, (u32))          /* export 16: the flag byte holding flag f */
#define x002_members        CALLF(0x0602A0F0, s32, (s32, s16 *))   /* export 20: the force listed (mode, out): count */
#define x002_nibble         CALLF(0x0602A0FC, u32, (u32))          /* export 21: a 4-bit field (the force at 4 x id) */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))         /* export 36: a unit's current stats recomputed */
#define x002_item           CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row */

/* X012 (battle set-up, 0x06070000) */
#define x012_monster_init   CALLF(0x06070348, void, (s32, s32))    /* export 70: a unit from a monster's row (unit, id) */
#define x012_clear_status   CALLF(0x06070354, u8 *, (s32))         /* export 71: its status bytes cleared */
#define x012_ai_byte3       CALLF(0x06070360, u32 *, (s32, s32))   /* export 72: its AI word's byte 3 set */
#define x012_tile_is_free   CALLF(0x0607036C, s32, (s32, s32))     /* export 73: no live unit of the front on (x, y) */

#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +24 the battle */
#define BATTLE              (BANK_S3_RULES ? *(s16 *)(GS + 24) : -1)   /* S3's rules by battle id (98, 108): -1 in another bank with OPT_BANK_BATTLES */
#define TABLES              (*(u8 ***)MEM32(0x0605E024))   /* the battle file's placement tables (1-5) */
#define S_D01               0x060A0024              /* "D01": no stored ally for the spot */
#define S_D02               0x060A0028              /* "D02": no room left */
#define S_D04               0x060A002C              /* "D04": no free record */
#define S_D03               0x060A0030              /* "D03": its cell taken */
#define S_ERR_HAICHI        0x060A0A18              /* "ERR HAICHI": no placement table */
#define S_ERR_CHRNO         0x060A0A24              /* "ERR CHRNO": no free record */
#define DEBUG_TEXT(s, y, n) do { if (x002_flag(0x11E)) { s1st_print_str((s), s1st_text_cell(10, (y))); \
                                                         s1st_frame_wait(n); } } while (0)
#define DEBUG_HEX(v, y)     do { if (x002_flag(0x11E)) { s1st_print_hex((v), s1st_text_cell(10, (y))); \
                                                         s1st_frame_wait(10); } } while (0)

/* a placement table's row (52 bytes): +10 the monster (0xB7 "Ally Dragon", 0xBC "Monster", -1 a member's place),
 * +12 x (-1 none), +14 y, +23 bits 0-6 its kind (4: kept for battle 108), +26 the facing (top 3 bits) */
#define ROW_MON(r)          (*(s16 *)((r) + 10))
#define ROW_X(r)            (*(s16 *)((r) + 12))
#define ROW_Y(r)            (*(s16 *)((r) + 14))

/* OPT_FIX_KRAKEN_SLOW (options.h): records 0xA4 Dark Kraken and 0xCA Tentacle Arm take Slow and Support (+0x3E, +0x3F;
 * 0 and 0 on the disc) at 20 % (here, before the functions: data, no function's text) */
#if OPT_FIX_KRAKEN_SLOW && !OPT_WIDE_MONSTER_IDS      /* with the Extension the rows are the battle's bank: the fix is in the bank file
                                                       (tools/data/monsters.py bank_rows) */
DATA_AT(0x060A3F9E) const u8 x019_kraken_slow_a4[2] = { 20, 20 };     /* 0x060A0EB0 + 76 x 0xA4 + 0x3E */
DATA_AT(0x060A4AE6) const u8 x019_kraken_slow_ca[2] = { 20, 20 };     /* 0x060A0EB0 + 76 x 0xCA + 0x3E */
#endif

/* OPT_ENEMY_CRITICALS (options.h): the records with four blank specials get Critical Hit; the lines are made from the disc
 * (tools/decomp/enemy_criticals_gen.py). With the Extension the rows are the battle's bank, which has it (monsters.bank_rows) */
#if OPT_ENEMY_CRITICALS && !OPT_WIDE_MONSTER_IDS
#include "x019_crit.h"
#endif

ORIG(0x060A05B8) s32 x019_first_table(void);
ORIG(0x060A05E8) s32 x019_table_pick(s16 k);
ORIG(0x060A0618) u8 *x019_table(s16 k);
ORIG(0x060A0640) void x019_unit_init(u8 *rec);
ORIG(0x060A06E8) void x019_extra(s16 k, s16 *pid);
ORIG(0x060A0E68) s32 x019_force2_count(void);

/* a placed unit's record finished: the hand items' +6 and +7 taken off +20 and +21 (not below 0), the items' bit 13
 * set, its cell and facing from the row, +0x96 and +0x97 cleared, its current stats (x019_unit_init) */
#define PLACE(rec, row) do {                                                        \
        for (j = 0; j <= 1; j++) {                                                  \
            it = x002_item(*(s16 *)((rec) + 44 + 2 * j));                           \
            v = (rec)[20] - (s8)it[6];                                              \
            (rec)[20] = v < 0 ? 0 : v;                                              \
            v = (rec)[21] - (s8)it[7];                                              \
            (rec)[21] = v < 0 ? 0 : v;                                              \
        }                                                                           \
        for (j = 0; j <= 3; j++)                                                    \
            if (*(s16 *)((rec) + 48 + 2 * j)) *(s16 *)((rec) + 48 + 2 * j) |= 0x2000; \
        (rec)[0x7C] = ROW_X(row);                                                   \
        (rec)[0x7E] = ROW_Y(row);                                                   \
        (rec)[0x7D] = 0;                                                            \
        *(s16 *)((rec) + 0x80) = ((row)[26] >> 5) << 13;                            \
        (rec)[0x96] = 0;                                                            \
        (rec)[0x97] = 0;                                                            \
        x019_unit_init(rec);                                                        \
    } while (0)

/* export 1, the "Ally Dragon" spots (monster 0xB7) of table k: each takes the next stored ally (flag byte 0xE80 + 8 n)
 * while room = 12 - Julian's active members (force 3, X002 export 20 mode 5) lasts, a kind-4 spot only in battle 108
 * (with room above 1; elsewhere, or with no room, the first stored ally); the ally's record is the first unit
 * 0x80-0xBB holding monster 0xB7 on the field. No ally or its cell taken: a plain 0xB7, kept off the field (+0x98,
 * +0x99, HP 0), as is a kind-4 spot with room outside battle 108; others join the table (+0x98 k, +0x99 1, +15 the
 * order from 0x80). In battle 98 the extra monsters (x019_extra) come first. (Ends with whatever r0 holds; X012 ignores
 * it.) */
ORIG(0x060A0034) void x019_allies(s16 k, s16 *pid)
{
    s16 ids[62], i, cnt, c, mid, unit, j;
    s32 n, m, room, kind, v;
    u8 *t, *row, *rec, *it;

    if (BATTLE == 98) x019_extra(k, pid);
    n = 0;
    m = 0;
    cnt = x002_members(5, ids);
    for (i = 0, c = 0; i < cnt; i++) {
        v = x002_nibble(ids[i] * 4);
        if (!(v & 8) && (v & 7) == 3) c++;
    }
    room = (s16)(12 - c);
    if (room < 0) room = 0;
    if (x002_flag(0x11E)) {
        s1st_print_hex(room, s1st_text_cell(10, 14));
        s1st_frame_wait(10);
    }
    t = x019_table(k);
    if (!t) return;
    for (i = 0; i < *(s16 *)t; i++) {
        row = t + i * 52;
        if (ROW_MON(row) != 0xB7 || ROW_X(row) == -1) continue;
        kind = row[23] & 0x7F;
        if (kind == 4) {
            if (room && (BATTLE != 108 || room <= 1)) goto plain;
            if (BATTLE == 108 && room > 1)
                mid = x002_flag_byte(n * 8 + 0xE80);
            else
                mid = x002_flag_byte(0xE80);
            if (!mid) goto plain;
        } else if (n < room) {
            mid = x002_flag_byte(n * 8 + 0xE80);
            if (!mid) {
                DEBUG_TEXT(S_D01, 11, 10);
                goto plain;
            }
        } else {
            DEBUG_TEXT(S_D02, 11, 10);
            goto plain;
        }
        unit = -1;
        goto search;
    plain:
        mid = 0xB7;
        unit = -1;
    search:
        for (j = 0; j <= 59; j++) {
            rec = x002_record(0x80 + j);
            if (MON_LEGACY(rec) == 0xB7 && rec[0x99]) {
                unit = 0x80 + j;
                break;
            }
        }
        if (unit == -1) {
            DEBUG_TEXT(S_D04, 11, 10);
            continue;
        }
        row = t + i * 52;
        if (!(s16)x012_tile_is_free(ROW_X(row), ROW_Y(row))) {
            rec = x002_record(unit);
            if (rec[0x7C] != ROW_X(row) || rec[0x7E] != ROW_Y(row)) {
                DEBUG_TEXT(S_D03, 11, 10);
                mid = 0xB7;
            }
        }
        x012_monster_init(unit, mid);
        rec = x002_record(unit);
        row = t + i * 52;
        PLACE(rec, row);
        if ((kind == 4 && room > 0 && BATTLE != 108) || mid == 0xB7) {
            rec[0x98] = 0;
            rec[0x99] = 0;
            *(s16 *)(rec + 0x82) = 0;
        } else {
            rec[0x98] = k;
            rec[0x99] = 1;
            rec[15] = m - 128;
            m = (s16)(m + 1);
        }
        x012_clear_status(unit);
        x002_recompute(unit);
        x012_ai_byte3(unit, 0xFF);
        n = (s16)(n + 1);
    }
}

/* the number of the first battle-file placement table that exists (1-4), 0 none */
ORIG(0x060A05B8) s32 x019_first_table(void)
{
    u32 *t = *(u32 **)MEM32(0x0605E024);
    s16 i;

    for (i = 0; i <= 3; i++)
        if (t[i]) return (s16)(i + 1);
    return 0;
}

/* table k, or 5 for the first one after story flag 0x244 */
ORIG(0x060A05E8) s32 x019_table_pick(s16 k)
{
    if (k == (s16)x019_first_table() && x002_flag(0x244)) k = 5;
    return k;
}

/* placement table k (x019_table_pick) of the battle file: a count, then 52-byte rows */
ORIG(0x060A0618) u8 *x019_table(s16 k)
{
    u8 **t = TABLES;

    return t[x019_table_pick(k) - 1];
}

/* a unit's current stats from its maximums: HP (at least 1) +16 to +0x82, MP +18 to +0x84, +20..+27 to +0x85..+0x8C,
 * the eight bytes +28.. to +0x8D.. */
ORIG(0x060A0640) void x019_unit_init(u8 *rec)
{
    s16 i;

    if (*(s16 *)(rec + 16) <= 0) *(s16 *)(rec + 16) = 1;
    *(s16 *)(rec + 0x82) = *(s16 *)(rec + 16);
    rec[0x84] = rec[18];
    rec[0x85] = rec[20];
    rec[0x86] = rec[21];
    rec[0x87] = rec[22];
    rec[0x88] = rec[23];
    rec[0x89] = rec[24];
    rec[0x8A] = rec[25];
    rec[0x8B] = rec[26];
    rec[0x8C] = rec[27];
    for (i = 0; i <= 7; i++)
        rec[0x8D + i] = rec[28 + i];
}

/* battle 98's extra monsters: while room = 12 - the force's size (X002 export 20 mode 1) lasts, the members' places
 * of table k (rows of monster -1) after the first (force size) ones, on free cells: the next stored ally (flag byte
 * 0xE80 + 8 n; none: a plain 0xB7, kept off the field) as unit *pid (counted up, at most 0xBB); then plain 0xB7 units
 * off the field up to six in all */
ORIG(0x060A06E8) void x019_extra(s16 k, s16 *pid)
{
    s32 n = 0, m = 0, cnt, room, j, v;
    s16 i, used = 0, mid;
    u8 *t, *row, *rec, *it;

    cnt = (s16)x002_members(1, 0);
    room = (s16)(12 - cnt);
    if (room < 0) room = 0;
    t = x019_table(k);
    if (!t || room <= 0) return;
    for (i = 0; i < *(s16 *)t; i++) {
        row = t + i * 52;
        if (ROW_MON(row) != -1 || ROW_X(row) == -1) continue;
        used++;
        if (!(used > cnt)) continue;
        if (!(s16)x012_tile_is_free(ROW_X(row), ROW_Y(row))) continue;
        mid = x002_flag_byte(n * 8 + 0xE80);
        if (!mid) mid = 0xB7;
        x012_monster_init(*pid, mid);
        rec = x002_record(*pid);
        row = t + i * 52;
        PLACE(rec, row);
        if (mid == 0xB7) {
            rec[0x98] = 0;
            rec[0x99] = 0;
            *(s16 *)(rec + 0x82) = 0;
        } else {
            rec[0x98] = k;
            rec[0x99] = 1;
            rec[15] = m - 128;
            m = (s16)(m + 1);
        }
        x012_clear_status(*pid);
        x002_recompute(*pid);
        x012_ai_byte3(*pid, 0xFF);
        ++*pid;
        n = (s16)(n + 1);
        if (*pid > 0xBB) break;
    }
    if (n > 5) return;
    for (i = n; ; ) {
        x012_monster_init(*pid, 0xB7);
        rec = x002_record(*pid);
        rec[0x98] = 0;
        rec[0x99] = 0;
        *(s16 *)(rec + 0x82) = 0;
        x012_clear_status(*pid);
        rec[0x96] = 0;
        rec[0x97] = 0;
        x019_unit_init(rec);
        rec[0x7C] = 0;
        rec[0x7E] = 0;
        rec[0x7D] = 0;
        x002_recompute(*pid);
        x012_ai_byte3(*pid, 0xFF);
        if (++*pid > 0xBB) return;
        if (++i > 5) return;
    }
}

/* export 2, the "Monster" spots (monster 0xBC) of table k: as export 1 with Medion's force (characters 20-39 in force
 * 2: room = 12 - their number), the stored monsters in flag bytes 0x180 + 8 n, a kind-4 spot in battle 108 only with
 * room above 3, and the unit the first 0x80-0xBB record holding monster 0xBC on the field. No table: "ERR HAICHI", no
 * record: "ERR CHRNO" (debug). The monster's id and, kept off the field, the unit printed in debug mode */
ORIG(0x060A0A30) void x019_monsters(s16 k, s16 *pid)
{
    s32 n = 0, m = 0, room, kind, v;
    s16 i, j, mid, unit;
    u8 *t, *row, *rec, *it;

    room = (s16)(12 - (s16)x019_force2_count());
    if (room < 0) room = 0;
    t = x019_table(k);
    if (!t) {
        DEBUG_TEXT(S_ERR_HAICHI, 10, 30);
        return;
    }
    for (i = 0; i < *(s16 *)t; i++) {
        row = t + i * 52;
        if (ROW_MON(row) != 0xBC || ROW_X(row) == -1) continue;
        kind = row[23] & 0x7F;
        if (kind == 4) {
            if (room && (BATTLE != 108 || room <= 3)) goto plain;
            if (BATTLE == 108 && room > 3)
                mid = x002_flag_byte(n * 8 + 0x180);
            else
                mid = x002_flag_byte(0x180);
        } else if (n < room)
            mid = x002_flag_byte(n * 8 + 0x180);
        else
            goto plain;
        if (mid) {
            unit = -1;
            goto search;
        }
    plain:
        mid = 0xBC;
        unit = -1;
    search:
        for (j = 0; j <= 59; j++) {
            rec = x002_record(0x80 + j);
            if (MON_LEGACY(rec) == 0xBC && rec[0x99]) {
                unit = 0x80 + j;
                break;
            }
        }
        if (unit == -1) {
            DEBUG_TEXT(S_ERR_CHRNO, 10, 30);
            continue;
        }
        row = t + i * 52;
        if (!(s16)x012_tile_is_free(ROW_X(row), ROW_Y(row))) {
            rec = x002_record(unit);
            if (rec[0x7C] != ROW_X(row) || rec[0x7E] != ROW_Y(row)) mid = 0xBC;
        }
        x012_monster_init(unit, mid);
        rec = x002_record(unit);
        row = t + i * 52;
        PLACE(rec, row);
        DEBUG_HEX(mid, 11);
        if ((kind == 4 && room > 0 && BATTLE != 108) || mid == 0xBC) {
            DEBUG_HEX(unit, 12);
            rec[0x98] = 0;
            rec[0x99] = 0;
            *(s16 *)(rec + 0x82) = 0;
        } else {
            rec[0x98] = k;
            rec[0x99] = 1;
            rec[15] = m - 128;
            m = (s16)(m + 1);
        }
        x012_clear_status(unit);
        x002_recompute(unit);
        x012_ai_byte3(unit, 0xFF);
        n = (s16)(n + 1);
    }
}

/* the characters 20-39 in force 2 (X002 export 21's nibble & 7) */
ORIG(0x060A0E68) s32 x019_force2_count(void)
{
    s16 id, n = 0;

    for (id = 20; id <= 39; id++)
        if ((x002_nibble(id * 4) & 7) == 2) n++;
    return n;
}

/* *p = -1; 0 (nothing refers to it) */
ORIG(0x060A0EA8) s32 x019_EA8(s16 *p)
{
    *p = -1;
    return 0;
}

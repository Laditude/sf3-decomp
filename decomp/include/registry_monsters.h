/* registry_monsters.h: the monster id's width (docs/WIDE_MONSTER_IDS.md; the Extension "Extended monster list", the
 * switch OPT_WIDE_MONSTER_IDS in options.h). Written by hand, not generated.
 *
 * A unit record is 0xB0 bytes and +0x78 is one byte with two meanings: a character's class, a monster's monster id (the
 * original's 0-0xD3). The wide id does not widen that byte: the record's free halfword +0x72 (no code, C or binary, reads
 * or writes it: WIDE_MONSTER_IDS.md 3.1) holds the monster's BASE type id (the type whose name, look, sounds, portrait and
 * categories it has; section 9 there), and +0x78 stays the LEGACY id, the byte every class rule, special case and scene
 * compare reads, so that code keeps its meaning (3.3).
 *
 * With the switch off (always, for now) every accessor below expands to the original's expression, `r[0x78]`, so a file
 * that includes this header compiles to the same bytes: docs/WIDE_MONSTER_IDS.md section 5, phase 1.
 *
 *   MON_ID(r)      the id the look tables are keyed by: the base type's. r is a unit record (u8 *).
 *   MON_LEGACY(r)  the legacy byte (+0x78): what class tiers, the special-case compares and the scenes read.
 *   MON_WIDE(r)    the raw halfword at +0x72 (0 = not set; the unit is its legacy id).
 */
#ifndef REGISTRY_MONSTERS_H
#define REGISTRY_MONSTERS_H

#include "sf3.h"

/* the record's fields (the unit record's other offsets are in registry_chars.h) */
#define REC_MON_WIDE            0x72   /* u16: the base type id; 0 = not set (free in every original build) */
#define REC_MON_LEGACY          0x78   /* u8: a character's class; a monster's legacy id (the original's monster id) */

/* how many ids a placement can name: the original's S3 and PD monster ids 0-0xD3 (212 rows in X019's table), or the
 * Extension's limit (the user's choice of 14 Nov 2026: 1024; the id is a u16, so any count to 0xFFFF works) */
#define MON_COUNT_REFERENCE     212
#define MON_COUNT_WIDE          1024
#define MON_COUNT               (OPT_WIDE_MONSTER_IDS ? MON_COUNT_WIDE : MON_COUNT_REFERENCE)

/* the placement slot's first halfword (BATTLE_TABLES.md: an s16) and X019's placement rows: values that are not monster
 * ids; a type id never takes one of these (the master table's lint) */
#define MON_SLOT_FORCE_MEMBER   (-1)   /* the force member's position */
#define MON_SLOT_PLACEHOLDER    (-2)   /* never compared */
#define MON_SLOT_OVERRIDE       (-3)   /* an override slot: a character id at +12, or the n-th monster */
#define MON_TOKEN_GUEST         91     /* 0x5B: a guest character (char id at +12) */
#define MON_TOKEN_SIDE9         95     /* 0x5F: forced to side 9; also the dead-monster marker the scenes compare */
#define MON_TOKEN_ALLY_DRAGON   0xB7   /* X019's extra deployment ("Ally Dragon") */
#define MON_TOKEN_MONSTER       0xBC   /* X019's extra deployment ("Monster") */

#define MON_LEGACY(r)           ((r)[REC_MON_LEGACY])

#if OPT_WIDE_MONSTER_IDS
/* The legacy byte of a type id, until the master table's legacy_id column reaches the build (phase 4's bank): an id
 * below 256 is its own legacy id; a wider one gets the neutral reserved id (above 0xD3, below 0xFF, named by no special
 * case: plan section 3.3). */
#define MON_LEGACY_NEUTRAL      0xFE
#define MON_WIDE(r)             (*(u16 *)((r) + REC_MON_WIDE))
/* a function, not a macro: r (often a getter call) is evaluated once */
static inline u16 mon_id_of(const u8 *r)
{
    u16 w = *(const u16 *)(r + REC_MON_WIDE);
    return w ? w : r[REC_MON_LEGACY];
}
#define MON_ID(r)               mon_id_of((const u8 *)(r))
/* the writer: a unit record gets its base type id (+0x72) and its legacy byte (+0x78) */
static inline u8 mon_legacy_of(u16 id)
{
    return id < 256 ? (u8)id : MON_LEGACY_NEUTRAL;
}
#define MON_SET_ID(r, id)       do { u8 *mr_ = (u8 *)(r); u16 mi_ = (id); *(u16 *)(mr_ + REC_MON_WIDE) = mi_;                                      mr_[REC_MON_LEGACY] = mon_legacy_of(mi_); } while (0)
/* the writer with a bank row's own base type id and legacy byte (phase 4) */
#define MON_SET_BASE(r, base, legacy) do { u8 *mr_ = (u8 *)(r); *(u16 *)(mr_ + REC_MON_WIDE) = (base); mr_[REC_MON_LEGACY] = (legacy); } while (0)

/* The per-battle stats bank (phase 4; the format is tools/data/monsters.py's, section 6 of the plan): the resolved 76-byte
 * rows of the types one battle uses, in the place where X019's rows are today (*0x060A0000 = 0x060A0EB0; X019's code and
 * its first word stay), loaded after X019 when a battle starts (x012_battle_deploy) from the battle's slot of the bank file.
 *
 *   +0  u32 magic 'MBNK'      +4  u16 version (1)      +6  u16 count
 *   +8  u16 row size (108)    +10 u16 index offset     +12 u16 rows offset      +14 u16 0 (or the names' offset)
 *   index  count x {u16 type_id, u16 row}, sorted by type_id (a binary search)
 *   rows   count x 108 bytes: +0 u16 type_id, +2 u8 legacy_id, +3 0, +4 u16 flags, +6 u16 base_id, +8 the 76-byte stats
 *          row, +84 the 20 look columns (phase 5, below), +104 u8 the specials' high bits (OPT_EXTENDED_SPECIALS: the
 *          record's +0x7F, registry_specials.h MON_ROW_SPEC_HI), 3 bytes 0. The row size stays a multiple of 4 (the look
 *          columns' s32 scale is read as a word)
 *
 * A battle's slot is MON_BANK_SLOT bytes at battle * MON_BANK_SLOT in the file MON_BANK_FILE; 60 units at most make
 * 60 rows, 6.6 KB (a bank holds 73 rows at most, 8 KB), and X019's rows area is 16,112 bytes, so a slot never runs past it. */
#define MON_BANK_MAGIC          0x4D424E4Bu             /* 'MBNK' */
#define MON_BANK_SLOT           0x2000                  /* bytes a battle's slot takes (4 sectors) */
#define MON_BANK_BATTLES        128                     /* the slots: the battle flags 0x380-0x3FF */
#define MON_ROW_STATS           8
#ifndef MON_BANK_FILE
#define MON_BANK_FILE           1186                    /* the disc builder's appended file _MBANK.BIN (S3's 1,184 files + 2) */
#endif
#define MON_BANK_BASE()         (*(u8 **)0x060A0000)    /* X019's first word: where its rows are, and so the bank */
#define MON_ROW_LEGACY(row)     ((row)[2])
#define MON_ROW_BASE(row)       (*(const u16 *)((row) + 6))

/* the row of type id in a bank, or 0 */
static inline const u8 *mon_bank_row(const u8 *bank, u16 id)
{
    u32 lo = 0, hi, m;
    const u8 *ix;
    u16 k;
    if (*(const u32 *)bank != MON_BANK_MAGIC) return 0;
    hi = *(const u16 *)(bank + 6);
    ix = bank + *(const u16 *)(bank + 10);
    while (lo < hi) {
        m = (lo + hi) >> 1;
        k = *(const u16 *)(ix + m * 4);
        if (k == id) return bank + *(const u16 *)(bank + 12) + *(const u16 *)(ix + m * 4 + 2) * *(const u16 *)(bank + 8);
        if (k < id) lo = m + 1;
        else hi = m;
    }
    return 0;
}

/* ---- the look columns (phase 5) ---------------------------------------------------------------------------------
 * The bank row's columns after the stats (84 bytes in: u16 name_msg, sprite_sheet, hud_figure, model, categories; u8 sound,
 * portrait; s32 scale; u8 miss_kind) are what the look tables of the original hold, one row per type instead of lists:
 * X005's sprite alias pairs, X014's model alias pairs and its model-keyed scale and miss lists, X007's sound pairs, the
 * portraits (X008 / X017's lists), X013's creature categories 5-8. There is no end mark, so none of the sentinels (0xFF,
 * 0, 999, -1) can meet a type id (WIDE_MONSTER_IDS.md 8.5). The stats bank dies with X019 when X045 loads, but the looks
 * are read all through the battle, so x012_battle_deploy copies the columns into a RESIDENT block, MON_LOOK_ADDR: header
 * {u32 'MLOK', u16 count, u16 0}, then `count` MonLook rows sorted by the base type id (a binary search).
 *
 * WHERE the block lives (17 Nov 2026; docs/RAM_SLACK.md's register): 0x060FD540-0x060FDB3F, 1,536 bytes for the 1,508 used
 * (8 + 75 rows of 20), above X005's object pool (80 x 0x74 bytes from 0x060FA000, ends 0x060FC440), after the Magic Range
 * Display's block and the specials block, below the name block; the master stack's deepest word seen (0x060FEC60) is
 * 2.6 KB above the name block's end. From 15 Nov to 17 Nov 2026 it was 0x060F9000-0x060F95FF, the top of the space between
 * X001 (boot only) and SGL's matrix stack, which is not slack: it is the draw-job queue's (from 0x060EE228, unbounded),
 * which went over all of it in Definitive S2's battle 77 (16 Nov 2026: a cutscene task calling S3's say_at for S2's actor
 * getter re-entered the frame's task pass; RAM_SLACK.md, ENGINE_NOTES "The draw-job queue overflows in a battle
 * cutscene"); the original game lets the queue grow up to the matrix stack (the highest seen in play, 0x060F6E40, is S3's
 * X1DESU02), so no mod's data may live there. The earlier provisional place (0x060F1000) was inside the queue too. */
#ifndef MON_LOOK_ADDR
#define MON_LOOK_ADDR           0x060FD540
#endif
#define MON_LOOK_MAGIC          0x4D4C4F4Bu             /* 'MLOK' */
#define MON_LOOK_MAX            75                      /* at least a bank's rows (tools/data/monsters.py BANK_ROWS_MAX, 73), so no row's look is dropped */
#define MON_LOOK_AT             84                      /* the bank row's look columns */
typedef struct {
    u16 key, name_msg, sprite, hud, model, cats;
    u8 sound, portrait, miss, pad;
    s32 scale;
} MonLook;
#define MON_LOOK_BLOCK          ((u8 *)MON_LOOK_ADDR)
#define MON_BANK_VERSION        1                       /* u16 at +4 (tools/data/monsters.py BANK_VERSION) */

/* the look row of a base type id, or 0 (always_inline: a static function would be code outside the ORIG() sections) */
#define MON_INL static inline __attribute__((always_inline))
MON_INL const MonLook *mon_look_row(u16 id)
{
    const u8 *b = MON_LOOK_BLOCK;
    u32 lo = 0, hi, m;
    const MonLook *rows = (const MonLook *)(b + 8);
    if (*(const u32 *)b != MON_LOOK_MAGIC) return 0;
    hi = *(const u16 *)(b + 4);
    while (lo < hi) {
        m = (lo + hi) >> 1;
        if (rows[m].key == id) return &rows[m];
        if (rows[m].key < id) lo = m + 1;
        else hi = m;
    }
    return 0;
}
#define MON_LOOK_U16(f, un)     { const MonLook *l_ = mon_look_row(id); return l_ && l_->f != (un) ? (s32)l_->f : -1; }
MON_INL s32 mon_look_sprite(u16 id) MON_LOOK_U16(sprite, 0xFFFF)
MON_INL s32 mon_look_hud(u16 id)    MON_LOOK_U16(hud, 0xFFFF)
MON_INL s32 mon_look_model(u16 id)  MON_LOOK_U16(model, 0xFFFF)
MON_INL s32 mon_look_sound(u16 id)  { const MonLook *l_ = mon_look_row(id); return l_ && l_->sound != 0xFF ? (s32)l_->sound : -1; }
/* the portrait: 0xFF is "none" for a type with a row (the engine's -1 result), so only a missing row falls back: -2 */
MON_INL s32 mon_look_portrait(u16 id) { const MonLook *l_ = mon_look_row(id); return l_ ? (l_->portrait == 0xFF ? -1 : (s32)l_->portrait | 0x80) : -2; }
/* the creature categories of X013's lists 5-8 (MASK = 1, 2, 4, 8 for kind 5-8): 1 / 0, or -1 without a row */
MON_INL s32 mon_look_cat(u16 id, s32 mask) { const MonLook *l_ = mon_look_row(id); return l_ ? (l_->cats & mask) != 0 : -1; }
/* the row of a combat model (a model-keyed list's key: the model | 0x2000 when it is a monster's), or 0 */
MON_INL const MonLook *mon_look_of_model(u16 model)
{
    const u8 *b = MON_LOOK_BLOCK;
    const MonLook *rows = (const MonLook *)(b + 8);
    const MonLook *first = 0;
    u32 i, n;
    if (*(const u32 *)b != MON_LOOK_MAGIC) return 0;
    n = *(const u16 *)(b + 4);
    for (i = 0; i < n; i++)
        if (rows[i].model == model) {
            if (rows[i].scale) return &rows[i];      /* a row with a scale first: the first one's 0 is "not derived" (review 2, 9) */
            if (!first) first = &rows[i];
        }
    return first;
}

/* The loader's steps (mon_look_put, mon_look_load, mon_name_load) are inline functions. A module whose packed build has no room
 * for them inline (X012: x012_battle_deploy, the only caller of mon_bank_load, names all three) gives a step a function of its own, a HELPER,
 * by defining MON_LOOK_PUT_FN, MON_LOOK_LOAD_FN or MON_NAME_LOAD_FN as its name before it includes sf3.h (16 Nov 2026); the
 * header declares it, and the steps that call it call that function instead. Unset, each is the inline step */
#ifdef MON_LOOK_PUT_FN
u32 MON_LOOK_PUT_FN(MonLook *rows, u32 n, const u8 *rp);
#else
#define MON_LOOK_PUT_FN         mon_look_put
#endif
#ifdef MON_LOOK_LOAD_FN
void MON_LOOK_LOAD_FN(const u8 *bank);
#else
#define MON_LOOK_LOAD_FN        mon_look_load
#endif
#ifdef MON_NAME_LOAD_FN
void MON_NAME_LOAD_FN(const u8 *bank);
#else
#define MON_NAME_LOAD_FN        mon_name_load
#endif

/* one bank row's look columns into the block's rows (rows[0..n), sorted by base id): n + 1, or n when its base is there already
 * (a base twice keeps the first) */
MON_INL u32 mon_look_put(MonLook *rows, u32 n, const u8 *rp)
{
    u32 j;
    u16 key = MON_ROW_BASE(rp);
    for (j = 0; j < n && rows[j].key < key; j++) ;
    if (j < n && rows[j].key == key) return n;
    {
        u32 k, w;      /* a row moved up by words (a struct copy would call libgcc's __movmem) */
        for (k = n; k > j; k--)
            for (w = 0; w < sizeof(MonLook) / 4; w++) ((u32 *)&rows[k])[w] = ((u32 *)&rows[k - 1])[w];
    }
    rows[j].key = key;
    rows[j].name_msg = *(const u16 *)(rp + 84);
    rows[j].sprite = *(const u16 *)(rp + 86);
    rows[j].hud = *(const u16 *)(rp + 88);
    rows[j].model = *(const u16 *)(rp + 90);
    rows[j].cats = *(const u16 *)(rp + 92);
    rows[j].sound = rp[94];
    rows[j].portrait = rp[95];
    rows[j].scale = *(const s32 *)(rp + 96);
    rows[j].miss = rp[100];
    rows[j].pad = 0;
    return n + 1;
}

/* the resident block from a bank (rows sorted by base id; a base twice keeps the first) */
MON_INL void mon_look_load(const u8 *bank)
{
    u8 *b = MON_LOOK_BLOCK;
    MonLook *rows = (MonLook *)(b + 8);
    u32 i, n = 0, cnt, rsz;
    const u8 *ix;
    *(u32 *)b = 0;
    if (!bank || *(const u32 *)bank != MON_BANK_MAGIC) return;
    cnt = *(const u16 *)(bank + 6);
    rsz = *(const u16 *)(bank + 8);
    if (rsz < MON_LOOK_AT + 20) return;                     /* a phase 4 bank has no look columns */
    ix = bank + *(const u16 *)(bank + 10);
    for (i = 0; i < cnt && n < MON_LOOK_MAX; i++)
        n = MON_LOOK_PUT_FN(rows, n, bank + *(const u16 *)(bank + 12) + *(const u16 *)(ix + i * 4 + 2) * rsz);
    *(u16 *)(b + 4) = (u16)n;
    *(u16 *)(b + 6) = 0;
    *(u32 *)b = MON_LOOK_MAGIC;
}

/* ---- the names (phase 6) --------------------------------------------------------------------------------------------
 * A monster's name is a text message: the original's 0x648 + the id for ids below 212 (S3's table: X003's code 0x12, X046's
 * viewer), and for ids from 212 up a MARK message, MON_NAME_MARK + id (0x6400-0x67FF, ids to 1023; the items use 0x6000-0x63FF,
 * the original banks stay below 0xA85 and flags below 0x1000: WIDE_MONSTER_IDS.md 8.4). X003's two message openings (x003_open,
 * x003_open2) answer a mark with the ADDRESS of the name's codes in work RAM-H (u16 codes, 0-ended: the same raw stream the
 * items' marks use), found in a resident NAME BLOCK at MON_NAME_ADDR:
 *   block  {u32 'MNAM', u16 count, u16 0 (the empty text, which a name not found returns)}, then count entries of 36 bytes:
 *          {u16 id, u16 0, u16 codes[16]} (at most 15 characters and the 0), in the bank's order
 * The bank carries them: header +14 is the names' offset (0 = none; phase 4's value), there {u16 count, u16 0, entries as above}.
 * x012_battle_deploy copies up to MON_NAME_MAX entries when it copies the look columns (mon_bank_load). The block follows the
 * look block: 0x060FDB40-0x060FE207 (17 Nov 2026, docs/RAM_SLACK.md; until then 0x060F9600-0x060F9CC7, inside the draw-job
 * queue's space, as the look block above). */
#define MON_NAME_MARK           0x6400                  /* the first mark message; the id is msg - this */
#define MON_NAME_SPAN           MON_COUNT_WIDE          /* 1024 ids: one limit with MON_COUNT (a change of it moves the mark range) */
#define MON_NAME_FIRST          MON_COUNT_REFERENCE     /* the first id whose name is a mark (the original's table ends here) */
/* the item marks end at 0x63FF (x003.c ITEM_MARK); the name marks must not run into them or past the next message range */
_Static_assert(MON_NAME_MARK >= 0x6400 && MON_NAME_MARK + MON_NAME_SPAN <= 0x6800, "the monster name marks overlap another mark range");
#ifndef MON_NAME_ADDR
#define MON_NAME_ADDR           0x060FDB40
#endif
#define MON_NAME_MAGIC          0x4D4E414Du             /* 'MNAM' */
#define MON_NAME_MAX            48
#define MON_NAME_ROW            36
#define MON_NAME_CODES          16
/* compile-time layout checks (15 Nov 2026 review; the ranges of docs/RAM_SLACK.md's register since 17 Nov 2026): the look block
 * starts after the specials block (registry_specials.h, to 0x060FD540) and ends before the name block, the name block by
 * 0x060FE208 (the register's end of the blocks: 2.6 KB below the master stack's deepest word seen, 0x060FEC60); a larger
 * MON_LOOK_MAX or MON_NAME_MAX that no longer fits fails the build */
_Static_assert(MON_LOOK_ADDR >= 0x060FD540, "the look block runs into the specials block");
_Static_assert(MON_LOOK_ADDR + 8 + MON_LOOK_MAX * sizeof(MonLook) <= MON_NAME_ADDR, "the look block runs into the name block");
_Static_assert(MON_NAME_ADDR + 8 + MON_NAME_MAX * MON_NAME_ROW <= 0x060FE208, "the name block left its range in docs/RAM_SLACK.md");
/* the message of a monster type's name */
#define MON_NAME_MSG(id)        ((id) < MON_NAME_FIRST ? (id) + 0x648 : (id) + MON_NAME_MARK)
#define MON_NAME_IS(msg)        ((u32)((msg) - MON_NAME_MARK) < MON_NAME_SPAN)
/* the message of a monster type's class line (X011's and X015's windows: 0x19F + the legacy id, 212 messages) */
#define MON_CLASS_MSG(id)       ((id) < MON_NAME_FIRST ? (id) + 0x19F : (id) + MON_NAME_MARK)
#define X003_RAW_TEXT           1

/* the address of a mark's codes, or of the empty text */
MON_INL u32 mon_name_open(s32 msg)
{
    const u8 *b = (const u8 *)MON_NAME_ADDR;
    u32 i, n = 0;
    u16 id = (u16)(msg - MON_NAME_MARK);
    if (*(const u32 *)b == MON_NAME_MAGIC) {
        n = *(const u16 *)(b + 4);
        if (n > MON_NAME_MAX) n = MON_NAME_MAX;
    } else {                                /* no bank loaded since boot (the viewer, a scene, a save loaded into one): make the */
        *(u32 *)(b + 0) = 0;                /* block a real empty one, so +6, the empty text, is a zero halfword (review 2, 8) */
        *(u32 *)(b + 4) = 0;
    }
    for (i = 0; i < n; i++)
        if (*(const u16 *)(b + 8 + i * MON_NAME_ROW) == id) return (u32)(b + 8 + i * MON_NAME_ROW + 4);
    return (u32)(b + 6);
}

/* the block from a bank's names section (none: an empty block) */
MON_INL void mon_name_load(const u8 *bank)
{
    u8 *b = (u8 *)MON_NAME_ADDR;
    const u8 *sec;
    u32 i, n, off;
    *(u32 *)b = 0;
    *(u32 *)(b + 4) = 0;
    if (!bank || *(const u32 *)bank != MON_BANK_MAGIC) return;
    off = *(const u16 *)(bank + 14);
    if (!off) return;
    sec = bank + off;
    n = *(const u16 *)sec;
    if (n > MON_NAME_MAX) n = MON_NAME_MAX;
    for (i = 0; i < n * (MON_NAME_ROW / 4); i++) ((u32 *)(b + 8))[i] = ((const u32 *)(sec + 4))[i];
    *(u16 *)(b + 4) = (u16)n;
    *(u32 *)b = MON_NAME_MAGIC;
}

/* whether a bank is loaded in the rows' place (its magic: an original row's first word is never 'MBNK') */
#define MON_BANK_LOADED()       (*(const u32 *)MON_BANK_BASE() == MON_BANK_MAGIC)

/* Two reads of one file in a row (16 Nov 2026, ENGINE_NOTES.md): 1ST counts a read done once its bytes are in (s1st_load_job:
 * GFS's bytes done >= the bytes asked), which can be before GFS has finished the file's handle (its access state, handle +4,
 * still 1). A read of the SAME file queued then is lost: s1st_load_cb starts its read-ahead with GFS 0x0601A294, which refuses
 * a handle that is not idle (-16, unchecked), so the CD never reads it and the read's wait never ends. So, before the second
 * read: frames waited, as s1st_load_wait waits them, until the GFS handle of 1ST's load slot for the file (0x060237E4, 8 x
 * {file id, sectors left, handle}; the first with the id, as s1st_load_cb takes it) is idle */
MON_INL void mon_file_idle(s32 id)
{
    const u32 *s = (const u32 *)0x060237E4;
    u32 i;
    for (i = 0; i < 8; i++, s += 3)
        if (s[0] == (u32)id) {
            while (s[2] && *(volatile s32 *)(s[2] + 4))
                if (*(volatile u8 *)0x06021971 != 0xFF) ((void (*)(s32))FN1ST(0x060111C0))(1);   /* s1st_frame_wait */
            break;
        }
}

/* Whether file `id` is on the disc and holds at least `bytes` bytes (30 Nov 2026): 1ST's part read (0x06012510) of a file
 * the disc's directory doesn't have, or past a file's end, never completes (ENGINE_NOTES.md), which hung the battle deploy at
 * scene 4.1 of the original S3 disc (no _MBANK.BIN: its directory ends at id 1185). GFS's current directory (the descriptor
 * 0x06024610 {0, capacity, table}; 12-byte records {FAD, bytes, unit, gap, fn, atr}) holds, past the last file, records whose
 * bytes 8-11 are all 0x01 (the filler 1ST leaves; the FAD word too in the original). So: the id below the capacity, a FAD in
 * a CD's range and not the filler, and the size to cover the read */
MON_INL u32 mon_file_has(s32 id, u32 bytes)
{
    const u32 *e;
    if ((u32)id >= *(const u32 *)0x06024614) return 0;
    e = (const u32 *)(*(const u32 *)0x06024618 + (u32)id * 12);
    return e[0] && e[0] < 0x00080000u && e[2] != 0x01010101u && e[1] >= bytes;
}

/* the battle's bank read into the rows' place (1ST's load of part of a file, 0x06012510: id, address, byte offset, bytes);
 * a battle without a slot, or whose slot is not a bank (the file's first sector holds no 'MBNK' and version 1: a disc built
 * without it, or MON_BANK_FILE another file), leaves X019's own rows where they are and the look and name blocks empty, so
 * x012_monster_init and the look readers fall back to the original tables (15 Nov 2026 review). The sector is read into the look
 * block's place first (nothing there is read before mon_look_load fills it, a fresh battle), and the slot only once GFS is done
 * with that read (mon_file_idle: without the wait the second read never ends, 16 Nov 2026). Fresh battles only (X007 loads
 * X019 then too). The look columns go to the resident block (phase 5) */
static inline void mon_bank_load(s32 battle)
{
    u8 *dst = MON_BANK_BASE(), *bank = 0;
    const u8 *head = (const u8 *)MON_LOOK_ADDR;
    s32 (*rd)(s32, u32, s32, s32) = (s32 (*)(s32, u32, s32, s32))FN1ST(0x06012510);
    if ((u32)battle < MON_BANK_BATTLES && mon_file_has(MON_BANK_FILE, (u32)battle * MON_BANK_SLOT + 2048)) {
        rd(MON_BANK_FILE, (u32)head, battle * MON_BANK_SLOT, 2048);
        if (*(const u32 *)head == MON_BANK_MAGIC && *(const u16 *)(head + 4) == MON_BANK_VERSION
            && mon_file_has(MON_BANK_FILE, ((u32)battle + 1) * MON_BANK_SLOT)) {
            mon_file_idle(MON_BANK_FILE);                   /* GFS done with the first read (mon_file_idle, above) */
            rd(MON_BANK_FILE, (u32)dst, battle * MON_BANK_SLOT, MON_BANK_SLOT);
            bank = dst;
        }
    }
    MON_LOOK_LOAD_FN(bank);                                 /* no bank: both blocks empty */
    MON_NAME_LOAD_FN(bank);
}
#else
#define MON_NAME_MSG(id)        ((id) + 0x648)
#define MON_CLASS_MSG(id)       ((id) + 0x19F)
#define MON_NAME_IS(msg)        0
#define mon_name_open(msg)      0u
#define X003_RAW_TEXT           (OPT_SCENARIO_BANKS || OPT_EXTENDED_SPECIALS || (OPT_NEW_ATTACK_TARGETING && OPT_ATTACK_AREA == 1))   /* the items' text; the specials' names; (ATTACK_AREA mode A) the battle map's notice */
#define MON_WIDE(r)             0
#define MON_ID(r)               ((r)[REC_MON_LEGACY])
#define MON_SET_ID(r, id)       ((r)[REC_MON_LEGACY] = (id))
#endif

#endif

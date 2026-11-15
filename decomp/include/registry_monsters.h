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
 *   +8  u16 row size (84)     +10 u16 index offset     +12 u16 rows offset      +14 u16 0
 *   index  count x {u16 type_id, u16 row}, sorted by type_id (a binary search)
 *   rows   count x 84 bytes: +0 u16 type_id, +2 u8 legacy_id, +3 0, +4 u16 flags, +6 u16 base_id, +8 the 76-byte stats row
 *
 * A battle's slot is MON_BANK_SLOT bytes at battle * MON_BANK_SLOT in the file MON_BANK_FILE; 60 units at most make
 * 60 rows, 5.3 KB, and X019's rows area is 16,112 bytes, so a slot never runs past it. */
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
 * WHERE the block lives (decided 15 Nov 2026, WIDE_MONSTER_IDS.md phase 5 row): 0x060F9000-0x060F9600, 1,536 bytes for the
 * 1,288 used. It is the top of the slack between 1ST's boot module X001 (0x060F6000-0x060F66E8, boot only) and SGL's matrix stack (base 0x060F9DA8, which grows upward): nothing is loaded there, 1ST's stack marks
 * (one word every 256 bytes from 0x060F7000, read only from 0x060FA000 up by the debug stack check) are the only
 * content, and the draw-job queue (from 0x060EE228, unbounded) peaked at 0x060F55F8 over 151 battles of the four
 * scenarios and at 0x060F6E40 in the highest cutscene, so the block is 14 KB above any battle's queue and 8 KB above that cutscene's. The earlier
 * provisional place (0x060F1000) is INSIDE the queue: it was zero in one battle only, and a normal S3 battle's queue
 * reaches 0x060F30E8. Proof (tools/decomp/look_addr_watch.py): over S3 battles with combat scenes and spells nothing writes
 * 0x060F6700-0x060F9DA8, and the state sets' battles hold only zeros there (look_addr_scan.py). Do not move it down below 0x060F7000 without the watch again. */
#ifndef MON_LOOK_ADDR
#define MON_LOOK_ADDR           0x060F9000
#endif
#define MON_LOOK_MAGIC          0x4D4C4F4Bu             /* 'MLOK' */
#define MON_LOOK_MAX            64                      /* 60 units at most, so at most 60 base types in a battle */
#define MON_LOOK_AT             84                      /* the bank row's look columns */
typedef struct {
    u16 key, name_msg, sprite, hud, model, cats;
    u8 sound, portrait, miss, pad;
    s32 scale;
} MonLook;
#define MON_LOOK_BLOCK          ((u8 *)MON_LOOK_ADDR)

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
    u32 i, n;
    if (*(const u32 *)b != MON_LOOK_MAGIC) return 0;
    n = *(const u16 *)(b + 4);
    for (i = 0; i < n; i++)
        if (rows[i].model == model) return &rows[i];
    return 0;
}

/* the resident block from a bank (rows sorted by base id; a base twice keeps the first) */
MON_INL void mon_look_load(const u8 *bank)
{
    u8 *b = MON_LOOK_BLOCK;
    MonLook *rows = (MonLook *)(b + 8);
    u32 i, j, n = 0, cnt, rsz;
    const u8 *ix, *rp;
    *(u32 *)b = 0;
    if (!bank || *(const u32 *)bank != MON_BANK_MAGIC) return;
    cnt = *(const u16 *)(bank + 6);
    rsz = *(const u16 *)(bank + 8);
    if (rsz < MON_LOOK_AT + 20) return;                     /* a phase 4 bank has no look columns */
    ix = bank + *(const u16 *)(bank + 10);
    for (i = 0; i < cnt && n < MON_LOOK_MAX; i++) {
        u16 key;
        rp = bank + *(const u16 *)(bank + 12) + *(const u16 *)(ix + i * 4 + 2) * rsz;
        key = MON_ROW_BASE(rp);
        for (j = 0; j < n && rows[j].key < key; j++) ;
        if (j < n && rows[j].key == key) continue;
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
        n++;
    }
    *(u16 *)(b + 4) = (u16)n;
    *(u16 *)(b + 6) = 0;
    *(u32 *)b = MON_LOOK_MAGIC;
}

/* the battle's bank read into the rows' place (1ST's load of part of a file, 0x06012510: id, address, byte offset, bytes);
 * a battle without a slot empties it. Fresh battles only (X007 loads X019 then too). The look columns go to the resident
 * block (phase 5) */
static inline void mon_bank_load(s32 battle)
{
    u8 *dst = MON_BANK_BASE();
    if ((u32)battle >= MON_BANK_BATTLES) { *(u32 *)dst = 0; mon_look_load(0); return; }
    ((s32 (*)(s32, u32, s32, s32))FN1ST(0x06012510))(MON_BANK_FILE, (u32)dst, battle * MON_BANK_SLOT, MON_BANK_SLOT);
    mon_look_load(dst);
}
#else
#define MON_WIDE(r)             0
#define MON_ID(r)               ((r)[REC_MON_LEGACY])
#define MON_SET_ID(r, id)       ((r)[REC_MON_LEGACY] = (id))
#endif

#endif

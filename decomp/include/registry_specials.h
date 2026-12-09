/* registry_specials.h: the special id's width (docs/EXTENDED_SPECIALS.md; the Extension "Extended specials list", the
 * switch OPT_EXTENDED_SPECIALS in options.h). Written by hand, not generated.
 *
 * A special id is a byte only where it is stored: the unit record's +0x38-+0x43 (a character's 4 weapon slots x 3; a
 * monster's 4 at +0x38-+0x3B) and +0xAE (the weapon's special), the class rows, the monster stats rows and the item
 * modifiers. Everywhere it travels (X013's and X014's current specials, the combat script, X003's message arguments) it is
 * 16 or 32 bits already (EXTENDED_SPECIALS.md 1.1). With the switch on the record keeps the low byte where it is and the
 * high bits go to the record's free byte +0x7F (no code, C or binary, reads or writes it as a byte: 3.1):
 *   a monster (unit 0x80 and up): bits 2k, 2k + 1 = bits 8-9 of its special k (k = 0-3);
 *   a character: bits 0-1 = bits 8-9 of its weapon's special (+0xAE); its class specials' high bits come from the
 *   per-character part of the specials block (3.4, SPEC_CHAR_HI: data, the same in every class row of the character).
 * So ids reach 1023 (SPEC_COUNT_WIDE); 0x3DD-0x3E5 are never assigned (X045's voice codes, 4.5).
 *
 * With the switch off every accessor below expands to the original's expression (`r[0x38 + k]`, `r[0xAE]`, their stores,
 * `id + 0x71B`): a file that uses them compiles to the same bytes (EXTENDED_SPECIALS.md section 6, phase 1;
 * tools/decomp/ext_specials_probe.py checks it). `unit` is the unit's id (a character below 0x80); with the switch off it
 * is not evaluated, as the original's expression has none.
 *
 *   SPEC_OF(unit, r, k)            special k (0-11) of record r: the 12 bytes from +0x38
 *   SPEC_WEAPON(unit, r)           the weapon's special (+0xAE)
 *   SPEC_SET(unit, r, k, id)       store special k (the low byte; with the switch on a monster's high bits too)
 *   SPEC_SET_WEAPON(unit, r, id)   store the weapon's special (with the switch on a character's high bits too)
 *   SPEC_NAME_MSG(id)              the message of a special's name: 0x71B + id, or a mark from 0x6800 for an id past 255
 *   SPEC_NAME_IS(msg)              whether msg is such a mark (X003's openings answer it; phase 5)
 */
#ifndef REGISTRY_SPECIALS_H
#define REGISTRY_SPECIALS_H

#include "sf3.h"

/* how many ids there are: the original's 256 (S3 and the PD fill them all) or the Extension's limit (1024 proposed:
 * the most the record's +0x7F holds at 2 bits a special; the user's call, EXTENDED_SPECIALS.md 8) */
#define SPEC_COUNT_REFERENCE    256
#define SPEC_COUNT_WIDE         1024
#define SPEC_COUNT              (OPT_EXTENDED_SPECIALS ? SPEC_COUNT_WIDE : SPEC_COUNT_REFERENCE)
#define SPEC_FIRST_WIDE         0x100                  /* the first id past a byte (0x100 Flame Prison, 0x101 Demon Call) */
#define SPEC_IS_WIDE(id)        (OPT_EXTENDED_SPECIALS && (u32)(id) >= SPEC_FIRST_WIDE)

/* the ids with a meaning of their own (compared with the full id everywhere, so a wide id never meets them) */
#define SPEC_NONE               0
#define SPEC_CRITICAL           1                      /* a critical with no special of its own */
#define SPEC_COUNTER            2                      /* a counter with no special of its own */
/* X045's action voices compare a special with 12 bits beside these codes (x045_action): ids the registry never assigns */
#define SPEC_VOICE_CODE_FIRST   0x3DD
#define SPEC_VOICE_CODE_LAST    0x3E5

/* the record's fields */
#define SPEC_REC_FIRST          0x38                   /* 12 bytes: a character's 4 weapon slots x 3, a monster's 4 */
#define SPEC_REC_COUNT          12
#define SPEC_REC_MONSTER        4                      /* a monster's specials (+0x38-+0x3B; +0x3C-+0x43 are 0) */
#define SPEC_REC_WEAPON         0xAE                   /* the weapon's special (x002_recompute, item modifier kind 18) */
#define SPEC_REC_HI             0x7F                   /* the high bits (switch on); 0 in every original record */
#define SPEC_UNIT_MONSTER       0x80                   /* units 0x80-0xBB are monsters */

/* the class rows (X033 0x06079030, X031's twin 0x0604D7F4; 123 bytes, one per character and class): the 12 specials */
#define SPEC_ROW_FIRST          78

/* the names: message 0x71B + id in every text bank (256 slots; 0x81B is the first weapon type's); an id past 255 is a
 * mark answered from the specials block (0x6000-0x63FF are the items' marks, 0x6400-0x67FF the monsters' names) */
#define SPEC_NAME_BASE          0x71B
#define SPEC_NAME_MARK          0x6800

#if !OPT_EXTENDED_SPECIALS

#define SPEC_OF(unit, r, k)             ((r)[SPEC_REC_FIRST + (k)])
#define SPEC_WEAPON(unit, r)            ((r)[SPEC_REC_WEAPON])
#define SPEC_SET(unit, r, k, id)        ((r)[SPEC_REC_FIRST + (k)] = (id))
#define SPEC_SET_WEAPON(unit, r, id)    ((r)[SPEC_REC_WEAPON] = (id))
#define SPEC_NAME_MSG(id)               ((id) + SPEC_NAME_BASE)
#define SPEC_NAME_IS(msg)               0
#define spec_name_open(msg)             0u
#define SPEC_BLOCK_LOAD()               ((void)0)

#else

#define SPEC_INL static inline __attribute__((always_inline))

/* ---- the specials block (EXTENDED_SPECIALS.md 3.4, 3.5; docs/RAM_SLACK.md) ------------------------------------------
 * The static data of the specials past 255, resident from boot above X005's object pool (the Extension's range
 * 0x060FC740-0x060FD53F in docs/RAM_SLACK.md's register, after the Magic Range Display's block and before the Extended
 * monster list's; 17 Nov 2026: until then 0x060F7600-0x060F83FF, which is SGL's draw-job queue's space: Definitive S2's
 * battle 77 wrote all of it once, RAM_SLACK.md): x002_main loads it each time it starts (X001 calls it at boot, and again for the debug
 * new game) from file SPEC_BLOCK_FILE, the disc builder's _SPBK.BIN (tools/data/specials.py writes it, SPEC_BLOCK_BYTES
 * long). With no file (SPEC_BLOCK_FILE 0, the default: the builder names its id with -DSPEC_BLOCK_FILE=N), or a magic or
 * version that isn't this one, the block is cleared: no row and no high bits, every special the byte.
 *   +0      u32 'SPBK'
 *   +4      u16 version (1)
 *   +6      u16 W: the specials 0x100 .. 0x100 + W - 1 have a row
 *   +8      u16 the names' offset (phase 5), +10 / +12 the attack animations' offset / count (phase 4), +14 / +16 the
 *           weapon specials' (item modifier kind 22, phase 3: u16 special ids, a row each); 0 while that part is not there
 *   +24     8 zero bytes: the row of an id past 255 without one (no kinds, no power), and the empty text
 *   +32     the rows, 8 bytes each: {u8 kinds, s8 power x 3} as a row of X013's table A (0x06086D18), then u16 status
 *           flags and u16 effect descriptor (phase 4 reads those two)
 *   names   (at +8's offset, after the rows) W names of SPEC_NAME_BYTES, special 0x100 + w's at w: u16 text codes,
 *           0-ended (the raw stream X003 reads for the item and monster marks), at most 16 characters (the longest
 *           special name of the four discs, translated or not: "Penetrate Armour"). The text is the build's (the player's
 *           discs, or the translation), never the repo's: tools/data/specials_block.py
 *   +0xC80  the class specials' high bits (3.4), to the block's end: 3 bytes for each unit id below 0x80 (a character);
 *           class special k (the record's +0x38 + k, k = 0-11) has bits 8-9 in byte k / 4, bits 2 x (k % 4) and up.
 *           Every class row of a character carries the same 12 specials (SAVE_FORMAT.md 9), so they are the
 *           character's, as these bits are */
#define SPEC_BLOCK_ADDR         0x060FC740             /* magic_range.h MR_END: the Magic Range Display's block below */
#define SPEC_BLOCK_BYTES        (OPT_SPECIALS_RAM == 1 ? 0x0440 : OPT_SPECIALS_RAM == 2 ? 0x0640 : 0x0E00)
                                                       /* 0x0E00 to 0x060FD540 (the Extended monster list's look block from there,
                                                          registry_monsters.h MON_LOOK_ADDR); the 16-named steps 1,088 B (no weapon
                                                          reserve) and 1,600 B (the full weapon table reserved): EXTENDED_SPECIALS.md 3.9 */
_Static_assert(OPT_SPECIALS_RAM >= 0 && OPT_SPECIALS_RAM <= 2, "OPT_SPECIALS_RAM is 0 (the 3,584 B block) or the small steps 1-2");
/* the register's range (RAM_SLACK.md): above the Magic Range Display's block, below the monster look block */
_Static_assert(SPEC_BLOCK_ADDR >= 0x060FC740 && SPEC_BLOCK_ADDR + SPEC_BLOCK_BYTES <= 0x060FD540,
               "the specials block left its range in docs/RAM_SLACK.md");
#if OPT_SPECIALS_CART
/* The cartridge steps (EXTENDED_SPECIALS.md 3.8; OPT_SPECIALS_CART 1-3): the same block, the same layout, on the 4 MB RAM
 * cartridge in the 64 KB after GFS's directory table (BANK_DIR_CART 0x22400000, banks.h), A-bus CS0 cache-through. The file is
 * 3, 7 or 11 sectors; the characters' bits stay its last 384 bytes. The 3,584 bytes of work RAM-H stay free. */
#undef SPEC_BLOCK_ADDR
#undef SPEC_BLOCK_BYTES
_Static_assert(OPT_SPECIALS_RAM == 0, "OPT_SPECIALS_RAM is the work RAM-H block's size: with a cartridge step it stays 0");
#define SPEC_CART_ADDR          0x22410000
#define SPEC_BLOCK_ADDR         SPEC_CART_ADDR
#define SPEC_BLOCK_BYTES        (OPT_SPECIALS_CART == 1 ? 0x1800 : OPT_SPECIALS_CART == 2 ? 0x3800 : 0x5800)
_Static_assert(OPT_SPECIALS_CART >= 1 && OPT_SPECIALS_CART <= 3, "OPT_SPECIALS_CART is 0 (RAM) or the steps 1-3");
_Static_assert(SPEC_BLOCK_ADDR + SPEC_BLOCK_BYTES <= 0x22420000, "the cartridge block left its 64 KB");
#include "cart_map.h"
_Static_assert(SPEC_CART_ADDR == CART_SPECIALS_ADDR && SPEC_BLOCK_BYTES <= CART_SPECIALS_BYTES,
               "the cartridge block left its range in cart_map.h");
#endif
#define SPEC_BLOCK_MAGIC        0x5350424Bu            /* 'SPBK' */
#define SPEC_BLOCK_VERSION      1
#ifndef SPEC_BLOCK_FILE
#define SPEC_BLOCK_FILE         0                      /* no file: the block cleared (the disc builder names its id) */
#endif
#define SPB_VERSION             4
#define SPB_ROWS_N              6
#define SPB_NAMES               8
#define SPB_ANIMS               10
#define SPB_ANIMS_N             12
#define SPB_WEAPONS             14
#define SPB_WEAPONS_N           16
#define SPB_NO_ROW              24
#define SPB_ROWS                32
#define SPEC_ROW_BYTES          8
#define SPEC_CHAR_UNITS         SPEC_UNIT_MONSTER      /* the high bits of unit ids 0-0x7F */
#define SPB_CHAR_HI             (SPEC_BLOCK_BYTES - 3 * SPEC_CHAR_UNITS)   /* 0xC80 */
#define SPEC_ROWS_MAX           ((SPB_CHAR_HI - SPB_ROWS) / SPEC_ROW_BYTES)  /* 396, with no names */
#define SPEC_NAME_CODES         17                     /* 16 characters and the 0 */
#define SPEC_NAME_BYTES         (2 * SPEC_NAME_CODES)
#define SPEC_ROWS_MAX_NAMED     ((SPB_CHAR_HI - SPB_ROWS) / (SPEC_ROW_BYTES + SPEC_NAME_BYTES))   /* 75, with names */
#define SPEC_WEAPON_ROWS_MAX    256                    /* an item modifier's value is a byte */
/* what a step holds with a full weapon table (the step's size): 75 in work RAM-H (no weapon reserve counted there: the Definitive
 * has one weapon row), 124 / 319 / 514 on the cartridge */
#define SPEC_ROWS_FIT           ((SPB_CHAR_HI - SPB_ROWS - 2 * SPEC_WEAPON_ROWS_MAX) / (SPEC_ROW_BYTES + SPEC_NAME_BYTES))
#define SPEC_TABLE_A            0x06086D18             /* X013's table A: 4 bytes a special below 256 */
#define SPEC_BLOCK              ((const u8 *)SPEC_BLOCK_ADDR)
#define SPEC_K_WEAPON           SPEC_REC_COUNT         /* spec_full's k for the weapon's special (+0xAE) */

/* the block loaded (x002_main, at its start): the first SPEC_BLOCK_BYTES of the file (1ST's part load, 0x06012510: id,
 * address, byte offset, bytes, waited for), then cleared unless it is a block of this version (1ST's word clear,
 * 0x0601706C: address, words) */
SPEC_INL void spec_block_load(void)
{
    const u32 *b = (const u32 *)SPEC_BLOCK_ADDR;
#if OPT_SPECIALS_CART && !defined(PLATFORM_PC)
    if (!CART_PRESENT())                           /* the block lives on the cartridge (1ST's shared set-up made it ready): none, no load, no write to the empty A-bus (the builder refuses this build without one) */
        return;
#endif
    if (SPEC_BLOCK_FILE)
        ((s32 (*)(s32, u32, s32, s32))FN1ST(0x06012510))(SPEC_BLOCK_FILE, SPEC_BLOCK_ADDR, 0, SPEC_BLOCK_BYTES);
    if (!SPEC_BLOCK_FILE || b[0] != SPEC_BLOCK_MAGIC || *(const u16 *)((const u8 *)b + SPB_VERSION) != SPEC_BLOCK_VERSION)
        ((void (*)(u32, s32))FN1ST(0x0601706C))(SPEC_BLOCK_ADDR, SPEC_BLOCK_BYTES / 4);
}
#define SPEC_BLOCK_LOAD()               spec_block_load()

/* a character's class special k's high bits (0-3): the block's per-character part. Constant shifts only */
SPEC_INL u32 spec_char_hi(s32 unit, s32 k)
{
    u32 h = SPEC_BLOCK[SPB_CHAR_HI + unit * 3 + ((u32)k >> 2)];
    if (k & 1) h >>= 2;
    if (k & 2) h >>= 4;
    return h & 3;
}
#define SPEC_CHAR_HI(unit, k)           spec_char_hi((s32)(unit), (s32)(k))

/* a character's class special k (0-11) from its low byte lo (the class row's, or the record's +0x38 + k): 0 stays 0, "not
 * learnt" (a class row never holds an id whose low byte is 0: the builder's lint, 3.4) */
#define SPEC_CLASS(unit, k, lo)         ((lo) ? (s32)((lo) | SPEC_CHAR_HI(unit, k) << 8) : 0)

/* a special's row of table A (4 bytes: its kinds, then three signed powers): X013's own below 256, else the block's row,
 * or 4 zero bytes for an id past 255 without one (it never triggers and does no damage) */
SPEC_INL const s8 *spec_row(s32 id)
{
    u32 w = (u32)id - SPEC_FIRST_WIDE;
    if ((u32)id < SPEC_FIRST_WIDE) return (const s8 *)SPEC_TABLE_A + id * 4;
    if (w < *(const u16 *)(SPEC_BLOCK + SPB_ROWS_N)) return (const s8 *)(SPEC_BLOCK + SPB_ROWS + w * SPEC_ROW_BYTES);
    return (const s8 *)(SPEC_BLOCK + SPB_NO_ROW);
}

/* special k of a unit's record in one function, k = 0-11 the record's twelve (SPEC_OF), SPEC_K_WEAPON the weapon's
 * (SPEC_WEAPON): the body of X003's helper x003_spec_full, which X013 calls (SPEC_FULL) */
SPEC_INL s32 spec_full(s32 unit, const u8 *r, s32 k)
{
    u32 lo, h, s = (u32)k;
    if (k >= SPEC_K_WEAPON) { lo = r[SPEC_REC_WEAPON]; s = 0; }
    else lo = r[SPEC_REC_FIRST + k];
    if ((u32)unit >= SPEC_UNIT_MONSTER) {                       /* a monster: its first four from +0x7F */
        if ((u32)k >= SPEC_REC_MONSTER) return (s32)lo;
        h = r[SPEC_REC_HI];
    } else if (k >= SPEC_K_WEAPON) h = r[SPEC_REC_HI];          /* a character's weapon special: +0x7F bits 0-1 */
    else {                                                      /* a character's class special: the block */
        if (!lo) return 0;
        h = SPEC_BLOCK[SPB_CHAR_HI + unit * 3 + ((u32)k >> 2)];
    }
    if (s & 1) h >>= 2;
    if (s & 2) h >>= 4;
    return (s32)(lo | (h & 3) << 8);
}

/* X003's two helpers (x003.c: HELPERs in the dead tail of x003_task's slot; X013 has no room for them, and X003 is resident
 * wherever X013 runs): the full special k of a unit's record (spec_full) and a special's table A row (spec_row) */
#define SPEC_FULL_AT            0x06038600
#define SPEC_ROW_AT             0x06038690
#define SPEC_FULL(unit, r, k)           CALLF(SPEC_FULL_AT, s32, (s32, const u8 *, s32))((s32)(unit), (const u8 *)(r), (s32)(k))
#define SPEC_ROW(id)                    CALLF(SPEC_ROW_AT, const s8 *, (s32))((s32)(id))

/* special k of a unit's record: the low byte, and for a monster's first four the high bits from +0x7F. A character's class
 * special keeps 0 as "not learnt" (a class row never holds an id whose low byte is 0: the builder's lint, 3.4). Constant
 * shifts only: the SH-2 has no shift by a register and the modules link no libgcc (a variable shift is a call to it) */
SPEC_INL s32 spec_of(s32 unit, const u8 *r, s32 k)
{
    u32 lo = r[SPEC_REC_FIRST + k], h;
    if ((u32)unit >= SPEC_UNIT_MONSTER) {
        if ((u32)k < SPEC_REC_MONSTER) {
            h = r[SPEC_REC_HI];
            if (k & 1) h >>= 2;
            if (k & 2) h >>= 4;
            lo |= (h & 3) << 8;
        }
    } else if (lo)
        lo |= (u32)SPEC_CHAR_HI(unit, k) << 8;
    return (s32)lo;
}

/* the weapon's special: the low byte, and for a character the high bits from +0x7F bits 0-1 (a monster's +0xAE is 0: the
 * recompute sets it for characters only) */
SPEC_INL s32 spec_weapon(s32 unit, const u8 *r)
{
    u32 lo = r[SPEC_REC_WEAPON];
    if ((u32)unit < SPEC_UNIT_MONSTER) lo |= (r[SPEC_REC_HI] & 3) << 8;
    return (s32)lo;
}

SPEC_INL void spec_set(s32 unit, u8 *r, s32 k, u32 id)
{
    u32 v = (id >> 8) & 3, m = 3;
    r[SPEC_REC_FIRST + k] = (u8)id;
    if ((u32)unit >= SPEC_UNIT_MONSTER && (u32)k < SPEC_REC_MONSTER) {
        if (k & 1) { v <<= 2; m <<= 2; }
        if (k & 2) { v <<= 4; m <<= 4; }
        r[SPEC_REC_HI] = (u8)((r[SPEC_REC_HI] & ~m) | v);
    }
}

SPEC_INL void spec_set_weapon(s32 unit, u8 *r, u32 id)
{
    r[SPEC_REC_WEAPON] = (u8)id;
    if ((u32)unit < SPEC_UNIT_MONSTER)
        r[SPEC_REC_HI] = (u8)((r[SPEC_REC_HI] & ~3u) | ((id >> 8) & 3));
}

#define SPEC_OF(unit, r, k)             spec_of((s32)(unit), (const u8 *)(r), (s32)(k))
#define SPEC_WEAPON(unit, r)            spec_weapon((s32)(unit), (const u8 *)(r))
#define SPEC_SET(unit, r, k, id)        spec_set((s32)(unit), (u8 *)(r), (s32)(k), (u32)(id))
#define SPEC_SET_WEAPON(unit, r, id)    spec_set_weapon((s32)(unit), (u8 *)(r), (u32)(id))

/* ---- the writers (phase 3) ------------------------------------------------------------------------------------------
 * Item modifier kind 22, "weapon special past 255" (EXTENDED_SPECIALS.md 3.3): its value byte is a row of the block's
 * weapon specials (u16 ids at +14's offset, +16 rows; tools/data/specials_block.py), as kind 17's value is a row of the
 * weapon spells. x002_recompute reads it with the switch on (off, kind 22 is unknown and ignored, as the original ignores
 * every kind it does not handle). A row the block does not have is special 0 (none) */
#define SPEC_ITEM_KIND_WIDE     22
SPEC_INL u32 spec_weapon_row(u32 row)
{
    u32 off = *(const u16 *)(SPEC_BLOCK + SPB_WEAPONS);
    if (off && row < *(const u16 *)(SPEC_BLOCK + SPB_WEAPONS_N)) return *(const u16 *)(SPEC_BLOCK + off + row * 2);
    return 0;
}

/* ---- the tables past 255 (phase 4) ----------------------------------------------------------------------------------
 * X013's 16 status lists (0x0608711C-0x060871DB: zero-ended bytes, all read by x013_in_list) and its table E (the effect
 * codes, read by x013_special_fx). A byte list never holds an id past 255, and table E's one key past 255 (0x103) is no
 * special's, so an id from 256 reads its block row instead: the status flags (bit i = the i-th list by address, as
 * tools/data/specials.py LISTS and specials_block.py write them) and the effect descriptor (0xFFFF none). An id past 255
 * without a row is on no list and has no effect. Both are X003 helpers (x003_spec_in_list, x003_spec_fx), as the readers
 * above: X013's x013_in_list jumps to the first, x013_special_fx calls the second for an id past 255 */
#define SPEC_LISTS_FIRST        0x0608711C
/* the lists' starts as bits of a 48-bit mask, bit (start - 0x0608711C) / 4: drain 0, death1 3, death2 9, list_copy 11,
 * freeze 13, sleep 15, slow 17, paralyse 20, charm 25, confuse 27 (the low word); illusion 32, antimagic 36, poison 38,
 * unknown 40, penetrate 41, monster_ban 43 (the high word). The list's bit in the flags is the number of starts before it */
#define SPEC_LISTS_MASK_LO      0x0A12AA09u
#define SPEC_LISTS_MASK_HI      0x00000B51u
#define SPB_ROW_FLAGS           4                      /* a block row's u16 status flags */
#define SPB_ROW_DESC            6                      /* its u16 effect descriptor (0xFFFF none) */

/* the block row of an id past 255, or 0 (no row) */
SPEC_INL const u8 *spec_wide_row(u32 id)
{
    u32 w = id - SPEC_FIRST_WIDE;
    if (w < *(const u16 *)(SPEC_BLOCK + SPB_ROWS_N)) return SPEC_BLOCK + SPB_ROWS + w * SPEC_ROW_BYTES;
    return 0;
}

/* whether special id is on the status list starting at `list` (one of the 16): the list's bytes below 256 (the original
 * x013_in_list's loop), the block row's status flags past 255. Constant shifts only */
SPEC_INL s32 spec_in_list(s32 id, const u8 *list)
{
    u32 lo = SPEC_LISTS_MASK_LO, hi = SPEC_LISTS_MASK_HI, f, p;
    const u8 *row;
    if ((u32)id < SPEC_FIRST_WIDE) {
        for (; *list; list++)
            if (*list == id) return 1;
        return 0;
    }
    row = spec_wide_row((u32)id);
    if (!row) return 0;
    f = *(const u16 *)(row + SPB_ROW_FLAGS);
    for (p = ((u32)list - SPEC_LISTS_FIRST) >> 2; p; p--) {
        if (lo & 1) f >>= 1;
        lo = lo >> 1 | hi << 31;
        hi >>= 1;
    }
    return (s32)(f & 1);
}

/* the effect code of a special past 255 (x013_special_fx's result: the descriptor | 0x8000, -1 for none) */
SPEC_INL s32 spec_fx(u32 id)
{
    const u8 *row = spec_wide_row(id);
    u32 d;
    if (!row) return -1;
    d = *(const u16 *)(row + SPB_ROW_DESC);
    return d == 0xFFFF ? -1 : (s32)(u16)(d | 0x8000);
}
#define SPEC_FX_AT              0x060386D0             /* X003's helpers, after x003_spec_row (with FIRST_PERSON's helpers */
#define SPEC_IN_LIST_AT         0x06038710             /* from 0x06038740 hybrid.py places the second's code, a jump here) */
#define SPEC_IN_LIST(id, list)          CALLF(SPEC_IN_LIST_AT, s32, (s32, const u8 *))((s32)(id), (const u8 *)(list))
#define SPEC_FX(id)                     CALLF(SPEC_FX_AT, s32, (u32))((u32)(id))

/* ---- the attack animations past 255 (XS1, 2 Dec 2026) ---------------------------------------------------------------------
 * X014's x014_attack_anim picks a weapon special's own animation from its table (0x0609ACC4: 122 rows {s16 unit (-1 any), u8
 * special, u8 animation}); a special past 255 has no row there (the byte compare never matches) and plays the default. The
 * block's part at +SPB_ANIMS (offset) / +SPB_ANIMS_N (count) holds rows of 6 bytes {s16 unit, u16 special, u8 animation,
 * u8 0}: spec_anim (inline in X014's x014_attack_anim; was an X003 helper at 0x06038830 until 8 Dec 2026) answers the animation of the first row that names the
 * special and the unit (or any), else the default x014_attack_anim passes (0x60 when the model has it, else 0x30; xs2, 3 Dec
 * 2026: it was computed in the helper by a call of x014_anim_find, 120 bytes, and X003 with retail-debug-mode and the switch
 * had 80 bytes of room) */
#define SPB_ANIM_ROW            6
SPEC_INL s32 spec_anim(const u8 *m, s32 k, s32 dflt)
{
    u32 off = *(const u16 *)(SPEC_BLOCK + SPB_ANIMS), n = *(const u16 *)(SPEC_BLOCK + SPB_ANIMS_N);
    const u8 *e;
    if (!off) return dflt;
    for (e = SPEC_BLOCK + off; n; n--, e += SPB_ANIM_ROW)
        if ((*(const s16 *)e == -1 || *(const s16 *)e == *(const s16 *)(m + 68)) && *(const u16 *)(e + 2) == (u32)k) return e[4];
    return dflt;
}

/* A monster's four specials' high bits come with its stats: the bank row's column MON_ROW_SPEC_HI (u8, the record's
 * +0x7F as SPEC_SET leaves it; registry_monsters.h's bank, OPT_WIDE_MONSTER_IDS), which x012_monster_init copies after the
 * stats. Without the bank (X019's own rows: every id below 256) +0x7F stays 0 */
#define MON_ROW_SPEC_HI         104

/* ---- the names (phase 5) --------------------------------------------------------------------------------------------
 * A special's name is message 0x71B + id below 256 (every text bank's, as the original) and the MARK message
 * SPEC_NAME_MARK + id from 256 (0x6900-0x6BFF; the items' marks are 0x6000-0x63FF, the monsters' names 0x6400-0x67FF:
 * WIDE_MONSTER_IDS.md 8.4). X003's two openings (x003_open, x003_open2) answer a mark with the address of the name's
 * codes in the block (as MON_NAME_IS / mon_name_open do for the monsters' names); an id past 255 with no name in the
 * block (no row, no names part, the block cleared) is the empty text */
SPEC_INL u32 spec_name_msg(u32 id)
{
    return id < SPEC_COUNT_REFERENCE ? id + SPEC_NAME_BASE : id + SPEC_NAME_MARK;
}
#define SPEC_NAME_MSG(id)               spec_name_msg((u32)(id))
#define SPEC_NAME_IS(msg)               ((u32)(msg) - (SPEC_NAME_MARK + SPEC_FIRST_WIDE) < SPEC_COUNT_WIDE - SPEC_FIRST_WIDE)

/* the address of a name mark's codes, or of the empty text */
SPEC_INL u32 spec_name_open(s32 msg)
{
    u32 w = (u32)msg - (SPEC_NAME_MARK + SPEC_FIRST_WIDE), off = *(const u16 *)(SPEC_BLOCK + SPB_NAMES);
    if (off && w < *(const u16 *)(SPEC_BLOCK + SPB_ROWS_N)) return (u32)(SPEC_BLOCK + off + w * SPEC_NAME_BYTES);
    return (u32)(SPEC_BLOCK + SPB_NO_ROW);
}

#endif

#endif

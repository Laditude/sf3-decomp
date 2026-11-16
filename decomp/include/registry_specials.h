/* registry_specials.h: the special id's width (docs/EXTENDED_SPECIALS.md; the Extension "Extended specials list", the
 * switch OPT_EXTENDED_SPECIALS in options.h). Written by hand, not generated.
 *
 * A special id is a byte only where it is stored: the unit record's +0x38-+0x43 (a character's 4 weapon slots x 3; a
 * monster's 4 at +0x38-+0x3B) and +0xAE (the weapon's special), the class rows, the monster stats rows and the item
 * modifiers. Everywhere it travels (X013's and X014's current specials, the combat script, X003's message arguments) it is
 * 16 or 32 bits already (EXTENDED_SPECIALS.md 1.1). With the switch on the record keeps the low byte where it is and the
 * high bits go to the record's free byte +0x7F (no code, C or binary, reads or writes it as a byte: 3.1):
 *   a monster (unit 0x80 and up): bits 2k, 2k + 1 = bits 8-9 of its special k (k = 0-3);
 *   a character: bits 0-1 = bits 8-9 of its weapon's special (+0xAE); its class specials' high bits come from a
 *   per-character table in the specials block (3.4; phase 6: SPEC_CHAR_HI is 0 until then).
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

#else

#define SPEC_INL static inline __attribute__((always_inline))

/* a character's class special k's high bits: the per-character table of the specials block (EXTENDED_SPECIALS.md 3.4,
 * phase 6). 0 until then: a character's class specials are the bytes, as in the original */
#define SPEC_CHAR_HI(unit, k)           0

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
#define SPEC_NAME_MSG(id)               ((u32)(id) < SPEC_COUNT_REFERENCE ? (u32)(id) + SPEC_NAME_BASE : SPEC_NAME_MARK + (u32)(id))
#define SPEC_NAME_IS(msg)               ((u32)(msg) - (SPEC_NAME_MARK + SPEC_FIRST_WIDE) < SPEC_COUNT_WIDE - SPEC_FIRST_WIDE)

#endif

#endif

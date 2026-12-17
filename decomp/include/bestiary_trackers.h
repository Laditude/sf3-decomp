/* The Bestiary Trackers (OPT_BESTIARY_TRACKERS; fu3, 8 Dec 2026; docs/BESTIARY.md "Bestiary Trackers"; the owner's rounds 37 and 40,
 * docs/DECISIONS.md): four counters a monster type the HQ Bestiary lists, kept in the 4 MB RAM cartridge's CART_BT range (cart_map.h)
 * and in the unified save as block 5 (save_unified.h su_bt), shown on the right half of the Bestiary record's STATUS page
 * (decomp/s3/bestiary.c). The owner's rules:
 *   BT1 b  Damage Dealt = the damage the player's units have done to this monster type; Damage Taken = the damage this type has
 *          done to the player's units ("the other way around" of the first draft);
 *   BT2 a  every hit counts, OVERKILL TOO (a 90-damage blow on a 12-HP goblin adds 90); "Only attacks by force members who are part of
 *          the roster count": the attacker of Dealt and Defeated is a character in the force (the force nibble of the save's flags is
 *          not 0), so a guest, a monster on the player's side or monster-on-monster damage counts for nothing; poison, healing and
 *          regeneration are not hits;
 *   BT3 a  Losses = the names of the player's units this type has defeated, each once however often it fell; the first names that fit
 *          the right half, then "+n more" (the overlay);
 *   BT4 a  Damage Dealt and Damage Taken stop at 9,999, Defeated at 999;
 *   BT5 a  separate per scenario: a type that appears in S1 and in S3 has two records (one per scenario's own list).
 *
 * The state, behind an 8-byte head (u32 'BTRK', u16 version, u16 BT_TOTAL), one 14-byte record a listed monster id, the three scenarios'
 * regions one after the other (S3's 112 ids, S1's 106, S2's 121: bestiary_ids.h, ascending; the Premium Disc has no Bestiary):
 *   +0 u16 Damage Dealt, +2 u16 Damage Taken, +4 u16 Defeated, +6 8 bytes: bit n of the string = character n (0-59) was defeated by it.
 * The save block is the BT_DATA bytes after the head. A hit is noted by the code block's bt_hit (cart_map.h CART_FUNCS) from X013's
 * x013_snap_hp_add (the one place every attack, counter, Cleave and spell hit takes HP off a unit), a record is read by the overlay
 * through bt_rec. No cartridge (CART_PRESENT() false): nothing is read or written.
 * NOT VERIFIED ON REAL HARDWARE. */
#ifndef BESTIARY_TRACKERS_H
#define BESTIARY_TRACKERS_H

#include "cart_map.h"
#include "bestiary_ids.h"

#define BT_SCEN_S3      0                               /* the region of the bank (banks.h BANK_S3 0, BANK_S1 1, BANK_S2 2) */
#define BT_SCEN_S1      1
#define BT_SCEN_S2      2
#define BT_TOTAL        (BT_N_S3 + BT_N_S1 + BT_N_S2)
#define BT_REC          14
#define BT_HEAD         8
#define BT_DATA         (BT_TOTAL * BT_REC)             /* the save block's data */
#define BT_BYTES        (BT_HEAD + BT_DATA)             /* the resident state */
#define BT_VERSION      1
#define BT_ADDR         CART_BT_ADDR                    /* cache-through */
#define BT_MAX_DAMAGE   9999
#define BT_MAX_DEFEATED 999
#define BT_CHARS        60                              /* the characters a Losses string names (ids 0-59) */
#define BT_HIT_MON      1                               /* bt_hit kind: a force member hit a monster of the type */
#define BT_HIT_CHR      2                               /* ... the type's monster hit a force member */

_Static_assert(BT_BYTES + 4 <= CART_BT_BYTES, "bestiary trackers: past the cartridge map's range");
_Static_assert(BT_DATA < 65536, "bestiary trackers: the save block's size is a u16");
_Static_assert(BT_CHARS / 8 + 6 <= BT_REC, "bestiary trackers: the losses string");

/* the state cleared: the head and the zero records (a new game; a load of a file without the block) */
static inline __attribute__((always_inline)) void bt_clear(void)
{
    s32 i;
    for (i = BT_HEAD; i < BT_BYTES; i += 4) MEM32(BT_ADDR + i) = 0;
    MEM32(BT_ADDR) = 0x4254524B;                        /* 'BTRK' */
    MEM32(BT_ADDR + 4) = (BT_VERSION << 16) | BT_TOTAL;
}

/* the state valid before it is read: a cartridge never written (or by another program) is cleared */
static inline __attribute__((always_inline)) void bt_valid(void)
{
    if (MEM32(BT_ADDR) != 0x4254524B || MEM32(BT_ADDR + 4) != ((BT_VERSION << 16) | BT_TOTAL)) bt_clear();
}

/* the record of monster id `id` in scenario scen (0 S3, 1 S1, 2 S2) in the cartridge, or 0: not listed, or no cartridge. The state is
 * checked (cleared when never written) first */
CART_FN u8 *bt_rec(s32 scen, s32 id)
{
    static const u8 s3[BT_N_S3] = { BT_IDS_S3 };
    static const u8 s1[BT_N_S1] = { BT_IDS_S1 };
    static const u8 s2[BT_N_S2] = { BT_IDS_S2 };
    const u8 *t = scen == BT_SCEN_S1 ? s1 : scen == BT_SCEN_S2 ? s2 : s3;
    s32 n = scen == BT_SCEN_S1 ? BT_N_S1 : scen == BT_SCEN_S2 ? BT_N_S2 : BT_N_S3;
    s32 off = scen == BT_SCEN_S1 ? BT_N_S3 : scen == BT_SCEN_S2 ? BT_N_S3 + BT_N_S1 : 0, i;
    if ((u32)scen > BT_SCEN_S2 || !CART_PRESENT()) return 0;      /* (the Premium Disc, 3, has no Bestiary) */
    for (i = 0; i < n; i++)
        if (t[i] == id) break;
    if (i == n) return 0;
    bt_valid();
    return (u8 *)(BT_ADDR + BT_HEAD + BT_REC * (off + i));
}

/* one hit noted: kind BT_HIT_MON: `chr` (a force member) did `amount` to monster `mon`, `died` when it fell; BT_HIT_CHR: monster `mon` did
 * `amount` to force member `chr`, `died` when the member fell. The caller (X013) has already tested the sides and the force */
CART_FN s32 bt_hit(s32 scen, s32 kind, s32 mon, s32 chr, s32 amount, s32 died)
{
    static const u8 bit[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };      /* (a table: no variable shift, no libgcc call in the block) */
    u8 *r = bt_rec(scen, mon);
    s32 v, o = kind == BT_HIT_MON ? 0 : 2;
    if (!r) return 0;
    v = MEM16(r + o) + amount;
    MEM16(r + o) = v > BT_MAX_DAMAGE ? BT_MAX_DAMAGE : v;
    if (died) {
        if (kind == BT_HIT_MON) {
            if (MEM16(r + 4) < BT_MAX_DEFEATED) MEM16(r + 4) = MEM16(r + 4) + 1;
        } else if ((u32)chr < BT_CHARS) {
            r[6 + (chr >> 3)] |= bit[chr & 7];
        }
    }
    return 1;
}

#endif

/* OPT_SINGLE_WEAPON (options.h): the one weapon type of a character, drawn from the build's seed out of the character's own
 * weapon types (record +0x5A-0x5D, 0 skips an entry; the four after them are accessory types). No division (SH-2): the hash's
 * 16 bits scaled by the count. tools/builder/single_weapon.py draws the same type for the builder's plan and the start kit.
 *
 * X002's x002_can_equip (export 42) asks, for an item type t, whether it is a weapon (below 100) of a character (below 60) other than the drawn one. X002 has no room for the
 * draw's code in the all-in-one build (R86 round, x2r: with Unbroken Music's town helper X002's code ended 56 bytes past its
 * region), so the Saturn build calls the helper in X039 (decomp/s3/x039.c x039_single_refuses, a HELPER in the dead tail of
 * pcm_obj_create's slot; X039 is resident from x002_main's first load, tools/decomp/x039_map.json) at SW_AT_SINGLE.
 * The PC build calls the body directly */
#ifndef SINGLE_WEAPON_H
#define SINGLE_WEAPON_H
#include "sf3.h"

#define SW_AT_SINGLE    0x060C0510      /* X039's x039_single_refuses (the table tools/decomp/x039_map.json holds it) */

static inline __attribute__((always_inline)) u32 sw_single_type(const u8 *r, u32 id)
{
    u32 h = (u32)OPT_SINGLE_WEAPON ^ (id * 0x9E3779B1u), n = 0, i;
    u8 ty[5];
    h ^= h >> 15; h *= 0x85EBCA6Bu; h ^= h >> 13;
    ty[0] = 0;                                  /* (no weapon type: the draw is 0, which no item's type is) */
    for (i = 0; i < 4; i++)
        if (r[0x5A + i]) ty[n++] = r[0x5A + i];
    return ty[(((h >> 8) & 0xFFFF) * n) >> 16];
}

/* x002_can_equip's test: is the item type t (a weapon below 100 of a character below 60) not the character's drawn one? */
static inline __attribute__((always_inline)) u32 sw_refuses(const u8 *r, u32 id, u32 t)
{
    return t < 100 && id < 60 && t != sw_single_type(r, id);
}

#ifdef PLATFORM_PC
#define SW_REFUSES(r, id, t)    sw_refuses((r), (id), (t))
#else
#define SW_REFUSES(r, id, t)    CALLF(SW_AT_SINGLE, u32, (const u8 *, u32, u32))((r), (id), (t))
#endif
#endif

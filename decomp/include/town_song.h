/* Unbroken Music, Continues in towns (options.h OPT_UNBROKEN_MUSIC_HQ ..., config_page.h CFG_TOWNS_*): the song the arrival
 * at the scene of ROW requests, -1 for none (the town's song goes on). A place is the song its row starts (the owner, 3 Dec
 * 2026, round 84 TM1: Smithy = wherever song 0x1D plays, Pub = wherever 0x1E, so the same on every disc and in every scenario
 * bank, whose rows are read through the same pointer; the HQ 0x1C and the Church 0x13 likewise). Bit 0 HQ, 1 Blacksmith,
 * 2 Pub, 3 Church of CFG_TOWNS_PRESENT / the nibble. It is kept (-1) when the place is on (the nibble's bit differs from the
 * build's default) and a song other than the scene's own plays (1ST's SND_CUR(0), -1 none). With nothing playing (a game loaded
 * in the place; TM3) a church that is on plays the song of the town it leaves to (the first warp of exit 1 whose guard is
 * clear, whose scene is not a battle and does not start a place's song (HQ, Smithy, Pub, Church), as x002_warp walks the scene
 * file's warp table 0x0605E018), the rest play their own.
 * Compares only (no jump table or data: a module's code has no data room).
 *
 * 4 Dec 2026 (x2s): X002 has no room for it in the all-in-one with the Synchronology (its 324 bytes made X002's code end 24
 * bytes past its region, with Single Weapon's check), so the Saturn build calls the copy in X039 (decomp/s3/x039.c
 * x039_town_song, a HELPER; X039 is resident from x002_main's first load, tools/decomp/x039_map.json) at CFG_AT_TOWN_SONG.
 * It was a HELPER of its own in the dead tail of x002_recompute's slot (0x0602AF60) until then. The PC build calls the body
 * directly */
#ifndef TOWN_SONG_H
#define TOWN_SONG_H
#include "sf3.h"
#include "config_page.h"

#define CFG_AT_TOWN_SONG    0x060C4E94      /* X039's x039_town_song (the table tools/decomp/x039_map.json holds it) */

#ifdef PLATFORM_PC
#define CFG_TS_ATTR         __attribute__((unused))
#else
#define CFG_TS_ATTR         __attribute__((always_inline, optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests")))
#endif

static inline CFG_TS_ATTR s32 cfg_town_song(const u8 *row)
{
    u8 *gs = CFG_STATE;
    s32 own = *(s16 *)(row + 8), cur = *(s32 *)0x06023850, p;
    if (CFG_TOWN_EXEMPT(*(s16 *)(row + 2))) return own;       /* (r85 TM5: not a building within a town) */
    if (own == 0x1D)
        p = 2;
    else if (own == 0x1E)
        p = 4;
    else if (own == 0x1C)
        p = 1;
    else if (own == 0x13)
        p = 8;
    else
        return own;
    if (!(p & CFG_TOWNS_PRESENT) || !(((gs[CFG_B_D] >> 4 ^ CFG_TOWNS_DEF) & p)))
        return own;
    if (cur != -1) return cur == own ? own : -1;
    if (p == 8) {
        u32 *t = *(u32 **)0x0605E018, w;
        s32 id;
        do {
            w = *t++;
            if (!(w & 0x7E00) && (w & 0x1FF) == 0x1FF) return own;
        } while ((w & 0x7E00) || (w & 0x1FF) != *(s16 *)(gs + 16));
        for (;;) {
            w = *t++;
            id = (w & 0x7E00) >> 9;
            if ((w & 0x1FF) == 0x1FF || !id) return own;
            if (id != 1 && id != 63) continue;
            id = (w << 5) >> 20;
            if (id != 0x7FF && CALLF(0x0602A090, s32, (u32))(id)) continue;    /* X002 export 12: a flag */
            id = (w & 0x1FF) * 16 + *(s32 *)0x06030260;
            if (!*(s16 *)(id + 4)) {
                id = *(s16 *)(id + 8);              /* (a scene that starts a place's song is no town: Foothill's X1MAYA2) */
                if (id != 0x1C && id != 0x1D && id != 0x1E && id != 0x13) return id;
            }
        }
    }
    return own;
}

/* X002's x002_main: the song for the arrival at ROW's scene */
#ifdef PLATFORM_PC
#define CFG_TOWN_SONG(row)  cfg_town_song(row)
#else
#define CFG_TOWN_SONG(row)  CALLF(CFG_AT_TOWN_SONG, s32, (const u8 *))(row)
#endif
#endif

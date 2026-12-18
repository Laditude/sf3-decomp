/* snow_ground.h: the snow ground (16 Dec 2026; the owner's SNW1-SNW9 and SN1-SN2, docs/DECISIONS.md rounds 107-110, 113, 119;
 * catalog tweaks/graphics/changing-weather.json, whose switch it rides: OPT_CHANGING_WEATHER, or OPT_SELECT_WEATHER, which brings it).
 *
 * In snow weather an outdoor map loads its snow twin instead of its own file: the same map with the snow versions of its ground
 * textures, its animated frames and its ground plane's palette (tools/data/snow_ground.py, made from the player's discs at build time,
 * tools/builder/snow_sets.py). The engine plan is snow5's option A (Work/runs/agents/2026-12-16_snow5_handover.md, the lead's SN3 A and
 * SN4 A): each scenario's twins in one container file in its own directory (the all-in-one: S3's _SNOW3.BIN in the root, S1's
 * _SMFFFF.BIN and S2's _2MFFFF.BIN beside their maps), and 1ST reads a twin in place of the map: the same destination, the twin's bytes,
 * no buffer, no second read. X006 needs no change: the textures, the frames and the palette all come with the file.
 *
 * SNOW_GROUND (1: the builder makes the twins and fills the table; banks_build.py sets it with the switch on in the all-in-one) builds
 * the code. Without it, or with the switch off, nothing here is compiled: every map reads its own file as before.
 *
 * The day: the weather byte (weather.h, event flag byte 0x3E) says snow in bits 0-1 (SNW1 A: Changing Weather's stored weather; SELECT
 * WEATHER's choice is stored the same way). Bit 2 (the battle loading is indoors, written by X002 at every battle's load, before
 * X007 reads its map) counts in a battle scene only (the scene row's +4, the battle, not 0): an indoor battle has no weather, a town
 * after it has the stored weather (the roll keeps bit 2).
 *
 * The table (SNOW_TAB_AT, in 1ST's relinked room: a reservation the relink leaves zero, which banks_build.py's image step fills; 1ST is
 * loaded once at boot and never again), big-endian. On the PC (PSN1 A, 18 Dec 2026) the place is the PC's own: SF3PC's
 * m3/tools/pc_layer.py passes -DSNOW_TAB_AT (its addrplan.h PC_SNOWTAB_AT; the PC runs 1ST in the original's layout, whose code
 * fills this room), and the program writes the table there at start from the install's banks/snow_table.bin, which banks_build.py
 * writes in the PC installer's data-only run (SNOW_PC=1: snow_pc):
 *   +0   u32 SNOW_TAB_MAGIC (the image step's; anything else: no snow ground)
 *   +4   u16 x 4: each bank's container file id in its own directory (banks.h BANK_S3 0, BANK_S1 1, BANK_S2 2, BANK_PD 3; 0 none)
 *   +12  u8 x 4: each bank's twins (the entries are grouped by bank in that order)
 *   +16  u32 (run time, 0 from the image) the twin whose stream a container's load slot may carry: container id << 16 | its first
 *        sector + 1
 *   +20  the entries, 6 bytes each (17 Dec 2026: 8 until the fit check found the all-in-one's relinked 1ST 48 bytes short): u16 the
 *        map's file id in its bank's directory, then u16 + u16 = the twin's first sector in the container << 19 | the twin's bytes
 *        (a container up to 8,192 sectors, a twin under 0x80000 bytes: banks_build.py checks both)
 *
 * Snow Freeze (SN2 A, X013 x013_snow_tex): a twin carries the tile textures at least half snow as a 32-byte list (bit t & 7 of byte
 * t >> 3) in its header area's last 32 bytes (SNOW_LIST_AT once read to 0x00290000: zero on every map with a set), named by its map
 * directory's entry 31 (0x002920F8: unused on every map): in snow weather a cell counts when its texture is on that list. The original
 * maps have no list (entry 31 is 0), so nothing else changes. (17 Dec 2026: first after the twin's last chunk; X006's buffers from
 * 0x002BC000 zeroed it about 44 frames after every load in Beetle, before any spell; the header area stays as loaded while the map is
 * in, snow6's list_diag2.py) */
#ifndef SNOW_GROUND_H
#define SNOW_GROUND_H

#ifndef SNOW_GROUND
#define SNOW_GROUND         0
#endif
#ifdef PLATFORM_PC
#define SNOW_ON_GROUND      OPT_CHANGING_WEATHER    /* (PSN1 A) a runtime switch on the PC: acts with the install's table there */
#else
#define SNOW_ON_GROUND      (OPT_CHANGING_WEATHER && SNOW_GROUND)
#endif

#define SNOW_TAB_MAGIC      0x534E4F57              /* 'SNOW' */
#define SNOW_TAB_N          150                     /* the all-in-one's twins: data/snow_ground_maps.csv lists 146 maps of S1, S2 and S3 with a set (50, 55, 41); even, so SNOW_TAB_AT stays 4-aligned */
#define SNOW_TAB_HEAD       20
#define SNOW_TAB_ENTRY      6
#define SNOW_TAB_BYTES      (SNOW_TAB_HEAD + SNOW_TAB_ENTRY * SNOW_TAB_N)   /* 920: kept by tools/decomp/banks_build.py first_hole, filled by snow_ground_files */
#define SNOW_TAB_END        0x06020B04              /* spell_slots.h SS_EXT_AT: the table ends where that reservation starts */
#ifndef SNOW_TAB_AT                                 /* (the PC passes its own place: the header comment) */
#define SNOW_TAB_AT         (SNOW_TAB_END - SNOW_TAB_BYTES)
#endif
#define SNOW_AT_LOAD        0x060181C0              /* 1ST s1st_snow_load (a HELPER in sl_cmd0E's dead tail) */

#define SNOW_FREEZE_DIR     (0x00292000 + 8 * 31)   /* the loaded map's directory entry 31: {SNOW_LIST_AT, 32} on a twin */
#define SNOW_LIST_AT        0x00291FE0              /* the list: the header area's last 32 bytes (snow_ground.py FREEZE_AT) */

/* (17 Dec 2026, snow7) whether tile texture t of battle map `map` shows snow: the twin's list (SN2 A, above), else snow_textures.h's
 * list. X013's x013_snow_tex, or the cartridge block's wx_snow_cell (weather.h WX_CART). The bit is shifted down one place at a time:
 * the SH-2 has no shift by a register (a shift by t & 7 would call libgcc's __ashrsi3, which the module link lacks) */
#include "snow_textures.h"
static inline __attribute__((always_inline, unused)) s32 snow_tex_of(s32 map, s32 t)
{
#if SNOW_ON_GROUND
    u32 v, k;
    if (MEM32(SNOW_FREEZE_DIR) == SNOW_LIST_AT && MEM32(SNOW_FREEZE_DIR + 4) == 32) {
        v = MEM8(SNOW_LIST_AT + ((u32)t >> 3 & 31));
        for (k = t & 7; k; k--)
            v >>= 1;
        if (v & 1)
            return 1;
    }
#endif
    return snow_texture(map, t);
}

#endif

/* The shared colour hook for the effects (OPT_FX_SHARED_HOOK, fx4, 8 Dec 2026): ONE function in the cartridge code block that
 * applies a spell look's colour label to every palette an effect block queues to colour RAM, instead of the per-block hooks of
 * fx_look.h (about 520 C bytes in each block that has looks).
 *
 * Where it runs. Every block queues its palettes with s1st_cram_queue (1ST 0x060145B4: 94 calls in 46 of the 69 blocks, and the
 * library's kits). With the switch on that function asks the state word (FXH_STATE, the code block's header +60) and, when an
 * effect with a look is running, calls fxh_cram() first: it finds the row of (the running block, the code's look) in fx_looks.h's
 * rows, and when the queued destination is one of the colour banks that row names, it passes the n colours (in place, as the
 * per-block hook does) through fxl_col() before they are queued. The blocks are the disc's bytes: nothing of the hook is in
 * EFFECT.BIN.
 *
 * The state. X014's x014_effect_run sets FXH_STATE = FXH_ON | block << 8 | look (block from x014_effect_slot, so the PD's table
 * counts) before the block's start runs, and x014_effect_end (and the combat set-up) clears it, so no other queue to colour RAM
 * (the menus, the field) is touched.
 *
 * What it reaches: a palette the block (or its library kit) queues through s1st_cram_queue after the effect began, at a bank its
 * row names. What it cannot: direct colours of flat polygons, the Gouraud ramps the blocks fill (ef_ramps_fn: RAM tables read
 * by polygons), the stage's light and backdrop (ef_light_set / ef_light_rgb queue through s1st_vdp_queue), the VDP2 colour
 * offsets (flashes, fades), and a palette the block recomputes into a buffer it queued earlier only if it queues it again (the
 * hook then sees each queue). docs/ENGINE_NOTES.md "The shared colour hook".
 *
 * The rows are fx_looks.h's: a row names sites (FXL_PAL_A, FXL_PAL_B); the table below maps them to the CRAM bank (word index)
 * the block puts that palette in. A later label table would name banks directly. */
#ifndef FX_HOOK_H
#define FX_HOOK_H

#include "cart_map.h"
#define EF_CODE         0
#define EFFECT_BLOCK    (-1)
#define FXL_SHARED      1
#include "fx_look.h"

#define FXH_STATE       CART_LOG(11)            /* the code block's header +60: the running effect's look (0: none) */
#define FXH_ON          0x80000000u
#define FXH_PACK(blk, code) ((((code) & 0x8000) ? 0 : ((((code) >> 12) & 7) ? (FXH_ON | (u32)(blk) << 8 | (((code) >> 12) & 7)) : 0)))

/* the rows: block | look << 8, then the row's four words */
#define FXL_ROW(blk, k, st, md, fl, sc, br, c0, c1, c2, c3, dx, dy, dz)                                                 \
    { (u32)(blk) | (u32)(k) << 8, FXL_W0(st, md, fl, sc), FXL_W2(c0, c1), FXL_W2(c2, c3), FXL_W3(br, dx, dy, dz) },
static const u32 fxh_rows[][5] = {
#include "fx_looks.h"
    { 0xFFFFFFFFu, 0, 0, 0, 0 }
};
#undef FXL_ROW

/* a block's sites' banks: block, bank of FXL_PAL_A, bank of FXL_PAL_B (0: none). 1 and 46: the glow 0x200, the second ramp 0x180;
 * 27: the breath 0x180 */
static const u16 fxh_banks[][3] = { { 1, 0x200, 0x180 }, { 27, 0x180, 0 }, { 46, 0x200, 0x180 }, { 0xFFFF, 0, 0 } };

CART_FN u32 fxh_cram(u32 src, s32 i, s32 n)
{
    u32 st = FXH_STATE, key, a, b, k;
    const u32 *r;
    const u16 *bk;
    u16 *p;
    s32 j, step;
    if (!(st & FXH_ON))
        return src;
    key = (st & 255) << 8 | (st >> 8 & 255);                    /* look << 8 | block */
    for (r = fxh_rows[0]; r[0] != 0xFFFFFFFFu && r[0] != key; r += 5)
        ;
    if (r[0] == 0xFFFFFFFFu)
        return src;
    for (bk = fxh_banks[0]; bk[0] != 0xFFFF && bk[0] != (st >> 8 & 255); bk += 3)
        ;
    a = (r[1] & FXL_PAL_A) ? bk[1] : 0;
    b = (r[1] & FXL_PAL_B) ? bk[2] : 0;
    if (!((a && (u32)i == a) || (b && (u32)i == b)))
        return src;
    for (step = 1; n * step < 128; step <<= 1)
        ;
    p = (u16 *)src;
    for (j = 0; j < n; j++) {
        k = (u32)(j * step) & 127;
        p[j] = fxl_col_body(r + 1, p[j], k);
    }
    return src;
}

#endif

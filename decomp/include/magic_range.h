/* magic_range.h: the Magic Range Display (option MAGIC_RANGE_DISPLAY): the spell ring of the free cursor's C display,
 * kept apart from the shared range map (0x060B9000: 0xFF none, 1 move, 2 reach), which other code reads and clears.
 * X012's helper x012_spell_ring (decomp/s3/x012.c; x007_map_look calls it after x012_attack_overlay) marks the cells a
 * damage spell of the unit reaches beyond its move and attack range in a bitmap, sets the masks when it marked any (else
 * clears them) and writes MR_FRESH. X006's refresh request (x006_request_refresh, the call that shows any new range)
 * consumes MR_FRESH and clears the masks when it finds anything else, so the ring shows from the C display's own refresh
 * until the next range is drawn, as long as the move and attack range it belongs to; x006_stream_init (a map's start)
 * clears them too. While the masks are set (shown), X006's readers of the range map take a cell the map leaves 0xFF with
 * its bit set as tile kind 3: x006_view_attrs draws it as an attack reach tile, x006_map_colours hands the tile shading's
 * steps to X012's helper x012_ring_shade (x006_shade_tiles' steps with a third kind; X012 is in memory then: the masks are
 * only set inside x007_map_look, and every way out of it draws a range anew) and colours shades 20-29 from MR_RGB.
 *
 * WHERE (15 Nov 2026; the register of spare work RAM, docs/RAM_SLACK.md): 0x060F8400-0x060F863B, in the slack between 1ST's
 * boot module X001 (0x060F6000, boot only) and the Extended monster list's blocks (MON_LOOK_ADDR 0x060F9000,
 * registry_monsters.h): nothing is loaded there, 1ST's stack marks (one word every 256 bytes, checked only from 0x060FA000
 * up) are the only content, and the draw-job queue peaked at 0x060F6E40 (the highest cutscene) and 0x060F55F8 in battles
 * (ENGINE_NOTES, "The draw-job queue"). Every state scanned (S3 English story battles and field states, the user's states,
 * S3 JP, Definitive S1/S2 states) holds only zeros and marks there. The state and masks are written (zero) in the field
 * too, by X006 at a map's start and at each refresh request. */
#ifndef MAGIC_RANGE_H
#define MAGIC_RANGE_H

#include "sf3.h"

#define MR_BITS             0x060F8400     /* cell i = z * 64 + x: byte i >> 3, bit MR_MASKS[i & 7]; cells 4096-4223 (the
                                              row X006's counts read past the map, and the cell after) stay 0 */
#define MR_BITS_SIZE        528
#define MR_STATE            (MR_BITS + MR_BITS_SIZE)      /* u32: MR_FRESH, or anything else */
#define MR_MASKS            (MR_STATE + 4)                /* u8[8]: 1, 2, 4, ... 0x80 while the ring is shown (the SH-2 has no
                                                             variable shift), else 0 */
#define MR_RGB              (MR_MASKS + 8)                /* u16[16]: the ring's glow colour at each pulse level 0-15 */
#define MR_FRESH            0x4D524631u    /* 'MRF1': the bits just written, their refresh not yet asked for */
#define MR_KIND             3              /* the tile kind X006 gives a spell ring cell */

/* the ring's glow: its peak offsets from the Gouraud neutral 16 (of 31) at pulse level 15, as COLOUR_BLIND_PALETTE's attack
 * glow is drawn (16 + offset x level / 15; the mock-ups' final values, Work/analysis/mockups_2026-11-15h/magic_range.html):
 * orange, or brown with any colour-blind palette */
#if OPT_COLOUR_BLIND_PALETTE
#define MR_SPELL_R          5
#define MR_SPELL_G          (-2)
#define MR_SPELL_B          (-9)
#else
#define MR_SPELL_R          14
#define MR_SPELL_G          10
#define MR_SPELL_B          7
#endif

/* X012's helpers, for X007 and X006 (x012.c, which defines MAGIC_RANGE_X012, has them as functions) */
#ifndef MAGIC_RANGE_X012
#define x012_spell_ring     CALLF(0x06076CCC, void, (s32, u32, u32))   /* (unit, range map, attribute map) */
#define x012_ring_shade     CALLF(0x06075218, s32, (void))             /* x006_shade_tiles' step (0x0604898C) with kind 3 */
#endif

#endif

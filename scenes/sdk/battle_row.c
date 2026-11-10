/* Several battles in one scene row (original discs: tools/editor/original.py make_row, docs/BATTLE_EDITOR_ORIGINAL.md
 * "Several battles in one row").
 *
 * The row's scene file is its first battle's. Every other battle of the row is the bytes where its own file differs
 * from that one (its units' tables, its header slots, where its warp table is), kept here and written over the file
 * once, before the engine reads any of them. The warp into the row names the battle by its entry number (game state
 * +0x12, which X002 sets from the warp and leaves alone in a battle). Until then header slots 0, 4, 18 and 26 (42 on
 * S3 and the PD) lead here: X007 calls 18 first in a fresh battle, 0 first in one resumed from a save, and the other
 * two come early too. Whichever comes first selects the battle; its bytes put back every slot's own target, so this
 * runs once a visit, and the slot asked for is then called as the battle has it. X002 reads a scene file again when
 * the scene before had another (0x0602CE78), and every way into these rows and out of them is another scene's (the
 * editor refuses a loss that leads into a new battle's row), so nothing written here carries over to the next visit.
 * The battle id (game state +0x18: its won flag 0x380 + id, its rounds) is the battle's own.
 *
 * row_gen.h (from make_row): ROW_GS (the word that points at the game state), ROW_BASE (where the scene loads),
 * ROW_N, ROW_ENTRY / ROW_ID / ROW_AT (each battle's entry, id, and where its bytes start in ROW_DIFF), ROW_DIFF
 * (runs of u16 offset, u16 count, the bytes padded to even; 0xFFFF ends a battle's), ROW_W0 ... (each wrapped slot's
 * target word). */
#include "sf3.h"
#include "row_gen.h"

typedef s32 (*slot_fn)(s32, s32, s32, s32);

static void row_select(void)
{
    u8 *gs = *(u8 *volatile *)ROW_GS;
    s16 e = *(volatile s16 *)(gs + 0x12);
    const u16 *d = ROW_DIFF + ROW_AT[0];
    s16 id = ROW_ID[0];
    int k;
    for (k = 1; k < ROW_N; k++)
        if (ROW_ENTRY[k] == e) { d = ROW_DIFF + ROW_AT[k]; id = ROW_ID[k]; }
    *(volatile s16 *)(gs + 0x18) = id;
    while (d[0] != 0xFFFF) {
        volatile u8 *to = (volatile u8 *)(ROW_BASE + d[0]);
        const u8 *from = (const u8 *)(d + 2);
        u16 n = d[1], i;
        for (i = 0; i < n; i++) to[i] = from[i];
        d += 2 + (n + 1) / 2;
    }
}

#define ROW_SLOT(k) s32 row_slot_##k(s32 a, s32 b, s32 c, s32 d) \
    { row_select(); return ((slot_fn)*(volatile u32 *)(ROW_BASE + ROW_W##k))(a, b, c, d); }
ROW_SLOT(0)
ROW_SLOT(4)
ROW_SLOT(18)
ROW_SLOT(26)
#ifdef ROW_W42
ROW_SLOT(42)
#endif

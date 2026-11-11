/* X1AHIRU2.BIN: a field scene in the dark (its start in lib_scn01.c: this set-up, then the object lists, the light
 * editor and the light put each frame). */
#include "scene.h"

#define hiru2_DEC0          CALLF(FN1ST(0x0600DEC0), void, (u32))
#define hiru2_CD5C          CALLF(FN1ST(0x0600CD5C), void, (s32))
#define hiru2_09D0C         CALLF(FN1ST(0x06009D0C), void, (s32, s32))
#define hiru2_E590          CALLF(FN1ST(0x0600E590), void, (s32))
#define hiru2_sys_byte      CALLF(FN1ST(0x0600E59C), void, (s32, s32))
#define HIRU2_SCENERY_COUNT MEM16(0x06061F70)
#define HIRU2_SCENERY       MEM32(0x06061F74)       /* the scenery records where X006 reads them */
#define HIRU2_HEADER        MEM32(0x06061F78)       /* the map's header (MPD) */
#define HIRU2_LISTS         ((SceneList *)0x06060E0C)   /* the scene's object lists */

/* the scene set up: the map header and scenery table (the copy at 0x060A0000 when the header has bit 1 and not
 * bit 7), the object lists, scenery tags and light; the header's bit 2 cleared, SGL set for the dark (1ST) and the
 * palette darkened (-5, -3, -1) */
ORIG(0x0605E070) void hiru2_setup(void)
{
    u8 *h = *(u8 **)MEM32(0x00290000);
    s8 b;

    HIRU2_HEADER = (u32)h;
    b = *h;
    if ((b & 2) && !(b & 0x80)) {
        HIRU2_SCENERY = 0x060A000C;
        HIRU2_SCENERY_COUNT = MEM16(0x060A0008);
    } else {
        HIRU2_SCENERY = 0x0029210C;
        HIRU2_SCENERY_COUNT = MEM16(0x00292108);
    }
    sc_mobjs_init();
    sc_lists_start(HIRU2_LISTS);
    sc_scenery_tags((s8)MEMS16(MEM32(HIRU2_HEADER + 12) + 12));
    sc_light_fetch();
    MEM8(HIRU2_HEADER) &= ~4;
    hiru2_DEC0(16);
    hiru2_CD5C(0);
    hiru2_09D0C(5, 3);
    hiru2_E590(82);
    hiru2_sys_byte(5, 24);
    sc_palette_shift(-5, -3, -1);
}

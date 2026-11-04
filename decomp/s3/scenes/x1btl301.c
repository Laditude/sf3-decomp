/* X1BTL301.BIN: the scene's own code (battle). Header hooks: monster 60 speaks (message 0x985), the map's gate
 * opened (a 1 x 1 cell copied from (62, 62) to (26, 33): tiles, terrain and heights, flag 0x300), the force's
 * arrivals of kind 3 drawn through the far matrix (flag 0x13C; again from a task once flag 0x114 is set), and X012's
 * per-unit AI override: monsters 0x80 and 0x83 change their AI mode once 0x81 or 0x82 is down, 0x84 stays put. */
#include "scene.h"

#define GS                  MEM32(0x0602A054)                   /* the game state */
#define SAY_MSG             MEM32(0x06023B04)                   /* the message base x022_say counts on from */
#define FAR_MATRIX          0x06065990                          /* lib sc_far_matrix: the matrix of far objects */

#define x007_unit_obj       CALLF(0x0605450C, u8 *, (s32))         /* X007 export 1: a unit's object */
#define x012_set_ai_mode    CALLF(0x060701BC, s32, (s32, s32))     /* X012 export 37 (battle): a unit's AI mode */

/* the scene's map edits (lib_scn02.c, lib_battle2.c) */
extern void sc_map_tiles_copy_b(s32 sx, s32 sy, s32 dx, s32 dy, s32 w, s32 h);
void btl301_far_units(void);

/* header slot (a battle script's call): monster 60 says message 0x985; 0 */
ORIG(0x0605E2BC) s32 btl301_say_60(void)
{
    x002_cutscene_begin();
    SAY_MSG = 0x985;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* the gate opened: the 1 x 1 cell at (62, 62) copied to (26, 33) (tiles, terrain, heights), flag 0x300; 0 */
ORIG(0x0605E2FC) s32 btl301_gate_open(void)
{
    btl301_far_units();
    sc_map_tiles_copy_b(62, 62, 26, 33, 1, 1);
    sc_map_copy_terrain(62, 62, 26, 33, 1, 1);
    sc_map_copy_heights(62, 62, 26, 33, 1, 1);
    x002_flag_set(0x300);
    return 0;
}

/* flag 0x13C set; the force's units (game state +0x2C, -1 ends) other than 60 whose arrival kind (+0x98) is 3 have
 * their objects drawn through the far matrix (object +84) */
ORIG(0x0605E368) void btl301_far_units(void)
{
    s32 k, unit;
    u8 *o;

    x002_flag_set(0x13C);
    for (k = 0; k <= 99; k++) {
        unit = MEMS16(GS + 44 + k * 2);
        if (unit == -1)
            return;
        if (unit == 60 || MEM8(x002_get_unit_record(unit) + 0x98) != 3)
            continue;
        o = x007_unit_obj(unit);
        if (o)
            MEM32(o + 84) = FAR_MATRIX;
    }
}

/* a task: once flag 0x114 is set, btl301_far_units and the task removed (r0 the removal's, else the flag test's) */
ORIG(0x0605E3DC) s32 btl301_wait_flag_task(void)
{
    s32 r = x002_flag_test(0x114);

    if (r == 1) {
        btl301_far_units();
        r = s1st_task_remove(btl301_wait_flag_task);
    }
    return r;
}

/* X012's per-unit AI override (unit, cost, attr, act, ctx): 0x80 and 0x83 switch to AI mode 1 once 0x81 or 0x82 is
 * down; 0x84, unless game state +0x11F, holds (act: 99, 0, -1; ctx: -1, -1) and is handled (1); else 0 */
ORIG(0x06062158) s32 btl301_ai_override(s32 unit, s32 cost, s32 attr, s16 *act, s16 *ctx)
{
    unit = (s16)unit;
    if (unit == 0x80 || unit == 0x83) {
        if (MEMS16(x002_get_unit_record(0x81) + 0x82) > 0 && MEMS16(x002_get_unit_record(0x82) + 0x82) > 0)
            return 0;
        x012_set_ai_mode(unit, 1);
        return 0;
    }
    if (unit != 0x84 || MEM8(GS + 0x11F))
        return 0;
    act[0] = 99;
    act[3] = 0;
    act[4] = -1;
    ctx[0] = -1;
    ctx[1] = -1;
    return 1;
}

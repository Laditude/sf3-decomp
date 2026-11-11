/* X1A_RM01.BIN: a house with rooms (the scene's start and header hooks are lib_town3.c's): its three doors, the
 * search spots (gold, nothing, notes), the shopkeeper (actor 61), and which rooms are shown (a 4 x 4 grid of cells
 * by the entry, and the visible rectangle from it). */
#include "scene.h"

#define rm01_screen_cells   CALLF(FN1ST(0x0600CE84), void, (s8 *))        /* SGL: the cells' bytes for the screen */
#define RM01_GS             ((u8 *)MEM32(0x0602A054))   /* the game state: +18 the entry */
#define RM01_CAM_BLOCK      MEM32(0x0603CA80)       /* X005 32: the camera block (+2 yaw) */
#define RM01_CELLS          ((s8 *)0x06062814)      /* 4 x 4 cells: 1 shown */
#define RM01_RECT           ((s16 *)0x0606280C)     /* sc_view_rect: x0, x1, z0, z1 */
#define RM01_DOOR_OPEN      0x0606253C              /* object scripts: a door opening */
#define RM01_DOOR_OPEN2     0x060624DC
#define RM01_OFF            0x10000000              /* far away: an object put out of sight */
#define RM01_ENTER()        do { x002_flag_set(0x137); x002_flag_set(0x138); x002_cutscene_begin(); } while (0)

/* the door 0x2B3: the camera turned (yaw 0x4000), sound 0x234, the door opens and goes away, flag 0x201 */
ORIG(0x0605E06C) s32 rm01_door_2b3(void)
{
    RM01_ENTER();
    MEM16(RM01_CAM_BLOCK + 2) = 0x4000;
    s1st_sound_cmd(0x234);
    sc_obj_script(0x2B3, RM01_DOOR_OPEN);
    sc_obj_wait_script(0x2B3);
    sc_obj_stop_at(0x2B3, RM01_OFF, RM01_OFF);
    x002_flag_set(0x201);
    return x002_cutscene_end();
}

/* the door 0x2B2 (flag 0x202) */
ORIG(0x0605E0FC) s32 rm01_door_2b2(void)
{
    RM01_ENTER();
    s1st_sound_cmd(0x234);
    sc_obj_script(0x2B2, RM01_DOOR_OPEN);
    sc_obj_wait_script(0x2B2);
    sc_obj_stop_at(0x2B2, RM01_OFF, RM01_OFF);
    x002_flag_set(0x202);
    return x002_cutscene_end();
}

/* the door 0x2B4 (another opening, flag 0x203) */
ORIG(0x0605E17C) s32 rm01_door_2b4(void)
{
    RM01_ENTER();
    s1st_sound_cmd(0x234);
    sc_obj_script(0x2B4, RM01_DOOR_OPEN2);
    sc_obj_wait_script(0x2B4);
    sc_obj_stop_at(0x2B4, RM01_OFF, RM01_OFF);
    x002_flag_set(0x203);
    return x002_cutscene_end();
}

/* searched: 5 gold (spot 1, flag 0x7A8) */
ORIG(0x0605E1FC) s32 rm01_search1(void)
{
    RM01_ENTER();
    sc_search_gold(1, 5, 0x7A8);
    return x002_cutscene_end();
}

/* searched: 40 gold (spot 2, flag 0x7A9) */
ORIG(0x0605E240) s32 rm01_search2(void)
{
    RM01_ENTER();
    sc_search_gold(2, 40, 0x7A9);
    return x002_cutscene_end();
}

/* searched: nothing (spots 3, 4, 5) */
ORIG(0x0605E284) s32 rm01_search3(void)
{
    RM01_ENTER();
    sc_search_nothing(3, -1);
    return x002_cutscene_end();
}

ORIG(0x0605E2C4) s32 rm01_search4(void)
{
    RM01_ENTER();
    sc_search_nothing(4, -1);
    return x002_cutscene_end();
}

ORIG(0x0605E304) s32 rm01_search5(void)
{
    RM01_ENTER();
    sc_search_nothing(5, -1);
    return x002_cutscene_end();
}

/* searched: message 0x92C */
ORIG(0x0605E344) s32 rm01_search_note(void)
{
    RM01_ENTER();
    sc_search_say(0x92C);
    return x002_cutscene_end();
}

/* read: messages 0x997, 0x998, 0x999 */
ORIG(0x0605E388) s32 rm01_read_997(void)
{
    RM01_ENTER();
    sc_say_random(0x997);
    return x002_cutscene_end();
}

ORIG(0x0605E3CC) s32 rm01_read_998(void)
{
    RM01_ENTER();
    sc_say_random(0x998);
    return x002_cutscene_end();
}

ORIG(0x0605E410) s32 rm01_read_999(void)
{
    RM01_ENTER();
    sc_say_random(0x999);
    return x002_cutscene_end();
}

/* the shopkeeper (actor 61): X023 (file 0x1D8) loaded and its item shop (shop 107, messages 0x9E3, 0x9AD) */
ORIG(0x0605E454) s32 rm01_shop(void)
{
    x002_cutscene_begin();
    x022_actors_face_each_other(61, 7);
    s1st_file_load(0x1D8, 0x06078000);
    s1st_load_wait();
    x023_item_shop(61, 107, 0x9E3, 0x9AD);
    return x002_cutscene_end();
}

/* header slot 5: actor 61 only on entry 1, actors 62-66 only on entry 2 (the others put away) */
ORIG(0x0605E4C8) s32 rm01_slot5(void)
{
    x002_cutscene_begin();
    if (MEMS16(RM01_GS + 18) != 1)
        x022_actor_set_pos(61, RM01_OFF, RM01_OFF);
    if (MEMS16(RM01_GS + 18) != 2) {
        x022_actor_set_pos(62, RM01_OFF, RM01_OFF);
        x022_actor_set_pos(63, RM01_OFF, RM01_OFF);
        x022_actor_set_pos(64, RM01_OFF, RM01_OFF);
        x022_actor_set_pos(65, RM01_OFF, RM01_OFF);
        x022_actor_set_pos(66, RM01_OFF, RM01_OFF);
    }
    return x002_cutscene_end();
}

/* the rooms shown: cell 5 on entry 1, cell 2 on entry 2, else all; the shown cells' bounds (in 0x200 units, rows
 * from the far side) into the visible rectangle, each cell's byte its index * 4 - 64 (-52 hidden) for SGL */
ORIG(0x0605E5D4) void rm01_rooms_shown(void)
{
    s8 *cells = RM01_CELLS;
    s16 *r = RM01_RECT;
    s32 k, row, col, e, z0;

    for (k = 0; k < 16; k++)
        cells[k] = 0;
    e = MEMS16(RM01_GS + 18);
    if (e == 1)
        cells[5] = 1;
    else if (e == 2)
        cells[2] = 1;
    else
        for (k = 0; k < 16; k++)
            cells[k] = 1;
    r[2] = 4;
    r[0] = 4;
    r[3] = -1;
    r[1] = -1;
    for (row = 0; row < 4; row++)
        for (col = 0; col < 4; col++) {
            k = row * 4 + col;
            if (cells[k]) {
                if (col < r[0])
                    r[0] = col;
                if (col > r[1])
                    r[1] = col;
                if (row < r[2])
                    r[2] = row;
                if (row > r[3])
                    r[3] = row;
                cells[k] = k * 4 - 64;
            } else
                cells[k] = -52;
        }
    if (r[0] == 4) {
        r[2] = 0;
        r[0] = 0;
        r[3] = 0x800;
        r[1] = 0x800;
        return;
    }
    r[0] = r[0] << 9;
    r[1] = (r[1] + 1) << 9;
    z0 = r[2];
    r[2] = (3 - r[3]) << 9;
    r[3] = (4 - z0) << 9;
    rm01_screen_cells(cells);
}

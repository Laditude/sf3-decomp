/* X1BEERIN.BIN: the inn at the beer town (the scene's start, header hooks and area set-up are lib_town3.c's): its
 * people (a weapon shop, an item shop, the blacksmith X027), search spots, four doors that open once, the rooms
 * shown by the entry (a 4 x 4 grid of cells and the visible rectangle from it, each room's actors shown), and two
 * passages that move the leader to another part of the inn. */
#include "scene.h"

#define bin_face_load       CALLF(0x060704B0, void, (s32))         /* X022 100: a face loaded */
#define bin_portrait_face   CALLF(0x060704BC, s32, (s32, s32, s32, s32, u32))   /* X022 101 (face, x, y, mode, pflags) */
#define bin_blacksmith      CALLF(0x06078000, s32, (s32))          /* X027 (file 0x1DC) export 0 (first message) */
#define bin_screen_cells    CALLF(0x0600CE84, void, (s8 *))        /* SGL: the cells' bytes for the screen */
#define BIN_GS              ((u8 *)MEM32(0x0602A054))
#define BIN_SAY_ID          MEM32(0x06023B04)       /* the message X022 19 says next */
#define BIN_FADE_LAYERS     MEM32(0x06023AF0)
#define BIN_FADE_FRAMES     MEM32(0x06023AF4)
#define BIN_CAM_BLOCK       (*(u16 **)0x0603CA80)   /* X005 32: the camera block (+0 pitch, +2 yaw) */
#define BIN_CAM_ANGLES      (*(u16 **)0x0603CA20)   /* X005 24: the camera's angles */
#define BIN_PF              0x80                    /* portrait flags */
#define BIN_OBJS            ((const s32 *)0x06061FD8)   /* four scene objects (the doors) */
#define BIN_OBJ_FLAGS       ((const s32 *)0x06061FE8)   /* a flag of each */
#define BIN_ACTORS          ((const s32 *)0x06062334)   /* the inn's 29 actors */
#define BIN_FACINGS         ((s16 *)0x06063560)     /* the doors' facings kept */
#define BIN_DOOR_OPEN       0x0606315C              /* object scripts: a door opening */
#define BIN_DOOR_OPEN2      0x060631BC
#define BIN_CELLS           ((s8 *)0x06063494)      /* 4 x 4 cells: 1 shown */
#define BIN_RECT            ((s16 *)0x0606348C)     /* sc_view_rect: x0, x1, z0, z1 */
#define BIN_OFF             0x10000000              /* far away: an actor put out of sight */

void bin_doors_back(void);
void bin_room_actors(s32 e);

/* actor 58 (once: flag 0xCEF) says 0x978 */
ORIG(0x0605E06C) s32 bin_talk58(void)
{
    x002_flag_set(0x137);
    x002_cutscene_begin();
    BIN_SAY_ID = 0x978;
    x022_actors_face_each_other(58, 7);
    x022_wait(5);
    x022_say(58, BIN_PF);
    x002_flag_set(0xCEF);
    return x002_cutscene_end();
}

/* read: messages 0x9B5, 0x9B6, 0x9B7, 0x9B4 */
ORIG(0x0605E0D4) s32 bin_read_9b5(void)
{
    return sc_say_random(0x9B5);
}

ORIG(0x0605E0EC) s32 bin_read_9b6(void)
{
    return sc_say_random(0x9B6);
}

ORIG(0x0605E108) s32 bin_read_9b7(void)
{
    return sc_say_random(0x9B7);
}

ORIG(0x0605E120) s32 bin_read_9b4(void)
{
    return sc_say_random(0x9B4);
}

/* searched: 1000 gold (spot 2, flag 0xF93), 900 gold (spot 7, flag 0xF92) */
ORIG(0x0605E164) s32 bin_search2(void)
{
    return sc_search_gold(2, 1000, 0xF93);
}

ORIG(0x0605E1D0) s32 bin_search7(void)
{
    return sc_search_gold(7, 900, 0xF92);
}

/* actor 86: X023's weapon shop (shop 6, messages 0x9C1, 0x9B8) */
ORIG(0x0605E1EC) s32 bin_weapon_shop(void)
{
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actor_turn_toward(86, 7);
    s1st_file_load(0x1D8, 0x06078000);
    s1st_load_wait();
    x023_weapon_shop(86, 6, 0x9C1, 0x9B8);
    return x002_cutscene_end();
}

/* actor 87: X023's item shop (shop 106, messages 0x9EE, 0x9B8) */
ORIG(0x0605E25C) s32 bin_item_shop(void)
{
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actor_turn_toward(87, 7);
    s1st_file_load(0x1D8, 0x06078000);
    s1st_load_wait();
    x023_item_shop(87, 106, 0x9EE, 0x9B8);
    return x002_cutscene_end();
}

/* actor 88, the blacksmith: X027 loaded, face 0x118 loaded and opened (42, 52), X027's blacksmith (messages 0x983) */
ORIG(0x0605E2CC) s32 bin_blacksmith_talk(void)
{
    x002_flag_set(0x137);
    x002_cutscene_begin();
    s1st_file_load_wait(0x1DC, 0x06078000);
    x022_actor_turn_toward(88, 7);
    bin_face_load(0x118);
    bin_portrait_face(0x118, 42, 52, 1, 0x880);
    s1st_load_wait();
    bin_blacksmith(0x983);
    return x002_cutscene_end();
}

/* actor 72 says 0x971 */
ORIG(0x0605E35C) s32 bin_talk72(void)
{
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    BIN_SAY_ID = 0x971;
    x022_actor_turn_toward(72, 7);
    x022_wait(10);
    x022_say(72, BIN_PF);
    return x002_cutscene_end();
}

/* a door (object id) that opens once (flag): its script, then it stops being solid (+92) */
#define BIN_DOOR(id, script, flag) do { \
        r = x002_flag_test(flag); \
        if (r) \
            return r; \
        x002_flag_set(0x138); \
        x002_flag_set(0x137); \
        x002_cutscene_begin(); \
        sc_obj_script(id, script); \
        sc_obj_wait_script(id); \
        MEM8(sc_obj_get(id) + 92) = 0; \
        x002_flag_set(flag); \
        return x002_cutscene_end(); } while (0)

/* the doors 0x1E0-0x1E3 (flags 0x203-0x206) (4 bytes over their slots: GCC keeps the flag's answer in a saved
 * register to reuse its 0) */
ORIG(0x0605E3C4) s32 bin_door_1e0(void)
{
    s32 r;

    BIN_DOOR(0x1E0, BIN_DOOR_OPEN, 0x203);
}

ORIG(0x0605E448) s32 bin_door_1e1(void)
{
    s32 r;

    BIN_DOOR(0x1E1, BIN_DOOR_OPEN, 0x204);
}

ORIG(0x0605E4CC) s32 bin_door_1e2(void)
{
    s32 r;

    BIN_DOOR(0x1E2, BIN_DOOR_OPEN2, 0x205);
}

ORIG(0x0605E550) s32 bin_door_1e3(void)
{
    s32 r;

    BIN_DOOR(0x1E3, BIN_DOOR_OPEN2, 0x206);
}

/* a passage: faded out (15 frames, sound 0x20C), the areas set up again for entry e, the leader put at (x, z) facing
 * dir, the doors' facings back, the camera on the leader at yaw, faded in */
#define BIN_PASSAGE(e, x, z, dir, yaw, pause) do { u16 *cam_; \
        x002_flag_set(0x138); \
        x002_cutscene_begin(); \
        s1st_sound_cmd(0x20C); \
        BIN_FADE_FRAMES = 15; \
        s1st_fade_to_black(BIN_FADE_LAYERS, BIN_FADE_FRAMES); \
        s1st_fade_wait(); \
        s1st_task_remove(sc_view_rect_task); \
        sc_enter(e); \
        x022_actor_set_pos(7, x, z); \
        x022_actor_turn_to(7, dir); \
        pause; \
        bin_doors_back(); \
        MEM8(x022_camera_obj() + 93) = 0; \
        x022_camera_follow(7, 0); \
        cam_ = BIN_CAM_BLOCK; \
        cam_[1] = yaw; \
        BIN_CAM_ANGLES[0] = cam_[0]; \
        BIN_CAM_ANGLES[1] = BIN_CAM_BLOCK[1]; \
        s1st_fade_in(BIN_FADE_LAYERS, BIN_FADE_FRAMES); \
        s1st_fade_wait(); \
        return x002_cutscene_end(); } while (0)

/* to entry 8 at (0x530, 0x40) */
ORIG(0x0605E5D4) s32 bin_passage8(void)
{
    BIN_PASSAGE(8, 0x5300000, 0x400000, 0x4000, 0xD000, x022_wait(6));
}

/* to entry 6 at (0x490, 0x240) */
ORIG(0x0605E6E4) s32 bin_passage6(void)
{
    BIN_PASSAGE(6, 0x4900000, 0x2400000, -0x4000, 0x3000, (void)0);
}

/* header slot 5: the doors' facings (object +8) kept */
ORIG(0x0605E7EC) void bin_doors_keep(void)
{
    s32 k;

    for (k = 0; k < 4; k++)
        BIN_FACINGS[k] = MEM16(sc_obj_get(BIN_OBJS[k]) + 8);
}

/* the doors' facings back, each solid again (+92 = 3) and its flag cleared */
ORIG(0x0605E82C) void bin_doors_back(void)
{
    s32 k;

    for (k = 0; k < 4; k++) {
        MEM16(sc_obj_get(BIN_OBJS[k]) + 8) = BIN_FACINGS[k];
        MEM8(sc_obj_get(BIN_OBJS[k]) + 92) = 3;
        x002_flag_clear(BIN_OBJ_FLAGS[k]);
    }
}

/* the rooms of entry e (4-12) shown, with their actors; the shown cells' bounds (in 0x200 units, rows from the far
 * side) into the visible rectangle, each cell's byte its index * 4 - 64 (-52 hidden) for SGL */
ORIG(0x0605E8D8) void bin_rooms_shown(s32 e)
{
    s8 *cells = BIN_CELLS;
    s16 *r = BIN_RECT;
    s32 k, row, col, z0;

    e = (s8)e;
    for (k = 0; k < 16; k++)
        cells[k] = 0;
    if ((u32)(e - 4) <= 8) {
        if (e == 4)
            cells[9] = 1;
        else if (e == 5)
            cells[12] = 1;
        else if (e == 6) {
            cells[10] = 1;
            cells[11] = 1;
        } else if (e == 7)
            cells[13] = 1;
        else if (e == 8) {
            cells[14] = 1;
            cells[15] = 1;
        } else if (e == 9) {
            cells[6] = 1;
            cells[7] = 1;
        } else if (e == 10)
            cells[4] = 1;
        else if (e == 11)
            cells[5] = 1;
        else
            cells[8] = 1;
        bin_room_actors(e);
    }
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
    bin_screen_cells(cells);
}

/* actors first..last of the inn shown (+92 = 1) */
#define BIN_SHOW(first, last) do { for (k = first; k <= last; k = (s16)(k + 1)) \
        MEM8(x022_actor_get(BIN_ACTORS[k]) + 92) = 1; } while (0)

/* every actor of the inn hidden, then entry e's shown: 4, 5, 7 one each (26, 27, 28), 6 actors 11-18 and actor 18
 * placed (away once flag 0xC3C is 1), 8 actors 19-25, 9 actors 6-10, 10-12 two each (0-1, 2-3, 4-5) */
ORIG(0x0605EAA0) void bin_room_actors(s32 e)
{
    s32 k;

    e = (s8)e;
    x002_cutscene_begin();
    for (k = 0; k <= 28; k = (s16)(k + 1))
        MEM8(x022_actor_get(BIN_ACTORS[k]) + 92) = 0;
    if (e == 4)
        BIN_SHOW(26, 26);
    else if (e == 5)
        BIN_SHOW(27, 27);
    else if (e == 6) {
        BIN_SHOW(11, 18);
        if (x002_flag_test(0xC3C) == 1)
            x022_actor_set_pos(BIN_ACTORS[18], BIN_OFF, BIN_OFF);
        else
            x022_actor_set_pos(BIN_ACTORS[18], 0x6800000, 0x3D00000);
    } else if (e == 7)
        BIN_SHOW(28, 28);
    else if (e == 8)
        BIN_SHOW(19, 25);
    else if (e == 9)
        BIN_SHOW(6, 10);
    else if (e == 10)
        BIN_SHOW(0, 1);
    else if (e == 11)
        BIN_SHOW(2, 3);
    else if (e == 12)
        BIN_SHOW(4, 5);
    x002_cutscene_end();
}

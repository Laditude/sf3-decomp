/* X1BEER.BIN: the beer town (its start and the cutscene wrapper are lib_scn01.c's, shared with X1AHIRU2 and X1BUBBLE):
 * the town's doors out (each a scene object's door opening, the leader walking through, way out 2-12), actor 62's
 * question, the arrival (actors 75, 31 and 76 meet the force: flag 0xC3A), actors 73 and 74's talk (flag 0xC3B) and
 * the rooms hidden by the leader's place (a task). */
#include "scene.h"

#define beer_ask_yes_no     CALLF(0x0607045C, s32, (s32, s32))     /* X022 93: 0 yes */
#define beer_actor_emote    CALLF(0x06070474, s32, (s32, s32))     /* X022 95: a balloon over an actor */
#define beer_unit_obj       CALLF(0x0605450C, u8 *, (s32))         /* X008: a unit's map object (0 none) */
#define beer_screen_cells   CALLF(FN1ST(0x0600CE84), void, (s8 *))        /* SGL: the cells' bytes for the screen */
#define BEER_SAY_ID         MEM32(0x06023B04)       /* the message X022 19 says next */
#define BEER_FADE_LAYERS    MEM32(0x06023AF0)
#define BEER_FADE_FRAMES    MEM32(0x06023AF4)
#define BEER_CAM_BLOCK      (*(u16 **)0x0603CA80)   /* X005 32: the camera block (+0 pitch, +2 yaw, +20) */
#define BEER_CAM_ANGLES     (*(u16 **)0x0603CA20)   /* X005 24: the camera's angles */
#define BEER_EXIT_STATE     (*(u8 **)0x0602A06C)    /* X002 data: +4 the way out */
#define BEER_MAP_HEADER     MEM32(0x06063818)       /* the map's header (MPD) */
#define BEER_PF             0x80                    /* portrait flags */
#define BEER_DOOR_OPEN      0x06063474              /* object script: a door opening */
#define BEER_SPRITES        0x060625C0
#define BEER_ACTORS         0x06062560
#define BEER_CELLS          ((s8 *)0x06063770)      /* 4 x 4 cells for SGL */
#define BEER_OFF            0x10000000              /* far away: an actor put out of sight */

void beer_camera_in(void);
void beer_arrival(void);

/* actor 62 asks; no: 0x97F, yes: the next line */
ORIG(0x0605E06C) s32 beer_talk62(void)
{
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actors_face_each_other(62, 7);
    BEER_SAY_ID = 0x97D;
    x022_say(62, BEER_PF);
    if (beer_ask_yes_no(7, 0))
        BEER_SAY_ID = 0x97F;
    x022_say(62, BEER_PF);
    return x002_cutscene_end();
}

/* a door out: the next scene prefetched (way n), the camera at yaw, door object obj opens, the leader walks (sound
 * 0x20C) to (x, z), way out n */
#define BEER_EXIT(n, yaw, obj, x, z) do { \
        x002_flag_set(0x138); \
        x002_cutscene_begin(); \
        x002_prefetch_exit(n); \
        BEER_CAM_BLOCK[1] = yaw; \
        sc_obj_script(obj, BEER_DOOR_OPEN); \
        sc_obj_wait_script(obj); \
        x022_wait(10); \
        x022_actor_set_speed(7, 0x20000, 0x10000); \
        s1st_sound_cmd(0x20C); \
        x022_actor_set_anim(7, 2); \
        x022_actor_walk_to(7, x, z); \
        x022_wait(10); \
        MEM32(BEER_EXIT_STATE + 4) = n; \
        return x002_cutscene_end(); } while (0)

/* the doors out 2-12 */
ORIG(0x0605E0F4) s32 beer_exit2(void)
{
    BEER_EXIT(2, 0xD000, 0x240, 0x3300000, 0x3700000);
}

ORIG(0x0605E1B8) s32 beer_exit3(void)
{
    BEER_EXIT(3, 0x4000, 0x23F, 0x2300000, 0x3900000);
}

ORIG(0x0605E27C) s32 beer_exit4(void)
{
    BEER_EXIT(4, 0x8000, 0x241, 0x900000, 0x2700000);
}

ORIG(0x0605E340) s32 beer_exit5(void)
{
    BEER_EXIT(5, 0x8000, 0x242, 0x1700000, 0x2500000);
}

ORIG(0x0605E404) s32 beer_exit6(void)
{
    BEER_EXIT(6, 0xF000, 0x23E, 0x1500000, 0x4D00000);
}

ORIG(0x0605E4C8) s32 beer_exit7(void)
{
    BEER_EXIT(7, 0x7000, 0x243, 0x3500000, 0x2B00000);
}

ORIG(0x0605E58C) s32 beer_exit8(void)
{
    BEER_EXIT(8, 0, 0x239, 0x1300000, 0x6F00000);
}

ORIG(0x0605E650) s32 beer_exit9(void)
{
    BEER_EXIT(9, 0x3000, 0x23D, 0x3700000, 0x4900000);
}

ORIG(0x0605E714) s32 beer_exit10(void)
{
    BEER_EXIT(10, 0, 0x23C, 0x2900000, 0x4F00000);
}

ORIG(0x0605E7D8) s32 beer_exit11(void)
{
    BEER_EXIT(11, 0x1000, 0x23B, 0x3700000, 0x5D00000);
}

ORIG(0x0605E89C) s32 beer_exit12(void)
{
    BEER_EXIT(12, 0xD000, 0x23A, 0x2B00000, 0x5F00000);
}

/* sign 0x97B (said by 0x8D9), and the leader walks back to (0x130, 0x3D0) */
ORIG(0x0605E960) s32 beer_sign(void)
{
    x002_flag_set(0x137);
    x002_cutscene_begin();
    BEER_SAY_ID = 0x97B;
    x022_say(0x8D9, BEER_PF);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x1300000, 0x3D00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    return x002_cutscene_end();
}

/* header slot 5: actors 73 and 74 walking (once flag 0xC3B), else away; the arrival until flag 0xC3A (flag 0x12F
 * cleared, actor 62 at (0x170, 0x370)) */
ORIG(0x0605E9E0) s32 beer_slot5(void)
{
    x002_cutscene_begin();
    if (x002_flag_test(0xC3B)) {
        x022_actor_set_anim(73, 2);
        x022_actor_set_anim(74, 2);
    } else {
        x022_actor_set_pos(73, BEER_OFF, BEER_OFF);
        x022_actor_set_pos(74, BEER_OFF, BEER_OFF);
    }
    if (!x002_flag_test(0xC3A)) {
        x002_flag_clear(0x12F);
        x022_actor_set_pos(62, 0x1700000, 0x3700000);
        beer_arrival();
    }
    x002_cutscene_end();
    return 0;
}

/* the arrival: the map header's +16 at 128 for it (72 after); the leader and actor 76 walk in, actors 75 and 31 meet
 * them and talk (messages from 0x966; the camera turns around them), 76 walks off, 75 and 31 walk to the leader and
 * are put away; flag 0xC3A */
ORIG(0x0605EA80) void beer_arrival(void)
{
    s32 z;

    MEM16(BEER_MAP_HEADER + 16) = 128;
    x022_load_char_sprites(BEER_SPRITES, 0x27902C);
    s1st_load_wait();
    x022_actors_add(BEER_ACTORS);
    x022_actor_set_pos(7, 0xB00000, 0x3E00000);
    x022_actor_set_pos(76, 0xB00000, 0x3C00000);
    x022_actor_set_pos(75, 0x1500000, 0x3E00000);
    x022_actor_set_pos(31, 0x1500000, 0x3E00000);
    x022_actor_turn_to(7, 0x4000);
    x022_actor_turn_to(76, 0x4000);
    MEM8(x022_actor_get(75) + 92) = 0;
    MEM8(x022_actor_get(31) + 92) = 0;
    beer_camera_in();
    x022_actor_set_speed(76, 0x30000, 0x10000);
    x022_actor_set_speed(7, 0x30000, 0x10000);
    x022_actor_set_anim(76, 2);
    x022_actor_walk_to(76, 0x1700000, 0x3A00000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x1500000, 0x3E00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(76, 1);
    x022_actor_turn_to(7, 0x5000);
    x022_actor_turn_to(76, 0x4000);
    MEM8(x022_actor_get(75) + 92) = 1;
    MEM8(x022_actor_get(31) + 92) = 1;
    x022_actor_walk_to(75, 0x1400000, 0x3C00000);
    x022_actor_walk_to(31, 0x1700000, 0x3E00000);
    x022_actor_wait_move(31);
    x022_actor_turn_to(75, 0x4000);
    x022_actor_turn_to(31, -0x8000);
    x022_wait(10);
    BEER_SAY_ID = 0x966;
    x022_actor_turn_to(76, 0);
    x022_wait(10);
    x022_actor_turn_to(76, -0x8000);
    x022_wait(10);
    x022_actor_turn_to(76, 0x4000);
    x022_wait(20);
    x022_actor_turn_toward(76, 7);
    x022_wait(20);
    x022_say(76, BEER_PF);
    x022_wait(20);
    x022_actor_boing(75, 2);
    x022_wait(20);
    x022_say(75, BEER_PF);
    x022_wait(20);
    x022_actor_turn_to(75, 0x4000);
    x022_wait(10);
    x022_actor_turn_to(75, 0x7000);
    x022_wait(10);
    x022_actor_turn_to(75, 0x4000);
    x022_wait(10);
    x022_actor_boing(75, 1);
    x022_wait(10);
    x022_camera_rotate(0xA0000, -0xD20000, 200, 0);
    x022_wait(200);
    x022_say(75, BEER_PF);
    x022_camera_rotate(-0xA0000, -0x8C0000, 140, 0);
    x022_wait(140);
    x022_actor_turn_to(31, 0);
    x022_wait(10);
    x022_actor_turn_to(31, 0x4000);
    x022_wait(10);
    x022_actor_turn_toward(31, 7);
    x022_wait(20);
    x022_say(31, BEER_PF);
    x022_wait(10);
    x022_actor_turn_toward(7, 31);
    x022_actor_turn_toward(76, 31);
    x022_actor_turn_toward(75, 31);
    x022_wait(10);
    x022_actor_set_anim(31, 4);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_say(31, BEER_PF);
    x022_actor_boing(75, 2);
    x022_wait(10);
    x022_say(75, BEER_PF);
    x022_wait(10);
    x022_actor_turn_to(75, 0);
    x022_wait(10);
    x022_actor_turn_to(75, 0x4000);
    x022_wait(10);
    x022_actor_turn_to(75, 0x1000);
    x022_wait(10);
    x022_camera_set_speed(0xA0000, 0x50000);
    x022_camera_move(0x3100000, -1, 0x5500000, 1);
    x022_camera_rotate(0, 0x5A0000, 64, 0);
    x022_camera_wait();
    x022_wait(30);
    x022_say(75, BEER_PF);
    x022_wait(10);
    x022_camera_follow(7, 1);
    x022_camera_rotate(0, -0x5A0000, 64, 0);
    x022_camera_wait();
    x022_wait(50);
    x022_actor_boing(76, 2);
    x022_wait(10);
    x022_say(76, BEER_PF);
    x022_wait(20);
    x022_actor_turn_toward(31, 76);
    x022_actor_turn_toward(7, 76);
    x022_wait(10);
    x022_actor_boing(76, 1);
    x022_wait(10);
    x022_say(76, BEER_PF);
    x022_wait(20);
    x022_actor_turn_toward(7, 31);
    x022_actor_turn_toward(31, 7);
    x022_wait(10);
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_say(31, BEER_PF);
    x022_wait(10);
    x022_actor_turn_toward(7, 75);
    x022_actor_turn_toward(75, 7);
    x022_wait(10);
    x022_actor_turn_toward(7, 31);
    x022_actor_turn_toward(75, 31);
    x022_wait(10);
    x022_actor_set_anim(31, 4);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_say(31, BEER_PF);
    x022_wait(10);
    x022_actor_boing(75, 1);
    x022_wait(10);
    x022_say(75, BEER_PF);
    x022_wait(10);
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_say(31, BEER_PF);
    x022_wait(10);
    x022_actor_boing(75, 1);
    x022_wait(10);
    x022_say(75, BEER_PF);
    x022_wait(20);
    x022_actor_boing(76, 2);
    x022_wait(20);
    beer_actor_emote(76, 8);
    x022_wait(20);
    x022_actor_turn_toward(31, 75);
    x022_wait(10);
    x022_actor_set_anim(31, 4);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_say(31, BEER_PF);
    x022_wait(10);
    s1st_sound_cmd(0x22E);
    x022_actor_hop(75, 1);
    x022_wait(10);
    x022_actor_boing(75, 2);
    x022_wait(10);
    x022_say(75, BEER_PF);
    x022_wait(10);
    x022_actor_turn_toward(7, 31);
    x022_actor_turn_toward(31, 7);
    x022_wait(10);
    x022_actor_turn_toward(7, 75);
    x022_actor_turn_toward(31, 75);
    x022_wait(10);
    x022_actor_set_anim(31, 4);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_say(31, BEER_PF);
    x022_wait(10);
    x022_actor_boing(75, 2);
    x022_wait(10);
    x022_actor_turn_toward(75, 76);
    x022_wait(10);
    x022_say(75, BEER_PF);
    x022_wait(10);
    x022_actor_boing(76, 2);
    x022_wait(10);
    x022_actor_turn_toward(76, 75);
    x022_wait(10);
    x022_say(76, BEER_PF);
    x022_wait(20);
    x022_actor_boing(75, 2);
    x022_wait(10);
    x022_actor_turn_toward(75, 31);
    x022_wait(10);
    x022_actor_turn_toward(7, 31);
    x022_actor_turn_toward(31, 7);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_say(76, BEER_PF);
    x022_actor_boing(76, 1);
    x022_wait(10);
    x022_actor_set_anim(76, 2);
    x022_actor_walk_to(76, 0x3300000, 0x2F00000);
    x022_wait(30);
    x022_actor_turn_toward(75, 7);
    x022_wait(10);
    x022_say(75, BEER_PF);
    x022_wait(10);
    x022_actor_turn_toward(7, 75);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_turn_toward(31, 7);
    x022_wait(10);
    x022_actor_set_anim(75, 2);
    z = MEMS16(x022_actor_get(7) + 20) << 16;
    x022_actor_walk_to(75, MEMS16(x022_actor_get(7) + 12) << 16, z);
    x022_actor_set_anim(31, 2);
    z = MEMS16(x022_actor_get(7) + 20) << 16;
    x022_actor_walk_to(31, MEMS16(x022_actor_get(7) + 12) << 16, z);
    x022_actor_wait_move(31);
    x022_actor_set_anim(31, 1);
    x022_actor_set_pos(31, 0x10000000, 0x10000000);
    x022_actor_set_pos(75, 0x10000000, 0x10000000);
    x022_actor_set_pos(76, 0x10000000, 0x10000000);
    MEM16(BEER_MAP_HEADER + 16) = 72;
    x002_flag_set(0xC3A);
}

/* the camera's first view (yaw 0x4000, faded in), then it moves (speed 0x40000) to (0x150, 0x3E0) turning to 0xD800 */
ORIG(0x0605F17C) void beer_camera_in(void)
{
    u16 *cam;

    MEM8(x022_camera_obj() + 93) = 0;
    x022_camera_move(0x3B60000, -0x400000, 0x6230000, 0);
    cam = BEER_CAM_BLOCK;
    cam[1] = 0x4000;
    BEER_CAM_ANGLES[0] = cam[0];
    BEER_CAM_ANGLES[1] = BEER_CAM_BLOCK[1];
    s1st_fade_in(BEER_FADE_LAYERS, BEER_FADE_FRAMES);
    s1st_fade_wait();
    x022_camera_set_speed(0x40000, 0x20000);
    MEM8(x022_camera_obj() + 93) = 0;
    BEER_CAM_BLOCK[10] = 0x7D2;
    x022_camera_move(0x1500000, 0, 0x3E00000, 1);
    BEER_CAM_BLOCK[1] = 0xD800;
    x022_camera_wait();
}

/* actors 73 and 74 talk with the leader (messages from 0x98A, two questions: 0x98E/0x98F, 0x994/0x995) and walk to
 * their places; flag 0xC3B (the scene's cutscene, between cutscene begin and end) */
ORIG(0x0605F280) void beer_talk73(void)
{
    MEM8(x022_camera_obj() + 93) = 0;
    x022_actor_set_anim(7, 1);
    x022_camera_yaw_to(0, 40);
    x022_wait(40);
    x022_actor_boing(7, 2);
    x022_wait(10);
    x022_actor_turn_to(7, 0x4000);
    x022_wait(10);
    x022_actor_set_speed(73, 0x60000, 0x30000);
    x022_actor_set_speed(74, 0x60000, 0x30000);
    x022_actor_set_pos(73, 0x2500000, 0x4700000);
    x022_actor_set_pos(74, 0x2300000, 0x4500000);
    x022_actor_set_anim(73, 2);
    x022_actor_walk_to(73, 0x1900000, 0x4900000);
    x022_actor_wait_move(73);
    x022_actor_set_anim(73, 1);
    x022_actor_turn_to(7, 0x7000);
    x022_actor_turn_toward(73, 7);
    x022_wait(10);
    BEER_SAY_ID = 0x98A;
    x022_actor_boing(73, 2);
    x022_wait(10);
    x022_say(73, BEER_PF);
    x022_wait(10);
    x022_actor_turn_to(73, 0x4000);
    x022_wait(10);
    x022_say(73, BEER_PF);
    x022_wait(10);
    x022_actor_set_anim(74, 2);
    x022_actor_walk_to(74, 0x1700000, 0x4700000);
    x022_actor_wait_move(74);
    x022_actor_set_anim(74, 1);
    x022_actor_turn_toward(73, 74);
    x022_actor_boing(74, 2);
    x022_wait(10);
    x022_actor_turn_toward(74, 73);
    x022_wait(10);
    x022_say(74, BEER_PF);
    x022_wait(10);
    x022_actor_boing(73, 2);
    x022_wait(10);
    x022_actor_turn_toward(73, 7);
    x022_wait(10);
    x022_say(73, BEER_PF);
    BEER_SAY_ID = beer_ask_yes_no(7, 0) ? 0x98F : 0x98E;
    x022_say(73, BEER_PF);
    x022_wait(10);
    BEER_SAY_ID = 0x990;
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_turn_toward(74, 7);
    x022_wait(10);
    x022_actor_boing(74, 2);
    x022_wait(10);
    x022_say(74, BEER_PF);
    x022_wait(10);
    x022_actor_boing(74, 2);
    x022_wait(10);
    x022_actor_turn_toward(74, 73);
    x022_wait(10);
    x022_say(74, BEER_PF);
    x022_wait(10);
    x022_actor_boing(73, 2);
    x022_wait(10);
    x022_actor_turn_toward(73, 74);
    x022_wait(10);
    x022_say(73, BEER_PF);
    x022_wait(10);
    x022_actor_turn_toward(74, 7);
    x022_wait(10);
    x022_say(74, BEER_PF);
    BEER_SAY_ID = beer_ask_yes_no(7, 0) ? 0x995 : 0x994;
    x022_actor_boing(74, 1);
    x022_wait(10);
    x022_say(74, BEER_PF);
    x022_wait(10);
    BEER_SAY_ID = 0x996;
    x022_actor_turn_toward(73, 7);
    x022_wait(10);
    x022_actor_turn_toward(73, 74);
    x022_wait(10);
    x022_say(73, BEER_PF);
    x022_wait(10);
    x022_actor_turn_toward(74, 73);
    x022_wait(10);
    x022_actor_boing(74, 2);
    x022_wait(10);
    x022_actor_turn_toward(74, 7);
    x022_wait(10);
    x022_say(74, BEER_PF);
    x022_wait(10);
    x022_actor_turn_toward(73, 7);
    x022_wait(10);
    x022_actor_boing(73, 1);
    x022_actor_boing(74, 1);
    x022_wait(10);
    x022_actor_set_anim(73, 2);
    x022_actor_walk_to(73, 0x1F00000, 0x3D00000);
    x022_actor_set_anim(74, 2);
    x022_actor_walk_to(74, 0x1900000, 0x3D00000);
    x022_actor_wait_move(74);
    x022_actor_set_anim(74, 1);
    x022_actor_set_pos(73, 0x1D00000, 0x3100000);
    x022_actor_set_pos(74, 0x1F00000, 0x3100000);
    x022_actor_turn_to(73, 0x4000);
    x022_actor_turn_to(74, -0x4000);
    x022_actor_set_anim(73, 2);
    x022_actor_set_anim(74, 2);
    x002_flag_set(0xC3B);
}

/* a task: the rooms' cells (index * 4 - 64), the far ones hidden (-52) while the leader is beyond z 0x640 and the
 * camera looks away from them */
ORIG(0x0605F730) void beer_rooms_task(void)
{
    u8 *o = beer_unit_obj(7);
    s32 k;

    if (!o)
        return;
    for (k = 0; k < 16; k++)
        BEER_CELLS[k] = k * 4 - 64;
    if (MEMS32(o + 20) > 0x6400000 && (u16)(BEER_CAM_ANGLES[1] + 0xC000) > 0x8000) {
        BEER_CELLS[8] = -52;
        BEER_CELLS[9] = -52;
        BEER_CELLS[10] = -52;
        BEER_CELLS[11] = -52;
        BEER_CELLS[13] = -52;
    }
    beer_screen_cells(BEER_CELLS);
}

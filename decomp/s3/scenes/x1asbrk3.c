/* X1ASBRK3.BIN: a district of Aspia (the scene's start and water are lib_town3.c's and lib_scn01.c's): its doors out,
 * actors 75 and 76, a sign; on entry 2 (flags 0xC4B on, 0xC4C off, none of flags 0x423-0x427) the meeting with actors
 * 79 and 80 (an item, 121, for the force); later actor 52's scene (flags 0x46D and 0x8F3): actors 14 and 38 come,
 * 52 talks and asks to join (flag 0xC4F), with a humming sound task. */
#include "scene.h"

#define brk3_ask_yes_no     CALLF(0x0607045C, s32, (s32, s32))     /* X022 93: 0 yes */
#define brk3_actor_emote    CALLF(0x06070474, s32, (s32, s32))     /* X022 95: a balloon over an actor */
#define BRK3_GS             ((u8 *)MEM32(0x0602A054))   /* the game state: +18 the entry */
#define BRK3_SAY_ID         MEM32(0x06023B04)       /* the message X022 19 says next */
#define BRK3_FADE_LAYERS    MEM32(0x06023AF0)
#define BRK3_FADE_FRAMES    MEM32(0x06023AF4)
#define BRK3_CAM_BLOCK      (*(u16 **)0x0603CA80)   /* X005 32: the camera block (+0 pitch, +2 yaw, +4 distance) */
#define BRK3_CAM_ANGLES     (*(u16 **)0x0603CA20)   /* X005 24: the camera's angles */
#define BRK3_EXIT_STATE     (*(u8 **)0x0602A06C)    /* X002 data: +4 the way out */
#define BRK3_PF             0x80                    /* portrait flags */
#define BRK3_DOOR_OPEN      0x06063AEC              /* object scripts: a door opening */
#define BRK3_DOOR_OPEN2     0x06063A8C
#define BRK3_SPRITES        0x06062C28
#define BRK3_ACTORS_A       0x06062A60              /* the meeting's actors */
#define BRK3_ACTORS_B       0x06062AC0              /* the same with actors 81, 82 */
#define BRK3_ACTORS_52      0x06062B98              /* actor 52's scene's actors */
#define BRK3_HUM_TICK       MEMS16(0x06062D98)
#define BRK3_OFF            0x10000000              /* far away: an actor put out of sight */

void brk3_meeting(void);
void brk3_actor52_scene(void);
void brk3_join_ask(void);
void brk3_hum_task(void);
void brk3_ask_again(void);
void brk3_talk52_first(void);

/* a door out: the next scene prefetched (way n), the camera at yaw, the door object opens, the leader walks (sound
 * 0x20C) to (x, z), way out n */
#define BRK3_EXIT_BEGIN(n, yaw) do { \
        x002_flag_set(0x138); \
        x002_cutscene_begin(); \
        x002_prefetch_exit(n); \
        BRK3_CAM_BLOCK[1] = yaw; } while (0)
#define BRK3_EXIT_END(n, x, z) do { \
        x022_wait(10); \
        x022_actor_set_speed(7, 0x20000, 0x10000); \
        s1st_sound_cmd(0x20C); \
        x022_actor_set_anim(7, 2); \
        x022_actor_walk_to(7, x, z); \
        x022_wait(10); \
        MEM32(BRK3_EXIT_STATE + 4) = n; \
        return x002_cutscene_end(); } while (0)

/* way out 4: a double door (objects 0x19A, 0x166) */
ORIG(0x0605E06C) s32 brk3_exit4(void)
{
    BRK3_EXIT_BEGIN(4, 0xC000);
    sc_obj_script(0x19A, BRK3_DOOR_OPEN);
    sc_obj_script(0x166, BRK3_DOOR_OPEN2);
    sc_obj_wait_script(0x19A);
    BRK3_EXIT_END(4, 0x2900000, 0x4800000);
}

/* ways out 5 (door 0x241) and 6 (door 0x249) */
ORIG(0x0605E144) s32 brk3_exit5(void)
{
    BRK3_EXIT_BEGIN(5, 0x4000);
    sc_obj_script(0x241, BRK3_DOOR_OPEN);
    sc_obj_wait_script(0x241);
    BRK3_EXIT_END(5, 0x4300000, 0x2D00000);
}

ORIG(0x0605E208) s32 brk3_exit6(void)
{
    BRK3_EXIT_BEGIN(6, 0xB000);
    sc_obj_script(0x249, BRK3_DOOR_OPEN);
    sc_obj_wait_script(0x249);
    BRK3_EXIT_END(6, 0x51F0000, 0x2650000);
}

/* actor 75 hops and says 0x98C; actor 76 hops and (actor 75) says 0x98D */
ORIG(0x0605E2CC) s32 brk3_talk75(void)
{
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actors_face_each_other(7, 75);
    x022_wait(5);
    x022_actor_boing(75, 1);
    x022_wait(5);
    BRK3_SAY_ID = 0x98C;
    x022_say(75, BRK3_PF);
    return x002_cutscene_end();
}

ORIG(0x0605E344) s32 brk3_talk76(void)
{
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actors_face_each_other(7, 76);
    x022_wait(5);
    x022_actor_boing(76, 1);
    x022_wait(5);
    BRK3_SAY_ID = 0x98D;
    x022_say(75, BRK3_PF);
    return x002_cutscene_end();
}

/* sign 0x96E (said by 0x8D9), and the leader walks back to (0x670, 0x400) */
ORIG(0x0605E3BC) s32 brk3_sign(void)
{
    x002_flag_set(0x137);
    x002_cutscene_begin();
    BRK3_SAY_ID = 0x96E;
    x022_say(0x8D9, BRK3_PF);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x6700000, 0x4000000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    return x002_cutscene_end();
}

s32 brk3_any_flag_423(void);

/* header slot 5: the meeting (entry 2, flag 0xC4B on, 0xC4C off, none of flags 0x423-0x427; then flag 0xC4C), else
 * actor 52's people (flags 0x46D and 0x8F3 on, 0xC4F off; 79 and 80 walking when 14 and 38 are promoted) */
ORIG(0x0605E43C) s32 brk3_slot5(void)
{
    x002_cutscene_begin();
    if (x002_flag_test(0xC4B) == 1 && !x002_flag_test(0xC4C) && MEMS16(BRK3_GS + 18) == 2
        && !brk3_any_flag_423()) {
        x002_flag_clear(0x12F);
        brk3_meeting();
        x002_flag_set(0xC4C);
    } else if (!x002_flag_test(0xC4F) && x002_flag_test(0x46D) == 1 && x002_flag_test(0x8F3) == 1) {
        x002_flag_clear(0x12F);
        x022_actors_add(BRK3_ACTORS_52);
        if (x002_promotion_tier(14))
            x022_actor_set_anim(79, 2);
        if (x002_promotion_tier(38))
            x022_actor_set_anim(80, 2);
    }
    x002_cutscene_end();
    return 0;
}

/* 1 when one of flags 0x423-0x427 is set */
ORIG(0x0605E530) s32 brk3_any_flag_423(void)
{
    s32 f;

    for (f = 0x423; f <= 0x427; f = (s16)(f + 1))
        if (x002_flag_test(f) == 1)
            return 1;
    return 0;
}

/* the meeting: the force's leader walks to actors 79 and 80 (31 and 80 come along); they talk (messages from 0x96F),
 * item 121 handed over (to the depot when nobody can carry it: 0x97C), then 31 and 80 walk to the leader and all three
 * are put away */
ORIG(0x0605E56C) void brk3_meeting(void)
{
    u8 *a, *l;

    if (x002_flag_test(0x46D) == 1 && x002_flag_test(0x8F3) == 1 && !x002_flag_test(0xC4F)) {
        x022_load_char_sprites(BRK3_SPRITES, 0x2850A0);
        s1st_load_wait();
        x022_actors_add(BRK3_ACTORS_B);
        if (x002_promotion_tier(14))
            x022_actor_set_anim(81, 2);
        if (x002_promotion_tier(38))
            x022_actor_set_anim(82, 2);
    } else {
        x022_load_char_sprites(BRK3_SPRITES, 0x2850A0);
        s1st_load_wait();
        x022_actors_add(BRK3_ACTORS_A);
    }
    x022_actor_set_pos(31, 0x10000000, 0x10000000);
    x022_actor_set_pos(80, 0x10000000, 0x10000000);
    x022_actor_set_pos(79, 0x4900000, 0x4300000);
    MEM8(x022_camera_obj() + 93) = 0;
    a = (u8 *)x022_actor_get(7);
    x022_camera_move((MEMS16(a + 12) << 16), 0, (MEMS16(a + 20) << 16), 0);
    BRK3_CAM_BLOCK[1] = 0;
    BRK3_CAM_ANGLES[0] = BRK3_CAM_BLOCK[0];
    BRK3_CAM_ANGLES[1] = BRK3_CAM_BLOCK[1];
    s1st_fade_in(BRK3_FADE_LAYERS, BRK3_FADE_FRAMES);
    s1st_fade_wait();
    BRK3_SAY_ID = 0x96F;
    x022_actor_set_speed(7, 0x20000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x3C00000, 0x4D00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_say(-1, BRK3_PF);
    x022_wait(10);
    x022_actor_boing(7, 3);
    x022_wait(10);
    x022_actor_turn_to(7, 0x5000);
    x022_wait(10);
    a = (u8 *)x022_actor_get(7);
    x022_actor_set_pos(31, (MEMS16(a + 12) << 16), (MEMS16(a + 20) << 16));
    x022_actor_set_pos(80, (MEMS16(a + 12) << 16), (MEMS16(a + 20) << 16));
    MEM8(x022_actor_get(31) + 98) &= ~1;
    x022_actor_walk_to(31, 0x3E00000, 0x4F00000);
    MEM8(x022_actor_get(80) + 98) &= ~1;
    x022_actor_set_anim(80, 2);
    x022_actor_walk_to(80, 0x3A00000, 0x4C00000);
    x022_actor_wait_move(80);
    x022_actor_set_anim(80, 1);
    x022_wait(1);
    MEM8(x022_actor_get(80) + 98) |= 1;
    x022_actor_set_anim(31, 1);
    x022_actor_set_anim(80, 1);
    x022_actor_turn_to(31, 0x7000);
    x022_actor_turn_to(80, 0x5000);
    x022_wait(10);
    x022_camera_follow(79, 1);
    x022_camera_rotate(0x60000, -0x140000, 40, 0);
    x022_wait(10);
    x022_actor_set_speed(79, 0x20000, 0x10000);
    x022_actor_set_anim(79, 2);
    x022_actor_walk_to(79, 0x4100000, 0x4A00000);
    x022_actor_wait_move(79);
    x022_actor_set_anim(79, 1);
    x022_actor_turn_to(79, -0x3000);
    x022_wait(10);
    x022_camera_set_speed(0x20000, 0x10000);
    a = (u8 *)x022_actor_get(7);
    x022_camera_move((MEMS16(a + 12) << 16), 0, (MEMS16(a + 20) << 16), 1);
    x022_wait(40);
    x022_actor_boing(79, 2);
    x022_wait(10);
    x022_say(79, BRK3_PF);
    x022_wait(10);
    brk3_actor_emote(7, 7);
    brk3_actor_emote(80, 7);
    x022_wait(30);
    x022_actor_boing(79, 2);
    x022_wait(10);
    x022_say(79, BRK3_PF);
    x022_wait(10);
    x022_actors_face_each_other(7, 80);
    x022_wait(20);
    x022_actor_turn_toward(7, 79);
    x022_actor_turn_toward(80, 79);
    x022_wait(10);
    x022_actor_boing(79, 2);
    x022_wait(10);
    x022_say(79, BRK3_PF);
    x022_wait(10);
    x022_actor_boing(80, 2);
    x022_wait(10);
    x022_say(80, BRK3_PF);
    x022_wait(10);
    x022_actor_boing(7, 2);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_say(7, BRK3_PF);
    x022_wait(10);
    x022_actor_boing(79, 2);
    x022_wait(10);
    x022_say(79, BRK3_PF);
    x022_wait(10);
    x022_actor_boing(80, 2);
    x022_wait(10);
    x022_say(80, BRK3_PF);
    x022_wait(10);
    x022_actor_boing(79, 2);
    x022_wait(10);
    x022_actor_boing(79, 2);
    x022_wait(10);
    x022_say(79, BRK3_PF);
    x022_wait(10);
    x022_actor_set_anim(7, 4);
    x022_actor_boing(80, 2);
    x022_wait(10);
    x022_actor_boing(31, 2);
    x022_wait(10);
    x022_actor_turn_toward(31, 80);
    x022_wait(10);
    x022_say(31, BRK3_PF);
    x022_wait(10);
    x022_actor_turn_toward(80, 31);
    x022_wait(10);
    s1st_sound_cmd(0x276);
    brk3_actor_emote(79, 6);
    x022_wait(30);
    x022_actor_boing(79, 2);
    x022_wait(10);
    x022_say(79, BRK3_PF);
    x022_wait(10);
    x022_actor_turn_toward(80, 79);
    x022_wait(20);
    x022_actors_face_each_other(7, 31);
    x022_wait(10);
    x022_actor_turn_toward(7, 79);
    x022_actor_turn_toward(31, 79);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_boing(31, 2);
    x022_wait(10);
    x022_actor_boing(79, 2);
    x022_wait(10);
    x022_say(79, BRK3_PF);
    x022_wait(10);
    x022_actor_boing(79, 2);
    x022_wait(10);
    x022_say(79, BRK3_PF);
    x022_wait(20);
    if (x022_give_item_force(121, 0) == -1) {
        BRK3_SAY_ID = 0x97C;
        s1st_sound_cmd(0x108);
        x022_say(-1, BRK3_PF);
        x022_wait(10);
        x022_actor_turn_toward(80, 7);
        x022_wait(10);
        x022_actor_boing(80, 2);
        x022_wait(10);
        x022_say(80, BRK3_PF);
        x022_wait(10);
        x022_actor_turn_toward(7, 80);
        x022_wait(10);
        x022_actor_set_anim(7, 3);
        x022_actor_wait_anim(7);
        x022_wait(10);
        x022_actor_turn_toward(80, 79);
        x022_actor_turn_toward(7, 79);
        x022_wait(10);
        x002_depot_add(121);
    }
    x022_wait(10);
    BRK3_SAY_ID = 0x97E;
    x022_camera_rotate(-0x60000, 0x320000, 50, 0);
    x022_wait(20);
    x022_actor_boing(79, 2);
    x022_wait(10);
    x022_actor_set_speed(79, 0x20000, 0x10000);
    x022_actor_set_anim(79, 2);
    x022_actor_walk_to(79, 0x4900000, 0x4300000);
    x022_wait(20);
    x022_actor_boing(7, 2);
    x022_wait(20);
    x022_actor_turn_toward(7, 80);
    x022_wait(10);
    x022_say(7, BRK3_PF);
    x022_wait(10);
    x022_actor_turn_toward(80, 7);
    x022_wait(10);
    x022_actor_boing(80, 2);
    x022_wait(10);
    x022_say(80, BRK3_PF);
    x022_wait(10);
    x022_actor_turn_toward(31, 7);
    x022_wait(10);
    x022_actor_boing(31, 2);
    x022_wait(10);
    x022_say(31, BRK3_PF);
    x022_wait(10);
    x022_actor_turn_toward(80, 31);
    x022_actor_turn_toward(7, 31);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_boing(80, 2);
    x022_wait(10);
    x022_actor_turn_to(7, 0x7000);
    x022_wait(10);
    l = (u8 *)x022_actor_get(7);
    MEM8(x022_actor_get(31) + 98) &= ~1;
    x022_actor_walk_to(31, (MEMS16(l + 12) << 16), (MEMS16(l + 20) << 16));
    MEM8(x022_actor_get(80) + 98) &= ~1;
    x022_actor_set_anim(80, 2);
    x022_actor_walk_to(80, (MEMS16(l + 12) << 16), (MEMS16(l + 20) << 16));
    x022_actor_wait_move(80);
    x022_actor_set_anim(80, 1);
    x022_wait(1);
    MEM8(x022_actor_get(80) + 98) |= 1;
    x022_actor_set_pos(31, 0x10000000, 0x10000000);
    x022_actor_set_pos(80, 0x10000000, 0x10000000);
    x022_actor_set_pos(79, BRK3_OFF, BRK3_OFF);
}

/* a task: sound 0x24D every 100 frames */
ORIG(0x0605ECC8) void brk3_hum_task(void)
{
    s16 t = BRK3_HUM_TICK + 1;

    BRK3_HUM_TICK = t;
    if (t == 100) {
        s1st_sound_cmd(0x24D);
        BRK3_HUM_TICK = 0;
    }
}

/* actor 52's scene, once flags 0x46D and 0x8F3 are set (flag 0xCE8 before, 0xC4D after) */
ORIG(0x0605ECF8) s32 brk3_actor52(void)
{
    s32 r;

    r = x002_flag_test(0x46D);
    if (r != 1)
        return r;
    r = x002_flag_test(0x8F3);
    if (r != 1)
        return r;
    x002_cutscene_begin();
    x002_flag_set(0xCE8);
    brk3_actor52_scene();
    x002_flag_set(0xC4D);
    return x002_cutscene_end();
}

/* actor 52's scene: the leader walks to 52; the music stops (sound 240), 0x99C on, actors 14 and 38 speak (by their
 * promotion: 0x80E or 0x84A, 0x826 or 0x862), the camera turns about 52, who walks, then 14 and 38 arrive; the music
 * back */
ORIG(0x0605ED54) void brk3_actor52_scene(void)
{
    u8 *p;

    s1st_sound_cmd(240);
    x022_actor_set_speed(7, 0x20000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x5400000, 0x5100000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_turn_toward(7, 52);
    x022_wait(10);
    MEM8(x022_camera_obj() + 93) = 0;
    x022_camera_yaw_to(0, 40);
    x022_wait(40);
    s1st_sound_cmd(27);
    BRK3_SAY_ID = 0x99C;
    s1st_sound_cmd(0x24D);
    x022_say(x002_promotion_tier(14) ? 0x84A : 0x80E, BRK3_PF);
    x022_wait(10);
    s1st_sound_cmd(0x24D);
    x022_say(x002_promotion_tier(38) ? 0x862 : 0x826, BRK3_PF);
    x022_wait(20);
    s1st_task_add(brk3_hum_task, 0x100);
    p = (u8 *)x022_actor_get(52);
    x022_camera_set_speed(0x20000, 0x10000);
    x022_camera_move((MEMS16(p + 12) << 16), (MEMS16(p + 16) << 16), (MEMS16(p + 20) << 16), 1);
    x022_camera_rotate(0, -0xC80000, 200, 0);
    MEM32((u8 *)BRK3_CAM_BLOCK + 4) = -0x1680000;
    MEM32((u8 *)BRK3_CAM_BLOCK + 16) = 100;
    x022_wait(200);
    x022_camera_wait();
    x022_actor_set_anim(52, 3);
    x022_actor_wait_anim(52);
    p = (u8 *)x022_actor_get(52);
    x022_actor_boing(52, 3);
    x022_wait(20);
    MEM8(x022_actor_get(52) + 98) &= ~1;
    x022_actor_set_anim(52, 2);
    x022_actor_walk_to(52, (MEMS16(p + 12) << 16), ((MEMS16(p + 20) + 16) << 16));
    x022_actor_wait_move(52);
    x022_actor_set_anim(52, 1);
    x022_wait(1);
    MEM8(x022_actor_get(52) + 98) |= 1;
    x022_actor_boing(52, 2);
    x022_wait(20);
    x022_say(52, BRK3_PF);
    x022_wait(20);
    MEM8(x022_actor_get(52) + 98) &= ~1;
    x022_actor_set_anim(52, 2);
    x022_actor_walk_to(52, (MEMS16(p + 12) << 16), ((MEMS16(p + 20) - 16) << 16));
    x022_actor_wait_move(52);
    x022_actor_set_anim(52, 1);
    x022_wait(1);
    MEM8(x022_actor_get(52) + 98) |= 1;
    x022_actor_set_anim(52, 3);
    x022_actor_wait_anim(52);
    x022_actor_boing(52, 2);
    x022_wait(20);
    x022_camera_follow(38, 0);
    MEM32((u8 *)BRK3_CAM_BLOCK + 4) = -0x1540000;
    MEM32((u8 *)BRK3_CAM_BLOCK + 16) = 1;
    BRK3_CAM_BLOCK[1] = 0x7000;
    BRK3_CAM_ANGLES[0] = BRK3_CAM_BLOCK[0];
    BRK3_CAM_ANGLES[1] = BRK3_CAM_BLOCK[1];
    x022_wait(60);
    x022_actor_set_anim(14, 2);
    x022_actor_set_anim(38, 2);
    x022_wait(40);
    s1st_sound_cmd(0x22E);
    x022_actor_hop(14, 1);
    x022_wait(10);
    s1st_sound_cmd(0x22F);
    x022_actor_hop(38, 2);
    x022_wait(10);
    x022_actor_set_speed(14, 0x20000, 0x10000);
    x022_actor_set_speed(38, 0x20000, 0x10000);
    x022_actor_boing(14, 2);
    x022_wait(10);
    brk3_actor_emote(14, 4);
    brk3_actor_emote(38, 4);
    x022_wait(40);
    MEM8(x022_actor_get(14) + 98) &= ~1;
    x022_actor_walk_to(14, 0x6500000, 0x5FC0000);
    MEM8(x022_actor_get(38) + 98) &= ~1;
    x022_actor_set_anim(38, 2);
    x022_actor_walk_to(38, 0x6500000, 0x060C0000);
    x022_actor_wait_move(38);
    x022_actor_set_anim(38, 1);
    x022_wait(1);
    MEM8(x022_actor_get(38) + 98) |= 1;
    x022_wait(10);
    x022_actor_set_anim(14, 3);
    x022_actor_set_anim(38, 3);
    x022_wait(20);
    x022_actor_set_anim(14, 2);
    x022_actor_set_anim(38, 2);
    x022_actor_walk_to(14, 0x6500000, 0x5F00000);
    MEM8(x022_actor_get(38) + 98) &= ~1;
    x022_actor_set_anim(38, 2);
    x022_actor_walk_to(38, 0x6500000, 0x6100000);
    x022_actor_wait_move(38);
    x022_actor_set_anim(38, 1);
    x022_wait(1);
    MEM8(x022_actor_get(38) + 98) |= 1;
    x022_wait(10);
    x022_say(52, BRK3_PF);
    x022_wait(20);
    x022_camera_set_speed(0x60000, 0x30000);
    x022_camera_follow(7, 1);
    MEM32((u8 *)BRK3_CAM_BLOCK + 4) = -0x2000000;
    MEM32((u8 *)BRK3_CAM_BLOCK + 16) = 100;
    x022_camera_wait();
    x022_wait(60);
    s1st_task_remove(brk3_hum_task);
    x002_play_scene_music();
}

/* actor 52 spoken to: its talk (0x9A0 on, or once flag 0xC4E is set the question again) and the join question */
ORIG(0x0605F21C) s32 brk3_talk52(void)
{
    x002_cutscene_begin();
    s1st_task_add(brk3_hum_task, 0x100);
    x022_actor_set_speed(7, 0x20000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x5400000, 0x5100000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_turn_toward(7, 52);
    x022_wait(10);
    if (x002_flag_test(0xC4E))
        brk3_ask_again();
    else
        brk3_talk52_first();
    s1st_task_remove(brk3_hum_task);
    return x002_cutscene_end();
}

/* actor 52's first talk (0x9A0 on), then the join question; flag 0xC4E */
ORIG(0x0605F2E0) void brk3_talk52_first(void)
{
    BRK3_SAY_ID = 0x9A0;
    MEM8(x022_camera_obj() + 93) = 0;
    x022_camera_yaw_to(0x140000, 40);
    MEM32((u8 *)BRK3_CAM_BLOCK + 4) = -0x1680000;
    MEM32((u8 *)BRK3_CAM_BLOCK + 16) = 40;
    x022_wait(40);
    x022_say(52, BRK3_PF);
    x022_wait(10);
    x022_actor_hop(52, 2);
    x022_wait(20);
    x022_actor_boing(52, 3);
    x022_wait(10);
    x022_actor_turn_toward(52, 7);
    x022_wait(10);
    x022_actor_boing(52, 3);
    x022_wait(10);
    x022_say(52, BRK3_PF);
    x022_wait(10);
    brk3_actor_emote(7, 7);
    x022_wait(30);
    x022_actor_boing(52, 2);
    x022_wait(10);
    x022_say(52, BRK3_PF);
    x022_wait(10);
    x022_actor_boing(52, 2);
    x022_wait(10);
    x022_say(52, BRK3_PF);
    x022_wait(10);
    brk3_actor_emote(7, 7);
    x022_wait(30);
    x022_actor_boing(52, 2);
    x022_wait(10);
    x022_say(52, BRK3_PF);
    x022_wait(10);
    x022_actor_boing(7, 3);
    x022_wait(10);
    x022_actor_turn_to(52, 0x3000);
    x022_wait(10);
    x022_actor_boing(52, 2);
    x022_wait(10);
    x022_actor_turn_toward(52, 7);
    x022_wait(10);
    x022_say(52, BRK3_PF);
    x022_wait(10);
    x022_actor_turn_to(7, 0x1000);
    x022_wait(10);
    x022_actor_turn_toward(7, 52);
    x022_wait(10);
    x022_actor_boing(52, 2);
    x022_wait(10);
    x022_say_keep(52, BRK3_PF);
    brk3_join_ask();
    x002_flag_set(0xC4E);
}

/* actor 52 asks again (0x9A7), then the join question */
ORIG(0x0605F474) void brk3_ask_again(void)
{
    BRK3_SAY_ID = 0x9A7;
    MEM8(x022_camera_obj() + 93) = 0;
    x022_camera_yaw_to(0x140000, 40);
    MEM32((u8 *)BRK3_CAM_BLOCK + 4) = 0xFE980000;
    MEM32((u8 *)BRK3_CAM_BLOCK + 16) = 40;
    x022_wait(40);
    x022_actor_turn_toward(52, 7);
    x022_wait(10);
    x022_actor_boing(52, 2);
    x022_wait(10);
    x022_say_keep(52, BRK3_PF);
    brk3_join_ask();
}

/* the join question: no, 0x9A8; yes, 52 joins the force (0x9A9, 0x9AA...), walks to the leader and is put away; flag
 * 0xC4F */
ORIG(0x0605F500) void brk3_join_ask(void)
{
    u8 *p;

    if (brk3_ask_yes_no(7, 0)) {
        BRK3_SAY_ID = 0x9A8;
        x022_say(52, BRK3_PF);
        return;
    }
    x022_join_force(52, 1);
    BRK3_SAY_ID = 0x9A9;
    x022_say(52, BRK3_PF);
    x022_wait(10);
    BRK3_SAY_ID = 0x9AA;
    x022_actor_boing(52, 3);
    x022_wait(10);
    brk3_actor_emote(52, 0);
    x022_wait(10);
    x022_say(52, BRK3_PF);
    x022_wait(10);
    x022_actor_turn_to(52, 0x5000);
    x022_wait(10);
    p = (u8 *)x022_actor_get(52);
    MEM8(x022_actor_get(52) + 98) &= ~1;
    x022_actor_set_anim(52, 2);
    x022_actor_walk_to(52, (MEMS16(p + 12) << 16), ((MEMS16(p + 20) + 16) << 16));
    x022_actor_wait_move(52);
    x022_actor_set_anim(52, 1);
    x022_wait(1);
    MEM8(x022_actor_get(52) + 98) |= 1;
    x022_wait(10);
    x022_camera_follow(38, 0);
    MEM32((u8 *)BRK3_CAM_BLOCK + 4) = -0x1540000;
    MEM32((u8 *)BRK3_CAM_BLOCK + 16) = 1;
    BRK3_CAM_BLOCK[1] = 0x7000;
    BRK3_CAM_ANGLES[0] = BRK3_CAM_BLOCK[0];
    BRK3_CAM_ANGLES[1] = BRK3_CAM_BLOCK[1];
    x022_wait(60);
    x022_say(52, BRK3_PF);
    x022_wait(30);
    x022_camera_follow(52, 0);
    MEM32((u8 *)BRK3_CAM_BLOCK + 4) = -0x2000000;
    MEM32((u8 *)BRK3_CAM_BLOCK + 16) = 1;
    x022_wait(20);
    x022_actor_turn_toward(52, 7);
    x022_wait(10);
    x022_actor_boing(52, 2);
    x022_wait(10);
    x022_say(52, BRK3_PF);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    p = (u8 *)x022_actor_get(7);
    MEM8(x022_actor_get(52) + 98) &= ~1;
    x022_actor_set_anim(52, 2);
    x022_actor_walk_to(52, (MEMS16(p + 12) << 16), (MEMS16(p + 20) << 16));
    x022_actor_wait_move(52);
    x022_actor_set_anim(52, 1);
    x022_wait(1);
    MEM8(x022_actor_get(52) + 98) |= 1;
    x022_actor_set_pos(52, 0x10000000, 0x10000000);
    x002_flag_set(0xC4F);
}

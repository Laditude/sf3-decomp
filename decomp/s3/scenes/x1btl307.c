/* X1BTL307.BIN: S3 battle 7's own code (the intro, unit 48's story during the battle and the ending).
 *
 * Characters: 7 Julian, 31 Gracia, 32 Donhort, 48 the guest who may join, 61-64 the scene's actors (63, 64 or 65,
 * 66 the camera rig's eye and target), 0x80 the first monster, 60 the leader's portrait. Flags: 0x280 48 met the
 * monster, 0x281 48 fell, 0x282 48 joined. Calls to 0x06070000 + 12k inside a cutscene bracket are X022's, outside
 * (the AI hook) X012's. */
#include "scene.h"

#define s1st_hooks_clear    CALLF(FN1ST(0x06010708), void, (void))
#define s1st_task_stop      CALLF(FN1ST(0x060150CC), void, (void))
#define s1st_jobs_clear     CALLF(FN1ST(0x06010BA8), void, (void))
#define s1st_dsp_stop       CALLF(FN1ST(0x060150F0), void, (void))
#define x006_stream_reset   CALLF(0x06043DC0, void, (void))         /* X006 16 */
#define x006_blocks_rebuild CALLF(0x06043DB4, void, (void))         /* X006 15 */
#define x007_cutscene_open  CALLF(0x060545CC, s32, (s32))           /* X007 17 */
#define x022_yes_no         CALLF(0x0607045C, s32, (s32, s32))      /* X022 93: 0 = yes */
#define x022_free_sprites   CALLF(0x06070468, void, (void))         /* X022 94 */
#define x022_balloon        CALLF(0x06070474, void, (s32, s32))     /* X022 95 */
#define x012_set_ai_mode    CALLF(0x060701BC, void, (s32, s32))     /* X012 37 */
#define b307_062B04         CALLF(FN(0x06062B04), void, (s32, s32, s32, s32))   /* shared, not yet in C */

#define MSG                 MEM32(0x06023B04)
#define FADE_MASK           MEM32(0x06023AF0)
#define FADE_LEN            MEM32(0x06023AF4)
#define GSP                 ((u8 *)MEM32(0x0602A054))   /* the game state: +0x11F the difficulty */
#define CAM                 ((u16 *)MEM32(0x0603CA80))
#define CAM_ANG             ((u16 *)MEM32(0x0603CA20))
#define LOOKER              MEMS32(0x06064B5C)          /* the unit 48 turns to when it joins */
#define HP(r)               (*(s16 *)((r) + 0x82))
#define POS(o, k)           (*(s32 *)((o) + 12 + 4 * (k)))
#define WHOLE(v)            ((s32)(s16)((v) / 0x10000) << 16)   /* a 16.16 value cut to whole units */
#define CAM_TO(o)           x022_camera_move(WHOLE(POS(o, 0)), WHOLE(POS(o, 1)), WHOLE(POS(o, 2)), 1)

void b307_intro(void);
void b307_ending(void);
void b307_join_talk(void);
void b307_leave_talk(void);
void b307_meets_monster(void);
void b307_falls(void);
void b307_joins(void);

/* stub 4: the intro, once (flag 0xC27) */
ORIG(0x0605E294) s32 b307_start(void)
{
    if (!x002_flag_test(0xC27)) {
        b307_intro();
        x002_flag_set(0xC27);
    }
    return 0;
}

/* stub 6 (after an action): the unit remembered; 48 meets the monster once flag 0x250 is set (flag 0x280) */
ORIG(0x0605E2CC) s32 b307_after_action(s32 unit)
{
    LOOKER = unit;
    if (!x002_flag_test(0x280) && x002_flag_test(0x250) && !x002_flag_test(0x282)) {
        b307_meets_monster();
        x002_flag_set(0x280);
    }
    return 0;
}

/* stub 8: the shared after-turn check, then whether 48 fell */
ORIG(0x0605E328) s32 b307_after_turn(s32 a, s32 b, s32 c, s32 d)
{
    b307_062B04(a, b, c, d);
    b307_falls();
    return 0;
}

/* stub 9 (the battle won): 48 joins (turning to Julian) unless he fell or joined, then the ending */
ORIG(0x0605E344) s32 b307_won(void)
{
    if (!x002_flag_test(0x282) && !x002_flag_test(0x281)) {
        LOOKER = 7;
        b307_joins();
    }
    b307_ending();
    return 0;
}

/* stub 10: 48 leaves the force */
ORIG(0x0605E38C) s32 b307_leave_10(void)
{
    x002_force_set(48, 0);
    return 0;
}

/* stub 11: the same */
ORIG(0x0605E3A0) s32 b307_leave_11(void)
{
    x002_force_set(48, 0);
    return 0;
}

/* stub 14: the leader's line, 0xA19, 0xA1A once 48 fell, 0xA1B once he joined */
ORIG(0x0605E3BC) s32 b307_leader_line(void)
{
    u32 msg = 0xA19;

    x002_cutscene_begin();
    if (x002_flag_test(0x282))
        MSG = msg + 2;
    else if (x002_flag_test(0x281))
        MSG = msg + 1;
    else
        MSG = msg;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* the intro: Julian comes up the path, Gracia, Donhort and 61 follow; 48 runs from 62-64 (the monster's men) and
 * Donhort asks Julian whether to help (yes: 0x9B9) */
ORIG(0x0605E440) void b307_intro(void)
{
    u8 *eye, *target;

    x007_cutscene_open(0);
    x022_load_char_sprites(0x06063158, 0x2D0000);
    s1st_load_wait();
    x022_cutscene_start(0x06063050);
    x022_camera_move(0x4500000, -1, 0x2D00000, 0);
    CAM[1] = 0x9556;
    CAM_ANG[0] = CAM[0];
    CAM_ANG[1] = CAM[1];
    ((u8 *)x022_actor_get(7))[0x5C] = 0;
    ((u8 *)x022_actor_get(32))[0x5C] = 0;
    ((u8 *)x022_actor_get(31))[0x5C] = 0;
    ((u8 *)x022_actor_get(48))[0x5C] = 0;
    ((u8 *)x022_actor_get(61))[0x5C] = 0;
    ((u8 *)x022_actor_get(62))[0x5C] = 0;
    ((u8 *)x022_actor_get(63))[0x5C] = 0;
    ((u8 *)x022_actor_get(64))[0x5C] = 0;
    eye = (u8 *)x022_actor_get(65);
    target = (u8 *)x022_actor_get(66);
    eye[0x5D] = 0;
    target[0x5D] = 0;
    s1st_wait_frames(1);
    x022_camrig_start();
    x022_camrig_bind(eye, target, 0);
    x022_obj_set_pos3(eye, 0x5210000, 0xFE270000, 0x4580000);
    x022_obj_set_pos3(target, 0x4250000, 0xFF1C0000, 0x2C10000);
    s1st_fade_in(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    MSG = 0x9A9;
    x022_actor_run_script(7, 0x06063004);
    ((u8 *)x022_actor_get(7))[0x5C] = 1;
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x3B00000, 0x2900000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x4300000, 0x2D00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_turn_to(7, 0);
    x022_wait(24);
    ((u8 *)x022_actor_get(32))[0x5C] = 1;
    ((u8 *)x022_actor_get(31))[0x5C] = 1;
    ((u8 *)x022_actor_get(61))[0x5C] = 1;
    x022_actor_set_speed(32, 0x60000, 0x30000);
    x022_actor_set_speed(31, 0x60000, 0x30000);
    x022_actor_set_speed(61, 0x60000, 0x30000);
    x022_actor_set_anim(31, 2);
    x022_actor_walk_to(31, 0x4100000, 0x2D00000);
    x022_actor_walk_to(32, 0x4500000, 0x2D00000);
    x022_actor_set_anim(61, 2);
    x022_actor_walk_to(61, 0x4700000, 0x2D00000);
    x022_actor_wait_move(61);
    x022_actor_set_anim(61, 1);
    x022_actor_set_anim(31, 1);
    x022_actor_turn_to(31, 0);
    x022_actor_turn_to(32, 0);
    x022_actor_turn_to(61, 0);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_say(61, 0x80);
    x022_actors_face_each_other(7, 31);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_wait(16);
    x022_actor_turn_toward(32, 61);
    x022_say(32, 0x80);
    x022_actor_turn_toward(61, 32);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_wait(16);
    x022_actor_turn_to(7, 0);
    x022_actor_turn_to(31, 0);
    x022_actor_turn_to(32, 0);
    x022_actor_turn_to(61, 0);
    x022_wait(16);
    x022_obj_move_frames(target, 0x4960000, 0xFF240000, 0x5980000, 0x30);
    x022_wait(30);
    x022_obj_move_frames(eye, 0x3FE0000, 0xFE630000, 0x3770000, 0x18);
    x022_obj_wait_move(eye);
    x022_obj_wait_move(target);
    x022_wait(16);
    ((u8 *)x022_actor_get(48))[0x5C] = 1;
    x022_actor_set_speed(48, 0x80000, 0x40000);
    s1st_sound_cmd(0x22F);
    x022_actor_hop(48, 2);
    x022_actor_walk_to(48, 0x4900000, 0x5900000);
    x022_actor_wait_move(48);
    x022_wait(24);
    x022_actor_turn_to(48, 0);
    x022_wait(24);
    x022_actor_boing(48, 1);
    x022_actor_wait_script(48);
    ((u8 *)x022_actor_get(48))[0x62] &= 0xFE;
    x022_wait(16);
    x022_actor_walk_to(48, 0x4900000, 0x5700000);
    x022_actor_wait_move(48);
    x022_wait(6);
    x022_actor_walk_to(48, 0x4900000, 0x5500000);
    x022_actor_wait_move(48);
    x022_wait(6);
    x022_actor_walk_to(48, 0x4900000, 0x5300000);
    x022_actor_wait_move(48);
    x022_wait(6);
    x022_actor_walk_to(48, 0x4900000, 0x5100000);
    x022_actor_wait_move(48);
    x022_wait(16);
    x022_actor_boing(48, 2);
    x022_actor_wait_script(48);
    ((u8 *)x022_actor_get(48))[0x62] |= 1;
    ((u8 *)x022_actor_get(62))[0x5C] = 1;
    x022_actor_walk_to(62, 0x4900000, 0x5B00000);
    x022_actor_wait_move(62);
    x022_wait(16);
    ((u8 *)x022_actor_get(63))[0x5C] = 1;
    ((u8 *)x022_actor_get(64))[0x5C] = 1;
    x022_actor_walk_to(63, 0x4B00000, 0x5B00000);
    x022_actor_walk_to(64, 0x4700000, 0x5B00000);
    x022_actor_wait_move(64);
    x022_obj_move_frames(eye, 0x3EA0000, 0xFE630000, 0x32E0000, 0x30);
    x022_actor_turn_to(63, -0x8000);
    x022_actor_turn_to(64, -0x8000);
    x022_wait(24);
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_obj_wait_move(eye);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_actor_set_anim(48, 4);
    x022_say(48, 0x80);
    x022_actor_wait_anim_id(48, 4);
    x022_actor_boing(64, 1);
    x022_actor_wait_script(64);
    x022_say(64, 0x80);
    ((u8 *)x022_actor_get(48))[0x62] &= 0xFE;
    x022_actor_set_anim(48, 2);
    x022_actor_walk_to(48, 0x4900000, 0x4F00000);
    x022_actor_wait_move(48);
    x022_actor_set_anim(48, 1);
    x022_wait(1);
    ((u8 *)x022_actor_get(48))[0x62] |= 1;
    x022_say(48, 0x80);
    x022_actors_face_each_other(62, 63);
    x022_wait(30);
    x022_actor_turn_to(62, -0x8000);
    x022_actor_turn_to(63, -0x8000);
    x022_say(62, 0x80);
    ((u8 *)x022_actor_get(48))[0x62] &= 0xFE;
    x022_actor_set_anim(48, 2);
    x022_actor_walk_to(48, 0x4900000, 0x4F00000);
    x022_actor_wait_move(48);
    x022_actor_set_anim(48, 1);
    x022_wait(1);
    ((u8 *)x022_actor_get(48))[0x62] |= 1;
    x022_actor_set_anim(48, 4);
    x022_actor_wait_anim(48);
    x022_say(48, 0x80);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_actor_boing(64, 2);
    x022_actor_wait_script(64);
    s1st_sound_cmd(0x22E);
    x022_actor_hop(64, 2);
    x022_say(64, 0x80);
    x022_actor_boing(48, 1);
    x022_actor_wait_script(48);
    x022_wait(60);
    x022_say(32, 0x80);
    x022_obj_set_pos3(eye, 0x5210000, 0xFE270000, 0x4580000);
    x022_obj_set_pos3(target, 0x4250000, 0xFF1C0000, 0x2C10000);
    x022_actor_boing(31, 1);
    x022_actor_wait_script(31);
    x022_actor_turn_toward(31, 61);
    x022_say(31, 0x80);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_set_anim(61, 4);
    x022_say(61, 0x80);
    x022_actor_wait_anim_id(61, 4);
    x022_actor_boing(32, 2);
    x022_actor_wait_script(32);
    x022_actor_turn_toward(32, 7);
    x022_say_keep(32, 0x80);
    if (x022_yes_no(7, 0))
        MSG = 0x9A9 + 16;
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_say(31, 0x80);
    MSG = 0x9BA;
    x022_actor_turn_toward(7, 31);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_actor_turn_to(61, 0);
    x022_say(61, 0x80);
    x022_actor_turn_to(7, 0);
    x022_actor_turn_to(31, 0);
    x022_actor_turn_to(61, 0);
    x022_actor_turn_to(32, 0);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_wait(30);
    x022_camrig_stop();
    s1st_file_load(0x1CE, 0);
    x002_scene_load_files(1);
    s1st_fade_to_black(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hooks_clear();
    s1st_task_stop();
    s1st_jobs_clear();
    x002_scene_load_files(2);
    if (x002_flag_test(0x131))
        x002_scene_load_files(12);
    s1st_dsp_stop();
    s1st_load_wait();
}

/* the ending: 62 gives up and vanishes; then 48's farewell (b307_join_talk if he is in the force's group 3, else
 * b307_leave_talk) */
ORIG(0x0605ED20) void b307_ending(void)
{
    s32 joined = 0;

    s1st_file_load(0x1D7, 0);
    s1st_fade_to_black(0x73, 30);
    s1st_fade_wait();
    x002_cutscene_begin();
    x022_free_sprites();
    if ((x002_force_nibble_get(0xC0) & 7) == 3)
        joined = 1;
    x022_load_char_sprites(0x060632FC, 0x2D0000);
    s1st_load_wait();
    x022_cutscene_start(0x06063224);
    x022_camera_move(0x4900000, -1, 0x4900000, 0);
    CAM[1] = 0xF334;
    CAM_ANG[0] = CAM[0];
    CAM_ANG[1] = CAM[1];
    if (!joined)
        ((u8 *)x022_actor_get(48))[0x5C] = 0;
    ((u8 *)x022_actor_get(62))[0x62] |= 2;
    ((u8 *)x022_actor_get(62))[0x5C] |= 0x40;
    x006_stream_reset();
    x006_blocks_rebuild();
    s1st_fade_in(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    x022_actor_set_anim(62, 2);
    MSG = 0x9D0;
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_actor_set_anim(32, 4);
    x022_actor_wait_anim(32);
    x022_say(32, 0x80);
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_actor_set_anim(61, 4);
    x022_say(61, 0x80);
    x022_actor_wait_anim_id(61, 4);
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_actor_boing(62, 3);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_actor_vanish_fx(62);
    s1st_sound_cmd(0x223);
    if (joined == 1)
        b307_join_talk();
    else
        b307_leave_talk();
    x002_cutscene_end();
}

/* 48's farewell when he is with the force: Gracia and 48 talk, 61 asks Julian (yes: 0x9DE); everyone leaves */
ORIG(0x0605EF30) void b307_join_talk(void)
{
    u8 *eye, *target, *o;
    s32 yes;

    x022_wait(30);
    MSG = 0x9D5;
    x022_actor_set_anim(31, 4);
    x022_actor_wait_anim(31);
    x022_say(31, 0x80);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_actor_set_anim(48, 3);
    x022_actor_wait_anim(48);
    x022_actor_turn_toward(32, 48);
    x022_say(32, 0x80);
    CAM[1] = 0x71C7;
    x022_wait(30);
    x022_balloon(48, 8);
    x022_wait(40);
    x022_actor_set_anim(48, 4);
    x022_say(48, 0x80);
    x022_actor_wait_anim_id(48, 4);
    x022_actor_boing(48, 1);
    x022_actor_wait_script(48);
    x022_actor_turn_toward(48, 7);
    x022_say(48, 0x80);
    x022_actors_face_each_other(7, 31);
    x022_wait(24);
    x022_actor_turn_toward(7, 48);
    x022_actor_turn_toward(31, 48);
    x022_actor_set_anim(48, 3);
    x022_actor_wait_anim(48);
    x022_say(48, 0x80);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_wait(16);
    x022_actor_turn_toward(61, 48);
    x022_say(61, 0x80);
    x022_actor_set_anim(48, 3);
    x022_actor_wait_anim(48);
    x022_say(48, 0x80);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_say_keep(61, 0x80);
    yes = x022_yes_no(7, 0);
    if (yes)
        MSG = 0x9D5 + 9;
    x022_wait(16);
    x022_actor_turn_toward(31, 7);
    x022_actor_set_anim(31, yes ? 4 : 3);
    x022_actor_wait_anim(31);
    x022_say(31, 0x80);
    MSG = 0x9DF;
    x022_actor_boing(7, 1);
    x022_actor_wait_script(7);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(16);
    CAM[1] = 0xF334;
    x022_wait(16);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_turn_to(61, 0);
    x022_say(61, 0x80);
    eye = (u8 *)x022_actor_get(63);
    target = (u8 *)x022_actor_get(64);
    x022_camrig_start();
    s1st_wait_frames(1);
    x022_camrig_bind(eye, target, 1);
    x022_obj_move_frames(eye, 0x5560000, 0xFE9D0000, 0x3350000, 0x5A);
    x022_actors_face_each_other(32, 48);
    x022_actor_set_anim(48, 3);
    x022_actor_set_anim(32, 3);
    x022_actor_wait_anim(32);
    x022_actor_set_anim(48, 2);
    o = (u8 *)x022_actor_get(32);
    if (o)
        x022_actor_walk_to(48, POS(o, 0), POS(o, 2));
    x022_wait(12);
    x022_actor_set_pos(48, 0x10000000, 0x10000000);
    x022_wait(20);
    x022_actor_run_script(32, 0x06063194);
    x022_wait(30);
    x022_actors_face_each_other(61, 31);
    x022_actor_turn_to(7, -0x8000);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(31, 3);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_actor_set_anim(31, 2);
    o = (u8 *)x022_actor_get(7);
    if (o)
        x022_actor_walk_to(31, POS(o, 0), POS(o, 2));
    x022_actor_set_anim(61, 2);
    o = (u8 *)x022_actor_get(7);
    if (o)
        x022_actor_walk_to(61, POS(o, 0), POS(o, 2));
    x022_wait(12);
    x022_actor_set_pos(31, 0x10000000, 0x10000000);
    x022_actor_set_pos(61, 0x10000000, 0x10000000);
    x022_wait(20);
    x022_obj_move_frames(target, 0x48E0000, 0xFF3E0000, 0x58F0000, 0x96);
    x022_actor_run_script(7, 0x06063168);
    x022_wait(120);
    s1st_fade_to_black(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    x022_camrig_stop();
}

/* 48's farewell when he is not with the force: Gracia, Donhort and 61 talk, 61 asks Julian (yes: 0x9E6); everyone
 * leaves */
ORIG(0x0605F2CC) void b307_leave_talk(void)
{
    u8 *eye, *target, *o;
    s32 yes;

    x022_wait(30);
    MSG = 0x9E0;
    x022_actor_set_anim(31, 4);
    x022_actor_wait_anim(31);
    x022_say(31, 0x80);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(24);
    x022_actor_set_anim(32, 4);
    x022_say(32, 0x80);
    x022_actor_wait_anim_id(32, 4);
    s1st_sound_cmd(0x276);
    x022_balloon(61, 6);
    x022_wait(30);
    x022_actor_turn_toward(61, 7);
    x022_say(61, 0x80);
    x022_actors_face_each_other(7, 31);
    x022_wait(30);
    x022_actor_turn_toward(7, 61);
    x022_actor_turn_toward(31, 61);
    x022_say(61, 0x80);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_say_keep(61, 0x80);
    yes = x022_yes_no(7, 0);
    if (yes)
        MSG = 0x9E0 + 6;
    x022_wait(16);
    x022_actor_turn_toward(31, 7);
    x022_actor_set_anim(31, yes ? 4 : 3);
    x022_actor_wait_anim(31);
    x022_say(31, 0x80);
    MSG = 0x9E7;
    x022_actor_boing(7, 1);
    x022_actor_wait_script(7);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(16);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_turn_to(61, 0);
    x022_say(61, 0x80);
    eye = (u8 *)x022_actor_get(63);
    target = (u8 *)x022_actor_get(64);
    x022_camrig_start();
    s1st_wait_frames(1);
    x022_camrig_bind(eye, target, 1);
    x022_obj_move_frames(eye, 0x5560000, 0xFE9D0000, 0x3350000, 0x5A);
    x022_actor_set_anim(32, 3);
    x022_actor_wait_anim(32);
    x022_wait(20);
    x022_actor_run_script(32, 0x06063194);
    x022_wait(20);
    x022_actors_face_each_other(61, 31);
    x022_actor_turn_to(7, -0x8000);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(31, 3);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_actor_set_anim(31, 2);
    o = (u8 *)x022_actor_get(7);
    if (o)
        x022_actor_walk_to(31, POS(o, 0), POS(o, 2));
    x022_actor_set_anim(61, 2);
    o = (u8 *)x022_actor_get(7);
    if (o)
        x022_actor_walk_to(61, POS(o, 0), POS(o, 2));
    x022_wait(12);
    x022_actor_set_pos(31, 0x10000000, 0x10000000);
    x022_actor_set_pos(61, 0x10000000, 0x10000000);
    x022_wait(20);
    x022_obj_move_frames(target, 0x48E0000, 0xFF3E0000, 0x58F0000, 0x96);
    x022_actor_run_script(7, 0x06063168);
    x022_wait(120);
    s1st_fade_to_black(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    x022_camrig_stop();
}

/* 48 meets the monster (0x80): it threatens him (0x9BB...), he answers and turns to the unit that acted */
ORIG(0x0605F5AC) void b307_meets_monster(void)
{
    u8 *o;

    x002_cutscene_begin();
    ((u8 *)x022_camera_obj())[0x5D] = 0;
    o = (u8 *)x022_actor_get(0x80);
    CAM_TO(o);
    x022_camera_wait();
    x022_actor_turn_to(0x80, -0x8000);
    MSG = 0x9BB;
    x022_actor_boing(0x80, 1);
    x022_actor_wait_script(0x80);
    x022_say(0x80, 0x80);
    x022_actor_boing(0x80, 2);
    x022_actor_wait_script(0x80);
    x022_say(0x80, 0x80);
    x022_actor_turn_to(0x80, 0x4000);
    x022_wait(24);
    x022_actor_turn_to(0x80, -0x4000);
    x022_wait(24);
    x022_actor_turn_to(0x80, -0x8000);
    x022_say(0x80, 0x80);
    x022_say(48, 0x80);
    o = (u8 *)x022_actor_get(48);
    CAM_TO(o);
    x022_camera_wait();
    x022_actor_turn_toward(48, 7);
    x022_wait(16);
    x022_actor_boing(48, 1);
    x022_actor_wait_script(48);
    x022_say(48, 0x80);
    x022_actor_turn_toward(48, 0x80);
    x022_wait(16);
    x022_say(48, 0x80);
    x002_cutscene_end();
}

/* 48 down (not with the force, still on the field at 0 HP): his last words (0x9C1...), flag 0x281 */
ORIG(0x0605F744) void b307_falls(void)
{
    u8 *o;

    if ((x002_force_nibble_get(0xC0) & 7) == 3)
        return;
    if (HP((u8 *)x002_get_unit_record(48)) > 0)
        return;
    if (!((u8 *)x002_get_unit_record(48))[0x99])
        return;
    x002_flag_set(0x281);
    x002_cutscene_begin();
    o = (u8 *)x022_actor_get(48);
    CAM_TO(o);
    CAM[1] = *(u16 *)(o + 8) + 0x71C7;
    x022_camera_wait();
    MSG = 0x9C1;
    x022_actor_boing(48, 1);
    x022_actor_wait_script(48);
    x022_say(48, 0x80);
    x022_actor_boing(48, 1);
    x022_actor_wait_script(48);
    x022_say(48, 0x80);
    x022_actor_boing(48, 2);
    x022_actor_wait_script(48);
    x022_say(48, 0x80);
    x022_actor_boing(48, 2);
    x022_actor_wait_script(48);
    x022_say(48, 0x80);
    x002_cutscene_end();
}

/* 48 joins the force (0x9C5...): he turns to LOOKER, talks with the leader, joins (X022 11), flag 0x282 */
ORIG(0x0605F88C) void b307_joins(void)
{
    u8 *o;

    x002_cutscene_begin();
    o = (u8 *)x022_actor_get(48);
    CAM_TO(o);
    CAM[1] = *(u16 *)(o + 8) + 0x71C7;
    x022_camera_wait();
    x022_actor_turn_toward(48, LOOKER);
    MSG = 0x9C5;
    x022_say(48, 0x80);
    x022_say(60, 0x80);
    x022_actor_set_anim(48, 3);
    x022_actor_wait_anim(48);
    x022_say(48, 0x80);
    x022_say(60, 0x80);
    x022_actor_set_anim(48, 4);
    x022_actor_wait_anim(48);
    x022_say(48, 0x80);
    x022_say(60, 0x80);
    x022_actor_boing(48, 1);
    x022_actor_wait_script(48);
    x022_say(48, 0x80);
    x022_actor_set_anim(48, 3);
    x022_actor_wait_anim(48);
    x022_say(48, 0x80);
    x022_say(60, 0x80);
    x022_join_force(48, 0x101);
    s1st_jingle_wait();
    ((u8 *)x002_get_unit_record(48))[0x96] = 0;
    ((u8 *)x002_get_unit_record(48))[0x97] = 0;
    MSG = MSG + 1;
    x022_actor_set_anim(48, 3);
    x022_actor_wait_anim(48);
    x022_say(48, 0x80);
    x002_flag_set(0x282);
    x002_cutscene_end();
}

/* stub 19 (AI override): 0x84 and 0x85 attack once 48 is down or away (AI mode 1); 0x88 waits on easy settings
 * (the action set to 99: handled); 0x8B and 0x8C attack on difficulty 3 */
ORIG(0x06062520) s32 b307_ai_hook(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    u8 *r;

    if (unit == 0x84 || unit == 0x85) {
        r = (u8 *)x002_get_unit_record(48);
        if (HP(r) > 0 && r[0x97])
            return 0;
    } else if (unit == 0x88) {
        if (GSP[0x11F] > 1)
            return 0;
        act[0] = 99;
        act[3] = 0;
        act[4] = -1;
        ctx[0] = -1;
        ctx[1] = -1;
        return 1;
    } else if (unit == 0x8B || unit == 0x8C) {
        if (GSP[0x11F] != 3)
            return 0;
    } else
        return 0;
    x012_set_ai_mode(unit, 1);
    return 0;
}

/* X1BARRIE.BIN: the barrier (the scene's start, water and title card are lib_scn01.c's and lib_town3.c's): on entry 4
 * the force's friends meet an old figure while two camera-rig objects circle; actor 73's glowing barrier (a ring of
 * eight models turned and scaled each frame, the glow textures of lib_town3.c) rises, then lifts away; on entry 5
 * actor 62 says farewell and vanishes, and chapter 2's title card ends the scene. */
#include "scene.h"

#define bar_actor_emote     CALLF(0x06070474, s32, (s32, s32))     /* X022 95: a balloon over an actor */
#define bar_fade_white      CALLF(FN1ST(0x06014284), void, (u32, s32))    /* 1ST: to white (layers, frames) */
#define bar_DEC0            CALLF(FN1ST(0x0600DEC0), void, (u32))
#define bar_cos             CALLF(FN1ST(0x060057E0), s32, (s32))          /* cosine of an angle (16.16) */
#define bar_sin             CALLF(FN1ST(0x06005804), s32, (s32))
#define bar_mtx_push        CALLF(0x06015620, void, (void))
#define bar_mtx_pop         CALLF(0x06015650, void, (void))
#define bar_1568A           CALLF(0x0601568A, void, (s32))
#define bar_rot_x           CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define bar_rot_y           CALLF(0x06009ADC, void, (s32))
#define bar_rot_z           CALLF(FN1ST(0x06009B54), void, (s32))
#define bar_model_draw      CALLF(FN1ST(0x060170DC), void, (u32))         /* 1ST: a model drawn through the matrix */
#define BAR_GS              ((u8 *)MEM32(0x0602A054))   /* the game state: +18 the entry */
#define BAR_SAY_ID          MEM32(0x06023B04)       /* the message X022 19 says next */
#define BAR_FADE_LAYERS     MEM32(0x06023AF0)
#define BAR_FADE_FRAMES     MEM32(0x06023AF4)
#define BAR_CAM_BLOCK       (*(u16 **)0x0603CA80)   /* X005 32: the camera block (+0 pitch, +2 yaw) */
#define BAR_CAM_ANGLES      (*(u16 **)0x0603CA20)   /* X005 24: the camera's angles */
#define BAR_EXIT_STATE      (*(u8 **)0x0602A06C)    /* X002 data: +4 the way out */
#define BAR_MAP_HEADER      MEM32(0x06066018)       /* the map's header (MPD) */
#define BAR_PF              0x80                    /* portrait flags */
#define BAR_SPRITES4        0x06063390              /* entry 4: the sprites, the cutscene's actors */
#define BAR_CUT4            0x060631C8
#define BAR_SPRITES5        0x06063460              /* entry 5 */
#define BAR_CUT5            0x060633A0
#define BAR_GATE_OPEN       0x06062E54              /* object scripts of the gate (objects 188, 187) */
#define BAR_GATE_CLOSE      0x06062E78
#define BAR_WALK_TO_LEADER(id) do { u8 *l_ = (u8 *)x022_actor_get(7); \
        if (l_) x022_actor_walk_to(id, MEM32(l_ + 12), MEM32(l_ + 20)); } while (0)

/* the barrier's state */
#define BAR_TICK            MEM16(0x06064330)       /* frames of its sound cycle */
#define BAR_RISEN           MEM8(0x06064332)        /* its first 10 frames done */
#define BAR_OWNER           MEM32(0x06064334)       /* actor 73 (+84 its scale) */
#define BAR_MODEL           0x06064388              /* the ring's model */
#define BAR_ROT             ((s16 *)0x06065D2C)     /* 8 x (x, y, z) angles of the ring's models */
#define BAR_ROT_BASE        ((s16 *)0x06065D5C)     /* their base z angles */
#define BAR_SPIN            MEMS16(0x06065D6C)      /* the ring's turn about y */
#define BAR_RING_POS        ((s32 *)0x06065D74)     /* the ring's place (x, y, z) about the owner */
#define BAR_OWNER_POS       ((s32 *)0x06065D84)     /* the owner's place */
#define BAR_SCALE           ((s32 *)0x06065D94)     /* 10 x (x, y, z) scales of the ring's models */
#define BAR_SWAY            MEMS32(0x06065DF4)      /* -2..10, back and forth */
#define BAR_SWAY_BACK       MEM8(0x06065DF8)
#define BAR_DEG(v)          ((s16)(((s32)((u32)(v) << 16)) / 360))   /* degrees to an angle */

s32 bar_barrier_start(u8 *o);
void bar_barrier_task(void);

/* the camera rig's two objects (a, b) moved in, circled about (0x3F0, 0x390) for 180 frames (radius 0x100 in x, 0xC0 in
 * z), then moved to rest */
ORIG(0x0605E51C) void bar_rig_circle(s32 a, s32 b)
{
    s16 ang = (s16)0xCCCD, x, z, k2;
    s32 k;

    x022_obj_move_frames(a, 0x2FF0000, 0xFECF0000, 0x3CF0000, 60);
    x022_obj_move_frames(b, 0x4E10000, 0xFF900000, 0x3510000, 60);
    x022_wait(60);
    for (k = 0; k < 180; k++) {
        x = bar_cos(ang) / 256;
        z = bar_sin(ang) * 0xC0 / 65536;
        x022_obj_set_pos3(a, (x + 0x3F0) << 16, 0xFECF0000, (z + 0x390) << 16);
        k2 = (s16)(ang + 0x8000);
        x = bar_cos(k2) / 256;
        z = bar_sin(k2) * 0xC0 / 65536;
        x022_obj_set_pos3(b, (x + 0x3F0) << 16, 0xFF900000, (z + 0x390) << 16);
        ang = (s16)(ang - 0xDA);
        x022_wait(1);
    }
    x022_obj_move_frames(a, 0x3550000, 0xFEEF0000, 0x4180000, 60);
    x022_obj_move_frames(b, 0x3F00000, 0xFFE00000, 0x2700000, 60);
    x022_wait(60);
}

/* entry 4 (flag 0xC28): the meeting at the barrier, messages from 0x966; the gate opens for actors 65-72, actor 73's
 * barrier rises with a white flash; way out 4 */
ORIG(0x0605E688) s32 bar_meeting(void)
{
    s32 a, b, k;
    u8 *o;

    x002_flag_set(0xC28);
    x002_cutscene_begin();
    x022_load_char_sprites(BAR_SPRITES4, 0x24C000);
    s1st_load_wait();
    x022_cutscene_start(BAR_CUT4);
    x022_camera_move(0x3F00000, -1, 0x2700000, 0);
    BAR_CAM_BLOCK[1] = 0;
    BAR_CAM_ANGLES[1] = 0;
    BAR_CAM_BLOCK[1] = 0x71C7;
    BAR_CAM_ANGLES[0] = BAR_CAM_BLOCK[0];
    BAR_CAM_ANGLES[1] = BAR_CAM_BLOCK[1];
    MEM8(x022_actor_get(31) + 92) = 0;
    MEM8(x022_actor_get(61) + 92) = 0;
    for (k = 0; k < 10; k++)
        MEM8(x022_actor_get(63 + k) + 92) = 0;
    o = (u8 *)x022_actor_get(73);
    MEM8(o + 93) = 0;
    MEM32(o + 12) = 0x5750000;
    MEM32(o + 16) = 0xFEEA0000;
    MEM32(o + 20) = 0x3C50000;
    s1st_fade_in(BAR_FADE_LAYERS, BAR_FADE_FRAMES);
    s1st_fade_wait();
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x3F00000, 0x2700000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    MEM8(x022_actor_get(31) + 92) = 1;
    x022_actor_set_anim(31, 2);
    x022_actor_walk_to(31, 0x3D00000, 0x2700000);
    MEM8(x022_actor_get(61) + 92) = 1;
    x022_actor_set_anim(61, 2);
    x022_actor_walk_to(61, 0x4100000, 0x2700000);
    x022_wait(8);
    x022_actor_set_anim(31, 1);
    x022_actor_set_anim(61, 1);
    x022_actor_turn_to(31, 0);
    x022_actor_turn_to(61, 0);
    a = x022_actor_get(74);
    b = x022_actor_get(75);
    x022_camrig_start();
    s1st_wait_frames(1);
    x022_camrig_bind(a, b, 1);
    x022_wait(30);
    bar_rig_circle(a, b);
    BAR_SAY_ID = 0x966;
    x022_actor_set_anim(31, 4);
    x022_say(31, BAR_PF);
    x022_actor_wait_anim_id(31, 4);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    bar_actor_emote(61, 8);
    x022_wait(30);
    x022_actor_set_anim(61, 4);
    x022_actor_wait_anim(61);
    x022_say(61, BAR_PF);
    x022_actors_face_each_other(31, 7);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_actor_set_anim(7, 1);
    x022_wait(16);
    x022_actor_run_script(7, 0x06062E3C);
    x022_actor_run_script(31, 0x06062E3C);
    x022_actor_run_script(61, 0x06062E3C);
    x022_wait(90);
    x022_actor_run_script(7, 0x060636BC);
    x022_actor_run_script(31, 0x060636BC);
    x022_actor_run_script(61, 0x060636BC);
    x022_say(62, BAR_PF);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_turn_to(7, 0);
    x022_actor_turn_to(31, 0);
    x022_actor_turn_to(61, 0);
    x022_say(61, BAR_PF);
    x022_obj_move_frames(b, 0x3F00000, -0xAC0000, 0x5210000, 48);
    x022_obj_wait_move(b);
    x022_obj_move_frames(a, 0x48E0000, -0x14D0000, 0x3860000, 16);
    x022_obj_wait_move(a);
    x022_actor_set_anim(62, 4);
    x022_actor_wait_anim(62);
    x022_say(62, BAR_PF);
    x022_say(61, BAR_PF);
    x022_actor_set_anim(62, 3);
    x022_actor_wait_anim(62);
    x022_say(62, BAR_PF);
    x022_say(61, BAR_PF);
    bar_actor_emote(62, 8);
    x022_wait(30);
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_say_keep(62, BAR_PF);
    x022_actor_set_anim(62, 4);
    x022_say(62, BAR_PF);
    x022_actor_wait_anim_id(62, 4);
    x022_say(31, BAR_PF);
    x022_actor_set_anim(62, 4);
    x022_actor_wait_anim(62);
    x022_say_keep(62, BAR_PF);
    x022_actor_set_anim(62, 3);
    x022_say(62, BAR_PF);
    x022_actor_wait_anim_id(62, 3);
    x022_actor_set_anim(62, 5);
    x022_wait(30);
    x022_obj_move_frames(a, 0x50A0000, -0x1CD0000, 0x29D0000, 60);
    x022_obj_move_frames(b, 0x3EF0000, -0x4E0000, 0x4DE0000, 60);
    x022_wait(48);
    s1st_sound_cmd(0x232);
    sc_obj_script(188, BAR_GATE_OPEN);
    sc_obj_script(187, BAR_GATE_CLOSE);
    x022_actor_set_anim(62, 1);
    x022_obj_wait_move(a);
    x022_obj_wait_move(b);
    sc_obj_wait_script(188);
    x022_wait(30);
    MEM8(x022_actor_get(65) + 92) = 1;
    MEM8(x022_actor_get(66) + 92) = 1;
    MEM8(x022_actor_get(67) + 92) = 1;
    x022_actor_boing(65, 1);
    x022_actor_boing(66, 1);
    x022_actor_boing(67, 1);
    s1st_sound_cmd(0x22A);
    x022_wait(30);
    x022_actor_run_script(65, 0x06062F84);
    x022_actor_run_script(66, 0x06062F84);
    x022_actor_run_script(67, 0x06062F84);
    x022_actor_wait_script(67);
    MEM8(x022_actor_get(68) + 92) = 1;
    MEM8(x022_actor_get(69) + 92) = 1;
    MEM8(x022_actor_get(70) + 92) = 1;
    x022_actor_boing(68, 1);
    x022_actor_boing(69, 1);
    x022_actor_boing(70, 1);
    s1st_sound_cmd(0x22A);
    x022_wait(30);
    x022_actor_run_script(68, 0x06062FF4);
    x022_actor_run_script(69, 0x06062FF4);
    x022_actor_run_script(70, 0x06062FF4);
    x022_actor_wait_script(70);
    s1st_sound_cmd(0x232);
    sc_obj_script(188, BAR_GATE_CLOSE);
    sc_obj_script(187, BAR_GATE_OPEN);
    x022_wait(30);
    x022_obj_move_frames(a, 0x4AD0000, -0x1C40000, 0x3840000, 30);
    x022_obj_move_frames(b, 0x45B0000, -0x990000, 0x55A0000, 30);
    x022_obj_wait_move(a);
    x022_obj_wait_move(b);
    x022_wait(15);
    MEM8(x022_actor_get(71) + 92) = 1;
    x022_actor_set_anim(71, 2);
    x022_actor_walk_to(71, 0x4700000, 0x5100000);
    x022_actor_wait_move(71);
    x022_actor_set_anim(71, 1);
    x022_wait(30);
    x022_obj_move_frames(a, 0x3230000, -0x1C40000, 0x33A0000, 15);
    x022_obj_move_frames(b, 0x37E0000, -0x990000, 0x53D0000, 15);
    x022_obj_wait_move(a);
    x022_obj_wait_move(b);
    x022_wait(15);
    MEM8(x022_actor_get(72) + 92) = 1;
    x022_actor_set_anim(72, 2);
    x022_actor_walk_to(72, 0x3700000, 0x5100000);
    x022_actor_wait_move(72);
    x022_actor_set_anim(72, 1);
    x022_wait(30);
    x022_obj_move_frames(a, 0x48E0000, -0x14D0000, 0x3860000, 48);
    x022_obj_move_frames(b, 0x3F00000, -0xAC0000, 0x5210000, 48);
    x022_obj_wait_move(a);
    x022_obj_wait_move(b);
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_say(62, BAR_PF);
    x022_obj_set_pos3(a, 0x3550000, -0x1110000, 0x4180000);
    x022_obj_set_pos3(b, 0x3F00000, -0x200000, 0x2700000);
    x022_wait(30);
    x022_actors_face_each_other(61, 31);
    x022_wait(30);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_actor_turn_toward(31, 32);
    x022_actor_turn_toward(61, 32);
    x022_actor_turn_toward(7, 32);
    x022_wait(16);
    x022_obj_set_pos3(a, 0x2BE0000, -0x290000, 0x1E20000);
    x022_obj_set_pos3(b, 0x5C60000, -0xBC0000, 0x3580000);
    x022_wait(30);
    x022_actor_set_anim(32, 2);
    x022_actor_walk_to(32, 0x6700000, 0x3500000);
    x022_actor_wait_move(32);
    x022_actor_set_anim(32, 1);
    bar_barrier_start((u8 *)x022_actor_get(73));
    x022_actor_run_script(73, 0x06063064);
    x022_wait(4);
    BAR_FADE_FRAMES = 8;
    bar_fade_white(BAR_FADE_LAYERS, 8);
    s1st_fade_wait();
    s1st_fade_in(BAR_FADE_LAYERS, BAR_FADE_FRAMES);
    s1st_fade_wait();
    BAR_FADE_FRAMES = 30;
    x022_actor_wait_script(73);
    x022_obj_move_frames(a, 0x46D0000, -0xB50000, 0x40B0000, 32);
    x022_obj_move_frames(b, 0x67C0000, -0xD40000, 0x34A0000, 32);
    x022_obj_wait_move(a);
    x022_obj_wait_move(b);
    x022_wait(16);
    x022_actor_set_anim(32, 3);
    x022_actor_wait_anim(32);
    x022_wait(16);
    x022_actor_set_speed(32, 0x80000, 0x40000);
    x022_actor_set_anim(32, 2);
    x022_actor_walk_to(32, 0x6500000, 0x3500000);
    x022_actor_wait_move(32);
    x022_actor_set_anim(32, 1);
    s1st_sound_cmd(0x22F);
    MEM32(x022_actor_get(32) + 44) = -0x120000;
    x022_actor_set_anim(32, 2);
    x022_actor_walk_to(32, 0x6100000, 0x3500000);
    x022_actor_wait_move(32);
    x022_actor_set_anim(32, 1);
    x022_wait(15);
    s1st_sound_cmd(0x22A);
    x022_wait(30);
    x022_obj_set_pos3(a, 0x3550000, -0x1110000, 0x4180000);
    x022_obj_set_pos3(b, 0x3F00000, -0x200000, 0x2700000);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(31, 3);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(31, 1);
    x022_wait(30);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_turn_toward(61, 7);
    x022_say(61, BAR_PF);
    x022_actor_turn_toward(7, 61);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(16);
    x022_actor_set_anim(61, 4);
    x022_say(61, BAR_PF);
    x022_actor_wait_anim_id(61, 4);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_say(61, BAR_PF);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(16);
    s1st_fade_to_black(BAR_FADE_LAYERS, BAR_FADE_FRAMES);
    s1st_fade_wait();
    x022_camrig_stop();
    MEM32(BAR_EXIT_STATE + 4) = 4;
    return x002_cutscene_end();
}

/* entry 5 (flag 0x280): the gate objects 188, 187 made solid, the farewell (messages from 0x977; actor 62 speaks with
 * face 182 and vanishes), the friends walk to the leader, the leader walks out; the screen black, flags 0x113 and
 * 0x10F, message 0xA39, chapter 2's title card; way out 5 */
ORIG(0x0605F0D8) s32 bar_farewell(void)
{
    s32 a, b;

    x002_flag_set(0x280);
    MEM8(sc_obj_get(188) + 92) = 0;
    MEM8(sc_obj_get(187) + 92) = 0;
    x002_cutscene_begin();
    x022_load_char_sprites(BAR_SPRITES5, 0x24C000);
    s1st_load_wait();
    x022_cutscene_start(BAR_CUT5);
    x022_camera_move(0x3F00000, -1, 0x4700000, 0);
    BAR_CAM_BLOCK[1] = 0;
    BAR_CAM_ANGLES[1] = 0;
    BAR_CAM_BLOCK[1] = 0xCCC;
    BAR_CAM_ANGLES[0] = BAR_CAM_BLOCK[0];
    BAR_CAM_ANGLES[1] = BAR_CAM_BLOCK[1];
    s1st_wait_frames(1);
    a = x022_actor_get(63);
    b = x022_actor_get(64);
    x022_camrig_start();
    s1st_wait_frames(1);
    x022_camrig_bind(a, b, 1);
    x022_obj_set_pos3(a, 0x3750000, -0xF30000, 0x2F80000);
    x022_obj_set_pos3(b, 0x3F00000, -0x200000, 0x4700000);
    s1st_fade_in(BAR_FADE_LAYERS, BAR_FADE_FRAMES);
    s1st_fade_wait();
    x022_wait(30);
    BAR_SAY_ID = 0x977;
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_say_face(62, BAR_PF, 182);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_set_anim(61, 4);
    x022_say(61, BAR_PF);
    x022_actor_wait_anim_id(61, 4);
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_say_face(62, BAR_PF, 182);
    x022_actor_boing(32, 1);
    x022_actor_wait_script(32);
    x022_say(32, BAR_PF);
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_say_face(62, BAR_PF, 182);
    x022_actor_turn_toward(61, 7);
    x022_wait(30);
    x022_actor_turn_toward(61, 62);
    x022_say(61, BAR_PF);
    x022_actor_boing(62, 3);
    x022_actor_wait_script(62);
    x022_say_face(62, BAR_PF, 182);
    x022_wait(15);
    x022_actor_vanish_fx(62);
    x022_wait(30);
    x022_obj_move_frames(a, 0x3640000, -0x1110000, 0x2C20000, 60);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_say(61, BAR_PF);
    x022_obj_wait_move(a);
    x022_actor_set_anim(32, 4);
    x022_actor_wait_anim(32);
    x022_say(32, BAR_PF);
    x022_actors_face_each_other(7, 31);
    x022_wait(30);
    x022_actor_set_anim(61, 4);
    x022_actor_wait_anim(61);
    x022_say(61, BAR_PF);
    x022_actor_turn_toward(61, 7);
    x022_say(61, BAR_PF);
    x022_actor_turn_toward(7, 61);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(16);
    x022_actor_set_anim(31, 3);
    x022_actor_set_anim(32, 3);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_wait(16);
    x022_actor_set_anim(31, 2);
    BAR_WALK_TO_LEADER(31);
    x022_actor_set_anim(32, 2);
    BAR_WALK_TO_LEADER(32);
    x022_actor_set_anim(61, 2);
    BAR_WALK_TO_LEADER(61);
    x022_wait(8);
    MEM8(x022_actor_get(31) + 92) = 0;
    MEM8(x022_actor_get(32) + 92) = 0;
    MEM8(x022_actor_get(61) + 92) = 0;
    x022_wait(24);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x3F00000, 0x4F00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_wait(24);
    x022_actor_turn_to(7, -0x8000);
    x022_wait(16);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(30);
    x022_actor_turn_to(7, -0x8000);
    x022_wait(16);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x3F00000, 0x5300000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    s1st_fade_to_black(BAR_FADE_LAYERS, BAR_FADE_FRAMES);
    s1st_fade_wait();
    x002_flag_set(0x113);
    MEM8(BAR_MAP_HEADER) &= ~8;
    bar_DEC0(0x10000);
    x002_flag_set(0x113);
    x002_flag_set(0x10F);
    BAR_FADE_FRAMES = 30;
    x022_fade_color(0, 0, 0);
    s1st_fade_wait();
    s1st_sound_cmd(240);
    x003_msg_window(0xA39, 160, 100, 0x101);
    x022_wait(30);
    /* (18 Dec 2026, syc12) the Synchronology (the owner's SYC11 "A)"): no S3 "Chapter 2 End" card or jingle;
     * the summary above shows, and what the card leaves is done (scene.h SYNC_OWN_END_CARD: flag 0x119, the heal and the save offer) */
    if (bank_sync_on()) SYNC_OWN_END_CARD(); else sc_title_card(2, 1);
    MEM8(BAR_MAP_HEADER) &= 8;
    x002_flag_clear(0x113);
    MEM32(BAR_EXIT_STATE + 4) = 5;
    return x002_cutscene_end();
}

/* header slot 5: the meeting on entry 4, the farewell on entry 5 (sound 15 first), the debug camera on entry 10 */
ORIG(0x0605F5C4) s32 bar_slot5(void)
{
    s16 e = MEMS16(BAR_GS + 18);

    if (e == 4)
        bar_meeting();
    else if (e == 5) {
        s1st_sound_cmd(15);
        s1st_wait_frames(1);
        bar_farewell();
    }
    if (MEMS16(BAR_GS + 18) == 10)
        sc_camdbg();
    return 0;
}

/* the barrier set up on actor o (scale 1.0): its ring of eight models (angles, scales), the glow, its task; -1
 * without an actor */
ORIG(0x06060FD4) s32 bar_barrier_start(u8 *o)
{
    s16 *r = BAR_ROT, *base = BAR_ROT_BASE;
    s32 k;

    if (!o)
        return -1;
    BAR_OWNER = (u32)o;
    MEM32(o + 84) = 0x10000;
    BAR_SWAY = 0;
    BAR_SWAY_BACK = 0;
    BAR_TICK = 0;
    BAR_RISEN = 0;
    BAR_SPIN = 0;
    BAR_OWNER_POS[0] = MEM32(o + 12);
    BAR_OWNER_POS[1] = MEM32(o + 16);
    BAR_OWNER_POS[2] = MEM32(o + 20);
    BAR_RING_POS[0] = 0;
    BAR_RING_POS[1] = 0;
    BAR_RING_POS[2] = 0;
    for (k = 0; k <= 9; k = (s16)(k + 1)) {
        BAR_SCALE[k * 3] = 0;
        BAR_SCALE[k * 3 + 1] = 0;
        BAR_SCALE[k * 3 + 2] = 0x10000;
    }
    r[0] = 0;
    r[1] = 0;
    r[2] = base[0] = 0x4000;
    r[3] = 0;
    r[4] = 0;
    r[5] = base[1] = 0xC000;
    r[6] = 0;
    r[7] = 0x2000;
    r[8] = base[2] = 0x31C7;
    r[9] = 0;
    r[10] = 0x2000;
    r[11] = base[3] = 0xCE39;
    r[12] = 0;
    r[13] = 0xE000;
    r[14] = base[4] = 0x238E;
    r[15] = 0;
    r[16] = 0xE000;
    r[17] = base[5] = 0xDC72;
    r[18] = 0;
    r[19] = 0x4000;
    r[20] = base[6] = 0x1555;
    r[21] = 0;
    r[22] = 0x4000;
    r[23] = base[7] = 0xEAAB;
    sc_glow_start();
    s1st_task_add(bar_barrier_task, 0x100);
    return 0;
}

/* a task: the ring rises (its height down by 10 a frame); below -0x100 the barrier's tasks and this one end */
ORIG(0x06061174) s32 bar_ring_lift(void)
{
    s32 y = BAR_RING_POS[1] - 0xA0000;

    BAR_RING_POS[1] = y;
    if (y < -0x1000000) {
        s1st_task_remove(bar_barrier_task);
        s1st_task_remove(sc_glow_task);
        s1st_task_remove(sc_glow_copy);
        s1st_task_remove(bar_ring_lift);
    }
    return 0;
}

/* the barrier's tasks ended */
ORIG(0x060611CC) s32 bar_barrier_stop(void)
{
    s1st_task_remove(bar_barrier_task);
    s1st_task_remove(sc_glow_task);
    s1st_task_remove(sc_glow_copy);
    return 0;
}

/* a task: the barrier each frame: its sound (0x25A as it rises, then 0x21D every 20 frames), its models grown to
 * full size, the sway (-2..10 degrees) on their z angles, the ring turned (0x222 a frame) and drawn at the owner */
ORIG(0x060611FC) void bar_barrier_task(void)
{
    s16 *r = BAR_ROT, *base = BAR_ROT_BASE;
    s32 *s, k, sc;
    u16 t = BAR_TICK;

    if (t > 39 || BAR_RISEN) {
        BAR_TICK = BAR_TICK + 1;
        if (BAR_TICK == 20) {
            BAR_TICK = 0;
            s1st_sound_cmd(0x21D);
        }
    } else {
        if (t == 0)
            s1st_sound_cmd(0x25A);
        BAR_TICK = BAR_TICK + 1;
        if (BAR_TICK == 10) {
            BAR_TICK = 0;
            BAR_RISEN = 1;
        }
    }
    for (k = 0; k <= 7; k = (s16)(k + 1)) {
        s = BAR_SCALE + k * 3;
        if (s[0] <= 0xFFFF)
            s[0] += 0x3333;
        if (s[1] <= 0x1FFFF)
            s[1] += 0x6666;
    }
    if (BAR_SWAY_BACK)
        BAR_SWAY = BAR_SWAY - 1;
    else
        BAR_SWAY = BAR_SWAY + 1;
    if (BAR_SWAY > 10)
        BAR_SWAY_BACK = 1;
    if (BAR_SWAY < -2)
        BAR_SWAY_BACK = 0;
    r[2] = base[0] + bar_cos(BAR_DEG(BAR_SWAY));
    r[5] = base[1] + bar_cos(BAR_DEG(180 - BAR_SWAY));
    r[8] = base[2] + bar_cos(BAR_DEG(BAR_SWAY));
    r[11] = base[3] + bar_cos(BAR_DEG(140 - BAR_SWAY));
    r[14] = base[4] + bar_cos(BAR_DEG(BAR_SWAY));
    r[17] = base[5] + bar_cos(BAR_DEG(100 - BAR_SWAY));
    r[20] = base[6] + bar_cos(BAR_DEG(BAR_SWAY));
    r[23] = base[7] + bar_cos(BAR_DEG(60 - BAR_SWAY));
    BAR_SPIN = BAR_SPIN + 0x222;
    bar_mtx_push();
    bar_1568A(0);
    s1st_slLookAt(0x06023AE0, 0x06023AD0, MEMS16(0x06023A1C));
    s1st_slTranslate(BAR_OWNER_POS[0], BAR_OWNER_POS[1] - 0x3C0000, BAR_OWNER_POS[2]);
    bar_rot_x(0);
    bar_rot_y(BAR_DEG(BAR_SPIN));
    bar_rot_z(0);
    sc = MEM32(BAR_OWNER + 84);
    s1st_slScale(sc, sc, sc);
    for (k = 0; k <= 7; k = (s16)(k + 1)) {
        bar_mtx_push();
        s1st_slTranslate(BAR_RING_POS[0], BAR_RING_POS[1], BAR_RING_POS[2]);
        bar_rot_x(r[k * 3]);
        bar_rot_y(r[k * 3 + 1]);
        bar_rot_z(r[k * 3 + 2]);
        s = BAR_SCALE + k * 3;
        s1st_slScale(s[0], s[1], s[2]);
        bar_model_draw(BAR_MODEL);
        bar_mtx_pop();
    }
    bar_mtx_pop();
}

/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x06060CA4) void sc_card_stile_draw(void)
{
    s1st_05544(0x06065CEC, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06060CCC) void sc_card_end_draw(void)
{
    s1st_05544(0x06065D0C, MEM32(0x06023A18) + 0xA0000);
}

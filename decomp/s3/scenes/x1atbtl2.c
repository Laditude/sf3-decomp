/* X1ATBTL2.BIN: after a battle (header slot 5 in lib_scn01.c runs the cutscene on entry 4): actors 61 and 31 come
 * out to the force, talk (messages from 0x9DC; a yes/no question), and the force walks on. */
#include "scene.h"

#define atb2_actor_emote    CALLF(0x06070474, s32, (s32, s32))     /* X022 95: a balloon over an actor */
#define atb2_ask_yes_no     CALLF(0x0607045C, s32, (s32, s32))     /* X022 93: 0 yes */
#define ATB2_SAY_ID         MEM32(0x06023B04)       /* the message X022 19 says next */
#define ATB2_FADE_LAYERS    MEM32(0x06023AF0)
#define ATB2_FADE_FRAMES    MEM32(0x06023AF4)
#define ATB2_CAM_BLOCK      (*(u16 **)0x0603CA80)   /* X005 32: the camera block (+0 pitch, +2 yaw) */
#define ATB2_CAM_ANGLES     (*(u16 **)0x0603CA20)   /* X005 24: the camera's angles */
#define ATB2_BATTLE_STATE   (*(u8 **)0x0602A06C)    /* X002 data: +4 set to 1 at the end */
#define ATB2_SPRITES        0x060612F0              /* the sprites loaded */
#define ATB2_ACTORS         0x060612F8              /* the cutscene's actors */
#define ATB2_FOLLOW         0x06061674              /* a script: follow the target */
#define LEADER              7
#define A31                 31
#define A61                 61
#define A62                 62
#define PF                  0x80                    /* portrait flags */

/* the cutscene: the leader walks in with actor 62 following; actors 31 and 61 come out to their places; actor 61
 * looks around, talks (hops, a balloon), walks; actor 31 talks and asks the leader a question (0x9E4 on no); 62
 * speaks up (0x9E5), 31 and 61 return to actor 7, and the leader leaves with 62 following */
ORIG(0x0605E1D0) void atb2_cut(void)
{
    s32 pts[4], ids[2];
    u16 *cam;

    ids[0] = A31;
    ids[1] = A61;
    pts[0] = 0x490;
    pts[1] = 0x540;
    pts[2] = 0x4F0;
    pts[3] = 0x540;
    x002_cutscene_begin();
    x022_load_char_sprites(ATB2_SPRITES, 0x245000);
    ATB2_FADE_FRAMES = 60;
    MEM8(x022_camera_obj() + 0x5D) = 0;
    cam = ATB2_CAM_BLOCK;
    cam[1] = 0;
    ATB2_CAM_ANGLES[0] = cam[0];
    ATB2_CAM_ANGLES[1] = ATB2_CAM_BLOCK[1];
    x022_camera_move(0x4C00000, -1, 0x5900000, 0);
    s1st_load_wait();
    x022_actors_add(ATB2_ACTORS);
    x022_actor_run_script_tgt(A62, LEADER, ATB2_FOLLOW);
    x022_actor_set_speed(LEADER, 0x40000, 0x20000);
    x022_actor_set_speed(A62, 0x40000, 0x20000);
    x022_actor_set_anim(LEADER, 2);
    x022_actor_walk_to(LEADER, 0x4B00000, 0x5500000);
    s1st_fade_in(ATB2_FADE_LAYERS, ATB2_FADE_FRAMES);
    s1st_fade_wait();
    x022_wait(40);
    ATB2_SAY_ID = 0x9DC;
    x022_actor_wait_move(LEADER);
    x022_camera_yaw_to(0xAA0000, 60);
    x022_actor_set_anim(LEADER, 1);
    x022_actor_stop(A62);
    x022_actor_walk_to(A62, 0x4D00000, 0x5500000);
    sc_actors_walk_out(pts, ids, 0, 2);
    x022_actor_set_anim(A62, 1);
    x022_actor_turn_to(A62, 0);
    x022_wait(30);
    /* actor 61 looks around */
    x022_actor_turn_to(A61, 0x2000);
    x022_wait(20);
    x022_actor_turn_to(A61, -0x2000);
    x022_wait(20);
    x022_actor_turn_to(A61, -0x6000);
    x022_wait(20);
    x022_actor_turn_to(A61, -0x2000);
    x022_wait(20);
    x022_actor_turn_to(A61, 0x2000);
    x022_wait(20);
    x022_actor_turn_to(A61, 0);
    x022_wait(20);
    x022_actor_boing(A61, 2);
    x022_actor_wait_script(A61);
    x022_actor_turn_toward(A61, LEADER);
    x022_actor_boing(A61, 1);
    x022_say(A61, PF);                                  /* 0x9DC */
    x022_actor_wait_script(A61);
    x022_actor_turn_to(A61, 0);
    x022_say(A61, PF);
    x022_actor_set_speed(A61, 0x30000, 0x10000);
    x022_actor_set_anim(A61, 2);
    x022_actor_walk_to(A61, 0x4F00000, 0x5B00000);
    x022_actor_wait_move(A61);
    x022_actor_set_anim(A61, 1);
    x022_wait(20);
    x022_actor_turn_to(A61, 0x2000);
    x022_wait(20);
    x022_actor_boing(A61, 3);
    x022_actor_wait_script(A61);
    MEM8(x022_actor_get(A61) + 0x62) &= ~1;
    x022_actor_set_anim(A61, 2);
    x022_actor_walk_to(A61, 0x4E00000, 0x5A00000);
    x022_actor_wait_move(A61);
    x022_actor_set_anim(A61, 1);
    x022_wait(1);
    MEM8(x022_actor_get(A61) + 0x62) |= 1;
    x022_wait(20);
    x022_actor_set_anim(A61, 4);
    x022_say(A61, PF);
    x022_actor_wait_anim_id(A61, 4);
    x022_wait(20);
    /* actor 31 */
    x022_actor_set_anim(A31, 2);
    x022_actor_walk_to(A31, 0x4900000, 0x5700000);
    x022_actor_wait_move(A31);
    x022_actor_set_anim(A31, 1);
    x022_actor_turn_to(A31, -0x2000);
    x022_wait(20);
    x022_actor_turn_to(A31, 0x2000);
    x022_wait(20);
    x022_say(A31, PF);
    atb2_actor_emote(A61, 6);
    x022_actor_turn_toward(A61, A31);
    x022_wait(14);
    x022_say(A61, PF);
    x022_wait(10);
    x022_actor_turn_to(A61, -0x8000);
    x022_actor_boing(A61, 2);
    x022_actor_wait_script(A61);
    x022_say(A61, PF);
    x022_actor_turn_toward(A31, LEADER);
    x022_say_keep(A31, PF);
    if (atb2_ask_yes_no(LEADER, 0) == 0) {
        x022_actor_set_anim(A31, 4);
        x022_say(A31, PF);
    } else {
        ATB2_SAY_ID = 0x9DC + 8;
        x022_actor_set_anim(A31, 4);
        x022_say(A31, PF);
    }
    x022_actor_wait_anim_id(A31, 4);
    ATB2_SAY_ID = 0x9E5;
    x022_actor_boing(A62, 1);
    x022_actor_wait_script(A62);
    x022_actor_set_anim(A62, 4);
    x022_actor_wait_anim(A62);
    x022_say(A62, PF);
    x022_actor_turn_toward(LEADER, A62);
    x022_actor_turn_toward(A31, A62);
    x022_actor_set_anim(LEADER, 3);
    x022_actor_set_anim(A31, 3);
    x022_actor_wait_anim(A31);
    x022_actor_turn_toward(A31, LEADER);
    x022_wait(8);
    x022_actor_turn_toward(LEADER, A31);
    x022_say(A31, PF);
    x022_actor_set_anim(LEADER, 3);
    x022_actor_wait_anim(LEADER);
    sc_actors_to_actor7(ids, 2);
    x022_wait(20);
    x022_actors_face_each_other(A62, LEADER);
    x022_actor_set_anim(LEADER, 3);
    x022_actor_set_anim(A62, 3);
    x022_actor_wait_anim(A62);
    x022_actor_run_script_tgt(A62, LEADER, ATB2_FOLLOW);
    x022_actor_set_speed(LEADER, 0x40000, 0x20000);
    x022_actor_set_speed(A62, 0x40000, 0x20000);
    x022_actor_set_anim(LEADER, 2);
    x022_actor_walk_to(LEADER, 0x4B00000, 0x6300000);
    x022_camera_follow(LEADER, 1);
    x022_wait(30);
    x002_cutscene_end();
    MEM32(ATB2_BATTLE_STATE + 4) = 1;
}

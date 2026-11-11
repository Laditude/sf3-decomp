/* X1BTL323.BIN: battle scene (scene row 26), the third front's camp and the ruins: an opening talk (flag 0xC96)
 * among the force (units 7, 31, 32, 40, 43, 61) and two strangers (62, 63); the ruins' guards (flags 0xC93 when the
 * force holds item 0xEE and was let in, 0xC94 told, 0xC97 the boss's talk); sparks over the gate while it opens;
 * monsters that turn aggressive when their leaders are hurt or down; the ending talk. */
#include "scene.h"

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x100 the leader, +0x101 the front,
                                                         * +0x102 the group, +0x11F the round */
#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say (the fade block's +20) */
#define FADE_LAYERS         MEM32(0x06023AF0)
#define FADE_FRAMES         MEM32(0x06023AF4)
#define CAM_YAW             MEM16(x005_camera_params + 2)
#define FACE_SCRIPT         0x060655FC              /* an actor turning to face another (run_script_tgt) */
#define SPOT_SCRIPT         0x06065610              /* an actor turning to an angle (run_script_arg) */
#define INTRO_SPRITES       0x06062B5C
#define INTRO_ACTORS        0x06062A84
#define GUARD_ACTORS        0x06062C4C
#define SPARK_SCRIPT        0x06062C94
#define LEAVE_SCRIPT        0x06062A20
#define GATE_REGION         MEM8(0x060B885F)        /* the region map at the gate */
#define GATE_ATTR           MEM8(0x060B70BF)        /* its attribute's low byte */
#define AREAS               ((s16 *)0x06064E7C)     /* move areas {x, y, w, h} */

#define s1st_10708          CALLF(FN1ST(0x06010708), void, (void))
#define s1st_callbacks_reset CALLF(FN1ST(0x06010BA8), void, (void))
#define s1st_150CC          CALLF(FN1ST(0x060150CC), void, (void))
#define s1st_150F0          CALLF(FN1ST(0x060150F0), void, (void))
#define x007_object_id_alloc CALLF(0x06054530, s32, (void))      /* X007 slot 4 */
#define x007_unit_obj_slot  CALLF(0x0605453C, u32 *, (s32))      /* X007 slot 5 */
#define x007_unit_vanish    CALLF(0x060545C0, s32, (s32, s32))   /* X007 slot 16 */
#define x007_map_reset      CALLF(0x060545CC, s32, (s32))        /* X007 slot 17 */
#define x011_status_open    CALLF(0x060680E4, s32, (s32, s32))   /* X011 slot 19 */
#define x011_status_close   CALLF(0x060680F0, s32, (s32))        /* X011 slot 20 */
#define gate_object         CALLF(FN(0x0605F468), void, (void))      /* the gate's object (X1BTL316's pair) */

/* the r0 the call leaves (the library's area functions are void) */
#define RECT_UNBLOCK        ((s32 (*)(u16 *, s32, s32, s32, s32))sc_attr_rect_unblock)

void intro(void);
void ending(void);
s32 hdr_16(void);
void sparks_burst(s32 unit);
void spark_task(void);

/* header slot 4, the battle's start: the opening talk once (flag 0xC96), then the battle's files */
ORIG(0x0605E220) s32 hdr_start(void)
{
    if (x002_flag_test(0xC96) == 1)
        return 0;
    x007_map_reset(0);
    x022_load_char_sprites(INTRO_SPRITES, 0x2D0000);
    x022_cutscene_start(INTRO_ACTORS);
    intro();
    x002_flag_set(0xC96);
    s1st_file_load(0x1CE, 0);
    x002_scene_load_files(1);
    s1st_fade_to_black(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_10708();
    s1st_150CC();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    if (x002_flag_test(0x131))
        x002_scene_load_files(12);
    s1st_150F0();
    s1st_load_wait();
    return 0;
}

/* the opening talk: unit 7 walks up, the force gathers and turns, 62 and 63 come in from the north and talk with
 * them (messages from 0x9AD) */
ORIG(0x0605E314) void intro(void)
{
    MEM8(x022_camera_obj() + 93) = 0;
    x022_camera_move(0x4900000, -1, 0x5100000, 0);
    CAM_YAW = 0xF000;
    x005_camera_angles[0] = MEM16(x005_camera_params);
    x005_camera_angles[1] = MEM16(x005_camera_params + 2);
    MEM8(x022_actor_get(32) + 92) = 0;
    MEM8(x022_actor_get(40) + 92) = 0;
    MEM8(x022_actor_get(31) + 92) = 0;
    MEM8(x022_actor_get(43) + 92) = 0;
    MEM8(x022_actor_get(61) + 92) = 0;
    s1st_fade_in(FADE_LAYERS, FADE_FRAMES);
    SAY_MSG = 0x9AD;
    x022_actor_set_speed(7, 0x20000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x4900000, 0x5300000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x4900000, 0x5100000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_turn_to(7, -0x8000);
    x022_wait(10);
    x022_actor_set_speed(32, 0x40000, 0x20000);
    x022_actor_set_speed(40, 0x40000, 0x20000);
    x022_actor_set_speed(31, 0x40000, 0x20000);
    x022_actor_set_speed(43, 0x40000, 0x20000);
    x022_actor_set_speed(61, 0x40000, 0x20000);
    MEM8(x022_actor_get(32) + 92) = 1;
    MEM8(x022_actor_get(40) + 92) = 1;
    MEM8(x022_actor_get(31) + 92) = 1;
    MEM8(x022_actor_get(43) + 92) = 1;
    MEM8(x022_actor_get(61) + 92) = 1;
    x022_actor_walk_to(32, 0x4700000, 0x5300000);
    x022_actor_walk_to(40, 0x4B00000, 0x5300000);
    x022_actor_walk_to(31, 0x4B00000, 0x5100000);
    x022_actor_walk_to(43, 0x4900000, 0x5300000);
    x022_actor_walk_to(61, 0x4700000, 0x5100000);
    x022_wait(10);
    x022_actor_run_script_arg(32, -0x8000, SPOT_SCRIPT);
    x022_actor_run_script_arg(40, -0x8000, SPOT_SCRIPT);
    x022_actor_run_script_arg(31, -0x8000, SPOT_SCRIPT);
    x022_actor_run_script_arg(43, -0x8000, SPOT_SCRIPT);
    x022_actor_run_script_arg(61, -0x8000, SPOT_SCRIPT);
    x022_wait(30);
    x022_actor_boing(43, 1);
    x022_actor_wait_script(43);
    x022_say(43, 0x80);
    x022_wait(10);
    x022_actor_boing(40, 2);
    x022_actor_wait_script(40);
    x022_say(40, 0x80);
    x022_say(63, 0x80);
    x022_camera_set_speed(0xA0000, 0x50000);
    x022_actor_turn_toward(7, 31);
    x022_actor_run_script_tgt(31, 0x10007, FACE_SCRIPT);
    x022_actor_run_script_tgt(40, 0x1002B, FACE_SCRIPT);
    x022_actor_run_script_tgt(43, 0x10028, FACE_SCRIPT);
    x022_wait(30);
    x022_actor_turn_to(7, -0x8000);
    x022_actor_run_script_arg(31, -0x8000, SPOT_SCRIPT);
    x022_actor_run_script_arg(40, -0x8000, SPOT_SCRIPT);
    x022_actor_run_script_arg(43, -0x8000, SPOT_SCRIPT);
    x022_wait(10);
    x022_camera_set_speed(0xA0000, 0x50000);
    x022_camera_rotate(0, 0xFF880000, 80, 0);
    x022_camera_move(0x3300000, -1, 0x2700000, 1);
    x022_camera_wait();
    x022_wait(10);
    x022_say(62, 0x80);
    x022_say(61, 0x80);
    x022_actor_set_pos(62, 0x3300000, 0x2600000);
    x022_actor_set_anim(62, 2);
    x022_actor_walk_to(62, 0x3300000, 0x2700000);
    x022_actor_wait_move(62);
    x022_actor_set_anim(62, 1);
    x022_actor_set_anim(62, 2);
    x022_actor_walk_to(62, 0x3500000, 0x2700000);
    x022_actor_wait_move(62);
    x022_actor_set_anim(62, 1);
    x022_actor_run_script_tgt(62, 0x10007, FACE_SCRIPT);
    x022_actor_set_pos(63, 0x3300000, 0x2600000);
    x022_actor_set_anim(63, 2);
    x022_actor_walk_to(63, 0x3300000, 0x2700000);
    x022_actor_wait_move(63);
    x022_actor_set_anim(63, 1);
    x022_actor_run_script_tgt(63, 0x10007, FACE_SCRIPT);
    x022_wait(20);
    x022_say(7, 0x80);
    x022_camera_set_speed(0xA0000, 0x50000);
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_wait(10);
    x022_actor_boing(63, 1);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_wait(10);
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_wait(10);
    x022_say(32, 0x80);
    x022_camera_set_speed(0xA0000, 0x50000);
    x022_actor_run_script_tgt(62, 0x1003F, FACE_SCRIPT);
    x022_actor_run_script_tgt(63, 0x1003E, FACE_SCRIPT);
    x022_wait(30);
    x022_actor_run_script_tgt(62, 0x10007, FACE_SCRIPT);
    x022_actor_run_script_tgt(63, 0x10007, FACE_SCRIPT);
    x022_wait(20);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_wait(10);
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_wait(10);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_wait(10);
    x022_say(31, 0x80);
    x022_camera_set_speed(0xA0000, 0x50000);
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_wait(10);
    x022_say(7, 0x80);
    x022_camera_set_speed(0xA0000, 0x50000);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_wait(10);
    x022_say(61, 0x80);
    x022_camera_set_speed(0xA0000, 0x50000);
    x022_actor_boing(63, 1);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_wait(10);
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_actor_run_script_tgt(62, 0x1003F, FACE_SCRIPT);
    x022_wait(20);
    x022_say(62, 0x80);
    x022_wait(10);
    x022_actor_boing(63, 1);
    x022_actor_wait_script(63);
    x022_actor_run_script_tgt(63, 0x1003E, FACE_SCRIPT);
    x022_wait(20);
    x022_say(63, 0x80);
    x022_actor_run_script_arg(63, 0, SPOT_SCRIPT);
    x022_wait(10);
    x022_camera_set_speed(0x30000, 0x18000);
    x022_camera_move(0x3300000, -1, 0x3300000, 1);
    x022_actor_set_speed(63, 0x40000, 0x20000);
    x022_actor_set_speed(62, 0x40000, 0x20000);
    x022_actor_set_anim(63, 2);
    x022_actor_walk_to(63, 0x3300000, 0x3300000);
    x022_wait(30);
    x022_actor_run_script_arg(62, -0x4000, SPOT_SCRIPT);
    x022_actor_set_anim(62, 2);
    x022_actor_walk_to(62, 0x3300000, 0x2700000);
    x022_actor_wait_move(62);
    x022_actor_set_anim(62, 1);
    x022_actor_run_script_arg(62, 0, SPOT_SCRIPT);
    x022_actor_set_anim(62, 2);
    x022_actor_walk_to(62, 0x3300000, 0x2D00000);
    x022_actor_wait_move(63);
    x022_actor_set_anim(63, 1);
    x022_actor_wait_move(62);
    x022_actor_set_anim(62, 1);
    x022_wait(10);
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_wait(10);
    x022_actor_boing(63, 1);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_wait(10);
    x022_camera_set_speed(0x80000, 0x40000);
    x022_camera_rotate(0, 0xB40000, 80, 0);
    x022_camera_move(0x4900000, -1, 0x5100000, 1);
    x022_camera_wait();
    x022_wait(40);
    x022_actor_run_script_tgt(31, 0x10007, FACE_SCRIPT);
    x022_wait(20);
    x022_actor_boing(31, 2);
    x022_actor_wait_script(31);
    x022_say(31, 0x80);
    x022_wait(10);
    x022_actor_turn_toward(7, 31);
    x022_wait(20);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(20);
    x022_actor_turn_to(7, -0x8000);
    x022_actor_run_script_arg(31, -0x8000, SPOT_SCRIPT);
    x022_wait(20);
    x022_actor_boing(31, 2);
    x022_actor_wait_script(31);
    x022_say(31, 0x80);
    x022_wait(10);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(20);
}

/* header slot 6, after a unit's action: on the ruins front a character's flag 0x144; on the third front, once the
 * guards let the force in (0xC93) and the ruins were left (0x300) but not yet told (0xC94): the camera on the gate,
 * the sparks, message 0x9DC */
ORIG(0x0605EAFC) s32 hdr_after_action(s32 unit)
{
    if (GS[0x101] == 4 && unit <= 60)
        x002_flag_set(0x144);
    if (GS[0x101] == 3 && x002_flag_test(0xC93) && !x002_flag_test(0xC94) && x002_flag_test(0x300)) {
        x002_cutscene_begin();
        CAM_YAW = 0x4000;
        x022_camera_move(0x3F00000, -1, 0x4300000, 0);
        x022_camera_set_speed(0xC0000, 0x60000);
        x022_camera_wait();
        x002_flag_set(0xC94);
        sparks_burst(unit);
        SAY_MSG = 0x9DC;
        x022_say(-1, 0x80);
        x002_cutscene_end();
    }
    return 0;
}

/* header slot 8, a unit down: a defeated monster may ask to join; after flag 0x250 the boss's talk once (0xC97,
 * messages from 0x9C7, monsters 0x80 and 0x81); a unit at the ruins' entrance moves to the ruins front or, with no
 * room, is out; with nobody left inside, the force leaves (0x300) */
ORIG(0x0605EC00) s32 hdr_unit_down(s32 unit)
{
    s32 e, group;
    u8 *rec;

    sc_join_ask(unit);
    if (x002_flag_test(0x250) == 1 && !x002_flag_test(0xC97)) {
        x002_cutscene_begin();
        SAY_MSG = 0x9C7;
        x022_camera_follow(0x80, 1);
        x022_camera_wait();
        x022_wait(30);
        x022_say(0x80, 0x80);
        x022_wait(10);
        x022_actor_boing(0x80, 1);
        x022_actor_wait_script(0x80);
        x022_say(0x80, 0x80);
        x022_wait(10);
        x022_actor_boing(0x80, 2);
        x022_actor_wait_script(0x80);
        x022_say(0x80, 0x80);
        x022_wait(10);
        x022_actor_boing(0x80, 2);
        x022_actor_wait_script(0x80);
        x022_say(0x80, 0x80);
        x022_wait(10);
        x022_actor_boing(0x81, 1);
        x022_actor_wait_script(0x81);
        x022_say(0x81, 0x80);
        x022_actor_run_script_tgt(0x81, 0x10080, FACE_SCRIPT);
        x022_wait(20);
        x022_actor_boing(0x81, 2);
        x022_actor_wait_script(0x81);
        x022_say(0x81, 0x80);
        x022_actor_run_script_arg(0x81, 0, SPOT_SCRIPT);
        x022_wait(20);
        x022_actor_boing(0x81, 2);
        x022_actor_wait_script(0x81);
        x022_say(0x81, 0x80);
        x022_wait(10);
        x002_flag_set(0xC97);
        x002_cutscene_end();
    }
    e = sc_unit_entrance(unit);
    if (e) {
        group = 4;
        if (GS[0x101] == 4)
            group = GS[0x102];
        group = (s16)x012_unit_move_to_group((s16)unit, (u8)group, (s16)e);
        x007_unit_vanish(unit, 0);
        if (!group) {
            rec = (u8 *)x002_get_unit_record(unit);
            MEM16(rec + 0x82) = 0;
            rec[0x99] = 0;
        }
    }
    if (!sc_ruins_containers()) {
        sc_ruins_leave();
        x002_flag_set(0x300);
    }
    sc_ruins_clear();
    return 0;
}

/* the ending talk: the force gathers around 62 and 63 (messages from 0x9CE), 62 vanishes, the force leaves north
 * and unit 7 last; the screen fades to black */
ORIG(0x0605EE70) void ending(void)
{
    MEM8(x022_camera_obj() + 93) = 0;
    x022_camera_follow(7, 0);
    CAM_YAW = 0x7000;
    x005_camera_angles[0] = MEM16(x005_camera_params);
    x005_camera_angles[1] = MEM16(x005_camera_params + 2);
    s1st_fade_in(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    SAY_MSG = 0x9CE;
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_say_face(62, 0x80, 212);
    x022_wait(10);
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_say_face(62, 0x80, 212);
    x022_wait(10);
    x022_actor_boing(40, 1);
    x022_actor_wait_script(40);
    x022_say(40, 0x80);
    x022_wait(10);
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_say_face(62, 0x80, 212);
    x022_wait(10);
    x022_actor_run_script_tgt(40, 0x1002B, FACE_SCRIPT);
    x022_actor_run_script_tgt(43, 0x10028, FACE_SCRIPT);
    x022_wait(30);
    x022_actor_run_script_arg(40, -0x8000, SPOT_SCRIPT);
    x022_actor_run_script_arg(43, -0x8000, SPOT_SCRIPT);
    x022_wait(20);
    x022_actor_boing(43, 2);
    x022_actor_wait_script(43);
    x022_say(43, 0x80);
    x022_wait(10);
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_say_face(62, 0x80, 212);
    x022_wait(10);
    x022_actor_vanish_fx(62);
    x022_wait(10);
    s1st_sound_cmd(240);
    x022_camera_rotate(0, 0xFFA60000, 60, 0);
    x022_camera_wait();
    x022_wait(60);
    x022_actor_turn_toward(7, 31);
    x022_actor_run_script_tgt(31, 0x10007, FACE_SCRIPT);
    x022_wait(20);
    x022_actor_boing(31, 2);
    x022_actor_wait_script(31);
    x022_say(31, 0x80);
    x022_wait(10);
    x022_actor_boing(7, 1);
    x022_actor_wait_script(7);
    x022_actor_set_anim(7, 4);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_turn_toward(7, 61);
    x022_actor_run_script_tgt(31, 0x1003D, FACE_SCRIPT);
    x022_wait(20);
    x022_actor_boing(31, 1);
    x022_actor_wait_script(31);
    x022_say(31, 0x80);
    x022_wait(10);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_turn_to(7, -0x8000);
    x022_actor_run_script_arg(31, -0x8000, SPOT_SCRIPT);
    x022_actor_run_script_arg(40, -0x8000, SPOT_SCRIPT);
    x022_actor_run_script_arg(43, -0x8000, SPOT_SCRIPT);
    x022_actor_run_script_arg(61, -0x8000, SPOT_SCRIPT);
    x022_wait(20);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_actor_set_speed(32, 0x40000, 0x20000);
    x022_actor_set_speed(31, 0x40000, 0x20000);
    x022_actor_set_speed(40, 0x40000, 0x20000);
    x022_actor_set_speed(43, 0x40000, 0x20000);
    x022_actor_set_speed(61, 0x40000, 0x20000);
    x022_actor_run_script_tgt(32, 0x10007, FACE_SCRIPT);
    x022_actor_run_script_tgt(31, 0x10007, FACE_SCRIPT);
    x022_actor_run_script_tgt(40, 0x10007, FACE_SCRIPT);
    x022_actor_run_script_tgt(43, 0x10007, FACE_SCRIPT);
    x022_actor_run_script_tgt(61, 0x10007, FACE_SCRIPT);
    x022_wait(20);
    x022_actor_walk_to(32, 0x3300000, 0x2D00000);
    x022_actor_walk_to(31, 0x3300000, 0x2D00000);
    x022_actor_walk_to(40, 0x3300000, 0x2D00000);
    x022_actor_walk_to(43, 0x3300000, 0x2D00000);
    x022_actor_walk_to(61, 0x3300000, 0x2D00000);
    x022_wait(10);
    x022_actor_set_pos(32, 0x10000000, 0x10000000);
    x022_actor_set_pos(31, 0x10000000, 0x10000000);
    x022_actor_set_pos(40, 0x10000000, 0x10000000);
    x022_actor_set_pos(43, 0x10000000, 0x10000000);
    x022_actor_set_pos(61, 0x10000000, 0x10000000);
    x022_wait(20);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x3300000, 0x2700000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_run_script(7, 0x6062A20);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x3300000, 0x2500000);
    x022_wait(10);
    s1st_fade_to_black(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
}

/* header slots 10 and 11: once let in (0xC93) but not told (0xC94): the sparks, message 0x9DC */
#define GATE_TOLD(unit) do { \
        if (x002_flag_test(0xC93) && !x002_flag_test(0xC94)) { \
            x002_flag_set(0xC94); \
            sparks_burst(unit); \
            x002_cutscene_begin(); \
            SAY_MSG = 0x9DC; \
            x022_say(-1, 0x80); \
            x002_cutscene_end(); \
        } \
    } while (0)

ORIG(0x0605F2B4) s32 hdr_10(s32 unit)
{
    GATE_TOLD(unit);
    return 0;
}

ORIG(0x0605F32C) s32 hdr_11(s32 unit)
{
    GATE_TOLD(unit);
    return 0;
}

/* header slot 14: message 0x9E1 */
ORIG(0x0605F3AC) s32 hdr_14(void)
{
    x002_cutscene_begin();
    SAY_MSG = 0x9E1;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 15: the leader at the ruins' entrance: message 0x9E3 with the status window closed; the entrance's
 * answer */
ORIG(0x0605F3E8) s32 hdr_leader_at_entrance(s32 unit)
{
    s32 e = sc_unit_entrance(unit);

    if (unit != GS[0x100] || !e)
        return 0;
    x011_status_close(0);
    x002_cutscene_begin();
    SAY_MSG = 0x9E3;
    x022_say(60, 0x80);
    x002_cutscene_end();
    x011_status_open(unit, 0);
    return e;
}

/* header slot 16: on the third front flag 0x144 cleared and the gate's objects (57-59) and cells as the guards'
 * flags say (told: open; let in: half; else shut), then the gate's object */
ORIG(0x0605F494) s32 hdr_16(void)
{
    if (GS[0x101] == 3)
        x002_flag_clear(0x144);
    if (GS[0x101] != 3)
        return 0;
    if (x002_flag_test(0xC94)) {
        MEM8(sc_obj_get(57) + 92) = 3;
        MEM8(sc_obj_get(58) + 92) = 0;
        MEM8(sc_obj_get(59) + 92) = 0;
        GATE_ATTR = 0;
        GATE_REGION = 59;
    } else if (x002_flag_test(0xC93)) {
        MEM8(sc_obj_get(57) + 92) = 0;
        MEM8(sc_obj_get(59) + 92) = 0;
        GATE_ATTR = 2;
        GATE_REGION = 0x6A;
    } else {
        MEM8(sc_obj_get(57) + 92) = 0;
        MEM8(sc_obj_get(58) + 92) = 0;
        GATE_ATTR = 0;
        GATE_REGION = 58;
    }
    gate_object();
    return 0;
}

/* a unit at the guards (region event): without item 0xEE they send it away (0x9DE; not for unit 120); with it, once
 * (0xC93), two guards hop aside and leave, the gate half opens (0x22D, 0x27E, the round kept in flag byte 0x2F8;
 * messages 0x9D9 or 0x9DF, 0x9DA, 0x9E2). The answer is the r0 the last call leaves */
ORIG(0x0605F588) s32 guards_meet(s32 unit)
{
    s32 obj = x007_object_id_alloc(), r;

    if (!sc_force_has_item(0xEE)) {
        if (unit == 120)
            return unit;
        x002_cutscene_begin();
        SAY_MSG = 0x9DE;
        s1st_load_wait();
        x022_say(-1, 0x80);
        return x002_cutscene_end();
    }
    r = x002_flag_test(0xC93);
    if (r)
        return r;
    x002_flag_set(0xC93);
    x002_cutscene_begin();
    x022_portrait_preload(60);
    x022_actors_add(GUARD_ACTORS);
    if (unit != 120) {
        x003_msg_arg_set(unit, 1);
        SAY_MSG = 0x9D9;
        s1st_load_wait();
    } else {
        x022_wait(40, 0x1);
        SAY_MSG = 0x9DF;
    }
    x022_say(-1, 0x80);
    CAM_YAW = 0x9000;
    x022_wait(15);
    x022_camera_move(0x3D00000, -1, 0x4300000, 1);
    SAY_MSG = 0x9DA;
    x022_camera_wait();
    x022_actor_set_speed(obj, 0x80000, 0x40000);
    x022_actor_set_speed(obj + 1, 0x80000, 0x40000);
    x022_actor_walk_to(obj, 0x3D00000, 0x4300000);
    x022_actor_hop(obj, 3);
    x022_actor_walk_to(obj + 1, 0x3D00000, 0x4300000);
    x022_actor_hop(obj + 1, 3);
    x022_wait(10);
    x022_actor_wait_move(obj + 1);
    x022_wait(10);
    x022_say(obj, 0x80);
    x022_actor_set_speed(obj, 0x30000, 0x10000);
    x022_actor_walk_to(obj + 1, 0x3F00000, 0x4300000);
    x022_actor_hop(obj + 1, 2);
    x022_actor_wait_move(obj + 1);
    x022_actor_walk_to(obj, 0x3F00000, 0x4300000);
    GATE_ATTR = 2;
    GATE_REGION = 0x6A;
    MEM8(sc_obj_get(58) + 92) = 3;
    MEM8(sc_obj_get(57) + 92) = 0;
    MEM8(sc_obj_get(59) + 92) = 0;
    x022_actor_walk_to(obj + 1, 0x4000000, 0x4300000);
    x022_actor_hop(obj, 2);
    x022_wait(5);
    x022_actor_wait_move(obj);
    x022_actor_walk_to(obj, 0x4000000, 0x4300000);
    x022_wait(5);
    x022_actor_wait_move(obj);
    x005_obj_free(x022_actor_get(obj + 1));
    *x007_unit_obj_slot(obj + 1) = 0;
    x005_obj_free(x022_actor_get(obj));
    *x007_unit_obj_slot(obj) = 0;
    x022_wait(30);
    SAY_MSG = 0x9E2;
    x022_say(60, 0x80);
    x002_flag_set(0x22D);
    x002_flag_set(0x27E);
    x002_flagbyte_set(0x2F8, GS[0x11F]);
    x022_wait(5);
    return x002_cutscene_end();
}

/* a region event: message 0x9DD */
ORIG(0x0605F884) s32 gate_message(void)
{
    x002_cutscene_begin();
    SAY_MSG = 0x9DD;
    x022_say(-1, 0x80);
    return x002_cutscene_end();
}

/* once let in (0xC93): a second of sparks over the gate, flag 0x22D cleared, the gate as slot 16 sets it */
ORIG(0x0605F924) void sparks_burst(s32 unit)
{
    if (!x002_flag_test(0xC93))
        return;
    s1st_task_add(spark_task, 0x100);
    x002_flag_clear(0x22D);
    hdr_16();
    s1st_wait_frames(60);
    s1st_task_remove(spark_task);
}

/* a random number below 96 (1ST's divide, as the original calls it) */
#define RAND96() (r = s1st_rand16(), r - s1st___sdivsi3(r, 96) * 96)

/* each frame: a spark object (0x1186) at a random place over the gate, now and then its sound */
ORIG(0x0605F980) void spark_task(void)
{
    s32 r, x, y, z;
    u8 *o;

    x = (RAND96() + 0x3D6) << 16;
    y = (RAND96() - 0xF8) << 16;
    z = (RAND96() + 0x3B8) << 16;
    o = (u8 *)x005_obj_create(0x1186, z, y, x);
    if (!o)
        return;
    x005_obj_set_anim(o, 1);
    x005_obj_set_script(o, SPARK_SCRIPT);
    o[93] = 0;
    o[97] = 0;
    o[98] |= 2;
    o[92] |= 0x40;
    if (s1st_rand_n(100) <= 49)
        s1st_sound_cmd(0x223);
}

/* any of monsters 0x80 + from .. 0x80 + to down */
#define ANY_DOWN(from, to) ({ \
        s16 k_; s32 d_ = 0; \
        for (k_ = from; k_ <= to; k_++) \
            if (MEMS16(x002_get_unit_record(k_ + 0x80) + 0x82) <= 0) { \
                d_ = 1; \
                break; \
            } \
        d_; })
#define HURT(u)             ({ u8 *r_ = (u8 *)x002_get_unit_record(u); MEMS16(r_ + 0x82) != MEMS16(r_ + 16); })

/* header slot 19 (AI hook): monsters wake (orders 1) or hold back (15) as their leaders are hurt or down (0x81 hurt
 * sets 0x2F0 for the arrivals); four rounds after the gate half opened, 0x80-0x85 attack when X012 33 (5) allows */
ORIG(0x06061520) s32 hook_ai(s16 unit)
{
    s16 k;

    switch (unit) {
    case 0x81:
        if (HURT(unit)) {
            x012_unit_set_ai_mode(unit, 1);
            x002_flag_set(0x2F0);
        }
        break;
    case 0x84:
    case 0x85:
        if (HURT(0x81))
            x012_unit_set_ai_mode(unit, 15);
        break;
    case 0x89:
        if (ANY_DOWN(14, 16))
            x012_unit_set_ai_mode(unit, 1);
        break;
    case 0x8A:
    case 0x8B:
        if (ANY_DOWN(14, 16))
            x012_unit_set_ai_mode(unit, 15);
        for (k = 10; k <= 11; k++)
            if (HURT(k + 0x80)) {
                x012_unit_set_ai_mode(unit, 1);
                break;
            }
        break;
    case 0x8C:
    case 0x8D:
        if (ANY_DOWN(6, 8))
            x012_unit_set_ai_mode(unit, 1);
        break;
    }
    if ((u16)(unit - 0x80) <= 5 && x002_flag_test(0x22D) &&
        GS[0x11F] - (s16)x002_flagbyte_get(0x2F8) == 4 && !x012_AI(5, 0, 0, 0, 0)) {
        if (unit == 0x81) {
            x012_unit_set_ai_mode(unit, 1);
            x002_flag_set(0x2F0);
        } else
            x012_unit_set_ai_mode(unit, 15);
    }
    return 0;
}

/* header slot 22 (arrival): 0x98 arrives (from off the field) once 0x81 is hurt */
ORIG(0x06061710) s32 hook_arrival(s16 unit)
{
    if (unit != 0x98 || ((u8 *)x002_get_unit_record(unit))[0x98] <= 127)
        return 0;
    return HURT(0x81);
}

/* header slot 27 (after deployment): item 0xEE to drop (flag 0xC94), monster 0xA0's +0x19 = 17. 1 */
ORIG(0x06061794) s32 hook_deployed(void)
{
    sc_monsters_drop(0xEE, 0xC94);
    ((u8 *)x002_get_unit_record(0xA0))[0x19] = 17;
    x002_unit_recalc(0xA0);
    return 1;
}

/* header slot 29 (targeting override) for 0xA1-0xA5: the living 0x9A-0xA0 in its band of columns (5 wide from 10 +
 * 5 k) into list (when given); their count, else -1 */
ORIG(0x060617D8) s32 hook_targets(s16 unit, s32 x, s32 y, s32 h, s32 far, s32 near, s16 *list)
{
    s16 found[74], n = 0, u, k, band;
    u8 *rec;
    s32 cx;

    if (unit > 0xA5 || unit < 0xA1)
        return -1;
    band = unit - 0xA1;
    for (u = 0x9A; u <= 0xA0; u++) {
        rec = (u8 *)x002_get_unit_record(u);
        if (MEMS16(rec + 0x82) <= 0)
            continue;
        cx = rec[0x7C];
        if (cx >= (s16)band * 5 + 10 && cx < (band + 1) * 5 + 10)
            found[n++] = u;
    }
    if (list)
        for (k = 0; k < n; k++)
            list[k] = found[k];
    return n;
}

/* header slot 35 (around a move range), from flag 0x248: 0x86-0x88 on orders 1 keep to two areas, 0x8A-0x8D on
 * orders 3 to a third; the map unblocked again after. The answer is the r0 its last call (or test) leaves */
ORIG(0x060618B0) s32 hook_move_range(s16 unit, u16 *attr, s16 phase)
{
    s32 r = x002_flag_test(0x248);
    s16 k;
    s16 *a;

    if (!r)
        return r;
    if (phase == 0)
        return RECT_UNBLOCK(attr, 0, 0, 64, 64);
    if ((u32)(unit - 0x86) > 7)
        return r;
    if (unit == 0x89)
        return r;               /* (the original leaves its jump table's target, 0x060619A0, in r0: X012 ignores
                                 * the answer before a move range, phase 1, the only way here) */
    if (unit <= 0x88) {
        r = MEM32(x002_get_unit_record(unit) + 0x74) & 15;
        if (r != 1)
            return r;
        sc_attr_rect_block(attr, 0, 0, 64, 64);
        for (k = 0; k <= 1; k++) {
            a = AREAS + 4 * k;
            r = RECT_UNBLOCK(attr, a[0], a[1], a[2], a[3]);
        }
        return r;
    }
    r = MEM32(x002_get_unit_record(unit) + 0x74) & 15;
    if (r != 3)
        return r;
    sc_attr_rect_block(attr, 0, 0, 64, 64);
    return RECT_UNBLOCK(attr, AREAS[8], AREAS[9], AREAS[10], AREAS[11]);
}

/* X1BTL314.BIN: a battle opened by two talks of Julian's group with an ally (actor 61): the first (messages from
 * 0x985) before the battle, with a question to Julian, the second (from 0x993) where Donhort leaves and comes back;
 * monsters wake by flags and rounds. */
#include "scene.h"

#define x007_map_reset          CALLF(0x060545CC, void, (s32))      /* X007 export 17: HUD off, cutscene begun */
#define x022_ask_yes_no         CALLF(0x0607045C, s32, (s32, s32))  /* X022 93: 0 = yes */
#define x022_actor_balloon      CALLF(0x06070474, void, (s32, s32)) /* X022 95: an emote balloon */
#define s1st_hook_reset         CALLF(FN1ST(0x06010708), void, (void))
#define s1st_task_off           CALLF(FN1ST(0x060150CC), void, (void))
#define s1st_callbacks_reset    CALLF(FN1ST(0x06010BA8), void, (void))
#define s1st_dsp_release        CALLF(FN1ST(0x060150F0), void, (void))
#define S314_FADE_MASK          MEM32(0x06023AF0)
#define S314_FADE_FRAMES        MEM32(0x06023AF4)
#define S314_MSG                MEM32(0x06023B04)                    /* the message X022 19 says next */
#define S314_GS                 ((u8 *)MEM32(0x0602A054))            /* the game state: +0x11F the round */
#define S314_PFLAGS             0x80                                 /* portrait: blinking eyes */
#define S314_SPRITES            ((s16 *)0x06062C68)
#define S314_ACTORS             0x06062BA8                           /* the cutscene's actor places */
#define S314_TURN               0x06063088                           /* actor scripts: turn to a target */
#define S314_FACE               0x0606309C                           /*   and turn to an angle */
#define S314_OFF                0x10000000                           /* a position off the map (hidden) */
#define TO(a)                   (0x10000 | (a))                      /* a turn script's target: actor a */

/* Julian (7), Donhort (32), Gracia (31), Kate (40), Isabella (43), the ally (61) */
#define JULIAN  7
#define GRACIA  31
#define DONHORT 32
#define KATE    40
#define ISABELLA 43
#define ALLY    61

void s314_meeting(void);

/* before the battle, once (flag 0xC58): the first talk, then X012 prefetched, the screen faded out and the battle's
 * files loaded (set 12 too with flag 0x131) */
ORIG(0x0605E21C) s32 s314_prologue(void)
{
    if (x002_flag_test(0xC58) == 1)
        return 0;
    x007_map_reset(0);
    x022_load_char_sprites(S314_SPRITES, 0x2D0000);
    x022_cutscene_start(S314_ACTORS);
    s314_meeting();
    x002_flag_set(0xC58);
    s1st_file_load(0x1CE, 0);
    x002_scene_load_files(1);
    s1st_fade_to_black(S314_FADE_MASK, S314_FADE_FRAMES);
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    if (x002_flag_test(0x131))
        x002_scene_load_files(12);
    s1st_dsp_release();
    s1st_load_wait();
    return 0;
}

/* the camera's yaw set and copied to X005's angles, then moved */
#define S314_CAMERA(yaw, x, z, glide)                                   \
    do {                                                                \
        MEM16(x005_camera_params + 2) = (yaw);                          \
        x005_camera_angles[0] = MEMS16(x005_camera_params);             \
        x005_camera_angles[1] = MEMS16(x005_camera_params + 2);         \
        x022_camera_move(x, -1, z, glide);                              \
    } while (0)

/* an actor hops and says the next message */
#define HOP_SAY(a, n)                                                   \
    do {                                                                \
        x022_actor_boing(a, n);                                         \
        x022_actor_wait_script(a);                                      \
        x022_say(a, S314_PFLAGS);                                       \
    } while (0)

/* the first talk: Julian walks up to the group; the ally (61) tells of the way ahead while the camera looks over the
 * map; Gracia asks Julian a question (no: from 0x990 on) */
ORIG(0x0605E310) void s314_meeting(void)
{
    ((u8 *)x022_camera_obj())[93] = 0;
    S314_CAMERA(0x7000, 0x4900000, 0x2D00000, 0);
    S314_MSG = 0x985;
    ((u8 *)x022_actor_get(DONHORT))[92] = 0;
    ((u8 *)x022_actor_get(KATE))[92] = 0;
    ((u8 *)x022_actor_get(GRACIA))[92] = 0;
    ((u8 *)x022_actor_get(ISABELLA))[92] = 0;
    ((u8 *)x022_actor_get(ALLY))[92] = 0;
    x022_actor_set_speed(JULIAN, 0x30000, 0x10000);
    x022_actor_set_anim(JULIAN, 2);
    x022_actor_walk_to(JULIAN, 0x4900000, 0x2D00000);
    x022_wait(10);
    s1st_fade_in(S314_FADE_MASK, S314_FADE_FRAMES);
    x022_actor_wait_move(JULIAN);
    x022_actor_set_anim(JULIAN, 1);
    x022_wait(10);
    x022_actor_set_speed(DONHORT, 0x40000, 0x20000);
    x022_actor_set_speed(KATE, 0x40000, 0x20000);
    x022_actor_set_speed(GRACIA, 0x40000, 0x20000);
    x022_actor_set_speed(ISABELLA, 0x40000, 0x20000);
    x022_actor_set_speed(ALLY, 0x40000, 0x20000);
    ((u8 *)x022_actor_get(DONHORT))[92] = 1;
    ((u8 *)x022_actor_get(KATE))[92] = 1;
    ((u8 *)x022_actor_get(GRACIA))[92] = 1;
    ((u8 *)x022_actor_get(ISABELLA))[92] = 1;
    ((u8 *)x022_actor_get(ALLY))[92] = 1;
    x022_actor_walk_to(DONHORT, 0x4B00000, 0x2B00000);
    x022_actor_walk_to(KATE, 0x4700000, 0x2B00000);
    x022_actor_walk_to(GRACIA, 0x4700000, 0x2D00000);
    x022_actor_walk_to(ISABELLA, 0x4900000, 0x2A00000);
    x022_actor_walk_to(ALLY, 0x4B00000, 0x2D00000);
    x022_wait(10);
    x022_actor_run_script_arg(DONHORT, 0, S314_FACE);
    x022_actor_run_script_arg(KATE, 0, S314_FACE);
    x022_actor_run_script_arg(GRACIA, 0, S314_FACE);
    x022_actor_run_script_arg(ISABELLA, 0, S314_FACE);
    x022_actor_run_script_arg(ALLY, 0, S314_FACE);
    x022_wait(30);
    HOP_SAY(KATE, 2);
    x022_wait(10);
    HOP_SAY(ISABELLA, 2);
    x022_wait(10);
    x022_actor_turn_toward(JULIAN, ALLY);
    x022_actor_run_script_tgt(GRACIA, TO(ALLY), S314_TURN);
    x022_wait(20);
    x022_actor_boing(ALLY, 2);
    x022_actor_wait_script(ALLY);
    x022_actor_run_script_tgt(ALLY, TO(JULIAN), S314_TURN);
    x022_wait(20);
    x022_say(ALLY, S314_PFLAGS);
    x022_wait(10);
    x022_actor_turn_to(JULIAN, 0);
    x022_actor_run_script_arg(DONHORT, 0, S314_FACE);
    x022_actor_run_script_arg(KATE, 0, S314_FACE);
    x022_actor_run_script_arg(GRACIA, 0, S314_FACE);
    x022_actor_run_script_arg(ISABELLA, 0, S314_FACE);
    x022_actor_run_script_arg(ALLY, 0, S314_FACE);
    x022_wait(10);
    x022_camera_rotate(0, 0xFF880000, 50, 0);
    x022_camera_move(0x4300000, 0xFFC00000, 0x4300000, 1);
    x022_wait(50);
    x022_say(DONHORT, S314_PFLAGS);
    x022_wait(10);
    x022_camera_rotate(0, 0xFF970000, 50, 0);
    x022_camera_move(0x3700000, 0xFFC00000, 0x3D00000, 1);
    x022_wait(60);
    x022_say(GRACIA, S314_PFLAGS);
    x022_wait(10);
    x022_camera_rotate(0, 0x3C0000, 30, 0);
    x022_camera_move(0x3700000, 0xFFC00000, 0x3D00000, 1);
    x022_wait(40);
    x022_say(GRACIA, S314_PFLAGS);
    x022_wait(10);
    x022_camera_rotate(0, 0xFF3D0000, 90, 0);
    x022_camera_move(0x4900000, 0, 0x2D00000, 1);
    x022_wait(100);
    x022_actor_turn_toward(JULIAN, ALLY);
    x022_actor_run_script_tgt(DONHORT, TO(ALLY), S314_TURN);
    x022_actor_run_script_tgt(KATE, TO(ALLY), S314_TURN);
    x022_actor_run_script_tgt(GRACIA, TO(ALLY), S314_TURN);
    x022_actor_run_script_tgt(ISABELLA, TO(ALLY), S314_TURN);
    x022_wait(20);
    x022_actor_set_anim(ALLY, 3);
    x022_actor_wait_anim(ALLY);
    x022_wait(10);
    x022_say(ALLY, S314_PFLAGS);
    x022_wait(10);
    HOP_SAY(KATE, 2);
    x022_wait(10);
    x022_actor_set_anim(ALLY, 4);
    x022_actor_wait_anim(ALLY);
    x022_say(ALLY, S314_PFLAGS);
    x022_wait(10);
    x022_actor_boing(GRACIA, 2);
    x022_actor_wait_script(GRACIA);
    x022_actor_turn_toward(JULIAN, GRACIA);
    x022_actor_run_script_tgt(GRACIA, TO(JULIAN), S314_TURN);
    x022_wait(10);
    x022_say_keep(GRACIA, S314_PFLAGS);
    x022_wait(10);
    if (x022_ask_yes_no(JULIAN, 0) == 0) {
        x022_wait(20);
        x022_actor_set_anim(GRACIA, 3);
        x022_actor_wait_anim(GRACIA);
        x022_wait(10);
        x022_say(GRACIA, S314_PFLAGS);
    } else {
        S314_MSG = 0x985 + 11;
        x022_wait(20);
        x022_actor_set_anim(GRACIA, 4);
        x022_actor_wait_anim(GRACIA);
        x022_say(GRACIA, S314_PFLAGS);
    }
    x022_wait(10);
    S314_MSG = 0x991;
    x022_actor_set_anim(JULIAN, 3);
    x022_actor_wait_anim(JULIAN);
    x022_wait(20);
    x022_actor_run_script_tgt(ALLY, TO(JULIAN), S314_TURN);
    x022_wait(10);
    x022_actor_set_anim(ALLY, 3);
    x022_actor_wait_anim(ALLY);
    x022_wait(10);
    x022_say(ALLY, S314_PFLAGS);
    x022_wait(10);
    x022_actor_turn_toward(JULIAN, ALLY);
    x022_actor_run_script_tgt(GRACIA, TO(ALLY), S314_TURN);
    x022_wait(20);
    x022_actor_set_anim(JULIAN, 3);
    x022_actor_set_anim(GRACIA, 3);
    x022_wait(40);
    x022_actor_run_script_tgt(KATE, TO(JULIAN), S314_TURN);
    x022_actor_run_script_tgt(ISABELLA, TO(JULIAN), S314_TURN);
    x022_actor_run_script_tgt(GRACIA, TO(JULIAN), S314_TURN);
    x022_actor_run_script_tgt(DONHORT, TO(JULIAN), S314_TURN);
    x022_actor_set_anim(JULIAN, 2);
    x022_actor_walk_to(JULIAN, 0x4900000, 0x2F00000);
    x022_actor_wait_move(JULIAN);
    x022_actor_set_anim(JULIAN, 1);
    x022_actor_boing(GRACIA, 1);
    x022_actor_wait_script(GRACIA);
    x022_say(GRACIA, S314_PFLAGS);
    x022_wait(10);
    x022_actor_turn_toward(JULIAN, GRACIA);
    x022_wait(10);
    x022_actor_set_anim(JULIAN, 3);
    x022_actor_wait_anim(JULIAN);
    x022_wait(30);
    s1st_fade_to_black(S314_FADE_MASK, S314_FADE_FRAMES);
    s1st_fade_wait();
}

/* the second talk (messages from 0x993; Kate's question to Julian, no: 0x998 on, then 0x999 on): Donhort walks off
 * and back, the ally leaves the map, the group follows Julian out */
ORIG(0x0605E980) void s314_talk2(void)
{
    ((u8 *)x022_camera_obj())[93] = 0;
    S314_CAMERA((s16)0xF000, 0x3500000, 0x5700000, 1);
    S314_MSG = 0x985;
    ((u8 *)x022_camera_obj())[93] = 0;
    s1st_fade_in(S314_FADE_MASK, S314_FADE_FRAMES);
    s1st_fade_wait();
    S314_MSG = 0x993;
    x022_wait(10);
    x022_actor_boing(KATE, 2);
    x022_actor_wait_script(KATE);
    x022_actor_run_script_tgt(KATE, TO(ISABELLA), S314_TURN);
    x022_wait(10);
    x022_say(KATE, S314_PFLAGS);
    x022_wait(10);
    x022_actor_run_script_tgt(ISABELLA, TO(KATE), S314_TURN);
    x022_wait(10);
    x022_actor_boing(ISABELLA, 2);
    x022_actor_wait_script(ISABELLA);
    x022_wait(10);
    x022_wait(10);
    x022_actor_run_script_tgt(GRACIA, TO(ALLY), S314_TURN);
    x022_wait(10);
    HOP_SAY(GRACIA, 2);
    x022_wait(10);
    x022_actor_boing(DONHORT, 1);
    x022_actor_wait_script(DONHORT);
    x022_actor_run_script_tgt(DONHORT, TO(ALLY), S314_TURN);
    x022_wait(10);
    x022_say(DONHORT, S314_PFLAGS);
    x022_wait(10);
    x022_actor_turn_toward(JULIAN, DONHORT);
    x022_actor_run_script_tgt(KATE, TO(DONHORT), S314_TURN);
    x022_actor_run_script_tgt(GRACIA, TO(DONHORT), S314_TURN);
    x022_actor_run_script_tgt(ISABELLA, TO(DONHORT), S314_TURN);
    x022_actor_run_script_tgt(ALLY, TO(DONHORT), S314_TURN);
    x022_wait(20);
    x022_actor_boing(DONHORT, 2);
    x022_actor_wait_script(DONHORT);
    x022_say_keep(DONHORT, S314_PFLAGS);
    x022_wait(10);
    x022_actor_run_script_tgt(ALLY, TO(JULIAN), S314_TURN);
    x022_actor_run_script_tgt(GRACIA, TO(JULIAN), S314_TURN);
    x022_wait(20);
    if (x022_ask_yes_no(JULIAN, 0) == 0) {
        x022_wait(20);
        x022_actor_set_anim(ALLY, 3);
        x022_actor_wait_anim(ALLY);
        x022_wait(10);
        x022_say(ALLY, S314_PFLAGS);
    } else {
        S314_MSG = 0x993 + 5;
        HOP_SAY(ALLY, 2);
    }
    x022_wait(10);
    S314_MSG = 0x999;
    x022_actor_turn_toward(JULIAN, ALLY);
    x022_wait(10);
    x022_actor_set_anim(JULIAN, 3);
    x022_actor_wait_anim(JULIAN);
    x022_wait(20);
    HOP_SAY(DONHORT, 2);
    x022_wait(10);
    x022_actor_run_script_tgt(ALLY, TO(DONHORT), S314_TURN);
    x022_wait(10);
    x022_actor_set_anim(ALLY, 3);
    x022_actor_wait_anim(ALLY);
    x022_wait(10);
    HOP_SAY(ISABELLA, 2);
    x022_wait(10);
    x022_actor_run_script_tgt(DONHORT, TO(ISABELLA), S314_TURN);
    x022_wait(20);
    HOP_SAY(DONHORT, 2);
    x022_wait(10);
    x022_actor_run_script_arg(DONHORT, 0, S314_FACE);
    x022_wait(10);
    x022_actor_set_speed(DONHORT, 0xA0000, 0x50000);
    x022_actor_set_anim(DONHORT, 2);
    x022_actor_walk_to(DONHORT, 0x3800000, 0x7900000);
    x022_wait(20);
    x022_camera_rotate(0, 0xA50000, 60, 0);
    x022_wait(60);
    x022_actor_turn_to(JULIAN, 0);
    x022_actor_run_script_arg(KATE, 0, S314_FACE);
    x022_actor_run_script_arg(GRACIA, 0, S314_FACE);
    x022_actor_run_script_arg(ISABELLA, 0, S314_FACE);
    x022_actor_run_script_arg(ALLY, 0, S314_FACE);
    x022_wait(20);
    HOP_SAY(KATE, 2);
    x022_wait(10);
    HOP_SAY(ALLY, 2);
    x022_wait(10);
    x022_actor_boing(GRACIA, 2);
    x022_actor_wait_script(GRACIA);
    x022_actor_run_script_tgt(GRACIA, TO(ALLY), S314_TURN);
    x022_wait(10);
    x022_say(GRACIA, S314_PFLAGS);
    x022_wait(10);
    x022_actor_balloon(JULIAN, 7);
    x022_wait(30);
    x022_actor_turn_toward(JULIAN, GRACIA);
    x022_wait(20);
    x022_actor_run_script_tgt(GRACIA, TO(JULIAN), S314_TURN);
    x022_wait(20);
    HOP_SAY(GRACIA, 2);
    x022_wait(10);
    x022_actor_balloon(JULIAN, 6);
    x022_wait(30);
    x022_actor_turn_toward(JULIAN, ALLY);
    x022_actor_run_script_tgt(KATE, TO(ALLY), S314_TURN);
    x022_actor_run_script_tgt(GRACIA, TO(ALLY), S314_TURN);
    x022_actor_run_script_tgt(ISABELLA, TO(ALLY), S314_TURN);
    x022_wait(30);
    x022_actor_run_script_tgt(ALLY, TO(GRACIA), S314_TURN);
    x022_wait(20);
    x022_say(ALLY, S314_PFLAGS);
    x022_wait(10);
    HOP_SAY(GRACIA, 2);
    x022_wait(10);
    x022_actor_set_anim(ALLY, 3);
    x022_actor_wait_anim(ALLY);
    x022_wait(10);
    x022_actor_set_anim(GRACIA, 4);
    x022_actor_wait_anim(GRACIA);
    x022_say(GRACIA, S314_PFLAGS);
    x022_wait(10);
    x022_actor_run_script_arg(ALLY, 0, S314_FACE);
    x022_wait(10);
    x022_say(ALLY, S314_PFLAGS);
    x022_wait(10);
    x022_actor_turn_toward(JULIAN, GRACIA);
    x022_actor_run_script_tgt(GRACIA, TO(JULIAN), S314_TURN);
    x022_wait(30);
    x022_actor_turn_toward(JULIAN, ALLY);
    x022_actor_run_script_tgt(GRACIA, TO(ALLY), S314_TURN);
    x022_wait(20);
    x022_say(GRACIA, S314_PFLAGS);
    x022_wait(10);
    x022_actor_run_script_tgt(ALLY, TO(GRACIA), S314_TURN);
    x022_wait(10);
    x022_say(ALLY, S314_PFLAGS);
    x022_wait(10);
    x022_say(DONHORT, S314_PFLAGS);
    x022_wait(10);
    x022_actor_boing(JULIAN, 2);
    x022_actor_boing(KATE, 2);
    x022_actor_boing(GRACIA, 2);
    x022_actor_boing(ISABELLA, 2);
    x022_actor_boing(ALLY, 2);
    x022_wait(20);
    x022_actor_turn_to(JULIAN, 0);
    x022_actor_run_script_arg(KATE, 0, S314_FACE);
    x022_actor_run_script_arg(GRACIA, 0, S314_FACE);
    x022_actor_run_script_arg(ISABELLA, 0, S314_FACE);
    x022_actor_run_script_arg(ALLY, 0, S314_FACE);
    x022_wait(20);
    x022_actor_set_anim(ALLY, 4);
    x022_actor_wait_anim(ALLY);
    x022_say(ALLY, S314_PFLAGS);
    x022_actor_run_script_arg(DONHORT, (s16)0x8000, S314_FACE);
    x022_actor_set_anim(DONHORT, 2);
    x022_actor_walk_to(DONHORT, 0x3900000, 0x5700000);
    x022_actor_wait_move(DONHORT);
    x022_actor_set_anim(DONHORT, 1);
    x022_actor_run_script_tgt(DONHORT, TO(GRACIA), S314_TURN);
    x022_wait(10);
    x022_actor_turn_toward(JULIAN, DONHORT);
    x022_actor_run_script_tgt(KATE, TO(DONHORT), S314_TURN);
    x022_actor_run_script_tgt(GRACIA, TO(DONHORT), S314_TURN);
    x022_actor_run_script_tgt(ISABELLA, TO(DONHORT), S314_TURN);
    x022_actor_run_script_tgt(ALLY, TO(DONHORT), S314_TURN);
    x022_wait(20);
    x022_actor_boing(DONHORT, 2);
    x022_actor_wait_script(DONHORT);
    x022_actor_run_script_tgt(DONHORT, TO(GRACIA), S314_TURN);
    x022_wait(20);
    x022_say(DONHORT, S314_PFLAGS);
    x022_wait(10);
    x022_actor_turn_toward(JULIAN, GRACIA);
    x022_actor_run_script_tgt(GRACIA, TO(JULIAN), S314_TURN);
    x022_wait(30);
    x022_actor_turn_toward(JULIAN, DONHORT);
    x022_actor_run_script_tgt(GRACIA, TO(DONHORT), S314_TURN);
    x022_wait(20);
    x022_actor_set_anim(ALLY, 3);
    x022_actor_wait_anim(ALLY);
    x022_wait(10);
    x022_say(ALLY, S314_PFLAGS);
    x022_wait(10);
    x022_actor_run_script_tgt(KATE, TO(ISABELLA), S314_TURN);
    x022_actor_run_script_tgt(ISABELLA, TO(KATE), S314_TURN);
    x022_actor_turn_toward(JULIAN, GRACIA);
    x022_actor_run_script_tgt(GRACIA, TO(JULIAN), S314_TURN);
    x022_wait(30);
    x022_actor_run_script_tgt(KATE, TO(ALLY), S314_TURN);
    x022_actor_run_script_tgt(ISABELLA, TO(ALLY), S314_TURN);
    x022_actor_turn_toward(JULIAN, ALLY);
    x022_actor_run_script_tgt(GRACIA, TO(ALLY), S314_TURN);
    x022_wait(20);
    HOP_SAY(ISABELLA, 2);
    x022_wait(10);
    HOP_SAY(KATE, 2);
    x022_wait(10);
    x022_actor_boing(DONHORT, 2);
    x022_actor_wait_script(DONHORT);
    x022_actor_run_script_tgt(DONHORT, TO(ALLY), S314_TURN);
    x022_wait(10);
    x022_say(DONHORT, S314_PFLAGS);
    x022_wait(10);
    HOP_SAY(ALLY, 1);
    x022_wait(10);
    x022_actor_run_script_tgt(KATE, TO(ISABELLA), S314_TURN);
    x022_actor_run_script_tgt(ISABELLA, TO(KATE), S314_TURN);
    x022_actor_turn_toward(JULIAN, GRACIA);
    x022_actor_run_script_tgt(GRACIA, TO(JULIAN), S314_TURN);
    x022_wait(30);
    x022_actor_run_script_arg(KATE, 0x4000, S314_FACE);
    x022_actor_run_script_arg(ISABELLA, 0x4000, S314_FACE);
    x022_actor_turn_to(JULIAN, 0x4000);
    x022_actor_run_script_arg(GRACIA, 0x4000, S314_FACE);
    x022_wait(20);
    x022_actor_run_script_tgt(ALLY, TO(DONHORT), S314_TURN);
    x022_wait(10);
    HOP_SAY(ALLY, 2);
    x022_wait(10);
    x022_actor_run_script_arg(ALLY, 0, S314_FACE);
    x022_wait(10);
    x022_actor_set_speed(ALLY, 0x40000, 0x20000);
    x022_actor_set_anim(ALLY, 2);
    x022_actor_walk_to(ALLY, 0x3800000, 0x7100000);
    x022_actor_wait_move(ALLY);
    x022_actor_set_anim(ALLY, 1);
    x022_actor_set_pos(ALLY, S314_OFF, S314_OFF);
    x022_actor_run_script_arg(DONHORT, 0, S314_FACE);
    x022_wait(30);
    x022_actor_run_script_tgt(DONHORT, TO(JULIAN), S314_TURN);
    x022_wait(20);
    HOP_SAY(DONHORT, 2);
    x022_wait(10);
    x022_actor_set_anim(JULIAN, 4);
    x022_actor_wait_anim(JULIAN);
    x022_say(JULIAN, S314_PFLAGS);
    x022_wait(10);
    x022_actor_boing(GRACIA, 2);
    x022_actor_wait_script(GRACIA);
    x022_actor_run_script_tgt(GRACIA, TO(JULIAN), S314_TURN);
    x022_say(GRACIA, S314_PFLAGS);
    x022_wait(10);
    x022_actor_turn_toward(JULIAN, GRACIA);
    x022_wait(20);
    x022_actor_set_anim(JULIAN, 3);
    x022_actor_wait_anim(JULIAN);
    x022_wait(20);
    x022_actor_turn_to(JULIAN, 0);
    x022_camera_move(0x3500000, -1, 0x5700000, 0);
    x022_actor_set_speed(JULIAN, 0x40000, 0x20000);
    x022_actor_set_speed(KATE, 0x40000, 0x20000);
    x022_actor_set_speed(GRACIA, 0x40000, 0x20000);
    x022_actor_set_speed(ISABELLA, 0x40000, 0x20000);
    x022_actor_set_speed(DONHORT, 0x60000, 0x30000);
    x022_actor_walk_to(KATE, 0x3500000, 0x5600000);
    x022_actor_walk_to(GRACIA, 0x3500000, 0x5600000);
    x022_actor_walk_to(ISABELLA, 0x3500000, 0x5600000);
    x022_actor_walk_to(DONHORT, 0x3500000, 0x5600000);
    x022_wait(10);
    x022_actor_set_pos(KATE, S314_OFF, S314_OFF);
    x022_actor_set_pos(GRACIA, S314_OFF, S314_OFF);
    x022_actor_set_pos(ISABELLA, S314_OFF, S314_OFF);
    x022_actor_set_pos(DONHORT, S314_OFF, S314_OFF);
    x022_wait(30);
    x022_actor_set_anim(JULIAN, 2);
    x022_actor_walk_to(JULIAN, 0x3700000, 0x5900000);
    x022_actor_wait_move(JULIAN);
    x022_actor_set_anim(JULIAN, 1);
    x022_actor_set_anim(JULIAN, 2);
    x022_actor_walk_to(JULIAN, 0x3700000, 0x7500000);
    x022_wait(60);
    s1st_fade_to_black(S314_FADE_MASK, S314_FADE_FRAMES);
    s1st_fade_wait();
}

/* the leader says message 0x9B2 */
ORIG(0x0605F3DC) s32 s314_leader_says(void)
{
    x002_cutscene_begin();
    S314_MSG = 0x9B2;
    x022_say(60, S314_PFLAGS);
    x002_cutscene_end();
    return 0;
}

/* the AI hook: a sleeping monster (trigger nibble 0) wakes with its group's flag or after its round: 0x80/0x82/
 * 0x83 flag 0x256 or round 15, 0x81/0x84/0x85 flag 0x255 or round 10, 0x87/0x88 flag 0x252 or round 6, 0x8B/0x8C
 * flag 0x250 or round 3 */
ORIG(0x06060A78) __attribute__((optimize("no-tree-switch-conversion"))) s32 s314_ai(s16 unit)
{
    u32 flag, after;

    switch (unit) {
    case 0x80: case 0x82: case 0x83:
        flag = 0x256;
        after = 14;
        break;
    case 0x81: case 0x84: case 0x85:
        flag = 0x255;
        after = 9;
        break;
    case 0x87: case 0x88:
        flag = 0x252;
        after = 5;
        break;
    case 0x8B: case 0x8C:
        flag = 0x250;
        after = 2;
        break;
    default:
        return 0;
    }
    if (*(u32 *)((u8 *)x002_get_unit_record(unit) + 0x74) & 15)
        return 0;
    if (x002_flag_test(flag) || S314_GS[0x11F] > after)
        x012_unit_set_ai_mode(unit, 1);
    return 0;
}

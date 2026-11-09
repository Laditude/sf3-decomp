/* X1BTL19.BIN: the scene's own code. Header slot 5 plays one of three cutscenes by the entry the scene was entered
 * by (game state +0x12): 4 the arrival (actor 7 meets actors 31 and 61), 5 the force's report (once, flag 0xC56),
 * 6 actor 7 walking out alone; each ends by writing the next exit. Messages are said from X022's message base on. */
#include "scene.h"

#define GS_ENTRY            MEMS16(MEM32(0x0602A054) + 0x12)    /* the game state's scene entry */
#define EXIT_ID             MEM32(MEM32(0x0602A06C) + 4)        /* X002 data 9: the exit to take (a scene change) */
#define FADE_COLOUR         MEM32(0x06023AF0)                   /* X022's fade block: colour, frames, ... */
#define FADE_FRAMES         MEM32(0x06023AF4)
#define SAY_MSG             MEM32(0x06023B04)                   /* the message base x022_say counts on from */
#define CAM_PARAMS          ((s16 *)x005_camera_params)         /* the camera block: pitch, yaw */
#define CAM_ANGLES          x005_camera_angles

#define x022_actor_emote    CALLF(0x06070474, s32, (s32, s32))     /* X022 export 95: a balloon over the actor */
/* the scene's: actors[k] walk to (pos[2k], pos[2k + 1]) (map units) at speed 6/3, turned to yaw, then waited for */
#define btl19_actors_walk   CALLF(FN(0x0605E110), void, (s32 *, s32 *, s32, s32))
#define btl19_actors_to_7   CALLF(FN(0x0605E1E8), void, (s32 *, s32))  /* lib sc_actors_to_actor7 */

#define CAST_ARRIVAL        0x06061918      /* the sprite list x022_load_char_sprites loads for entry 4 */
#define ACTORS_ARRIVAL      0x06061920      /* the actors x022_actors_add places */
#define CAST_REPORT         0x06061A10
#define PLACES_REPORT       0x06061980      /* cutscene_start's actor table */
#define SCRIPT_FOLLOW       0x06061F30      /* an actor following another */
#define SCRIPT_TARGET       0x06061F44
#define SCRIPT_TURN         0x06061F58      /* an actor turned to its +104 angle */
#define FX(n)               ((s32)(n) << 20)    /* map units (16 per tile) as 16.16 */

void btl19_arrival(void);
void btl19_report(void);
void btl19_leave(void);

/* header slot 5: the cutscene of the entry the scene was entered by; 0 */
ORIG(0x0605E0A4) s32 btl19_start(void)
{
    if (GS_ENTRY == 4)
        btl19_arrival();
    if (GS_ENTRY == 5 && !x002_flag_test(0xC56)) {
        btl19_report();
        x002_flag_set(0xC56);
    }
    if (GS_ENTRY == 6)
        btl19_leave();
    return 0;
}

/* entry 4: actor 7 walks in with 62 following, meets 31 and 61 (messages from 0x9D6), 31 and 61 join behind 7 and
 * all walk on; exit 1 */
ORIG(0x0605E250) void btl19_arrival(void)
{
    s32 pos[5], actors[2];

    actors[0] = 31;
    actors[1] = 61;
    pos[0] = 0x6A0;
    pos[1] = 0x390;
    pos[2] = 0x6E0;
    pos[3] = 0x390;
    pos[4] = 0;
    x002_cutscene_begin();
    x022_load_char_sprites(CAST_ARRIVAL, 0x245000);
    FADE_FRAMES = 60;
    MEM8(x022_camera_obj() + 93) = 0;
    CAM_PARAMS[1] = 0xE000;
    CAM_ANGLES[0] = CAM_PARAMS[0];
    CAM_ANGLES[1] = CAM_PARAMS[1];
    s1st_load_wait();
    x022_actors_add(ACTORS_ARRIVAL);
    x022_actor_run_script_tgt(62, 7, SCRIPT_FOLLOW);
    x022_actor_set_speed(7, 0x40000, 0x20000);
    x022_actor_set_speed(62, 0x40000, 0x20000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x73), FX(0x2B));
    s1st_fade_in(FADE_COLOUR, FADE_FRAMES);
    s1st_fade_wait();
    SAY_MSG = 0x9D6;
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x73), FX(0x35));
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x71), FX(0x36));
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x71), FX(0x3B));
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x6B), FX(0x3B));
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_turn_to(7, 0);
    x022_actor_stop(62);
    x022_wait(10);
    x022_actor_turn_to(62, 0);
    btl19_actors_walk(pos, actors, 0, 2);       /* 31 and 61 come up */
    x022_camera_yaw_to(0xCD0000, 80);
    x022_wait(80);
    x022_actor_boing(31, 2);
    x022_actor_wait_script(31);
    x022_say(31, 0x80);
    x022_wait(10);
    x022_actor_set_anim(61, 3);
    x022_say(61, 0x80);
    x022_actor_wait_anim_id(61, 3);
    x022_actor_turn_toward(31, 7);
    x022_say(31, 0x80);
    x022_actor_turn_toward(7, 31);
    x022_actor_emote(7, 7);                     /* "?" */
    x022_wait(20);
    x022_actor_turn_to(31, 0);
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_say(31, 0x80);
    x022_wait(10);
    x022_actors_face_each_other(7, 61);
    x022_wait(20);
    x022_actor_set_speed(31, 0x40000, 0x20000);
    x022_actor_set_anim(31, 2);
    x022_actor_walk_to(31, FX(0x69), FX(0x3C));
    x022_actor_wait_move(31);
    x022_actor_set_anim(31, 1);
    x022_actor_turn_to(31, -0x2000);
    x022_actor_emote(7, 7);
    x022_actor_emote(61, 7);
    x022_wait(16);                              /* 31 looks around */
    x022_actor_turn_to(31, -0x4000);
    x022_wait(16);
    x022_actor_turn_to(31, -0x6000);
    x022_wait(16);
    x022_actor_turn_to(31, -0x4000);
    x022_wait(16);
    x022_actor_turn_to(31, 0);
    x022_wait(16);
    x022_actor_turn_to(31, 0x2000);
    x022_wait(16);
    x022_actor_turn_to(31, 0);
    x022_wait(16);
    x022_actor_boing(31, 2);
    x022_actor_wait_script(31);
    x022_actor_set_anim(31, 4);
    x022_say(31, 0x80);
    x022_actor_wait_anim_id(31, 4);
    x022_actor_turn_toward(7, 31);
    x022_actor_turn_toward(61, 31);
    x022_wait(30);
    x022_actor_boing(31, 1);
    x022_actor_wait_script(31);
    x022_actor_turn_toward(31, 7);
    x022_wait(20);
    x022_actor_set_anim(31, 3);
    x022_say(31, 0x80);
    x022_actor_wait_anim_id(31, 3);
    x022_wait(20);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    btl19_actors_to_7(actors, 2);               /* 31 and 61 go to 7 */
    x022_wait(20);
    x022_actors_face_each_other(62, 7);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(62, 3);
    x022_actor_wait_anim(62);
    CAM_PARAMS[1] = 0;
    x022_wait(10);
    x022_actor_run_script_tgt(62, 7, SCRIPT_FOLLOW);
    x022_actor_set_speed(7, 0x40000, 0x20000);
    x022_actor_set_speed(62, 0x40000, 0x20000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x6C), FX(0x42));
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x6C), FX(0x49));
    x022_wait(20);
    EXIT_ID = 1;
    x002_cutscene_end();
}

/* entry 5: actor 7 arrives, then 32, 40, 31, 43 and 61 run up and report (messages from 0x9E7); they all leave,
 * moved off the map, and 7 walks out; fade to black, exit 5 */
ORIG(0x0605E6EC) void btl19_report(void)
{
    x002_cutscene_begin();
    x022_load_char_sprites(CAST_REPORT, 0x245000);
    s1st_load_wait();
    x022_cutscene_start(PLACES_REPORT);
    SAY_MSG = 0x9E7;
    MEM8(x022_actor_get(32) + 92) = 0;
    MEM8(x022_actor_get(40) + 92) = 0;
    MEM8(x022_actor_get(31) + 92) = 0;
    MEM8(x022_actor_get(43) + 92) = 0;
    MEM8(x022_actor_get(61) + 92) = 0;
    x022_camera_move(FX(0x73), -1, FX(0x59), 0);
    s1st_fade_in(FADE_COLOUR, FADE_FRAMES);
    s1st_fade_wait();
    x022_actor_set_speed(7, 0x30000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x77), FX(0x58));
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_turn_to(7, 0);
    x022_wait(10);
    x022_actor_set_speed(32, 0x60000, 0x30000);
    x022_actor_set_speed(40, 0x60000, 0x30000);
    x022_actor_set_speed(31, 0x40000, 0x20000);
    x022_actor_set_speed(43, 0x60000, 0x30000);
    x022_actor_set_speed(61, 0x40000, 0x20000);
    MEM8(x022_actor_get(32) + 92) = 1;
    MEM8(x022_actor_get(40) + 92) = 1;
    MEM8(x022_actor_get(31) + 92) = 1;
    MEM8(x022_actor_get(43) + 92) = 1;
    MEM8(x022_actor_get(61) + 92) = 1;
    x022_actor_walk_to(32, FX(0x79), FX(0x55));
    x022_actor_walk_to(40, FX(0x75), FX(0x55));
    x022_actor_walk_to(31, FX(0x75), FX(0x57));
    x022_actor_walk_to(43, FX(0x77), FX(0x54));
    x022_actor_walk_to(61, FX(0x79), FX(0x57));
    x022_wait(10);
    x022_actor_run_script_arg(32, 0, SCRIPT_TURN);
    x022_actor_run_script_arg(40, 0, SCRIPT_TURN);
    x022_actor_run_script_arg(31, 0, SCRIPT_TURN);
    x022_actor_run_script_arg(43, 0, SCRIPT_TURN);
    x022_actor_run_script_arg(61, 0, SCRIPT_TURN);
    x022_wait(30);
    x022_actor_run_script_arg(32, -0x4000, SCRIPT_TURN);
    x022_wait(10);
    x022_actor_boing(32, 2);
    x022_actor_wait_script(32);
    x022_say(32, 0x80);
    x022_wait(10);
    x022_actor_turn_to(7, -0x4000);
    x022_actor_run_script_arg(40, -0x4000, SCRIPT_TURN);
    x022_actor_run_script_arg(31, -0x4000, SCRIPT_TURN);
    x022_actor_run_script_arg(43, -0x4000, SCRIPT_TURN);
    x022_actor_run_script_arg(61, -0x4000, SCRIPT_TURN);
    x022_wait(10);
    x022_actor_set_anim(40, 3);
    x022_actor_wait_anim(40);
    x022_wait(10);
    x022_actor_boing(40, 2);
    x022_actor_wait_script(40);
    x022_say(40, 0x80);
    x022_wait(10);
    x022_actor_run_script_tgt(43, 0x10028, SCRIPT_TARGET);     /* 43 turns to 40 */
    x022_wait(10);
    x022_actor_set_anim(43, 3);
    x022_actor_wait_anim(43);
    x022_wait(10);
    x022_actor_boing(43, 2);
    x022_actor_wait_script(43);
    x022_say(43, 0x80);
    x022_wait(10);
    x022_actor_turn_toward(7, 43);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_run_script_tgt(32, 0x1003D, SCRIPT_TARGET);     /* 32 turns to 61 */
    x022_wait(10);
    x022_actor_set_anim(32, 3);
    x022_actor_wait_anim(32);
    x022_say(32, 0x80);
    x022_wait(10);
    x022_actor_turn_to(7, -0x8000);
    x022_actor_run_script_arg(32, -0x4000, SCRIPT_TURN);
    x022_actor_run_script_arg(40, 0x4000, SCRIPT_TURN);
    x022_actor_run_script_arg(31, 0x4000, SCRIPT_TURN);
    x022_actor_run_script_arg(43, 0, SCRIPT_TURN);
    x022_actor_run_script_arg(61, -0x4000, SCRIPT_TURN);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(32, 3);
    x022_actor_set_anim(40, 3);
    x022_actor_set_anim(31, 3);
    x022_actor_set_anim(43, 3);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_wait(10);
    x022_actor_set_speed(32, 0x60000, 0x30000);
    x022_actor_set_speed(40, 0x60000, 0x30000);
    x022_actor_set_speed(31, 0x40000, 0x20000);
    x022_actor_set_speed(43, 0x60000, 0x30000);
    x022_actor_set_speed(61, 0x40000, 0x20000);
    x022_actor_walk_to(32, FX(0x77), FX(0x59));
    x022_actor_walk_to(40, FX(0x77), FX(0x59));
    x022_actor_walk_to(31, FX(0x77), FX(0x59));
    x022_actor_walk_to(43, FX(0x77), FX(0x59));
    x022_actor_walk_to(61, FX(0x77), FX(0x59));
    x022_wait(14);
    x022_actor_set_pos(32, 0x10000000, 0x10000000);   /* off the map */
    x022_actor_set_pos(40, 0x10000000, 0x10000000);
    x022_actor_set_pos(31, 0x10000000, 0x10000000);
    x022_actor_set_pos(43, 0x10000000, 0x10000000);
    x022_actor_set_pos(61, 0x10000000, 0x10000000);
    x022_wait(10);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x77), FX(0x61));
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x71), FX(0x67));
    x022_wait(20);
    s1st_fade_to_black(FADE_COLOUR, FADE_FRAMES);
    s1st_fade_wait();
    EXIT_ID = 5;
    x002_cutscene_end();
}

/* entry 6: actor 7 walks out of the map; fade to black, exit 6 */
ORIG(0x0605EC08) void btl19_leave(void)
{
    x002_cutscene_begin();
    MEM8(x022_camera_obj() + 93) = 0;
    x022_camera_move(FX(0x73), -1, FX(0x59), 0);
    x022_camera_wait();
    s1st_fade_in(FADE_COLOUR, FADE_FRAMES);
    s1st_fade_wait();
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x77), FX(0x58));
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x77), FX(0x61));
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x71), FX(0x67));
    x022_wait(20);
    s1st_fade_to_black(FADE_COLOUR, FADE_FRAMES);
    s1st_fade_wait();
    EXIT_ID = 6;
    x002_cutscene_end();
}

/* X1BTL24.BIN: the scene's own code. Entered by entry 1 the first time (flag 0xC57), a cutscene: actor 7 and the
 * force (32, 40, 31, 43, 61) arrive, talk (messages from 0x9EB on), the scene's two objects 0xDB and 0xD5 play their
 * scripts, and the force walks off north; unless flag 0x52D, actor 53 then comes and paces about alone. Exit 1. */
#include "scene.h"

#define GS_ENTRY            MEMS16(MEM32(0x0602A054) + 0x12)    /* the game state's scene entry */
#define EXIT_ID             MEM32(MEM32(0x0602A06C) + 4)        /* X002 data 9: the exit to take (a scene change) */
#define FADE_COLOUR         MEM32(0x06023AF0)                   /* X022's fade block: colour, frames, ... */
#define FADE_FRAMES         MEM32(0x06023AF4)
#define SAY_MSG             MEM32(0x06023B04)                   /* the message base x022_say counts on from */

#define x022_actor_emote    CALLF(0x06070474, s32, (s32, s32))     /* X022 export 95: a balloon over the actor */

#define CAST                0x06061628      /* the sprite list x022_load_char_sprites loads */
#define PLACES              0x06061580      /* cutscene_start's actor table */
#define SCRIPT_OBJ_DB       0x060614B4      /* scene object 0xDB's script */
#define SCRIPT_OBJ_D5       0x060614E4      /* scene object 0xD5's */
#define SCRIPT_TARGET       0x060619AC      /* an actor turned to the actor in its target flags */
#define SCRIPT_TURN         0x060619C0      /* an actor turned to its +104 angle */
#define FX(n)               ((s32)(n) << 20)    /* map units (16 per tile) as 16.16 */

void btl24_arrival(void);

/* header slot 5: the arrival the first time the scene is entered by entry 1; 0 */
ORIG(0x0605E06C) s32 btl24_start(void)
{
    if (GS_ENTRY == 1 && !x002_flag_test(0xC57)) {
        btl24_arrival();
        x002_flag_set(0xC57);
    }
    return 0;
}

/* the arrival cutscene (see the file's comment); exit 1 */
ORIG(0x0605E0B0) void btl24_arrival(void)
{
    x002_cutscene_begin();
    MEM8(x022_camera_obj() + 93) = 0;
    x022_load_char_sprites(CAST, 0x245000);
    s1st_load_wait();
    x022_cutscene_start(PLACES);
    SAY_MSG = 0x9EB;
    MEM8(x022_actor_get(32) + 92) = 0;
    MEM8(x022_actor_get(40) + 92) = 0;
    MEM8(x022_actor_get(31) + 92) = 0;
    MEM8(x022_actor_get(43) + 92) = 0;
    MEM8(x022_actor_get(61) + 92) = 0;
    MEM8(x022_actor_get(53) + 92) = 0;
    x022_camera_move(FX(0x45), -1, FX(0x59), 0);
    x022_actor_set_speed(7, 0x30000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x45), FX(0x59));
    x022_wait(10);
    s1st_fade_in(FADE_COLOUR, FADE_FRAMES);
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
    x022_actor_walk_to(32, FX(0x47), FX(0x55));
    x022_actor_walk_to(40, FX(0x43), FX(0x55));
    x022_actor_walk_to(31, FX(0x43), FX(0x57));
    x022_actor_walk_to(43, FX(0x45), FX(0x54));
    x022_actor_walk_to(61, FX(0x47), FX(0x57));
    x022_wait(10);
    x022_actor_run_script_arg(32, 0, SCRIPT_TURN);
    x022_actor_run_script_arg(40, 0, SCRIPT_TURN);
    x022_actor_run_script_arg(31, 0, SCRIPT_TURN);
    x022_actor_run_script_arg(43, 0, SCRIPT_TURN);
    x022_actor_run_script_arg(61, 0, SCRIPT_TURN);
    x022_wait(30);
    x022_actor_boing(40, 2);
    x022_actor_wait_script(40);
    x022_say(40, 0x80);
    x022_wait(10);
    x022_camera_rotate(0, -0x780000, 60, 0);
    x022_wait(70);
    x022_actor_run_script_tgt(61, 0x1001F, SCRIPT_TARGET);    /* 61 and 31 face each other */
    x022_actor_run_script_tgt(31, 0x1003D, SCRIPT_TARGET);
    x022_wait(10);
    x022_actor_set_anim(31, 3);
    x022_actor_set_anim(61, 3);
    x022_wait(40);
    x022_actor_run_script_tgt(61, 0x10007, SCRIPT_TARGET);    /* both turn to 7 */
    x022_actor_run_script_tgt(31, 0x10007, SCRIPT_TARGET);
    x022_wait(10);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_camera_move(FX(0x45), -0x700000, FX(0x67), 1);
    x022_camera_rotate(0x80000, -0x230000, 35, 0);
    x022_wait(40);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x45), FX(0x5C));
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_wait(20);
    sc_obj_script(0xDB, SCRIPT_OBJ_DB);
    sc_obj_script(0xD5, SCRIPT_OBJ_D5);
    sc_obj_wait_script(0xD5);
    MEM8(sc_obj_get(0xDB) + 92) = 0;
    MEM8(sc_obj_get(0xD5) + 92) = 0;
    x022_wait(30);
    x022_camera_move(FX(0x45), -0xC00000, FX(0x59), 1);
    x022_camera_rotate(-0x80000, -0x2D0000, 30, 0);
    x022_wait(30);
    x022_actor_turn_to(7, -0x8000);
    x022_wait(10);
    x022_actor_boing(32, 2);
    x022_actor_wait_script(32);
    x022_say(32, 0x80);
    x022_wait(10);
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_actor_boing(31, 2);
    x022_actor_wait_script(31);
    x022_say(31, 0x80);
    x022_wait(10);
    x022_actor_emote(61, 0);                    /* "!" */
    x022_wait(20);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_wait(10);
    x022_actor_run_script_arg(61, -0x8000, SCRIPT_TURN);     /* 61 looks around */
    x022_wait(30);
    x022_actor_run_script_arg(61, -0x4000, SCRIPT_TURN);
    x022_wait(10);
    x022_actor_run_script_arg(61, -0x8000, SCRIPT_TURN);
    x022_wait(2);
    x022_actor_run_script_arg(61, 0x4000, SCRIPT_TURN);
    x022_wait(10);
    x022_actor_run_script_arg(61, -0x8000, SCRIPT_TURN);
    x022_wait(10);
    x022_actor_run_script_tgt(40, 0x1002B, SCRIPT_TARGET);    /* 40 and 43 face each other */
    x022_actor_run_script_tgt(43, 0x10028, SCRIPT_TARGET);
    x022_wait(30);
    x022_actor_run_script_tgt(40, 0x1003D, SCRIPT_TARGET);    /* then 61 */
    x022_actor_run_script_tgt(43, 0x1003D, SCRIPT_TARGET);
    x022_wait(14);
    x022_actor_set_anim(43, 4);
    x022_actor_wait_anim(43);
    x022_say(43, 0x80);
    x022_wait(10);
    x022_actor_set_anim(61, 4);
    x022_actor_wait_anim(61);
    x022_actor_run_script_tgt(61, 0x1002B, SCRIPT_TARGET);
    x022_wait(10);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_run_script_tgt(61, 0x10007, SCRIPT_TARGET);
    x022_wait(10);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_wait(10);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(32, 3);
    x022_actor_set_anim(40, 3);
    x022_actor_set_anim(31, 3);
    x022_actor_set_anim(43, 3);
    x022_actor_set_anim(61, 3);
    x022_wait(20);
    x022_actor_set_speed(7, 0x40000, 0x20000);
    x022_actor_set_speed(32, 0x60000, 0x30000);
    x022_actor_set_speed(40, 0x60000, 0x30000);
    x022_actor_set_speed(31, 0x40000, 0x20000);
    x022_actor_set_speed(43, 0x60000, 0x30000);
    x022_actor_set_speed(61, 0x40000, 0x20000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x45), FX(0x5B));
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_walk_to(32, FX(0x45), FX(0x5B));
    x022_actor_walk_to(40, FX(0x45), FX(0x5B));
    x022_actor_walk_to(31, FX(0x45), FX(0x5B));
    x022_actor_walk_to(43, FX(0x45), FX(0x5B));
    x022_actor_walk_to(61, FX(0x45), FX(0x5B));
    x022_wait(20);
    x022_actor_set_pos(32, 0x10000000, 0x10000000);   /* off the map */
    x022_actor_set_pos(40, 0x10000000, 0x10000000);
    x022_actor_set_pos(31, 0x10000000, 0x10000000);
    x022_actor_set_pos(43, 0x10000000, 0x10000000);
    x022_actor_set_pos(61, 0x10000000, 0x10000000);
    x022_wait(10);
    x022_actor_set_speed(7, 0x40000, 0x20000);
    x022_actor_turn_to(7, 0);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, FX(0x45), FX(0x5F));
    x022_wait(10);
    x022_actor_set_pos(7, 0x10000000, 0x10000000);
    if (!x002_flag_test(0x52D)) {               /* actor 53 comes and paces about */
        x022_wait(30);
        x022_camera_follow(53, 1);
        x022_wait(60);
        MEM8(x022_actor_get(53) + 92) = 1;
        x022_actor_set_anim(53, 2);
        x022_actor_walk_to(53, FX(0x2F), FX(0x55));
        x022_actor_wait_move(53);
        x022_actor_set_anim(53, 1);
        x022_wait(30);
        x022_actor_set_anim(53, 2);
        x022_actor_walk_to(53, FX(0x31), FX(0x59));
        x022_actor_wait_move(53);
        x022_actor_set_anim(53, 1);
        x022_actor_set_anim(53, 2);
        x022_actor_walk_to(53, FX(0x45), FX(0x59));
        x022_actor_wait_move(53);
        x022_actor_set_anim(53, 1);
        x022_wait(30);
        x022_actor_boing(53, 1);
        x022_actor_wait_script(53);
        x022_wait(30);
        x022_actor_run_script_arg(53, 0, SCRIPT_TURN);
        x022_wait(40);
        x022_actor_set_anim(53, 4);
        x022_actor_wait_anim(53);
        x022_wait(40);
        x022_actor_run_script_arg(53, -0x8000, SCRIPT_TURN);
        x022_wait(20);
        x022_actor_set_anim(53, 2);
        x022_actor_walk_to(53, FX(0x45), FX(0x57));
        x022_actor_wait_move(53);
        x022_actor_set_anim(53, 1);
        x022_wait(40);
        x022_actor_set_anim(53, 2);
        x022_actor_walk_to(53, FX(0x45), FX(0x55));
        x022_actor_wait_move(53);
        x022_actor_set_anim(53, 1);
        x022_wait(40);
        x022_actor_boing(53, 2);
        x022_actor_wait_script(53);
        x022_wait(30);
        x022_actor_run_script_arg(53, 0, SCRIPT_TURN);
        x022_wait(30);
        x022_actor_emote(53, 5);                /* "..." */
        x022_wait(40);
        x022_actor_set_anim(53, 3);
        x022_actor_wait_anim(53);
        x022_wait(40);
        x022_actor_set_anim(53, 2);
        x022_actor_walk_to(53, FX(0x45), FX(0x5D));
        x022_actor_wait_move(53);
        x022_actor_set_anim(53, 1);
        x022_wait(60);
        x022_actor_boing(53, 2);
        x022_actor_wait_script(53);
        x022_wait(30);
    }
    s1st_fade_to_black(FADE_COLOUR, FADE_FRAMES);
    s1st_fade_wait();
    EXIT_ID = 1;
    x002_cutscene_end();
}

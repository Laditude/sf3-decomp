/* X1BTL326.BIN: the scene's own code (S3 battle scene; tools/decomp/scenes.py).
 *
 * Three trap floors: each opens when its switch flag (0x251-0x253) is set (flags 0x320, 0x322, 0x324), with the
 * camera over it and its tiles copied in (sc_map_tiles_copy); from the next round it drops (0x321, 0x323, 0x325),
 * and every unit standing on its cells (the lists at 0x060628BC) falls. Unit 0x80 and its two companions (0x81, 0x82)
 * talk in a cutscene (flag 0x326, messages from 0x99E) while sparks rain down (sc_sparks_start and the task below). */
#include "scene.h"

#define B6_GS               ((u8 *)MEM32(0x0602A054))   /* the game state: +0x101 the front, +0x11F the round */
#define B6_SAY_MSG          MEM32(0x06023B04)           /* X022's message base for say */
#define B6_CAM_PITCH        (*(s16 *)(MEM32(0x0603CA80) + 2))   /* X005's camera block (export 32): +2 */
#define B6_ATTR             ((u8 *)0x060B6000)          /* u16 per cell (64 x 64), big-endian: +1 the terrain */
#define B6_ATTR_MAP         ((u16 *)0x060B6000)

#define b6_flag_test        CALLF(0x0602A090, s32, (s32))
#define b6_flag_set         CALLF(0x0602A09C, s32, (s32))
#define b6_flag_clear       CALLF(0x0602A0A8, s32, (s32))
#define b6_unit_record      CALLF(0x0602A084, u8 *, (s32))
#define b6_cut_begin        CALLF(0x0602A330, s32, (void))
#define b6_cut_end          CALLF(0x0602A33C, s32, (void))
#define b6_set_ai_mode      CALLF(0x060701BC, s32, (s32, s32))     /* X012 37 (battle) */
#define b6_actor_emote      CALLF(0x06070474, s32, (s32, s32))     /* X022 95 */
#define b6_actor_sync       CALLF(0x06070480, s32, (s32))          /* X022 96: the actor's unit set on its cell */
#define b6_unit_obj         CALLF(0x0605450C, u8 *, (s32))         /* X007 1: a unit's object */
#define b6_unit_obj_free    CALLF(0x060545D8, void, (s32))         /* X007 18 */
#define b6_mtx_unit_push    CALLF(0x06015676, void, (void))
#define b6_mtx_pop          CALLF(0x06015650, void, (void))
#define b6_rot_x            CALLF(0x06009A64, void, (s32))
#define b6_rot_y            CALLF(0x06009ADC, void, (s32))
#define b6_project          CALLF(FN1ST(0x0600C9F4), s32, (s32 *, s32 *))  /* a point's screen position; its depth */
#define b6_sprite_put       CALLF(FN1ST(0x06005544), void, (u16 *, s32))  /* a sprite command drawn at a depth */
#define b6_calc_point       CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))
#define b6_look_at          CALLF(FN1ST(0x06009BF8), void, (s32 *, s32 *, s32))
#define b6_translate        CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))
#define b6_rand16           CALLF(FN1ST(0x0600E820), s32, (void))
#define b6_rand_n           CALLF(FN1ST(0x060137BC), s32, (s32))
#define b6_task_remove      CALLF(FN1ST(0x06010D14), s32, (void *))
#define b6_obj_create       CALLF(0x0603C918, u8 *, (s32, s32, s32, s32))
#define b6_obj_set_script   CALLF(0x0603C93C, s32, (u8 *, u32))

/* the scene's library code (lib_*.c) */
#define b6_unit_effect      CALLF(FN(0x0605F5DC), void, (s32))         /* sc_unit_effect */
#define b6_map_tiles_set    CALLF(FN(0x06061BB0), void, (const s16 *)) /* sc_map_tiles_set */
#define b6_map_tiles_copy   CALLF(FN(0x06061CC8), void, (s32, s32, s32, s32, s32, s32))   /* sc_map_tiles_copy */
#define b6_join_ask         CALLF(FN(0x06061810), s32, (s32))          /* sc_join_ask */
#define b6_attr_rect_unblock CALLF(FN(0x0606142C), void, (u16 *, s32, s32, s32, s32))
#define b6_attr_rect_block  CALLF(FN(0x060614A4), void, (u16 *, s32, s32, s32, s32))
#define b6_sparks_start     CALLF(FN(0x0605F1B4), s32, (void))         /* lib_scn07.c: sc_sparks_start */

/* data */
#define B6_OPEN_ROUND(k)    MEMS8(0x06062824 + (k))      /* the round each floor (0-2) opened */
#define B6_TRAP_LISTS       ((const s8 *const *)0x060628BC)   /* per floor (1-3): {n, n x (x, y)} */
#define B6_FLOOR1_CELLS     ((const s8 *)0x0606285C)
#define B6_FLOOR2_CELLS     ((const s8 *)0x06062870)
#define B6_FLOOR3_CELLS     ((const s8 *)0x06062898)
#define B6_TALKERS          ((const s32 *)0x060628D0)    /* the three units that say their last words */
#define B6_SCRIPT_TALK      0x060627E4                    /* object scripts */
#define B6_SCRIPT_STAND     0x060627A4
#define B6_SPARK_SCRIPT     0x0606292C
#define B6_SPARK_STATE      MEMS8(0x060654E8)            /* 1 spawning, -1 stopped (-2 meanwhile) */
#define B6_SPARK_CHANCE     MEMS8(0x060654E0)            /* % chance of a new spark, less 1 per spark */
#define B6_SPARK_X          MEMS32(0x060654E4)           /* where sparks start (whole units) */
#define B6_SPARK_Y          MEMS32(0x060654F0)           /* height (up); below it a spark ends */
#define B6_SPARK_Z          MEMS32(0x060654EC)
#define B6_SPARKS           ((u8 *)0x06064C20)           /* 80 sparks of 28 bytes: */
#define SPARK_N             80
#define SPARK_SIZE          28                           /* s32 x, y, z, vx, vy, vz; s8 +24 life; u16 +26 colour */
#define B6_SPARK_CORNERS    ((const s32 *)0x06065500)    /* 4 corners (x, z) */
#define B6_SPARK_SPRITE     ((u16 *)0x060628E0)          /* the sprite command: +6 colour, +12 the corners */
#define B6_CAMERA_POS       ((s32 *)0x06023AE0)
#define B6_CAMERA_AT        ((s32 *)0x06023AD0)
#define B6_CAMERA_ROLL      MEMS16(0x06023A1C)

void floor1_set(void);
void floor2_set(void);
void floor3_set(void);
s32 floor_drop(s32 k);
s32 say_99d(void);
void talker1_words(void);
void talker2_words(void);
void talker3_words(void);
void last_words(void);
void sparks_task(void);
void talk_tiles(void);

/* the opening of floor k: the round kept, a cutscene with the camera over it (sound 0x220) and its tiles */
#define FLOOR_OPEN_CUT(cx, cz, set)                                                                                 \
    do {                                                                                                            \
        b6_cut_begin();                                                                                             \
        x022_camera_move(cx, -1, cz, 1);                                                                            \
        s1st_sound_cmd(0x220);                                                                                      \
        B6_CAM_PITCH = 0x6000;                                                                                      \
        x022_camera_wait();                                                                                         \
        set();                                                                                                      \
        s1st_wait_frames(50);                                                                                       \
    } while (0)

/* header slot 6, each round: a floor whose switch flag (0x251, 0x252, 0x253) is set opens (0x320, 0x322, 0x324);
 * the first two say message 0x99D unless that was said (flag 0x327) */
ORIG(0x0605E224) s32 floors_open(void)
{
    if (b6_flag_test(0x114) && b6_flag_test(0x251) && !b6_flag_test(0x320)) {
        B6_OPEN_ROUND(0) = B6_GS[0x11F] + 1;
        b6_flag_set(0x320);
        FLOOR_OPEN_CUT(0x1900000, 0x1D00000, floor1_set);
        if (!b6_flag_test(0x327))
            say_99d();
        b6_cut_end();
    }
    if (b6_flag_test(0x114) && b6_flag_test(0x252) && !b6_flag_test(0x322)) {
        b6_flag_set(0x322);
        B6_OPEN_ROUND(1) = B6_GS[0x11F] + 1;
        FLOOR_OPEN_CUT(0x1900000, 0x1D00000, floor2_set);
        if (!b6_flag_test(0x327))
            say_99d();
        b6_cut_end();
    }
    if (b6_flag_test(0x114) && b6_flag_test(0x253) && !b6_flag_test(0x324)) {
        B6_OPEN_ROUND(2) = B6_GS[0x11F] + 1;
        b6_flag_set(0x324);
        FLOOR_OPEN_CUT(0x1500000, 0x2B00000, floor3_set);
        b6_cut_end();
    }
    return 0;
}

/* floor k drops once a round has passed since it opened: a cutscene with the camera over it (sound 0x230), its tiles,
 * the units on it fall (a pause after when any did) */
#define FLOOR_DROP(k, sw, open, drop, cx, cz, set)                                                                  \
    do {                                                                                                            \
        if (b6_flag_test(0x114) && b6_flag_test(sw) && B6_OPEN_ROUND(k - 1) < B6_GS[0x11F]                         \
            && !b6_flag_test(drop) && b6_flag_test(open)) {                                                         \
            b6_flag_set(drop);                                                                                      \
            b6_cut_begin();                                                                                         \
            x022_camera_move(cx, -1, cz, 1);                                                                        \
            s1st_sound_cmd(0x230);                                                                                  \
            B6_CAM_PITCH = 0x6000;                                                                                  \
            x022_camera_wait();                                                                                     \
            s1st_wait_frames(50);                                                                                   \
            set();                                                                                                  \
            if (floor_drop(k))                                                                                      \
                s1st_wait_frames(50);                                                                               \
            b6_cut_end();                                                                                           \
        }                                                                                                           \
    } while (0)

/* header slot 8, after an action by `who`: the open floors drop (0x321, 0x323, 0x325), the fallen talkers' last
 * words, then a defeated monster may ask to join */
ORIG(0x0605E424) s32 after_action(s32 who)
{
    FLOOR_DROP(1, 0x251, 0x320, 0x321, 0x1900000, 0x2100000, floor1_set);
    FLOOR_DROP(2, 0x252, 0x322, 0x323, 0x1900000, 0x2100000, floor2_set);
    FLOOR_DROP(3, 0x253, 0x324, 0x325, 0x1500000, 0x2900000, floor3_set);
    last_words();
    b6_join_ask(who);
    return 0;
}

/* header slot 14: the closing words (0x9B7; 0x9B8 after 0x99D, 0x9B9 with floor 3 dropped, 0x9BA after the talk) */
ORIG(0x0605E6A8) s32 battle_end_words(void)
{
    s32 msg = 0x9B7;

    if (b6_flag_test(0x326))
        msg += 3;
    else if (b6_flag_test(0x325))
        msg += 2;
    else if (b6_flag_test(0x327))
        msg += 1;
    b6_cut_begin();
    B6_SAY_MSG = msg;
    x022_say(60, 0x80);
    b6_cut_end();
    return 0;
}

/* header slot 16: every floor's tiles as its flags say (a loaded game), and the talk's tiles */
ORIG(0x0605E724) s32 floors_restore(void)
{
    floor1_set();
    floor2_set();
    floor3_set();
    talk_tiles();
    return 0;
}

/* the cells of a list {n, n x (x, y)} given terrain 1 (the attribute's low byte) */
ORIG(0x0605E778) void cells_terrain1(const s8 *l)
{
    s8 n = *l++, k;

    for (k = 0; k < n; k++, l += 2)
        B6_ATTR[l[1] * 128 + l[0] * 2 + 1] = 1;
}

/* floor 1's tiles: dropped (flags 0x281, 0x284; its cells terrain 1), or open */
ORIG(0x0605E7AC) void floor1_set(void)
{
    if (b6_flag_test(0x321)) {
        b6_flag_set(0x281);
        b6_flag_set(0x284);
        b6_map_tiles_copy(61, 54, 10, 48, 1, 4);
        b6_map_tiles_copy(58, 62, 13, 50, 4, 1);
        cells_terrain1(B6_FLOOR1_CELLS);
    } else if (b6_flag_test(0x320)) {
        b6_map_tiles_copy(59, 54, 10, 48, 1, 4);
        b6_map_tiles_copy(58, 60, 13, 50, 4, 1);
    }
}

/* floor 2's tiles: dropped (flag 0x282 set, 0x284 cleared; its cells terrain 1), or open */
ORIG(0x0605E850) void floor2_set(void)
{
    if (b6_flag_test(0x323)) {
        b6_flag_set(0x282);
        b6_flag_clear(0x284);
        b6_map_tiles_copy(57, 21, 5, 51, 6, 1);
        b6_map_tiles_copy(57, 15, 10, 48, 6, 1);
        b6_map_tiles_copy(61, 1, 18, 47, 1, 1);
        b6_map_tiles_copy(60, 1, 17, 47, 1, 4);
        b6_map_tiles_copy(59, 4, 16, 50, 1, 1);
        b6_map_tiles_copy(61, 7, 15, 50, 1, 6);
        cells_terrain1(B6_FLOOR2_CELLS);
    } else if (b6_flag_test(0x322)) {
        b6_map_tiles_copy(58, 24, 6, 51, 4, 1);
        b6_map_tiles_copy(58, 18, 11, 48, 5, 1);
        b6_map_tiles_copy(56, 1, 18, 47, 1, 1);
        b6_map_tiles_copy(55, 1, 17, 47, 1, 4);
        b6_map_tiles_copy(58, 8, 15, 51, 1, 4);
    }
}

/* floor 3's tiles: dropped (flag 0x283; its cells terrain 1), or open */
ORIG(0x0605E964) void floor3_set(void)
{
    if (b6_flag_test(0x325)) {
        b6_flag_set(0x283);
        b6_map_tiles_copy(8, 1, 10, 41, 1, 2);
        b6_map_tiles_copy(5, 3, 7, 43, 4, 1);
        b6_map_tiles_copy(5, 4, 7, 44, 1, 2);
        b6_map_tiles_copy(2, 6, 4, 46, 4, 1);
        b6_map_tiles_copy(13, 1, 14, 41, 4, 1);
        b6_map_tiles_copy(13, 2, 14, 42, 1, 2);
        cells_terrain1(B6_FLOOR3_CELLS);
    } else if (b6_flag_test(0x324)) {
        b6_map_tiles_copy(24, 1, 10, 41, 1, 2);
        b6_map_tiles_copy(21, 3, 7, 43, 4, 1);
        b6_map_tiles_copy(21, 4, 7, 44, 1, 2);
        b6_map_tiles_copy(18, 6, 4, 46, 4, 1);
        b6_map_tiles_copy(28, 1, 14, 41, 3, 1);
        b6_map_tiles_copy(28, 2, 14, 42, 1, 2);
    }
}

/* after the talk (flag 0x326) tile (20, 38) is 124 */
ORIG(0x0605EA7C) void talk_tiles(void)
{
    s16 l[4];

    l[0] = 124;
    l[1] = 20;
    l[2] = 38;
    l[3] = -1;
    if (b6_flag_test(0x326))
        b6_map_tiles_set(l);
}

/* (x, y) one of a list's cells {n, n x (x, y)}: sound 0x259 and 1 */
ORIG(0x0605EAC0) s32 cell_in_list(const s8 *l, s32 x, s32 y)
{
    s8 n = *l++, k;
    s8 cx, cy;

    for (k = 0; k < n; k++) {
        cx = *l++;
        cy = *l++;
        if (x == cx && y == cy) {
            s1st_sound_cmd(0x259);
            return 1;
        }
    }
    return 0;
}

/* a unit of this front on the field, not a flyer (movement types 5, 6), standing on a cell of floor k: HP 0, its
 * effect, its object freed, off the field (+0x99, +0x98) */
#define FALL(u)                                                                                                     \
    do {                                                                                                            \
        rec = b6_unit_record(u);                                                                                    \
        if (rec[0x98] == B6_GS[0x101] && rec[0x99] && rec[0x51] != 5 && rec[0x51] != 6                             \
            && cell_in_list(l, rec[0x7C], rec[0x7E])) {                                                             \
            *(s16 *)(rec + 0x82) = 0;                                                                               \
            b6_unit_effect(u);                                                                                      \
            b6_unit_obj_free(u);                                                                                    \
            b6_unit_record(u)[0x99] = 0;                                                                            \
            b6_unit_record(u)[0x98] = 0;                                                                            \
            n++;                                                                                                    \
        }                                                                                                           \
    } while (0)

/* floor k (1-3) drops: the units standing on it fall (characters, then monsters); how many */
ORIG(0x0605EB00) s32 floor_drop(s32 k)
{
    const s8 *l = B6_TRAP_LISTS[k];
    u8 *rec;
    s32 u, n = 0;

    for (u = 0; u <= 59; u++)
        FALL(u);
    for (u = 0x80; u <= 0xBB; u++)
        FALL(u);
    return n;
}

/* message 0x99D (flag 0x327) */
ORIG(0x0605EC6C) s32 say_99d(void)
{
    b6_flag_set(0x327);
    B6_SAY_MSG = 0x99D;
    return x022_say(60, 0x80);
}

/* the talk: 0x81 and 0x82 come in and speak with 0x80 (messages from 0x99E), sparks fall (flag 0x326, tile (20, 38)
 * 124), they walk off and the camera goes to actor 7 */
ORIG(0x0605ECA0) void talk(void)
{
    s16 l[4];
    u8 *a;
    s32 z;

    l[0] = 124;
    l[1] = 20;
    l[2] = 38;
    l[3] = -1;
    b6_cut_begin();
    x022_actor_run_script(0x81, B6_SCRIPT_TALK);
    x022_actor_run_script(0x82, B6_SCRIPT_TALK);
    x022_actor_wait_script(0x82);
    x022_actor_set_pos(0x81, 0x2900000, 0x3300000);
    x022_actor_set_pos(0x82, 0x2900000, 0x3300000);
    B6_SAY_MSG = 0x99E;
    x022_say_face(0x82, 0x80, 0xD7);
    B6_CAM_PITCH = 0x5000;
    x022_camera_move(0x1D00000, -1, 0x3100000, 1);
    x022_camera_wait();
    b6_flag_set(0x326);
    B6_SPARK_X = 0x290;
    B6_SPARK_Y = 16;
    B6_SPARK_Z = 0x330;
    s1st_sound_cmd(0x261);
    b6_map_tiles_set(l);
    b6_sparks_start();
    x022_actor_run_script(0x81, B6_SCRIPT_STAND);
    x022_actor_run_script(0x82, B6_SCRIPT_STAND);
    x022_actor_walk_to(0x81, 0x2700000, 0x3500000);
    x022_actor_walk_to(0x82, 0x2700000, 0x3300000);
    x022_actor_wait_move(0x82);
    B6_SPARK_STATE = -1;
    x022_actor_turn_to(0x82, -0x8000);
    x022_actor_turn_to(0x81, -0x8000);
    x022_actor_turn_toward(0x80, 0x81);
    x022_actor_boing(0x80, 2);
    x022_say(0x80, 0x80);
    x022_actor_wait_script(0x80);
    x022_actor_turn_toward(0x81, 0x80);
    x022_actor_turn_toward(0x82, 0x80);
    x022_say(0x82, 0x80);
    x022_actor_boing(0x80, 3);
    x022_say(0x80, 0x80);
    x022_actor_wait_script(0x80);
    x022_actor_boing(0x81, 1);
    x022_say(0x81, 0x80);
    x022_actor_wait_script(0x81);
    x022_say(0x80, 0x80);
    x022_actors_face_each_other(0x81, 0x82);
    x022_wait(20);
    x022_actor_turn_toward(0x81, 0x80);
    x022_actor_turn_toward(0x82, 0x80);
    x022_actor_boing(0x82, 1);
    x022_say(0x82, 0x80);
    x022_actor_wait_script(0x82);
    b6_actor_emote(0x80, 7);
    x022_wait(14);
    x022_say(0x80, 0x80);
    x022_actor_boing(0x81, 1);
    x022_say(0x81, 0x80);
    x022_actor_wait_script(0x81);
    x022_actor_boing(0x82, 1);
    x022_say(0x82, 0x80);
    x022_actor_wait_script(0x82);
    b6_actor_emote(0x80, 7);
    x022_wait(14);
    x022_actor_boing(0x80, 1);
    x022_say(0x80, 0x80);
    x022_actor_wait_script(0x80);
    x022_actor_boing(0x81, 1);
    x022_say(0x81, 0x80);
    x022_actor_wait_script(0x81);
    b6_actor_emote(0x80, 0);
    x022_wait(14);
    x022_say(0x80, 0x80);
    x022_actor_boing(0x82, 1);
    x022_say(0x82, 0x80);
    x022_actor_wait_script(0x82);
    x022_actor_boing(0x81, 1);
    x022_say(0x81, 0x80);
    x022_actor_wait_script(0x81);
    x022_actor_walk_to(0x81, 0x2700000, 0x3300000);
    x022_actor_walk_to(0x82, 0x2500000, 0x3300000);
    x022_actor_wait_move(0x82);
    x022_actor_turn_to(0x81, -0x8000);
    x022_actor_turn_to(0x82, -0x8000);
    x022_actor_boing(0x82, 2);
    x022_actor_wait_script(0x82);
    x022_say(0x82, 0x80);
    x022_actor_boing(0x81, 1);
    x022_say(0x81, 0x80);
    x022_actor_wait_script(0x81);
    b6_actor_sync(0x81);
    b6_actor_sync(0x82);
    a = (u8 *)x022_actor_get(7);
    z = MEM32(a + 20) & 0xFFFF0000;
    a = (u8 *)x022_actor_get(7);
    x022_camera_move(MEM32(a + 12) & 0xFFFF0000, -1, z, 1);
    x022_camera_wait();
    x022_say(60, 0x80);
    b6_cut_end();
}

/* the last words of a talker who has fallen (messages 0x9B0, 0x9B2, 0x9B4: two lines each) */
ORIG(0x0605F020) void talker3_words(void)
{
    B6_SAY_MSG = 0x9B0;
    x022_say(0x82, 0x80);
    x022_say(0x82, 0x80);
}

ORIG(0x0605F05C) void talker2_words(void)
{
    B6_SAY_MSG = 0x9B2;
    x022_say(0x81, 0x80);
    x022_say(0x81, 0x80);
}

ORIG(0x0605F098) void talker1_words(void)
{
    B6_SAY_MSG = 0x9B4;
    x022_say(0x80, 0x80);
    x022_say(0x80, 0x80);
}

/* each talker (0x80-0x82) in the battle and on the field but at 0 HP: the camera to it and its last words */
ORIG(0x0605F0CC) void last_words(void)
{
    s8 k;
    u8 *o, *rec;

    for (k = 0; k <= 2; k++) {
        o = b6_unit_obj(B6_TALKERS[k]);
        rec = b6_unit_record(B6_TALKERS[k]);
        if (!rec[0x98] || !rec[0x99] || *(s16 *)(rec + 0x82))
            continue;
        b6_cut_begin();
        x022_camera_move(MEM32(o + 12) & 0xFFFF0000, -1, MEM32(o + 20) & 0xFFFF0000, 1);
        x022_camera_wait();
        if (k == 1)
            talker2_words();
        else if (k == 0)
            talker1_words();
        else if (k == 2)
            talker3_words();
        b6_cut_end();
    }
}

/* the five spark colours */
#define SPARK_COLOUR(r)     ((r) == 0 ? 0xD314 : (r) == 1 ? 0xFA92 : (r) == 2 ? 0xFFF4 : (r) == 3 ? 0xD2B5 : 0xD7B3)

/* each frame: new sparks (while spawning, each free one by the chance, which falls by one per spark) thrown from
 * the start point; every live spark moved (falling), drawn as a sprite spun at random, ended below the start height
 * or when its life runs out; the task ends once spawning stopped and the last spark is gone */
ORIG(0x0605F238) __attribute__((optimize("no-tree-switch-conversion"))) void sparks_task(void)
{
    s32 buf[2 * 4 + 3], *pt = buf, *tmp = buf + 8;   /* the original's frame: the corners, then the point */
    s32 k, j, r, depth;
    u8 *s;

    if (B6_SPARK_STATE != -1) {
        for (k = 0, s = B6_SPARKS; k < SPARK_N; k++, s += SPARK_SIZE) {
            if ((s8)s[24] != -1)
                continue;
            if (b6_rand_n(100) >= B6_SPARK_CHANCE + 1)
                continue;
            MEMS32(s + 0) = B6_SPARK_X << 16;
            MEMS32(s + 4) = -(B6_SPARK_Y << 16);
            MEMS32(s + 8) = B6_SPARK_Z << 16;
            r = b6_rand16();
            MEMS32(s + 12) = (10 - r % 20) << 16;
            r = b6_rand16();
            MEMS32(s + 16) = -((r % 5 + 10) << 16);
            r = b6_rand16();
            MEMS32(s + 20) = (10 - r % 20) << 16;
            r = b6_rand16();
            s[24] = r % 20 + 20;
            r = b6_rand16() % 5;
            if ((u32)r <= 4)
                MEM16(s + 26) = SPARK_COLOUR(r);
            if (B6_SPARK_CHANCE > 0)
                B6_SPARK_CHANCE = B6_SPARK_CHANCE - 1;
            if (B6_SPARK_CHANCE < 0)
                B6_SPARK_CHANCE = 0;
        }
    }
    for (k = 0, s = B6_SPARKS; k < SPARK_N; k++, s += SPARK_SIZE) {
        if ((s8)s[24] < 0)
            continue;
        MEMS32(s + 0) += MEMS32(s + 12);
        MEMS32(s + 4) += MEMS32(s + 16);
        MEMS32(s + 8) += MEMS32(s + 20);
        MEMS32(s + 16) += 0x10000;
        b6_mtx_unit_push();
        b6_look_at(B6_CAMERA_POS, B6_CAMERA_AT, B6_CAMERA_ROLL);
        for (j = 0; j < 4; j++) {
            b6_mtx_unit_push();
            b6_translate(MEMS32(s + 0), MEMS32(s + 4), MEMS32(s + 8));
            b6_rot_x((s16)b6_rand16());
            b6_rot_y((s16)b6_rand16());
            b6_calc_point(B6_SPARK_CORNERS[2 * j], 0, B6_SPARK_CORNERS[2 * j + 1], tmp);
            b6_mtx_pop();
            depth = b6_project(tmp, &pt[2 * j]);
        }
        b6_mtx_pop();
        for (j = 0; j < 8; j++)
            B6_SPARK_SPRITE[6 + j] = pt[j];
        B6_SPARK_SPRITE[3] = MEM16(s + 26);
        b6_sprite_put(B6_SPARK_SPRITE, depth + 0x800000);
        if (B6_SPARK_STATE == -1)
            B6_SPARK_STATE = -2;
        if (MEMS32(s + 4) > -(B6_SPARK_Y << 16))
            s[24] = 0xFF;
        if ((s8)s[24] >= 0)
            s[24]--;
        if (B6_SPARK_STATE == -2 && (s8)s[24] == -1)
            B6_SPARK_STATE = -1;
    }
    if (B6_SPARK_STATE == -1)
        b6_task_remove(sparks_task);
    if (B6_SPARK_STATE == -2)
        B6_SPARK_STATE = -1;
}

/* now and then (60 in 100) a spark effect object (0x118D) at (0x190, -0x2E, 0x258) with its script; the script call's
 * result (else the roll, or 0 when no object) */
ORIG(0x0605F64C) s32 spark_object(void)
{
    s32 r;
    u8 *o;

    r = b6_rand_n(100);
    if (r > 59)
        return r;
    o = b6_obj_create(0x118D, 0x1900000, 0xFFD20000, 0x2580000);
    if (!o)
        return 0;
    o[93] = 0;
    o[97] = 0;
    o[98] |= 2;
    o[92] |= 0x40;
    MEM32(o + 52) = 0x80000;
    MEM32(o + 56) = 0x10000;
    MEM16(o + 104) = 0;
    return b6_obj_set_script(o, B6_SPARK_SCRIPT);
}

/* header slot 19, the AI's override for unit: sets the AI modes of the guards: 0x88/0x89 order set 2 once floor 2
 * opened, 0x8A/0x8B set 1 while 0x8F is not in reserve, 0x8F the default (15) once 0x8A or 0x8B is down (flag
 * 0x2E0). Never takes over (0) */
ORIG(0x06060FC4) s32 ai_modes(s32 unit)
{
    u8 *rec;

    unit = (s16)unit;
    if (unit == 0x88 || unit == 0x89) {
        if (b6_flag_test(0x322))
            b6_set_ai_mode(unit, 2);
    } else if (unit == 0x8A || unit == 0x8B) {
        rec = b6_unit_record(0x8F);
        if (rec[0x98] <= 0x7F)
            b6_set_ai_mode(unit, 1);
    } else if (unit == 0x8F) {
        if (*(s16 *)(b6_unit_record(0x8A) + 0x82) > 0 && *(s16 *)(b6_unit_record(0x8B) + 0x82) > 0)
            return 0;
        b6_flag_set(0x2E0);
        b6_set_ai_mode(unit, 15);
    }
    return 0;
}

/* header slot 22, arrival kinds 4 and 5: a reserve unit of a floor (0x8C-0x8D floor 1, 0x8E-0x8F 2, 0x90-0x91 3)
 * arrives (1) once its floor dropped */
ORIG(0x06061084) s32 reserve_arrives(s32 unit)
{
    s32 flag;

    unit = (s16)unit;
    if (b6_unit_record(unit)[0x98] <= 0x7F)
        return 0;
    if (unit == 0x8C || unit == 0x8D)
        flag = 0x321;
    else if (unit == 0x8E || unit == 0x8F)
        flag = 0x323;
    else if (unit == 0x90 || unit == 0x91)
        flag = 0x325;
    else
        return 0;
    return b6_flag_test(flag) ? 1 : 0;
}

/* header slot 35, around a move range (phase 1 before, 0 after), with flag 0x248: units 0x83/0x84 in order set 1
 * may only move in (8, 15) 10 x 15, 0x88/0x89 in set 2 in (0, 6) 25 x 23 (the rest blocked); after, all unblocked.
 * The result is not used (X012 ignores it) */
ORIG(0x06061140) void move_area(s32 unit, u16 *attr, s32 phase)
{
    unit = (s16)unit;
    phase = (s16)phase;
    if (!b6_flag_test(0x248))
        return;
    if (!phase) {
        b6_attr_rect_unblock(attr, 0, 0, 64, 64);
    } else if (unit == 0x83 || unit == 0x84) {
        if ((MEM32(b6_unit_record(unit) + 0x74) & 15) == 1) {
            b6_attr_rect_block(attr, 0, 0, 64, 64);
            b6_attr_rect_unblock(attr, 8, 15, 10, 15);
        }
    } else if (unit == 0x88 || unit == 0x89) {
        if ((MEM32(b6_unit_record(unit) + 0x74) & 15) == 2) {
            b6_attr_rect_block(attr, 0, 0, 64, 64);
            b6_attr_rect_unblock(attr, 0, 6, 25, 23);
        }
    }
}

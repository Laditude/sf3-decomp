/* X1BTL309.BIN: battle 9's own code (S3; tools/decomp/scenes.py).
 *
 * The opening cutscene (header slot 4, once: flag 0xC2D): actors 7 and 62 walk in, the force (32, 40, 31, 61, 43)
 * gathers, actor 63 appears and talks, five more figures (64-69) come in one by one, then the battle's files are
 * loaded. The body of the cutscene inside the battle (lib_battle2.c's sc_battle_cutscene), the after-action check of
 * unit 0x90 (messages 0x991-0x992, 62 when she falls), message 0x9A2 (slot 14), units 0x84-0x86's set-up (slot 27),
 * the targeting overrides of units 0x84-0x86 (slots 29, 30: rectangles and rings from tables 0x06063A94-0x06063AE2 by
 * the unit's record +5), the move-range hook (slot 35: units 0x81-0x83 kept in one rectangle while flag 0x248 is set),
 * and the AI of units 0x84-0x8F (header slot 19) with their region helpers.
 *
 * Not functions: 0x060629F4 and 0x06063E04 are data; 0x06060606 is the second push of 0x06060604. The halfwords
 * of 0x06060604's switch table read as pointers made the function finder take 0x06060606 and 0x060605C8 (the
 * tail of a copy of lib_field1.c's sc_scenery_gouraud, whose start 0x06060594 that hid) for starts until 10 Nov
 * 2026 (scenes.py inner_words()). */
#include "scene.h"

#define s1st_hook_reset     CALLF(FN1ST(0x06010708), void, (void))
#define s1st_task_off       CALLF(FN1ST(0x060150CC), void, (void))
#define s1st_callbacks_reset CALLF(FN1ST(0x06010BA8), void, (void))
#define s1st_dsp_release    CALLF(FN1ST(0x060150F0), void, (void))
#define x007_e17            CALLF(0x060545CC, void, (s32))         /* X007 export 17 */
#define x012_weapon_range   CALLF(0x060702C4, s32, (s32, s16 *, s16 *))   /* X012 export 59 */
#define x012_attack_cell    CALLF(0x060700F0, s32, (s32, s32, s32, s32, s32, s16 *, s16 *, u16 *, u16 *))  /* 20 */
#define x012_region_check   CALLF(0x0607018C, s32, (s32, s16 *, s16 *, s16 *, s16 *))   /* X012 export 33 */
#define x012_block_hostiles CALLF(0x06070378, void, (u16 *, s32, s32))   /* X012 export 74 */
#define s1st_hex_cells      CALLF(FN1ST(0x0600D2B4), void, (u32, s32))    /* eight hex digits into text cells (value, cell) */

#define FADE_LAYERS         MEM32(0x06023AF0)      /* the scene system's fade layers and length */
#define FADE_FRAMES         MEM32(0x06023AF4)
#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say */
#define CAM_BLOCK           (*(s16 **)0x0603CA80)   /* X005 export 32: the camera block (+0 pitch, +2 yaw) */
#define CAM_ANGLES          (*(s16 **)0x0603CA20)   /* X005 export 24: the view angles */
#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state */
#define ATTR_MAP            ((u16 *)0x060B6000)
#define REC(unit)           ((u8 *)x002_get_unit_record(unit))

/* in-file data */
#define INTRO_ACTORS        0x06062764          /* the opening's actor table */
#define INTRO_SPRITES       0x060628CC          /* its sprite list */
#define SCR_FALL_IN         0x06064260          /* a script run with an angle */
#define SCR_FACE            0x0606424C          /* a script run toward an actor */
#define SCR_63_IN           0x060646F8          /* actor 63's entrance and exit */
#define SCR_63_OUT          0x06064694
#define SCR_RUN_IN          0x060626D8          /* figures 64-69 running in */
#define RECTS_84            ((s16 *)0x06063A94) /* {x, y, w, h} by record +5 / 2 (even +5) */
#define CELLS_84            ((s16 *)0x06063AB4) /* {x, y} (odd +5) */
#define RECTS_85            ((s16 *)0x06063AC4)
#define CELLS_85            ((s16 *)0x06063AD4)
#define RECT_86             ((s16 *)0x06063ADC)

/* the library's functions these call */
void sc_unit_effect(s32 unit);
s32 sc_join_ask(s32 who);
u32 sc_obj_stop_at(s32 id, s32 x, s32 z);
s32 sc_units_in_rect(s32 unit, s32 x, s32 y, s32 w, s32 h, s16 *out, u8 *range, s32 occ, s32 mark, s32 clear);
s32 sc_ring_units(s32 unit, s32 x, s32 y, s32 far, s32 near, s16 *out, u8 *range);
u16 sc_cell16(s32 x, s32 y, s16 *t);
void sc_ai_follow_leader(s32 unit);
void sc_attr_block(u16 *attr, s32 x, s32 y);
void sc_attr_rect_unblock(u16 *attr, s32 x, s32 y, s32 w, s32 h);

void btl309_intro_body(void);
s32 btl309_ai_units(s32 unit, s16 *list, s16 *out, s32 n, u16 *cost);
s32 btl309_reach_a(s32 unit, u16 *cost, u16 *attr);
s32 btl309_reach_b(s32 unit, u16 *cost, u16 *attr);
s32 btl309_reach_c(s32 unit, u16 *cost, u16 *attr);
s32 btl309_reach_d(s32 unit, u16 *cost, u16 *attr);
void btl309_states(u16 *cost, u16 *attr);
void btl309_drop_outside(s32 unit, s32 ra, s32 rb, s16 *list, s16 *out, s32 n);

/* header slot 4: the opening, once (flag 0xC2D): the cutscene, then the battle's files (0x1CE, the map, the
 * characters when flag 0x131) and the scene system reset */
ORIG(0x0605E28C) s32 btl309_intro(void)
{
    if (x002_flag_test(0xC2D) == 1)
        return 0;
    x007_e17(0);
    x022_load_char_sprites(INTRO_SPRITES, 0x002D0000);
    x022_cutscene_start(INTRO_ACTORS);
    btl309_intro_body();
    x002_flag_set(0xC2D);
    s1st_file_load(0x1CE, 0);
    x002_scene_load_files(1);
    s1st_fade_to_black(FADE_LAYERS, FADE_FRAMES);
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

/* the opening (messages from 0x985): actors 7 and 62 walk to the front line, the force talks, actor 63 appears,
 * figures 64-69 run in one by one, actor 63 leaves */
ORIG(0x0605E380) void btl309_intro_body(void)
{
    ((u8 *)x022_camera_obj())[93] = 0;
    x022_camera_follow(7, 0);
    CAM_BLOCK[1] = 0x7000;
    CAM_ANGLES[0] = CAM_BLOCK[0];
    CAM_ANGLES[1] = CAM_BLOCK[1];
    x022_camera_move(0x03900000, 0xFF400000, 0x02500000, 1);
    ((u8 *)x022_actor_get(32))[92] = 0;
    ((u8 *)x022_actor_get(40))[92] = 0;
    ((u8 *)x022_actor_get(31))[92] = 0;
    ((u8 *)x022_actor_get(61))[92] = 0;
    ((u8 *)x022_actor_get(43))[92] = 0;
    ((u8 *)x022_actor_get(64))[92] = 0;
    ((u8 *)x022_actor_get(65))[92] = 0;
    ((u8 *)x022_actor_get(66))[92] = 0;
    ((u8 *)x022_actor_get(67))[92] = 0;
    ((u8 *)x022_actor_get(68))[92] = 0;
    ((u8 *)x022_actor_get(69))[92] = 0;
    x022_actor_set_speed(7, 0x30000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x04300000, 0x02B00000);
    x022_wait(24);
    x022_actor_set_speed(62, 0x30000, 0x10000);
    x022_actor_set_anim(62, 2);
    x022_actor_walk_to(62, 0x04300000, 0x02900000);
    s1st_fade_in(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    x022_camera_set_speed(0x30000, 0x18000);
    x022_camera_move(0x04300000, 0xFF400000, 0x02F00000, 1);
    x022_camera_wait();
    x022_wait(10);
    SAY_MSG = 0x985;
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_turn_to(7, 0);
    x022_actor_wait_move(62);
    x022_actor_set_anim(62, 1);
    x022_actor_turn_to(62, 0);
    x022_wait(10);
    x022_say(63, 0x80);
    x022_actor_boing(7, 2);
    x022_actor_wait_script(7);
    x022_wait(10);
    x022_actor_set_speed(32, 0x40000, 0x20000);
    x022_actor_set_speed(40, 0x40000, 0x20000);
    x022_actor_set_speed(31, 0x40000, 0x20000);
    x022_actor_set_speed(61, 0x40000, 0x20000);
    x022_actor_set_speed(43, 0x40000, 0x20000);
    ((u8 *)x022_actor_get(32))[92] = 1;
    ((u8 *)x022_actor_get(40))[92] = 1;
    ((u8 *)x022_actor_get(31))[92] = 1;
    ((u8 *)x022_actor_get(61))[92] = 1;
    ((u8 *)x022_actor_get(43))[92] = 1;
    x022_actor_walk_to(32, 0x04500000, 0x02900000);
    x022_actor_walk_to(40, 0x04100000, 0x02900000);
    x022_actor_walk_to(31, 0x04100000, 0x02B00000);
    x022_actor_walk_to(61, 0x04500000, 0x02B00000);
    x022_actor_walk_to(43, 0x03F00000, 0x02900000);
    x022_wait(10);
    x022_actor_run_script_arg(32, 0, SCR_FALL_IN);
    x022_actor_run_script_arg(40, 0, SCR_FALL_IN);
    x022_actor_run_script_arg(31, 0, SCR_FALL_IN);
    x022_actor_run_script_arg(61, 0, SCR_FALL_IN);
    x022_actor_run_script_arg(62, 0, SCR_FALL_IN);
    x022_actor_run_script_arg(43, 0, SCR_FALL_IN);
    x022_wait(20);
    x022_actor_set_pos(63, 0x04300000, 0x03300000);
    x022_actor_run_script(63, SCR_63_IN);
    x022_wait(30);
    x022_actor_boing(7, 2);
    x022_actor_boing(32, 2);
    x022_actor_boing(40, 2);
    x022_actor_boing(31, 2);
    x022_actor_boing(61, 2);
    x022_actor_boing(62, 2);
    x022_actor_boing(43, 2);
    x022_wait(20);
    x022_actor_boing(40, 2);
    x022_actor_wait_script(40);
    x022_say(40, 0x80);
    x022_wait(10);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_wait(10);
    x022_actor_boing(32, 2);
    x022_actor_wait_script(32);
    x022_say(32, 0x80);
    x022_wait(10);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_wait(10);
    x022_actor_turn_toward(7, 31);
    x022_actor_turn_toward(31, 7);
    x022_actor_run_script_tgt(40, 0x1002B, SCR_FACE);
    x022_actor_run_script_tgt(43, 0x10028, SCR_FACE);
    x022_actor_run_script_tgt(32, 0x1003D, SCR_FACE);
    x022_actor_turn_toward(61, 32);
    x022_wait(30);
    x022_actor_turn_to(7, 0);
    x022_actor_run_script_arg(32, 0, SCR_FALL_IN);
    x022_actor_run_script_arg(40, 0, SCR_FALL_IN);
    x022_actor_run_script_arg(31, 0, SCR_FALL_IN);
    x022_actor_run_script_arg(61, 0, SCR_FALL_IN);
    x022_actor_run_script_arg(62, 0, SCR_FALL_IN);
    x022_actor_run_script_arg(43, 0, SCR_FALL_IN);
    x022_wait(10);
    x022_actor_run_script_arg(63, 0, SCR_FALL_IN);
    x022_wait(10);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_wait(10);
    x022_camera_set_speed(0x80000, 0x40000);
    x022_camera_rotate(0, 0xFF790000, 45, 0);
    x022_camera_move(0x03F00000, 0xFF400000, 0x04300000, 1);
    x022_camera_wait();
    x022_wait(10);
    x022_actor_set_speed(64, 0xA0000, 0x50000);
    ((u8 *)x022_actor_get(64))[92] = 1;
    x022_actor_run_script(64, SCR_RUN_IN);
    x022_actor_wait_script(64);
    x022_actor_set_speed(65, 0xA0000, 0x50000);
    ((u8 *)x022_actor_get(65))[92] = 1;
    x022_actor_run_script(65, SCR_RUN_IN);
    x022_actor_wait_script(65);
    x022_wait(30);
    x022_camera_move(0x04700000, 0xFF400000, 0x04300000, 1);
    x022_camera_wait();
    x022_wait(10);
    x022_actor_set_speed(66, 0xA0000, 0x50000);
    ((u8 *)x022_actor_get(66))[92] = 1;
    x022_actor_run_script(66, SCR_RUN_IN);
    x022_actor_wait_script(66);
    x022_actor_set_speed(67, 0xA0000, 0x50000);
    ((u8 *)x022_actor_get(67))[92] = 1;
    x022_actor_run_script(67, SCR_RUN_IN);
    x022_actor_wait_script(67);
    x022_wait(30);
    x022_say(43, 0x80);
    x022_wait(10);
    x022_camera_rotate(0, 0xFFD30000, 30, 0);
    x022_camera_move(0x04D00000, 0xFF400000, 0x04900000, 1);
    x022_camera_wait();
    x022_wait(10);
    x022_actor_set_speed(68, 0xA0000, 0x50000);
    ((u8 *)x022_actor_get(68))[92] = 1;
    x022_actor_run_script(68, SCR_RUN_IN);
    x022_actor_wait_script(68);
    x022_wait(30);
    x022_camera_rotate(0, 0x005A0000, 60, 0);
    x022_camera_move(0x03B00000, 0xFF400000, 0x04B00000, 1);
    x022_camera_wait();
    x022_wait(10);
    x022_actor_set_speed(69, 0xA0000, 0x50000);
    ((u8 *)x022_actor_get(69))[92] = 1;
    x022_actor_run_script(69, SCR_RUN_IN);
    x022_actor_wait_script(69);
    x022_wait(30);
    x022_say(62, 0x80);
    x022_wait(10);
    x022_camera_rotate(0, 0x005A0000, 60, 0);
    x022_camera_move(0x04300000, 0xFF400000, 0x02F00000, 1);
    x022_camera_wait();
    x022_wait(20);
    x022_actor_run_script_arg(63, -0x8000, SCR_FALL_IN);
    x022_wait(10);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_wait(10);
    x022_actor_run_script(63, SCR_63_OUT);
    x022_wait(30);
    x022_actor_set_pos(63, 0x10000000, 0x10000000);
    x022_wait(10);
    x022_actor_turn_toward(31, 7);
    x022_wait(10);
    x022_actor_boing(31, 2);
    x022_actor_wait_script(31);
    x022_say(31, 0x80);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_wait(10);
    x022_actor_turn_toward(61, 62);
    x022_wait(10);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_wait(20);
    x022_actor_turn_toward(61, 7);
    x022_wait(10);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(20);
}

/* after-action check: unit 0x90 (character byte 118) down: flag 0xC1F, she reacts and fades out (message 0x991,
 * then 0x992 from actor 61), 62; else the join question (lib_battle1.c's sc_join_ask), 0 */
ORIG(0x0605EB80) s32 btl309_after_action(s32 who)
{
    if (MON_LEGACY(REC(0x90)) != 118 || *(s16 *)(REC(0x90) + 0x82) != 0) {
        sc_join_ask(who);
        return 0;
    }
    x002_flag_set(0xC1F);
    x002_cutscene_begin();
    SAY_MSG = 0x991;
    x022_actor_boing(0x90, 2);
    x022_actor_wait_script(0x90);
    x022_say(0x90, 0x80);
    x022_wait(10);
    sc_unit_effect(0x90);
    x022_wait(10);
    SAY_MSG = 0x992;
    x022_say(61, 0x80);
    x022_wait(10);
    x002_cutscene_end();
    return 62;
}

/* the cutscene inside the battle (messages from 0x994): actor 63 speaks to the force and vanishes, the force talks
 * it over and leaves, actors 7 and 62 walk off, fade to black */
ORIG(0x0605ECD0) void btl309_cut_body(void)
{
    ((u8 *)x022_camera_obj())[93] = 0;
    x022_camera_follow(7, 0);
    CAM_BLOCK[1] = 0;
    CAM_ANGLES[0] = CAM_BLOCK[0];
    CAM_ANGLES[1] = CAM_BLOCK[1];
    x022_camera_move(0x03D00000, 0xFF400000, 0x05900000, 1);
    s1st_fade_in(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    SAY_MSG = 0x994;
    x022_wait(30);
    x022_actor_run_script_tgt(63, 0x10007, SCR_FACE);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_say_face(63, 0x80, 0xDE);
    x022_wait(10);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_say_face(63, 0x80, 0xDE);
    x022_wait(10);
    x022_actor_boing(63, 2);
    x022_actor_wait_script(63);
    x022_actor_vanish_fx(63);
    x022_wait(20);
    x022_actor_boing(32, 2);
    x022_actor_wait_script(32);
    x022_say(32, 0x80);
    x022_wait(10);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_actor_turn_toward(61, 7);
    x022_wait(10);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_turn_toward(7, 31);
    x022_actor_turn_toward(31, 7);
    x022_wait(30);
    x022_actor_turn_toward(7, 61);
    x022_actor_turn_toward(31, 61);
    x022_actor_run_script_tgt(32, 0x1003D, SCR_FACE);
    x022_actor_run_script_tgt(40, 0x1003D, SCR_FACE);
    x022_actor_run_script_tgt(62, 0x1003D, SCR_FACE);
    x022_wait(20);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_boing(7, 2);
    x022_actor_boing(31, 2);
    x022_actor_boing(40, 2);
    x022_actor_boing(32, 2);
    x022_actor_boing(62, 2);
    x022_wait(20);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_set_anim(31, 4);
    x022_actor_wait_anim(31);
    x022_say(31, 0x80);
    x022_wait(10);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_wait(10);
    x022_actor_run_script_tgt(32, 0x10007, SCR_FACE);
    x022_actor_run_script_tgt(40, 0x10007, SCR_FACE);
    x022_actor_run_script_tgt(31, 0x10007, SCR_FACE);
    x022_actor_run_script_tgt(61, 0x10007, SCR_FACE);
    x022_wait(10);
    x022_actor_boing(32, 2);
    x022_actor_boing(40, 2);
    x022_actor_boing(31, 2);
    x022_actor_boing(61, 2);
    x022_wait(20);
    x022_actor_set_anim(7, 3);
    x022_wait(20);
    x022_actor_set_speed(32, 0x60000, 0x30000);
    x022_actor_set_speed(40, 0x40000, 0x20000);
    x022_actor_set_speed(31, 0x40000, 0x20000);
    x022_actor_set_speed(61, 0x40000, 0x20000);
    x022_actor_walk_to(32, 0x03D00000, 0x05900000);
    x022_actor_walk_to(40, 0x03D00000, 0x05900000);
    x022_actor_walk_to(31, 0x03D00000, 0x05900000);
    x022_actor_walk_to(61, 0x03D00000, 0x05900000);
    x022_wait(14);
    x022_actor_set_pos(32, 0x10000000, 0x10000000);
    x022_actor_set_pos(40, 0x10000000, 0x10000000);
    x022_actor_set_pos(31, 0x10000000, 0x10000000);
    x022_actor_set_pos(61, 0x10000000, 0x10000000);
    x022_wait(10);
    x022_actor_set_speed(7, 0x30000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x04100000, 0x06100000);
    x022_wait(14);
    x022_actor_set_speed(62, 0x30000, 0x10000);
    x022_actor_set_anim(62, 2);
    x022_actor_walk_to(62, 0x04100000, 0x05F00000);
    x022_wait(20);
    s1st_fade_to_black(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
}

/* header slot 14: message 0x9A2 from actor 60 */
ORIG(0x0605F078) s32 btl309_say_9a2(void)
{
    x002_cutscene_begin();
    SAY_MSG = 0x9A2;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 16: scene object -2 stopped far away */
ORIG(0x0605F0B8) s32 btl309_slot16(void)
{
    sc_obj_stop_at(-2, 0x10000000, 0x10000000);
    return 0;
}

/* the unit's move toward cell k of the table: ctx -1, -1 when it stands there, else its range and the path to it
 * (export 28 with all six of x012_path_to's arguments, the maps the fifth and sixth on the stack as the original
 * pushes them at 0x06060834 and the three other calls; 26 Nov 2026: the C passed four and x012_cost_at read the
 * caller's stack words as the cost map, SF3PC's P5 story run, request 17) */
#define GO_TO_CELL(cells, k)                                                                                        \
    do {                                                                                                            \
        u8 *r_ = REC(unit);                                                                                         \
        if (r_[124] == cells[(k) * 2] && r_[126] == cells[(k) * 2 + 1]) {                                           \
            ctx[0] = -1;                                                                                            \
            ctx[1] = -1;                                                                                            \
            return 1;                                                                                               \
        }                                                                                                           \
        x012_unit_move_range(unit, cost, attr);                                                                     \
        x012_unit_path_to(unit, cells[(k) * 2], cells[(k) * 2 + 1], ctx, cost, attr);                              \
        return 1;                                                                                                   \
    } while (0)

/* units 0x84/0x85 by state: even, attack the units in rectangle k (command 1, 50); odd, the ring around cell k
 * (command 1, 49); then head for cell k */
#define GUARD_STATE(rects, cells)                                                                                   \
    do {                                                                                                            \
        s16 *t_;                                                                                                    \
        if (!(st & 1)) {                                                                                            \
            t_ = rects + k * 4;                                                                                     \
            act[3] = sc_units_in_rect(unit, t_[0], t_[1], t_[2], t_[3], act + 4, 0, 3, 1, 1);                       \
            act[0] = 1;                                                                                             \
            act[2] = 1;                                                                                             \
            act[1] = 50;                                                                                            \
        } else {                                                                                                    \
            n = sc_ring_units(unit, cells[k * 2], cells[k * 2 + 1], 3, 1, list, 0);                                 \
            act[0] = 1;                                                                                             \
            act[2] = 1;                                                                                             \
            act[1] = 49;                                                                                            \
            for (i = 0; i < n; i++)                                                                                 \
                act[4 + i] = list[i];                                                                               \
            act[3] = n;                                                                                             \
        }                                                                                                           \
        GO_TO_CELL(cells, k);                                                                                       \
    } while (0)

/* 0x06060606, the second push of this function, is no start (MIDDLE below; held back until 10 Nov 2026, while the
 * function finder took it for one and the slot ended there, 2 bytes on).
 *
 * header slot 19, the AI of this battle's units (flag 0x114: 0x84/0x85's states updated first): 0x84 and 0x85
 * guard their posts by state (flag 0x11E shows the state's pair index), 0x86 attacks in its rectangle, 0x8B and
 * 0x8C/0x8D switch AI mode when regions 10 / 4 empty or fill, 0x90 follows the leader and attacks (else waits) */
ORIG(0x06060604) s32 btl309_ai(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 list[74], n, i;
    s32 k;
    u32 st;

    unit = (s16)unit;
    if (x002_flag_test(0x114))
        btl309_states(cost, attr);
    switch (unit) {
    case 0x84:
        if (REC(unit)[5] > 7)
            REC(unit)[5] &= 7;
        k = REC(unit)[5] >> 1;
        st = REC(unit)[5];
        if (st > 7)
            return 0;
        if (!(st & 1) && x002_flag_test(0x11E)) {
            s1st_hex_cells(k, s1st_text_cell_addr(10, 11));
            s1st_wait_frames(10);
        }
        GUARD_STATE(RECTS_84, CELLS_84);
    case 0x85:
        if (REC(unit)[5] > 3)
            REC(unit)[5] &= 3;
        k = REC(unit)[5] >> 1;
        if (x002_flag_test(0x11E)) {
            s1st_hex_cells(k, s1st_text_cell_addr(10, 10));
            s1st_wait_frames(10);
        }
        st = REC(unit)[5];
        if (st > 3)
            return 0;
        GUARD_STATE(RECTS_85, CELLS_85);
    case 0x86:
        act[3] = sc_units_in_rect(unit, RECT_86[0], RECT_86[1], RECT_86[2], RECT_86[3], act + 4, 0, 3, 1, 1);
        act[0] = 1;
        act[2] = 1;
        act[1] = 50;
        return 1;
    case 0x8B:
        if ((s16)x012_region_check(10, 0, 0, 0, 0) == 0)
            x012_unit_set_ai_mode(unit, 1);
        return 0;
    case 0x8C:
    case 0x8D:
        if ((s16)x012_region_check(4, 0, 0, 0, 0) == 1)
            x012_unit_set_ai_mode(unit, 3);
        return 0;
    case 0x90:
        sc_ai_follow_leader(unit);
        /* export 39 (x012_ai_approach) with its six arguments, ctx and mode 2 on the stack as the original pushes
         * them (0x0606067E-0x06060690; 26 Nov 2026: the C passed four) */
        if ((s16)x012_ai_approach_attack(unit, cost, attr, act, ctx, 2) == 1)
            return 1;
        act[0] = 99;
        act[3] = 0;
        act[4] = -1;
        ctx[0] = -1;
        ctx[1] = -1;
        return 1;
    }
    return 0;
}
MIDDLE(0x06060606)

/* header slot 27, after deployment: units 0x84 and 0x86 get +25 = 17, 0x85 +25 = 33; 0x84 and 0x85 state 2 */
ORIG(0x06060CC8) s32 btl309_deployed(void)
{
    REC(0x84)[25] = 17;
    REC(0x84)[5] = 2;
    x002_unit_recalc(0x84);
    REC(0x85)[25] = 33;
    REC(0x85)[5] = 2;
    x002_unit_recalc(0x85);
    REC(0x86)[25] = 17;
    x002_unit_recalc(0x86);
    return 1;
}

/* the targets of unit 0x84 or 0x85 by its state (record +5: even a rectangle, odd a ring 1-3 around a cell, the
 * entry +5 / 2; past maxst -1) */
#define TARGET_BY_STATE(unit, maxst, rects, cells, out, range, mark)                                               \
    do {                                                                                                            \
        s32 k_ = REC(unit)[5] >> 1;                                                                                 \
        u32 st_ = REC(unit)[5];                                                                                     \
        s16 *t_;                                                                                                    \
        if (st_ > maxst)                                                                                            \
            return -1;                                                                                              \
        if (!(st_ & 1)) {                                                                                           \
            t_ = rects + k_ * 4;                                                                                    \
            return (s16)sc_units_in_rect(unit, t_[0], t_[1], t_[2], t_[3], out, range, 3, mark, mark);             \
        }                                                                                                           \
        t_ = cells + k_ * 2;                                                                                        \
        return (s16)sc_ring_units(unit, t_[0], t_[1], 3, 1, out, range);                                           \
    } while (0)

/* header slot 29: the targets of units 0x84-0x86 for ranges 8 and 9 (0x86: a fixed rectangle); -1 the default */
ORIG(0x06060D44) s32 btl309_targets(s32 unit, s32 x, s32 y, s32 h, s32 far, s32 near, s16 *list, u8 *range)
{
    unit = (s16)unit;
    if ((u16)(far - 8) > 1)
        return -1;
    if (unit == 0x84)
        TARGET_BY_STATE(unit, 7, RECTS_84, CELLS_84, list, range, 1);
    if (unit == 0x85)
        TARGET_BY_STATE(unit, 3, RECTS_85, CELLS_85, list, range, 1);
    if (unit == 0x86)
        return (s16)sc_units_in_rect(unit, RECT_86[0], RECT_86[1], RECT_86[2], RECT_86[3], list, range, 3, 1, 1);
    return -1;
}

/* header slot 30: the same for areas 8 and 9 of the unit acting now, without a range map */
ORIG(0x06060EF0) s32 btl309_area(s32 unit, s32 area, s16 *out)
{
    s16 who;

    if ((u16)(area - 8) > 1)
        return -1;
    who = *(s16 *)(GS + 44 + *(s16 *)(GS + 42) * 2);
    if (who == 0x84)
        TARGET_BY_STATE(who, 7, RECTS_84, CELLS_84, out, 0, 0);
    if (who == 0x85)
        TARGET_BY_STATE(who, 3, RECTS_85, CELLS_85, out, 0, 0);
    if (who == 0x86)
        return (s16)sc_units_in_rect(who, RECT_86[0], RECT_86[1], RECT_86[2], RECT_86[3], out, 0, 3, 0, 0);
    return -1;
}

/* header slot 35, the move-range hook (while flag 0x248 is set): before (phase 1) units 0x81-0x83 are held in the
 * rectangle (27, 43, 10 x 4) by blocking every other cell; after (phase 0) the whole map unblocked */
ORIG(0x060610BC) void btl309_move_range(s32 unit, u16 *attr, s32 phase)
{
    s16 x, y;

    unit = (s16)unit;
    phase = (s16)phase;
    if (!x002_flag_test(0x248))
        return;
    if (phase == 0) {
        sc_attr_rect_unblock(attr, 0, 0, 63, 63);
        return;
    }
    if (unit > 0x83 || unit < 0x81)
        return;
    for (y = 0; y <= 63; y++)
        for (x = 0; x <= 63; x++)
            sc_attr_block(attr, x, y);
    sc_attr_rect_unblock(attr, 27, 43, 10, 4);
}

/* the targets of units 0x87-0x8F: ones whose best attack cell lies in the guarded corridors (x 33 or 29, y 36-61;
 * y 36, x 28-38) dropped (out[k] = 0); then, by the unit's AI mode (+116 & 15), ones outside its regions dropped */
ORIG(0x06061150) s32 btl309_ai_units(s32 unit, s16 *list, s16 *out, s32 n, u16 *cost)
{
    s16 far, near, xo, yo, k, r;
    u8 *rec;

    unit = (s16)unit;
    n = (s16)n;
    if ((u16)(unit - 0x87) <= 8) {
        x012_weapon_range(unit, &far, &near);
        for (k = 0; k < n; k++) {
            rec = REC(list[k]);
            r = x012_attack_cell(unit, rec[124], rec[126], far, near, &xo, &yo, cost, ATTR_MAP);
            if (r == -1)
                continue;
            if ((xo == 33 && (u16)(yo - 43) <= 4) || (xo == 29 && (u16)(yo - 43) <= 17)
                || (xo == 29 && (u16)(yo - 36) <= 10) || (xo == 33 && (u16)(yo - 36) <= 18)
                || (yo == 36 && (u16)(xo - 28) <= 10))
                out[k] = 0;
        }
    }
    switch (unit) {
    case 0x87:
    case 0x88:
        if ((MEM32(REC(unit) + 116) & 15) == 1)
            btl309_drop_outside(unit, 7, -1, list, out, n);
        else if ((MEM32(REC(unit) + 116) & 15) == 2)
            btl309_drop_outside(unit, 2, -1, list, out, n);
        break;
    case 0x89:
    case 0x8A:
        if ((MEM32(REC(unit) + 116) & 15) == 1)
            btl309_drop_outside(unit, 8, -1, list, out, n);
        else if ((MEM32(REC(unit) + 116) & 15) == 2)
            btl309_drop_outside(unit, 5, -1, list, out, n);
        break;
    case 0x8C:
    case 0x8D:
        if ((MEM32(REC(unit) + 116) & 15) == 1)
            btl309_drop_outside(unit, 6, -1, list, out, n);
        else if ((MEM32(REC(unit) + 116) & 15) == 3)
            btl309_drop_outside(unit, 3, 4, list, out, n);
        break;
    case 0x8E:
    case 0x8F:
        if ((MEM32(REC(unit) + 116) & 15) == 2 || (MEM32(REC(unit) + 116) & 15) == 3)
            btl309_drop_outside(unit, 1, 2, list, out, n);
        break;
    }
    return 0;
}

/* can the unit reach cell (x, y): no unit stands there and its move range (side's hostiles blocked meanwhile)
 * covers it */
#define REACHES(unit, cost, attr, x, y, side)                                                                       \
    do {                                                                                                            \
        unit = (s16)unit;                                                                                           \
        x012_occ_clear();                                                                                           \
        x012_occ_build(unit, 3);                                                                                    \
        if ((s16)x012_occ_get(x, y) != 0xFF)                                                                        \
            return 0;                                                                                               \
        x012_block_hostiles(attr, side, 1);                                                                         \
        x012_unit_move_range(unit, cost, attr);                                                                     \
        x012_block_hostiles(attr, side, 0);                                                                         \
        return sc_cell16(x, y, (s16 *)cost) != 0xFFFF;                                                              \
    } while (0)

/* can the unit reach (33, 43) */
ORIG(0x060613A4) s32 btl309_reach_a(s32 unit, u16 *cost, u16 *attr)
{
    REACHES(unit, cost, attr, 33, 43, 0x84);
}

/* (29, 43) */
ORIG(0x06061438) s32 btl309_reach_b(s32 unit, u16 *cost, u16 *attr)
{
    REACHES(unit, cost, attr, 29, 43, 0x84);
}

/* (29, 37), side 0x85 */
ORIG(0x060614CC) s32 btl309_reach_c(s32 unit, u16 *cost, u16 *attr)
{
    REACHES(unit, cost, attr, 29, 37, 0x85);
}

/* (33, 37), side 0x85 */
ORIG(0x06061560) s32 btl309_reach_d(s32 unit, u16 *cost, u16 *attr)
{
    REACHES(unit, cost, attr, 33, 37, 0x85);
}

/* the states (+5) of units 0x84 and 0x85 from the cells they can reach: 0x85 in state 0 or 1 goes to 2 when it
 * reaches (33, 37), else 1; in another state to 0 when it reaches (29, 37), else 3; 0x84 the same with (29, 43) and
 * (33, 43) */
ORIG(0x060615F4) void btl309_states(u16 *cost, u16 *attr)
{
    s16 ok[6];
    s16 k;
    u8 st;

    for (k = 0; k <= 5; k++)
        ok[k] = 0;
    ok[0] = btl309_reach_a(0x84, cost, attr);
    ok[1] = btl309_reach_b(0x84, cost, attr);
    ok[2] = btl309_reach_c(0x85, cost, attr);
    ok[3] = btl309_reach_d(0x85, cost, attr);
    if (REC(0x85)[5] == 0 || REC(0x85)[5] == 1)
        st = ok[3] == 1 ? 2 : 1;
    else
        st = ok[2] == 1 ? 0 : 3;
    REC(0x85)[5] = st;
    if (REC(0x84)[5] == 0 || REC(0x84)[5] == 1)
        st = ok[1] == 1 ? 2 : 1;
    else
        st = ok[0] == 1 ? 0 : 3;
    REC(0x84)[5] = st;
}

/* of list[0..n-1], the units in neither region ra nor rb (-1: none) of X012's region check dropped (out[k] = 0) */
ORIG(0x06061748) void btl309_drop_outside(s32 unit, s32 ra, s32 rb, s16 *list, s16 *out, s32 n)
{
    s16 in_a[74], in_b[74], na, nb, k, j;
    s32 found;

    ra = (s16)ra;
    rb = (s16)rb;
    n = (s16)n;
    x012_region_check(ra, in_a, &na, 0, 0);
    if (rb != -1)
        x012_region_check(rb, in_b, &nb, 0, 0);
    for (k = 0; k < n; k++) {
        found = 0;
        for (j = 0; j < na; j++)
            if (list[k] == in_a[j]) {
                found = 1;
                break;
            }
        if (rb != -1 && !found)
            for (j = 0; j < nb; j++)
                if (list[k] == in_b[j]) {
                    found = 1;
                    break;
                }
        if (!found)
            out[k] = 0;
    }
}

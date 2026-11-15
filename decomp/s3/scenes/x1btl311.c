/* X1BTL311.BIN: battle 11's own code (S3; tools/decomp/scenes.py).
 *
 * The storm battle: units 0x80 and 0x81 (and actor 61) talk as the fight goes (flags 0xC41-0xC45; flag 0x81B
 * picks the first or the second form of each talk), lightning (lib_scn04.c's bolts) strikes when 0x81 first speaks
 * and stays on the map (its cells walled, slot 16), unit 0x8F's fall ends the battle (messages 0x9C2, 62), messages
 * 0x9D4-0x9D8 (slot 14), and the AI (slot 19) with the deployment hooks (slots 26, 27: debug lines with flag 0x11E). */
#include "scene.h"

#define s1st_mtx_push       CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_mtx_pop        CALLF(0x06015650, void, (void))        /* the matrix popped */
#define s1st_mtx_unit       CALLF(0x0601568A, void, (s32))         /* the matrix reset (identity) */
#define s1st_09B54          CALLF(FN1ST(0x06009B54), void, (s32))         /* the matrix turned about z */
#define s1st_print_str      CALLF(FN1ST(0x0600D298), void, (u32, u32))    /* a string at a text cell */
#define x022_actor_emote    CALLF(0x06070474, void, (s32, s32))    /* X022 export 95 */
#define x022_unit_sync_grid CALLF(0x06070480, void, (s32))         /* X022 export 96 */

#define FADE_FRAMES         MEM32(0x06023AF4)       /* the scene system's fade length */
#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say */
#define CAM_BLOCK           (*(s16 **)0x0603CA80)   /* X005 export 32: the camera block (+0 pitch, +2 yaw) */
#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state */
#define REC(unit)           ((u8 *)x002_get_unit_record(unit))
#define ATTR_LO(x, y)       MEM8(0x060B6001 + ((y) * 64 + (x)) * 2)   /* a cell's attribute, low byte */

/* in-file data */
#define SCR_RISE            0x06061FD4          /* a script: rising into the air */
#define WALL_FLAG           MEM32(0x06061F94 + 8)   /* a scene object's word cleared in the first form */
#define STRIKE_BOLTS        ((s32 *)0x06064930) /* the strike's two bolts */
#define STR_DEPLOY_START    0x060615AC          /* "HAICHI START" */
#define STR_DEPLOY_END      0x06061644          /* "HAICHI END" */

/* the library's functions these call */
s32 sc_join_ask(s32 who);
void sc_unit_effect(s32 unit);
void sc_ai_follow_leader(s32 unit);
void sc_bolt_ring(void);
void sc_bolts_start(void);
s32 sc_bolt_line(s32 *from, s32 *to, s32 n, s32 amp);
void sc_bolt_clear(s32 id);

void btl311_storm_talk(void);
void btl311_strike(void);
void btl311_talk_c41b(void);
void btl311_talk_c42(void);
void btl311_talk_c43(void);
void btl311_talk_c44(void);
void btl311_talk_c45(void);
void btl311_talk_c45b(void);

/* header slot 6, each round: with flags 0x114 and 0xC41, 0x81 rises again */
ORIG(0x0605E294) s32 btl311_round(void)
{
    if (x002_flag_test(0x114) && x002_flag_test(0xC41))
        btl311_talk_c41b();
    return 0;
}

/* header slot 8, after an action: the join question (the unit printed, a debug line); the talks of flags 0x250
 * (0xC41 / 0xC43) and 0x251 (0xC42 / 0xC44) in the form flag 0x81B picks; in the first form 0x81 leaves the front
 * once 0x80 is down; 0x81 down: its last words (0xC45); unit 0x8F (character byte 118) down ends the battle
 * (messages from 0x9C2, flag 0xC1F, 62) */
ORIG(0x0605E2CC) s32 btl311_after_action(s32 unit)
{
    sc_join_ask(unit);
    s1st_debug_print_dec(unit, 24, 18);
    if (x002_flag_test(0x250)) {
        if (x002_flag_test(0x81B))
            btl311_storm_talk();
        else
            btl311_talk_c43();
    }
    if (x002_flag_test(0x251)) {
        if (x002_flag_test(0x81B))
            btl311_talk_c42();
        else
            btl311_talk_c44();
    }
    if (x002_flag_test(0x81B) && *(s16 *)(REC(0x80) + 0x82) <= 0)
        REC(0x81)[0x98] = 0;
    if (*(s16 *)(REC(0x81) + 0x82) <= 0) {
        if (x002_flag_test(0x81B))
            btl311_talk_c45();
        else
            btl311_talk_c45b();
    }
    if (MON_LEGACY(REC(0x8F)) != 118 || *(s16 *)(REC(0x8F) + 0x82) != 0)
        return 0;
    x002_cutscene_begin();
    SAY_MSG = 0x9C2;
    x022_actor_boing(0x8F, 2);
    x022_actor_wait_script(0x8F);
    x022_say(0x8F, 0x80);
    x022_wait(10);
    sc_unit_effect(0x8F);
    x022_say_face(7, 0x80, 0xD9);
    x022_wait(10);
    x002_cutscene_end();
    x002_flag_set(0xC1F);
    return 62;
}

/* header slot 14: actor 60's message: 0x9D4, or in the first form 0x9D5 before 0xC41, 0x9D6 before 0xC42, 0x9D7
 * before 0xC45, else 0x9D8 */
ORIG(0x0605E490) s32 btl311_say_slot14(void)
{
    u32 msg = 0x9D4;

    if (x002_flag_test(0x81B)) {
        if (!x002_flag_test(0xC41))
            msg += 1;
        else if (!x002_flag_test(0xC42))
            msg += 2;
        else {
            msg += 4;
            if (!x002_flag_test(0xC45))
                msg -= 1;
        }
    }
    x002_cutscene_begin();
    SAY_MSG = msg;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 16, before deployment: in the second form a scene object's word cleared; after the strike (flag
 * 0xC41) the lightning on and its 3 x 3 cells at (29, 44) walled */
ORIG(0x0605E518) s32 btl311_slot16(void)
{
    s32 x, y;

    if (!x002_flag_test(0x81B))
        WALL_FLAG = 0;
    if (x002_flag_test(0xC41)) {
        sc_bolts_start();
        sc_bolt_ring();
        for (x = 29; x <= 31; x++)
            for (y = 44; y <= 46; y++)
                ATTR_LO(x, y) = 0x80;
    }
    return 0;
}

/* the strike: the screen darkens, two bolts of 12 from (0x3B0, -0x104, 0x510) flash and go (sound 0x248), two of 8
 * from (0x3D0, -0x168, 0x5B0) (sound 0x260), the colours back */
ORIG(0x0605E5AC) void btl311_strike(void)
{
    s32 from[3], to[3], k;
    s16 ang;

    FADE_FRAMES = 40;
    x022_fade_color(-20, -48, 0);
    s1st_fade_wait();
    x022_wait(20);
    from[0] = 0x03B00000;
    from[1] = 0xFEFC0000;
    from[2] = 0x05100000;
    s1st_mtx_push();
    for (k = 0; k <= 1; k++) {
        s1st_mtx_unit(0);
        s1st_09B54(0);
        to[0] = 0x03D00000;
        to[1] = 0xFE980000;
        to[2] = 0x05300000;
        STRIKE_BOLTS[k] = sc_bolt_line(from, to, 12, -10);
    }
    s1st_mtx_pop();
    x022_wait(10);
    x022_flash(4);
    x022_wait(10);
    s1st_sound_cmd(0x248);
    for (k = 0; k <= 1; k++)
        sc_bolt_clear(STRIKE_BOLTS[k]);
    x022_wait(10);
    from[0] = 0x03D00000;
    from[1] = 0xFE980000;
    from[2] = 0x05B00000;
    s1st_mtx_push();
    ang = 0;
    for (k = 0; k <= 1; k++) {
        s1st_mtx_unit(0);
        s1st_09B54(ang);
        to[0] = 0x03D00000;
        to[1] = 0xFF380000;
        to[2] = 0x05900000;
        STRIKE_BOLTS[k] = sc_bolt_line(from, to, 8, 10);
        ang += 0x2000;
    }
    s1st_mtx_pop();
    x022_wait(8);
    for (k = 0; k <= 1; k++)
        sc_bolt_clear(STRIKE_BOLTS[k]);
    s1st_sound_cmd(0x260);
    FADE_FRAMES = 60;
    x022_fade_color(0, 0, 0);
}

/* the first talk (once: flag 0xC41; messages from 0x985): 0x80 and 0x81 argue, the lightning strikes and stays,
 * 0x81 rises, comes down and walks; actor 61 is struck (flag 0x301 while it is); they talk it over */
ORIG(0x0605E810) void btl311_storm_talk(void)
{
    if (x002_flag_test(0xC41))
        return;
    x002_flag_set(0xC41);
    x002_cutscene_begin();
    SAY_MSG = 0x985;
    x022_say(0x80, 0x80);
    x022_camera_move(0x03F00000, -1, 0x05900000, 1);
    CAM_BLOCK[1] = 0x2000;
    x022_camera_wait();
    x022_actor_turn_toward(0x80, 0x81);
    x022_say(0x80, 0x80);
    x022_actor_emote(0x81, 8);
    x022_wait(20);
    x022_actor_turn_toward(0x80, 0x81);
    x022_say(0x80, 0x80);
    x022_actor_boing(0x81, 1);
    x022_actor_wait_script(0x81);
    x022_actor_set_anim(0x81, 4);
    x022_actor_wait_anim(0x81);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_boing(0x80, 1);
    x022_actor_wait_script(0x80);
    x022_actor_turn_toward(0x80, 61);
    x022_wait(20);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_set_anim(0x80, 3);
    x022_say(0x80, 0x80);
    x022_actor_wait_anim_id(0x80, 3);
    x022_actor_boing(0x80, 1);
    sc_bolts_start();
    btl311_strike();
    sc_bolt_ring();
    x022_actor_set_anim(61, 6);
    x022_actor_run_script(61, SCR_RISE);
    x022_actor_hop(0x81, 2);
    ((u8 *)x022_actor_get(0x81))[98] &= 0xFE;
    x022_actor_set_anim(0x81, 2);
    x022_actor_walk_to(0x81, 0x04100000, 0x05B00000);
    x022_actor_wait_move(0x81);
    x022_actor_set_anim(0x81, 1);
    x022_wait(1);
    ((u8 *)x022_actor_get(0x81))[98] |= 1;
    x022_actor_emote(0x81, 0);
    x022_wait(10);
    x022_actor_boing(0x81, 2);
    x022_actor_wait_script(0x81);
    x022_actor_set_anim(0x81, 2);
    x022_actor_walk_to(0x81, 0x03F00000, 0x05700000);
    x022_actor_wait_move(0x81);
    x022_actor_set_anim(0x81, 1);
    x022_say_face(0x81, 0x80, 50);
    s1st_sound_cmd(0xFB);
    x022_actor_set_anim(0x81, 2);
    x022_actor_walk_to(0x81, 0x03F00000, 0x05500000, 0x50);
    ((u8 *)x022_actor_get(0x80))[98] &= 0xFE;
    x022_actor_set_anim(0x80, 2);
    x022_actor_walk_to(0x80, 0x03D00000, 0x05100000);
    x022_actor_wait_move(0x80);
    x022_actor_set_anim(0x80, 1);
    x022_wait(1);
    ((u8 *)x022_actor_get(0x80))[98] |= 1;
    x022_actor_set_anim(0x80, 4);
    x022_say(0x80, 0x80);
    x022_actor_wait_anim_id(0x80, 4);
    x022_actor_boing(0x81, 1);
    x022_actor_wait_script(0x81);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_set_anim(0x80, 4);
    x022_say(0x80, 0x80);
    x022_actor_wait_anim_id(0x80, 4);
    x022_actor_set_anim(0x81, 4);
    x022_actor_wait_anim(0x81);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_set_anim(0x80, 3);
    x022_actor_wait_anim(0x80);
    x022_say(61, 0x80);
    x022_actor_set_anim(61, 5);
    x022_actor_wait_anim(61);
    x022_actor_turn_to(61, 0x4000);
    x022_wait(15);
    x022_actor_turn_to(61, (s16)0xA000);
    x022_wait(15);
    x022_actor_turn_to(61, (s16)0xE000);
    x022_wait(15);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_actor_turn_to(61, (s16)0xA000);
    x022_wait(15);
    x022_actor_turn_to(61, 0x6000);
    x022_wait(15);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_actor_turn_toward(61, 0x80);
    x022_say(61, 0x80);
    x022_actor_set_anim(0x80, 4);
    x022_say(0x80, 0x80);
    x022_actor_wait_anim_id(0x80, 4);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_actor_set_anim(61, 2);
    x022_actor_walk_to(61, 0x03D00000, 0x05900000);
    x022_actor_wait_move(61);
    x022_actor_set_anim(61, 1);
    s1st_sound_cmd(0x260);
    x002_flag_set(0x301);
    x022_actor_hop(61, 2);
    x022_actor_walk_to(61, 0x03D00000, 0x05B00000);
    x022_actor_wait_move(61);
    x022_actor_set_anim(61, 6);
    x022_actor_emote(0x81, 0);
    x022_actor_boing(0x81, 2);
    x022_actor_wait_script(0x81);
    x022_actor_walk_to(0x81, 0x03F00000, 0x05900000);
    x022_actor_wait_move(0x81);
    x022_actor_hop(0x81, 2);
    ((u8 *)x022_actor_get(0x81))[98] &= 0xFE;
    x022_actor_set_anim(0x81, 2);
    x022_actor_walk_to(0x81, 0x03F00000, 0x05500000);
    x022_actor_wait_move(0x81);
    x022_actor_set_anim(0x81, 1);
    x022_wait(1);
    ((u8 *)x022_actor_get(0x81))[98] |= 1;
    x022_wait(20);
    x002_flag_clear(0x301);
    s1st_sound_cmd(0xFB);
    x022_actor_walk_to(0x81, 0x03D00000, 0x05700000);
    x022_actor_wait_move(0x81);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_set_anim(0x80, 3);
    x022_say(0x80, 0x80);
    x022_actor_wait_anim_id(0x80, 3);
    x022_actor_set_anim(61, 5);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_wait(30);
    x022_actor_wait_anim(61);
    x022_actor_turn_toward(61, 0x81);
    x022_actor_set_anim(0x81, 4);
    x022_actor_set_anim(61, 4);
    x022_actor_wait_anim(61);
    x022_actor_set_anim(0x80, 3);
    x022_say(0x80, 0x80);
    x022_actor_wait_anim_id(0x80, 3);
    x022_actor_boing(0x81, 1);
    x022_actor_wait_script(0x81);
    x022_actor_set_anim(61, 4);
    x022_actor_wait_anim(61);
    x022_actor_boing(0x81, 1);
    x022_actor_wait_script(0x81);
    x022_actor_turn_to(0x81, (s16)0x8000);
    x022_actor_boing(0x81, 2);
    x022_actor_wait_script(0x81);
    x022_actor_set_anim(0x80, 4);
    x022_actor_wait_anim(0x80);
    x022_say(0x80, 0x80);
    x022_actor_turn_to(0x80, (s16)0x8000);
    x022_say(0x80, 0x80);
    x022_unit_sync_grid(0x81);
    x002_cutscene_end();
}

/* each round after the strike: actor 61 rises again in the lightning (flag 0x301 meanwhile, sounds 0x260 and
 * 0xFB); the first time (before 0xC42) 0x81 and 61 speak (messages from 0x997) */
ORIG(0x0605EDE0) void btl311_talk_c41b(void)
{
    x002_cutscene_begin();
    x002_flag_set(0x301);
    x022_camera_move(0x03D00000, -1, 0x05B00000, 1);
    s1st_sound_cmd(0x260);
    x022_actor_run_script(61, SCR_RISE);
    x022_camera_wait();
    x022_actor_set_anim(61, 5);
    x022_wait(30);
    s1st_sound_cmd(0xFB);
    x002_flag_clear(0x301);
    if (!x002_flag_test(0xC42)) {
        SAY_MSG = 0x997;
        x022_actor_turn_toward(0x81, 61);
        x022_say_face(0x81, 0x80, 50);
        x022_actor_wait_anim(61);
        x022_actor_boing(61, 1);
        x022_actor_wait_script(61);
        x022_say(61, 0x80);
        x022_actor_boing(0x81, 1);
        x022_actor_wait_script(0x81);
        x022_say_face(0x81, 0x80, 50);
        x022_actor_boing(0x81, 1);
        x022_actor_wait_script(0x81);
        x022_actor_turn_to(0x81, (s16)0x8000);
    }
    x002_cutscene_end();
}

/* the second talk, first form (once: flag 0xC42; messages from 0x99A): 0x81, 61 and 0x80 */
ORIG(0x0605EF1C) void btl311_talk_c42(void)
{
    if (x002_flag_test(0xC42))
        return;
    x002_flag_set(0xC42);
    x002_cutscene_begin();
    x022_camera_follow(0x81, 1);
    x022_wait(20);
    x022_camera_wait();
    SAY_MSG = 0x99A;
    x022_actor_boing(0x81, 1);
    x022_actor_wait_script(0x81);
    x022_actor_turn_toward(0x81, 61);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_turn_toward(61, 0x81);
    x022_say(61, 0x80);
    x022_actor_set_anim(0x81, 4);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_emote(61, 8);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_turn_to(0x81, (s16)0x8000);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_set_anim(61, 4);
    x022_say(61, 0x80);
    x022_actor_wait_anim_id(61, 4);
    x022_actor_turn_toward(0x80, 0x81);
    x022_actor_set_anim(0x80, 3);
    x022_say(0x80, 0x80);
    x022_actor_wait_anim_id(0x80, 3);
    x022_actor_turn_to(0x80, (s16)0x8000);
    x002_cutscene_end();
}

/* 0x81's last words, first form (once: flag 0xC45; messages from 0x9A0): it rises and vanishes */
ORIG(0x0605F078) void btl311_talk_c45(void)
{
    if (x002_flag_test(0xC45))
        return;
    x002_flag_set(0xC45);
    x002_cutscene_begin();
    SAY_MSG = 0x9A0;
    x022_camera_follow(0x81, 1);
    x022_actor_run_script(0x81, SCR_RISE);
    x022_say_face(0x81, 0x80, 50);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_turn_toward(0x81, 61);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_vanish_fx(0x81);
    x002_cutscene_end();
}

/* the first talk, second form (once: flag 0xC43; messages from 0x9A3): 0x81 and 0x80 */
ORIG(0x0605F120) void btl311_talk_c43(void)
{
    if (x002_flag_test(0xC43))
        return;
    x002_flag_set(0xC43);
    x002_cutscene_begin();
    x022_camera_follow(0x81, 1);
    SAY_MSG = 0x9A3;
    x022_actor_boing(0x81, 1);
    x022_actor_wait_script(0x81);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_turn_toward(0x80, 0x81);
    x022_actor_set_anim(0x80, 4);
    x022_say(0x80, 0x80);
    x022_actor_wait_anim_id(0x80, 4);
    x022_actor_boing(0x81, 1);
    x022_actor_wait_script(0x81);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_set_anim(0x80, 3);
    x022_say(0x80, 0x80);
    x022_actor_wait_anim_id(0x80, 3);
    x002_cutscene_end();
}

/* the second talk, second form (once: flag 0xC44; messages from 0x9A7): 0x81 and 0x80 */
ORIG(0x0605F210) void btl311_talk_c44(void)
{
    if (x002_flag_test(0xC44))
        return;
    x002_flag_set(0xC44);
    x002_cutscene_begin();
    x022_camera_follow(0x81, 1);
    SAY_MSG = 0x9A7;
    x022_wait(20);
    x022_camera_wait();
    x022_actor_boing(0x81, 2);
    x022_actor_wait_script(0x81);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_turn_toward(0x80, 0x81);
    x022_actor_boing(0x80, 2);
    x022_actor_wait_script(0x80);
    x022_say(0x80, 0x80);
    x022_actor_boing(0x81, 1);
    x022_actor_wait_script(0x81);
    x022_actor_turn_toward(0x81, 0x80);
    x022_actor_set_anim(0x81, 3);
    x022_actor_wait_anim(0x81);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_set_anim(0x80, 3);
    x022_actor_wait_anim(0x80);
    x022_say(0x80, 0x80);
    x022_actor_turn_to(0x80, (s16)0x8000);
    x022_say(0x80, 0x80);
    x002_cutscene_end();
}

/* 0x81's last words, second form (once: flag 0xC45; messages from 0x9AC): it rises, turns to actor 7 */
ORIG(0x0605F330) void btl311_talk_c45b(void)
{
    if (x002_flag_test(0xC45))
        return;
    x002_flag_set(0xC45);
    x002_cutscene_begin();
    x022_camera_follow(0x81, 1);
    x022_camera_wait();
    x022_actor_run_script(0x81, SCR_RISE);
    SAY_MSG = 0x9AC;
    x022_wait(30);
    x022_say_face(0x81, 0x80, 50);
    x022_say_face(0x81, 0x80, 50);
    x022_say_face(0x81, 0x80, 50);
    x022_say_face(0x81, 0x80, 50);
    x022_actor_turn_toward(0x81, 7);
    x022_say_face(0x81, 0x80, 50);
    x002_cutscene_end();
}

/* the talk flags 0xC41-0xC45 cleared */
ORIG(0x0605F3F4) void btl311_talks_reset(void)
{
    x002_flag_clear(0xC41);
    x002_flag_clear(0xC42);
    x002_flag_clear(0xC43);
    x002_flag_clear(0xC44);
    x002_flag_clear(0xC45);
}

/* header slot 19, the AI: 0x8F follows the leader and attacks (else waits); in the first form 0x82-0x84 go to mode
 * 1 and 0x86/0x87 too once either of them is hurt (+116 bit 8 set); in the second form 0x8B and 0x8E go to mode 15
 * when +0x11F is 2 */
ORIG(0x0606144C) s32 btl311_ai(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    u8 *a, *b, *rec;

    unit = (s16)unit;
    if (unit == 0x8F) {
        sc_ai_follow_leader(unit);
        if ((s16)x012_ai_approach_attack(unit, cost, attr, act, ctx, 2) == 1)
            return 1;
        act[0] = 99;
        act[3] = 0;
        act[4] = -1;
        ctx[0] = -1;
        ctx[1] = -1;
        return 1;
    }
    if (x002_flag_test(0x81B)) {
        if ((u16)(unit - 0x82) <= 1 || unit == 0x84) {
            x012_unit_set_ai_mode(unit, 1);
            return 0;
        }
        if ((u16)(unit - 0x86) > 1)
            return 0;
        a = REC(0x86);
        b = REC(0x87);
        if (*(s16 *)(a + 0x82) == *(s16 *)(a + 16) && *(s16 *)(b + 0x82) == *(s16 *)(b + 16))
            return 0;
        rec = REC(unit);
        MEM32(rec + 116) |= 0x100;
        x012_unit_set_ai_mode(unit, 1);
        return 0;
    }
    if ((unit == 0x8B || unit == 0x8E) && GS[0x11F] == 2)
        x012_unit_set_ai_mode(unit, 15);
    return 0;
}

/* header slot 26, before deployment: flags 0x139, 0x13A, 0x135 cleared, 0x244 set in the second form (cleared in
 * the first); "HAICHI START" with flag 0x11E; 1 */
ORIG(0x060615BC) s32 btl311_deploy_before(void)
{
    x002_flag_clear(0x139);
    x002_flag_clear(0x13A);
    x002_flag_clear(0x135);
    if (!x002_flag_test(0x81B))
        x002_flag_set(0x244);
    else
        x002_flag_clear(0x244);
    if (x002_flag_test(0x11E)) {
        s1st_print_str(STR_DEPLOY_START, s1st_text_cell_addr(10, 10));
        s1st_wait_frames(10);
    }
    return 1;
}

/* header slot 27, after deployment: "HAICHI END" with flag 0x11E; 1 */
ORIG(0x06061650) s32 btl311_deploy_after(void)
{
    if (x002_flag_test(0x11E)) {
        s1st_print_str(STR_DEPLOY_END, s1st_text_cell_addr(10, 10));
        s1st_wait_frames(10);
    }
    return 1;
}

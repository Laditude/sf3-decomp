/* X1BTL329.BIN: the scene's own code (S3 battle scene; tools/decomp/scenes.py).
 *
 * The battle at the shrine: 0x80 (later 0x90) guards a ring of light; its three lieutenants 0x81-0x83 fall with their
 * last words (flags 0x280-0x282); 0x88 is held by a spell until someone reaches it (0x285), when it changes side
 * (cutscenes with tints and fades, flags 0x283-0x287, 0xCAC, 0xCF0, 0xCF1); 0x80 turns into 0x90 (0x286).
 * In battle the calls at 0x06070000 are X012's; inside a cutscene bracket (X002 68/69) they are X022's.
 * Left original (not written): the light effect the cutscenes of 0x88 start, 0x06061E44-0x06062A3C (14 functions:
 * its DSP jobs, tasks and sprite set-up). */
#include "scene.h"

#define B9_GS               ((u8 *)MEM32(0x0602A054))
#define B9_SAY_MSG          MEM32(0x06023B04)           /* X022's message base for say */
#define B9_FADE_A           MEM32(0x06023AF0)           /* the scene system's fade block */
#define B9_FADE_B           MEM32(0x06023AF4)           /* its length in frames */
#define B9_CAM_PITCH        (*(s16 *)(MEM32(0x0603CA80) + 2))   /* X005's camera block (export 32): +2 */

#define b9_flag_test        CALLF(0x0602A090, s32, (s32))
#define b9_flag_set         CALLF(0x0602A09C, s32, (s32))
#define b9_flag_clear       CALLF(0x0602A0A8, s32, (s32))
#define b9_unit_record      CALLF(0x0602A084, u8 *, (s32))
#define b9_cut_begin        CALLF(0x0602A330, s32, (void))
#define b9_cut_end          CALLF(0x0602A33C, s32, (void))
#define b9_set_scenario     CALLF(0x0602A3E4, s32, (s32))     /* X002 83 */
#define b9_fade_in          CALLF(FN1ST(0x06014260), s32, (u32, u32))
#define b9_fade_white       CALLF(FN1ST(0x06014284), s32, (u32, u32))
#define b9_fade_wait        CALLF(FN1ST(0x06014090), s32, (void))
#define b9_text_cell        CALLF(FN1ST(0x06013C7C), s32, (s32, s32))
#define b9_hex_cells        CALLF(FN1ST(0x0600D2B4), void, (s32, s32))
#define b9_rand_n           CALLF(FN1ST(0x060137BC), s32, (s32))
#define b9_cos              CALLF(FN1ST(0x060057E0), s32, (s32))
#define b9_camera_shake     CALLF(0x0603CAB0, s32, (s32, s32))     /* X005 export 36 */
#define b9_obj_set_script   CALLF(0x0603C93C, s32, (u8 *, u32))    /* X005 export 5 */
#define b9_unit_obj         CALLF(0x0605450C, u8 *, (s32))         /* X007 1 */
#define b9_unit_obj_free    CALLF(0x060545D8, void, (s32))         /* X007 18 */
/* X022 (in cutscenes) beyond scene.h */
#define b9_actor_sync       CALLF(0x06070480, s32, (s32))          /* X022 96 */
#define b9_mapobj_get       CALLF(0x06070408, u8 *, (s32))         /* X022 86: a map object by id */
#define b9_mapobj_script    CALLF(0x06070414, s32, (u8 *, u32))    /* X022 87 */
#define b9_mapobj_set_pos   CALLF(0x06070450, s32, (u8 *, s32, s32))   /* X022 92 */
/* X012 (in battle) */
#define b9_set_ai_mode      CALLF(0x060701BC, s32, (s32, s32))     /* X012 37 */
#define b9_ai_strat_magic   CALLF(0x0607024C, s32, (s32, u16 *, u16 *, s16 *, s16 *, s32))   /* X012 49 */
#define b9_occ_clear        CALLF(0x06070288, s32, (void))         /* X012 54 */
#define b9_occ_build        CALLF(0x06070294, s32, (s32, s32))     /* X012 55 */
#define b9_occ_get          CALLF(0x060702A0, s32, (s32, s32))     /* X012 56 */
#define b9_range_clear      CALLF(0x0607000C, s32, (u8 *))         /* X012 1 */
#define b9_spell_targets    CALLF(0x060700D8, s32, (s32, s32, s32, s16 *, u16 *))   /* X012 18 */

/* the scene's library code (lib_*.c) and others' */
#define b9_reach            CALLF(FN(0x060600AC), s32, (s32, s32, s32, s32, s32, s32))   /* a unit within reach of one */
#define b9_ring_start       CALLF(FN(0x06060194), s32, (u8 *, s32))    /* sc_ring_start */
#define b9_unit_effect      CALLF(FN(0x0605FD48), void, (s32))         /* sc_unit_effect */
#define b9_map_tiles_copy   CALLF(FN(0x0605FDFC), void, (s32, s32, s32, s32, s32, s32))
#define b9_obj_get          CALLF(FN(0x06061100), u8 *, (s32))         /* sc_obj_get */
#define b9_obj_script       CALLF(FN(0x06061198), void, (s32, u32))    /* sc_obj_script */
#define b9_attr_rect_unblock CALLF(FN(0x06061B84), void, (u16 *, s32, s32, s32, s32))
#define b9_attr_rect_block  CALLF(FN(0x06061BFC), void, (u16 *, s32, s32, s32, s32))
#define b9_glow_start       CALLF(FN(0x06062010), void, (u8 *))        /* the light effect (left original) */
#define b9_glow_stop        CALLF(FN(0x0606217C), void, (void))
#define b9_spell_fx_start   CALLF(FN(0x06062320), void, (u8 *))
#define b9_spell_fx_stop    CALLF(FN(0x06062498), void, (void))

/* data */
#define B9_BOB_ANG          MEMS16(0x06062CC4)           /* the cushions' shared bob */
#define B9_SCR_88           0x06062B8C                   /* object scripts */
#define B9_SCR_61           0x06062BB4
#define B9_SCR_62           0x06062CC8
#define B9_SCR_62_SPELL     0x06062D0C
#define B9_SCR_FALL_80      0x06062DB8
#define B9_SCR_80_LEAVE     0x06062F1C
#define B9_SCR_90_COME      0x06062F58
#define B9_SCR_115          0x06062D64
#define B9_SCR_MAPOBJ_A     0x06062F8C
#define B9_SCR_MAPOBJ_B     0x0606301C
#define B9_SCR_62_FREE      0x06063068
#define B9_SCR_62_GO        0x060630D0
#define B9_SCR_88_TURN      0x060630A0
#define B9_SCR_61_A         0x06062C0C
#define B9_SCR_61_B         0x06062C6C
#define B9_MAPOBJ           (*(u8 **)0x060654DC)         /* the shrine's map object */
#define B9_RING_ON          MEM8(0x060663AC)             /* sc_ring_on */
#define B9_LIGHT_Y          MEMS32(0x06066574)           /* the light effect's height */

#define FLAG_DEBUG          0x11E

void fall_82_cut(void);
void fall_83_cut(void);
void fall_81_cut(void);
void ending_88_a(void);
void ending_88_b(void);
void freed_88_cut(s32 who);
void hold_88_cut(void);
void cushion_glow(s32 unit, s32 on);
s32 ai_boss(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *path);
s32 ring_targets(s32 unit, s16 *out, u8 *range);
s32 cross_targets(s32 unit, s16 *out, u8 *range);
void range_mark(u8 *range, s32 x, s32 y);
void unit88_join(void);
void unit88_hold(void);

/* an object callback: it bobs (+16 = its base +84 plus 8 cos(+104), +104 moving 0x2D8 a frame) */
ORIG(0x0605E21C) void bob_a(u8 *o)
{
    *(s32 *)(o + 16) = MEM32(o + 84) + b9_cos(*(s16 *)(o + 104)) * 8;
    *(s16 *)(o + 104) += 0x2D8;
}

/* the same, and its +28 and +32 swell with the scene's shared bob */
ORIG(0x0605E254) void bob_b(u8 *o)
{
    s32 c;

    *(s32 *)(o + 16) = MEM32(o + 84) + b9_cos(*(s16 *)(o + 104)) * 8;
    *(s16 *)(o + 104) += 0x2D8;
    c = b9_cos(B9_BOB_ANG) + 0x10000;
    MEM32(o + 28) = MEM32(o + 108) + c / 32;
    MEM32(o + 32) = MEM32(o + 108) + c / 32;
    B9_BOB_ANG += 0x2000;
}

/* header slot 6, each round: 0x88 alive keeps flag 0x287; 0x80's +0x9A = 15; each round (0x114) the spell's cutscene
 * once 0x81 fell near (0x283) and 0x88 is held (0x285 not set); the held ones (0x88; 0x90 before 0x286) stay
 * (+0xA5 = 2); 0x90's object hidden */
ORIG(0x0605E2E4) s32 round_hook(void)
{
    u8 *o;

    if (*(s16 *)(b9_unit_record(0x88) + 0x82))
        b9_flag_set(0x287);
    b9_unit_record(0x80)[0x9A] = 15;
    if (b9_flag_test(0x114)) {
        if (b9_flag_test(0x283) == 1 && !b9_flag_test(0x285))
            hold_88_cut();
        if (!b9_flag_test(0x285))
            b9_unit_record(0x88)[0xA5] = 2;
        if (!b9_flag_test(0x286))
            b9_unit_record(0x90)[0xA5] = 2;
    }
    o = b9_unit_obj(0x90);
    if (o) {
        o[98] |= 2;
        o[92] |= 0x40;
    }
    return 0;
}

/* a unit down to 0 HP still on the field */
#define FELL(u)             (*(s16 *)(b9_unit_record(u) + 0x82) <= 0 && b9_unit_record(u)[0x99])

/* header slot 8, after an action by `who`: 31 acting while 0x82 fell (0x281) sets 0x283; the lieutenants' last
 * words; 0x90 down: off the field, and 0x88 (when it was alive) back on with 1 HP on the force's side; flag 0x287
 * cleared; 0x88 down: its ending (two forms by 0xCF0); 0x88 may be freed */
ORIG(0x0605E3BC) s32 after_action(s32 who)
{
    u8 *rec;

    if (b9_flag_test(0x281) && who == 31)
        b9_flag_set(0x283);
    if (FELL(0x82))
        fall_82_cut();
    if (FELL(0x83))
        fall_83_cut();
    if (FELL(0x81))
        fall_81_cut();
    if (FELL(0x90)) {
        b9_unit_record(0x90)[0x99] = 0;
        if (b9_flag_test(0x287)) {
            rec = b9_unit_record(0x88);
            rec[0x97] = 0;
            *(s16 *)(rec + 0x82) = 1;
            rec[0x99] = 1;
        }
    }
    b9_flag_clear(0x287);
    if (FELL(0x88)) {
        if (b9_flag_test(0xCF0))
            ending_88_a();
        else
            ending_88_b();
    }
    freed_88_cut(who);
    return 0;
}

/* header slots 10, 11 (the battle's ends): scenario 1, flags 0xCF0, 0xCAC, 0xCF1 cleared */
ORIG(0x0605E52C) s32 end_a(void)
{
    b9_set_scenario(1);
    b9_flag_clear(0xCF0);
    b9_flag_clear(0xCAC);
    b9_flag_clear(0xCF1);
    return 0;
}

ORIG(0x0605E560) s32 end_b(void)
{
    b9_set_scenario(1);
    b9_flag_clear(0xCF0);
    b9_flag_clear(0xCAC);
    b9_flag_clear(0xCF1);
    return 0;
}

/* header slot 14: the closing words (0x9D1; 0x9D2 once 0x80 turned, 0x286) */
ORIG(0x0605E59C) s32 battle_end_words(void)
{
    b9_cut_begin();
    if (b9_flag_test(0x286))
        B9_SAY_MSG = 0x9D1 + 1;
    else
        B9_SAY_MSG = 0x9D1;
    x022_say(60, 0x80);
    b9_cut_end();
    return 0;
}

/* an object's flag +98 bit 0 set, its +104 cleared and a script */
#define OBJ_SCRIPT(o, s)                                                                                            \
    do {                                                                                                            \
        (o)[98] |= 1;                                                                                               \
        *(s16 *)((o) + 104) = 0;                                                                                    \
        b9_obj_set_script(o, s);                                                                                    \
    } while (0)

/* header slot 16 (the battle shown): while 0x88 is held, its object, the spell's actors 61, 62 (62 shown once 0x82
 * fell) and their glow; 0x90 hidden; the ring around 0x80 before it turned, else the shrine's tiles */
ORIG(0x0605E5F8) s32 battle_show(void)
{
    u8 *o;

    if (!b9_flag_test(0x285)) {
        o = b9_unit_obj(0x88);
        if (o)
            OBJ_SCRIPT(o, B9_SCR_88);
        o = b9_unit_obj(61);
        if (o)
            OBJ_SCRIPT(o, B9_SCR_61);
        cushion_glow(61, 1);
        o = b9_unit_obj(62);
        if (o) {
            o[98] |= 1;
            b9_obj_set_script(o, B9_SCR_62);
            *(s16 *)(o + 104) = 0;
            o[92] = b9_flag_test(0x281) ? 1 : 0;
        }
        cushion_glow(62, 1);
    }
    o = b9_unit_obj(0x90);
    if (o) {
        o[98] |= 2;
        o[92] |= 0x40;
    }
    if (!b9_flag_test(0x286)) {
        b9_ring_start(b9_unit_obj(0x80), 0xFFE00000);
        return 0;
    }
    b9_map_tiles_copy(60, 0, 12, 8, 3, 3);
    return 0;
}

/* the camera over a unit's cell, turned by its actor's facing */
#define CAMERA_ON(rec, a)                                                                                           \
    do {                                                                                                            \
        B9_CAM_PITCH = *(s16 *)((a) + 8) + 0x71C7;                                                                  \
        x022_camera_move(((rec)[0x7C] * 32 + 16) << 16, -1, ((rec)[0x7E] * 32 + 16) << 16, 1);                     \
        x022_camera_wait();                                                                                         \
    } while (0)
/* a unit leaves the field: its effect, 32 frames, its object freed, off the field */
#define LEAVES(u)                                                                                                   \
    do {                                                                                                            \
        b9_unit_effect(u);                                                                                          \
        x022_wait(32);                                                                                              \
        b9_unit_obj_free(u);                                                                                        \
        b9_unit_record(u)[0x99] = 0;                                                                                \
        b9_unit_record(u)[0x98] = 0;                                                                                \
    } while (0)

/* 0x82 falls (messages from 0x991): 0x88 answers, actor 62 casts the spell twice with 0x80's words, 0x82 leaves
 * (flag 0x281) */
ORIG(0x0605E75C) void fall_82_cut(void)
{
    u8 *rec, *a;

    b9_cut_begin();
    rec = b9_unit_record(0x82);
    a = (u8 *)x022_actor_get(0x82);
    CAMERA_ON(rec, a);
    B9_SAY_MSG = 0x991;
    x022_actor_boing(0x82, 1);
    x022_actor_wait_script(0x82);
    x022_say(0x82, 0x80);
    x022_actor_boing(0x82, 1);
    x022_actor_wait_script(0x82);
    x022_say(0x82, 0x80);
    x022_say_face(0x88, 0x100, 0xDA);
    x022_actor_boing(0x82, 1);
    x022_actor_wait_script(0x82);
    x022_say(0x82, 0x80);
    x022_actor_turn_toward(0x82, 0x88);
    B9_CAM_PITCH = -0x6AAA;
    x022_camera_move(0xF00000, -1, 0x5D00000, 1);
    x022_camera_wait();
    x022_say(0x88, 0x80);
    x022_wait(15);
    MEM32((u8 *)x022_actor_get(62) + 108) = 0;
    s1st_wait_frames(1);
    x022_actor_run_script(62, B9_SCR_62_SPELL);
    s1st_wait_frames(1);
    cushion_glow(62, 1);
    s1st_wait_frames(1);
    x022_actor_wait_script(62);
    x022_wait(30);
    x022_actor_boing(0x80, 1);
    x022_actor_wait_script(0x80);
    x022_say(0x80, 0x80);
    x022_actor_run_script(62, B9_SCR_62_SPELL);
    x022_actor_wait_script(62);
    x022_say(0x88, 0x80);
    x022_actor_boing(0x80, 1);
    x022_actor_wait_script(0x80);
    x022_say(0x80, 0x80);
    x022_actor_run_script(62, B9_SCR_62_SPELL);
    x022_actor_wait_script(62);
    x022_say(0x88, 0x80);
    CAMERA_ON(rec, a);
    x022_actor_boing(0x82, 2);
    x022_actor_wait_script(0x82);
    x022_say(0x82, 0x80);
    LEAVES(0x82);
    x022_actor_boing(0x88, 3);
    x022_actor_wait_script(0x88);
    x022_say(0x8DA, 0x80);
    b9_cut_end();
    b9_flag_set(0x281);
}

/* a lieutenant falls: two lines and it leaves */
#define LIEUTENANT_FALLS(u, msg, flag)                                                                              \
    do {                                                                                                            \
        u8 *rec_, *a_;                                                                                              \
        b9_cut_begin();                                                                                             \
        rec_ = b9_unit_record(u);                                                                                   \
        a_ = (u8 *)x022_actor_get(u);                                                                               \
        CAMERA_ON(rec_, a_);                                                                                        \
        B9_SAY_MSG = msg;                                                                                           \
        x022_say(u, 0x80);                                                                                          \
        x022_actor_boing(u, 1);                                                                                     \
        x022_actor_wait_script(u);                                                                                  \
        x022_say(u, 0x80);                                                                                          \
        LEAVES(u);                                                                                                  \
        x022_wait(32);                                                                                              \
        b9_cut_end();                                                                                               \
        b9_flag_set(flag);                                                                                          \
    } while (0)

/* 0x83 falls (messages from 0x9C1, flag 0x282) */
ORIG(0x0605E9F8) void fall_83_cut(void)
{
    LIEUTENANT_FALLS(0x83, 0x9C1, 0x282);
}

/* 0x81 falls (messages from 0x9C3, flag 0x280) */
ORIG(0x0605EB14) void fall_81_cut(void)
{
    LIEUTENANT_FALLS(0x81, 0x9C3, 0x280);
}

/* an object callback: sound 0x272 every 32 frames */
ORIG(0x0605EC30) void chime(u8 *o)
{
    if (!(*(s16 *)(o + 104) & 31))
        s1st_sound_cmd(0x272);
    *(s16 *)(o + 104) += 1;
}

/* 0x80 falls and turns into 0x90 (messages from 0x9C5): the shrine's object and actor 63 by it, the ring stops, the
 * light rises (the shrine's tiles opened), 0x80 leaves, 0x90 comes down; flag 0x286 */
ORIG(0x0605EC5C) void turn_80_cut(void)
{
    u8 *rec, *a;
    s32 k;

    b9_cut_begin();
    ((u8 *)x022_actor_get(63))[92] = 0;
    x022_actor_set_pos(63, 0x1B00000, 0x6D00000);
    B9_MAPOBJ = b9_mapobj_get(0x429F);
    B9_MAPOBJ[92] = 0;
    b9_mapobj_set_pos(B9_MAPOBJ, 0x1B00000, 0x6D00000);
    rec = b9_unit_record(0x80);
    a = (u8 *)x022_actor_get(0x80);
    B9_SAY_MSG = 0x9C5;
    x022_say(0x80, 0x80);
    CAMERA_ON(rec, a);
    x022_say(0x80, 0x80);
    x022_actor_boing(0x80, 1);
    x022_actor_wait_script(0x80);
    B9_RING_ON = 0;
    x022_wait(60);
    x022_say(60, 0x80);
    x022_say(7, 0x80);
    x022_say(60, 0x80);
    x022_actor_boing(0x80, 1);
    x022_actor_wait_script(0x80);
    x022_say(0x80, 0x80);
    x022_actor_boing(0x80, 1);
    x022_actor_wait_script(0x80);
    x022_say(0x80, 0x80);
    s1st_sound_cmd(0xF0);
    B9_FADE_B = 60;
    x022_fade_color(-32, -32, -16);
    x022_wait(60);
    x022_actor_boing(0x80, 2);
    x022_actor_wait_script(0x80);
    x022_actor_sprite_mode(0x80, 1);
    x022_wait(15);
    b9_mapobj_script(B9_MAPOBJ, B9_SCR_MAPOBJ_A);
    x022_actor_run_script(0x80, B9_SCR_FALL_80);
    x022_wait(90);
    x022_say(60, 0x80);
    x022_wait(30);
    b9_obj_get(115)[92] = 3;
    b9_obj_script(115, B9_SCR_115);
    x022_wait(32);
    b9_map_tiles_copy(60, 0, 12, 8, 3, 3);
    x022_wait(60);
    b9_camera_shake(0x10000, 8);
    b9_mapobj_script(B9_MAPOBJ, B9_SCR_MAPOBJ_B);
    x022_fade_color(-64, -64, -32);
    x022_wait(60);
    b9_obj_get(115)[92] = 0;
    s1st_sound_cmd(0x21A);
    b9_glow_start((u8 *)x022_actor_get(63));
    x022_wait(60);
    a = (u8 *)x022_actor_get(0x80);
    a[98] |= 2;
    a = (u8 *)x022_actor_get(0x80);
    a[92] |= 0x40;
    x022_actor_run_script(0x80, B9_SCR_80_LEAVE);
    x022_actor_wait_script(0x80);
    x022_wait(30);
    s1st_sound_cmd(0x277);
    x022_wait(60);
    s1st_sound_cmd(0xF1);
    RS_PLAY(69);
    b9_unit_obj_free(0x80);
    b9_unit_record(0x80)[0x99] = 0;
    b9_unit_record(0x80)[0x98] = 0;
    *(s16 *)(rec + 0x82) = 0;
    x022_actor_set_pos(0x90, 0x1B00000, 0x6D00000);
    b9_actor_sync(0x90);
    x022_actor_run_script(0x90, B9_SCR_90_COME);
    x022_actor_sprite_mode(0x90, 1);
    for (k = 0; k <= 29; k++) {
        B9_LIGHT_Y += -0x28F;
        x022_wait(1);
    }
    x022_wait(90);
    s1st_sound_cmd(0x26E);
    x022_wait(15);
    x022_say(0x90, 0x80);
    x022_actor_sprite_mode(0x90, 0);
    b9_glow_stop();
    x022_actor_set_pos(63, 0x13880000, 0x13880000);
    s1st_sound_cmd(0x220);
    b9_camera_shake(0, 8);
    b9_fade_in(B9_FADE_A, B9_FADE_B);
    b9_fade_wait();
    B9_FADE_B = 30;
    x022_wait(60);
    b9_cut_end();
    b9_flag_set(0x286);
}

/* 0x88 is defeated: its words with the leader (0x80, or 0x90 once turned), the spell's light, a white fade, it
 * leaves; flags 0xCAC, 0xCF1. Form a (after it was freed) has bobs between the lines */
#define ENDING_88_OPEN(msg)                                                                                         \
    s32 who = b9_flag_test(0x286) ? 0x90 : 0x80;                                                                    \
    u8 *rec, *a;                                                                                                    \
    b9_cut_begin();                                                                                                 \
    rec = b9_unit_record(0x88);                                                                                     \
    a = (u8 *)x022_actor_get(0x88);                                                                                 \
    CAMERA_ON(rec, a);                                                                                              \
    s1st_wait_frames(1);                                                                                            \
    s1st_sound_cmd(0xF0);                                                                                           \
    x022_actor_sprite_mode(0x88, 1);                                                                                \
    B9_SAY_MSG = msg
#define ENDING_88_CLOSE()                                                                                           \
    do {                                                                                                            \
        x022_fade_color(-32, -32, -16);                                                                             \
        s1st_sound_cmd(0x25C);                                                                                      \
        b9_spell_fx_start((u8 *)x022_actor_get(0x88));                                                              \
        x022_wait(120);                                                                                             \
        B9_FADE_B = 60;                                                                                             \
        b9_fade_white(B9_FADE_A, B9_FADE_B);                                                                        \
        b9_fade_wait();                                                                                             \
        s1st_sound_cmd(0xFB);                                                                                       \
        s1st_sound_cmd(0x214);                                                                                      \
        b9_spell_fx_stop();                                                                                         \
        x022_wait(30);                                                                                              \
        b9_unit_obj_free(0x88);                                                                                     \
        b9_unit_record(0x88)[0x99] = 0;                                                                             \
        b9_unit_record(0x88)[0x98] = 0;                                                                             \
        b9_fade_in(B9_FADE_A, B9_FADE_B);                                                                           \
        b9_fade_wait();                                                                                             \
        B9_FADE_B = 30;                                                                                             \
        s1st_sound_cmd(0xF1);                                                                                       \
        RS_PLAY(69);                                                                                                \
        x022_say(60, 0x80);                                                                                         \
        x022_say(who, 0x80);                                                                                        \
        x022_say(7, 0x80);                                                                                          \
        x022_say(who, 0x80);                                                                                        \
        x022_wait(32);                                                                                              \
        b9_cut_end();                                                                                               \
        b9_flag_set(0xCAC);                                                                                         \
        b9_flag_set(0xCF1);                                                                                         \
    } while (0)

/* 0x88 defeated after it was freed (messages from 0x9B7) */
ORIG(0x0605F058) void ending_88_a(void)
{
    ENDING_88_OPEN(0x9B7);
    x022_say(0x88, 0x80);
    x022_say(who, 0x80);
    x022_actor_boing(0x88, 2);
    x022_actor_wait_script(0x88);
    x022_say(0x88, 0x80);
    x022_say(7, 0x80);
    x022_actor_boing(0x88, 2);
    x022_actor_wait_script(0x88);
    x022_say(0x88, 0x80);
    x022_actor_boing(0x88, 2);
    x022_actor_wait_script(0x88);
    x022_say(0x88, 0x80);
    ENDING_88_CLOSE();
}

/* 0x88 defeated while held (messages from 0x9AD) */
ORIG(0x0605F290) void ending_88_b(void)
{
    ENDING_88_OPEN(0x9AD);
    x022_say(0x88, 0x80);
    x022_say(who, 0x80);
    x022_say(0x88, 0x80);
    x022_say(7, 0x80);
    x022_say(0x88, 0x80);
    x022_say(0x88, 0x80);
    ENDING_88_CLOSE();
}

/* 0x88 freed: once 0x82 fell (0x281) and a unit reaches 0x88: the spell's actors break (messages from 0x99C), 0x88
 * turns to the force's side and talks with 31 and the leader (0x90 when the lieutenants all fell); flags 0xCF0,
 * 0x285 */
ORIG(0x0605F49C) void freed_88_cut(s32 who)
{
    u8 *a;

    if (b9_flag_test(0x285))
        return;
    if (b9_flag_test(0x281) != 1)
        return;
    if (!b9_reach(who, -1, 1, 70, -1, 0x88))
        return;
    b9_cut_begin();
    ((u8 *)x022_camera_obj())[93] = 0;
    B9_CAM_PITCH = -0x6AAA;
    x022_camera_move(0xF00000, 0xFF800000, 0x5D00000, 1);
    x022_camera_wait();
    B9_SAY_MSG = 0x99C;
    x022_say(31, 0x80);
    x022_say(0x88, 0x80);
    s1st_sound_cmd(0xF2);
    x022_actor_sprite_mode(0x88, 1);
    x022_wait(30);
    x022_fade_color(64, 64, 64);
    s1st_sound_cmd(0x21D);
    x022_wait(60);
    x022_actor_run_script(62, B9_SCR_62_FREE);
    x022_wait(30);
    x022_fade_color(0xFF, 0xFF, 0xFF);
    x022_actor_wait_script(62);
    ((u8 *)x022_actor_get(61))[92] = 0;
    MEM32((u8 *)x022_actor_get(62) + 108) = 0xD800;
    s1st_sound_cmd(0x261);
    x022_wait(30);
    B9_FADE_B = 60;
    b9_fade_in(B9_FADE_A, B9_FADE_B);
    b9_fade_wait();
    B9_FADE_B = 30;
    x022_say(7, 0x80);
    x022_actor_run_script(62, B9_SCR_62_GO);
    x022_actor_wait_script(62);
    x022_actor_set_pos(62, 0x10000000, 0x10000000);
    x022_wait(45);
    x022_actor_run_script(0x88, B9_SCR_88_TURN);
    x022_actor_wait_script(0x88);
    a = (u8 *)x022_actor_get(0x88);
    MEM32(a + 16) = 0xFF800000;
    MEM32(a + 112) = 0;
    a[93] = 3;
    x022_actor_sprite_mode(0x88, 0);
    x022_say(60, 0x80);
    x022_actor_boing(0x88, 1);
    x022_actor_wait_script(0x88);
    x022_say(0x88, 0x80);
    x022_actor_turn_to(0x88, 0x2000);
    x022_say(0x88, 0x80);
    if (b9_flag_test(0x281) && b9_flag_test(0x280) && b9_flag_test(0x282))
        x022_say(0x90, 0x80);
    else
        x022_say(0x80, 0x80);
    x022_actor_boing(0x88, 1);
    x022_actor_wait_script(0x88);
    x022_say(0x88, 0x80);
    MEM32((u8 *)x022_actor_get(61) + 112) = 0;
    x022_actor_set_pos(61, 0x10000000, 0x10000000);
    s1st_sound_cmd(0xF3);
    b9_cut_end();
    unit88_hold();
    b9_unit_record(0x88)[0x96] = 1;
    b9_flag_set(0xCF0);
    b9_flag_set(0x285);
}

/* an RGB555 colour */
#define RGB(r, g, b)        ((((b) & 31) << 10) | (((g) & 31) << 5) | ((r) & 31))
#define TINT(a, c)          x022_actor_tint(a, 1, c, c, c, c)

/* 0x88 is held by the spell (messages from 0x9A4): actors 61, 62 glow through a run of tints, the spell's light;
 * flags 0x284, 0x285; 0x88 joins the enemy */
ORIG(0x0605F7A0) void hold_88_cut(void)
{
    s32 k;

    b9_cut_begin();
    ((u8 *)x022_camera_obj())[93] = 0;
    B9_CAM_PITCH = -0x6AAA;
    x022_camera_move(0xF00000, 0xFF800000, 0x5D00000, 1);
    x022_camera_wait();
    x022_tint_begin();
    B9_SAY_MSG = 0x9A4;
    x022_fade_color(-32, -32, -16);
    b9_fade_wait();
    x022_say_face(0x88, 0x80, 0xE9);
    x022_actor_tint(61, 0, 0, 0, 0, 0);
    x022_actor_tint(62, 0, 0, 0, 0, 0);
    TINT(61, 0x4210);
    TINT(62, 0x4210);
    cushion_glow(61, 1);
    cushion_glow(62, 1);
    x022_say(7, 0x80);
    x022_say_face(0x88, 0x80, 0xE9);
    s1st_sound_cmd(0xF2);
    s1st_sound_cmd(0x25C);
    for (k = 0; k <= 15; k++) {
        TINT(61, RGB(k + 16, 16 - k / 2, 16 - k / 2));
        x022_wait(2);
    }
    x022_say(60, 0x80);
    for (k = 0; k <= 23; k++) {
        TINT(61, RGB(31 - k, 8, k + 8));
        x022_wait(2);
    }
    x022_say_face(0x88, 0x80, 0xE9);
    for (k = 0; k <= 23; k++) {
        TINT(61, RGB(k + 8, 8, 31 - k));
        x022_wait(1);
    }
    for (k = 0; k <= 23; k++) {
        TINT(61, RGB(31 - k, 8, k + 8));
        x022_wait(1);
    }
    for (k = 0; k <= 23; k++) {
        TINT(61, RGB(k + 8, 8, 31 - k / 2));
        x022_wait(1);
    }
    for (k = 0; k <= 23; k++) {
        TINT(61, RGB(31 - k / 2, 8, k / 2 + 20));
        x022_wait(1);
    }
    for (k = 0; k <= 11; k++) {
        TINT(61, RGB(k + 20, 8, 31 - k / 2));
        x022_wait(1);
    }
    for (k = 0; k <= 11; k++) {
        TINT(61, RGB(31 - k / 2, 8, k / 2 + 26));
        x022_wait(1);
    }
    for (k = 0; k <= 5; k++) {
        TINT(61, RGB(k + 26, 8, 31 - k / 2));
        x022_wait(1);
    }
    for (k = 0; k <= 5; k++) {
        TINT(61, RGB(31, 8, k / 2 + 29));
        x022_wait(1);
    }
    TINT(62, 0x7C10);
    x022_say(31, 0x80);
    x022_actor_run_script(61, B9_SCR_61_A);
    if (b9_flag_test(0x281) && b9_flag_test(0x280) && b9_flag_test(0x282))
        x022_say(0x90, 0x80);
    else
        x022_say(0x80, 0x80);
    s1st_sound_cmd(0xFB);
    x022_wait(15);
    B9_FADE_B = 15;
    x022_fade_color(-96, -96, -64);
    s1st_sound_cmd(0x24B);
    x022_actor_run_script(61, B9_SCR_61_B);
    x022_wait(16);
    x022_actor_set_pos(61, 0x10000000, 0x10000000);
    B9_FADE_B = 30;
    x022_fade_color(-32, -32, -16);
    b9_fade_wait();
    x022_say(7, 0x80);
    x022_wait(10);
    x022_actor_run_script(62, B9_SCR_62_GO);
    x022_actor_wait_script(62);
    x022_actor_set_pos(62, 0x10000000, 0x10000000);
    x022_wait(45);
    x022_actor_run_script(0x88, B9_SCR_88_TURN);
    x022_actor_wait_script(0x88);
    {
        u8 *a = (u8 *)x022_actor_get(0x88);

        MEM32(a + 16) = 0xFF800000;
        MEM32(a + 112) = 0;
        a[93] = 3;
    }
    x022_actor_boing(0x88, 2);
    x022_actor_wait_script(0x88);
    x022_say_face(0x88, 0x80, 0xE9);
    s1st_sound_cmd(0xF3);
    b9_fade_in(B9_FADE_A, B9_FADE_B);
    b9_fade_wait();
    x022_tint_end();
    b9_cut_end();
    b9_flag_set(0x284);
    b9_flag_set(0x285);
    unit88_join();
}

/* a unit's cushion glow (its object's model +88's word +4: the low two bits set when on, cleared when off), while
 * the object is shown (+92 = 1) */
ORIG(0x0605FDB8) void cushion_glow(s32 unit, s32 on)
{
    u8 *o = b9_unit_obj(unit);
    u16 *w;

    if (!o || o[92] != 1)
        return;
    w = (u16 *)(MEM32(o + 88) + 4);
    *w = *w & 0xFFFC;
    if (on)
        *w = (*w & 0xFFFC) | 3;
}

/* header slot 19, the AI's override: 0x85 takes order set 1 once 0x82 and 0x83 are down; 0x80 and 0x90 cast on
 * whom they can reach */
ORIG(0x06061334) s32 ai_hook(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *path)
{
    unit = (s16)unit;
    if (unit == 0x85) {
        if (*(s16 *)(b9_unit_record(0x82) + 0x82) > 0)
            return 0;
        if (*(s16 *)(b9_unit_record(0x83) + 0x82) <= 0)
            b9_set_ai_mode(unit, 1);
        return 0;
    }
    if (unit == 0x80 || unit == 0x90)
        return ai_boss(unit, cost, attr, act, path);
    return 0;
}

/* header slot 20, a boss special: X012's magic strategy (mode 2); 1 when it acted */
ORIG(0x060613B4) s32 boss_special(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *path)
{
    return b9_ai_strat_magic((s16)unit, cost, attr, act, path, 2) == 1 ? 1 : 0;
}

/* header slot 22, arrival kinds 4 and 5: 0x84-0x85 arrive (1) in reserve or down, unless 0x80 turned; 0x86-0x87 the
 * same once it turned and their partner (0x84, 0x85) is down; 0x90 from reserve once the three lieutenants fell
 * (its +0xA5 cleared) */
ORIG(0x060613DC) s32 arrival(s32 unit)
{
    u8 *rec;

    unit = (s16)unit;
    if ((u16)(unit - 0x84) <= 1) {
        if (b9_unit_record(unit)[0x98] <= 0x7F && *(s16 *)(b9_unit_record(unit) + 0x82) > 0)
            return 0;
        return b9_flag_test(0x286) ? 0 : 1;
    }
    if ((u16)(unit - 0x86) <= 1) {
        if (b9_unit_record(unit)[0x98] <= 0x7F && *(s16 *)(b9_unit_record(unit) + 0x82) > 0)
            return 0;
        if (!b9_flag_test(0x286))
            return 0;
        if (unit == 0x86 && *(s16 *)(b9_unit_record(0x84) + 0x82) <= 0)
            return 1;
        if (unit != 0x87)
            return 0;
        return *(s16 *)(b9_unit_record(0x85) + 0x82) > 0 ? 0 : 1;
    }
    if (unit != 0x90)
        return 0;
    if (b9_unit_record(unit)[0x98] <= 0x7F)
        return 0;
    if (b9_flag_test(0x281) != 1 || b9_flag_test(0x282) != 1 || b9_flag_test(0x280) != 1)
        return 0;
    rec = b9_unit_record(unit);
    rec[0xA5] = 0;
    return 1;
}

/* header slot 26, before deployment: flags 0x139, 0x13A cleared, 0x135 set. Returns 1 */
ORIG(0x06061530) s32 deploy_before(void)
{
    b9_flag_clear(0x139);
    b9_flag_clear(0x13A);
    b9_flag_set(0x135);
    return 1;
}

/* header slot 27, after deployment: 0x88 held (+0xA5 = 1), 0x84 and 0x85 in group 3. Returns 1 */
ORIG(0x06061560) s32 deploy_after(void)
{
    u8 *rec84;

    b9_unit_record(0x88)[0xA5] = 1;
    rec84 = b9_unit_record(0x84);
    rec84[0x98] = 3;
    b9_unit_record(0x85)[0x98] = 3;
    return 1;
}

/* header slot 29, a targeting override for 0x80 and 0x90: reach 1 the shrine's cross, else the ring around them
 * (-1 for others, the default) */
ORIG(0x060615A4) s32 targets_boss(s32 unit, s32 x, s32 y, s32 h, s32 far, s32 near, s16 *out, u8 *range)
{
    unit = (s16)unit;
    if (unit != 0x80 && unit != 0x90)
        return -1;
    if ((s16)far == 1)
        return (s16)cross_targets(unit, out, range);
    return (s16)ring_targets(unit, out, range);
}

/* header slot 35, around a move range, with flag 0x248: 0x81 may only move on the shrine's steps (four rows). The
 * result is not used (X012 ignores it) */
ORIG(0x060615F0) void move_area(s32 unit, u16 *attr, s32 phase)
{
    unit = (s16)unit;
    phase = (s16)phase;
    if (!b9_flag_test(0x248) || unit != 0x81)
        return;
    if (phase == 1) {
        b9_attr_rect_block(attr, 0, 0, 64, 64);
        b9_attr_rect_unblock(attr, 12, 49, 3, 1);
        b9_attr_rect_unblock(attr, 11, 50, 5, 1);
        b9_attr_rect_unblock(attr, 10, 51, 7, 1);
        b9_attr_rect_unblock(attr, 12, 52, 3, 1);
    } else {
        b9_attr_rect_unblock(attr, 0, 0, 64, 64);
    }
}

/* 0x88 on the enemy side: AI-controlled, class 0xA5, the default orders */
ORIG(0x06061690) void unit88_join(void)
{
    u8 *rec = b9_unit_record(0x88);

    rec[0x97] = 1;
    MON_SET_ID(rec, 0xA5);          /* the type changes in place: with OPT_WIDE_MONSTER_IDS +0x72 holds the base type MON_ID reads (registry_monsters.h) */
    rec[0xA5] = 0;
    b9_set_ai_mode(0x88, 15);
}

/* 0x88 on the force's side again: class 0x97 */
ORIG(0x060616CC) void unit88_hold(void)
{
    u8 *rec = b9_unit_record(0x88);

    rec[0x97] = 0;
    MON_SET_ID(rec, 0x97);
    rec[0xA5] = 0;
}

/* the boss's action: the targets on its ring and on the cross; none: it waits; else (the ring when the cross is
 * empty, or at random) a spell (33 level 1, for 0x90 33 level 2 or 34 level 1) on one of the ring, or an attack on
 * one of the cross */
ORIG(0x060616F8) s32 ai_boss(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *path)
{
    s16 ring[74], cross[74];
    s32 a, b, t, ring_pick;

    unit = (s16)unit;
    path[0] = -1;
    path[1] = -1;
    a = (s16)ring_targets(unit, ring, 0);
    b = (s16)cross_targets(unit, cross, 0);
    if (b9_flag_test(FLAG_DEBUG)) {
        s32 c = b9_text_cell(10, 11);

        b9_hex_cells(a, c);
        s1st_wait_frames(0);
    }
    if (b9_flag_test(FLAG_DEBUG)) {
        s32 c = b9_text_cell(10, 12);

        b9_hex_cells(b, c);
        s1st_wait_frames(10);
    }
    if (a == 0 && b == 0) {
        act[0] = 99;
        act[3] = 0;
        act[4] = -1;
        return 1;
    }
    if (b == 0)
        ring_pick = 1;
    else
        ring_pick = b9_rand_n(2) ? 1 : 0;
    if (ring_pick == 1) {
        b9_rand_n(2);
        t = ring[b9_rand_n(a)];
        act[0] = 1;
        if (unit == 0x90) {
            if (b9_rand_n(2)) {
                act[1] = 34;
                act[2] = 1;
            } else {
                act[1] = 33;
                act[2] = 2;
            }
        } else {
            act[1] = 33;
            act[2] = 1;
        }
        act[3] = b9_spell_targets(t, act[1], act[2], act + 4, attr);
        if (b9_flag_test(FLAG_DEBUG)) {
            s32 c = b9_text_cell(10, 10);

            b9_hex_cells(act[3], c);
            s1st_wait_frames(10);
            return 1;
        }
        return 1;
    }
    t = cross[b9_rand_n(b)];
    act[0] = 0;
    act[3] = 1;
    act[4] = t;
    act[5] = -1;
    return 1;
}

/* the units within 5 cells of `unit` (X012's occupancy for it), into out (ended by -1), their cells marked in range
 * when given (cleared first); their count */
ORIG(0x060618DC) s32 ring_targets(s32 unit, s16 *out, u8 *range)
{
    u8 *rec;
    s32 dx, dy, m, x, y, id, n = 0;

    unit = (s16)unit;
    b9_occ_clear();
    b9_occ_build(unit, 2);
    if (range)
        b9_range_clear(range);
    rec = b9_unit_record(unit);
    for (dy = -5; dy <= 5; dy = (s16)(dy + 1)) {
        m = (s16)(5 - (dy < 0 ? -dy : dy));
        for (dx = -m; dx <= m; dx = (s16)(dx + 1)) {
            if ((dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy) < 0)
                continue;
            x = (s16)(rec[0x7C] + dx);
            y = (s16)(rec[0x7E] + dy);
            if ((u16)x > 64 || (u16)y > 64)
                continue;
            if (range)
                range_mark(range, x, y);
            id = (s16)b9_occ_get(x, y);
            if (id != 0xFF)
                out[n] = id, n = (s16)(n + 1);
        }
    }
    out[n] = -1;
    return n;
}

/* the units on the shrine's cross (row 52 x 12-14, columns 11 and 15 y 54-55) for `unit` (0x80 none), as above */
ORIG(0x060619EC) s32 cross_targets(s32 unit, s16 *out, u8 *range)
{
    s32 k, id, n = 0;

    unit = (s16)unit;
    if (unit == 0x80) {
        out[0] = -1;
        return 0;
    }
    b9_occ_clear();
    b9_occ_build(unit, 2);
    if (range)
        b9_range_clear(range);
    for (k = 0; k <= 2; k = (s16)(k + 1)) {
        id = (s16)b9_occ_get(k + 12, 52);
        if (range)
            range_mark(range, (s16)(k + 12), 52);
        if (id != 0xFF)
            out[n] = id, n = (s16)(n + 1);
    }
    for (k = 0; k <= 1; k = (s16)(k + 1)) {
        id = (s16)b9_occ_get(11, k + 54);
        if (range)
            range_mark(range, 11, (s16)(k + 54));
        if (id != 0xFF)
            out[n] = id, n = (s16)(n + 1);
    }
    for (k = 0; k <= 1; k = (s16)(k + 1)) {
        id = (s16)b9_occ_get(15, k + 54);
        if (range)
            range_mark(range, 15, (s16)(k + 54));
        if (id != 0xFF)
            out[n] = id, n = (s16)(n + 1);
    }
    out[n] = -1;
    return n;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())FN1ST(0x06009B54))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_170DC ((s32 (*)())FN1ST(0x060170DC))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_kill ((s32 (*)())FN1ST(0x060152E8))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
void f_06061E44(undefined4 param_1,int param_2);
void f_06061F70(void);
void f_06062010(int param_1);
void f_0606217C(void);
void f_060621BC(void);
void f_06062200(void);
void f_06062320(undefined4 param_1);
void f_06062498(void);
void f_060624D0(void);
void f_06062584(void);
void f_060625E0(void);
void f_060627E8(void);
void f_06062910(void);
void f_06062A3C(void);

ORIG(0x06061E44) void f_06061E44(undefined4 param_1,int param_2)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  short sVar5;
  word *pwVar4;
  
  if (param_2 == 0) {
    uVar3 = 0;
    sVar5 = 0;
    do {
      iVar1 = (uVar3 & 0xff) * 4;
      *(short *)(iVar1 + 0x6065674) = sVar5;
      *(undefined2 *)(iVar1 + 0x6065676) = 0;
      uVar3 = uVar3 + 1;
      sVar5 = sVar5 + 0xd;
    } while ((int)uVar3 < 0x100);
    iVar1 = 0;
    pwVar4 = (word *)0x6065a74;
    do {
      *pwVar4 = 0xff;
      pwVar4[1] = 0x200;
      if (0xdf < iVar1) {
        *pwVar4 = 0xfa;
        pwVar4[1] = 0x10;
      }
      if (iVar1 < 0x10) {
        *pwVar4 = 200;
      }
      iVar1 = iVar1 + 1;
      pwVar4 = pwVar4 + 2;
    } while (iVar1 < 0x100);
  }
  else {
    iVar1 = 0;
    do {
      iVar1 = iVar1 + 1;
      uVar3 = s1st_rand16();
      iVar2 = s1st_rand16();
      *(ushort *)(((uVar3 & 0xe) + 0x3c0 & 0xff) * 4 + 0x6065676) =
           ((ushort)iVar2 & 0xf) * 0x40 + 0xd80;
      iVar2 = s1st_rand16();
      *(ushort *)(((uVar3 & 0xe) + 0x3c1 & 0xff) * 4 + 0x6065676) =
           ((ushort)iVar2 & 0xf) * 0x40 + 0xd80;
      uVar3 = s1st_rand16();
      iVar2 = s1st_rand16();
      *(ushort *)(((uVar3 & 0xe) + 0x3c0 & 0xff) * 4 + 0x6065674) =
           ((ushort)iVar2 & 0xf) * 0x40 + 0xd80;
      iVar2 = s1st_rand16();
      *(ushort *)(((uVar3 & 0xe) + 0x3c1 & 0xff) * 4 + 0x6065674) =
           ((ushort)iVar2 & 0xf) * 0x40 + 0xd80;
    } while (iVar1 < 2);
  }
  return;
}

ORIG(0x06061F70) void f_06061F70(void)
{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar5;
  uint uVar6;
  int iVar7;
  undefined2 uVar4;
  
  iVar7 = 0;
  uVar5 = 0xffffff10;
  uVar6 = 0xffffff40;
  do {
    uVar1 = (int)(((uVar5 & 0x80000000) != 0) + uVar5) >> 1;
    uVar3 = 0;
    if (0x60 < iVar7) {
      uVar3 = iVar7 - 0x60;
    }
    uVar2 = uVar6;
    if ((int)uVar6 < 0) {
      uVar2 = 0;
    }
    if (0x1f < (int)uVar2) {
      uVar2 = 0x1f;
    }
    if (0x1f < (int)uVar1) {
      uVar1 = 0x1f;
    }
    if ((int)uVar1 < 0) {
      uVar1 = 0;
    }
    uVar3 = (uVar3 & 0x1f) << 10 | (uVar2 & 0x1f) << 5 | uVar1 & 0x1f | 0x8000;
    uVar4 = (undefined2)uVar3;
    if (uVar3 == 0x8000) {
      uVar4 = 0;
    }
    *(undefined2 *)(iVar7 * 2 + 0x6065554) = uVar4;
    uVar5 = uVar5 + 3;
    iVar7 = iVar7 + 1;
    uVar6 = uVar6 + 2;
  } while (iVar7 < 0x80);
  return;
}

ORIG(0x06062010) void f_06062010(int param_1)
{
  int iVar1;
  
  if ((*(volatile u8 *)0x06064664) == '\0') {
    iVar1 = s1st_vdp1_slot_find_free();
    (*(volatile u16 *)0x06065654) = (short)iVar1;
    s1st_vdp1_slot_alloc((u16)((int)iVar1),0x20,0x20,1,0,0x10);
    (*(volatile u32 *)0x06064894) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06065654)));
    iVar1 = s1st_dsp_job_new(0x11,0x606483c,FN(0x06061E44),1);
    (*(volatile u16 *)0x0606656C) = (short)iVar1;
    s1st_dsp_job_chain(0x11,0x606483c,FN(0x06061E44));
    s1st_dsp_job_chain(0x22,0x6064864,0);
    f_06061F70();
    (*(volatile u8 *)0x06064664) = '\x01';
    (*(volatile u8 *)0x06064665) = 0;
    (*(volatile u8 *)0x06064666) = 0;
    (*(volatile u32 *)0x06066560) = *(undefined4 *)(param_1 + 0xc);
    (*(volatile u32 *)0x06066564) = *(undefined4 *)(param_1 + 0x10);
    (*(volatile u32 *)0x06066568) = *(undefined4 *)(param_1 + 0x14);
    (*(volatile u16 *)0x06066554) = 0;
    (*(volatile u16 *)0x06066550) = 0;
    (*(volatile s16 *)0x0606465C) = (*(volatile s16 *)0x0606465C) + 0x16c;
    (*(volatile s16 *)0x0606465E) = (*(volatile s16 *)0x0606465E) + 0xb6;
    (*(volatile u32 *)0x06066570) = 0x10000;
    (*(volatile u32 *)0x06066574) = 0;
    (*(volatile u32 *)0x06066578) = 0x10000;
    (*(volatile u16 *)0x060647CA) = (*(volatile u16 *)0x06065654);
    (*(volatile u16 *)0x060647D6) = (*(volatile u16 *)0x06065654);
    (*(volatile u16 *)0x060647E2) = (*(volatile u16 *)0x06065654);
    (*(volatile u16 *)0x060647EE) = (*(volatile u16 *)0x06065654);
    (*(volatile u16 *)0x060647FA) = (*(volatile u16 *)0x06065654);
    (*(volatile u16 *)0x06064806) = (*(volatile u16 *)0x06065654);
    (*(volatile u16 *)0x06064812) = (*(volatile u16 *)0x06065654);
    (*(volatile u16 *)0x0606481E) = (*(volatile u16 *)0x06065654);
    (*(volatile u32 *)0x06064660) = param_1;
    s1st_task_add(FN(0x06062200),0x100);
  }
  return;
}

ORIG(0x0606217C) void f_0606217C(void)
{
  if ((*(volatile u8 *)0x06064664) != '\0') {
    (*(volatile u32 *)0x06064660) = 0;
    (*(volatile u8 *)0x06064664) = '\0';
    (*(volatile u8 *)0x06064666) = 1;
    s1st_task_add(FN(0x060621BC),0x100);
  }
  return;
}

ORIG(0x060621BC) void f_060621BC(void)
{
  if ((*(volatile u8 *)0x06064666) == '\x02') {
    s1st_task_remove(FN(0x06062200));
    s1st_dsp_job_kill((int)(*(volatile s16 *)0x0606656C));
    s1st_task_remove(FN(0x060621BC));
  }
  return;
}

ORIG(0x06062200) void f_06062200(void)
{
  if ((*(volatile u8 *)0x06064665) == '\0') {
    if ((*(volatile s32 *)0x06066574) < (int)0x10000) {
      (*(volatile s32 *)0x06066574) = (*(volatile u32 *)0x06064658) + (*(volatile s32 *)0x06066574);
    }
    else {
      (*(volatile u8 *)0x06064665) = '\x01';
    }
  }
  if ((*(volatile u8 *)0x06064666) == '\x01') {
    if ((*(volatile s32 *)0x06066574) < 1) {
      (*(volatile s32 *)0x06066574) = 0;
      (*(volatile u8 *)0x06064666) = '\x02';
    }
    else {
      (*(volatile s32 *)0x06066574) = (*(volatile s32 *)0x06066574) + -0x51e;
      (*(volatile s16 *)0x06066552) = (*(volatile s16 *)0x06066552) + 0x2000;
    }
  }
  s1st_15620();
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_slTranslate((*(volatile u32 *)0x06066560),(*(volatile u32 *)0x06066564),(*(volatile u32 *)0x06066568));
  s1st_09A64((int)(*(volatile s16 *)0x06066550));
  s1st_09ADC((int)(*(volatile s16 *)0x06066552));
  s1st_09B54((int)(*(volatile s16 *)0x06066554));
  s1st_slScale((*(volatile u32 *)0x06066570),(*(volatile s32 *)0x06066574),(*(volatile u32 *)0x06066578));
  s1st_170DC(0x6064828);
  s1st_15650();
  return;
}

ORIG(0x06062320) void f_06062320(undefined4 param_1)
{
  s1st_decompress(0x60648a0,0x2a5100);
  (*(volatile u32 *)0x060665E4) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060665C0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060665E4),0x30,0x30,1,0x2a5100,0);
  s1st_decompress(0x6064b9c,0x2a1100);
  (*(volatile u32 *)0x060665B0) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060665E0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060665B0),0x20,0x20,1,0x2a1100,0);
  (*(volatile u32 *)0x060665B4) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060665E0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060665B4),0x20,0x20,1,0x2a1900,0);
  (*(volatile u32 *)0x060665B8) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060665E0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060665B8),0x20,0x20,1,0x2a2100,0);
  (*(volatile u32 *)0x060665BC) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060665E0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060665BC),0x20,0x20,1,0x2a2900,0);
  (*(volatile u16 *)0x060652FA) = (undefined2)(*(volatile u32 *)0x060665E4);
  (*(volatile u16 *)0x060653D6) = (undefined2)(*(volatile u32 *)0x060665B0);
  (*(volatile u16 *)0x060653E2) = (undefined2)(*(volatile u32 *)0x060665B4);
  (*(volatile u16 *)0x060653EE) = (undefined2)(*(volatile u32 *)0x060665B8);
  (*(volatile u16 *)0x060653FA) = (undefined2)(*(volatile u32 *)0x060665BC);
  (*(volatile u8 *)0x060665A2) = 0;
  (*(volatile u8 *)0x060665A3) = 0;
  (*(volatile u32 *)0x06064660) = param_1;
  f_060627E8();
  s1st_task_add(FN(0x060624D0),0x100);
  f_06062584();
  return;
}

ORIG(0x06062498) void f_06062498(void)
{
  s1st_task_remove(FN(0x06062910));
  s1st_task_remove(FN(0x06062A3C));
  s1st_task_remove(FN(0x060624D0));
  s1st_task_remove(FN(0x060625E0));
  return;
}

ORIG(0x060624D0) void f_060624D0(void)
{
  dword a4;
  
  if ((*(volatile s8 *)0x060665A2) != '\0') {
    a4 = 0x2a5100;
  }
  else {
    a4 = 0x2a6300;
  }
  (*(volatile s8 *)0x060665A2) = (*(volatile s8 *)0x060665A2) == '\0';
  s1st_vdp1_slot_alloc((*(volatile u32 *)0x060665E4),0x30,0x30,1,a4,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)0x060665B0),0x20,0x20,1,0x2a1100,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)0x060665B4),0x20,0x20,1,0x2a1900,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)0x060665B8),0x20,0x20,1,0x2a2100,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)0x060665BC),0x20,0x20,1,0x2a2900,0);
  return;
}

ORIG(0x06062584) void f_06062584(void)
{
  short sVar1;
  int iVar2;
  
  sVar1 = 0;
  iVar2 = 0;
  do {
    *(int *)(iVar2 + 0x6065e9c) = *(int *)(iVar2 + 0x6065418) << 0x10;
    *(int *)(iVar2 + 0x6065ea0) = *(int *)((int)&(*(volatile u32 *)0x0606541C) + iVar2) << 0x10;
    *(int *)(iVar2 + 0x6065ea4) = *(int *)((int)&(*(volatile u32 *)0x06065420) + iVar2) << 0x10;
    sVar1 = sVar1 + 1;
    iVar2 = sVar1 * 0xc;
  } while (sVar1 < 0xb);
  s1st_task_add(FN(0x060625E0),0x100);
  return;
}

ORIG(0x060625E0) void f_060625E0(void)
{
  short sVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  sVar1 = 0;
  (*(volatile u32 *)0x06065E7C) = *(int *)((*(volatile u32 *)0x06064660) + 0xc);
  (*(volatile u32 *)0x06065E80) = *(int *)((*(volatile u32 *)0x06064660) + 0x10);
  (*(volatile u32 *)0x06065E84) = *(int *)((*(volatile u32 *)0x06064660) + 0x14);
  (*(volatile s16 *)0x06065E78) = 0;
  (*(volatile s16 *)0x06065E74) = 0;
  (*(volatile u32 *)0x06065E94) = 0x10000;
  (*(volatile u32 *)0x06065E90) = 0x10000;
  (*(volatile u32 *)0x06065E8C) = 0x10000;
  iVar3 = 0;
  do {
    piVar2 = (int *)(iVar3 + 0x6065e9c);
    iVar3 = *piVar2;
    if (iVar3 < 1) {
      *piVar2 = iVar3 + 0x40000;
    }
    else {
      *piVar2 = iVar3 - 0x40000;
    }
    iVar4 = sVar1 * 0xc;
    iVar3 = *(int *)(iVar4 + 0x6065ea4);
    if (iVar3 < 1) {
      *(dword *)(iVar4 + 0x6065ea4) = iVar3 + 0x40000;
      iVar4 = sVar1 * 0xc;
    }
    else {
      *(dword *)(iVar4 + 0x6065ea4) = iVar3 - 0x40000;
    }
    if (*(int *)(iVar4 + 0x6065ea0) < 0) {
      *(dword *)(iVar4 + 0x6065ea0) = *(int *)(iVar4 + 0x6065ea0) + 0x40000;
    }
    else {
      *(int *)(iVar4 + 0x6065e9c) = *(int *)(iVar4 + 0x6065418) << 0x10;
      *(int *)(iVar4 + 0x6065ea0) = *(int *)((int)&(*(volatile u32 *)0x0606541C) + iVar4) << 0x10;
      *(int *)(iVar4 + 0x6065ea4) = *(int *)((int)&(*(volatile u32 *)0x06065420) + iVar4) << 0x10;
    }
    sVar1 = sVar1 + 1;
    iVar3 = sVar1 * 0xc;
  } while (sVar1 < 6);
  s1st_15620();
  iVar3 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_slTranslate((*(volatile u32 *)0x06065E7C),(*(volatile u32 *)0x06065E80),(*(volatile u32 *)0x06065E84));
  s1st_09B54((int)(*(volatile s16 *)0x06065E78));
  s1st_09ADC((s16)((int)(short)((*(volatile s16 *)0x06065E76) + (short)iVar3)));
  s1st_09A64((int)(*(volatile s16 *)0x06065E74));
  s1st_slScale((*(volatile u32 *)0x06065E8C),(*(volatile u32 *)0x06065E90),(*(volatile u32 *)0x06065E94));
  s1st_15620();
  s1st_slScale(0x18000,0x18000,0x18000);
  sVar1 = 0;
  s1st_170DC(0x6065404);
  s1st_170DC(0x6065304);
  s1st_15650();
  do {
    s1st_15620();
    iVar3 = sVar1 * 0xc;
    s1st_slTranslate(*(int *)(iVar3 + 0x6065e9c),*(int *)(iVar3 + 0x6065ea0),
                     *(int *)(iVar3 + 0x6065ea4));
    s1st_slScale((*(volatile u32 *)0x06065E8C),(*(volatile u32 *)0x06065E90),(*(volatile u32 *)0x06065E94));
    s1st_170DC(0x6065404);
    s1st_170DC(0x6065304);
    s1st_15650();
    sVar1 = sVar1 + 1;
  } while (sVar1 < 6);
  s1st_15650();
  return;
}

ORIG(0x060627E8) void f_060627E8(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = 0;
    do {
      *(undefined2 *)(iVar1 * 2 + iVar2 * 8 + 0x6066580U) = 0;
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < 4);
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 4);
  (*(volatile u16 *)0x060665A0) = 0x10;
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060665D0) = s1st_vdp1_slot_alloc(iVar2,8,8,2,0x6066580,0);
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060665D4) = s1st_vdp1_slot_alloc(iVar2,8,8,2,0x6066588,0);
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060665D8) = s1st_vdp1_slot_alloc(iVar2,8,8,2,0x6066590,0);
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060665DC) = s1st_vdp1_slot_alloc(iVar2,8,8,2,0x6066598,0);
  (*(volatile u16 *)0x060653DC) = (undefined2)((*(volatile u32 *)0x060665D0) >> 3);
  (*(volatile u16 *)0x060653E8) = (undefined2)((*(volatile u32 *)0x060665D4) >> 3);
  (*(volatile u16 *)0x060653F4) = (undefined2)((*(volatile u32 *)0x060665D8) >> 3);
  (*(volatile u16 *)0x06065400) = (undefined2)((*(volatile u32 *)0x060665DC) >> 3);
  s1st_task_add(FN(0x06062910),0x100);
  s1st_task_add(FN(0x06062A3C),0x100);
  return;
}

ORIG(0x06062910) void f_06062910(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  (*(volatile s16 *)0x060665A0) = (*(volatile s16 *)0x060665A0) + -1;
  iVar4 = (int)(*(volatile s16 *)0x060665A0);
  iVar2 = iVar4 + 4;
  iVar1 = iVar2;
  if (iVar2 < 0) {
    iVar1 = iVar4 + 0x13;
  }
  iVar3 = *(int *)((iVar2 + (iVar1 >> 4) * -0x10) * 4 + 0x606549c);
  iVar2 = iVar4 + 2;
  iVar1 = iVar2;
  if (iVar2 < 0) {
    iVar1 = iVar4 + 0x11;
  }
  iVar2 = *(int *)((iVar2 + (iVar1 >> 4) * -0x10) * 4 + 0x606549c);
  iVar1 = iVar4;
  if (iVar4 < 0) {
    iVar1 = iVar4 + 0xf;
  }
  iVar1 = *(int *)((short)((*(volatile s16 *)0x060665A0) + (short)(iVar1 >> 4) * -0x10) * 4 + 0x606549c);
  if (iVar4 < 1) {
    (*(volatile s16 *)0x060665A0) = 0x10;
  }
  (*(volatile u16 *)0x06066580) = (ushort)(iVar3 << 10) | (ushort)(iVar3 << 5) | 0x8000 | (ushort)iVar3;
  (*(volatile u16 *)0x06066582) = (ushort)(iVar2 << 10) | (ushort)(iVar2 << 5) | 0x8000 | (ushort)iVar2;
  (*(volatile u16 *)0x06066584) = (ushort)(iVar1 << 10) | (ushort)(iVar1 << 5) | 0x8000 | (ushort)iVar1;
  (*(volatile u16 *)0x06066586) = (*(volatile u16 *)0x06066582);
  (*(volatile u16 *)0x06066588) = (*(volatile u16 *)0x06066582);
  (*(volatile u16 *)0x0606658A) = (*(volatile u16 *)0x06066580);
  (*(volatile u16 *)0x0606658C) = (*(volatile u16 *)0x06066582);
  (*(volatile u16 *)0x0606658E) = (*(volatile u16 *)0x06066584);
  (*(volatile u16 *)0x06066590) = (*(volatile u16 *)0x06066582);
  (*(volatile u16 *)0x06066592) = (*(volatile u16 *)0x06066584);
  (*(volatile u16 *)0x06066594) = (*(volatile u16 *)0x06066582);
  (*(volatile u16 *)0x06066596) = (*(volatile u16 *)0x06066580);
  (*(volatile u16 *)0x06066598) = (*(volatile u16 *)0x06066584);
  (*(volatile u16 *)0x0606659A) = (*(volatile u16 *)0x06066582);
  (*(volatile u16 *)0x0606659C) = (*(volatile u16 *)0x06066580);
  (*(volatile u16 *)0x0606659E) = (*(volatile u16 *)0x06066582);
  return;
}

ORIG(0x06062A3C) void f_06062A3C(void)
{
  undefined2 uVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined2 *puVar4;
  undefined2 *local_10;
  undefined2 *puStack_c;
  undefined2 *puStack_8;
  undefined2 *puStack_4;
  
  iVar3 = 0;
  local_10 = (*(volatile u32 *)0x060665D0);
  puStack_c = (*(volatile u32 *)0x060665D4);
  puVar2 = (undefined2 *)0x6066580;
  puStack_8 = (*(volatile u32 *)0x060665D8);
  puStack_4 = (*(volatile u32 *)0x060665DC);
  puVar4 = (undefined2 *)&(*(volatile s16 *)0x06066598);
  do {
    uVar1 = *puVar2;
    puVar2 = puVar2 + 1;
    *local_10 = uVar1;
    *puStack_c = *(undefined2 *)(((u8 *)0x06066588) + iVar3 * 2);
    *puStack_8 = *(undefined2 *)(((u8 *)0x06066590) + iVar3 * 2);
    uVar1 = *puVar4;
    puVar4 = puVar4 + 1;
    *puStack_4 = uVar1;
    local_10 = local_10 + 1;
    puStack_c = puStack_c + 1;
    iVar3 = iVar3 + 1;
    puStack_8 = puStack_8 + 1;
    puStack_4 = puStack_4 + 1;
  } while (iVar3 < 4);
  return;
}


/* X1BTL317.BIN: a battle with Jubei (unit 54). Before it, Julian's group meets Jubei and two allies (actors 62,
 * 63, messages from 0x985); during it Jubei is beaten and leaves (0x9B0 on) or joins the force (0x9A8 on, flag
 * 0xC66); at the end the group follows Julian off the map (0x9B5/0x9CE on, a question to Julian). Battle hooks: a
 * local arrival placement, AI modes by flags, fronts and HP. Left original: the bubble task (0x0605F2F8 sets it up,
 * 0x0605F5DC draws it). */
#include "scene.h"

#define x007_unit_obj_free      CALLF(0x060545D8, void, (s32))         /* X007 export 18: a unit's object freed */
#define x007_unit_appear        CALLF(0x060545C0, void, (s32, s32))    /* X007 export 16: a unit's appear effect */
#define x007_map_reset          CALLF(0x060545CC, void, (s32))         /* X007 export 17: HUD off, cutscene begun */
#define x022_ask_yes_no         CALLF(0x0607045C, s32, (s32, s32))     /* X022 93: 0 = yes */
#define x022_actor_balloon      CALLF(0x06070474, void, (s32, s32))    /* X022 95: an emote balloon */
#define x022_unit_sync_grid     CALLF(0x06070480, void, (s32))         /* X022 96 */
#define x022_sprites_free_all   CALLF(0x06070468, void, (void))        /* X022 94 */
#define x012_e66                CALLF(0x06070318, s32, (s32))          /* X012 66 */
#define x012_e67                CALLF(0x06070324, s32, (s32))          /* X012 67 */
#define s1st_hook_reset         CALLF(FN1ST(0x06010708), void, (void))
#define s1st_task_off           CALLF(FN1ST(0x060150CC), void, (void))
#define s1st_callbacks_reset    CALLF(FN1ST(0x06010BA8), void, (void))
#define s1st_dsp_release        CALLF(FN1ST(0x060150F0), void, (void))
#define s1st_sound_stop         CALLF(FN1ST(0x060128C8), void, (void))        /* 1ST 0x060128C8 */
#define s1st_dec0               CALLF(FN1ST(0x0600DEC0), void, (s32))         /* 1ST 0x0600DEC0 */
#define s317_bubbles_start      CALLF(FN(0x0605F2F8), void, (void))        /* left original */
#define S317_BUBBLE_TASK        FN(0x0605F5DC)                             /*   its task */
#define s1st_text_print         CALLF(FN1ST(0x0600D298), void, (u32, s32))    /* 1ST 0x0600D298: a debug string at a cell */
#define x012_e68                CALLF(0x06070330, void, (s32))         /* X012 68 */
#define x012_cell_taken4        CALLF(0x060702B8, s32, (s32, s32, s32, s32))   /* X012 58 */
#define S317_ENTRANCES          MEM32(0x06065C80)                      /* per group: entrance flags per slot */
#define FADE_MASK               MEM32(0x06023AF0)
#define FADE_FRAMES             MEM32(0x06023AF4)
#define MSG                     MEM32(0x06023B04)                      /* the message X022 19 says next */
#define S317_GS                 ((u8 *)MEM32(0x0602A054))              /* the game state: +0x101 front, +0x102 group */
#define S317_HP(rec)            (*(s16 *)((u8 *)(rec) + 0x82))
#define S317_MAXHP(rec)         (*(s16 *)((u8 *)(rec) + 0x10))
#define S317_SLOT_TABLES        MEM32(0x06065C78)                      /* per group: placement slots (52 bytes each) */
#define S317_RECTS              ((u32 *)0x06065D08)                    /* per table: rectangles {x, y, w, h} */
#define S317_SCRIPT_A           0x06063648
#define S317_SCRIPT_B           0x06063644
#define S317_SCRIPT_LEAVE       0x060637A8
#define S317_OFF                0x10000000                             /* a position off the map */
#define PF                      0x80                                   /* portrait: blinking eyes */
#define INTHI(v)                ((s32)(s16)((u32)(v) >> 16))           /* a 16.16 value's whole part */
#define INTPART(v)              (INTHI(v) << 16)                       /*   without its fraction */
#define JUBEI                   54

void s317_meeting(void);
void s317_jubei_leaves(void);
void s317_ending_a(void);
void s317_ending_b(void);
s32 s317_slots(s16 group);
s32 s317_slot_found(s16 unit, s16 group);
s32 s317_slot_own(s16 unit);
s32 s317_monsters_left(void);
s32 s317_in_rect(s16 x, s16 y, s16 k, s16 n);
s32 s317_place_arrival(s16 unit, u8 group, s16 ent);

/* before the battle, once (flag 0xC64): the meeting, then X012 prefetched, the screen faded out and the battle's
 * files loaded (set 12 too with flag 0x131) */
ORIG(0x0605E21C) s32 s317_prologue(void)
{
    if (x002_flag_test(0xC64) == 1)
        return 0;
    x007_map_reset(0);
    x022_load_char_sprites((s16 *)0x060639D0, 0x2D0000);
    x022_cutscene_start(0x060638E0);
    s317_meeting();
    x002_flag_set(0xC64);
    s1st_file_load(0x1CE, 0);
    x002_scene_load_files(1);
    s1st_fade_to_black(FADE_MASK, FADE_FRAMES);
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

/* the meeting: Julian (7), Gracia (31), Donhort (32), Kate (40), Isabella (43), an ally (61), Jubei (54) and two
 * more (62, 63) talk; Jubei walks up, the two arrive and are placed; messages from 0x985 */
ORIG(0x0605E310) void s317_meeting(void)
{
    u8 *o, *a54;

    s1st_sound_cmd(25);
    o = (u8 *)x022_actor_get(54);
    MEM8(o + 92) = 0;
    o = (u8 *)x022_actor_get(62);
    MEM8(o + 92) = 0;
    o = (u8 *)x022_actor_get(63);
    MEM8(o + 92) = 0;
    x022_actor_run_script(61, S317_SCRIPT_A);
    o = (u8 *)x022_camera_obj();
    MEM8(o + 93) = 0;
    x022_camera_move(0x1400000, 0xFF800000, 0x2500000, 0);
    MEM16(x005_camera_params + 2) = (s16)0x8000;
    x005_camera_angles[0] = MEMS16(x005_camera_params);
    x005_camera_angles[1] = MEMS16(x005_camera_params + 2);
    x022_camera_rotate(0xFFF80000, 0, 1, 0);
    x022_camera_set_speed(0x40000, 0x20000);
    s1st_fade_in(FADE_MASK, FADE_FRAMES);
    s1st_fade_wait();
    o = (u8 *)x022_actor_get(7);
    x022_camera_move(INTPART(MEM32(o + 12)), INTPART(MEM32(o + 16)), INTPART(MEM32(o + 20)), 1);
    x022_camera_wait();
    x022_camera_rotate(0x20000, 0x280000, 80, 0);
    MEM32(x005_camera_params + 4) = 0xFE5C0000;
    MEM32(x005_camera_params + 16) = 50;
    x022_wait(100);
    MSG = 0x985;
    x022_actor_boing(43, 1);
    x022_wait(10);
    x022_actor_turn_toward(43, 61);
    x022_wait(10);
    x022_actor_boing(43, 2);
    x022_wait(20);
    x022_say(43, PF);
    x022_wait(10);
    x022_actor_turn_toward(40, 61);
    x022_wait(10);
    x022_actor_boing(40, 2);
    x022_wait(10);
    x022_say(40, PF);
    x022_wait(10);
    x022_actor_turn_toward(40, 7);
    x022_actor_turn_toward(43, 7);
    x022_wait(10);
    x022_actor_balloon(7, 7);
    x022_wait(30);
    x022_actor_turn_toward(7, 61);
    x022_wait(20);
    x022_actor_balloon(7, 8);
    x022_wait(30);
    x022_actor_turn_toward(7, 31);
    x022_wait(10);
    x022_actor_turn_toward(31, 61);
    x022_wait(10);
    x022_actor_boing(31, 3);
    x022_wait(20);
    x022_actor_turn_toward(31, 7);
    x022_wait(10);
    x022_say(31, PF);
    x022_wait(10);
    x022_actor_turn_toward(7, 31);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_run_script(61, S317_SCRIPT_B);
    o = (u8 *)x022_actor_get(61);
    MEM32(o + 32) = 0x10000;
    o = (u8 *)x022_actor_get(61);
    MEM16(o + 10) = 0;
    x022_wait(1);
    x022_actor_boing(61, 2);
    x022_wait(10);
    x022_actor_turn_toward(61, 7);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_turn_toward(7, 61);
    x022_actor_turn_toward(31, 61);
    x022_wait(10);
    x022_actor_boing(7, 2);
    x022_actor_boing(31, 2);
    x022_wait(10);
    x022_actor_turn_toward(7, 32);
    x022_actor_turn_toward(31, 32);
    x022_wait(10);
    x022_actor_boing(32, 2);
    x022_wait(10);
    x022_actor_turn_toward(32, 61);
    x022_wait(20);
    x022_actor_boing(32, 2);
    x022_wait(10);
    x022_actor_turn_toward(32, 7);
    x022_wait(10);
    x022_say(32, PF);
    x022_wait(10);
    x022_actor_set_anim(7, 4);
    x022_actor_set_anim(31, 4);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_actor_turn_toward(40, 61);
    x022_wait(10);
    x022_actor_boing(40, 2);
    x022_wait(10);
    x022_say(40, PF);
    x022_wait(10);
    x022_actor_turn_toward(61, 40);
    x022_wait(10);
    x022_actor_boing(61, 1);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actors_face_each_other(7, 31);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_actor_turn_to(7, 0);
    x022_actor_turn_to(31, 0);
    x022_actor_turn_to(32, 0);
    x022_actor_turn_to(40, 0);
    x022_wait(10);
    x022_actor_set_speed(7, 0x40000, 0x20000);
    x022_actor_set_speed(31, 0x40000, 0x20000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x1300000, 0x900000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(31, 2);
    x022_actor_walk_to(31, 0x1100000, 0x900000);
    x022_actor_wait_move(31);
    x022_actor_set_anim(31, 1);
    s1st_sound_cmd(0);
    x022_say(54, PF);
    x022_wait(20);
    s1st_sound_cmd(45);
    x022_actor_turn_to(61, 0);
    x022_actors_face_each_other(7, 31);
    x022_wait(10);
    x022_actor_boing(7, 2);
    x022_actor_boing(31, 2);
    x022_wait(10);
    x022_actor_turn_to(7, 0);
    x022_actor_turn_to(31, 0);
    x022_wait(10);
    MEM32(x005_camera_params + 16) = 30;
    MEM32(x005_camera_params + 4) = 0xFE000000;
    x022_camera_rotate(0x140000, 0x780000, 60, 0);
    x022_wait(160);
    o = (u8 *)x022_actor_get(54);
    MEM8(o + 92) = 1;
    x022_camera_set_speed(0x20000, 0x10000);
    o = (u8 *)x022_actor_get(7);
    x022_camera_move(0x1400000, INTPART(MEM32(o + 16)), 0xD00000, 1);
    MEM16(x005_camera_params + 20) = 0x888;
    MEM16(x005_camera_params + 2) = 0x1000;
    x022_wait(40);
    x022_actor_balloon(61, 0);
    x022_wait(20);
    a54 = (u8 *)x022_actor_get(54);
    x022_actor_set_speed(54, 0x20000, 0x10000);
    x022_actor_set_anim(54, 2);
    x022_actor_walk_to(54, (INTHI(MEM32(a54 + 12)) - 48) << 16, INTPART(MEM32(a54 + 20)));
    x022_actor_wait_move(54);
    x022_actor_set_anim(54, 1);
    x022_actor_turn_toward(54, 61);
    x022_wait(10);
    x022_actor_boing(61, 2);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_set_anim(54, 4);
    x022_actor_wait_anim(54);
    x022_wait(10);
    x022_say(54, PF);
    x022_wait(10);
    x022_actor_boing(43, 3);
    x022_wait(10);
    x022_say(43, PF);
    x022_wait(20);
    x022_actor_set_anim(54, 3);
    x022_actor_wait_anim(54);
    x022_wait(10);
    x022_say(54, PF);
    x022_wait(10);
    x022_actor_boing(43, 3);
    x022_wait(10);
    x022_say(43, PF);
    x022_wait(20);
    x022_actor_boing(54, 3);
    x022_wait(10);
    x022_actor_turn_to(54, 0);
    x022_wait(10);
    x022_actor_set_anim(54, 3);
    x022_actor_wait_anim(54);
    x022_wait(10);
    x022_say(54, PF);
    x022_portrait_preload(62);
    x022_portrait_preload(63);
    x022_wait(20);
    x002_play_scene_music();
    x022_wait(10);
    o = (u8 *)x022_actor_get(62);
    MEM8(o + 92) = 1;
    x022_say(62, PF);
    x022_wait(10);
    o = (u8 *)x022_actor_get(63);
    MEM8(o + 92) = 1;
    x022_say(63, PF);
    x022_wait(10);
    o = (u8 *)x022_actor_get(62);
    MEM8(o + 92) = 1;
    o = (u8 *)x022_actor_get(63);
    MEM8(o + 92) = 1;
    x022_actor_set_pos(62, 0x1300000, 0x2F00000);
    x022_actor_set_pos(63, 0x1500000, 0x2F00000);
    x022_camera_set_speed(0x180000, 0xC0000);
    o = (u8 *)x022_actor_get(62);
    x022_camera_move(0x1300000, INTPART(MEM32(o + 16)), 0x2700000, 1);
    x022_camera_wait();
    x022_actor_set_speed(62, 0x20000, 0x10000);
    x022_actor_set_speed(63, 0x20000, 0x10000);
    x022_actor_set_anim(62, 2);
    x022_actor_walk_to(62, 0x1300000, 0x2700000);
    x022_actor_set_anim(63, 2);
    x022_actor_walk_to(63, 0x1500000, 0x2700000);
    MEM32(x005_camera_params + 4) = 0xFE700000;
    MEM32(x005_camera_params + 16) = 20;
    x022_wait(40);
    x022_wait(10);
    x022_actor_set_anim(62, 2);
    x022_actor_walk_to(62, 0x1300000, 0x2700000);
    x022_actor_wait_move(62);
    x022_actor_set_anim(62, 1);
    x022_actor_set_anim(63, 2);
    x022_actor_walk_to(63, 0x1500000, 0x2700000);
    x022_actor_wait_move(63);
    x022_actor_set_anim(63, 1);
    x022_actor_boing(62, 2);
    x022_wait(10);
    x022_say(62, PF);
    x022_wait(10);
    x022_say(7, PF);
    x022_wait(10);
    x022_actor_boing(63, 2);
    x022_wait(10);
    x022_say(63, PF);
    x022_wait(10);
    x022_say(31, PF);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_boing(62, 2);
    x022_wait(10);
    x022_say(62, PF);
    x022_wait(10);
    x022_actor_boing(63, 2);
    x022_wait(10);
    x022_say(63, PF);
    x022_wait(20);
    x022_say(54, PF);
    x022_wait(10);
    x022_actors_face_each_other(62, 63);
    x022_wait(10);
    x022_actor_turn_toward(62, 54);
    x022_actor_turn_toward(63, 54);
    x022_wait(20);
    x022_say(54, PF);
    x022_wait(10);
    x022_actor_boing(62, 2);
    x022_wait(10);
    x022_say(62, PF);
    x022_wait(10);
    x022_say(54, PF);
    x022_wait(20);
    x022_actor_boing(62, 3);
    x022_actor_boing(63, 3);
    x022_wait(10);
    x022_say(54, PF);
    x022_wait(10);
    x022_actor_boing(63, 2);
    x022_wait(10);
    x022_say(63, PF);
    x022_wait(10);
    x022_actors_face_each_other(62, 63);
    x022_wait(20);
    x022_actor_turn_to(62, (s16)0x8000);
    x022_actor_turn_to(63, (s16)0x8000);
    x022_wait(20);
    x022_actor_boing(62, 2);
    x022_wait(10);
    x022_say(62, PF);
    x022_wait(20);
    x022_camera_move(INTPART(MEM32(a54 + 12)), INTPART(MEM32(a54 + 16)), INTPART(MEM32(a54 + 20)), 1);
    x022_camera_wait();
    x022_wait(10);
    x022_actor_turn_toward(54, 7);
    x022_wait(10);
    x022_say(54, PF);
    x022_wait(10);
    x022_actor_set_anim(54, 4);
    x022_actor_wait_anim(54);
    x022_wait(10);
    x022_say(54, PF);
    x022_wait(10);
    MEM32(x005_camera_params + 4) = 0xFE000000;
    MEM32(x005_camera_params + 16) = 16;
    x022_camera_set_speed(0x40000, 0x20000);
    o = (u8 *)x022_actor_get(7);
    x022_camera_move(INTPART(MEM32(o + 12)), INTPART(MEM32(o + 16)), INTPART(MEM32(o + 20)), 1);
    x022_camera_wait();
    x022_wait(10);
    x022_actor_turn_toward(61, 7);
    x022_wait(10);
    x022_actor_boing(61, 2);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_turn_toward(7, 61);
    x022_wait(20);
    x022_actor_boing(61, 2);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_turn_to(61, 0);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_turn_to(7, 0);
    x022_wait(10);
}

/* each turn: the join question; Jubei beaten before he joined or left: he leaves; a unit at an entrance is placed
 * in its group (front 4: the game state's) and appears (flag 0x22D) */
ORIG(0x0605ECF0) s32 s317_turn(s32 unit)
{
    s32 r;
    u8 g;

    sc_join_ask(unit);
    if (!x002_flag_test(0xC65) && !x002_flag_test(0xC66) && S317_HP(x002_get_unit_record(JUBEI)) <= 0) {
        s317_jubei_leaves();
        return 0;
    }
    r = sc_unit_entrance(unit);
    if (!r)
        return 0;
    g = 4;
    if (S317_GS[0x101] == 4)
        g = S317_GS[0x102];
    if ((s16)s317_place_arrival((s16)unit, g, (s16)r) != 1)
        return 0;
    if (!x002_flag_test(0x22D))
        x002_flag_set(0x22D);
    x007_unit_appear(unit, 0);
    return 0;
}

/* Jubei talks with a unit next to him (the leader answers; 0x9A8 on) and joins the force (flag 0xC66) */
ORIG(0x0605EDB4) void s317_jubei_joins(s32 a, s32 b)
{
    u8 *o;

    x002_cutscene_begin();
    x022_actors_face_each_other(b, a);
    MSG = 0x9A8;
    ((u8 *)x022_camera_obj())[93] = 0;
    o = (u8 *)x022_actor_get(JUBEI);
    x022_camera_set_speed(0x20000, 0x10000);
    x022_camera_move(INTPART(MEM32(o + 12)), INTPART(MEM32(o + 16)), INTPART(MEM32(o + 20)), 1);
    MEM32(x005_camera_params + 4) = 0xFE700000;
    MEM32(x005_camera_params + 16) = 50;
    x022_wait(100);
    x022_camera_wait();
    x022_wait(10);
    x022_say(JUBEI, PF);
    x022_wait(10);
    x022_say(60, PF);
    x022_wait(10);
    x022_actor_boing(JUBEI, 3);
    x022_wait(10);
    x022_actor_balloon(JUBEI, 8);
    x022_wait(30);
    x022_say(JUBEI, PF);
    x022_wait(10);
    x022_say(60, PF);
    x022_wait(10);
    x022_actor_set_anim(JUBEI, 4);
    x022_actor_wait_anim(JUBEI);
    x022_wait(10);
    x022_say(JUBEI, PF);
    x022_wait(10);
    x022_say(60, PF);
    x022_wait(10);
    x022_actor_set_anim(JUBEI, 3);
    x022_actor_wait_anim(JUBEI);
    x022_wait(10);
    x022_say(JUBEI, PF);
    x022_wait(10);
    x022_join_force(JUBEI, 1);
    ((u8 *)x002_get_unit_record(JUBEI))[150] = 0;
    ((u8 *)x002_get_unit_record(JUBEI))[151] = 0;
    x022_wait(10);
    x022_say(JUBEI, PF);
    x022_wait(10);
    x002_cutscene_end();
    x002_flag_set(0xC66);
}

/* the force's units on Jubei's front other than him and the leader: their draw flag */
#define S317_SHOW_FRONT(f, v)                                                   \
    do {                                                                        \
        s32 k, id;                                                              \
        for (k = 0; k <= 99; k++) {                                             \
            id = *(s16 *)(S317_GS + 44 + 2 * k);                                \
            if (id == -1)                                                       \
                break;                                                          \
            if (id == JUBEI || id == 60)                                        \
                continue;                                                       \
            if (((u8 *)x002_get_unit_record(id))[0x98] == (f))                  \
                ((u8 *)x022_actor_get(id))[92] = (v);                           \
        }                                                                       \
    } while (0)

/* Jubei beaten: under the bubbles he speaks alone (0x9B0 on), vanishes and leaves the field (flag 0xC65) */
ORIG(0x0605EF60) void s317_jubei_leaves(void)
{
    u8 f, *o;

    x002_cutscene_begin();
    f = ((u8 *)x002_get_unit_record(JUBEI))[0x98];
    s1st_sound_stop();
    s1st_sound_cmd(0xF0);
    FADE_FRAMES = 10;
    s1st_fade_to_black(FADE_MASK, FADE_FRAMES);
    s1st_fade_wait();
    s317_bubbles_start();
    MEM16(x005_camera_params + 2) = 0;
    x005_camera_angles[0] = MEMS16(x005_camera_params);
    x005_camera_angles[1] = MEMS16(x005_camera_params + 2);
    x022_actor_turn_to(JUBEI, (s16)0x8000);
    x002_flag_set(0x113);
    S317_SHOW_FRONT(f, 0);
    s1st_wait_frames(30);
    MSG = 0x9B0;
    x022_actor_set_anim(JUBEI, 6);
    s1st_fade_in(FADE_MASK, FADE_FRAMES);
    s1st_fade_wait();
    ((u8 *)x022_camera_obj())[93] = 0;
    o = (u8 *)x022_actor_get(JUBEI);
    x022_camera_set_speed(0x20000, 0x10000);
    x022_camera_move(INTPART(MEM32(o + 12)), INTPART(MEM32(o + 16)), INTPART(MEM32(o + 20)), 1);
    MEM32(x005_camera_params + 4) = 0xFE980000;
    MEM32(x005_camera_params + 16) = 50;
    x022_wait(100);
    x022_camera_wait();
    x022_wait(10);
    s1st_sound_cmd(21);
    x022_actor_boing(JUBEI, 3);
    x022_wait(10);
    x022_actor_boing(JUBEI, 2);
    x022_wait(10);
    x022_say(JUBEI, PF);
    x022_wait(20);
    x022_say(60, PF);
    x022_wait(10);
    x022_actor_boing(JUBEI, 2);
    x022_wait(10);
    x022_say(JUBEI, PF);
    x022_wait(20);
    x022_actor_boing(JUBEI, 2);
    x022_wait(10);
    x022_say(JUBEI, PF);
    x022_wait(10);
    x022_actor_boing(JUBEI, 2);
    x022_wait(10);
    x022_say(JUBEI, PF);
    x022_wait(10);
    s1st_wait_frames(30);
    x022_actor_run_script(JUBEI, S317_SCRIPT_LEAVE);
    x022_wait(20);
    s1st_sound_cmd(0x223);
    x022_actor_vanish_fx(JUBEI);
    x022_unit_sync_grid(JUBEI);
    x022_wait(40);
    s1st_fade_to_black(FADE_MASK, FADE_FRAMES);
    s1st_fade_wait();
    s1st_task_remove(S317_BUBBLE_TASK);
    x007_unit_obj_free(JUBEI);
    ((u8 *)x002_get_unit_record(JUBEI))[0x99] = 0;
    ((u8 *)x002_get_unit_record(JUBEI))[0x98] = 0;
    x002_flag_clear(0x113);
    S317_SHOW_FRONT(f, 1);
    MEM32(x005_camera_params + 4) = 0xFE000000;
    MEM32(x005_camera_params + 16) = 1;
    MEM8(MEM32(0x060667A8)) &= 0xFB;
    s1st_dec0(16);
    s1st_fade_in(FADE_MASK, FADE_FRAMES);
    s1st_fade_wait();
    s1st_sound_cmd(0xF9);
    x002_cutscene_end();
    x002_flag_set(0xC65);
}

/* the bubbles' task removed */
ORIG(0x0605F5C4) void s317_bubbles_stop(void)
{
    s1st_task_remove(S317_BUBBLE_TASK);
}

/* the ending: X022 prefetched, the screen faded, the end's actors placed; Jubei gone (0xC65): one ending, else the
 * other */
ORIG(0x0605FA80) s32 s317_ending(void)
{
    s1st_file_load(0x1D7, 0);
    s1st_fade_to_black(115, 30);
    s1st_fade_wait();
    x002_cutscene_begin();
    x022_sprites_free_all();
    x022_load_char_sprites((s16 *)0x06063AC0, 0x2D0000);
    x022_cutscene_start(0x060639E8);
    x022_actor_set_anim(62, 5);
    if (!x002_flag_test(0xC65))
        s317_ending_a();
    else
        s317_ending_b();
    x002_cutscene_end();
    return 0;
}

/* a member walks to Julian's place (its sprite flag bit 0 cleared meanwhile) and leaves the map */
#define S317_WALK_OFF(m, j)                                                     \
    do {                                                                        \
        u8 *p = (u8 *)x022_actor_get(m) + 98;                                   \
        *p &= 0xFE;                                                             \
        x022_actor_set_anim(m, 2);                                              \
        x022_actor_walk_to(m, INTPART(MEM32((j) + 12)), INTPART(MEM32((j) + 20))); \
        x022_actor_wait_move(m);                                                \
        x022_actor_set_anim(m, 1);                                              \
        x022_wait(1);                                                           \
        p = (u8 *)x022_actor_get(m) + 98;                                       \
        *p |= 1;                                                                \
        x022_actor_set_pos(m, S317_OFF, S317_OFF);                              \
    } while (0)

/* the ending's start: camera on Julian's row, faded in */
#define S317_END_CAMERA()                                                       \
    do {                                                                        \
        ((u8 *)x022_camera_obj())[93] = 0;                                      \
        x022_camera_move(0x1400000, INTPART(MEM32((u8 *)x022_actor_get(7) + 16)), 0x2D00000, 0); \
        MEM16(x005_camera_params + 2) = 0x9000;                                 \
        x005_camera_angles[0] = MEMS16(x005_camera_params);                     \
        x005_camera_angles[1] = MEMS16(x005_camera_params + 2);                 \
        MEM32(x005_camera_params + 4) = 0xFE700000;                             \
        s1st_fade_in(FADE_MASK, FADE_FRAMES);                                   \
        s1st_fade_wait();                                                       \
    } while (0)

/* the ending with Jubei (0x9B5 on): ally 62 vanishes, Kate and Isabella talk; if Jubei has not joined he does now
 * (0x9BF on, flag 0xC66); the ally's question (0x9C8 on; no: 0x9CC), then all follow Julian off the map */
ORIG(0x0605FB24) void s317_ending_a(void)
{
    u8 *j;

    S317_END_CAMERA();
    MSG = 0x9B5;
    x022_actor_boing(JUBEI, 2);
    x022_wait(10);
    x022_say(JUBEI, PF);
    x022_wait(20);
    x022_actor_boing(62, 3);
    x022_wait(10);
    x022_say(62, PF);
    x022_wait(20);
    x022_actor_turn_toward(61, JUBEI);
    x022_wait(10);
    x022_actor_boing(61, 2);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_turn_toward(JUBEI, 61);
    x022_wait(10);
    x022_actor_set_anim(JUBEI, 4);
    x022_actor_wait_anim(JUBEI);
    x022_wait(10);
    x022_say(JUBEI, PF);
    x022_wait(10);
    x022_actor_boing(62, 3);
    x022_wait(10);
    x022_actor_turn_toward(61, 62);
    x022_actor_turn_toward(JUBEI, 62);
    x022_say(62, PF);
    x022_wait(10);
    x022_actors_face_each_other(31, 7);
    x022_wait(20);
    x022_actor_turn_toward(31, 62);
    x022_actor_turn_toward(7, 62);
    x022_wait(10);
    x022_actor_boing(62, 2);
    x022_wait(10);
    x022_say(62, PF);
    x022_wait(10);
    x022_actor_vanish_fx(62);
    x022_wait(20);
    s1st_sound_cmd(240);
    x022_camera_set_speed(0x20000, 0x10000);
    j = (u8 *)x022_actor_get(43);
    x022_camera_move(INTPART(MEM32(j + 12)), INTPART(MEM32(j + 16)), INTPART(MEM32(j + 20)), 1);
    x022_camera_wait();
    x022_wait(20);
    x022_actors_face_each_other(40, 43);
    x022_wait(20);
    x022_actor_boing(40, 2);
    x022_wait(10);
    x022_say(40, PF);
    x022_wait(20);
    x022_actor_boing(43, 2);
    x022_wait(10);
    x022_say(43, PF);
    x022_wait(20);
    s1st_sound_cmd(45);
    x022_actor_turn_toward(JUBEI, 43);
    x022_wait(10);
    x022_say(JUBEI, PF);
    x022_wait(10);
    x022_actor_turn_toward(40, JUBEI);
    x022_actor_turn_toward(43, JUBEI);
    x022_wait(10);
    x022_actor_boing(40, 2);
    x022_actor_boing(43, 2);
    x022_wait(20);
    x022_actor_turn_to(40, 0);
    x022_actor_turn_to(JUBEI, 0);
    x022_actor_turn_to(43, 0);
    x022_wait(10);
    x022_actor_turn_toward(61, 7);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    if (!x002_flag_test(0xC66)) {
        MSG = 0x9BF;
        x022_actor_turn_toward(61, JUBEI);
        x022_wait(10);
        x022_say(61, PF);
        x022_wait(10);
        x022_actor_turn_toward(JUBEI, 61);
        x022_wait(10);
        x022_say(JUBEI, PF);
        x022_wait(10);
        x022_say(61, PF);
        x022_wait(10);
        x022_actor_boing(JUBEI, 3);
        x022_wait(10);
        x022_actor_balloon(JUBEI, 8);
        x022_wait(30);
        x022_say(JUBEI, PF);
        x022_wait(10);
        x022_say(61, PF);
        x022_wait(10);
        x022_actor_set_anim(JUBEI, 4);
        x022_actor_wait_anim(JUBEI);
        x022_wait(10);
        x022_say(JUBEI, PF);
        x022_wait(10);
        x022_say(61, PF);
        x022_wait(10);
        x022_actor_set_anim(JUBEI, 3);
        x022_actor_wait_anim(JUBEI);
        x022_wait(10);
        x022_say(JUBEI, PF);
        x022_wait(10);
        x022_join_force(JUBEI, 1);
        ((u8 *)x002_get_unit_record(JUBEI))[150] = 0;
        ((u8 *)x002_get_unit_record(JUBEI))[151] = 0;
        x022_wait(10);
        x022_say(JUBEI, PF);
        x022_wait(20);
        x002_flag_set(0xC66);
    }
    MSG = 0x9C8;
    x022_actor_turn_to(61, 0);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_boing(32, 2);
    x022_wait(10);
    x022_say(32, PF);
    x022_wait(10);
    x022_actor_turn_toward(61, 32);
    x022_wait(10);
    x022_actors_face_each_other(31, 7);
    x022_wait(10);
    x022_say_keep(31, PF);
    MSG = x022_ask_yes_no(7, 0) ? 0x9CC : 0x9CB;
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_say(31, PF);
    x022_wait(20);
    MSG = 0x9CD;
    x022_actor_turn_toward(61, 7);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_turn_to(7, 0);
    x022_wait(10);
    x022_actor_turn_toward(JUBEI, 7);
    x022_actor_turn_toward(40, 7);
    x022_actor_turn_toward(43, 7);
    x022_actor_turn_toward(32, 7);
    x022_actor_turn_toward(61, 7);
    x022_actor_turn_toward(31, 7);
    x022_wait(10);
    j = (u8 *)x022_actor_get(7);
    S317_WALK_OFF(JUBEI, j);
    S317_WALK_OFF(61, j);
    S317_WALK_OFF(31, j);
    S317_WALK_OFF(32, j);
    S317_WALK_OFF(40, j);
    S317_WALK_OFF(43, j);
    x022_wait(10);
    x022_actor_set_speed(7, 0x20000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, INTPART(MEM32(j + 12)), (INTHI(MEM32(j + 20)) + 0xD0) << 16);
    x022_wait(20);
    s1st_fade_to_black(FADE_MASK, FADE_FRAMES);
    x022_wait(10);
}

/* the ending without Jubei (0x9CE on; the ally's question, no: 0x9DB), then all follow Julian off the map */
ORIG(0x06060288) void s317_ending_b(void)
{
    u8 *j;

    ((u8 *)x022_actor_get(JUBEI))[92] = 0;
    S317_END_CAMERA();
    MSG = 0x9CE;
    x022_actor_boing(32, 2);
    x022_wait(10);
    x022_say(32, PF);
    x022_wait(10);
    x022_actor_boing(62, 3);
    x022_wait(10);
    x022_say(62, PF);
    x022_wait(20);
    x022_actor_boing(61, 2);
    x022_wait(20);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_boing(62, 3);
    x022_wait(10);
    x022_say(62, PF);
    x022_wait(10);
    s1st_sound_cmd(240);
    x022_actors_face_each_other(31, 7);
    x022_wait(20);
    x022_actor_turn_toward(31, 62);
    x022_actor_turn_toward(7, 62);
    x022_wait(10);
    x022_actor_boing(62, 2);
    x022_wait(10);
    x022_say(62, PF);
    x022_wait(10);
    x022_actor_vanish_fx(62);
    x022_wait(20);
    x022_camera_set_speed(0x20000, 0x10000);
    j = (u8 *)x022_actor_get(43);
    x022_camera_move(INTPART(MEM32(j + 12)), INTPART(MEM32(j + 16)), INTPART(MEM32(j + 20)), 1);
    x022_camera_wait();
    x022_wait(20);
    x022_actors_face_each_other(40, 43);
    x022_wait(20);
    x022_actor_boing(40, 2);
    x022_wait(10);
    x022_say(40, PF);
    x022_wait(20);
    x022_actor_boing(43, 2);
    x022_wait(10);
    x022_say(43, PF);
    x022_wait(20);
    x022_actor_boing(32, 2);
    x022_wait(10);
    x022_say(32, PF);
    x022_wait(10);
    x022_actor_turn_toward(40, 32);
    x022_actor_turn_toward(43, 32);
    x022_wait(10);
    x022_actor_boing(40, 2);
    x022_actor_boing(43, 2);
    x022_wait(20);
    x022_actor_turn_to(40, 0);
    x022_actor_turn_to(43, 0);
    x022_wait(10);
    x022_actor_turn_toward(61, 7);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_turn_to(61, 0);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_boing(32, 2);
    x022_wait(10);
    x022_say(32, PF);
    x022_wait(10);
    x022_actor_turn_toward(61, 32);
    x022_wait(10);
    x022_actors_face_each_other(31, 7);
    x022_wait(10);
    x022_say_keep(31, PF);
    MSG = x022_ask_yes_no(7, 0) ? 0x9DB : 0x9DA;
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_wait(10);
    x022_say(31, PF);
    x022_wait(20);
    MSG = 0x9DC;
    x022_actor_turn_toward(61, 7);
    x022_wait(10);
    x022_say(61, PF);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_turn_to(7, 0);
    x022_wait(10);
    x022_actor_turn_toward(40, 7);
    x022_actor_turn_toward(43, 7);
    x022_actor_turn_toward(32, 7);
    x022_actor_turn_toward(61, 7);
    x022_actor_turn_toward(31, 7);
    x022_wait(10);
    j = (u8 *)x022_actor_get(7);
    S317_WALK_OFF(61, j);
    S317_WALK_OFF(31, j);
    S317_WALK_OFF(32, j);
    S317_WALK_OFF(40, j);
    S317_WALK_OFF(43, j);
    x022_wait(10);
    x022_actor_set_speed(7, 0x20000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, INTPART(MEM32(j + 12)), (INTHI(MEM32(j + 20)) + 0xD0) << 16);
    x022_wait(20);
    s1st_fade_to_black(FADE_MASK, FADE_FRAMES);
    x022_wait(10);
}

/* Jubei's flag cleared (0xC65); if he had joined (0xC66) he leaves the force; flag 0xC66 cleared */
ORIG(0x06060808) s32 s317_reset_a(void)
{
    x002_cutscene_begin();
    x002_flag_clear(0xC65);
    if (x002_flag_test(0xC66) == 1)
        x002_force_nibble_set(4 * JUBEI, 0);
    x002_flag_clear(0xC66);
    x002_cutscene_end();
    return 0;
}

/* the same, a second hook */
ORIG(0x06060860) s32 s317_reset_b(void)
{
    x002_cutscene_begin();
    x002_flag_clear(0xC65);
    if (x002_flag_test(0xC66) == 1)
        x002_force_nibble_set(4 * JUBEI, 0);
    x002_flag_clear(0xC66);
    x002_cutscene_end();
    return 0;
}

/* the leader's closing line: 0x9DE, or 0x9DF when Jubei left */
ORIG(0x060608C0) s32 s317_closing(void)
{
    u32 msg = 0x9DE;

    x002_cutscene_begin();
    if (x002_flag_test(0xC65))
        msg++;
    MSG = msg;
    x022_say(60, PF);
    x002_cutscene_end();
    return 0;
}

/* the AI hook. Jubei on front 3 charges once flag 0x2F0 is set, else (and on other fronts) attacks when he can.
 * Front 3: 0x82-0x84 act with their record's +5; 0x85-0x87 when 0x82-0x84 are gone or dead, their flags 0x2F1-0x2F3
 * set while asleep or cleared on their cells; 0x8A/0x8B when hurt; 0x8C/0x8D when hurt, Jubei dead or off-side.
 * Front 4: 0x95 (flag 0x11E; with Jubei dead or off-side mode 15 and flag 0x2E0), 0x96/0x97 (+1 = 1: wait),
 * 0x98/0x99 */
ORIG(0x060622E0) __attribute__((optimize("no-tree-switch-conversion"))) s32 s317_ai(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    u8 f, *rec, *r54;
    s16 k, n;
    u32 c;

    if (unit == JUBEI) {
        f = S317_GS[0x101];
        if (f == 3 && x002_flag_test(0x2F0)) {
            x012_unit_set_ai_mode(unit, 15);
            return 0;
        }
        if ((s16)x012_ai_approach_attack(unit, cost, attr, act, ctx, 2) == 1)
            return 1;
    }
    if (S317_GS[0x101] == 3) {
        switch (unit) {
        case 0x82: case 0x83: case 0x84:
            if (((u8 *)x002_get_unit_record(unit))[5] == 1)
                x012_unit_set_ai_mode(unit, 1);
            return 0;
        case 0x85: case 0x86: case 0x87:
            n = 0;
            for (k = 0; k <= 2; k++)
                if (((u8 *)x002_get_unit_record(k + 0x82))[0x98] != 3
                    || S317_HP(x002_get_unit_record(k + 0x82)) <= 0)
                    n++;
            if (n == 3)
                x012_unit_set_ai_mode(unit, 1);
            rec = (u8 *)x002_get_unit_record(unit);
            if (*(u32 *)(rec + 116) & 15) {
                x002_flag_set(unit == 0x85 ? 0x2F1 : unit == 0x86 ? 0x2F2 : 0x2F3);
                return 0;
            }
            c = *(u32 *)(rec + 124) & 0xFF00FF00;
            if (unit == 0x85) {
                if (c == 0x06000E00)
                    x002_flag_clear(0x2F1);
            } else if (unit == 0x86) {
                if (c == 0x06000D00)
                    x002_flag_clear(0x2F2);
            } else if (unit == 0x87) {
                if (c == 0x05000E00)
                    x002_flag_clear(0x2F3);
            }
            return 0;
        case 0x8A: case 0x8B:
            n = 0;
            for (k = 0; k <= 1; k++) {
                rec = (u8 *)x002_get_unit_record(k + 0x8A);
                if (S317_MAXHP(rec) != S317_HP(rec))
                    n++;
            }
            if (n)
                x012_unit_set_ai_mode(unit, 1);
            return 0;
        case 0x8C: case 0x8D:
            n = 0;
            for (k = 0; k <= 1; k++) {
                rec = (u8 *)x002_get_unit_record(k + 0x8C);
                if (S317_MAXHP(rec) != S317_HP(rec))
                    n++;
            }
            if (n)
                x012_unit_set_ai_mode(unit, 1);
            if (S317_HP(x002_get_unit_record(JUBEI)) <= 0) {
                x012_unit_set_ai_mode(unit, 1);
                return 0;
            }
            if (((u8 *)x002_get_unit_record(JUBEI))[0x97] == 0)
                x012_unit_set_ai_mode(unit, 1);
            return 0;
        }
        return 0;
    }
    switch (unit) {
    case 0x95:
        x002_flag_set(0x11E);
        if (S317_HP(x002_get_unit_record(JUBEI)) > 0 && ((u8 *)x002_get_unit_record(JUBEI))[0x97])
            return 0;
        x012_unit_set_ai_mode(unit, 15);
        x002_flag_set(0x2E0);
        return 0;
    case 0x96: case 0x97:
        if (((u8 *)x002_get_unit_record(unit))[1] == 1) {
            act[0] = 99;
            act[3] = 0;
            act[4] = -1;
            ctx[0] = -1;
            ctx[1] = -1;
            return 1;
        }
        r54 = (u8 *)x002_get_unit_record(JUBEI);
        if (S317_HP(r54) <= 0) {
            x012_unit_set_ai_mode(unit, 1);
            return 0;
        }
        if (((u8 *)x002_get_unit_record(JUBEI))[0x97] == 0)
            x012_unit_set_ai_mode(unit, 1);
        return 0;
    case 0x98: case 0x99:
        if (S317_HP(x002_get_unit_record(JUBEI)) > 0 && ((u8 *)x002_get_unit_record(JUBEI))[0x97])
            return 0;
        x012_unit_set_ai_mode(unit, 2);
        return 0;
    }
    return 0;
}

/* monsters 0x82-0x84 woken (+5 cleared), flags 0x2F1-0x2F3 set */
ORIG(0x060626F8) s32 s317_wake(void)
{
    ((u8 *)x002_get_unit_record(0x82))[5] = 0;
    ((u8 *)x002_get_unit_record(0x83))[5] = 0;
    ((u8 *)x002_get_unit_record(0x84))[5] = 0;
    x002_flag_set(0x2F1);
    x002_flag_set(0x2F2);
    x002_flag_set(0x2F3);
    return 1;
}

/* 1 when cell (x, y) lies in rectangle k of table n */
ORIG(0x06062774) s32 s317_in_rect(s16 x, s16 y, s16 k, s16 n)
{
    s16 *r = (s16 *)(S317_RECTS[n] + k * 8);

    if (x >= r[0] && x < r[0] + r[2] && y >= r[1] && y < r[1] + r[3])
        return 1;
    return 0;
}

/* the living monsters (0x80-0xBB) on the current front */
ORIG(0x060627C0) s32 s317_monsters_left(void)
{
    s16 id, n = 0;

    for (id = 0x80; id <= 0xBB; id++)
        if (((u8 *)x002_get_unit_record(id))[0x98] == S317_GS[0x101]
            && S317_HP(x002_get_unit_record(id)) > 0)
            n++;
    return n;
}


/* a monster's arrival slot in a group's table: the n-th free one (-3), n its id past X012 67's base */
ORIG(0x060628B0) s32 s317_slot_found(s16 unit, s16 group)
{
    s16 n, i, cnt, k;
    u8 *t;

    if (unit <= 127)
        return 0;
    n = unit - x012_e67((s16)x012_e66(unit));
    t = (u8 *)*(u32 *)(S317_SLOT_TABLES + group * 4 - 4);
    if (!t)
        return 0;
    k = *(s16 *)t;
    for (i = 0, cnt = -1; i < k; i++)
        if (*(s16 *)(t + 52 * i + 10) == -3 && ++cnt == n)
            return (s32)(t + 52 * i + 10);
    return 0;
}

/* a unit's own placement slot in groups 1-4: a force member's slot of kind 91 with its id at +22, a monster's the
 * n-th slot (n its id - 0x80) with a kind other than 91 */
ORIG(0x06062C24) s32 s317_slot_own(s16 unit)
{
    s16 g, i, k, c;
    u8 *t, *e;

    if (unit <= 127) {
        for (g = 0; g <= 3; g++) {
            t = (u8 *)s317_slots((s16)(g + 1));
            if (!t)
                continue;
            k = *(s16 *)t;
            for (i = 0; i < k; i++) {
                e = t + 52 * i;
                if (*(s16 *)(e + 10) == 91 && *(s16 *)(e + 12) > -1 && e[22] == unit)
                    return (s32)(e + 10);
            }
        }
        return 0;
    }
    c = 0x80;
    for (g = 0; g <= 3; g++) {
        t = (u8 *)s317_slots((s16)(g + 1));
        if (!t)
            continue;
        k = *(s16 *)t;
        for (i = 0; i < k; i++) {
            e = t + 52 * i;
            if (*(s16 *)(e + 10) > -1 && *(s16 *)(e + 10) != 91 && *(s16 *)(e + 12) > -1) {
                if (unit == c)
                    return (s32)(e + 10);
                c++;
            }
        }
    }
    return 0;
}

/* a unit arriving at entrance ent: a monster (on the field's side) first finds its slot (none: a debug line with
 * flag 0x11E, 0) and takes its trigger nibble; then the group's slots allowed for that entrance (and side) are
 * searched in rings of up to 9 cells for a free cell inside the entrance's rectangle; found: the unit is put there
 * on the group's front (1) */
ORIG(0x06062948) s32 s317_place_arrival(s16 unit, u8 group, s16 ent)
{
    u8 *rec = (u8 *)x002_get_unit_record(unit), *ents, *s, *tbl;
    s16 i, n, r, dx, dy, lim, x, y, g16;
    u8 g;

    if (unit > 127 && ((u8 *)x002_get_unit_record(unit))[0x97]) {
        if ((s16)s317_monsters_left() > 60) {
            if (!x002_flag_test(0x11E))
                return 0;
            s1st_text_print(0x06062940, s1st_text_cell_addr(10, 10));
            s1st_wait_frames(30);
            return 0;
        }
        if ((s16)x012_e66(unit) == group)
            s = (u8 *)s317_slot_own(unit);
        else
            s = (u8 *)s317_slot_found(unit, (s16)group);
        if (!s) {
            if (!x002_flag_test(0x11E))
                return 0;
            s1st_text_print(0x06062944, s1st_text_cell_addr(10, 10));
            s1st_wait_frames(30);
            return 0;
        }
        *(u32 *)(rec + 116) = (s8)s[15] & 15;
        x012_e68(unit);
    }
    g = sc_unit_remap5((s16)group);
    ents = (u8 *)*(u32 *)(S317_ENTRANCES + g * 4 - 4);
    if (!ents)
        return 0;
    g16 = g;
    tbl = (u8 *)s317_slots(g16);
    for (i = 0; i < *(s16 *)(tbl + 8); i++) {
        if (ent > 0) {
            if (!(ents[i] & 32) && (ents[i] & 15) != (ent & 15))
                continue;
            if (((u8 *)x002_get_unit_record(unit))[0x97] == 0) {
                if (!(ents[i] & 64))
                    continue;
            } else if (((u8 *)x002_get_unit_record(unit))[0x97] && !(ents[i] & 0x80))
                continue;
        }
        for (r = 0; r <= 9; r++)
            for (dy = -r; dy <= r; dy++) {
                lim = r - (dy < 0 ? -dy : dy);
                for (dx = -lim; dx <= lim; dx++) {
                    if ((dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy) < r)
                        continue;
                    x = dx + *(s16 *)(tbl + i * 4 + 0xEFA);
                    y = dy + *(s16 *)(tbl + i * 4 + 0xEFC);
                    if ((u16)x > 64 || (u16)y > 64)
                        continue;
                    if (!(s16)s317_in_rect(x, y, ent, g16))
                        continue;
                    if ((s16)x012_cell_taken4(unit, x, y, g16))
                        continue;
                    rec[124] = x;
                    rec[126] = y;
                    rec[125] = 0;
                    rec[0x98] = g;
                    rec[0x99] = 1;
                    rec[0xA5] = 1;
                    return 1;
                }
            }
    }
    return 0;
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
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define FUN_06020dfc ((s32 (*)())0x06020DFC)
void f_0605F5DC(void);

ORIG(0x0605F5DC) void f_0605F5DC(void)
{
  int iVar1;
  uint uVar2;
  int iVar3;
  int uVar4;
  short sVar5;
  short *psVar6;
  short *psVar7;
  short *psVar8;
  uint uVar9;
  int local_24;
  
  s1st_15620();
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_slTranslate((*(volatile u32 *)0x06066510),(*(volatile u32 *)0x06066514),(*(volatile u32 *)0x06066518));
  s1st_09B54(0);
  s1st_09ADC((s16)((int)(short)iVar1));
  s1st_09A64(0);
  s1st_slScale(0x10000,0x10000,0x10000);
  uVar9 = 0;
  s1st_170DC(0x6063854);
  iVar1 = 0;
  local_24 = 0;
  do {
    sVar5 = *(short *)(iVar1 + 0x60664d0U);
    if (sVar5 == 0) {
      iVar3 = *(int *)(((u8 *)0x06066174) + local_24) + *(int *)(uVar9 * 4 + 0x60662d8);
      *(int *)(((u8 *)0x06066174) + local_24) = iVar3;
      if ((uVar9 & 1) == 0) {
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0xffff;
        }
        /* original: dmuls by 0xB60B60B7, helper 0x06020DFC (>>8), sign fix = x / 360, then doubled */
        uVar4 = ((short)((uint)iVar3 >> 0x10) * 0x10000) / 360;
        sVar5 = (short)uVar4 * 2;
      }
      else {
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0xffff;
        }
        uVar4 = ((short)((uint)iVar3 >> 0x10) * -0x20000) / 360;
        sVar5 = (short)uVar4;
      }
      iVar3 = s1st_cos((s16)((int)sVar5));
      *(int *)(local_24 + 0x6066170U) = *(int *)(local_24 + 0x6066170U) + iVar3 * 2;
      psVar8 = (short *)(iVar1 + 0x6066350);
      *psVar8 = *psVar8 + *(short *)(iVar1 + 0x6066390);
      psVar6 = (short *)(iVar1 + 0x60663d0);
      *psVar6 = *psVar6 + *(short *)(iVar1 + 0x6066410);
      psVar7 = (short *)(iVar1 + 0x6066450);
      *psVar7 = *psVar7 + *(short *)(iVar1 + 0x6066490);
      s1st_15620();
      s1st_slTranslate(*(int *)(local_24 + 0x6066170U),*(int *)(((u8 *)0x06066174) + local_24),
                       *(int *)(((u8 *)0x06066178) + local_24));
      s1st_09A64((int)*psVar6);
      s1st_09ADC((int)*psVar8);
      s1st_09B54((int)*psVar7);
      s1st_slScale(0x10000,0x10000,0x10000);
      s1st_170DC(0x60638b8);
      s1st_15650();
      if ((int)0x3c0000 < *(int *)(((u8 *)0x06066174) + local_24)) {
        uVar2 = s1st_rand16();
        if ((uVar2 & 1) == 0) {
          uVar2 = s1st_rand16();
          iVar3 = (uVar2 + ((int)uVar2 / 0x3c + ((int)uVar2 >> 0x1f) +
                           (uint)((uVar2 & 0x80000000) != 0)) * -0x3c) * 0x10000;
        }
        else {
          uVar2 = s1st_rand16();
          iVar3 = (uVar2 + ((int)uVar2 / 100 + ((int)uVar2 >> 0x1f) +
                           (uint)((uVar2 & 0x80000000) != 0)) * -100) * -0x10000;
        }
        *(int *)(local_24 + 0x6066170U) = iVar3;
        *(dword *)(((u8 *)0x06066174) + local_24) = (*(volatile u32 *)0x06066514) - 0x640000;
        uVar2 = s1st_rand16();
        if ((uVar2 & 1) == 0) {
          uVar2 = s1st_rand16();
          iVar3 = (uVar2 + ((int)uVar2 / 100 + ((int)uVar2 >> 0x1f) +
                           (uint)((uVar2 & 0x80000000) != 0)) * -100) * -0x10000;
        }
        else {
          uVar2 = s1st_rand16();
          iVar3 = (uVar2 + ((int)uVar2 / 100 + ((int)uVar2 >> 0x1f) +
                           (uint)((uVar2 & 0x80000000) != 0)) * -100) * 0x10000;
        }
        *(int *)(((u8 *)0x06066178) + local_24) = iVar3;
        s1st_rand16();
        *(dword *)(uVar9 * 4 + 0x60662d8) = 0x10000;
        *(undefined2 *)(iVar1 + 0x6066450) = 0;
        *(undefined2 *)(iVar1 + 0x60663d0) = 0;
        *(undefined2 *)(iVar1 + 0x6066350) = 0;
        uVar2 = s1st_rand16();
        /* helper 0x06020DFC is >>8; (rand % 10 << 16) / 360 */
        *(ushort *)(0x6066390 + iVar1) = (short)((((int)uVar2 % 10) * 0x10000) / 360);
        uVar2 = s1st_rand16();
        /* helper 0x06020DFC is >>8; (rand % 10 << 16) / 360 */
        *(ushort *)(0x6066410 + iVar1) = (short)((((int)uVar2 % 10) * 0x10000) / 360);
        uVar2 = s1st_rand16();
        /* helper 0x06020DFC is >>8; (rand % 10 << 16) / 360 */
        *(ushort *)(0x6066490 + iVar1) = (short)((((int)uVar2 % 10) * 0x10000) / 360);
        uVar2 = s1st_rand16();
        *(ushort *)(iVar1 + 0x60664d0) =
             (short)uVar2 +
             ((short)((int)uVar2 / 0x3c) + (short)((int)uVar2 >> 0x1f) +
             (ushort)((uVar2 & 0x80000000) != 0)) * -0x3c;
      }
    }
    else {
      *(short *)(iVar1 + 0x60664d0U) = sVar5 + -1;
    }
    iVar1 = iVar1 + 2;
    uVar9 = uVar9 + 1;
    local_24 = local_24 + 0xc;
  } while ((int)uVar9 < 0x1e);
  s1st_15650();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F2F8(void);

ORIG(0x0605F2F8) void f_0605F2F8(void)
{
  int iVar1;
  int iVar3;
  int iVar6;
  int r;
  int *piVar5;
  
  /* unit_path_to reads r4 only: the original passes nothing else */
  iVar1 = x012_unit_path_to(0x36);
  (*(volatile u32 *)0x06066510) = *(undefined4 *)(iVar1 + 0xc);
  iVar1 = x012_unit_path_to(0x36);
  (*(volatile u32 *)0x06066514) = *(undefined4 *)(iVar1 + 0x10);
  iVar1 = x012_unit_path_to(0x36);
  (*(volatile u32 *)0x06066518) = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = x002_get_unit_record(0x36);
  if (*(char *)(iVar1 + 0x98) == '\x04') {
    (*(volatile u16 *)0x0606384A) = 0x25;
    (*(volatile u16 *)0x060638AE) = 0x24;
  }
  else {
    (*(volatile u16 *)0x0606384A) = 0x4f;
    (*(volatile u16 *)0x060638AE) = 0x50;
  }
  iVar6 = 0;
  piVar5 = (int *)0x6066170;
  iVar1 = 0;
  do {
    if (((s1st_rand16() % 10) & 1) == 0) {
      r = s1st_rand16();
      iVar3 = r % 60;
    }
    else {
      r = s1st_rand16();
      iVar3 = -(r % 100);
    }
    *piVar5 = iVar3 << 0x10;
    iVar3 = x012_unit_path_to(0x36);
    piVar5[1] = *(int *)(iVar3 + 0x10) - 0x640000;
    if (((s1st_rand16() % 10) & 1) == 0) {
      r = s1st_rand16();
      iVar3 = -(r % 100);
    }
    else {
      r = s1st_rand16();
      iVar3 = r % 100;
    }
    piVar5[2] = iVar3 << 0x10;
    r = s1st_rand16();
    *(int *)(iVar6 * 4 + 0x60662d8) = ((r % 2) + 1) * 0x10000;
    *(s16 *)(iVar1 + 0x6066450) = 0;
    *(s16 *)(iVar1 + 0x60663d0) = 0;
    *(s16 *)(iVar1 + 0x6066350) = 0;
    r = s1st_rand16();
    *(s16 *)(iVar1 + 0x6066390) = (((r % 4) * 0x10000) / 0x168);
    r = s1st_rand16();
    *(s16 *)(iVar1 + 0x6066410) = (((r % 4) * 0x10000) / 0x168);
    r = s1st_rand16();
    *(s16 *)(iVar1 + 0x6066490) = (((r % 4) * 0x10000) / 0x168);
    r = s1st_rand16();
    iVar6 = iVar6 + 1;
    *(s16 *)(iVar1 + 0x60664d0) = (s16)(r % 40);
    piVar5 = piVar5 + 3;
    iVar1 = iVar1 + 2;
  } while (iVar6 < 0x1e);
  s1st_task_add(FN(0x0605F5DC),0x100);
  return;
}


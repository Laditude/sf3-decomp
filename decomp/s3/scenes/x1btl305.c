/* X1BTL305.BIN: S3 battle 5's own code (header hooks, the intro and the cutscenes inside the battle).
 *
 * Characters: 7 Julian, 31 Gracia, 32 Donhort, 40 Kate, 45 and 61-67 the scene's actors, 0x80 the first monster,
 * 60 the force leader's portrait. Four gates (0-3), each opened by its event flag 0x280 + k: two map cells copied
 * from the template cell (12, 5) and the camera swung to it. Calls to 0x06070000 + 12k inside a cutscene bracket
 * (X002 68/69) are X022's; outside one (the AI hooks) X012's. */
#include "scene.h"

#define s1st_fade_white     CALLF(0x06014284, void, (u32, s32))     /* to white (layers, frames) */
#define s1st_hooks_clear    CALLF(0x06010708, void, (void))
#define s1st_task_stop      CALLF(0x060150CC, void, (void))
#define s1st_jobs_clear     CALLF(0x06010BA8, void, (void))         /* the frame callbacks reset */
#define s1st_dsp_stop       CALLF(0x060150F0, void, (void))
#define x005_shake          CALLF(0x0603CAB0, void, (s32, s32))     /* X005 36: the camera shaken (strength, frames) */
#define x006_light_rec      CALLF(0x06043E5C, u8 *, (void))         /* X006 29: the light record */
#define x006_light_shift    CALLF(0x06043E2C, void, (s32, s32, s32))   /* X006 28: the light's colour stepped */
#define x006_gouraud_entry  CALLF(0x06043E20, void, (s32, u32))     /* X006 25: a Gouraud table entry */
#define x007_cutscene_open  CALLF(0x060545CC, s32, (s32))           /* X007 17: HUD off, scene stub 16, X002 68 */
#define x022_mapobj_get     CALLF(0x06070408, u8 *, (s32))          /* X022 86: a map object by id */
#define x022_mapobj_script  CALLF(0x06070414, void, (u8 *, u32))    /* X022 87 */
#define x022_mapobj_place   CALLF(0x06070450, void, (u8 *, s32, s32))   /* X022 92: (object, x, z) */
#define x022_yes_no         CALLF(0x0607045C, s32, (s32, s32))      /* X022 93: 0 = yes */
#define x022_free_sprites   CALLF(0x06070468, void, (void))         /* X022 94 */
#define x022_balloon        CALLF(0x06070474, void, (s32, s32))     /* X022 95: an icon over an actor */
#define x022_sync_grid      CALLF(0x06070480, void, (s32))          /* X022 96: an actor's cell back to its unit */
#define x012_set_ai_mode    CALLF(0x060701BC, void, (s32, s32))     /* X012 37 */
#define b305_cell_copy      CALLF(0x0605F8D8, void, (s32, s32, s32, s32, s32, s32))   /* lib_scn02: a map block
                                                                    copied (sx, sy, dx, dy, w, h) */
#define b305_place_test     CALLF(0x060612B0, s32, (s32, s32, s32)) /* lib_scn02: (kind, x, y) */

#define MSG                 MEM32(0x06023B04)       /* the message X022 19 says next */
#define FADE_MASK           MEM32(0x06023AF0)       /* the cutscene fade's layers and length */
#define FADE_LEN            MEM32(0x06023AF4)
#define CAM                 ((u16 *)MEM32(0x0603CA80))   /* X005 32: the camera block (+0 pitch, +2 yaw) */
#define CAM_ANG             ((u16 *)MEM32(0x0603CA20))   /* X005 24: the camera's angles */
#define GATE_CELLS          ((const s16 *)0x06063658)   /* per gate two cells {x, y} */
#define GATE_VIEW           ((const s16 *)0x06063678)   /* per gate {camera x, z, yaw} */
#define WAIT_SCRIPT         ((u32 *)0x0606388C)     /* a script whose wait (after 0x80020000) is randomised */
#define WAIT_BASE           MEMS32(0x06066880)      /* its shortest wait */
#define GREY_TABLE          (*(u16 **)(MEM32(0x060668F0) + 4))   /* the map's 32 Gouraud colours */
#define CELL_POS(c)         (((c) * 32 + 16) << 16) /* a cell's centre (16.16) */
#define ON_FIELD(r)         ((r)[0x99])             /* unit record: on the field */
#define UNIT_TABLE(r)       ((r)[0x98])

void b305_intro(void);
void b305_gate_open(s16 k);
s32 b305_seal(void);
void b305_force_returns(void);
void b305_light_back(void);

/* stub 4: the intro, once (flag 0xC22) */
ORIG(0x0605E294) s32 b305_start(void)
{
    if (!x002_flag_test(0xC22)) {
        b305_intro();
        x002_flag_set(0xC22);
    }
    return 0;
}

/* stub 6: the gates whose switch flags are set open */
ORIG(0x0605E2CC) s32 b305_gates_check(void)
{
    s16 flags[4];
    s32 k;

    flags[0] = 0x259;
    flags[1] = 0x252;
    flags[2] = 0x257;
    flags[3] = 0x254;
    for (k = 0; k <= 3; k++)
        if (x002_flag_test((u16)flags[k]))
            b305_gate_open(k);
    return 0;
}

/* stub 8: the first monster's on-field byte cleared once it is down */
ORIG(0x0605E338) s32 b305_boss_down(void)
{
    if (*(s16 *)((u8 *)x002_get_unit_record(0x80) + 0x82) <= 0
        && ((u8 *)x002_get_unit_record(0x80))[0x99])
        ((u8 *)x002_get_unit_record(0x80))[0x99] = 0;
    return 0;
}

/* stub 14: the leader's line 0xA17, or 0xA18 once the seal is broken (flag 0x284) */
ORIG(0x0605E3A0) s32 b305_leader_line(void)
{
    x002_cutscene_begin();
    if (!x002_flag_test(0x284))
        MSG = 0xA17;
    else
        MSG = 0xA18;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* stub 15: a unit standing on terrain 10 makes the leader speak (0x9EC for 42 Edmund, 0x9ED or 0x9EE at random for
 * 43 and 31 Gracia, 0x9EB for the others); 1 when spoken */
ORIG(0x0605E3F8) s32 b305_terrain_line(s16 unit)
{
    u8 *r = (u8 *)x002_get_unit_record(unit);

    if (!r)
        return 0;
    if (MEM8(0x060B6001 + r[0x7E] * 128 + r[0x7C] * 2) != 10)
        return 0;
    x002_cutscene_begin();
    x003_msg_arg_set(unit, 1);
    if (unit == 42)
        MSG = 0x9EC;
    else if (unit == 43 || unit == 31) {
        if (s1st_rand_n(0x100) <= 0)
            MSG = 0x9EE;
        else
            MSG = 0x9ED;
    } else
        MSG = 0x9EB;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 1;
}

/* stub 16: the open gates' cells set again (after the map was rebuilt) */
ORIG(0x0605E4D0) s32 b305_gates_cells(void)
{
    s32 k, j;
    const s16 *c;

    for (k = 0; k <= 3; k++)
        if (x002_flag_test(k + 0x280))
            for (j = 0; j <= 1; j++) {
                c = GATE_CELLS + (j * 2 + k * 4);
                b305_cell_copy(12, 5, c[0], c[1], 1, 1);
                sc_map_copy_terrain(12, 5, c[0], c[1], 1, 1);
            }
    return 0;
}

/* stub 17: after a turn, the seal scene when its condition holds */
ORIG(0x0605E564) s32 b305_after_turn(s32 on)
{
    if (!on)
        return 0;
    return b305_seal();
}

/* the intro: 45 walks in, Julian and the others follow; the camera rig looks over the field (61, 62); talk, then the
 * battle's files and the map reloaded */
ORIG(0x0605E584) void b305_intro(void)
{
    u8 *eye, *target;

    x007_cutscene_open(0);
    x022_load_char_sprites(0x06063874, 0x2D0000);
    s1st_load_wait();
    x022_cutscene_start(0x06063784);
    x022_camera_move(0x1300000, -1, 0x6900000, 0);
    CAM[1] = 0xD556;
    CAM_ANG[0] = CAM[0];
    CAM_ANG[1] = CAM[1];
    ((u8 *)x022_actor_get(32))[0x5C] = 0;
    ((u8 *)x022_actor_get(40))[0x5C] = 0;
    ((u8 *)x022_actor_get(31))[0x5C] = 0;
    ((u8 *)x022_actor_get(61))[0x5C] = 0;
    ((u8 *)x022_actor_get(63))[0x5D] = 0;
    ((u8 *)x022_actor_get(64))[0x5D] = 0;
    ((u8 *)x022_actor_get(62))[0x62] |= 2;
    ((u8 *)x022_actor_get(62))[0x5C] |= 0x40;
    s1st_fade_in(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    x022_actor_set_anim(45, 2);
    x022_actor_walk_to(45, 0x1500000, 0x6900000);
    x022_wait(16);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x1100000, 0x6900000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(45, 1);
    MSG = 0x985;
    x022_say(45, 0x80);
    x022_actor_turn_to(45, -0x4000);
    x022_wait(16);
    ((u8 *)x022_actor_get(32))[0x5C] = 1;
    ((u8 *)x022_actor_get(40))[0x5C] = 1;
    ((u8 *)x022_actor_get(31))[0x5C] = 1;
    ((u8 *)x022_actor_get(61))[0x5C] = 1;
    x022_actor_walk_to(32, 0x1100000, 0x6D00000);
    x022_actor_walk_to(31, 0x1100000, 0x6B00000);
    x022_actor_walk_to(61, 0x1100000, 0x6700000);
    x022_actor_walk_to(40, 0xF00000, 0x6A00000);
    x022_wait(16);
    x022_actor_set_anim(31, 1);
    x022_actor_set_anim(61, 1);
    x022_wait(16);
    x022_actor_set_anim(32, 1);
    x022_actor_set_anim(40, 1);
    x022_actor_run_script(32, 0x06063594);
    x022_actor_run_script(40, 0x06063594);
    x022_actor_run_script(31, 0x06063594);
    x022_actor_run_script(61, 0x06063594);
    x022_wait(48);
    x022_actor_run_script(31, 0x06063428);
    x022_actor_turn_toward(31, 45);
    x022_actor_run_script(61, 0x06063428);
    x022_actor_turn_toward(61, 45);
    x022_actor_run_script(32, 0x06063428);
    x022_actor_turn_toward(32, 45);
    x022_actor_run_script(40, 0x06063428);
    x022_actor_turn_toward(40, 45);
    x022_wait(32);
    x022_actor_set_anim(45, 3);
    x022_actor_wait_anim(45);
    x022_say(45, 0x80);
    x022_actor_turn_to(40, 0x2000);
    x022_balloon(40, 0);
    x022_actor_boing(40, 1);
    x022_actor_wait_script(40);
    x022_wait(32);
    x022_actor_turn_to(45, 0x2000);
    x022_actor_turn_to(7, 0x2000);
    x022_actor_turn_to(31, 0x2000);
    x022_actor_turn_to(32, 0x2000);
    x022_actor_turn_to(61, 0x2000);
    eye = (u8 *)x022_actor_get(63);
    target = (u8 *)x022_actor_get(64);
    x022_camrig_start();
    x022_camrig_bind(eye, target, 1);
    x022_wait(16);
    x022_obj_move_frames(eye, 0x740000, 0xFF800000, 0x5440000, 0x24);
    x022_wait(12);
    x022_obj_move_frames(target, 0x1F00000, 0xFFF40000, 0x7C90000, 0x18);
    x022_obj_wait_move(target);
    x022_say(40, 0x80);
    s1st_sound_cmd(0x249);
    x022_actor_run_script(62, 0x060636F8);
    x022_wait(24);
    x022_obj_move_frames(eye, 0x25D0000, 0xFFB40000, 0x5B60000, 0x18);
    x022_wait(16);
    x022_say(32, 0x80);
    x022_say(45, 0x80);
    x022_obj_set_pos3(eye, 0x2B70000, 0xFEEF0000, 0x5AE0000);
    x022_obj_set_pos3(target, 0x1300000, 0xFFE00000, 0x6900000);
    x022_wait(16);
    x022_actor_turn_toward(7, 45);
    x022_actor_turn_toward(31, 45);
    x022_actor_turn_toward(61, 45);
    x022_actor_turn_toward(32, 45);
    x022_actor_turn_toward(40, 45);
    x022_balloon(7, 7);
    x022_balloon(31, 7);
    x022_balloon(61, 7);
    x022_balloon(32, 7);
    x022_balloon(40, 7);
    x022_wait(30);
    x022_actor_set_anim(45, 4);
    x022_actor_wait_anim(45);
    x022_say(45, 0x80);
    x022_actor_boing(7, 1);
    x022_actor_boing(31, 1);
    x022_actor_boing(61, 1);
    x022_actor_boing(32, 1);
    x022_actor_boing(40, 1);
    x022_wait(30);
    x022_actor_turn_to(45, -0x8000);
    x022_wait(16);
    x022_obj_set_pos3(eye, 0x1E30000, 0xFFAC0000, 0x3170000);
    x022_obj_set_pos3(target, 0x1580000, 0xFFFC0000, 0x5010000);
    x022_wait(32);
    x022_obj_move_frames(eye, 0x25A0000, 0xFF800000, 0x5F30000, 0x69);
    x022_wait(30);
    x022_say(45, 0x80);
    x022_obj_wait_move(target);
    x022_wait(16);
    x022_obj_move_frames(target, 0x1300000, 0xFFE00000, 0x6900000, 0x30);
    x022_wait(12);
    x022_obj_move_frames(eye, 0x2B70000, 0xFEEF0000, 0x5AE0000, 0x10);
    x022_obj_wait_move(eye);
    x022_obj_wait_move(target);
    x022_actor_turn_toward(61, 45);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_say(61, 0x80);
    x022_actor_set_anim(45, 3);
    x022_actor_wait_anim(45);
    x022_wait(16);
    x022_say(31, 0x80);
    x022_actor_boing(7, 1);
    x022_actor_boing(45, 1);
    x022_actor_boing(61, 1);
    x022_actor_boing(32, 1);
    x022_actor_boing(40, 1);
    x022_wait(30);
    x022_actor_turn_toward(40, 31);
    x022_say(40, 0x80);
    x022_actor_turn_to(31, 0x6000);
    x022_wait(16);
    x022_say(31, 0x80);
    x022_actor_turn_toward(40, 45);
    x022_actor_boing(45, 1);
    x022_actor_wait_script(45);
    x022_actor_turn_toward(45, 31);
    x022_say(45, 0x80);
    x022_actor_boing(7, 1);
    x022_actor_boing(61, 1);
    x022_actor_boing(32, 1);
    x022_actor_boing(40, 1);
    x022_wait(30);
    x022_actor_set_anim(45, 3);
    x022_say(45, 0x80);
    x022_actor_wait_anim_id(45, 3);
    x022_actors_face_each_other(7, 31);
    x022_wait(30);
    x022_actor_turn_toward(7, 45);
    x022_actor_turn_toward(31, 45);
    x022_say(45, 0x80);
    x022_actor_boing(32, 2);
    x022_actor_wait_script(32);
    x022_say(32, 0x80);
    x022_actor_set_anim(45, 4);
    x022_say(45, 0x80);
    x022_actor_wait_anim_id(45, 4);
    x022_actors_face_each_other(7, 31);
    x022_wait(30);
    x022_actor_turn_toward(7, 45);
    x022_actor_turn_toward(31, 45);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(16);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_actor_turn_toward(61, 7);
    x022_say(61, 0x80);
    x022_wait(30);
    s1st_file_load(0x1CE, 0);
    x002_scene_load_files(1);
    s1st_fade_to_black(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hooks_clear();
    s1st_task_stop();
    s1st_jobs_clear();
    x002_scene_load_files(2);
    if (x002_flag_test(0x131))
        x002_scene_load_files(12);
    s1st_dsp_stop();
    s1st_load_wait();
}

/* a script's random wait: the word after its 0x80020000 set to WAIT_BASE + rand16() / 16 % WAIT_BASE */
ORIG(0x0605ED2C) s32 b305_wait_random(void)
{
    s32 n = 0, r, m, q;
    u32 *p = WAIT_SCRIPT;

    while (*p++ != 0x80020000)
        n++;
    r = s1st_rand16() >> 4;
    m = WAIT_BASE;
    q = s1st___sdivsi3(r, m);
    WAIT_SCRIPT[n + 2] = m + (r - q * m);
    return 0;
}

/* an object's +0x68 set to 1 once its +0x2C runs out */
ORIG(0x0605EDA8) void b305_obj_timeout(u8 *o)
{
    if (*(s32 *)(o + 0x2C) <= 0)
        *(u16 *)(o + 0x68) = 1;
}

/* the gate scene after the battle: 66 hammers at the seal, 67 and 63 strike, the force flees the shaking ground and
 * 45 asks Julian a question (yes: message 0x9A7); Julian leaves last */
ORIG(0x0605EDBC) void b305_escape(void)
{
    u8 *eye, *target;

    s1st_file_load(0x1D7, 0);
    s1st_fade_to_black(0x73, 30);
    s1st_fade_wait();
    x002_cutscene_begin();
    x022_free_sprites();
    x022_load_char_sprites(0x06063BBC, 0x234000);
    s1st_load_wait();
    x022_cutscene_start(0x06063A84);
    x022_camera_move(0x1700000, -1, 0x3D00000, 0);
    CAM[1] = 0x6AAA;
    CAM_ANG[0] = CAM[0];
    CAM_ANG[1] = CAM[1];
    x022_actor_set_anim(62, 0);
    ((u8 *)x022_actor_get(63))[0x5D] = 0;
    ((u8 *)x022_actor_get(63))[0x5C] = 0;
    ((u8 *)x022_actor_get(64))[0x5C] = 0;
    ((u8 *)x022_actor_get(65))[0x5C] = 0;
    eye = (u8 *)x022_actor_get(64);
    target = (u8 *)x022_actor_get(65);
    WAIT_BASE = 30;
    ((u8 *)x022_actor_get(66))[0x5C] = 0;
    ((u8 *)x022_actor_get(67))[0x5C] = 0;
    s1st_fade_in(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    x022_camrig_start();
    x022_camrig_bind(eye, target, 1);
    x022_wait(30);
    MSG = 0x99B;
    x022_actor_set_anim(61, 3);
    x022_say(61, 0x80);
    x022_actor_wait_anim_id(61, 3);
    x022_obj_move_frames(eye, 0xCE0000, 0xFFD70000, 0x4E10000, 0x30);
    x022_obj_move_frames(target, 0x1D60000, 0xFFEC0000, 0x3350000, 0x30);
    x022_wait(32);
    x022_actor_set_anim(40, 4);
    x022_actor_wait_anim(40);
    x022_say(40, 0x80);
    x022_obj_wait_move(eye);
    x022_obj_wait_move(target);
    x022_actor_boing(32, 1);
    x022_say(32, 0x80);
    x022_actor_wait_script(32);
    s1st_sound_cmd(0xFA);
    s1st_wait_frames(1);
    s1st_sound_cmd(0xF0);
    WAIT_BASE = 8;
    x022_wait(45);
    s1st_sound_cmd(0x226);
    s1st_wait_frames(15);
    x022_balloon(7, 0);
    x022_balloon(32, 0);
    x022_balloon(45, 0);
    x022_balloon(40, 0);
    x022_balloon(31, 0);
    x022_balloon(61, 0);
    x022_wait(30);
    s1st_sound_cmd(0x16);
    x022_obj_move_frames(eye, 0x22C0000, 0xFFFD0000, 0x4EA0000, 0x30);
    x022_obj_move_frames(target, 0x1640000, 0xFFB60000, 0x3230000, 0x30);
    x022_wait(60);
    ((u8 *)x022_actor_get(62))[0x5C] = 0;
    ((u8 *)x022_actor_get(66))[0x5C] = 1;
    x022_actor_set_anim(66, 4);
    x022_wait(8);
    s1st_sound_cmd(0x226);
    x022_wait(22);
    x022_actor_set_anim(66, 3);
    x022_wait(24);
    x022_actor_set_anim(66, 4);
    x022_wait(8);
    s1st_sound_cmd(0x226);
    x022_wait(22);
    x022_actor_set_anim(66, 3);
    x022_wait(24);
    x022_actor_set_anim(66, 4);
    x022_wait(8);
    s1st_sound_cmd(0x226);
    x022_wait(22);
    x022_actor_set_anim(66, 3);
    x022_wait(24);
    x022_wait(60);
    ((u8 *)x022_actor_get(66))[0x5C] = 0;
    ((u8 *)x022_actor_get(67))[0x5C] = 1;
    x022_actor_set_anim(67, 2);
    x022_wait(30);
    x022_actor_run_script(67, 0x06063980);
    x022_actor_run_script(63, 0x060639C8);
    x022_flash(1);
    x022_wait(2);
    x022_flash(1);
    ((u8 *)x022_actor_get(63))[0x5C] = 1;
    x022_actor_wait_script(63);
    x005_shake(0x40000, 8);
    x022_wait(30);
    x022_actor_set_anim(67, 3);
    x022_wait(30);
    sc_obj_script(0xBC, 0x06063A3C);
    sc_obj_wait_script(0xBC);
    s1st_sound_cmd(0x222);
    x022_flash(1);
    x022_flash_wait();
    x005_shake(0x60000, 8);
    x022_flash(1);
    x022_flash_wait();
    x022_wait(22);
    x005_shake(0x40000, 8);
    x022_wait(24);
    x005_shake(0x70000, 8);
    sc_obj_script(0xBB, 0x06063A3C);
    sc_obj_wait_script(0xBB);
    x022_balloon(7, 0);
    x022_balloon(31, 0);
    x022_balloon(32, 0);
    x022_balloon(61, 0);
    x022_balloon(40, 0);
    x022_balloon(45, 0);
    x022_actor_hop(7, 1);
    x022_actor_hop(31, 1);
    x022_actor_hop(32, 1);
    x022_actor_hop(61, 1);
    x022_actor_hop(40, 1);
    x022_actor_hop(45, 1);
    s1st_sound_cmd(0x227);
    x005_shake(0x40000, 8);
    FADE_LEN = 1;
    s1st_fade_white(FADE_MASK, 1);
    s1st_fade_wait();
    x022_actor_set_pos(67, 0x10000000, 0x10000000);
    FADE_LEN = 0x30;
    s1st_fade_in(FADE_MASK, 0x30);
    s1st_fade_wait();
    FADE_LEN = 30;
    x022_wait(32);
    x005_shake(0x20000, 8);
    x022_obj_move_frames(eye, 0xA20000, 0xFFAD0000, 0x4A00000, 0x5A);
    x022_obj_move_frames(target, 0x17E0000, 0xFFEB0000, 0x38B0000, 0x5A);
    x022_wait(32);
    x005_shake(0, 8);
    s1st_sound_cmd(0xF0);
    x022_wait(32);
    x022_actor_set_speed(45, 0x20000, 0x10000);
    x022_actor_set_anim(45, 2);
    x022_actor_walk_to(45, 0x1700000, 0x3B00000);
    x022_actor_wait_move(45);
    x022_actor_set_anim(45, 1);
    x022_actor_boing(45, 1);
    x022_actor_wait_script(45);
    x022_actor_set_speed(45, 0x40000, 0x20000);
    x022_say(45, 0x80);
    x022_obj_move_frames(eye, 0x22B0000, 0xFF3C0000, 0x5580000, 0x30);
    x022_obj_move_frames(target, 0x1900000, 0xFFF80000, 0x3F00000, 0x20);
    x022_wait(24);
    s1st_sound_cmd(0xF9);
    s1st_wait_frames(1);
    x022_actors_face_each_other(31, 7);
    x022_wait(30);
    x022_actor_turn_to(31, -0x8000);
    x022_actor_turn_to(7, -0x8000);
    x022_obj_wait_move(eye);
    x022_obj_wait_move(target);
    x022_wait(30);
    x022_actor_boing(40, 1);
    x022_actor_wait_script(40);
    x022_say(40, 0x80);
    x022_say(32, 0x80);
    x022_actor_boing(32, 1);
    x022_actor_wait_script(32);
    x022_actor_turn_toward(32, 40);
    x022_say(32, 0x80);
    x022_actor_turn_toward(40, 32);
    x022_actor_set_anim(40, 3);
    x022_actor_wait_anim(40);
    x022_wait(30);
    x022_actor_turn_toward(32, 45);
    x022_actor_turn_toward(40, 45);
    x022_wait(16);
    x022_actor_boing(45, 2);
    x022_actor_wait_script(45);
    x022_say(45, 0x80);
    x022_actor_boing(31, 1);
    x022_actor_wait_script(31);
    x022_wait(16);
    x022_actor_turn_toward(31, 45);
    x022_say(31, 0x80);
    x022_actor_boing(45, 1);
    x022_actor_wait_script(45);
    x022_wait(24);
    x022_actor_turn_toward(45, 31);
    x022_wait(16);
    x022_actor_boing(31, 1);
    x022_actor_wait_script(31);
    x022_say(31, 0x80);
    x022_wait(16);
    x022_actor_boing(45, 1);
    x022_actor_wait_script(45);
    x022_actor_turn_toward(31, 7);
    x022_wait(24);
    x022_actor_turn_toward(7, 31);
    x022_wait(24);
    x022_say_keep(31, 0x80);
    if (x022_yes_no(7, 0))
        MSG = 0x9A7;
    x022_say(31, 0x80);
    MSG = 0x9A8;
    x022_actor_turn_toward(45, 7);
    x022_actor_turn_toward(32, 7);
    x022_actor_turn_toward(40, 7);
    x022_actor_turn_toward(61, 7);
    x022_wait(16);
    x022_actor_set_anim(45, 3);
    x022_actor_set_anim(40, 3);
    x022_actor_wait_anim(40);
    x022_actor_set_anim(45, 1);
    x022_wait(16);
    x022_actor_turn_to(7, 0);
    x022_actor_boing(7, 1);
    x022_actor_wait_script(7);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(24);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_actor_boing(32, 1);
    x022_actor_boing(45, 1);
    x022_actor_boing(40, 1);
    x022_actor_boing(31, 1);
    x022_actor_wait_script(31);
    x022_wait(30);
    x022_actor_set_speed(61, 0x40000, 0x20000);
    x022_actor_set_speed(45, 0x60000, 0x30000);
    x022_actor_set_speed(32, 0x40000, 0x20000);
    x022_actor_set_speed(40, 0x40000, 0x20000);
    x022_actor_set_speed(31, 0x40000, 0x20000);
    x022_actor_walk_to(61, 0x1900000, 0x3F00000);
    x022_actor_walk_to(45, 0x1900000, 0x3F00000);
    x022_actor_walk_to(32, 0x1900000, 0x3F00000);
    x022_actor_walk_to(40, 0x1900000, 0x3F00000);
    x022_actor_walk_to(31, 0x1900000, 0x3F00000);
    x022_wait(16);
    x022_actor_set_pos(61, 0x10000000, 0x10000000);
    x022_actor_set_pos(45, 0x10000000, 0x10000000);
    x022_actor_set_pos(32, 0x10000000, 0x10000000);
    x022_actor_set_pos(40, 0x10000000, 0x10000000);
    x022_actor_set_pos(31, 0x10000000, 0x10000000);
    x022_wait(24);
    x022_camrig_bind(eye, x022_actor_get(7), 0);
    x022_actor_turn_to(7, -0x4000);
    x022_wait(16);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0xB00000, 0x3B00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x900000, 0x3700000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x900000, 0x3100000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    s1st_fade_to_black(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    x022_camrig_stop();
    x002_cutscene_end();
}

/* gate k opens (once, flag 0x280 + k): the camera goes to it, the ground shakes and its two cells change */
ORIG(0x0605F794) void b305_gate_open(s16 k)
{
    const s16 *v, *c;
    s32 j;

    if (x002_flag_test(k + 0x280))
        return;
    x002_cutscene_begin();
    ((u8 *)x022_camera_obj())[0x5D] = 0;
    v = GATE_VIEW + (s16)(k * 3);
    x022_camera_move(v[0] << 16, 0xFFE00000, v[1] << 16, 1);
    CAM[1] = v[2];
    x022_camera_wait();
    x022_wait(24);
    x005_shake(0x20000, 8);
    x022_wait(30);
    s1st_sound_cmd(0x217);
    for (j = 0; j <= 1; j++) {
        c = GATE_CELLS + (s16)(k * 4) + j * 2;
        b305_cell_copy(12, 5, c[0], c[1], 1, 1);
        sc_map_copy_terrain(12, 5, c[0], c[1], 1, 1);
    }
    x002_flag_set(k + 0x280);
    x022_wait(16);
    x005_shake(0, 8);
    x002_cutscene_end();
}

/* the seal broken (flag 0x284) when the first entry of the turn list (0x060C8000) is the first monster: lightning
 * on it, its body flickers, sparks, a white flash, and the fallen force members come back (b305_force_returns);
 * 1 when it ran */
ORIG(0x0605FB3C) s32 b305_seal(void)
{
    s32 found = 0, k;
    s16 first;
    u8 *rec, *eye, *target, *bolt, *boss;
    s8 step;
    u32 c;
    s32 off, x, y, z;

    first = MEMS16(0x060C8000);
    for (k = 0; k < 32; k++)
        if (first == 0x80) {
            found = 1;
            break;
        }
    if (!found)
        return 0;
    x002_flag_set(0x284);
    x002_cutscene_begin();
    x022_tint_begin();
    rec = (u8 *)x002_get_unit_record(0x80);
    ON_FIELD(rec) = 1;
    UNIT_TABLE(rec) = 3;
    eye = (u8 *)x022_actor_get(61);
    target = (u8 *)x022_actor_get(62);
    x022_camrig_start();
    s1st_wait_frames(1);
    x022_camrig_bind(eye, target, 1);
    s1st_wait_frames(1);
    s1st_sound_cmd(0xFA);
    s1st_sound_cmd(0xF0);
    x022_obj_move_frames(eye, 0x1E60000, 0xFFA60000, 0x4A70000, 0x2D);
    x022_obj_move_frames(target, 0x18E0000, 0xFFF80000, 0x36B0000, 0x2D);
    x022_obj_wait_move(eye);
    x022_obj_wait_move(target);
    x002_flag_set(0x111);
    for (k = 0; k <= 8; k++) {
        x006_light_shift(-1, -1, -1);
        s1st_wait_frames(1);
    }
    x002_flag_clear(0x111);
    x022_wait(15);
    bolt = x022_mapobj_get(0x7C84);
    *(s32 *)(bolt + 28) = 0x10000;
    *(s32 *)(bolt + 24) = 0x300000;
    x022_mapobj_place(bolt, CELL_POS(rec[0x7C]), CELL_POS(rec[0x7E]));
    x022_mapobj_script(bolt, 0x06063554);
    x022_actor_tint(0x80, 0, 0, 0, 0, 0);
    x022_actor_tint(0x80, 1, 0x2108, 0x2108, 0x2108, 0x2108);
    x022_actor_set_pos(0x80, CELL_POS(rec[0x7C]), CELL_POS(rec[0x7E]));
    x022_actor_run_script(0x80, 0x060634F4);
    boss = (u8 *)x022_actor_get(0x80);
    x005_shake(0x30000, 8);
    s1st_sound_cmd(0x21F);
    step = 0;
    for (k = 0; k <= 15; k++) {
        if (k == 3)
            s1st_sound_cmd(5);
        if (k == 12)
            s1st_sound_cmd(0x226);
        if (k > 5) {
            c = ((step + 8) & 31) << 10 | 0x108;
            x022_actor_tint(0x80, 1, c, c, c, c);
            step++;
        }
        z = *(s32 *)(boss + 20) + 0x100000;
        y = *(s32 *)(boss + 16);
        off = s1st_rand16();
        off += s1st_rand16();
        sc_spark_fx(*(s32 *)(boss + 12) - (off * 24 + 0xFFE00000), y, z);
        x022_wait(5);
        if (k > 5) {
            c = ((step + 8) & 31) << 10 | 0x108;
            x022_actor_tint(0x80, 1, c, c, c, c);
            step++;
        }
        z = *(s32 *)(boss + 20) + 0x100000;
        y = *(s32 *)(boss + 16);
        off = s1st_rand16();
        off += s1st_rand16();
        x = *(s32 *)(boss + 12);
        sc_spark_fx(x + (off * 24 + 0xFFE00000), y, z);
        x022_wait(5);
    }
    x005_shake(0, 8);
    x022_wait(30);
    FADE_LEN = 20;
    s1st_fade_white(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    b305_light_back();
    x022_actor_tint(0x80, 1, 0x4210, 0x4210, 0x4210, 0x4210);
    bolt[0x5C] = 0;
    x022_mapobj_place(bolt, 0x10000000, 0x10000000);
    s1st_fade_in(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    FADE_LEN = 30;
    x022_actor_wait_script(0x80);
    x022_sync_grid(0x80);
    x022_wait(15);
    s1st_sound_cmd(0x220);
    x022_obj_move_frames(eye, 0x1F10000, 0xFF9C0000, 0x4D00000, 60);
    x022_obj_wait_move(eye);
    MSG = 0x996;
    x022_say(60, 0x80);
    x022_say(45, 0x80);
    x022_say(60, 0x80);
    x022_say(45, 0x80);
    x022_say(60, 0x80);
    x022_camrig_stop();
    b305_force_returns();
    s1st_sound_cmd(0xF0);
    x022_wait(20);
    s1st_sound_cmd(0xF9);
    x022_tint_end();
    x002_cutscene_end();
    return 1;
}

/* every unit in the turn list (0x060C8000, -1 ended; at most 32) but the first monster is put back on the field
 * at its cell in a flash, with the message 0x97C naming it */
ORIG(0x0605FFCC) void b305_force_returns(void)
{
    s16 *list = (s16 *)0x060C8000;
    s32 k, unit;
    u8 *r;

    ((u8 *)x022_camera_obj())[0x5D] = 0;
    x022_camera_set_speed(0x100000, 0x80000);
    for (k = 0; k <= 31; k++) {
        unit = *list++;
        if (unit == -1)
            return;
        if (unit == 0x80)
            continue;
        r = (u8 *)x002_get_unit_record(unit);
        ON_FIELD(r) = 1;
        UNIT_TABLE(r) = 3;
        x022_camera_move(CELL_POS(r[0x7C]), 0, CELL_POS(r[0x7E]), 1);
        CAM[1] = 0xF778;
        CAM[0] = 0xEC00;
        x022_camera_wait();
        x022_actor_set_pos(unit, CELL_POS(r[0x7C]), CELL_POS(r[0x7E]));
        s1st_sound_cmd(0x22F);
        x022_actor_run_script(unit, 0x06063484);
        x022_actor_wait_script(unit);
        x022_sync_grid(unit);
        x003_msg_arg_set(unit, 1);
        x003_msg_window(0x97C, 0xA0, 0x90, 1);
    }
}

/* the light's 32 Gouraud colours put back from the map's table, applied for a frame (flag 0x111) */
ORIG(0x06060170) void b305_light_back(void)
{
    u16 *light = (u16 *)x006_light_rec();
    s32 k;
    u16 c;

    for (k = 0; k <= 31; k++, light++) {
        c = GREY_TABLE[k];
        light[0x26 / 2] = c;
        x006_gouraud_entry((s16)k, c);
    }
    x002_flag_set(0x111);
    x022_wait(1);
    x002_flag_clear(0x111);
}

/* stub 19 (AI override): monster 0x83 gets AI mode 1 once flag 0xF11 is set; never handles the turn */
ORIG(0x0606117C) s32 b305_ai_hook(s16 unit)
{
    if (unit == 0x83 && x002_flag_test(0xF11))
        x012_set_ai_mode(unit, 1);
    return 0;
}

/* stub 25 (placement filter): monster 0x83 only where b305_place_test(10, x, y) allows */
ORIG(0x060611B8) s32 b305_place_filter(s16 unit, s16 x, s16 y)
{
    if (unit != 0x83)
        return 1;
    if ((s16)b305_place_test(10, x, y) == 0)
        return 0;
    return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
/* 0x06063C44 is data (a record ending in 0xFFFF, pointed to from 0x06064C70), not a function: the finder took it for
 * code; written as an empty function it overwrote the battle's data and the reinforcements weren't placed (lockstep
 * sc8_complete, 4 Nov 2026). Marked DATA in the batches. */


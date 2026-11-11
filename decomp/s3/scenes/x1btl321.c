/* X1BTL321.BIN: battle scene (scene row 24) under a crumbling ceiling: monster 0x80 (the boss) brings stones down on
 * the first rows of the map (sc_units_in_rect over x 29-31), defeated monsters standing on 0xA2 cells fall through
 * the floor in a burst of debris (40 particles), reinforcements 0x8D-0x9E come once the boss acted (flag 0x2F0);
 * two talks (unit 31 with 56, unit 7 with monster 0x80) end with flag 0xC6F. The light orbits overhead. */
#include "scene.h"

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x101 the front, +0x2A/+0x2C the turn */
#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say (the fade block's +20) */
#define TURN_LIST           ((s16 *)0x060C8000)     /* the round's turn order, -1 ended */
#define CAMERA_POS          0x06023AE0
#define CAMERA_AT           0x06023AD0
#define CAMERA_ROLL         MEMS16(0x06023A1C)
#define DROP_SCRIPT         0x06062BBC              /* a unit dropping in */
#define FALL_SCRIPT         0x06062D64              /* a unit falling through the floor */
#define SPRITES_31          0x06062D30
#define SPRITES_7           0x06062D3A

/* the debris: 40 particles {s32 x, y, z, vx, vy, vz; s8 life (-1 free); s16 colour} from (DEBRIS_X, -DEBRIS_Y,
 * DEBRIS_Z) in cells; spawning while DEBRIS_ON isn't -1 (-2 while the last ones fall) with a chance of
 * DEBRIS_CHANCE / 100, one less each time */
#define DEBRIS              0x060652A0
#define DEBRIS_CHANCE       MEMS8(0x06065700)
#define DEBRIS_X            MEMS32(0x06065704)
#define DEBRIS_ON           MEMS8(0x06065708)
#define DEBRIS_Z            MEMS32(0x0606570C)
#define DEBRIS_Y            MEMS32(0x06065710)
#define DEBRIS_CORNERS      ((s32 *)0x06065720)     /* a particle's quad: four corners {x, z} */
#define DEBRIS_POLY         0x06062D44              /* its sprite command (+6 colour, +12 the four points) */

/* the light orbiting: its base and offsets, the camera kept */
#define LIGHT_BASE_Z        MEMS32(0x06062DD8)
#define LIGHT_BASE_Y        MEMS32(0x06062DDC)
#define LIGHT_BASE_X        MEMS32(0x06062DE0)
#define LIGHT_DZ            MEMS32(0x06062DE4)
#define LIGHT_DY            MEMS32(0x06062DE8)
#define LIGHT_DX            MEMS32(0x06062DEC)
#define LIGHT_ANG           MEMS16(0x06062DF0)
#define LIGHT_SHIFT         MEMS32(0x06062DF4)      /* +4 cleared with it */
#define CAMERA_KEPT         ((s32 *)0x06065208)

#define s1st_05544          CALLF(FN1ST(0x06005544), void, (u32, s32))    /* a sprite command queued at a depth */
#define s1st_sin            CALLF(FN1ST(0x06005804), s32, (s32))
#define s1st_cos            CALLF(FN1ST(0x060057E0), s32, (s32))
#define s1st_rot_x          CALLF(0x06009A64, void, (s32))
#define s1st_rot_y          CALLF(0x06009ADC, void, (s32))
#define s1st_09D0C          CALLF(FN1ST(0x06009D0C), void, (s32, s32))
#define s1st_to_screen      CALLF(FN1ST(0x0600C9F4), s32, (s32 *, s32 *)) /* a point to the screen (x, y): its depth */
#define s1st_mtx_load       CALLF(FN1ST(0x0600CC60), void, (u8 *))        /* the matrix loaded */
#define s1st_CD5C           CALLF(FN1ST(0x0600CD5C), void, (s32))
#define s1st_DEC0           CALLF(FN1ST(0x0600DEC0), void, (u32))
#define s1st_print_hex      CALLF(FN1ST(0x0600D2B4), void, (u32, s32))    /* eight hex digits into text cells */
#define s1st_mtx_push       CALLF(0x06015620, void, (void))
#define s1st_mtx_pop        CALLF(0x06015650, void, (void))
#define s1st_15676          CALLF(0x06015676, void, (void))        /* the unit matrix pushed */
#define x006_set_hooks      CALLF(0x06043D24, void, (u32))         /* X006 export 3 */
#define x006_light_set_vec  CALLF(0x06043E44, void, (s32, s32, s32))   /* export 27 */
#define x006_light_get      CALLF(0x06043E5C, u8 *, (void))        /* export 29 */
#define x007_unit_obj       CALLF(0x0605450C, u8 *, (s32))         /* X007 slot 1 */
#define x007_unit_obj_free  CALLF(0x060545D8, void, (u32))         /* X007 slot 18 */
#define x007_unit_sprite_refresh CALLF(0x060545F0, s32, (s32))     /* X007 slot 20 */
#define x022_actor_emote    CALLF(0x06070474, s32, (s32, s32))     /* X022 export 95 */

void floor_falls(void);
s32 floor_victims(s16 *out);
void debris_start(void);
void debris_frame(void);

/* header slot 8, a unit down: a defeated monster may ask to join; until flag 0xC6F, the boss down (and placed)
 * leaves the field, and the fallen fall through the floor. 1 once 0xC6F is set */
ORIG(0x0605E22C) s32 hdr_unit_down(s32 unit)
{
    sc_join_ask(unit);
    if (x002_flag_test(0xC6F))
        return 1;
    if (MEMS16(x002_get_unit_record(0x80) + 0x82) <= 0 && ((u8 *)x002_get_unit_record(0x80))[0x99])
        ((u8 *)x002_get_unit_record(0x80))[0x99] = 0;
    floor_falls();
    return 0;
}

/* header slot 14: message 0xA0A */
ORIG(0x0605E2AC) s32 hdr_14(void)
{
    x002_cutscene_begin();
    SAY_MSG = 0xA0A;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 17: in mode 1 every unit of the turn list drops onto its cell (the camera at each). 1 then, else 0 */
ORIG(0x0605E2F0) s32 hdr_drop_in(s32 mode)
{
    s16 *l = TURN_LIST;
    s16 id;
    u8 *rec;

    if (mode != 1)
        return 0;
    x002_cutscene_begin();
    for (id = *l; id != -1; id = *++l) {
        rec = (u8 *)x002_get_unit_record(id);
        x022_camera_move((rec[0x7C] * 32 + 16) << 16, -1, (rec[0x7E] * 32 + 16) << 16, 1);
        x022_actor_set_pos(id, (rec[0x7C] * 32 + 16) << 16, (rec[0x7E] * 32 + 16) << 16);
        x022_actor_run_script(id, DROP_SCRIPT);
        x022_camera_wait();
        x022_actor_wait_script(id);
    }
    x002_cutscene_end();
    return 1;
}

/* the talk of unit 31 with 56 (messages from 0x9DE; flag 0xC6F), then the scene's files reloaded */
ORIG(0x0605E3CC) s32 talk_31(void)
{
    s1st_sound_cmd(0xF0);
    s1st_wait_frames(2);
    s1st_sound_cmd(0x28F);
    x002_flag_set(0xC6F);
    x002_cutscene_begin();
    x022_actors_face_each_other(31, 0x80);
    x022_load_char_sprites(SPRITES_31, 0x2D0000);
    SAY_MSG = 0x9DE;
    x022_say(31, 0x80);
    x005_obj_set_sprite(x022_actor_get(31), -1);
    x022_actor_emote(56, 0);
    x022_actor_boing(56, 1);
    x022_actor_wait_script(56);
    x022_say_face(56, 0x80, 0xE6);
    x022_wait(10);
    x022_actor_set_anim(56, 3);
    x022_actor_wait_anim(56);
    x022_say_face(56, 0x80, 0xE6);
    x022_actor_boing(31, 1);
    x022_say(31, 0x80);
    x022_actor_wait_script(31);
    x022_actor_set_anim(56, 4);
    x022_say_face(56, 0x80, 0xE6);
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_say(31, 0x80);
    x022_actor_emote(56, 0);
    x022_actor_boing(56, 1);
    x022_actor_wait_script(56);
    x022_say_face(56, 0x80, 0xE6);
    x007_unit_sprite_refresh(31);
    x002_scene_load_files(99);
    return x002_cutscene_end();
}

/* the talk of unit 7 with monster 0x80 and 56 (messages from 0x9E6; flag 0xC6F), then the files reloaded */
ORIG(0x0605E544) s32 talk_7(void)
{
    s1st_sound_cmd(0xF0);
    s1st_wait_frames(2);
    s1st_sound_cmd(0x28F);
    x002_flag_set(0xC6F);
    x002_cutscene_begin();
    x022_load_char_sprites(SPRITES_7, 0x2D0000);
    x022_actors_face_each_other(7, 0x80);
    SAY_MSG = 0x9E6;
    x022_say_face(0x80, 0x80, 0xE6);
    x022_actor_boing(0x80, 1);
    x022_actor_wait_script(0x80);
    x005_obj_set_sprite(x022_actor_get(7), -1);
    x005_obj_set_sprite(x022_actor_get(0x80), -1);
    x022_say_face(56, 0x80, 0xE6);
    x022_actor_set_anim(56, 3);
    x022_actor_wait_anim(56);
    x022_say_face(56, 0x80, 0xE6);
    x022_actor_boing(7, 2);
    x022_actor_wait_script(7);
    x022_say(7, 0x80);
    x022_actor_set_anim(56, 4);
    x022_actor_wait_anim(56);
    x022_say_face(56, 0x80, 0xE6);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_say(7, 0x80);
    x022_actor_emote(56, 0);
    x022_actor_boing(56, 2);
    x022_actor_wait_script(56);
    x022_say_face(56, 0x80, 0xE6);
    x007_unit_sprite_refresh(7);
    x007_unit_sprite_refresh(0x80);
    x002_scene_load_files(99);
    return x002_cutscene_end();
}

/* the debris started at the chance 99: its corners, every particle free, the task (priority 0x100) */
ORIG(0x0605E6BC) void debris_start(void)
{
    s32 k;

    DEBRIS_ON = 1;
    DEBRIS_CHANCE = 99;
    DEBRIS_CORNERS[0] = 0xFFFE0000;
    DEBRIS_CORNERS[1] = 0x60000;
    DEBRIS_CORNERS[2] = 0xFFF40000;
    DEBRIS_CORNERS[3] = 0xFFFA0000;
    DEBRIS_CORNERS[4] = 0x60000;
    DEBRIS_CORNERS[5] = 0xFFFC0000;
    DEBRIS_CORNERS[6] = 0x20000;
    DEBRIS_CORNERS[7] = 0x60000;
    for (k = 0; k <= 39; k++)
        MEM8(DEBRIS + 28 * k + 24) = 0xFF;
    s1st_task_add(debris_frame, 0x100);
}

/* the debris' task: new particles (random speeds, lives 10-19, one of five colours), each falling one (gravity 0.5)
 * drawn as a tumbling quad; dead below the floor; the task removed once spawning stopped and all are gone */
ORIG(0x0605E740) __attribute__((optimize("no-tree-switch-conversion"))) void debris_frame(void)
{
    s32 k, c, r, z;
    s32 scr[8], pt[3];
    u8 *p;
    s16 colour;

    if (DEBRIS_ON != -1)
        for (k = 0, p = (u8 *)DEBRIS; k <= 39; k++, p += 28) {
            if (MEMS8(p + 24) != -1 || s1st_rand_n(100) >= DEBRIS_CHANCE + 1)
                continue;
            MEM32(p) = DEBRIS_X << 16;
            MEM32(p + 4) = -(DEBRIS_Y << 16);
            MEM32(p + 8) = DEBRIS_Z << 16;
            r = s1st_rand16();
            MEM32(p + 12) = (10 - r % 20) << 16;
            r = s1st_rand16();
            MEM32(p + 16) = -((r % 5 + 10) << 16);
            r = s1st_rand16();
            MEM32(p + 20) = (10 - r % 20) << 16;
            r = s1st_rand16();
            MEM8(p + 24) = r % 10 + 10;
            r = s1st_rand16() % 5;
            if ((u32)r <= 4) {
                if (r == 0)
                    colour = 0xD314;
                else if (r == 1)
                    colour = 0xFA92;
                else if (r == 2)
                    colour = 0xFFF4;
                else if (r == 3)
                    colour = 0xD2B5;
                else
                    colour = 0xD7B3;
                MEM16(p + 26) = colour;
            }
            if (DEBRIS_CHANCE > 0)
                DEBRIS_CHANCE--;
            if (DEBRIS_CHANCE < 0)
                DEBRIS_CHANCE = 0;
        }
    for (k = 0, p = (u8 *)DEBRIS; k <= 39; k++, p += 28) {
        if (MEMS8(p + 24) < 0)
            continue;
        MEM32(p) += MEM32(p + 12);
        MEM32(p + 4) += MEM32(p + 16);
        MEM32(p + 8) += MEM32(p + 20);
        MEM32(p + 16) += 0x8000;
        s1st_15676();
        s1st_slLookAt(CAMERA_POS, CAMERA_AT, CAMERA_ROLL);
        for (c = 0; c <= 3; c++) {
            s1st_15676();
            s1st_slTranslate(MEM32(p), MEM32(p + 4), MEM32(p + 8));
            s1st_rot_x((s16)s1st_rand16());
            s1st_rot_y((s16)s1st_rand16());
            s1st_slCalcPoint(DEBRIS_CORNERS[2 * c], 0, DEBRIS_CORNERS[2 * c + 1], pt);
            s1st_mtx_pop();
            z = s1st_to_screen(pt, scr + 2 * c);
        }
        s1st_mtx_pop();
        MEM16(DEBRIS_POLY + 12) = scr[0];
        MEM16(DEBRIS_POLY + 14) = scr[1];
        MEM16(DEBRIS_POLY + 16) = scr[2];
        MEM16(DEBRIS_POLY + 18) = scr[3];
        MEM16(DEBRIS_POLY + 20) = scr[4];
        MEM16(DEBRIS_POLY + 22) = scr[5];
        MEM16(DEBRIS_POLY + 24) = scr[6];
        MEM16(DEBRIS_POLY + 26) = scr[7];
        MEM16(DEBRIS_POLY + 6) = MEM16(p + 26);
        s1st_05544(DEBRIS_POLY, z + 0x800000);
        if (DEBRIS_ON == -1)
            DEBRIS_ON = -2;
        if (MEMS32(p + 4) > -(DEBRIS_Y << 16))
            MEM8(p + 24) = 0xFF;
        if (MEMS8(p + 24) >= 0)
            MEM8(p + 24)--;
        if (DEBRIS_ON == -2 && MEMS8(p + 24) == -1)
            DEBRIS_ON = -1;
    }
    if (DEBRIS_ON == -1)
        s1st_task_remove(debris_frame);
    if (DEBRIS_ON == -2)
        DEBRIS_ON = -1;
}

/* the fallen (floor_victims) fall through the floor one after another: each one's object runs its script, debris
 * bursts from its cell, its object is freed and it leaves the field */
ORIG(0x0605EAF4) void floor_falls(void)
{
    s16 list[30], n, k;
    u8 *o, *rec;

    n = floor_victims(list);
    for (k = 0; k < n; k++) {
        o = x007_unit_obj(list[k]);
        if (o)
            x005_obj_set_script(o, FALL_SCRIPT);
        rec = (u8 *)x002_get_unit_record(list[k]);
        DEBRIS_X = rec[0x7C] * 32 + 16;
        DEBRIS_Y = -rec[0x7D];
        DEBRIS_Z = rec[0x7E] * 32 + 16;
        rec[0x99] = 0;
        rec[0x98] = 0;
        s1st_sound_cmd(0x261);
        debris_start();
        s1st_wait_frames(4);
        x007_unit_obj_free(list[k]);
        s1st_wait_frames(1);
        DEBRIS_ON = -1;
        s1st_wait_frames(2);
    }
    s1st_wait_frames(15);
}

/* the monsters down on this front but still placed whose +0x78 is 0xA2, into out (-1 ended; may be 0): their count */
ORIG(0x0605EBFC) s32 floor_victims(s16 *out)
{
    s32 u, n = 0;
    u8 *rec;

    for (u = 0x80; u <= 0xBB; u++) {
        rec = (u8 *)x002_get_unit_record(u);
        if (rec[0x98] == GS[0x101] && MEMS16(rec + 0x82) <= 0 && rec[0x99] && rec[0x78] == 0xA2) {
            if (out)
                *out++ = u;
            n++;
        }
    }
    if (out)
        *out = -1;
    return n;
}

/* the scene set up: the map's header, the wave (0x937, 8.0), X006 hooks, the model objects and lists, the scenery's
 * tags, X006 29's light kept, 1ST's 0x0600CD5C (0), 0x06009D0C (5, 3) and 0x0600DEC0 (16), the light's direction */
ORIG(0x0605ED20) void sc_btl_setup_b(void)
{
    u8 *h = *(u8 **)MEM32(0x00290000), *l;

    MEM32(0x06065948) = (u32)h;
    if ((*h & 0x82) == 2) {
        MEM32(0x06065944) = 0x060A000C;
        MEM16(0x06065940) = MEM16(0x060A0008);
    } else {
        MEM32(0x06065944) = 0x0029210C;
        MEM16(0x06065940) = MEM16(0x00292108);
    }
    sc_wave_build(0x937, 0x80000);
    x006_set_hooks(0x06062DC0);
    sc_mobjs_init();
    sc_lists_start((SceneList *)0x06062D98);
    sc_scenery_tags((s8)MEM16(MEM32(MEM32(0x06065948) + 12) + 12));
    sc_light_fetch();
    s1st_CD5C(0);
    s1st_09D0C(5, 3);
    s1st_DEC0(16);
    l = x006_light_get();
    MEM16(l + 12) = -40;
    MEM32(l + 8) = 0x2000000;
    MEM32(l + 4) = 0xFF900000;
    MEM32(l) = 0xFF5C0000;
}

/* X006 hook (the light): the light's direction from its base, a shift that follows the camera, an x offset turning
 * with the camera's yaw (wrapping at 32.0), a y offset climbing (wrapping) and a z swing; the camera kept; the wave
 * added to the line scroll */
ORIG(0x0605EF6C) void light_orbit(void)
{
    u8 *l = x006_light_get();
    s32 pt[3], v, s;

    s1st_mtx_push();
    s1st_mtx_load(l + 104);
    s1st_slCalcPoint(CAMERA_KEPT[0], CAMERA_KEPT[1], CAMERA_KEPT[2], pt);
    s1st_mtx_pop();
    v = LIGHT_SHIFT - pt[0] / 2;
    LIGHT_SHIFT = v;
    MEM32(0x06062DF8) = 0;
    x006_light_set_vec(LIGHT_BASE_X + LIGHT_DX - v, LIGHT_BASE_Y + LIGHT_DY, LIGHT_BASE_Z + LIGHT_DZ);
    v = LIGHT_DX - s1st_slMulFX(s1st_cos((s16)(x005_camera_angles[1] - 0x2000)), 0x80000);
    LIGHT_DX = v;
    if (v > 0x2000000)
        LIGHT_DX = 0;
    if (s1st_slMulFX(s1st_sin((s16)(x005_camera_angles[1] - 0x2000)), 0x40000) >= 0) {
        s = s1st_slMulFX(s1st_sin((s16)(x005_camera_angles[1] - 0x2000)), 0x40000);
        LIGHT_DY = LIGHT_DY + 0x30000 + s;
    } else {
        s = s1st_slMulFX(s1st_sin((s16)(x005_camera_angles[1] - 0x2000)), 0x40000);
        LIGHT_DY = LIGHT_DY + 0x30000 - s;
    }
    if (LIGHT_DY > 0x2000000)
        LIGHT_DY = 0;
    LIGHT_DZ = s1st_cos(LIGHT_ANG) << 4;
    LIGHT_ANG += 0x100;
    CAMERA_KEPT[0] = MEM32(CAMERA_POS);
    CAMERA_KEPT[1] = MEM32(CAMERA_POS + 4);
    CAMERA_KEPT[2] = MEM32(CAMERA_POS + 8);
    sc_wave_apply();
}

/* stones on the first rows: the units in x 29-31 between the boss's row and the top, into act's target list */
#define STONES(unit, list, range, m1, c1, m2, c2) \
    (n = (s16)sc_units_in_rect(unit, 29, 0, 3, ((u8 *)x002_get_unit_record(unit))[0x7E] - 1, list, range, 2, m1, c1), \
     n + (s16)sc_units_in_rect(unit, 29, 0, 3, ((u8 *)x002_get_unit_record(unit))[0x7E] - 1, (list) + n, range, 1, \
                                m2, c2))

/* header slot 19 (AI hook) for the boss, once a round: command 1 (kind 69, range 1) on every unit under the stones;
 * flag 0x2F0 (reinforcements) */
ORIG(0x06061A84) s32 hook_ai(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 i, n;

    x002_flag_clear(0x2F0);
    if (unit != 0x80)
        return 0;
    for (i = *(s16 *)(GS + 0x2A) - 1; i >= 0; i--)
        if (*(s16 *)(GS + 0x2C + 2 * i) == 0x80)
            return 0;
    act[0] = 1;
    act[1] = 69;
    act[2] = 1;
    act[3] = sc_units_in_rect(unit, 29, 0, 3, ((u8 *)x002_get_unit_record(unit))[0x7E] - 1, act + 4, 0, 2, 0, 0);
    act[3] += sc_units_in_rect(unit, 29, 0, 3, ((u8 *)x002_get_unit_record(unit))[0x7E] - 1, act + 4 + act[3], 0, 1, 0,
                               0);
    x002_flag_set(0x2F0);
    return 1;
}

/* header slot 22 (arrival): while the boss stands, 0x8D-0x9E arrive after its stones (0x2F0) when down (+0 = 1) */
ORIG(0x06061B84) s32 hook_arrival(s16 unit)
{
    if (MEMS16(x002_get_unit_record(0x80) + 0x82) <= 0 || (u16)(unit - 0x8D) > 17 || !x002_flag_test(0x2F0) ||
        MEMS16(x002_get_unit_record(unit) + 0x82) > 0)
        return 0;
    *(u8 *)x002_get_unit_record(unit) = 1;
    return 1;
}

/* header slot 27 (after deployment): 0x8D-0x9E placed in group 3, 0x8A-0x8C on orders 15. 1 */
ORIG(0x06061C24) s32 hook_deployed(void)
{
    s16 k;
    u8 *rec;

    for (k = 13; k <= 30; k++) {
        rec = (u8 *)x002_get_unit_record(k + 0x80);
        rec[0x98] = 3;
        rec[0x99] = 1;
    }
    for (k = 10; k <= 12; k++)
        x012_unit_set_ai_mode((s16)(k + 0x80), 15);
    return 1;
}

/* header slot 29 (targeting override) for kind 5 (the stones): the units under them into list, range marked; their
 * count, else -1 (the default) */
ORIG(0x06061C90) s32 hook_targets(s16 unit, s32 x, s32 y, s32 h, s16 kind, s32 near, s16 *list, u8 *range)
{
    s16 n;

    if (kind != 5)
        return -1;
    return (s16)STONES(unit, list, range, 1, 0, 1, 1);
}

/* header slot 30 (area override) for kind 5: the units under the boss's stones into out; their count (shown with
 * debug flag 0x11E), else -1 */
ORIG(0x06061D2C) s32 hook_area(s32 unit, s16 kind, s16 *out)
{
    s16 n, total;

    if (kind != 5)
        return -1;
    total = STONES(0x80, out, 0, 1, 1, 1, 1);
    if (x002_flag_test(0x11E)) {
        s1st_print_hex(total, s1st_text_cell_addr(10, 10));
        s1st_wait_frames(10);
    }
    return total;
}

/* the whole map blocked but a rectangle (unblocked), the r0 the last call leaves */
#define RECT_UNBLOCK        ((s32 (*)(u16 *, s32, s32, s32, s32))sc_attr_rect_unblock)
#define ONLY_RECT(x, y, w, h) (sc_attr_rect_block(attr, 0, 0, 64, 64), RECT_UNBLOCK(attr, x, y, w, h))

/* header slot 35 (around a move range), from flag 0x248: some monsters may move only inside their area (0x82 and
 * 0x86 the lower right, 0x83 and 0x87 the lower left, 0x84 until flag 0x257, 0x80 two cells), the map unblocked again
 * after; the answer is the r0 its last call leaves */
ORIG(0x06061E04) s32 hook_move_range(s16 unit, u16 *attr, s16 phase)
{
    s32 r = x002_flag_test(0x248);

    if (!r)
        return r;
    if (phase == 0)
        return RECT_UNBLOCK(attr, 0, 0, 64, 64);
    if (unit == 0x82) {
        r = (s16)x012_AI(6, 0, 0, 0, 0);
        if (r != 1)
            return r;
        return ONLY_RECT(32, 35, 16, 14);
    }
    if (unit == 0x83) {
        r = (s16)x012_AI(5, 0, 0, 0, 0);
        if (r != 1)
            return r;
        return ONLY_RECT(5, 34, 23, 15);
    }
    if (unit == 0x84) {
        r = x002_flag_test(0x257);
        if (r)
            return r;
        return ONLY_RECT(5, 29, 23, 20);
    }
    if (unit == 0x86) {
        r = x002_flag_test(0x258);
        if (r != 1)
            return r;
        return ONLY_RECT(32, 35, 16, 14);
    }
    if (unit == 0x87)
        return ONLY_RECT(5, 34, 23, 15);
    if (unit == 0x80)
        return ONLY_RECT(30, 41, 2, 1);
    return r;
}

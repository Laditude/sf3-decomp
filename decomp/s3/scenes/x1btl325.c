/* X1BTL325.BIN: battle scene (scene row 28) in a collapsing cave: each round the cave shakes and part of it falls in
 * (QUAKE_STEPS: region, terrain and tiles copied over), a character standing in a falling spot (region 0x81) takes
 * up to 20 damage (message 0x9D3), the boss (0x80) brought down there ends the battle (flag 0x137); after flag 0x250
 * the cave's heart (object 0x4000) breaks open (0x280); the closing talk of units 7, 31, 32, 40, 43, 61. */
#include "scene.h"

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x101 the front, +0x11F the round,
                                                         * +0x2C the turn list */
#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say (the fade block's +20) */
#define FADE_LAYERS         MEM32(0x06023AF0)
#define FADE_FRAMES         MEM32(0x06023AF4)       /* the fade block's +4: X022's fades' length */
#define CAM_YAW             MEM16(x005_camera_params + 2)
#define REGION_MAP          0x060B8000
#define RANGE_MAP           0x060B9000
#define TILE_GRID           MEM32(0x00292010)
#define TILE_GRID_COPY      0x060A0000
#define MAP_HEADER          (*(u8 **)0x06065C08)
#define QUAKE_STEPS         ((s16 **)0x0606335C)    /* per round: up to 5 copies {sx, sy, dx, dy, w, h}, -1 ended */
#define QUAKE_SPOTS         ((s16 **)0x060633CC)    /* the three that the heart's opening leaves done */
#define HEART               0x4000                  /* the cave's heart, a scene object */
#define RUBBLE_SCRIPT       0x060631D4
#define LEAVE_SCRIPT        0x06063198
#define END_SPRITES         0x060634C0
#define END_ACTORS          0x060633E8

#define s1st_debug_print_dec CALLF(FN1ST(0x06014354), void, (s32, s32, s32))
#define x005_camera_shake   CALLF(0x0603CAB0, void, (s32, s32))    /* X005 export 36 */
#define x006_map_request_refresh CALLF(0x06043D48, void, (s32))    /* X006 export 6 */
#define x006_map_rebuild_blocks  CALLF(0x06043DB4, void, (void))   /* export 15 */
#define x006_map_invalidate_stream CALLF(0x06043DC0, void, (void)) /* export 16 */
#define x006_map_rebuild_attrs   CALLF(0x06043E38, void, (void))   /* export 26 */
#define x007_unit_obj       CALLF(0x0605450C, u8 *, (s32))         /* X007 slot 1 */
#define x007_unit_obj_free  CALLF(0x060545D8, void, (u32))         /* X007 slot 18 */
#define x022_sprites_free_all CALLF(0x06070468, void, (void))      /* X022 export 94 */

/* the r0 the call leaves (the library's area functions are void) */
#define RECT_BLOCK          ((s32 (*)(u16 *, s32, s32, s32, s32))sc_attr_rect_block)
#define RECT_UNBLOCK        ((s32 (*)(u16 *, s32, s32, s32, s32))sc_attr_rect_unblock)

s32 ending(void);
void quake_round(s16 round);
s32 quake_check(s16 round);
void tiles_copy(s16 sx, s16 sy, s16 dx, s16 dy, s16 w, s16 h);
void region_copy(s16 sx, s16 sy, s16 dx, s16 dy, s16 w, s16 h);
s32 crush(s32 unit);
void heart_opens(void);
void quake(s16 *p);

/* a fall-in: the screen reddens and shakes, the copy's region, terrain and tiles are put in, the map rebuilt, the
 * shaking stops */
#define QUAKE(p) do { \
        s32 k_; \
        x022_fade_color(64, 32, 0); \
        s1st_sound_cmd(0x21F); \
        x005_camera_shake(0x30000, 8); \
        x022_wait(45); \
        FADE_FRAMES = 15; \
        x022_fade_color(0x80, 32, 0); \
        x005_camera_shake(0x60000, 8); \
        x022_wait(10); \
        region_copy((p)[0], (p)[1], (p)[2], (p)[3], (p)[4], (p)[5]); \
        sc_map_copy_terrain((p)[0], (p)[1], (p)[2], (p)[3], (p)[4], (p)[5]); \
        tiles_copy((p)[0], (p)[1], (p)[2], (p)[3], (p)[4], (p)[5]); \
        for (k_ = 0; k_ <= 0xFFF; k_++) \
            MEM8(RANGE_MAP + k_) = 0xFF; \
        x006_map_rebuild_attrs(); \
        x006_map_request_refresh(4); \
        x006_map_invalidate_stream(); \
        x006_map_rebuild_blocks(); \
        x022_wait(15); \
        x005_camera_shake(0, 8); \
        s1st_sound_cmd(0x220); \
        FADE_FRAMES = 30; \
        x022_fade_color(0, 0, 0); \
        x022_wait(30); \
    } while (0)

/* the copies of a quake step done without the show */
#define QUAKE_QUIET(p) do { \
        region_copy((p)[0], (p)[1], (p)[2], (p)[3], (p)[4], (p)[5]); \
        sc_map_copy_terrain((p)[0], (p)[1], (p)[2], (p)[3], (p)[4], (p)[5]); \
        tiles_copy((p)[0], (p)[1], (p)[2], (p)[3], (p)[4], (p)[5]); \
    } while (0)

/* header slot 6, after a unit's action: after flag 0x250 the heart opens; from flag 0x114 this round's fall-in, 1
 * when it crushed the boss */
ORIG(0x0605E268) s32 hdr_after_action(void)
{
    if (x002_flag_test(0x250))
        heart_opens();
    if (!x002_flag_test(0x114))
        return 0;
    return quake_check(GS[0x11F]) ? 1 : 0;
}

/* header slot 8, a unit down: its +0x97 shown (debug), a defeated monster may ask to join */
ORIG(0x0605E2C0) s32 hdr_unit_down(s32 unit)
{
    s1st_debug_print_dec(((u8 *)x002_get_unit_record(unit))[0x97], 24, 22);
    sc_join_ask(unit);
    return 0;
}

/* header slot 14: message 0x9CF (0x9D0 once the heart opened) */
ORIG(0x0605E318) s32 hdr_14(void)
{
    x002_cutscene_begin();
    if (x002_flag_test(0x280))
        SAY_MSG = 0x9D0;
    else
        SAY_MSG = 0x9CF;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 16: the heart lowered; once it opened its three spots done; the fall-ins of the rounds so far (to 10)
 * done again; the 16 map objects from 62 bob as rubble (heights, phases by k mod 4) */
ORIG(0x0605E374) s32 hdr_16(void)
{
    s16 *p;
    s32 k, j;
    u8 *o;

    MEM32(sc_obj_get(HEART) + 16) = 0xEC780000;
    if (x002_flag_test(0x280))
        for (k = 0; k <= 2; k++) {
            p = QUAKE_SPOTS[k];
            region_copy(p[0], p[1], p[2], p[3], p[4], p[5]);
            sc_map_copy_terrain(p[0], p[1], p[2], p[3], p[4], p[5]);
            tiles_copy(p[0], p[1], p[2], p[3], p[4], p[5]);
        }
    for (k = 0; k < GS[0x11F] && k <= 9; k++)
        quake_round((s16)(k + 1));
    for (k = 0; k <= 15; k++) {
        o = x007_unit_obj((s16)(k + 62));
        if (!o)
            continue;
        j = k % 4;
        MEM32(o + 16) += (j * -32 - 16) << 16;
        MEM32(o + 84) = (j << 14) + 0xC000;
        MEM16(o + 102) = j * 3;
        o[93] = 0;
        o[98] |= 2;
        o[92] |= 0x40;
        x005_obj_set_script(o, RUBBLE_SCRIPT);
    }
    return 0;
}

/* the closing talk (messages from 0x989): the force talks it over and leaves; the screen fades to black */
ORIG(0x0605E510) s32 ending(void)
{
    s1st_file_load(0x1D7, 0);
    s1st_fade_to_black(115, 30);
    s1st_fade_wait();
    x002_cutscene_begin();
    x022_sprites_free_all();
    x022_load_char_sprites(END_SPRITES, 0x220000);
    s1st_load_wait();
    x022_cutscene_start(END_ACTORS);
    x022_camera_move(0x2700000, -1, 0x3900000, 0);
    CAM_YAW = 0x9556;
    x005_camera_angles[0] = MEM16(x005_camera_params);
    x005_camera_angles[1] = MEM16(x005_camera_params + 2);
    x022_wait(10);
    x006_map_invalidate_stream();
    x006_map_rebuild_blocks();
    s1st_fade_in(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    x022_wait(30);
    SAY_MSG = 0x989;
    x022_actor_boing(40, 1);
    x022_actor_wait_script(40);
    x022_actor_turn_toward(40, 43);
    x022_say(40, 0x80);
    x022_actor_turn_toward(43, 40);
    x022_actor_set_anim(43, 4);
    x022_actor_wait_anim(43);
    x022_say(43, 0x80);
    x022_actor_boing(32, 1);
    x022_actor_wait_script(32);
    x022_actor_turn_to(32, -0x8000);
    x022_say(32, 0x80);
    x022_actors_face_each_other(31, 7);
    x022_wait(15);
    x022_say(31, 0x80);
    x022_actor_turn_to(61, -0x4000);
    x022_actor_turn_to(43, 0);
    x022_actor_turn_to(40, 0);
    x022_actor_turn_to(32, 0);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_say(7, 0x80);
    x022_actor_set_anim(31, 4);
    x022_actor_wait_anim(31);
    x022_say(31, 0x80);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_say(61, 0x80);
    x022_actor_turn_toward(7, 61);
    x022_actor_turn_toward(31, 61);
    x022_wait(15);
    x022_actor_set_anim(61, 3);
    x022_actor_wait_anim(61);
    x022_say(61, 0x80);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(31, 3);
    x022_actor_wait_anim(31);
    x022_actor_set_anim(7, 1);
    x022_wait(15);
    x022_actor_boing(32, 1);
    x022_actor_boing(40, 1);
    x022_actor_set_anim(61, 3);
    x022_actor_set_anim(43, 3);
    x022_actor_wait_anim(43);
    x022_wait(20);
    x022_actor_run_script(31, LEAVE_SCRIPT);
    x022_actor_run_script(61, LEAVE_SCRIPT);
    x022_actor_run_script(32, LEAVE_SCRIPT);
    x022_actor_run_script(40, LEAVE_SCRIPT);
    x022_actor_run_script(43, LEAVE_SCRIPT);
    x022_actor_wait_script(40);
    x022_wait(15);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x2700000, 0x4700000);
    x022_wait(30);
    s1st_fade_to_black(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    return x002_cutscene_end();
}

/* round k's fall-ins (1-10) done at once, the map rebuilt */
ORIG(0x0605E7F0) void quake_round(s16 round)
{
    s16 *p;
    s32 k;

    if (round > 10 || round == 0)
        return;
    p = QUAKE_STEPS[round - 1];
    for (k = 0; k <= 4 && p[0] != -1; k++, p += 6)
        QUAKE_QUIET(p);
    for (k = 0; k <= 0xFFF; k++)
        MEM8(RANGE_MAP + k) = 0xFF;
    x006_map_rebuild_attrs();
    x006_map_request_refresh(4);
    x006_map_invalidate_stream();
    x006_map_rebuild_blocks();
}

/* this round's fall-ins shown (rounds 1-10: the camera on each, flag 0x137), then everyone of the turn list (but 60)
 * checked for being crushed (after round 10 only that); 1 when the boss was */
ORIG(0x0605E900) s32 quake_check(s16 round)
{
    s32 hit = 0, k;
    s16 r, u, *p;

    if (round <= 10) {
        if (round == 0)
            return 0;
        r = round - 1;
        x002_flag_set(0x137);
        x002_cutscene_begin();
        p = QUAKE_STEPS[r];
        for (k = 0; k <= 4 && p[0] != -1; k++, p += 6) {
            if (r == 0)
                CAM_YAW = 0x9556;
            x022_camera_set_speed(0x100000, 0x80000);
            x022_camera_move(((p[2] + 2) * 32 + 16) << 16, -1, ((61 - p[3]) * 32 + 16) << 16, 1);
            x022_camera_wait();
            QUAKE(p);
        }
    } else {
        x002_flag_set(0x137);
        x002_cutscene_begin();
    }
    for (k = 0; k <= 99; k++) {
        u = *(s16 *)(GS + 0x2C + 2 * k);
        if (u == -1)
            break;
        if (u != 60 && crush(u)) {
            hit = 1;
            break;
        }
    }
    x002_cutscene_end();
    return hit;
}

/* a map tile (16 x 16 blocks of 4 x 4 cells, row 63 - y) */
#define TILE(base, x, y) MEM16((base) + 2 * ((((63 - (y)) / 4 * 16 + (s16)((x) / 4)) * 16) + \
                                             (63 - (y)) % 4 * 4 + (s16)((x) % 4)))

/* a w x h block of map tiles copied from (sx, sy) to (dx, dy) (their bit 15 kept; 0xFF tiles skipped) when the
 * map's header has bit 1 */
ORIG(0x0605EBC4) void tiles_copy(s16 sx, s16 sy, s16 dx, s16 dy, s16 w, s16 h)
{
    u8 head = *MAP_HEADER;
    u32 base;
    s32 i, j;
    u16 v;

    if (!(head & 2))
        return;
    base = (head & 0xC0) == 0x80 ? TILE_GRID_COPY : TILE_GRID;
    for (j = 0; j < h; j++)
        for (i = 0; i < w; i++) {
            s16 x = sx + i, y = sy + j, x2 = dx + i, y2 = dy + j;
            v = TILE(base, x, y);
            if ((u8)v != 0xFF)
                TILE(base, x2, y2) = (TILE(base, x2, y2) & 0x8000) | (v & 0x7FFF);
        }
}

/* a w x h block of the region map copied (rows 63 - y) when the map's header has bit 1 */
ORIG(0x0605ED50) void region_copy(s16 sx, s16 sy, s16 dx, s16 dy, s16 w, s16 h)
{
    s32 i, j;

    if (!(*MAP_HEADER & 2))
        return;
    for (j = 0; j < h; j++)
        for (i = 0; i < w; i++)
            MEM8(REGION_MAP + (63 - (s16)(dy + j)) * 64 + (s16)(dx + i)) =
                MEM8(REGION_MAP + (63 - (s16)(sy + j)) * 64 + (s16)(sx + i));
}

/* a unit on a falling spot (region 0x81, not of movement types 5-6, not placed by +0x97 = 1) is hit: up to 20 HP
 * (message 0x9D3); down, it leaves the field, or for the boss everyone of the force placed with HP vanishes too and
 * the screen fades (1) */
ORIG(0x0605EEA0) s32 crush(s32 unit)
{
    u8 *rec = (u8 *)x002_get_unit_record(unit), *r;
    s32 x, y, k;
    s16 hp, dmg, u;

    if ((u8)(rec[0x51] - 5) <= 1 || rec[0x97] == 1)
        return 0;
    y = rec[0x7E];
    x = rec[0x7C];
    if (MEM8(REGION_MAP + y * 64 + x) != 0x81)
        return 0;
    x022_camera_move((x * 32 + 16) << 16, -1, (y * 32 + 16) << 16, 1);
    x022_camera_wait();
    hp = MEM16(rec + 0x82);
    dmg = hp;
    if (hp > 20) {
        dmg = 20;
        MEM16(rec + 0x82) = hp - 20;
    } else
        MEM16(rec + 0x82) = 0;
    x022_actor_hop(unit, 2);
    s1st_sound_cmd(0x218);
    FADE_FRAMES = 10;
    x022_fade_color(0xC0, 0, 0);
    x022_wait(10);
    x022_fade_color(0, 0, 0);
    x003_msg_arg_set(unit, 1);
    x003_msg_arg_set(dmg, 5);
    x003_msg_window(0x9D3, 0xA0, 0x90, 1);
    s1st_fade_wait();
    FADE_FRAMES = 30;
    if (MEM16(rec + 0x82))
        return 0;
    if (unit != 0x80) {
        sc_unit_effect(unit);
        x022_wait(32);
        x007_unit_obj_free(unit);
        ((u8 *)x002_get_unit_record(unit))[0x99] = 0;
        ((u8 *)x002_get_unit_record(unit))[0x98] = 0;
        return 0;
    }
    sc_unit_effect(unit);
    for (k = 0; k <= 99; k++) {
        u = *(s16 *)(GS + 0x2C + 2 * k);
        if (u == -1)
            break;
        if (u == 60)
            continue;
        r = (u8 *)x002_get_unit_record(u);
        if (r[0x97] == 1 && MEM16(r + 0x82))
            sc_unit_effect(u);
    }
    x022_wait(32);
    s1st_fade_to_black(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    return 1;
}

/* after flag 0x250, once (0x280): the heart breaks open (messages from 0x985), three fall-ins, unit 61 runs off */
ORIG(0x0605F174) void heart_opens(void)
{
    u8 *a;

    if (x002_flag_test(0x280))
        return;
    x002_flag_set(0x280);
    x002_cutscene_begin();
    SAY_MSG = 0x985;
    x022_say(60, 0x80);
    CAM_YAW = 0x5555;
    x022_camera_move(0x3500000, -1, 0x2F00000, 1);
    x022_camera_wait();
    sc_obj_script(HEART, 0x06063588);
    sc_obj_wait_script(HEART);
    x022_wait(20);
    x022_say(60, 0x80);
    sc_obj_script(HEART, 0x060635E4);
    quake((s16 *)0x0606339C);
    sc_obj_wait_script(HEART);
    x022_actor_run_script(61, 0x06063640);
    a = (u8 *)x022_actor_get(61);
    a[98] |= 2;
    a = (u8 *)x022_actor_get(61);
    a[92] |= 0x40;
    x022_actor_wait_script(61);
    x022_say(60, 0x80);
    quake((s16 *)0x06063384);
    quake((s16 *)0x060633B4);
    s1st_sound_cmd(0x21A);
    x005_camera_shake(0x40000, 8);
    x022_fade_color(0x80, 32, 0);
    sc_obj_script(HEART, 0x060635FC);
    sc_obj_wait_script(HEART);
    x005_camera_shake(0, 8);
    x022_fade_color(0, 0, 0);
    s1st_sound_cmd(0x220);
    x022_wait(60);
    x022_say(60, 0x80);
    x002_cutscene_end();
}

/* one fall-in shown */
ORIG(0x0605F31C) void quake(s16 *p)
{
    QUAKE(p);
}

/* header slot 19 (AI hook): 0x89-0x8B from round 5 on orders 0 take orders 1 or 2 by X012 33 (3); 0x8C-0x8E take
 * orders 1 from round 3 */
ORIG(0x06062318) s32 hook_ai(s16 unit)
{
    if (unit >= 0x89 && unit <= 0x8B) {
        if (GS[0x11F] > 4 && !(MEM32(x002_get_unit_record(unit) + 0x74) & 15))
            x012_unit_set_ai_mode(unit, (s16)x012_AI(3, 0, 0, 0, 0) == 1 ? 1 : 2);
    } else if (unit >= 0x8C && unit <= 0x8E) {
        if (GS[0x11F] > 2)
            x012_unit_set_ai_mode(unit, 1);
    }
    return 0;
}

/* header slot 35 (around a move range), from flag 0x248 on the third front: 0x89-0x8B, when X012 33 (3) says so,
 * kept out of a band (y 16-34) while on orders 1, the map unblocked again after; the answer is the r0 the original
 * leaves (its last call's or test's) */
ORIG(0x0606240C) s32 hook_move_range(s16 unit, u16 *attr, s16 phase)
{
    s32 r = x002_flag_test(0x248);

    if (!r)
        return r;
    if (GS[0x101] != 3)
        return GS[0x101];
    if (unit > 0x8B || unit < 0x89)
        return 3;
    r = (s16)x012_AI(3, 0, 0, 0, 0);
    if (r != 1)
        return r;
    if (phase == 1) {
        r = MEM32(x002_get_unit_record(unit) + 0x74) & 15;
        if (r != 1)
            return r;
        return RECT_BLOCK(attr, 0, 16, 36, 19);
    }
    return RECT_UNBLOCK(attr, 0, 0, 64, 64);
}

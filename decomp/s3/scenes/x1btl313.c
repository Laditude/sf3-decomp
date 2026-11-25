/* X1BTL313.BIN: a battle where three walls collapse when flags 0x252, 0x254 and 0x251 come (the map's tiles,
 * terrain and heights copied over, the camera shaking, dust rising); units 0x80 and 0x81 vanish when beaten (messages
 * 0x9BE, 0x9C3), and unit 0x92 beaten ends the battle (message 0x9C8, result 62). */
#include "scene.h"

#define x005_camera_shake       CALLF(0x0603CAB0, void, (s32, s32))     /* X005 export 36: (strength, frames) */
#define x006_invalidate_stream  CALLF(0x06043DC0, void, (void))
#define x006_rebuild_blocks     CALLF(0x06043DB4, void, (void))
#define x007_unit_obj_free      CALLF(0x060545D8, void, (s32))         /* X007 export 18: a unit's object freed */
#define x022_unit_sync_grid     CALLF(0x06070480, void, (s32))         /* X022 96: an actor's position into its record */
#define s313_map_copy_tiles     CALLF(FN(0x0606094C), void, (s32, s32, s32, s32, s32, s32))  /* the X1BORO pair */
#define S313_MSG                MEM32(0x06023B04)                      /* the message X022 19 says next */
#define S313_GS                 ((u8 *)MEM32(0x0602A054))              /* the game state */
#define S313_HP(rec)            (*(s16 *)((u8 *)(rec) + 0x82))
#define S313_MAXHP(rec)         (*(s16 *)((u8 *)(rec) + 0x10))
#define S313_PFLAGS             0x80                                   /* portrait: blinking eyes */
#define S313_DUST_AREA          ((s32 *)0x06064320)                    /* the dust's quad: 4 corners {x, y, z} */
#define S313_DUST_SCRIPT        0x060620C0
#define S313_VANISH_SCRIPT      0x06062AB8
#define S313_HEIGHTS_OPEN       ((u8 *)0x0606206C)
#define S313_HEIGHTS_SHUT       ((u8 *)0x06062054)
#define S313_TASK_PRIO          0x100
#define S313_DUST_TASK          FN(0x0605F060)                             /* s313_dust_task's slot */

/* the walls' flags cleared */
ORIG(0x0605E21C) s32 s313_reset(void)
{
    x002_flag_clear(0xC1F);
    x002_flag_clear(0xC51);
    x002_flag_clear(0xC52);
    x002_flag_clear(0xC53);
    return 0;
}

/* the three map regions the walls change: from (sx, sy) to (dx, dy), w x h cells: tiles, terrain, heights */
#define S313_COPY(sx, sy, dx, dy, w, h)                                 \
    do {                                                                \
        s313_map_copy_tiles(sx, sy, dx, dy, w, h);                      \
        sc_map_copy_terrain(sx, sy, dx, dy, w, h);                      \
        sc_map_copy_heights(sx, sy, dx, dy, w, h);                      \
    } while (0)

/* the camera to a wall, the dust quad (x0..x1, z1..z0 at height -48) set, the rumble */
#define S313_COLLAPSE_BEGIN(yaw, cx, cz, x0, x1, z0, z1)                \
    do {                                                                \
        s32 *q = S313_DUST_AREA;                                        \
        x002_cutscene_begin();                                          \
        ((u8 *)x022_camera_obj())[93] = 0;                              \
        MEM16(x005_camera_params + 2) = (yaw);                          \
        x022_camera_move(cx, 0xFFA00000, cz, 1);                        \
        x022_camera_wait();                                             \
        x022_wait(30);                                                  \
        q[0] = (x0); q[1] = -48; q[2] = (z0);                           \
        q[3] = (x1); q[4] = -48; q[5] = (z0);                           \
        q[6] = (x1); q[7] = -48; q[8] = (z1);                           \
        q[9] = (x0); q[10] = -48; q[11] = (z1);                         \
        s1st_sound_cmd(0x21F);                                          \
        x005_camera_shake(0x20000, 10);                                 \
        s1st_wait_frames(10);                                           \
        s1st_sound_cmd(0x281);                                          \
        x022_wait(20);                                                  \
    } while (0)

/* the map rebuilt, the dust rising while the camera shakes, the wall's flag set */
#define S313_COLLAPSE_END(flag)                                         \
    do {                                                                \
        x006_invalidate_stream();                                       \
        x006_rebuild_blocks();                                          \
        s1st_task_add(S313_DUST_TASK, S313_TASK_PRIO);                  \
        x002_flag_set(flag);                                            \
        x005_camera_shake(0xA0000, 1);                                  \
        s1st_wait_frames(10);                                           \
        x005_camera_shake(0, 60);                                       \
        s1st_wait_frames(30);                                           \
        s1st_sound_cmd(0x220);                                          \
        s1st_wait_frames(30);                                           \
        s1st_task_remove(S313_DUST_TASK);                               \
        x002_cutscene_end();                                            \
    } while (0)

/* each turn: flag 0x253 sets 0x302; the walls fall once each when their flags come (0x252 -> 0xC51, 0x254 ->
 * 0xC52, 0x251 -> 0xC53) */
ORIG(0x0605E254) s32 s313_walls(void)
{
    if (x002_flag_test(0x253))
        x002_flag_set(0x302);
    if (x002_flag_test(0x252) && !x002_flag_test(0xC51)) {
        S313_COLLAPSE_BEGIN(0, 0x2500000, 0x2D00000, 0x1E0, 0x2C0, 0x300, 0x2A0);
        S313_COPY(42, 2, 15, 40, 7, 3);
        sc_map_set_heights(S313_HEIGHTS_OPEN);
        S313_COPY(32, 8, 42, 39, 7, 3);
        S313_COLLAPSE_END(0xC51);
    }
    if (x002_flag_test(0x254) && !x002_flag_test(0xC52)) {
        S313_COLLAPSE_BEGIN((s16)0xF3AF, 0x3390000, 0x3130000, 0x300, 0x380, 0x340, 0x2E0);
        S313_COPY(42, 6, 24, 38, 4, 3);
        S313_COPY(32, 8, 45, 51, 4, 3);
        S313_COLLAPSE_END(0xC52);
    }
    if (x002_flag_test(0x251) && !x002_flag_test(0xC53)) {
        S313_COLLAPSE_BEGIN((s16)0xD7F8, 0x2900000, 0x1AD0000, 0x220, 0x2C0, 0x200, 0x180);
        S313_COPY(42, 10, 17, 48, 5, 4);
        S313_COPY(32, 8, 56, 50, 5, 4);
        S313_COLLAPSE_END(0xC53);
    }
    return 0;
}

/* the camera to an actor (its x, y, z) */
#define S313_CAMERA_TO(a)                                               \
    do {                                                                \
        s32 cz = *(s32 *)((u8 *)x022_actor_get(a) + 20);                \
        s32 cy = *(s32 *)((u8 *)x022_actor_get(a) + 16);                \
        x022_camera_move(*(s32 *)((u8 *)x022_actor_get(a) + 12), cy, cz, 1); \
    } while (0)

/* a unit off the field: out of the grid, its object freed, its record's +0x99 and +0x98 cleared */
#define S313_UNIT_GONE(u, rec)                                          \
    do {                                                                \
        x022_unit_sync_grid(u);                                         \
        x007_unit_obj_free(u);                                          \
        ((u8 *)x002_get_unit_record(u))[0x99] = 0;                      \
        ((u8 *)x002_get_unit_record(u))[0x98] = 0;                      \
        (rec)[0x98] = 0;                                                \
        (rec)[0x99] = 0;                                                \
    } while (0)

/* each turn: the join question; unit 0x80 beaten talks (0x9BE on) and vanishes (flag 0x300; hurt: flag 0x303),
 * then unit 0x81 with actor 61 (0x9C3 on; flag 0x301, hurt: 0x304); the battle music back when both are gone; unit
 * 0x92 (class 118) beaten speaks 0x9C8 and the battle ends (62) */
ORIG(0x0605E7A4) s32 s313_turn(s32 unit)
{
    u8 *rec, *a61;

    sc_join_ask(unit);
    if (!x002_flag_test(0x300)) {
        rec = (u8 *)x002_get_unit_record(0x80);
        if (S313_HP(rec) > 0) {
            if (S313_MAXHP(rec) != S313_HP(rec))
                x002_flag_set(0x303);
        } else {
            s1st_sound_cmd(0xF0);
            x002_cutscene_begin();
            x022_actor_turn_to(0x80, (s16)0x8000);
            ((u8 *)x022_camera_obj())[93] = 0;
            MEM16(x005_camera_params + 20) = 0x1000;
            MEM16(x005_camera_params + 2) = 0xF000;
            S313_CAMERA_TO(0x80);
            x022_camera_wait();
            x022_wait(30);
            S313_MSG = 0x9BE;
            x022_actor_set_anim(0x80, 5);
            s1st_wait_frames(18);
            x022_wait(20);
            x022_say(0x80, S313_PFLAGS);
            x022_wait(20);
            x022_actor_boing(0x80, 3);
            x022_actor_wait_script(0x80);
            x022_wait(20);
            x022_say(0x80, S313_PFLAGS);
            x022_wait(30);
            x022_actor_boing(0x80, 3);
            x022_actor_wait_script(0x80);
            x022_wait(40);
            x022_say(0x80, S313_PFLAGS);
            x022_wait(40);
            x022_say(0x80, S313_PFLAGS);
            x022_wait(30);
            s1st_sound_cmd(0x226);
            x022_actor_set_anim(0x80, 6);
            x022_actor_wait_anim(0x80);
            x022_wait(15);
            x022_actor_boing(0x80, 2);
            x022_actor_wait_script(0x80);
            x022_wait(20);
            x022_actor_set_anim(0x80, 5);
            s1st_wait_frames(18);
            x022_wait(30);
            x022_say(0x80, S313_PFLAGS);
            s1st_sound_cmd(0x223);
            x022_actor_vanish_fx(0x80);
            S313_UNIT_GONE(0x80, rec);
            x002_flag_set(0x300);
            x022_wait(40);
            x002_cutscene_end();
            if (x002_flag_test(0x301))
                return 1;
            x002_play_scene_music();
        }
    }
    if (!x002_flag_test(0x301)) {
        rec = (u8 *)x002_get_unit_record(0x81);
        if (S313_HP(rec) > 0) {
            if (S313_MAXHP(rec) != S313_HP(rec))
                x002_flag_set(0x304);
        } else {
            u8 *o;

            s1st_sound_cmd(0xF0);
            x002_cutscene_begin();
            a61 = (u8 *)x022_actor_get(61);
            MEM16(a61 + 8) = MEM16((u8 *)x022_actor_get(0x81) + 8);
            ((u8 *)x022_camera_obj())[93] = 0;
            MEM16(x005_camera_params + 20) = 0x1000;
            MEM16(x005_camera_params + 2) = 0x1000;
            S313_CAMERA_TO(0x81);
            x022_camera_wait();
            x022_wait(30);
            S313_MSG = 0x9C3;
            s1st_sound_cmd(0x274);
            o = (u8 *)x022_actor_get(0x81);
            if (o)
                x022_actor_set_pos(61, *(s32 *)(o + 12), *(s32 *)(o + 20));
            ((u8 *)x022_actor_get(0x81))[92] = 0;
            x022_say(61, S313_PFLAGS);
            x022_wait(20);
            x022_actor_boing(61, 3);
            x022_actor_wait_script(61);
            x022_wait(20);
            x022_say(61, S313_PFLAGS);
            x022_wait(30);
            o = (u8 *)x022_actor_get(61);
            if (o)
                x022_actor_set_pos(0x81, *(s32 *)(o + 12), *(s32 *)(o + 20));
            ((u8 *)x022_actor_get(61))[92] = 0;
            ((u8 *)x022_actor_get(0x81))[92] = 1;
            x022_wait(20);
            x022_actor_boing(0x81, 1);
            x022_actor_wait_script(0x81);
            x022_wait(10);
            x022_say(0x81, S313_PFLAGS);
            x022_wait(20);
            s1st_sound_cmd(0x22F);
            x022_actor_run_script(0x81, S313_VANISH_SCRIPT);
            x022_actor_wait_script(0x81);
            S313_UNIT_GONE(0x81, rec);
            x002_flag_set(0x301);
            x022_wait(40);
            x002_cutscene_end();
            if (x002_flag_test(0x300))
                return 1;
            x002_play_scene_music();
        }
    }
    rec = (u8 *)x002_get_unit_record(0x92);
    if (rec[0x78] != 118)
        return 0;
    if (S313_HP(rec) != 0)
        return 0;
    x002_cutscene_begin();
    ((u8 *)x022_camera_obj())[93] = 0;
    MEM16(x005_camera_params + 20) = 0x1000;
    MEM16(x005_camera_params + 2) = 0x1000;
    S313_CAMERA_TO(0x92);
    x022_camera_wait();
    x022_wait(30);
    S313_MSG = 0x9C8;
    x022_actor_boing(0x92, 2);
    x022_actor_wait_script(0x92);
    x022_say(0x92, S313_PFLAGS);
    x022_wait(10);
    sc_unit_effect(0x92);
    x022_wait(60);
    x022_say_face(-1, S313_PFLAGS, 0xD9);
    x022_wait(20);
    x002_cutscene_end();
    x002_flag_set(0xC1F);
    return 62;
}

/* the closing line: message 0x9C6, or 0x9C7 when one of flags 0x302-0x304 is set (face 0xD9) */
ORIG(0x0605ED44) s32 s313_closing(void)
{
    u32 msg = 0x9C6;

    if (x002_flag_test(0x302) || x002_flag_test(0x303) || x002_flag_test(0x304))
        msg++;
    x002_cutscene_begin();
    S313_MSG = msg;
    x022_say_face(-1, S313_PFLAGS, 0xD9);
    x002_cutscene_end();
    return 0;
}

/* at load: the walls not yet fallen put back in place (each region copied from its store) */
ORIG(0x0605EDB8) s32 s313_walls_restore(void)
{
    if (!x002_flag_test(0xC51)) {
        S313_COPY(15, 40, 42, 2, 7, 3);
        S313_COPY(42, 39, 15, 40, 7, 3);
        S313_COPY(32, 8, 42, 39, 7, 3);
    }
    if (!x002_flag_test(0xC52)) {
        S313_COPY(24, 38, 42, 6, 4, 3);
        S313_COPY(45, 51, 24, 38, 4, 3);
        S313_COPY(32, 8, 45, 51, 4, 3);
    }
    if (!x002_flag_test(0xC53)) {
        S313_COPY(17, 48, 42, 10, 5, 4);
        S313_COPY(56, 50, 17, 48, 5, 4);
        S313_COPY(32, 8, 56, 50, 5, 4);
    }
    sc_map_set_heights(S313_HEIGHTS_SHUT);
    x006_invalidate_stream();
    x006_rebuild_blocks();
    s1st_wait_frames(30);
    return 0;
}

/* a task: 15 frames in 100 a dust cloud (sprite 0x1195) rises at a random point of the quad */
ORIG(0x0605F060) void s313_dust_task(void)
{
    s32 *q = S313_DUST_AREA;
    s32 r, w, x, y, z;

    if (s1st_rand_n(100) > 84)
        return;
    r = s1st_rand16();
    w = q[3] - q[0] - 20;
    x = (r - s1st___sdivsi3(r, w) * w + q[0] + 10) << 16;
    r = s1st_rand16();
    y = (q[1] - r % 20 - 10) << 16;
    r = s1st_rand16();
    w = q[2] - q[11] - 20;
    z = (r - s1st___sdivsi3(r, w) * w + q[11] + 10) << 16;
    {
        u8 *o = (u8 *)x005_obj_create(0x1195, x, y, z);

        if (o) {
            o[93] = 0;
            o[97] = 0;
            o[98] |= 2;
            o[92] |= 0x40;
            x005_obj_set_script(o, S313_DUST_SCRIPT);
        }
    }
}

/* the AI hook: unit 0x81 attacks once walls 1 and 2 are down; unit 0x92 follows the leader and attacks when it can,
 * else waits */
ORIG(0x06061288) s32 s313_ai(s16 unit, u16 *cost, u16 *attr, s16 *act, void *ctx)
{
    if (unit == 0x81) {
        if (!x002_flag_test(0xC51))
            return 0;
        if (!x002_flag_test(0xC52))
            return 0;
        x012_unit_set_ai_mode(unit, 2);
        return 0;
    }
    if (unit != 0x92)
        return 0;
    sc_ai_follow_leader(unit);
    if ((s16)x012_ai_approach_attack(unit, cost, attr, act, ctx, 2) == 1)
        return 1;
    act[0] = 99;
    act[3] = 0;
    act[4] = -1;
    ((s16 *)ctx)[0] = -1;
    ((s16 *)ctx)[1] = -1;
    return 1;
}

/* the move-range hook: with flag 0x248, units 0x8B/0x8C (while unit 0x81's trigger nibble is 0 or 1) may only
 * cross two openings (phase 1), all cells freed again after (phase 0) */
ORIG(0x06061394) void s313_move_range(s16 unit, u16 *attr, s16 phase)
{
    if (!x002_flag_test(0x248))
        return;
    if ((u16)(unit - 0x8B) > 1)
        return;
    if ((*(u32 *)((u8 *)x002_get_unit_record(0x81) + 0x74) & 15) > 1)
        return;
    if (phase == 1) {
        sc_attr_rect_block(attr, 0, 0, 64, 64);
        sc_attr_rect_unblock(attr, 8, 27, 21, 4);
        sc_attr_rect_unblock(attr, 14, 25, 9, 2);
    } else
        sc_attr_rect_unblock(attr, 0, 0, 64, 64);
}

/* the unit-list hook: while unit 0x81 leads the turn order and flag 0x247 or 0x248 is up (not 0x246), side 0 lists
 * the living force members and monsters (not class 118) of that front; -1 ends; their count (-1: the default) */
ORIG(0x06061434) s32 s313_unit_list(s16 *out, s16 side, u8 front)
{
    s16 list[62];
    s16 k, n, cnt;
    u8 *rec;

    if (x002_flag_test(0x246))
        return -1;
    if (!x002_flag_test(0x247) && !x002_flag_test(0x248))
        return -1;
    if (*(s16 *)(S313_GS + 44 + 2 * *(s16 *)(S313_GS + 42)) != 0x81)
        return -1;
    if (side)
        return -1;
    n = 0;
    cnt = x002_force_list(4, list);
    for (k = 0; k < cnt; k++) {
        rec = (u8 *)x002_get_unit_record(list[k]);
        if (S313_HP(rec) > 0 && rec[0x98] == front && rec[0x99] && rec[0x97] == side)
            out[n++] = list[k];
    }
    for (k = 0x80; k <= 0xBB; k++) {
        rec = (u8 *)x002_get_unit_record(k);
        if (rec && rec[0x78] != 118 && rec[0x98] == front && S313_HP(rec) > 0 && rec[0x99] && rec[0x97] == side)
            out[n++] = k;
    }
    out[n] = -1;
    return n;
}

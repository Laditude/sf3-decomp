/* X1BTL308.BIN: S3 battle 8's own code (the gate scenes, the monsters' arrivals and their AI hooks).
 *
 * Characters: 7 Julian, 31 Gracia, 32 Donhort, 40-48 the force, 61-63 the scene's actors (61, 62 the camera rig's
 * eye and target), monsters 0x80-0xBB (0x83-0x8A the gate's guards, 0x94 the one at the gate). Flag 0x280: the gate
 * is broken; 0x24D + unit: a guard's turn to come out. Calls to 0x06070000 + 12k inside a cutscene bracket are X022's,
 * outside (the AI, placement and targeting hooks) X012's. */
#include "scene.h"

#define s1st_fade_white     CALLF(FN1ST(0x06014284), void, (u32, s32))
#define b308_memcpy         CALLF(0x06020F08, void, (void *, const void *, u32))
#define x005_new_obj        CALLF(0x0603C918, u8 *, (s32, s32, s32, s32))   /* X005 2: an object (sprite, x, y, z) */
#define x005_script         CALLF(0x0603C93C, void, (u8 *, u32))    /* X005 5 */
#define x005_shake          CALLF(0x0603CAB0, void, (s32, s32))     /* X005 36 */
#define x007_e26            CALLF(0x06054638, void, (s32, u32))     /* X007 26: a door object for slot k */
#define x022_sync_grid      CALLF(0x06070480, void, (s32))          /* X022 96 */
#define x012_e35            CALLF(0x060701A4, void, (s32, s32, s32))    /* X012 35 */
#define x012_slot_flags     CALLF(0x06070198, u32, (s32))           /* X012 34 */
#define x012_set_ai_mode    CALLF(0x060701BC, void, (s32, s32))     /* X012 37 */
#define x012_occ_clear      CALLF(0x06070288, void, (void))         /* X012 54 */
#define x012_occ_build      CALLF(0x06070294, void, (s32, s32))     /* X012 55 */
#define x012_occ_get        CALLF(0x060702A0, s32, (s32, s32))      /* X012 56: the unit on a cell, 0xFF none */
#define x012_tile_is_free   CALLF(0x0607036C, s32, (s32, s32))      /* X012 73 */
#define b308_061930         CALLF(FN(0x06061930), void, (s32))          /* shared, not yet in C */
#define b308_sort           CALLF(FN(0x0606113C), void, (s32, s16 *, s32, s16 *, s32))   /* shared: units sorted by a key */

#define MSG                 MEM32(0x06023B04)
#define FADE_MASK           MEM32(0x06023AF0)
#define FADE_LEN            MEM32(0x06023AF4)
#define GSP                 ((u8 *)MEM32(0x0602A054))   /* the game state: +0x100 the leader, +0x11F the difficulty */
#define REGION              ((u8 *)0x060B73BD)          /* the gate's three region bytes (every other byte) */
#define GUARD_CELLS         ((const s16 *)0x06063060)   /* guards 0x83-0x88: their cells {x, y} */
#define HEROES              ((const s16 *)0x06063078)   /* five force members the monsters go for */
#define REC(u)              ((u8 *)x002_get_unit_record(u))
#define HP(r)               (*(s16 *)((r) + 0x82))
#define CELL_X(r)           ((r)[0x7C])
#define CELL_Y(r)           ((r)[0x7E])
#define TABLE(r)            ((r)[0x98])
#define CELL_POS(c)         (((c) * 32 + 16) << 16)
#define OBJ_POS(o, k)       (*(s32 *)((o) + 12 + 4 * (k)))

void b308_gate_falls(void);
void b308_guards_enter(void);
void b308_spark(s32 x, s32 y, s32 z);
void b308_guard_flags(s32 unit, s32 slot, s32 cost, s32 attr);
s16 b308_weakest_hero(void);

/* stub 8 (after a turn): the gate's monster 0x94 marked; once it is down it leaves the map; when no counted monster
 * is left and the leader stands, the exit is prefetched */
ORIG(0x0605E230) __attribute__((optimize("no-bit-tests"))) s32 b308_after_turn(s32 unit)
{
    u8 *r, *gate;
    s32 u, alive = 0, kind;

    s1st_debug_print_dec(unit, 24, 22);
    sc_dead_monster_flags();
    b308_061930(unit);
    gate = REC(0x94);
    gate[0xA5] = 1;
    if (HP(REC(0x94)) <= 0 && REC(0x94)[0x99]) {
        gate[0x99] = 0;
        x012_e35(0x94, 0x10000000, 0x10000000);
    }
    for (u = 0x80; u <= 0xBB; u++) {
        r = REC(u);
        if (!TABLE(r) || TABLE(r) > 127 || HP(r) <= 0)
            continue;
        kind = r[0x97];
        if (!kind || kind == 3 || kind == 7 || kind == 8 || kind == 9)
            continue;
        if (!(x012_slot_flags(u) & 0x40))
            alive++;
    }
    if (!alive && HP(REC(GSP[0x100])))
        x002_prefetch_exit(1);
    return 0;
}

/* stub 14: the leader's line: 0xA1E once the gate fell, 0xA1D when every one of Donhort, 45 and the force's members
 * 43, 42, 46, 48 (group 3) is down, else 0xA1C */
ORIG(0x0605E354) s32 b308_leader_line(void)
{
    s16 ids[4];
    s16 down, all;
    s32 k;
    u32 msg = 0xA1C;

    ids[0] = 43;
    ids[1] = 42;
    ids[2] = 46;
    ids[3] = 48;
    down = HP(REC(32)) == 0;
    all = 2;
    if (HP(REC(45)) == 0)
        down = down + 1;
    for (k = 0; k <= 3; k++)
        if (x002_force_nibble_get(ids[k] << 2) == 3) {
            all = all + 1;
            if (HP(REC(ids[k])) == 0)
                down = down + 1;
        }
    x002_cutscene_begin();
    if (x002_flag_test(0x280))
        MSG = msg + 2;
    else if (down == all)
        MSG = msg + 1;
    else
        MSG = msg;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* stub 16 (the map rebuilt): the doors' objects registered with X007; the gate's objects hidden and its regions
 * opened once it fell, else monster 0x94's object marked */
ORIG(0x0605E4AC) s32 b308_map_rebuilt(void)
{
    s16 doors[6];
    s32 k;

    doors[0] = 0x13B;
    doors[1] = 0x13C;
    doors[2] = 0x13F;
    doors[3] = -1;
    doors[4] = 0x13E;
    doors[5] = 0x13D;
    for (k = 0; k <= 5; k++)
        if (doors[k] != -1)
            x007_e26(k + 0x91, sc_obj_get(doors[k]));
    if (x002_flag_test(0x280)) {
        ((u8 *)sc_obj_get(0xBC))[0x5C] = 0;
        ((u8 *)sc_obj_get(0xBB))[0x5C] = 0;
        REGION[0] = 2;
        REGION[2] = 2;
        REGION[4] = 2;
    } else {
        sc_unit_obj_get(0x94)[0x62] |= 2;
        sc_unit_obj_get(0x94)[0x5C] |= 0x40;
    }
    return 0;
}

/* stub 17: event 1 the gate falls, 2 the guards come; 1 when one ran */
ORIG(0x0605E598) s32 b308_event(s32 ev)
{
    if (ev == 1)
        b308_gate_falls();
    else if (ev == 2)
        b308_guards_enter();
    else
        return 0;
    return 1;
}

/* stub 18: flag 0x144 */
ORIG(0x0605E5C4) s32 b308_flag_144(void)
{
    x002_flag_set(0x144);
    sc_nop();
    return 0;
}

/* the gate falls: sparks over it for 16 steps, a white flash, its objects gone (flag 0x280); 63 sends 0x80-0x82 out
 * through the doors (objects 0xC4, 0xC1) to their cells */
ORIG(0x0605E5E4) void b308_gate_falls(void)
{
    u8 *eye, *target, *o;
    s32 k, a, b, y;

    x002_cutscene_begin();
    eye = (u8 *)x022_actor_get(61);
    target = (u8 *)x022_actor_get(62);
    x022_camrig_start();
    s1st_wait_frames(1);
    x022_camrig_bind(eye, target, 1);
    x022_obj_move_frames(eye, 0x3FD0000, 0xFF600000, 0x33F0000, 30);
    x022_obj_move_frames(target, 0x3EF0000, 0xFFCC0000, 0x4E00000, 30);
    x022_obj_wait_move(eye);
    x022_obj_wait_move(target);
    x022_wait(15);
    x005_shake(0x40000, 8);
    for (k = 0; k <= 15; k++) {
        a = s1st_rand16();
        b = s1st_rand16();
        y = 0xFFF00000 - (a + b) * 48;
        a = s1st_rand16();
        b = s1st_rand16();
        b308_spark(0x3E80000 - (b + a) * 32, y, 0x4CC0000);
        x022_wait(4);
        a = s1st_rand16();
        b = s1st_rand16();
        y = 0xFFF00000 - (b + a) * 32;
        a = s1st_rand16();
        b = s1st_rand16();
        b308_spark(0x4280000 - (b + a) * 32, y, 0x4CC0000);
        x022_wait(4);
        if (k == 12) {
            s1st_fade_white(FADE_MASK, FADE_LEN);
            x022_obj_move_frames(eye, 0x40F0000, 0xFECF0000, 0x1150000, 20);
        }
    }
    x005_shake(0, 8);
    ((u8 *)sc_obj_get(0xBC))[0x5C] = 0;
    ((u8 *)sc_obj_get(0xBB))[0x5C] = 0;
    x002_flag_set(0x280);
    s1st_fade_in(FADE_MASK, FADE_LEN);
    s1st_fade_wait();
    x022_obj_wait_move(eye);
    x022_obj_wait_move(target);
    x022_obj_move_frames(eye, 0x4450000, 0xFE730000, 0x3920000, 60);
    x022_obj_move_frames(target, 0x3F10000, 0xFF4C0000, 0x5310000, 60);
    x022_obj_wait_move(eye);
    x022_obj_wait_move(target);
    x022_wait(15);
    *(s32 *)((u8 *)x022_actor_get(63) + 56) = 0x40000;
    *(s32 *)((u8 *)x022_actor_get(63) + 52) = 0x40000;
    x022_actor_turn_to(63, -0x8000);
    x022_wait(10);
    MSG = 0x9E8;
    x022_actor_boing(63, 2);
    x022_say(63, 0x80);
    x022_actor_wait_script(63);
    x022_actor_walk_to(63, 0x3F00000, 0x5500000);
    x022_actor_wait_move(63);
    x022_wait(15);
    s1st_sound_cmd(0x232);
    sc_obj_script(0xC4, 0x06061CCC);
    sc_obj_script(0xC1, 0x06061CF0);
    sc_obj_wait_script(0xC4);
    x022_actor_walk_to(63, 0x3F00000, 0x5700000);
    x022_actor_wait_move(63);
    x022_actor_set_pos(63, 0x10000000, 0x10000000);
    s1st_sound_cmd(0x232);
    sc_obj_script(0xC4, 0x06061CF0);
    sc_obj_script(0xC1, 0x06061CCC);
    sc_obj_wait_script(0xC4);
    x022_obj_move_frames(eye, 0x49C0000, 0xFF2F0000, 0x3410000, 60);
    x022_obj_move_frames(target, 0x3F40000, 0xFFC80000, 0x4BC0000, 60);
    x022_obj_wait_move(eye);
    x022_obj_wait_move(target);
    x022_wait(15);
    x022_actor_turn_to(0x80, -0x8000);
    o = (u8 *)x022_actor_get(0x80);
    o[0x5D] = 0;
    *(s32 *)(o + 80) = 0xFFE00000;
    OBJ_POS(o, 1) = 0xFFE00000;
    x022_actor_set_pos(0x80, 0x3F00000, 0x5100000);
    o = (u8 *)x022_actor_get(0x81);
    o[0x5D] = 0;
    *(s32 *)(o + 80) = 0xFFE00000;
    OBJ_POS(o, 1) = 0xFFE00000;
    x022_actor_set_pos(0x81, 0x3D00000, 0x5100000);
    o = (u8 *)x022_actor_get(0x82);
    o[0x5D] = 0;
    *(s32 *)(o + 80) = 0xFFE00000;
    OBJ_POS(o, 1) = 0xFFE00000;
    x022_actor_set_pos(0x82, 0x4100000, 0x5100000);
    o = REC(0x80);
    x022_actor_walk_to(0x80, CELL_POS(CELL_X(o)), CELL_POS(CELL_Y(o)));
    x022_actor_wait_move(0x80);
    o = REC(0x81);
    x022_actor_walk_to(0x81, CELL_POS(CELL_X(o)), CELL_POS(CELL_Y(o)));
    o = REC(0x82);
    x022_actor_walk_to(0x82, CELL_POS(CELL_X(o)), CELL_POS(CELL_Y(o)));
    x022_actor_wait_move(0x82);
    x022_actor_set_anim(0x81, 1);
    x022_sync_grid(0x80);
    x022_sync_grid(0x81);
    x022_sync_grid(0x82);
    ((u8 *)x022_actor_get(0x80))[0x5D] = 3;
    ((u8 *)x022_actor_get(0x81))[0x5D] = 3;
    ((u8 *)x022_actor_get(0x82))[0x5D] = 3;
    MSG = 0x9E9;
    x022_actor_boing(63, 2);
    x022_say(63, 0x80);
    x022_actor_wait_script(63);
    x022_actor_boing(63, 1);
    x022_actor_wait_script(63);
    x022_say(63, 0x80);
    x022_camrig_stop();
    REGION[0] = 2;
    REGION[2] = 2;
    REGION[4] = 2;
    x002_cutscene_end();
}

/* the guards come in: for each monster above 0x88 in the turn list (0x060C8000, -1 ended, at most 32), the camera
 * goes to its group's door, the door opens (sound 0x235), it walks to its cell and the door closes; a group with no
 * door prints an error and walks it anyway */
ORIG(0x0605EBA0) void b308_guards_enter(void)
{
    struct {
        s16 cam[5][6];                  /* per group: the eye's and the target's point (cells / 16.16 high halves) */
        s16 pos[5][3];                  /* per group: where the guard appears */
        s16 gap1;
        s16 door[5];                    /* per group: its door object (-1 none) */
        s16 gap2;
        s16 group[8];                   /* per guard 0x89-0x90: its group */
    } t;
    u8 *eye, *target, *rec, *o;
    u8 *done;
    s16 *list;
    s32 k, unit, g, cx, cy;

    b308_memcpy(t.cam, (const void *)0x0605EB58, 60);
    t.pos[0][0] = 0x4D0;
    t.pos[0][1] = -64;
    t.pos[0][2] = 0x390;
    t.pos[1][0] = 0x4D0;
    t.pos[1][1] = -96;
    t.pos[1][2] = 0x570;
    t.pos[2][0] = 0x470;
    t.pos[2][1] = -160;
    t.pos[2][2] = 0x530;
    t.pos[3][0] = 0x370;
    t.pos[3][1] = -160;
    t.pos[3][2] = 0x530;
    t.pos[4][0] = 0x2B0;
    t.pos[4][1] = -64;
    t.pos[4][2] = 0x390;
    t.door[0] = 0x106;
    t.door[1] = 0x107;
    t.door[2] = -1;
    t.door[3] = -1;
    t.door[4] = 0x105;
    t.group[0] = 3;
    t.group[1] = 2;
    t.group[2] = 4;
    t.group[3] = 0;
    t.group[4] = 1;
    t.group[5] = 0;
    t.group[6] = 0;
    t.group[7] = 1;
    x002_cutscene_begin();
    eye = (u8 *)x022_actor_get(61);
    target = (u8 *)x022_actor_get(62);
    x022_camrig_start();
    s1st_wait_frames(1);
    x022_camrig_bind(eye, target, 1);
    list = (s16 *)0x060C8000;
    for (k = 0; k <= 31; k++) {
        unit = *list++;
        if (unit == -1)
            break;
        if (unit <= 0x88)
            continue;
        rec = REC(unit);
        g = t.group[unit - 0x89];
        x022_obj_move_frames(eye, t.cam[g][0] << 16, t.cam[g][1] << 16, t.cam[g][2] << 16, 32);
        x022_obj_move_frames(target, t.cam[g][3] << 16, t.cam[g][4] << 16, t.cam[g][5] << 16, 32);
        x022_obj_wait_move(eye);
        x022_obj_wait_move(target);
        x022_wait(15);
        o = (u8 *)x022_actor_get(unit);
        cx = CELL_X(rec);
        cy = CELL_Y(rec);
        done = o + 93;
        *done = 0;
        *(s32 *)(o + 80) = t.pos[g][1] << 16;
        OBJ_POS(o, 0) = t.pos[g][0] << 16;
        OBJ_POS(o, 1) = t.pos[g][1] << 16;
        OBJ_POS(o, 2) = t.pos[g][2] << 16;
        if (t.door[g] != -1) {
            s1st_sound_cmd(0x235);
            ((u8 *)sc_obj_get(t.door[g]))[0x5C] = 0;
            x022_wait(15);
            x022_actor_walk_to(unit, CELL_POS(cx), CELL_POS(cy));
            x022_actor_wait_move(unit);
            s1st_sound_cmd(0x235);
            ((u8 *)sc_obj_get(t.door[g]))[0x5C] = 3;
            x022_wait(15);
            *done = 3;
        } else {
            s1st_debug_print(0x0605EB94, 12, 15);
            x022_actor_walk_to(unit, CELL_POS(cx), CELL_POS(cy));
            x022_actor_wait_move(unit);
            x022_wait(15);
        }
    }
    x022_camrig_stop();
    x002_cutscene_end();
}

/* a spark at (x, y, z): sound 0x223 and an effect object (sprite 0x1186) with a random drift */
ORIG(0x0605EF70) void b308_spark(s32 x, s32 y, s32 z)
{
    u8 *o;
    s32 r;

    s1st_sound_cmd(0x223);
    o = x005_new_obj(0x1186, x, y, z);
    if (o) {
        o[0x5D] = 0;
        o[0x62] |= 2;
        o[0x5C] |= 0x40;
        r = s1st_rand16();
        *(s32 *)(o + 28) = ((s32)((u32)r >> 31) + r >> 1) + 0xCCCC;   /* r / 2 */
        *(s32 *)(o + 32) = 0xCCCC;
        x005_script(o, 0x06061D60);
    }
}

/* the guards' AI mode (X012 37) by the battle's state; 1 when the action was decided here */
#define SET_ON_HIT(u, k)    do { if (REC(k)[5] == 1) { x012_set_ai_mode(u, 1); REC(u)[5] = 1; } } while (0)
/* stub 19 (AI override): monsters' modes by who has fallen; guards 0x89-0x8D on their cells wait in place */
ORIG(0x060604FC) s32 b308_ai_hook(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    u32 cell;

    switch (unit) {
    case 0x80: case 0x81: case 0x82:
        if (REC(unit)[1] > 4)
            x012_set_ai_mode(unit, 1);
        return 0;
    case 0x83:
        if (HP(REC(0x86)) > 0 && HP(REC(0x87)) > 0)
            ;
        else if (HP(REC(0x87)) > 0)
            return 0;
        x012_set_ai_mode(unit, 1);
        REC(unit)[5] = 1;
        return 0;
    case 0x84:
        SET_ON_HIT(unit, 0x83);
        if (HP(REC(0x83)) <= 0)
            x012_set_ai_mode(unit, 2);
        return 0;
    case 0x85:
        SET_ON_HIT(unit, 0x86);
        if (HP(REC(0x86)) <= 0)
            x012_set_ai_mode(unit, 2);
        return 0;
    case 0x86:
    case 0x87:
        if (HP(REC(unit == 0x86 ? 0x83 : 0x86)) > 0)
            return 0;
        x012_set_ai_mode(unit, 1);
        REC(unit)[5] = 1;
        return 0;
    case 0x88:
        SET_ON_HIT(unit, 0x87);
        if (HP(REC(0x88)) <= 0)
            x012_set_ai_mode(unit, 2);
        return 0;
    case 0x8B:
        cell = 0x18002400;
        goto on_cell;
    case 0x8C:
        cell = 0x26001700;
        goto on_cell;
    case 0x8D:
        cell = 0x26002400;
    on_cell:
        if ((*(u32 *)(REC(unit) + 0x7C) & 0xFF00FF00) != cell)
            return 0;
        /* fall through */
    case 0x89: case 0x8A:
        act[0] = 1;
        act[1] = 66;
        act[2] = 1;
        act[4] = b308_weakest_hero();
        act[5] = -1;
        act[3] = 1;
        ctx[0] = -1;
        ctx[1] = -1;
        return 1;
    case 0x8E:
        if (REC(0x8C) && REC(0x8D))
            return 0;
        x012_set_ai_mode(unit, 1);
        return 0;
    case 0x8F:
        if (HP(REC(0x8C)) > 0)
            return 0;
        x012_set_ai_mode(unit, 1);
        return 0;
    case 0x90:
        if (GSP[0x11F] == 3)
            x012_set_ai_mode(unit, 1);
        else if (HP(REC(0x8D)) <= 0)
            x012_set_ai_mode(unit, 2);
        return 0;
    }
    return 0;
}

/* stub 22 (arrivals of kinds 4 and 5): whether a monster comes now (1): 0x80-0x82 once 0x94 fell; the others by the
 * difficulty or their turn flag (0x24D + unit), 0x89 and 0x8A every few rounds */
ORIG(0x06060794) s32 b308_arrival(s16 unit, s32 slot, s32 cost, s32 attr)
{
    u8 *r;
    s32 level;

    b308_guard_flags(unit, slot, cost, attr);
    switch (unit) {
    case 0x80: case 0x81: case 0x82:
        if (TABLE(REC(unit)) <= 127)
            return 0;
        return HP(REC(0x94)) > 0 ? 0 : 1;
    case 0x8B: case 0x8E: case 0x90:
        level = 1;
        goto by_level;
    case 0x8C: case 0x8D:
        level = 2;
        goto by_level;
    case 0x8F:
        level = 3;
    by_level:
        if (TABLE(REC(unit)) <= 127)
            return 0;
        return GSP[0x11F] == level;
    case 0x83: case 0x84: case 0x85: case 0x86: case 0x87: case 0x88:
        REC(unit)[0] = 1;
        if (HP(REC(unit)) > 0)
            return 0;
        return x002_flag_test(unit + 0x24D) ? 1 : 0;
    case 0x89: case 0x8A:
        if (HP(REC(unit)) > 0)
            return 0;
        r = REC(unit);
        if (r[5] != 2)
            return 0;
        REC(unit)[5] = 0xFF;
        return 1;
    }
    return 0;
}

/* stub 27 (after deployment): the guards 0x83-0x8A put in table 3 on their cells, the force's cells set; 1 */
ORIG(0x06060924) s32 b308_deployed(void)
{
    s16 u;
    u8 *r;

    for (u = 0x83; u <= 0x8A; u++) {
        r = REC(u);
        TABLE(r) = 3;
        r[0x99] = 1;
        if ((u16)(u - 0x83) <= 5) {
            CELL_X(r) = GUARD_CELLS[(u - 0x83) * 2];
            CELL_Y(r) = GUARD_CELLS[(u - 0x83) * 2 + 1];
            r[5] = 0;
        }
        if ((u16)(u - 9) <= 1)
            r[5] = 0xFF;
    }
    r = REC(7);
    CELL_X(r) = 31;
    CELL_Y(r) = 19;
    *(u16 *)(r + 0x80) = 0;
    r = REC(31);
    CELL_X(r) = 30;
    CELL_Y(r) = 19;
    *(u16 *)(r + 0x80) = 0;
    r = REC(44);
    CELL_X(r) = 30;
    CELL_Y(r) = 18;
    *(u16 *)(r + 0x80) = 0;
    r = REC(40);
    CELL_X(r) = 31;
    CELL_Y(r) = 18;
    *(u16 *)(r + 0x80) = 0;
    r = REC(47);
    CELL_X(r) = 32;
    CELL_Y(r) = 18;
    *(u16 *)(r + 0x80) = 0;
    r = REC(32);
    CELL_X(r) = 47;
    CELL_Y(r) = 25;
    *(u16 *)(r + 0x80) = 0xC000;
    r = REC(45);
    CELL_X(r) = 48;
    CELL_Y(r) = 26;
    *(u16 *)(r + 0x80) = 0xC000;
    r = REC(42);
    if (TABLE(r) != 3)
        r = REC(43);
    CELL_X(r) = 48;
    CELL_Y(r) = 25;
    *(u16 *)(r + 0x80) = 0xC000;
    r = REC(46);
    CELL_X(r) = 48;
    CELL_Y(r) = 27;
    *(u16 *)(r + 0x80) = 0xC000;
    r = REC(48);
    CELL_X(r) = 47;
    CELL_Y(r) = 26;
    *(u16 *)(r + 0x80) = 0xC000;
    return 1;
}

/* stub 29 (targets, the 5th argument 7 only): the units next to the attacker decide: with a plain monster (+0x97 0)
 * next to it (or none) the live monsters of table 3 left of column 36, else the five heroes in table 3 and the
 * monsters on the field; the list (-1 ended) and its length; -1 = the default */
ORIG(0x06060AD8) s32 b308_targets(s16 unit, s32 x, s32 y, s32 h, s32 far, s32 nearr, s16 *list)
{
    u8 *r;
    s32 cx, cy, i, n, u;
    s16 who;

    if ((s16)far != 7)
        return -1;
    r = REC(unit);
    cx = CELL_X(r);
    cy = CELL_Y(r);
    x012_occ_clear();
    x012_occ_build(unit, 3);
    who = x012_occ_get((s16)(cx - 1), cy);
    if (who == 0xFF) {
        who = x012_occ_get((s16)(cx + 1), cy);
        if (who == 0xFF) {
            who = x012_occ_get(cx, (s16)(cy - 1));
            if (who == 0xFF) {
                who = x012_occ_get(cx, (s16)(cy + 1));
                if (who == 0xFF)
                    who = unit;
            }
        }
    }
    n = 0;
    if (!REC(who)[0x97]) {
        for (i = 0; i <= 59; i++) {
            u = 0x80 + i;
            r = REC(u);
            if (r && CELL_X(r) <= 35 && HP(r) > 0 && TABLE(r) == 3 && MON_LEGACY(r) != 0xB5 && r[0x97])
                list[n++] = u;
        }
    } else {
        for (i = 0; i <= 4; i++)
            if (TABLE(REC(HEROES[i])) == 3 && HP(REC(HEROES[i])) > 0)
                list[n++] = HEROES[i];
        for (i = 0; i <= 59; i++) {
            u = 0x80 + i;
            r = REC(u);
            if (!r[0x97] && r[0x99] == 1 && HP(r) > 0)
                list[n++] = u;
        }
    }
    list[n] = -1;
    return n;
}

/* the guards' turn flags (0x24D + unit): with flag 0x114 and 0x80 in table 3, a fallen guard of 0x86-0x88 is
 * called when cell (35, 38) is free and one of 0x83-0x85 when (27, 38) is; 0x89 and 0x8A count their rounds down */
ORIG(0x06060CE0) void b308_guard_flags(s32 unit, s32 slot, s32 cost, s32 attr)
{
    s16 fallen[74];
    s16 u;
    s32 n;
    u8 *r, b;

    if (!x002_flag_test(0x114))
        return;
    if (TABLE(REC(0x80)) == 3) {
        for (u = 0x83; u <= 0x88; u++)
            x002_flag_clear(u + 0x24D);
        n = 0;
        if ((s16)x012_tile_is_free(35, 38)) {
            for (u = 0x86; u <= 0x88; u++)
                if (HP(REC(u)) <= 0)
                    fallen[n++] = u;
            if (n > 0)
                x002_flag_set(fallen[0] + 0x24D);
        }
        n = 0;
        if ((s16)x012_tile_is_free(27, 38)) {
            for (u = 0x83; u <= 0x85; u++)
                if (HP(REC(u)) <= 0)
                    fallen[n++] = u;
            if (n > 0)
                x002_flag_set(fallen[0] + 0x24D);
        }
    }
    for (u = 0x89; u <= 0x8A; u++) {
        r = REC(u);
        if (HP(r) > 0)
            continue;
        b = r[5];
        r[5] = b == 0xFF ? 0 : b + 1;
    }
}

/* the target for the guards' attack: the one live hero (table 3) or monster of table 3 group 1 (+0x98 0x301),
 * else the weakest of them (b308_sort by HP, its order picked at random) */
ORIG(0x06060E30) s16 b308_weakest_hero(void)
{
    s16 ids[74], hp[74];
    s32 n = 0, i, u;
    u8 *r;

    for (i = 0; i <= 4; i++)
        if (TABLE(REC(HEROES[i])) == 3 && HP(REC(HEROES[i])) > 0)
            ids[n++] = HEROES[i];
    for (i = 0; i <= 59; i++) {
        u = 0x80 + i;
        r = REC(u);
        if (!r[0x97] && *(u16 *)(r + 0x98) == 0x301 && HP(r) > 0)
            ids[n++] = u;
    }
    if ((s16)n != 1) {
        for (i = 0; i < (s16)n; i++)
            hp[i] = HP(REC(ids[i]));
        b308_sort((s16)n, ids, 0, hp, s1st_rand_n(2) == 0);
    }
    return ids[0];
}

/* X1BTL320.BIN: battle scene (scene row 23) where four monsters (0x80-0x83) march across the map, each walking
 * straight ahead until something blocks it, then turning a quarter; once all four reach the centre (flags
 * 0x300-0x303) a pillar of light rises there (sc_light_pillar). Reinforcements (0x88-0x9B) arrive one at a time
 * where a character stands on terrain 2. With debug flag 0x11E the march prints its state on screen. */
#include "scene.h"

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x11F the round */
#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say (the fade block's +20) */
#define CAM_YAW             MEM16(x005_camera_params + 2)
#define MAP_HEADER          (*(u8 **)0x06064488)
#define FACE_SCRIPT         0x06062BF8              /* an object turning to its +104 angle (face_step) */
#define MARCH_SCRIPT        0x06062B2C
#define STR_TURN            0x0605E22C              /* debug strings */
#define STR_ROUTE           0x06061A0C

#define s1st_print_str      CALLF(0x0600D298, void, (u32, s32))    /* a string into text cells (string, cell) */
#define s1st_print_hex      CALLF(0x0600D2B4, void, (u32, s32))    /* eight hex digits into text cells */
#define s1st_DEC0           CALLF(0x0600DEC0, void, (u32))
#define x007_unit_obj       CALLF(0x0605450C, u8 *, (s32))         /* X007 slot 1: a unit's object */
#define cost_at             CALLF(0x0606189C, u16, (s32, s32, u16 *))  /* the cost map's cell (x, y) */

void face_set(s32 unit);
s32 plan_move(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx, s32 mode);
s32 walk_ahead(s16 unit, s16 *out, u16 *cost);

/* debug (flag 0x11E): a string or a hex value at text cell (10, row), then frames */
#define DEBUG_STR(s, row, frames) do { \
        if (x002_flag_test(0x11E)) { \
            s1st_print_str(s, s1st_text_cell_addr(10, row)); \
            s1st_wait_frames(frames); \
        } \
    } while (0)
#define DEBUG_HEX(v, row, frames) do { \
        if (x002_flag_test(0x11E)) { \
            s1st_print_hex(v, s1st_text_cell_addr(10, row)); \
            s1st_wait_frames(frames); \
        } \
    } while (0)

/* header slot 8, a unit down (any unit): a defeated monster may ask to join; a marcher (0x80-0x83) turns to its kept
 * facing (+0x80 = +5 << 8); a marcher standing on one of the centre's four cells sets its flag (0x300 + k).
 * 1 once all four are there */
ORIG(0x0605E230) s32 hdr_unit_down(s32 unit)
{
    u8 *rec;
    u32 at;

    sc_join_ask(unit);
    if ((u32)(unit - 0x80) <= 3) {
        rec = (u8 *)x002_get_unit_record(unit);
        MEM16(rec + 0x80) = rec[5] << 8;
        DEBUG_STR(STR_TURN, 13, 0);
        DEBUG_HEX(MEMS16(rec + 0x80), 14, 10);
        s1st_wait_frames(5);
        face_set(unit);
        s1st_wait_frames(5);
    }
    at = MEM32(x002_get_unit_record(unit) + 0x7C) & 0xFF00FF00;
    if (at == 0x0C003400 || at == 0x0D003300 || at == 0x0C003200 || at == 0x0B003300) {
        if (unit == 0x80)
            x002_flag_set(0x300);
        if (unit == 0x81)
            x002_flag_set(0x301);
        if (unit == 0x82)
            x002_flag_set(0x302);
        if (unit == 0x83)
            x002_flag_set(0x303);
    }
    return x002_flag_test(0x300) && x002_flag_test(0x301) && x002_flag_test(0x302) && x002_flag_test(0x303);
}

/* header slot 9, the marchers' arrival: the camera on the centre, the four turn (animation 3) and run their script,
 * the exit's file fetched, a pillar of light rises at the centre (flag 0x100) */
ORIG(0x0605E3B4) s32 hdr_arrival(void)
{
    x002_cutscene_begin();
    CAM_YAW = 0x71C;
    x022_camera_move(0x1900000, -1, 0x6700000, 1);
    x022_camera_wait();
    x022_wait(30);
    s1st_sound_cmd(0x21D);
    x022_actor_set_anim(0x80, 3);
    x022_actor_set_anim(0x81, 3);
    x022_actor_set_anim(0x82, 3);
    x022_actor_set_anim(0x83, 3);
    x022_actor_run_script(0x80, MARCH_SCRIPT);
    x022_actor_run_script(0x81, MARCH_SCRIPT);
    x022_actor_run_script(0x82, MARCH_SCRIPT);
    x022_actor_run_script(0x83, MARCH_SCRIPT);
    x022_actor_wait_script(0x83);
    x002_prefetch_exit(10);
    x022_wait(40);
    s1st_sound_cmd(0x215);
    sc_light_pillar(0x1900000, 0, 0x6700000, 0x300000, 0x140000, 91);
    s1st_wait_frames(10);
    x002_flag_set(0x100);
    x002_cutscene_end();
    return 0;
}

/* header slot 14: message 0x9C1 (0x9C2 after the first round) */
ORIG(0x0605E4F4) s32 hdr_14(void)
{
    u32 msg = 0x9C1;

    if (GS[0x11F] > 1)
        msg++;
    x002_cutscene_begin();
    SAY_MSG = msg;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 16: object 27 shown, the map's header bit 2 cleared, 1ST's 0x0600DEC0 (0x100000), flag 0x200 (the
 * light stops drifting) */
ORIG(0x0605E54C) s32 hdr_16(void)
{
    MEM8(sc_obj_get(27) + 92) = 0;
    *MAP_HEADER &= 0xFB;
    s1st_DEC0(0x100000);
    x002_flag_set(0x200);
    return 0;
}

/* an object's callback: its angle (+8) turns toward +104 by 0x1000 at most a frame */
ORIG(0x0605E59C) s32 face_step(u8 *o)
{
    s16 d = MEM16(o + 104) - MEM16(o + 8);

    if (d) {
        if (d > 0x1000)
            d = 0x1000;
        if (d < -0x1000)
            d = -0x1000;
        MEM16(o + 8) += d;
    }
    return 0;
}

/* a unit's object turns to its record's facing (+0x80) */
ORIG(0x0605E5CC) void face_set(s32 unit)
{
    u8 *o = x007_unit_obj(unit);
    u8 *rec = (u8 *)x002_get_unit_record(unit);

    if (o) {
        MEM16(o + 104) = MEM16(rec + 0x80);
        x005_obj_set_script(o, FACE_SCRIPT);
    }
}

/* act: command 1 (attack) on any living unit (the force's, then monsters 0x88-0xBB of the field), kind k, range r */
#define ACT_ANY_TARGET(k, r) do { \
        n = x002_force_list(3, list); \
        act[3] = 0; \
        for (i = 0; i < n; i++) \
            if (MEMS16(x002_get_unit_record(list[i]) + 0x82) > 0) \
                act[4 + act[3]++] = list[i]; \
        for (i = 8; i <= 59; i++) { \
            rec = (u8 *)x002_get_unit_record(i + 0x80); \
            if (rec[0x98] <= 127 && MEMS16(rec + 0x82) > 0) \
                act[4 + act[3]++] = i + 0x80; \
        } \
        act[0] = 1; \
        act[1] = (k); \
        act[2] = (r); \
    } while (0)

/* header slot 19 (AI hook) for the marchers: from round 20 they attack (orders 1); else they walk on (plan_move;
 * otherwise wait); where they stop, the terrain decides: 2 picks a reinforcement (0x92-0x9B, or 0x88-0x91 in the
 * far corner) that is off the field or down and whose home is free (flag byte 0x2E0, for hook 22), 4-7 and 9 a blast
 * on everyone around (kinds 4, 1, 2, 3, 18) */
ORIG(0x06061198) s32 hook_ai(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 list[74], x, y, n, i, base;
    u8 *rec;

    x002_flag_clear(0x2E0);
    x002_flag_clear(0x2F0);
    if (unit > 0x83 || unit < 0x80)
        return 0;
    if (GS[0x11F] > 19) {
        x012_unit_set_ai_mode(unit, 1);
        if ((s16)x012_ai_approach_attack(unit, cost, attr, act, ctx, 2) == 1)
            return 1;
    }
    if (plan_move(unit, cost, attr, act, ctx, 1) != 1) {
        act[0] = 99;
        act[2] = 0;
        act[1] = 0;
        return 1;
    }
    switch ((s16)x012_map_terrain(attr, ctx[0], ctx[1])) {
    case 2:
        base = 0x92;
        if (ctx[0] > 10 && ctx[1] > 49)
            base = 0x88;
        n = 0;
        for (i = 0; i <= 9; i++) {
            rec = (u8 *)x002_get_unit_record(base + i);
            if (rec[0x98] > 127 || MEMS16(rec + 0x82) <= 0) {
                sc_unit_home(base + i, &x, &y);
                if ((s16)x012_tile_is_free(x, y))
                    list[n++] = base + i;
            }
        }
        if (n > 0)
            x002_flagbyte_set(0x2E0, (u8)list[s1st_rand_n(n)]);
        else
            x002_flagbyte_set(0x2E0, 0);
        break;
    case 4:
        ACT_ANY_TARGET(4, 3);
        return 1;
    case 5:
        ACT_ANY_TARGET(1, 3);
        return 1;
    case 6:
        ACT_ANY_TARGET(2, 3);
        return 1;
    case 7:
        ACT_ANY_TARGET(3, 2);
        return 1;
    case 9:
        ACT_ANY_TARGET(18, 2);
        return 1;
    }
    act[0] = 99;
    act[2] = 0;
    act[1] = 0;
    return 1;
}

/* header slot 22 (arrival): reinforcement 0x88-0x9B arrives when it is the one hook_ai picked */
ORIG(0x06061700) s32 hook_arrival(s16 unit)
{
    if ((u16)(unit - 0x88) <= 9)
        return unit == (s16)x002_flagbyte_get(0x2E0);
    if ((u16)(unit - 0x92) <= 9)
        return unit == (s16)x002_flagbyte_get(0x2E0);
    return 0;
}

/* header slot 27 (after deployment): the marchers' +5 cleared (the original takes the facing's low byte and then
 * shifts it right by 8), +6 cleared, +0x19 = 0x21. 1 */
ORIG(0x0606178C) s32 hook_deployed(void)
{
    s16 k;
    u8 *rec;

    for (k = 0; k <= 3; k++) {
        rec = (u8 *)x002_get_unit_record(k + 0x80);
        rec[5] = (u8)MEM16(rec + 0x80) >> 8;
        rec[6] = 0;
        rec[0x19] = 33;
        x002_unit_recalc(k + 0x80);
    }
    return 1;
}

/* header slot 35 (around a move range): the marchers' cells blocked (phase 1) or freed again; the original leaves
 * whatever its last call had in r0, which X012 ignores */
ORIG(0x06061800) void hook_move_range(s32 unit, u16 *attr, s16 phase)
{
    s16 k;
    u8 *rec;

    if (phase == 1)
        for (k = 0; k <= 3; k++) {
            rec = (u8 *)x002_get_unit_record(k + 0x80);
            ((s32 (*)(u16 *, s32, s32))sc_attr_block)(attr, rec[0x7C], rec[0x7E]);
        }
    else
        for (k = 0; k <= 3; k++) {
            rec = (u8 *)x002_get_unit_record(k + 0x80);
            ((s32 (*)(u16 *, s32, s32))sc_attr_unblock)(attr, rec[0x7C], rec[0x7E]);
        }
}

/* the cell a unit reaches walking straight ahead (its facing +0x80: 0 up, 0x4000 right, 0x8000 down, 0xC000 left)
 * while the next cell's cost is within its movement (+0x88 x 64), into out {x, y, -1, -1}; 1 when an impassable
 * cell (0xFFFF) stopped it */
ORIG(0x060618B4) s32 walk_ahead(s16 unit, s16 *out, u16 *cost)
{
    u8 *rec = (u8 *)x002_get_unit_record(unit);
    s16 x = rec[0x7C], y = rec[0x7E], nx = x, ny = y;
    u16 dir = MEM16(rec + 0x80);
    s32 mv = rec[0x88], stop = 0;

    for (;;) {
        if (dir == 0x4000) {
            nx = x + 1;
            ny = y;
        } else if (dir == 0) {
            nx = x;
            ny = y + 1;
        } else if (dir == 0x8000) {
            nx = x;
            ny = y - 1;
        } else if (dir == 0xC000) {
            nx = x - 1;
            ny = y;
        }
        if (cost_at(nx, ny, cost) == 0xFFFF) {
            stop = 1;
            break;
        }
        if (cost_at(nx, ny, cost) > mv << 6)
            break;
        x = nx;
        y = ny;
        DEBUG_HEX(x, 11, 0);
        DEBUG_HEX(y, 12, 10);
    }
    out[0] = x;
    out[1] = y;
    out[2] = -1;
    out[3] = -1;
    return stop;
}

/* the cells of the force's living units and of the other marchers (group 3, placed) blocked, or freed again */
#define BLOCK_OTHERS(fn) do { \
        n = x002_force_list(3, list); \
        for (k = 0; k < n; k++) { \
            rec = (u8 *)x002_get_unit_record(list[k]); \
            if (MEMS16(rec + 0x82) > 0) \
                fn(attr, rec[0x7C], rec[0x7E]); \
        } \
        for (k = 0; k <= 59; k++) { \
            if (k + 0x80 == unit) \
                continue; \
            rec = (u8 *)x002_get_unit_record(k + 0x80); \
            if (rec[0x98] == 3 && rec[0x99] == 1 && MEMS16(rec + 0x82) > 0) \
                fn(attr, rec[0x7C], rec[0x7E]); \
        } \
    } while (0)

/* a marcher's move: 2 when it already stopped (+6); else its cost map with the others blocked, the cell straight
 * ahead into ctx; next to unit 31 there it stops (+6 = 1), else, when blocked, it turns a quarter (+5, the facing's
 * high byte), else its facing's high byte is kept in +5. 1 */
ORIG(0x06061A14) s32 plan_move(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx, s32 mode)
{
    s16 list[74], n, k, d;
    u8 *rec, *r2;
    u16 dir;
    s32 x31;

    if (((u8 *)x002_get_unit_record(unit))[6] == 1)
        return 2;
    BLOCK_OTHERS(sc_attr_block);
    rec = (u8 *)x002_get_unit_record(unit);
    x012_move_range_from(unit, rec[0x7C], rec[0x7E], cost, attr, 0x4000, 1);
    BLOCK_OTHERS(sc_attr_unblock);
    if ((s16)walk_ahead(unit, ctx, cost) == 1) {
        x31 = ((u8 *)x002_get_unit_record(31))[0x7C];
        rec = (u8 *)x002_get_unit_record(31);
        d = x31 - ctx[0] >= 0 ? x31 - ctx[0] : ctx[0] - x31;
        d += rec[0x7E] - ctx[1] >= 0 ? rec[0x7E] - ctx[1] : ctx[1] - rec[0x7E];
        if (d == 1)
            ((u8 *)x002_get_unit_record(unit))[6] = 1;
        else {
            dir = MEMS16(x002_get_unit_record(unit) + 0x80) + 0x4000;
            DEBUG_STR(STR_ROUTE, 10, 0);
            DEBUG_HEX(dir, 11, 0);
            if (x002_flag_test(0x11E)) {
                s32 cell = s1st_text_cell_addr(10, 12);
                s1st_print_hex(MEMS16(x002_get_unit_record(unit) + 0x80), cell);
                s1st_wait_frames(10);
            }
            ((u8 *)x002_get_unit_record(unit))[5] = dir >> 8;
        }
    } else {
        r2 = (u8 *)x002_get_unit_record(unit);
        r2[5] = MEMS16(x002_get_unit_record(unit) + 0x80) / 256;
    }
    return 1;
}

/* X1BTL303.BIN: the scene's own code (battle in the ruins, front 3 outside and front 4 inside). Twelve gates (event
 * flags 0x280 + k open, 0x290 + k used, 0x2E0 + k marked) each have a 2 x 8 rectangle of cells (sc_303_gates) and
 * a scenery record that lights up; four flags 0x24A-0x24D hold a gate number. The boss 0x8A sends units through a
 * gate: X012's AI override picks the gate whose rectangle holds most of the force (the leader 31 first on a tie),
 * the gate opens in a cutscene (actors 61-63 burst out of it with the camera shaking). Monsters 0x8B-0x8E guard,
 * 0x86 waits; flags 0xC0A/0xC0B/0xC03 and 0x300-0x303 track the story's progress through the ruins. */
#include "scene.h"

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x100 the leader, +0x101 the front */
#define SAY_MSG             MEM32(0x06023B04)           /* the message base x022_say counts on from */
#define FADE_COLOUR         MEM32(0x06023AF0)
#define FADE_FRAMES         MEM32(0x06023AF4)
#define CAM_PARAMS          ((s16 *)x005_camera_params)
#define SGL_BUSY            0x060FFC13

#define x007_unit_obj       CALLF(0x0605450C, u8 *, (s32))         /* X007 export 1: a unit's object */
#define x007_unit_vanish    CALLF(0x060545C0, void, (s32, s32))    /* X007 export 16: a unit taken off the map */
#define x005_camera_shake   CALLF(0x0603CAB0, void, (s32, s32))    /* X005 export 36 (amplitude, frames) */
#define x006_e19            CALLF(0x06043DCC, s32, (void))         /* X006 export 19: a colour (the backdrop's) */
#define x011_e14            CALLF(0x060680F0, void, (s32))         /* X011 export 20 / 19: the HUD off and on */
#define x011_e13            CALLF(0x060680E4, void, (s32, s32))
/* X012 in battle */
#define x012_move_to_group  CALLF(0x0607012C, s32, (s32, s32, s32))    /* export 25: 1 when the unit was moved */
#define x012_set_ai_mode    CALLF(0x060701BC, s32, (s32, s32))     /* export 37 */
#define x012_move_range     CALLF(0x06070270, s32, (s32, u16 *, u16 *))    /* export 52 */
#define x012_path_to        CALLF(0x06070150, s32, (s32, s32, s32, s16 *, u16 *, u16 *))  /* export 28 */
#define x012_cell_clear     CALLF(0x06070018, void, (u8 *, s32, s32))      /* export 2 */

#define GATE_TILES          ((s16 *)0x06062674)    /* per gate: the tile its door is copied from (x, y) */
#define GATE_VIEW           ((s16 *)0x06062614)    /* per gate: {scenery record, camera x, y, z} */
#define GATE_RECTS          ((s16 *)0x06064D10)    /* per gate: the rectangle in front (x, y) */
#define GATE_OUTER          ((s16 *)0x06064D40)    /* per gate: the rectangle beyond it (x, y; -1 none) */
#define LIGHTS              ((s32 *)0x06065DF0)    /* the 16 scene objects of the light ring (46-61) */
#define LIGHT_HOME          ((s32 *)0x06065DD0)    /* object 46's place */
#define LIGHT_NEXT          MEM32(0x060626CC)
#define LIGHT_PREV          MEM32(0x060626D0)
#define LIGHT_TICK          MEM32(0x060626D4)
#define COLOURS_TO          MEM32(0x06065DC0)      /* lib sc_colours_to: the VDP1 slot of the colours */
#define COLOURS             ((s16 *)0x06065DE0)    /* lib sc_colours */
#define PROPS_COUNT         MEMS16(0x06065E80)     /* lib sc_props_count, sc_props_recs */
#define PROPS_RECS          MEM32(0x06065E84)

s32 btl303_gate_flags(s32 get, s32 v);
s32 btl303_gate_units(s32 unit, s32 gate, s16 *out, u8 *map, s32 occ);
void btl303_gate_open(void);
void btl303_props_attr(s32 on, s32 rec, s32 field, s32 v);
void btl303_lights_init(void);
void btl303_lights_task(void);
void btl303_colours_init(void);
void btl303_colours_task(void);

/* header slot 4: flags 0x293, 0x295, 0x29A (three gates used from the start); 0 */
ORIG(0x0605E21C) s32 btl303_start(void)
{
    x002_flag_set(0x293);
    x002_flag_set(0x295);
    x002_flag_set(0x29A);
    return 0;
}

/* header slot 6 (a unit's turn begins): on front 3 once the gate is open (0xC0A, 0x300; not 0xC0B) the camera
 * pans to it and message 0xA06 is said (flag 0xC0B); elsewhere, the first time (0x303), monster 0x8F is shown and
 * 60 says 0x9FB. For the boss 0x8A flag 0x158; 0 */
ORIG(0x0605E24C) s32 btl303_turn_begin(s32 unit)
{
    s32 who, flag;

    if (GS[0x101] == 3) {
        if (!x002_flag_test(0xC0A) || x002_flag_test(flag = 0xC0B) || !x002_flag_test(0x300))
            goto done;
        x002_cutscene_begin();
        CAM_PARAMS[10] = 0x3000;
        x022_camera_set_speed(0xC0000, 0x60000);
        CAM_PARAMS[1] = 0x3000;
        x022_camera_move(0x3B00000, -1, 0x3F00000, 1);
        x022_camera_wait();
        SAY_MSG = 0xA06;
        who = -1;
    } else {
        if (x002_flag_test(flag = 0x303) || x002_flag_test(0xC0B))
            goto done;
        x002_cutscene_begin();
        s1st_fade_in(FADE_COLOUR, FADE_FRAMES);
        s1st_fade_wait();
        x022_wait(30);
        CAM_PARAMS[1] = 0x6000;
        x022_camera_follow(0x8F, 1);
        x022_camera_wait();
        x022_wait(30);
        SAY_MSG = 0x9FB;
        who = 60;
    }
    x022_say(who, 0x80);
    x002_flag_set(flag);
    x002_cutscene_end();
done:
    if (unit == 0x8A)
        x002_flag_set(0x158);
    return 0;
}

/* header slot 8 (a unit's turn ends): a unit on a ruins entrance goes through it (X012 25 to the entrance's group;
 * moved: flags 0x27E/0x22D the first time, 0xC0A once 0x302 is set; else it falls, sound 0x246, HP and presence 0);
 * on front 4 once the gate is open and the containers are empty the force leaves the ruins (flag 0x300); the ruins
 * cleared; for the boss (flag 0x158 off) the gate opening */
ORIG(0x0605E3C0) s32 btl303_turn_end(s32 unit)
{
    s32 ent = sc_unit_entrance(unit), group;
    u8 *rec;

    if (ent) {
        group = 4;
        if (GS[0x101] == 4)
            group = GS[0x102];
        if ((s16)x012_move_to_group((s16)unit, (u8)group, (s16)ent) == 1) {
            x007_unit_vanish(unit, 0);
            if (!x002_flag_test(0x22D)) {
                x002_flag_set(0x27E);
                x002_flag_set(0x22D);
            }
            if (!x002_flag_test(0xC0A) && !x002_flag_test(0xC0B) && x002_flag_test(0x302))
                x002_flag_set(0xC0A);
        } else {
            x007_unit_vanish(unit, 0);
            s1st_sound_cmd(0x246);
            rec = (u8 *)x002_get_unit_record(unit);
            MEM16(rec + 0x82) = 0;
            rec[0x99] = 0;
        }
    }
    if (GS[0x101] == 4 && x002_flag_test(0xC0A) && !x002_flag_test(0xC0B) && !sc_ruins_containers()) {
        sc_ruins_leave();
        x002_flag_set(0x300);
    }
    sc_ruins_clear();
    if (unit == 0x8A) {
        x002_flag_clear(0x158);
        btl303_gate_open();
    }
    return 0;
}

/* header slot 10: flag 0xC0B once 0xC0A is set; 0 */
ORIG(0x0605E51C) s32 btl303_slot10(void)
{
    s32 f = 0xC0A;

    if (x002_flag_test(f))
        x002_flag_set(f + 1);
    return 0;
}

/* header slot 11: the same */
ORIG(0x0605E544) s32 btl303_slot11(void)
{
    s32 f = 0xC0A;

    if (x002_flag_test(f))
        x002_flag_set(f + 1);
    return 0;
}

/* header slot 14: message 0x9FA said with face 0xD9; 0 */
ORIG(0x0605E574) s32 btl303_say_9fa(void)
{
    x002_cutscene_begin();
    SAY_MSG = 0x9FA;
    x022_say_face(-1, 0x80, 0xD9);
    x002_cutscene_end();
    return 0;
}

/* header slot 15: the leader on a ruins entrance hears message 0x9FC (face 0xD9), the HUD off meanwhile; the
 * entrance (0 none) */
ORIG(0x0605E5B0) s32 btl303_leader_entrance(s32 unit)
{
    s32 ent = sc_unit_entrance(unit);

    if (unit != GS[0x100] || !ent)
        return 0;
    x011_e14(0);
    x002_cutscene_begin();
    SAY_MSG = 0x9FC;
    x022_say_face(-1, 0x80, 0xD9);
    x002_cutscene_end();
    x011_e13(unit, 0);
    return ent;
}

/* header slot 16 (the map set up): on front 3 the light ring and its task, the boss's object hidden below, flag
 * 0x302 if the force carries item 0xE9, scenery 0x4C or 0x42 hidden, the doors of marked gates copied open, 0x40
 * and 0x41 hidden, the gates closed, the colours and the gate lights set, their tasks; flag 0x301 set (front 3) or
 * cleared; 0 */
ORIG(0x0605E634) s32 btl303_map_setup(void)
{
    u8 *o = x007_unit_obj(0x8A);
    s32 k;
    s16 *t;

    if (GS[0x101] != 3) {
        x002_flag_clear(0x301);
        return 0;
    }
    btl303_lights_init();
    s1st_task_add(btl303_lights_task, 0x100);
    if (o) {
        o[93] = 0;
        MEM32(o + 16) = 0xFE700000;
        MEM32(o + 64) = 0x80000000;
    }
    if (sc_force_has_item(0xE9))
        x002_flag_set(0x302);
    if (x002_flag_test(0x302)) {
        MEM8(sc_obj_get(0x42) + 92) = 0;
    } else {
        MEM8(0x060B87DE) = 0;
        MEM8(sc_obj_get(0x4C) + 92) = 0;
    }
    for (k = 0, t = GATE_TILES; k <= 11; k++, t += 2)
        if (x002_flag_test(k + 0x2E0) == 1) {
            sc_map_tiles_copy(52, 60, t[0], t[1], 2, 2);
            sc_map_copy_terrain(52, 60, t[0], t[1], 2, 2);
        }
    MEM8(sc_obj_get(0x41) + 92) = 0;
    MEM8(sc_obj_get(0x40) + 92) = 0;
    for (k = 0; k <= 11; k++)
        x002_flag_clear(k + 0x280);
    btl303_colours_init();
    sc_scenery_attr(1, 0x41, 2, 8);
    btl303_props_attr(0, 0x41, 2, 8);
    btl303_props_attr(1, 0x41, 4, 4);
    btl303_props_attr(1, 0x41, 6, (u16)((s32)COLOURS_TO / 8));
    sc_scenery_attr(1, 0x40, 2, 8);
    btl303_props_attr(0, 0x40, 2, 8);
    btl303_props_attr(1, 0x40, 4, 4);
    btl303_props_attr(1, 0x40, 6, (u16)((s32)COLOURS_TO / 8));
    s1st_task_add(btl303_colours_task, 0x100);
    s1st_task_add(sc_colours_put, 0);
    x002_flag_set(0x301);
    return 0;
}

/* a VDP1 slot (8 x 8, mode 2, from 0x060B0000) for the four colours, all set to X006's colour */
ORIG(0x0605E874) void btl303_colours_init(void)
{
    s16 c;

    COLOURS_TO = s1st_vdp1_slot_alloc(s1st_vdp1_slot_find_free(), 8, 8, 2, 0x060B0000, 0);
    c = x006_e19();
    COLOURS[0] = c;
    COLOURS[1] = c;
    COLOURS[2] = c;
    COLOURS[3] = c;
}

/* a task: the four colours follow X006's colour */
ORIG(0x0605E8D4) void btl303_colours_task(void)
{
    s16 c = x006_e19();

    COLOURS[0] = c;
    COLOURS[1] = c;
    COLOURS[2] = c;
    COLOURS[3] = c;
}

/* the polygons of colour 54 of a lit scenery record's eight models: field 1 / 2 / 4 / 7 (byte 0, byte 1, word 4,
 * word 10) with bits v set (on) or cleared, 3 the colour itself (v, or 54 + v when off), 5 / 6 words 6 / 8 = v */
ORIG(0x0605E930) void btl303_props_attr(s32 on, s32 rec, s32 field, s32 v)
{
    u16 mask = ~(u16)v;
    u32 *m;
    u8 *p, *obj;
    s32 k, i, n;

    on = (s16)on & 0x7FFF;
    rec = (s16)rec;
    field = (s16)field;
    v = (u16)v;
    if (rec > PROPS_COUNT)
        return;
    m = (u32 *)(PROPS_RECS + (s16)rec * 60);
    for (k = 0; k <= 7; k++, m++) {
        obj = (u8 *)(*m & 0x7FFFFFFF);
        n = (s16)MEM32(obj + 12);
        p = (u8 *)MEM32(obj + 16);
        for (i = 0; i < n; i++, p += 12) {
            if (MEM16(p + 2) != 54)
                continue;
            if (field == 1)
                p[0] = on ? p[0] | v : p[0] & mask;
            else if (field == 2)
                p[1] = on ? p[1] | v : p[1] & mask;
            else if (field == 3)
                MEM16(p + 2) = on ? v : MEM16(p + 2) + v;
            else if (field == 4)
                MEM16(p + 4) = on ? MEM16(p + 4) | v : MEM16(p + 4) & mask;
            else if (field == 5)
                MEM16(p + 6) = v;
            else if (field == 6)
                MEM16(p + 8) = v;
            else if (field == 7)
                MEM16(p + 10) = on ? MEM16(p + 10) | v : MEM16(p + 10) & mask;
        }
    }
}

/* the boss opens the gate of the 0x24A-0x24D flags (unless used, 0x290 + k): marked used and open, its door copied
 * open, its light lit; in a cutscene the camera goes to it and actors 61-63 burst out three times each (the gate's
 * scenery flashing, the camera shaking), then are put away; the light and door back */
ORIG(0x0605EA68) void btl303_gate_open(void)
{
    s16 actors[3];
    s32 gate, rec, cx, cy, cz, round, k, x0;
    u8 *o;

    actors[0] = 61;
    actors[1] = 62;
    actors[2] = 63;
    gate = (s16)btl303_gate_flags(1, 0);
    if (x002_flag_test(gate + 0x290))
        return;
    x002_flag_set(gate + 0x290);
    x002_flag_set(gate + 0x280);
    sc_map_tiles_copy(52, 60, GATE_TILES[gate * 2], GATE_TILES[gate * 2 + 1], 2, 2);
    sc_map_copy_terrain(52, 60, GATE_TILES[gate * 2], GATE_TILES[gate * 2 + 1], 2, 2);
    rec = GATE_VIEW[gate * 4];
    btl303_props_attr(0, rec, 4, 4);
    btl303_props_attr(1, rec, 2, 8);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    cx = GATE_VIEW[gate * 4 + 1];
    cy = GATE_VIEW[gate * 4 + 2];
    cz = GATE_VIEW[gate * 4 + 3];
    x022_camera_set_speed(0x200000, 0x100000);
    MEM8(x022_camera_obj() + 93) = 0;
    x022_camera_move(cx << 16, cy << 16, cz << 16, 1);
    x022_camera_wait();
    x022_wait(15);
    x0 = (cx - 24) << 16;
    for (round = 0; round <= 1; round++)
        for (k = 0; k <= 2; k++) {
            o = (u8 *)x022_actor_get(actors[k]);
            o[93] = 0;
            MEM32(o + 12) = (s1st_rand16() + s1st_rand16()) * 24 + x0;
            MEM32(o + 16) = (cy << 16) + (s1st_rand16() + s1st_rand16()) * 24;
            MEM32(o + 20) = ((cz - 24) << 16) + (s1st_rand16() + s1st_rand16()) * 24;
            x022_actor_vanish_fx(actors[k]);
            x022_wait(10);
            if (k == 1 && round == 0)
                sc_scenery_attr(1, rec, 4, 0x100);
            if (k == 2 && round == 0)
                x005_camera_shake(0x30000, 8);
        }
    x005_camera_shake(0, 8);
    x002_flag_clear(gate + 0x280);
    x022_actor_set_pos(61, 0x10000000, 0x10000000);
    x022_actor_set_pos(62, 0x10000000, 0x10000000);
    x022_actor_set_pos(63, 0x10000000, 0x10000000);
    x022_wait(30);
    x022_camera_reset_speed();
    x002_cutscene_end();
    btl303_props_attr(0, rec, 2, 8);
    btl303_props_attr(1, rec, 4, 4);
    sc_scenery_attr(0, rec, 4, 0x100);
}

/* the light ring: scene objects 46-61 listed and hidden, object 46's place kept */
ORIG(0x0605ED20) void btl303_lights_init(void)
{
    s32 k;

    for (k = 0; k <= 15; k++)
        LIGHTS[k] = 46 + k;
    LIGHT_HOME[0] = MEM32(sc_obj_get(46) + 12);
    LIGHT_HOME[1] = MEM32(sc_obj_get(LIGHTS[0]) + 16);
    LIGHT_HOME[2] = MEM32(sc_obj_get(LIGHTS[0]) + 20);
    for (k = 0; k <= 15; k++)
        MEM8(sc_obj_get(LIGHTS[k]) + 92) = 0;
}

/* a task: every third frame the next light of the ring shown at the home place (0x12C higher, z 0x708, scale 3),
 * the one before hidden; hidden too while the camera's yaw faces away */
ORIG(0x0605EDB0) void btl303_lights_task(void)
{
    volatile s32 *next = &LIGHT_NEXT;
    s32 *home = LIGHT_HOME, *l = LIGHTS, n;
    s32 far = 0x80000000, big = 0x30000;

    __asm__("" : "+r"(l));                     /* the list's address kept in a register across the calls */
    if (!LIGHT_TICK) {
        MEM32(sc_obj_get(l[*next]) + 12) = home[0];
        MEM32(sc_obj_get(l[*next]) + 16) = home[1] + 0xFED40000;
        MEM32(sc_obj_get(l[*next]) + 20) = 0x7080000;
        MEM32(sc_obj_get(l[*next]) + 60) = far;
        MEM32(sc_obj_get(l[*next]) + 64) = far;
        MEM32(sc_obj_get(l[*next]) + 68) = far;
        MEM32(sc_obj_get(l[*next]) + 28) = big;
        MEM32(sc_obj_get(l[*next]) + 32) = big;
        MEM32(sc_obj_get(l[*next]) + 36) = big;
        MEM8(sc_obj_get(l[LIGHT_PREV]) + 92) = 0;
        MEM8(sc_obj_get(l[*next]) + 92) = 3;
        if ((u16)(CAM_PARAMS[1] + 0x4000) > 0x8000)
            MEM8(sc_obj_get(l[*next]) + 92) = 0;
        LIGHT_PREV = n = *next;
        *next = ++n;
        if (n > 15)
            *next = 0;
    }
    n = LIGHT_TICK + 1;
    LIGHT_TICK = n;
    if (n > 2)
        LIGHT_TICK = 0;
}

/* header slot 19, X012's per-unit AI override (unit, cost, attr, act, ctx); 1 handled. The boss 0x8A picks a gate
 * (see the file's comment; gate 5 while front 4's flag 0xC03 holds at stage 2 or less) and acts on the units in front
 * of it; 0x86 (flag 0xC03, stage 1) uses its special on 0x8D; 0x8B (flag 0xC03) switches its AI once its guards are
 * down and, at stage 1 or 2, acts with the living guards and walks to (25, 30) or (24, 33) */
ORIG(0x060614C4) s32 btl303_ai_override(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 count[12], gate[12], units[12][12];
    s32 k, j, n, sum, first, same, pick;
    u8 *rec;

    unit = (s16)unit;
    if (unit == 0x8A) {
        if (GS[0x11F] <= 2 && x002_flag_test(0xC03)) {
            pick = 5;
            goto chosen;
        }
        for (k = 0; k <= 11; k = (s16)(k + 1)) {
            gate[k] = k;
            count[k] = btl303_gate_units(unit, k, units[k], 0, 2);
        }
        for (k = 0, sum = 0; k <= 11; k = (s16)(k + 1))
            sum = (s16)(sum + count[k]);
        if (sum <= 0) {
            pick = (s16)s1st_rand_n(12);
            goto chosen;
        }
        sc_sort3(12, gate, 0, count, 0);
        for (k = 0, first = -1, same = 0; k <= 11; k = (s16)(k + 1))
            if (first == -1) {
                first = count[k];
                same = (s16)(same + 1);
            } else if (count[k] == first) {
                same = (s16)(same + 1);
            }
        if (same > 1) {
            pick = -1;
            for (k = 0; k <= 11; k = (s16)(k + 1)) {
                if (count[k] != first)
                    continue;
                for (j = 0; j < count[k]; j = (s16)(j + 1))
                    if (units[j][gate[k]] == 31) {     /* (row j, column gate: as the original indexes) */
                        pick = gate[k];
                        break;
                    }
                if (pick != -1)
                    break;
            }
            if (pick != -1)
                goto chosen;
        }
        pick = gate[0];
    chosen:
        act[0] = 1;
        act[1] = 61;
        act[2] = 1;
        btl303_gate_flags(0, pick);
        x002_flag_set(pick + 0x2E0);
        n = (s16)btl303_gate_units(unit, pick, act + 4, 0, 3);
        act[3] = n;
        act[4 + n] = -1;
        ctx[0] = -1;
        ctx[1] = -1;
        return 1;
    }
    if (!x002_flag_test(0xC03))
        return 0;
    if (unit == 0x86) {
        if (GS[0x11F] != 1)
            return 0;
        act[0] = 0;
        act[2] = 0;
        act[1] = 0;
        act[4] = 0x8D;
        act[3] = 1;
        ctx[0] = -1;
        ctx[1] = -1;
        rec = (u8 *)x002_get_unit_record(unit);
        MEM32(rec + 116) &= 0xFFFFF0FF;
        return 1;
    }
    if (unit != 0x8B)
        return 0;
    if (MEMS16(x002_get_unit_record(0x8C) + 0x82) <= 0 && MEMS16(x002_get_unit_record(0x8D) + 0x82) <= 0
        && MEMS16(x002_get_unit_record(0x8E) + 0x82) <= 0)
        x012_set_ai_mode(unit, 1);
    if (GS[0x11F] == 1) {
        act[0] = 1;
        act[2] = 1;
        act[1] = 3;
        act[4] = 0x8E;
        act[5] = 0x8C;
        act[6] = 0x8D;
        act[3] = 3;
        x012_move_range(unit, cost, attr);
        x012_path_to(unit, 25, 30, ctx, cost, attr);
        return 1;
    }
    if (GS[0x11F] != 2)
        return 0;
    act[0] = 1;
    act[2] = 1;
    act[1] = 3;
    n = 0;
    if (MEMS16(x002_get_unit_record(0x8C) + 0x82) > 0)
        act[4] = 0x8C, n = 1;
    if (MEMS16(x002_get_unit_record(0x8D) + 0x82) > 0)
        act[4 + n] = 0x8D, n = (s16)(n + 1);
    if (MEMS16(x002_get_unit_record(0x8E) + 0x82) > 0)
        act[4 + n] = 0x8E, n = (s16)(n + 1);
    act[3] = n;
    x012_move_range(unit, cost, attr);
    x012_path_to(unit, 24, 33, ctx, cost, attr);
    return 1;
}

/* header slot 27 (after deployment): the boss's class byte 0x21, monsters dropping item 0xE9 set flag 0xC0B; with
 * flag 0xC03 the guards 0x8C-0x8E 0x21 and 0x8B 0x11, 0x86's special enabled; else 0x8B-0x8E off the field; 1 */
ORIG(0x06061920) s32 btl303_deployed(void)
{
    s32 u;
    u8 *rec;

    MEM8(x002_get_unit_record(0x8A) + 25) = 0x21;
    x002_unit_recalc(0x8A);
    sc_monsters_drop(0xE9, 0xC0B);
    if (!x002_flag_test(0xC03)) {
        for (u = 0x8B; u <= 0x8E; u = (s16)(u + 1)) {
            rec = (u8 *)x002_get_unit_record(u);
            rec[0x98] = 0;
            rec[0x99] = 0;
        }
        return 1;
    }
    for (u = 0x8C; u <= 0x8E; u = (s16)(u + 1)) {
        MEM8(x002_get_unit_record(u) + 25) = 0x21;
        x002_unit_recalc(u);
    }
    MEM8(x002_get_unit_record(0x8B) + 25) = 0x11;
    x002_unit_recalc(0x8B);
    MEM32(x002_get_unit_record(0x86) + 116) |= 0xF00;
    return 1;
}

/* header slot 29 (unit, x, y, h, kind, near, list, range, type, attr): for kind 5 the units at the flagged gate
 * (btl303_gate_units into list and range); else -1 */
ORIG(0x060619FC) s32 btl303_slot29(s32 unit, s32 x, s32 y, s32 h, s32 kind, s32 near, s16 *list, u8 *range)
{
    s32 g;

    unit = (s16)unit;
    if ((s16)kind != 5)
        return -1;
    g = (s16)btl303_gate_flags(1, 0);
    return (s16)btl303_gate_units(unit, g, list, range, 3);
}

/* header slot 30, a spell's area (unit, kind, out, ...): for kind 5 the boss's units at the flagged gate; else -1 */
ORIG(0x06061A38) s32 btl303_slot30(s32 unit, s32 kind, s16 *out)
{
    if ((s16)kind != 5)
        return -1;
    return (s16)btl303_gate_units(0x8A, (s16)btl303_gate_flags(1, 0), out, 0, 3);
}

/* the units in front of a gate (its 2 x 8 rectangle, marked in map), less those also beyond it (that 2 x 2
 * rectangle cleared in map) unless the gate is used or has no outer rectangle, and less those standing on the four door cells, into out (-1 ends); their count.
 * The door cells are cleared in map */
ORIG(0x06061A84) s32 btl303_gate_units(s32 unit, s32 g, s16 *out, u8 *map, s32 occ)
{
    s16 other[74], found[74];
    s32 n, m, k, j, count = 0, in, x, y;
    u8 *rec;

    unit = (s16)unit;
    g = (s16)g;
    occ = (s16)occ;
    n = (s16)sc_units_in_rect(unit, GATE_RECTS[g * 2], GATE_RECTS[g * 2 + 1], 2, 8, found, map, occ, 1, 1);
    if (GATE_OUTER[g * 2] == -1 || x002_flag_test(g + 0x290)) {
        count = 0;
        for (k = 0; k < n; k = (s16)(k + 1)) {
            x = MEM8(x002_get_unit_record(found[k]) + 0x7C);
            y = MEM8(x002_get_unit_record(found[k]) + 0x7E);
            in = 0;
            if (y == 40 || y == 24)
                in = (u16)(x - 26) <= 1;
            else if (y == 32)
                in = (u16)(x - 22) <= 1;
            else if (y == 28)
                in = (u16)(x - 24) <= 1;
            if (!in)
                out[count] = found[k], count = (s16)(count + 1);
        }
    } else {
        m = (s16)sc_units_in_rect(unit, GATE_OUTER[g * 2], GATE_OUTER[g * 2 + 1], 2, 2, other, map, occ, 0, 1);
        for (k = 0; k < n; k = (s16)(k + 1)) {
            in = 0;
            for (j = 0; j < m; j = (s16)(j + 1))
                if (other[j] == found[k]) {
                    in = 1;
                    break;
                }
            if (!in) {
                rec = (u8 *)x002_get_unit_record(found[k]);
                x = rec[0x7C];
                y = MEM8(x002_get_unit_record(found[k]) + 0x7E);
                if (y == 40 || y == 24)
                    in = (u16)(x - 26) <= 1;
                else if (y == 32)
                    in = (u16)(x - 22) <= 1;
                else if (y == 28)
                    in = (u16)(x - 24) <= 1;
            }
            if (!in)
                out[count] = found[k], count = (s16)(count + 1);
        }
    }
    if (map) {
        x012_cell_clear(map, 26, 40);
        x012_cell_clear(map, 27, 40);
        x012_cell_clear(map, 22, 32);
        x012_cell_clear(map, 23, 32);
        x012_cell_clear(map, 24, 28);
        x012_cell_clear(map, 25, 28);
        x012_cell_clear(map, 26, 24);
        x012_cell_clear(map, 27, 24);
    }
    out[count] = -1;
    return count;
}

/* the gate number in flags 0x24A-0x24D: read (get 1), else written from v (0) */
ORIG(0x06062190) s32 btl303_gate_flags(s32 get, s32 v)
{
    s32 g = 0;

    v = (s16)v;
    if ((s16)get == 1) {
        if (x002_flag_test(0x24A))
            g = 1;
        if (x002_flag_test(0x24B))
            g |= 2;
        if (x002_flag_test(0x24C))
            g |= 4;
        if (x002_flag_test(0x24D))
            g |= 8;
        return g;
    }
    (v & 1 ? x002_flag_set : x002_flag_clear)(0x24A);
    (v & 2 ? x002_flag_set : x002_flag_clear)(0x24B);
    (v & 4 ? x002_flag_set : x002_flag_clear)(0x24C);
    (v & 8 ? x002_flag_set : x002_flag_clear)(0x24D);
    return 0;
}

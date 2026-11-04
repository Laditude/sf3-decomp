/* X1BTL319.BIN: battle scene (scene row 22) with nine floor switches, a gate of tiles that opens, the ruins front
 * (front 4) and the third front's guard (flags 0xC6C, 0xC6D, 0x300; item 0xED in the force).
 *
 * Switch k (0-8, flag 0x281 + k its state): the unit whose turn it is walks onto it, steps on it, its object (ids from
 * SWITCH_OBJS) runs its script, the region map's mark moves to the switch's other cell, and the unit steps off to the
 * nearest free cell (find_free_cell). Their records SWITCHES: 12 bytes {s8 x, y of the cell when off; s8 x, y to
 * step off to; s8 x, y when on; s8 x, y to step off to; s16 camera yaw off, on}. */
#include "scene.h"

#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x100 the leader, +0x101 the front,
                                                         * +0x102 the group, +0x11F the round, +0x2A/+0x2C the turn */
#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say (the fade block's +20) */
#define CAM_YAW             MEM16(x005_camera_params + 2)
#define ATTR_MAP            0x060B6000              /* u16 per cell (64 x 64, row 63 - y) */
#define REGION_MAP          0x060B8000              /* u8 per cell: type << 4 | id */
#define RANGE_MAP           0x060B9000              /* u8 per cell */
#define TILE_GRID           MEM32(0x00292010)       /* the streamed map's tile grid */
#define TILE_GRID_COPY      0x060A0000

#define CELL(map, x, y)     MEM8((map) + (63 - (y)) * 64 + (x))
#define ATTR_LO(x, y)       MEM8(ATTR_MAP + 1 + ((63 - (y)) * 64 + (x)) * 2)   /* an attribute's low byte */
#define TO_WORLD(c)         (((c) * 32 + 16) << 16) /* a cell's centre in 16.16 */

#define WALK_ON             0x06062184              /* a walk script: +28 x, +36 z */
#define WALK_OFF            0x060621E4
#define SWITCH_SCRIPTS      ((u32 *)0x06062070)     /* per switch: the scripts for turning it on, off */
#define SWITCH_OBJS         ((s16 *)0x060620B8)     /* per switch: its object */
#define SWITCHES            ((s8 *)0x06062244)
#define GATE_SCRIPT         0x060622B0
#define GUARD_ACTORS        0x060622D4
#define GUARD_SCRIPT        0x06062020
#define FLOOR_SLOT          MEM32(0x060669D0)       /* the floor's 8 x 8 VDP1 slot */
#define MAP_HEADER          (*(u8 **)0x060669E8)
#define TILE_COUNT          MEM16(0x060669E0)
#define TILES               MEM32(0x060669E4)       /* the scenery records (60 bytes) */

#define x007_object_id_alloc CALLF(0x06054530, s32, (void))      /* X007 slot 4 */
#define x007_unit_vanish    CALLF(0x060545C0, s32, (s32, s32))   /* X007 slot 16 */
#define x011_status_open    CALLF(0x060680E4, s32, (s32, s32))   /* X011 slot 19: a unit's status window */
#define x011_status_close   CALLF(0x060680F0, s32, (s32))        /* X011 slot 20 */
#define x022_unit_sync_grid CALLF(0x06070480, void, (s32))       /* X022 96: an actor's place back to its record */
#define x006_map_request_refresh CALLF(0x06043D48, void, (s32))  /* X006 export 6 */
#define x006_map_rebuild_blocks  CALLF(0x06043DB4, void, (void)) /* export 15 */
#define x006_map_invalidate_stream CALLF(0x06043DC0, void, (void)) /* export 16 */
#define x006_map_rebuild_attrs   CALLF(0x06043E38, void, (void)) /* export 26 */

void switch_press(s16 k);
void switch_0(void);
void switch_3(void);
void regions_setup(void);
void gate_trigger(void);
void find_free_cell(s8 x, s8 y, s8 *ox, s8 *oy);
void floor_setup(void);
void gate_open(void);
void tiles_copy(s16 sx, s16 sy, s16 dx, s16 dy, s16 w, s16 h);
void gate_shade(s32 v);
void gate_unshade(void);
void guard_meets(s32 unit);
s32 guard_check(void);
void move_mark(s16 unit);
void move_terrain_flags(s16 unit);

/* header slot 6, after a unit's action: its cell remembered; on the third front, once the guard was met (0xC6C)
 * and the ruins left (0x300) but not yet told (0xC6D), the camera turns to the ruins and message 0x9AA */
ORIG(0x0605E224) s32 hdr_after_action(s16 unit)
{
    move_mark(unit);
    if (GS[0x101] == 3 && x002_flag_test(0xC6C) && !x002_flag_test(0xC6D) && x002_flag_test(0x300)) {
        x002_cutscene_begin();
        CAM_YAW = 0x8000;
        x022_camera_set_speed(0xC0000, 0x60000);
        x022_camera_move(0x5B00000, -1, 0x4100000, 1);
        x022_camera_wait();
        SAY_MSG = 0x9AA;
        x022_say(-1, 0x80);
        x002_flag_set(0xC6D);
        x002_flag_clear(0x22D);
        MEM8(0x060B882D) = 0;
        x002_cutscene_end();
    }
    return 0;
}

/* header slot 8, a unit down: monster 0xA6 standing on the fourth front opens the gate; a defeated monster may ask
 * to join; the guard; a unit at the ruins' entrance moves to the ruins front (its object vanishes; the first time
 * flags 0x22D and 0x27E, and 0xC6C when the force has item 0xED) or, with no room, is out; on the ruins front with
 * nobody left inside, the force leaves (0x300) */
ORIG(0x0605E31C) s32 hdr_unit_down(s32 unit)
{
    s32 e, group;
    u8 *rec;

    if (unit == 0xA6 && ((u8 *)x002_get_unit_record(unit))[0x98] == 4)
        gate_trigger();
    sc_join_ask(unit);
    guard_check();
    e = sc_unit_entrance(unit);
    if (e) {
        group = 4;
        if (GS[0x101] == 4)
            group = GS[0x102];
        group = x012_unit_move_to_group(unit, group, e);
        x007_unit_vanish(unit, 0);
        if (group == 1) {
            if (!x002_flag_test(0x22D)) {
                x002_flag_set(0x22D);
                x002_flag_set(0x27E);
            }
            if (!x002_flag_test(0xC6C) && !x002_flag_test(0xC6D) && sc_force_has_item(0xED))
                x002_flag_set(0xC6C);
        } else {
            rec = (u8 *)x002_get_unit_record(unit);
            MEM16(rec + 0x82) = 0;
            rec[0x99] = 0;
        }
    }
    if (GS[0x101] == 4 && x002_flag_test(0xC6C) && !x002_flag_test(0xC6D) && !sc_ruins_containers()) {
        sc_ruins_leave();
        x002_flag_set(0x300);
    }
    sc_ruins_clear();
    move_terrain_flags((s16)unit);
    return 0;
}

/* header slots 10 and 11: flag 0xC6D once 0xC6C is set */
ORIG(0x0605E490) s32 hdr_10(void)
{
    if (x002_flag_test(0xC6C) && !x002_flag_test(0xC6D))
        x002_flag_set(0xC6D);
    return 0;
}

ORIG(0x0605E4C8) s32 hdr_11(void)
{
    if (x002_flag_test(0xC6C) && !x002_flag_test(0xC6D))
        x002_flag_set(0xC6D);
    return 0;
}

/* header slot 14: message 0x987 */
ORIG(0x0605E508) s32 hdr_14(void)
{
    x002_cutscene_begin();
    SAY_MSG = 0x987;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 15: the leader at the ruins' entrance: message 0x9A6 (0x9A7 once the guard was met) with the status
 * window closed, then its window again; the entrance's answer */
ORIG(0x0605E544) s32 hdr_leader_at_entrance(s32 unit)
{
    s32 e = sc_unit_entrance(unit);

    if (unit != GS[0x100] || !e)
        return 0;
    x011_status_close(0);
    x002_cutscene_begin();
    if (x002_flag_test(0xC6C))
        SAY_MSG = 0x9A7;
    else
        SAY_MSG = 0x9A6;
    x022_say(60, 0x80);
    x002_cutscene_end();
    x011_status_open(unit, 0);
    return e;
}

/* header slot 16: the floor and gate set up, the region map's marks */
ORIG(0x0605E5E4) s32 hdr_16(void)
{
    floor_setup();
    regions_setup();
    return 0;
}

/* the region map's marks: on the ruins front four cells (two exits 0x6A, two 12/13), on the third front the guard's
 * cell (0x6A) while the force holds item 0xED and he wasn't told */
ORIG(0x0605E670) void regions_setup(void)
{
    u8 front = GS[0x101];

    if (front == 4) {
        MEM8(0x060B7F47) = 13;
        MEM8(0x060B8FA3) = 0x6A;
        MEM8(0x060B6A0D) = 12;
        MEM8(0x060B8506) = 0x6A;
    } else if (front == 3 && sc_force_has_item(0xED) && !x002_flag_test(0xC6D))
        MEM8(0x060B882D) = 0x6A;
}

/* one half of switch_press: the unit (whose turn it is) walks onto (on_x, on_y), steps on the switch (the camera at
 * yaw), the switch's object runs script, the mark moves from (on_x, on_y) to (mark_x, mark_y), the unit steps off to
 * the free cell nearest (off_x, off_y) */
#define SWITCH_TURN(on_x, on_y, mark_x, mark_y, off_x, off_y, yaw, script, k_off, k_low) do { \
        s8 cx, cy; \
        MEM32(WALK_ON + 28) = TO_WORLD(on_x); \
        MEM32(WALK_ON + 36) = TO_WORLD(63 - (on_y)); \
        s1st_sound_cmd(0x22E); \
        x022_actor_run_script(unit, WALK_ON); \
        a = (u8 *)x022_actor_get(unit); \
        a[0x62] |= 2; \
        a = (u8 *)x022_actor_get(unit); \
        a[0x5C] |= 0x40; \
        x022_actor_wait_script(unit); \
        x022_wait(20); \
        CAM_YAW = (yaw); \
        s1st_sound_cmd(0x27E); \
        x022_actor_run_script(unit, (script)); \
        sc_obj_script(SWITCH_OBJS[k], (script)); \
        x022_actor_wait_script(unit); \
        sc_obj_wait_script(SWITCH_OBJS[k]); \
        s1st_sound_cmd(0xFB); \
        x022_wait(15); \
        CELL(REGION_MAP, on_x, on_y) = 0; \
        CELL(REGION_MAP, mark_x, mark_y) = (k + 1) | 0x30; \
        ATTR_LO(mark_x, mark_y) = 0; \
        find_free_cell(off_x, off_y, &cx, &cy); \
        MEM32(WALK_OFF + 28) = TO_WORLD(cx); \
        MEM32(WALK_OFF + 36) = TO_WORLD(63 - cy); \
        if (k == (k_off)) \
            MEM32(x022_actor_get(unit) + 80) = 0; \
        if (k == (k_low)) \
            MEM32(x022_actor_get(unit) + 80) = 0xFFE00000; \
        s1st_sound_cmd(0x22E); \
        x022_actor_run_script(unit, WALK_OFF); \
        a = (u8 *)x022_actor_get(unit); \
        a[0x5C] &= 0xBF; \
        x022_actor_wait_script(unit); \
        ((u8 *)x022_actor_get(unit))[0x5D] = keep; \
        x022_wait(20); \
    } while (0)

/* switch k pressed by the unit whose turn it is (on flag 0x281 + k clear: turned on, else off), the unit's record
 * then updated from its actor */
ORIG(0x0605E6E8) void switch_press(s16 k)
{
    s32 unit = *(s16 *)(GS + 0x2C + *(s16 *)(GS + 0x2A) * 2);
    s8 *t = SWITCHES + k * 12;
    u8 *a, keep;

    x002_get_unit_record(unit);
    x002_cutscene_begin();
    x022_wait(15);
    x022_camera_follow(unit, 1);
    keep = ((u8 *)x022_actor_get(unit))[0x5D];
    if (!x002_flag_test(0x281 + k)) {
        SWITCH_TURN(t[0], t[1], t[4], t[5], t[2], t[3], MEM16(t + 8), SWITCH_SCRIPTS[2 * k], 8, 4);
        x002_flag_set(0x281 + k);
    } else {
        SWITCH_TURN(t[4], t[5], t[0], t[1], t[6], t[7], MEM16(t + 10), SWITCH_SCRIPTS[2 * k + 1], 4, 8);
        x002_flag_clear(0x281 + k);
    }
    x022_unit_sync_grid(unit);
    x002_cutscene_end();
}

/* the switches' region hooks (the region map's id k + 1) */
ORIG(0x0605EBD0) void switch_0(void) { switch_press(0); }
ORIG(0x0605EBE4) void switch_1(void) { switch_press(1); }
ORIG(0x0605EBF8) void switch_2(void) { switch_press(2); }
ORIG(0x0605EC0C) void switch_3(void) { switch_press(3); }
ORIG(0x0605EC20) void switch_4(void) { switch_press(4); }
ORIG(0x0605EC34) void switch_5(void) { switch_press(5); }
ORIG(0x0605EC48) void switch_6(void) { switch_press(6); }
ORIG(0x0605EC5C) void switch_7(void) { switch_press(7); }
ORIG(0x0605EC70) void switch_8(void) { switch_press(8); }

/* the cell nearest (x, y) that can be stood on (its attribute's low byte set), isn't a switch (region type 3) and no
 * unit of the force on the field holds, searched in growing squares (1, 3, 5, 7 wide; offsets 0, -1, +1, -2, ...);
 * (x, y) itself when there is none */
ORIG(0x0605EC84) void find_free_cell(s8 x, s8 y, s8 *ox, s8 *oy)
{
    s16 force[62];
    s32 n = x002_force_list(1, force), ring, size = 1, inner = -1, i, j, k;
    s8 cx, cy;
    u8 *rec;

    for (ring = 0; ring <= 3; ring++, inner += 2, size += 2)
        for (j = 0; j < size; j++) {
            cy = (j & 1 ? 1 : -1) * ((j + 1) / 2) + y;
            for (i = 0; i < size; i++) {
                if (j < inner && i < inner)
                    continue;
                cx = (i & 1 ? 1 : -1) * ((i + 1) / 2) + x;
                if (!ATTR_LO(cx, cy) || (CELL(REGION_MAP, cx, cy) & 0xF0) == 0x30)
                    continue;
                for (k = 0; k < n; k++) {
                    rec = (u8 *)x002_get_unit_record(force[k]);
                    if (rec[0x98] == 4 && rec[0x7C] == cx && rec[0x7E] == 63 - cy)
                        break;
                }
                if (k == n) {
                    *ox = cx;
                    *oy = cy;
                    return;
                }
            }
        }
    *ox = x;
    *oy = y;
}

/* a switch's object put at (x, z) and its region mark cleared (on), else the mark at its off cell cleared */
#define SWITCH_SETUP(flag, on_cell, off_cell, id, x, z) do { \
        if (x002_flag_test(flag)) { \
            MEM8(on_cell) = 0; \
            sc_obj_stop_at(id, x, z); \
        } else \
            MEM8(off_cell) = 0; \
    } while (0)

/* header slot 16's first part, on the ruins front: the floor's 8 x 8 slot (black), the gate open (flag 0x28A: its
 * tiles copied, its object out of sight) or shaded, the switches as their flags say (objects 0x219-0x221) */
ORIG(0x0605EEAC) void floor_setup(void)
{
    s32 k;

    if (GS[0x101] != 4)
        return;
    FLOOR_SLOT = s1st_vdp1_slot_alloc((s16)s1st_vdp1_slot_find_free(), 8, 8, 2, 0x060B0000, 0);
    for (k = 0; k <= 3; k++)
        MEM16(FLOOR_SLOT + 2 * k) = 0;
    if (x002_flag_test(0x28A)) {
        MEM8(0x060B7217) = 3;
        tiles_copy(57, 25, 6, 25, 6, 17);
        sc_obj_stop_at(0x2C8, 0x10000000, 0x10000000);
    } else
        gate_shade(FLOOR_SLOT);
    SWITCH_SETUP(0x281, 0x060B8CE3, 0x060B89A3, 0x21D, 0x4700000, 0x4D00000);
    SWITCH_SETUP(0x282, 0x060B8CE1, 0x060B89A1, 0x21E, 0x4300000, 0x4D00000);
    SWITCH_SETUP(0x283, 0x060B8CDF, 0x060B8CD1, 0x21F, 0x2300000, 0x6700000);
    SWITCH_SETUP(0x284, 0x060B899F, 0x060B8991, 0x21C, 0x2300000, 0x4D00000);
    if (x002_flag_test(0x285)) {
        MEM8(0x060B88A3) = 0;
        sc_obj_stop_at(0x21B, 0x1B00000, 0x6700000);
        MEM32(sc_obj_get(0x21B) + 16) = 0xFFE00000;
    } else
        MEM8(0x060B8CCD) = 0;
    SWITCH_SETUP(0x286, 0x060B88A1, 0x060B8B16, 0x21A, 0x2D00000, 0x5900000);
    SWITCH_SETUP(0x287, 0x060B84E1, 0x060B850D, 0x219, 0x1B00000, 0x2900000);
    SWITCH_SETUP(0x288, 0x060B8DD1, 0x060B83DF, 0x221, 0x3F00000, 0x1F00000);
    if (x002_flag_test(0x289)) {
        MEM8(0x060B8DCD) = 0;
        sc_obj_stop_at(0x220, 0x3500000, 0x4B00000);
        MEM32(sc_obj_get(0x220) + 16) = 0;
    } else
        MEM8(0x060B895A) = 0;
}

/* the gate opens (flag 0x28A): the camera turns, its tiles are copied over the opening, the shading lifted, the
 * gate's object runs its script and goes out of sight */
ORIG(0x0605F188) void gate_open(void)
{
    x002_flag_set(0x28A);
    x002_cutscene_begin();
    x022_camera_yaw_to(0xFF880000, 24);
    x022_wait(30);
    s1st_sound_cmd(0x235);
    tiles_copy(57, 25, 6, 25, 6, 17);
    gate_unshade();
    x022_wait(30);
    s1st_sound_cmd(0x234);
    sc_obj_script(0x2C8, GATE_SCRIPT);
    sc_obj_wait_script(0x2C8);
    sc_obj_stop_at(0x2C8, 0x10000000, 0x10000000);
    MEM8(0x060B7217) = 3;
    x002_cutscene_end();
}

/* monster 0xA6 down on its cell: the switch under it pressed (switch 0, 3) or the gate opened, by its position */
ORIG(0x0605F248) void gate_trigger(void)
{
    u32 at = MEM32(x002_get_unit_record(0xA6) + 0x7C) & 0xFF00FF00;

    if (at == 0x23003400)
        switch_0();
    else if (at == 0x1F002500)
        switch_3();
    else if (at == 0x0C002400)
        gate_open();
}

/* a map tile (16 x 16 blocks of 4 x 4 cells, row 63 - y) */
#define TILE(base, x, y) MEM16((base) + 2 * ((((63 - (y)) / 4 * 16 + (s16)((x) / 4)) * 16) + \
                                             (63 - (y)) % 4 * 4 + (s16)((x) % 4)))

/* a w x h block of map tiles copied from (sx, sy) to (dx, dy) (their bit 15 kept) when the map's header has bit 1,
 * then the range map cleared and X006's map rebuilt */
ORIG(0x0605F2A8) void tiles_copy(s16 sx, s16 sy, s16 dx, s16 dy, s16 w, s16 h)
{
    u8 head = *MAP_HEADER;
    u32 base;
    s32 i, j;

    if (!(head & 2))
        return;
    base = (head & 0xC0) == 0x80 ? TILE_GRID_COPY : TILE_GRID;
    for (j = 0; j < h; j++)
        for (i = 0; i < w; i++) {
            s16 x = sx + i, y = sy + j, x2 = dx + i, y2 = dy + j;
            TILE(base, x2, y2) = (TILE(base, x2, y2) & 0x8000) | (TILE(base, x, y) & 0x7FFF);
        }
    for (i = 0; i <= 0xFFF; i++)
        MEM8(RANGE_MAP + i) = 0xFF;
    x006_map_rebuild_attrs();
    x006_map_request_refresh(4);
    x006_map_invalidate_stream();
    x006_map_rebuild_blocks();
}

/* the gate's scenery (records tagged 5000): every polygon of its eight parts shaded from VDP1 slot v / 8 (+4 bit 2,
 * +8 the slot, +1 bit 3 cleared) */
ORIG(0x0605F468) void gate_shade(s32 v)
{
    s32 count = TILE_COUNT;
    u16 slot = v / 8;
    u8 *rec = (u8 *)TILES, *m, *p;
    s16 i, k, j, n;

    for (i = 0; i < count; i++, rec += 60) {
        if (MEMS16(rec + 56) != 5000)
            continue;
        for (k = 0; k <= 7; k++) {
            m = (u8 *)(MEM32(rec + 4 * k) & 0x7FFFFFFF);
            n = MEM32(m + 12);
            p = (u8 *)MEM32(m + 16);
            for (j = 0; j < n; j++, p += 12) {
                MEM16(p + 4) |= 4;
                MEM16(p + 8) = slot;
                p[1] &= 0xF7;
            }
        }
    }
}

/* the shading lifted again */
ORIG(0x0605F514) void gate_unshade(void)
{
    s32 count = TILE_COUNT;
    u8 *rec = (u8 *)TILES, *m, *p;
    s16 i, k, j, n;

    for (i = 0; i < count; i++, rec += 60) {
        if (MEMS16(rec + 56) != 5000)
            continue;
        for (k = 0; k <= 7; k++) {
            m = (u8 *)(MEM32(rec + 4 * k) & 0x7FFFFFFF);
            n = MEM32(m + 12);
            p = (u8 *)MEM32(m + 16);
            for (j = 0; j < n; j++, p += 12) {
                MEM16(p + 4) &= 0xFFFB;
                p[1] |= 8;
            }
        }
    }
}

/* a unit reaching the guard (before the ruins are open, 0x22D): without item 0xED he refuses (0x9A4, once:
 * flag 0x300); with it (not for unit 7) he lets the force in (0xC6C): message 0x9A8, a new object hops, walks
 * aside and the cells open */
ORIG(0x0605F5B0) void guard_meets(s32 unit)
{
    s32 obj = x007_object_id_alloc();

    if (x002_flag_test(0x22D))
        return;
    x003_msg_arg_set(unit, 1);
    if (!sc_force_has_item(0xED)) {
        if (x002_flag_test(0x300))
            return;
        x002_flag_set(0x300);
        x002_cutscene_begin();
        x022_actor_turn_to(unit, 0x4000);
        x022_actor_boing(unit, 2);
        x022_actor_wait_script(unit);
        SAY_MSG = 0x9A4;
        CAM_YAW = 0x4000;
        x022_wait(20);
        x022_say(-1, 0x80);
        x022_say(-1, 0x80);
    } else {
        if (unit == 7)
            return;
        x002_cutscene_begin();
        x002_flag_set(0xC6C);
        x022_portrait_preload(60);
        x022_actors_add(GUARD_ACTORS);
        CAM_YAW = 0;
        x022_camera_move(0x5500000, -1, 0x4700000, 1);
        SAY_MSG = 0x9A8;
        x022_camera_wait();
        x022_actor_set_speed(obj, 0x80000, 0x40000);
        x022_actor_hop(obj, 3);
        x022_actor_walk_to(obj, 0x5900000, 0x4300000);
        x022_actor_wait_move(obj);
        x022_say(obj, 0x80);
        MEM8(0x060B705B) = 13;
        MEM8(0x060B705D) = 13;
        MEM8(0x060B882E) = 0x6A;
        x022_actor_walk_to(obj, 0x5C00000, 0x4100000);
        x022_actor_wait_move(obj);
        x022_actor_run_script(obj, GUARD_SCRIPT);
        x022_wait(5);
        x022_actor_wait_move(obj);
        x022_wait(30);
        x022_say(60, 0x80);
        x022_wait(5);
    }
    x002_cutscene_end();
}

/* on the third front before the guard was met: the first unit of the turn list (to -1) in group 3 standing at
 * (0x2D, 0x20) meets him (guard_meets); flag 0x300 cleared when none does. 0 when not checked, else 1 */
ORIG(0x0605F79C) s32 guard_check(void)
{
    s32 k, met = 0;
    s16 unit;
    u8 *rec;

    if (x002_flag_test(0xC6C) || GS[0x101] != 3)
        return 0;
    for (k = 0; k <= 99; k++) {
        unit = *(s16 *)(GS + 0x2C + 2 * k);
        if (unit == -1)
            break;
        if (unit > 59)
            continue;
        rec = (u8 *)x002_get_unit_record(unit);
        if (rec[0x98] == 3 && !x002_flag_test(0x22D) && (MEM32(rec + 0x7C) & 0xFF00FF00) == 0x2D002000) {
            guard_meets(unit);
            met = 1;
            break;
        }
    }
    if (!met)
        x002_flag_clear(0x300);
    return 1;
}

/* header slot 19 (AI hook): monster 0x80 turns to orders 1 once three of 0x83-0x88 are down; 0x86-0x88 wait
 * (command 99) for the first rounds (+0x11F < 3), then take orders 1 once the guard was told; on the ruins front a
 * unit (0x86-0x88, 0xA6) standing at (0x11, 0x25) loses AI bits 16-17 and takes orders 1 */
ORIG(0x06060D28) s32 hook_ai(s16 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 k, down;

    if (unit == 0x80) {
        down = 0;
        for (k = 3; k <= 8; k++)
            if (MEMS16(x002_get_unit_record(k + 0x80) + 0x82) <= 0)
                down++;
        if (down > 2)
            x012_unit_set_ai_mode(unit, 1);
        return 0;
    }
    if (unit >= 0x86 && unit <= 0x88) {
        if (GS[0x11F] <= 2) {
            act[0] = 99;
            act[3] = 0;
            act[4] = -1;
            ctx[0] = -1;
            ctx[1] = -1;
            return 1;
        }
        if (x002_flag_test(0xC6D) && (MEM32(x002_get_unit_record(unit) + 0x74) & 15) == 1)
            x012_unit_set_ai_mode(unit, 1);
    } else if (unit != 0xA6)
        return 0;
    if (GS[0x101] == 4 && (MEM32(x002_get_unit_record(unit) + 0x7C) & 0xFF00FF00) == 0x11002500) {
        MEM32(x002_get_unit_record(unit) + 0x74) &= 0xFFFCFFFF;
        x012_unit_set_ai_mode(unit, 1);
    }
    return 0;
}

/* a guard's check */
#define GUARD_FLAG(flag) do { \
        if (((u8 *)x002_get_unit_record(unit))[0x98] <= 127 && MEMS16(x002_get_unit_record(unit) + 0x82) > 0) \
            return 0; \
        f = (flag); \
    } while (0)

/* header slot 22 (arrival): while monster 0x80 stands, 0x8B-0x95 (flag 0x2F0) and 0x96-0xA0 (0x2F1) arrive (their
 * record +0 = 1) once a unit stepped on their terrain (move_terrain_flags), unless already on the field with HP;
 * 0x89-0x8A arrive when unit 31 is among X012 33's candidates */
ORIG(0x06060EAC) s32 hook_arrival(s16 unit)
{
    s16 list[74], n, k;
    s32 f;

    if (MEMS16(x002_get_unit_record(0x80) + 0x82) <= 0)
        return 0;
    if ((u16)(unit - 0x8B) <= 10)
        GUARD_FLAG(0x2F0);
    else if ((u16)(unit - 0x96) <= 10)
        GUARD_FLAG(0x2F1);
    else {
        if ((u16)(unit - 0x89) > 1 || ((u8 *)x002_get_unit_record(unit))[0x98] <= 127)
            return 0;
        x012_AI(0, list, &n, 0, 0);
        for (k = 0; k < n; k++)
            if (list[k] == 31)
                return 1;
        return 0;
    }
    if (!x002_flag_test(f))
        return 0;
    x002_flag_clear(f);
    *(u8 *)x002_get_unit_record(unit) = 1;
    return 1;
}

/* header slot 25 (placement filter): 0x8B-0x95 only on terrain 4, 0x96-0xA0 on terrain 7, the rest anywhere */
ORIG(0x06060FCC) s32 hook_place(s16 unit, s16 x, s16 y)
{
    if ((u16)(unit - 0x8B) <= 10)
        return (s16)x012_map_terrain(ATTR_MAP, x, y) == 4;
    if ((u16)(unit - 0x96) <= 10)
        return (s16)x012_map_terrain(ATTR_MAP, x, y) == 7;
    return 1;
}

/* header slot 27 (after deployment): item 0xED to drop (flag 0xC6D), unit 31 placed at (0x1F, 0x21), monster 0xA6's
 * +0x19 set to 0x21 */
ORIG(0x06061058) s32 hook_deployed(void)
{
    u8 *r;

    sc_monsters_drop(0xED, 0xC6D);
    r = (u8 *)x002_get_unit_record(31);
    r[0x7C] = 31;
    r[0x7E] = 33;
    ((u8 *)x002_get_unit_record(0xA6))[0x19] = 33;
    x002_unit_recalc(0xA6);
    return 1;
}

/* a character's cell kept in flag bytes 0x2E0, 0x2E8 */
ORIG(0x060610CC) void move_mark(s16 unit)
{
    u8 *r;

    if (unit > 127)
        return;
    r = (u8 *)x002_get_unit_record(unit);
    x002_flagbyte_set(0x2E0, r[0x7C]);
    x002_flagbyte_set(0x2E8, r[0x7E]);
}

/* flags 0x2F0, 0x2F1 cleared; on the third front a character that moved from the kept cell onto terrain 2 sets
 * 0x2F0, onto terrain 7 0x2F1 */
ORIG(0x06061110) void move_terrain_flags(s16 unit)
{
    u8 *r;
    s16 x, y, t;

    x002_flag_clear(0x2F0);
    x002_flag_clear(0x2F1);
    if (GS[0x101] != 3 || unit > 127)
        return;
    r = (u8 *)x002_get_unit_record(unit);
    x = x002_flagbyte_get(0x2E0);
    y = x002_flagbyte_get(0x2E8);
    if (r[0x7C] == x && r[0x7E] == y)
        return;
    t = x012_map_terrain(ATTR_MAP, r[0x7C], r[0x7E]);
    if (t == 2)
        x002_flag_set(0x2F0);
    else if (t == 7)
        x002_flag_set(0x2F1);
}

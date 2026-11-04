/* X1BTL316.BIN: the ruins battle. On front 3 the force searches containers; with the key item 0xEC two allies
 * (placed by X022 9) open the way (flag 0xC62) and the ruins rise; on front 4 three switches (flags 0x320-0x322,
 * found on marked cells) each lower a wall: the map's tiles, heights and attribute bytes change and scenery objects
 * sink or show. Hooks: AI modes by flags, arrivals, move-range limits per monster group. */
#include "scene.h"

#define x006_invalidate_stream  CALLF(0x06043DC0, void, (void))
#define x006_rebuild_blocks     CALLF(0x06043DB4, void, (void))
#define x007_unit_new           CALLF(0x06054530, s32, (s32))       /* X007 export 4: the first of the arrivals' ids */
#define x007_unit_obj_slot      CALLF(0x0605453C, u32 *, (s32))     /* X007 export 5: &the actor table's entry */
#define x007_unit_appear        CALLF(0x060545C0, void, (s32, s32)) /* X007 export 16: a unit's appear effect */
#define s316_e80f0              CALLF(0x060680F0, void, (s32))      /* engine code at 0x06068000 (battle) */
#define s316_e80e4              CALLF(0x060680E4, void, (s32, s32))
#define S316_MSG                MEM32(0x06023B04)                    /* the message X022 19 says next */
#define S316_GS                 ((u8 *)MEM32(0x0602A054))            /* the game state: +0x100 leader, +0x101 front */
#define S316_FRONT              (S316_GS[0x101])
#define S316_HP(rec)            (*(s16 *)((u8 *)(rec) + 0x82))
#define S316_NIBBLE(u)          (*(u32 *)((u8 *)x002_get_unit_record(u) + 0x74) & 15)   /* trigger nibble */
#define S316_PFLAGS             0x80                                 /* portrait: blinking eyes */
#define S316_KEY_ITEM           0xEC
#define S316_NARRATOR           -1                                   /* say without a speaker */
#define S316_LEADER             60
#define S316_ALLIES             0x0606322C                           /* the two allies' places (X022 9) */
#define S316_MARKS              ((s16 *)0x06063298)                  /* cells {kind, x, 63 - y}, -1 ends */
#define S316_SINK               0x060633CC                           /* a scenery object's sinking script */
#define S316_DUST               0x0605EC20                           /* s316_dust_task's slot */
#define S316_DUST_SCRIPT        0x06063274
#define S316_GATE_A             MEM8(0x060B71C1)                     /* two map bytes the gate sets */
#define S316_GATE_B             MEM8(0x060B88E0)
#define S316_RECTS              ((s16 *)0x06065AEC)                  /* move-range openings {x, y, w, h} */
#define TILES(sx, sy, dx, dy, w, h) sc_map_tiles_copy(sx, sy, dx, dy, w, h)
#define SET2(a)                 (MEM8(a) = 2)
#define OBJ_FLAG(id, v)         (((u8 *)sc_obj_get(id))[92] = (v))   /* a scenery object's draw flag */

void s316_ruins_rise(void);
void s316_switch(s32 k);
void s316_dust_task(void);
s32 s316_gate(void);
void s316_wall1_open(void);
void s316_wall2_open(void);
void s316_wall3_open(void);
void s316_front4(void);
void s316_lit1_restore(void);
void s316_lit2_restore(void);
void s316_lit3_restore(void);
void s316_lit4_restore(void);
void s316_wall1_objs(void);
void s316_wall2_objs(void);
void s316_wall3_objs(void);
void s316_wall1_shut(void);
void s316_wall2_shut(void);
void s316_wall3_shut(void);
void s316_monster_text(void);
void s316_allies_come(s32 who);
s32 s316_marks_check(void);
void s316_rect_open(s16 k, u16 *attr, s16 phase);
void s316_rect_a(u16 *attr, s16 phase);
void s316_rect_b(u16 *attr, s16 phase);

/* each turn on front 3: with the gate open (0xC62) and flag 0x300, the ruins rise (once, 0xC63; two lines); flag
 * 0x251 without 0x302 brings the boss line; flags 0x250 and 0x114 before the gate bring the allies */
ORIG(0x0605E224) s32 s316_turn3(s32 unit)
{
    if (S316_FRONT != 3)
        return 0;
    if (x002_flag_test(0xC62) && !x002_flag_test(0xC63) && x002_flag_test(0x300)) {
        x002_cutscene_begin();
        MEM16(x005_camera_params + 2) = 0x8000;
        x022_camera_move(0x4100000, -1, 0x4700000, 0);
        x022_camera_set_speed(0xC0000, 0x60000);
        x022_camera_wait();
        x002_flag_set(0xC63);
        s316_ruins_rise();
        S316_MSG = 0x9BB;
        x022_say(S316_NARRATOR, S316_PFLAGS);
        x022_say(S316_NARRATOR, S316_PFLAGS);
        x002_cutscene_end();
    }
    if (x002_flag_test(0x251) && !x002_flag_test(0x302))
        s316_monster_text();
    if (!x002_flag_test(0xC62) && x002_flag_test(0x250) && x002_flag_test(0x114))
        s316_allies_come(120);
    return 0;
}

/* each turn: the join question; a unit at an entrance moves to its group (front 4: the game state's group) and
 * appears; arriving opens the ruins front (flags 0x22D, 0x27E) and, with the key item, the gate (0xC62); else it
 * is dropped (HP 0). On front 4 with the gate and no containers left, or with unit 0x80 down, the force leaves
 * (flag 0x300); the ruins cleared, the marked cells checked */
ORIG(0x0605E364) s32 s316_turn(s32 unit)
{
    s32 r;
    s16 res;
    u8 g, *rec;

    sc_join_ask(unit);
    s1st_debug_print_dec(unit, 24, 18);
    r = sc_unit_entrance(unit);
    if (r) {
        g = 4;
        if (S316_FRONT == 4)
            g = S316_GS[0x102];
        res = x012_unit_move_to_group((s16)unit, g, (s16)r);
        x007_unit_appear(unit, 0);
        if (res == 1) {
            if (!x002_flag_test(0x22D)) {
                x002_flag_set(0x22D);
                x002_flag_set(0x27E);
            }
            if (!x002_flag_test(0xC62) && !x002_flag_test(0xC63) && sc_force_has_item(S316_KEY_ITEM))
                x002_flag_set(0xC62);
        } else {
            rec = (u8 *)x002_get_unit_record(unit);
            S316_HP(rec) = 0;
            rec[0x99] = 0;
        }
    }
    if (S316_FRONT == 4 && x002_flag_test(0xC62) && !x002_flag_test(0xC63) && !sc_ruins_containers()) {
        sc_ruins_leave();
        x002_flag_set(0x300);
    }
    if (S316_HP(x002_get_unit_record(0x80)) <= 0) {
        sc_ruins_leave();
        x002_flag_set(0x300);
    }
    sc_ruins_clear();
    s316_marks_check();
    return 0;
}

/* with the gate open and the ruins not yet risen: they rise (flag 0xC63), message 0x9BC */
ORIG(0x0605E4D4) s32 s316_rise_a(void)
{
    if (x002_flag_test(0xC62) && !x002_flag_test(0xC63)) {
        x002_flag_set(0xC63);
        s316_ruins_rise();
        x002_cutscene_begin();
        S316_MSG = 0x9BC;
        x022_say(S316_NARRATOR, S316_PFLAGS);
        x002_cutscene_end();
    }
    return 0;
}

/* the same, a second hook */
ORIG(0x0605E54C) s32 s316_rise_b(void)
{
    if (x002_flag_test(0xC62) && !x002_flag_test(0xC63)) {
        x002_flag_set(0xC63);
        s316_ruins_rise();
        x002_cutscene_begin();
        S316_MSG = 0x9BC;
        x022_say(S316_NARRATOR, S316_PFLAGS);
        x002_cutscene_end();
    }
    return 0;
}

/* the leader's closing line: 0xA06, or 0xA07 with flag 0x251 */
ORIG(0x0605E5CC) s32 s316_closing(void)
{
    u32 msg = 0xA06;

    if (x002_flag_test(0x251))
        msg++;
    x002_cutscene_begin();
    S316_MSG = msg;
    x022_say(S316_LEADER, S316_PFLAGS);
    x002_cutscene_end();
    return 0;
}

/* the leader reaching an entrance: message 0xA09, then the engine's exit (its entrance number, else 0) */
ORIG(0x0605E61C) s32 s316_leader_exit(s32 unit)
{
    s32 r = sc_unit_entrance(unit);

    if (unit != S316_GS[0x100] || !r)
        return 0;
    s316_e80f0(0);
    x002_cutscene_begin();
    S316_MSG = 0xA09;
    x022_say(S316_LEADER, S316_PFLAGS);
    x002_cutscene_end();
    s316_e80e4(unit, 0);
    return r;
}

/* the gate's look by the flags: front 3 shows the ruins risen (0xC63), the gate open (0xC62) or shut (map bytes,
 * scenery objects 57-59, the gate's tiles), and hides object -2; front 4 its own set-up */
ORIG(0x0605E6C8) s32 s316_gate(void)
{
    s32 f = S316_FRONT;
    const s16 *tiles;

    if (f == 3) {
        if (x002_flag_test(0xC63)) {
            OBJ_FLAG(59, 3);
            OBJ_FLAG(57, 0);
            OBJ_FLAG(58, 0);
            S316_GATE_A = 0;
            S316_GATE_B = 59;
            tiles = (const s16 *)0x06063150;
        } else {
            if (x002_flag_test(0xC62)) {
                OBJ_FLAG(59, 0);
                OBJ_FLAG(57, 0);
                OBJ_FLAG(58, 0);
                S316_GATE_A = 13;
                S316_GATE_B = 106;
            } else {
                OBJ_FLAG(59, 0);
                OBJ_FLAG(57, 0);
                S316_GATE_A = 0;
                S316_GATE_B = 58;
            }
            tiles = (const s16 *)0x0606315C;
        }
        sc_map_tiles_set(tiles);
        sc_hide_obj2();
    } else if (f == 4)
        s316_front4();
    return 0;
}

/* once (flag 0x302): object -2 brought in and scripted, the leader speaks (0x9D0 on) as the camera moves */
ORIG(0x0605E7C4) void s316_monster_text(void)
{
    if (x002_flag_test(0x302))
        return;
    x002_flag_set(0x302);
    x002_cutscene_begin();
    sc_obj_stop_at(-2, 0x6100000, 0x5B00000);
    sc_obj_script(-2, 0x060631A8);
    S316_MSG = 0x9D0;
    x022_say(S316_LEADER, S316_PFLAGS);
    x022_camera_move(0x5D00000, -1, 0x5500000, 1);
    x022_camera_wait();
    x022_say(S316_LEADER, S316_PFLAGS);
    x002_cutscene_end();
}

/* message 0x9BD */
ORIG(0x0605E8D8) void s316_line_9bd(void)
{
    x002_cutscene_begin();
    S316_MSG = 0x9BD;
    x022_say(S316_NARRATOR, S316_PFLAGS);
    x002_cutscene_end();
}

/* the two allies come: without the key item a line (0x9BE; none for 120); with it, once (flag 0xC62), the camera
 * turns, they are placed and walk up to the gate, speak (0x9B9 naming the unit, or 0x9C1; then 0x9BA), the gate
 * opens and they leave (0xA08) */
ORIG(0x0605E910) void s316_allies_come(s32 who)
{
    s32 a = x007_unit_new(who), b;

    if (!sc_force_has_item(S316_KEY_ITEM)) {
        if (who == 120)
            return;
        x002_cutscene_begin();
        S316_MSG = 0x9BE;
        s1st_load_wait();
        x022_say(S316_NARRATOR, S316_PFLAGS);
        x002_cutscene_end();
        return;
    }
    if (x002_flag_test(0xC62))
        return;
    x002_flag_set(0xC62);
    x002_cutscene_begin();
    x022_camera_yaw_to(0xE60000, 30);
    x022_wait(30);
    x022_portrait_preload(S316_LEADER);
    x022_actors_add(S316_ALLIES);
    if (who == 120) {
        x022_wait(40);
        S316_MSG = 0x9C1;
    } else {
        x003_msg_arg_set(who, 1);
        S316_MSG = 0x9B9;
        s1st_load_wait();
    }
    x022_say(S316_NARRATOR, S316_PFLAGS);
    x022_camera_move(0x4900000, -1, 0x4F00000, 1);
    b = a + 1;
    x022_actor_set_speed(a, 0xA0000, 0x50000);
    x022_actor_set_speed(b, 0xA0000, 0x50000);
    S316_MSG = 0x9BA;
    x022_camera_wait();
    x022_actor_hop(a, 3);
    x022_actor_walk_to(a, 0x4500000, 0x4B00000);
    x022_actor_hop(b, 3);
    x022_actor_walk_to(b, 0x4300000, 0x4B00000);
    x022_wait(10);
    x022_actor_wait_move(b);
    x022_wait(10);
    x022_say(a, S316_PFLAGS);
    x022_actor_hop(b, 2);
    x022_actor_walk_to(b, 0x4300000, 0x4900000);
    x022_actor_wait_move(b);
    x022_actor_hop(a, 2);
    x022_actor_walk_to(a, 0x4300000, 0x4900000);
    S316_GATE_A = 2;
    S316_GATE_B = 106;
    OBJ_FLAG(57, 3);
    OBJ_FLAG(59, 0);
    OBJ_FLAG(58, 0);
    x022_actor_walk_to(b, 0x4200000, 0x4700000);
    x022_wait(5);
    x022_actor_wait_move(b);
    x022_actor_walk_to(a, 0x4200000, 0x4700000);
    x022_wait(5);
    x022_actor_wait_move(a);
    x005_obj_free(x022_actor_get(b));
    *x007_unit_obj_slot(b) = 0;
    x005_obj_free(x022_actor_get(a));
    *x007_unit_obj_slot(a) = 0;
    x022_wait(30);
    S316_MSG = 0xA08;
    x022_say(S316_LEADER, S316_PFLAGS);
    x022_wait(5);
    x002_cutscene_end();
}

/* with the gate open: the ruins rise for a second with dust (flag 0x22D cleared, the gate redrawn) */
ORIG(0x0605EBC4) void s316_ruins_rise(void)
{
    if (!x002_flag_test(0xC62))
        return;
    s1st_task_add(S316_DUST, 0x100);
    x002_flag_clear(0x22D);
    s316_gate();
    s1st_wait_frames(60);
    s1st_task_remove(S316_DUST);
}

/* a task: a dust cloud (sprite 0x1186) at a random point near the gate, a rumble half the time */
ORIG(0x0605EC20) void s316_dust_task(void)
{
    s32 r, z, y, x;
    u8 *o;

    r = s1st_rand16();
    z = (r - s1st___sdivsi3(r, 96) * 96 + 0x43A) << 16;
    r = s1st_rand16();
    y = (r - s1st___sdivsi3(r, 96) * 96 + (s16)0xFF08) << 16;
    r = s1st_rand16();
    x = (r - s1st___sdivsi3(r, 96) * 96 + 0x3B8) << 16;
    o = (u8 *)x005_obj_create(0x1186, x, y, z);
    if (!o)
        return;
    x005_obj_set_anim(o, 1);
    x005_obj_set_script(o, S316_DUST_SCRIPT);
    o[93] = 0;
    o[97] = 0;
    o[98] |= 2;
    o[92] |= 0x40;
    if (s1st_rand_n(100) <= 49)
        s1st_sound_cmd(0x223);
}

/* on front 4: the first unit of the turn order (not the leader) on its front standing on a switch cell throws it
 * (1: cell class 0x10000900 unless 0x320; 3: 0x03000E00 unless 0x322; 2: a marked cell unless 0x321) */
ORIG(0x0605ED08) s32 s316_marks_check(void)
{
    s32 k, kind = 0, id;
    u8 *rec;
    s16 *m;

    if (S316_FRONT != 4)
        return 0;
    for (k = 0; k <= 99; k++) {
        id = *(s16 *)(S316_GS + 44 + 2 * k);
        if (id == -1)
            break;
        if (id == S316_LEADER)
            continue;
        rec = (u8 *)x002_get_unit_record(id);
        if (rec[0x98] != 4)
            continue;
        if (!x002_flag_test(0x320) && (*(u32 *)(rec + 0x7C) & 0xFF00FF00) == 0x10000900)
            kind = 1;
        else if (!x002_flag_test(0x322) && (*(u32 *)(rec + 0x7C) & 0xFF00FF00) == 0x03000E00)
            kind = 3;
        else if (!x002_flag_test(0x321)) {
            for (m = S316_MARKS; m[0] != -1; m += 3)
                if (rec[0x7C] == m[1] && 63 - rec[0x7E] == m[2]) {
                    kind = 2;
                    break;
                }
        }
        if (kind) {
            s316_switch(kind);
            return 1;
        }
    }
    return 1;
}

/* wall 1 lit: flags 0x2C5, 0x2CA, then 0x2C1 */
ORIG(0x0605EE30) void s316_lit1(void)
{
    if (S316_FRONT != 4)
        return;
    x002_cutscene_begin();
    x002_flag_set(0x2C5);
    s1st_sound_cmd(0x21A);
    s1st_wait_frames(4);
    s1st_sound_cmd(0xFB);
    x002_flag_set(0x2CA);
    TILES(57, 47, 13, 47, 6, 14);
    if (!x002_flag_test(0x320))
        s316_wall1_shut();
    x002_flag_set(0x2C1);
    x002_cutscene_end();
}

/* wall 2 lit: flags 0x2C6, then 0x2C2 */
ORIG(0x0605EEDC) void s316_lit2(void)
{
    if (S316_FRONT != 4)
        return;
    x002_cutscene_begin();
    x002_flag_set(0x2C6);
    s1st_sound_cmd(0x21A);
    x022_wait(4);
    s1st_sound_cmd(0xFB);
    TILES(49, 53, 7, 53, 7, 10);
    x002_flag_set(0x2C2);
    if (!x002_flag_test(0x321))
        s316_wall2_shut();
    x002_cutscene_end();
}

/* wall 3 lit: flags 0x2C7, then 0x2C3, 0x2CC */
ORIG(0x0605EF7C) void s316_lit3(void)
{
    if (S316_FRONT != 4)
        return;
    x002_cutscene_begin();
    x002_flag_set(0x2C7);
    s1st_sound_cmd(0x21A);
    x022_wait(4);
    s1st_sound_cmd(0xFB);
    TILES(2, 2, 2, 48, 6, 9);
    x002_flag_set(0x2C3);
    x002_flag_set(0x2CC);
    if (!x002_flag_test(0x322))
        s316_wall3_shut();
    x002_cutscene_end();
}

/* the fourth part lit: flags 0x2C8, then 0x2C4 */
ORIG(0x0605F028) void s316_lit4(void)
{
    if (S316_FRONT != 4)
        return;
    x002_cutscene_begin();
    x002_flag_set(0x2C8);
    s1st_sound_cmd(0x21A);
    x022_wait(4);
    s1st_sound_cmd(0xFB);
    TILES(2, 13, 2, 58, 5, 3);
    x002_flag_set(0x2C4);
    x002_cutscene_end();
}

/* a switch thrown on front 4 (once each, flags 0x320-0x322): the rumble, the lit wall's objects sink, the wall
 * opens and the map is rebuilt */
ORIG(0x0605F0B0) void s316_switch(s32 k)
{
    s32 id;

    if (S316_FRONT != 4)
        return;
    x002_cutscene_begin();
    if (k == 2) {
        if (!x002_flag_test(0x321)) {
            x002_flag_set(0x321);
            x002_flag_clear(0x2CB);
            s1st_sound_cmd(0x231);
            x022_wait(8);
            s1st_sound_cmd(0x21F);
            if (x002_flag_test(0x2C6)) {
                for (id = 37; id >= 32; id--)
                    sc_obj_script(id, S316_SINK);
                sc_obj_script(59, S316_SINK);
                sc_obj_wait_script(59);
            }
            x002_flag_set(0x113);
            s316_wall2_open();
            x006_invalidate_stream();
            x006_rebuild_blocks();
            s1st_sound_cmd(0xFB);
            x002_flag_clear(0x113);
        }
    } else if (k > 2) {
        if (k == 3 && !x002_flag_test(0x322)) {
            x002_flag_clear(0x2CC);
            x002_flag_set(0x322);
            s1st_sound_cmd(0x231);
            x022_wait(8);
            s1st_sound_cmd(0x21F);
            for (id = 0x115; id <= 0x11D; id++)
                sc_obj_script(id, S316_SINK);
            sc_obj_script(0x114, S316_SINK);
            sc_obj_script(0x11E, S316_SINK);
            sc_obj_wait_script(0x11E);
            s316_wall3_open();
            s1st_sound_cmd(0xFB);
            x006_invalidate_stream();
            x006_rebuild_blocks();
        }
    } else if (k == 1 && !x002_flag_test(0x320)) {
        x002_flag_set(0x320);
        x002_flag_clear(0x2CA);
        s1st_sound_cmd(0x231);
        x022_wait(8);
        s1st_sound_cmd(0x21F);
        if (x002_flag_test(0x2C5)) {
            for (id = 0x11F; id <= 0x12E; id++)
                sc_obj_script(id, S316_SINK);
            sc_obj_wait_script(0x12E);
        }
        s316_wall1_open();
        x006_invalidate_stream();
        x006_rebuild_blocks();
        s1st_sound_cmd(0xFB);
    }
    x002_cutscene_end();
}

/* front 4 set up: attribute bytes, the walls' objects hidden, the lit parts and the thrown switches restored */
ORIG(0x0605F3BC) void s316_front4(void)
{
    MEM8(0x060B82CE) = 49;
    MEM8(0x060B80CA) = 50;
    MEM8(0x060B81C5) = 51;
    MEM8(0x060B8102) = 52;
    MEM8(0x060B6815) = 2;
    MEM8(0x060B6821) = 12;
    MEM8(0x060B840A) = 106;
    MEM8(0x060B8410) = 106;
    MEM8(0x060B631D) = 2;
    s316_wall1_objs();
    s316_wall2_objs();
    s316_wall3_objs();
    if (x002_flag_test(0x2C5))
        s316_lit1_restore();
    if (x002_flag_test(0x2C6))
        s316_lit2_restore();
    if (x002_flag_test(0x2C7))
        s316_lit3_restore();
    if (x002_flag_test(0x2C8))
        s316_lit4_restore();
    if (!x002_flag_test(0x2C5) && !x002_flag_test(0x2C6))
        sc_map_set_heights((u8 *)0x06063370);
    if (!x002_flag_test(0x2C7) && !x002_flag_test(0x2C6))
        sc_map_set_heights((u8 *)0x0606333A);
    if (!x002_flag_test(0x2C6) && !x002_flag_test(0x2C7) && !x002_flag_test(0x2C8))
        sc_map_set_heights((u8 *)0x060633A6);
    if (x002_flag_test(0x320)) {
        s316_wall1_open();
        s316_wall1_objs();
    }
    if (x002_flag_test(0x321)) {
        s316_wall2_open();
        s316_wall2_objs();
    }
    if (x002_flag_test(0x322)) {
        s316_wall3_open();
        s316_wall3_objs();
    }
    if (x002_flag_test(0x129)) {
        sc_map_set_heights((u8 *)0x0606333A);
        sc_map_set_heights((u8 *)0x06063370);
        sc_map_set_heights((u8 *)0x060633A6);
    }
    x006_invalidate_stream();
    x006_rebuild_blocks();
}

/* the lit parts' tiles again at load (and the walls' objects raised unless thrown) */
ORIG(0x0605F598) void s316_lit1_restore(void)
{
    TILES(57, 47, 13, 47, 6, 14);
    if (!x002_flag_test(0x320))
        s316_wall1_shut();
}

ORIG(0x0605F5D8) void s316_lit2_restore(void)
{
    TILES(49, 53, 7, 53, 7, 10);
    if (!x002_flag_test(0x321))
        s316_wall2_shut();
}

ORIG(0x0605F614) void s316_lit3_restore(void)
{
    TILES(2, 2, 2, 48, 6, 9);
    if (!x002_flag_test(0x322))
        s316_wall3_shut();
}

ORIG(0x0605F654) void s316_lit4_restore(void)
{
    TILES(2, 13, 2, 58, 5, 3);
}

/* wall 1 open: flag 0x2CA cleared, its heights, attribute bytes freed, its objects hidden */
ORIG(0x0605F678) void s316_wall1_open(void)
{
    x002_flag_clear(0x2CA);
    sc_map_set_heights((u8 *)0x06063280);
    SET2(0x060B679D);
    SET2(0x060B679F);
    SET2(0x060B671F);
    SET2(0x060B669F);
    SET2(0x060B661F);
    SET2(0x060B659F);
    SET2(0x060B651D);
    SET2(0x060B651F);
    SET2(0x060B6521);
    SET2(0x060B6523);
    SET2(0x060B64A3);
    SET2(0x060B641F);
    SET2(0x060B6421);
    SET2(0x060B6423);
    SET2(0x060B639F);
    SET2(0x060B631F);
    s316_wall1_objs();
}

/* wall 2 open */
ORIG(0x0605F724) void s316_wall2_open(void)
{
    x002_flag_clear(0x2CB);
    sc_map_set_heights((u8 *)0x06063298);
    SET2(0x060B6513);
    SET2(0x060B6493);
    SET2(0x060B6413);
    SET2(0x060B6415);
    SET2(0x060B6417);
    SET2(0x060B6419);
    SET2(0x060B620F);
    s316_wall2_objs();
}

/* wall 3 open */
ORIG(0x0605F78C) void s316_wall3_open(void)
{
    x002_flag_clear(0x2CC);
    sc_map_set_heights((u8 *)0x0606328C);
    SET2(0x060B6789);
    SET2(0x060B6709);
    SET2(0x060B6687);
    SET2(0x060B6689);
    SET2(0x060B6505);
    SET2(0x060B6507);
    SET2(0x060B6509);
    SET2(0x060B6489);
    SET2(0x060B6409);
    SET2(0x060B6389);
    SET2(0x060B640F);
    s316_wall3_objs();
}

/* the walls' scenery objects hidden: wall 1 0x11F-0x12E */
ORIG(0x0605F814) void s316_wall1_objs(void)
{
    s32 id;

    for (id = 0x11F; id <= 0x12E; id++)
        OBJ_FLAG(id, 0);
}

/* wall 2: 37 down to 32, then 59 */
ORIG(0x0605F8EC) void s316_wall2_objs(void)
{
    s32 id;

    for (id = 37; id >= 32; id--)
        OBJ_FLAG(id, 0);
    OBJ_FLAG(59, 0);
}

/* wall 3: 0x115-0x11D, 0x114, 0x11E */
ORIG(0x0605F948) void s316_wall3_objs(void)
{
    s32 id;

    for (id = 0x115; id <= 0x11D; id++)
        OBJ_FLAG(id, 0);
    OBJ_FLAG(0x114, 0);
    OBJ_FLAG(0x11E, 0);
}

/* the walls' objects shown (3), their flags set: wall 1 (0x2CA) */
ORIG(0x0605F9E4) void s316_wall1_shut(void)
{
    s32 id;

    x002_flag_set(0x2CA);
    for (id = 0x11F; id <= 0x12E; id++)
        OBJ_FLAG(id, 3);
}

/* wall 2 (0x2CB; and object 0x11E) */
ORIG(0x0605FAC8) void s316_wall2_shut(void)
{
    s32 id;

    x002_flag_set(0x2CB);
    for (id = 37; id >= 32; id--)
        OBJ_FLAG(id, 3);
    OBJ_FLAG(59, 3);
    OBJ_FLAG(0x11E, 3);
}

/* wall 3 (0x2CC) */
ORIG(0x0605FB3C) void s316_wall3_shut(void)
{
    s32 id;

    x002_flag_set(0x2CC);
    for (id = 0x115; id <= 0x11D; id++)
        OBJ_FLAG(id, 3);
    OBJ_FLAG(0x114, 3);
    OBJ_FLAG(0x11E, 3);
}

/* the AI hook: monsters 0x86-0x8B charge (mode 15) with flag 0x250 or 0x251, 0x8C-0x8E with 0x252 */
ORIG(0x06061100) __attribute__((optimize("no-tree-switch-conversion"))) s32 s316_ai(s16 unit)
{
    switch (unit) {
    case 0x86: case 0x87: case 0x88: case 0x89: case 0x8A: case 0x8B:
        if (x002_flag_test(0x250))
            x012_unit_set_ai_mode(unit, 15);
        if (x002_flag_test(0x251))
            x012_unit_set_ai_mode(unit, 15);
        break;
    case 0x8C: case 0x8D: case 0x8E:
        if (x002_flag_test(0x252))
            x012_unit_set_ai_mode(unit, 15);
        break;
    }
    return 0;
}

/* the arrival hook for units 0x8F/0x90: on the field, when X012 33 finds nothing to do or with flag 0x252 (1);
 * off it, when beaten with arrival kind 0 or 1 */
ORIG(0x06061188) s32 s316_arrival(s16 unit)
{
    u8 *rec;

    if ((u16)(unit - 0x8F) > 1)
        return 0;
    rec = (u8 *)x002_get_unit_record(unit);
    if (rec[0x98] > 127) {
        if (x012_AI(3, 0, 0, 0, 0) == 0)
            return 1;
        return x002_flag_test(0x252) ? 1 : 0;
    }
    if (S316_HP(rec) > 0)
        return 0;
    return (rec[71] & 3) > 1 ? 0 : 1;
}

/* the monsters drop the key item (flag 0xC63) */
ORIG(0x0606123C) s32 s316_drop_key(void)
{
    sc_monsters_drop(S316_KEY_ITEM, 0xC63);
    return 1;
}

/* the move-range hook with flag 0x248: monster groups 0x83-0x85, 0x86-0x88, 0x89-0x8B and 0x8C-0x8E kept to their
 * rooms by their trigger nibble (phase 1 blocks, phase 0 frees) */
ORIG(0x06061268) __attribute__((optimize("no-tree-switch-conversion"))) void s316_move_range(s16 unit, u16 *attr, s16 phase)
{
    s16 x, y;

    if (!x002_flag_test(0x248))
        return;
    switch (unit) {
    case 0x83: case 0x84: case 0x85:
        if (phase != 1) {
            sc_attr_rect_unblock(attr, 0, 0, 64, 64);
            return;
        }
        if (S316_NIBBLE(unit) != 1)
            return;
        sc_attr_rect_block(attr, 0, 0, 64, 64);
        sc_attr_rect_unblock(attr, 16, 39, 17, 15);
        sc_attr_rect_unblock(attr, 30, 38, 3, 2);
        for (y = 0; y <= 15; y++)
            for (x = 0; x < 16 - y; x++)
                sc_attr_unblock(attr, (s16)(y + 33), (s16)(x + 39));
        return;
    case 0x86: case 0x87: case 0x88:
        if (S316_NIBBLE(unit) == 1)
            s316_rect_a(attr, phase);
        else if (S316_NIBBLE(unit) == 2)
            s316_rect_open(0, attr, phase);
        if (x012_AI(1, 0, 0, 0, 0) == 1)
            s316_rect_open(1, attr, phase);
        return;
    case 0x89: case 0x8A: case 0x8B:
        if (S316_NIBBLE(unit) == 1)
            s316_rect_b(attr, phase);
        else if (S316_NIBBLE(unit) == 2)
            s316_rect_open(0, attr, phase);
        else if (S316_NIBBLE(unit) == 3)
            s316_rect_open(1, attr, phase);
        return;
    case 0x8C: case 0x8D: case 0x8E:
        if (S316_NIBBLE(unit) == 1)
            s316_rect_open(4, attr, phase);
        return;
    }
}

/* phase 1: everything blocked but opening k of the table; phase 0: all free */
ORIG(0x06061470) void s316_rect_open(s16 k, u16 *attr, s16 phase)
{
    s16 *r;

    if (phase == 1) {
        sc_attr_rect_block(attr, 0, 0, 64, 64);
        r = S316_RECTS + k * 4;
        sc_attr_rect_unblock(attr, r[0], r[1], r[2], r[3]);
    } else
        sc_attr_rect_unblock(attr, 0, 0, 64, 64);
}

/* group 0x86's room */
ORIG(0x060614DC) void s316_rect_a(u16 *attr, s16 phase)
{
    if (phase == 1) {
        sc_attr_rect_block(attr, 0, 0, 64, 64);
        sc_attr_rect_unblock(attr, 37, 31, 11, 7);
        sc_attr_rect_unblock(attr, 38, 39, 10, 2);
        sc_attr_rect_unblock(attr, 40, 41, 9, 3);
        sc_attr_rect_unblock(attr, 44, 44, 2, 1);
    } else
        sc_attr_rect_unblock(attr, 0, 0, 64, 64);
}

/* group 0x89's room */
ORIG(0x06061558) void s316_rect_b(u16 *attr, s16 phase)
{
    if (phase == 1) {
        sc_attr_rect_block(attr, 0, 0, 64, 64);
        sc_attr_rect_unblock(attr, 23, 36, 3, 10);
        sc_attr_rect_unblock(attr, 26, 30, 1, 6);
        sc_attr_rect_unblock(attr, 27, 34, 1, 2);
    } else
        sc_attr_rect_unblock(attr, 0, 0, 64, 64);
}

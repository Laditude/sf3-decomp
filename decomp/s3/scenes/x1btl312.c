/* X1BTL312.BIN: battle 12's own code (S3; tools/decomp/scenes.py).
 *
 * Edmund (unit 0x8E) and his escort: his words when hurt or at flags 0x250/0x255 (0xC47), his flight when he falls
 * (0xC48), the ruins' containers (item 0xEB: flags 0xC49, 0xC4A, 0x300, lib_battle1.c's ruins helpers), unit 0x8F's
 * fall ending the battle (62), messages 0x9D9-0x9DC (slots 14, 15), the map edits by front, the move-range hook
 * (slot 35: units 0x85-0x8D kept off the map until their AI mode changes), and the AI (slot 19): the escorted unit
 * 0x97 walks a route of waypoints (table 0x06064034 by its +5, +6 the branch taken), the others by flags. */
#include "scene.h"

#define s1st_hex_cells      CALLF(FN1ST(0x0600D2B4), void, (u32, s32))    /* eight hex digits into text cells (value, cell) */
#define x007_appear         CALLF(0x060545C0, void, (s32, s32))    /* X007 export 16: a unit's appear effect */
#define x011_status_open    CALLF(0x060680E4, s32, (s32, s32))     /* X011 slot 19: a unit's status window */
#define x011_status_close   CALLF(0x060680F0, s32, (s32))          /* X011 slot 20 */
#define sc_map_rect_set     CALLF(FN(0x0605EA34), void, (s32, s32, s32, s32, s32, s32))   /* lib_scn02.c, 0x060617FC */

#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say */
#define CAM_BLOCK           (*(s16 **)0x0603CA80)   /* X005 export 32: the camera block (+0 pitch, +2 yaw) */
#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x100 the acting side's unit, +0x101 the front */
#define REC(unit)           ((u8 *)x002_get_unit_record(unit))
#define ATTR_LO(x, y)       MEM8(0x060B6001 + ((y) * 64 + (x)) * 2)   /* a cell's attribute, low byte */
#define REGION(x, y)        MEM8(0x060B8000 + (y) * 64 + (x))

/* in-file data */
#define SCR_FLEE            0x06061C6C          /* Edmund's flight */
#define ROUTE               ((s16 *)0x06064034) /* unit 0x97's waypoints {x, y} */

/* the library's functions these call */
void sc_unit_effect(s32 unit);
s32 sc_join_ask(s32 who);
void sc_dead_monster_flags(void);
s32 sc_unit_entrance(s32 unit);
s32 sc_force_has_item(s32 item);
s32 sc_ruins_containers(void);
void sc_ruins_leave(void);
void sc_ruins_clear(void);
void sc_monsters_drop(s32 item, s32 flag);
void sc_ai_follow_leader(s32 unit);
void sc_attr_rect_block(u16 *attr, s32 x, s32 y, s32 w, s32 h);
void sc_attr_rect_unblock(u16 *attr, s32 x, s32 y, s32 w, s32 h);
void sc_map_copy_terrain(s32 sx, s32 sy, s32 dx, s32 dy, s32 w, s32 h);

void btl312_edmund_hurt(void);
void btl312_edmund_flees(void);
s32 btl312_ai_mode(s32 unit);
s32 btl312_near(s32 unused, s32 tx, s32 ty, s32 x, s32 y);

/* header slot 6, each round on front 3: Edmund's words (unless he has joined: force nibble 0xA8 & 7 = 3) at flag
 * 0x250 or 0x255 or once hurt; with the containers found (flag 0xC49 and 0x300, not 0xC4A) the narrator's message
 * 0x9BB (flag 0x22D cleared, 0xC4A set) */
ORIG(0x0605E294) s32 btl312_round(void)
{
    u8 *rec;

    if (GS[0x101] != 3)
        return 0;
    if ((x002_force_nibble_get(0xA8) & 7) != 3) {
        rec = REC(0x8E);
        if (x002_flag_test(0x250) || x002_flag_test(0x255) || *(s16 *)(rec + 16) > *(s16 *)(rec + 0x82))
            btl312_edmund_hurt();
    }
    if (x002_flag_test(0xC49) && !x002_flag_test(0xC4A) && x002_flag_test(0x300)) {
        x002_cutscene_begin();
        CAM_BLOCK[1] = (s16)0x8000;
        x022_camera_set_speed(0xC0000, 0x60000);
        x022_camera_move(0x03900000, -1, 0x04100000, 1);
        x022_camera_wait();
        SAY_MSG = 0x9BB;
        x022_say(-1, 0x80);
        x002_flag_clear(0x22D);
        x002_flag_set(0xC4A);
        x002_cutscene_end();
    }
    return 0;
}

/* header slot 8, after an action: the dead monsters' flags, Edmund's flight when he falls (not joined), unit 0x8F
 * (character byte 118) down ends the battle (message 0x9C2, flag 0xC1F, 62); a unit with an entrance moves to another
 * front's group (flags 0x22D and 0x27E the first time; flag 0xC49 when the force carries item 0xEB), else it is
 * cleared; on front 4 with the containers found and gone, the ruins left (flag 0x300); the ruins cleared, the join
 * question */
ORIG(0x0605E3CC) s32 btl312_after_action(s32 unit)
{
    s32 n, r;
    u8 *rec;

    s1st_debug_print_dec(unit, 24, 18);
    sc_dead_monster_flags();
    if ((x002_force_nibble_get(0xA8) & 7) != 3 && *(s16 *)(REC(0x8E) + 0x82) == 0 && !x002_flag_test(0xC48))
        btl312_edmund_flees();
    if (MON_LEGACY(REC(0x8F)) == 118 && *(s16 *)(REC(0x8F) + 0x82) == 0) {
        x002_cutscene_begin();
        SAY_MSG = 0x9C2;
        x022_actor_boing(0x8F, 2);
        x022_actor_wait_script(0x8F);
        x022_say(0x8F, 0x80);
        x022_wait(10);
        sc_unit_effect(0x8F);
        x022_say_face(0x80, 0x80, 0xD9);
        x022_wait(10);
        x002_cutscene_end();
        x002_flag_set(0xC1F);
        x002_flag_test(0xC4A);
        return 62;
    }
    n = sc_unit_entrance(unit);
    if (n) {
        r = x012_unit_move_to_group(unit, GS[0x101] == 4 ? GS[0x102] : 4, n);
        x007_appear(unit, 0);
        if (r == 1) {
            if (!x002_flag_test(0x22D)) {
                x002_flag_set(0x22D);
                x002_flag_set(0x27E);
            }
            if (!x002_flag_test(0xC49) && !x002_flag_test(0xC4A) && sc_force_has_item(0xEB))
                x002_flag_set(0xC49);
        } else {
            rec = REC(unit);
            *(s16 *)(rec + 0x82) = 0;
            rec[0x99] = 0;
        }
    }
    if (GS[0x101] == 4 && x002_flag_test(0xC49) && !x002_flag_test(0xC4A) && !sc_ruins_containers()) {
        sc_ruins_leave();
        x002_flag_set(0x300);
    }
    sc_ruins_clear();
    sc_join_ask(unit);
    return 0;
}

/* header slot 10: Edmund's flags 0xC47 and 0xC48 cleared */
ORIG(0x0605E614) s32 btl312_slot10(void)
{
    x002_flag_clear(0xC47);
    x002_flag_clear(0xC48);
    return 0;
}

/* header slot 11: the same */
ORIG(0x0605E638) s32 btl312_slot11(void)
{
    x002_flag_clear(0xC47);
    x002_flag_clear(0xC48);
    return 0;
}

/* header slot 14: actor 60's message: 0x9DA once Edmund has spoken (flags 0x250, 0x255 or 0xC47), else 0x9D9 */
ORIG(0x0605E664) s32 btl312_say_slot14(void)
{
    u32 msg = 0x9D9;

    if (x002_flag_test(0x250) || x002_flag_test(0x255) || x002_flag_test(0xC47))
        msg = 0x9DA;
    x002_cutscene_begin();
    SAY_MSG = msg;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 15: when the acting unit can take an entrance, actor 60's message 0x9DC with the status window
 * closed meanwhile; the entrance (0 none) */
ORIG(0x0605E6D4) s32 btl312_entrance(s32 unit)
{
    s32 n = sc_unit_entrance(unit);

    if (unit != GS[0x100] || !n)
        return 0;
    x011_status_close(0);
    x002_cutscene_begin();
    SAY_MSG = 0x9DC;
    x022_say(60, 0x80);
    x002_cutscene_end();
    x011_status_open(unit, 0);
    return n;
}

/* Edmund's words when hurt (once: flag 0xC47, not after 0xC48; messages from 0x9B1) */
ORIG(0x0605E7C8) void btl312_edmund_hurt(void)
{
    if (x002_flag_test(0xC47) || x002_flag_test(0xC48))
        return;
    x002_flag_set(0xC47);
    x002_cutscene_begin();
    x022_camera_follow(0x8E, 1);
    SAY_MSG = 0x9B1;
    x022_camera_wait();
    x022_actor_boing(0x8E, 1);
    x022_actor_wait_script(0x8E);
    x022_say_face(0x8E, 0x80, 42);
    x022_actor_boing(0x8E, 2);
    x022_actor_wait_script(0x8E);
    x022_say_face(0x8E, 0x80, 42);
    x022_actor_boing(0x8E, 1);
    x022_actor_wait_script(0x8E);
    x022_say_face(0x8E, 0x80, 42);
    x002_cutscene_end();
}

/* Edmund flees when he falls (once: flag 0xC48; messages from 0x9B4) */
ORIG(0x0605E894) void btl312_edmund_flees(void)
{
    if (x002_flag_test(0xC48))
        return;
    x002_flag_set(0xC48);
    x002_cutscene_begin();
    x022_actor_run_script(0x8E, SCR_FLEE);
    SAY_MSG = 0x9B4;
    x022_say_face(0x8E, 0x80, 42);
    x022_say_face(0x8E, 0x80, 42);
    x022_say_face(0x8E, 0x80, 42);
    x002_cutscene_end();
}

/* the map by front: on front 4 three cells made region 106; on front 3, once the force carries item 0xEB or flag
 * 0x22D is set, the passage at (28-29, 28) opened (region 106) and the tiles and terrain at (62, 62) copied to
 * (28, 35) */
ORIG(0x0605E984) void btl312_map(void)
{
    if (GS[0x101] == 4) {
        REGION(27, 19) = 106;
        REGION(28, 34) = 106;
        REGION(21, 52) = 106;
        return;
    }
    if (GS[0x101] != 3)
        return;
    if (!sc_force_has_item(0xEB) && !x002_flag_test(0x22D))
        return;
    ATTR_LO(29, 28) = 2;
    REGION(29, 28) = 106;
    REGION(28, 28) = 106;
    sc_map_rect_set(62, 62, 28, 35, 1, 1);
    sc_map_copy_terrain(62, 62, 28, 35, 1, 1);
}

/* a unit's AI mode (+116 & 15) */
ORIG(0x06060314) s32 btl312_ai_mode(s32 unit)
{
    return MEM32(REC((s16)unit) + 116) & 15;
}

/* header slot 19, the AI. Front 3: 0x81/0x82 go to mode 1 once Edmund is down and flag 0x251 is set (mode 2 at
 * flag 0x255 while he stands); 0x8F follows the leader and attacks (else waits). Elsewhere unit 0x97 walks its route:
 * near its waypoint (2 cells) it moves on (more at the branches: +5 1 skips one while unit 0x9B lives, 4 picks a
 * branch by units 0xA0/0xA1 into +6, 5-8 follow it; at most 10), +116 bit 15 cleared, and AI point 1 is the
 * waypoint; flag 0x11E shows +5 and +6 */
ORIG(0x0606032C) s32 btl312_ai(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    u8 *rec;
    s16 *p, ha, hb;
    u8 st;

    unit = (s16)unit;
    if (GS[0x101] == 3) {
        if (unit < 0x81)
            return 0;
        if (unit <= 0x82) {
            if (*(s16 *)(REC(0x8E) + 0x82) > 0) {
                if (x002_flag_test(0x255))
                    x012_unit_set_ai_mode(unit, 2);
            } else if (x002_flag_test(0x251))
                x012_unit_set_ai_mode(unit, 1);
            return 0;
        }
        if (unit != 0x8F)
            return 0;
        sc_ai_follow_leader(unit);
        if ((s16)x012_ai_approach_attack(unit, cost, attr, act, ctx, 2) == 1)
            return 1;
        act[0] = 99;
        act[3] = 0;
        act[4] = -1;
        ctx[0] = -1;
        ctx[1] = -1;
        return 1;
    }
    if (unit != 0x97)
        return 0;
    rec = REC(unit);
    if (x002_flag_test(0x11E)) {
        s1st_hex_cells(rec[5], s1st_text_cell_addr(10, 11));
        s1st_wait_frames(0);
    }
    if (x002_flag_test(0x11E)) {
        s1st_hex_cells(rec[6], s1st_text_cell_addr(10, 12));
        s1st_wait_frames(10);
    }
    p = ROUTE + rec[5] * 2;
    if ((s16)btl312_near(unit, rec[124], rec[126], p[0], p[1]) == 1) {
        st = rec[5];
        if (st == 1) {
            if (*(s16 *)(REC(0x9B) + 0x82) > 0)
                rec[5] = st + 1;
        } else if (st == 4) {
            ha = *(s16 *)(REC(0xA0) + 0x82);
            hb = *(s16 *)(REC(0xA1) + 0x82);
            if (ha > 0 && hb > 0)
                rec[6] = 0;
            else if (ha > 0) {
                rec[6] = 2;
                rec[5] += 1;
            } else {
                rec[6] = 1;
                rec[5] += 2;
            }
        } else if (st == 5) {
            if (!rec[6])
                rec[5] = st + 2;
        } else if (st == 6) {
            if (rec[6] == 2)
                rec[5] = st + 2;
        } else if (st == 7) {
            if (rec[6] == 1)
                rec[5] = st + 1;
        } else if (st == 8) {
            if (!rec[6])
                rec[5] = st + 1;
        }
        rec[5] += 1;
        if (rec[5] > 10)
            rec[5] = 10;
        else
            MEM32(rec + 116) &= 0xFFFF7FFF;
    }
    p = ROUTE + rec[5] * 2;
    x012_ai_set_point(1, p[0], p[1]);
    return 0;
}

/* header slot 27, after deployment: Edmund removed once he has joined (force nibble 0xA8), the monsters' drop of
 * item 0xEB on flag 0xC4A, unit 0x97's route reset; 1 */
ORIG(0x0606064C) s32 btl312_deployed(void)
{
    u8 *rec;

    if (x002_force_nibble_get(0xA8)) {
        rec = REC(0x8E);
        rec[0x98] = 0;
        rec[0x99] = 0;
        *(s16 *)(rec + 0x82) = 0;
    }
    sc_monsters_drop(0xEB, 0xC4A);
    rec = REC(0x97);
    rec[5] = 0;
    rec[6] = 0;
    return 1;
}

/* header slot 35, the move-range hook (flag 0x248): after a range (phase 0) the whole map unblocked; before, units
 * 0x85-0x87 in AI mode 0 kept to the 11 x 5 block at (37, 27) and 0x88-0x8D in mode 0 kept off four cells */
ORIG(0x060606C8) void btl312_move_range(s32 unit, u16 *attr, s32 phase)
{
    unit = (s16)unit;
    phase = (s16)phase;
    if (!x002_flag_test(0x248))
        return;
    if (!phase) {
        sc_attr_rect_unblock(attr, 0, 0, 64, 64);
        return;
    }
    if ((u16)(unit - 0x85) > 8)
        return;
    if (unit <= 0x87) {
        if ((s16)btl312_ai_mode(unit))
            return;
        sc_attr_rect_block(attr, 0, 0, 64, 64);
        sc_attr_rect_unblock(attr, 37, 27, 11, 5);
        return;
    }
    if ((s16)btl312_ai_mode(unit))
        return;
    sc_attr_rect_block(attr, 33, 25, 1, 1);
    sc_attr_rect_block(attr, 37, 26, 1, 1);
    sc_attr_rect_block(attr, 36, 30, 1, 1);
    sc_attr_rect_block(attr, 39, 32, 1, 1);
}

/* is (tx, ty) within 2 cells (a diamond) of (x, y), on the map */
ORIG(0x060607B8) s32 btl312_near(s32 unused, s32 tx, s32 ty, s32 x, s32 y)
{
    s16 dy, dx, w, cx, cy;

    tx = (s16)tx;
    ty = (s16)ty;
    x = (s16)x;
    y = (s16)y;
    for (dy = -2; dy <= 2; dy++) {
        w = 2 - (dy < 0 ? -dy : dy);
        for (dx = -w; dx <= w; dx++) {
            cy = y + dy;
            cx = x + dx;
            if ((u16)cx <= 63 && (u16)cy <= 63 && cx == tx && cy == ty)
                return 1;
        }
    }
    return 0;
}

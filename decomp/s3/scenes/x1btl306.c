/* X1BTL306.BIN: S3 battle 6's own code (two fronts, GS +0x101 3 or 4; the ruins' doors and the monster's flight).
 *
 * Characters: 7 Julian, 31 Gracia, 45 and 61-62 the scene's actors (61, 62 the camera rig's eye and target),
 * 0x80 the flying monster, 0x95 the unit whose cell opens the doors on front 4. Eight doors (flags 0x313-0x320),
 * each four map objects animated by one script and three cells' terrain changed. Calls to 0x06070000 + 12k
 * inside a cutscene bracket are X022's, outside (the AI and placement hooks) X012's. */
#include "scene.h"

#define s1st_divfx_         CALLF(FN1ST(0x06005530), s32, (s32, s32))      /* slDivFX: (b << 16) / a */
#define s1st_mulfx_         CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))
#define s1st_sqrtfx_        CALLF(FN1ST(0x0600A6E4), s32, (s32))
#define s1st_task_on        CALLF(FN1ST(0x06010C64), s32, (u32, s32))      /* a frame task added (function, priority) */
#define s1st_task_off       CALLF(FN1ST(0x06010D14), s32, (u32))
#define x005_obj_goto       CALLF(0x0603C930, void, (u8 *, s32, s32, s32))   /* X005 4: an object moved to */
#define x007_unit_appear    CALLF(0x060545C0, void, (s32, s32))     /* X007 16: a unit's appear effect */
#define x021_e7             CALLF(0x060680F0, void, (s32))          /* X021 (the battle menu) export 7 */
#define x021_e6             CALLF(0x060680E4, void, (s32, s32))     /* X021 export 6 */
#define x022_rig_track_off  CALLF(0x0607030C, void, (void))         /* X022 65 */
#define x022_rig_hold       CALLF(0x06070300, void, (void))         /* X022 64 */
#define x022_sync_grid      CALLF(0x06070480, void, (s32))          /* X022 96 */
#define x012_move_to_group  CALLF(0x0607012C, s32, (s32, s32, s32)) /* X012 25: (unit, table, spawn) */
#define x012_set_ai_mode    CALLF(0x060701BC, void, (s32, s32))     /* X012 37 */
#define b306_062014         CALLF(FN(0x06062014), void, (s32))          /* shared, not yet in C */
#define b306_061BEC         CALLF(FN(0x06061BEC), void, (s32, s32))     /* shared, not yet in C */

#define MSG                 MEM32(0x06023B04)
#define FADE_MASK           MEM32(0x06023AF0)
#define FADE_LEN            MEM32(0x06023AF4)
#define GSP                 ((u8 *)MEM32(0x0602A054))   /* the game state: +0x100 the leader, +0x101 the front,
                                                           +0x102 the group */
#define CAMB                ((u8 *)MEM32(0x0603CA80))   /* X005 32: the camera block */
#define ACT                 ((s16 *)MEM32(0x060545E4))  /* X007 19: the action being done (+0 kind, +6 damage,
                                                           +8 the target) */
#define DOOR_SCRIPT         0x06062990
#define EXIT_TRIGGER        MEM8(0x060B8590)         /* a region map byte: 0x61 the exit open */
#define GROWL               MEMS32(0x06062A4C)       /* the flight's growl played (counts to 60) */
#define RUMBLE              MEMS32(0x06062A50)       /* the wings' sound timer */
#define PATH                ((s32 *)0x06065634)      /* the flight: 10 points (x, y, z) */
#define NEXT                ((s32 *)0x060656AC)      /* the point the path step gives */
#define DXZ                 ((s32 *)0x060656BC)      /* the eye's direction (dx, dz) */
#define OFS                 ((s32 *)0x060656C4)      /* the eye's offset from the target (x, -, z) */
#define MON                 (*(u8 **)0x060656D0)     /* the monster's object */
#define EYE                 (*(u8 **)0x060656D4)
#define TGT                 (*(u8 **)0x060656D8)
#define POS(o, k)           (*(s32 *)((o) + 12 + 4 * (k)))
#define DEST(o, k)          (*(s32 *)((o) + 60 + 4 * (k)))   /* a move's destination, 0x80000000 none */
#define NO_DEST             0x80000000
#define HP(r)               (*(s16 *)((r) + 0x82))
#define CELL_X(r)           ((r)[0x7C])
#define CELL_Y(r)           ((r)[0x7E])

void b306_door1(void);
void b306_door2(void);
void b306_door3(void);
void b306_door4(void);
void b306_door5(void);
void b306_door6(void);
void b306_door7(void);
void b306_door8(void);
s32 b306_boss_hit(s32 unit);
void b306_rumble(void);

/* stub 4: on front 3 the far door's line once its flags allow (0xA2B, flag 0xC13); on front 4 the leader's line
 * about unit 0x95 (0x9CC, once: flag 0x307) */
ORIG(0x0605E224) s32 b306_start(void)
{
    s32 flag;

    if (GSP[0x101] == 3) {
        if (!x002_flag_test(0xC12))
            return 0;
        flag = 0xC13;
        if (x002_flag_test(flag))
            return 0;
        if (!x002_flag_test(0x300))
            return 0;
        x002_cutscene_begin();
        ((u8 *)x022_camera_obj())[0x5D] = 0;
        *(u16 *)(CAMB + 20) = 0x3000;
        x022_camera_set_speed(0xC0000, 0x60000);
        *(u16 *)(CAMB + 2) = 0xD000;
        x022_camera_move(0x2100000, 0xFF4C0000, 0x2D00000, 1);
        x022_camera_wait();
        MSG = 0xA2B;
        x022_say(-1, 0x80);
    } else {
        flag = 0x307;
        if (x002_flag_test(flag))
            return 0;
        if (x002_flag_test(0xC13))
            return 0;
        x002_cutscene_begin();
        s1st_fade_in(FADE_MASK, FADE_LEN);
        s1st_fade_wait();
        x022_wait(30);
        *(u16 *)(CAMB + 2) = 0x2000;
        x022_camera_follow(0x95, 1);
        x022_camera_wait();
        x022_wait(30);
        MSG = 0x9CC;
        x022_say(60, 0x80);
    }
    x002_flag_set(flag);
    x002_cutscene_end();
    return 0;
}

/* 45's blow that brings the first monster down: flags 0xC0E and 0x303 (and a debug line); 1 when it did */
ORIG(0x0605E3AC) s32 b306_boss_hit(s32 unit)
{
    if (unit != 45 || ACT[0] != 0 || ACT[3] <= 0)
        return 0;
    if (ACT[4] != 0x80)
        return 0;
    if (HP((u8 *)x002_get_unit_record(ACT[4])) > 0)
        return 0;
    x002_flag_set(0xC0E);
    x002_flag_set(0x303);
    s1st_debug_print(0x0605E3A0, 10, 24);
    return 1;
}

/* stub 6 (after an action): fades out once the battle is won (flag 0xC0D, 1); else a unit that reached the exit
 * moves to the other front (X012 25) or is lost, the far door's flags, the ruins' doors on front 4 */
ORIG(0x0605E428) s32 b306_after_action(s32 unit)
{
    s32 sel, group;
    s16 moved;
    u8 *r;

    if (x002_flag_test(0xC0D)) {
        FADE_LEN = 60;
        s1st_fade_to_black(FADE_MASK, FADE_LEN);
        s1st_fade_wait();
        return 1;
    }
    b306_062014(unit);
    sel = sc_unit_entrance(unit);
    if (sel) {
        group = 4;
        if (GSP[0x101] == 4)
            group = GSP[0x102];
        moved = x012_move_to_group((s16)unit, (u8)group, (s16)sel);
        x007_unit_appear(unit, 0);
        if (moved == 1) {
            if (!x002_flag_test(0x22D)) {
                x002_flag_set(0x22D);
                x002_flag_set(0x27E);
            }
            if (!x002_flag_test(0xC12) && !x002_flag_test(0xC13) && x002_flag_test(0x305))
                x002_flag_set(0xC12);
        } else {
            s1st_sound_cmd(0x246);
            r = (u8 *)x002_get_unit_record(unit);
            HP(r) = 0;
            r[0x99] = 0;
        }
    }
    if (GSP[0x101] == 4) {
        if (x002_flag_test(0xC12) && !x002_flag_test(0xC13) && !sc_ruins_containers()) {
            sc_ruins_leave();
            x002_flag_set(0x300);
        }
        r = (u8 *)x002_get_unit_record(0x95);
        if (!x002_flag_test(0x313) && (*(u32 *)(r + 0x7C) & 0xFF00FF00) == 0x14001B00)
            b306_door1();
        if (!x002_flag_test(0x316) && (*(u32 *)(r + 0x7C) & 0xFF00FF00) == 0x1B001600)
            b306_door4();
    }
    sc_ruins_clear();
    b306_boss_hit(unit);
    return 0;
}

/* stub 8: flag 0xC13 once 0xC12 is set */
ORIG(0x0605E624) s32 b306_far_door_8(void)
{
    if (x002_flag_test(0xC12))
        x002_flag_set(0xC13);
    return 0;
}

/* stub 9: the same */
ORIG(0x0605E64C) s32 b306_far_door_9(void)
{
    if (x002_flag_test(0xC12))
        x002_flag_set(0xC13);
    return 0;
}

/* stub 14: the monster speaks (face 0xD9): 0x9CA, or 0x9CB after its flight (flag 0x304) */
ORIG(0x0605E67C) s32 b306_monster_line(void)
{
    u32 msg = 0x9CA;

    if (x002_flag_test(0x304))
        msg++;
    x002_cutscene_begin();
    MSG = msg;
    x022_say_face(-1, 0x80, 0xD9);
    x002_cutscene_end();
    return 0;
}

/* stub 15: the leader reaching the exit: the monster's line 0x9CD and the menu's exports; the entrance result */
ORIG(0x0605E6D0) s32 b306_leader_exit(s32 unit)
{
    s32 sel = sc_unit_entrance(unit);

    if (unit != GSP[0x100] || !sel)
        return 0;
    x021_e7(0);
    x002_cutscene_begin();
    MSG = 0x9CD;
    x022_say_face(-1, 0x80, 0xD9);
    x002_cutscene_end();
    x021_e6(unit, 0);
    return sel;
}

/* stub 16 (the map rebuilt): flag 0x305 when the force has item 0xEA; front 3 opens the exit cells (or marks the
 * exit region); front 4 redoes the opened doors silently (flag 0x306 meanwhile) */
ORIG(0x0605E754) s32 b306_map_rebuilt(void)
{
    s16 cells[4];

    cells[0] = 1;
    cells[1] = 15;
    cells[2] = 41;
    cells[3] = -1;
    if (sc_force_has_item(0xEA))
        x002_flag_set(0x305);
    if (GSP[0x101] == 3) {
        if (!x002_flag_test(0x305)) {
            sc_map_tiles_set(cells);
            EXIT_TRIGGER = 0;
        } else
            EXIT_TRIGGER = 0x61;
        return 0;
    }
    x002_flag_set(0x306);
    if (x002_flag_test(0x313))
        b306_door1();
    if (x002_flag_test(0x314))
        b306_door2();
    if (x002_flag_test(0x315))
        b306_door3();
    if (x002_flag_test(0x316))
        b306_door4();
    if (x002_flag_test(0x317))
        b306_door5();
    if (x002_flag_test(0x318))
        b306_door6();
    if (x002_flag_test(0x319))
        b306_door7();
    if (x002_flag_test(0x320))
        b306_door8();
    x002_flag_clear(0x306);
    return 0;
}

/* the camera eye's offset: (dx, dz) to the point (0x36F, 0x2A6) cells from the target, scaled to dist */
#define EYE_FOLLOW(dist) do {                                                                       \
        POS(TGT, 0) = POS(MON, 0);                                                                  \
        POS(TGT, 1) = POS(MON, 1);                                                                  \
        POS(TGT, 2) = POS(MON, 2);                                                                  \
        DEST(TGT, 0) = NO_DEST;                                                                     \
        DEST(TGT, 1) = NO_DEST;                                                                     \
        DEST(TGT, 2) = NO_DEST;                                                                     \
        DXZ[0] = (0x36F0000 - POS(TGT, 0)) >> 8;                                                    \
        DXZ[1] = (0x2A60000 - POS(TGT, 2)) >> 8;                                                    \
        OFS[0] = s1st_mulfx_(s1st_divfx_(s1st_sqrtfx_(s1st_mulfx_(DXZ[0], DXZ[0])                   \
                                                      + s1st_mulfx_(DXZ[1], DXZ[1])), DXZ[0]), dist); \
        dz_ = DXZ[1];                                                                               \
        OFS[2] = s1st_mulfx_(s1st_divfx_(s1st_sqrtfx_(s1st_mulfx_(DXZ[0], DXZ[0])                   \
                                                      + s1st_mulfx_(DXZ[1], DXZ[1])), dz_), dist);  \
        POS(EYE, 0) = POS(TGT, 0) + OFS[0];                                                         \
        POS(EYE, 2) = POS(TGT, 2) + OFS[2];                                                         \
        DEST(EYE, 0) = NO_DEST;                                                                     \
        DEST(EYE, 2) = NO_DEST;                                                                     \
    } while (0)
#define MOVING(o)           (DEST(o, 0) != NO_DEST || DEST(o, 1) != NO_DEST || DEST(o, 2) != NO_DEST)

/* stub 17 (after a turn, 1 = the monster's turn): the monster takes off and flies the 10-point path over the ruins,
 * the camera rig following; it lands, roars and talks with Gracia (face 0xD9); flag 0x304; 1 when it ran */
ORIG(0x0605E8AC) s32 b306_flight(s32 turn)
{
    s32 dz_;

    PATH[0] = 0x4850000;
    PATH[1] = 0xFED40000;
    PATH[2] = 0x15B0000;
    PATH[3] = 0x2880000;
    PATH[4] = 0xFEFC0000;
    PATH[5] = 0x1A10000;
    PATH[6] = 0x1DE0000;
    PATH[7] = 0xFEE80000;
    PATH[8] = 0x34E0000;
    PATH[9] = 0x3460000;
    PATH[10] = 0xFEF60000;
    PATH[11] = 0x4C80000;
    PATH[12] = 0x46F0000;
    PATH[13] = 0xFF220000;
    PATH[14] = 0x4100000;
    PATH[15] = 0x3E70000;
    PATH[16] = 0xFF380000;
    PATH[17] = 0x3190000;
    PATH[18] = 0x3250000;
    PATH[19] = 0xFF100000;
    PATH[20] = 0x3930000;
    PATH[21] = 0x35A0000;
    PATH[22] = 0xFEE60000;
    PATH[23] = 0x4270000;
    PATH[24] = 0x3EC0000;
    PATH[25] = 0xFF660000;
    PATH[26] = 0x4340000;
    PATH[27] = 0x3EC0000;
    PATH[28] = 0xFFA60000;
    PATH[29] = 0x3EC0000;
    if (turn != 1)
        return 0;
    x002_cutscene_begin();
    MSG = 0x9FB;
    s1st_sound_cmd(0x253);
    x022_say(-1, 0x80);
    x022_wait(30);
    s1st_task_on((u32)b306_rumble, 0x100);
    MON = (u8 *)x022_actor_get(0x80);
    ((u8 *)x022_actor_get(0x80))[0x5C] = 0;
    POS(MON, 0) = 0x3EC0000;
    POS(MON, 1) = 0xFFB00000;
    POS(MON, 2) = 0x3EC0000;
    DEST(MON, 0) = NO_DEST;
    DEST(MON, 1) = NO_DEST;
    DEST(MON, 2) = NO_DEST;
    s1st_wait_frames(1);
    MON[0x5D] = 0;
    POS(MON, 0) = PATH[0];
    POS(MON, 1) = PATH[1];
    POS(MON, 2) = PATH[2];
    DEST(MON, 0) = NO_DEST;
    DEST(MON, 1) = NO_DEST;
    DEST(MON, 2) = NO_DEST;
    *(u16 *)(MON + 8) = 0xC000;
    ((u8 *)x022_actor_get(0x80))[0x5C] = 1;
    s1st_wait_frames(1);
    x022_actor_set_anim(0x80, 2);
    x022_actor_set_speed(0x80, 0x40000, 0x20000);
    EYE = (u8 *)x022_actor_get(61);
    TGT = (u8 *)x022_actor_get(62);
    EYE[0x5D] = 0;
    TGT[0x5D] = 0;
    x022_camrig_start();
    x022_camrig_bind(EYE, TGT, 0);
    x022_rig_hold();
    s1st_wait_frames(1);
    x022_rig_track_off();
    x022_actor_set_speed(61, 0x80000, 0x40000);
    x022_actor_set_speed(62, 0x80000, 0x40000);
    DXZ[0] = 0xFFFEEA00;
    DXZ[1] = 0x14B00;
    OFS[0] = s1st_mulfx_(s1st_divfx_(s1st_sqrtfx_(s1st_mulfx_(0xFFFEEA00, 0xFFFEEA00)
                                                  + s1st_mulfx_(DXZ[1], DXZ[1])), 0xFFFEEA00), 0x2580000);
    dz_ = DXZ[1];
    OFS[2] = s1st_mulfx_(s1st_divfx_(s1st_sqrtfx_(s1st_mulfx_(DXZ[0], DXZ[0])
                                                  + s1st_mulfx_(DXZ[1], DXZ[1])), dz_), 0x2580000);
    x022_obj_move_frames(EYE, OFS[0] + 0x4850000, 0xFDD00000, OFS[2] + 0x15B0000, 60);
    x022_obj_move_frames(TGT, 0x4850000, 0xFED40000, 0x15B0000, 60);
    x022_obj_wait_move(TGT);
    while (!sc_path_step(PATH, 10, 28, NEXT)) {
        x005_obj_goto(MON, NEXT[0], NEXT[1], NEXT[2]);
        while (MOVING(MON)) {
            if (s1st_rand_n(100) <= 0 && GROWL == 0) {
                s1st_sound_cmd(0x253);
                GROWL = 1;
            }
            EYE_FOLLOW(0x2580000);
            /* as the original compiles it (0x0605ED38: tst, bf/s past the store): the count goes on only from 0, so
             * GROWL stops at 1 and the growl plays at most once (11 Nov 2026: was `GROWL && ++GROWL > 60`, a
             * counter to 60 that let it play again) */
            if (!GROWL && ++GROWL > 60)
                GROWL = 0;
            s1st_wait_frames(1);
        }
    }
    x005_obj_goto(MON, NEXT[0], NEXT[1], NEXT[2]);
    while (MOVING(MON)) {
        EYE_FOLLOW(0x2800000);
        s1st_wait_frames(1);
    }
    s1st_task_off((u32)b306_rumble);
    MON[0x5D] = 13;
    *(s32 *)(MON + 80) = POS(MON, 1) + 0x100000;
    *(s32 *)(MON + 72) = 0;
    x022_wait(10);
    x022_rig_hold();
    x022_wait(10);
    *(s32 *)(CAMB + 16) = 60;
    *(s32 *)(CAMB + 4) = 0xFE700000;
    x022_wait(30);
    x022_actor_set_anim(0x80, 4);
    x022_actor_wait_anim(0x80);
    x022_actor_boing(0x80, 3);
    s1st_sound_cmd(0x253);
    x022_wait(60);
    *(s32 *)(CAMB + 16) = 30;
    x022_say_face(-1, 0x80, 0xD9);
    x022_wait(10);
    x022_say(31, 0x80);
    x022_say_face(-1, 0x80, 0xD9);
    x022_wait(10);
    x022_say(31, 0x80);
    x022_wait(10);
    x022_say_face(-1, 0x80, 0xD9);
    x022_camrig_stop();
    x022_sync_grid(0x80);
    x002_cutscene_end();
    x002_flag_set(0x304);
    return 1;
}

/* the flight's frame task: the wings' sound every 31 frames */
ORIG(0x0605F1F4) void b306_rumble(void)
{
    s32 t = RUMBLE;

    if (!t) {
        s1st_sound_cmd(0x208);
        t = RUMBLE;
    }
    RUMBLE = ++t;
    if (t > 30)
        RUMBLE = 0;
}

/* stub 26: the battle won (flags 0xC0D, 0x302, 0x303) */
ORIG(0x0605F22C) void b306_won(void)
{
    x002_flag_set(0xC0D);
    x002_flag_set(0x302);
    x002_flag_set(0x303);
}

/* a door opens (its four objects' script, unless redone silently under flag 0x306), its objects hidden, three
 * cells of the terrain set to 3 */
#define DOOR(flag, a, x, y) do {                                                                    \
        s16 cells[4];                                                                               \
        cells[0] = 3;                                                                               \
        cells[1] = x;                                                                               \
        cells[2] = y;                                                                               \
        cells[3] = -1;                                                                              \
        if (!x002_flag_test(0x306)) {                                                               \
            s1st_sound_cmd(0x21F);                                                                  \
            sc_obj_script(a, DOOR_SCRIPT);                                                          \
            sc_obj_script(a + 1, DOOR_SCRIPT);                                                      \
            sc_obj_script(a + 2, DOOR_SCRIPT);                                                      \
            sc_obj_script(a + 3, DOOR_SCRIPT);                                                      \
            sc_obj_wait_script(a + 3);                                                              \
            s1st_sound_cmd(0x220);                                                                  \
        }                                                                                           \
        ((u8 *)sc_obj_get(a))[0x5C] = 0;                                                            \
        ((u8 *)sc_obj_get(a + 1))[0x5C] = 0;                                                        \
        ((u8 *)sc_obj_get(a + 2))[0x5C] = 0;                                                        \
        ((u8 *)sc_obj_get(a + 3))[0x5C] = 0;                                                        \
        sc_map_set_terrain((u8 *)cells);                                                            \
        x002_flag_set(flag);                                                                        \
    } while (0)

/* door 1 (objects 0x1FD-0x200, cell (21, 36)) */
ORIG(0x0605F254) void b306_door1(void)
{
    DOOR(0x313, 0x1FD, 21, 36);
}

/* door 2 (objects 0x1ED-0x1F0, cell (14, 41)) */
ORIG(0x0605F330) void b306_door2(void)
{
    DOOR(0x314, 0x1ED, 14, 41);
}

/* door 3 (objects 0x1E9-0x1EC, cell (20, 41)) */
ORIG(0x0605F40C) void b306_door3(void)
{
    DOOR(0x315, 0x1E9, 20, 41);
}

/* door 4 (objects 0x1E0-0x1E3, cell (27, 42)) */
ORIG(0x0605F4E8) void b306_door4(void)
{
    DOOR(0x316, 0x1E0, 27, 42);
}

/* door 5 (objects 0x1E5-0x1E8, cell (25, 43)) */
ORIG(0x0605F5C4) void b306_door5(void)
{
    DOOR(0x317, 0x1E5, 25, 43);
}

/* door 6 (objects 0x1F1-0x1F4, cell (18, 45)) */
ORIG(0x0605F6A0) void b306_door6(void)
{
    DOOR(0x318, 0x1F1, 18, 45);
}

/* door 7 (objects 0x1F9-0x1FC, cell (15, 47)) */
ORIG(0x0605F77C) void b306_door7(void)
{
    DOOR(0x319, 0x1F9, 15, 47);
}

/* door 8 (objects 0x1F5-0x1F8, cell (22, 48)) */
ORIG(0x0605F858) void b306_door8(void)
{
    DOOR(0x320, 0x1F5, 22, 48);
}

/* stub 19 (AI override): the monsters' AI modes as the battle goes (0x82 after 0x84 falls; 0x83 by the units near
 * cell group 3 and flags; 0x87 after 0x8D falls; 0x8B once flag 0xC12 is set); never handles the turn */
ORIG(0x06061798) s32 b306_ai_hook(s16 unit)
{
    if (unit == 0x82) {
        if (HP((u8 *)x002_get_unit_record(0x84)) <= 0)
            x012_set_ai_mode(unit, 1);
    } else if (unit == 0x83) {
        if (sc_region_has_other(3, 46) == 1)
            x012_set_ai_mode(unit, 3);
        if (x002_flag_test(0x252))
            x012_set_ai_mode(unit, 1);
        if (HP((u8 *)x002_get_unit_record(0x84)) <= 0)
            x012_set_ai_mode(unit, 2);
    } else if (unit == 0x87) {
        if (HP((u8 *)x002_get_unit_record(0x8D)) <= 0)
            x012_set_ai_mode(unit, 2);
    } else if (unit == 0x8B) {
        if (x002_flag_test(0xC12))
            x012_set_ai_mode(unit, 1);
    }
    return 0;
}

/* stub 26 (before deployment) on front 4: the force's cells set */
ORIG(0x060618AC) s32 b306_deploy(void)
{
    u8 *r;

    b306_061BEC(0xEA, 0xC13);
    r = (u8 *)x002_get_unit_record(7);
    CELL_X(r) = 23;
    CELL_Y(r) = 10;
    r = (u8 *)x002_get_unit_record(31);
    CELL_X(r) = 22;
    CELL_Y(r) = 9;
    r = (u8 *)x002_get_unit_record(32);
    CELL_X(r) = 21;
    CELL_Y(r) = 10;
    r = (u8 *)x002_get_unit_record(40);
    CELL_X(r) = 25;
    CELL_Y(r) = 10;
    r = (u8 *)x002_get_unit_record(42);
    CELL_X(r) = 24;
    CELL_Y(r) = 9;
    r = (u8 *)x002_get_unit_record(43);
    CELL_X(r) = 24;
    CELL_Y(r) = 9;
    r = (u8 *)x002_get_unit_record(44);
    CELL_X(r) = 23;
    CELL_Y(r) = 9;
    r = (u8 *)x002_get_unit_record(45);
    CELL_X(r) = 23;
    CELL_Y(r) = 12;
    r = (u8 *)x002_get_unit_record(46);
    CELL_X(r) = 27;
    CELL_Y(r) = 16;
    return 1;
}

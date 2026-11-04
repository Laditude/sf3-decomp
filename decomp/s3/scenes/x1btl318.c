/* X1BTL318.BIN: a battle with two rescue scenes. Before it, Julian's group meets an ally (actor 61) and Gracia is
 * asked a question (messages from 0x985); during it, units 0x80, 0x9F and 0xA0 walk to free cells once flag 0x2F0
 * is set (when enough monsters fell); the AI hooks wake monsters by flags and rounds. */
#include "scene.h"

#define x007_map_reset          CALLF(0x060545CC, void, (s32))      /* X007 export 17: HUD off, cutscene begun */
#define x022_unit_sync_grid     CALLF(0x06070480, void, (s32))      /* X022 96: an actor's position into its record */
#define x022_ask_yes_no         CALLF(0x0607045C, s32, (s32, s32))  /* X022 93: 0 = yes */
#define x006_light_tint         CALLF(0x06043E2C, void, (s32, s32, s32))   /* X006 export 25 */
#define x006_set_hooks          CALLF(0x06043D24, void, (const void *))    /* X006 export 3: the map's hooks */
#define s1st_hook_reset         CALLF(0x06010708, void, (void))
#define s1st_task_off           CALLF(0x060150CC, void, (void))
#define s1st_callbacks_reset    CALLF(0x06010BA8, void, (void))
#define s1st_dsp_release        CALLF(0x060150F0, void, (void))
#define S318_FADE_MASK          MEM32(0x06023AF0)
#define S318_FADE_FRAMES        MEM32(0x06023AF4)
#define S318_MSG                MEM32(0x06023B04)                    /* the message X022 19 says next */
#define S318_GS                 ((u8 *)MEM32(0x0602A054))            /* the game state: +0x101 the front, +0x11F the round */
#define S318_HP(rec)            (*(s16 *)((u8 *)(rec) + 0x82))
#define S318_PFLAGS             0x80                                 /* portrait: blinking eyes */
#define S318_SPRITES            ((s16 *)0x060616C8)
#define S318_ACTORS             0x06061620                           /* the cutscene's actor places */
#define S318_SCRIPT_TURN        0x06062F60                           /* actor scripts: turn to a target */
#define S318_SCRIPT_BOW         0x06062F74                           /*   and one run with an argument */
#define S318_LISTS              ((SceneList *)0x060616E8)
#define S318_HOOKS              ((const void *)0x060616FC)
#define S318_MAP_HEADER         MEM32(0x06063B98)
#define S318_SCENERY            MEM32(0x06063B94)
#define S318_SCENERY_COUNT      MEM16(0x06063B90)
#define S318_GRADIENT           ((u16 *)0x06063D60)                  /* 32 x 4 colours */
#define CELL_POS(c)             (((c) * 32 + 16) << 16)              /* a grid cell's centre in world units */

void s318_meeting(void);
s32 s318_cell_free(s16 x, s16 y);
s32 s318_free_x(void);
s32 s318_free_y(void);

/* before the battle, once (flag 0xC6A): the meeting, then X012 prefetched, the screen faded out and the battle's
 * files loaded (set 12 too with flag 0x131) */
ORIG(0x0605E21C) s32 s318_prologue(void)
{
    if (x002_flag_test(0xC6A) == 1)
        return 0;
    x007_map_reset(0);
    x022_load_char_sprites(S318_SPRITES, 0x2D0000);
    x022_cutscene_start(S318_ACTORS);
    s318_meeting();
    x002_flag_set(0xC6A);
    s1st_file_load(0x1CE, 0);
    x002_scene_load_files(1);
    s1st_fade_to_black(S318_FADE_MASK, S318_FADE_FRAMES);
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    if (x002_flag_test(0x131))
        x002_scene_load_files(12);
    s1st_dsp_release();
    s1st_load_wait();
    return 0;
}

/* the meeting: Julian (7) walks up to Donhort (32), Kate (40), Gracia (31), Isabella (43) and actor 61; they talk
 * (messages from 0x985) and Julian answers a question (yes: 0x98B on, no: 0x98C on), then 0x98D on */
ORIG(0x0605E310) void s318_meeting(void)
{
    ((u8 *)x022_camera_obj())[93] = 0;
    x022_camera_move(0x1D00000, -1, 0x2300000, 0);
    MEM16(x005_camera_params + 2) = 0x9000;
    x005_camera_angles[0] = MEMS16(x005_camera_params);
    x005_camera_angles[1] = MEMS16(x005_camera_params + 2);
    ((u8 *)x022_actor_get(32))[92] = 0;
    ((u8 *)x022_actor_get(40))[92] = 0;
    ((u8 *)x022_actor_get(31))[92] = 0;
    ((u8 *)x022_actor_get(43))[92] = 0;
    ((u8 *)x022_actor_get(61))[92] = 0;
    s1st_fade_in(S318_FADE_MASK, S318_FADE_FRAMES);
    s1st_fade_wait();
    x022_actor_set_speed(7, 0x20000, 0x10000);
    x022_actor_set_anim(7, 2);
    x022_actor_walk_to(7, 0x1D00000, 0x2300000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7, 1);
    x022_actor_set_speed(32, 0x30000, 0x10000);
    x022_actor_set_speed(40, 0x30000, 0x10000);
    x022_actor_set_speed(31, 0x30000, 0x10000);
    x022_actor_set_speed(43, 0x30000, 0x10000);
    x022_actor_set_speed(61, 0x30000, 0x10000);
    ((u8 *)x022_actor_get(32))[92] = 1;
    ((u8 *)x022_actor_get(40))[92] = 1;
    ((u8 *)x022_actor_get(31))[92] = 1;
    ((u8 *)x022_actor_get(43))[92] = 1;
    ((u8 *)x022_actor_get(61))[92] = 1;
    x022_actor_walk_to(32, 0x1B00000, 0x2100000);
    x022_actor_walk_to(40, 0x1F00000, 0x2100000);
    x022_actor_walk_to(31, 0x1B00000, 0x2300000);
    x022_actor_walk_to(43, 0x1D00000, 0x2000000);
    x022_actor_walk_to(61, 0x1F00000, 0x2300000);
    x022_wait(14);
    x022_actor_run_script_arg(32, 0, S318_SCRIPT_BOW);
    x022_actor_run_script_arg(40, 0, S318_SCRIPT_BOW);
    x022_actor_run_script_arg(31, 0, S318_SCRIPT_BOW);
    x022_actor_run_script_arg(43, 0, S318_SCRIPT_BOW);
    x022_actor_run_script_arg(61, 0, S318_SCRIPT_BOW);
    S318_MSG = 0x985;
    x022_wait(20);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_say(61, S318_PFLAGS);
    x022_wait(10);
    x022_actor_boing(32, 2);
    x022_actor_wait_script(32);
    x022_say(32, S318_PFLAGS);
    x022_wait(10);
    x022_actor_boing(40, 2);
    x022_actor_wait_script(40);
    x022_say(40, S318_PFLAGS);
    x022_wait(10);
    x022_actor_run_script_tgt(43, 0x10028, S318_SCRIPT_TURN);
    x022_wait(10);
    x022_actor_boing(43, 2);
    x022_actor_wait_script(43);
    x022_say(43, S318_PFLAGS);
    x022_wait(10);
    x022_actor_boing(31, 1);
    x022_actor_boing(7, 1);
    x022_wait(10);
    x022_actor_turn_to(7, 0x3000);
    x022_actor_turn_to(31, (s16)0xD000);
    x022_wait(20);
    x022_actor_boing(31, 2);
    x022_actor_wait_script(31);
    x022_say(31, S318_PFLAGS);
    x022_wait(10);
    x022_actor_run_script_arg(43, 0, S318_SCRIPT_BOW);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_say_keep(61, S318_PFLAGS);
    x022_wait(10);
    if (x022_ask_yes_no(7, 0) == 0) {
        x022_wait(10);
        x022_actor_set_anim(31, 3);
        x022_actor_wait_anim(31);
        x022_say(31, S318_PFLAGS);
    } else {
        S318_MSG = 0x985 + 7;
        x022_actor_set_anim(31, 3);
        x022_actor_wait_anim(31);
        x022_say(31, S318_PFLAGS);
    }
    x022_wait(10);
    S318_MSG = 0x98D;
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_say(61, S318_PFLAGS);
    x022_wait(10);
    x022_actor_turn_toward(7, 31);
    x022_actor_run_script_tgt(31, 0x10007, S318_SCRIPT_TURN);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_set_anim(31, 3);
    x022_wait(30);
    x022_actor_boing(43, 2);
    x022_actor_wait_script(43);
    x022_say(43, S318_PFLAGS);
    x022_wait(10);
    x022_actor_turn_to(7, 0);
    x022_actor_run_script_arg(31, 0, S318_SCRIPT_BOW);
    x022_wait(10);
    x022_actor_boing(61, 2);
    x022_actor_wait_script(61);
    x022_say(61, S318_PFLAGS);
    x022_wait(10);
    x022_actor_set_anim(7, 3);
    x022_actor_wait_anim(7);
    x022_wait(20);
}

/* the camera follows a unit to a cell; it walks there, its record follows, the flag is set */
#define S318_WALK(unit, x, z, flag)                                     \
    do {                                                                \
        x002_cutscene_begin();                                          \
        x022_camera_set_speed(0x100000, 0x80000);                       \
        x022_camera_follow(unit, 1);                                    \
        x022_wait(10);                                                  \
        x022_camera_wait();                                             \
        x022_actor_walk_to(unit, x, z);                                 \
        x022_actor_wait_move(unit);                                     \
        x022_unit_sync_grid(unit);                                      \
        x002_flag_set(flag);                                            \
        x002_cutscene_end();                                            \
    } while (0)

/* each turn: dead monsters' flags, the join question; once flag 0x2F0 is set, unit 0x80, then 0x9F, then 0xA0
 * walks to its cell (or, taken, the first free one), one a turn (flags 0x280-0x282) */
ORIG(0x0605E748) s32 s318_turn(s32 unit)
{
    s16 x, y;

    sc_dead_monster_flags();
    sc_join_ask(unit);
    if (x002_flag_test(0x2F0) != 1)
        return 0;
    if (!x002_flag_test(0x280)) {
        if ((s16)s318_cell_free(5, 5)) {
            S318_WALK(0x80, 0xB00000, 0xB00000, 0x280);
        } else {
            x = s318_free_x();
            y = s318_free_y();
            S318_WALK(0x80, CELL_POS(x), CELL_POS(y), 0x280);
        }
    } else if (!x002_flag_test(0x281)) {
        if ((s16)s318_cell_free(5, 6)) {
            S318_WALK(0x9F, 0xB00000, 0xD00000, 0x281);
        } else {
            x = s318_free_x();
            y = s318_free_y();
            S318_WALK(0x9F, CELL_POS(x), CELL_POS(y), 0x281);
        }
    } else {
        if (x002_flag_test(0x282))
            return 0;
        if (!(s16)s318_cell_free(6, 5)) {
            s318_free_x();
            s318_free_y();
        }
        S318_WALK(0xA0, 0xD00000, 0xB00000, 0x282);
    }
    return 0;
}

/* 1 when no living unit of the current front (force members, then units 0x80-0xBB) stands on cell (x, y) */
ORIG(0x0605E9D0) s32 s318_cell_free(s16 x, s16 y)
{
    s16 list[62];
    s32 n;
    s16 k, id;

    n = x002_force_list(3, list);
    for (k = 0; k < n; k++) {
        id = list[k];
        if (S318_HP(x002_get_unit_record(id)) > 0
            && ((u8 *)x002_get_unit_record(id))[0x98] == S318_GS[0x101]
            && ((u8 *)x002_get_unit_record(id))[0x7C] == x
            && ((u8 *)x002_get_unit_record(id))[0x7E] == y)
            return 0;
    }
    for (k = 0, id = 0x80; k <= 59; k++, id++) {
        if (S318_HP(x002_get_unit_record(id)) > 0
            && ((u8 *)x002_get_unit_record(id))[0x98] == S318_GS[0x101]
            && ((u8 *)x002_get_unit_record(id))[0x7C] == x
            && ((u8 *)x002_get_unit_record(id))[0x7E] == y)
            return 0;
    }
    return 1;
}

/* cells the free-cell search passes over */
#define S318_SKIP(x, y)  (((x) == 6 && ((y) == 6 || (y) == 8)) || (((x) == 7 || (x) == 9) && (y) == 12))

/* the column of the first free cell, rows 5-12, columns 2-8 (9 when none is) */
ORIG(0x0605EAE8) __attribute__((optimize("no-bit-tests"))) s32 s318_free_x(void)
{
    s16 x, y;

    for (y = 5; y <= 12; y++)
        for (x = 2; x <= 8; x++)
            if (!S318_SKIP(x, y) && (s16)s318_cell_free(x, y))
                return x;
    return x;
}

/* its row (13 when none is) */
ORIG(0x0605EB60) __attribute__((optimize("no-bit-tests"))) s32 s318_free_y(void)
{
    s16 x, y;

    for (y = 5; y <= 12; y++)
        for (x = 2; x <= 8; x++)
            if (!S318_SKIP(x, y) && (s16)s318_cell_free(x, y))
                return y;
    return y;
}

/* flag 0x11A, sound 0xF0 */
ORIG(0x0605EBD8) s32 s318_sound(void)
{
    x002_flag_set(0x11A);
    s1st_sound_cmd(0xF0);
    return 0;
}

/* the leader says message 0x9E0 */
ORIG(0x0605EC0C) s32 s318_leader_says(void)
{
    x002_cutscene_begin();
    S318_MSG = 0x9E0;
    x022_say(60, S318_PFLAGS);
    x002_cutscene_end();
    return 0;
}

/* the light and palette darkened (-16, -7, -2), a gradient table made (32 steps of 4 colours), flag 0x111 pulsed
 * for a frame */
ORIG(0x0605EC4C) s32 s318_dusk(void)
{
    s32 i, j, v;
    u16 c;

    x006_light_tint(-16, -7, -2);
    sc_palette_shift(-16, -7, -2);
    for (i = 0; i <= 31; i++) {
        v = i / 2;
        c = ((v + 6) & 31) << 10 | ((v + 2) & 31) << 5 | (v & 31);
        for (j = 0; j <= 3; j++)
            S318_GRADIENT[i * 4 + j] = c;
    }
    x002_flag_set(0x111);
    s1st_wait_frames(1);
    x002_flag_clear(0x111);
    return 0;
}

/* the scene's objects set up: the map header, its scenery table (the copy at 0x060A0000 when the header has bit 1
 * and not bit 7, else in place), the object lists, the map hooks, the props and the scenery tags */
ORIG(0x0605FD7C) void s318_scene_init(void)
{
    u8 *hdr = (u8 *)MEM32(MEM32(0x00290000));
    s8 b;

    S318_MAP_HEADER = (u32)hdr;
    b = hdr[0];
    if ((b & 2) && !(b & 0x80)) {
        S318_SCENERY = 0x060A000C;
        S318_SCENERY_COUNT = MEM16(0x060A0008);
    } else {
        S318_SCENERY = 0x0029210C;
        S318_SCENERY_COUNT = MEM16(0x00292108);
    }
    sc_mobjs_init();
    sc_lists_start(S318_LISTS);
    x006_set_hooks(S318_HOOKS);
    sc_props_init2();
    sc_scenery_tags((s8)MEM16(MEM32(S318_MAP_HEADER + 12) + 12));
}

/* the AI hook for a unit: 0x80/0x9F/0xA0 decide whether flag 0x2F0 is due (8 of monsters 0x81-0x8C down, or one of
 * 0x81-0x84) and fill the answer (99); 0x81-0x84 wake when two of 0x85-0x87 fell or 3 rounds after flags 0x250/0x25C;
 * 7, 8, 0x85 a round after them; 0x88-0x8A with flag 0x25C or 0x8B and 0x8C down */
ORIG(0x060607AC) s32 s318_ai(s16 unit, s32 a1, s32 a2, s16 *out, s16 *out2)
{
    s16 k, n, n4;

    if (unit == 7 || unit == 8 || unit == 0x85) {
        if (x002_flag_test(0x250)
            && S318_GS[0x11F] - (s16)x002_flagbyte_get(0x2E0) > 0)
            x012_unit_set_ai_mode(unit, 1);
        if (!x002_flag_test(0x25C))
            return 0;
        if (S318_GS[0x11F] - (s16)x002_flagbyte_get(0x2E8) > 0)
            x012_unit_set_ai_mode(unit, 1);
        return 0;
    }
    if (unit == 0x80 || unit == 0x9F || unit == 0xA0) {
        if (x002_flag_test(0x2F0))
            return 0;
        n = n4 = 0;
        for (k = 1; k <= 12; k++)
            if (S318_HP(x002_get_unit_record(k + 0x80)) <= 0) {
                n++;
                if ((u16)(k - 1) <= 3)
                    n4++;
            }
        if (n > 7 || n4 > 0)
            x002_flag_set(0x2F0);
        out[0] = 99;
        out[3] = 0;
        out[4] = -1;
        out2[0] = -1;
        out2[1] = -1;
        return 1;
    }
    if (unit >= 0x81 && unit <= 0x84) {
        n = 0;
        for (k = 5; k <= 7; k++)
            if (S318_HP(x002_get_unit_record(k + 0x80)) <= 0)
                n++;
        if (n > 1)
            x012_unit_set_ai_mode(unit, 1);
        if (x002_flag_test(0x250)
            && S318_GS[0x11F] - (s16)x002_flagbyte_get(0x2E0) > 3)
            x012_unit_set_ai_mode(unit, 1);
        if (!x002_flag_test(0x25C))
            return 0;
        if (S318_GS[0x11F] - (s16)x002_flagbyte_get(0x2E8) > 3)
            x012_unit_set_ai_mode(unit, 1);
        return 0;
    }
    if (unit >= 0x88 && unit <= 0x8A) {
        if (x002_flag_test(0x25C))
            x012_unit_set_ai_mode(unit, 1);
        if (S318_HP(x002_get_unit_record(0x8B)) > 0)
            return 0;
        if (S318_HP(x002_get_unit_record(0x8C)) > 0)
            return 0;
        x012_unit_set_ai_mode(unit, 1);
        return 0;
    }
    return 0;
}

/* whether a monster of 0x8D-0x95 on the field acts: 0x8D-0x8F with flag 0x250 or after round 9 when X012 33 says
 * so, 0x90-0x91 while 0x8D's +1 is set and it is off the field, 0x94-0x95 with flag 0x251/0x252 or after round 6 */
ORIG(0x06060A60) __attribute__((optimize("no-tree-switch-conversion"))) s32 s318_acts(s16 unit)
{
    u8 *rec;

    if (((u8 *)x002_get_unit_record(unit))[0x98] <= 127)
        return 0;
    switch (unit) {
    case 0x8D:
    case 0x8E:
    case 0x8F:
        if (x002_flag_test(0x250))
            return 1;
        if (S318_GS[0x11F] <= 9)
            return 0;
        break;
    case 0x90:
    case 0x91:
        rec = (u8 *)x002_get_unit_record(0x8D);
        if (rec[0x98] > 127)
            return 0;
        return rec[1] != 0;
    case 0x94:
    case 0x95:
        if (x002_flag_test(0x251))
            return 1;
        if (x002_flag_test(0x252))
            return 1;
        if (S318_GS[0x11F] <= 6)
            return 0;
        break;
    default:
        return 0;
    }
    return (s16)x012_AI(13, 0, 0, 0, 0) != 0;
}

/* the rounds flags 0x250 and 0x25C were first seen in (flag bytes 0x2E0, 0x2E8) */
ORIG(0x06060B90) s32 s318_note_rounds(void)
{
    if (!x002_flagbyte_get(0x2E0) && x002_flag_test(0x250))
        x002_flagbyte_set(0x2E0, S318_GS[0x11F]);
    if (!x002_flagbyte_get(0x2E8) && x002_flag_test(0x25C))
        x002_flagbyte_set(0x2E8, S318_GS[0x11F]);
    return 0;
}

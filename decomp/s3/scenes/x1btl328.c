/* X1BTL328.BIN: the scene's own code (S3 battle scene; tools/decomp/scenes.py).
 *
 * A battle on three fronts (GS+0x101): front 1 against 0x80's force, front 2 against 0x96's, front 3 the fortress
 * of 0xAE and 0xAF with the boss 0xB0 behind a cannon. Each front counts its rounds in a flag byte (0x2C0, 0x2C8,
 * 0x2D0). Fronts 1 and 2 are won when all of their group is down after the right number of rounds and the region
 * is held; their survivors (flags 0xC26 + id, 0xC50 + id) then charge the fortress on front 3 (cutscenes, flags 0xC1E,
 * 0xC21 / 0xC23, 0xC24). On front 3 0xAE and 0xAF fall (0xC2B, 0xC2C), the cannon fires each round (0xC35-0xC3F) and
 * the fronts end with a fade (0xCB2, 0xCB5, 0xC2F; scene 0x97-0x99). Reinforcements arrive at fixed cells.
 * In battle the calls at 0x06070000 are X012's; inside a cutscene bracket (X002 68/69) they are X022's. */
#include "scene.h"

#define B8_GS               ((u8 *)MEM32(0x0602A054))   /* the game state: +0x10 scene, +0x12 entry, +0x101 front */
#define B8_FRONT            B8_GS[0x101]
#define B8_GS_IDS(i)        (*(s16 *)(B8_GS + 44 + 2 * (i)))   /* the battle's unit list (-1 ends) */
#define B8_FIELD            ((u8 *)MEM32(0x0602A06C))   /* X002's field words: +4 the exit request */
#define B8_SAY_MSG          MEM32(0x06023B04)           /* X022's message base for say */
#define B8_FADE_A           MEM32(0x06023AF0)           /* the scene system's fade block */
#define B8_FADE_B           MEM32(0x06023AF4)
#define B8_CAM_BLOCK        ((u8 *)MEM32(0x0603CA80))   /* X005's camera block (export 32) */
#define B8_CAM_PITCH        (*(s16 *)(B8_CAM_BLOCK + 2))
#define B8_CAM_ZOOM         (*(s16 *)(B8_CAM_BLOCK + 20))
#define B8_CAM_ANGLES       ((s16 *)MEM32(0x0603CA20))  /* X005 export 24 (data): pitch, yaw, roll */
#define B8_ATTR             ((u16 *)0x060B6000)         /* the attribute map */
#define B8_COST             ((u16 *)0x060BA000)         /* the cost map */
#define B8_SGL_BUSY         MEM8(0x060FFC13)

#define b8_flag_test        CALLF(0x0602A090, s32, (s32))
#define b8_flag_set         CALLF(0x0602A09C, s32, (s32))
#define b8_flag_clear       CALLF(0x0602A0A8, s32, (s32))
#define b8_flagbyte_get     CALLF(0x0602A0C0, s32, (s32))
#define b8_flagbyte_set     CALLF(0x0602A0CC, s32, (s32, s32))
#define b8_unit_record      CALLF(0x0602A084, u8 *, (s32))
#define b8_unit_recalc      CALLF(0x0602A1B0, s32, (s32))
#define b8_cut_begin        CALLF(0x0602A330, s32, (void))
#define b8_cut_end          CALLF(0x0602A33C, s32, (void))
#define b8_set_scenario     CALLF(0x0602A3E4, s32, (s32))     /* X002 83 */
#define b8_fade_to_black    CALLF(FN1ST(0x0601423C), s32, (u32, u32))
#define b8_fade_wait        CALLF(FN1ST(0x06014090), s32, (void))
#define b8_task_add         CALLF(FN1ST(0x06010C64), s32, (u32, s32))
#define b8_task_remove      CALLF(FN1ST(0x06010D14), s32, (u32))
#define b8_text_cell        CALLF(FN1ST(0x06013C7C), s32, (s32, s32))
#define b8_hex_cells        CALLF(FN1ST(0x0600D2B4), void, (s32, s32))    /* eight hex digits into text cells (value, cell) */
#define b8_print_cells      CALLF(FN1ST(0x0600D298), void, (const char *, s32))   /* a string into text cells */
#define b8_camera_shake     CALLF(0x0603CAB0, s32, (s32, s32))     /* X005 export 36 */
#define b8_camera_bounds    CALLF(0x0603C9A8, s32, (u16 *))        /* X005 export 14 */
#define b8_player_bounds    CALLF(0x0603C9B4, s32, (u16 *))        /* X005 export 15 */
#define b8_stream_invalidate CALLF(0x06043DC0, void, (void))       /* X006 export 16 */
#define b8_rebuild_blocks   CALLF(0x06043DB4, void, (void))        /* X006 export 15 */
#define b8_unit_obj_free    CALLF(0x060545D8, void, (s32))         /* X007 18 */
/* X022 (in cutscenes) beyond scene.h */
#define b8_actor_sync       CALLF(0x06070480, s32, (s32))          /* X022 96: the actor's unit set on its cell */
#define b8_camrig_release   CALLF(0x0607030C, s32, (void))         /* X022 65 */
/* X012 (in battle) */
#define b8_set_ai_mode      CALLF(0x060701BC, s32, (s32, s32))     /* X012 37 */
#define b8_region_check     CALLF(0x0607018C, s32, (s32, s16 *, s16 *, s16 *, s16 *))   /* X012 33 */
#define b8_ai_move_and_act  CALLF(0x0607021C, s32, (s32, u16 *, u16 *, s16 *, s16 *, s32, s32, s32, s32, s32, s32))
#define b8_ai_strat_weapon  CALLF(0x060702DC, s32, (s32, u16 *, u16 *, s16 *, s16 *))   /* X012 61 */
#define b8_cell_taken       CALLF(0x060702B8, s32, (s32, s32, s32, s32))            /* X012 58 */
#define b8_move_range_from  CALLF(0x0607030C, s32, (s32, s32, s32, u16 *, u16 *, s32, s32))   /* X012 65 */
#define b8_best_ring_cell   CALLF(0x06070300, s32, (s32, s32, s32, s32, s32, s16 *, s16 *, u16 *, u16 *))
#define b8_region_update    CALLF(0x06070330, s32, (s32))          /* X012 68: unit_update_region_mask */
#define b8_block_hostiles   CALLF(0x06070378, s32, (u16 *, s32, s32))   /* X012 74 */

/* the scene's library code (lib_*.c) and others' */
#define b8_join_ask         CALLF(FN(0x0606241C), s32, (s32))          /* sc_join_ask */
#define b8_join_try         CALLF(FN(0x06062720), s32, (s32, s32, s32, s32, s32, s32))   /* inside sc_join_ask's code */
#define b8_units_reset      CALLF(FN(0x06062808), void, (void))        /* lib_scn07.c: sc_units_reset */
#define b8_cannon_shake     CALLF(FN(0x06060408), void, (void))        /* lib_scn07.c: sc_cannon_shake */
#define b8_obj_script       CALLF(FN(0x06061F8C), void, (s32, u32))    /* sc_obj_script */
#define b8_scenery_attr     CALLF(FN(0x06061D58), void, (s32, s32, s32, u32))   /* sc_scenery_attr */
#define b8_effect_pair      CALLF(FN(0x06063A0C), void, (s32, s32, s32))   /* sc_effect_pair */
#define b8_map_tiles_set    CALLF(FN(0x060628E4), void, (const s16 *)) /* sc_map_tiles_set */
#define b8_act_wait         CALLF(FN(0x0606333C), void, (s16 *, s16 *))    /* sc_act_wait */
#define b8_units_in_rect    CALLF(FN(0x06063700), s32, (s32, s32, s32, s32, s32, s16 *, u8 *, s32, s32, s32))
#define b8_unit_home        CALLF(FN(0x060639D4), void, (s32, s16 *, s16 *))   /* sc_unit_home */
#define b8_attr_unblock     CALLF(FN(0x0606380C), void, (u16 *, s32, s32))
#define b8_attr_rect_unblock CALLF(FN(0x06063848), void, (u16 *, s32, s32, s32, s32))
#define b8_attr_rect_block  CALLF(FN(0x060638C0), void, (u16 *, s32, s32, s32, s32))
#define b8_nop2             CALLF(FN(0x06063104), void, (s32, u16 *, s32))  /* sc_nop: front 2's move-range hook */
#define b8_nop3             CALLF(FN(0x06063338), void, (s32, u16 *, s32))  /* sc_nop: front 3's */
#define b8_cannon_mode      CALLF(FN(0x06060B1C), void, (s32))         /* the cannon's sprite (0 off, 1 on) */
#define b8_fort_setup       CALLF(FN(0x06060C58), void, (void))
#define B8_CANNON_TASK      FN(0x06060AB8)                   /* the cannon's task */
#define B8_GLOW_TASK        FN(0x06060CB0)
#define B8_COLOURS_TASK     FN(0x06060D9C)                   /* sc_colours_put */

/* data */
#define B8_CANNON_STATE     MEMS8(0x06067944)            /* 1 firing, -2 stopping, -1 off */
#define B8_CAM_EYE          (*(u8 **)0x06067950)         /* the camera rig's two actors (61, 62) */
#define B8_CAM_AT           (*(u8 **)0x06067934)
#define B8_MAP_HEADER       (*(u8 **)0x06067968)
#define B8_TILES            (*(u8 **)0x06067964)         /* the map's scenery records, 60 bytes each */
#define B8_TILE_COUNT       MEMS16(0x06067960)
#define B8_GLOW             MEMS32(0x0606793C)
#define B8_ARRIVE_IDS       ((s16 *)0x06064324)          /* 10 reinforcements */
#define B8_ARRIVE_CELLS     ((s16 *)0x06064338)          /* their cells (x, y) */
#define B8_SLOTS            (*(u8 **)0x06067430)         /* header word 3: the placement data (+8 the slots) */
#define B8_TILES_GATE1      ((s16 *)0x060640EC)          /* map tiles {value, x, y}: the gate lowered */
#define B8_TILES_GATE2      ((s16 *)0x06064100)
#define B8_SCR_CANNON       0x06064118                   /* object scripts */
#define B8_SCR_CANNON_OFF   0x06063D84
#define B8_SCR_CHARGE1A     0x06063D84
#define B8_SCR_CHARGE1B     0x06063D98
#define B8_SCR_CHARGE2      0x06063E1C
#define B8_SCR_RUN1         0x06063EA0
#define B8_SCR_RUN2         0x06063F38
#define B8_SCR_RUN3         0x06063FE4
#define B8_SCR_RUN4         0x06064054
#define B8_STR_FALSE        ((const char *)0x060634B4)   /* "FALSE" */

#define FLAG_DEBUG          0x11E

void flags_clear(void);
void front1_win_cut(void);
void front2_win_cut(void);
void charge1_cut(void);
void charge2_cut(void);
void actor_place(s32 u);
void fall_af_cut(void);
void fall_ae_cut(void);
void fall_af_last_cut(void);
void fall_ae_last_cut(void);
void cannon1_cut(void);
void cannon2_cut(void);
void cannon3_cut(void);
void cannon4_cut(void);
void gate_blast(void);
void front1_intro(void);
void front2_intro(void);
void gate_lower(void);
void camera_bounds(void);
void scenery_tag20_attr(s32 mode, s32 rec, s32 field, u32 val);
s32 ai_front1(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *path);
void move_area_front1(s32 unit, u16 *attr, s32 phase);
s32 ai_front2(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *path);
s32 ai_front3(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *path);
s32 unit_to_reserve(s32 unit);
s32 reinforce_place(s32 unit);
s32 front1_won(void);
s32 front2_won(void);

/* header slot 4: every unit's battle state reset, flag 0x22D */
ORIG(0x0605E21C) s32 battle_start(void)
{
    b8_units_reset();
    b8_flag_set(0x22D);
    return 0;
}

/* a front's round counter (a flag byte) raised, at most 0xFF */
#define ROUND_COUNT(fb, dbg)                                                                                        \
    do {                                                                                                            \
        s32 n_ = (s16)(b8_flagbyte_get(fb) + 1);                                                                    \
        if (n_ > 0xFF)                                                                                              \
            n_ = 0xFF;                                                                                              \
        if (dbg && b8_flag_test(FLAG_DEBUG)) {                                                                      \
            s32 c_ = b8_text_cell(10, 10);                                                                          \
            b8_hex_cells(n_, c_);                                                                                   \
            s1st_wait_frames(10);                                                                                   \
        }                                                                                                           \
        b8_flagbyte_set(fb, (u8)n_);                                                                                \
    } while (0)

/* a front-3 charge's start: when its front was won (won flag) and the other's charge didn't start, the cutscene */
#define CHARGE_START(won, done, other, cut)                                                                         \
    if (b8_flag_test(won) && !b8_flag_test(done) && !b8_flag_test(other)) {                                         \
        cut();                                                                                                      \
        b8_flag_set(done);                                                                                          \
    }

/* header slot 6, each round (flag 0x114): the front's round counted; front 1 and 2's intro once (0xC33, 0xC34, while
 * the other front is still on); front 3: the cannon's shots (0xC25, 0xC26 after the fronts 0xCB2, 0xCB5), and while
 * the cannon is loaded (0xC35) its count 0xC36-0xC39, 0xC3F, each round one more, then it fires and starts again */
ORIG(0x0605E240) s32 round_hook(void)
{
    if (b8_flag_test(0x114)) {
        if (B8_FRONT == 1)
            ROUND_COUNT(0x2C0, 1);
        else if (B8_FRONT == 2)
            ROUND_COUNT(0x2C8, 0);
        else if (B8_FRONT == 3)
            ROUND_COUNT(0x2D0, 0);
    }
    if (B8_FRONT == 1) {
        if (!b8_flag_test(0xCB5) || b8_flag_test(0xCB2) || b8_flag_test(0xC33))
            return 0;
        front1_intro();
        b8_flag_set(0xC33);
        return 0;
    }
    if (B8_FRONT == 2) {
        if (!b8_flag_test(0xCB2) || b8_flag_test(0xCB5) || b8_flag_test(0xC34))
            return 0;
        front2_intro();
        b8_flag_set(0xC34);
        return 0;
    }
    if (B8_FRONT != 3)
        return 0;
    if (b8_flag_test(0xCB2) && !b8_flag_test(0xC25) && !b8_flag_test(0xC26)) {
        cannon1_cut();
        b8_flag_set(0xC25);
    }
    if (b8_flag_test(0xCB2) && !b8_flag_test(0xC25) && b8_flag_test(0xC26)) {
        cannon3_cut();
        b8_flag_set(0xC25);
    }
    if (b8_flag_test(0xCB5) && !b8_flag_test(0xC26) && !b8_flag_test(0xC25)) {
        cannon2_cut();
        b8_flag_set(0xC26);
    }
    if (b8_flag_test(0xCB5) && !b8_flag_test(0xC26) && b8_flag_test(0xC25)) {
        cannon4_cut();
        b8_flag_set(0xC26);
    }
    if (!b8_flag_test(0xC35) || !b8_flag_test(0x114))
        return 0;
    if (!b8_flag_test(0xC36)) {
        b8_flag_set(0xC36);
        return 0;
    }
    if (!b8_flag_test(0xC37)) {
        b8_flag_set(0xC37);
        return 0;
    }
    if (!b8_flag_test(0xC38)) {
        b8_flag_set(0xC38);
        return 0;
    }
    if (!b8_flag_test(0xC39)) {
        b8_flag_set(0xC39);
        return 0;
    }
    if (!b8_flag_test(0xC3F)) {
        b8_flag_set(0xC3F);
        return 0;
    }
    b8_flag_clear(0xC36);
    b8_flag_clear(0xC37);
    b8_flag_clear(0xC38);
    b8_flag_clear(0xC39);
    b8_flag_clear(0xC3F);
    b8_flag_clear(0xC35);
    B8_CANNON_STATE = -2;
    b8_cannon_mode(1);
    s1st_sound_cmd(0x284);
    B8_CANNON_STATE = 1;
    b8_task_add(B8_CANNON_TASK, 0x100);
    b8_obj_script(0x4000, B8_SCR_CANNON);
    return 0;
}

/* a front ends: fade out (sound 0xF0), its flag and 0x10B, the exit request (999) to scene `scene`, entry `entry`;
 * 61 */
#define FRONT_END(flag, scene, entry)                                                                               \
    do {                                                                                                            \
        b8_cut_begin();                                                                                             \
        b8_fade_to_black(B8_FADE_A, B8_FADE_B);                                                                     \
        b8_fade_wait();                                                                                             \
        s1st_sound_cmd(0xF0);                                                                                       \
        b8_flag_set(flag);                                                                                          \
        b8_flag_set(0x10B);                                                                                         \
        MEM32(B8_FIELD + 4) = 999;                                                                                  \
        *(s16 *)(B8_GS + 0x10) = scene;                                                                             \
        *(s16 *)(B8_GS + 0x12) = entry;                                                                             \
        b8_cut_end();                                                                                               \
        return 61;                                                                                                  \
    } while (0)

/* header slot 8, after an action by `who`: a defeated monster may ask to join. Front 1 or 2 won: its survivors kept
 * (flags) and their charge; its leader (0x80, 0x96) down: the front ends. Front 3: 0xAE or 0xAF falling (the last
 * one ends the front unless both cannon shots were fired: 1); the boss (0xB0) reached by a unit: the cannon stops
 * (0xC35) */
ORIG(0x0605E590) s32 after_action(s32 who)
{
    s32 u;

    b8_join_ask(who);
    if (B8_FRONT == 1) {
        if (front1_won() == 1) {
            for (u = 0x91; u <= 0x95; u++)
                if (*(s16 *)(b8_unit_record(u) + 0x82) > 0)
                    b8_flag_set(u + 0xC26);
            b8_flag_set(0xC1E);
            front1_win_cut();
        }
        if (b8_flag_test(0xCB2))
            return 0;
        if (*(s16 *)(b8_unit_record(0x80) + 0x82) > 0)
            return 0;
        FRONT_END(0xCB2, 0x97, 2);
    }
    if (B8_FRONT == 2) {
        if (front2_won() == 1) {
            for (u = 0xA5; u <= 0xA9; u++)
                if (*(s16 *)(b8_unit_record(u) + 0x82) > 0)
                    b8_flag_set(u + 0xC50);
            b8_flag_set(0xC21);
            front2_win_cut();
        }
        if (b8_flag_test(0xCB5))
            return 0;
        if (*(s16 *)(b8_unit_record(0x96) + 0x82) > 0)
            return 0;
        FRONT_END(0xCB5, 0x98, 2);
    }
    if (B8_FRONT != 3)
        return 0;
    if (b8_flag_test(0xC2F))
        return 0;
    if (!b8_flag_test(0xC2B) && *(s16 *)(b8_unit_record(0xAF) + 0x82) <= 0) {
        if (!b8_flag_test(0xC2C)) {
            fall_af_cut();
            b8_flag_set(0xC2B);
        } else {
            fall_af_last_cut();
            b8_flag_set(0xC2B);
            if (b8_flag_test(0xC25) && b8_flag_test(0xC26))
                return 1;
            FRONT_END(0xC2F, 0x99, 1);
        }
    }
    if (!b8_flag_test(0xC2C) && *(s16 *)(b8_unit_record(0xAE) + 0x82) <= 0) {
        if (!b8_flag_test(0xC2B)) {
            fall_ae_cut();
            b8_flag_set(0xC2C);
        } else {
            fall_ae_last_cut();
            b8_flag_set(0xC2C);
            if (b8_flag_test(0xC25) && b8_flag_test(0xC26))
                return 1;
            FRONT_END(0xC2F, 0x99, 1);
        }
    }
    if (b8_flag_test(0xC35))
        return 0;
    if (b8_join_try(who, -1, 1, 9, -1, 0xB0)) {
        b8_flag_set(0xC35);
        s1st_sound_cmd(0xFB);
        b8_obj_script(0x4000, B8_SCR_CANNON_OFF);
        b8_task_remove(B8_CANNON_TASK);
        B8_CANNON_STATE = -2;
        b8_cannon_mode(0);
        B8_CANNON_STATE = -1;
    }
    return 0;
}

/* header slots 9-11 (the battle's ends): the scenario set (3 or 1; on 1 the units reset), the battle's flags cleared */
ORIG(0x0605E9AC) s32 end_scenario3(void)
{
    b8_set_scenario(3);
    flags_clear();
    return 0;
}

ORIG(0x0605E9C8) s32 end_scenario1(void)
{
    b8_set_scenario(1);
    b8_units_reset();
    flags_clear();
    return 0;
}

ORIG(0x0605E9F0) s32 end_scenario1b(void)
{
    b8_set_scenario(1);
    b8_units_reset();
    flags_clear();
    return 0;
}

/* header slot 14: the closing words by front (flag 0x137): front 1 0xA47 within 5 rounds, else 0xA48 or (won)
 * 0xA49; front 2 0xA4A within 3 rounds, else 0xA4B or (won) 0xA4C; front 3 0xA4D */
ORIG(0x0605EA20) s32 battle_end_words(void)
{
    b8_flag_set(0x137);
    b8_cut_begin();
    if (B8_FRONT == 1) {
        if ((s16)b8_flagbyte_get(0x2C0) <= 5)
            B8_SAY_MSG = 0xA47;
        else if (b8_flag_test(0xC1E))
            B8_SAY_MSG = 0xA49;
        else
            B8_SAY_MSG = 0xA48;
    } else if (B8_FRONT == 2) {
        if ((s16)b8_flagbyte_get(0x2C8) <= 3)
            B8_SAY_MSG = 0xA4A;
        else if (b8_flag_test(0xC21))
            B8_SAY_MSG = 0xA4C;
        else
            B8_SAY_MSG = 0xA4B;
    } else {
        B8_SAY_MSG = 0xA4D;
    }
    x022_say(60, 0x80);
    b8_cut_end();
    return 0;
}

/* header slot 16 (the battle shown): the camera's bounds, the map rebuilt; the front's music (fronts 1, 2 after a
 * stop; front 3: the gate, the fortress's scenery, the cannon running or still, its glow and colours); flag 0x22D
 * cleared once two fronts have ended */
ORIG(0x0605EB14) s32 battle_show(void)
{
    s8 n;

    camera_bounds();
    b8_stream_invalidate();
    b8_rebuild_blocks();
    s1st_wait_frames(30);
    if (B8_FRONT == 1) {
        s1st_sound_cmd(0xFB);
        s1st_wait_frames(2);
        s1st_sound_cmd(66);
    } else if (B8_FRONT == 2) {
        s1st_sound_cmd(0xFB);
        s1st_wait_frames(2);
        s1st_sound_cmd(67);
    } else {
        s1st_sound_cmd(68);
        gate_lower();
        b8_fort_setup();
        b8_scenery_attr(1, 8, 2, 8);
        scenery_tag20_attr(0, 8, 2, 8);
        scenery_tag20_attr(1, 8, 4, 4);
        scenery_tag20_attr(1, 8, 6, (u16)(B8_GLOW / 8));
        if (!b8_flag_test(0xC35)) {
            s1st_sound_cmd(0x284);
            b8_task_add(B8_CANNON_TASK, 0x100);
            B8_CANNON_STATE = 1;
        } else {
            B8_CANNON_STATE = -1;
            b8_obj_script(0x4000, B8_SCR_CANNON_OFF);
        }
        b8_task_add(B8_GLOW_TASK, 0x100);
        b8_task_add(B8_COLOURS_TASK, 0);
    }
    n = 0;
    if (b8_flag_test(0xCB2))
        n = 1;
    if (b8_flag_test(0xCB5))
        n++;
    if (b8_flag_test(0xC2F))
        n++;
    if (n > 1)
        b8_flag_clear(0x22D);
    return 0;
}

/* header slot 17, the cutscene hook: on front 3 at 1, front 1's survivors charge (once, 0xC23) or front 2's (0xC24);
 * 1 when one ran */
ORIG(0x0605ECAC) s32 cut_hook(s32 k)
{
    if (B8_FRONT != 3)
        return 0;
    if (k != 1)
        return 0;
    if (!b8_flag_test(0xC23) && b8_flag_test(0xC1E)) {
        charge1_cut();
        b8_flag_set(0xC23);
        return 1;
    }
    if (b8_flag_test(0xC24) || !b8_flag_test(0xC21))
        return 0;
    charge2_cut();
    b8_flag_set(0xC24);
    return 1;
}

/* every flag of the battle cleared */
ORIG(0x0605ED3C) void flags_clear(void)
{
    b8_flag_clear(0xCB1);
    b8_flag_clear(0xCB2);
    b8_flag_clear(0xCB4);
    b8_flag_clear(0xCB5);
    b8_flag_clear(0xCB7);
    b8_flag_clear(0xCB8);
    b8_flag_clear(0xCB9);
    b8_flag_clear(0xCBA);
    b8_flag_clear(0xCBB);
    b8_flag_clear(0xCF5);
    b8_flag_clear(0xCF6);
    b8_flag_clear(0xCF7);
    b8_flag_clear(0xCF8);
    b8_flag_clear(0xCF9);
    b8_flag_clear(0xC1E);
    b8_flag_clear(0xC21);
    b8_flag_clear(0xC23);
    b8_flag_clear(0xC24);
    b8_flag_clear(0xC25);
    b8_flag_clear(0xC26);
    b8_flag_clear(0xC2B);
    b8_flag_clear(0xC2C);
    b8_flag_clear(0xC2F);
    b8_flag_clear(0xC33);
    b8_flag_clear(0xC34);
    b8_flag_clear(0xC35);
    b8_flag_clear(0xC36);
    b8_flag_clear(0xC37);
    b8_flag_clear(0xC38);
    b8_flag_clear(0xC39);
    b8_flag_clear(0xC3F);
    b8_flag_clear(0xC54);
}

/* front 1 won: 0x80 speaks (messages from 0x995), its survivors 0x91-0x95 bob, turn to it and run off; 0 speaks;
 * the survivors go to reserve */
ORIG(0x0605EE4C) void front1_win_cut(void)
{
    u32 u;

    b8_cut_begin();
    B8_SAY_MSG = 0x995;
    x022_say(0x80, 0x80);
    x022_wait(10);
    B8_CAM_ZOOM = 0x3000;
    x022_camera_set_speed(0x180000, 0xC0000);
    B8_CAM_PITCH = 0xF000;
    x022_camera_follow(0x80, 1);
    x022_camera_wait();
    x022_wait(30);
    x022_actor_boing(0x80, 2);
    x022_actor_wait_script(0x80);
    x022_wait(10);
    x022_say(0x80, 0x80);
    x022_wait(10);
    x022_actor_boing(0x80, 1);
    x022_actor_wait_script(0x80);
    x022_say(0x80, 0x80);
    x022_wait(10);
    ((u8 *)x022_camera_obj())[93] = 0;
    B8_CAM_PITCH = 0x2600;
    x022_camera_move(0x3080000, 0xFF2E0000, 0x5080000, 1);
    x022_camera_wait();
    x022_wait(30);
    for (u = 0x91; u <= 0x95; u = (u8)(u + 1))
        if (b8_flag_test(u + 0xC26)) {
            x022_actor_boing(u, 1);
            x022_actor_wait_script(u);
            x022_actor_turn_toward(u, 0x80);
        }
    x022_wait(20);
    s1st_sound_cmd(0x275);
    for (u = 0x91; u <= 0x95; u = (u8)(u + 1))
        if (b8_flag_test(u + 0xC26)) {
            x022_actor_run_script(u, B8_SCR_CHARGE1A);
            x022_wait(15);
            x022_actor_run_script(u, B8_SCR_CHARGE1B);
        }
    x022_actor_wait_script(u - 1);
    x022_wait(30);
    x022_say(0, 0x80);
    B8_CAM_PITCH = 0x1000;
    x022_camera_follow(0x80, 1);
    x022_camera_wait();
    x022_wait(10);
    x022_say(0x80, 0x80);
    x022_wait(10);
    for (u = 0x91; u <= 0x95; u = (u8)(u + 1))
        if (b8_flag_test(u + 0xC26))
            unit_to_reserve(u);
    b8_cut_end();
}

/* front 2 won: 0x96 speaks (messages from 0x9C8), its survivors 0xA5-0xA9 bob and run off; 20 and 0x96 speak; the
 * survivors go to reserve */
ORIG(0x0605F06C) void front2_win_cut(void)
{
    u32 u;

    b8_cut_begin();
    B8_SAY_MSG = 0x9C8;
    x022_say(0x96, 0x80);
    x022_wait(10);
    B8_CAM_ZOOM = 0x3000;
    x022_camera_set_speed(0x180000, 0xC0000);
    B8_CAM_PITCH = 0x1000;
    x022_camera_follow(0x96, 1);
    x022_camera_wait();
    x022_wait(30);
    x022_actor_boing(0x96, 2);
    x022_actor_wait_script(0x96);
    x022_wait(10);
    x022_say(0x96, 0x80);
    x022_wait(10);
    x022_actor_turn_to(0x96, -0x6000);
    x022_say(0x96, 0x80);
    x022_wait(10);
    x022_actor_boing(0x96, 2);
    x022_actor_wait_script(0x96);
    x022_say(0x96, 0x80);
    x022_wait(10);
    ((u8 *)x022_camera_obj())[93] = 0;
    B8_CAM_PITCH = -0x3110;
    x022_camera_move(0x50D0000, 0xFF3D0000, 0x4FB0000, 1);
    x022_camera_wait();
    x022_wait(30);
    s1st_sound_cmd(0x275);
    for (u = 0xA5; u <= 0xA9; u = (u8)(u + 1))
        if (b8_flag_test(u + 0xC50))
            x022_actor_boing(u, 2);
    x022_wait(10);
    for (u = 0xA5; u <= 0xA9; u = (u8)(u + 1))
        if (b8_flag_test(u + 0xC50))
            x022_actor_run_script(u, B8_SCR_CHARGE2);
    x022_actor_wait_script(u - 1);
    x022_wait(30);
    x022_say(20, 0x80);
    x022_wait(10);
    B8_CAM_PITCH = 0xF000;
    x022_actor_boing(0x96, 2);
    x022_actor_wait_script(0x96);
    x022_actor_turn_to(0x96, -0x8000);
    x022_say(0x96, 0x80);
    x022_wait(10);
    x022_actor_boing(0x96, 2);
    x022_say(0x96, 0x80);
    x022_wait(10);
    x022_say(20, 0x80);
    x022_wait(10);
    x022_actor_boing(0x96, 1);
    x022_actor_wait_script(0x96);
    x022_say(0x96, 0x80);
    x022_wait(10);
    for (u = 0xA5; u <= 0xA9; u = (u8)(u + 1))
        if (b8_flag_test(u + 0xC50))
            unit_to_reserve(u);
    b8_cut_end();
}

/* one charger of a group: its sound, its running script, 20 frames; the last one kept */
#define CHARGE_RUN(flag, u, snd, script)                                                                            \
    if (b8_flag_test(flag)) {                                                                                       \
        s1st_sound_cmd(snd);                                                                                        \
        x022_actor_run_script(u, script);                                                                           \
        x022_wait(20);                                                                                              \
        last = u;                                                                                                   \
    }
#define CHARGE_PLACE(flag, u)                                                                                       \
    if (b8_flag_test(flag))                                                                                         \
        actor_place(u)
#define CHARGE_BOB(flag, u)                                                                                         \
    if (b8_flag_test(flag)) {                                                                                       \
        x022_actor_boing(u, 2);                                                                                     \
        x022_actor_wait_script(u);                                                                                  \
    }
/* the camera over the group, then (wait 30) */
#define CHARGE_CAMERA(pitch, x, y, z)                                                                               \
    do {                                                                                                            \
        B8_CAM_PITCH = pitch;                                                                                       \
        x022_camera_move(x, y, z, 1);                                                                               \
        x022_camera_wait();                                                                                         \
        x022_wait(30);                                                                                              \
    } while (0)

/* front 1's survivors charge onto front 3 in two groups (0x91, 0x93 and 0x92, 0x94, 0x95): each runs in, is set on
 * its cell, and bobs */
ORIG(0x0605F2CC) void charge1_cut(void)
{
    s32 last = -1;

    b8_cut_begin();
    ((u8 *)x022_camera_obj())[93] = 0;
    B8_CAM_ZOOM = 0x3000;
    x022_camera_set_speed(0x180000, 0xC0000);
    if (b8_flag_test(0xCB7) || b8_flag_test(0xCB9)) {
        CHARGE_CAMERA(-0x3380, 0x2950000, 0xFF9D0000, 0x4CE0000);
        CHARGE_RUN(0xCB7, 0x91, 0x283, B8_SCR_RUN1);
        CHARGE_RUN(0xCB9, 0x93, 0x275, B8_SCR_RUN1);
        if (last > 0)
            x022_actor_wait_script(last);
        CHARGE_PLACE(0xCB7, 0x91);
        CHARGE_PLACE(0xCB9, 0x93);
        x022_wait(20);
        CHARGE_CAMERA(0x1800, 0x3E40000, 0xFFE80000, 0x4900000);
        CHARGE_BOB(0xCB7, 0x91);
        CHARGE_BOB(0xCB9, 0x93);
    }
    x022_wait(20);
    last = -1;
    if (b8_flag_test(0xCB8) || b8_flag_test(0xCBA) || b8_flag_test(0xCBB)) {
        CHARGE_CAMERA(-0x500, 0x2120000, 0xFFB90000, 0x2FD0000);
        CHARGE_RUN(0xCB8, 0x92, 0x26E, B8_SCR_RUN2);
        CHARGE_RUN(0xCBA, 0x94, 0x26E, B8_SCR_RUN2);
        CHARGE_RUN(0xCBB, 0x95, 0x283, B8_SCR_RUN2);
        if (last > 0)
            x022_actor_wait_script(last);
        CHARGE_PLACE(0xCB8, 0x92);
        CHARGE_PLACE(0xCBA, 0x94);
        CHARGE_PLACE(0xCBB, 0x95);
        x022_wait(20);
        CHARGE_CAMERA(-0x2800, 0x36D0000, 0xFFD00000, 0x3200000);
        CHARGE_BOB(0xCB8, 0x92);
        CHARGE_BOB(0xCBA, 0x94);
        CHARGE_BOB(0xCBB, 0x95);
    }
    x022_wait(20);
    b8_cut_end();
}

/* front 2's survivors charge (0xA7, 0xA8 and 0xA5, 0xA6, 0xA9); the original bobs 0x92 for 0xA5 (flag 0xCF5) */
ORIG(0x0605F648) void charge2_cut(void)
{
    s32 last = -1;

    b8_cut_begin();
    ((u8 *)x022_camera_obj())[93] = 0;
    B8_CAM_ZOOM = 0x3000;
    x022_camera_set_speed(0x180000, 0xC0000);
    if (b8_flag_test(0xCF7) || b8_flag_test(0xCF8)) {
        CHARGE_CAMERA(0x3100, 0x53D0000, 0xFF850000, 0x42B0000);
        CHARGE_RUN(0xCF7, 0xA7, 0x275, B8_SCR_RUN3);
        CHARGE_RUN(0xCF8, 0xA8, 0x26E, B8_SCR_RUN3);
        if (last > 0)
            x022_actor_wait_script(last);
        CHARGE_PLACE(0xCF7, 0xA7);
        CHARGE_PLACE(0xCF8, 0xA8);
        x022_wait(20);
        CHARGE_CAMERA(0x0C80, 0x44E0000, 0xFFAE0000, 0x3FF0000);
        CHARGE_BOB(0xCF7, 0xA7);
        CHARGE_BOB(0xCF8, 0xA8);
    }
    x022_wait(20);
    last = -1;
    if (b8_flag_test(0xCF5) || b8_flag_test(0xCF6) || b8_flag_test(0xCF9)) {
        CHARGE_CAMERA(0x1800, 0x52A0000, 0xFF800000, 0x34E0000);
        CHARGE_RUN(0xCF5, 0xA5, 0x283, B8_SCR_RUN4);
        CHARGE_RUN(0xCF6, 0xA6, 0x275, B8_SCR_RUN4);
        CHARGE_RUN(0xCF9, 0xA9, 0x26E, B8_SCR_RUN4);
        if (last > 0)
            x022_actor_wait_script(last);
        CHARGE_PLACE(0xCF5, 0xA5);
        CHARGE_PLACE(0xCF6, 0xA6);
        CHARGE_PLACE(0xCF9, 0xA9);
        x022_wait(20);
        CHARGE_CAMERA(0x2000, 0x4890000, 0xFFA60000, 0x2770000);
        CHARGE_BOB(0xCF5, 0x92);
        CHARGE_BOB(0xCF6, 0xA6);
        CHARGE_BOB(0xCF9, 0xA9);
    }
    x022_wait(20);
    b8_cut_end();
}

/* an actor set on its unit's cell (x, y x 32 + 16) with its facing (+0x80), and its unit synced */
ORIG(0x0605F9C8) void actor_place(s32 u)
{
    u8 *rec = b8_unit_record(u);
    u8 *a = (u8 *)x022_actor_get(u);

    *(s16 *)(a + 8) = *(s16 *)(rec + 0x80);
    x022_actor_set_pos(u, (rec[0x7C] * 32 + 16) << 16, (rec[0x7E] * 32 + 16) << 16);
    b8_actor_sync(u);
}

/* one of the fortress's two (a) falls: its lines, it vanishes (sound 0x223) and leaves the field */
#define FALL_LINES(a, msg, yaw, b1, w1, b2, w2, w3, w4, w5)                                                        \
    do {                                                                                                            \
        s1st_sound_cmd(0xF0);                                                                                       \
        s1st_wait_frames(3);                                                                                        \
        b8_cut_begin();                                                                                             \
        x022_camera_yaw_to(yaw, 40);                                                                                \
        B8_SAY_MSG = msg;                                                                                           \
        x022_actor_boing(a, b1);                                                                                    \
        x022_actor_wait_script(a);                                                                                  \
        x022_wait(w1);                                                                                              \
        if (b2) {                                                                                                   \
            x022_actor_boing(a, b2);                                                                                \
            x022_actor_wait_script(a);                                                                              \
            x022_wait(w2);                                                                                          \
        }                                                                                                           \
        x022_say(a, 0x80);                                                                                          \
        x022_wait(w3);                                                                                              \
        x022_actor_boing(a, 2);                                                                                     \
        x022_actor_wait_script(a);                                                                                  \
        x022_wait(w4);                                                                                              \
        x022_say(a, 0x80);                                                                                          \
        x022_wait(w5);                                                                                              \
        x022_actor_boing(a, 2);                                                                                     \
        x022_actor_wait_script(a);                                                                                  \
        x022_wait(w4);                                                                                              \
        x022_say(a, 0x80);                                                                                          \
        s1st_sound_cmd(0x223);                                                                                      \
        x022_actor_vanish_fx(a);                                                                                    \
        b8_actor_sync(a);                                                                                           \
        b8_unit_obj_free(a);                                                                                        \
        b8_unit_record(a)[0x99] = 0;                                                                                \
        b8_unit_record(a)[0x98] = 0;                                                                                \
        x022_wait(40);                                                                                              \
    } while (0)
/* ... and the other (b) answers */
#define FALL_ANSWER(b)                                                                                              \
    do {                                                                                                            \
        x022_camera_follow(b, 1);                                                                                   \
        x022_camera_wait();                                                                                         \
        x022_wait(30);                                                                                              \
        x022_say(b, 0x80);                                                                                          \
        x022_wait(20);                                                                                              \
        s1st_sound_cmd(68);                                                                                         \
    } while (0)

/* 0xAF falls first (messages from 0xA06), 0xAE answers */
ORIG(0x0605FA30) void fall_af_cut(void)
{
    FALL_LINES(0xAF, 0xA06, 0xFFD30000, 1, 20, 3, 15, 20, 20, 60);
    FALL_ANSWER(0xAE);
    b8_cut_end();
}

/* 0xAE falls first (messages from 0xA0A), 0xAF answers */
ORIG(0x0605FB80) void fall_ae_cut(void)
{
    FALL_LINES(0xAE, 0xA0A, 0x2D0000, 3, 10, 0, 0, 30, 10, 10);
    FALL_ANSWER(0xAF);
    b8_cut_end();
}

/* the camera rig on actors 61 (eye) and 62 (target), released to move */
#define RIG_START()                                                                                                 \
    do {                                                                                                            \
        B8_CAM_EYE = (u8 *)x022_actor_get(61);                                                                      \
        B8_CAM_AT = (u8 *)x022_actor_get(62);                                                                       \
        B8_CAM_EYE[93] = 0;                                                                                         \
        B8_CAM_AT[93] = 0;                                                                                          \
        x022_camrig_start();                                                                                        \
        x022_camrig_bind(B8_CAM_EYE, B8_CAM_AT, 0);                                                                 \
        x022_camrig_hold();                                                                                         \
        s1st_wait_frames(1);                                                                                        \
        b8_camrig_release();                                                                                        \
    } while (0)
/* eye and target glide to their places over n frames (n the fifth argument, pushed as the original does: 40 in the
 * four cannon shots, 60, 30 and 30; 26 Nov 2026: the macro dropped it and X022 69 read a stale stack word as the frames) */
#define RIG_MOVE(ex, ey, ez, tx, ty, tz, n)                                                                         \
    do {                                                                                                            \
        x022_obj_move_frames(B8_CAM_EYE, ex, ey, ez, n);                                                         \
        x022_obj_move_frames(B8_CAM_AT, tx, ty, tz, n);                                                          \
        x022_obj_wait_move(B8_CAM_AT);                                                                              \
    } while (0)
/* the cannon's shot: the rig on the gate or the wall, the blast, the lines (7 and 31; 0x80 says the face line) */
#define CANNON_SHOT(msg, ex, ey, ez, tx, ty, tz, fx, fy, fz)                                                        \
    do {                                                                                                            \
        b8_cut_begin();                                                                                             \
        B8_SAY_MSG = msg;                                                                                           \
        x022_say_face(-1, 0x80, 0xB4);                                                                              \
        RIG_START();                                                                                                \
        x022_wait(15);                                                                                              \
        RIG_MOVE(ex, ey, ez, tx, ty, tz, 40);                                                                       \
        x022_wait(40);                                                                                              \
        b8_effect_pair(fx, fy, fz);                                                                                 \
        x022_wait(40);                                                                                              \
        x022_say(7, 0x80);                                                                                          \
        x022_say_face(-1, 0x80, 0xB4);                                                                              \
        x022_wait(10);                                                                                              \
        x022_say(31, 0x80);                                                                                         \
    } while (0)

/* the cannon's first shot at the gate (messages from 0x9FC) */
ORIG(0x0605FCC4) void cannon1_cut(void)
{
    CANNON_SHOT(0x9FC, 0x4430000, 0xFF450000, 0x31E0000, 0x2380000, 0xFF560000, 0x4650000, 0x9C, -95, 0x4A7);
    if (b8_flag_test(0xC2F))
        x022_say_face(-1, 0x80, 0xB4);
    s1st_sound_cmd(68);
    x022_camrig_stop();
    b8_cut_end();
}

/* the first shot at the wall (messages from 0xA01) */
ORIG(0x0605FE34) void cannon2_cut(void)
{
    CANNON_SHOT(0xA01, 0x3840000, 0xFF410000, 0x2780000, 0x51D0000, 0xFF5A0000, 0x37F0000, 0x708, -64, 0x458);
    if (b8_flag_test(0xC2F))
        x022_say_face(-1, 0x80, 0xB4);
    s1st_sound_cmd(68);
    x022_camrig_stop();
    b8_cut_end();
}

/* the second shot breaks the gate (messages from 0xA0E): the blast, the tremor; the cannon's music unless it was
 * stopped */
ORIG(0x0605FFA4) void cannon3_cut(void)
{
    CANNON_SHOT(0xA0E, 0x4430000, 0xFF450000, 0x31E0000, 0x2380000, 0xFF560000, 0x4650000, 0x9C, -95, 0x4A7);
    x022_wait(10);
    x022_say_face(-1, 0x80, 0xB4);
    gate_blast();
    x022_wait(60);
    x022_say_face(-1, 0x80, 0xB4);
    x022_wait(20);
    b8_cannon_shake();
    x022_say_face(-1, 0x80, 0xB4);
    x022_wait(30);
    x022_camrig_stop();
    s1st_sound_cmd(68);
    if (!b8_flag_test(0xC35)) {
        s1st_wait_frames(2);
        s1st_sound_cmd(0x284);
    }
    b8_cut_end();
}

/* the second shot breaks the wall (messages from 0xA15) */
ORIG(0x06060158) void cannon4_cut(void)
{
    CANNON_SHOT(0xA15, 0x3840000, 0xFF410000, 0x2780000, 0x51D0000, 0xFF5A0000, 0x37F0000, 0x708, -0xA3, 0x458);
    x022_wait(10);
    x022_say_face(-1, 0x80, 0xB4);
    gate_blast();
    x022_wait(60);
    x022_say_face(-1, 0x80, 0xB4);
    x022_wait(20);
    b8_cannon_shake();
    x022_say_face(-1, 0x80, 0xB4);
    x022_wait(30);
    x022_camrig_stop();
    s1st_sound_cmd(68);
    b8_cut_end();
}

/* the gate blown: sounds 0xF0, 0x21F, the camera shaken, the rig moved; the gate's three tiles lowered row by row
 * (y 20 down to 3, sound 0x270 each), the rig moving on at the first */
ORIG(0x060602F0) void gate_blast(void)
{
    s32 k;

    s1st_sound_cmd(0xF0);
    s1st_wait_frames(2);
    s1st_sound_cmd(0x21F);
    b8_camera_shake(0x10000, 1);
    x022_wait(30);
    RIG_MOVE(0x44E0000, 0xFEB50000, 0x4100000, 0x3EF0000, 0xFFFA0000, 0x5E40000, 60);
    x022_wait(40);
    for (k = 20; ; k--) {
        B8_TILES_GATE1[2] = k;
        B8_TILES_GATE1[5] = k;
        B8_TILES_GATE1[8] = k;
        s1st_sound_cmd(0x270);
        b8_map_tiles_set(B8_TILES_GATE1);
        s1st_wait_frames(6);
        if (k == 20) {
            x022_obj_move_frames(B8_CAM_EYE, 0x44E0000, 0xFFDD0000, 0x3B90000, 40);
            x022_obj_move_frames(B8_CAM_AT, 0x3EF0000, 0xFF660000, 0x57E0000, 40);
        }
        if (k <= 3)
            break;
    }
}

/* front 1's start: 0x80's force seen from the hill (messages from 0x99A, face 0xF6), the shot's flash, 0 speaks */
ORIG(0x0606043C) void front1_intro(void)
{
    b8_cut_begin();
    B8_SAY_MSG = 0x99A;
    x022_say_face(-1, 0x80, 0xF6);
    x022_wait(20);
    RIG_START();
    RIG_MOVE(0x1440000, 0xFE850000, 0x47E0000, 0x56E0000, 0xFF430000, 0x5D00000, 30);
    x022_wait(30);
    b8_effect_pair(0x4F0, -0xC0, 0x510);
    x022_wait(40);
    x022_say_face(-1, 0x80, 0xF6);
    x022_wait(10);
    x022_say(0, 0x80);
    x022_wait(10);
    x022_say_face(-1, 0x80, 0xF6);
    x022_wait(20);
    x022_camrig_stop();
    b8_cut_end();
}

/* front 2's start (messages from 0x9D1, face 0xF0), 20 speaks */
ORIG(0x06060594) void front2_intro(void)
{
    b8_cut_begin();
    B8_SAY_MSG = 0x9D1;
    x022_say_face(-1, 0x80, 0xF0);
    x022_wait(20);
    RIG_START();
    RIG_MOVE(0x6DA0000, 0xFE810000, 0x4A90000, 0x1C50000, 0xFF3B0000, 0x5F00000, 30);
    x022_wait(30);
    b8_effect_pair(0x2F0, -0xC0, 0x510);
    x022_wait(40);
    x022_say_face(-1, 0x80, 0xF0);
    x022_wait(10);
    x022_say(20, 0x80);
    x022_wait(10);
    x022_say_face(-1, 0x80, 0xF0);
    x022_wait(20);
    x022_camrig_stop();
    b8_cut_end();
}

/* 0xAF falls last (messages from 0xA1C) */
ORIG(0x060606EC) void fall_af_last_cut(void)
{
    FALL_LINES(0xAF, 0xA1C, 0xFFD30000, 1, 20, 3, 15, 20, 20, 60);
    b8_cut_end();
}

/* 0xAE falls last (messages from 0xA1F) */
ORIG(0x06060810) void fall_ae_last_cut(void)
{
    FALL_LINES(0xAE, 0xA1F, 0x2D0000, 3, 10, 0, 0, 30, 10, 10);
    b8_cut_end();
}

/* once both shots broke through (0xC25, 0xC26) the wall's tiles lowered at once (y 20 down to 3) */
ORIG(0x06060928) void gate_lower(void)
{
    s32 k;

    if (!b8_flag_test(0xC25) || !b8_flag_test(0xC26))
        return;
    for (k = 20; ; k--) {
        B8_TILES_GATE2[2] = k;
        B8_TILES_GATE2[5] = k;
        B8_TILES_GATE2[8] = k;
        b8_map_tiles_set(B8_TILES_GATE2);
        if (k <= 3)
            break;
    }
}

/* the camera's and the player's bounds by front (map header +92: 8 words, camera then player) */
ORIG(0x06060984) void camera_bounds(void)
{
    u16 *b = *(u16 **)(B8_MAP_HEADER + 92);

    if (B8_FRONT == 1) {
        b[0] = 0x270;
        b[1] = 0x270;
        b[2] = 0x450;
        b[3] = 0x650;
        b[4] = 0x210;
        b[5] = 0x210;
        b[6] = 0x3F0;
        b[7] = 0x5F0;
    } else if (B8_FRONT == 2) {
        b[0] = 0x470;
        b[1] = 0x270;
        b[2] = 0x650;
        b[3] = 0x650;
        b[4] = 0x410;
        b[5] = 0x210;
        b[6] = 0x5F0;
        b[7] = 0x5F0;
    } else {
        b[0] = 0x330;
        b[1] = 0x130;
        b[2] = 0x590;
        b[3] = 0x5F0;
        b[4] = 0x2D0;
        b[5] = 0x0D0;
        b[6] = 0x530;
        b[7] = 0x590;
    }
    b8_camera_bounds(*(u16 **)(B8_MAP_HEADER + 92));
    b8_player_bounds(*(u16 **)(B8_MAP_HEADER + 92) + 4);
}

/* scenery record `rec`'s 8 models: their polygons tagged 20 (+2) changed: field 2 the byte +1, field 4 the word +4
 * (mode 1 the bits set, 0 cleared), field 6 the word +8 set */
ORIG(0x06060DCC) void scenery_tag20_attr(s32 mode, s32 rec, s32 field, u32 val)
{
    u8 **m, *p, *e;
    s32 k, j, n;
    u16 v = val, nv = ~v;

    mode = (s16)mode & 0x7FFF;
    rec = (s16)rec;
    field = (s16)field;
    if (rec > B8_TILE_COUNT)
        return;
    m = (u8 **)(B8_TILES + (s16)rec * 60);
    for (k = 0; k <= 7; k++, m++) {
        p = (u8 *)((u32)*m & 0x7FFFFFFF);
        n = (s16)MEM32(p + 12);
        e = (u8 *)MEM32(p + 16);
        for (j = 0; j < n; j++, e += 12) {
            if (*(u16 *)(e + 2) != 20)
                continue;
            if (field == 2) {
                if (mode)
                    e[1] |= v;
                else
                    e[1] &= nv;
            } else if (field == 4) {
                if (mode)
                    *(u16 *)(e + 4) |= v;
                else
                    *(u16 *)(e + 4) &= nv;
            } else if (field == 6) {
                *(u16 *)(e + 8) = v;
            }
        }
    }
}

/* header slot 19, the AI's override, by front */
ORIG(0x060629FC) s32 ai_hook(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *path)
{
    unit = (s16)unit;
    if (B8_FRONT == 1)
        return ai_front1(unit, cost, attr, act, path);
    if (B8_FRONT == 2)
        return ai_front2(unit, cost, attr, act, path);
    return ai_front3(unit, cost, attr, act, path);
}

/* header slot 26, before deployment: flags 0x139, 0x13A, 0x135 cleared; members 0-19 but 7 and 20-39 but 31, 32 lose
 * their AI and side bytes (+0x96, +0x97). Returns 1 */
ORIG(0x06062A5C) s32 deploy_before(void)
{
    s32 u;
    u8 *rec;

    b8_flag_clear(0x139);
    b8_flag_clear(0x13A);
    b8_flag_clear(0x135);
    for (u = 0; u <= 19; u = (s16)(u + 1))
        if (u != 7) {
            rec = b8_unit_record(u);
            rec[0x96] = 0;
            rec[0x97] = 0;
        }
    for (u = 20; u <= 39; u = (s16)(u + 1))
        if ((u16)(u - 31) > 1) {
            rec = b8_unit_record(u);
            rec[0x96] = 0;
            rec[0x97] = 0;
        }
    return 1;
}

/* header slot 27, after deployment: the monsters' +6 cleared, the fronts' round counters 0, the boss (0xB0) +25 = 33.
 * Returns 1 */
ORIG(0x06062AF8) s32 deploy_after(void)
{
    s32 k;

    for (k = 0; k <= 59; k = (s16)(k + 1))
        b8_unit_record(k + 0x80)[6] = 0;
    b8_flagbyte_set(0x2C0, 0);
    b8_flagbyte_set(0x2C8, 0);
    b8_flagbyte_set(0x2D0, 0);
    b8_unit_record(0xB0)[25] = 33;
    b8_unit_recalc(0xB0);
    return 1;
}

/* the units in the cannon's field (30, 16) 3 x 18 but the boss, into out; their count */
#define CANNON_FIELD(unit, range, mark, clear, out, n)                                                              \
    do {                                                                                                            \
        s16 ids_[74];                                                                                               \
        s32 m_ = (s16)b8_units_in_rect(unit, 30, 16, 3, 18, ids_, range, 3, mark, clear), i_;                       \
        for (i_ = 0, n = 0; i_ < m_; i_ = (s16)(i_ + 1))                                                            \
            if (ids_[i_] != 0xB0)                                                                                   \
                out[n] = ids_[i_], n = (s16)(n + 1);                                                                \
    } while (0)

/* header slot 29, a targeting override: on front 3 for reach 7 (the cannon) the units in its field (marked in the
 * range map), else -1 (the default) */
ORIG(0x06062B74) s32 targets_cannon(s32 unit, s32 x, s32 y, s32 h, s32 far, s32 near, s16 *out, u8 *range)
{
    s32 n;

    unit = (s16)unit;
    if (B8_FRONT != 3 || (s16)far != 7)
        return -1;
    CANNON_FIELD(unit, range, 1, 1, out, n);
    return n;
}

/* header slot 30, a spell's area: on front 3 for area 7 the units in the cannon's field (seen from 0xB9), else -1 */
ORIG(0x06062C28) s32 area_cannon(s32 unit, s32 area, s16 *out)
{
    s32 n;

    if (B8_FRONT != 3 || (s16)area != 7)
        return -1;
    CANNON_FIELD(0xB9, 0, 0, 0, out, n);
    return n;
}

/* header slot 31, each round on front 3: the reinforcements not yet arrived (+6 0xFF) arrive: their orders from
 * their slot (+15 low nibble into +0x74), their region mask, placed, listed (ended by -1). 1 when any came */
ORIG(0x06062CC8) s32 reinforce(s16 *list)
{
    u8 *slots;
    s32 k, n = 0;

    if (B8_FRONT != 3)
        return 0;
    slots = (u8 *)MEM32(B8_SLOTS + 8);
    for (k = 0; k <= 9; k = (s16)(k + 1)) {
        if (b8_unit_record(B8_ARRIVE_IDS[k])[6] != 0xFF)
            continue;
        MEM32(b8_unit_record(B8_ARRIVE_IDS[k]) + 0x74) = slots[(s16)k * 52 + 0x552 + 15] & 15;
        b8_region_update(B8_ARRIVE_IDS[k]);
        reinforce_place(B8_ARRIVE_IDS[k]);
        list[n] = B8_ARRIVE_IDS[k];
        n = (s16)(n + 1);
        b8_unit_record(B8_ARRIVE_IDS[k])[6] = 0;
    }
    if (n <= 0)
        return 0;
    list[n] = -1;
    return 1;
}

/* header slot 35, around a move range, with flag 0x248: front 1's areas (fronts 2 and 3 have none). The result is not
 * used (X012 ignores it) */
ORIG(0x06062DA8) void move_area(s32 unit, u16 *attr, s32 phase)
{
    unit = (s16)unit;
    phase = (s16)phase;
    if (!b8_flag_test(0x248))
        return;
    if (B8_FRONT == 1)
        move_area_front1(unit, attr, phase);
    else if (B8_FRONT == 2)
        b8_nop2(unit, attr, phase);
    else
        b8_nop3(unit, attr, phase);
}

/* header slot 43, a monster's alternate slot in table 3: 0x91-0x95 slots 0x1A-0x1E, 0xA5-0xA9 0x1F-0x23 (-1 none) */
ORIG(0x06062E28) s32 alt_slot(s32 unit, s32 table)
{
    unit = (s16)unit;
    if ((s16)table != 3)
        return -1;
    if ((u16)(unit - 0x91) <= 4)
        return (s16)(unit - 119);
    if ((u16)(unit - 0xA5) <= 4)
        return (s16)(unit - 0x86);
    return -1;
}

/* front 1's AI: the guards hold (wait, 1) until the front's round count passes theirs (0x82 4, 0x81 and 0x83 3,
 * 0x84-0x89 2); 0x8A-0x8C take order set 1 at 2, 0x8D-0x8E at 3; 0x8F-0x90 set flag 0x2F0 after 1; 0x91-0x95
 * hold unless flag 0x203 is set after round 6 */
ORIG(0x06062E64) __attribute__((optimize("no-tree-switch-conversion"))) s32 ai_front1(s32 unit, u16 *cost,
                                                                                      u16 *attr, s16 *act, s16 *path)
{
    s32 n;

    unit = (s16)unit;
    n = (s16)b8_flagbyte_get(0x2C0);
    switch (unit) {
    case 0x82:
        if (n > 4)
            return 0;
        break;
    case 0x81:
    case 0x83:
        if (n > 3)
            return 0;
        break;
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x89:
        if (n > 2)
            return 0;
        break;
    case 0x8A:
    case 0x8B:
    case 0x8C:
        if (n == 2)
            b8_set_ai_mode(unit, 1);
        return 0;
    case 0x8D:
    case 0x8E:
        if (n == 3)
            b8_set_ai_mode(unit, 1);
        return 0;
    case 0x8F:
    case 0x90:
        if (n > 1)
            b8_flag_set(0x2F0);
        return 0;
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x94:
    case 0x95:
        if (b8_flag_test(0x203) && B8_GS[0x11F] > 6)
            return 0;
        break;
    default:
        return 0;
    }
    b8_act_wait(act, path);
    return 1;
}

/* front 1's move areas (with the unit's order set): 0x82 (set 2) only (18, 35) 8 x 28, 0x85 (3) (18, 33) 8 x 15, 0x88
 * (3) (18, 30) 8 x 20, 0x93-0x95 (1) (19, 47) 6 x 8 */
ORIG(0x06062F60) void move_area_front1(s32 unit, u16 *attr, s32 phase)
{
    unit = (s16)unit;
    if (unit == 0x82) {
        if ((MEM32(b8_unit_record(unit) + 0x74) & 15) != 2)
            return;
        b8_attr_rect_block(attr, 0, 0, 64, 64);
        b8_attr_rect_unblock(attr, 18, 35, 8, 28);
    } else if (unit == 0x85) {
        if ((MEM32(b8_unit_record(unit) + 0x74) & 15) != 3)
            return;
        b8_attr_rect_block(attr, 0, 0, 64, 64);
        b8_attr_rect_unblock(attr, 18, 33, 8, 15);
    } else if (unit == 0x88) {
        if ((MEM32(b8_unit_record(unit) + 0x74) & 15) != 3)
            return;
        b8_attr_rect_block(attr, 0, 0, 64, 64);
        b8_attr_rect_unblock(attr, 18, 30, 8, 20);
    } else if ((u16)(unit - 0x93) <= 1 || unit == 0x95) {
        if ((MEM32(b8_unit_record(unit) + 0x74) & 15) != 1)
            return;
        b8_attr_rect_block(attr, 0, 0, 64, 64);
        b8_attr_rect_unblock(attr, 19, 47, 6, 8);
    }
}

/* front 2's AI: 0x97 holds at count 1, 0x9E-0x9F up to 2; 0xA3-0xA4 take order set 1 at 2 */
ORIG(0x06063068) __attribute__((optimize("no-tree-switch-conversion"))) s32 ai_front2(s32 unit, u16 *cost,
                                                                                      u16 *attr, s16 *act, s16 *path)
{
    s32 n;

    unit = (s16)unit;
    n = (s16)b8_flagbyte_get(0x2C8);
    switch (unit) {
    case 0x97:
        if (n != 1)
            return 0;
        break;
    case 0x9E:
    case 0x9F:
        if (n > 2)
            return 0;
        break;
    case 0xA3:
    case 0xA4:
        if (n == 2)
            b8_set_ai_mode(unit, 1);
        return 0;
    default:
        return 0;
    }
    b8_act_wait(act, path);
    return 1;
}

/* front 3's AI: the boss (0xB0) fires the cannon (action 1/72 on every unit in its field) until it is reached
 * (0xC35); 0xB5-0xB7 take order set 2 once 0xAE or 0xAF is hurt, attack with weapons (then set 1), else go home
 * (set 15) and act from there */
ORIG(0x06063108) s32 ai_front3(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *path)
{
    s16 ids[74], hx, hy;
    u8 *rec;
    s32 n, k;

    unit = (s16)unit;
    b8_flagbyte_get(0x2D0);
    if (unit == 0xB0) {
        if (b8_flag_test(0xC35)) {
            b8_act_wait(act, path);
            return 0;
        }
        n = (s16)b8_units_in_rect(unit, 30, 16, 3, 18, ids, 0, 3, 1, 1);
        act[0] = 1;
        act[1] = 72;
        act[2] = 1;
        act[3] = 0;
        for (k = 0; k < n; k = (s16)(k + 1))
            if (ids[k] != 0xB0) {
                act[4 + act[3]] = ids[k];
                act[3]++;
            }
        act[4 + act[3]] = -1;
        path[0] = -1;
        path[1] = -1;
        return 1;
    }
    if (unit < 0xB5 || unit > 0xB7)
        return 0;
    rec = b8_unit_record(0xAE);
    if (*(s16 *)(rec + 0x82) != *(s16 *)(rec + 0x10))
        b8_set_ai_mode(unit, 2);
    rec = b8_unit_record(0xAF);
    if (*(s16 *)(rec + 0x82) != *(s16 *)(rec + 0x10))
        b8_set_ai_mode(unit, 2);
    if ((s16)b8_ai_strat_weapon(unit, cost, attr, act, path)) {
        b8_set_ai_mode(unit, 1);
        return 0;
    }
    b8_set_ai_mode(unit, 15);
    b8_unit_home(unit, &hx, &hy);
    rec = b8_unit_record(unit);
    if (!(s16)b8_ai_move_and_act(unit, cost, attr, act, path, hx, hy, rec[0x7C], rec[0x7E], 3, 0))
        b8_act_wait(act, path);
    return 1;
}

/* a unit sent to reserve: +6 0xFF (to arrive again), group 3 */
ORIG(0x06063364) s32 unit_to_reserve(s32 unit)
{
    u8 *rec = b8_unit_record((s16)unit);

    rec[6] = 0xFF;
    rec[0x98] = 3;
    return 0;
}

/* a reinforcement placed: its arrival cell (or (0, 0)), the map unblocked but for hostile units and unit 7's; when the
 * cell is free it is opened; the nearest reachable cell around it (X012 64) becomes the unit's. Returns 1 */
ORIG(0x06063388) s32 reinforce_place(s32 unit)
{
    s16 pos[2];
    s32 k;
    u8 *rec;

    unit = (s16)unit;
    pos[1] = 0;
    pos[0] = 0;
    for (k = 0; k <= 9; k = (s16)(k + 1))
        if (B8_ARRIVE_IDS[k] == unit) {
            pos[0] = B8_ARRIVE_CELLS[2 * k];
            pos[1] = B8_ARRIVE_CELLS[2 * k + 1];
            break;
        }
    b8_attr_rect_unblock(B8_ATTR, 0, 0, 64, 64);
    b8_block_hostiles(B8_ATTR, unit, 1);
    b8_block_hostiles(B8_ATTR, 7, 1);
    if (!(s16)b8_cell_taken(unit, pos[0], pos[1], 3))
        b8_attr_unblock(B8_ATTR, pos[0], pos[1]);
    s1st_wait_frames(1);
    b8_move_range_from(unit, pos[0], pos[1], B8_COST, B8_ATTR, 0x4000, 1);
    b8_best_ring_cell(unit, pos[0], pos[1], 15, 0, &pos[0], &pos[1], B8_COST, B8_ATTR);
    rec = b8_unit_record(unit);
    rec[0x7C] = pos[0];
    rec[0x7E] = pos[1];
    return 1;
}

/* down: whether every unit of group g on the battle's list (from GS+42 + 1 to -1 or 60) is down */
#define GROUP_DOWN(g, down)                                                                                         \
    do {                                                                                                            \
        s32 i_ = (s16)(*(s16 *)(B8_GS + 42) + 1);                                                                   \
        down = 1;                                                                                                   \
        for (; B8_GS_IDS(i_) != -1 && B8_GS_IDS(i_) != 60; i_ = (s16)(i_ + 1))                                      \
            if (b8_unit_record(B8_GS_IDS(i_))[0x98] == g && *(s16 *)(b8_unit_record(B8_GS_IDS(i_)) + 0x82) > 0) {   \
                down = 0;                                                                                           \
                break;                                                                                              \
            }                                                                                                       \
    } while (0)

/* front 1 won: group 1 down after 5 rounds, 0x81-0x89 all alive and region 3 not held by the force (debug: "FALSE"
 * when not) */
ORIG(0x060634BC) s32 front1_won(void)
{
    s32 count, u, n, down;

    count = (s16)b8_flagbyte_get(0x2C0);
    GROUP_DOWN(1, down);
    if (!down || count != 5)
        return 0;
    for (u = 0x81, n = 0; u <= 0x89; u = (s16)(u + 1))
        if (*(s16 *)(b8_unit_record(u) + 0x82) <= 0)
            n = (s16)(n + 1);
    if (n <= 0 && (s16)b8_region_check(3, 0, 0, 0, 0) != 1)
        return 1;
    if (b8_flag_test(FLAG_DEBUG)) {
        s32 c = b8_text_cell(10, 11);

        b8_print_cells(B8_STR_FALSE, c);
        s1st_wait_frames(10);
    }
    return 0;
}

/* front 2 won: group 2 down after 3 rounds, 0x97-0x9F all alive and region 1 not held */
ORIG(0x06063604) s32 front2_won(void)
{
    s32 count, u, n, down;

    count = (s16)b8_flagbyte_get(0x2C8);
    GROUP_DOWN(2, down);
    if (!down || count != 3)
        return 0;
    for (u = 0x97, n = 0; u <= 0x9F; u = (s16)(u + 1))
        if (*(s16 *)(b8_unit_record(u) + 0x82) <= 0)
            n = (s16)(n + 1);
    if (n > 0)
        return 0;
    return (s16)b8_region_check(1, 0, 0, 0, 0) == 1 ? 0 : 1;
}

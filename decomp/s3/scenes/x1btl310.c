/* X1BTL310.BIN: battle 10's own code (S3; tools/decomp/scenes.py).
 *
 * The battle on fronts 3 and 4 (the game state's +0x101): its round hook (slot 6: the front-4 talk, the gate's
 * cutscene once flag 0x290 is set, the ruins' mechanism by +0x11F, the two kin's talks by flags 0x250/0x251), the
 * after-action check (slot 8: unit 0x95 down ends the battle with messages 0xA22-0xA23; the front-4 guards cleared
 * when 0x9D falls; a defeated monster moved to another front), messages 0xA1F-0xA21 (slot 14), the map set up before
 * deployment (slot 16), the talks of units 0x85/0x86 and 0x88/0x89 (slot 17, flags 0x288-0x28C), the gate cutscene
 * (actors 61-65, flag 0x290), and the AI (slot 19) with its hooks (slots 22, 25, 35, 41).
 *
 * 0x060673D8 is data, not a function. */
#include "scene.h"

#define s1st_debug_stop     CALLF(0x060143EC, void, (s32))
#define s1st_fade_white     CALLF(0x06014284, void, (u32, u32))
#define x005_camera_shake   CALLF(0x0603CAB0, void, (s32, s32))    /* X005 export 36 */
#define x006_map_rebuild_blocks  CALLF(0x06043DB4, void, (void))   /* X006 export 15 */
#define x006_map_invalidate_stream CALLF(0x06043DC0, void, (void)) /* export 16 */
#define x007_appear         CALLF(0x060545C0, void, (s32, s32))    /* X007 export 16: a unit's appear effect */
#define x007_unit_obj_free  CALLF(0x060545D8, void, (s32))         /* X007 export 18: a unit's object freed */
#define x022_actor_emote    CALLF(0x06070474, void, (s32, s32))    /* X022 export 95 */
#define x022_unit_sync_grid CALLF(0x06070480, void, (s32))         /* X022 export 96 */

#define FADE_LAYERS         MEM32(0x06023AF0)      /* the scene system's fade layers and length */
#define FADE_FRAMES         MEM32(0x06023AF4)
#define SAY_MSG             MEM32(0x06023B04)       /* X022's message base for say */
#define CAM_BLOCK           (*(s16 **)0x0603CA80)   /* X005 export 32: the camera block (+0 pitch, +2 yaw) */
#define CAM_ANGLES          (*(s16 **)0x0603CA20)   /* X005 export 24: the view angles */
#define GS                  ((u8 *)MEM32(0x0602A054))   /* the game state: +0x101 the front, +0x102 the group */
#define REC(unit)           ((u8 *)x002_get_unit_record(unit))
#define ATTR_LO(x, y)       MEM8(0x060B6001 + ((y) * 64 + (x)) * 2)   /* a cell's attribute, low byte */
#define REGION(x, y)        MEM8(0x060B8000 + (y) * 64 + (x))
#define CELL_POS(c)         (((c) * 32 + 16) << 16)  /* a cell's centre (16.16) */

/* in-file data */
#define GLOW_COLS           ((u16 *)0x06067880) /* lib_scn04.c's sc_glowtex_cols */
#define GATE_ACTORS         0x06064910          /* the gate cutscene's actor table */
#define GATE_HERO           MEMS16(0x06064988)  /* its actor 66 slot: the force member there */
#define SCR_63_IN           0x060645C8
#define SCR_63_GO           0x06064760
#define SCR_64_GO           0x060646B8
#define TILES_GATE_OPEN     0x0606485C
#define SCR_OBJ2            0x06064C40          /* scene objects 2, 5, 21, 24's scripts */
#define SCR_OBJ5            0x06064C50
#define SCR_OBJ21           0x06064C60
#define SCR_OBJ24           0x06064C7C
#define STR_MOVED           0x0605E2F4          /* a debug line */
#define SCR_PILLAR2         0x06064D50          /* the pillars' objects sinking */
#define SCR_PILLAR5         0x06064D84
#define SCR_PILLAR21        0x06064CB8
#define SCR_PILLAR24        0x06064D04
#define SCR_MECH101         0x060649B8          /* the mechanism's objects turning, and back */
#define SCR_MECH4005        0x060649EC
#define SCR_MECH101B        0x06064AA4
#define SCR_MECH4005B       0x06064AD8
#define SCR_APPEAR          0x060647EC          /* a monster's entrance */
#define SWITCH_CELLS        ((s16 *)0x06067090) /* 10 cells {x, y} of the switch (x and x + 1) */
#define MARK_SLOT           MEMS32(0x06067604)  /* the mark texture's VDP1 slot, its handle, its colours */
#define MARK_HANDLE         MEMS16(0x06067608)
#define MARK_COLS           ((u16 *)0x06067610)
#define PROP_GOURAUD        ((u16 *)0x06067D20) /* lib_scn04.c's sc_prop_gouraud */
#define GLOW_SLOT        MEMS32(0x06067D18)  /* lib_scn04.c's glow texture slot */
#define MAP_HEADER       (*(u8 **)0x06067AA8)

/* the library's functions these call */
s32 sc_join_ask(s32 who);
void sc_unit_effect(s32 unit);
s32 sc_unit_entrance(s32 unit);
void sc_props_glow(s32 id);
void sc_glow_upload(void);
void sc_obj_script(s32 id, u32 script);
void sc_map_tiles_copy(s32 sx, s32 sy, s32 dx, s32 dy, s32 w, s32 h);
void sc_map_tiles_set(const s16 *l);
u32 sc_obj_get(s32 id);
void sc_unit_sprite_mode(s32 unit, s32 on);
void sc_scenery_attr(s32 mode, s32 rec, s32 field, u32 val);
void sc_light_colour_shift(s32 dr, s32 dg, s32 db, u16 *c);
void sc_palette_shift(s32 dr, s32 dg, s32 db);
void sc_obj_wait_script(s32 id);
void sc_attr_rect_block(u16 *attr, s32 x, s32 y, s32 w, s32 h);
void sc_attr_rect_unblock(u16 *attr, s32 x, s32 y, s32 w, s32 h);
void sc_unit_home(s32 unit, s16 *x, s16 *y);
void sc_ai_follow_leader(s32 unit);
s32 sc_region_units(s32 region, s16 *out, s16 *count);

void btl310_front4_talk(void);
void btl310_gate(void);
void btl310_gate_open(void);
void btl310_mech(void);
void btl310_mech2(void);
void btl310_talk_88b(void);
void btl310_talk_85b(void);
void btl310_mark_tex(void);
void btl310_unit_mark(s32 unit, s32 on, s32 slot);
void btl310_mark_units(s32 on);
void btl310_ruins_shade(void);
void btl310_ruins_unshade(void);
void btl310_gate_shade(void);
void btl310_after_gate(void);
void btl310_monsters_appear(s32 base, s32 n);
s32 btl310_slot16(void);
s32 btl310_talk_88_once(void);
s32 btl310_talk_85_once(void);
s32 btl310_talk_94(void);
s32 btl310_side_units(s16 *out, s32 side, s32 front);

/* header slot 6, each round: on front 4 its talk; else the gate cutscene (flag 0x290: flag 0x22D cleared), or with
 * flag 0x114 the ruins' mechanism by +0x11F (even: open, odd other than 1: the second form); the talks of flags 0x251
 * and 0x250; then the props' turn off */
ORIG(0x0605E224) s32 btl310_round(void)
{
    if (GS[0x101] == 4) {
        btl310_front4_talk();
        return 0;
    }
    if (x002_flag_test(0x290)) {
        x002_flag_clear(0x22D);
        btl310_gate();
    } else if (x002_flag_test(0x114)) {
        if (!(GS[0x11F] & 1))
            btl310_mech();
        else if (GS[0x11F] != 1)
            btl310_mech2();
    }
    if (x002_flag_test(0x251))
        btl310_talk_88b();
    if (x002_flag_test(0x250))
        btl310_talk_85b();
    btl310_mark_units(0);
    return 0;
}

/* header slot 8, after an action: the join question; unit 0x95 (character byte 118) down ends the battle (flag
 * 0xC1F; its words 0xA22, actor 60's 0xA23; 62); front-4 guard 0x9D down sends the other guards 0x9E-0xA2 off with
 * an effect and the gate cutscene; a unit with an entrance moves to another front's group (flag 0x22D the first
 * time), else it is cleared; off front 4 the props' turn on */
ORIG(0x0605E300) s32 btl310_after_action(s32 unit)
{
    u8 *rec;
    s32 k, n, r;

    sc_join_ask(unit);
    rec = REC(0x95);
    if (rec[120] == 118 && *(s16 *)(rec + 0x82) == 0) {
        x002_flag_set(0xC1F);
        x002_cutscene_begin();
        x022_camera_move(CELL_POS(rec[124]), -1, CELL_POS(rec[126]), 0);
        CAM_BLOCK[1] = *(s16 *)(rec + 0x80) + 0x9000;
        x022_wait(30);
        SAY_MSG = 0xA22;
        x022_actor_boing(0x95, 2);
        x022_actor_wait_script(0x95);
        x022_say(0x95, 0x80);
        x022_wait(10);
        x022_actor_vanish_fx(0x95);
        x022_wait(10);
        SAY_MSG = 0xA23;
        x022_say(60, 0x80);
        x022_wait(10);
        s1st_fade_to_black(FADE_LAYERS, FADE_FRAMES);
        s1st_fade_wait();
        x002_cutscene_end();
        return 62;
    }
    if (*(s16 *)(REC(0x9D) + 0x82) <= 0 && REC(0x9D)[0x99] && GS[0x101] == 4) {
        for (k = 0; k <= 5; k++)
            if (REC(0x9D + k)[0x98] == 4 && k)
                sc_unit_effect(0x9D + k);
        s1st_wait_frames(30);
        btl310_gate_open();
        for (k = 0; k <= 5; k++) {
            x007_unit_obj_free(0x9D + k);
            REC(0x9D + k)[0x99] = 0;
            REC(0x9D + k)[0x98] = 0;
        }
        *(s16 *)(GS + 46 + *(s16 *)(GS + 42) * 2) = -1;
    }
    n = sc_unit_entrance(unit);
    if (n) {
        r = x012_unit_move_to_group(unit, GS[0x101] == 4 ? GS[0x102] : 4, n);
        x007_appear(unit, 0);
        if (r == 1) {
            if (!x002_flag_test(0x22D)) {
                s1st_debug_print(STR_MOVED, 24, 24);
                x002_flag_set(0x22D);
            }
        } else {
            rec = REC(unit);
            *(s16 *)(rec + 0x82) = 0;
            rec[0x99] = 0;
        }
    }
    if (GS[0x101] != 4)
        btl310_mark_units(1);
    return 0;
}

/* header slot 14: actor 60's message: 0xA21 after the gate (flag 0x290), else 0xA20 or 0xA1F (the original tests
 * flag 0x288 five times, adding the count, so any of its tests counts) */
ORIG(0x0605E5C4) s32 btl310_say_slot14(void)
{
    s32 any = 0, k;

    x002_cutscene_begin();
    for (k = 0; k <= 4; k++)
        if (x002_flag_test(0x288) + k)
            any = 1;
    if (x002_flag_test(0x290))
        SAY_MSG = 0xA21;
    else if (any)
        SAY_MSG = 0xA20;
    else
        SAY_MSG = 0xA1F;
    x022_say(60, 0x80);
    x002_cutscene_end();
    return 0;
}

/* header slot 16, the map before deployment: on front 3 the props' glow (id 0x14F0, grey and blue-grey) and its
 * upload task; before the gate (flag 0x290 clear) the gate's cells walled, objects 2, 5, 21, 24 scripted, the tiles
 * copied and, by +0x11F, the ruins' mechanism and object 101 turned (0x4000); after it the open map (flag 0x28E: the
 * two guards' objects hidden, else the same objects and a darker glow); object 101 at 0xC000; the light. On front 4
 * the two cells at (18, 51) and (18, 52) walled */
ORIG(0x0605E6B4) s32 btl310_slot16(void)
{
    s32 k, x, y;

    if (GS[0x101] == 3) {
        sc_props_glow(0x14F0);
        s1st_task_add(sc_glow_upload, 0);
        for (k = 0; k <= 3; k++) {
            GLOW_COLS[k] = 0x38C4;
            GLOW_COLS[4 + k] = 0x5148;
            GLOW_COLS[8 + k] = 0x5148;
        }
        if (!x002_flag_test(0x290)) {
            ATTR_LO(19, 32) = 13;
            REGION(19, 32) = 97;
            for (y = 41; y <= 42; y++)
                for (x = 35; x <= 41; x++)
                    ATTR_LO(x, y) = 0;
            for (y = 38; y <= 45; y++)
                for (x = 42; x <= 49; x++)
                    ATTR_LO(x, y) = 0;
            sc_obj_script(2, SCR_OBJ2);
            sc_obj_script(5, SCR_OBJ5);
            sc_obj_script(21, SCR_OBJ21);
            sc_obj_script(24, SCR_OBJ24);
            sc_map_tiles_copy(35, 10, 35, 21, 6, 2);
            if (!(GS[0x11F] & 1) && GS[0x11F]) {
                btl310_ruins_shade();
                *(s16 *)(sc_obj_get(101) + 8) = 0x4000;
                btl310_mark_tex();
                goto front4;
            }
        } else {
            btl310_gate_shade();
            sc_map_tiles_set((const s16 *)TILES_GATE_OPEN);
            if (!x002_flag_test(0x28E)) {
                sc_obj_script(2, SCR_OBJ2);
                sc_obj_script(5, SCR_OBJ5);
                sc_obj_script(21, SCR_OBJ21);
                sc_obj_script(24, SCR_OBJ24);
                sc_map_tiles_copy(35, 10, 35, 21, 6, 2);
                for (k = 0; k <= 3; k++)
                    GLOW_COLS[4 + k] = 0x3211;
            } else {
                ((u8 *)sc_obj_get(19))[92] = 0;
                ((u8 *)sc_obj_get(20))[92] = 0;
            }
        }
        *(s16 *)(sc_obj_get(101) + 8) = (s16)0xC000;
        btl310_mark_tex();
    }
front4:
    if (GS[0x101] == 4) {
        ATTR_LO(18, 51) = 13;
        REGION(18, 51) = 97;
        ATTR_LO(18, 52) = 13;
        REGION(18, 52) = 97;
    }
    return 0;
}

/* header slot 17, a talk event: 1 units 0x88/0x89, 2 units 0x85/0x86, 3 unit 0x94 (none after the gate); 1 when it
 * ran */
ORIG(0x0605E928) s32 btl310_slot17(s32 n)
{
    if (x002_flag_test(0x290))
        return 0;
    if (n == 2)
        return btl310_talk_85_once();
    if (n > 2)
        return n == 3 ? btl310_talk_94() : 0;
    return n == 1 ? btl310_talk_88_once() : 0;
}

/* unit 0x94's words 0x9EF (once: flag 0x288, not after 0x28B or 0x28C), the camera on it; its tiles changed */
ORIG(0x0605E994) s32 btl310_talk_94(void)
{
    u8 *rec;

    if (x002_flag_test(0x288) || x002_flag_test(0x28B) || x002_flag_test(0x28C))
        return 0;
    x002_flag_set(0x288);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    rec = REC(0x94);
    x022_camera_move(CELL_POS(rec[124]), -1, CELL_POS(rec[126]), 1);
    CAM_BLOCK[1] = 0x1555;
    x022_camera_wait();
    SAY_MSG = 0x9EF;
    x022_say(0x94, 0x80);
    btl310_monsters_appear(17, 3);
    x002_cutscene_end();
    return 1;
}

/* units 0x86 and 0x85 talk (messages from 0x9F0; once: flag 0x289, not after 0x28C) */
ORIG(0x0605EA7C) s32 btl310_talk_85_once(void)
{
    if (x002_flag_test(0x289) || x002_flag_test(0x28C))
        return 0;
    x002_flag_set(0x289);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_camera_move(0x03F00000, -1, 0x05500000, 1);
    CAM_BLOCK[1] = (s16)0xF4A0;
    x022_camera_wait();
    SAY_MSG = 0x9F0;
    x022_actor_emote(0x86, 0);
    x022_say(0x86, 0x80);
    x022_actor_turn_toward(0x86, 0x85);
    x022_say(0x86, 0x80);
    x022_actor_boing(0x85, 1);
    x022_actor_wait_script(0x85);
    x022_say(0x85, 0x80);
    x022_actor_turn_to(0x85, (s16)0xA000);
    x022_wait(24);
    x022_actor_turn_to(0x85, 0x6000);
    x022_wait(24);
    x022_actor_turn_to(0x85, (s16)0x8000);
    x022_say(0x85, 0x80);
    x022_unit_sync_grid(0x85);
    btl310_monsters_appear(15, 2);
    x002_cutscene_end();
    return 1;
}

/* units 0x89 and 0x88 talk (messages from 0x9F4; once: flag 0x28A, not after 0x28B) */
ORIG(0x0605EBBC) s32 btl310_talk_88_once(void)
{
    if (x002_flag_test(0x28A) || x002_flag_test(0x28B))
        return 0;
    x002_flag_set(0x28A);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_camera_move(0x02B00000, -1, 0x04100000, 1);
    CAM_BLOCK[1] = (s16)0xEAAB;
    x022_camera_wait();
    SAY_MSG = 0x9F4;
    x022_actor_turn_to(0x89, 0x6000);
    x022_actor_emote(0x89, 0);
    x022_say(0x89, 0x80);
    x022_actor_turn_toward(0x89, 0x88);
    x022_say(0x89, 0x80);
    x022_actor_boing(0x88, 1);
    x022_actor_wait_script(0x88);
    x022_say(0x88, 0x80);
    x022_actor_turn_to(0x88, (s16)0x8000);
    x022_wait(24);
    x022_actor_turn_to(0x88, 0x4000);
    x022_wait(24);
    x022_actor_turn_to(0x88, 0x6000);
    x022_say(0x88, 0x80);
    x022_unit_sync_grid(0x88);
    btl310_monsters_appear(12, 2);
    x002_cutscene_end();
    return 1;
}

/* round hook, flag 0x251: units 0x89 and 0x88 again (messages from 0x9F8; once: flag 0x28B, not after 0x28A) */
ORIG(0x0605ED08) void btl310_talk_88b(void)
{
    if (x002_flag_test(0x28A) || x002_flag_test(0x28B))
        return;
    x002_flag_set(0x28B);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_camera_move(0x02B00000, -1, 0x04100000, 1);
    CAM_BLOCK[1] = (s16)0xEAAB;
    x022_camera_wait();
    SAY_MSG = 0x9F8;
    x022_actor_turn_to(0x89, 0x6000);
    x022_actor_emote(0x89, 0);
    x022_actor_boing(0x89, 1);
    x022_actor_wait_script(0x89);
    x022_say(0x89, 0x80);
    x022_actor_turn_toward(0x89, 0x88);
    x022_say(0x89, 0x80);
    x022_actor_boing(0x88, 1);
    x022_actor_wait_script(0x88);
    x022_say(0x88, 0x80);
    x022_actor_turn_to(0x88, (s16)0x8000);
    x022_wait(24);
    x022_actor_turn_to(0x88, 0x4000);
    x022_wait(24);
    x022_actor_turn_to(0x88, 0x6000);
    x022_say(0x88, 0x80);
    x022_unit_sync_grid(0x88);
    x002_cutscene_end();
}

/* round hook, flag 0x250: units 0x86 and 0x85 again (messages from 0x9FC; once: flag 0x28C, not after 0x289) */
ORIG(0x0605EE54) void btl310_talk_85b(void)
{
    if (x002_flag_test(0x289) || x002_flag_test(0x28C))
        return;
    x002_flag_set(0x28C);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_camera_move(0x03F00000, -1, 0x05500000, 1);
    CAM_BLOCK[1] = (s16)0xF4A0;
    x022_camera_wait();
    SAY_MSG = 0x9FC;
    x022_actor_emote(0x86, 0);
    x022_actor_boing(0x86, 1);
    x022_actor_wait_script(0x86);
    x022_say(0x86, 0x80);
    x022_actor_turn_toward(0x86, 0x85);
    x022_say(0x86, 0x80);
    x022_actor_boing(0x85, 1);
    x022_actor_wait_script(0x85);
    x022_say(0x85, 0x80);
    x022_actor_turn_to(0x85, (s16)0xA000);
    x022_wait(24);
    x022_actor_turn_to(0x85, 0x6000);
    x022_wait(24);
    x022_actor_turn_to(0x85, (s16)0x8000);
    x022_say(0x85, 0x80);
    x022_unit_sync_grid(0x85);
    x002_cutscene_end();
}

/* round hook on front 4: units 0xA2 and 0x9D talk (messages from 0xA00; once: flag 0x28D), the last line the
 * narrator's */
ORIG(0x0605EF94) void btl310_front4_talk(void)
{
    if (x002_flag_test(0x28D))
        return;
    x002_flag_set(0x28D);
    x002_cutscene_begin();
    ((u8 *)x022_camera_obj())[93] = 0;
    x022_camera_move(0x01500000, 0xFF400000, 0x07100000, 1);
    CAM_BLOCK[1] = (s16)0xCCCD;
    x022_camera_wait();
    x022_wait(15);
    SAY_MSG = 0xA00;
    x022_actor_turn_to(0xA2, 0x6000);
    x022_actor_emote(0xA2, 0);
    x022_actor_boing(0xA2, 1);
    x022_actor_wait_script(0xA2);
    x022_say(0xA2, 0x80);
    x022_actor_turn_toward(0xA2, 0x9D);
    x022_say(0xA2, 0x80);
    x022_actor_boing(0x9D, 1);
    x022_actor_wait_script(0x9D);
    x022_say(0x9D, 0x80);
    x022_actor_turn_to(0x9D, (s16)0xA000);
    x022_wait(24);
    x022_actor_turn_to(0x9D, 0x6000);
    x022_wait(24);
    x022_actor_turn_to(0x9D, (s16)0x8000);
    x022_say(-1, 0x80);
    x022_unit_sync_grid(0x9D);
    x002_cutscene_end();
}

/* the gate opens on front 4 (once, before flag 0x290): actor 66's slot taken by the first living force member on
 * this front (ids 7-59); actors 61-64 talk (messages from 0xA04), actor 63 comes in, a flash and a sound, actor 65's
 * sprite shown, actor 64 leaves; flag 0x290; then the map after the gate (slot 16's) */
ORIG(0x0605F0E4) void btl310_gate_open(void)
{
    s16 list[60];
    s16 hero = 66;
    s32 k;
    u8 *rec, *o;

    if (x002_flag_test(0x290))
        return;
    x002_cutscene_begin();
    s1st_fade_to_black(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    x002_force_list(0, list);
    for (k = 0; k <= 59; k++) {
        if (list[k] == -1)
            break;
        if ((u16)(list[k] - 7) > 52)
            continue;
        rec = REC(list[k]);
        if (rec[0x98] == 4 && *(s16 *)(rec + 0x82) > 0) {
            hero = list[k];
            GATE_HERO = hero;
            break;
        }
    }
    x022_cutscene_start(GATE_ACTORS);
    ((u8 *)x022_camera_obj())[93] = 0;
    x022_camera_move(0x01500000, 0xFF400000, 0x06F00000, 0);
    CAM_BLOCK[1] = 0x71C7;
    CAM_ANGLES[0] = CAM_BLOCK[0];
    CAM_ANGLES[1] = CAM_BLOCK[1];
    ((u8 *)x022_actor_get(65))[92] = 0;
    ((u8 *)x022_actor_get(63))[92] = 0;
    ((u8 *)x022_actor_get(64))[92] = 0;
    s1st_wait_frames(1);
    x006_map_invalidate_stream();
    x006_map_rebuild_blocks();
    s1st_fade_in(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    SAY_MSG = 0xA04;
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_actors_face_each_other(61, hero);
    x022_wait(30);
    x022_actor_turn_toward(61, 62);
    x022_actor_turn_toward(hero, 62);
    x022_wait(15);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_actor_turn_to(62, 0x6000);
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    x022_actor_boing(62, 1);
    x022_actor_wait_script(62);
    x022_actor_set_speed(62, 0x20000, 0x10000);
    x022_actor_walk_to(62, 0x01700000, 0x06F00000);
    x022_actor_wait_move(62);
    x022_actor_turn_to(62, (s16)0x8000);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_boing(61, 2);
    x022_say(61, 0x80);
    x022_actor_wait_script(61);
    x022_actor_boing(62, 2);
    x022_actor_wait_script(62);
    x022_say(62, 0x80);
    sc_unit_effect(62);
    x022_wait(45);
    x022_actors_face_each_other(61, hero);
    x022_wait(30);
    x022_actor_turn_to(61, 0x4000);
    x022_actor_turn_to(hero, 0x4000);
    x022_wait(15);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_wait(45);
    ((u8 *)x022_actor_get(63))[92] = 1;
    x022_actor_run_script(63, SCR_63_IN);
    x022_wait(30);
    x022_actor_boing(61, 1);
    x022_actor_boing(hero, 1);
    x022_wait(30);
    x022_say(61, 0x80);
    x022_actor_boing(63, 1);
    x022_actor_wait_script(63);
    x022_wait(15);
    o = (u8 *)x022_actor_get(63);
    o[98] &= 0xFE;
    x022_actor_walk_to(63, 0x01700000, 0x07100000);
    x022_actor_wait_move(63);
    o = (u8 *)x022_actor_get(63);
    o[98] |= 1;
    x022_wait(15);
    x022_actor_turn_to(63, (s16)0x8000);
    x022_wait(30);
    ((u8 *)x022_actor_get(64))[92] = 1;
    x022_actor_run_script(64, SCR_63_IN);
    x022_wait(15);
    x022_actor_boing(63, 1);
    x022_wait(30);
    x022_actor_set_anim(64, 4);
    x022_actor_wait_anim(64);
    x022_say(64, 0x80);
    x022_actor_boing(63, 1);
    x022_actor_wait_script(63);
    x022_wait(20);
    x022_actor_emote(61, 8);
    x022_wait(40);
    s1st_sound_cmd(0x25C);
    x022_fade_color(0xC4, 64, 64);
    x022_wait(60);
    s1st_sound_cmd(0x25D);
    FADE_FRAMES = 8;
    x022_fade_color(0xFF, 0xFF, 0xFF);
    x022_wait(8);
    FADE_FRAMES = 1;
    x022_fade_color(0, 0, 0);
    s1st_sound_cmd(0x21A);
    ((u8 *)x022_actor_get(65))[92] = 1;
    x022_actor_set_anim(65, 5);
    sc_unit_sprite_mode(65, 1);
    x022_actor_run_script(63, SCR_63_GO);
    x022_wait(75);
    s1st_sound_cmd(0xFB);
    sc_unit_effect(63);
    x022_wait(24);
    ((u8 *)x022_actor_get(65))[92] = 0;
    x022_wait(20);
    x022_actor_boing(64, 1);
    x022_actor_wait_script(64);
    x022_say(64, 0x80);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_actor_boing(64, 1);
    x022_actor_wait_script(64);
    x022_wait(15);
    x022_actor_turn_toward(64, 61);
    x022_say(64, 0x80);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_wait(15);
    x022_actor_set_anim(64, 3);
    x022_actor_wait_anim(64);
    x022_say(64, 0x80);
    x022_actor_set_speed(64, 0x20000, 0x10000);
    x022_actor_walk_to(64, 0x01400000, 0x06D00000);
    x022_actor_wait_move(64);
    x022_actor_turn_to(64, (s16)0xA000);
    x022_wait(20);
    s1st_sound_cmd(0x235);
    x002_flag_set(0x290);
    x022_wait(45);
    s1st_sound_cmd(0x27E);
    x005_camera_shake(0x10000, 8);
    x022_wait(30);
    x022_actor_turn_toward(64, 61);
    x022_wait(15);
    x022_actor_set_anim(64, 3);
    x022_actor_wait_anim(64);
    x022_wait(15);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    x022_actor_set_anim(64, 4);
    x022_actor_wait_anim(64);
    x022_wait(30);
    x022_actor_run_script(64, SCR_64_GO);
    x022_wait(45);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_actor_emote(61, 8);
    x022_wait(30);
    x022_actor_boing(61, 2);
    x022_say(61, 0x80);
    x022_actor_wait_script(61);
    x022_actor_turn_toward(61, hero);
    x022_actor_boing(61, 1);
    x022_actor_wait_script(61);
    x022_say(61, 0x80);
    s1st_sound_cmd(0xFB);
    FADE_FRAMES = 30;
    s1st_fade_to_black(FADE_LAYERS, 30);
    s1st_fade_wait();
    x002_cutscene_end();
    btl310_after_gate();
    btl310_slot16();
}

/* round hook after the gate (once: flag 0x28E): scenery 19 and 20 lit with the glow texture, actors 61 and 62's
 * camera rig, messages from 0xA12, the two pillars' objects (2, 5, 21, 24) scripted with a quake (sound 0x21F),
 * the tiles copied, the pillars' objects hidden, unit 0x80 looks around; the talk flags 0x288-0x28C all set */
ORIG(0x0605F77C) void btl310_gate(void)
{
    u8 *a, *b;

    if (x002_flag_test(0x28E))
        return;
    x002_flag_set(0x28E);
    x002_cutscene_begin();
    sc_scenery_attr(0, 19, 2, 8);
    sc_scenery_attr(1, 19, 4, 4);
    sc_scenery_attr(1, 19, 6, (u16)(GLOW_SLOT / 8 + 1));
    sc_scenery_attr(0, 20, 2, 8);
    sc_scenery_attr(1, 20, 4, 4);
    sc_scenery_attr(1, 20, 6, (u16)(GLOW_SLOT / 8 + 1));
    a = (u8 *)x022_actor_get(61);
    b = (u8 *)x022_actor_get(62);
    x022_camrig_start();
    s1st_wait_frames(1);
    x022_camrig_bind(a, b, 1);
    SAY_MSG = 0xA12;
    x022_say(60, 0x80);
    x022_say(60, 0x80);
    x022_obj_move_frames(a, 0x04330000, 0xFF040000, 0x03A10000, 60);
    x022_obj_move_frames(b, 0x04C00000, 0xFFE00000, 0x05380000, 60);
    x022_obj_wait_move(a);
    x022_obj_wait_move(b);
    x022_wait(20);
    s1st_sound_cmd(0x21F);
    x005_camera_shake(0x10000, 8);
    sc_obj_script(2, SCR_PILLAR2);
    sc_obj_script(5, SCR_PILLAR5);
    sc_obj_script(21, SCR_PILLAR21);
    sc_obj_script(24, SCR_PILLAR24);
    x022_wait(0x80);
    x005_camera_shake(0, 8);
    s1st_sound_cmd(0x220);
    sc_map_tiles_copy(57, 61, 35, 21, 6, 2);
    s1st_wait_frames(1);
    x006_map_invalidate_stream();
    x006_map_rebuild_blocks();
    ((u8 *)sc_obj_get(19))[92] = 0;
    ((u8 *)sc_obj_get(20))[92] = 0;
    x022_wait(60);
    x022_obj_move_frames(a, 0x061F0000, 0xFF040000, 0x03D30000, 30);
    x022_obj_move_frames(b, 0x05980000, 0xFFE00000, 0x05530000, 30);
    x022_obj_wait_move(a);
    x022_obj_wait_move(b);
    x022_actor_turn_to(0x80, (s16)0xC000);
    x022_actor_boing(0x80, 1);
    x022_actor_wait_script(0x80);
    x022_say(0x80, 0x80);
    x022_actor_turn_to(0x80, (s16)0xA000);
    x022_say(0x80, 0x80);
    x022_actor_turn_to(0x80, (s16)0x8000);
    x022_wait(30);
    x022_actor_turn_to(0x80, (s16)0xC000);
    x022_wait(30);
    x022_actor_turn_to(0x80, (s16)0xA000);
    x022_say(0x80, 0x80);
    x002_flag_set(0x288);
    x002_flag_set(0x289);
    x002_flag_set(0x28A);
    x002_flag_set(0x28B);
    x002_flag_set(0x28C);
    x022_camrig_stop();
    x002_cutscene_end();
}

/* the mark texture (8 x 8, its 4 colours 0x3084) in a new VDP1 slot, when one is free */
ORIG(0x0605FA8C) void btl310_mark_tex(void)
{
    s32 h = s1st_vdp1_slot_find_free(), k;

    if (h == 0x280)
        return;
    MARK_SLOT = s1st_vdp1_slot_alloc(h, 8, 8, 2, 0x060B0000, 0);
    for (k = 0; k <= 3; k++)
        MARK_COLS[k] = 0x3084;
    MARK_HANDLE = h;
    for (k = 0; k <= 3; k++)
        ((u16 *)MARK_SLOT)[k] = MARK_COLS[k];
}

/* a unit's sprite marked (draw mode 0x42C, the mark texture at slot / 8) or not (0x428, none) */
ORIG(0x0605FB0C) void btl310_unit_mark(s32 unit, s32 on, s32 slot)
{
    u8 *o = x007_unit_obj(unit), *s;

    if (!o || o[92] != 1)
        return;
    s = (u8 *)MEM32(o + 88);
    if (on) {
        MEM16(s + 4) = 0x42C;
        MEM16(s + 28) = slot / 8;
    } else {
        MEM16(s + 4) = 0x428;
        MEM16(s + 28) = 0xFFFF;
    }
}

/* on front 3 before the gate: every unit of the turn list (not 60) standing on the switch (region 0x81) marked
 * (with on 0 the acting unit left unmarked), the others not */
ORIG(0x0605FB78) void btl310_mark_units(s32 on)
{
    s32 k;
    s16 who, id;
    u8 *rec;

    on = (s8)on;
    if (GS[0x101] != 3 || x002_flag_test(0x290))
        return;
    who = *(s16 *)(GS + 44 + *(s16 *)(GS + 42) * 2);
    for (k = 0; k <= 99; k++) {
        id = *(s16 *)(GS + 44 + k * 2);
        if (id == -1)
            return;
        if (id == 60)
            continue;
        rec = REC(id);
        if (REGION(rec[124], rec[126]) == 0x81 && (on || id != who))
            btl310_unit_mark(id, 1, MARK_SLOT);
        else
            btl310_unit_mark(id, 0, 0);
    }
}

/* an object's place kept in whole units */
#define RIG_SAVE(o, p)                                                                                              \
    do {                                                                                                            \
        p[0] = MEMS32(o + 12) / 65536;                                                                              \
        p[1] = MEMS32(o + 16) / 65536;                                                                              \
        p[2] = MEMS32(o + 20) / 65536;                                                                              \
    } while (0)

/* the ruins' mechanism turns (+0x11F even): actors 61 and 62's camera rig to it, objects 101 and 0x4005 scripted,
 * object 102's sprite on, a white flash with the ruins' shading, back */
ORIG(0x0605FC64) void btl310_mech(void)
{
    u8 *a, *b;
    s16 pa[3], pb[3];

    x002_cutscene_begin();
    a = (u8 *)x022_actor_get(61);
    b = (u8 *)x022_actor_get(62);
    x022_camrig_start();
    s1st_wait_frames(1);
    x022_camrig_bind(a, b, 1);
    RIG_SAVE(a, pa);
    RIG_SAVE(b, pb);
    x022_obj_move_frames(a, 0x05BF0000, 0xFF950000, 0x02CC0000, 60);
    x022_obj_move_frames(b, 0x03C40000, 0xFF9E0000, 0x03650000, 60);
    x022_obj_wait_move(a);
    x022_obj_wait_move(b);
    sc_obj_script(101, SCR_MECH101);
    sc_obj_script(0x4005, SCR_MECH4005);
    ((u8 *)sc_obj_get(102))[92] = 3;
    x022_wait(105);
    FADE_FRAMES = 60;
    s1st_fade_white(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    btl310_ruins_shade();
    x022_wait(30);
    ((u8 *)sc_obj_get(102))[92] = 0;
    s1st_fade_in(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    FADE_FRAMES = 30;
    x022_obj_move_frames(a, pa[0] << 16, pa[1] << 16, pa[2] << 16, 60);
    x022_obj_move_frames(b, pb[0] << 16, pb[1] << 16, pb[2] << 16, 60);
    x022_obj_wait_move(a);
    x022_obj_wait_move(b);
    x022_camrig_stop();
    x002_cutscene_end();
}

/* the mechanism turns back (+0x11F odd, not 1): a white flash with the ruins' shading undone, objects 101 and
 * 0x4005 scripted back */
ORIG(0x0605FE84) void btl310_mech2(void)
{
    u8 *a, *b;
    s16 pa[3], pb[3];

    x002_cutscene_begin();
    a = (u8 *)x022_actor_get(61);
    b = (u8 *)x022_actor_get(62);
    x022_camrig_start();
    s1st_wait_frames(1);
    x022_camrig_bind(a, b, 1);
    RIG_SAVE(a, pa);
    RIG_SAVE(b, pb);
    x022_obj_move_frames(a, 0x05BF0000, 0xFF950000, 0x02CC0000, 60);
    x022_obj_move_frames(b, 0x03C40000, 0xFF9E0000, 0x03650000, 60);
    x022_obj_wait_move(a);
    x022_obj_wait_move(b);
    s1st_fade_white(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    btl310_ruins_unshade();
    sc_obj_script(101, SCR_MECH101B);
    sc_obj_script(0x4005, SCR_MECH4005B);
    ((u8 *)sc_obj_get(102))[92] = 3;
    x022_wait(30);
    FADE_FRAMES = 60;
    s1st_fade_in(FADE_LAYERS, 60);
    s1st_fade_wait();
    FADE_FRAMES = 30;
    sc_obj_wait_script(101);
    ((u8 *)sc_obj_get(102))[92] = 0;
    x022_obj_move_frames(a, pa[0] << 16, pa[1] << 16, pa[2] << 16, 60);
    x022_obj_move_frames(b, pb[0] << 16, pb[1] << 16, pb[2] << 16, 60);
    x022_obj_wait_move(a);
    x022_obj_wait_move(b);
    x022_camrig_stop();
    x002_cutscene_end();
}

/* the props' Gouraud ramp (as lib_scn04.c's sc_props_init3) */
#define PROP_RAMP(g)                                                                                                \
    do {                                                                                                            \
        s32 k_;                                                                                                     \
        u16 *q_;                                                                                                    \
        for (k_ = 0; k_ <= 3; k_++) {                                                                               \
            q_ = (g) + k_;                                                                                          \
            q_[0] = 0x1800;                                                                                         \
            q_[4] = 0x2040;                                                                                         \
            q_[8] = 0x2440;                                                                                         \
            q_[12] = 0x3082;                                                                                        \
            q_[16] = 0x2840;                                                                                        \
            q_[20] = 0x3082;                                                                                        \
            q_[24] = 0x3082;                                                                                        \
            q_[28] = 0x3082;                                                                                        \
            q_[32] = 0x3082;                                                                                        \
            q_[36] = 0x40C4;                                                                                        \
            q_[40] = 0x40C4;                                                                                        \
            q_[44] = 0x38C4;                                                                                        \
            q_[48] = 0x38C4;                                                                                        \
            q_[52] = 0;                                                                                             \
            q_[56] = 0x40C4;                                                                                        \
            q_[60] = 0x40C4;                                                                                        \
            q_[64] = 0x40C4;                                                                                        \
            q_[68] = 0x5106;                                                                                        \
            q_[72] = 0x40C4;                                                                                        \
            q_[76] = 0x4906;                                                                                        \
            q_[80] = 0x3042;                                                                                        \
            q_[84] = 0x4906;                                                                                        \
            q_[88] = 0x4906;                                                                                        \
            q_[92] = 0x5148;                                                                                        \
            q_[96] = 0x5148;                                                                                        \
            q_[100] = 0x4906;                                                                                       \
            q_[104] = 0x5148;                                                                                       \
            q_[108] = 0x5148;                                                                                       \
            q_[112] = 0x5148;                                                                                       \
            q_[116] = 0x5148;                                                                                       \
            q_[120] = 0x5948;                                                                                       \
            q_[124] = 0x598A;                                                                                       \
        }                                                                                                           \
    } while (0)

/* the palette refreshed (flag 0x111 for a frame) */
#define PAL_REFRESH()                                                                                               \
    do {                                                                                                            \
        x002_flag_set(0x111);                                                                                       \
        s1st_wait_frames(1);                                                                                        \
        x002_flag_clear(0x111);                                                                                     \
    } while (0)

/* scenery record rec lit with the glow texture (its slot / 8 + d), and back */
#define GLOW_SCENERY(rec, d)                                                                                        \
    do {                                                                                                            \
        sc_scenery_attr(0, rec, 2, 8);                                                                              \
        sc_scenery_attr(1, rec, 4, 4);                                                                              \
        sc_scenery_attr(1, rec, 6, (u16)(GLOW_SLOT / 8 + (d)));                                                  \
    } while (0)
#define UNGLOW_SCENERY(rec)                                                                                         \
    do {                                                                                                            \
        sc_scenery_attr(0, rec, 4, 4);                                                                              \
        sc_scenery_attr(1, rec, 2, 8);                                                                              \
    } while (0)

/* the ruins shaded once the mechanism turned: the light's 24 colours and the props' first 48 ramp entries warmed
 * (12, 9, 0), the next 52 fading to (6, 6, 0), the palette shifted (-4, -4, -11), the glow grey, scenery 8, 7, 6,
 * 9 and 61 lit with the glow texture */
ORIG(0x06060130) void btl310_ruins_shade(void)
{
    u8 *l = x006_light();
    s32 k, j, dr, dg;

    for (k = 0; k <= 23; k++)
        sc_light_colour_shift(12, 9, 0, (u16 *)(l + 38) + k);
    for (k = 0; k <= 11; k++)
        for (j = 0; j <= 3; j++)
            sc_light_colour_shift(12, 9, 0, &PROP_GOURAUD[k * 4 + j]);
    for (k = 0; k <= 12; k++) {
        dr = (s16)(12 - k / 2);
        dg = (s16)(9 - k / 4);
        for (j = 0; j <= 3; j++)
            sc_light_colour_shift(dr, dg, 0, &PROP_GOURAUD[48 + k * 4 + j]);
    }
    PAL_REFRESH();
    sc_palette_shift(-4, -4, -11);
    for (k = 0; k <= 3; k++)
        GLOW_COLS[k] = 0x4210;
    GLOW_SCENERY(8, 2);
    GLOW_SCENERY(7, 2);
    GLOW_SCENERY(6, 2);
    GLOW_SCENERY(9, 2);
    GLOW_SCENERY(61, 2);
}

/* the shading undone: the light's turn and 32 colours from the map header, the props' ramp, the palette shifted
 * (-8, -8, -13), the glow, scenery 8, 7, 6, 9 and 61 unlit */
ORIG(0x0606037C) void btl310_ruins_unshade(void)
{
    u8 *l = x006_light();
    s32 k;

    MEMS16(l + 32) = *(s16 *)MEM32(MAP_HEADER + 8);
    MEMS16(l + 34) = *(s16 *)(MEM32(MAP_HEADER + 8) + 2);
    for (k = 0; k <= 31; k++)
        MEMS16(l + 38 + k * 2) = ((s16 *)MEM32(MAP_HEADER + 4))[k];
    PROP_RAMP(PROP_GOURAUD);
    PAL_REFRESH();
    sc_palette_shift(-8, -8, -13);
    for (k = 0; k <= 3; k++)
        GLOW_COLS[k] = 0x38C4;
    UNGLOW_SCENERY(8);
    UNGLOW_SCENERY(7);
    UNGLOW_SCENERY(6);
    UNGLOW_SCENERY(9);
    UNGLOW_SCENERY(61);
}

/* the map after the gate: the light's 32 colours and the props' ramp shifted (9, 5, -7; 9, 6, -8), the light's
 * colours +78-+84 and a few ramp entries set, the palette shifted (-2, -5, -10), the glow grey */
ORIG(0x060605B8) void btl310_gate_shade(void)
{
    u8 *l = x006_light();
    s32 k, j;

    for (k = 0; k <= 31; k++)
        sc_light_colour_shift(9, 5, -7, (u16 *)(l + 38) + k);
    MEMS16(l + 78) = 0x3569;
    MEMS16(l + 80) = 0x2D8D;
    MEMS16(l + 82) = 0x256B;
    MEMS16(l + 84) = 0x29AF;
    for (k = 0; k <= 31; k++)
        for (j = 0; j <= 3; j++)
            sc_light_colour_shift(9, 6, -8, &PROP_GOURAUD[k * 4 + j]);
    for (k = 4; k <= 7; k++)
        PROP_GOURAUD[k] = 0x1109;
    for (k = 68; k <= 71; k++)
        PROP_GOURAUD[k] = 0x2DF0;
    for (k = 120; k <= 123; k++)
        PROP_GOURAUD[k] = 0x25F0;
    PAL_REFRESH();
    sc_palette_shift(-2, -5, -10);
    for (k = 0; k <= 3; k++)
        GLOW_COLS[k] = 0x4210;
}

/* after the gate: the living force members (0-59) on front 4 and the monsters there (0x95, and the others without
 * +0x97; the rest cleared) moved to the front's group */
ORIG(0x0606076C) void btl310_after_gate(void)
{
    s32 id;
    u8 *rec;

    for (id = 0; id <= 59; id++) {
        rec = REC(id);
        if (rec[0x98] == 4 && *(s16 *)(rec + 0x82) > 0)
            x012_unit_move_to_group(id, GS[0x102], -1);
    }
    for (id = 0x80; id <= 0xBB; id++) {
        rec = REC(id);
        if (rec[0x98] != 4 || *(s16 *)(rec + 0x82) <= 0)
            continue;
        if (id == 0x95 || !rec[0x97])
            x012_unit_move_to_group(id, GS[0x102], -1);
        else {
            *(s16 *)(rec + 0x82) = 0;
            rec[0x99] = 0;
        }
    }
}

/* monsters 0x80 + base .. + n - 1 appear one by one at their cells (camera there, sound 0x22F, their entrance
 * script, message 0x97C naming each) */
ORIG(0x06060B6C) void btl310_monsters_appear(s32 base, s32 n)
{
    s32 k;
    s16 id;
    u8 *rec;

    base = (s16)base;
    n = (s16)n;
    for (k = 0; k < n; k++) {
        id = base + 0x80 + k;
        rec = REC(id);
        x022_camera_move(CELL_POS(rec[124]), 0, CELL_POS(rec[126]), 1);
        x022_camera_wait();
        x022_actor_set_pos(id, CELL_POS(rec[124]), CELL_POS(rec[126]));
        s1st_sound_cmd(0x22F);
        x022_actor_run_script(id, SCR_APPEAR);
        x022_actor_wait_script(id);
        x022_unit_sync_grid(id);
        x003_msg_arg_set(id, 1);
        x003_msg_window(0x97C, 0xA0, 0x90, 1);
    }
}

/* header slot 19, the AI: 0x80-0x84 wait until the gate opens; 0x85-0x8A switch to mode 2 until flag 0x28B is set;
 * 0x8B-0x94 (mode 1 after the gate) go home while the mechanism is open; 0x95 follows the leader and attacks */
ORIG(0x060630B4) s32 btl310_ai(s32 unit, u16 *cost, u16 *attr, s16 *act, s16 *ctx)
{
    s16 hx, hy;
    u8 *rec;

    unit = (s16)unit;
    switch (unit) {
    case 0x80: case 0x81: case 0x82: case 0x83: case 0x84:
        if (x002_flag_test(0x290))
            return 0;
        break;
    case 0x85: case 0x86: case 0x87: case 0x88: case 0x89: case 0x8A:
        if (x002_flag_test(0x28B))
            return 0;
        x012_unit_set_ai_mode(unit, 2);
        return 0;
    case 0x8B: case 0x8C: case 0x8D: case 0x8E: case 0x8F: case 0x90: case 0x91: case 0x92: case 0x93: case 0x94:
        if (x002_flag_test(0x290)) {
            x012_unit_set_ai_mode(unit, 1);
            return 0;
        }
        if (!(GS[0x11F] & 1) || x002_flag_test(0x290))
            return 0;
        sc_unit_home(unit, &hx, &hy);
        rec = REC(unit);
        return (s16)x012_ai_move_and_act(unit, cost, attr, act, ctx, hx, hy, rec[124], rec[126], 3, 0);
    case 0x95:
        sc_ai_follow_leader(unit);
        if ((MEM32(REC(unit) + 116) & 15) == 15)
            x012_unit_set_ai_mode(unit, 1);
        if ((s16)x012_ai_approach_attack(unit, cost, attr, act, ctx, 2) == 1)
            return 1;
        break;
    default:
        return 0;
    }
    act[0] = 99;
    act[3] = 0;
    act[4] = -1;
    ctx[0] = -1;
    ctx[1] = -1;
    return 1;
}

/* header slot 22, arrivals (before the gate, without flag 0x114, units on a front above 127): 0x8C/0x8D on flag
 * 0x252, 0x8F/0x90 on 0x253, 0x91-0x93 on 0x254, unless their talk ran (0x28A/0x28B, 0x289/0x28C, 0x288/0x28B) */
ORIG(0x06063258) s32 btl310_arrival(s32 unit)
{
    unit = (s16)unit;
    if (x002_flag_test(0x114) || x002_flag_test(0x290))
        return 0;
    if (REC(unit)[0x98] <= 127)
        return 0;
    switch (unit) {
    case 0x8C:
    case 0x8D:
        if (x002_flag_test(0x28A) || x002_flag_test(0x28B))
            return 0;
        return x002_flag_test(0x252) ? 1 : 0;
    case 0x8F:
    case 0x90:
        if (x002_flag_test(0x289) || x002_flag_test(0x28C))
            return 0;
        return x002_flag_test(0x253) ? 1 : 0;
    case 0x91:
    case 0x92:
    case 0x93:
        if (x002_flag_test(0x288) || x002_flag_test(0x28B))
            return 0;
        return x002_flag_test(0x254) ? 1 : 0;
    }
    return 0;
}

/* header slot 25, the placement filter: every cell allowed (the original tests areas for units 0x8C-0x93 but
 * answers 1 on every path) */
ORIG(0x06063344) s32 btl310_place_ok(s32 unit, s32 x, s32 y)
{
    return 1;
}

/* header slot 35, the move-range hook (flag 0x248): on front 3 before the gate the 8 x 8 block at (42, 38) closed
 * while a range is built (phase 1) and opened after; elsewhere for units 0x9E/0x9F in AI mode 1 the 7 x 20 block at
 * (12, 42) */
ORIG(0x06063420) void btl310_move_range(s32 unit, u16 *attr, s32 phase)
{
    unit = (s16)unit;
    phase = (s16)phase;
    if (!x002_flag_test(0x248))
        return;
    if (GS[0x101] == 3) {
        if (x002_flag_test(0x290))
            return;
        if (phase == 1)
            sc_attr_rect_block(attr, 42, 38, 8, 8);
        else
            sc_attr_rect_unblock(attr, 42, 38, 8, 8);
        return;
    }
    if ((u16)(unit - 0x9E) > 1 || (MEM32(REC(unit) + 116) & 15) != 1)
        return;
    if (phase == 1)
        sc_attr_rect_block(attr, 12, 42, 7, 20);
    else
        sc_attr_rect_unblock(attr, 12, 42, 7, 20);
}

/* header slot 41, the unit list for side 0 on front 3 before the gate (flag 0x247 or 0x248, not 0x246): none while
 * the mechanism is open; else the units in the acting monster's region (0x8B-0x8D 2, 0x8E-0x90 3, 0x91-0x94 4; the
 * others: side 0's units on the front) not standing on the switch cells; -1 the default */
ORIG(0x060634E0) s32 btl310_unit_list(s16 *out, s32 side, s32 front)
{
    s16 list[74], n, k, i, j, who;
    s32 found;
    u8 *rec;

    side = (s16)side;
    front = (u8)front;
    if (x002_flag_test(0x246))
        return -1;
    if (!x002_flag_test(0x247) && !x002_flag_test(0x248))
        return -1;
    if (front != 3 || x002_flag_test(0x290))
        return -1;
    who = *(s16 *)(GS + 44 + *(s16 *)(GS + 42) * 2);
    if (side)
        return -1;
    if ((GS[0x11F] & 1) || x002_flag_test(0x290)) {
        out[0] = -1;
        return 0;
    }
    n = 0;
    if ((u16)(who - 0x8B) <= 2)
        sc_region_units(2, list, &n);
    else if ((u16)(who - 0x8E) <= 2)
        sc_region_units(3, list, &n);
    else if ((u16)(who - 0x91) <= 3)
        sc_region_units(4, list, &n);
    else
        n = btl310_side_units(list, 0, front);
    if (!n)
        return 0;
    k = 0;
    for (i = 0; i < n; i++) {
        rec = REC(list[i]);
        found = 0;
        for (j = 0; j <= 9; j++)
            if ((rec[124] == SWITCH_CELLS[j * 2] || rec[124] == SWITCH_CELLS[j * 2] + 1)
                && rec[126] == SWITCH_CELLS[j * 2 + 1]) {
                found = 1;
                break;
            }
        if (!found)
            out[k++] = list[i];
    }
    return k;
}

/* the living, placed units of a side on a front (force members, then monsters 0x80-0xBB) into out, -1 ended; their
 * count */
ORIG(0x060636BC) s32 btl310_side_units(s16 *out, s32 side, s32 front)
{
    s16 list[62], n, k = 0, i, id;
    u8 *rec;

    side = (s16)side;
    front = (u8)front;
    n = x002_force_list(4, list);
    for (i = 0; i < n; i++) {
        rec = REC(list[i]);
        if (*(s16 *)(rec + 0x82) > 0 && rec[0x98] == front && rec[0x99] && rec[0x97] == side)
            out[k++] = list[i];
    }
    for (id = 0x80; id <= 0xBB; id++) {
        rec = REC(id);
        if (rec && rec[0x98] == front && *(s16 *)(rec + 0x82) > 0 && rec[0x99] && rec[0x97] == side)
            out[k++] = id;
    }
    out[k] = -1;
    return k;
}

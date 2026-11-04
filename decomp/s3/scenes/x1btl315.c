/* X1BTL315.BIN: a battle where Spiriel (unit 53) waits on the field: once she is reached (the scene's hook 17 with
 * 1), she talks with the force and joins it, then walks to a free cell of a table of 16. Battle hooks around it. */
#include "scene.h"

#define x007_unit_sprite_refresh CALLF(0x060545F0, s32, (s32))   /* X007 export 20 */
#define x022_unit_sync_grid      CALLF(0x06070480, void, (s32))  /* X022 96: an actor's position into its record */
#define S315_MSG                 MEM32(0x06023B04)               /* the message X022 19 says next */
#define S315_SPIRIEL             53
#define S315_SPIRIEL_NIBBLE      (4 * S315_SPIRIEL)               /* her force nibble (X002 22's index) */
#define S315_SPRITES             ((s16 *)0x06061D30)              /* the sprites this scene loads */
#define S315_CELLS               ((const u32 *)0x06061CAC)        /* 16 cells {x, y} she may walk to */
#define S315_PFLAGS              0x80                             /* portrait: blinking eyes */
#define CELL_POS(c)              (((c) * 32 + 16) << 16)          /* a grid cell's centre in world units */

/* debug: the join question for a unit, then its id printed */
ORIG(0x0605E22C) s32 s315_debug_join(s32 unit)
{
    sc_join_ask(unit);
    s1st_debug_print_dec(unit, 24, 18);
    return 0;
}

/* Spiriel leaves the force */
ORIG(0x0605E254) s32 s315_spiriel_leave(void)
{
    x002_cutscene_begin();
    x002_force_nibble_set(S315_SPIRIEL_NIBBLE, 0);
    x002_cutscene_end();
    return 0;
}

/* the same, a second hook */
ORIG(0x0605E280) s32 s315_spiriel_leave2(void)
{
    x002_cutscene_begin();
    x002_force_nibble_set(S315_SPIRIEL_NIBBLE, 0);
    x002_cutscene_end();
    return 0;
}

/* the leader says message 0xA05 */
ORIG(0x0605E2B4) s32 s315_leader_says(void)
{
    x002_cutscene_begin();
    S315_MSG = 0xA05;
    x022_say(60, S315_PFLAGS);
    x002_cutscene_end();
    return 0;
}

void s315_spiriel_joins(void);

/* event 1 (Spiriel reached), once (flag 0x301), unless flag 0x52D: her scene; 1 when it ran */
ORIG(0x0605E350) s32 s315_event(s32 ev)
{
    if (ev != 1 || x002_flag_test(0x52D) || x002_flag_test(0x301))
        return 0;
    x002_flag_set(0x301);
    s315_spiriel_joins();
    return 1;
}

/* the first of the 16 cells no living unit of the force stands on (the last one if all are taken) */
ORIG(0x0605E3A4) void s315_free_cell(u32 *px, u32 *py)
{
    const u32 *cell = S315_CELLS;
    u32 x, y;
    s32 k, i;

    for (k = 0;; k++, cell += 2) {
        x = cell[0];
        y = cell[1];
        for (i = 0; i <= 119; i++) {
            u8 *rec = (u8 *)x002_get_unit_record(i > 59 ? i + 68 : i);
            if (rec[0x99] && rec[0x98] == 3 && rec[0x7C] == x && rec[0x7E] == y)
                break;
        }
        if (i > 119 || k >= 15)
            break;
    }
    *px = x;
    *py = y;
}

/* Spiriel's scene: she talks (messages from 0x9C4) with the force turned to her, joins it, and walks to a free
 * cell */
ORIG(0x0605E44C) void s315_spiriel_joins(void)
{
    u32 cell[2];

    x002_cutscene_begin();
    x022_load_char_sprites(S315_SPRITES, 0x2D0000);
    s315_free_cell(&cell[0], &cell[1]);
    s1st_load_wait();
    x005_obj_set_sprite(x022_actor_get(S315_SPIRIEL), -1);
    x022_wait(10);
    x022_actor_set_pos(S315_SPIRIEL, 0x2D00000, 0x2100000);
    x022_actor_set_anim(S315_SPIRIEL, 1);
    x022_actor_turn_to(S315_SPIRIEL, 0x1000);
    S315_MSG = 0x9C4;
    x022_say(S315_SPIRIEL, S315_PFLAGS);
    MEM16(x005_camera_params + 2) = 0xE000;
    x022_camera_move(0x3100000, -1, 0x2500000, 1);
    x022_camera_wait();
    x022_actor_turn_toward(7, S315_SPIRIEL);         /* Julian */
    x022_actor_turn_toward(31, S315_SPIRIEL);        /* Gracia */
    x022_actor_turn_toward(40, S315_SPIRIEL);        /* Kate */
    x022_actor_turn_toward(43, S315_SPIRIEL);        /* Isabella */
    x022_actor_turn_toward(32, S315_SPIRIEL);        /* Donhort */
    x022_actor_turn_toward(42, S315_SPIRIEL);        /* Edmund */
    x022_actor_turn_toward(45, S315_SPIRIEL);        /* Cyclops */
    x022_actor_turn_toward(48, S315_SPIRIEL);        /* Leon */
    x022_actor_turn_toward(44, S315_SPIRIEL);        /* Brigit */
    x022_actor_turn_toward(49, S315_SPIRIEL);        /* Honesty */
    x022_say_at(180, S315_PFLAGS, 180, 180);
    MEM16(x005_camera_params + 2) = 0xA000;
    x022_camera_move(CELL_POS(cell[0]), -1, 0x2300000, 1);
    MEM32(x005_camera_params + 4) = 0xFEAAAAAB;
    x022_camera_wait();
    x022_actor_set_anim(S315_SPIRIEL, 3);
    x022_actor_wait_anim(S315_SPIRIEL);
    x022_say(S315_SPIRIEL, S315_PFLAGS);
    x022_say_at(180, S315_PFLAGS, 0x118, 180);
    x022_actor_boing(S315_SPIRIEL, 1);
    x022_actor_wait_script(S315_SPIRIEL);
    x022_say(S315_SPIRIEL, S315_PFLAGS);
    x022_actor_set_anim(S315_SPIRIEL, 4);
    x022_actor_wait_anim(S315_SPIRIEL);
    x022_say(S315_SPIRIEL, S315_PFLAGS);
    x022_say_at(180, S315_PFLAGS, 180, 100);
    x022_actor_boing(S315_SPIRIEL, 1);
    x022_actor_wait_script(S315_SPIRIEL);
    x022_say(S315_SPIRIEL, S315_PFLAGS);
    x022_say_at(180, S315_PFLAGS, 100, 180);
    x022_actor_set_anim(S315_SPIRIEL, 3);
    x022_actor_wait_anim(S315_SPIRIEL);
    x022_say(S315_SPIRIEL, S315_PFLAGS);
    x022_say_at(180, S315_PFLAGS, 300, 200);
    x022_actor_set_anim(S315_SPIRIEL, 3);
    x022_actor_wait_anim(S315_SPIRIEL);
    x022_join_force(S315_SPIRIEL, 1);
    x022_actor_boing(S315_SPIRIEL, 1);
    x022_actor_wait_script(S315_SPIRIEL);
    x022_say(S315_SPIRIEL, S315_PFLAGS);
    MEM32(x005_camera_params + 4) = 0xFE000000;
    x022_actor_set_anim(S315_SPIRIEL, 2);
    x022_actor_walk_to(S315_SPIRIEL, CELL_POS(cell[0]), CELL_POS(cell[1]));
    x022_actor_wait_move(S315_SPIRIEL);
    x022_actor_set_anim(S315_SPIRIEL, 1);
    x007_unit_sprite_refresh(S315_SPIRIEL);
    x002_scene_load_files(99);
    x022_unit_sync_grid(S315_SPIRIEL);
    ((u8 *)x002_get_unit_record(S315_SPIRIEL))[0x96] = 0;
    ((u8 *)x002_get_unit_record(S315_SPIRIEL))[0x97] = 0;
    x022_wait(10);
    x002_cutscene_end();
}

/* unit 132 turns to AI mode 15 once any of flags 0x250-0x252 is set */
ORIG(0x0605FB10) s32 s315_unit_ai(s16 unit)
{
    if (unit == 0x84
        && (x002_flag_test(0x250) || x002_flag_test(0x251) || x002_flag_test(0x252)))
        x012_unit_set_ai_mode(unit, 15);
    return 0;
}

/* Spiriel off the field */
ORIG(0x0605FBA0) s32 s315_spiriel_off(void)
{
    u8 *rec = (u8 *)x002_get_unit_record(S315_SPIRIEL);

    rec[0x98] = 0;
    rec[0x99] = 0;
    return 1;
}

/* with flag 0x255 (and not 0x52D), Spiriel enters the field (out: her id, -1); 1 when she does */
ORIG(0x0605FBD0) s32 s315_spiriel_enters(s16 *out)
{
    u8 *rec;

    if (x002_flag_test(0x52D))
        return 0;
    if (!x002_flag_test(0x255))
        return 0;
    rec = (u8 *)x002_get_unit_record(S315_SPIRIEL);
    if (rec[0x98] == 3)
        return 0;
    rec[0x98] = 3;
    rec[0x99] = 1;
    out[0] = S315_SPIRIEL;
    out[1] = -1;
    return 1;
}

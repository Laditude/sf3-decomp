/* Engine calls for the scene files (decomp/s3/scenes; S3 V1.001): every export a scene calls, by the names in
 * docs/SCENE_API.md (generated from its tables on 2 Nov 2026, then kept by hand), as unprototyped calls returning s32:
 * pass every argument the original sets, and those it hands on untouched in r4-r7 too (a C call without them loses
 * them). X012 and X022 share 0x06070000: x012_ names in battle, x022_ in the field. A name SCENE_API.md doesn't give
 * is e<slot>. Calls not listed: CALLF(addr, type, (args)) from sf3.h. */
#ifndef SCENE_H
#define SCENE_H
#include "sf3.h"
#include "revised_soundtrack.h"   /* RS_SONG: a scene's map song by the current row (Revised Soundtrack) */
#include "banks.h"     /* the scenario layer: the S1/S2/PD scene C's file loads (tools/decomp/unthunk.py) */

/* ---- types the library shares (lib*.c are compiled one after another into each file's source) ---------------- */
/* a scene's object list entry (lib_objects.c): its places and objects, and where the list sits */
typedef struct {
    u16 *places;                                /* 8 bytes each: s16 id (-1 ends the list), s8 parent, u8 kind */
    u8 *objs;                                   /* 56 bytes each, +52 the object */
    s32 x, y, z;
} SceneList;

#define MOBJ_POOL           0x06053500          /* the model objects: 96 x 36 bytes */
#define MOBJ_FREE           0x7FFFFFFF          /* +28 of a free one */

/* X002 (0x0602A000), export k at base + 12 k */
#define x002_e0                          ((s32 (*)())0x0602A000)   /* export 0 */
#define x002_scene_load_files            ((s32 (*)())0x0602A00C)   /* export 1 */
#define x002_warp_resolve                ((s32 (*)())0x0602A018)   /* export 2 */
#define x002_play_scene_music            ((s32 (*)())0x0602A024)   /* export 3 */
#define x002_prefetch_mpd                ((s32 (*)())0x0602A030)   /* export 4 */
#define x002_chapter_file_id             ((s32 (*)())0x0602A048)   /* export 6 */
#define x002_new_game                    ((s32 (*)())0x0602A078)   /* export 10 */
#define x002_get_unit_record             ((s32 (*)())0x0602A084)   /* export 11 */
#define x002_flag_test                   ((s32 (*)())0x0602A090)   /* export 12 */
#define x002_flag_set                    ((s32 (*)())0x0602A09C)   /* export 13 */
#define x002_flag_clear                  ((s32 (*)())0x0602A0A8)   /* export 14 */
#define x002_flag_toggle                 ((s32 (*)())0x0602A0B4)   /* export 15 */
#define x002_flagbyte_get                ((s32 (*)())0x0602A0C0)   /* export 16 */
#define x002_flagbyte_set                ((s32 (*)())0x0602A0CC)   /* export 17 */
#define x002_flagbyte_inc                ((s32 (*)())0x0602A0D8)   /* export 18 */
#define x002_force_list                  ((s32 (*)())0x0602A0F0)   /* export 20 */
#define x002_force_nibble_get            ((s32 (*)())0x0602A0FC)   /* export 21 */
#define x002_force_nibble_set            ((s32 (*)())0x0602A108)   /* export 22 */
#define x002_force_join                  ((s32 (*)())0x0602A114)   /* export 23 */
#define x002_force_unbench               ((s32 (*)())0x0602A120)   /* export 24 */
#define x002_force_bench                 ((s32 (*)())0x0602A12C)   /* export 25 */
#define x002_force_party_resize          ((s32 (*)())0x0602A138)   /* export 26 */
#define x002_force_set                   ((s32 (*)())0x0602A144)   /* export 27 */
#define x002_friendship_get              ((s32 (*)())0x0602A150)   /* export 28 */
#define x002_friendship_add              ((s32 (*)())0x0602A15C)   /* export 29 */
#define x002_save                        ((s32 (*)())0x0602A168)   /* export 30 */
#define x002_record_backup               ((s32 (*)())0x0602A198)   /* export 34 */
#define x002_unit_recalc                 ((s32 (*)())0x0602A1B0)   /* export 36 */
#define x002_promotion_tier              ((s32 (*)())0x0602A1BC)   /* export 37 */
#define x002_get_leader                  ((s32 (*)())0x0602A1C8)   /* export 38 */
#define x002_spell_data                  ((s32 (*)())0x0602A1D4)   /* export 39 */
#define x002_learn_spell                 ((s32 (*)())0x0602A1E0)   /* export 40 */
#define x002_item_data                   ((s32 (*)())0x0602A1EC)   /* export 41 */
#define x002_can_equip                   ((s32 (*)())0x0602A1F8)   /* export 42 */
#define x002_give_item                   ((s32 (*)())0x0602A204)   /* export 43 */
#define x002_give_item_force             ((s32 (*)())0x0602A210)   /* export 44 */
#define x002_equip                       ((s32 (*)())0x0602A21C)   /* export 45 */
#define x002_remove_item                 ((s32 (*)())0x0602A228)   /* export 46 */
#define x002_item_crack                  ((s32 (*)())0x0602A234)   /* export 47 */
#define x002_item_spell_type             ((s32 (*)())0x0602A24C)   /* export 49 */
#define x002_deals_add                   ((s32 (*)())0x0602A258)   /* export 50 */
#define x002_weapon_skill_entry          ((s32 (*)())0x0602A27C)   /* export 53 */
#define x002_add_hp                      ((s32 (*)())0x0602A294)   /* export 55 */
#define x002_add_mp                      ((s32 (*)())0x0602A2A0)   /* export 56 */
#define x002_add_max_hp                  ((s32 (*)())0x0602A2AC)   /* export 57 */
#define x002_add_at                      ((s32 (*)())0x0602A2C4)   /* export 59 */
#define x002_add_move                    ((s32 (*)())0x0602A2E8)   /* export 62 */
#define x002_weapon_type_index           ((s32 (*)())0x0602A300)   /* export 64 */
#define x002_force_heal                  ((s32 (*)())0x0602A30C)   /* export 65 */
#define x002_item_equip_kind             ((s32 (*)())0x0602A318)   /* export 66 */
#define x002_portrait_id                 ((s32 (*)())0x0602A324)   /* export 67 */
#define x002_cutscene_begin              ((s32 (*)())0x0602A330)   /* export 68 */
#define x002_cutscene_end                ((s32 (*)())0x0602A33C)   /* export 69 */
#define x002_prefetch_exit               ((s32 (*)())0x0602A348)   /* export 70 */
#define x002_opening                     ((s32 (*)())0x0602A354)   /* export 71 */
#define x002_depot_add                   ((s32 (*)())0x0602A36C)   /* export 73 */
#define x002_depot_count                 ((s32 (*)())0x0602A378)   /* export 74 */
#define x002_depot_remove                ((s32 (*)())0x0602A384)   /* export 75 */

/* X003 (0x06036800), export k at base + 12 k */
#define x003_text_init                   ((s32 (*)())0x06036800)   /* export 0 */
#define x003_text_graphics_load          ((s32 (*)())0x0603680C)   /* export 1 */
#define x003_window_open_se              ((s32 (*)())0x06036818)   /* export 2 */
#define x003_window_open                 ((s32 (*)())0x06036824)   /* export 3 */
#define x003_window_close_se             ((s32 (*)())0x06036830)   /* export 4 */
#define x003_window_close                ((s32 (*)())0x0603683C)   /* export 5 */
#define x003_window_clear                ((s32 (*)())0x06036848)   /* export 6 */
#define x003_window_remove_tag           ((s32 (*)())0x06036854)   /* export 7 */
#define x003_window_remove_rect          ((s32 (*)())0x06036860)   /* export 8 */
#define x003_element_alloc               ((s32 (*)())0x06036878)   /* export 10 */
#define x003_element_remove              ((s32 (*)())0x06036890)   /* export 12 */
#define x003_msg_window                  ((s32 (*)())0x060368A8)   /* export 14 */
#define x003_print_codes                 ((s32 (*)())0x060368B4)   /* export 15 */
#define x003_print_string                ((s32 (*)())0x060368C0)   /* export 16 */
#define x003_print_msg                   ((s32 (*)())0x060368D8)   /* export 18 */
#define x003_print_number                ((s32 (*)())0x060368E4)   /* export 19 */
#define x003_print_number_digits         ((s32 (*)())0x060368F0)   /* export 20 */
#define x003_msg_args_clear              ((s32 (*)())0x06036908)   /* export 22 */
#define x003_msg_arg_set                 ((s32 (*)())0x06036914)   /* export 23 */
#define x003_text_style_reset            ((s32 (*)())0x06036920)   /* export 24 */
#define x003_text_colour                 ((s32 (*)())0x0603692C)   /* export 25 */
#define x003_msg_width                   ((s32 (*)())0x0603695C)   /* export 29 */
#define x003_msg_to_buffer               ((s32 (*)())0x06036974)   /* export 31 */
#define x003_cursor_new                  ((s32 (*)())0x06036980)   /* export 32 */
#define x003_text_char                   ((s32 (*)())0x060369A4)   /* export 35 */
#define x003_palette_undim_reset         ((s32 (*)())0x060369B0)   /* export 36 */
#define x003_windows_close_all           ((s32 (*)())0x060369D4)   /* export 39 */
#define x003_debug_menu                  ((s32 (*)())0x060369E0)   /* export 40 */
#define x003_window_palette              ((s32 (*)())0x060369EC)   /* export 41 */
#define x003_cursor_colour               ((s32 (*)())0x060369F8)   /* export 42 */

/* X005 (0x0603C900), export k at base + 12 k */
#define x005_init                        ((s32 (*)())0x0603C900)   /* export 0 */
#define x005_sprite_get_entry            ((s32 (*)())0x0603C90C)   /* export 1 */
#define x005_obj_create                  ((s32 (*)())0x0603C918)   /* export 2 */
#define x005_obj_set_pos                 ((s32 (*)())0x0603C924)   /* export 3 */
#define x005_obj_move_to                 ((s32 (*)())0x0603C930)   /* export 4 */
#define x005_obj_set_script              ((s32 (*)())0x0603C93C)   /* export 5 */
#define x005_obj_set_anim                ((s32 (*)())0x0603C948)   /* export 6 */
#define x005_obj_set_sprite              ((s32 (*)())0x0603C954)   /* export 7 */
#define x005_sprite_register_entry       ((s32 (*)())0x0603C960)   /* export 8 */
#define x005_sprite_register_sheet       ((s32 (*)())0x0603C96C)   /* export 9 */
#define x005_sprite_unregister_sheet     ((s32 (*)())0x0603C978)   /* export 10 */
#define x005_obj_alloc                   ((s32 (*)())0x0603C984)   /* export 11 */
#define x005_obj_free                    ((s32 (*)())0x0603C990)   /* export 12 */
#define x005_camera_set_target           ((s32 (*)())0x0603C99C)   /* export 13 */
#define x005_camera_set_bounds           ((s32 (*)())0x0603C9A8)   /* export 14 */
#define x005_player_set_bounds           ((s32 (*)())0x0603C9B4)   /* export 15 */
#define x005_obj_set_callback            ((s32 (*)())0x0603C9C0)   /* export 16 */
#define x005_obj_face_each_other         ((s32 (*)())0x0603C9CC)   /* export 17 */
#define x005_obj_turn_toward             ((s32 (*)())0x0603C9D8)   /* export 18 */
#define x005_obj_turn_screen             ((s32 (*)())0x0603C9E4)   /* export 19 */
#define x005_obj_wait_move               ((s32 (*)())0x0603C9F0)   /* export 20 */
#define x005_obj_script_player           ((s32 (*)())0x0603C9FC)   /* export 21 */
#define x005_obj_stop                    ((s32 (*)())0x0603CA08)   /* export 22 */
#define x005_obj_script_follow           ((s32 (*)())0x0603CA14)   /* export 23 */
#define x005_camera_angles               (*(s16 **)0x0603CA20)     /* export 24, data: pitch, yaw, roll (0x060418C0) */
#define x005_camera_dist                 (*(s32 **)0x0603CA2C)     /* export 25, data: 16.16 distance, its target (0x060418A0) */
#define x005_input_poll_action           ((s32 (*)())0x0603CA38)   /* export 26 */
#define x005_obj_pool                    (*(u8 **)0x0603CA44)      /* export 27, data: 80 objects of 0x74 bytes (0x060FA000) */
#define x005_obj_wait_script             ((s32 (*)())0x0603CA50)   /* export 28 */
#define x005_camera_get_target           ((s32 (*)())0x0603CA5C)   /* export 29 */
#define x005_debug_camera_begin          ((s32 (*)())0x0603CA68)   /* export 30 */
#define x005_debug_camera_end            ((s32 (*)())0x0603CA74)   /* export 31 */
#define x005_camera_params               (*(u8 **)0x0603CA80)      /* export 32, data: the active camera block (0x06043300) */
#define x005_sprite_table_reset          ((s32 (*)())0x0603CA8C)   /* export 33 */
#define x005_stub                        ((s32 (*)())0x0603CA98)   /* export 34 */
#define x005_effect_load                 ((s32 (*)())0x0603CAA4)   /* export 35 */

/* X022 (0x06070000), export k at base + 12 k */
#define x022_wait                        ((s32 (*)())0x06070000)   /* export 0 */
#define x022_begin                       ((s32 (*)())0x0607000C)   /* export 1 */
#define x022_end                         ((s32 (*)())0x06070018)   /* export 2 */
#define x022_load_file                   ((s32 (*)())0x06070024)   /* export 3 */
#define x022_load_char_sprites           ((s32 (*)())0x06070030)   /* export 4 */
#define x022_load_sprite_sheet           ((s32 (*)())0x0607003C)   /* export 5 */
#define x022_e6                          ((s32 (*)())0x06070048)   /* export 6 */
#define x022_cutscene_start              ((s32 (*)())0x06070060)   /* export 8 */
#define x022_actors_add                  ((s32 (*)())0x0607006C)   /* export 9 */
#define x022_set_talk                    ((s32 (*)())0x06070078)   /* export 10 */
#define x022_join_force                  ((s32 (*)())0x06070084)   /* export 11 */
#define x022_join_force2                 ((s32 (*)())0x06070090)   /* export 12 */
#define x022_give_item_force             ((s32 (*)())0x0607009C)   /* export 13 */
#define x022_give_item_to                ((s32 (*)())0x060700A8)   /* export 14 */
#define x022_portrait_preload            ((s32 (*)())0x060700C0)   /* export 16 */
#define x022_msg_set                     ((s32 (*)())0x060700CC)   /* export 17 */
#define x022_say_keep                    ((s32 (*)())0x060700D8)   /* export 18 */
#define x022_say                         ((s32 (*)())0x060700E4)   /* export 19 */
#define x022_portrait_open               ((s32 (*)())0x060700F0)   /* export 20 */
#define x022_portrait_close              ((s32 (*)())0x060700FC)   /* export 21 */
#define x022_portrait_set                ((s32 (*)())0x06070108)   /* export 22 */
#define x022_portrait_forget             ((s32 (*)())0x06070114)   /* export 23 */
#define x022_say_face                    ((s32 (*)())0x06070120)   /* export 24 */
#define x022_say_face_keep               ((s32 (*)())0x0607012C)   /* export 25 */
#define x022_say_at                      ((s32 (*)())0x06070138)   /* export 26 */
#define x022_say_at_keep                 ((s32 (*)())0x06070144)   /* export 27 */
#define x022_actor_get                   ((s32 (*)())0x06070150)   /* export 28 */
#define x022_actor_set_speed             ((s32 (*)())0x0607015C)   /* export 29 */
#define x022_actor_run_script            ((s32 (*)())0x06070168)   /* export 30 */
#define x022_actor_stop                  ((s32 (*)())0x06070174)   /* export 31 */
#define x022_actor_wait_script           ((s32 (*)())0x06070180)   /* export 32 */
#define x022_actor_walk_to               ((s32 (*)())0x0607018C)   /* export 33 */
#define x022_actor_wait_move             ((s32 (*)())0x06070198)   /* export 34 */
#define x022_actor_set_pos               ((s32 (*)())0x060701A4)   /* export 35 */
#define x022_actor_set_anim              ((s32 (*)())0x060701B0)   /* export 36 */
#define x022_actor_wait_anim             ((s32 (*)())0x060701BC)   /* export 37 */
#define x022_actor_wait_anim_id          ((s32 (*)())0x060701C8)   /* export 38 */
#define x022_actor_hop                   ((s32 (*)())0x060701D4)   /* export 39 */
#define x022_actor_boing                 ((s32 (*)())0x060701E0)   /* export 40 */
#define x022_actor_sprite_mode           ((s32 (*)())0x060701EC)   /* export 41 */
#define x022_actor_turn_toward           ((s32 (*)())0x060701F8)   /* export 42 */
#define x022_actors_face_each_other      ((s32 (*)())0x06070204)   /* export 43 */
#define x022_actor_turn_to               ((s32 (*)())0x06070210)   /* export 44 */
#define x022_actor_vanish_fx             ((s32 (*)())0x0607021C)   /* export 45 */
#define x022_tint_begin                  ((s32 (*)())0x06070228)   /* export 46 */
#define x022_actor_tint                  ((s32 (*)())0x06070234)   /* export 47 */
#define x022_tint_end                    ((s32 (*)())0x06070240)   /* export 48 */
#define x022_camera_follow               ((s32 (*)())0x0607024C)   /* export 49 */
#define x022_camera_follow_sobj          ((s32 (*)())0x06070258)   /* export 50 */
#define x022_camera_set_speed            ((s32 (*)())0x06070264)   /* export 51 */
#define x022_camera_reset_speed          ((s32 (*)())0x06070270)   /* export 52 */
#define x022_camera_move                 ((s32 (*)())0x0607027C)   /* export 53 */
#define x022_camera_wait                 ((s32 (*)())0x06070288)   /* export 54 */
#define x022_camera_obj                  ((s32 (*)())0x06070294)   /* export 55 */
#define x022_camera_rotate               ((s32 (*)())0x060702A0)   /* export 56 */
#define x022_camera_wait_rotate          ((s32 (*)())0x060702AC)   /* export 57 */
#define x022_camera_yaw_to               ((s32 (*)())0x060702B8)   /* export 58 */
#define x022_camera_follow_obj           ((s32 (*)())0x060702C4)   /* export 59 */
#define x022_camrig_start                ((s32 (*)())0x060702DC)   /* export 61 */
#define x022_camrig_bind                 ((s32 (*)())0x060702E8)   /* export 62 */
#define x022_camrig_stop                 ((s32 (*)())0x060702F4)   /* export 63 */
#define x022_camrig_hold                 ((s32 (*)())0x06070300)   /* export 64 */
#define x022_obj_move_to                 ((s32 (*)())0x06070318)   /* export 66 */
#define x022_obj_wait_move               ((s32 (*)())0x06070324)   /* export 67 */
#define x022_obj_set_pos3                ((s32 (*)())0x06070330)   /* export 68 */
#define x022_obj_move_frames             ((s32 (*)())0x0607033C)   /* export 69 */
#define x022_fade_color_ex               ((s32 (*)())0x06070348)   /* export 70 */
#define x022_fade_color                  ((s32 (*)())0x06070354)   /* export 71 */
#define x022_set_color_base              ((s32 (*)())0x06070360)   /* export 72 */
#define x022_flash                       ((s32 (*)())0x0607036C)   /* export 73 */
#define x022_flash_wait                  ((s32 (*)())0x06070378)   /* export 74 */
#define x022_sobj_get                    ((s32 (*)())0x06070384)   /* export 75 */
#define x022_actor_run_script_tgt        ((s32 (*)())0x060703E4)   /* export 83 */
#define x022_actor_run_script_arg        ((s32 (*)())0x060703F0)   /* export 84 */
/* exports 85-92 (6 Nov 2026, from X022's slot table; 93 ask_yes_no 0x0607045C, 94 sprites_free_all 0x06070468 and
   95 actor_balloon 0x06070474 are still defined per file, some as typed CALLFs) */
#define x022_nop85                       ((s32 (*)())0x060703FC)   /* export 85 */
#define x022_spotlight                   ((s32 (*)())0x06070408)   /* export 86 */
#define x022_obj_set_script              ((s32 (*)())0x06070414)   /* export 87 */
#define x022_obj_stop                    ((s32 (*)())0x06070420)   /* export 88 */
#define x022_obj_wait_script             ((s32 (*)())0x0607042C)   /* export 89 */
#define x022_obj_move_xz                 ((s32 (*)())0x06070438)   /* export 90 */
#define x022_obj_wait_move_xz            ((s32 (*)())0x06070444)   /* export 91 */
#define x022_obj_place_xz                ((s32 (*)())0x06070450)   /* export 92 */

/* X012 (0x06070000), export k at base + 12 k */
#define x012_cost_fill                   ((s32 (*)())0x06070000)   /* export 0 */
#define x012_range_clear                 ((s32 (*)())0x0607000C)   /* export 1 */
#define x012_range_cell_clear            ((s32 (*)())0x06070018)   /* export 2 */
#define x012_range_cell_set              ((s32 (*)())0x06070024)   /* export 3 */
#define x012_range_from_cost             ((s32 (*)())0x06070030)   /* export 4 */
#define x012_e5                          ((s32 (*)())0x0607003C)   /* export 5 */
#define x012_unit_move_range_maps        ((s32 (*)())0x06070048)   /* export 6 */
#define x012_attack_overlay              ((s32 (*)())0x06070054)   /* export 7 */
#define x012_battle_deploy               ((s32 (*)())0x06070060)   /* export 8 */
#define x012_battle_tables_mask          ((s32 (*)())0x0607006C)   /* export 9 */
#define x012_unit_place                  ((s32 (*)())0x06070078)   /* export 10 */
#define x012_map_terrain                 ((s32 (*)())0x06070084)   /* export 11 */
#define x012_map_height                  ((s32 (*)())0x06070090)   /* export 12 */
#define x012_mark_weapon_range           ((s32 (*)())0x0607009C)   /* export 13 */
#define x012_mark_spell_range            ((s32 (*)())0x060700A8)   /* export 14 */
#define x012_mark_item_range             ((s32 (*)())0x060700B4)   /* export 15 */
#define x012_list_adjacent               ((s32 (*)())0x060700C0)   /* export 16 */
#define x012_mark_diamond                ((s32 (*)())0x060700CC)   /* export 17 */
#define x012_list_spell_targets          ((s32 (*)())0x060700D8)   /* export 18 */
#define x012_e19                         ((s32 (*)())0x060700E4)   /* export 19 */
#define x012_best_attack_cell            ((s32 (*)())0x060700F0)   /* export 20 */
#define x012_weapon_reach_ring           ((s32 (*)())0x060700FC)   /* export 21 */
#define x012_ai_decide                   ((s32 (*)())0x06070108)   /* export 22 */
#define x012_path_search                 ((s32 (*)())0x06070114)   /* export 23 */
#define x012_round_begin                 ((s32 (*)())0x06070120)   /* export 24 */
#define x012_unit_move_to_group          ((s32 (*)())0x0607012C)   /* export 25 */
#define x012_region_triggers_round       ((s32 (*)())0x06070138)   /* export 26 */
#define x012_find_boss                   ((s32 (*)())0x06070144)   /* export 27 */
#define x012_unit_path_to                ((s32 (*)())0x06070150)   /* export 28 */
#define x012_unit_path_to_partial        ((s32 (*)())0x0607015C)   /* export 29 */
#define x012_path_dirs                   ((s32 (*)())0x06070168)   /* export 30 */
#define x012_path_xy                     ((s32 (*)())0x06070174)   /* export 31 */
#define x012_ai_return_home              ((s32 (*)())0x06070180)   /* export 32 */
#define x012_AI                          ((s32 (*)())0x0607018C)   /* export 33 */
#define x012_unit_slot_flags             ((s32 (*)())0x06070198)   /* export 34 */
#define x012_ai_strategy_item            ((s32 (*)())0x060701A4)   /* export 35 */
#define x012_e36                         ((s32 (*)())0x060701B0)   /* export 36 */
#define x012_unit_set_ai_mode            ((s32 (*)())0x060701BC)   /* export 37 */
#define x012_ai_trigger_param            ((s32 (*)())0x060701C8)   /* export 38 */
#define x012_ai_approach_attack          ((s32 (*)())0x060701D4)   /* export 39 */
#define x012_unit_has_held_triggers      ((s32 (*)())0x060701E0)   /* export 40 */
#define x012_e41                         ((s32 (*)())0x060701EC)   /* export 41 */
#define x012_unit_set_trigger_mask       ((s32 (*)())0x060701F8)   /* export 42 */
#define x012_monster                     ((s32 (*)())0x06070204)   /* export 43 */
#define x012_unit_slot_param             ((s32 (*)())0x06070210)   /* export 44 */
#define x012_ai_move_and_act             ((s32 (*)())0x0607021C)   /* export 45 */
#define x012_unit_has_slot               ((s32 (*)())0x06070228)   /* export 46 */
#define x012_list_targets_for            ((s32 (*)())0x06070234)   /* export 47 */
#define x012_ai_move_to_attack           ((s32 (*)())0x06070240)   /* export 48 */
#define x012_ai_strategy_magic           ((s32 (*)())0x0607024C)   /* export 49 */
#define x012_ai_strategy_heal            ((s32 (*)())0x06070258)   /* export 50 */
#define x012_ai_follow_order             ((s32 (*)())0x06070264)   /* export 51 */
#define x012_unit_move_range             ((s32 (*)())0x06070270)   /* export 52 */
#define x012_ai_return_home_ex           ((s32 (*)())0x0607027C)   /* export 53 */
#define x012_occ_clear                   ((s32 (*)())0x06070288)   /* export 54 */
#define x012_occ_build                   ((s32 (*)())0x06070294)   /* export 55 */
#define x012_occ_get                     ((s32 (*)())0x060702A0)   /* export 56 */
#define x012_unit_is_boss                ((s32 (*)())0x060702AC)   /* export 57 */
#define x012_cell_taken                  ((s32 (*)())0x060702B8)   /* export 58 */
#define x012_unit_weapon_range           ((s32 (*)())0x060702C4)   /* export 59 */
#define x012_ai_attack_from              ((s32 (*)())0x060702D0)   /* export 60 */
#define x012_ai_strategy_weapon          ((s32 (*)())0x060702DC)   /* export 61 */
#define x012_ai_set_point                ((s32 (*)())0x060702E8)   /* export 62 */
#define x012_ai_target_reached           ((s32 (*)())0x060702F4)   /* export 63 */
#define x012_best_ring_cell              ((s32 (*)())0x06070300)   /* export 64 */
#define x012_move_range_from             ((s32 (*)())0x0607030C)   /* export 65 */
#define x012_unit_home_table             ((s32 (*)())0x06070318)   /* export 66 */
#define x012_table_first_monster         ((s32 (*)())0x06070324)   /* export 67 */
#define x012_unit_update_region_mask     ((s32 (*)())0x06070330)   /* export 68 */
#define x012_list_candidates             ((s32 (*)())0x0607033C)   /* export 69 */
#define x012_monster_init                ((s32 (*)())0x06070348)   /* export 70 */
#define x012_unit_clear_status           ((s32 (*)())0x06070354)   /* export 71 */
#define x012_unit_set_ai_byte3           ((s32 (*)())0x06070360)   /* export 72 */
#define x012_tile_is_free                ((s32 (*)())0x0607036C)   /* export 73 */

/* X033 (0x06078000), export k at base + 12 k */
#define x033_new_game                    ((s32 (*)())0x06078000)   /* export 0 */
#define x033_set_class                   ((s32 (*)())0x0607800C)   /* export 1 */
#define x033_level_to                    ((s32 (*)())0x06078018)   /* export 2 */
#define x033_apply_pending_exp           ((s32 (*)())0x06078024)   /* export 3 */
#define x033_weapon_exp                  ((s32 (*)())0x06078030)   /* export 4 */
#define x033_promotion_preview           ((s32 (*)())0x0607803C)   /* export 5 */
#define x033_earlier_force               ((s32 (*)())0x06078048)   /* export 6 */

/* X023 (0x06078000), export k at base + 12 k */
#define x023_shop_menu                   ((s32 (*)())0x06078000)   /* export 0 */
#define x023_weapon_shop                 ((s32 (*)())0x0607800C)   /* export 1 */
#define x023_item_shop                   ((s32 (*)())0x06078018)   /* export 2 */

/* X027 (0x06078000, file 0x1DC): the blacksmith. The Ghidra import maps X033 at 0x06078000 for every scene, so the
 * drafts named a call to X027's export 0 x033_new_game() and dropped its message (26 Nov 2026: 7 scenes; X026's
 * deposit, export 3, lost its label the same way: the HQs' x033_apply_pending_exp(msg) calls) */
#define x027_blacksmith                  ((s32 (*)())0x06078000)   /* export 0 (msg) */

/* X024 (0x0028C000), export k at base + 12 k */
#define x024_church_menu                 ((s32 (*)())0x0028C000)   /* export 0 */
#define x024_church_list_init            ((s32 (*)())0x0028C00C)   /* export 1 */
#define x024_church_select_member        ((s32 (*)())0x0028C018)   /* export 2 */
#define x024_church_close                ((s32 (*)())0x0028C024)   /* export 3 */
#define x024_ask_yes_no                  ((s32 (*)())0x0028C030)   /* export 4 */
#define x024_church_promote_ui           ((s32 (*)())0x0028C03C)   /* export 5 */
#define x024_church_set_msgs             ((s32 (*)())0x0028C048)   /* export 6 */
#define x024_church_can_promote          ((s32 (*)())0x0028C054)   /* export 7 */

/* 1ST, called directly */
#define s1st_slDivFX                     ((s32 (*)())FN1ST(0x06005530))
#define s1st_slTranslate                 ((s32 (*)())FN1ST(0x060055BC))
#define s1st_slCalcPoint                 ((s32 (*)())FN1ST(0x06009BCC))
#define s1st_slLookAt                    ((s32 (*)())FN1ST(0x06009BF8))
#define s1st_slMulFX                     ((s32 (*)())FN1ST(0x0600A6AC))
#define s1st_slAtan                      ((s32 (*)())FN1ST(0x0600A6F0))
#define s1st_SGL                         ((s32 (*)())FN1ST(0x0600CB34))
#define s1st_set_sys_byte                ((s32 (*)())FN1ST(0x0600E59C))
#define s1st_rand16                      ((s32 (*)())FN1ST(0x0600E820))
#define s1st_task_add                    ((s32 (*)())FN1ST(0x06010C64))
#define s1st_task_remove                 ((s32 (*)())FN1ST(0x06010D14))
#define s1st_wait_frames                 ((s32 (*)())FN1ST(0x060111C0))
#define s1st_load_wait                   ((s32 (*)())FN1ST(0x060120D8))
#define s1st_file_load                   ((s32 (*)())FN1ST(0x060124BC))
#define s1st_file_load_wait              ((s32 (*)())FN1ST(0x060124F4))
#define s1st_jingle_wait                 ((s32 (*)())FN1ST(0x0601276C))
#define s1st_sound_cmd                   ((s32 (*)())FN1ST(0x060128E8))
#define s1st_rand_n                      ((s32 (*)())FN1ST(0x060137BC))
#define s1st_vdp1_slot_alloc             ((s32 (*)())FN1ST(0x06013A80))
#define s1st_vdp1_slot_find_free         ((s32 (*)())FN1ST(0x06013C38))
#define s1st_text_cell_addr              ((s32 (*)())FN1ST(0x06013C7C))
#define s1st_fade_wait                   ((s32 (*)())FN1ST(0x06014090))
#define s1st_fade_to_black               ((s32 (*)())FN1ST(0x0601423C))
#define s1st_fade_in                     ((s32 (*)())FN1ST(0x06014260))
#define s1st_debug_print                 ((s32 (*)())FN1ST(0x060142E8))
#define s1st_debug_print_hex             ((s32 (*)())FN1ST(0x0601431C))
#define s1st_debug_print_dec             ((s32 (*)())FN1ST(0x06014354))
#define s1st_slScale                     ((s32 (*)())FN1ST(0x060156F0))
#define s1st_slPutPolygon                ((s32 (*)())FN1ST(0x06015740))   /* SGL: a polygon model drawn (x008.c) */
#define s1st_dma_copy                    ((s32 (*)())FN1ST(0x06016E04))
#define s1st_cpu_copy                    ((s32 (*)())FN1ST(0x06016ED4))
#define s1st___sdivsi3                   ((s32 (*)())0x06020E14)

/* (18 Dec 2026, syc12) the Synchronology after its chapter 4 (the owner's SYC11 "A)"): a game's own chapter END card
 * (the title card with "End": lib_town3.c sc_title_card(n, 1) and its copies in S1's and S2's files) is left out, its
 * summary lines shown before it as ever; what the card leaves behind is done in its place: the fade length 30 and the
 * screen faded to black (its first steps), the music stopped (its jingle's first command; no jingle 0x102), flag 0x119
 * set (after the jingle: X002's heal and save offer follow), flags 0x113 and 0x10F cleared (its last steps). Used as
 * `if (bank_sync_on()) SYNC_OWN_END_CARD(); else <the card>(n, 1);` (no code without BANK_SYNC: bank_sync_on() is 0) */
#define SYNC_OWN_END_CARD() do {                                                                                     \
        (*(volatile u32 *)0x06023AF4) = 30;                                                                           \
        s1st_fade_to_black((*(volatile u32 *)0x06023AF0), 30);                                                        \
        s1st_fade_wait();                                                                                             \
        s1st_sound_cmd(0);                                                                                            \
        x002_flag_set(0x119);                                                                                         \
        x002_flag_clear(0x113);                                                                                       \
        x002_flag_clear(0x10F);                                                                                       \
    } while (0)

/* (18 Dec 2026, syc12c; the lead's Q3 "A)") S1's END sites (X1FURIN2, X1BTL124): S1's card (LIB X1ASPI_H 0x0605F044, its copies
 * X1FURIN2 0x06060810 and X1BTL124 0x0605EF40) never sets the fade length 0x06023AF4: it fades with the scene's own value (90 in
 * X1FURIN2, 15 in X1BTL124), which stays after it. So no store here, the fade with the current 0x06023AF4; the rest as above */
#define SYNC_OWN_END_CARD_S1() do {                                                                                  \
        s1st_fade_to_black((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));                            \
        s1st_fade_wait();                                                                                             \
        s1st_sound_cmd(0);                                                                                            \
        x002_flag_set(0x119);                                                                                         \
        x002_flag_clear(0x113);                                                                                       \
        x002_flag_clear(0x10F);                                                                                       \
    } while (0)

#endif

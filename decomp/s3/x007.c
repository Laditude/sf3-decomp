/* X007 (S3 V1.001, base 0x06054500, file 0x1CA, 37,696 bytes): the battle module, loaded for the whole battle (X008,
 * the field module, takes its place outside battles): the battle's main loop (export 0), unit objects and their sprite
 * sheets, turns, map objects and HUD faces. 28 export slots (0x06054500 + 12 k; slot 19 empty). Exports by slot:
 * docs/SCENE_API.md "4.2 Battle scenes". Functions not in this file are still the original machine code
 * (tools/decomp/hybrid.py).
 *
 * Exports return what the original leaves in r0 where a caller could read it (battle scenes call them; see X002's
 * note). */
#include "sf3.h"
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC, the tier tests (the PC's 16-bit classes) */
#include "wide_spells.h"    /* OPT_WIDE_SPELLS: SPELL_UGET(I), SPELL_ITEM (the PC's 16-bit spell ids) */
#include "spell_slots.h"    /* OPT_SPELL_SLOTS: a unit's spell slot k (SS_ID, SS_LV) */
#include "banks.h"         /* OPT_SCENARIO_BANKS: a bank's battle block (BANK_BATTLE) */
#include "split.h"              /* OPT_SPLIT_BATTLE: the continuation record of a battle that stops partway (X039's code) */
#include "config_page.h"   /* OPT_CONFIG_PAGE: the cursor's, the enemies' and the palette's settings in the game state */
#include "combat_fade.h"   /* OPT_COMBAT_FADE_PCT: the combat fades' lengths (COMBAT_FADE, COMBAT_FADE_ON) */
#include "battle_skip.h"   /* OPT_MENU_BATTLE_SKIP: the overlay x007_skip reads in place of the combat scene (decomp/s3/bskip.c) */
#ifdef PLATFORM_PC
#define BPREP_DEFINE_WANTED 1      /* (the PC's x007_bprep_wanted is the header's bprep_wanted; the Saturn's is X039's) */
#endif
#include "battle_prep.h"   /* OPT_BATTLE_PREP: the battle preparation screen, after the battle's opening (x007_battle) */
#define UM_ANY          (OPT(UNBROKEN_MUSIC) || OPT(UNBROKEN_MUSIC_BATTLE))   /* Unbroken Music (options.h UM_BEGIN ..) */

/* X005 (objects, base 0x0603C900) through its stubs */
#define x005_obj_create     CALLF(0x0603C918, u8 *, (s32, s32, s32, s32))   /* export 2: (code, x, y, z) */
#define x005_obj_set_pos    CALLF(0x0603C924, s32, (u8 *, s32, s32, s32))   /* export 3 */
#define STATIC_LISTS        ((u32 *)0x06023AA0)    /* the statics lists placed (export 2), 4 at most */
#define x005_obj_set_script CALLF(0x0603C93C, s32, (u8 *, u32))    /* export 5 */
#define x005_export0        CALLF(0x0603C900, s32, (void))
#define x005_sheet_loaded   CALLF(0x0603C90C, s32, (s32))          /* export 1: a sheet of this code already there */
#define x005_export13       CALLF(0x0603C99C, s32, (u8 *))
#define x005_export22       CALLF(0x0603CA08, s32, (u8 *))
#define X005_CAMERA         (*(u8 **)0x0603CA20)   /* X005's word 0x0603CA20 (+2 an angle) */
#define x005_export23       CALLF(0x0603CA14, s32, (u8 *))
#define x005_export31       CALLF(0x0603CA74, s32, (void))
#define x005_export26       CALLF(0x0603CA38, s32, (void))
#define x005_export33       CALLF(0x0603CA8C, s32, (void))

/* X006 (the map, base 0x06043D00) */
#define x006_export0        CALLF(0x06043D00, s32, (void))
#define x006_export6        CALLF(0x06043D48, s32, (s32))
#define x005_obj_move_to    CALLF(0x0603C930, s32, (u8 *, s32, s32, s32))   /* export 4: non-blocking */
#define x005_obj_wait_move  CALLF(0x0603C9F0, s32, (u8 *))         /* export 20: until it is there */
#define x005_obj_set_anim   CALLF(0x0603C948, s32, (u8 *, s32))    /* export 6 */
#define x005_obj_set_sprite CALLF(0x0603C954, s32, (u8 *, s32))    /* export 7: -1 rebinds the current sprite */
#define x005_sheet_register CALLF(0x0603C96C, s32, (u32))          /* export 9: a sprite sheet's directory */
#define x005_obj_alloc      CALLF(0x0603C984, u8 *, (void))        /* export 11 */
#define x005_obj_free       CALLF(0x0603C990, s32, (u8 *))         /* export 12 */
#define x005_obj_stop       CALLF(0x0603CA08, s32, (u8 *))         /* export 22 */
#define X005_POOL           (*(u8 **)0x0603CA44)                   /* the object pool: 80 objects of 0x74 bytes */
#if OPT_WIDE_MONSTER_IDS
#define x005_monster_alias  CALLF(0x0603CAD4, s32, (s32))          /* export 39: a monster's sprite row (in X007's
                                                                      table 0x0605CCE0) */
#define x005_monster_sheet  x007_mon_sheet                         /* the look row's sprite first (a HELPER, below), then export 39 */
s32 x007_mon_sheet(s32 id);
#else
#define x005_monster_sheet  CALLF(0x0603CAD4, s32, (s32))          /* export 39: a monster's sprite row (in X007's
                                                                      table 0x0605CCE0) */
#endif

/* X002 */
#define x002_record_stub    CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag_stub      CALLF(0x0602A090, s32, (u32))          /* export 12: an event flag */
#define x002_flag_set_stub  CALLF(0x0602A09C, s32, (u32))        /* export 13 */
#define x002_scene_music    CALLF(0x0602A024, s32, (void))       /* export 3: the scene's music started */
#define x002_prefetch_map   CALLF(0x0602A030, void, (void))      /* export 4: the scene's map and file 0xE5 prefetched */
#define x002_battle_row     CALLF(0x0602A03C, s32, (void))       /* export 5: the battle row's map, music and sheet by
                                                                    scenario (2: the sheet changed) */
#define x002_export79       CALLF(0x0602A3B4, s32, (s32))        /* export 79: the battle's monster kind k (0-7) */
#define x002_export65       CALLF(0x0602A30C, s32, (s32))
#define x002_export81       CALLF(0x0602A3CC, s32, (s16 *))
#define x002_scenario       CALLF(0x0602A3E4, u32, (u32))        /* export 83: the scenario (GS +0x101) set; 0 the
                                                                    next */
#define x002_can_equip      CALLF(0x0602A1F8, s32, (s32, s32))   /* export 42: 0 when the unit may equip the kind */
#define x002_equip          CALLF(0x0602A21C, s32, (s32, s32))   /* export 45: the item in a slot put on */
#define x002_equip_slot     CALLF(0x0602A318, s32, (s32))        /* export 66: 0 weapon, 1 accessory, -1 not worn */
#define x002_flag_clear_stub CALLF(0x0602A0A8, s32, (u32))       /* export 14 */
#define x002_members_stub   CALLF(0x0602A0F0, s32, (s32, s16 *)) /* export 20: characters of a kind (3 in the group
                                                                    and in battle), -1 ended */
#define x002_scene_files    CALLF(0x0602A00C, s32, (s32))        /* export 1: the current scene's files (99: file
                                                                    0xE5 to 0x002D0000) */
#define x002_item_row_stub  CALLF(0x0602A1EC, u8 *, (s32))      /* export 41: an item's 24-byte row */
#define x002_spell_row_stub CALLF(0x0602A1D4, u8 *, (s32))      /* export 39: a spell's 20-byte row */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))       /* export 36: a unit's current stats recomputed */
#define x002_give_item      CALLF(0x0602A204, s32, (s32, s32))   /* export 43: an item into the first free slot (its
                                                                    slot) */
#define x002_item_remove    CALLF(0x0602A228, s32, (s32, s32))   /* export 46: a unit's item slot emptied, the rest
                                                                    moved up */
#define x002_deal_add       CALLF(0x0602A258, s32, (s32))        /* export 50: an item to the deals (row flag 0x10) */
#define x002_depot_add      CALLF(0x0602A36C, s32, (s32))        /* export 73: an item to the HQ's storage (-1: it holds its most) */
#define x002_class_tier_stub CALLF(0x0602A1BC, s32, (s32))         /* export 37: 2 above class 71, 1 above 31 */
#define x002_nibble_stub    CALLF(0x0602A0FC, u32, (u32))          /* export 21: a 4-bit field (a character's force at
                                                                      4 x id) */
#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +0x101 the front */

/* X003 (text and windows, base 0x06036800) */
#define x003_window_close_se CALLF(0x06036830, void, (void *))     /* export 4: a window closed, with its sound */
#define x003_say            CALLF(0x060368A8, void, (s32, s32, s32, s32))   /* export 14: a message (id, x, y, flags) */
#define x003_close_all      CALLF(0x060369D4, void, (void))        /* export 39: the open message windows closed */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* export 23: a message argument (value, kind) */
#define x003_export0        CALLF(0x06036800, s32, (s32))
#define x003_window_new     CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* export 3: (x, y, w, h, 0) */
#define x003_export8        CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* export 8: (window, x, y, w, h) */
#define x003_string         CALLF(0x060368C0, s32, (u32, u32, s32, s32))   /* export 16: an ASCII string at (x, y) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_export28       CALLF(0x06036950, s32, (s32))
#define x003_text_params_reset CALLF(0x06036908, void, (void))     /* export 22: the message parameters cleared */
#define x003_export40       CALLF(0x060369E0, s32, (void))
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_msg_width      CALLF(0x0603695C, s32, (u32))          /* export 29: a message's width as laid out */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_cmd_link       CALLF(0x06036884, void, (s32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_number         CALLF(0x060368E4, s32, (s32, s32, s32, s32, s32))   /* export 19: (value, digits,
                                                                                    window, x, y) */

/* X012 (the battle library, base 0x06070000) */
#define x012_spell_targets  CALLF(0x060700D8, s32, (s32, s32, s32, s16 *, u32))   /* export 18: (unit, spell, level,
                                                                                    out, attr) */
#define x012_item_targets   CALLF(0x060700E4, s32, (s32, s32, s16 *, u32))   /* export 19: (unit, item, out, attr) */
#define x012_is_boss        CALLF(0x060702AC, s32, (s32))          /* export 57 */
#define x012_range_clear    CALLF(0x0607000C, s32, (u32))          /* export 1: every cell of a range map 0xFF */
#define x012_move_range     CALLF(0x06070048, s32, (s32, u32, u32, u32))   /* export 6: (unit, range, cost, attr) */
#define x012_attack_overlay CALLF(0x06070054, s32, (s32, u32, u32))   /* export 7: (unit, range, attr) */
#define x012_path_xy        CALLF(0x06070174, s32, (s32, s32, s16 *, u32, u32))   /* export 31: a path to (x, y) as
                                                                                    waypoints (x, y, out, cost,
                                                                                    attr) */
#define x012_ai_turn        CALLF(0x06070108, s32, (s32, u32, u32, s16 *, s16 *))   /* export 22: (unit, cost,
                                                                                    attr, act, ctx) */
#define x012_export8        CALLF(0x06070060, s32, (void))
#define x012_reinforce      CALLF(0x06070120, s32, (s16 *, u32, u32))   /* export 24: the units joining now into a list
                                                                    (list, cost, attr); their count */
#define x012_slot_flags     CALLF(0x06070198, s32, (s32))          /* export 34: 0x40 inert (not counted for victory) */
#define x012_weapon_range   CALLF(0x0607009C, s32, (s32, s16 *, u32, u32))   /* export 13: (unit, list, range,
                                                                                    attr) */
#define x012_spell_range    CALLF(0x060700A8, s32, (s32, s32, s32, s16 *, u32, u32))   /* export 14: (unit, spell,
                                                                                    level, list, range, attr) */
#define x012_item_range     CALLF(0x060700B4, s32, (s32, s32, s16 *, u32, u32))   /* export 15: (unit, item, list,
                                                                                    range, attr) */
#define x012_list_adjacent  CALLF(0x060700C0, s32, (s32, s16 *, u32, u32))   /* export 16: the force members next to
                                                                                    the unit */
#define x002_overlay_in     CALLF(0x0602A330, s32, (void))         /* X002 export 68: file 0x1D7 to 0x06070000 (flag
                                                                      0x103) and its export 1 */

/* X013 (battle results, base 0x06080000) */
#define x013_partners       CALLF(0x06080024, s32, (s32, s16 *))   /* export 3: a unit's support partners, {id,
                                                                      band} pairs */
#define x013_friend_level   CALLF(0x06080084, s32, (s32, s32))     /* export 11: two units' friendship level 0-4 */
#define x013_combat         CALLF(0x06080000, s32, (s32, s16 *))   /* export 0: an action's combat (unit, act) */
#define x013_export4        CALLF(0x06080030, s32, (s32))
#define x013_equip_bonus    CALLF(0x0608003C, s32, (s32, s32))     /* export 5: an attacker's item bonus against a
                                                                      target */

/* X011 (base 0x06068000) */
#define x011_spell_pick     CALLF(0x06068060, s32, (s32, s32 *, u32))   /* export 8: one of a unit's spells picked
                                                                         (its slot; the level into *lvl; a cursor
                                                                         function; -1 cancelled) */
#define x011_item_pick      CALLF(0x0606806C, s32, (s32, s32, s32))   /* export 9: one of a unit's items picked (its
                                                                         slot; -1 cancelled) */
#define x011_item_menu      CALLF(0x06068084, s32, (s32))          /* export 11: the item menu (use, give, equip, drop;
                                                                      -1 closed) */
#define x011_answer         CALLF(0x06068090, s32, (void))         /* export 12: the answer to the question shown (X002
                                                                      asks one the same way) */
#define x011_battle_menu    CALLF(0x060680D8, s32, (s32, s32, s32, s32))   /* export 18: the battle command menu
                                                                         (unit, disabled, special icon, 0) */
#define x011_export19       CALLF(0x060680E4, s32, (s32, s32))
#define x011_export20       CALLF(0x060680F0, s32, (s32))
#define DE_PICK
#include "damage_estimate.h" /* OPT_DAMAGE_ESTIMATE: the target's HP bar shows what the action would do (de_amount, de_pulse) */
#define x011_map_menu       CALLF(0x060680FC, s32, (s32))          /* export 21: the battle map's menu (-1 closed) */

/* 1ST */
#define s1st_task_add       CALLF(FN1ST(0x06010C64), s32, (u32, s32))     /* a task (function, priority) */
#define s1st_task_remove    CALLF(FN1ST(0x06010D14), s32, (void *))       /* a task removed by its function */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (u32))          /* a text handle freed */
#define s1st_clear_words    CALLF(FN1ST(0x0601706C), void, (u32, s32))    /* n words cleared */
#define s1st_debug_value    CALLF(FN1ST(0x0601431C), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_debug_value2   CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* the same, shorter */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_load_part      CALLF(FN1ST(0x060124DC), s32, (s32, u32, u32, u32))   /* part of a file (id, address, byte
                                                                              offset, size) */
#define s1st_rand16         CALLF(FN1ST(0x0600E820), s32, (void))         /* a random 16-bit value */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_shr            CALLF(0x06020D3C, u32, (u32, s32))     /* r4 >> r5, unsigned */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle (texts, gouraud tables) */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, s32, s32))
#define s1st_15174          CALLF(FN1ST(0x06015174), s32, (s32, u32, u32, s32))   /* (17, list, function, 1) */
#define s1st_152A0          CALLF(FN1ST(0x060152A0), s32, (s32, u32, s32))        /* (34, list, 0) */
/* 1ST's 3D helpers around a polygon list's draw (roles to come) */
#define s1st_15620          CALLF(0x06015620, s32, (void))
#define s1st_055BC          CALLF(FN1ST(0x060055BC), s32, (s32, s32, s32))
#define s1st_156F0          CALLF(FN1ST(0x060156F0), s32, (s32, s32, s32))
#define s1st_09B54          CALLF(FN1ST(0x06009B54), s32, (s32))
#define s1st_09ADC          CALLF(0x06009ADC, s32, (s32))
#define s1st_09A64          CALLF(0x06009A64, s32, (s32))
#define s1st_170DC          CALLF(FN1ST(0x060170DC), s32, (u32))
#define s1st_15650          CALLF(0x06015650, s32, (void))
#define s1st_15676          CALLF(0x06015676, s32, (void))
#define s1st_09BCC          CALLF(FN1ST(0x06009BCC), s32, (s32, s32, s32, s32 *))   /* a point (x, y, z) through the
                                                                                    matrix into out */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define TEX_TABLE           (*(u16 **)0x06021924)  /* 1ST's texture entries: 4 words each */
#define TEX_POS             (*(s16 **)0x06021920)  /* a word per texture */
#define TEX_KIND            (*(u8 **)0x0602191C)   /* a byte per texture */
#define DEBUG_MODE          DEBUG_ONLY(MEM8(0x06023A1E))
/* X007_TIGHT (2 Dec 2026, rfriend4/x7r): X007 is at its room's limit, so whenever a feature that adds code here is on (Restored Friendships, Battle Skip,
 * Smart Target) the loops over the characters 0-59 and the monsters 0x80-0xBB that the original wrote twice (once a range) are one loop over ALL_UNITS
 * (the same units in the same order, the same tests), and the other shared-code rewrites below apply: about 40-60 bytes a loop. With every one of them off
 * the original shape stays, so the baseline's packed module is byte for byte the same. Another item that adds code to X007 ORs its switch in here
 * (defined()-safe: a switch absent from options.h counts as off) */
#ifndef OPT_RESTORED_FRIENDSHIPS
#define OPT_RESTORED_FRIENDSHIPS 0
#endif
#ifndef OPT_MENU_BATTLE_SKIP
#define OPT_MENU_BATTLE_SKIP 0
#endif
#ifndef OPT_MENU_SMART_TARGET
#define OPT_MENU_SMART_TARGET 0
#endif
#ifndef OPT_WIDE_MONSTER_IDS
#define OPT_WIDE_MONSTER_IDS 0
#endif
/* (dbr 4 Dec 2026) Wide monster ids with Retail debug mode on (the debug code's own bytes kept) was 18 bytes over the room in the all-in-one: the same
 * rewrites then apply (DEBUG_ROOM is the switch of Retail debug mode). With either off, nothing changes. (13 Dec 2026) Battle preparation: its call
 * after the battle's opening in x007_battle (about 100 bytes, X002's until then) */
#ifndef OPT_BATTLE_PREP
#define OPT_BATTLE_PREP 0
#endif
#define X007_TIGHT          (OPT_RESTORED_FRIENDSHIPS || OPT_MENU_BATTLE_SKIP || OPT_MENU_SMART_TARGET || OPT_BATTLE_PREP \
                             || (OPT_WIDE_MONSTER_IDS && OPT_DEBUG_ROOM && !OPT_STRIP_DEBUG))
#define ALL_UNITS(id)       (id) = 0; (id) <= 0xBB; (id) = (id) == 59 ? 0x80 : (id) + 1
#define PAD                 (*(volatile s16 *)0x060214AC)  /* the buttons held */
#define s1st_callbacks_reset CALLF(FN1ST(0x06010BA8), void, (void))       /* the frame callbacks (0x06024340, 20) cleared */
#define s1st_13814          CALLF(FN1ST(0x06013814), s32, (s32))
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_137BC          CALLF(FN1ST(0x060137BC), s32, (s32))
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* signed a / b */
#define s1st_057E0          CALLF(FN1ST(0x060057E0), s32, (s32))          /* (an angle) */
#define s1st_0A6AC          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))
#define s1st_0A6F0          CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle from (dz, dx) */
#define s1st_0A6B8          CALLF(FN1ST(0x0600A6B8), s32, (s32))          /* a length from its square */
#define s1st_0A6E4          CALLF(FN1ST(0x0600A6E4), s32, (s32))          /* 0x0600A6B8's << 8 */
#define s1st_15740          CALLF(FN1ST(0x06015740), s32, (u32))          /* a polygon list drawn */
#define s1st_load_file      CALLF(FN1ST(0x060124F4), s32, (s32, u32))     /* a file loaded (id, address) */
#define s1st_load_cb        CALLF(FN1ST(0x06012238), s32, (s32, u32, s32, s32, u32, u32))   /* part of a file queued (id,
                                                                    address, byte offset, size, a function called when
                                                                    it is in, its argument) */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* part of a file (id, address, byte offset,
                                                                    size) */
#define s1st_queue_load     CALLF(FN1ST(0x060124BC), void, (s32, u32))    /* a file queued (id, address) */
/* OPT_BATTLE_PREP: whether this battle's screen is read at all (battle_prep.h bprep_wanted): on the Saturn X039's x039_bprep_wanted,
 * called by address (BPREP_AT_WANTED: X002's caller until 13 Dec 2026, which had no room for it) */
#ifdef PLATFORM_PC
#define x007_bprep_wanted(bank) bprep_wanted(bank)
#else
#define x007_bprep_wanted(bank) CALLF(BPREP_AT_WANTED, s32, (u32))(bank)
#endif
#define s1st_fade_in        CALLF(FN1ST(0x06014260), void, (s32, s32))
#define s1st_fade_black     CALLF(FN1ST(0x0601423C), void, (s32, s32))
#define s1st_fade_white     CALLF(FN1ST(0x06014284), void, (s32, s32))
#define s1st_fade_wait      CALLF(FN1ST(0x06014090), void, (void))
#define s1st_10708          CALLF(FN1ST(0x06010708), void, (void))
#define s1st_task_off       CALLF(FN1ST(0x060150CC), void, (void))
#define s1st_150F0          CALLF(FN1ST(0x060150F0), void, (void))
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))
#define s1st_128C8          CALLF(FN1ST(0x060128C8), void, (void))
#define s1st_heap           CALLF(FN1ST(0x06011878), s32, (s32, u32, s32, s32))   /* the heap laid over an area (0xC000,
                                                                    base, size, 0 / 1 back); non-zero: modules lost */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_11718          CALLF(FN1ST(0x06011718), void, (void))
#define s1st_load_flush     CALLF(FN1ST(0x06011F7C), void, (void))        /* the load queue flushed */

/* the battle overlay at 0x06088000 (combat scenes and the battle menus load there): its export k's stub */
#define OVL88(k)            (0x06088000 + 12 * (k))

/* 1ST 0x06020DDE: v >> 21 (arithmetic), the libgcc shift the original calls for it (r4 in, r4 out; it touches only
 * r4 and T), called the same way so that the calls match */
static inline __attribute__((always_inline)) s32 s1st_asr21(s32 v)
{
#ifdef PLATFORM_PC
    return v >> 21;                         /* PLATFORM_PC: the shift itself */
#else
    register s32 r4 __asm__("r4") = v;
    __asm__ volatile("jsr @%1\n\tnop" : "+r"(r4) : "r"(0x06020DDE) : "pr", "t");
    return r4;
#endif
}

/* 1ST 0x06020DFC: v >> 8 (arithmetic), the same libgcc shift chain entered for 8 places */
static inline __attribute__((always_inline)) s32 s1st_asr8(s32 v)
{
#ifdef PLATFORM_PC
    return v >> 8;                          /* PLATFORM_PC: the shift itself */
#else
    register s32 r4 __asm__("r4") = v;
    __asm__ volatile("jsr @%1\n\tnop" : "+r"(r4) : "r"(0x06020DFC) : "pr", "t");
    return r4;
#endif
}

/* a world coordinate (16.16) to its cell (32 units), rounding toward 0 */
#define CELL_OF(v) s1st_asr21((v) < 0 ? (v) + 0x1FFFFF : (v))

/* X007's own data and exports through their stubs */
#define UNIT_OBJ            ((u8 **)0x0605DCD0)    /* a unit's object by id (192: characters 0-59, the map's objects
                                                      60-90, monsters from 128) */
#define SHEETS_CHAR         ((u32 *)0x0605D840)    /* the characters' sprite sheets (60) */
#define SHEETS_OTHER        ((u32 *)0x0605D930)    /* the other sprite sheets (16) */
#define TEXT_HANDLES        ((u32 *)0x0605DCC0)    /* 4 text handles: the 8 x 8 icons (export 11) */
#define TEXT_LAYOUT         ((u32 *)0x0605DC90)    /* their layouts (VRAM addresses) */
#define ICON_CMDS           ((u8 **)0x0605DCA0)    /* the icons' sprite commands by slot (export 10) */
#define OBJECTS             ((u8 **)0x0605DBC0)    /* the map objects by number (export 21 spawns them) */
#define RANGE_MAP           ((const u8 *)0x060B9000)   /* 64 x 64 cells, X012's range marks */
#define EVENT_MAP           ((const u8 *)0x060B8000)   /* 64 x 64 cells: high nibble the kind, low nibble an id */
#define UNITS_N             (*(s32 *)0x0605DBB0)   /* the units listed in 0x0605DB14 (signed) */
#define UNITS               ((s16 *)0x0605DB14)
#define MENU_UNIT           (*(s32 *)0x0605DB10)   /* the unit whose menu is open */
#define MENU_KIND           (*(s32 *)0x0605DB0C)   /* its menu: 0 weapons, 1 spells, 2 items */
#define MAP_OBJ             (*(u8 **)0x0605DC8C)   /* the object of code 0x4000 export 17 makes (+108 itself) */
#define ACTION              ((s16 *)0x0605DC00)    /* the action: +0 kind (0 attack), +6 count, +8 the targets */
#define TURN_CUR            (*(s16 *)(GS + 44 + *(s16 *)(GS + 42) * 2))   /* the unit whose turn it is (GS +42 the
                                                                    index into the order at GS +44) */
#define REINFORCE           ((s16 *)0x060C8000)    /* the units joining (X012 export 24) */
/* X039 (voices, at 0x060C0100 during battles) */
#define x039_voice          CALLF(0x060C0100, void, (s32, s32))    /* slot 0: a clip (file, sector offset) */
#define x039_export2        CALLF(0x060C0118, void, (void))
#define SCENE_HOOK(k)       (0x0605E000 + 12 * (k))   /* the battle file's slots */
#define x007_unit_obj_stub  CALLF(0x0605450C, u8 *, (s32))         /* export 1 */

/* X007's functions not decompiled yet */

void x007_units_sprite_mode(const s16 *list, s32 n, s32 mode);
u8 *x007_event_find(s32 kind, s32 id, s32 dir);
s32 x007_units_list(s16 *out);
s32 x007_sprite_cmd_set(s32 list, u8 *c, s32 handle, u32 vram, s32 w, s32 h, u32 src, s32 m, s32 v);
s32 x007_icon_show(s32 list, s32 k, s32 x, s32 y, s32 slot);
s32 x007_unit_on_cell(s32 x, s32 y);
void x007_unit_obj_create(u32 id);
void x007_statics_place(u32 list, s32 id);
void x007_unit_appear(s32 id);
void x007_sheets_load(void);
s32 x007_target_pick(s32 unit, s16 *act, s32 mode, s32 arg);
void x007_map_objects_create(void);
s32 x007_table_lookup(s32 a, s32 b, const s32 *t);

/* ---- small helpers ---------------------------------------------------------------------------------------------- */

/* nothing (called from the main loop and 0x06057418) */
__attribute__((noipa)) ORIG(0x0605510C) void x007_nothing(void)
{
}

__attribute__((noipa)) ORIG(0x06055110) s32 x007_zero(void)
{
    return 0;
}

__attribute__((noipa)) ORIG(0x06055464) void x007_nothing2(void)
{
}

/* export 13: 0 */
__attribute__((noipa)) ORIG(0x0605B0D4) s32 x007_export13(void)
{
    return 0;
}

/* ---- unit objects (0x0605DCD0) ---------------------------------------------------------------------------------- */

/* export 1: a unit's object (ids up to 191), else 0. OPT_RESERVES_ALWAYS in the PD's battles (BANK_PD_COMBAT, the PD
 * Standalone; round 42, RA2: any team, the highest id deployed the leader, x012_battle_deploy): the battle scenes' intros
 * (X1BTLP01-P10, by game state +0x102: 1 Synbios) put the camera on and walk unit 0 through X022's actor calls, which come
 * here; with the hero not in the team his missing object stands for the leader's (game state +0x100) instead of X022's
 * dummy */
ORIG(0x0605B9F4) u8 *x007_unit_obj(u32 id)
{
    if (OPT(RESERVES_ALWAYS) && BANK_PD_COMBAT && id == 0 && !UNIT_OBJ[0]) id = GS[0x100];
    return id <= 0xBF ? UNIT_OBJ[id] : 0;
}

/* export 5: the address of a unit's object entry */
ORIG(0x0605B9C8) u8 **x007_unit_obj_slot(s32 id)
{
    return &UNIT_OBJ[id];
}

/* export 4: a free id for a map object: one past the highest of 61-90 in use (61 when none), -1 when 90 is */
ORIG(0x0605B998) s32 x007_object_id_alloc(void)
{
    s32 last = 60, i;
    for (i = 61; i <= 90; i++)
        if (UNIT_OBJ[i]) last = i;
    last++;
    return last == 91 ? -1 : last;
}

/* every unit's object entry cleared */
ORIG(0x0605B9D8) void x007_unit_obj_clear(void)
{
    s1st_clear_words((u32)UNIT_OBJ, 0xC0);
}

/* export 18: a character's (0-59) or monster's (128-187) object freed (X005 export 12) and its entry cleared */
ORIG(0x06055070) void x007_unit_obj_free(u32 id)
{
    u8 **p = 0;
#if X007_TIGHT
    if (id <= 59 || id - 128 <= 59) p = &UNIT_OBJ[id];
#else
    if (id <= 59) p = &UNIT_OBJ[id];
    if (id - 128 <= 59) p = &UNIT_OBJ[id];
#endif
    if (p && *p) {
        x005_obj_free(*p);
        *p = 0;
    }
}

/* export 26: a character's or monster's object replaced: the one there freed and obj put in its place (nothing when
 * the entry is empty) */
ORIG(0x060550BC) void x007_unit_obj_replace(u32 id, u8 *obj)
{
    u8 **p = 0;
#if X007_TIGHT
    if (id <= 59 || id - 128 <= 59) p = &UNIT_OBJ[id];
#else
    if (id <= 59) p = &UNIT_OBJ[id];
    if (id - 128 <= 59) p = &UNIT_OBJ[id];
#endif
    if (p && *p) {
        x005_obj_free(*p);
        *p = obj;
    }
}

/* ---- sprite sheets ---------------------------------------------------------------------------------------------- */

/* the sheet at 0x002E8000 registered and a unit's object rebound to its sprite */
ORIG(0x06054D80) s32 x007_unit_sprite_reload(s32 id)
{
    x005_sheet_register(0x002E8000);
    return x005_obj_set_sprite(x007_unit_obj(id), -1);
}

/* export 24: every sprite sheet registered again: the characters' (0x0605D840) and the others (0x0605D930) that are
 * loaded, then the scene's (0x00210000) */
ORIG(0x06054DB4) s32 x007_sheets_register(void)
{
    s32 i;
#if X007_TIGHT
    for (i = 0; i <= 75; i++)                           /* the two tables are one run of 76 words (0x0605D840 + 60 * 4 = 0x0605D930) */
        if (SHEETS_CHAR[i]) x005_sheet_register(SHEETS_CHAR[i]);
#else
    for (i = 0; i <= 59; i++)
        if (SHEETS_CHAR[i]) x005_sheet_register(SHEETS_CHAR[i]);
    for (i = 0; i <= 15; i++)
        if (SHEETS_OTHER[i]) x005_sheet_register(SHEETS_OTHER[i]);
#endif
    return x005_sheet_register(0x00210000);
}

/* export 20: the sheets registered again (export 24) and a unit's object rebound to its sprite */
ORIG(0x06054E14) s32 x007_unit_sprite_refresh(s32 id)
{
    u8 *o = x007_unit_obj(id);
    s32 r = x007_sheets_register();
    if (o) r = x005_obj_set_sprite(o, -1);
    return r;
}

/* ---- markers -------------------------------------------------------------------------------------------------- */

/* export 6: object k's byte +92 (0x0605DBC0) cleared when it exists; returns 4 k (what the original leaves) */
ORIG(0x06055448) s32 x007_object_clear92(s32 k)
{
    u8 *p = OBJECTS[k];
    if (p) p[92] = 0;
    return k << 2;
}

/* the marker object of a unit (an object of the pool running the script 0x0605D578 with the unit's object as its
 * parent, +0x6C), or 0 */
ORIG(0x06055CF8) u8 *x007_unit_marker(s32 id)
{
    u8 *u = x007_unit_obj_stub(id), *p;
    s32 i;
    if (!u) return 0;
    p = X005_POOL;
    for (i = 0; i <= X005_OBJ_LAST; i++, p += 0x74)
        if (*(u32 *)p == 0x0605D578 && *(u8 **)(p + 0x6C) == u) return p;
    return 0;
}

/* a unit's marker freed */
ORIG(0x06055D44) void x007_unit_marker_free(s32 id)
{
    u8 *m = x007_unit_marker(id);
    if (m) x005_obj_free(m);
}

/* a unit's marker set to animation v & 15, v kept at +0x6A */
ORIG(0x06055D64) void x007_unit_marker_anim(s32 id, s16 v)
{
    u8 *m = x007_unit_marker(id);
    if (m) {
        x005_obj_set_anim(m, v & 15);
        *(s16 *)(m + 0x6A) = v;
    }
}

/* an object callback (X005): its +8 word turned on by 0x2000 each frame */
ORIG(0x06056070) void x007_spin_callback(u8 *o)
{
    *(u16 *)(o + 8) += 0x2000;
}

/* ---- map objects ----------------------------------------------------------------------------------------------- */

/* export 22: units appearing (export 21) for a list of ids ended by -1; returns -1 */
ORIG(0x060565F8) s32 x007_objects_spawn(const s16 *list)
{
    for (; *list != -1; list++) x007_unit_appear(*list);
    return -1;
}

/* the task 0x06056758 removed */
ORIG(0x06056898) s32 x007_task_6758_remove(void)
{
    return s1st_task_remove((void *)0x06056758);
}

/* a condition word: -1 always; bit 12 set: event flag v & 0xFFF set; else flag v clear */
ORIG(0x06057248) s32 x007_condition(s32 v)
{
    if (v == -1) return 1;
    if (!(v & 0x1000)) return !x002_flag_stub(v);
    return x002_flag_stub(v & 0xFFF);
}

/* ---- units ----------------------------------------------------------------------------------------------------- */

/* export 27: the terrain (low nibble of the attribute map 0x060B6000) under a unit; 0 for -1 */
ORIG(0x06059950) s32 x007_unit_terrain(s32 unit)
{
    u8 *r;
    if (unit == -1) return 0;
    r = x002_record_stub(unit);
    return ((s16 *)0x060B6000)[r[0x7E] * 64 + r[0x7C]] & 15;
}

/* the overlay's export 0 with what its export 73 gives for a unit (X014: its model read ahead) */
ORIG(0x06059A48) s32 x007_ovl_73_0(s32 unit)
{
    return CALLF(OVL88(0), s32, (s32))(CALLF(OVL88(73), s32, (s32))(unit));
}

/* a for a monster (bit 7) of class 119 (record +0x78), else b. OPT_SCENARIO_BANKS: b in an S1 or S2 battle (their X007
 * has no such pick; their 119 is the Masked Mage, not S3's Bulzome Golem: banks.h BANK_BATTLE_S1S2) */
ORIG(0x06059A64) s32 x007_pick_class119(s32 unit, s32 a, s32 b)
{
#if OPT_SCENARIO_BANKS
    if (BANK_BATTLE_S1S2) return b;
#endif
    if ((unit & 0x80) && MON_LEGACY(x002_record_stub(unit)) == 119) return a;
    return b;
}

/* how many of a unit's carried items (+0x30, 4 words) are item */
ORIG(0x0605B01C) s32 x007_item_count(s32 unit, s32 item)
{
    s16 *it = (s16 *)(x002_record_stub(unit) + 0x30);
    s32 n = 0, k;
    for (k = 0; k <= 3; k++)
        if ((it[k] & ITEM_ID_MASK) == item) n++;
    return n;
}

/* ---- texts and windows ----------------------------------------------------------------------------------------- */

/* export 12: the 4 text handles (0x0605DCC0) freed; returns 0 */
ORIG(0x0605B170) s32 x007_texts_free(void)
{
    s32 k;
    for (k = 0; k <= 3; k++) s1st_text_free(TEXT_HANDLES[k]);
    return 0;
}

/* the window 0x0605D774 closed (X003 export 4) and the texts freed, when it is open */
ORIG(0x0605B61C) void x007_window_close(void)
{
    if (*(void **)0x0605D774) {
        x003_window_close_se(*(void **)0x0605D774);
        *(void **)0x0605D774 = 0;
        x007_texts_free();
    }
}

/* a question: message msg at (160, 152), X011's answer, the message windows closed; returns the answer */
ORIG(0x0605B648) s32 x007_ask(s32 msg)
{
    s32 r;
    x003_say(msg, 0xA0, 0x98, 1);
    r = x011_answer();
    x003_close_all();
    return r;
}

/* a sprite sheet registered (X005 export 9), its address shown in debug mode at (32, 3) and sound 0x200 there */
ORIG(0x060549F4) void x007_sheet_register_dbg(u32 sheet)
{
    s1st_debug_value(sheet, 32, 3);
    x005_sheet_register(sheet);
    if (DEBUG_MODE) s1st_sound(0x200);
}

#if OPT_WIDE_MONSTER_IDS
/* OPT_WIDE_MONSTER_IDS: a monster type's sprite row: the battle's look row (bank column sprite_sheet, WIDE_MONSTER_IDS.md phase 5),
 * else X005 export 39's alias pairs, as X005's x005_monster_alias read them before 16 Nov 2026 (that function with the look inside
 * finds no free part in the packed X005; this module is the export's only caller). Every call of export 39 here goes through it
 * (x005_monster_sheet). A HELPER (not an original function) in the dead tail of x007_search's slot (its C ends at 0x0605A134) */
HELPER(0x0605A134)
__attribute__((noinline, noclone))
ORIG(0x0605A134) s32 x007_mon_sheet(s32 id)
{
    s32 v = mon_look_sprite((u16)id);
    if (v >= 0 && v < 192) return v;                 /* (13 Dec 2026, review) the tables have 192 rows, as the HUD's test below */
    return x005_monster_alias(id);
}
#endif

/* a unit's sprite sheet loaded to 0x002E8000 (1ST 0x060124DC): a character's from its row of 0x0605C650 (28 bytes:
 * id, file, then {sector, size / 16} at +8 + 8 tier for its class tier, X002 export 37; a character not in the 60 rows
 * reads past them), a monster's from file 0xC3 at its sprite row of 0x0605CCE0 (X005 export 39 of record +0x78) */
ORIG(0x06054CE0) void x007_unit_sheet_load(u32 id)
{
    u8 *p;
    s32 i, file, t;
    u16 sec, size;
    if (id <= 59) {
        p = (u8 *)0x0605C650;
        for (i = 0; *(s16 *)p != id; p += 28)
            if (++i > 59) {
                p += 28;
                break;
            }
        t = x002_class_tier_stub(id) * 8 | 4;
        file = *(s16 *)(p + 2);
        sec = *(u16 *)(p + t + 4);
        size = *(u16 *)(p + t + 6);
    } else {
#if OPT_WIDE_MONSTER_IDS
        s32 hud = mon_look_hud((u16)MON_ID(x002_record_stub(id)));       /* the look row's HUD figure (phase 5) */
        p = (u8 *)0x0605CCE0 + (hud >= 0 && hud < 192 ? hud : x005_monster_sheet(MON_ID(x002_record_stub(id)))) * 4;   /* the table has 192 rows (review 2, 10) */
#else
        p = (u8 *)0x0605CCE0 + x005_monster_sheet(MON_ID(x002_record_stub(id))) * 4;
#endif
        sec = *(u16 *)p;
        size = *(u16 *)(p + 2);
        file = 0xC3;
    }
    if (file) s1st_load_part(file, 0x002E8000, sec * 0x800, size << 4);
}

/* the units' objects: the entries cleared, then each character (0-59) and monster (128-187) on the current front
 * (+0x98 the front, game state +0x101) and on the field (+0x99) gets its object (0x06054E44) */
ORIG(0x06054FCC) void x007_unit_objs_create(void)
{
    s32 i;
    u8 *r;
    x007_unit_obj_clear();
#if X007_TIGHT
    for (ALL_UNITS(i)) {
        r = x002_record_stub(i);
        if (r[0x98] == GS[0x101] && r[0x99]) x007_unit_obj_create(i);
    }
#else
    for (i = 0; i <= 59; i++) {
        r = x002_record_stub(i);
        if (r[0x98] == GS[0x101] && r[0x99]) x007_unit_obj_create(i);
    }
    for (i = 0; i <= 59; i++) {
        r = x002_record_stub(i + 128);
        if (r[0x98] == GS[0x101] && r[0x99]) x007_unit_obj_create(i + 128);
    }
#endif
}

/* the active front's static objects (the scene's list for it, *0x0605E180 [(front - 1) & 3]) placed from the first
 * free map id (exports 4, 2); the four words 0x06023AA0 cleared first */
ORIG(0x06055114) void x007_statics_create(void)
{
    u32 t = (*(u32 **)0x0605E180)[(GS[0x101] - 1) & 3];
    s32 k;
    for (k = 0; k <= 3; k++) ((u32 *)0x06023AA0)[k] = 0;
    if (t) x007_statics_place(t, x007_object_id_alloc());
}

/* map object k shaken: for 16 frames its angle +8 moves by the difference of two random values / 16, then is put
 * back */
ORIG(0x06055304) void x007_object_shake(s32 k)
{
    u8 *o = OBJECTS[k];
    s16 a0, *a;
    s32 i, r1, r2;
    if (!o) return;
    a = (s16 *)(o + 8);
    a0 = *a;
    for (i = 0; i <= 15; i++) {
        r1 = s1st_rand16();
        r2 = s1st_rand16();
        *a += r1 / 16 - r2 / 16;
        s1st_frame_wait(1);
    }
    *(s16 *)(o + 8) = a0;
}

/* export 7: map object k (a chest) shut: its lid's angle +6 through the 16 values of 0x0605D2E0 (0x2400 down to
 * 0, a bounce), a frame each, sound 0x20E at the ninth. Returns the last wait's r0 (4 k without the object) */
ORIG(0x06055390) s32 x007_lid_shut(s32 k)
{
    u8 *o = OBJECTS[k];
    s32 i, r = k << 2;
    if (!o) return r;
    for (i = 0; i <= 15; i++) {
        *(s16 *)(o + 6) = ((const s16 *)0x0605D2E0)[i];
        if (i == 8) s1st_sound(0x20E);
        r = s1st_frame_wait(1);
    }
    return r;
}

/* export 8: map object k (a chest) opened: sound 0x20D, then its lid's angle +6 through the 16 values of 0x0605D300
 * (0x400 up to 0x2800), a frame each. Returns the last wait's r0 (4 k without the object) */
ORIG(0x060553F4) s32 x007_lid_open(s32 k)
{
    u8 *o = OBJECTS[k];
    s32 i, r = k << 2;
    if (!o) return r;
    s1st_sound(0x20D);
    for (i = 0; i <= 15; i++) {
        *(s16 *)(o + 6) = ((const s16 *)0x0605D300)[i];
        r = s1st_frame_wait(1);
    }
    return r;
}

/* an object callback: while the object (not held, +93) has a move target (+0x3C x, +0x44 z, 16.16; x 0x80000000
 * none), its height +0x40 is set to minus twice the ground there: the height map 0x060B2000 (64 x 64 cells of 32
 * units, 4 corner bytes each) interpolated across the cell */
ORIG(0x06055468) void x007_ground_target(u8 *o)
{
    s32 x, z, fx, fz, h0, h1;
    s16 xi, zi;
    u8 *c;
    if (o[93] || *(s32 *)(o + 0x3C) == (s32)0x80000000) return;
    x = *(s32 *)(o + 0x3C);
    if (x < 0) x += 0xFFFF;
    xi = x >> 16;
    z = *(s32 *)(o + 0x44);
    if (z < 0) z += 0xFFFF;
    zi = z >> 16;
    fx = (xi & 31) << 16;
    fz = zi & 31;
    c = (u8 *)0x060B2000 + (((zi >> 5) & 63) * 64 + ((xi >> 5) & 63)) * 4;
    h0 = (c[1] << 16) + (c[0] - c[1]) * fx / 32;
    h1 = (c[3] - c[2]) * fx / 32 + (c[2] << 16);
    *(s32 *)(o + 0x40) = -((h1 - h0) * fz / 16 + h0 * 2);
}

/* export 14: a ground object for obj (X005 export 11; none: 0): the three VDP1 words 0x25C0BCC8 set to 0xA108 first;
 * kept at 0x0605D970, placed at obj's position (export 3), sprite instance kind 5 with the script 0x06055934 (+88),
 * stopped (export 22), then its fields: +24 0x10000, +28 and +32 0x1400 n - 0x400, +36 0x1000, +52 0x100000, +56
 * 0x40000, +72 0x4000, +76 0x20000, +80 obj's +80, +84 0, +93 +97 +98 0, +6 0x4000, +108 0x1000 n, and the
 * ground-height callback 0x06055468 (+112). Returns it */
ORIG(0x06055558) u8 *x007_ground_obj_create(u8 *obj, s32 n)
{
    u8 *o = x005_obj_alloc();
    u16 *v = (u16 *)0x25C0BCC8;
    v[0] = 0xA108;
    v[1] = 0xA108;
    v[2] = 0xA108;
    if (!o) return 0;
    *(u8 **)0x0605D970 = o;
    x005_obj_set_pos(o, *(s32 *)(obj + 12), *(s32 *)(obj + 16), *(s32 *)(obj + 20));
    *(s32 *)(o + 24) = 0x10000;
    o[92] = 5;
    *(u32 *)(o + 88) = 0x06055934;
    x005_obj_stop(o);
    *(s32 *)(o + 36) = 0x1000;
    *(s32 *)(o + 28) = n * 0x1400 - 0x400;
    *(s32 *)(o + 32) = n * 0x1400 - 0x400;
    *(s32 *)(o + 52) = 0x100000;
    *(s32 *)(o + 56) = 0x40000;
    o[93] = 0;
    *(s32 *)(o + 76) = 0x20000;
    *(s32 *)(o + 72) = 0x4000;
    o[97] = 0;
    o[98] = 0;
    *(u32 *)(o + 80) = *(u32 *)(obj + 80);
    *(u32 *)(o + 112) = 0x06055468;
    *(s16 *)(o + 6) = 0x4000;
    *(s32 *)(o + 84) = 0;
    *(s32 *)(o + 108) = n * 0x1000;
    return o;
}

/* texture k set from texture j (1ST's tables): its entry {j's word 0, mode, word 2, (word 0 >> 3) << 8 | mode} with
 * word 2 = j's word 2 + ((4 n x j's word 0) >> shift) / 8, its position word the same, its kind byte j's */
ORIG(0x060557E4) void x007_texture_from(s32 k, s32 j, s32 n, s32 mode, s32 shift)
{
    u16 *e = TEX_TABLE + k * 4, *f = TEX_TABLE + j * 4, w0 = f[0];
    s32 w2 = f[2];
    w2 += (s32)s1st_shr(n * 4 * w0, shift) / 8;
    TEX_POS[k] = w2;
    e[0] = w0;
    e[1] = mode;
    e[2] = w2;
    e[3] = (w0 >> 3) << 8 | mode;
    TEX_KIND[k] = TEX_KIND[j];
}

/* the battle's textures: a handle laid out (8, 0x80, 1) into 0x0605D51C +48, the lists 0x0605D4F4 (17, with the
 * function 0x06055658) and 0x0605D51C (34) registered, then 8 handles made from it at 16-unit steps (0x060557E4),
 * kept at 0x0605D480 + 12 i + 2 */
ORIG(0x06055888) void x007_textures_create(void)
{
    s32 a = s1st_handle_alloc(), i, t;
    *(s32 *)(0x0605D51C + 48) = s1st_handle_layout(a, 8, 0x80, 1, 0, 0);
    s1st_15174(17, 0x0605D4F4, 0x06055658, 1);
    s1st_152A0(34, 0x0605D51C, 0);
    for (i = 0; i <= 7; i++) {
        t = s1st_handle_alloc();
        x007_texture_from(t, a, i * 16, 16, 1);
        *(s16 *)(0x0605D480 + 12 * i + 2) = t;
    }
}

/* an object callback: its angle +8 turned toward +104 by at most 0x1000 a frame; returns 0 */
ORIG(0x06055BAC) s32 x007_turn_callback(u8 *o)
{
    s16 a = *(s16 *)(o + 8), d = *(s16 *)(o + 104) - a;
    if (d) {
        if (d > 0x1000) d = 0x1000;
        if (d < -0x1000) d = -0x1000;
        *(s16 *)(o + 8) = d + a;
    }
    return 0;
}

/* a marker's callback (the script 0x0605D578 runs it): it follows its unit's object (+108: x and z, y above the unit
 * by twice the unit's +24 and its own +24) and pulses its scale (+28, +32) over 8 frames, larger with bit 7 of +106
 * (from 0xC800, 0x17000 by 0x800, -0x1000 a frame; else from 0x6400, 0xB800 by 0x400, -0x800), the frame count in
 * +104. Returns 1 */
ORIG(0x06055BDC) s32 x007_marker_callback(u8 *o)
{
    u8 *u = *(u8 **)(o + 108);
    s16 c;
    if (u) {
        o[93] = 0;
        *(s32 *)(o + 12) = *(s32 *)(u + 12);
        *(s32 *)(o + 16) = *(s32 *)(u + 16) - (*(s32 *)(u + 24) * 2 + *(s32 *)(o + 24));
        *(s32 *)(o + 20) = *(s32 *)(u + 20);
    }
    c = (*(s16 *)(o + 104))++;
    if (*(s16 *)(o + 106) & 0x80) {
        if (!(c & 7)) {
            *(s32 *)(o + 28) = 0xC800;
            *(s32 *)(o + 32) = 0x17000;
        } else {
            *(s32 *)(o + 28) += 0x800;
            *(s32 *)(o + 32) += -0x1000;
        }
    } else if (!(c & 7)) {
        *(s32 *)(o + 28) = 0x6400;
        *(s32 *)(o + 32) = 0xB800;
    } else {
        *(s32 *)(o + 28) += 0x400;
        *(s32 *)(o + 32) += -0x800;
    }
    return 1;
}

/* a unit's marker created (not under flag 0x12D): sprite 0x1187 at the unit's object's position (X005 export 2), the
 * script 0x0605D578, animation v & 15, +104 the unit, +106 v, +108 the unit's object */
ORIG(0x06055C74) void x007_marker_create(s32 id, s16 v)
{
    u8 *u, *m;
    if (x002_flag_stub(0x12D)) return;
    u = x007_unit_obj_stub(id);
    if (!u) return;
    m = x005_obj_create(0x1187, *(s32 *)(u + 12), *(s32 *)(u + 16), *(s32 *)(u + 20));
    if (!m) return;
    x005_obj_set_script(m, 0x0605D578);
    x005_obj_set_anim(m, v & 15);
    *(s16 *)(m + 104) = id;
    *(s16 *)(m + 106) = v;
    *(u8 **)(m + 108) = u;
}

/* a unit's support partners (X013 export 3) back to normal: each one's marker freed and its object given the script
 * 0x0605D558 with +104 its record's +0x80 */
ORIG(0x06055D98) void x007_partners_unmark(s32 unit)
{
    s16 list[60];
    s32 n = x013_partners(unit, list), i, id;
    u8 *r, *o;
    for (i = 0; i < n; i++) {
        id = list[i * 2];
        r = x002_record_stub(id);
        o = x007_unit_obj_stub(id);
        x007_unit_marker_free(id);
        if (o) {
            *(s16 *)(o + 104) = *(s16 *)(r + 0x80);
            x005_obj_set_script(o, 0x0605D558);
        }
    }
}

#if OPT_COLOURED_FRIENDSHIPS
/* ---- OPT_COLOURED_FRIENDSHIPS: the friendship level on the support markers ------------------------------------------
 * A partner's marker (the balloon sheet 0x187: animation 1 the sword, 2 the shield, 4 the heart) shows its band, the
 * heart at level 4; levels 1-3 get a 2-texel border round the outside of the balloon, no fill, in the level's colour.
 * The balloon fills its 16 x 16 frame, so the border needs a 24 x 20 one: the sheet's directory entry (X005) is set to
 * 24 x 20, its y offset 2 lower, while the marker is made, so X005 lays out the instance, its VRAM slot and command at
 * that size and places the quad itself (the balloon where it was); the entry is set back at once (the heart, the boss
 * flag and the "!" keep 16 x 16). The marker's single frame is the game's own, decompressed as X005 does (into its
 * scratch), and its slot filled once; the instance is marked as showing that frame, so X005 never uploads it (it would
 * lay the 16 x 16 frame out as 24 x 20). The markers' bounce squashes and stretches the quad. No
 * disc art changes. */
#define s1st_decompress2    CALLF(FN1ST(0x060130F0), s32, (u32, u32))     /* (source, destination): a sprite frame */
#define CF_DIR_SLOTS        ((u8 **)0x060429E0)    /* X005's sprite directory: its 64 entries */
#define CF_DIR_IDS          ((s16 *)0x06042AF0)    /* sprite id -> directory slot */
#define CF_SHEET            0x187                  /* the balloon sheet (the markers) */
#define CF_FRAME            ((u16 *)0x060B0000)    /* X005's scratch for a decompressed frame */
#define CF_RING1            0xFC94                 /* level 1: purple, 15-bit 20 / 4 / 31 (R / G / B) (the owner, 12 Dec 2026: purple > pink > red) */
#define CF_RING2            0xD9BF                 /* level 2: hot pink, 31 / 13 / 22 */
#define CF_RING3            0x885F                 /* level 3: red, 31 / 2 / 2 */

/* a support partner's marker (0x06055C74 as it is, animation v; lv its friendship level) with its level's border at
 * levels 1-3: the marker made with the entry at 24 x 20 (the object it gets is X005's first free one, export 11), then
 * its 24 x 20 frame built in X005's scratch after the 16 x 16 one and copied into its slot as X005 uploads a frame (1ST's
 * texture set: the SCU's DMA, no CPU writes to VDP1 memory): the frame's drawn texels (bit 15) as they are at x 4, y 2,
 * every other texel within 2 of one (8-neighbour) the colour, the rest 0 (as the game's frame has there). The border is
 * found a row at a time: each frame row's drawn texels as bits (bit 4 + column) spread 2 each way, and slot row y the
 * OR of frame rows y - 4 .. y (rows[] holds frame row r at r + 4, 0 round it). A frame the sheet doesn't hold as X005
 * can decompress it (in low work RAM, first halfword 0): the marker as it is. In the dead tail of x007_target_pick's
 * slot (464 bytes for 456) */
HELPER(0x06058CE8)
__attribute__((optimize("no-optimize-sibling-calls")))      /* (one epilogue: the slot is tight) */
ORIG(0x06058CE8) void x007_cf_marker(s32 id, s32 v, s32 lv)
{
    u8 *e = CF_DIR_SLOTS[CF_DIR_IDS[CF_SHEET]], *m, *s;
    u16 *q, *p, *slot, c;
    u32 fr, w, h, y0, rows[24], mk, b;
    s32 f, k, x, y;
    if (v == 4 || !e)
        goto plain;
    f = *(s16 *)((u32 *)*(u32 *)(e + 20))[v];   /* the animation's first word: its frame */
    fr = ((u32 *)*(u32 *)(e + 16))[f];
    if (fr >> 20 != 2 || *(u16 *)fr)
        goto plain;
    w = *(u16 *)(e + 2);
    h = *(u16 *)(e + 4);
    y0 = e[7];
    *(u16 *)(e + 2) = 24;
    *(u16 *)(e + 4) = 20;
    e[7] = y0 + 2;
    m = x005_obj_alloc();                        /* the object x005_obj_create will take */
    x007_marker_create(id, v);
    *(u16 *)(e + 2) = w;
    *(u16 *)(e + 4) = h;
    e[7] = y0;
    if (!m || !(s = *(u8 **)(m + 88)))         /* no marker made (a freed object is all zero) */
        return;
    c = CF_RING3;
    if (lv == 1)
        c = CF_RING1;
    if (lv == 2)
        c = CF_RING2;
    s1st_decompress2(fr, (u32)CF_FRAME);
    for (k = 0; k < 24; k++)
        rows[k] = 0;
    for (q = CF_FRAME, k = 4; k < 20; k++) {
        for (mk = 0, b = 16, x = 16; x; x--, b <<= 1)
            if (*q++ & 0x8000)
                mk |= b;
        rows[k] = mk | mk << 1 | mk << 2 | mk >> 1 | mk >> 2;
    }
    p = slot = CF_FRAME + 256;                   /* the 24 x 20 frame, after the 16 x 16 one */
    for (y = 0; y < 20; y++) {
        for (mk = 0, k = 0; k < 5; k++)
            mk |= rows[y + k];
        for (b = 1, x = 24; x; x--, b <<= 1)
            *p++ = mk & b ? c : 0;
    }
    for (q = CF_FRAME, p = slot + 52, k = 16; k; k--, p += 8)  /* the frame's drawn texels over it */
        for (x = 16; x; x--, p++, q++)
            if (*q & 0x8000)
                *p = *q;
    s1st_handle_layout(*(s16 *)(s + 32), 24, 20, 1, (s32)slot, 16);   /* into the slot, as X005 uploads (the SCU's DMA) */
    s[61] = f;                                   /* the frame shown: X005 leaves the slot as it is */
    return;
plain:
    x007_marker_create(id, v);
}
#endif

/* a unit's support partners (X013 export 3) marked (0x06055C74), each once: the marker's animation their band, 4 at
 * friendship level 4 (X013 export 11). The flags are kept by id in a 60-word frame array (a monster's id would
 * overrun it). OPT_COLOURED_FRIENDSHIPS: through x007_cf_marker (levels 1-3 with their border) */
ORIG(0x06055E20) void x007_partners_mark(s32 unit)
{
    s16 list[60], seen[60];
    s32 n, i, id, v;
#if OPT_COLOURED_FRIENDSHIPS
    s32 lv;
#endif
    s1st_clear_words((u32)seen, 30);
    n = x013_partners(unit, list);
    for (i = 0; i < n; i++) {
        id = list[i * 2];
#if OPT_COLOURED_FRIENDSHIPS
        lv = x013_friend_level(unit, id);
        v = lv == 4 ? 4 : list[i * 2 + 1];
#else
        v = x013_friend_level(unit, id) == 4 ? 4 : list[i * 2 + 1];
#endif
        if (!seen[id]) {
#if OPT_COLOURED_FRIENDSHIPS
            x007_cf_marker(id, v, lv);
#else
            x007_marker_create(id, v);
#endif
            seen[id] = 1;
        }
    }
}

/* an effect drawn at an object (the 3D helpers 0x06015620 ... 0x06015650): at its position 20 units up, at its scale
 * (+28, +32, +36), 16 polygon lists 0x0605D5E8, each at a random height -32..-9 (0x0605D5E2) and three random angles.
 * Returns 0 */
ORIG(0x06056080) s32 x007_particles_draw(u8 *o)
{
    s32 i, v;
    s1st_15620();
    s1st_055BC(*(s32 *)(o + 12), *(s32 *)(o + 16) - 0x140000, *(s32 *)(o + 20));
    s1st_156F0(*(s32 *)(o + 28), *(s32 *)(o + 32), *(s32 *)(o + 36));
    for (i = 0; i <= 15; i++) {
        v = s1st_rand16() * 24;
        if (v < 0) v += 0xFFFF;
        *(s16 *)0x0605D5E2 = (s16)(v >> 16) - 32;
        s1st_09B54((s16)s1st_rand16());
        s1st_09ADC((s16)s1st_rand16());
        s1st_09A64((s16)s1st_rand16());
        s1st_170DC(0x0605D5E8);
    }
    s1st_15650();
    return 0;
}

/* units (a list ended by -1) spun out: their sprite mode 1 (0x06058764), then each one's object turns (the callback
 * 0x06056070), with +98 bit 1 and +92 bit 6 set and the script 0x0605D5FC; 10 frames, sound 0x213, 20 frames.
 * Returns 0 */
ORIG(0x06056138) s32 x007_units_spin_out(s16 *list)
{
    s16 *p;
    s32 n = 0;
    u8 *o;
    for (p = list; *p != -1; p++) n++;
    x007_units_sprite_mode(list, n, 1);
    for (p = list; *p != -1; p++) {
        o = x007_unit_obj(*p);
        if (o) {
            *(u32 *)(o + 112) = 0x06056070;
            o[98] |= 2;
            o[92] |= 64;
            x005_obj_set_script(o, 0x0605D5FC);
        }
    }
    s1st_frame_wait(10);
    s1st_sound(0x213);
    s1st_frame_wait(20);
    return 0;
}

/* units' objects (a list ended by -1) made (0x06054E44) and put out of sight: x, z and the move target's x, z all
 * 0x80000000; then a frame */
ORIG(0x060562C0) void x007_units_hidden(s16 *list)
{
    s32 id;
    u8 *o;
    for (; *list != -1; list++) {
        id = *list;
        x007_unit_obj_create(id);
        o = x007_unit_obj(id);
        if (o) {
            *(u32 *)(o + 12) = 0x80000000;
            *(u32 *)(o + 20) = 0x80000000;
            *(u32 *)(o + 60) = 0x80000000;
            *(u32 *)(o + 68) = 0x80000000;
        }
    }
    s1st_frame_wait(1);
}

/* units (a list ended by -1) walked to the centre of their cells (+0x7C, +0x7E; the script 0x0605D6B0, X005 export 4),
 * then each one waited for (export 20) */
ORIG(0x06056320) void x007_units_walk_home(s16 *list)
{
    s16 *p;
    u8 *o, *r;
    for (p = list; *p != -1; p++) {
        o = x007_unit_obj(*p);
        if (!o) continue;
        r = x002_record_stub(*p);
        x005_obj_set_script(o, 0x0605D6B0);
        x005_obj_move_to(o, r[0x7C] * 0x200000 + 0x100000, 0, r[0x7E] * 0x200000 + 0x100000);
    }
    for (p = list; *p != -1; p++) {
        o = x007_unit_obj(*p);
        if (o) x005_obj_wait_move(o);
    }
}

/* export 16: a unit vanishing: over 3 frames its object's scale (+28, +32, +36) shrinks by 0x1000 and its angle +8
 * turns by -0x2000 a frame, then the object is freed (export 18) and the unit set as message argument (X003 export 23,
 * kind 1). The object must exist */
ORIG(0x06056620) s32 x007_unit_vanish(s32 id)
{
    u8 *o = x007_unit_obj(id);
    s32 i;
    for (i = 0; i <= 2; i++) {
        *(s32 *)(o + 28) += -0x1000;
        *(s32 *)(o + 32) += -0x1000;
        *(s32 *)(o + 36) += -0x1000;
        *(s16 *)(o + 8) += -0x2000;
        s1st_frame_wait(1);
    }
    x007_unit_obj_free(id);
    return x003_msg_arg_set(id, 1);
}

/* a unit's sound (1ST 0x060128E8): a character's by its force nibble and class tier from 0x0605D714 (3 a force;
 * character 58: 56), a force member's monster by the leader's force, another monster's from the pairs 0x0605D6D4 by
 * its monster id (+0x78; 5 when not listed) */
/* OPT_SCENARIO_BANKS: the bank's pairs in its battles (banks.h bank_sound_pairs) */
#define UNIT_SOUNDS     ((const u8 *)(OPT_SCENARIO_BANKS ? (u32)bank_sound_pairs() : 0x0605D6D4))

ORIG(0x06056698) s32 x007_unit_sound(s32 id)
{
    const u8 *t = (const u8 *)0x0605D714, *p;
    s32 snd, nib, k, m;
    u8 *r;
    if (id <= 59) {
        nib = x002_nibble_stub(id << 2);
        snd = t[(nib & 3) * 3 + x002_class_tier_stub(id)];
#if OPT_FIX_UNPROMOTED_MUSIC
        /* the first tier gets S2's unpromoted track (0x01 for forces 0 and 1, 0x03 for force 2) while the table gives it the promoted one */
        if (!x002_class_tier_stub(id) && (nib & 3) < 3 && t[(nib & 3) * 3] == t[(nib & 3) * 3 + 1])
            snd = (nib & 3) == 2 ? 3 : 1;
#endif
        if (id == 58) snd = 56;
    } else {
        r = x002_record_stub(id);
        if (!r[0x97])
            snd = t[(x002_nibble_stub(GS[0x100] << 2) & 3) * 3];
        else {
            m = MON_ID(r);
            snd = 5;
#if OPT_WIDE_MONSTER_IDS
            /* the look row's sound column (phase 5); the pairs stay for a type without one */
            if (mon_look_sound((u16)m) >= 0) snd = mon_look_sound((u16)m);
            else
#endif
            for (p = UNIT_SOUNDS;; p += 2) {
                k = p[0];
                if (k == 0xFF) break;
                if (k == m) {
                    snd = p[1];
                    break;
                }
            }
        }
    }
    return s1st_sound(snd);
}

/* the step-sound task: while the followed object (0x0605DAFC) exists and flag 0x12D is clear, the sound 0x0605DB08
 * plays whenever its cell x or z (0x0605DB00, 0x0605DB04) changes */
ORIG(0x06056758) void x007_step_task(void)
{
    u8 *o = *(u8 **)0x0605DAFC;
    s32 cx, cz;
    if (!o || x002_flag_stub(0x12D)) return;
    o = *(u8 **)0x0605DAFC;
    cx = CELL_OF(*(s32 *)(o + 12));
    cz = CELL_OF(*(s32 *)(o + 20));
    if (*(s32 *)0x0605DB00 != cx) {
        s1st_sound(*(s32 *)0x0605DB08);
        *(s32 *)0x0605DB00 = cx;
    }
    if (*(s32 *)0x0605DB04 != cz) {
        s1st_sound(*(s32 *)0x0605DB08);
        *(s32 *)0x0605DB04 = cz;
    }
}

/* the step-sound task started for a unit: its object followed (0x0605DAFC) from its cell, the sound by its movement
 * type (+0x51 & 15, the words 0x0605D720; 0x209 for characters 15 and 34), the task 0x06056758 at priority 0x100 */
ORIG(0x060567EC) void x007_step_task_start(s32 id)
{
    u8 *o = x007_unit_obj(id), *r = x002_record_stub(id);
    *(u8 **)0x0605DAFC = o;
    if (o) {
        *(s32 *)0x0605DB00 = CELL_OF(*(s32 *)(o + 12));
        *(s32 *)0x0605DB04 = CELL_OF(*(s32 *)(o + 20));
    }
    *(s32 *)0x0605DB08 = ((const s16 *)0x0605D720)[r[0x51] & 15];
    if (id == 15 || id == 34) *(s32 *)0x0605DB08 = 0x209;
    s1st_task_add(0x06056758, 0x100);
}

/* a unit's turn keys: *a its agility (+0x87) + 100 with +0x19 bit 4, + 200 with bit 5; *b +0x8A */
ORIG(0x06056AC8) void x007_turn_keys(s32 unit, s32 *a, s32 *b)
{
    u8 *r = x002_record_stub(unit);
    s32 v = r[0x87];
    if (r[25] & 16) v += 100;
    if (r[25] & 32) v += 200;
    *a = v;
    *b = r[0x8A];
}

/* the event cell (dx, dy) from a record's cell: 1 when it is of kind 3 and its event (0x06059CE8 kind 3 with the cell's
 * id and k) has its condition (+4, 0x06057248) met */
ORIG(0x06057284) s32 x007_event_cell_ok(u8 *r, s32 dx, s32 dy, s16 k)
{
    s32 v = EVENT_MAP[(r[0x7E] + dy) * 64 + r[0x7C] + dx];
    u8 *e;
    if (v >> 4 != 3) return 0;
    e = x007_event_find(3, v & 15, k);
    if (!e) return 0;
    return x007_condition(*(s16 *)(e + 4)) ? 1 : 0;
}

#if X007_TIGHT
/* The turn to face an event cell next to a unit, written twice in the original (x007_ai_turn after its walk, x007_player_turn before its
 * icon): as two HELPERs (not original functions) in the dead tail of x007_player_turn's slot, below the Guard's. x007_face_find: the direction
 * of the last of the four neighbouring event cells (down 0, up 0x8000, right 0x4000, left 0xC000) that has its condition met, else -1;
 * x007_face_turn: the object's angle (+8) moved to it, 0x1000 a frame at most, a frame wait each */
HELPER(0x06058030)
__attribute__((noinline, noclone))
ORIG(0x06058030) void x007_face_turn(u8 *o, s32 face)
{
    s16 *p;
    s32 d;
    if (face != -1) {
        p = (s16 *)(o + 8);
        while ((d = (s16)(face - *p)) != 0) {
            if (d > 0x1000) d = 0x1000;
            if (d < -0x1000) d = -0x1000;
            *p += d;
            s1st_frame_wait(1);
        }
    }
}

HELPER(0x06058090)
__attribute__((noinline, noclone))
ORIG(0x06058090) s32 x007_face_find(u8 *r)
{
    s32 face = -1;
    if (x007_event_cell_ok(r, 0, 1, 0)) face = 0;
    if (x007_event_cell_ok(r, 0, -1, (s16)0x8000)) face = (s16)0x8000;
    if (x007_event_cell_ok(r, 1, 0, 0x4000)) face = 0x4000;
    if (x007_event_cell_ok(r, -1, 0, (s16)0xC000)) face = (s16)0xC000;
    return face;
}
#endif

/* units' sprites (n of a list) set by mode: 0 frame 0x428, 1 frame 0x42C with 0x1798, 2 frame 0x42A (+4, and +28 -1
 * otherwise) on each one's sprite instance (kind 1, +88) */
ORIG(0x06058764) void x007_units_sprite_mode(const s16 *list, s32 n, s32 mode)
{
    s32 i;
    u8 *o, *sp;
    for (i = 0; i < n; i++) {
        o = x007_unit_obj(*list++);
        if ((o[92] & 15) != 1) continue;
        sp = *(u8 **)(o + 88);
        if (!sp) continue;
        if (mode == 1) {
            *(s16 *)(sp + 4) = 0x42C;
            *(s16 *)(sp + 28) = 0x1798;
        } else if (mode > 1) {
            if (mode == 2) {
                *(s16 *)(sp + 4) = 0x42A;
                *(s16 *)(sp + 28) = -1;
            }
        } else if (mode == 0) {
            *(s16 *)(sp + 4) = 0x428;
            *(s16 *)(sp + 28) = -1;
        }
    }
}

/* a unit moved to the end of an action's targets (as 0x0605DC00: +6 the count, +8 the ids), unless it is first or
 * last already or not there */
ORIG(0x06059790) void x007_targets_last(s32 id, u8 *t)
{
    s16 n = *(s16 *)(t + 6), *l = (s16 *)(t + 8), i, j;
    if (n <= 1 || l[0] == id || l[n - 1] == id) return;
    for (i = 0; i < n; i++)
        if (l[i] == id) break;
    if (i == n) return;
    for (j = i; j < n - 1; j++) l[j] = l[j + 1];
    l[j] = id;
}

/* a command of kind 0-4, 92 or 96 */
ORIG(0x060597F8) s32 x007_command_kind(const s16 *cmd)
{
    s16 v = *cmd;
    return v == 92 || v == 96 || (v >= 0 && v <= 4);
}

/* any id's object (0-191) freed and its entry cleared */
ORIG(0x0605B84C) void x007_obj_free(s32 id)
{
    u8 *o = x007_unit_obj(id);
    if (o) {
        x005_obj_free(o);
        UNIT_OBJ[id] = 0;
    }
}

/* the unit of the list 0x0605DB14 standing on (x, y), or -1 */
ORIG(0x0605C2E8) s32 x007_unit_on_cell(s32 x, s32 y)
{
    s32 i, id;
    u8 *r;
    for (i = 0; i < UNITS_N; i++) {
        id = UNITS[i];
        r = x002_record_stub(id);
        if (r[0x7C] == x && r[0x7E] == y) return id;
    }
    return -1;
}

/* a handler from a table of {a, b, flag, value} (999 for any; ended by a = -1): the first entry for (a, b) whose flag
 * is -1 or clear; 0 when there is none or a or b is -1 */
ORIG(0x0605C354) s32 x007_table_lookup(s32 a, s32 b, const s32 *t)
{
    s32 k1, k2, fl, v;
    if (a == -1 || b == -1) return 0;
    for (;;) {
        k1 = t[0];
        k2 = t[1];
        fl = t[2];
        v = t[3];
        t += 4;
        if (k1 == -1) return 0;
        if (k1 != 999 && k1 != a) continue;
        if (k2 != 999 && k2 != b) continue;
        if (fl == -1 || !x002_flag_stub(fl)) return v;
    }
}

/* the scene's handler for (a, b) (its table at header word 0x0605E0FC), after the units are listed (export 15 into
 * 0x0605DB14): called with (a, b), its result returned; 0 when there is none */
ORIG(0x0605C484) s32 x007_scene_handler(s32 a, s32 b)
{
    const s32 *t = *(const s32 **)0x0605E0FC;
    s32 (*fn)(s32, s32);
    UNITS_N = x007_units_list(UNITS);
    fn = (s32 (*)(s32, s32))x007_table_lookup(a, b, t);
    if (!fn) return 0;
    return fn(a, b);
}

/* an event of the scene's list (header word 0x0605E00C; 12-byte entries ended by -1): the first of the kind (+0 & 15)
 * and id (+2 & 0x7FF) whose facing (+2 & 0xF000) is within 0x17FF of dir when +2 bit 11 asks for it; 0 when none */
ORIG(0x06059CE8) u8 *x007_event_find(s32 kind, s32 id, s32 dir)
{
    s16 *e = *(s16 **)0x0605E00C, k = kind, i = id, f = dir, w;
    s32 d;
    for (; *e != -1; e += 6) {
        w = e[1];
        if ((e[0] & 15) != k) continue;
        if (w & 0x800) {
            d = (s16)((w & 0xF000) - f);
            if (d < 0) d = -d;
            if (d > 0x17FF) continue;
        }
        if ((w & 0x7FF) == i) return (u8 *)e;
    }
    return 0;
}

/* the cell ahead of a unit (32 units along its facing, through 1ST's matrix helpers) into *x, *z; 0, 0 without its
 * object */
ORIG(0x06057044) void x007_cell_ahead(s32 id, s32 *x, s32 *z)
{
    u8 *o = x007_unit_obj(id);
    s32 v[3];
    if (!o) {
        *x = 0;
        *z = 0;
        return;
    }
    s1st_15676();
    s1st_055BC(*(s32 *)(o + 12), 0, *(s32 *)(o + 20));
    s1st_09ADC(*(s16 *)(o + 8));
    s1st_09BCC(0, 0, 0x200000, v);
    s1st_15650();
    *x = CELL_OF(v[0]);
    *z = CELL_OF(v[2]);
}

/* export 9: a value's change shown in a window's list: the new value b (X003 export 19, 3 digits) at x 82 (182 with
 * e == 0), y f + 15 d, and an icon to its right (export 10, slot d): 1 when b is above c, 2 when below; nothing when
 * they are equal */
ORIG(0x0605B054) void x007_value_change(s32 list, s32 b, s32 c, s32 d, s32 e, s32 f)
{
    s32 k = 0, x = e ? 90 : 190;
    if (b == c) return;
    if (b > c) k = 1;
    else if (b < c) k = 2;
    x003_number(b, 3, list, x - 8, d * 15 + f);
    x007_icon_show(list, k, x, f + 8 + d * 15, d);
}

/* export 10: icon k (0-3, export 11) at (x, y) in a window's sprite list, its command kept in slot s (0x0605DCA0);
 * -1 when X003 has no sprite command free */
ORIG(0x0605B0D8) s32 x007_icon_show(s32 list, s32 k, s32 x, s32 y, s32 slot)
{
    u8 *c = x003_cmd_new(), **p = &ICON_CMDS[slot];
    *p = c;
    if (!c) return -1;
    *(s16 *)(c + 8) = x;
    *(s16 *)(*p + 10) = y;
    x007_sprite_cmd_set(list, *p, TEXT_HANDLES[k], TEXT_LAYOUT[k], 8, 8, 0x060BF000 + k * 64, 0, 0x10000);
    return 0;
}

/* a sprite command set up for a laid-out text (at vram, w x h) and linked into a list (X003 export 11, priority 2):
 * +12 v (0: 0xFFFF; -1: left as it is), +16 2, +20 0xA0, +22 0x2000 | m, +24 vram / 8, +26 (w / 8) << 8 | h, +44 0,
 * +46 bit 14 set. The handle and source arguments are unused. Returns 0 */
ORIG(0x0605B220) s32 x007_sprite_cmd_set(s32 list, u8 *c, s32 handle, u32 vram, s32 w, s32 h, u32 src, s32 m, s32 v)
{
    if (!v) *(u32 *)(c + 12) = 0xFFFF;
    else if (v != -1) *(u32 *)(c + 12) = v;
    *(s16 *)(c + 16) = 2;
    *(s16 *)(c + 20) = 0xA0;
    *(s16 *)(c + 22) = m | 0x2000;
    *(s16 *)(c + 26) = (w / 8) << 8 | h;
    *(s16 *)(c + 24) = (s32)vram >> 3;
    *(s16 *)(c + 44) = 0;
    *(u16 *)(c + 46) |= 0x4000;
    x003_cmd_link(list, c, 2);
    return 0;
}

/* export 11: the icons loaded: 0x0605D7CC decompressed to 0x060BF000, then four 8 x 8 texts from its 64-byte images
 * (handles 0x0605DCC0, layouts 0x0605DC90). Returns 0 */
ORIG(0x0605B1A0) s32 x007_icons_load(void)
{
    s32 i, h;
    s1st_decompress(0x0605D7CC, 0x060BF000);
    for (i = 0; i <= 3; i++) {
        h = s1st_handle_alloc();
        TEXT_HANDLES[i] = h;
        TEXT_LAYOUT[i] = s1st_handle_layout(h, 8, 8, 2, 0x060BF000 + i * 64, 64);
    }
    return 0;
}

/* a command's targets for unit u into out (-1 ended; when given): kinds 0, 4 and 96 the unit alone (1; ATTACK_AREA: kind 0 the area
 * of the acting unit's weapon around u, X012's export 18 with spell -1 and the actor as the level; the first argument, unused by the
 * original, is the actor: both callers pass it); 1 a spell's
 * (X012 export 18; cmd[1] the spell, cmd[2] its level); 2 and 3 an item's (X012 export 19; cmd[2]); any other none
 * (0). The first argument is unused. Returns the count */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x06059704) s32 x007_command_targets(s32 unused, s32 u, const s16 *cmd, s16 *out)
{
    switch (*cmd) {
#if ATTACK_AREA_ON
    case 0: {
        s16 tmp[8];
        return (s16)x012_spell_targets((s16)u, -1, (s16)unused, out ? out : tmp, 0x060B6000);
    }
#else
    case 0:
#endif
    case 4:
    case 96:
        if (out) {
            out[0] = u;
            out[1] = -1;
        }
        return 1;
    case 1:
        return (s16)x012_spell_targets((s16)u, cmd[1], cmd[2], out, 0x060B6000);
    case 2:
    case 3:
        return (s16)x012_item_targets((s16)u, cmd[2], out, 0x060B6000);
    }
    if (out) *out = -1;
    return 0;
}

/* export 23: the bosses (X012 export 57) among units 0x80-0xBB: -1 when there are none, 0 while one has HP (+0x82),
 * 1 when all are down */
ORIG(0x0605C4D4) s32 x007_bosses_down(void)
{
    s16 ids[60], n = 0, i, id;
    for (i = 0; i <= 59; i++) {
        id = i + 0x80;
        if ((s16)x012_is_boss(id)) ids[n++] = id;
    }
    if (!n) return -1;
    for (i = 0; i < n; i++)
        if (*(s16 *)(x002_record_stub(ids[i]) + 0x82) > 0) return 0;
    return 1;
}

/* with every boss down (export 23), the monsters (0x80-0xBB) still standing on the active front (+0x98 = GS+0x101) or
 * front 4 and of sides 1, 2, 4 or 5 (+0x97; not 3) fall (HP 0). Returns 0 unless every boss is down, else 1 + the
 * number that fell */
ORIG(0x0605C560) s32 x007_rest_fall(void)
{
    u32 front = GS[0x101], id;
    s32 n, k;
    u8 *r;
    if (x007_bosses_down() != 1) return 0;
    n = 1;
    for (id = 0x80; id <= 0xBB; id++) {
        r = x002_record_stub(id);
        if (r[0x98] != 4 && r[0x98] != front) continue;
        if (*(s16 *)(r + 0x82) <= 0) continue;
        k = r[0x97];
        if (k == 1 || k == 2 || k == 4 || k == 5) {
            *(s16 *)(r + 0x82) = 0;
            n++;
        }
    }
    return n;
}

/* export 15: the units with HP on the active front (+0x98 = GS+0x101): characters 0-59, then monsters 0x80-0xBB not
 * of side 9 (+0x97), into out when given; returns the count */
ORIG(0x06059998) s32 x007_units_list(s16 *out)
{
    s32 n = 0, id;
    u8 *r;
#if X007_TIGHT
    for (ALL_UNITS(id)) {
        r = x002_record_stub(id);
        if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) > 0 && (id < 60 || r[0x97] != 9)) {
            if (out) *out++ = id;
            n++;
        }
    }
#else
    for (id = 0; id <= 59; id++) {
        r = x002_record_stub(id);
        if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) > 0) {
            if (out) *out++ = id;
            n++;
        }
    }
    for (id = 0x80; id <= 0xBB; id++) {
        r = x002_record_stub(id);
        if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) > 0 && r[0x97] != 9) {
            if (out) *out++ = id;
            n++;
        }
    }
#endif
    return n;
}

/* the combat scene's files read ahead (X014, the overlay at 0x06088000): attacker a's and target b's models (export
 * 73's id through export 74), the stages for their terrains (export 77 with GS +26: 0 the attacker's, 1 the
 * target's; through export 38, the pick 0x06059A64 for a class-119 monster), and the target's model again (export 0)
 * when the two models' reads differ. Returns the last call's r0 */
ORIG(0x06059AA0) s32 x007_scene_preload(s32 a, s32 b)
{
    s32 ma, mb, ta, tb, r;
    ma = CALLF(OVL88(74), s32, (s32))(CALLF(OVL88(73), s32, (s32))(a));
    mb = CALLF(OVL88(74), s32, (s32))(CALLF(OVL88(73), s32, (s32))(b));
    ta = CALLF(OVL88(77), s32, (s32, s32, s32))(*(s16 *)(GS + 26), x007_unit_terrain(a), 0);
    tb = CALLF(OVL88(77), s32, (s32, s32, s32))(*(s16 *)(GS + 26), x007_unit_terrain(b), 1);
    r = CALLF(OVL88(38), s32, (s32, s32))(ta, x007_pick_class119(a, ta, tb));
    if (ma != mb) r = CALLF(OVL88(0), s32, (s32))(CALLF(OVL88(73), s32, (s32))(b));
    return r;
}

/* the units down (HP +0x82 0 or less) on the active front with +0x99 set: characters 0-59, then monsters 0x80-0xBB,
 * into out (-1 ended; when given); returns the count */
ORIG(0x06059B58) s32 x007_units_down_list(s16 *out)
{
    s32 n = 0, id;
    u8 *r;
#if X007_TIGHT
    for (ALL_UNITS(id)) {
        r = x002_record_stub(id);
        if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) <= 0 && r[0x99]) {
            if (out) *out++ = id;
            n++;
        }
    }
#else
    for (id = 0; id <= 59; id++) {
        r = x002_record_stub(id);
        if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) <= 0 && r[0x99]) {
            if (out) *out++ = id;
            n++;
        }
    }
    for (id = 0x80; id <= 0xBB; id++) {
        r = x002_record_stub(id);
        if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) <= 0 && r[0x99]) {
            if (out) *out++ = id;
            n++;
        }
    }
#endif
    if (out) *out = -1;
    return n;
}

/* a unit's neighbours (left, right, down, up: 0x0605D820) the scene has a handler for (its table at 0x0605E0FC,
 * 0x0605C354 with (unit, neighbour)), after the units are listed (export 15): into out (-1 ended; when given);
 * returns the count */
ORIG(0x0605C3C4) s32 x007_neighbours_handled(s32 unit, s16 *out)
{
    u8 *r = x002_record_stub(unit);
    s32 x = r[0x7C], y = r[0x7E], n = 0, i, id;
    const s32 *t = *(const s32 **)0x0605E0FC, *d = (const s32 *)0x0605D820;
    UNITS_N = x007_units_list(UNITS);
    for (i = 0; i <= 3; i++) {
        id = x007_unit_on_cell(x + d[i * 2], y + d[i * 2 + 1]);
        if (x007_table_lookup(unit, id, t)) {
            n++;
            if (out) *out++ = id;
        }
    }
    if (out) *out = -1;
    return n;
}

/* in debug mode (0x06023A1E) the buttons held (0x060214AC) put units to 0 HP: 0x20 every character with HP, 0x10
 * every monster (0x80-0xBB) with HP, 0x40 an attack's (0x0605DC00, kind 0) first target, 0x800 the unit at GS +44 +
 * 2 (GS +42). Returns 1 in debug mode, else 0 */
ORIG(0x06059C14) s32 x007_debug_kills(void)
{
    s32 id;
    s16 *hp;
#if CFG_HAS_DK                                    /* (fu3) the hotkeys' rows: Z, Y, X alone for the window (DK_KEY), Start by its row */
    u32 kp = PAD & 0x870, sole = kp & 0x70;       /* Z, Y or X only alone for the window (DK_WINDOW), not at all with their row or the master Off */
    if (DK_COUNT < DK_WINDOW || (sole & (sole - 1))) kp &= 0x800;
    if (DK_OFF(CFG_F_DK_MASTER)) kp = 0;
    if (DK_OFF(CFG_F_DK_WIN)) kp &= ~16;
    if (DK_OFF(CFG_F_DK_DEFEAT)) kp &= ~32;
    if (DK_OFF(CFG_F_DK_TARGET)) kp &= ~64;
    if (DK_OFF(CFG_F_DK_ACTIVE)) kp &= ~0x800;
#define KP kp
#else
#define KP PAD
#endif
    if (!DEBUG_MODE) return 0;
#if X007_TIGHT || (OPT_DEBUG_ROOM && !OPT_STRIP_DEBUG)   /* (dbr 4 Dec 2026) also with DEBUG_ROOM (Retail debug mode): the one loop, ~16 bytes of X007's room */
    for (ALL_UNITS(id))                             /* characters 0-59 with 0x20, monsters 0x80-0xBB with 0x10 (one loop: smaller) */
        if (KP & (id < 60 ? 32 : 16)) {
            hp = (s16 *)(x002_record_stub(id) + 0x82);
            if (*hp > 0) *hp = 0;
        }
#else
    if (KP & 32)
        for (id = 0; id <= 59; id++) {
            hp = (s16 *)(x002_record_stub(id) + 0x82);
            if (*hp > 0) *hp = 0;
        }
    if (KP & 16)
        for (id = 0x80; id <= 0xBB; id++) {
            hp = (s16 *)(x002_record_stub(id) + 0x82);
            if (*hp > 0) *hp = 0;
        }
#endif
    if ((KP & 64) && !ACTION[0])
        *(s16 *)(x002_record_stub(ACTION[4]) + 0x82) = 0;
    if (KP & 0x800)
        *(s16 *)(x002_record_stub(*(s16 *)(GS + 44 + 2 * *(s16 *)(GS + 42))) + 0x82) = 0;
    return 1;
}
#undef KP

#if X007_TIGHT
/* The first eight steps x007_map_reset and x007_map_return both do (the frame callbacks cleared only by the first), as a HELPER (not an
 * original function) in the dead tail of x007_player_turn's slot, after x007_face_find: 1ST 0x06013814 (-1), X005 exports 33 and 0, the
 * sprite sheets (export 24), X003 export 0 (0), the load queue emptied, X006 export 0, the scene's slot 0, X006 export 6 (2) */
HELPER(0x06058100)
__attribute__((noinline, noclone))
ORIG(0x06058100) void x007_map_set_up(void)
{
    s1st_13814(-1);
    x005_export33();
    x005_export0();
    x007_sheets_register();
    x003_export0(0);
    s1st_load_wait();
    x006_export0();
    CALLF(SCENE_HOOK(0), void, (void))();
    x006_export6(2);
}
#endif

/* export 17: the map's state set up again: the frame callbacks cleared, 1ST 0x06013814 (-1), X005 exports 33 and 0, the sprite sheets
 * (export 24), X003 export 0 (0), the load queue emptied, X006 export 0, the battle file's slot 0, X006 export 6 (2),
 * the object 0x4000 made (0x0605DC8C: +52 0x100000, +56 0x80000, +108 itself, +93 16; X005 exports 23 and 13), the
 * battle file's slot 16 (0), X002 export 68 (its result returned) */
ORIG(0x060569F8) s32 x007_map_reset(void)
{
    u8 *o;
    s1st_callbacks_reset();
#if X007_TIGHT
    x007_map_set_up();
#else
    s1st_13814(-1);
    x005_export33();
    x005_export0();
    x007_sheets_register();
    x003_export0(0);
    s1st_load_wait();
    x006_export0();
    CALLF(SCENE_HOOK(0), void, (void))();
    x006_export6(2);
#endif
    o = x005_obj_create(0x4000, 0, 0, 0);
    MAP_OBJ = o;
    *(s32 *)(o + 52) = 0x100000;
    *(s32 *)(o + 56) = 0x80000;
    *(u8 **)(o + 108) = o;
    o[93] = 16;
    x005_export23(MAP_OBJ);
    x005_export13(MAP_OBJ);
    CALLF(SCENE_HOOK(16), void, (s32))(0);
    return x002_overlay_in();
}

/* units (a list ended by -1) warped out: each one's object spins (0x06056070); 16 frames, sound 0x223; the map
 * object's (0x0605DC8C) +108 cleared; then for each one its record's +0x99 cleared, a sprite 0x1186 at its object
 * (+93 0, +92 bit 6, the script 0x0605D690) and its object freed (export 18); 22 frames. Returns 0 */
ORIG(0x060561D4) s32 x007_units_warp_out(s16 *list)
{
    s16 *p;
    s32 id;
    u8 *o, *m;
    *(u32 *)0x0605DAF8 = 0;
    for (p = list; *p != -1; p++) {
        o = x007_unit_obj(*p);
        if (o) *(u32 *)(o + 112) = 0x06056070;
    }
    s1st_frame_wait(16);
    s1st_sound(0x223);
    *(u32 *)(MAP_OBJ + 108) = 0;
    for (p = list; (id = *p) != -1; p++) {
        x002_record_stub(id)[0x99] = 0;
        o = x007_unit_obj(id);
        if (o) {
            m = x005_obj_create(0x1186, *(s32 *)(o + 12), *(s32 *)(o + 16), *(s32 *)(o + 20));
            if (m) {
                m[93] = 0;
                m[92] |= 64;
                x005_obj_set_script(m, 0x0605D690);
            }
        }
        x007_unit_obj_free(id);
    }
    s1st_frame_wait(22);
    return 0;
}

#if ATTACK_AREA_ON
/* ATTACK_AREA: a weapon attack's units worked out where the actor stands when it swings (the player's pick and the AI's plan only hold the
 * aimed unit): the aimed unit and then the others its weapon's area covers (X012 export 18, spell -1, the actor as the level) into the
 * action's +8.., the count into +6; the aimed unit alone should the list come back empty */
static inline __attribute__((always_inline)) void x007_area_list(s32 sub)
{
    s16 t = ACTION[4], n;
#if ATTACK_AREA_A
    s32 j;
#endif
    if (ACTION[0]) return;
#if ATTACK_AREA_A
    for (j = 16; j < 68; j++) ACTION[j] = -1;           /* (CP7) the last weapon action's notices gone, -1 ends what x013_area_hits writes here (0x0605DC20-0x0605DC87) */
#endif
    if (t == -1) return;
    n = x012_spell_targets(t, -1, sub, ACTION + 4, 0x060B6000);
    if (n < 1) {
        ACTION[4] = t;
        ACTION[5] = -1;
        n = 1;
    }
    ACTION[3] = n;
}
#endif

#if ATTACK_AREA_A
/* (ATTACK_AREA mode A, the owner's CP7 of 3 Dec 2026) on the battle map, after the scene (x007_battle's after:): a notice for each other unit a
 * Cleave or Pierce weapon hit, by X012 (export 18 with spell -2: x012_area_notes plays the script X013's x013_area_hits wrote at the action's
 * +0x20 + 4, 0x0605DC24, and x013_area_apply has already taken the damage off), then the gold of the monsters those hits defeated (CP10: one line on
 * the map; the other units' hits earn no EXP, CP9); only for a weapon action that hit more than one unit. When the battle file's hook 7 ends the
 * battle before the map (x007_battle's `if (res)`) no window is shown, X007_AREA_GOLD adds that gold to the force's without one */
#define X007_AREA_SHOW(s) do { if (!ACTION[0] && ACTION[3] > 1) x012_spell_targets(s, -2, 0, ACTION + 16, 0x060B6000); } while (0)
#define X007_AREA_GOLD() do { s32 gv_; if (!ACTION[0] && ACTION[3] > 1 && ACTION[16] == 97 && ACTION[17] > 0) {           gv_ = *(s32 *)(GS + 12) + ACTION[17]; *(s32 *)(GS + 12) = gv_ > 999999 ? 999999 : gv_; } } while (0)
#else
#define X007_AREA_SHOW(s) do { } while (0)
#define X007_AREA_GOLD() do { } while (0)
#endif

#if ATTACK_AREA_B
/* ATTACK_AREA mode B (one combat scene per unit hit): the area's units worked out once before the first scene (x007_area_list), kept in
 * list, and the action handed to X013 with the aimed unit alone (count 1, +8 the aimed unit, +10 -1: X013 reads -2 there as "a follow-up
 * scene" and keeps what the scenes before gave in +12). Returns the number of units (1 at least). x007_battle then runs its scene part
 * again for each other unit (X007_AREA_NEXT) with +10 set to -2 and +8 the next unit */
static inline __attribute__((always_inline)) s32 x007_area_split(s32 sub, s16 *list)
{
    s32 i, n;
    x007_area_list(sub);
    n = ACTION[3];
    if (n < 1) n = 1;
    for (i = 0; i < n; i++) list[i] = ACTION[4 + i];
    ACTION[3] = 1;
    ACTION[5] = -1;
    ACTION[6] = 0;
    return n;
}
#endif

/* a command's reach for unit u marked (X012 into the map 0x060B9000, attributes 0x060B6000) and its targets put in
 * out: kind 0 a weapon's (export 13), 1 a spell's (export 14; cmd[1], cmd[2]), 2 and 3 an item's (export 15; cmd[2]),
 * 4 the unit alone (1; after export 16), 96 the neighbours the scene has a handler for (0x0605C3C4; after export 16),
 * any other the force members next to it (export 16). Then X006 export 6 (1). Returns the count */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x06059614) s32 x007_command_range(s32 u, const s16 *cmd, s16 *out)
{
    s32 n;
    switch (*cmd) {
    case 0:
        n = (s16)x012_weapon_range((s16)u, out, 0x060B9000, 0x060B6000);
        break;
    case 1:
        n = (s16)x012_spell_range((s16)u, cmd[1], cmd[2], out, 0x060B9000, 0x060B6000);
        break;
    case 2:
    case 3:
        n = (s16)x012_item_range((s16)u, cmd[2], out, 0x060B9000, 0x060B6000);
        break;
    case 4:
        x012_list_adjacent((s16)u, out, 0x060B9000, 0x060B6000);
        out[0] = u;
        out[1] = -1;
        n = 1;
        break;
    case 96:
        x012_list_adjacent((s16)u, out, 0x060B9000, 0x060B6000);
        n = x007_neighbours_handled(u, out);
        break;
    default:
        n = (s16)x012_list_adjacent((s16)u, out, 0x060B9000, 0x060B6000);
    }
    x006_export6(1);
    return n;
}

/* export 3: the map's units placed around the leader (GS +0x100): the four words 0x06023AA0 and the unit objects
 * cleared; unless flag 0x103, the leader's entry (0x0605D798: {leader, -1, x, y, z from GS +28, angle GS +40})
 * placed (export 2); then the list t from map id 61; a frame; an object of code 0 following the leader's object
 * (+108; +52 0x80000, +56 0x40000, +93 bit 4, the script 0x0605D778, X005 export 13); X005's angle (0x0603CA20 +2)
 * GS +0x116 + 0x800 */
ORIG(0x0605B87C) void x007_map_enter(u32 t)
{
    u32 leader = GS[0x100];
    s16 i, *d = (s16 *)0x0605D798;
    u8 *o, *m;
    for (i = 0; i <= 3; i++) ((u32 *)0x06023AA0)[i] = 0;
    x007_unit_obj_clear();
    if (!x002_flag_stub(0x103)) {
        d[0] = leader;
        d[1] = -1;
        *(u32 *)(d + 4) = *(u32 *)(GS + 28);
        *(u32 *)(d + 6) = *(u32 *)(GS + 32);
        *(u32 *)(d + 8) = *(u32 *)(GS + 36);
        d[10] = *(s16 *)(GS + 40);
        x007_statics_place((u32)d, leader);
    }
    x007_statics_place(t, 61);
    s1st_frame_wait(1);
    o = UNIT_OBJ[leader];
    m = x005_obj_create(0, *(s32 *)(o + 12), *(s32 *)(o + 16), *(s32 *)(o + 20));
    *(u8 **)(m + 108) = o;
    *(s32 *)(m + 52) = 0x80000;
    *(s32 *)(m + 56) = 0x40000;
    m[93] |= 16;
    x005_obj_set_script(m, 0x0605D778);
    x005_export13(m);
    *(s16 *)(X005_CAMERA + 2) = *(s16 *)(GS + 0x116) + 0x800;
}

/* export 25: the unit an action of unit's is shown on: the monster 0xB5 (+0x78) next to it when it casts spell 66;
 * for a monster 0xA3 the first monster 0x9E, for a monster 0xBB the first monster 87 (0x80-0xBB); else the unit.
 * OPT_SCENARIO_BANKS: the unit in an S1 or S2 battle (their X007 has none of the three rules; S2's Hedva is 0xA3, its
 * Destonia Soldier 0x9E, S1/S2's Masked Monk 87: banks.h BANK_BATTLE_S1S2) */
ORIG(0x060572EC) s32 x007_action_subject(s32 unit, const s16 *cmd)
{
    u8 *r = x002_record_stub(unit), *m;
    s32 res = unit, id, dx, dy, k;
#if OPT_SCENARIO_BANKS
    if (BANK_BATTLE_S1S2) return unit;
#endif
    if (cmd[0] == 1 && cmd[1] == 66)
        for (id = 0x80; id <= 0xBB; id++) {
            m = x002_record_stub(id);
            if (MON_LEGACY(m) != 0xB5) continue;
            dx = r[0x7C] - m[0x7C];
            if (dx < 0) dx = m[0x7C] - r[0x7C];
            dy = r[0x7E] - m[0x7E];
            if (dy < 0) dy = m[0x7E] - r[0x7E];
            if (dx + dy == 1) {
                res = id;
                break;
            }
        }
#if X007_TIGHT
    id = unit > 127 ? MON_LEGACY(r) : 0;                /* the two later searches (the one of 0xA3 for 0x9E, the one of 0xBB for 87) as one: they never both run */
    if (id == 0xA3 || id == 0xBB) {
        k = id == 0xA3 ? 0x9E : 87;
        for (id = 0x80; id <= 0xBB; id++)
            if (MON_LEGACY(x002_record_stub(id)) == k) {
                res = id;
                break;
            }
    }
#else
    if (unit > 127 && MON_LEGACY(r) == 0xA3)
        for (id = 0x80; id <= 0xBB; id++)
            if (MON_LEGACY(x002_record_stub(id)) == 0x9E) {
                res = id;
                break;
            }
    if (unit > 127 && MON_LEGACY(r) == 0xBB)
        for (id = 0x80; id <= 0xBB; id++)
            if (MON_LEGACY(x002_record_stub(id)) == 87) {
                res = id;
                break;
            }
#endif
    return res;
}

/* OPT_ENEMY_MOVE_SPEED (options.h): an enemy is a unit whose record side (+0x97) is none of 0, 3, 6, 7, 8, 9 (the win check's
 * test, x007_bosses_down): guests (3) and the player's own sides are not. The speed (the switch less 1; build-time only since
 * 30 Nov 2026, CONFIG_PAGE does not read it): 0 1x; 1: 1.5x, speed and acceleration of the object 0xC0000 / 0x60000 (the game's own are
 * 0x80000 / 0x40000); 2: 2x, 0x100000 / 0x80000 (the game's walk-back values); 3: 3x, 0x180000 / 0xC0000; 4: Instant (the walk
 * skipped, the object put on the last cell) */
#define X007_ENEMY_SIDE(r)  ((r)[0x97] && (r)[0x97] != 3 && (r)[0x97] != 6 && (r)[0x97] != 7 && (r)[0x97] != 8 && (r)[0x97] != 9)
#define EMS_SPEED_OF(s)     ((s) == 1 ? 0xC0000 : (s) == 2 ? 0x100000 : 0x180000)
#define EMS_LEVEL           (OPT_ENEMY_MOVE_SPEED - 1)
#define EMS_WALK            (OPT_ENEMY_MOVE_SPEED >= 2 && OPT_ENEMY_MOVE_SPEED <= 4)
#define EMS_INSTANT         (OPT_ENEMY_MOVE_SPEED == 5)
/* OPT_FAST_AUTO_CURSOR: the fast cursor, or with OPT_CONFIG_PAGE the game state's CFG_CURSOR (normal the default, 10 Dec 2026) */
#if CFG_HAS_CURSOR
#define FAC_FAST            CFG_FAST_CURSOR()
#else
#define FAC_FAST            1
#endif
#if CFG_HAS_CURSOR
/* (27 Nov 2026, sync4b) in X039 (x039_fac_pick, config_page.h CFG_AT_FAC_PICK): X007's room in the all-in-one with the
 * Synchronology */
#define x007_fac_pick       CALLF(CFG_AT_FAC_PICK, s32, (u8 *, s32))
#endif
#if CFG_HAS_PALETTE
ORIG(0x06058440) void x007_cb_make(void);
#endif

/* a unit walked along a path of up to 20 cells ({x, y} words, ended by x = -1): its record's cell (+0x7C, +0x7E) and
 * the cell's height (+0x7D, the attribute map 0x060B6000's high byte) set at each step, its object (when there is
 * one) moved to the cell's centre and waited for, +96 set on the last step; the step sound runs meanwhile (0x060567EC
 * to 0x06056898). Then the object settles on the cell (+52 0x100000, +56 0x80000, +98 0 while moving, +96 1, then
 * +98 1, +96 0). Returns 0 */
ORIG(0x06059820) s32 x007_unit_walk_path(s32 unit, const s16 *path)
{
    u8 *r = x002_record_stub(unit), *o = x007_unit_obj(unit);
    s32 i, x, y;
#if EMS_INSTANT
    /* Instant: an enemy's object is put on the last cell (below), not walked; fx, fy the last step taken */
    s32 jump = o && X007_ENEMY_SIDE(r), lx = r[0x7C], ly = r[0x7E], fx = 0, fy = 0;
#endif
    if (o) o[96] = 0;
    x007_step_task_start(unit);
    for (i = 0; i <= 19; i++) {
        x = *path++;
        if (x == -1) break;
        y = *path++;
        r[0x7C] = x;
        r[0x7D] = *((const u8 *)0x060B6000 + y * 128 + x * 2);
        r[0x7E] = y;
        if (!o) continue;
#if EMS_INSTANT
        if (jump) {
            if (x != lx || y != ly) { fx = x - lx; fy = y - ly; }
            lx = x;
            ly = y;
            continue;
        }
#endif
        if (*path == -1) o[96] = 1;
        x005_obj_move_to(o, x * 0x200000 + 0x100000, *(s32 *)(o + 16), y * 0x200000 + 0x100000);
        x005_obj_wait_move(o);
    }
    if (o) {
#if EMS_INSTANT
        if (jump) {                                 /* the object on the last cell's centre, still, facing the last step */
            *(s32 *)(o + 12) = r[0x7C] * 0x200000 + 0x100000;
            *(s32 *)(o + 20) = r[0x7E] * 0x200000 + 0x100000;
            *(s32 *)(o + 40) = 0;
            *(s32 *)(o + 48) = 0;
            *(u32 *)(o + 60) = 0x80000000;
            *(u32 *)(o + 68) = 0x80000000;
            if (fy > 0) *(s16 *)(o + 8) = 0;
            else if (fy < 0) *(s16 *)(o + 8) = (s16)0x8000;
            else if (fx > 0) *(s16 *)(o + 8) = 0x4000;
            else if (fx < 0) *(s16 *)(o + 8) = (s16)0xC000;
        }
#endif
        *(s32 *)(o + 52) = 0x100000;
        *(s32 *)(o + 56) = 0x80000;
        o[98] = 0;
        o[96] = 1;
        x005_obj_move_to(o, r[0x7C] * 0x200000 + 0x100000, *(s32 *)(o + 16), r[0x7E] * 0x200000 + 0x100000);
        x005_obj_wait_move(o);
        o[98] = 1;
        o[96] = 0;
    }
    x007_task_6758_remove();
    return 0;
}

/* one of a unit's items discarded: picked (X011 export 9; 5 frames; -1 when cancelled); an item with row flag 0x20
 * (+3) and no price (+0) can't be (message 0x960) and another is picked; with pick_only its slot is returned; else
 * the question 0x961 (a no picks again), message 0x962 (unit, item), the item taken out (X002 export 46) and put
 * to the deals (export 50). Returns 0 */
ORIG(0x0605BBC0) s32 x007_item_discard(s32 unit, s32 pick_only)
{
    s32 slot, item, w;
    for (;;) {
        slot = x011_item_pick(unit, 0, 0);
        s1st_frame_wait(5);
        if (slot == -1) return -1;
        item = *(s16 *)(x002_record_stub(unit) + 48 + slot * 2) & ITEM_ID_MASK;
        if ((x002_item_row_stub(item)[3] & 32) && !*(u16 *)x002_item_row_stub(item)) {
            x003_msg_arg_set(item, 2);
            x003_say(0x960, 0xA0, 0x80, 1);
            continue;
        }
        if (pick_only) return slot;
        s1st_frame_wait(2);
        x003_msg_arg_set(item, 2);
        w = x003_msg_width(0x961);
        x003_msg_arg_set(item, 2);
        /* the original passes (0x961, 0xA0, 0xA2, w, 12, 0, -2): 0x0605B648 reads only the first */
        (void)w;
        if (x007_ask(0x961) == 1) continue;
        x003_msg_arg_set(unit, 1);
        x003_msg_arg_set(item, 2);
        x003_say(0x962, 0xA0, 0x98, 1);
        x002_item_remove(unit, slot);
        x002_deal_add(item);
        return 0;
    }
}

/* the map brought back after a combat scene, around unit u: as export 17 up to the battle file's slot 0 (no callbacks
 * reset), X006 export 6 (2), the units' objects (0x06054FCC), the front's statics (0x06055114), 0x06055178, a frame,
 * the battle file's slot 16 (0), the map object (code 0x4000 at the unit's object, +108 that object), X005's angle
 * GS +0x116 + 0x400, X005 export 31, 2 frames, a fade in (115, 20), the textures (0x06055888); 0x0605DC88 = u */
#if defined(PLATFORM_PC) || COMBAT_FADE_ON
/* (COMBAT_FADE_PCT) fade = the fade-in's steps: 20 from a combat's exit scaled, 20 as the original's elsewhere.
 * On the PC the argument is always there (the callers give 20 with the switch off) */
ORIG(0x060568B0) void x007_map_return(s32 u, s32 fade)
#define MAP_RETURN(u, f) x007_map_return(u, f)
#define MAP_RETURN_FADE fade
#else
ORIG(0x060568B0) void x007_map_return(s32 u)
#define MAP_RETURN(u, f) x007_map_return(u)
#define MAP_RETURN_FADE 20
#endif
{
    u8 *o, *m;
#if X007_TIGHT
    x007_map_set_up();
#else
    s1st_13814(-1);
    x005_export33();
    x005_export0();
    x007_sheets_register();
    x003_export0(0);
    s1st_load_wait();
    x006_export0();
    CALLF(SCENE_HOOK(0), void, (void))();
    x006_export6(2);
#endif
    x007_unit_objs_create();
    x007_statics_create();
    x007_map_objects_create();
    s1st_frame_wait(1);
    CALLF(SCENE_HOOK(16), void, (s32))(0);
    o = x007_unit_obj(u);
    m = x005_obj_create(0x4000, *(s32 *)(o + 12), *(s32 *)(o + 16), *(s32 *)(o + 20));
    MAP_OBJ = m;
    *(s32 *)(m + 52) = 0x100000;
    *(s32 *)(m + 56) = 0x80000;
    *(u8 **)(m + 108) = o;
    m[93] = 16;
    x005_export23(MAP_OBJ);
    x005_export13(MAP_OBJ);
    /* Camera memory (options.h): the yaw as it was before the combat scene (x007_battle kept it in GS +0x116 less
     * 0x800); the original's + 0x400 turned the view 0x400 off it. The zoom is kept by flag 0x137 (x007_battle sets it
     * before this call, X005 export 31 then leaves the camera mode) */
    /* (options2a, OPT_MENU_AUTO_ORIENTATE; round 37 Q13 "A)") Off: the player's angle as camera memory keeps it (with or
     * without CAMERA_MEMORY). On: the Y button's angle (GS +0x114, 0 in a battle) at a battle's start (x007_battle) and a
     * front's change (x007_front_change), but after a combat scene (flag 0x137, set just before that call alone) camera
     * memory's yaw as Off (AO1 "A)", 13 Dec 2026: only at the start and end of a battle). One store: with the switch off
     * the original's statement */
    *(s16 *)(X005_CAMERA + 2) = CFG_ON(AUTO_ORIENTATE) && CFG_V_ORIENTATE && !x002_flag_stub(0x137)
                                ? *(s16 *)(GS + 0x114)
                                : *(s16 *)(GS + 0x116) + (OPT_CAMERA_MEMORY || CFG_ON(AUTO_ORIENTATE) ? 0x800 : 0x400);
    x005_export31();
    s1st_frame_wait(2);
    s1st_fade_in(115, MAP_RETURN_FADE);
    x007_textures_create();
    *(s32 *)0x0605DC88 = u;
}

/* the battle map's menu (X011 export 21) until it is closed (-1) or the battle given up: 0 the members' pages (file
 * 0x1D3 to the overlay; X002 export 20 mode 3, its export 0 from the first member, then export 1 for each until
 * export 0 says -1); 1 the battle file's slot 14 (0); 2 file 0x1D2's export 0; any other file 0x1DE (queued and
 * waited for), its export 9 under flag 0x109 and the scene's files (X002 export 1, 99); unless that was cancelled,
 * message 0x97E and the overlay's export 5: 999 for a yes, else -1 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x060594CC) s32 x007_map_menu(void)
{
    s16 list[16];
    s32 u, r;
    for (;;) {
        switch (x011_map_menu(0)) {
        case -1:
            return -1;
        case 0:
            s1st_load_file(0x1D3, 0x06088000);
            if (!x002_members_stub(3, list)) break;
            u = list[0];
            while ((u = CALLF(OVL88(0), s32, (s32))(u)) != -1) CALLF(OVL88(1), s32, (s32))(u);
            break;
        case 1:
            CALLF(SCENE_HOOK(14), void, (s32))(0);
            break;
        case 2:
            s1st_load_file(0x1D2, 0x06088000);
            CALLF(OVL88(0), s32, (void))();
            break;
        default:
            s1st_queue_load(0x1DE, 0x06088000);
            s1st_load_wait();
            x002_flag_set_stub(0x109);
            r = CALLF(OVL88(9), s32, (void))();
            x002_flag_clear_stub(0x109);
            x002_scene_files(99);
            if (r == -1) break;
            x003_say(0x97E, 0xA0, 0xB0, 1);
            r = CALLF(OVL88(5), s32, (void))();
            x003_close_all();
            return r ? 999 : -1;
        }
    }
}

/* an item kind put on from a unit's slot, asked first: not when the unit can't equip it (X002 export 42), nor when
 * what it wears in that place (export 66; +44 2 k) has row flag 1 or 8 (+3; 1 cursed); the question 0x96C (a no: 0),
 * then X002 export 45; a cursed one (flag 1) also plays sound 0x104, sets the record's +0xA6 and says 0x96D.
 * Returns 1 when it was put on, else 0 */
ORIG(0x0605C194) s32 x007_item_equip(s32 unit, s32 kind, s32 slot)
{
    s32 it = kind & ITEM_ID_MASK, k, cur, w;
    k = x002_equip_slot(it);
    cur = *(s16 *)(x002_record_stub(unit) + 44 + k * 2) & ITEM_ID_MASK;
    if (x002_can_equip(unit, it)) return 0;
    if (x002_item_row_stub(cur)[3] & 1) return 0;
    if (x002_item_row_stub(cur)[3] & 8) return 0;
    x003_msg_arg_set(unit, 1);
    x003_msg_arg_set(it, 2);
    w = x003_msg_width(0x96C);
    x003_msg_arg_set(unit, 1);
    x003_msg_arg_set(it, 2);
    x003_msg_arg_set(unit, 1);
    x003_msg_arg_set(it, 2);
    /* the original passes (0x96C, 0xA0, 0x98, w, 16, 0, 0): 0x0605B648 reads only the first */
    (void)w;
    if (x007_ask(0x96C) == 1) return 0;
    x002_equip(unit, slot);
    if (!(x002_item_row_stub(it)[3] & 1)) return 1;
    s1st_sound(0x104);
    x002_record_stub(unit)[0xA6] = 1;
    x003_style_reset();
    x003_msg_arg_set(unit, 1);
    x003_say(0x96D, 0xA0, 0x98, 1);
    return 1;
}

/* the reach of an entry k of the open menu (0x0605DB0C) of the unit 0x0605DB10 marked (X012 into 0x060B9000) and
 * shown (X006 export 6 (1)): k & 3 the slot, k >> 8 a spell's level (0: the slot's own, +0x25). Spells (1): the
 * spell's (+0x24; export 14). Items (2; +48): the item's spell's (export 15) when it has one (+22), isn't bit 14, and
 * the unit may equip it or its type (+2) is 9 or less. Weapons (0): export 13 with the weapon worn (+44) for the
 * while, when the unit may equip it. Otherwise the map cleared (export 1). k = -1: cleared, X006 export 6 (0) */
ORIG(0x060570E4) void x007_entry_reach(s32 k)
{
    u8 *r = x002_record_stub(MENU_UNIT);
    s32 lvl, slot, it, shown = 0;
    s16 *p, old;
    if (k == -1) {
        x012_range_clear(0x060B9000);
        x006_export6(0);
        return;
    }
    lvl = s1st_asr8(k);
#if OPT_SPELL_SLOTS
    slot = k & 7;                   /* (the eight slots; today's menus pass entries 0-3) */
#else
    slot = k & 3;
#endif
    if (MENU_KIND == 1) {
        if (!lvl) lvl = SS_LV(MENU_UNIT, r, slot);
        x012_spell_range((s16)MENU_UNIT, SS_ID(MENU_UNIT, r, slot), (s16)lvl, 0, 0x060B9000, 0x060B6000);
        shown = 1;
    } else if (MENU_KIND == 2) {
        it = *(s16 *)(r + 48 + slot * 2);
        if (SPELL_ITEM(x002_item_row_stub(it), it)
                && !(x002_can_equip(MENU_UNIT, it) && x002_item_row_stub(it)[2] > 9) && !(it & 0x4000)) {
            x012_item_range((s16)MENU_UNIT, (s16)it, 0, 0x060B9000, 0x060B6000);
            shown = 1;
        }
    } else if (MENU_KIND == 0) {
        p = (s16 *)(r + 44);
        old = *p;
        it = *(s16 *)(r + 48 + slot * 2);
        if (!x002_can_equip(MENU_UNIT, it)) {
            *p = it;
            x012_weapon_range((s16)MENU_UNIT, 0, 0x060B9000, 0x060B6000);
            *p = old;
            shown = 1;
        }
    }
    if (!shown) x012_range_clear(0x060B9000);
    x006_export6(1);
}

/* a unit's object made when it has none (characters 0-59: code id; monsters 128-187: X005 export 39's row for its
 * monster id + 200; | 0x1000), at its cell's centre, animation 1; a sprite object (+92 1) gets 1ST 0x060137BC (30)
 * in its instance's +42; movement types (+0x51) 5 and 6 fly (+93 21, +80 0x80000 or 0x40000, +72 a random 0-31),
 * the others +93 19. The cell's height (+0x7D) is set first; the object (old or new) faces +0x80, +97 cleared */
ORIG(0x06054E44) void x007_unit_obj_create(u32 id)
{
    u8 *r = x002_record_stub(id), **p = 0, *o;
    s32 code = 0, mt, v;
    if (id <= 59) {
        p = &UNIT_OBJ[id];
        code = id;
    }
    if (id - 128 <= 59) {
        p = &UNIT_OBJ[id];
        code = x005_monster_sheet(MON_ID(r)) + 200;
    }
    if (!p) return;
    r[0x7D] = *((const u8 *)0x060B6000 + r[0x7E] * 128 + r[0x7C] * 2);
    o = *p;
    if (!o) {
        o = x005_obj_create(code | 0x1000, (r[0x7C] * 32 + 16) << 16, 0, (r[0x7E] * 32 + 16) << 16);
        *p = o;
        if (!o) return;
        x005_obj_set_anim(o, 1);
        if (o[92] == 1) *(s16 *)(*(u8 **)(o + 88) + 42) = s1st_137BC(30);
        mt = r[0x51];
        if (mt == 5 || mt == 6) {
            o[93] = 21;
            *(s32 *)(o + 80) = mt == 5 ? 0x80000 : 0x40000;
            v = s1st_rand16();
            *(s32 *)(o + 72) = v % 32;
        } else
            o[93] = 19;
    }
    *(s16 *)(o + 8) = *(s16 *)(r + 0x80);
    o[97] = 0;
}

/* the map objects (0x0605DBC0, 16) made from the event map 0x060B8000: for each cell of kind 3, each of the scene's
 * events (0x0605E00C) of kind 19 (+0 & 0xFFF) and that cell's id (+2) gets an object of code 0 at the cell's centre
 * (+92 4; 7 when +8 & 0xF0000 is 0x10000), facing +0 & 0xF000, +6 0x2800 when the event's flag (+4) is set, X005
 * export 22, its cell (+104, +106), +97 1; the cell's attribute low byte (0x060B6001) cleared, the object kept by
 * id */
ORIG(0x06055178) void x007_map_objects_create(void)
{
    const u8 *em = (const u8 *)0x060B8000;
    s32 i, x, y, id, cx, cz = 0x100000;
    s16 *e;
    u8 *o;
    for (i = 0; i <= 15; i++) OBJECTS[i] = 0;
    for (y = 0; y <= 63; y++, cz += 0x200000) {
        for (x = 0, cx = 0x100000; x <= 63; x++, cx += 0x200000) {
            id = *em & 15;
            if (*em++ >> 4 != 3) continue;
            for (e = *(s16 **)0x0605E00C; e[0] != -1; e += 6) {
                if ((e[0] & 0xFFF) != 19 || e[1] != id) continue;
                o = x005_obj_create(0, cx, 0, cz);
                if (!o) continue;
                o[92] = 4;
                if ((*(u32 *)(e + 4) & 0xF0000) == 0x10000) o[92] = 7;
                *(s16 *)(o + 8) = e[0] & 0xF000;
                if (x002_flag_stub(e[2])) *(s16 *)(o + 6) = 0x2800;
                x005_export22(o);
                *(s16 *)(o + 104) = *(s32 *)(o + 12) / 0x10000;
                *(s16 *)(o + 106) = *(s32 *)(o + 20) / 0x10000;
                o[97] = 1;
                ((u8 *)0x060B6001)[(y * 64 + x) * 2] = 0;
                OBJECTS[e[1]] = o;
            }
        }
    }
}

/* the textures' colour callback (registered by 0x06055888) with a count k: k = 0 builds the 128 colours 0x0605D978
 * (from |i - 64| up to 63, d: blue d / 4 + 16 and green 3 d / 8 + 8, the other way round in the second half, red
 * d / 2; bit 15 set) and the 16 pairs 0x0605DA78 (0) and 0x0605DAB8 ({0x100, 64}, {0x80, 0x200} or {16, 0x400} by
 * i % 4: 2, 1, else); any other k sets the second word of 0x0605DA78's entry 4 ((k / 4) % 4) + 2 to 1ST 0x0600A6AC
 * (1ST 0x060057E0 (k * 0xC00), 0xF00). The first argument is unused */
ORIG(0x06055658) void x007_texture_wave(s32 a, s32 k)
{
    s16 *p = (s16 *)0x0605D978, *q;
    s32 i, d, hi, mid, m;
    if (k) {
        *(s16 *)(0x0605DA78 + (k / 4 % 4) * 16 + 10) = s1st_0A6AC(s1st_057E0((s16)(k * 0xC00)), 0xF00);
        return;
    }
    for (i = 0; i <= 127; i++) {
        d = i - 64;
        if (d < 0) d = 64 - i;
        if (d > 63) d = 63;
        if (i > 63) {
            hi = (d / 4 + 16) & 31;
            mid = d * 3 / 8 + 8;
        } else {
            hi = (d * 3 / 8 + 8) & 31;
            mid = d / 4 + 16;
        }
        *p++ = hi << 10 | (mid & 31) << 5 | (d / 2 & 31) | 0x8000;
    }
    for (i = 0, p = (s16 *)0x0605DA78, q = (s16 *)0x0605DAB8; i <= 15; i++, p += 2, q += 2) {
        p[0] = 0;
        p[1] = 0;
        m = i % 4;
        if (m == 2) {
            q[0] = 0x100;
            q[1] = 64;
        } else if (m == 1) {
            q[0] = 0x80;
            q[1] = 0x200;
        } else {
            q[0] = 16;
            q[1] = 0x400;
        }
    }
}

/* export 2: a list of statics placed (24-byte entries ended by code -1: +0 code, +2 flag (-1 none; bit 12: shown
 * while set, else while clear), +4 script, +8 x, +12 y, +16 z, +20 angle), kept in the first free of 0x06023AA0's
 * four words. Codes 0-59 are the characters themselves; codes up to 0x2705 take ids from id on (to 90, where it
 * stops). Each one's object (its unit's when there is one, moved there; else a new one of code | 0x1000) gets
 * animation 1 (a sprite object's instance +42 1ST 0x060137BC (30)), the angle, the script, its cell (+104, +106) and
 * +97 1 under flag 0x22E, else 3; the unit's entry takes it (0 when none was made). A code above 0x2705 keeps the
 * id before it; as the first entry the original would use whatever its caller left in r14, here 0 */
ORIG(0x0605B67C) void x007_statics_place(u32 list, s32 id)
{
    s16 *e = (s16 *)list;
    s32 i, uid = 0, f;
    u8 *o, *sp;
    for (i = 0; i <= 3; i++)
        if (!STATIC_LISTS[i]) {
            STATIC_LISTS[i] = list;
            break;
        }
    if (e[0] == -1) return;
    for (;; e += 12) {
        if (id > 90) return;
        /* OPT_SCENARIO_BANKS: S1's battles number their actors as S1 does (S1's placement tests an actor's condition
         * before it takes an id: one left out takes none; X008 export 2 does the same in S1's fields) */
        if (BANK_BATTLE_S1 && e[0] > 59 && e[1] != -1
            && ((e[1] & 0x1000) ? !x002_flag_stub(e[1] & 0xFFF) : x002_flag_stub(e[1] & 0xFFF)))
            goto next;
        if (e[0] <= 59)
            uid = e[0];
        else if (e[0] <= 0x2705)
            uid = id++;
        f = e[1];
        if (f != -1) {
            if (f & 0x1000) {
                if (!x002_flag_stub(f & 0xFFF)) goto next;
            } else if (x002_flag_stub(f & 0xFFF))
                goto next;
        }
        o = x007_unit_obj(uid);
        if (!o)
            o = x005_obj_create(e[0] | 0x1000, *(s32 *)(e + 4), *(s32 *)(e + 6), *(s32 *)(e + 8));
        else
            x005_obj_set_pos(o, *(s32 *)(e + 4), *(s32 *)(e + 6), *(s32 *)(e + 8));
        if (o) {
            x005_obj_set_anim(o, 1);
            if (o[92] == 1 && (sp = *(u8 **)(o + 88))) *(s16 *)(sp + 42) = s1st_137BC(30);
            *(s16 *)(o + 8) = e[10];
            x005_obj_set_script(o, *(u32 *)(e + 2));
            *(s16 *)(o + 104) = *(s32 *)(o + 12) / 0x10000;
            *(s16 *)(o + 106) = *(s32 *)(o + 20) / 0x10000;
            o[97] = x002_flag_stub(0x22E) ? 1 : 3;
        }
        UNIT_OBJ[uid] = o;
next:
        if (e[12] == -1) return;
    }
}

/* a unit's support partners' markers updated (X013 export 3, each once): 0x06055D64 with their band (4 at
 * friendship level 4); with near, those within 1 cell (2 at level 4) get bit 7 and turn to face the unit (1ST
 * 0x0600A6F0), the others face their +0x80; their objects get the script 0x0605D558 */
ORIG(0x06055EB8) void x007_partners_update(s32 unit, s32 near)
{
    s16 list[60], seen[60];
    u8 *r = x002_record_stub(unit), *uo = x007_unit_obj_stub(unit), *pr, *o;
    s32 n, i, id, v, range, dx, dy;
    s1st_clear_words((u32)seen, 30);
    n = x013_partners(unit, list);
    for (i = 0; i < n; i++) {
        id = list[i * 2];
        pr = x002_record_stub(id);
        o = x007_unit_obj_stub(id);
        if (seen[id]) continue;
        seen[id] = 1;
        if (x013_friend_level(unit, id) == 4) {
            v = 4;
            range = 2;
        } else {
            v = list[i * 2 + 1];
            range = 1;
        }
        if (near) {
            dx = r[0x7C] - pr[0x7C];
            if (dx < 0) dx = pr[0x7C] - r[0x7C];
            dy = r[0x7E] - pr[0x7E];
            if (dy < 0) dy = pr[0x7E] - r[0x7E];
            if (dx + dy <= range) {
                x007_unit_marker_anim(id, v | 0x80);
                if (o) {
                    *(s16 *)(o + 104) = s1st_0A6F0(*(s32 *)(uo + 20) - *(s32 *)(o + 20),
                                                   *(s32 *)(uo + 12) - *(s32 *)(o + 12));
                    x005_obj_set_script(o, 0x0605D558);
                }
                continue;
            }
        }
        x007_unit_marker_anim(id, v);
        if (o) {
            *(s16 *)(o + 104) = *(s16 *)(pr + 0x80);
            x005_obj_set_script(o, 0x0605D558);
        }
    }
}

/* unit a's item in slot given to unit b: to itself, message 0x95B and the item moved to its first free slot; to a
 * unit with a free fourth slot (+54), message 0x959, the item moved and put on (0x0605C194) when it can be; to a
 * full one, b picks one of its own (X011 export 9; 3 frames; -1 when cancelled; an item word 0x100 can't be given,
 * message 0x95F) and the two are swapped (message 0x95A), each put on by its new owner when it can be. Returns 0 */
ORIG(0x0605BA10) s32 x007_item_give(s32 a, s32 slot, s32 b)
{
    s32 it = *(s16 *)(x002_record_stub(a) + 48 + slot * 2), k, bk, sa, sb;
    if (a == b) {
        x003_msg_arg_set(a, 1);
        x003_msg_arg_set(it & ITEM_ID_MASK, 2);
        x003_say(0x95B, 0xA0, 0x98, 1);
        x002_item_remove(a, slot);
        x002_give_item(a, it);
        return 0;
    }
    if (!*(s16 *)(x002_record_stub(b) + 54)) {
        x003_msg_arg_set(a, 1);
        x003_msg_arg_set(it & ITEM_ID_MASK, 2);
        x003_msg_arg_set(b, 1);
        x003_say(0x959, 0xA0, 0x98, 1);
        x002_item_remove(a, slot);
        sb = x002_give_item(b, it);
        x007_item_equip(b, it, sb);
        return 0;
    }
    for (;;) {
        k = x011_item_pick(b, 0, 0);
        s1st_frame_wait(3);
        if (k == -1) return -1;
        if (*(s16 *)(x002_record_stub(b) + 48 + k * 2) != 0x100) break;
        x003_msg_arg_set(0x100, 2);
        x003_say(0x95F, 0xA0, 0x90, 1);
    }
    bk = *(s16 *)(x002_record_stub(b) + 48 + k * 2);
    x003_msg_arg_set(a, 1);
    x003_msg_arg_set(it & ITEM_ID_MASK, 2);
    x003_msg_arg_set(b, 1);
    x003_msg_arg_set(bk & ITEM_ID_MASK, 2);
    x003_say(0x95A, 0xA0, 0x98, 1);
    x002_item_remove(a, slot);
    x002_item_remove(b, k);
    sa = x002_give_item(a, bk);
    sb = x002_give_item(b, it);
    x007_item_equip(b, it, sb);
    x007_item_equip(a, bk, sa);
    return 0;
}

/* export 21: a unit appearing: its object (none: nothing) put on its cell's centre at scale 0 (move target x, z
 * 0x80000000, +44 0, +92 cleared for the while), followed by the map object (0x0605DC8C +108); a frame; a ground
 * object (export 14) from the map object comes down to it (X005 export 22; +52 0x200000, +56 0x100000) and both
 * moves are waited for; then over 3 frames the unit grows by 0x1000 and turns by 0x2000 a frame while the ground
 * object halves, which is freed; sound 0x22F; 13 more frames of growing and turning; +44 -0xA0000; message 0x97C
 * (the unit) */
ORIG(0x060563DC) void x007_unit_appear(s32 id)
{
    u8 *o = x007_unit_obj(id), *r, *g;
    s32 i, f;
    if (!o) return;
    r = x002_record_stub(id);
    *(s32 *)(o + 12) = r[0x7C] * 0x200000 + 0x100000;
    *(s32 *)(o + 20) = r[0x7E] * 0x200000 + 0x100000;
    *(u32 *)(o + 60) = 0x80000000;
    *(u32 *)(o + 68) = 0x80000000;
    *(s32 *)(o + 44) = 0;
    f = o[92];
    o[92] = 0;
    *(s32 *)(o + 28) = 0;
    *(s32 *)(o + 32) = 0;
    *(s32 *)(o + 36) = 0;
    *(u8 **)(MAP_OBJ + 108) = o;
    o[92] &= 127;
    s1st_frame_wait(1);
    g = x007_ground_obj_create(MAP_OBJ, 1);
    *(s32 *)(g + 24) = *(s32 *)(o + 24);
    *(s16 *)(g + 104) = *(s32 *)(MAP_OBJ + 12) / 0x10000;
    *(s16 *)(g + 106) = *(s32 *)(MAP_OBJ + 20) / 0x10000;
    x005_export22(g);
    *(s32 *)(g + 52) = 0x200000;
    *(s32 *)(g + 56) = 0x100000;
    g[98] = 0;
    g[96] = 1;
    x005_obj_move_to(g, *(s32 *)(o + 12), *(s32 *)(o + 16), *(s32 *)(o + 20));
    x005_obj_wait_move(g);
    x005_obj_wait_move(MAP_OBJ);
    o[92] = f;
    for (i = 0; i <= 2; i++) {
        *(s32 *)(o + 28) += 0x1000;
        *(s32 *)(o + 32) += 0x1000;
        *(s32 *)(o + 36) += 0x1000;
        *(s16 *)(o + 8) += 0x2000;
        *(s32 *)(g + 28) /= 2;
        *(s32 *)(g + 32) /= 2;
        *(s32 *)(g + 36) /= 2;
        s1st_frame_wait(1);
    }
    x005_obj_free(g);
    s1st_sound(0x22F);
    for (i = 0; i <= 12; i++) {
        *(s32 *)(o + 28) += 0x1000;
        *(s32 *)(o + 32) += 0x1000;
        *(s32 *)(o + 36) += 0x1000;
        *(s16 *)(o + 8) += 0x2000;
        s1st_frame_wait(1);
    }
    *(s32 *)(o + 44) = -0xA0000;
    x003_text_params_reset();
    x003_msg_arg_set(id, 1);
    x003_say(0x97C, 0xA0, 0x90, 1);
}

/* the equip screen for a unit (the overlay's exports 0-3 at 0x06088000, its window 0x0605D7C8 (0xC5, 66, 0xE0, 89)
 * made when there is none; no window: 0), after X011 export 20 (0) and the load queue: export 0 picks a place (-1
 * closes; an odd answer k sets *out to 1 and returns k / 2); a place whose worn item is cursed or fixed (row +3 flag 1
 * or 8) plays sound 0x202; else export 3, then export 1 picks one of the unit's items (-1: export 2 and back), export
 * 2: the item word 0xFF takes off what is worn there (into the bag, X002 export 36), any other is put on (X002 export
 * 45; a cursed one: sound 0x104, +0xA6, message 0x96D). Then the window closed, the icons' texts freed (export 12) and
 * X011 export 19 (unit, 0). Returns 0, or -1 when closed */
ORIG(0x0605BD00) s32 x007_equip_screen(s32 unit, s32 *out)
{
    u32 *w = (u32 *)0x0605D7C8;
    s32 k, place, sl, it, res, cur;
    s16 *p;
    u8 *r;
    x011_export20(0);
    s1st_load_wait();
    if (!*w) {
        *w = x003_window_new(0xC5, 66, 0xE0, 89, 0);
        if (!*w) return 0;
    }
    x007_icons_load();
    for (;;) {
        k = CALLF(OVL88(0), s32, (u32, s32, s32))(*w, unit, 1);
        if (k == -1) {
            res = -1;
            break;
        }
        if (k & 1) {
            *out = 1;
            res = k / 2;
            break;
        }
        place = k > 1;
        cur = *(s16 *)(x002_record_stub(unit) + 44 + place * 2) & ITEM_ID_MASK;
        if ((x002_item_row_stub(cur)[3] & 1) || (x002_item_row_stub(cur)[3] & 8)) {
            s1st_sound(0x202);
            continue;
        }
        CALLF(OVL88(3), s32, (s32, s32))(unit, place);
        sl = CALLF(OVL88(1), s32, (u32, s32, s32, s32))(*w, unit, place, 1);
        if (sl == -1) {
            CALLF(OVL88(2), s32, (s32))(unit);
            continue;
        }
        r = x002_record_stub(unit);
        it = *(s16 *)(r + 48 + sl * 2);
        CALLF(OVL88(2), s32, (s32))(unit);
        if (it == 0xFF) {
            p = (s16 *)(r + 44 + place * 2);
            x002_give_item(unit, *p);
            *p = 0;
            x002_recompute(unit);
            res = 0;
            break;
        }
        x002_equip(unit, sl);
        res = 0;
        if (!(x002_item_row_stub(*(s16 *)(x002_record_stub(unit) + 44 + place * 2) & ITEM_ID_MASK)[3] & 1)) break;
        s1st_sound(0x104);
        x002_record_stub(unit)[0xA6] = 1;
        x003_msg_arg_set(unit, 1);
        x003_say(0x96D, 0xA0, 0x98, 1);
        break;
    }
    x003_window_close_se((void *)*w);
    *w = 0;
    x007_texts_free();
    x011_export19(unit, 0);
    return res;
}

/* the items of X002's list (*0x0602A360, s16, 0-ended) given to a unit: with a free fourth slot (+54) each goes in
 * (message 0x973); with a full bag (message 0x972) the unit picks one to drop (0x974; X011 export 9): an item with row
 * flag 0x20 and no price can't be (0x960), the question 0x961 (a no picks again), then the dropped one goes to the
 * deals (X002 export 50) and the new one in (0x975); cancelling offers to leave the new one (the same check, the
 * question 0x97B; 0x976 and it goes to the deals). Returns 0 */
ORIG(0x0605BF1C) s32 x007_items_receive(s32 unit)
{
    s16 *pp = *(s16 **)0x0602A360;
    s32 it, k, bk, w;
#if OPT_FIX_COUNTER_ITEMS
    s32 tagged = 0, dst;
#endif
    while ((it = *pp) != 0) {
        pp++;
#if OPT_FIX_COUNTER_ITEMS
        /* a tag entry (X013 x013_ko, 0x7F00 + character) names the character whose counter felled the acting monster: the items
         * after it go to that character; a full bag sends them to the force leader (game state +0x100), a full leader's to the HQ's
         * storage ("...carrying too much already", 0x972). (12 Dec 2026: they went to the deals, the shops' rare items, which keep no
         * common item: those were lost.) The deals, 0x976, only when the storage holds its most of the kind */
        if (it >= 0x7F00) {
            unit = it - 0x7F00;
            tagged = 1;
            continue;
        }
        if (tagged) {
            dst = unit;
            if (*(s16 *)(x002_record_stub(dst) + 54)) dst = GS[0x100];
            x003_msg_arg_set(it, 2);
            x003_msg_arg_set(dst, 1);
            if (*(s16 *)(x002_record_stub(dst) + 54)) {
                if (x002_depot_add(it) == -1) {
                    x003_say(0x976, 0xA0, 0x98, 1);
                    x002_deal_add(it);
                } else
                    x003_say(0x972, 0xA0, 0x98, 1);
                continue;
            }
            x003_say(0x973, 0xA0, 0x98, 1);
            x002_give_item(dst, it);
            continue;
        }
#endif
        if (!*(s16 *)(x002_record_stub(unit) + 54)) {
            x003_msg_arg_set(it, 2);
            x003_msg_arg_set(unit, 1);
            x003_say(0x973, 0xA0, 0x98, 1);
            x002_give_item(unit, it);
            continue;
        }
        x003_say(0x972, 0xA0, 0x80, 1);
        for (;;) {
            x003_msg_arg_set(it, 2);
            x003_msg_arg_set(unit, 1);
            x003_say(0x974, 0xA0, 0x80, 1);
            k = (s16)x011_item_pick(unit, 0, 0);
            if (k != -1) {
                bk = *(s16 *)(x002_record_stub(unit) + 48 + k * 2);
                x003_close_all();
                if ((x002_item_row_stub(bk & ITEM_ID_MASK)[3] & 32) && !*(u16 *)x002_item_row_stub(bk & ITEM_ID_MASK)) {
                    x003_msg_arg_set(bk & ITEM_ID_MASK, 2);
                    x003_say(0x960, 0xA0, 0x80, 1);
                    continue;
                }
                bk &= ITEM_ID_MASK;
                x003_msg_arg_set(bk, 2);
                w = (s16)x003_msg_width(0x961);
                x003_msg_arg_set(bk, 2);
                /* the original passes (0x961, 0xA0, 0xA2, w, 12, 0, -2): 0x0605B648 reads only the first */
                (void)w;
                if (x007_ask(0x961) == 1) continue;
                x002_deal_add(bk);
                x002_item_remove(unit, k);
                x002_give_item(unit, it);
                x003_msg_arg_set(unit, 1);
                x003_msg_arg_set(bk, 2);
                x003_msg_arg_set(it, 2);
                x003_say(0x975, 0xA0, 0x98, 1);
                break;
            }
            x003_close_all();
            if ((x002_item_row_stub(it & ITEM_ID_MASK)[3] & 32) && !*(u16 *)x002_item_row_stub(it & ITEM_ID_MASK)) {
                x003_msg_arg_set(it & ITEM_ID_MASK, 2);
                x003_say(0x960, 0xA0, 0x80, 1);
                continue;
            }
            x003_msg_arg_set(it, 2);
            w = (s16)x003_msg_width(0x97B);
            x003_msg_arg_set(it, 2);
            /* passed (0x97B, 0xA0, 0xA2, w, 12, 0, -2) */
            if (x007_ask(0x97B) == 1) continue;
            x003_msg_arg_set(it, 2);
            x003_say(0x976, 0xA0, 0x98, 1);
            x002_deal_add(it);
            break;
        }
    }
    return 0;
}

/* the turn order built into GS +44 (s16, -1 ended; GS +42, the current turn, 0): each character on the field (+0x99)
 * with HP and each monster with HP gets as many entries as its turns (0x06056AC8's b), keyed by its value a, halved
 * for each further one; each key then gets (rand % key + rand % key) / 20 added; id 60 is added with key 0 and the
 * list sorted by key, highest first (a bubble sort that stops when nothing moves). Returns the count, 60's entry
 * counted */
ORIG(0x06056B18) s32 x007_turn_order(void)
{
    struct { s16 id, key; } e[100];
    s32 a, b, n = 0, id, j, i, v1, v2, k, m1, m2, sw, left;
    s16 t;
    u8 *r;
#if X007_TIGHT
    for (ALL_UNITS(id)) {
        r = x002_record_stub(id);
        if (*(s16 *)(r + 0x82) <= 0 || (id < 60 && !r[0x99])) continue;
        x007_turn_keys(id, &a, &b);
        for (j = 0; j < b; j++) {
            e[n].id = id;
            e[n++].key = a;
            a /= 2;
        }
    }
#else
    for (id = 0; id <= 59; id++) {
        r = x002_record_stub(id);
        if (*(s16 *)(r + 0x82) <= 0 || !r[0x99]) continue;
        x007_turn_keys(id, &a, &b);
        for (j = 0; j < b; j++) {
            e[n].id = id;
            e[n++].key = a;
            a /= 2;
        }
    }
    for (id = 0x80; id <= 0xBB; id++) {
        r = x002_record_stub(id);
        if (*(s16 *)(r + 0x82) <= 0) continue;
        x007_turn_keys(id, &a, &b);
        for (j = 0; j < b; j++) {
            e[n].id = id;
            e[n++].key = a;
            a /= 2;
        }
    }
#endif
    for (i = 0; i < n; i++) {
        k = e[i].key;
        v1 = s1st_rand16();
        v2 = s1st_rand16();
        m1 = v1 - s1st_div(v1, k) * k;
        m2 = v2 - s1st_div(v2, k) * k;
        e[i].key += (m1 + m2) / 20;
    }
    e[n].id = 60;
    e[n++].key = 0;
    for (left = n - 2; left > 0; left--) {
        sw = 0;
        for (j = n - 1; j > 0; j--)
            if (e[j].key > e[j - 1].key) {
                t = e[j].id;
                e[j].id = e[j - 1].id;
                e[j - 1].id = t;
                t = e[j].key;
                e[j].key = e[j - 1].key;
                e[j - 1].key = t;
                sw++;
            }
        if (!sw) break;
    }
    for (i = 0; i < n; i++) *(s16 *)(GS + 44 + i * 2) = e[i].id;
    *(s16 *)(GS + 44 + n * 2) = -1;
    *(s16 *)(GS + 42) = 0;
    return n;
}

/* the front changed over when the active one (GS +0x101) has no fighters left. The first call only sets flag 0x22A;
 * nothing happens without flag 0x22D. By GS +0x103: 1 and 2 swap the front between 4 and GS +0x102 (once), 3 moves to
 * the next scenario (X002 export 83 (0); twice at most). The first front with a character with HP, or a monster with
 * HP that counts (X012 export 34 without 0x40), is taken: X002 export 5, the stage files (the overlay's exports 62
 * and 63 by GS +26), X002 export 1 (11) when export 5 said 2, the map prefetched, 15 frames, a fade out (white under
 * flag 0x100, which is cleared) waited for, 1ST's change-over (0x06010708, 0x060150CC, the frame callbacks cleared), the overlay's
 * export 64, X002 export 1 (12 when export 5 said 2, then 2), the music, 0x06054A30 in mode 3, 0x060150F0, the map
 * brought back around the first unit listed (export 15, 0x060568B0), X002 export 1 (99), the fade waited for. With
 * none, the front is put back. (Another mode leaves the try count unset in the original, a stack word; here 0) */
ORIG(0x06056D68) void x007_front_change(void)
{
    s16 list[100];
    s32 nc = 0, nm = 0, mode, nf = 0, k, id, s;
    u32 saved = GS[0x101];
    u8 *r;
    if (!x002_flag_stub(0x22A)) {
        x002_flag_set_stub(0x22A);
        return;
    }
    if (!x002_flag_stub(0x22D)) return;
    mode = GS[0x103];
    if ((u32)(mode - 1) <= 1) nf = 1;
    if (mode == 3) nf = 2;
    for (k = 0; k < nf; k++) {
        if ((u32)(mode - 1) <= 1) GS[0x101] = GS[0x101] == 4 ? GS[0x102] : 4;
        if (mode == 3) x002_scenario(0);
#if X007_TIGHT
        for (ALL_UNITS(id)) {
            r = x002_record_stub(id);
            if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) > 0) {
                if (id < 60) nc++;
                else if (!(x012_slot_flags((s16)id) & 64)) nm++;
            }
        }
#else
        for (id = 0; id <= 59; id++) {
            r = x002_record_stub(id);
            if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) > 0) nc++;
        }
        for (id = 0x80; id <= 0xBB; id++) {
            r = x002_record_stub(id);
            if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) > 0 && !(x012_slot_flags((s16)id) & 64)) nm++;
        }
#endif
        if (nc || nm) break;
    }
    if (!nc && !nm) {
        GS[0x101] = saved;
        return;
    }
    s = x002_battle_row();
    s1st_load_wait();
    CALLF(OVL88(63), s32, (s32))(CALLF(OVL88(62), s32, (s32))(*(s16 *)(GS + 26)));
    if (s == 2) x002_scene_files(11);
    x002_prefetch_map();
    s1st_frame_wait(15);
    if (x002_flag_stub(0x100))
        s1st_fade_white(115, 30);
    else
        s1st_fade_black(115, 30);
    x002_flag_clear_stub(0x100);
    s1st_fade_wait();
    s1st_10708();
    s1st_task_off();
    s1st_callbacks_reset();
    CALLF(OVL88(64), void, (void))();
    if (s == 2) x002_scene_files(12);
    x002_scene_files(2);
    s1st_load_wait();
    x002_scene_music();
    if (GS[0x103] == 3) {
        x007_sheets_load();
        s1st_load_wait();
    }
    x007_nothing();
    s1st_150F0();
    x007_units_list(list);
    MAP_RETURN(list[0], 20);
    x002_scene_files(99);
    s1st_fade_wait();
}

/* the battle's sprite sheets loaded, from 0x00290000 downward (0x0605DBB4 the lowest): X005 export 33, the scene's
 * sheet (0x00210000) registered, the lists cleared. The characters (X002 export 20 mode 1; in mode 3 (GS +0x103) the
 * scenario | 0x1000; in mode 4 also the battle file's slot 42's) without a sheet yet (X005 export 1): from their row
 * of 0x0605C650 (28 bytes: id, file, then 8 per class tier: sector, size / 16), queued with 0x060549F4 to register
 * each when it is in (0x0605D840). The monsters (X002 export 79 for 0-7, in mode 4 also slot 42's; bit 12 marks
 * them) by X005 export 39's sheet (+200 not there yet), from 0x0605CFE0 (sector, size / 16), files 0xC4 and 0xC5 by
 * turns, registered at once (0x0605D930) */
ORIG(0x06054A30) void x007_sheets_load(void)
{
    s16 list[120];
    s32 alt = 0, n = 0, mode, i, j, id, t, cnt, k, m, v;
    const u8 *row, *e;
    u32 *top = (u32 *)0x0605DBB4;
    x005_export33();
    x005_sheet_register(0x00210000);
#if X007_TIGHT
    for (i = 0; i <= 75; i++) SHEETS_CHAR[i] = 0;       /* both tables: one run of 76 words */
#else
    for (i = 0; i <= 59; i++) SHEETS_CHAR[i] = 0;
    for (i = 0; i <= 15; i++) SHEETS_OTHER[i] = 0;
#endif
    mode = GS[0x103];
#if OPT_SCENARIO_BANKS
    if ((u32)mode <= 2)                                  /* front mode 2 through the layer (banks.h) */
        n = bank_sheet_members(mode, list);
    else if (mode == 7 && BANK_BATTLE_S2) {
        /* S2's battle 69: the active members, then force 1's benched, the S1 characters X1BTL229 can field (S2 X007
         * 0x06054DA8: list mode 2 with +0x102 at 1 for the call; S2_BATTLE_RULES.md case E) */
        n = x002_members_stub(1, list);
        t = GS[0x102];
        GS[0x102] = 1;
        n += x002_members_stub(2, list + n);
        GS[0x102] = t;
    }
#else
    if ((u32)mode <= 1)
        n = x002_members_stub(1, list);
#endif
    else if (mode == 4) {
        n = x002_members_stub(1, list);
        n += CALLF(SCENE_HOOK(42), s32, (s16 *))(list + n);
    } else if (mode == 3)
        n = x002_members_stub(GS[0x101] | 0x1000, list);
    *top = 0x290000;
    for (i = 0; i < n; i++) {
        id = list[i];
        if (id & 0x1000) continue;
        if (x005_sheet_loaded(id)) continue;
        row = (const u8 *)0x0605C650;
        for (j = 0; *(s16 *)row != id;) {
            row += 28;
            if (++j > 59) break;
        }
        t = x002_class_tier_stub(id);
        e = row + t * 8;
        *top -= *(u16 *)(e + 6) * 16;
        s1st_load_cb(*(s16 *)(row + 2), *top, *(u16 *)(e + 4) * 0x800, *(u16 *)(e + 6) * 16, 0x060549F4, *top);
        SHEETS_CHAR[id] = *top;
    }
    for (k = 0, cnt = 0; k <= 7; k++, cnt++) {
        v = OPT_SCENARIO_BANKS ? bank_extra_monster(k) : x002_export79(k);   /* banks.h */
        if (v) v |= 0x1000;
        list[k] = v;
    }
    if (GS[0x103] == 4) cnt += CALLF(SCENE_HOOK(42), s32, (s16 *))(list + cnt);
    for (i = 0, k = 0; i < cnt; i++) {
        v = list[i];
        if (!(v & 0x1000)) continue;
        m = x005_monster_sheet(v & 0xFFF);
        if (x005_sheet_loaded(m + 200)) continue;
        e = (const u8 *)0x0605CFE0 + m * 4;
        *top -= *(u16 *)(e + 2) * 16;
        alt ^= 1;
        s1st_load_at(alt ? 0xC4 : 0xC5, *top, *(u16 *)e * 0x800, *(u16 *)(e + 2) * 16);
        x007_sheet_register_dbg(*top);
        SHEETS_OTHER[k++] = *top;
    }
}

/* the ground object's draw callback (export 14's sprite instance script, n = +108): moving (+60 not 0x80000000), it
 * faces its target (+8 the angle + 0x4000, +6 0x4000) and its scale +28 follows the travel, n + ((1 - |2 d - D| / D)
 * D / 256) / 2 at most 5 n (d to the target, D from the start cell +104, +106; 1ST 0x0600A6B8 the lengths), unless
 * both are 0; standing, +28 is n (above 0x1FFF) or +36, its cell is kept, +6 0x4800 and +8 turns by 0x800. Then, 20
 * units up: with n above 0x1FFF a ring (0x0605D4E0 at 0xE00, turned half round), and the object's own (x and z scale
 * 1 - +95 / 4), at +28, +32, +36. Returns 0 */
ORIG(0x06055934) s32 x007_ground_draw(u8 *o)
{
    u32 n = *(u32 *)(o + 108);
    s32 dx, dz, d, dd, t, q, s;
    if (*(u32 *)(o + 60) != 0x80000000) {
        *(s16 *)(o + 8) = 0;
        dx = (s16)((*(s32 *)(o + 60) - *(s32 *)(o + 12)) / 0x10000);
        dz = (s16)((*(s32 *)(o + 68) - *(s32 *)(o + 20)) / 0x10000);
        d = s1st_0A6B8(dx * dx + dz * dz);
        dx = (s16)(*(s32 *)(o + 60) / 0x10000) - *(s16 *)(o + 104);
        dz = (s16)(*(s32 *)(o + 68) / 0x10000) - *(s16 *)(o + 106);
        dd = s1st_0A6B8(dx * dx + dz * dz);
        if (dd || d) {
            *(s16 *)(o + 8) = s1st_0A6F0(dz, dx) + 0x4000;
            *(s16 *)(o + 6) = 0x4000;
            t = 2 * d - dd;
            if (t < 0) t = dd - 2 * d;
            q = s1st_div(t << 16, dd);
            q = s1st_div((0x10000 - q) * dd, 0x100);
            *(s32 *)(o + 28) = q / 2 + n;
            if (*(s32 *)(o + 28) > (s32)(n * 5)) *(s32 *)(o + 28) = n * 5;
        }
    } else {
        *(s32 *)(o + 28) = n > 0x1FFF ? (s32)n : *(s32 *)(o + 36);
        *(s16 *)(o + 104) = *(s32 *)(o + 12) / 0x10000;
        *(s16 *)(o + 106) = *(s32 *)(o + 20) / 0x10000;
        *(s16 *)(o + 6) = 0x4800;
        *(s16 *)(o + 8) += 0x800;
    }
    s1st_15620();
    s1st_055BC(*(s32 *)(o + 12), *(s32 *)(o + 16) - 0x140000, *(s32 *)(o + 20));
    if (*(u32 *)(o + 108) > 0x1FFF) {
        s1st_15620();
        s1st_156F0(0xE00, 0xE00, 0xE00);
        s1st_09B54(*(s16 *)(o + 10));
        s1st_09ADC((s16)(*(s16 *)(o + 8) + 0x8000));
        s1st_09A64(*(s16 *)(o + 6));
        s1st_15740(0x0605D4E0);
        s1st_15650();
    }
    s = 0x10000 - (((u32)o[95] << 8 >> 2) << 8);
    s1st_156F0(s, 0x10000, s);
    s1st_09B54(*(s16 *)(o + 10));
    s1st_09ADC(*(s16 *)(o + 8));
    s1st_09A64(*(s16 *)(o + 6));
    s1st_156F0(*(s32 *)(o + 28), *(s32 *)(o + 32), *(s32 *)(o + 36));
    s1st_15740(0x0605D4E0);
    s1st_15650();
    return 0;
}

/* an AI unit's turn on the map: its reach marked (X012 export 6 into 0x060B9000, costs 0x060BA000) and shown, its
 * object readied (+98 1, +96 0, +52 0x80000, +56 0x40000, +92 bit 7), a frame; the AI's choice (X012 export 22 under
 * flag 0x248: act, and its path into a frame buffer), a frame; the walk (animation 2, 0x06059820, then 1), the map
 * cleared; it turns (0x1000 a frame at most) to face an event cell next to it (0x06057284, the last found of: below
 * 0, above 0x8000, right 0x4000, left 0xC000); then an action of a battle kind (0x060597F8) is carried out (5 frames,
 * 0x06058804 on the unit export 25 names). Returns the action's kind. X012's AI copies stale stack words into its
 * plan records (X012 0x060788A4) and so into act's unset fields, and once into its AI point 1 (0x0607BAEC); with this
 * C's frame 8 bytes deeper (an outgoing-argument slot and a spill) those words differ from the original's, whose own
 * choice there rests on stack garbage. With the stack filled alike, only an unset act byte (+0x65) differs */
ORIG(0x06058528) s32 x007_ai_turn(s32 unit, s16 *act)
{
    s16 path[106], *p;      /* the original's whole local area (0xD4 bytes) */
    u8 *r = x002_record_stub(unit), *o = x007_unit_obj(unit);
    s32 face = -1, d, sub;
    x012_move_range((s16)unit, 0x060B9000, 0x060BA000, 0x060B6000);
    x006_export6(0);
    o[98] = 1;
    o[96] = 0;
    *(s32 *)(o + 52) = 0x80000;
    *(s32 *)(o + 56) = 0x40000;
#if EMS_WALK
    if (X007_ENEMY_SIDE(r)) {                       /* an enemy walks faster (the guests and the player's own units don't) */
        u32 s = EMS_LEVEL;
        if (s - 1 <= 2) {                           /* 1.5x, 2x, 3x (the acceleration half the speed, as the game's) */
            *(s32 *)(o + 52) = EMS_SPEED_OF(s);
            *(s32 *)(o + 56) = EMS_SPEED_OF(s) / 2;
        }
    }
#endif
    o[92] |= 0x80;
    s1st_frame_wait(1);
    x002_flag_set_stub(0x248);
    x012_ai_turn((s16)unit, 0x060BA000, 0x060B6000, act, path);
    x002_flag_clear_stub(0x248);
    s1st_frame_wait(1);
    x005_obj_set_anim(o, 2);
    x007_unit_walk_path(unit, path);
    x005_obj_set_anim(o, 1);
    x012_range_clear(0x060B9000);
    x006_export6(0);
#if X007_TIGHT
    x007_face_turn(o, x007_face_find(r));
#else
    if (x007_event_cell_ok(r, 0, 1, 0)) face = 0;
    if (x007_event_cell_ok(r, 0, -1, (s16)0x8000)) face = (s16)0x8000;
    if (x007_event_cell_ok(r, 1, 0, 0x4000)) face = 0x4000;
    if (x007_event_cell_ok(r, -1, 0, (s16)0xC000)) face = (s16)0xC000;
    if (face != -1) {
        p = (s16 *)(o + 8);
        while ((d = (s16)(face - *p)) != 0) {
            if (d > 0x1000) d = 0x1000;
            if (d < -0x1000) d = -0x1000;
            *p += d;
            s1st_frame_wait(1);
        }
    }
#endif
    sub = x007_action_subject(unit, act);
    if (x007_command_kind(act)) {
        s1st_frame_wait(5);
        x007_target_pick(sub, act, 1, 0);
    }
    return act[0];
}

/* an item kind's info window (0x0605D774) for a unit: made when there is none (X003 export 3 (0xFC, 66, 114, 89, 0)
 * and the icons; still none: 0), else cleared (X003 export 8 (0, 0, 0x82, 89)); one of the player's characters (0-59,
 * side +0x97 0) gets its class name (message 0x19F + class) and level ("L", 2 digits). When the unit may equip it (X002
 * export 42): attack, defence, agility, +0x89 and +0x88 (messages 0x9D-0x9F, 0xA2, 0xA0; 3 digits at x 50) and each
 * one's change with it worn (export 9; the item put in its place for a recompute, then put back). Otherwise a reason
 * at (10, 44): not equipment (-1), how many are carried (0x95D, argument kind 5) or none (0x95E); else 0x96F when it
 * could be worn once promoted (class + 32 for the asking), or 0x967. Returns X002 export 42's answer (the promoted
 * one's when that was asked) */
ORIG(0x0605B2AC) s32 x007_item_info(s32 unit, s32 kind)
{
    u32 *w = (u32 *)0x0605D774;
    s32 k, e, n, side = 1, a0, d0, g0, s89, s88, old;
    u8 *r;
    k = x002_equip_slot(kind);
    r = x002_record_stub(unit);
    if (!*w) {
        *w = x003_window_new(0xFC, 66, 114, 89, 0);
        x007_icons_load();
        if (!*w) return 0;
    } else
        x003_export8(*w, 0, 0, 0x82, 89);
    if (unit <= 59 && !r[0x97]) side = 0;
    if (!side) {
        x003_text_at(CLS_REC(r) + 0x19F, *w, 2, -4);
        x003_export28(8);
        x003_string(0x0605B2A8, *w, 86, -4);
        x003_number(x002_record_stub(unit)[19], 2, *w, 90, -4);
    }
    e = x002_can_equip(unit, kind);
    x003_style_reset();
    if (!e) {
        x003_text_at(0x9D, *w, 8, 14);
        x003_text_at(0x9E, *w, 8, 29);
        x003_text_at(0x9F, *w, 8, 44);
        x003_text_at(0xA2, *w, 8, 59);
        x003_text_at(0xA0, *w, 8, 74);
        x003_export28(8);
        x003_number(r[0x85], 3, *w, 50, 14);
        x003_number(r[0x86], 3, *w, 50, 29);
        x003_number(r[0x87], 3, *w, 50, 44);
        x003_number(r[0x89], 3, *w, 50, 59);
        x003_number(r[0x88], 3, *w, 50, 74);
        a0 = r[0x85];
        d0 = r[0x86];
        g0 = r[0x87];
        s89 = r[0x89];
        s88 = r[0x88];
        old = *(s16 *)(r + 44 + k * 2);
        *(s16 *)(r + 44 + k * 2) = kind;
        x002_recompute(unit);
        r = x002_record_stub(unit);
        x007_value_change(*w, r[0x85], a0, 0, 1, 14);
        x007_value_change(*w, r[0x86], d0, 1, 1, 14);
        x007_value_change(*w, r[0x87], g0, 2, 1, 14);
        x007_value_change(*w, r[0x89], s89, 3, 1, 14);
        x007_value_change(*w, r[0x88], s88, 4, 1, 14);
        *(s16 *)(r + 44 + k * 2) = old;
        x002_recompute(unit);
    } else if (e == -1) {
        n = x007_item_count(unit, kind);
        if (n) {
            x003_msg_arg_set(n, 5);
            x003_text_at(0x95D, *w, 10, 44);
        } else
            x003_text_at(0x95E, *w, 10, 44);
    } else if (CLS_GT31(CLS_REC(r)))
        x003_text_at(0x967, *w, 10, 44);
    else {
        CLS_TRY(r);
        e = x002_can_equip(unit, kind);
        CLS_UNDO(r);
        x003_text_at(e ? 0x967 : 0x96F, *w, 10, 44);
    }
    x003_style_reset();
    return e;
}

/* the controlled unit steered (its object's callback): +52 0x80000, +56 0x30000, the sprite +67 set. The stick
 * (0x06023AC3 set; 0x06023AC1, 0x06023A90 centred on 128, past 16 either way) gives an angle and scales +52 by its
 * length / 128; else the pad's bits 12-15 pick one from 0x0605C614 (-1: none, the unit stands). The camera's angle
 * (0x06023AD0 seen from 0x06023AE0) is added; the cell at x / 0x20000 (sic) and z's cell off the range map (not 1)
 * marks the unit out of reach. Then the points 16 units ahead and 12 to either side (1ST's matrix helpers): any of
 * them off the range map blocks, and the turns 0x0605C608 (0x1000, -0x1000, 0x2000, -0x2000) are tried in turn (the
 * debug pad's 0x10 lets it through). Free: animation 2, a move to the point ahead (X005 export 4), the velocity
 * (+40, +48) kept along the new angle at its speed. Else: animation 1, no move target, the sprite +67 cleared, the
 * velocity cleared when out of reach, and when blocked a turn (0x1000 a frame at most) toward the wanted angle. X005
 * export 26 then. Returns 1 */
ORIG(0x06054650) s32 x007_unit_steer(u8 *o)
{
    s32 v[9], k = 0, ang0 = 0, oor = 0, blocked = 0, x, y, z, ax, ay, cx, cz, d, spd, m1, m2;
    u8 *si = *(u8 **)(o + 88);
    s16 ang, cur, *p;
    y = *(s32 *)(o + 16);
    x = *(s32 *)(o + 12);
    z = *(s32 *)(o + 20);
    *(s32 *)(o + 52) = 0x80000;
    *(s32 *)(o + 56) = 0x30000;
    if (si) si[67] = 1;
    if (*(u8 *)0x06023AC3) {
        ax = *(u8 *)0x06023AC1 - 128;
        ay = *(u8 *)0x06023A90 - 128;
        if ((ax < 0 ? -ax : ax) > 16 || (ay < 0 ? -ay : ay) > 16) {
            ang = s1st_0A6F0(ay, -ax);
            *(u32 *)(o + 52) = (u32)(*(s32 *)(o + 52) * s1st_0A6B8(ax * ax + ay * ay)) >> 7;
            goto steer;
        }
    }
    ang = *(const s32 *)(0x0605C614 + (((u32)PAD >> 10) & 60));
    if (ang == -1) {
        blocked = 4;
        goto stand;
    }
steer:
    ang = s1st_0A6F0(*(s32 *)0x06023AD8 - *(s32 *)0x06023AE8, *(s32 *)0x06023AD0 - *(s32 *)0x06023AE0) + ang;
    ang0 = ang;
    cz = CELL_OF(z);
    cx = (s16)((x < 0 ? x + 0x1FFFF : x) >> 16) >> 1;
    if (RANGE_MAP[cz * 64 + cx] != 1) oor = 1;
    for (;;) {
        blocked = 0;
        s1st_15676();
        s1st_055BC(x, y, z);
        s1st_09ADC(ang);
        s1st_09BCC(0, 0, -0x100000, v);
        s1st_09BCC(0xC0000, 0, -0x100000, v + 3);
        s1st_09BCC(-0xC0000, 0, -0x100000, v + 6);
        s1st_15650();
        if (DEBUG_MODE && DK_KEY(CFG_F_DK_WALK, PAD, 16)) break;
        cx = CELL_OF(v[0]);
        cz = CELL_OF(v[2]);
        if (RANGE_MAP[cz * 64 + cx] != 1) blocked = 1;
        cx = CELL_OF(v[3]);
        cz = CELL_OF(v[5]);
        if (RANGE_MAP[cz * 64 + cx] != 1) blocked |= 1;
        cx = CELL_OF(v[6]);
        cz = CELL_OF(v[8]);
        if (RANGE_MAP[cz * 64 + cx] != 1) blocked |= 1;
        if (!blocked) break;
        d = ((const s16 *)0x0605C608)[k++];
        ang = ang0 + d;
        if (!d) break;
    }
    if (!blocked) {
        x005_obj_set_anim(o, 2);
        x005_obj_move_to(o, v[0], v[1], v[2]);
        m1 = s1st_0A6AC(*(s32 *)(o + 40), *(s32 *)(o + 40));
        m2 = s1st_0A6AC(*(s32 *)(o + 48), *(s32 *)(o + 48));
        spd = s1st_0A6E4(m1 + m2);
        s1st_15676();
        s1st_09ADC(ang);
        s1st_09BCC(0, 0, -spd, v + 3);
        *(s32 *)(o + 40) = v[3];
        *(s32 *)(o + 48) = v[5];
        s1st_15650();
        x005_export26();
        return 1;
    }
stand:
    x005_obj_set_anim(o, 1);
    if (si) si[67] = 0;
    *(u32 *)(o + 60) = 0x80000000;
    *(u32 *)(o + 64) = 0x80000000;
    *(u32 *)(o + 68) = 0x80000000;
    if (oor) {
        *(s32 *)(o + 40) = 0;
        *(s32 *)(o + 44) = 0;
        *(s32 *)(o + 48) = 0;
    }
    if (blocked & 3) {
        p = (s16 *)(o + 8);
        cur = *p;
        d = (s16)((u16)ang0 - (cur - 0x8000));
        if (d > 0x1000) d = 0x1000;
        if (d < -0x1000) d = -0x1000;
        *p = d + cur;
    }
    x005_export26();
    return 1;
}

/* a unit searches the cell (x, y). No event there (event map kind 3; the event 0x06059CE8 by the cell's id facing the
 * unit's +0x80): message 0x979. An event whose +8 is a function (0x06xxxxxx) is called with the unit, or a message
 * (0x03xxxxxx) said, when its condition (+4, 0x06057248) holds (else 0x979). The rest need the condition (else 0x977):
 * one of kind 1 (+8 bits 16-19) a character can't open (an object of kind 19 shakes, 0x978); the others open (kind
 * 19: 0x060553F4) and hold gold (0x02xxxxxx: sound 0x108, 0x97A, GS +12 kept within 0-999999) or an item (0x971; a
 * free slot: sound 0x108, 0x973; a full bag: one picked to drop as 0x0605BF1C does, or the item left (kind 19 closed
 * again, 0x06055390; 0x976) with no flag set); the condition's flag (not -1) is then set */
ORIG(0x06059D64) void x007_search(s32 unit, s32 x, s32 y)
{
    u8 *r = x002_record_stub(unit), *e;
    s32 v = EVENT_MAP[y * 64 + x], c, w, it, n, i, k, bk, w2;
    if (v >> 4 != 3 || !(e = x007_event_find(3, v & 15, *(s16 *)(r + 0x80)))) {
        x003_say(0x979, 0xA0, 0x90, 1);
        return;
    }
    c = *(s16 *)(e + 4);
    w = *(u32 *)(e + 8) & 0xFFF00000;
    if (w == 0x06000000) {
        if (!x007_condition(c)) {
            x003_say(0x979, 0xA0, 0x90, 1);
            return;
        }
        ((void (*)(s32))*(u32 *)(e + 8))(unit);
        return;
    }
    if (w == 0x03000000) {
        if (!x007_condition(c)) {
            x003_say(0x979, 0xA0, 0x90, 1);
            return;
        }
        x003_say((u16)*(u32 *)(e + 8), 0xA0, 0x90, 1);
        return;
    }
    if (!x007_condition(c)) {
        x003_say(0x977, 0xA0, 0x90, 1);
        return;
    }
    if ((*(u32 *)(e + 8) & 0xF0000) == 0x10000 && unit <= 59) {
        if ((*(s16 *)e & 0xFFF) == 19) x007_object_shake(v & 15);
        x003_msg_arg_set(unit, 1);
        x003_say(0x978, 0xA0, 0x90, 1);
        return;
    }
    if ((*(s16 *)e & 0xFFF) == 19) x007_lid_open(v & 15);
    it = *(u32 *)(e + 8) & 0xFFFF;
    if ((*(u32 *)(e + 8) & 0xFFF00000) == 0x02000000) {
        s1st_sound(0x108);
        x003_msg_arg_set(unit, 1);
        x003_msg_arg_set(*(u32 *)(e + 8) & 0xFFFF, 5);
        x003_say(0x97A, 0xA0, 0x90, 1);
        *(s32 *)(GS + 12) += *(u32 *)(e + 8) & 0xFFFF;
        if (*(s32 *)(GS + 12) < 0) *(s32 *)(GS + 12) = 0;
        if (*(s32 *)(GS + 12) > 999999) *(s32 *)(GS + 12) = 999999;
    } else {
        x003_msg_arg_set(unit, 1);
        x003_msg_arg_set(it, 2);
        x003_say(0x971, 0xA0, 0x90, 1);
        for (n = 0, i = 0; i <= 3; i++)
            if (*(s16 *)(r + 48 + i * 2)) n++;
        if (n != 4) {
            s1st_sound(0x108);
            x003_msg_arg_set(unit, 1);
            x003_msg_arg_set(it, 2);
            x003_say(0x973, 0xA0, 0x90, 1);
            x002_give_item(unit, it);
        } else {
            x003_say(0x972, 0xA0, 0x80, 1);
            for (;;) {
                x003_msg_arg_set(it, 2);
                x003_msg_arg_set(unit, 1);
                x003_say(0x974, 0xA0, 0x80, 1);
                k = x011_item_pick(unit, 0, 0);
                if (k == -1) {
                    x003_close_all();
                    x003_msg_arg_set(it, 2);
                    w2 = x003_msg_width(0x97B);
                    x003_msg_arg_set(it, 2);
                    /* passed (0x97B, 0xA0, 0xA2, w2, 12, 0, -2) */
                    (void)w2;
                    if (x007_ask(0x97B) == 1) continue;
                    if ((*(s16 *)e & 0xFFF) == 19) x007_lid_shut(v & 15);
                    x003_msg_arg_set(it, 2);
                    x003_say(0x976, 0xA0, 0x98, 1);
                    return;
                }
                bk = *(s16 *)(x002_record_stub(unit) + 48 + k * 2);
                x003_close_all();
                if ((x002_item_row_stub(bk & ITEM_ID_MASK)[3] & 32) && !*(u16 *)x002_item_row_stub(bk & ITEM_ID_MASK)) {
                    x003_msg_arg_set(bk & ITEM_ID_MASK, 2);
                    x003_say(0x960, 0xA0, 0x80, 1);
                    continue;
                }
                x003_msg_arg_set(bk, 2);
                w2 = x003_msg_width(0x961);
                x003_msg_arg_set(bk, 2);
                if (x007_ask(0x961) == 1) continue;
                x002_deal_add(bk);
                x002_item_remove(unit, k);
                s1st_sound(0x108);
                x003_msg_arg_set(unit, 1);
                x003_msg_arg_set(bk, 2);
                x003_msg_arg_set(it, 2);
                x003_say(0x975, 0xA0, 0x90, 1);
                x002_give_item(unit, it);
                break;
            }
        }
    }
    if (c != -1) x002_flag_set_stub(c);
}

/* an action's target picked on the map for a unit (mode bit 0: the AI's, act +8, reached by stepping through the
 * candidates (as many tries as there are); else the player's with the pad). The candidates (0x06059614; none: for the
 * player message 0x950 and the map cleared, for the AI 3 frames; -1). A ground marker (export 14) sized by the
 * spell's area (kinds 1-3: its level row's +5, above 4 taken as 1; else 1) follows the candidate in view. Each step:
 * X011 export 20 (1) and the last effective-marker freed (after the first), the reach marked again, the units on the
 * front spun in place (mode 2) and the reach's units and the unit set back (mode 0), the marker moved over the
 * candidate, the unit turned to it (to the camera for itself; the script 0x0605D558), the candidate's targets marked
 * (0x06059704, mode 1), an attack's target marked when the weapon has a bonus on it (X013 export 5, marker 0x80), X011
 * export 19 (candidate, 1), with mode bit 1 its item info (0x0605B2AC, arg). The pad (0x060214AE): GS +0x104 picks
 * (sound 0x201; kinds above 90 also clean up: units back, the marker brought home and freed, the map cleared), GS
 * +0x106 cancels (-1; the same, the map object's +108 put back), 0x5000 and 0xA000 step back and on (sound 0x200).
 * Returns the target, or -1 */
ORIG(0x06058804) s32 x007_target_pick(s32 unit, s16 *act, s32 mode, s32 arg)
{
    s16 cand[74], tl[74], ul[74];
    u8 *o = x007_unit_obj(unit), *g, *row, *sp, *to;
    s32 tries = 0, mk = 0, shown = 0, n, size = 1, i, k, t = unit, res, pad;
    u32 saved = *(u32 *)(MAP_OBJ + 108);
    s32 de_f __attribute__((unused)) = 0;          /* OPT_DAMAGE_ESTIMATE: frames since the target's window opened */
#if CFG_HAS_CURSOR
    s32 pause;
#endif
    n = x007_command_range(unit, act, cand);
    if (!n) {
        if (mode & 1)
            s1st_frame_wait(3);
        else {
            x003_say(0x950, 0xA0, 120, 1);
            x012_range_clear(0x060B9000);
            x006_export6(0);
        }
        return -1;
    }
    k = act[0];
    if (k == 1) {
        sp = x002_spell_row_stub(act[1]);
        size = sp[((act[2] - 1) & 3) * 4 + 5];
    } else if (k == 2) {
        row = x002_item_row_stub(act[2]);
        sp = x002_spell_row_stub(SPELL_ITEM(row, act[2]));
        size = sp[((row[23] - 1) & 3) * 4 + 5];
    } else if (k == 3) {
        row = x002_item_row_stub(*(s16 *)(x002_record_stub(unit) + 44 + act[1] * 2));
        sp = x002_spell_row_stub(SPELL_ITEM(row, *(s16 *)(x002_record_stub(unit) + 44 + act[1] * 2)));
        size = sp[((row[23] - 1) & 3) * 4 + 5];
    }
    if (size > 4) size = 1;
    /* the original passes the size twice; 0x06055558 reads the first two arguments */
    g = x007_ground_obj_create(o, size);
#if CFG_HAS_CURSOR
    pause = x007_fac_pick(g, mode);                 /* (OPT_CONFIG_PAGE) the marker's speed and the pause by the game state */
#endif
    if (g) {
        *(s32 *)(g + 24) = *(s32 *)(o + 24);
#if !CFG_HAS_CURSOR
        *(s32 *)(g + 52) = 0x100000;
        *(s32 *)(g + 56) = 0x80000;
#if OPT_FAST_AUTO_CURSOR
        if (mode & 1) {                             /* the AI's target cursor (not the player's own) hops at twice the speed */
            *(s32 *)(g + 52) = 0x200000;
            *(s32 *)(g + 56) = 0x100000;
        }
#endif
#endif
        g[98] = 0;
        g[96] = 1;
        *(u8 **)(MAP_OBJ + 108) = g;
    }
    i = 0;
    for (;;) {
        if (shown) {
            x011_export20(1);
            if (mk) x007_unit_marker_free(t);
        }
        k = x007_command_range(unit, act, tl);
        x007_units_sprite_mode(ul, x007_units_list(ul), 2);
        tl[k] = unit;
        x007_units_sprite_mode(tl, k + 1, 0);
        t = (u16)cand[i];
        to = x007_unit_obj(t);
        if (g) x005_obj_move_to(g, *(s32 *)(to + 12), *(s32 *)(g + 16), *(s32 *)(to + 20));
        if (t == unit)
            *(s16 *)(o + 104) = *(s16 *)(X005_CAMERA + 2) + 0x8000;
        else
            *(s16 *)(o + 104) = s1st_0A6F0(*(s32 *)(to + 20) - *(s32 *)(o + 20),
                                           *(s32 *)(to + 12) - *(s32 *)(o + 12));
        x005_obj_set_script(o, 0x0605D558);
        if (g) x005_obj_wait_move(g);
        k = x007_command_targets(unit, t, act, tl);
        x007_units_sprite_mode(tl, k, 1);
        mk = 0;
        if (!act[0] && x013_equip_bonus(unit, t)) {
            x007_marker_create(t, 0x80);
            mk = 1;
        }
        if (OPT(DAMAGE_ESTIMATE) && !(mode & 1)) {
            DE_SET(de_amount(unit, t, act, k));     /* k: the targets x007_command_targets listed */
            de_f = 0;
        }
        x011_export19(t, 1);
        if (OPT(DAMAGE_ESTIMATE)) DE_CLEAR();
        shown = 1;
        if (mode & 2) x007_item_info(t, arg);
        for (;;) {
            s1st_frame_wait(1);
            s1st_11560();
            if (OPT(DAMAGE_ESTIMATE) && !(mode & 1)) de_pulse(&de_f);
            if (mode & 1) {
                if (tries++ >= n || act[4] == (u16)cand[i]) {
                    res = (u16)cand[i];
                    s1st_frame_wait(5);
                    s1st_sound(0x201);
                    return res;
                }
                if (++i >= n) i = 0;
#if OPT_FAST_AUTO_CURSOR
#if CFG_HAS_CURSOR
                s1st_frame_wait(pause);
#else
                s1st_frame_wait(5);
#endif
#else
                s1st_frame_wait(10);
#endif
                break;
            }
            pad = *(s16 *)0x060214AE;
            if (*(s16 *)(GS + 0x104) & pad) {
                res = (u16)cand[i];
                s1st_sound(0x201);
                if (act[0] <= 90) return res;
                x011_export20(1);
                x007_units_sprite_mode(tl, x007_units_list(tl), 0);
                if (g) {
                    x005_obj_move_to(g, *(s32 *)(o + 12), *(s32 *)(g + 16), *(s32 *)(o + 20));
                    for (k = 0; k <= 2; k++) {
                        *(s32 *)(g + 28) /= 2;
                        *(s32 *)(g + 32) /= 2;
                        *(s32 *)(g + 36) /= 2;
                        s1st_frame_wait(1);
                    }
                    x005_obj_wait_move(g);
                    x005_obj_free(g);
                }
                x012_range_clear(0x060B9000);
                x006_export6(0);
                return res;
            }
            if (*(s16 *)(GS + 0x106) & pad) {
                s1st_sound(0x201);
                x011_export20(1);
                if (mk) x007_unit_marker_free(t);
                x007_units_sprite_mode(tl, x007_units_list(tl), 0);
                if (g) {
                    x005_obj_move_to(g, *(s32 *)(o + 12), *(s32 *)(g + 16), *(s32 *)(o + 20));
                    for (k = 0; k <= 2; k++) {
                        *(s32 *)(g + 28) /= 2;
                        *(s32 *)(g + 32) /= 2;
                        *(s32 *)(g + 36) /= 2;
                        s1st_frame_wait(1);
                    }
                    x005_obj_wait_move(g);
                    *(u32 *)(MAP_OBJ + 108) = saved;
                    x005_obj_free(g);
                }
                x012_range_clear(0x060B9000);
                x006_export6(0);
                return -1;
            }
            if (pad & 0x5000) {
                if (--i < 0) i = n - 1;
                break;
            }
            if (pad & 0xA000) {
                if (++i >= n) i = 0;
                break;
            }
        }
        s1st_sound(0x200);
    }
}

#if OPT_TURN_ORDER_STRIP
/* OPT_TURN_ORDER_STRIP: the free-look cursor's turn order strip; its state (TS) on x007_map_look's stack, drawn and
 * stepped by helpers in X039 and X012 (decomp/s3/x039.c, decomp/s3/x012.c, turn_strip.h) */
#include "turn_strip.h"
#endif
#if OPT_MAGIC_RANGE_DISPLAY || OPT_COLOUR_BLIND_PALETTE
/* OPT_MAGIC_RANGE_DISPLAY: the C display's spell ring (X012's helper x012_spell_ring, magic_range.h); OPT_COLOUR_BLIND_PALETTE:
 * the palette for the C display's range only (CB_STATE) */
#include "magic_range.h"
#endif

#if OPT_COLOUR_BLIND_PALETTE
/* the palette's colours into magic_range.h CB_RGB (23 Nov 2026, playtest P5): the move glow at levels 0-15 over its peak 12, the
 * attack glow at 0-16 over 15, held to 15; each channel 16 + the peak offset x the level / the peak, held to 0-31; PM, PR the
 * move and attack glows' peak offsets (CB_PEAKS) */
#define X007_CB_FILL(PM, PR)                                                                                           \
    do {                                                                                                               \
        s32 l_, w_, f_, ch_, v_, c_;                                                                                   \
        u32 pk_;                                                                                                       \
        u16 *t_ = (u16 *)CB_RGB;                                                                                       \
        for (l_ = 0; l_ < CB_COLOURS; l_++) {                                                                          \
            w_ = l_, f_ = 5461, pk_ = (PM);                                                                            \
            if (l_ >= 16)                                                                                              \
                w_ = l_ > 31 ? 15 : l_ - 16, f_ = 4369, pk_ = (PR);                                                    \
            for (c_ = 0, ch_ = 3; ch_; ch_--, pk_ >>= 8) {                                                             \
                v_ = 16 + (((s8)pk_ * w_ * f_ + 32768) >> 16);                                                         \
                c_ = c_ << 5 | (v_ < 0 ? 0 : v_ > 31 ? 31 : v_);                                                       \
            }                                                                                                          \
            *t_++ = c_;                                                                                                \
        }                                                                                                              \
    } while (0)
#endif

/* (OPT_CONFIG_PAGE) x007_target_pick's marker speed and pause: X039's x039_fac_pick (decomp/s3/x039.c; until 27 Nov 2026
 * x007_fac_pick in x007_player_turn's dead tail, 0x06058400) */

#if CFG_HAS_PALETTE
/* (OPT_CONFIG_PAGE, 24 Nov 2026) x007_map_look's palette colours for a picked unit's range, the palette the game state's
 * (config_page.h CFG_PALETTE, the item's setting the default), then the mark x006_request_refresh takes. In
 * x007_player_turn's dead tail: map_look has no room for the choice */
HELPER(0x06058440)
ORIG(0x06058440) void x007_cb_make(void)
{
    u32 n = CFG_GET(CFG_PALETTE, CFG_DEF_PALETTE, CFG_LAST_PALETTE);
    if (n == 3) return;                             /* Off (round 32): no mark, so the refresh shows the original colours */
    X007_CB_FILL(n == 0 ? CB_PK_MOVE(1) : CB_PK_MOVE(2), n == 0 ? CB_PK_REACH(1) : n == 1 ? CB_PK_REACH(2) : CB_PK_REACH(3));
    MEM32(CB_STATE) = CB_FRESH;
}
#endif

/* the map's free-look cursor from unit u: a ground marker (export 14; +93 17, the map object following it) and the
 * bosses (X012 export 57) marked (0x83). Each frame: GS +0x10E held moves it to the next unit listed on the front
 * (export 15; the marker glides over, its +80 the unit's) and shows that unit's reach; GS +0x110 held opens file
 * 0x1D4's export 0 (in debug mode X003 export 40 and X012 reloaded instead); GS +0x108 or +0x104 pressed picks the
 * unit on the marker's cell (on the front, with HP; else the map menu, 0x060594CC, whose 999 returns at once): with
 * +0x104, or a unit with +0x45 bit 3, its reach (X012 exports 6 and 7) until a button, else its page (file 0x1D3's
 * export 3); +0x104 on the unit itself leaves, as GS +0x106 does: the files 0x1D0 and 0x1D1 queued again when an
 * overlay was loaded, the marker brought home and freed, the bosses' markers freed, the queue waited for. Returns 0,
 * or the map menu's answer */
ORIG(0x06058EB8) s32 x007_map_look(s32 u)
{
#if OPT_TURN_ORDER_STRIP
    TS ts;                                          /* the strip (its window opens at top:) */
    s32 dir;
#else
    s16 list[100];
    s32 n, i;
#endif
    u8 *o = x007_unit_obj(u), *so = o, *g, *m, *r;
    s32 res = 0, ovl = 0, mode = 0, id, cx, cz, pad;
    g = x007_ground_obj_create(o, 1);
    *(s32 *)(g + 24) = *(s32 *)(o + 24);
    g[93] = 17;
    *(s32 *)(g + 52) = 0x60000;
    *(s32 *)(g + 56) = 0x30000;
    m = MAP_OBJ;
    *(s32 *)(m + 52) = 0x100000;
    *(s32 *)(m + 56) = 0x80000;
    *(u8 **)(m + 108) = g;
    s1st_load_flush();
    for (id = 0x80; id <= 0xBB; id++)
        if ((s16)x012_is_boss((s16)id)) x007_marker_create(id, 0x83);
#if OPT_TURN_ORDER_STRIP
    ts.win = 0;
    ts.sel = -1;
    ts.ref = -1;
    ts.xmask = 0;
    ts.g = g;
    ts.at = MEM32(0x060214CC);                      /* the strip's animation is part of the strip (10 Dec 2026, notes row 24) */
    ts.pa = 0;
    ts.pb = 0;
#endif
top:
#if OPT_TURN_ORDER_STRIP
    x039_ts_show(&ts);                              /* the strip shown (opened after a menu closed it) */
#endif
    x005_obj_set_script(g, 0x0605D758);
wait:
    s1st_frame_wait(1);
    s1st_11560();
#if OPT_TURN_ORDER_STRIP
    if (ts.win)
        x039_ts_marks(&ts, ts.first);               /* the box pulsed and the arrows flashed */
#endif
    if (*(s16 *)0x060214AC & *(s16 *)(GS + 0x10E)) {
#if OPT_TURN_ORDER_STRIP
        dir = 1;                                    /* Z: the next unit in the turn order (X back, from a selection) */
step:
        x005_export22(g);
        u = x039_ts_step(&ts, dir);                 /* the next place in the turn order; the marker glided there */
        if (u < 0) goto top;
        so = x007_unit_obj(u);
        id = u;
        mode = 2;
        goto chosen;
#else
        x005_export22(g);
        n = x007_units_list(list);
        for (i = 0; i < n && list[i] != u; i++);
        if (i == n) goto top;
        u = i == n - 1 ? list[0] : list[i + 1];
        m = MAP_OBJ;
        *(s32 *)(m + 52) = 0x1E0000;
        *(s32 *)(m + 56) = 0xC0000;
        *(s32 *)(g + 52) = 0x200000;
        *(s32 *)(g + 56) = 0x80000;
        so = x007_unit_obj(u);
        g[96] = 1;
        g[93] = 0;
        x005_obj_move_to(g, *(s32 *)(so + 12), *(s32 *)(g + 16), *(s32 *)(so + 20));
        x005_obj_wait_move(g);
        g[93] = 17;
        *(s32 *)(g + 80) = *(s32 *)(so + 80);
        id = u;
        m = MAP_OBJ;
        *(s32 *)(m + 52) = 0x100000;
        *(s32 *)(m + 56) = 0x80000;
        *(s32 *)(g + 52) = 0x80000;
        *(s32 *)(g + 56) = 0x40000;
        g[96] = 0;
        mode = 2;
        goto chosen;
#endif
    }
    if (*(s16 *)0x060214B0 & *(s16 *)(GS + 0x110)) {
        x005_export22(g);
#if OPT_TURN_ORDER_STRIP
        x039_ts_select(&ts, 3, 0);                  /* the strip closed for the menu */
#endif
        s1st_load_file(0x1D4, 0x06088000);
        if (DEBUG_MODE && DK_ON(CFG_F_DK_MENU)) {
            x003_export40();
            s1st_load_file(0x1CE, 0x06070000);
        } else
            CALLF(OVL88(0), s32, (void))();
        ovl = 2;
        goto top;
    }
    pad = *(s16 *)0x060214AE;
    if (pad & *(s16 *)(GS + 0x108))
        mode = 0;
    else if (pad & *(s16 *)(GS + 0x104))
        mode = 1;
    else if (pad & *(s16 *)(GS + 0x106))
        goto leave;
    else
        goto wait;
    x005_export22(g);
    cx = CELL_OF(*(s32 *)(g + 12));
    cz = CELL_OF(*(s32 *)(g + 20));
#if X007_TIGHT
    for (ALL_UNITS(id)) {                           /* the characters 0-59, then the monsters 0x80-0xBB (one loop: smaller) */
        r = x002_record_stub(id);
        if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) > 0 && r[0x7C] == cx && r[0x7E] == cz) goto chosen;
    }
#else
    for (id = 0; id <= 59; id++) {
        r = x002_record_stub(id);
        if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) > 0 && r[0x7C] == cx && r[0x7E] == cz) goto chosen;
    }
    for (id = 0x80; id <= 0xBB; id++) {
        r = x002_record_stub(id);
        if (r[0x98] == GS[0x101] && *(s16 *)(r + 0x82) > 0 && r[0x7C] == cx && r[0x7E] == cz) goto chosen;
    }
#endif
    x012_range_clear(0x060B9000);
    x006_export6(0);
    s1st_frame_wait(1);
#if OPT_TURN_ORDER_STRIP
    x039_ts_select(&ts, 3, 0);                      /* the strip closed for the map menu */
#endif
    res = x007_map_menu();
    ovl = 2;
    if (res == 999) return 999;
    goto top;
chosen:
    s1st_debug_value(id, 0, 23);
    if (mode || (x002_record_stub(id)[0x45] & 8)) {
#if OPT_TURN_ORDER_STRIP
        x039_ts_select(&ts, mode == 2 ? 2 : 1, id); /* the unit selected on the strip (a stepped place, or its next turn) */
#endif
        x011_export19(id, 0);
        s1st_frame_wait(1);
        x012_move_range((s16)id, 0x060B9000, 0x060BA000, 0x060B6000);
        x012_attack_overlay((s16)id, 0x060B9000, 0x060B6000);
#if OPT_MAGIC_RANGE_DISPLAY
        x012_spell_ring((s16)id, 0x060B9000, 0x060B6000);   /* the damage spells' reach beyond them (shown by the refresh) */
#endif
#if CFG_HAS_PALETTE
        x007_cb_make();                             /* (OPT_CONFIG_PAGE: the game state's palette; the helper below) */
#elif OPT_COLOUR_BLIND_PALETTE
        {
            /* OPT_COLOUR_BLIND_PALETTE (23 Nov 2026, playtest P5): the refresh below shows a picked unit's range: the palette's
             * colours (X007_CB_FILL), then the mark x006_request_refresh takes */
            u32 pm = CB_PK_MOVE(OPT_COLOUR_BLIND_PALETTE), pr = CB_PK_REACH(OPT_COLOUR_BLIND_PALETTE);
            X007_CB_FILL(pm, pr);
            MEM32(CB_STATE) = CB_FRESH;
        }
#endif
        x006_export6(0);
        s1st_frame_wait(1);
#if OPT_TURN_ORDER_STRIP
        /* Z and, with a unit selected, X (its mask kept while GS +0x10A is 0) step on at once */
        while (!(*(s16 *)0x060214B0 & (*(s16 *)(GS + 0x104) | *(s16 *)(GS + 0x106) | *(s16 *)(GS + 0x10E)
                                       | (s16)0xF000 | ts.xmask))) {
            s1st_frame_wait(1);
            if (ts.win)
                x039_ts_marks(&ts, ts.first);
        }
        pad = *(s16 *)0x060214B0;
        dir = pad & *(s16 *)(GS + 0x10E) ? 1 : pad & ts.xmask ? -1 : 0;
        x011_export20(0);
        if (dir) goto step;
        x039_ts_select(&ts, 0, 0);                  /* the strip back on the turn unit */
#else
        while (!(*(s16 *)0x060214B0 & (*(s16 *)(GS + 0x104) | *(s16 *)(GS + 0x106) | *(s16 *)(GS + 0x10E)
                                       | (s16)0xF000)))
            s1st_frame_wait(1);
        x011_export20(0);
#endif
    } else {
#if OPT_TURN_ORDER_STRIP
        x039_ts_select(&ts, 3, 0);                  /* the strip closed for the status page */
#endif
        if (ovl != 1) {
            s1st_load_file(0x1D3, 0x06088000);
            ovl = 1;
        }
        CALLF(OVL88(3), s32, (s32))(id);
    }
    s1st_frame_wait(2);
    if (mode > 1 || id != u) goto top;
leave:
#if OPT_TURN_ORDER_STRIP
    x039_ts_select(&ts, 3, 0);                      /* the strip closed with the cursor */
#endif
    if (ovl) {
        s1st_queue_load(0x1D0, 0x06088000);
        s1st_queue_load(0x1D1, 0x0609D800);
    }
    m = MAP_OBJ;
    *(s32 *)(m + 52) = 0x180000;
    *(s32 *)(m + 56) = 0xC0000;
    x005_export22(g);
    g[93] = 0;
    *(s32 *)(g + 52) = 0x200000;
    *(s32 *)(g + 56) = 0x80000;
    g[98] = 0;
    g[96] = 1;
    x005_obj_move_to(g, *(s32 *)(so + 12), *(s32 *)(g + 16), *(s32 *)(so + 20));
    x005_obj_wait_move(g);
    *(u8 **)(MAP_OBJ + 108) = o;
    x005_obj_free(g);
    for (id = 0x80; id <= 0xBB; id++)
        if ((s16)x012_is_boss((s16)id)) x007_unit_marker_free(id);
    s1st_load_wait();
    return res;
}

/* the player's turn for a unit (act its action). The reach marked (X012 export 6) and shown, the unit steered
 * (script 0x0605D740: 0x06054650) with the step sound; each frame its cell and height kept in its record (debug
 * prints 23-27), GS +0x10E toggles flag 0x10A, GS +0x106 takes the move back (a path home, X012 export 31, walked;
 * -1), GS +0x104 stops it: not on another unit with HP on the front, not on terrain 10, not where the battle file's
 * slot 15 says no (that also marks the reach again from the start, flushes the load queue and reads the model ahead,
 * 0x06059A48); else sound 0x202 and on. Stopped: the object set on the cell's centre, the reach cleared, the unit
 * turned to an event cell next to it, the support partners marked. The command menu (X011 export 18; the cursor
 * starting on the special icon (3) under GS +0x11D when no target is in reach; a special icon: search 98 (an event
 * cell faced; monsters with flag 0x12E; spell 66 instead, 93, under flag 0x144), talk 96 (0x0605C3C4), an event of
 * kind 6 under it 95; else 99):
 * cancel goes back to moving from the start cell; attack (a weapon needed unless class 6 or 38, else 0x955); magic
 * (none: 0x951; X011 export 8 with the reach shown as the cursor moves; the MP cost, 0x952); items (X011 export
 * 11): use (X011 export 9; no effect 0x956, wearable gear of types above 9 0x958, broken 0x957), give (to a force
 * member next to it, 0x0605BA10), equip (the screen 0x0605BD00; an equipped item used by the screen's odd answer
 * the same way, with 0x953 for none), drop (0x0605BBC0). Egress (spell 21) and the Angel Wing (item 92) are refused
 * under flag 0x27E on front 4 (sound 0x202) and become kind 97 (the wing used up). A battle kind's target is then
 * picked (0x06058804 on export 25's unit) and its targets listed into act (+6 the count); others have none (+8 -1).
 * Returns the action's kind */
ORIG(0x06057418) s32 x007_player_turn(s32 unit, s16 *act)
{
    s16 path[100], *p;
    u8 *r = x002_record_stub(unit), *o = x007_unit_obj(unit), *q;
    s32 sx = r[0x7C], sy = r[0x7E], eq = 0, toggle, face, cx, cz, lvl, n, id, k, i, it, sl, tgt, sub, icon, dis, d;
    s32 hx, hy;
    MENU_UNIT = unit;
    MENU_KIND = 0;
restart:
    x012_move_range((s16)unit, 0x060B9000, 0x060BA000, 0x060B6000);
    x006_export6(0);
    o[98] = 1;
    o[96] = 0;
    *(s32 *)(o + 52) = 0x80000;
    *(s32 *)(o + 56) = 0x40000;
    x005_obj_set_script(o, 0x0605D740);
    o[92] |= 0x80;
    x007_zero();
    x007_step_task_start(unit);
    toggle = 1;
move:
    s1st_frame_wait(1);
    s1st_11560();
    r[0x7C] = CELL_OF(*(s32 *)(o + 12));
    k = -*(s32 *)(o + 16);
    r[0x7D] = (u32)(k < 0 ? k + 0x1FFFF : k) >> 17;
    r[0x7E] = CELL_OF(*(s32 *)(o + 20));
    s1st_debug_value2(r[0x7C], 0, 23);
    s1st_debug_value2(r[0x7D], 0, 24);
    s1st_debug_value2(r[0x7E], 0, 25);
    s1st_debug_value(*(u16 *)(o + 8), 0, 26);
    s1st_debug_value((*(s16 *)(0x060B6000 + r[0x7E] * 128 + r[0x7C] * 2) << 16) + EVENT_MAP[r[0x7E] * 64 + r[0x7C]],
                     0, 27);
    if (*(s16 *)0x060214AE & *(s16 *)(GS + 0x10E)) {
        toggle ^= 1;
        if (toggle)
            x002_flag_clear_stub(0x10A);
        else
            x002_flag_set_stub(0x10A);
    }
    if (*(s16 *)0x060214AE & *(s16 *)(GS + 0x106)) goto back;
    if (!(*(s16 *)0x060214AE & *(s16 *)(GS + 0x104))) goto move;
    x002_flag_clear_stub(0x10A);
    n = 0;
    r[0x7C] = CELL_OF(*(s32 *)(o + 12));
    r[0x7E] = CELL_OF(*(s32 *)(o + 20));
#if X007_TIGHT
    for (ALL_UNITS(id)) {
        q = x002_record_stub(id);
        if (q != r && q[0x98] == GS[0x101] && *(s16 *)(q + 0x82) > 0
                && (*(u32 *)(q + 0x7C) & 0xFF00FF00) == (*(u32 *)(r + 0x7C) & 0xFF00FF00))
            n++;
    }
#else
    for (id = 0; id <= 59; id++) {
        q = x002_record_stub(id);
        if (q != r && q[0x98] == GS[0x101] && *(s16 *)(q + 0x82) > 0
                && (*(u32 *)(q + 0x7C) & 0xFF00FF00) == (*(u32 *)(r + 0x7C) & 0xFF00FF00))
            n++;
    }
    for (id = 0x80; id <= 0xBB; id++) {
        q = x002_record_stub(id);
        if (q != r && q[0x98] == GS[0x101] && *(s16 *)(q + 0x82) > 0
                && (*(u32 *)(q + 0x7C) & 0xFF00FF00) == (*(u32 *)(r + 0x7C) & 0xFF00FF00))
            n++;
    }
#endif
    if ((*(s16 *)(0x060B6000 + r[0x7E] * 128 + r[0x7C] * 2) & 15) == 10) n |= 64;
    o[99] = 1;
    if (CALLF(SCENE_HOOK(15), s32, (s32))(unit)) {
        r[0x7C] = sx;
        r[0x7E] = sy;
        x012_move_range((s16)unit, 0x060B9000, 0x060BA000, 0x060B6000);
        n |= 0x80;
        r[0x7C] = CELL_OF(*(s32 *)(o + 12));
        r[0x7E] = CELL_OF(*(s32 *)(o + 20));
        s1st_load_flush();
        x007_ovl_73_0(unit);
    }
    o[99] = 0;
    if (n) {
        s1st_sound(0x202);
        goto move;
    }
    x007_task_6758_remove();
    x005_export22(o);
    *(s32 *)(o + 52) = 0x100000;
    *(s32 *)(o + 56) = 0x80000;
    o[98] = 0;
    o[96] = 1;
    x005_obj_move_to(o, (*(s32 *)(o + 12) & 0xFFE00000) + 0x100000, *(s32 *)(o + 16),
                     (*(s32 *)(o + 20) & 0xFFE00000) + 0x100000);
    x005_obj_wait_move(o);
    r[0x7C] = CELL_OF(*(s32 *)(o + 12));
    r[0x7E] = CELL_OF(*(s32 *)(o + 20));
    r[0x7D] = *(u8 *)(0x060B6000 + r[0x7E] * 128 + r[0x7C] * 2);
    x007_entry_reach(-1);
#if X007_TIGHT
    face = x007_face_find(r);
    x007_partners_update(unit, 1);
turn:
    x007_face_turn(o, face);
#else
    face = -1;
    if (x007_event_cell_ok(r, 0, 1, 0)) face = 0;
    if (x007_event_cell_ok(r, 0, -1, (s16)0x8000)) face = (s16)0x8000;
    if (x007_event_cell_ok(r, 1, 0, 0x4000)) face = 0x4000;
    if (x007_event_cell_ok(r, -1, 0, (s16)0xC000)) face = (s16)0xC000;
    x007_partners_update(unit, 1);
turn:
    if (face != -1) {
        p = (s16 *)(o + 8);
        while ((d = (s16)(face - *p)) != 0) {
            if (d > 0x1000) d = 0x1000;
            if (d < -0x1000) d = -0x1000;
            *p += d;
            s1st_frame_wait(1);
        }
    }
#endif
    icon = 99;
    x007_cell_ahead(unit, &cx, &cz);
    k = 0;
    if (face != -1 && (unit <= 59 || x002_flag_stub(0x12E))) {
        icon = 98;
        k = 1;
        if (x002_flag_stub(0x144)) {
            icon = 93;
            k = 4;
        }
    }
    if (x007_neighbours_handled(unit, 0)) {
        icon = 96;
        k = 2;
    }
    if (EVENT_MAP[r[0x7E] * 64 + r[0x7C]] >> 4 == 6) {
        icon = 95;
        k = 3;
    }
    act[0] = 0;
    dis = 0;                                     /* the icon the menu starts on */
    if (GS[0x11D] && !(s16)x012_weapon_range((s16)unit, 0, 0, 0x060B6000)) dis = 3;
    k = x011_battle_menu(unit, dis, (s8)k, 0);
    act[0] = k;
    if (k == -1) {
        r[0x7C] = sx;
        r[0x7E] = sy;
        r[0x7D] = *(u8 *)(0x060B6000 + sy * 128 + sx * 2);
        x007_partners_update(unit, 0);
        goto restart;
    }
    if (k == 0) {
        if (unit <= 59 && CLS_REC(r) != 6 && CLS_REC(r) != 38 && !*(s16 *)(r + 44)) {
            x003_say(0x955, 0xA0, 120, 1);
            goto turn;
        }
        act[0] = 0;
        goto chosen;
    }
    if (k == 1) {
        for (n = 0, i = 0; i < SS_SHOWN; i++)          /* (the slots the spell menu shows: X011's four until phase 2) */
            if (SS_ID(unit, r, i)) n++;
        if (!n) {
            x003_say(0x951, 0xA0, 120, 1);
            goto turn;
        }
        act[0] = 1;
        MENU_KIND = 1;
        k = x011_spell_pick(unit, &lvl, 0x060570E4);
        if (k == -1) {
            x007_entry_reach(-1);
            goto turn;
        }
#if OPT_SPELL_SLOTS
        if (r[0x84] < x002_spell_row_stub(SS_ID(unit, r, k))[(lvl - 1) * 4 + 6]) {     /* (the menu's entry k is slot k) */
            x003_say(0x952, 0xA0, 120, 1);
            goto turn;
        }
        act[1] = SS_ID(unit, r, k);
#else
        q = r + 0x24 + k * 2;
        if (r[0x84] < x002_spell_row_stub(SPELL_UGET(q))[(lvl - 1) * 4 + 6]) {
            x003_say(0x952, 0xA0, 120, 1);
            goto turn;
        }
        act[1] = SPELL_UGET(q);
#endif
        act[2] = lvl;
        goto chosen;
    }
    if (k == 2) {
items:
        x007_entry_reach(-1);
        k = x011_item_menu(0);
        if (k == -1) goto turn;
        if (k == 0) {
            act[0] = 2;
            MENU_KIND = 2;
            sl = x011_item_pick(unit, 0x060570E4, 0);
            if (sl == -1) goto items;
            it = *(s16 *)(x002_record_stub(unit) + 48 + sl * 2);
            if (!SPELL_ITEM(x002_item_row_stub(it), it)) {
                x003_say(0x956, 0xA0, 120, 1);
                goto items;
            }
            if (x002_can_equip(unit, it) && x002_item_row_stub(it)[2] > 9) {
                x003_say(0x958, 0xA0, 120, 1);
                goto items;
            }
            if (it & 0x4000) {
                x003_say(0x957, 0xA0, 120, 1);
                goto items;
            }
            act[1] = sl;
            act[2] = it;
            goto chosen;
        }
        if (k == 1) {
            if (!x002_flag_stub(0x12E) && unit > 59) {
                s1st_sound(0x202);
                goto items;
            }
            act[0] = 91;
            n = (s16)x012_list_adjacent((s16)unit, act + 4, 0x060B9000, 0x060B6000);
            if (!n) {
                x003_say(0x950, 0xA0, 120, 1);
                x012_range_clear(0x060B9000);
                x006_export6(0);
                goto items;
            }
            sl = x011_item_pick(unit, 0, 0);
            if (sl == -1) goto items;
            q = r + 48 + sl * 2;
            if (*(s16 *)q == 0x100) {
                x003_msg_arg_set(0x100, 2);
                x003_say(0x95F, 0xA0, 0x90, 1);
                goto items;
            }
            x011_export20(0);
            tgt = x007_target_pick(unit, act, 2, *(s16 *)q);
            x007_window_close();
            x011_export19(unit, 0);
            if (tgt == -1) goto items;
            if (x007_item_give(unit, sl, tgt) == -1) goto items;
            act[0] = 99;
            goto chosen;
        }
        if (k == 2) {
            if (!x002_flag_stub(0x12E) && unit > 59) {
                s1st_sound(0x202);
                goto items;
            }
            act[0] = 99;
            s1st_queue_load(0x1E0, 0x06088000);
            x012_range_clear(0x060B9000);
            s1st_load_wait();
            eq = 0;
            k = x007_equip_screen(unit, &eq);
            s1st_load_file(0x1D0, 0x06088000);
            if (k == -1) goto items;
            if (eq) {
                act[0] = 3;
                act[1] = k;
            }
            if (act[0] != 3) {
                s1st_load_flush();
                x007_ovl_73_0(unit);
                goto turn;
            }
            it = *(s16 *)(x002_record_stub(unit) + 44 + k * 2);
            if (!it) {
                x003_say(0x953, 0xA0, 120, 1);
                goto items;
            }
            if (!SPELL_ITEM(x002_item_row_stub(it), it) || (x002_can_equip(unit, it) && x002_item_row_stub(it)[2] > 9)) {
                x003_say(0x956, 0xA0, 120, 1);
                goto items;
            }
            if (it & 0x4000) {
                x003_say(0x957, 0xA0, 120, 1);
                goto items;
            }
            act[2] = it;
            goto chosen;
        }
        if (k == 3) {
            if (x007_item_discard(unit, 0) == -1) goto items;
            goto turn;
        }
        goto chosen;
    }
    act[0] = icon;
    if (icon == 98) {
        act[1] = cx;
        act[2] = cz;
    }
    if (icon == 93) {
        act[0] = 1;
        act[1] = 66;
        act[2] = 1;
    }
chosen:
    if ((act[0] == 1 && act[1] == 21) || (act[0] == 2 && *(s16 *)(r + 48 + act[1] * 2) == 92))
        if (x002_flag_stub(0x27E) && GS[0x101] == 4) {
            s1st_sound(0x202);
            goto turn;
        }
    sub = x007_action_subject(unit, act);
    if (!x007_command_kind(act)) {
        act[3] = 0;
        act[4] = -1;
    } else {
        tgt = x007_target_pick(sub, act, 0, 0);
        if (tgt == -1) goto turn;
        act[3] = x007_command_targets(sub, tgt, act, act + 4);
    }
    if (act[0] == 1 && act[1] == 21) act[0] = 97;
    if (act[0] == 2 && *(s16 *)(r + 48 + act[1] * 2) == 92) {
        act[0] = 97;
        x002_item_remove(unit, act[1]);
    }
    k = act[0];
    goto out;
back:
    hx = r[0x7C];
    hy = r[0x7E];
    r[0x7C] = sx;
    r[0x7E] = sy;
    r[0x7D] = *(u8 *)(0x060B6000 + sy * 128 + sx * 2);
    x005_export22(o);
    *(s32 *)(o + 52) = 0x100000;
    *(s32 *)(o + 56) = 0xC0000;
    o[96] = 1;
    x012_path_xy((s16)hx, (s16)hy, path, 0x060BA000, 0x060B6000);
    x005_obj_set_anim(o, 2);
    x007_unit_walk_path(unit, path);
    r[0x7C] = sx;
    r[0x7E] = sy;
    r[0x7D] = *(u8 *)(0x060B6000 + sy * 128 + sx * 2);
    *(s32 *)(o + 12) = sx * 0x200000 + 0x100000;
    *(s32 *)(o + 20) = sy * 0x200000 + 0x100000;
    *(s16 *)(o + 104) = *(s16 *)(r + 0x80);
    x005_obj_set_script(o, 0x0605D558);
    *(s32 *)(o + 52) = 0x80000;
    *(s32 *)(o + 56) = 0x40000;
    x005_obj_set_anim(o, 1);
    x012_range_clear(0x060B9000);
    x006_export6(0);
    x007_task_6758_remove();
    s1st_frame_wait(1);
    k = -1;
out:
    x002_flag_clear_stub(0x10A);
    o[98] = 1;
    o[96] = 0;
    return k;
}

/* export 0: the battle. Unless flag 0x109 (a battle resumed) the battle file's slot 18; the sheets loaded, the stage
 * (the overlay's exports 62, 63 by GS +26), X002 export 1 (1), GS +0x116 and +0x114 0, the overlay's export 64, X002
 * export 1 (2); a fresh battle also clears the joining list, runs slot 4 (0), clears the frame callbacks, the round count (GS
 * +0x11F), the turn index and order, takes the group's front (GS +0x102), loads file 0x1D5 (0x060A0000), X012 export
 * 8, clears flags 0x114 and 0x22A. The map comes up around the unit whose turn it is (the leader at the start), slot
 * 5 (0) of a fresh battle may end it. Each turn: a used-up order makes a new round (the front changed over, the
 * round counted up to 100 on the group's own front, the turn order, flag 0x114); while the leader stands and not every
 * boss is down (export 23; a battle without bosses too), X012 export 24 brings units in (out of sight, then walking in
 * or appearing by slot 17's answer); the battle is
 * lost (2) when the leader or character 31 has fallen, won (1) when no counting monster stands (sides 1, 2, 4, 5,
 * not inert, on a front 1-127); X002's found-items list emptied. The unit (60 ends the round) must stand on the front,
 * have no turns to sit out (+0xA5) and not be inert; slot 6 (unit) can end the battle (on a fresh start or under
 * flag 0x147); its sheet and model read, the map object and a glide of a ground marker from the last turn's unit to
 * it (speed by the distance), +0x9E (asleep) skips its turn. Its turn: the player's for sides 0 and 7 that aren't
 * AI-led, confused, charmed or berserk (+0x96, +0x9F, +0xA4, +0xA8; any unit under flag 0x12E), taken back into the
 * free-look cursor (999 there: 0x309), else the AI's. A battle action: the shown unit (export 25) and its target's
 * stages, a fade, the heap over 0x06070000-0x06087FFF, X013's combat, the overlay's export 33 (the unit, its
 * target (-1 itself), the attacker's stage, the stage picked), sounds 0xF2,
 * 0xFB-0xFD, slot 7 (unit), the heap back (X011-X013 read again when lost), the map back. Others: talk (96, the
 * scene's handler) or search (98). After it: the debug kills, X013 export 4 for a unit still standing unless every
 * boss is down or the action was Egress, the
 * rest falling, found items, slot 8 (unit), a key character fallen (0, 20, 31, 7; 40's and flag 0xFC0's cases) loses
 * the battle with a voice line under GS +0xFA, the fallen warp out, Egress (97) leaves (62) with the group spun out.
 * The end: a loss (the leader's message 0x954 until a button, the key characters at 1 HP, half the gold), a win (slot
 * 9, the round count kept by battle (GS +0x120), flag 0x380 + the battle), 62 (slot 11), 61 (flag 0x109), X002
 * export 65 (-1) unless flag 0x10B, the group's front back, X002 export 5. Returns how it ended */
/* OPT_SCENARIO_BANKS: the key characters' records (0, 20, 31, 7) through the layer, which in S1's battles gives one
 * still standing for a character not deployed (banks.h bank_key_record) */
#define KEY_RECORD(id)  (OPT_SCENARIO_BANKS ? bank_key_record(id) : x002_record_stub(id))
/* OPT_RESERVES_ALWAYS in the PD's battles (BANK_PD_COMBAT; round 45, RA6 "1A": only the leader's fall loses): the leader is
 * game state +0x100 (x012_battle_deploy: the highest id deployed); the key characters 0, 20, 31 and 7 no longer lose it */
#define PD_LEADER       (OPT(RESERVES_ALWAYS) && BANK_PD_COMBAT)
/* (28 Nov 2026) the code is also under #if: with PD_LEADER a constant 0 GCC dropped the branches but compiled
 * x007_battle 16 bytes shorter (the if / else restructured), so the switch-off build was not byte-identical */
#if OPT_RESERVES_ALWAYS || defined(PLATFORM_PC)
#define X007_PD_LEADER_CODE 1
#else
#define X007_PD_LEADER_CODE 0
#endif

#include "guest_control.h"   /* GUEST_CONTROL_ANY, x007_guest_control (r85: shared with X013) */

/* Battle Skip (the Options row Battle Skip On; battle_skip.h, decomp/s3/bskip.c): the action applied with no combat scene. The set-up
 * the other actions do (the panels and range marks closed), x013_combat (the command script at 0x060C8000), then the overlay read
 * over X013's place and called: it walks the script, applies it and shows the lines. X013 is read back at once (nothing may call it
 * with the overlay there: x013_export4 after the action). A level-up or a weapon skill rise reads X031 into X013's place behind the
 * overlay and swaps it in over the map's data for an instant (no fade, no map rebuild: bskip.c); the two words of X013's variables
 * that sit in what it used are put back after X013 is read again. Then the scene's after-action slot (7) as always; its result is
 * the scene's (non-zero: the battle ends). In x007_battle's own dead tail: the module has no part for another function */
#if CFG_HAS_SKIP && !defined(PLATFORM_PC)
#define X007_SKIP 1
static inline __attribute__((always_inline)) s32 x007_skip(s32 u, s32 sub, s32 t0)
{
    BskipLines S;
    x007_partners_unmark(u);
    x011_export20(0);
    x012_range_clear(0x060B9000);
    x006_export6(0);
    s1st_load_wait();
#if ATTACK_AREA_A
    x007_area_list(sub);
#endif
    x013_combat(sub, ACTION);
    S.x031 = 0;
    s1st_load_at(BSKIP_FILE, BSKIP_BASE, 0, BSKIP_CODE_BYTES);
    BSKIP_ENTRY(&S, sub, t0);
    s1st_queue_load(0x1CF, 0x06080000);
    s1st_load_wait();
    if (S.x031) {
        *(u32 *)0x06086A0C = S.v[0];
        *(u32 *)0x06086A10 = S.v[1];
    }
    sub = CALLF(SCENE_HOOK(7), s32, (s32))(sub);
    x002_flag_clear_stub(0x10A);
    return sub;
}
#else
#define X007_SKIP 0
#endif

#if OPT_RESTORED_FRIENDSHIPS
/* OPT_RESTORED_FRIENDSHIPS, Guard: rf_guard.h (the chance, the swap of the two units' cells, the action's target). In X007 and not X013 because
 * X007 reads the action's target (ACTION word 4) for the scene's terrain and models before X013's combat runs */
#define RF_REC(id)          x002_record_stub(id)
#define RF_TARGET           ACTION[4]
#define RF_RANDOM(n)        s1st_137BC(n)
#define RF_PAIR(a, b, out)  CALLF(0x06080048, s32, (s32, s32, s32 *))(a, b, out)    /* X013 export 6 */
#define RF_OBJ(id)          x007_unit_obj(id)
#include "rf_guard.h"
#include "rf_guard_mark.h"
/* The two functions as HELPERs (not original functions) in the dead tail of x007_player_turn's slot, below x007_cb_make: inlined into x007_battle they
 * made its C 488 bytes bigger and the module went over its room (fitcheck S2 with retail-debug-mode, 2 Dec 2026: 30 bytes); here they cost x007_battle two calls */
HELPER(0x060581D0)
__attribute__((noinline, noclone))
ORIG(0x060581D0) s32 x007_rf_guard(s32 sub)
{
    s32 t = ACTION[4], g;                               /* (attacks only, kind 0: normal attacks, close or ranged, with the weapon specials they roll; one target) */
    if (ACTION[0] != 0 || (g = rf_guard_pick(sub, t)) < 0) return -1;
    ACTION[RF_GUARD_MARK_WORD] = RF_GUARD_MARK;         /* RF5: the friend only takes the hit: X013's counter roll reads it, its action's end clears it (rf_guard_mark.h) */
    x003_msg_arg_set(g, 1);                             /* RF4: "<friend> is guarding <attacked>" before the scene */
    x003_msg_arg_set(t, 1);
    x003_say(RF_GUARD_MSG, 0xA0, 0x98, 1);
    x003_close_all();
    return t;                                           /* the unit that was attacked; ACTION[4] is now the friend */
}

HELPER(0x060583E0)
__attribute__((noinline, noclone))
ORIG(0x060583E0) void x007_rf_guard_sprites(s32 a, s32 b)
{
    rf_guard_sprites(a, b);
}
#endif
#if ATTACK_AREA_B
/* (mode B) another unit of the area waits (the action's turn not lost, the actor standing); the next scene's target and its follow-up mark */
#define X007_AREA_MORE() (++id < n && !ACTION[0] && *(s16 *)(x002_record_stub(sub) + 0x82) > 0)
#define X007_AREA_PEEK() (id + 1 < n && !ACTION[0] && *(s16 *)(x002_record_stub(sub) + 0x82) > 0)   /* as MORE, without stepping */
#define X007_AREA_NEXT() do { ACTION[5] = -2; ACTION[4] = list[id]; goto scene_next; } while (0)
#endif

#if OPT_SPLIT_BATTLE
/* (22 Dec 2026, wfp2: the waterfall's alternation, phase 2 of the owner's new order, "from this point, alternate between S1
 * and S2 at the end of every round" (Work/incoming/waterfall_order_2026-12-22); the spec's step 9; docs/SYNC_BATTLES.md;
 * wfi1, 22 Dec 2026: here, inline at `loop:`, no longer X039's x039_split_alt (pin 0x060C6800, 168 bytes): with it X039's
 * relink found no free part for its last functions (the all-in-one with the Synchronology, the owner's plan: 52 bytes left
 * in 17 parts, wfi1_fitpre), and X007 has the room)
 * x007_battle at `loop:` with the turn list done (TURN_CUR -1: a round's end, or a battle's first pass), in the
 * Synchronology once switch W4 has fired (SYNC_FALL_BOTH: both battles on), in S1's battle B15 or S2's battle B10 (the
 * active bank and the battle id, sync_cuts.h SYNC_ALT_Sn_BATTLE):
 * - nothing in round 0 (a battle's first pass: the fresh B10 after its intro; also the engine's own resume after a slot-5
 *   scene, which X007 has only there);
 * - flag 0x109 set (the first pass after a resume: a record taken at a round's end laid over the fresh set-up,
 *   x039_split_resume): flag 0x147, so slot 6 runs for the new round's first unit (the engine's own resume skips slots 5
 *   and 6 once; B10's part B and C checks are its slot 6), and no move: the round the other battle played comes first;
 * - else, while neither battle is won
 *   (SYNC_FALL_END1: E1 or E1' fired; the other then plays alone to its end), the cut: the record armed (x039_split_cut
 *   writes it at X007's end with result 61: the home, or the second place while the other battle's waits in the home),
 *   both alternation bits cleared (each switch fires every round: the layer's switch SYNC_ALT_S1 or SYNC_ALT_S2 into the
 *   other bank at its resume point, this bank held at its battle) and the move to 255 (banks.h bank_cut_move); 1.
 * The fade out is X002's at the battle's end, as any battle's; no music command (the other battle's set-up asks for its song:
 * B15's 0x19, which 1ST drops as the one playing; B10's too while both battles are on, 1st.c SYNC_SONG: wfw1, WP2 B); the
 * next round's turn order is made at the resume. Flags 0x109 and 0x147: bytes 0x21 and 0x28 of the flags */
#define X007_SA_FLAGS       ((u8 *)0x06030FA0)
/* (22 Dec 2026, wfw1: the owner's WX1 "A)", "Keep both battles' files in the cache while the alternation lasts") with the read
 * cache (RAMCART_CACHE, the 4 MB cartridge: ramcart_cache.h RC_KEEP) the keep's state at every pass here: 2 in a battle of the
 * alternation (its switch's reads are done: kept, nothing more marked), 1 at its cut (the other battle's reads to come
 * marked), 0 anywhere else (no alternation, or one battle won: released). Nothing without the cartridge */
#if OPT_RAMCART_CACHE
#include "ramcart_cache.h"
#define X007_RC_KEEP(v)     do { if (RC_READY()) RC_W(RC_KEEP) = (v); } while (0)
#else
#define X007_RC_KEEP(v)     ((void)0)
#endif
/* (23 Dec 2026, lead) the alternation reads the Synchronology's done bits, which banks.h names only with BANK_SYNC (and the
 * banks). banks_build.py sets OPT_SPLIT_BATTLE only together with -DBANK_SYNC=1 (its SYNC), so every real build takes this
 * part; the #else (no alternation) is for a build of SPLIT_BATTLE alone, as tools/decomp/codespace.py measures each switch
 * (that build failed here since the alternation moved into X007, and with it R9's measure of the relinked all-in-one) */
#if BANK_SYNC && OPT_SCENARIO_BANKS
static inline __attribute__((always_inline)) s32 x007_split_alt(void)
{
    u8 *g = GS;
    u32 b = BANK_ACTIVE, id = g[0x19];
    if (!bank_sync_on() || !BANK_DONE_BIT(SYNC_FALL_BOTH)) {
        X007_RC_KEEP(0);
        return 0;
    }
    if (b == BANK_S1 ? id != SYNC_ALT_S1_BATTLE : b != BANK_S2 || id != SYNC_ALT_S2_BATTLE) {
        X007_RC_KEEP(0);
        return 0;
    }
    X007_RC_KEEP(BANK_DONE_BIT(SYNC_FALL_END1) ? 0 : 2);
    if (!g[0x11F]) return 0;
    if (X007_SA_FLAGS[0x109 >> 3] & (1 << (0x109 & 7))) {
        X007_SA_FLAGS[0x147 >> 3] |= 1 << (0x147 & 7);
        return 0;
    }
    if (BANK_DONE_BIT(SYNC_FALL_END1)) return 0;
    split_arm();
    BANK_DONE_BYTE(SYNC_ALT_S1) &= ~SYNC_ALT_MASK;
    bank_cut_move(255, 1);
    X007_RC_KEEP(1);
    return 1;
}
_Static_assert(SYNC_ALT_S1 >> 3 == SYNC_ALT_S2 >> 3, "the alternation's done bits are not in one byte");
#else
#define x007_split_alt()    0
#endif
#endif

ORIG(0x0605A1D0) s32 x007_battle(void)
{
#if OPT_FIX_TURN_LIST_SIZE
    s16 list[128];                                      /* the PD's size */
#else
    s16 list[78];
#endif
    u8 *q, *o, *g, *prev, *m;
    s32 u, n, id, k, res, sub, t0, sa, sb, pk, h, h2, sp, dx, dz, ctl;
#if OPT_RESTORED_FRIENDSHIPS
    s32 gt;                                             /* the target a Guard partner took the place of */
#endif
#if ATTACK_AREA_B
    s32 more;
#endif
    u8 *sr = 0;
    /* (OPT_SPLIT_BATTLE, the Synchronology's phase 3: split.h, X039's code) a battle coming back with a waiting record: its
     * memory was another battle's (the other scenario's), so it is set up fresh (deployment, monsters) without its start
     * hooks (slots 18 and 4: the intro), and the record laid over it, whatever flag 0x109 says (x039_split_begin clears it) */
    if (OPT(SPLIT_BATTLE)) sr = x039_split_begin();
    if (!x002_flag_stub(0x109) && !sr) CALLF(SCENE_HOOK(18), void, (s32))(0);
    x007_sheets_load();
    x007_nothing();
    CALLF(OVL88(63), s32, (s32))(CALLF(OVL88(62), s32, (s32))(*(s16 *)(GS + 26)));
#if OPT_FIX_BATTLE_START_QUEUE
    s1st_load_wait();                                   /* the PD's: the sprite preload's reads finish first */
#endif
    x002_scene_files(1);
    *(s16 *)(GS + 0x116) = 0;
    *(s16 *)(GS + 0x114) = 0;
    CALLF(OVL88(64), void, (void))();
    x002_scene_files(2);
    if (!x002_flag_stub(0x109)) {
        for (id = 0; id <= 59; id++) ((u8 *)REINFORCE)[id] = 0;
        if (!sr) CALLF(SCENE_HOOK(4), void, (s32))(0);
        s1st_callbacks_reset();
        /* (OPT_BATTLE_PREP, battle_prep.h; 13 Dec 2026, the owner: the screens "should come right before the battle transition
         * itself, after every scene before it is done") the battle preparation screen after the battle's own opening (slot 4:
         * the pre-fight conversation of the battles that have one, its X022 gone and the screen black) and before the
         * deployment and the map's fade-in. X002 armed it at the battle's load (BPREP_ARMED: after a field scene, or a second
         * part with BATTLE_PREP_PARTS 0 or 2); here a fresh battle (inside this block: flag 0x109 clear) that is no held
         * battle's continuation (sr), unless Start is held (BP6) or the force fits the battle's slots (bprep_wanted, counted
         * now: the opening may have changed the force). The word is cleared first (BP22's pick list empty). The overlay reads
         * X013-X015 back and redoes X014's backdrop as it leaves (bprep.c battle_back); X012, whose tail it sits in, is read
         * back here, as the openings' own X022 is replaced. The PD Standalone's active-bank byte reads 0: it is bank 3 */
        if (OPT(BATTLE_PREP) && BPREP_FILE && *(u16 *)BPREP_PICKS == BPREP_ARMED) {
            u32 bk = BANK_ACTIVE;
            *(u16 *)BPREP_PICKS = 0;
            if (!sr && !(*(u16 *)0x060214AC & 0x800) && x007_bprep_wanted(bk)) {
                s1st_load_at(BPREP_FILE, BPREP_BASE, 0, BPREP_CODE_BYTES);
                BPREP_ENTRY(BANK_PD_COMBAT ? 3 : bk, BPREP_FILE);
                s1st_load_file(BPREP_X012_FILE, BPREP_X012_BASE);
                s1st_callbacks_reset();                 /* (the jobs cleared again, as the call above left them for the screen) */
            }
#if OPT_BATTLE_PREP
            else if (!sr)
                x007_bprep_wanted(bk | BPREP_FILL);     /* (no screen: the joiners of a full force into the places left, BP1 A:
                                                           battle_prep.h bprep_wanted) */
#endif
        }
        GS[0x11F] = 0;
        *(s16 *)(GS + 42) = 0;
        *(s16 *)(GS + 44) = -1;
        GS[0x101] = GS[0x102];
        s1st_load_file(0x1D5, 0x060A0000);
        x012_export8();
        x002_flag_clear_stub(0x114);
        x002_flag_clear_stub(0x22A);
    }
    /* (OPT_SPLIT_BATTLE) the fresh set-up above is done: the record laid over it, and the battle resumed as the engine's own
     * resume does (flag 0x109: no slots 5 and 6 first) */
    if (OPT(SPLIT_BATTLE) && sr) x039_split_resume(sr);
    u = TURN_CUR;
    if (u == -1) u = GS[0x100];
    MAP_RETURN(u, 20);
    s1st_fade_wait();
#if OPT_BATTLE_PREP
    /* (battle_prep.h BPREP_LIVE, 14 Dec 2026) the fight runs from here (the deployment done, X012 has read the pick list; a
     * resumed battle too) to done: below: a guest on the field who joins a full force meanwhile stays unmarked */
    if (OPT(BATTLE_PREP) && BPREP_FILE) *(u16 *)BPREP_PICKS = BPREP_LIVE;
#endif
    if (!x002_flag_stub(0x109)) {
        res = CALLF(SCENE_HOOK(5), s32, (s32))(0);
        if (res) goto done;
    }
    x002_scene_files(99);
    /* (options2a, OPT_MENU_AUTO_ZOOM; round 40 Z1 "a)") the zoom set once as the battle map opens (after its opening scene,
     * whose end, X005 export 31, left camera mode 0): Close 1, Normal 0, Far 2 */
    if (CFG_ON(AUTO_ZOOM))
        GS[0x11E] = CFG_ZOOM_MODE(CFG_V_AUTO_ZOOM);
loop:
    if (TURN_CUR == -1) {
        /* (OPT_SPLIT_BATTLE, 22 Dec 2026, wfp2: the waterfall's alternation, phase 2 of the owner's new order;
         * x007_split_alt above) the round's end in the Synchronology's two-battle stretch: the battle waits in its record
         * (61, kept below) while the other scenario's battle plays a round; at a round-start resume flag 0x147 instead
         * (slot 6 for the new round's first unit) */
#if OPT_SPLIT_BATTLE
        if (OPT(SPLIT_BATTLE) && x007_split_alt()) {
            res = 61;
            goto done;
        }
#endif
        x007_front_change();
        if (GS[0x101] == GS[0x102] && GS[0x11F] <= 99) GS[0x11F]++;
        x007_turn_order();
        x002_flag_set_stub(0x114);
    }
    if (*(s16 *)(x002_record_stub(GS[0x100]) + 0x82) && x007_bosses_down() != 1) {
        n = (s16)x012_reinforce(REINFORCE, 0x060BA000, 0x060B6000);
        if (n) {
            x007_units_hidden(REINFORCE);
            if (CALLF(SCENE_HOOK(17), s32, (s32))(n))
                x007_units_walk_home(REINFORCE);
            else
                x007_objects_spawn(REINFORCE);
        }
    }
    /* (OPT_SPLIT_BATTLE) a scene hook armed the cut (slot 17's cutscene: the reinforcements' arrival): the battle ends here
     * and waits (the record at the end below) */
    if (OPT(SPLIT_BATTLE) && SPLIT_ARM == SPLIT_ARMED) {
        res = 61;
        goto done;
    }
    res = 2;
    if (*(s16 *)(x002_record_stub(GS[0x100]) + 0x82) <= 0) goto done;
#if X007_PD_LEADER_CODE
    if (!PD_LEADER && *(s16 *)(KEY_RECORD(31) + 0x82) <= 0) goto done;
#else
    if (*(s16 *)(KEY_RECORD(31) + 0x82) <= 0) goto done;
#endif
    for (n = 0, id = 0x80; id <= 0xBB; id++) {
        q = x002_record_stub(id);
        if (*(s16 *)(q + 0x82) <= 0) continue;
        k = q[0x97];
        if (!k || k == 3 || k == 7 || k == 6 || k == 8 || k == 9) continue;
        if (x012_slot_flags((s16)id) & 64) continue;
        if (!q[0x98] || q[0x98] > 127) continue;
        n++;
    }
    if (!n) {
        res = 1;
        goto done;
    }
    **(s16 **)0x0602A360 = -1;
    u = TURN_CUR;
    if (u == 60) goto next;
    q = x002_record_stub(u);
    if (*(s16 *)(q + 0x82) <= 0) goto next;
    if (q[0x98] != GS[0x101]) goto next;
    if ((s8)q[0xA5]) {
        q[0xA5]--;
        goto next;
    }
    if (x012_slot_flags((s16)u) & 64) goto next;
    o = x007_unit_obj(u);
    if (!x002_flag_stub(0x109) || x002_flag_stub(0x147)) {
        x002_flag_clear_stub(0x147);
        res = CALLF(SCENE_HOOK(6), s32, (s32))(u);
        if (res) goto done;
    }
    x002_flag_clear_stub(0x109);
    x007_unit_sheet_load(u);
    x007_ovl_73_0(u);
    if (o) {
        *(u8 **)(MAP_OBJ + 108) = o;
        o[92] &= 127;
    }
    prev = x007_unit_obj(*(s32 *)0x0605DC88);
    if (prev) {
        g = x007_ground_obj_create(prev, 1);
        *(s32 *)(g + 24) = *(s32 *)(o + 24);
        m = MAP_OBJ;
        *(s16 *)(g + 104) = *(s32 *)(m + 12) / 0x10000;
        *(s16 *)(g + 106) = *(s32 *)(m + 20) / 0x10000;
        x005_export22(g);
        dx = (s16)((*(s32 *)(o + 12) - *(s32 *)(g + 12)) / 0x10000);
        dz = (s16)((*(s32 *)(o + 20) - *(s32 *)(g + 20)) / 0x10000);
        sp = s1st_0A6B8(dx * dx + dz * dz) << 13;
#if OPT_FAST_AUTO_CURSOR
        if (FAC_FAST) {
            sp <<= 1;                               /* twice the speed, the clamps too, faster ramps; the camera rig with it */
            if (sp > 0x800000) sp = 0x800000;
            if (sp <= 0x1FFFFF) sp = 0x200000;
            *(s32 *)(g + 52) = sp;
            *(s32 *)(g + 56) = sp / 2;
            m = MAP_OBJ;
            *(s32 *)(m + 52) = sp;
            *(s32 *)(m + 56) = sp / 4;
        } else
#endif
        {
            if (sp > 0x400000) sp = 0x400000;
            if (sp <= 0xFFFFF) sp = 0x100000;
            *(s32 *)(g + 52) = sp;
            *(s32 *)(g + 56) = sp / 4;
            m = MAP_OBJ;
            *(s32 *)(m + 52) = sp;
            *(s32 *)(m + 56) = sp / 8;
        }
        g[98] = 0;
        g[96] = 1;
        x005_obj_move_to(g, *(s32 *)(o + 12), *(s32 *)(g + 16), *(s32 *)(o + 20));
        x005_obj_wait_move(g);
        s1st_frame_wait(2);
        s1st_load_wait();
        x005_obj_free(g);
        m = MAP_OBJ;
        *(s32 *)(m + 52) = 0x100000;
        *(s32 *)(m + 56) = 0x80000;
    }
    *(s32 *)0x0605DC88 = u;
    if (q[0x9E]) {
        s1st_load_wait();
        s1st_load_flush();
        goto after;
    }
again:
    s1st_load_wait();
    s1st_frame_wait(1);
    x007_ovl_73_0(u);
    x007_unit_sprite_reload(u);
    x007_partners_mark(u);
    x011_export19(u, 0);
    s1st_frame_wait(1);
    k = q[0x97];
    ctl = (!k || k == 7) && !q[0x96] && !q[0x9F] && !q[0xA4] && !q[0xA8];
    if (GUEST_CONTROL_ANY && !ctl && !q[0x9F] && !q[0xA4] && !q[0xA8] && x007_guest_control(u, q))
        ctl = 1;                                        /* a guest the player controls (options.h OPT_CONTROL_*) */
    if (x002_flag_stub(0x12E)) ctl = 1;
    if (ctl) {
        k = x007_player_turn(u, ACTION);
        if (k == -1) {
            x007_partners_unmark(u);
            x011_export20(0);
#if OPT_FIX_HUD_FACE_CURSOR
            x007_unit_sprite_refresh(u);                /* the PD's: the unit's sprite back before the cursor mode */
            x005_obj_set_anim(o, 1);
#endif
            if (x007_map_look(u) == 999) {
                res = 0x309;
                goto done;
            }
#if OPT_FIX_HUD_FACE_CURSOR
            x007_unit_sheet_load(u);                    /* and its sheet (the HUD face) after it */
#endif
            goto again;
        }
    } else
        k = x007_ai_turn(u, ACTION);
    x007_unit_sprite_refresh(u);
    x005_obj_set_anim(o, 1);
    if (k > 89) {
        o[92] &= 127;
        x007_partners_unmark(u);
        x011_export20(0);
        x012_range_clear(0x060B9000);
        x006_export6(0);
        s1st_load_flush();
        if (ACTION[0] == 96)
            x007_scene_handler(u, ACTION[4]);
        else if (ACTION[0] == 98)
            x007_search(u, ACTION[1], ACTION[2]);
        *(s16 *)(q + 0x80) = *(s16 *)(o + 8);
        goto after;
    }
    sub = x007_action_subject(u, ACTION);
    if (sub != u) {
        s1st_load_flush();
        x007_ovl_73_0(sub);
    }
    x007_targets_last(sub, (u8 *)ACTION);
#if OPT_RESTORED_FRIENDSHIPS
    gt = x007_rf_guard(sub);                            /* (each action: the loop comes back here) the attacked unit when a friend steps in, else -1 */
#endif
#if ATTACK_AREA_B
    n = 1;
    id = 0;
    if (!ACTION[0] && ACTION[4] != -1) n = x007_area_split(sub, list);
scene_next:                                             /* (mode B) the next unit of the area: its own scene */
#endif
    t0 = ACTION[4];
    sa = CALLF(OVL88(77), s32, (s32, s32, s32))(*(s16 *)(GS + 26), x007_unit_terrain(sub), 0);
    sb = CALLF(OVL88(77), s32, (s32, s32, s32))(*(s16 *)(GS + 26), x007_unit_terrain(t0), 1);
    pk = x007_pick_class119(sub, sa, sb);
    *(s16 *)(q + 0x80) = *(s16 *)(o + 8);
#if X007_SKIP
    if (CFG_F_GET(CFG_F_BATTLE_SKIP, CFG_DEF_BATTLE_SKIP, CFG_LAST_ONOFF)) {
        res = x007_skip(u, sub, t0);                    /* (Battle Skip On) no scene: the action applied, its lines shown */
        if (res) goto done;
#if ATTACK_AREA_B
        if (X007_AREA_MORE()) X007_AREA_NEXT();
#endif
        goto after;
    }
#endif
    x007_scene_preload(sub, t0);
    if (x002_flag_stub(0x100))
        s1st_fade_white(115, COMBAT_FADE(30, 1));
    else
        s1st_fade_black(115, COMBAT_FADE(30, 1));
    *(s16 *)(GS + 0x116) = *(s16 *)(X005_CAMERA + 2) - 0x800;
    if (UM_ANY && (!ATTACK_AREA_B || !id)) s1st_sound(UM_BEGIN);   /* (Unbroken Music, options.h) 1ST keeps the map's song for after the scene; once for a chain of scenes */
    s1st_128C8();
    s1st_sound(0xF2);
    s1st_frame_wait(2);
    h = s1st_heap(0xC000, 0x06070000, 0x06088000 - 0x06070000, 0);
    s1st_fade_wait();
#if OPT_RESTORED_FRIENDSHIPS
    if (gt >= 0) x007_rf_guard_sprites(gt, t0);
#endif
    s1st_task_off();
    s1st_callbacks_reset();
#if ATTACK_AREA_A
    x007_area_list(sub);
#endif
    x013_combat(sub, ACTION);
    s1st_150F0();
    x007_unit_sound(u);
    if (t0 == sub) t0 = -1;
    CALLF(OVL88(33), s32, (s32, s32, s32, s32, s32))(sub, t0, sa, pk, 0);
    if (x002_flag_stub(0x100))
        s1st_fade_white(115, COMBAT_FADE(20, 8));
    else
        s1st_fade_black(115, COMBAT_FADE(20, 8));
    s1st_sound(0xF2);
    s1st_frame_wait(2);
    s1st_sound(0xFB);
    s1st_frame_wait(2);
    s1st_sound(0xFC);
    s1st_frame_wait(2);
    s1st_sound(0xFD);
    s1st_frame_wait(2);
    s1st_fade_wait();
#if ATTACK_AREA_B
    more = X007_AREA_PEEK();                            /* (mode B) the battle file's after-action hook 7 runs once, after the last scene of the chain */
    res = more ? 0 : CALLF(SCENE_HOOK(7), s32, (s32))(sub);
#else
    res = CALLF(SCENE_HOOK(7), s32, (s32))(sub);
#endif
    s1st_10708();
    s1st_task_off();
    s1st_callbacks_reset();
    *(u32 *)0x0601621C = 0;
    x002_flag_clear_stub(0x10A);
    h2 = s1st_heap(0xC000, 0x06070000, 0x06088000 - 0x06070000, 1);
#if ATTACK_AREA_B
    if (!more)                                          /* (mode B) the map is read back only for the last scene: the next scene's backdrop writes over it (0x00290000) and MAP_RETURN's X006 set-up is the only reader */
#endif
    x002_scene_files(2);
    s1st_150F0();
    if (h || h2) {
        s1st_debug_print(0x0605A1CC, 10, 11);
        s1st_queue_load(0x1CD, 0x06068000);
        s1st_queue_load(0x1CE, 0x06070000);
        s1st_queue_load(0x1CF, 0x06080000);
        s1st_11718();
        s1st_load_wait();
    }
    if (res) {
        if (UM_ANY) s1st_sound(UM_OVER);        /* (Unbroken Music) the battle ends here: the map's song is dropped */
        X007_AREA_GOLD();                       /* (mode A) the gold of the other units' kills, no window: there is no map */
        goto done;
    }
#if ATTACK_AREA_B
    if (more) { ++id; X007_AREA_NEXT(); }       /* (mode B) the area's next unit: a scene of its own, straight from this one's black */
#endif
    if (UM_ANY) s1st_sound(UM_END);             /* (Unbroken Music) the map's song goes on where it was (0xF9 is then nothing) */
    s1st_sound(0xF9);
    x002_flag_set_stub(0x137);
    MAP_RETURN(u, COMBAT_FADE(20, 1));
    x002_scene_files(99);
    s1st_fade_wait();
    s1st_sound(0xFE);
after:
    X007_AREA_SHOW(sub);                                /* (mode A) on the map: a notice for each other unit the weapon's area hit */
    x007_debug_kills();
    if (*(s16 *)(q + 0x82) > 0 && x007_bosses_down() != 1 && ACTION[0] != 97) x013_export4(u);
    x007_rest_fall();
    if (**(s16 **)0x0602A360 != -1) x007_items_receive(u);
    res = CALLF(SCENE_HOOK(8), s32, (s32))(u);
    if (res) goto done;
    k = 0;
#if X007_PD_LEADER_CODE
    if (PD_LEADER) {
        /* the leader's fall (its own voice line when it is 0, 20, 31 or 7; k 1: the sad jingle) */
        id = GS[0x100];
        if (*(s16 *)(x002_record_stub(id) + 0x82) <= 0) {
            k = 1;
            if (id == 0) k = 107;
            if (id == 20) k = 0xC39;
            if (id == 31) k = 0x1BC1;
            if (id == 7) k = 0x48A;
        }
    } else {
#endif
    if (*(s16 *)(KEY_RECORD(0) + 0x82) <= 0) k = 107;
    if (*(s16 *)(KEY_RECORD(20) + 0x82) <= 0) k = 0xC39;
    if (*(s16 *)(KEY_RECORD(31) + 0x82) <= 0) k = 0x1BC1;
    if (*(s16 *)(KEY_RECORD(7) + 0x82) <= 0) {
        k = 0x48A;
        if (*(s16 *)(x002_record_stub(40) + 0x82) && x002_record_stub(40)[0x98] == 3 && s1st_137BC(100) <= 19)
            k = 0x1C98;
        if (x002_flag_stub(0xFC0) && !x002_flag_stub(0xCF1)) k = 0x2FD6;
    }
#if X007_PD_LEADER_CODE
    }
#endif
    if (k) {
#if X007_PD_LEADER_CODE
        if (PD_LEADER && k == 1)
            s1st_sound(0x103);          /* (round 47, RA6 follow-up 2 "B)": a leader that is none of the four key characters has fallen: the sad
                                           jingle of a rejected monster recruit, sound 0x103 (the recruit routine's "{name} is released", ENGINE_NOTES
                                           "Monster recruits"; x022_join_force's flag 0x80 jingle too)) */
        else
#endif
        if (GS[0xFA]) {
            s1st_sound(0xF0);
            x039_voice(0x1BF, k);
            x039_export2();
        }
        res = 2;
    }
    if (x007_units_down_list(list)) x007_units_warp_out(list);
    if (res) goto done;
    if (ACTION[0] == 97) {
        n = x002_members_stub(0, list);
        n += x002_export81(list + n);
        if (n) x007_units_spin_out(list);
        res = 62;
        goto done;
    }
    s1st_frame_wait(2);
    x002_flag_clear_stub(0x114);
next:
    *(s16 *)(GS + 42) += 1;
    goto loop;
done:
#if OPT_BATTLE_PREP
    if (OPT(BATTLE_PREP) && BPREP_FILE) *(u16 *)BPREP_PICKS = 0;     /* (BPREP_LIVE: the fight is over; a member joining in the
                                                                     * victory scene is marked, S1 battle 2's Hayward) */
#endif
    if (res == 2) {
        id = GS[0x100];
        CALLF(SCENE_HOOK(10), void, (s32))(0);
        s1st_sound(21);
        x003_msg_arg_set(id, 1);
        x003_say(0x954, 0xA0, 88, 0);
        while (!(u16)*(s16 *)0x060214B0) {
            *(s16 *)(*(u8 **)0x0603CA80 + 2) -= 64;
            s1st_frame_wait(1);
        }
        q = x002_record_stub(0);
        if (*(s16 *)(q + 0x82) <= 0) *(s16 *)(q + 0x82) = 1;
        q = x002_record_stub(20);
        if (*(s16 *)(q + 0x82) <= 0) *(s16 *)(q + 0x82) = 1;
        q = x002_record_stub(7);
        if (*(s16 *)(q + 0x82) <= 0) *(s16 *)(q + 0x82) = 1;
        q = x002_record_stub(31);
        if (*(s16 *)(q + 0x82) <= 0) *(s16 *)(q + 0x82) = 1;
#if X007_PD_LEADER_CODE
        if (PD_LEADER) {                                /* (RA6) the leader, key character or not, stands at 1 HP */
            q = x002_record_stub(GS[0x100]);            /* (not id: done: is reached from paths where id is the loop's) */
            if (*(s16 *)(q + 0x82) <= 0) *(s16 *)(q + 0x82) = 1;
        }
#endif
        x002_flag_clear_stub(0x10B);
        *(s32 *)(GS + 12) /= 2;
    }
    if (res == 1) {
        CALLF(SCENE_HOOK(9), void, (s32))(0);
        GS[0x120 + (*(s16 *)(GS + 24) & 127)] = GS[0x11F];
        x002_flag_set_stub((*(s16 *)(GS + 24) & 127) + 0x380);
    }
    if (res == 62) CALLF(SCENE_HOOK(11), void, (s32))(0);
    /* (OPT_SPLIT_BATTLE) a cut a scene armed: x039_split_cut writes the record (in the home, or the second place while
     * another battle waits there) and gives flag 0x10B: no healing (the force waits as it stands) and no 0x109 (the next
     * scene and the other battle start as their own); else 0x109, the original's */
    if (res == 61)
        x002_flag_set_stub(OPT(SPLIT_BATTLE) ? x039_split_cut() : 0x109);
    if (!x002_flag_stub(0x10B)) x002_export65(-1);
    x002_flag_clear_stub(0x10B);
    /* OPT_RESERVES_ALWAYS in the PD's battles (RA2): the hub's leader (0) back, the battle's (x012_battle_deploy) kept only
     * for a battle cut to be resumed (61) */
    if (OPT(RESERVES_ALWAYS) && BANK_PD_COMBAT && res != 61) GS[0x100] = 0;
    GS[0x101] = GS[0x102];
    x002_battle_row();
    return res;
}

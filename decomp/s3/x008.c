/* X008 (S3 V1.001, base 0x06054500, file 0x1CB, 32,580 bytes): the field module, loaded outside battles (X007, the
 * battle module, takes its place in battle): the field's main loop (export 0) with its regions, events, talking and
 * examining, the walk and the wall test (14), the actors (slots 1-5: the actor table at 0x0605C5B0, the scene's lists
 * placed), the guide (21), a character's field sprite (20), the field level-up (19), the field effects, the magic and
 * item menus, the member picker for an item (15), the item and status windows (9-12, 16-18) and the map objects (6-8).
 * 22 export slots (0x06054500 + 12 k): docs/SCENE_API.md "4. X008". All 101 functions are here
 * (tools/decomp/hybrid.py --ovl 02708000).
 *
 * 23 functions are X007's twins (scratch twins.py: the same instructions, addresses apart): copied from x007.c with
 * the addresses moved (scratch make_x008.py) and the item window's four messages changed.
 * OPT_SCENARIO_BANKS (docs/SCENARIO_BANKS.md section 13): in a bank of S1's scenes the scene's actors are numbered as
 * S1's X008 numbers them (export 2 and the look-up by id).
 * OPT_HQ_BESTIARY with OPT_SCENARIO_BANKS (docs/BESTIARY.md, "S1"): an event cell of type HQB_CELL_TYPE (S1's HQ
 * bookcase, which no talk table names) examined from behind or from the front opens the Bestiary (x008_search,
 * x008_examine; the front since 16 Nov 2026, the user: until S1 has records). */
#include "sf3.h"
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC, the tier tests (the PC's 16-bit classes) */
#include "banks.h"
#include "hq_bestiary.h"
#include "config_page.h"   /* (options2a) Instant's wait (x008_lv_message), Auto Orientate (x008_map_enter) */
#include "wide_spells.h"   /* OPT_WIDE_SPELLS: 16-bit spell ids on the PC (SPELL_UGET, SPELL_ITEM) */
#include "spell_slots.h"   /* OPT_SPELL_SLOTS: a unit's spell slot k (SS_ID, SS_LV) */
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 4): SPX_BEH: the id a spell's field rules follow */
#include "blacksmith.h"    /* OPT_BLACKSMITH: a tempered weapon's sparkle on its item icon (BS_SPARKLE) */

/* (xsfit3, 18 Dec 2026) X008's room in the Definitive builds (SCENARIO_BANKS: the relink links every function's C): compiled
 * as x003.c there, without jump tables and loop-invariant motion. The owner's plan with the Extended Spells: 23 functions
 * 240 bytes smaller, 4 functions 24 bytes larger, 216 bytes fewer (26,368 -> 26,152). Before, the Spells' look-ups (96
 * bytes in x008_field_effect, x008_magic_menu, x008_info_panel, x008_list_draw) left X008 12 bytes short. The same C,
 * compiled otherwise: what the game does is unchanged. Without SCENARIO_BANKS the objects are as before */
#if OPT_SCENARIO_BANKS && !defined(PLATFORM_PC)
#pragma GCC optimize("no-jump-tables", "no-move-loop-invariants")
#endif

#define NO_TABLES          __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables")))   /* a value
                                                                      chosen by cases stays code (GCC makes a
                                                                      table in .rodata, outside the slots) */

#define x005_obj_create     CALLF(0x0603C918, u8 *, (s32, s32, s32, s32))   /* export 2: (code, x, y, z) */
#define x005_obj_set_pos    CALLF(0x0603C924, s32, (u8 *, s32, s32, s32))   /* export 3 */
#define STATIC_LISTS        ((u32 *)0x06023AA0)    /* the statics lists placed (export 2), 4 at most */
#define x005_obj_set_script CALLF(0x0603C93C, s32, (u8 *, u32))    /* export 5 */
#define x005_export13       CALLF(0x0603C99C, s32, (u8 *))
#define x005_export22       CALLF(0x0603CA08, s32, (u8 *))
#define X005_CAMERA         (*(u8 **)0x0603CA20)   /* X005's word 0x0603CA20 (+2 an angle) */
#define x005_obj_set_anim   CALLF(0x0603C948, s32, (u8 *, s32))    /* export 6 */
#define x005_obj_free       CALLF(0x0603C990, s32, (u8 *))         /* export 12 */
#define x002_record_stub    CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag_stub      CALLF(0x0602A090, s32, (u32))          /* export 12: an event flag */
#define x002_can_equip      CALLF(0x0602A1F8, s32, (s32, s32))   /* export 42: 0 when the unit may equip the kind */
#define x002_equip_slot     CALLF(0x0602A318, s32, (s32))        /* export 66: 0 weapon, 1 accessory, -1 not worn */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))       /* export 36: a unit's current stats recomputed */
#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +0x101 the front */
#define x003_window_close_se CALLF(0x06036830, void, (void *))     /* export 4: a window closed, with its sound */
#define x003_say            CALLF(0x060368A8, void, (s32, s32, s32, s32))   /* export 14: a message (id, x, y, flags) */
#define x003_close_all      CALLF(0x060369D4, void, (void))        /* export 39: the open message windows closed */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* export 23: a message argument (value, kind) */
#define x003_window_new     CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* export 3: (x, y, w, h, 0) */
#define x003_export8        CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* export 8: (window, x, y, w, h) */
#define x003_string         CALLF(0x060368C0, s32, (u32, u32, s32, s32))   /* export 16: an ASCII string at (x, y) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_export28       CALLF(0x06036950, s32, (s32))
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_cmd_link       CALLF(0x06036884, void, (s32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_number         CALLF(0x060368E4, s32, (s32, s32, s32, s32, s32))   /* export 19: (value, digits,
                                                                                    window, x, y) */
#define x011_answer         CALLF(0x06068090, s32, (void))         /* export 12: the answer to the question shown (X002
                                                                      asks one the same way) */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (u32))          /* a text handle freed */
#define s1st_clear_words    CALLF(FN1ST(0x0601706C), void, (u32, s32))    /* n words cleared */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_rand16         CALLF(FN1ST(0x0600E820), s32, (void))         /* a random 16-bit value */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle (texts, gouraud tables) */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, s32, s32))
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_137BC          CALLF(FN1ST(0x060137BC), s32, (s32))
#define UNIT_OBJ            ((u8 **)0x0605C5B0)    /* a unit's object by id (192: characters 0-59, the map's objects
                                                      60-90, monsters from 128) */
#define TEXT_HANDLES        ((u32 *)0x0605CC90)    /* 4 text handles: the 8 x 8 icons (export 11) */
#define TEXT_LAYOUT         ((u32 *)0x0605CC60)    /* their layouts (VRAM addresses) */
#define ICON_CMDS           ((u8 **)0x0605CC70)    /* the icons' sprite commands by slot (export 10) */
#define OBJECTS             ((u8 **)0x0605CCA0)    /* the map objects by number (export 21 spawns them) */
#define s1st_15676          CALLF(0x06015676, s32, (void))         /* the unit matrix pushed */
#define s1st_15650          CALLF(0x06015650, s32, (void))         /* the matrix popped */
#define s1st_9BF8           CALLF(FN1ST(0x06009BF8), void, (u32, u32, s32))   /* the camera (position, target, roll) */
#define s1st_C9F4           CALLF(FN1ST(0x0600C9F4), void, (s32 *, s32 *))   /* a point's screen position */
#define s1st_05544          CALLF(FN1ST(0x06005544), void, (s16 *, s32))  /* a sprite command drawn at a depth */
#define s1st_isqrt          CALLF(FN1ST(0x0600A6B8), s32, (s32))          /* integer square root */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_09BCC          CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))   /* a point (x, y, z) through the
                                                                               matrix */
#define x006_walls          CALLF(0x06043D54, u32 *, (void))       /* X006 export 7: the map's walls (0 none) */
#define s1st_atan           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle (SGL's slAtan: dz, dx) */
#define s1st_mulfx          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define s1st_sqrtfx         CALLF(FN1ST(0x0600A6E4), s32, (s32))          /* square root << 8 */
#define s1st_055BC          CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))   /* the matrix translated */
#define s1st_0D04C          CALLF(FN1ST(0x0600D04C), s32, (s32 *, s32, s32 *, s32))   /* two spheres (centre, radius):
                                                                               >= 0 when they meet */
#define x005_export26       CALLF(0x0603CA38, s32, (void))
#define x005_obj_move_to    CALLF(0x0603C930, s32, (u8 *, s32, s32, s32))   /* export 4: non-blocking */
#define X005_POOL           (*(u8 **)0x0603CA44)                   /* the object pool: 80 objects of 0x74 bytes */
#define PAD_HELD            MEM16(0x060214AC)                      /* the pad's buttons held */
#define CAM_POS             0x06023AE0                             /* the camera's position (x, y, z) */
#define CAM_TARGET          0x06023AD0                             /* the point it looks at */
#define WALK_BLOCKED        MEM32(0x0605B0D8)                      /* frames the walk has been blocked */
#define SLIDES              ((s16 *)0x0605C444)                    /* the walk's slide headings (93 at most) */
#define REGIONS             (*(u8 **)0x0602A06C)                   /* X002's 36 bytes of the leader's regions: word 0
                                                                      type 2's id, word 1 type 1's, word 7 type 5's */
#define EVENT_MAP           ((u8 *)0x060B8000)                     /* 64 x 64 cells of 32 units: type << 4 | id */
#define x002_scene_files    CALLF(0x0602A00C, s32, (s32))        /* export 1: the current scene's files */
#define x002_flag_set_stub  CALLF(0x0602A09C, s32, (u32))        /* export 13 */
#define x002_flag_clear_stub CALLF(0x0602A0A8, s32, (u32))       /* export 14 */
#define x002_prefetch_exit  CALLF(0x0602A348, s32, (s32))        /* export 70: an exit's scene prefetched */
#define x003_export0        CALLF(0x06036800, s32, (s32))          /* the text system reset */
#define x003_debug_menu     CALLF(0x060369E0, s32, (void))         /* export 40: the debug menu */
#define x005_export0        CALLF(0x0603C900, s32, (void))
#define x005_export31       CALLF(0x0603CA74, s32, (void))
#define x005_export33       CALLF(0x0603CA8C, s32, (void))
#define x005_sheet_register CALLF(0x0603C96C, s32, (u32))          /* export 9: a sprite sheet's directory */
#define x006_export0        CALLF(0x06043D00, s32, (void))
#define x021_menu           CALLF(0x06068078, s32, (s32))          /* X021 export 10: the field's main menu */
#define x017_list           CALLF(0x06088000, s32, (s32))          /* X017 export 0: the member list */
#define x017_pages          CALLF(0x0608800C, s32, (s32))          /* X017 export 1: a member's status pages */
#define x018_options        CALLF(0x06088000, s32, (void))         /* X018 export 0 (loaded over X017): options */
#define s1st_13814          CALLF(FN1ST(0x06013814), s32, (s32))
#define s1st_debug_number   CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_debug_value    CALLF(FN1ST(0x0601431C), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_fade_in        CALLF(FN1ST(0x06014260), void, (s32, s32))
#define s1st_fade_wait      CALLF(FN1ST(0x06014090), void, (void))
#define s1st_load_file      CALLF(FN1ST(0x060124F4), s32, (s32, u32))     /* a file loaded (id, address) */
#define s1st_load_flush     CALLF(FN1ST(0x06011F7C), void, (void))        /* every queued read dropped */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_queue_load     CALLF(FN1ST(0x060124BC), void, (s32, u32))    /* a file queued (id, address) */
#define SCENE_HOOK(k)       CALLF(0x0605E000 + 12 * (k), s32, (void))   /* the scene file's slots */
#define DEBUG_MODE          DEBUG_ONLY(MEM8(0x06023A1E))
#define x002_class_tier_stub CALLF(0x0602A1BC, s32, (s32))         /* export 37: 2 above class 71, 1 above 31 */
#define s1st_load_part      CALLF(FN1ST(0x060124DC), s32, (s32, u32, u32, u32))   /* part of a file (id, address, byte
                                                                      offset, bytes) */
#define s1st_load_cb        CALLF(FN1ST(0x06012238), s32, (s32, u32, s32, s32, u32, u32))   /* part of a file queued (id,
                                                                      address, offset, bytes, a function called
                                                                      with the address once it's there) */
#define x003_window_close   CALLF(0x0603683C, s32, (u32))          /* export 5: a window closed */
#define x003_window_clear   CALLF(0x06036848, s32, (u32))          /* export 6: its text removed */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_156F0          CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))   /* the matrix scaled */
#define s1st_15740          CALLF(FN1ST(0x06015740), void, (u32))         /* a polygon model drawn (SGL's slPutPolygon) */
#define s1st_task_add       CALLF(FN1ST(0x06010C64), s32, (u32, s32))     /* a frame task (function, priority) */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* SHC's signed division r4 / r5 */
#define GUIDES              (*(u8 **)0x0605E060)   /* the scene's places (12 bytes: message (-1 ended, -2 none),
                                                      s16 flag (-1 none: done once set), s16 the event map id whose
                                                      cells' centre it is (-1: s16 x, s16 z follow)) */
#define GUIDE_X             MEM32(0x0605C50C)      /* the place's position (-1 none) */
#define GUIDE_Z             MEM32(0x0605C510)
#define GUIDE_WIN           MEM32(0x0605C514)      /* its name's window */
#define GUIDE_TIME          MEM32(0x0605C518)      /* frames the name stays */
#define GUIDE_K             MEM32(0x0605C51C)      /* the place shown (-1 none) */
#define GUIDE_NEXT          MEM32(0x0605C520)      /* 1: the next shown at once */
#define GUIDE_WAIT          MEM32(0x0605B258)      /* frames before the button works again */
#define GUIDE_FRAME         MEM32(0x0605B25C)
#define ENTRY_SET(r)        do { MEM32(GS + 28) = (r)[2] << 16; MEM32(GS + 32) = (r)[3] << 16; \
                                 MEM32(GS + 36) = (r)[4] << 16; MEM16(GS + 40) = (r)[5]; \
                                 MEM16(GS + 0x116) = (r)[5] + (r)[6]; MEM16(GS + 0x114) = (r)[7]; } while (0)
#define EVENTS              ((s16 *)MEM32(0x06023AB0))   /* the scene's event table (*0x0605E00C, the fifth list): 12
                                                      bytes {s16 key (low nibble the kind: 0 talk, 3 and 8-11 cells
                                                      examined; -1 ended), s16 who (low byte the actor or cell id;
                                                      bit 11: only facing within 0x17FF of bits 12-15), s16 the
                                                      condition (0x060563E4), ...} */
#define EVENT_FACING(w, a)  (!((w) & 0x800) || ((s16)(((w) & 0xFFFFF000) - (a)) < 0 ? -(s16)(((w) & 0xFFFFF000) - (a)) \
                             : (s16)(((w) & 0xFFFFF000) - (a))) <= 0x17FF)
#define x002_portrait       CALLF(0x0602A324, s32, (s32))          /* export 67: a unit's portrait id (-1 none) */
#define x002_cutscene_in    CALLF(0x0602A330, s32, (void))         /* export 68: the cutscene module (X022) in */
#define x002_cutscene_out   CALLF(0x0602A33C, s32, (void))         /* export 69: and out again */
#define x022_portrait_preload CALLF(0x060700C0, void, (s32))       /* X022 export 16 */
#define x022_say            CALLF(0x060700E4, void, (s32, u32))    /* X022 export 19: the message set at 0x06023B04 */
#define x022_actor_get      CALLF(0x06070150, u8 *, (s32))         /* X022 export 28 */
#define x022_face_each_other CALLF(0x06070204, void, (s32, s32))   /* X022 export 43 */
#define x022_turn_to        CALLF(0x06070210, void, (s32, s32))    /* X022 export 44 */
#define SAY_MSG             MEM32(0x06023B04)                      /* the message X022's say shows */
#define x002_give_force     CALLF(0x0602A210, s32, (s32))          /* export 44: an item to the leader, else a member
                                                                      with room: who took it (-1 none) */
#define x002_item_remove    CALLF(0x0602A228, s32, (s32, s32))   /* export 46: a unit's item slot emptied, the rest
                                                                    moved up */
#define x022_say_open       CALLF(0x060700D8, void, (s32, u32))    /* X022 export 18: say, the portrait left open */
#define ITEM_OF(r, slot, worn) MEMS16((r) + ((worn) ? 44 : 48) + (slot) * 2)   /* a record's worn (2) or carried (4)
                                                                                 items */
#define x002_spell_row_stub CALLF(0x0602A1D4, u8 *, (s32))      /* export 39: a spell's 20-byte row */
#define x002_maxhp_add      CALLF(0x0602A2AC, s32, (s32, s32))     /* export 57: max HP + n: the new value */
#define x002_maxmp_add      CALLF(0x0602A2B8, s32, (s32, s32))     /* export 58: max MP + n: the new value */
#define x002_attack_up      CALLF(0x0602A2C4, void, (s32, s32))  /* export 59: base attack + n (at most 250) */
#define x002_defence_up     CALLF(0x0602A2D0, void, (s32, s32))  /* export 60: base defence + n */
#define x002_agility_up     CALLF(0x0602A2DC, void, (s32, s32))  /* export 61: base agility + n */
#define x002_move_up        CALLF(0x0602A2E8, void, (s32, s32))  /* export 62: base move + n (at most 9) */
#define x002_luck_up        CALLF(0x0602A2F4, void, (s32, s32))  /* export 63: base luck + n (at most 9) */
#define s1st_random         CALLF(FN1ST(0x060137BC), s32, (s32))          /* 0 .. n-1 */
#define x003_export32       CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* a window's cursor or arrow (window,
                                                                      kind, ...; the fifth on the stack) */
#define x003_export33       CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* its place (record, x, y, z) */
#define x003_export34       CALLF(0x06036998, void, (u32))         /* it removed */
#define x003_export9        CALLF(0x0603686C, s32, (u32, s32, s32, s32, s32, s32, s32))   /* an area scrolled (window,
                                                                      x0, y0, x1, y1, dx, dy) */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define PAD_PRESSED         MEM16(0x060214AE)                      /* the buttons pressed this frame */
#define LV_WIN              MEM32(0x0605C8C0)                      /* the level-up messages' window */
#define LV_LINE             MEM8(0x0605B2B0)                       /* lines written in it (0-3) */
#define x033_apply_exp      CALLF(0x06078024, s16 *, (s32))        /* X033 (file 0x1DF at 0x06078000) export 3: pending
                                                                      EXP applied; the level-up's gains or 0 */
#define x003_text_colour    CALLF(0x0603692C, s32, (s32))          /* export 25: the text colour */
#define MW(k)               MEM32(0x0605B2B8 + 4 * (k))            /* the menu's six windows */
#define ICONS(m, k)         MEM32(0x0605C9F0 + 112 * (m) + 28 * (k) + 4)   /* 4 x 4 icon texts (-1 none) */
#define x021_spell_pick     CALLF(0x06068060, s32, (s32, s32 *, s32))   /* X021 export 8: one of a unit's spells
                                                                      (its slot; *level the level), -1 cancelled */
#define x021_item_menu      CALLF(0x06068084, s32, (s32))          /* X021 export 11: use, give, equip, drop */
#define x002_members_stub   CALLF(0x0602A0F0, s32, (s32, s16 *)) /* export 20: characters of a kind (3 in the group
                                                                    and in battle), -1 ended */
#define s1st_dma_copy       CALLF(FN1ST(0x06016E04), void, (u32, u32, s32))   /* (destination, source, bytes) */
#define FILL_BUF            MEM32(0x0605B370)                      /* an 8 KB buffer */
#define FACE_ADDR           ((u32 *)0x0605B374)    /* a character portrait's offset in its file, by (face file, id,
                                                      class tier) */
#define x021_icon_compose   CALLF(0x060680B4, void, (u32, u32, s32))   /* X021 export 15: an icon composed (frame,
                                                                      image, 1 for an empty slot) */
#define PAD_REPEAT          MEM16(0x060214B4)                      /* the buttons pressed or repeating */
#define LIST_REC            ((u32 *)0x0605CBE0)                    /* the 4 icon records (7 words each) */
#define LIST_ITEMS          ((u32 *)0x0605CC50)                    /* their items / spells (low 9 bits) */
#define x002_item_row_stub  CALLF(0x0602A1EC, u8 *, (s32))      /* export 41: an item's 24-byte row */
#define x002_equip          CALLF(0x0602A21C, s32, (s32, s32))   /* export 45: the item in a slot put on */
#define x003_msg_width      CALLF(0x0603695C, s32, (s32))          /* export 29: a message's width */
#define x017_level_marks    CALLF(0x0608803C, s32, (u32, u32, s32, s32, s32, s32))   /* X017 export 5: a spell's
                                                                      level marks (window, icon records, level, x, y,
                                                                      0) */
#define LIST_TOP            MEM32(0x0605B2D4)                      /* the member list's first row shown */
#define LIST_ROW            MEM32(0x0605B2D0)                      /* the cursor's row (0-4) */
#define LIST_NAME(who, y)   do { x002_record_stub(who); x008_name_colour(who); x003_msg_arg_set(who, 1); \
                                 x003_text_at(0x137, MW(0), 10, y); } while (0)
#define x021_item_pick      CALLF(0x0606806C, s32, (s32, s32, s32))   /* X021 export 9: one of a unit's items (its
                                                                      slot), -1 cancelled */
#define x002_deal_add       CALLF(0x0602A258, s32, (s32))        /* export 50: an item to the deals (row flag 0x10) */
#define x002_give_item      CALLF(0x0602A204, s32, (s32, s32))   /* export 43: an item into the first free slot (its
                                                                    slot) */
#define x003_msg_args_clear CALLF(0x06036908, void, (void))        /* export 22: the text arguments cleared */
#define x035_equip_menu     CALLF(0x06088000, s32, (u32, s32, s32))   /* X035, the equip module (file 0x1E0 at 0x06088000)
                                                                      export 0: the slot / use choice (-1 cancel) */
#define x035_item_pick      CALLF(0x0608800C, s32, (u32, s32, s32, s32))   /* its export 1: the item for worn
                                                                      slot k (its carried slot; -1 cancel) */
#define x035_refresh        CALLF(0x06088018, s32, (s32))          /* its export 2 */
#define x035_unequip        CALLF(0x06088024, s32, (s32, s32))     /* its export 3: worn slot k taken off */

ORIG(0x06054608) void x008_wall_draw(s16 *a, s16 *b);
ORIG(0x06054700) s32 x008_near_ends(s16 *a, s16 *b, s32 x, s32 z, u32 r);
ORIG(0x0605477C) s32 x008_wall_hit(u8 *o, s32 *p);
ORIG(0x06054914) s32 x008_walk(u8 *o);
ORIG(0x060551FC) void x008_regions_clear(void);
ORIG(0x06055218) s32 x008_regions_sum(void);
ORIG(0x06055238) s32 x008_cell_ahead(void);
ORIG(0x060552F0) s32 x008_region_note(s32 x, s32 z);
ORIG(0x06055380) s32 x008_field(void);
ORIG(0x060558E4) s32 x008_search(void);
ORIG(0x060559D0) s32 x008_sheet_register(u32 sheet);
ORIG(0x060559E4) void x008_char_sprite(u32 c, s32 async);
ORIG(0x06055A74) void x008_scene_enter(void);
ORIG(0x06055BB4) void x008_guide_task(void);
ORIG(0x06055F30) void x008_place_names(void);
ORIG(0x06055FE8) void x008_statics_place(u32 list, s32 id);
ORIG(0x060561B8) void x008_obj_free(s32 id);
ORIG(0x060561E8) void x008_map_enter(u32 t);
ORIG(0x06056304) s32 x008_object_id_alloc(void);
ORIG(0x06056334) u8 **x008_unit_obj_slot(s32 id);
ORIG(0x06056344) void x008_unit_obj_clear(void);
ORIG(0x06056360) u8 *x008_unit_obj(u32 id);
ORIG(0x0605637C) s16 *x008_static_entry(s32 id);
ORIG(0x060563E4) s32 x008_cond(s32 f);
ORIG(0x06056418) s16 *x008_event_match(s32 k, s32 id);
ORIG(0x060564A8) s16 *x008_event_find(s32 k, s32 id);
ORIG(0x06056558) s16 *x008_talk_ok(s32 id);
ORIG(0x0605656C) s16 *x008_use_event(s32 item);
ORIG(0x06056684) s32 x008_scene_slot5(void);
ORIG(0x060566AC) s32 x008_talk(s32 id);
ORIG(0x060567CC) s32 x008_region2(s32 id);
ORIG(0x060568D4) NO_TABLES void x008_examine(u32 code);
ORIG(0x06056C24) s16 *x008_item_event(s32 unit, s32 slot, s32 worn);
ORIG(0x06056C5C) s32 x008_use_item(s32 unit, s32 slot, s32 worn);
ORIG(0x06056DA8) s32 x008_use_spell(s32 id, s32 b, s32 c, s32 d);
ORIG(0x06056E58) s32 x008_exit(s32 id);
ORIG(0x06056F20) s32 x008_talk_target(s32 u);
ORIG(0x06057034) NO_TABLES s32 x008_field_effect(s32 unit, u32 k, s32 lv);
ORIG(0x060570CC) s32 x008_cure(s32 unit, s32 k, s32 lv);
ORIG(0x06057170) s32 x008_effect_amount(s32 k, s32 lv);
ORIG(0x060571B4) s32 x008_return(s32 unit, s32 k, s32 lv);
ORIG(0x06057210) s32 x008_power_up(s32 unit, s32 k, s32 lv);
ORIG(0x060572C8) s32 x008_move_up(s32 unit, s32 k, s32 lv);
ORIG(0x060573D4) s32 x008_max_up(s32 unit, s32 k, s32 lv);
ORIG(0x0605748C) s32 x008_level_up(s32 unit, s32 k, s32 lv);
ORIG(0x060574EC) void x008_lv_message(s32 msg);
ORIG(0x06057674) s32 x008_field_levelup(s32 unit);
ORIG(0x060578AC) void x008_name_colour(s32 unit);
ORIG(0x060578FC) void x008_wait_abc(void);
ORIG(0x06057930) s32 x008_menu_panels(s32 a, s32 b, s32 u);
ORIG(0x060579E8) void x008_menu_close(void);
ORIG(0x06057AFC) void x008_menu_close_info(void);
ORIG(0x06057B4C) s32 x008_menu_redraw(s32 u, s32 a);
ORIG(0x06057B74) s32 x008_one(void);
ORIG(0x06057B78) s32 x008_magic_menu(void);
ORIG(0x06057D88) s32 x008_item_menu(void);
ORIG(0x06057E30) s32 x008_item_use(void);
ORIG(0x060580F4) s32 x008_item_give(void);
ORIG(0x06058480) s32 x008_item_drop(void);
ORIG(0x060586B0) s32 x008_item_equip(void);
ORIG(0x06058BB0) NO_TABLES s32 x008_list_page(s32 top, u32 page);
ORIG(0x0605907C) s32 x008_info_panel(s32 u, s32 mode);
ORIG(0x06059258) s32 x008_list_panel(s32 u, s32 kind);
ORIG(0x0605932C) s32 x008_portrait_panel(s32 u);
ORIG(0x060593A0) s32 x008_title(s32 msg);
ORIG(0x06059404) s32 x008_prompt(s32 msg);
ORIG(0x0605946C) s32 x008_member_check(s32 u);
ORIG(0x060594D4) s32 x008_member_pick(s32 u, s32 page, s32 a);
ORIG(0x06059910) s32 x008_ailing(s32 u);
ORIG(0x06059940) s32 x008_member_list(s32 start);
ORIG(0x06059A40) s32 x008_who_for_item(s32 u, s32 kind, s32 a);
ORIG(0x06059DE4) s32 x008_equip_ask(s32 unit, s32 item, s32 slot);
ORIG(0x06059F24) s32 x008_icon_new2(s32 list, u32 *rec, u32 src, s32 bank, s32 z);
ORIG(0x0605A00C) s32 x008_icon_remake(u32 *rec, u32 src, s32 z);
ORIG(0x0605A06C) NO_TABLES s32 x008_list_draw(u32 win, s32 *list, s32 x, s32 y, s32 mode);
ORIG(0x0605A1F0) s32 x008_list_cursor(s32 k);
ORIG(0x0605A2C0) s32 x008_icons_free(void);
ORIG(0x0605A2FC) s32 x008_list_input(s32 k);
ORIG(0x0605A3EC) void x008_icon_mark(u8 *dst, u32 v);
ORIG(0x0605A454) s32 x008_item_count(s32 unit, s32 item);
ORIG(0x0605A48C) void x008_value_change(s32 list, s32 b, s32 c, s32 d, s32 e, s32 f);
ORIG(0x0605A50C) s32 x008_zero(void);
ORIG(0x0605A510) s32 x008_icon_show(s32 list, s32 k, s32 x, s32 y, s32 slot);
ORIG(0x0605A5A8) s32 x008_texts_free(void);
ORIG(0x0605A5D8) s32 x008_icons_load(void);
ORIG(0x0605A658) s32 x008_sprite_cmd_set(s32 list, u8 *c, s32 handle, u32 vram, s32 w, s32 h, u32 src, s32 m, s32 v);
ORIG(0x0605A6E4) s32 x008_item_info(s32 unit, s32 kind);
ORIG(0x0605AA54) void x008_window_close(void);
ORIG(0x0605AA80) s32 x008_ask(s32 msg);
ORIG(0x0605AAB4) void x008_map_objects_create(void);
ORIG(0x0605AC40) void x008_object_shake(s32 k);
ORIG(0x0605ACCC) s32 x008_lid_shut(s32 k);
ORIG(0x0605AD30) s32 x008_lid_open(s32 k);
ORIG(0x0605AD84) s32 x008_object_clear92(s32 k);
ORIG(0x0605ADA0) void x008_nothing(void);
ORIG(0x0605ADA4) s32 x008_icon_new(s32 list, u32 *rec, u32 src, s32 unused, s32 z);
ORIG(0x0605AE80) s32 x008_fill_clear(void);
ORIG(0x0605AEA4) void x008_fill_copy(u32 dst);
ORIG(0x0605AEC4) u32 x008_face_file(s32 p);
ORIG(0x0605AEF8) s32 x008_portrait_of(u32 u);
ORIG(0x0605AF48) s32 x008_portrait(s32 win, u32 *rec, u32 p, s32 x, s32 y, s32 mode);

/* a wall drawn as a line (debug): its ends a and b (s16 x, z) on screen through the camera, a VDP1 line command
 * (control 6, mode 0xE8, colour 0xFFFE) at the depth *0x06023A18 + 0x20000. Points C and D are left as the stack
 * holds them (a line doesn't read them) */
ORIG(0x06054608) void x008_wall_draw(s16 *a, s16 *b)
{
    s16 c[16];
    s32 v[3], p[2], q[2];
    c[0] = 6;
    c[1] = 0;
    c[2] = 0xE8;
    c[3] = -2;
    c[4] = 0;
    c[5] = 0;
    c[14] = 0;
    c[15] = 0;
    s1st_15676();
    s1st_9BF8(0x06023AE0, 0x06023AD0, MEMS16(0x06023A1C));
    v[0] = a[0] << 16;
    v[1] = 0;
    v[2] = a[1] << 16;
    s1st_C9F4(v, p);
    v[0] = b[0] << 16;
    v[1] = 0;
    v[2] = b[1] << 16;
    s1st_C9F4(v, q);
    s1st_15650();
    c[6] = p[0];
    c[7] = p[1];
    c[8] = q[0];
    c[9] = q[1];
    s1st_05544(c, MEM32(0x06023A18) + 0x20000);
}

/* 1 when the point (x, z) (16.16) lies within r units of wall end a or b (s16 x, z), else 0 */
ORIG(0x06054700) s32 x008_near_ends(s16 *a, s16 *b, s32 x, s32 z, u32 r)
{
    s32 hit = 0, cx = (s16)(x / 0x10000), cz = (s16)(z / 0x10000), dx, dz;
    dx = a[0] - cx;
    dz = a[1] - cz;
    if ((u32)s1st_isqrt(dx * dx + dz * dz) < r)
        hit = 1;
    dx = b[0] - cx;
    dz = b[1] - cz;
    if ((u32)s1st_isqrt(dx * dx + dz * dz) < r)
        hit = 1;
    return hit;
}

/* export 14: a step of object o to p (x, y, z) against the map's walls (X006 export 7: {points (s16 x, z), walls
 * (u16 end a, u16 end b, s16 angle, a pad), the wall lists (-1 ended) of 16 x 16 cells of 128 units}): the walls of
 * o's cell (+12 x, +20 z), each turned to its own angle; p within 16 units across a wall and between its ends along
 * it, or within 16 of an end (0x06054700), hits it: the wall's angle + 0x10000. None (or no walls): 0. o's own point
 * is turned too and not used */
ORIG(0x0605477C) s32 x008_wall_hit(u8 *o, s32 *p)
{
    u32 *m = x006_walls();
    s32 t0[3], t1[3], t2[3], t3[3], x, z, lo, hi, d, k;
    s16 *l, *a, *b;
    u16 *w;
    if (!m)
        return 0;
    x = MEMS32(o + 12);
    z = MEMS32(o + 20);
    l = ((s16 **)m[2])[((z / 0x800000) & 15) * 16 + ((x / 0x800000) & 15)];
    for (;;) {
        k = *l++;
        if (k == -1)
            return 0;
        w = (u16 *)(m[1] + k * 8);
        a = (s16 *)(m[0] + w[0] * 4);
        b = (s16 *)(m[0] + w[1] * 4);
        s1st_15676();
        s1st_09ADC((s16)w[2]);
        s1st_09BCC(x, 0, z, t0);
        s1st_09BCC(p[0], 0, p[2], t1);
        s1st_09BCC(a[0] << 16, 0, a[1] << 16, t2);
        s1st_09BCC(b[0] << 16, 0, b[1] << 16, t3);
        s1st_15650();
        lo = t2[2];
        hi = t3[2];
        if (lo > hi) {
            lo = t3[2];
            hi = t2[2];
        }
        d = t2[0] - t1[0];
        if (d < 0)
            d = t1[0] - t2[0];
        if (d <= 0x100000 && lo <= t1[2] && t1[2] <= hi)
            break;
        if (x008_near_ends(a, b, p[0], p[2], 16))
            break;
    }
    return (s16)w[2] + 0x10000;
}

/* the leader's step (export 0's field loop, o its object): speed +52 0x80000 (+56 0x30000), its sprite +88's +67
 * set while it tries. The heading: the analog pad's (0x06023AC1, 0x06023A90 about 128, once either is more than 16
 * out; the speed scaled by the stick's reach / 128), else the D-pad's (0x0605B09C, 16 headings by bits 12-15; -1
 * for none: flag 4, no step), turned by the camera's own. The point half a cell (8 units) ahead (v). Unless debug
 * mode's pad bit 4 (walk through walls): each wall of the leader's cell (X006 export 7, as export 14's; a wall with
 * byte +7 k is off while flag 0x200 + k is set; flag 0x130 draws them) that the leader already touches counts
 * (hits), and each that v reaches (8 units) gives a slide heading along it (the wall's angle turned to the side of
 * the heading, 128 further in; 91 at most). Then the heading itself +-60 degrees: the first slide heading within 60
 * degrees whose point ahead no wall blocks is taken; none: flag 1. Then the objects (X005's pool, those with +97):
 * one met at v (0x0600D04C, half their +24 sizes) sets flag 2, and one with +97 bit 2 is pushed 2 units along the
 * heading unless a wall stops it (export 14). Flags 1 or 2 count WALK_BLOCKED on (else it is 0). Any flag: animation 1,
 * no step, the targets +60..+68 cleared (0x80000000), the motion +40..+48 zeroed when a wall was touched, and when
 * blocked the leader turns to the heading by 0x1000 at most a frame. None: animation 2, the leader moves to v, its
 * motion turned to the heading. 0x060552F0 follows either way, then X005 export 26 (the buttons). Returns 1 */
/* (DOOR_B; the owner, 12 Dec 2026: "when within 1 tile of a doorway in exploration mode, press 'B' to enter the doorway
 * instead of having to align. In case of multiple doors, just default to the resulting room with the lower ID") B was
 * pressed (region word 0 = DOOR_B_REQ, x008_walk): of the event map's cells on and around the leader's, the lowest id among the
 * exits (type 1, not the leader's own cell) and the doors: cells of type 2 with an event of kind 2 whose condition
 * holds, that asks for a facing (key bits 8-11: 2, or 3 = walked against, as the towns' and houses' doors are; not one
 * that runs on the step itself or a bell, 1); one that also asks for a side (+2 bit 11: a door opened from both) only
 * from that side.
 * The leader walks there as the player would, first to the middle of its cells (20 frames at most, or until something is
 * in the way), then in the direction the door's event asks for until the walk is blocked as the event wants (30 at
 * most). The leader's script (stopped by the field while it handles a region) does the walking, steered by region word 8
 * (bit 31 | the heading), so walls and people stop it as ever: an exit or a door behind a wall isn't reached. An exit
 * stepped on is taken (word 1). At the door: word 0 the id, for x008_region2, which refuses what the walk noted when the
 * door wasn't reached. Nothing happens while A would talk to someone (x008_door_talks: the owner, 12 Dec 2026, BD1), so B never takes
 * the leader past a person the story keeps at a door, nor when someone stands before it once the leader has lined up. One function,
 * used once: the Saturn's X008 has little room.
 * The marker (16 Dec 2026, inv1 + df1): scenes write their own event ids into word 0 too (S1 X1RINO's 100, Frank's offer at
 * Flagard's HQ; X1JOUSAI 0xFE/0xFF; S2 X1STAIN 0x10-0x1D; S3 X1DLMANT 0x14-0x18 ...: 7 up to 255, for x008_region2), so the
 * marker is 0x10000, a value no scene writes (x008_region2 takes an s16). x008_walk sets it only when word 0 holds no scene's
 * id: it is 0, or the leader's own cell is a type 2 region (x008_region_note has just written that cell's id over anything
 * else, as it does each frame). The field takes only the marker itself for B; any other value goes to x008_region2 as in the
 * original. (Until 16 Dec the marker was 16 and the field took every value over 15 for it: those scenes' events were lost.)
 * During the walk (16 Dec 2026, df2; Frank pushed into his box at Flagard's HQ during a B walk): word 0 is cleared before each
 * frame so that the walk sees the door's id noted that frame. x008_walk puts the id of the type 2 cell x008_region_note noted
 * (noted == 2, as for the marker) into word 8's bits 16-19 (the steering reads bits 0-15 only); after the frame, a value in
 * word 0 other than that id is a scene's: the walk ends and leaves it for x008_region2, as in the original, and the clear
 * when someone stands before the leader applies only to the cell's id. (The cell region_note notes is the one 8 units ahead
 * while the leader moves, not always the leader's own: hence the id from x008_walk, not the cell under the object.) */
#define DOOR_B_REQ 0x10000
static __attribute__((always_inline)) inline s32 x008_door_talks(void)
{
    s32 m = (s16)x008_talk_target(GS[0x100]);
    return m != -1 && x008_talk_ok((s16)m);
}

static __attribute__((always_inline)) inline void x008_door_go(u32 *r)
{
    u8 *o = UNIT_OBJ[GS[0x100]];
    s32 x, z, cx, cz, i, j, k, l, c, n, best = 16, dir = 0, mode = 0, mx = 0, mz = 0, x0, x1, z0, z1, d, t;
    s16 *e;
    r[0] = 0;
    if (x008_door_talks())
        return;
    x = MEMS32(o + 12) / 0x10000;
    z = MEMS32(o + 20) / 0x10000;
    cx = x >> 5;
    cz = z >> 5;
    for (j = cz - 1; j <= cz + 1; j++)
        for (i = cx - 1; i <= cx + 1; i++) {
            if ((u32)i > 63 || (u32)j > 63)
                continue;
            c = EVENT_MAP[j * 64 + i];
            n = c & 15;
            k = c & 0xF0;
            if (!n || n >= best || (k != 0x20 && (k != 0x10 || (i == cx && j == cz))))
                continue;
            x0 = x1 = i;
            z0 = z1 = j;
            for (l = j - 2; l <= j + 2; l++)                    /* (the way's cells: those alike within 2) */
                for (t = i - 2; t <= i + 2; t++)
                    if (EVENT_MAP[l * 64 + t] == c) {
                        if (t < x0)
                            x0 = t;
                        if (t > x1)
                            x1 = t;
                        if (l < z0)
                            z0 = l;
                        if (l > z1)
                            z1 = l;
                    }
            x0 = (x0 + x1 + 1) << 4;
            z0 = (z0 + z1 + 1) << 4;
            d = (s16)s1st_atan((z0 - z) << 16, (x0 - x) << 16);
            t = 0;
            if (k == 0x20) {
                for (e = EVENTS; ; e += 6) {
                    if (e[0] == -1)
                        goto next;
                    if ((e[0] & 0xE0F) == 0x202 && (u8)e[1] == n && EVENT_FACING(e[1], d) && x008_cond(e[2]))
                        break;
                }
                d = e[0] & 0xF000;
                t = e[0] & 0x300;
            }
            best = n;
            dir = d;
            mode = t;
            mx = x0;
            mz = z0;
next:;
        }
    if (best == 16)
        return;
    x005_obj_set_script(o, 0x0605B0DC);
    for (t = 0, k = 1; t < 30; t++) {
        d = dir;
        if (k) {
            x = mx - MEMS32(o + 12) / 0x10000;
            z = mz - MEMS32(o + 20) / 0x10000;
            if ((x < 0 ? -x : x) + (z < 0 ? -z : z) <= 8 || t >= 20 || (t > 2 && WALK_BLOCKED))
                k = t = 0;
            else
                d = s1st_atan(z << 16, x << 16);
        }
        r[8] = 0x80000000 | (u16)(d + 0x8000);                  /* (the walk's heading is the facing's opposite) */
        r[0] = 0;
        s1st_frame_wait(1);
        if (r[0] && r[0] != (r[8] >> 16 & 15))                  /* (a scene's id, not the cell's x008_walk noted: kept) */
            goto kept;
        d = (s16)(dir - MEMS16(o + 8));
        if (r[1] || (!k && r[0] == best && (d < 0 ? -d : d) <= 0x1FFF && (mode == 0x200 || (s32)WALK_BLOCKED > 6)))
            break;
    }
    if (!r[1] && x008_door_talks())                             /* (t 30: x008_region2 refuses what it noted) */
        r[0] = 0;
kept:
    r[8] = 0;
    x005_export22(o);
}

ORIG(0x06054914) s32 x008_walk(u8 *o)
{
    s32 v[3], t0[3], t1[3], t2[3], t3[3];
    u8 *e = *(u8 **)(o + 88), *w, *q;
    u32 *m = x006_walls();
    s32 hits = 0, flags = 0, x, y, z, h, ax, az, i, k, n, lo, hi, d, blocked, c, s, noted;
    s16 *l, *l0, *a, *b;
    x = MEMS32(o + 12);
    y = MEMS32(o + 16);
    z = MEMS32(o + 20);
    MEM32(o + 52) = 0x80000;
    MEM32(o + 56) = 0x30000;
    if (e)
        e[67] = 1;
    if (OPT(DOOR_B) && (s32)((u32 *)REGIONS)[8] < 0) {                  /* (x008_door_go steers) */
        h = (s16)((u32 *)REGIONS)[8];
        goto steered;
    }
    if (MEM8(0x06023AC3)) {
        ax = MEM8(0x06023AC1) - 128;
        az = MEM8(0x06023A90) - 128;
        if ((ax < 0 ? -ax : ax) > 16 || (az < 0 ? -az : az) > 16) {
            h = (s16)s1st_atan(az, -ax);
            MEM32(o + 52) = (u32)(MEM32(o + 52) * s1st_isqrt(ax * ax + az * az)) >> 7;
            goto turned;
        }
    }
    h = (s16)MEM32(0x0605B09C + ((PAD_HELD >> 10) & 0x3C));
    if (h == -1) {
        flags = 4;
        goto end;
    }
turned:
    h = (s16)(s1st_atan(MEMS32(CAM_TARGET + 8) - MEMS32(CAM_POS + 8), MEMS32(CAM_TARGET) - MEMS32(CAM_POS)) + h);
steered:
    flags = 0;
    s1st_15676();
    s1st_055BC(x, y, z);
    s1st_09ADC(h);
    s1st_09BCC(0, 0, -0x80000, v);
    s1st_15650();
    if (DEBUG_ONLY(MEM8(0x06023A1E)) && DK_KEY(CFG_F_DK_WALK, PAD_HELD, 16))
        goto end;
    if (!m)
        goto objects;
    l = l0 = ((s16 **)m[2])[((z / 0x800000) & 15) * 16 + ((x / 0x800000) & 15)];
    n = 0;
    for (;;) {
        k = *l++;
        if (k == -1)
            break;
        w = (u8 *)m[1] + k * 8;
        if ((s8)w[7] && x002_flag_stub((s8)w[7] + 0x200))
            continue;
        a = (s16 *)(m[0] + MEM16(w) * 4);
        b = (s16 *)(m[0] + MEM16(w + 2) * 4);
        if (x002_flag_stub(0x130))
            x008_wall_draw(a, b);
        s1st_15676();
        s1st_09ADC(MEMS16(w + 4));
        s1st_09BCC(x, 0, z, t0);
        s1st_09BCC(v[0], 0, v[2], t1);
        s1st_09BCC(a[0] << 16, 0, a[1] << 16, t2);
        s1st_09BCC(b[0] << 16, 0, b[1] << 16, t3);
        s1st_15650();
        lo = t2[2];
        hi = t3[2];
        if (lo > hi) {
            lo = t3[2];
            hi = t2[2];
        }
        d = t2[0] - t0[0];
        if (d < 0)
            d = t0[0] - t2[0];
        if ((d <= 0x100000 && lo <= t0[2] && t0[2] <= hi) || x008_near_ends(a, b, x, z, 16))
            hits++;
        d = t2[0] - t1[0];
        if (d < 0)
            d = t1[0] - t2[0];
        if ((d > 0x80000 || lo > t1[2] || t1[2] > hi) && !x008_near_ends(a, b, v[0], v[2], 8))
            continue;
        c = (s16)-MEMS16(w + 4);
        d = (s16)(h - c);
        if ((d < 0 ? -d : d) > 0x4000)
            c = (s16)(c + 0x8000);
        if ((s16)(h - c) > 0)
            c = (s16)(c - 128);
        else
            c = (s16)(c + 128);
        SLIDES[n++] = c;
        if (n > 90)
            break;
    }
    if (!n)
        goto objects;
    SLIDES[n++] = h + 0x2AAA;
    SLIDES[n++] = h - 0x2AAA;
    for (i = 0; i < n; i++) {
        c = SLIDES[i];
        d = (s16)(h - c);
        if ((d < 0 ? -d : d) > 0x2AAA)
            continue;
        l = l0;
        s1st_15676();
        s1st_055BC(x, y, z);
        s1st_09ADC(c);
        s1st_09BCC(0, 0, -0x80000, v);
        s1st_15650();
        blocked = 0;
        for (;;) {
            k = *l++;
            if (k == -1)
                break;
            w = (u8 *)m[1] + k * 8;
            if ((s8)w[7] && x002_flag_stub((s8)w[7] + 0x200))
                continue;
            a = (s16 *)(m[0] + MEM16(w) * 4);
            b = (s16 *)(m[0] + MEM16(w + 2) * 4);
            s1st_15676();
            s1st_09ADC(MEMS16(w + 4));
            s1st_09BCC(v[0], 0, v[2], t1);
            s1st_09BCC(a[0] << 16, 0, a[1] << 16, t2);
            s1st_09BCC(b[0] << 16, 0, b[1] << 16, t3);
            s1st_15650();
            lo = t2[2];
            hi = t3[2];
            if (lo > hi) {
                lo = t3[2];
                hi = t2[2];
            }
            d = t2[0] - t1[0];
            if (d < 0)
                d = t1[0] - t2[0];
            if ((d <= 0x80000 && lo <= t1[2] && t1[2] <= hi) || x008_near_ends(a, b, v[0], v[2], 8)) {
                blocked = 1;
                break;
            }
        }
        if (!blocked) {
            h = SLIDES[i];
            goto objects;
        }
    }
    flags |= 1;
objects:
    for (i = 0, q = X005_POOL; i <= X005_OBJ_LAST; i++, q += 116) {
        if (!MEM32(q) || !q[97] || q == o)
            continue;
        if (s1st_0D04C((s32 *)(q + 12), MEMS32(q + 24) / 2, v, MEMS32(o + 24) / 2) < 0)
            continue;
        flags |= 2;
        if (!(q[97] & 2))
            continue;
        s1st_atan(MEMS32(q + 20) - MEMS32(o + 20), MEMS32(q + 12) - MEMS32(o + 12));
        s1st_15676();
        s1st_055BC(MEMS32(q + 12), MEMS32(q + 16), MEMS32(q + 20));
        s1st_09ADC(h);
        s1st_09BCC(0, 0, -0x20000, t0);
        s1st_15650();
        if (!x008_wall_hit(q, t0)) {
            MEM32(q + 12) = t0[0];
            MEM32(q + 16) = t0[1];
            MEM32(q + 20) = t0[2];
            MEM32(q + 60) = 0x80000000;
            MEM32(q + 64) = 0x80000000;
            MEM32(q + 68) = 0x80000000;
        }
    }
end:
    WALK_BLOCKED = flags & 3 ? WALK_BLOCKED + 1 : 0;
    if (flags) {
        x005_obj_set_anim(o, 1);
        if (e)
            e[67] = 0;
        MEM32(o + 60) = 0x80000000;
        MEM32(o + 64) = 0x80000000;
        MEM32(o + 68) = 0x80000000;
        if (hits) {
            MEM32(o + 40) = 0;
            MEM32(o + 44) = 0;
            MEM32(o + 48) = 0;
        }
        if (flags & 3) {
            c = MEMS16(o + 8);
            d = (s16)((u16)h - (c + 0x8000));
            if (d > 0x1000)
                d = 0x1000;
            if (d < -0x1000)
                d = -0x1000;
            MEM16(o + 8) = d + c;
        }
        noted = x008_region_note(MEMS32(o + 12), MEMS32(o + 20));    /* (noted: DOOR_B only) */
    } else {
        x005_obj_set_anim(o, 2);
        x005_obj_move_to(o, v[0], v[1], v[2]);
        noted = x008_region_note(v[0], v[2]);
        s = s1st_sqrtfx(s1st_mulfx(MEMS32(o + 40), MEMS32(o + 40)) + s1st_mulfx(MEMS32(o + 48), MEMS32(o + 48)));
        s1st_15676();
        s1st_09ADC(h);
        s1st_09BCC(0, 0, -s, t0);
        MEM32(o + 40) = t0[0];
        MEM32(o + 48) = t0[2];
        s1st_15650();
    }
    if (OPT(DOOR_B) && noted == 2 && (s32)((u32 *)REGIONS)[8] < 0)
        ((u32 *)REGIONS)[8] |= ((u32 *)REGIONS)[0] << 16;      /* (x008_door_go's walk: the cell's id noted this frame) */
    if (OPT(DOOR_B) && (u16)(PAD_PRESSED & MEM16(GS + 0x106)) && (noted == 2 || !((u32 *)REGIONS)[0])
        && !((u32 *)REGIONS)[1] && !((u32 *)REGIONS)[8])
        ((u32 *)REGIONS)[0] = DOOR_B_REQ;                       /* (x008_door_go, from x008_field; never over a scene's id) */
    x005_export26();
    return 1;
}

/* the regions' 36 bytes cleared */
ORIG(0x060551FC) void x008_regions_clear(void)
{
    u8 *p = REGIONS;
    u32 i;
    for (i = 0; i <= 35; i++)
        p[i] = 0;
}

/* the regions' 36 bytes summed (0: the leader is in none) */
ORIG(0x06055218) s32 x008_regions_sum(void)
{
    u8 *p = REGIONS;
    s32 r = 0;
    u32 i;
    for (i = 0; i <= 35; i++)
        r += *p++;
    return r;
}

/* the event map's cell 2 cells (64 units) ahead of the leader (GS +0x100's object, facing +8); 0 without one */
ORIG(0x06055238) s32 x008_cell_ahead(void)
{
    u8 *o = UNIT_OBJ[GS[0x100]];
    s32 v[3];
    if (!o)
        return 0;
    s1st_15676();
    s1st_055BC(MEMS32(o + 12), MEMS32(o + 16), MEMS32(o + 20));
    s1st_09ADC(MEMS16(o + 8));
    s1st_09BCC(0, 0, 0x200000, v);
    s1st_15650();
    return EVENT_MAP[((v[2] / 0x200000) & 63) * 64 + ((v[0] / 0x200000) & 63)];
}

/* the event map's cell at (x, z) noted in the regions: type 2's id in word 0, type 1's in word 1, type 5's in word 7.
 * Returns the type */
ORIG(0x060552F0) s32 x008_region_note(s32 x, s32 z)
{
    s32 c = EVENT_MAP[((z / 0x200000) & 63) * 64 + ((x / 0x200000) & 63)], t = c >> 4;
    if (t == 2)
        ((u32 *)REGIONS)[0] = c & 15;
    else if (t == 1)
        ((u32 *)REGIONS)[1] = c & 15;
    else if (t == 5)
        ((u32 *)REGIONS)[7] = c & 15;
    return t;
}

/* export 0: the field (X002's main loop runs it for a field scene; it returns the scene's exit). Set-up: the
 * scene's files (X002 export 1 (2)), X005 and the leader's field sprite (export 20, at once then queued), the text
 * system, X006, the regions cleared, the scene's statics list (*0x0605E00C) as the fifth list, the entry
 * (0x06055A74), the actors placed (export 3 with *0x0605E024), the scene's slot 0, the map objects, flag 0x109
 * cleared, the scene's slot 5. Entered on an exit region (word 1): that exit at once. Else file 0xE5 to 0x002D0000
 * and, outside any region, the arrival: a fade (unless flag 0x102), message 0x139 with the leader (GS +16) when flag
 * 0x12F was set (cleared), the place-name banners (export 21).
 * The loop (flag 0x104 set while the leader walks): with no region set, flag 0x104 cleared, the leader's script
 * 0x0605B0DC, and each frame the debug read-out (position, angle, cell) until one is set. Then the regions' words in
 * turn: 0 (type 2, 0x060567CC), 7 (type 5: X002 export 70, the exit's scene prefetched), 1 (an exit, 0x06056E58:
 * its result ends the field), 8 cleared, 3 (A pressed: the one faced, 0x06056F20, talked to when 0x06056558 allows
 * (word 5 = 0x1000 | id), else a search (0x060558E4) into word 6, else the menu), 2 (X021 export 10's menu: 0 search,
 * 1 and 2 0x06057B78 / 0x06057D88 (-1: the menu again), 3 the member list and pages (X017) until cancelled; flag 0x22F
 * set after it ends the field with 62), 5 (talk, 0x060566AC), 6 (0x060568D4), 4 (the options: X018 from file 0x1D4,
 * the debug menu in debug mode, X017 (0x1D3) loaded back). Each handled word is cleared */
ORIG(0x06055380) s32 x008_field(void)
{
    u32 *r;
    u8 *o;
    s32 k, m, n;
    x002_scene_files(2);
    s1st_13814(-1);
    x005_export33();
    x005_export0();
    x005_sheet_register(0x210000);
    x008_char_sprite(GS[0x100], 0);
    x003_export0(0);
    s1st_load_wait();
    s1st_frame_wait(1);
    x006_export0();
    x008_char_sprite(GS[0x100], 1);
    s1st_load_wait();
    x008_regions_clear();
    STATIC_LISTS[4] = MEM32(0x0605E00C);
    x008_scene_enter();
    x008_map_enter(MEM32(0x0605E024));
    SCENE_HOOK(0)();
    x005_export31();
    x008_map_objects_create();
    x002_flag_clear_stub(0x109);
    SCENE_HOOK(5)();
    r = (u32 *)REGIONS;
    if ((k = r[1])) {
        r[1] = 0;
        return k;
    }
    s1st_queue_load(0xE5, 0x002D0000);
    if (!x008_regions_sum()) {
        if (!x002_flag_stub(0x102)) {
            s1st_frame_wait(1);
            s1st_fade_in(115, 30);
        }
        if (x002_flag_stub(0x12F)) {
            x002_flag_clear_stub(0x12F);
            x003_msg_arg_set(MEMS16(GS + 16), 6);
            x003_say(0x139, 0xA0, 88, 0);
        }
        x008_place_names();
    }
    for (;;) {
        x002_flag_set_stub(0x104);
        o = UNIT_OBJ[GS[0x100]];
        if (o)
            x005_export22(o);
        for (;;) {
            if (!x008_regions_sum()) {
                x002_flag_clear_stub(0x104);
                s1st_fade_wait();
                o = UNIT_OBJ[GS[0x100]];
                if (o)
                    x005_obj_set_script(o, 0x0605B0DC);
                do {
                    s1st_debug_number((s16)(MEMS32(o + 12) / 0x10000), 0, 23);
                    s1st_debug_number((s16)(MEMS32(o + 16) / 0x10000), 0, 24);
                    s1st_debug_number((s16)(MEMS32(o + 20) / 0x10000), 0, 25);
                    s1st_debug_value(MEM16(o + 8), 0, 26);
                    s1st_debug_value(EVENT_MAP[MEMS32(o + 20) / 0x200000 * 64 + MEMS32(o + 12) / 0x200000], 0, 27);
                    s1st_frame_wait(1);
                } while (!x008_regions_sum());
                break;
            }
            r = (u32 *)REGIONS;
            if (OPT(DOOR_B) && r[0] == DOOR_B_REQ)
                x008_door_go(r);
            if (r[0]) {
                x008_region2((s16)r[0]);
                ((u32 *)REGIONS)[0] = 0;
            }
            if (((u32 *)REGIONS)[7]) {
                s1st_load_wait();
                x002_prefetch_exit(((u32 *)REGIONS)[7]);
                ((u32 *)REGIONS)[7] = 0;
            }
            if ((k = ((u32 *)REGIONS)[1])) {
                k = x008_exit(k);
                ((u32 *)REGIONS)[1] = 0;
                if (k)
                    return k;
            }
            if (((u32 *)REGIONS)[8])
                ((u32 *)REGIONS)[8] = 0;
            if (((u32 *)REGIONS)[3]) {
                m = (s16)x008_talk_target(GS[0x100]);
                if (m != -1 && x008_talk_ok((s16)m)) {
                    ((u32 *)REGIONS)[5] = m | 0x1000;
                    ((u32 *)REGIONS)[2] = 0;
                } else if ((n = (s16)x008_search())) {
                    ((u32 *)REGIONS)[6] = n;
                    ((u32 *)REGIONS)[2] = 0;
                } else
                    ((u32 *)REGIONS)[2] = 1;
                ((u32 *)REGIONS)[3] = 0;
            }
            if (((u32 *)REGIONS)[2]) {
menu:
                s1st_load_wait();
                m = x021_menu(0);
                if (m != -1) {
                    s1st_load_wait();
                    s1st_load_flush();
                    x002_flag_clear_stub(0x107);
                    if (m == 0) {
                        n = (s16)x008_search();
                        ((u32 *)REGIONS)[6] = n | 0x100;
                    } else if (m == 1) {
                        if (x008_magic_menu() == -1)
                            goto menu;
                    } else if (m == 2) {
                        if (x008_item_menu() == -1)
                            goto menu;
                    } else if (m == 3) {
                        n = GS[0x100];
                        for (;;) {
                            n = x017_list(n);
                            if (n == -1)
                                goto menu;
                            x017_pages(n);
                        }
                    }
                }
                ((u32 *)REGIONS)[2] = 0;
                if (x002_flag_stub(0x22F))
                    return 62;
            }
            if (((u32 *)REGIONS)[5]) {
                s1st_load_wait();
                x008_talk(((u32 *)REGIONS)[5] & 0xFFF);
                ((u32 *)REGIONS)[5] = 0;
            }
            if (((u32 *)REGIONS)[6]) {
                s1st_load_wait();
                x008_examine((s16)((u32 *)REGIONS)[6]);
                ((u32 *)REGIONS)[6] = 0;
            }
            if (((u32 *)REGIONS)[4]) {
                s1st_load_wait();
                s1st_load_flush();
                x002_flag_clear_stub(0x107);
                s1st_queue_load(0x1D4, 0x06088000);
                if (DEBUG_MODE && DK_ON(CFG_F_DK_MENU))
                    x003_debug_menu();
                else {
                    s1st_load_wait();
                    s1st_load_file(0x1D3, 0);
                    x018_options();
                }
                s1st_load_file(0x1D3, 0x06088000);
                ((u32 *)REGIONS)[4] = 0;
            }
        }
    }
}

/* what the leader faces: the event map's cell 2 cells (64 units) ahead (no row or column wrap); a cell of type 3 or
 * 8-11 that 0x060564A8 finds something for (type, id) is returned (type << 4 | id), else 0 */
ORIG(0x060558E4) s32 x008_search(void)
{
    u8 *o = x008_unit_obj(GS[0x100]);
    s32 v[3], c, t, r = 0;
    if (o) {
        s1st_15676();
        s1st_055BC(MEMS32(o + 12), 0, MEMS32(o + 20));
        s1st_09ADC(MEMS16(o + 8));
        s1st_09BCC(0, 0, 0x200000, v);
        s1st_15650();
        c = EVENT_MAP[v[2] / 0x200000 * 64 + v[0] / 0x200000];
        t = c >> 4;
        if ((t == 3 || (u32)(t - 8) <= 1 || (u32)(t - 10) <= 1) && x008_event_find(t, c & 15))
            r = (s16)c;
#if (OPT_HQ_BESTIARY || OPT_S1_HQ_BOOKCASE) && OPT_SCENARIO_BANKS
        else if (t == HQB_CELL_TYPE && ((HQB_BACK_BESTIARY && HQB_NEAR(0x8000, MEMS16(o + 8))) || HQB_NEAR(0, MEMS16(o + 8))))
            r = (s16)c;                         /* the bookcase's back or front (S1's HQ): x008_examine opens the
                                                   Bestiary or S3's records; a side finds nothing (the field menu) */
#endif
    }
    return r;
}

/* a loaded sprite sheet registered (X005 export 9): export 20's load callback */
ORIG(0x060559D0) s32 x008_sheet_register(u32 sheet)
{
    return x005_sheet_register(sheet);
}

/* export 20: character c's (0-59) field sprite sheet loaded to 0x002E8000 from its row of 0x0605B0F4 (28 bytes: id,
 * file, then {sector, size / 16} at +8 + 8 tier for its class tier, X002 export 37; a character not in the 60 rows
 * reads past them): at once (1ST 0x060124DC), or queued (async) with 0x060559D0 registering it once there */
ORIG(0x060559E4) void x008_char_sprite(u32 c, s32 async)
{
    u8 *p;
    s32 i, t;
    if (c > 59)
        return;
    p = (u8 *)0x0605B0F4;
    for (i = 0; *(s16 *)p != c; p += 28)
        if (++i > 59) {
            p += 28;
            break;
        }
    t = x002_class_tier_stub(c) * 8 | 4;
    if (!async)
        s1st_load_part(*(s16 *)(p + 2), 0, *(u16 *)(p + t + 4) * 0x800, *(u16 *)(p + t + 6) << 4);
    else
        s1st_load_cb(*(s16 *)(p + 2), 0x002E8000, *(u16 *)(p + t + 4) * 0x800, *(u16 *)(p + t + 6) << 4, 0x060559D0,
                     0x002E8000);
}

/* the leader's entry into the scene from its list (*0x0605E030, 16 bytes: s16 entry (-1 ended), s16 flag (-1 none),
 * x, y, z, angle, the camera's angle from it, +14 to GS +0x114): the first for GS +18's entry whose flag is set (or
 * has none), else the first, sets GS +28..+36 (<< 16), +40, the camera +0x116 and +0x114. With flag 0x109 set
 * (coming back to the scene) only GS +32 is zeroed */
ORIG(0x06055A74) void x008_scene_enter(void)
{
    s32 e0 = MEMS16(GS + 18), found = 0;
    s16 *r = *(s16 **)0x0605E030;
    if (x002_flag_stub(0x109)) {
        MEM32(GS + 32) = 0;
        return;
    }
    for (; r[0] != -1; r += 8)
        if (r[0] == e0 && (r[1] == -1 || x002_flag_stub(r[1]))) {
            ENTRY_SET(r);
            found = 1;
            break;
        }
    if (!found) {
        r = *(s16 **)0x0605E030;
        ENTRY_SET(r);
    }
}

/* the guide (export 21's frame task): off (its window closed) while flag 0x104 is set. GUIDE_NEXT, or the button
 * GS +0x10E masks once GUIDE_WAIT has run out (10 frames), shows the next of the scene's places: the ones marked -2
 * and those whose flag is set are passed, the end clears it (and GS +0x119 is -1 when the scene has places); a place
 * on an event map id with no cells is passed. Its name (the message) in a window at (0xF0, 0xD0) for 90 frames, GS
 * +0x119 its number. Every other frame, while the leader is more than 31 units from it, an arrow model (0x0605B244,
 * spinning with 1ST's frame count) drawn 2 units to the side of the leader, pointing at it */
ORIG(0x06055BB4) void x008_guide_task(void)
{
    s16 spin = (s16)(MEM32(0x060214CC) << 10);
    u8 *o = x008_unit_obj(GS[0x100]), *e, *cell;
    s32 k, id, sx, sz, n, r, c, dx, dz, a;
    if (x002_flag_stub(0x104)) {
        if (GUIDE_WIN) {
            x003_window_close(GUIDE_WIN);
            GUIDE_WIN = 0;
        }
        return;
    }
    if ((s32)GUIDE_WAIT > 0)
        GUIDE_WAIT--;
    if (GUIDE_NEXT || ((s32)GUIDE_WAIT <= 0 && (u16)(PAD_HELD & MEM16(GS + 0x10E)))) {
        GUIDE_NEXT = 0;
        GUIDE_WAIT = 10;
        for (;;) {
            k = ++GUIDE_K;
            e = GUIDES + k * 12;
            if (MEMS32(e) == -2)
                continue;
            if (MEMS32(e) == -1) {
                GUIDE_K = -1;
                GUIDE_X = -1;
                GUIDE_Z = -1;
                if (GUIDE_WIN) {
                    x003_window_close(GUIDE_WIN);
                    GUIDE_WIN = 0;
                }
                if (MEMS32(GUIDES) != -1)
                    GS[0x119] = GUIDE_K;
                goto arrow;
            }
            if (MEMS16(e + 4) != -1 && x002_flag_stub(MEMS16(e + 4)))
                continue;
            id = MEMS16(e + 6);
            if (id == -1) {
                GUIDE_X = MEMS16(e + 8) << 16;
                GUIDE_Z = MEMS16(e + 10) << 16;
                break;
            }
            sx = sz = n = 0;
            cell = EVENT_MAP;
            for (r = 0; r <= 63; r++)
                for (c = 0; c <= 63; c++)
                    if (*cell++ == id) {
                        sx += 16 + c * 32;
                        sz += 16 + r * 32;
                        n++;
                    }
            if (n) {
                GUIDE_X = s1st_div(sx, n) << 16;
                GUIDE_Z = s1st_div(sz, n) << 16;
                break;
            }
        }
        GS[0x119] = GUIDE_K;
        if (!GUIDE_WIN)
            GUIDE_WIN = x003_window_new(0xF0, 0xD0, 120, 12, 0);
        if (GUIDE_WIN) {
            x003_window_clear(GUIDE_WIN);
            x003_style_reset();
            x003_text_at(MEMS32(e), GUIDE_WIN, 2, -2);
            GUIDE_TIME = 90;
        }
    }
arrow:
    if (GUIDE_TIME) {
        GUIDE_TIME--;
        if ((s32)GUIDE_TIME <= 0 && GUIDE_WIN) {
            x003_window_close(GUIDE_WIN);
            GUIDE_WIN = 0;
        }
    }
    if (++GUIDE_FRAME & 1)
        return;
    if (!o || (s32)GUIDE_X == -1)
        return;
    dx = (s16)((MEMS32(o + 12) - (s32)GUIDE_X) / 0x10000);
    dz = (s16)((MEMS32(o + 20) - (s32)GUIDE_Z) / 0x10000);
    if ((u32)s1st_isqrt(dx * dx + dz * dz) <= 31)
        return;
    a = (s16)s1st_atan(dx, dz);
    s1st_15676();
    s1st_9BF8(CAM_POS, CAM_TARGET, MEMS16(0x06023A1C));
    s1st_055BC(MEMS32(o + 12), MEMS32(o + 16), MEMS32(o + 20));
    s1st_09ADC((s16)(0x8000 - a));
    s1st_055BC(0x200000, -0x100000, 0);
    s1st_09A64(spin);
    s1st_156F0(0x60000, 0x60000, 0x60000);
    s1st_15740(0x0605B244);
    s1st_15650();
}

/* export 21: the guide started (0x06055BB4 as a frame task, priority 0x100): nothing shown; the place GS +0x119 was at
 * (when the scene has that many and it isn't a -2) shown again at once */
ORIG(0x06055F30) void x008_place_names(void)
{
    u32 *p;
    s32 n = 0, i = 0, k;
    GUIDE_X = -1;
    GUIDE_Z = -1;
    GUIDE_WIN = 0;
    GUIDE_TIME = 0;
    GUIDE_K = (s8)GS[0x119];
    for (p = (u32 *)GUIDES; *p != -1; p += 3) {
        n++;
        if (++i > 254)
            break;
    }
    k = GUIDE_K;
    if (k != -1 && n > k && ((u32 *)GUIDES)[k * 3] != -2) {
        GUIDE_NEXT = 1;
        GUIDE_K = k - 1;
    } else {
        GUIDE_NEXT = 0;
        GUIDE_K = -1;
    }
    s1st_task_add(0x06055BB4, 0x100);
}

/* export 2: a list of statics placed (24-byte entries ended by code -1: +0 code, +2 flag (-1 none; bit 12: shown
 * while set, else while clear), +4 script, +8 x, +12 y, +16 z, +20 angle), kept in the first free of 0x06023AA0's
 * four words. Codes 0-59 are the characters themselves; codes up to 0x2705 take ids from id on (to 90, where it
 * stops). Each one's object (its unit's when there is one, moved there; else a new one of code | 0x1000) gets
 * animation 1 (a sprite object's instance +42 1ST 0x060137BC (30)), the angle, the script, its cell (+104, +106) and
 * +97 1 under flag 0x22E, else 3; the unit's entry takes it (0 when none was made). A code above 0x2705 keeps the
 * id before it; as the first entry the original would use whatever its caller left in r14, here 0 */
ORIG(0x06055FE8) void x008_statics_place(u32 list, s32 id)
{
    s16 *e = (s16 *)list;
    s32 i, uid = 0, f, k = 0, s1 = OPT_SCENARIO_BANKS && BANK_LAYER_READY && bank_s1_numbering();
    u8 *o, *sp;
    for (i = 0; i <= 3; i++)
        if (!STATIC_LISTS[i]) {
            STATIC_LISTS[i] = list;
            break;
        }
    if (e[0] == -1) return;
    for (;; e += 12, k++) {
        if (id > 90) return;
        /* S1's placement (S1 X008 0x0605767C) tests an actor's condition before the actor takes an id: one left out
         * takes none, and the layer notes it for the look-up below (SF3X's research: X1BALSA's cutscene moves actor
         * 73, S1's 13th placed) */
        if (s1) {
            f = e[1];
            if (e[0] > 59 && f != -1 && ((f & 0x1000) ? !x002_flag_stub(f & 0xFFF) : x002_flag_stub(f & 0xFFF))) {
                bank_s1_leave_out(i, k, 1);
                goto next;
            }
            bank_s1_leave_out(i, k, 0);
        }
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
        o = x008_unit_obj(uid);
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

/* any id's object (0-191) freed and its entry cleared */
ORIG(0x060561B8) void x008_obj_free(s32 id)
{
    u8 *o = x008_unit_obj(id);
    if (o) {
        x005_obj_free(o);
        UNIT_OBJ[id] = 0;
    }
}

/* export 3: the map's units placed around the leader (GS +0x100): the four words 0x06023AA0 and the unit objects
 * cleared; unless flag 0x103, the leader's entry (0x0605B280: {leader, -1, x, y, z from GS +28, angle GS +40})
 * placed (export 2); then the list t from map id 61; a frame; an object of code 0 following the leader's object
 * (+108; +52 0x80000, +56 0x40000, +93 bit 4, the script 0x0605B260, X005 export 13); X005's angle (0x0603CA20 +2)
 * GS +0x116 + 0x800 (options2a, OPT_MENU_AUTO_ORIENTATE: with Auto Orientate On the Y button's angle, GS +0x114, on
 * the arrival in a new area alone (AO1 "A)", 13 Dec 2026): flag 0x12F, which X002's x002_area sets when the scene row's
 * area (+0) is not the last scene's (a town and its buildings share one; each outdoor field and each battle has its
 * own) and x008_field clears after the place's name; a door within the area keeps the original's entry angle) */
ORIG(0x060561E8) void x008_map_enter(u32 t)
{
    u32 leader = GS[0x100];
    s16 i, *d = (s16 *)0x0605B280;
    u8 *o, *m;
    for (i = 0; i <= 3; i++) ((u32 *)0x06023AA0)[i] = 0;
    x008_unit_obj_clear();
    if (!x002_flag_stub(0x103)) {
        d[0] = leader;
        d[1] = -1;
        *(u32 *)(d + 4) = *(u32 *)(GS + 28);
        *(u32 *)(d + 6) = *(u32 *)(GS + 32);
        *(u32 *)(d + 8) = *(u32 *)(GS + 36);
        d[10] = *(s16 *)(GS + 40);
        x008_statics_place((u32)d, leader);
    }
    x008_statics_place(t, 61);
    s1st_frame_wait(1);
    o = UNIT_OBJ[leader];
    m = x005_obj_create(0, *(s32 *)(o + 12), *(s32 *)(o + 16), *(s32 *)(o + 20));
    *(u8 **)(m + 108) = o;
    *(s32 *)(m + 52) = 0x80000;
    *(s32 *)(m + 56) = 0x40000;
    m[93] |= 16;
    x005_obj_set_script(m, 0x0605B260);
    x005_export13(m);
    if (CFG_ON(AUTO_ORIENTATE) && CFG_V_ORIENTATE && x002_flag_stub(0x12F))
        *(s16 *)(X005_CAMERA + 2) = *(s16 *)(GS + 0x114);
    else
        *(s16 *)(X005_CAMERA + 2) = *(s16 *)(GS + 0x116) + 0x800;
}

/* export 4: a free id for a map object: one past the highest of 61-90 in use (61 when none), -1 when 90 is */
ORIG(0x06056304) s32 x008_object_id_alloc(void)
{
    s32 last = 60, i;
    for (i = 61; i <= 90; i++)
        if (UNIT_OBJ[i]) last = i;
    last++;
    return last == 91 ? -1 : last;
}

/* export 5: the address of a unit's object entry */
ORIG(0x06056334) u8 **x008_unit_obj_slot(s32 id)
{
    return &UNIT_OBJ[id];
}

/* every unit's object entry cleared */
ORIG(0x06056344) void x008_unit_obj_clear(void)
{
    s1st_clear_words((u32)UNIT_OBJ, 0xC0);
}

/* export 1: a unit's object (ids up to 191), else 0 */
ORIG(0x06056360) u8 *x008_unit_obj(u32 id)
{
    return id <= 0xBF ? UNIT_OBJ[id] : 0;
}

/* a map object's entry (24 bytes) in the statics lists placed (0x06023AA0, 4): a character (id 60 or less) by its
 * code, a scene actor (61 on) by its place among the entries above 60, as export 2 numbered them; 0 for none */
ORIG(0x0605637C) s16 *x008_static_entry(s32 id)
{
    s32 i, next = 61, k, s1 = OPT_SCENARIO_BANKS && BANK_LAYER_READY && bank_s1_numbering();
    s16 *e = 0;
    for (i = 0; i <= 3; i++) {
        e = (s16 *)STATIC_LISTS[i];
        if (!e)
            continue;
        if (id <= 60) {
            for (; e[0] != -1; e += 12)
                if (e[0] == id)
                    goto found;
        } else {
            for (k = 0; e[0] != -1; e += 12, k++)
                if (e[0] > 60) {
                    if (s1 && bank_s1_left_out(i, k)) continue;   /* S1: an actor left out has no id */
                    if (next == id)
                        goto found;
                    next++;
                }
        }
    }
found:
    if (!e || e[0] == -1)
        return 0;
    return e;
}

/* an event's condition: -1 always, 0x1000 | f while flag f is set, f while it is clear */
ORIG(0x060563E4) s32 x008_cond(s32 f)
{
    if (f == -1)
        return 1;
    if (f & 0x1000)
        return x002_flag_stub(f);
    return !x002_flag_stub(f);
}

/* the scene's event of kind k for id (low nibble of the key, low byte of +2), facing as it asks (the leader's angle
 * against bits 12-15 of +2 when bit 11 is set); 0 for none */
ORIG(0x06056418) s16 *x008_event_match(s32 k, s32 id)
{
    s16 *e = EVENTS;
    s32 a = MEMS16(x008_unit_obj(GS[0x100]) + 8);
    for (; e[0] != -1; e += 6)
        if ((e[0] & 15) == k && EVENT_FACING(e[1], a) && (u8)e[1] == id)
            return e;
    return 0;
}

/* the same, the first whose condition (+4, 0x060563E4) holds */
ORIG(0x060564A8) s16 *x008_event_find(s32 k, s32 id)
{
    s16 *e = EVENTS;
    s32 a = MEMS16(x008_unit_obj(GS[0x100]) + 8);
    for (; e[0] != -1; e += 6)
        if ((e[0] & 15) == k && EVENT_FACING(e[1], a) && (u8)e[1] == id && x008_cond(e[2]))
            return e;
    return 0;
}

/* actor id has something to say (a talk event, kind 0, whose condition holds) */
ORIG(0x06056558) s16 *x008_talk_ok(s32 id)
{
    return x008_event_find(0, id);
}

/* the event for using item (its low 9 bits; 0 any): kind 4 whose condition holds and facing as it asks, the item in
 * the key's high byte, on the one faced (0x06056F20, key bits 4-7 set) or on the cell ahead when it is of type 4 (its
 * id; another type matches nothing) by +2's low byte; 0 for none */
ORIG(0x0605656C) s16 *x008_use_event(s32 item)
{
    s16 *e = EVENTS;
    s32 a = MEMS16(x008_unit_obj(GS[0x100]) + 8), who = x008_talk_target(GS[0x100]), c, id, w;
    item &= ITEM_ID_MASK;
    c = x008_cell_ahead();
    id = c & 15;
    if (c >> 4 != 4)
        id = 9999;
    for (; e[0] != -1; e += 6) {
        if ((e[0] & 15) != 4 || !x008_cond(e[2]))
            continue;
        w = e[1];
        if (!EVENT_FACING(w, a))
            continue;
        if (item && (u16)e[0] >> 8 != item)
            continue;
        if ((u8)w == (e[0] & 0xF0 ? who : id))
            return e;
    }
    return 0;
}

/* the scene's slot 5 run in cutscene mode (X002 exports 68, 69) */
ORIG(0x06056684) s32 x008_scene_slot5(void)
{
    x002_cutscene_in();
    SCENE_HOOK(5)();
    return x002_cutscene_out();
}

/* actor id talked to: its talk event's +8 a message (up to 0xFFFF; flags 0x138 and 0x137 set, in cutscene mode, its
 * portrait preloaded when it has one, the actor turned to the leader unless its static entry's +22 is above 1 (1:
 * turned back after), X022's say) or a function of the scene called with id. The actor's +99 is 1 meanwhile. -1
 * without an event (or one with 0), else 0 */
ORIG(0x060566AC) s32 x008_talk(s32 id)
{
    s16 *e = x008_talk_ok(id);
    u8 *p = (u8 *)x008_static_entry(id), *o = x022_actor_get(id);
    s32 face = x002_portrait(id), a;
    u32 msg;
    if (!e || !(msg = *(u32 *)(e + 4)))
        return -1;
    o[99] = 1;
    if (msg > 0xFFFF)
        ((void (*)(s32))msg)(id);
    else {
        x002_flag_set_stub(0x138);
        x002_flag_set_stub(0x137);
        x002_cutscene_in();
        if (face != -1) {
            s1st_load_flush();
            x022_portrait_preload(id);
        }
        a = MEMS16(o + 8);
        if (p[22] <= 1)
            x022_face_each_other(id, GS[0x100]);
        SAY_MSG = *(u32 *)(e + 4);
        x022_say(id, 0x80);
        if ((s8)p[22] == 1)
            x022_turn_to(id, (s16)a);
        x002_cutscene_out();
    }
    o[99] = 0;
    return 0;
}

/* a type 2 region stepped on (id): its event of kind 2 (condition holding) runs when its key's bits 8-11 allow: 0
 * always, 1 once the walk has been blocked more than 6 frames, 2 facing within 0x1FFF of the key's bits 12-15, 3
 * both. Its +8: a message (X022's say for no one, in cutscene mode) or a function of the scene. 0 when it ran, else
 * -1 */
ORIG(0x060567CC) s32 x008_region2(s32 id)
{
    s16 *e = x008_event_find(2, id);
    s32 k, go = 0, d;
    u32 s;
    if (!e || !*(u32 *)(e + 4))
        return -1;
    k = e[0] & 0xF00;
    if (k == 0)
        go = 1;
    else if (k == 0x100) {
        if ((s32)WALK_BLOCKED > 6)
            go = 1;
    } else if (k == 0x200 || (k == 0x300 && (s32)WALK_BLOCKED > 6)) {
        d = (s16)((e[0] & 0xFFFFF000) - MEMS16(x008_unit_obj(GS[0x100]) + 8));
        if ((d < 0 ? -d : d) <= 0x1FFF)
            go = 1;
    }
    if (!go)
        return -1;
    s = *(u32 *)(e + 4);
    if (s > 0xFFFF) {
        ((void (*)(void))s)();
        return 0;
    }
    x002_cutscene_in();
    SAY_MSG = *(u32 *)(e + 4);
    x022_say(-1, 0x80);
    x002_cutscene_out();
    return 0;
}

/* code (examined: type << 4 | id; type 0 is 7) handled by its event of that kind (0x06056418, facing as it asks). None:
 * messages 0x8DA, 0x8F9. A message number from the key's bits 4-11 (types 8 and 10: 15, 9: 3, 11: 28) shown first
 * (0x8D5 + n) unless +2 bit 10, and flag 0x141 set for it (else cleared). Then by +8: a function (0x06xxxxxx; called
 * with the leader when the condition holds; with flag 0x141 then 0x8F4 + n), a message (0x03xxxxxx: shown when the
 * condition holds, else 0x91C), else a chest: the condition must hold (else 0x8F4 + n); kind 0x10000 doesn't open
 * for a character leader (0x91A, the object shaken when the key is 19). An object of key 19 opens (export 8); +8
 * 0x02xxxxxx is gold (sound 0x108, message 9, GS +12 kept in 0..999999), else the item in its low half (message
 * 0x913, given by X002 export 44: 0x915 for the leader, 0x916 another, sound 0x108; nobody: 0x917 and the object
 * closed again). The condition's flag is set once taken */
ORIG(0x060568D4) NO_TABLES void x008_examine(u32 code)
{
    u32 leader = GS[0x100], t = (code & 0xF0) >> 4, id = code & 15, w;
    s16 *e;
    s32 cond, n, who;
    u8 *g;
#if (OPT_HQ_BESTIARY || OPT_S1_HQ_BOOKCASE) && OPT_SCENARIO_BANKS
    if (t == HQB_CELL_TYPE) {                   /* the bookcase, as x008_search found it: the back the Bestiary, the
                                                   front S3's records with OPT_S1_HQ_BOOKCASE (hq_bestiary.h) */
        if (HQB_FRONT_RECORDS && HQB_NEAR(0, HQB_LEADER_ANGLE))
            HQB_RECORDS();
        else if (HQB_BACK_BESTIARY || !HQB_FRONT_RECORDS)
            HQB_OPEN();
        return;
    }
#endif
    if (!t)
        t = 7;
    e = x008_event_match(t, id);
    if (!e) {
        x003_say(0x8DA, 0xA0, 0x90, 1);
        x003_say(0x8F9, 0xA0, 0x90, 1);
        return;
    }
    cond = e[2];
    n = ((u32)e[0] >> 4) & 0xFF;
    if (t == 8 || t == 10)
        n = 15;
    else if (t == 9)
        n = 3;
    else if (t == 11)
        n = 28;
    if (!(e[1] & 0x400) && n) {
        x003_say(0x8D5 + n, 0xA0, 0x90, 1);
        x002_flag_set_stub(0x141);
    } else
        x002_flag_clear_stub(0x141);
    w = *(u32 *)(e + 4);
    if ((w & 0xFFF00000) == 0x06000000) {
        if (x008_cond(cond))
            ((void (*)(u32))*(u32 *)(e + 4))(GS[0x100]);
        if (!x002_flag_stub(0x141))
            return;
        x003_say(0x8F4 + n, 0xA0, 0x90, 1);
        return;
    }
    if ((w & 0xFFF00000) == 0x03000000) {
        if (x008_cond(cond))
            x003_say((u16)*(u32 *)(e + 4), 0xA0, 0x90, 1);
        else
            x003_say(0x91C, 0xA0, 0x90, 1);
        return;
    }
    if (!x008_cond(cond)) {
        x003_say(0x8F4 + n, 0xA0, 0x90, 1);
        return;
    }
    if ((*(u32 *)(e + 4) & 0xF0000) == 0x10000 && leader <= 59) {
        if ((e[0] & 0xFFF) == 19)
            x008_object_shake(id);
        x003_msg_arg_set(leader, 1);
        x003_say(0x91A, 0xA0, 0x90, 1);
        return;
    }
    if ((e[0] & 0xFFF) == 19)
        x008_lid_open(id);
    if ((*(u32 *)(e + 4) & 0xFFF00000) == 0x02000000) {
        s1st_sound(0x108);
        x003_msg_arg_set(leader, 1);
        x003_msg_arg_set(*(u32 *)(e + 4) & 0xFFFF, 5);
        x003_say(9, 0xA0, 0x90, 1);
        g = GS;
        MEM32(g + 12) = MEM32(g + 12) + (*(u32 *)(e + 4) & 0xFFFF);
        if (MEMS32(g + 12) < 0)
            MEM32(g + 12) = 0;
        if (MEMS32(GS + 12) > 999999)
            MEM32(GS + 12) = 999999;
    } else {
        x003_msg_arg_set(leader, 1);
        x003_msg_arg_set(*(u32 *)(e + 4) & 0xFFFF, 2);
        x003_say(0x913, 0xA0, 0x90, 1);
        who = x002_give_force(*(u32 *)(e + 4) & 0xFFFF);
        if (who == -1) {
            x003_say(0x917, 0xA0, 0x90, 1);
            if ((e[0] & 0xFFF) == 19)
                x008_lid_shut(id);
            return;
        }
        s1st_sound(0x108);
        x003_msg_arg_set(who, 1);
        x003_msg_arg_set(*(u32 *)(e + 4) & 0xFFFF, 2);
        x003_say(who == GS[0x100] ? 0x915 : 0x916, 0xA0, 0x90, 1);
    }
    if (cond != -1)
        x002_flag_set_stub(cond);
}

/* the use event (0x0605656C) of a unit's item: one worn (+44) or carried (+48) */
ORIG(0x06056C24) s16 *x008_item_event(s32 unit, s32 slot, s32 worn)
{
    u8 *r = x002_record_stub(unit);
    return x008_use_event(ITEM_OF(r, slot, worn));
}

/* a unit's item used in the field: its use event's function (+8) called with (item, unit, slot), flags 0x140 (used
 * up) and 0x142 cleared first; message 0x89D (unit, item) first unless the key's bit 10, 0x8D1 after it when the
 * function set 0x142, and a carried item set 0x140 is removed (X002 export 46). Returns 0. No event (or no function):
 * 0x89D and 0x8D1 through X022 (nothing happens) and -1. The item is shown in debug mode */
ORIG(0x06056C5C) s32 x008_use_item(s32 unit, s32 slot, s32 worn)
{
    u8 *r = x002_record_stub(unit);
    s32 item = ITEM_OF(r, slot, worn), res = -1;
    s16 *e = x008_use_event(item);
    if (e && *(u32 *)(e + 4)) {
        s1st_debug_number(item, 15, 15);
        x002_flag_clear_stub(0x140);
        x002_flag_clear_stub(0x142);
        if (!(e[0] & 0x400)) {
            x003_msg_arg_set(unit, 1);
            x003_msg_arg_set(item, 2);
            x003_say(0x89D, 0xA0, 0xB0, 1);
        }
        ((void (*)(s32, s32, s32)) * (u32 *)(e + 4))(item & ITEM_ID_MASK, unit, slot);
        if (x002_flag_stub(0x142))
            x003_say(0x8D1, 0xA0, 0xB0, 1);
        if (x002_flag_stub(0x140) && !worn)
            x002_item_remove(unit, slot);
        return 0;
    }
    x003_msg_arg_set(unit, 1);
    x003_msg_arg_set(item, 2);
    SAY_MSG = 0x89D;
    x022_say_open(-1, 0x80);
    SAY_MSG = 0x8D1;
    x022_say(-1, 0x80);
    s1st_debug_number(res, 15, 16);
    return res;
}

/* the event of kind 5 for id (0x06056418): when its condition holds its function (+8) is called with (-1, d) in
 * cutscene mode, flag 0x143 cleared first (set: message 0x8D1 after); 0. Otherwise message 0x8D1 (nothing happens)
 * and -1 */
ORIG(0x06056DA8) s32 x008_use_spell(s32 id, s32 b, s32 c, s32 d)
{
    s16 *e = x008_event_match(5, id);
    if (e && *(u32 *)(e + 4) && x008_cond(e[2])) {
        x002_flag_clear_stub(0x143);
        x002_cutscene_in();
        ((void (*)(s32, s32)) * (u32 *)(e + 4))(-1, d);
        if (x002_flag_stub(0x143)) {
            SAY_MSG = 0x8D1;
            x022_say(-1, 0x80);
        }
        x002_cutscene_out();
        return 0;
    }
    SAY_MSG = 0x8D1;
    x022_say(-1, 0x80);
    return -1;
}

/* an exit region stepped on (id): the scene's event of kind 1 for it (facing as it asks) whose condition holds
 * gives its +8 (the exit), sound 0x20C for key 0x101. id itself when no event is for it, 0 when one is but its
 * condition fails */
ORIG(0x06056E58) s32 x008_exit(s32 id)
{
    s16 *e = EVENTS;
    s32 a = MEMS16(x008_unit_obj(GS[0x100]) + 8), r = id;
    for (; e[0] != -1; e += 6) {
        if ((e[0] & 15) != 1 || !EVENT_FACING(e[1], a) || (u8)e[1] != id)
            continue;
        if (x008_cond(e[2])) {
            if (e[0] == 0x101)
                s1st_sound(0x20C);
            return *(s32 *)(e + 4);
        }
        r = 0;
    }
    return r;
}

/* who unit u faces: of the objects 0-91 (u's own apart) within 3 units of height, the nearest under 48 units across
 * (half the distance for one with +97 bit 2), more than 23 away only within 0x2FFF of u's facing; -1 for none */
ORIG(0x06056F20) s32 x008_talk_target(s32 u)
{
    s32 i, best = -1, near = 48, dx, dz, d, a;
    u8 *o = x008_unit_obj(u), *q;
    if (!o)
        return -1;
    for (i = 0; i <= 91; i++) {
        if (i == u)
            continue;
        q = x008_unit_obj(i);
        if (!q)
            continue;
        if (MEMS32(q + 16) - MEMS32(o + 16) >= 0) {
            if (MEMS32(q + 16) - MEMS32(o + 16) > 0x2FFFFF)
                continue;
        } else if (MEMS32(o + 16) - MEMS32(q + 16) > 0x2FFFFF)
            continue;
        dx = (s16)((MEMS32(q + 12) - MEMS32(o + 12)) / 0x10000);
        dz = (s16)((MEMS32(q + 20) - MEMS32(o + 20)) / 0x10000);
        d = s1st_isqrt(dx * dx + dz * dz);
        if (q[97] & 4)
            d /= 2;
        if (d >= near)
            continue;
        a = (s16)s1st_atan(MEMS32(q + 20) - MEMS32(o + 20), MEMS32(q + 12) - MEMS32(o + 12));
        if (d > 23) {
            a = (s16)(a - MEMS16(o + 8));
            if ((a < 0 ? -a : a) > 0x2FFF)
                continue;
        }
        best = i;
        near = d;
    }
    return best;
}

/* a field effect (an item's or a spell's, effect k 20-29) on unit: 20 and 24 0x060570CC, 21 and 25 0x060571B4, 26
 * 0x06057210, 27 0x060572C8, 28 0x060573D4, 29 0x0605748C, each with (unit, k, lv); 22, 23 and the rest: 1 */
ORIG(0x06057034) NO_TABLES s32 x008_field_effect(s32 unit, u32 k, s32 lv)
{
    /* OPT_EXTENDED_SPELLS (phase 4): the effect follows the spell's behaviour id (EXTENDED_SPELLS.md 2.2); the handlers still get the spell's own id,
     * whose row gives the amount (x008_effect_amount) */
    u32 b __attribute__((unused)) = OPT(EXTENDED_SPELLS) ? (u32)SPX_BEH(k) : 0;
#define FEK (OPT(EXTENDED_SPELLS) ? b : k)
    if (FEK == 20 || FEK == 24)
        return x008_cure(unit, k, lv);
    if (FEK == 21 || FEK == 25)
        return x008_return(unit, k, lv);
    if (FEK == 26)
        return x008_power_up(unit, k, lv);
    if (FEK == 27)
        return x008_move_up(unit, k, lv);
    if (FEK == 28)
        return x008_max_up(unit, k, lv);
    if (FEK == 29)
        return x008_level_up(unit, k, lv);
#undef FEK
    return 1;
}

/* the statuses +0xA3 and +0xA2 cured, each with sound 0x20F and message 0x8C6 (unit); 0 when one was, else -1 */
ORIG(0x060570CC) s32 x008_cure(s32 unit, s32 k, s32 lv)
{
    s32 done = 0;
    if (x002_record_stub(unit)[0xA3]) {
        done = 1;
        s1st_sound(0x20F);
        x003_msg_arg_set(unit, 1);
        x003_say(0x8C6, 0xA0, 0x98, 1);
        x002_record_stub(unit)[0xA3] = 0;
    }
    if (x002_record_stub(unit)[0xA2]) {
        done = 1;
        s1st_sound(0x20F);
        x003_msg_arg_set(unit, 1);
        x003_say(0x8C6, 0xA0, 0x98, 1);
        x002_record_stub(unit)[0xA2] = 0;
    }
    return done ? 0 : -1;
}

/* an effect's amount: spell k's level lv value (row +7 + 4 lv) +-1 (two random 0..1) */
ORIG(0x06057170) s32 x008_effect_amount(s32 k, s32 lv)
{
    s32 n = x002_spell_row_stub((s16)k)[lv * 4 + 7], a = s1st_random(2);
    return n + a - s1st_random(2);
}

/* back to the last church (as Egress): flag 0x22F (the field ends with 62); with no place kept (GS +20 or +22 -1)
 * message 0x8D1 and 1 */
ORIG(0x060571B4) s32 x008_return(s32 unit, s32 k, s32 lv)
{
    s32 no = 0;
    if (MEMS16(GS + 20) == -1)
        no = 1;
    if (MEMS16(GS + 22) == -1)
        no = 1;
    if (no) {
        x003_say(0x8D1, 0xA0, 0x98, 1);
        return no;
    }
    x002_flag_set_stub(0x22F);
    return 0;
}

/* attack (lv 0), defence (1) or agility (2) raised by the amount (X002 exports 59-61), sound 0x211, the stats
 * recomputed, message 0x8C7 + lv (unit, amount); 0 */
ORIG(0x06057210) s32 x008_power_up(s32 unit, s32 k, s32 lv)
{
    s32 n;
    x002_record_stub(unit);
    n = x008_effect_amount(k, lv);
    if (lv == 1)
        x002_defence_up(unit, n);
    else if (lv == 0)
        x002_attack_up(unit, n);
    else if (lv == 2)
        x002_agility_up(unit, n);
    s1st_sound(0x211);
    x002_recompute(unit);
    x003_msg_arg_set(unit, 1);
    x003_msg_arg_set(n, 5);
    x003_say(0x8C7 + lv, 0xA0, 0x98, 1);
    return 0;
}

/* move (lv 0, record +23) or luck (+24) raised by the amount up to 9 (X002 exports 62, 63), sound 0x211, recomputed,
 * message 0x8CA + lv; 0. Already 9: 1 */
ORIG(0x060572C8) s32 x008_move_up(s32 unit, s32 k, s32 lv)
{
    u32 v = lv ? x002_record_stub(unit)[24] : x002_record_stub(unit)[23], n;
    n = x002_spell_row_stub((s16)k)[lv * 4 + 7];
    if (v >= 9)
        return 1;
    if (!lv) {
        if (x002_record_stub(unit)[23] + n > 9)
            n = 9 - x002_record_stub(unit)[23];
        x002_move_up(unit, n);
    } else {
        if (x002_record_stub(unit)[24] + n > 9)
            n = 9 - x002_record_stub(unit)[24];
        x002_luck_up(unit, n);
    }
    s1st_sound(0x211);
    x002_recompute(unit);
    x003_msg_arg_set(unit, 1);
    x003_msg_arg_set(n, 5);
    x003_say(0x8CA + lv, 0xA0, 0x98, 1);
    return 0;
}

/* max HP (lv 0; HP +0x82 set to it) or max MP (lv 1; MP +0x84) raised by the amount (X002 exports 57, 58), sound
 * 0x211, message 0x8CC + lv; 0 */
ORIG(0x060573D4) s32 x008_max_up(s32 unit, s32 k, s32 lv)
{
    s32 n = x008_effect_amount(k, lv);
    u8 *r;
    if (lv == 0) {
        r = x002_record_stub(unit);
        MEM16(r + 0x82) = x002_maxhp_add(unit, n);
    } else if (lv == 1) {
        r = x002_record_stub(unit);
        r[0x84] = x002_maxmp_add(unit, n);
    }
    s1st_sound(0x211);
    x003_msg_arg_set(unit, 1);
    x003_msg_arg_set(n, 5);
    x003_say(0x8CC + lv, 0xA0, 0x98, 1);
    return 0;
}

/* a level gained: file 0x1DF to 0x06078000, EXP +0x95 100, the field level-up (export 19), X017 (0x1D3) loaded back;
 * its result */
ORIG(0x0605748C) s32 x008_level_up(s32 unit, s32 k, s32 lv)
{
    s32 r;
    s1st_queue_load(0x1DF, 0x06078000);
    x002_record_stub(unit)[0x95] = 100;
    r = x008_field_levelup(unit);
    s1st_queue_load(0x1D3, 0x06088000);
    s1st_load_wait();
    return r;
}

/* a level-up message in its window (made at (0xA0, 0xAC), 0xE2 x 48, when there is none; none to be had: nothing):
 * lines 1-3 in turn; with 3 written, a wait for a button with the arrow (X003 export 32), then the top line cleared and
 * the rest scrolled up 16 before it goes on the last. Then the message speed's pause (0x0605B2B4..B7 by GS +0xFC),
 * cut short by a button */
ORIG(0x060574EC) void x008_lv_message(s32 msg)
{
    s32 n, i;
    u32 c = 0;
    if (!LV_WIN) {
        LV_WIN = x003_window_new(0xA0, 0xAC, 0xE2, 48, 0);
        if (!LV_WIN)
            return;
        LV_LINE = 0;
    }
    x003_style_reset();
    if (LV_LINE == 3) {
        c = x003_export32(LV_WIN, 1, 0x4000, 0, 0);
        x003_export33(c, 0, 33, 6);
        do {
            s1st_frame_wait(1);
            s1st_11560();
        } while (!PAD_PRESSED);
        x003_export8(LV_WIN, 0, 0, 0xFA, 16);
        s1st_frame_wait(5);
        x003_export9(LV_WIN, 0, 16, 0xFA, 48, 0, -16);
        s1st_frame_wait(1);
        x003_text_at(msg, LV_WIN, 0, 32);
        x003_export34(c);
    } else if (LV_LINE == 2) {
        x003_text_at(msg, LV_WIN, 0, 32);
        LV_LINE = 3;
    } else if (LV_LINE == 1) {
        x003_text_at(msg, LV_WIN, 0, 16);
        LV_LINE = 2;
    } else {
        x003_text_at(msg, LV_WIN, 0, 0);
        LV_LINE = 1;
    }
    n = GS[0xFC];
    if (CFG_ON(INSTANT_TEXT) && n == 4)
        n = 3;                                      /* (options2a) Instant: Fastest's wait, not Slow's (4 & 3) */
    n = ((s8 *)0x0605B2B7)[-(n & 3)];
    for (i = 0; i < n; i++) {
        s1st_frame_wait(1);
        s1st_11560();
        if (PAD_PRESSED)
            break;
    }
}

/* export 19: a unit's pending EXP applied with the field's level-up messages (X033 must be at 0x06078000): message
 * speed 3 meanwhile; no level gained: 1. Else sound 0x257, 0x8CE (unit, level), a spell learned or raised (gains +2:
 * the spell slot; 0x8CF new, 0x8D0 a level, from +36/+37 of the slot), then HP (0x8CC; HP set to the new max), MP
 * (0x8CD; MP full), attack (0x8C7), defence (0x8C8), agility (0x8C9) by their gains, a wait for a button, the window
 * closed; 0 */
ORIG(0x06057674) s32 x008_field_levelup(s32 unit)
{
    s32 speed = GS[0xFC], k, r = 0;
    s16 *g;
#if OPT_SPELL_SLOTS
    u8 *rec;
#else
    u8 *rec, *s;
#endif
    GS[0xFC] = 3;
    s1st_load_wait();
    g = x033_apply_exp(unit);
    if (!g) {
        r = 1;
        goto end;
    }
    s1st_sound(0x257);
    rec = x002_record_stub(unit);
    x003_msg_arg_set(unit, 1);
    x003_msg_arg_set(g[0], 5);
    x003_say(0x8CE, 0xA0, 0x98, 1);
    LV_LINE = 0;
    LV_WIN = 0;
    k = g[1];
    if (k != -1) {
#if OPT_SPELL_SLOTS
        /* the gains word's slot (X031 / X033: a personal one), through the accessor */
        if (SS_LV(unit, rec, k) > 1) {
            x003_msg_arg_set(SS_ID(unit, rec, k), 4);
            x003_msg_arg_set(SS_LV(unit, rec, k), 5);
            x008_lv_message(0x8D0);
        } else if (SS_ID(unit, rec, k)) {
            x003_msg_arg_set(SS_ID(unit, rec, k), 4);
            x008_lv_message(0x8CF);
        }
#else
        s = rec + k * 2;
        if (s[37] > 1) {
            x003_msg_arg_set(SPELL_UGET(&s[36]), 4);
            x003_msg_arg_set(rec[g[1] * 2 + 37], 5);
            x008_lv_message(0x8D0);
        } else if (SPELL_UGET(&s[36])) {
            x003_msg_arg_set(SPELL_UGET(&s[36]), 4);
            x008_lv_message(0x8CF);
        }
#endif
    }
    if (g[2]) {
        x003_msg_arg_set(unit, 1);
        x003_msg_arg_set(g[2], 5);
        x008_lv_message(0x8CC);
        MEM16(rec + 0x82) = MEM16(rec + 16);
    }
    if (g[3]) {
        x003_msg_arg_set(unit, 1);
        x003_msg_arg_set(g[3], 5);
        x008_lv_message(0x8CD);
        rec[0x84] = rec[18];
    }
    if (g[4]) {
        x003_msg_arg_set(unit, 1);
        x003_msg_arg_set(g[4], 5);
        x008_lv_message(0x8C7);
    }
    if (g[5]) {
        x003_msg_arg_set(unit, 1);
        x003_msg_arg_set(g[5], 5);
        x008_lv_message(0x8C8);
    }
    if (g[6]) {
        x003_msg_arg_set(unit, 1);
        x003_msg_arg_set(g[6], 5);
        x008_lv_message(0x8C9);
    }
    do {
        s1st_frame_wait(1);
        s1st_11560();
    } while (!PAD_PRESSED);
    if (LV_WIN) {
        x003_window_close(LV_WIN);
        LV_WIN = 0;
    }
end:
    GS[0xFC] = speed;
    return r;
}

/* a unit's name colour: 3 when down (HP +0x82 0), 5 when 0x06059910 says so, else the default */
ORIG(0x060578AC) void x008_name_colour(s32 unit)
{
    u8 *r = x002_record_stub(unit);
    x003_style_reset();
    if (!MEM16(r + 0x82))
        x003_text_colour(3);
    else if (x008_ailing(unit))
        x003_text_colour(5);
}

/* until A, B or C (0x700) is pressed */
ORIG(0x060578FC) void x008_wait_abc(void)
{
    do {
        s1st_frame_wait(1);
        s1st_11560();
    } while (!(PAD_PRESSED & 0x700));
}

/* the menu's panels for unit u: the 16 icon slots emptied, a frame, then 0x0605907C (u, a), 0x0605932C, 0x06058BB0
 * (u, 0), 0x06059258 (u, a), and the title 0x060593A0 (0x4F for a 1, else b + 0x56); 0 */
ORIG(0x06057930) s32 x008_menu_panels(s32 a, s32 b, s32 u)
{
    s32 m, k;
    for (m = 0; m <= 3; m++)
        for (k = 0; k <= 3; k++)
            ICONS(m, k) = -1;
    s1st_frame_wait(1);
    x008_info_panel(u, a);
    x008_portrait_panel(u);
    x008_list_page(u, 0);
    x008_list_panel(u, a);
    x008_title(a == 1 ? 0x4F : b + 0x56);
    return 0;
}

/* the menu closed: its windows (with their sound; the third's 0x0605A2C0 after it, the second's text handle
 * *0x0605CBC4 freed), the icon texts freed, a frame, the window words cleared */
ORIG(0x060579E8) void x008_menu_close(void)
{
    s32 m, k;
    if (MW(0))
        x003_window_close_se((void *)MW(0));
    if (MW(5))
        x003_window_close_se((void *)MW(5));
    if (MW(4))
        x003_window_close_se((void *)MW(4));
    if (MW(3))
        x003_window_close_se((void *)MW(3));
    if (MW(2)) {
        x003_window_close_se((void *)MW(2));
        x008_icons_free();
    }
    if (MW(1)) {
        s1st_text_free(MEM32(0x0605CBC4));
        x003_window_close_se((void *)MW(1));
    }
    for (m = 0; m <= 3; m++)
        for (k = 0; k <= 3; k++)
            if ((s32)ICONS(m, k) != -1) {
                s1st_text_free(ICONS(m, k));
                ICONS(m, k) = -1;
            }
    s1st_frame_wait(1);
    MW(0) = 0;
    MW(1) = 0;
    MW(2) = 0;
    MW(3) = 0;
    MW(4) = 0;
    MW(5) = 0;
}

/* the menu's sixth and third windows closed (the third with 0x0605A2C0 a frame after) */
ORIG(0x06057AFC) void x008_menu_close_info(void)
{
    if (MW(5)) {
        x003_window_close_se((void *)MW(5));
        MW(5) = 0;
    }
    if (MW(2)) {
        x003_window_close_se((void *)MW(2));
        s1st_frame_wait(1);
        x008_icons_free();
        MW(2) = 0;
    }
}

/* panels 0x0605907C and 0x06059258 redrawn for (u, a) */
ORIG(0x06057B4C) s32 x008_menu_redraw(s32 u, s32 a)
{
    x008_info_panel(u, a);
    return x008_list_panel(u, a);
}

/* 1 */
ORIG(0x06057B74) s32 x008_one(void)
{
    return 1;
}

/* the field menu's magic (export 0's choice 1), message speed 3 meanwhile: X021's icons (*0x0606800C) to
 * 0x060BE000; the caster picked among the members with spells (0x060594D4, from the leader; cancelled: the menu
 * closed, -1); a spell (X021 export 8, cancelled: another caster); one the field can't use (row +1 bit 7 clear):
 * 0x959 and a button; a spell on a member (row +0 2): its target picked (cancelled: another spell, the target left -1). Then message 0x8C2
 * (caster, spell) and the field effect (0x06057034: target, spell, level); Egress (21, 25) ends the menu with 0, any
 * other goes back to the caster's panels */
ORIG(0x06057B78) s32 x008_magic_menu(void)
{
    s32 who = GS[0x100], speed = GS[0xFC], lv = 0, target = 0, s, sp, r;
    GS[0xFC] = 3;
    s1st_decompress(MEM32(0x0606800C), 0x060BE000);
again:
    x008_menu_panels(1, 0, who);
caster:
    for (;;) {
        x008_prompt(0x952);
        x008_menu_redraw(who, 1);
        r = x008_member_pick(who, 0, 1);
        if (r == -1) {
            x008_menu_close();
            GS[0xFC] = speed;
            return -1;
        }
        who = r;
        if (SS_ID(who, x002_record_stub(who), 0))     /* (the first slot, as the original: X021's pick refuses a unit without it) */
            break;
    }
    for (;;) {
        x008_menu_close_info();
        x008_prompt(0x953);
        s = x021_spell_pick(who, &lv, 0);
        s1st_frame_wait(1);
        if (s == -1) {
            x008_menu_redraw(who, 1);
            goto caster;
        }
        sp = SS_ID(who, x002_record_stub(who), s);     /* (X021's entry s is slot s) */
        if (!(x002_spell_row_stub((s16)sp)[1] & 0x80)) {
            x008_prompt(0x959);
            x008_wait_abc();
            continue;
        }
        if (*x002_spell_row_stub((s16)sp) == 2) {
            do {
                x008_menu_redraw(who, 1);
                x003_msg_arg_set(sp, 4);
                x008_prompt(0x955);
                r = x008_member_pick(who, 0, 1);
                target = r;
                if (r == -1)
                    break;
            } while (!x008_one());
            if (r == -1) {
                x008_portrait_panel(who);
                continue;
            }
        }
        break;
    }
    x008_menu_close();
    x003_style_reset();
    x003_msg_arg_set(who, 1);
    x003_msg_arg_set(sp, 4);
    x003_say(0x8C2, 0xA0, 0x98, 1);
    x008_field_effect(target, sp, lv);
    if (SPX_BEH(sp) == 21 || SPX_BEH(sp) == 25) {
        GS[0xFC] = speed;
        return 0;
    }
    goto again;
}

/* the field menu's items (export 0's choice 2): X021 export 11's choice: use (0x06057E30; -1 back to the choice,
 * else its result), give (0x060580F4), equip (0x060586B0 with file 0x1E0 at 0x06088000, X017 (0x1D3) back after),
 * drop (0x06058480), each back to the choice; cancelled: -1 */
ORIG(0x06057D88) s32 x008_item_menu(void)
{
    s32 m, r;
    for (;;) {
        s1st_load_wait();
        m = x021_item_menu(0);
        if (m == 0) {
            r = x008_item_use();
            if (r != -1)
                return r;
        } else if (m == 1)
            x008_item_give();
        else if (m == 2) {
            s1st_queue_load(0x1E0, 0x06088000);
            x008_item_equip();
            s1st_load_file(0x1D3, 0x06088000);
        } else if (m == 3)
            x008_item_drop();
        else
            return -1;
    }
}

/* the item menu's use, message speed 3 meanwhile: from the leader's panels, a member with an item (0x936; none: 0x93E
 * and a button), an item (X021 export 9, 0x937; cancelled: another member). An item with a use event goes to it
 * (0x06056C5C, at the saved speed). Else its spell (row +22, level +23 - 1) must work in the field (0x959 and a button
 * otherwise); one on a member asks for the target (0x938; cancelled: the item again). Message 0x89D (member, item),
 * the field effect (0x06057034); used: an item with row +3 bit 2 removed (X002 export 46), else 0x8D1. The menu then
 * starts again from the leader, unless a use event returned 0 (then 0); cancelled at the first member: -1 */
ORIG(0x06057E30) s32 x008_item_use(void)
{
    s32 res = -1, speed = GS[0xFC], who, target, slot, it, sp, lv, flags;
    GS[0xFC] = 3;
top:
    who = GS[0x100];
    x008_menu_panels(0, 0, who);
    s1st_frame_wait(1);
member:
    for (;;) {
        x008_prompt(0x936);
        who = x008_member_pick(who, 0, 0);
        if (who == -1) {
            x008_menu_close();
            GS[0xFC] = speed;
            return -1;
        }
        if (MEM16(x002_record_stub(who) + 48))
            break;
        x008_prompt(0x93E);
        x008_wait_abc();
    }
    x008_menu_close_info();
    for (;;) {
        target = who;
        x008_prompt(0x937);
        slot = x021_item_pick(who, 0, 0);
        s1st_frame_wait(1);
        if (slot == -1) {
            x008_menu_redraw(who, 0);
            goto member;
        }
        it = MEM16(x002_record_stub(who) + 48 + slot * 2) & ITEM_ID_MASK;
        flags = x002_item_row_stub(it)[3];
        if (x008_item_event(who, slot, 0)) {
            x008_menu_close();
            GS[0xFC] = speed;
            res = x008_use_item(who, slot, 0);
            GS[0xFC] = 3;
            goto check;
        }
        sp = SPELL_ITEM(x002_item_row_stub(it), it);
        lv = x002_item_row_stub(it)[23] - 1;
        if (!(x002_spell_row_stub((s16)sp)[1] & 0x80)) {
            x008_prompt(0x959);
            x008_wait_abc();
            continue;
        }
        for (;;) {
            if (*x002_spell_row_stub((s16)sp) != 2)
                goto use;
            x008_menu_redraw(target, 0);
            x003_msg_arg_set(it, 2);
            x008_prompt(0x938);
            target = x008_member_pick(target, 0, 0);
            if (target == -1)
                break;
            if (x008_one())
                goto use;
        }
        x008_portrait_panel(who);
        x008_menu_close_info();
    }
use:
    x008_menu_close();
    x003_style_reset();
    x003_msg_arg_set(who, 1);
    x003_msg_arg_set(it, 2);
    x003_say(0x89D, 0xA0, 0x98, 1);
    if (!x008_field_effect(target, sp, lv)) {
        if (flags & 4)
            x002_item_remove(who, slot);
    } else
        x003_say(0x8D1, 0xA0, 0x98, 1);
check:
    if (res)
        goto top;
    GS[0xFC] = speed;
    return 0;
}

/* the item menu's give, message speed 3 meanwhile, round and round from the leader's panels (page 1) until the
 * member pick is cancelled (-1): a member with an item (0x939; none: 0x93E and a button), the item (0x93A; cancelled:
 * another member; a slot holding 0x100: 0x93F, a button, sound 0x202), whom to (export 15 with the item window,
 * 0x93B; cancelled: the item again). To the giver itself: 0x8A0 and the item moved to the end. To one with room
 * (+54 empty): 0x89E, given (X002 export 43) and offered to equip (0x06059DE4). To one with four: one of its items in
 * exchange (0x93C, X021 export 9; cancelled: whom to again; 0x100: sound 0x202), 0x89F, both given and each offered
 * to equip */
ORIG(0x060580F4) s32 x008_item_give(void)
{
    s32 who = GS[0x100], speed = GS[0xFC], slot, raw, it, target, s2, raw2, sa, sb;
    GS[0xFC] = 3;
top:
    x008_menu_panels(0, 1, who);
member:
    for (;;) {
        x008_prompt(0x939);
        who = x008_member_pick(who, 0, 0);
        if (who == -1) {
            x008_menu_close();
            GS[0xFC] = speed;
            return -1;
        }
        if (MEM16(x002_record_stub(who) + 48))
            break;
        x008_prompt(0x93E);
        x008_wait_abc();
    }
item:
    for (;;) {
        x008_menu_close_info();
        x008_prompt(0x93A);
        slot = x021_item_pick(who, 0, 0);
        s1st_frame_wait(1);
        if (slot == -1) {
            x008_menu_redraw(who, 0);
            goto member;
        }
        raw = MEMS16(x002_record_stub(who) + 48 + slot * 2);
        if (raw == 0x100) {
            x008_prompt(0x93F);
            x008_wait_abc();
            s1st_sound(0x202);
            continue;
        }
        x003_window_close_se((void *)MW(0));
        MW(0) = 0;
        break;
    }
pickwho:
    x008_menu_redraw(who, 0);
    it = raw & ITEM_ID_MASK;
    x003_msg_arg_set(it, 2);
    x008_prompt(0x93B);
    x008_item_info(who, it);
    target = x008_who_for_item(who, it, 0);
    x008_window_close();
    x003_window_close_se((void *)MW(0));
    MW(0) = 0;
    if (target == -1) {
        x008_portrait_panel(who);
        x008_member_check(who);
        x008_list_page(LIST_TOP, 0);
        goto item;
    }
    x008_list_page(who, 0);
    x003_msg_args_clear();
    if (target == who) {
        x008_menu_close();
        x003_style_reset();
        x003_msg_arg_set(who, 1);
        x003_msg_arg_set(it, 2);
        x003_say(0x8A0, 0xA0, 0x98, 1);
        x002_item_remove(who, slot);
        x002_give_item(who, raw);
        goto top;
    }
    if (!MEM16(x002_record_stub(target) + 54)) {
        x008_menu_close();
        x003_style_reset();
        x003_msg_arg_set(who, 1);
        x003_msg_arg_set(it, 2);
        x003_msg_arg_set(target, 1);
        x003_say(0x89E, 0xA0, 0x98, 1);
        x002_item_remove(who, slot);
        sb = x002_give_item(target, raw);
        x008_equip_ask(target, raw, sb);
        goto top;
    }
    x008_menu_close_info();
    x008_prompt(0x93C);
    for (;;) {
        s2 = x021_item_pick(target, 0, 0);
        s1st_frame_wait(1);
        if (s2 == -1)
            goto pickwho;
        raw2 = MEMS16(x002_record_stub(target) + 48 + s2 * 2);
        if (raw2 != 0x100)
            break;
        s1st_sound(0x202);
    }
    x008_menu_close();
    x003_style_reset();
    x003_msg_arg_set(who, 1);
    x003_msg_arg_set(raw & ITEM_ID_MASK, 2);
    x003_msg_arg_set(target, 1);
    x003_msg_arg_set(raw2 & ITEM_ID_MASK, 2);
    x003_say(0x89F, 0xA0, 0x98, 1);
    x002_item_remove(who, slot);
    x002_item_remove(target, s2);
    sa = x002_give_item(who, raw2);
    sb = x002_give_item(target, raw);
    x008_equip_ask(target, raw, sb);
    x008_equip_ask(who, raw2, sa);
    goto top;
}

/* the item menu's drop, message speed 3 meanwhile, round and round from the leader's panels (page 3) until the member
 * pick is cancelled (-1): a member with an item (0x940; none: 0x93E and a button), the item (0x941; cancelled: another
 * member); one that can't be dropped (row +3 bit 5 with row +0 zero): 0x942 and a button. Asked (0x943; no: the item
 * again): message 0x8A4 (member, item), the item removed (X002 export 46) and put among the deals (export 50) */
ORIG(0x06058480) s32 x008_item_drop(void)
{
    s32 who = GS[0x100], speed = GS[0xFC], slot, raw, it;
    GS[0xFC] = 3;
    for (;;) {
        x008_menu_panels(0, 3, who);
member:
        for (;;) {
            x008_prompt(0x940);
            who = x008_member_pick(who, 0, 0);
            if (who == -1) {
                x008_menu_close();
                GS[0xFC] = speed;
                return -1;
            }
            if (MEM16(x002_record_stub(who) + 48))
                break;
            x008_prompt(0x93E);
            x008_wait_abc();
        }
        x008_menu_close_info();
        for (;;) {
            x008_prompt(0x941);
            slot = x021_item_pick(who, 0, 0);
            s1st_frame_wait(1);
            if (slot == -1) {
                x008_menu_redraw(who, 0);
                goto member;
            }
            raw = MEMS16(x002_record_stub(who) + 48 + slot * 2);
            it = raw & ITEM_ID_MASK;
            if ((x002_item_row_stub(it)[3] & 32) && !MEM16(x002_item_row_stub(it))) {
                x003_msg_arg_set(it, 2);
                x008_prompt(0x942);
                x008_wait_abc();
                continue;
            }
            x003_window_close_se((void *)MW(3));
            it = raw & ITEM_ID_MASK;
            x003_msg_arg_set(it, 2);
            x003_msg_width(0x943);
            MW(3) = 0;
            x003_msg_arg_set(it, 2);
            if (x008_ask(0x943) == 1)
                continue;
            break;
        }
        s1st_frame_wait(1);
        x008_menu_close();
        x003_style_reset();
        x003_msg_arg_set(who, 1);
        x003_msg_arg_set(it, 2);
        x003_say(0x8A4, 0xA0, 0x98, 1);
        x002_item_remove(who, slot);
        x002_deal_add(it);
    }
}

/* the item menu's equip (X035, the equip module, at 0x06088000), message speed 3 meanwhile, from the leader's panels (page 2):
 * a member (0x944; cancelled: -1), the icons (export 11), then the module's choice (0x945; cancelled: another member):
 * even, worn slot k = choice > 1 changed: a stuck one (row +3 bit 0 or 3) refuses (0x64, a button), else it comes off
 * (module export 3; with nothing carried after: 0x958 and back to the members), then an item for it (0x946, module
 * export 1; cancelled: the choice again; the worn one cursed: 0x951): the "nothing" entry (0xFF) puts the worn one in
 * the bag, any other is put on (X002 export 45; cursed: sound 0x104, 0x8BD). Odd: the worn item k = choice != 1 used,
 * as an item: its use event (looked up with the last carried slot picked, as the original does; message speed written
 * back as it stands) or its spell as a field effect (0x958 when it doesn't work in the field; a target for one on a
 * member, 0x938). Nothing carried at all: 0x959. After each change the panels again from the member */
ORIG(0x060586B0) s32 x008_item_equip(void)
{
    s32 who = GS[0x100], speed = GS[0xFC], m = 0, slot = -1, target = 0, k, raw, sp, lv;
    u8 *r;
    GS[0xFC] = 3;
    s1st_load_wait();
top:
    x008_menu_panels(0, 2, who);
member:
    x008_prompt(0x944);
    who = x008_member_pick(who, 0, 0);
    if (who == -1) {
        x008_menu_close();
        GS[0xFC] = speed;
        return -1;
    }
    x008_menu_close_info();
    x008_icons_load();
choose:
    x008_prompt(0x945);
    m = x035_equip_menu(MW(0), who, m);
    if (m == -1) {
        x008_member_check(who);
        x008_list_page(0, 0);
        x008_menu_redraw(who, 0);
        x008_texts_free();
        goto member;
    }
    if (!(m & 1)) {
        k = m > 1;
        raw = MEM16(x002_record_stub(who) + 44 + k * 2) & ITEM_ID_MASK;
        if ((x002_item_row_stub(raw)[3] & 1) || (x002_item_row_stub(raw)[3] & 8)) {
            x008_prompt(0x64);
            x008_wait_abc();
            goto choose;
        }
        x035_unequip(who, k);
        if (!MEM16(x002_record_stub(who) + 48) && !MEM16(x002_record_stub(who) + 54)) {
            x008_prompt(0x958);
            goto refresh;
        }
    }
    if (!MEM16(x002_record_stub(who) + 48) && !MEM16(x002_record_stub(who) + 54)) {
        x008_prompt(0x959);
refresh:
        x008_wait_abc();
        x008_member_check(who);
        x008_list_page(0, 0);
        x008_menu_redraw(who, 0);
        x008_texts_free();
        x035_refresh(who);
        goto member;
    }
again:
    if (m & 1)
        goto use_worn;
    x008_prompt(0x946);
    k = m > 1;
    slot = x035_item_pick(MW(0), who, k, 0);
    if (slot == -1) {
        x035_refresh(who);
        goto choose;
    }
    if (x002_item_row_stub(MEM16(x002_record_stub(who) + 44 + k * 2) & ITEM_ID_MASK)[3] & 1) {
        x008_prompt(0x951);
        goto again;
    }
    r = x002_record_stub(who);
    raw = MEM16(r + 48 + slot * 2) & ITEM_ID_MASK;
    x035_refresh(who);
    if (raw == 0xFF) {
        x002_give_item(who, MEMS16(r + 44 + k * 2));
        MEM16(r + 44 + k * 2) = 0;
        x002_recompute(who);
        goto done;
    }
    x002_equip(who, slot);
    if (x002_item_row_stub(MEM16(x002_record_stub(who) + 44 + k * 2) & ITEM_ID_MASK)[3] & 1) {
        s1st_sound(0x104);
        x003_style_reset();
        x003_msg_arg_set(who, 1);
        x003_say(0x8BD, 0xA0, 0xAC, 1);
    }
    goto done;
use_worn:
    k = m != 1;
    raw = MEMS16(x002_record_stub(who) + 44 + k * 2);
    x002_item_row_stub(raw);
#if OPT_FIX_EQUIP_USE_ITEM
    if (x008_item_event(who, k, 1)) {
#else
    if (x008_item_event(who, slot, 1)) {
#endif
        x008_menu_close();
#if OPT_FIX_EQUIP_USE_SPEED
        GS[0xFC] = speed;
#else
        GS[0xFC] = GS[0xFC];
#endif
        x008_use_item(who, k, 1);
        GS[0xFC] = 3;
        goto done;
    }
    sp = SPELL_ITEM(x002_item_row_stub(raw), raw);
    lv = x002_item_row_stub(raw)[23] - 1;
    if (!(x002_spell_row_stub((s16)sp)[1] & 0x80)) {
        x008_prompt(0x958);
        x008_wait_abc();
        goto choose;
    }
    for (;;) {
        if (*x002_spell_row_stub((s16)sp) != 2)
            break;
        x008_menu_redraw(target, 0);
        x003_msg_arg_set(raw & ITEM_ID_MASK, 2);
        x008_prompt(0x938);
        target = x008_member_pick(target, 0, 0);
        if (target == -1) {
            x008_portrait_panel(who);
            x008_menu_close_info();
            goto again;
        }
        if (x008_one())
            break;
    }
    x008_menu_close();
    x003_style_reset();
    x003_msg_arg_set(who, 1);
    x003_msg_arg_set(raw & ITEM_ID_MASK, 2);
    x003_say(0x89D, 0xA0, 0x98, 1);
    x008_field_effect(target, sp, lv);
done:
    x008_menu_close();
    goto top;
}

/* the member list's page (the first window, 0xE0 x 89 at (0xC5, 66); kept: cleared): five members from LIST_TOP (the
 * first argument isn't read) with page 0 class (0x19F + class) and level, 1 HP / max HP and MP / max MP, 2 attack,
 * defence, agility and +0x89, 3 +0x88 and EXP; another page only the window; 0 */
ORIG(0x06058BB0) NO_TABLES s32 x008_list_page(s32 top, u32 page)
{
    s16 m[60];
    s32 n, start, rows, i, y, who;
    u8 *r;
    if (!MW(0)) {
        MW(0) = x003_window_new(0xC5, 66, 0xE0, 89, 0);
        if (!MW(0))
            return 0;
    } else
        x003_export8(MW(0), 0, 0, MEMS16(MW(0) + 8), MEMS16(MW(0) + 10));
    n = x002_members_stub(x002_flag_stub(0x22E) ? 0 : 1, m);
    start = LIST_TOP;
    rows = n > 4 ? 5 : n;
    if (page > 3)
        return 0;
    if (page == 0) {
        x003_style_reset();
        x003_text_at(0x8B, MW(0), 10, -4);
        x003_text_at(0x8C, MW(0), 0x60, -4);
#if OPT_FIX_LEVEL_LABEL
        x003_string(0x0605A6E0, MW(0), 0xBA, -4);       /* "LV" on the disc (0x06058B98): the item info's own "L" (FIX_LEVEL_LABEL) */
#else
        x003_string(0x06058B98, MW(0), 0xBA, -4);
#endif
        for (i = 0, y = 14; i < rows; y += 15) {
            who = m[start + i];
            LIST_NAME(who, y);
            i++;
            x003_style_reset();
            x003_text_at(CLS_NAME(x002_record_stub(who)) + 0x19F, MW(0), 0x60, y);
            x003_export28(8);
            x003_number(x002_record_stub(who)[0x13], 2, MW(0), 0xB2, y);
        }
    } else if (page == 1) {
        x003_style_reset();
        x003_text_at(0x8B, MW(0), 10, -4);
        x003_export28(8);
        x003_string(0x06058B9C, MW(0), 0x60, -4);
        for (i = 0, y = 14; i < rows; y += 15) {
            who = m[start + i];
            r = x002_record_stub(who);
            x008_name_colour(who);
            x003_msg_arg_set(who, 1);
            x003_text_at(0x137, MW(0), 10, y);
            i++;
            x003_style_reset();
            x003_export28(8);
            x003_number(MEMS16(r + 0x82), 3, MW(0), 0x50, y);
            x003_string(0x06058BAC, MW(0), 0x70, y);
            x003_number(MEMS16(r + 0x10), 3, MW(0), 0x70, y);
            x003_number(r[0x84], 3, MW(0), 0x90, y);
            x003_string(0x06058BAC, MW(0), 0xB0, y);
            x003_number(r[0x12], 3, MW(0), 0xB0, y);
        }
    } else if (page == 2) {
        x003_style_reset();
        x003_text_at(0x8B, MW(0), 10, -4);
        x003_text_at(0x81, MW(0), 0x4C, -4);
        x003_text_at(0x82, MW(0), 0x6E, -4);
        x003_text_at(0x9F, MW(0), 0x90, -4);
        x003_text_at(0xA2, MW(0), 0xC8, -4);
        for (i = 0, y = 14; i < rows; y += 15) {
            who = m[start + i];
            r = x002_record_stub(who);
            x008_name_colour(who);
            x003_msg_arg_set(who, 1);
            x003_text_at(0x137, MW(0), 10, y);
            i++;
            x003_style_reset();
            x003_export28(8);
            x003_number(r[0x85], 2, MW(0), 0x4A, y);
            x003_number(r[0x86], 2, MW(0), 0x6C, y);
            x003_number(r[0x87], 2, MW(0), 0x94, y);
            x003_number(r[0x89], 2, MW(0), 0xBC, y);
        }
    } else {
        x003_style_reset();
        x003_text_at(0x8B, MW(0), 10, -4);
        x003_text_at(0xA0, MW(0), 0x4C, -4);
        x003_text_at(0xA1, MW(0), 0x94, -4);
        for (i = 0, y = 14; i < rows; y += 15) {
            who = m[start + i];
            r = x002_record_stub(who);
            x008_name_colour(who);
            x003_msg_arg_set(who, 1);
            x003_text_at(0x137, MW(0), 10, y);
            i++;
            x003_style_reset();
            x003_export28(8);
            x003_number(r[0x88], 2, MW(0), 0x4A, y);
            x003_number(r[0x95], 2, MW(0), 0x94, y);
        }
    }
    return 0;
}

/* the menu's info panel (the sixth window, 114 x 92 at (0xFC, 0xAA); kept: cleared to its width): mode 0 the worn items
 * (marked with the string at 0x06059078) and the 4 carried ones by name (message 0x51C + item); else the icon texts
 * freed (a frame for each row) and the 4 spells with their level marks (X017 export 5) and names (0x4D2 + spell); 0
 * (-1 without a window) */
ORIG(0x0605907C) s32 x008_info_panel(s32 u, s32 mode)
{
    s32 i, k, it, y, sp, lv;
    if (!MW(5)) {
        MW(5) = x003_window_new(0xFC, 0xAA, 114, 92, 0);
        if (!MW(5))
            return -1;
    } else
        x003_export8(MW(5), 0, 0, MEMS16(MW(5) + 8), MEMS16(MW(5) + 8));
    x003_style_reset();
    if (!mode) {
        for (i = 0, y = 0; i <= 1; i++, y += 15) {
            it = MEM16(x002_record_stub(u) + 44 + i * 2) & ITEM_ID_MASK;
            if (it) {
                x003_string(0x06059078, MW(5), -2, i * 15);
                x003_text_at(it + BANK_ITEM_NAME_MSG, MW(5), 8, y);
            }
        }
        for (i = 0, y = 32; i <= 3; i++, y += 15) {
            it = MEM16(x002_record_stub(u) + 48 + i * 2) & ITEM_ID_MASK;
            if (it)
                x003_text_at(it + BANK_ITEM_NAME_MSG, MW(5), 8, y);
        }
        return 0;
    }
    for (i = 0; i <= 3; i++) {
        s1st_frame_wait(1);
        for (k = 0; k <= 3; k++)
            if ((s32)ICONS(i, k) != -1) {
                s1st_text_free(ICONS(i, k));
                ICONS(i, k) = -1;
            }
    }
    for (i = 0; i < SS_SHOWN; i++) {
        sp = SS_ID(u, x002_record_stub(u), i);
        lv = SS_LV(u, x002_record_stub(u), i);
        if (sp) {
            x017_level_marks(MW(5), 0x0605C9F0 + 112 * i, lv, 44, 17 + 24 * i, 0);
            x003_text_at(SPELL_MENU_NAME_MSG(sp), MW(5), 6, -2 + 24 * i);
        }
    }
    return 0;
}

/* the menu's item / spell panel (the third window, 80 x 80 at (0x96, 0xC4); made: mode 1, kind 1 2; kept and cleared:
 * 3, kind 1 4): a unit's 4 carried items (kind 0, record +48) or 4 spells (else, +36 every other byte) drawn by
 * 0x0605A06C at (41, 44); 0 */
ORIG(0x06059258) s32 x008_list_panel(s32 u, s32 kind)
{
    s32 l[4], i, mode;
    if (!MW(2)) {
        mode = kind == 1 ? 2 : 1;
        MW(2) = x003_window_new(0x96, 0xC4, 80, 80, 1);
        if (!MW(2))
            return 0;
    } else {
        x003_window_clear(MW(2));
        mode = kind == 1 ? 4 : 3;
    }
    if (!kind)
        for (i = 0; i <= 3; i++)
            l[i] = MEMS16(x002_record_stub(u) + 48 + i * 2);
    else
        for (i = 0; i < SS_SHOWN; i++)
            l[i] = SS_ID(u, x002_record_stub(u), i);
    x008_list_draw(MW(2), l, 41, 44, mode);
    return 0;
}

/* the menu's portrait window (the second, 64 x 64 at (40, 54); made with 0x0605AE80 first, else cleared) with unit u's
 * portrait (0x0605AF48, its handle in 0x0605CBC0; 1 when the window was kept); 0 */
ORIG(0x0605932C) s32 x008_portrait_panel(s32 u)
{
    s32 kept;
    if (!MW(1)) {
        MW(1) = x003_window_new(40, 54, 64, 64, 2);
        if (!MW(1))
            return 0;
        x008_fill_clear();
        kept = 0;
    } else {
        x003_window_clear(MW(1));
        kept = 1;
    }
    x008_portrait(MW(1), (u32 *)0x0605CBC0, u, 32, 32, kept);
    return 0;
}

/* the menu's title line (the fifth window, 64 x 12 at (40, 105)): message msg; 0 */
ORIG(0x060593A0) s32 x008_title(s32 msg)
{
    if (!MW(4)) {
        MW(4) = x003_window_new(40, 105, 64, 12, 0);
        if (!MW(4))
            return 0;
    } else
        x003_window_clear(MW(4));
    x003_style_reset();
    x003_text_at(msg, MW(4), 0, -3);
    return 0;
}

/* the menu's prompt (the fourth window, 0xAE x 12 at (95, 0x82)): message msg; 0 */
ORIG(0x06059404) s32 x008_prompt(s32 msg)
{
    if (!MW(3)) {
        MW(3) = x003_window_new(95, 0x82, 0xAE, 12, 0);
        if (!MW(3))
            return 0;
    } else
        x003_window_clear(MW(3));
    x003_style_reset();
    x003_text_at(msg, MW(3), -2, -2);
    return 0;
}

/* unit u among the members (X002 export 20: kind 0 under flag 0x22E, else 1): their count, -1 when u isn't one; the
 * page words 0x0605B2D0 and 0x0605B2D4 cleared when u is the first */
ORIG(0x0605946C) s32 x008_member_check(s32 u)
{
    s16 m[60];
    s32 n = x002_members_stub(x002_flag_stub(0x22E) ? 0 : 1, m), i = 0;
    while (i < n && m[i] != u)
        i++;
    if (i == n)
        return -1;
    if (!i) {
        MEM32(0x0605B2D0) = 0;
        MEM32(0x0605B2D4) = 0;
    }
    return n;
}

/* a member picked from u on (X002 export 20's list, kind 0 under flag 0x22E, else 1; u not a member: -1): the list
 * page (0x06058BB0, page 0 first), u's portrait and panels (0x0605932C, 0x06057B4C with a) when the cursor isn't on
 * it, the cursor (X003 export 32) and the arrows down (more below) and up (rows above). Up and down move a row (sound
 * 0x200; the list scrolls past rows 0 and 4), left and right turn the page (0-3, wrapping; sound 0x200); a move shows
 * the member's portrait and panels. Cancel (GS +0x106): -1; confirm (+0x104): the member under the cursor; sound
 * 0x201 either way, the cursor and arrows removed */
ORIG(0x060594D4) s32 x008_member_pick(s32 u, s32 page, s32 a)
{
    s16 m[60];
    s32 sel = 0, n, act = 0;
    u32 c, up = 0, dn = 0;
    u16 p;
    n = x002_members_stub(x002_flag_stub(0x22E) ? 0 : 1, m);
    if (x008_member_check(u) == -1)
        return -1;
    x008_list_page(LIST_TOP, 0);
    sel = LIST_TOP + LIST_ROW;
    if (u != m[sel]) {
        x008_portrait_panel(m[sel]);
        x008_menu_redraw(m[sel], a);
    }
    c = x003_export32(MW(0), 0, 0xDC, 15, 0);
    x003_export33(c, 0, LIST_ROW * 15 + 14, 6);
    if (n > (s32)LIST_TOP + 5 && !dn) {
        dn = x003_export32(MW(0), 1, 0x4000, 0, 0);
        x003_export33(dn, -108, 38, 6);
    }
    if ((s32)LIST_TOP > 0 && !up) {
        up = x003_export32(MW(0), 1, 0xC000, 0, 0);
        x003_export33(up, -108, -26, 6);
    }
    for (;;) {
        s1st_11560();
        s1st_frame_wait(1);
        if (act == 1) {
            if ((s32)LIST_ROW == -1) {
                LIST_TOP = LIST_TOP - 1;
                x008_list_page(LIST_TOP, page);
                LIST_ROW = 0;
            } else if (LIST_ROW == 5) {
                LIST_TOP = LIST_TOP + 1;
                x008_list_page(LIST_TOP, page);
                LIST_ROW = 4;
            }
            u = m[sel];
            x008_portrait_panel(u);
            s1st_frame_wait(1);
            x008_menu_redraw(u, a);
            x003_export33(c, 0, LIST_ROW * 15 + 14, 6);
            if (n > (s32)LIST_TOP + 5) {
                if (!dn) {
                    dn = x003_export32(MW(0), 1, 0x4000, 0, 0);
                    x003_export33(dn, -108, 38, 6);
                }
            } else if (dn) {
                x003_export34(dn);
                dn = 0;
            }
            if ((s32)LIST_TOP > 0) {
                if (!up) {
                    up = x003_export32(MW(0), 1, 0xC000, 0, 0);
                    x003_export33(up, -108, -26, 6);
                }
            } else if (up) {
                x003_export34(up);
                up = 0;
            }
            act = 0;
        }
        if (act == 2) {
            if (page < 0)
                page = 3;
            if (page > 3)
                page = 0;
            x008_list_page(LIST_TOP, page);
        }
        p = PAD_REPEAT;
        act = 0;
        if ((u16)(MEM16(GS + 0x106) & p)) {
            s1st_sound(0x201);
            u = -1;
            break;
        }
        if ((u16)(MEM16(GS + 0x104) & p)) {
            s1st_sound(0x201);
            break;
        }
        if (p & 0x1000) {
            s1st_sound(0x200);
            if (sel) {
                LIST_ROW = LIST_ROW - 1;
                act = 1;
                sel--;
            }
        }
        if (PAD_REPEAT & 0x2000) {
            s1st_sound(0x200);
            if (sel < n - 1) {
                LIST_ROW = LIST_ROW + 1;
                act = 1;
                sel++;
            }
        }
        if (PAD_REPEAT & 0x8000) {
            page++;
            s1st_sound(0x200);
            act = 2;
        }
        if (PAD_REPEAT & 0x4000) {
            page--;
            s1st_sound(0x200);
            act = 2;
        }
    }
    x003_export34(c);
    if (dn)
        x003_export34(dn);
    if (up)
        x003_export34(up);
    return u;
}

/* a unit's name shown as ailing: status +0xA6 above 0 or +0xA3 set */
ORIG(0x06059910) s32 x008_ailing(s32 u)
{
    u8 *r = x002_record_stub(u);
    if ((s8)r[0xA6] > 0)
        return 1;
    if (r[0xA3])
        return 1;
    return 0;
}

/* the menu's member list (the first window, 97 x 89 at (0x85, 66)): heading 0x8B, then five members (X002 export 20,
 * kind 0 under flag 0x22E, else 1) from row start, each named (0x137) in its colour (0x060578AC); 0 */
ORIG(0x06059940) s32 x008_member_list(s32 start)
{
    s16 m[60];
    s32 n, rows = 5, i, y, who;
    if (!MW(0)) {
        MW(0) = x003_window_new(0x85, 66, 97, 89, 0);
        if (!MW(0))
            return 0;
    } else
        x003_window_clear(MW(0));
    n = x002_members_stub(x002_flag_stub(0x22E) ? 0 : 1, m);
    if (start > n - 5)
        rows = n - start;
    x003_style_reset();
    x003_text_at(0x8B, MW(0), 10, -4);
    for (i = 0, y = 14; i < rows; i++, y += 15) {
        who = m[start + i];
        x002_record_stub(who);
        x008_name_colour(who);
        x003_msg_arg_set(who, 1);
        x003_text_at(0x137, MW(0), 10, y);
    }
    return 0;
}

/* export 15: a member picked for an item (kind) from u on, as 0x060594D4 but with each member's item window (0x0605A6E4)
 * and its own copy of the list's top and cursor row (the member list 0x06059940 redrawn when it scrolls), no pages;
 * the cursor at 88, the arrows at -46 (the first down arrow at -42). Cancel (GS +0x106 or button 0x80): -1; confirm:
 * the member; u not a member: -1 */
ORIG(0x06059A40) s32 x008_who_for_item(s32 u, s32 kind, s32 a)
{
    s16 m[60];
    s32 n, sel, top, row, moved = 1;
    u32 c, up = 0, dn = 0;
    u16 p;
    n = x002_members_stub(x002_flag_stub(0x22E) ? 0 : 1, m);
    if (x008_member_check(u) == -1)
        return -1;
    sel = LIST_TOP + LIST_ROW;
    top = LIST_TOP;
    row = LIST_ROW;
    x008_member_list(top);
    if (u != m[sel]) {
        x008_portrait_panel(m[sel]);
        x008_menu_redraw(m[sel], a);
        x008_item_info(m[sel], kind);
    }
    c = x003_export32(MW(0), 0, 88, 15, 0);
    x003_export33(c, 0, row * 15 + 14, 6);
    if (n > top + 5 && !dn) {
        dn = x003_export32(MW(0), 1, 0x4000, 0, 0);
        x003_export33(dn, -42, 38, 6);
    }
    for (;;) {
        s1st_11560();
        s1st_frame_wait(1);
        if (moved == 1) {
            if (row == -1) {
                top--;
                row = 0;
                x008_member_list(top);
            } else if (row == 5) {
                top++;
                row = 4;
                x008_member_list(top);
            }
            u = m[sel];
            x008_portrait_panel(u);
            x008_menu_redraw(u, a);
            x008_item_info(u, kind);
            x003_export33(c, 0, row * 15 + 14, 6);
            if (n > top + 5) {
                if (!dn) {
                    dn = x003_export32(MW(0), 1, 0x4000, 0, 0);
                    x003_export33(dn, -46, 38, 6);
                }
            } else if (dn) {
                x003_export34(dn);
                dn = 0;
            }
            if (top > 0) {
                if (!up)
                    up = x003_export32(MW(0), 1, 0xC000, 0, 0);
                x003_export33(up, -46, -26, 6);
            } else if (up) {
                x003_export34(up);
                up = 0;
            }
            moved = 0;
        }
        p = PAD_REPEAT;
        if ((u16)(MEM16(GS + 0x106) & p) || (p & 0x80)) {
            u = -1;
            s1st_sound(0x201);
            break;
        }
        if ((u16)(MEM16(GS + 0x104) & p)) {
            s1st_sound(0x201);
            break;
        }
        if (p & 0x1000) {
            s1st_sound(0x200);
            if (sel) {
                row--;
                moved = 1;
                sel--;
            }
        }
        if (PAD_REPEAT & 0x2000) {
            s1st_sound(0x200);
            if (sel < n - 1) {
                row++;
                moved = 1;
                sel++;
            }
        }
    }
    x003_export34(c);
    if (dn)
        x003_export34(dn);
    if (up)
        x003_export34(up);
    return u;
}

/* item (low 9 bits) in a unit's slot put on, when the unit can wear it and the piece now worn there isn't stuck (row
 * +3 bits 0 and 3): question 0x94D (unit, item; no: 0), X002 export 45, and for a cursed one (row +3 bit 0) sound 0x104
 * and message 0x8BD; 1 when it was put on, else 0 */
ORIG(0x06059DE4) s32 x008_equip_ask(s32 unit, s32 item, s32 slot)
{
    s32 it = item & ITEM_ID_MASK, k = x002_equip_slot(it), worn = MEM16(x002_record_stub(unit) + 44 + k * 2) & ITEM_ID_MASK;
    if (x002_can_equip(unit, it))
        return 0;
    if (x002_item_row_stub(worn)[3] & 1)
        return 0;
    if (x002_item_row_stub(worn)[3] & 8)
        return 0;
    x003_msg_arg_set(unit, 1);
    x003_msg_arg_set(it, 2);
    x003_msg_width(0x94D);
    x003_msg_arg_set(unit, 1);
    x003_msg_arg_set(it, 2);
    if (x008_ask(0x94D) == 1)
        return 0;
    x002_equip(unit, slot);
    if (!(x002_item_row_stub(it)[3] & 1))
        return 1;
    s1st_sound(0x104);
    x003_style_reset();
    x003_msg_arg_set(unit, 1);
    x003_say(0x8BD, 0xA0, 0xAC, 1);
    return 1;
}

/* an icon record made (as 0x0605ADA4, image mode 2, colour 0xA0, bank 0x2000 | bank): its command at (x, y), z (0:
 * 0x10000), linked into the window's list; -1 without a free command, else 0 */
ORIG(0x06059F24) s32 x008_icon_new2(s32 list, u32 *rec, u32 src, s32 bank, s32 z)
{
    u8 *c;
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    c = x003_cmd_new();
    rec[0] = (u32)c;
    if (!c)
        return -1;
    MEM16(c + 8) = rec[3];
    MEM16(rec[0] + 10) = rec[4];
    MEM32(rec[0] + 12) = z ? z : 0x10000;
    c = (u8 *)rec[0];
    MEM16(c + 16) = 2;
    MEM16(c + 20) = 0xA0;
    MEM16(c + 22) = 0x2000 | bank;
    MEM16(c + 26) = ((s32)rec[5] / 8) << 8 | rec[6];
    MEM16(c + 24) = (s32)rec[2] >> 3;
    MEM16(c + 44) = 0;
    MEM16(c + 46) = 0;
    x003_cmd_link(list, (u8 *)rec[0], 2);
    return 0;
}

/* an icon record ({command, handle, layout, ..., +20 w, +24 h}) given a new text handle for the image at src (2, 64
 * bytes a row), the command's +24 the layout >> 3, its +12 z; 0 */
ORIG(0x0605A00C) s32 x008_icon_remake(u32 *rec, u32 src, s32 z)
{
    s1st_text_free(rec[1]);
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    MEM16(rec[0] + 24) = (s32)rec[2] >> 3;
    MEM32(rec[0] + 12) = z;
    return 0;
}

/* the 4 items (modes 1, 3) or spells (2, 4) of list as 24 x 24 icons around (x, y) (above, left, right, below): X021's
 * frame (*0x06068000) to 0x060BE180, each image from ITEM_CG at 0x002D0000 (the offset tables *0x0606803C for items,
 * *0x06068030 + 0x12A48 for spells) composed by X021 export 15 into *0x06068054, a broken item given the broken mark
 * (0x0605A3EC). Modes 1 and 2 make the icons (0x06059F24), 3 and 4 remake them in place (0x0605A00C); 0 */
ORIG(0x0605A06C) NO_TABLES s32 x008_list_draw(u32 win, s32 *list, s32 x, s32 y, s32 mode)
{
    u32 *rec = LIST_REC, *it = LIST_ITEMS, src;
    s32 k;
    rec[3] = x;
    rec[4] = y - 12;
    rec[10] = x - 24;
    rec[11] = y;
    rec[17] = x + 24;
    rec[18] = y;
    rec[24] = x;
    rec[25] = y + 12;
    s1st_decompress(MEM32(0x06068000), 0x060BE180);
    for (k = 0; k <= 3; k++, rec += 7, it++) {
        src = 0;
        *it = list[k] & ITEM_ID_MASK;
        rec[5] = 24;
        rec[6] = 24;
        if (mode == 1 || mode == 3)
            src = ((u32 *)MEM32(0x0606803C))[*it];
        if (mode == 2 || mode == 4)
            src = ((u32 *)SPELL_ICON_TAB(MEM32(0x06068030)))[*it] + 0x12A48;
        s1st_decompress(src + 0x002D0000, 0x060BE480);
        x021_icon_compose(0x060BE180, 0x060BE480, *it == 0);
        if (mode == 1 || mode == 3)
            x008_icon_mark((u8 *)MEM32(0x06068054), (s16)list[k]);
        if (mode == 1 || mode == 2)
            x008_icon_new2(win, rec, MEM32(0x06068054), 0, 0x10000);
        else if (mode == 3 || mode == 4)
            x008_icon_remake(rec, MEM32(0x06068054), 0x10000);
    }
    return 0;
}

/* the icon picked from icon k on: the one under the cursor pulses (z up to 0x15000 and back to 0x10000 in steps of
 * 0x1000), after a move it is set back (meant for the others); 0x0605A2FC moves it. Confirmed: its number;
 * cancelled, or no item at k: -1 */
ORIG(0x0605A1F0) s32 x008_list_cursor(s32 k)
{
    s32 up = 0, r = 0, i;
    u32 *c;
    if (!LIST_ITEMS[k])
        return -1;
    for (;;) {
        c = (u32 *)LIST_REC[k * 7];
        if (!up)
            c[3] += 0x1000;
        if (up == 1)
            c[3] += -0x1000;
        if ((s32)c[3] > 0x14FFF)
            up = 1;
        if ((s32)c[3] <= 0xFFFE)
            up = 0;
        if (r)                                  /* the original indexes by k, not i: the icon under the
                                                   cursor set back three times, the others never */
            for (i = 0; i <= 3; i++)
                if (i != k)
#if OPT_FIX_FOUR_ICON_CURSOR
                    ((u32 *)LIST_REC[i * 7])[3] = 0x10000;
#else
                    ((u32 *)LIST_REC[k * 7])[3] = 0x10000;
#endif
        r = x008_list_input(k);
        if (r > -1) {
            k = r;
            continue;
        }
        if (r == -1)
            return -1;
        return r == -2 ? k : 0;
    }
}

/* a frame, then the four icon texts of 0x0605CBE0 (28 bytes each) freed; 0 */
ORIG(0x0605A2C0) s32 x008_icons_free(void)
{
    s32 i;
    u32 *p = (u32 *)0x0605CBE0;
    s1st_frame_wait(1);
    for (i = 0; i <= 3; i++, p += 7)
        s1st_text_free(p[1]);
    return 0;
}

/* the icon cursor's buttons (each with sound 0x201): GS +0x106's cancel -1, +0x104's confirm -2; up, left, right and
 * down go to icons 0-3 where they hold something; else k */
ORIG(0x0605A2FC) s32 x008_list_input(s32 k)
{
    u16 p;
    s1st_11560();
    p = PAD_REPEAT;
    if ((u16)(MEM16(GS + 0x106) & p)) {
        s1st_sound(0x201);
        return -1;
    }
    if ((u16)(MEM16(GS + 0x104) & p)) {
        s1st_sound(0x201);
        return -2;
    }
    if (p & 0x1000) {
        s1st_sound(0x201);
        if (LIST_ITEMS[0])
            k = 0;
    }
    if (PAD_REPEAT & 0x4000) {
        s1st_sound(0x201);
        if (LIST_ITEMS[1])
            k = 1;
    }
    if (PAD_REPEAT & 0x8000) {
        s1st_sound(0x201);
        if (LIST_ITEMS[2])
            k = 2;
    }
    if (PAD_REPEAT & 0x2000) {
        s1st_sound(0x201);
        if (LIST_ITEMS[3])
            k = 3;
    }
    return k;
}

/* an item's icon at dst (24 bytes a row) given the broken mark when its word v has bit 14 (broken): X021's marks
 * (*0x06068024) unpacked to 0x0605C524 and the second 8 x 8 (the first is the equipped mark) copied in at 0x190 */
ORIG(0x0605A3EC) void x008_icon_mark(u8 *dst, u32 v)
{
    s32 r, c;
    u8 *src = (u8 *)0x0605C524;
#if OPT_BLACKSMITH
    BS_SPARKLE(dst, v, BS_ITEM_CG);             /* a tempered weapon's sparkle top left (blacksmith.h; round 93 BS16) */
#endif
    if (!((v >> 14) & 1))
        return;
    s1st_decompress(MEM32(0x06068024), (u32)src);
    dst += 0x190;
    src += 64;
    for (r = 0; r <= 7; r++) {
        for (c = 0; c <= 7; c++)
            *dst++ = src[r * 8 + c];
        dst += 16;
    }
}

/* how many of a unit's carried items (+0x30, 4 words) are item */
ORIG(0x0605A454) s32 x008_item_count(s32 unit, s32 item)
{
    s16 *it = (s16 *)(x002_record_stub(unit) + 0x30);
    s32 n = 0, k;
    for (k = 0; k <= 3; k++)
        if ((it[k] & ITEM_ID_MASK) == item) n++;
    return n;
}

/* export 9: a value's change shown in a window's list: the new value b (X003 export 19, 3 digits) at x 82 (182 with
 * e == 0), y f + 15 d, and an icon to its right (export 10, slot d): 1 when b is above c, 2 when below; nothing when
 * they are equal */
ORIG(0x0605A48C) void x008_value_change(s32 list, s32 b, s32 c, s32 d, s32 e, s32 f)
{
    s32 k = 0, x = e ? 90 : 190;
    if (b == c) return;
    if (b > c) k = 1;
    else if (b < c) k = 2;
    x003_number(b, 3, list, x - 8, d * 15 + f);
    x008_icon_show(list, k, x, f + 8 + d * 15, d);
}

__attribute__((noipa)) ORIG(0x0605A50C) s32 x008_zero(void)
{
    return 0;
}

/* export 10: icon k (0-3, export 11) at (x, y) in a window's sprite list, its command kept in slot s (0x0605CC70);
 * -1 when X003 has no sprite command free */
ORIG(0x0605A510) s32 x008_icon_show(s32 list, s32 k, s32 x, s32 y, s32 slot)
{
    u8 *c = x003_cmd_new(), **p = &ICON_CMDS[slot];
    *p = c;
    if (!c) return -1;
    *(s16 *)(c + 8) = x;
    *(s16 *)(*p + 10) = y;
    x008_sprite_cmd_set(list, *p, TEXT_HANDLES[k], TEXT_LAYOUT[k], 8, 8, 0x060BF000 + k * 64, 0, 0x10000);
    return 0;
}

/* export 12: the 4 text handles (0x0605CC90) freed; returns 0 */
ORIG(0x0605A5A8) s32 x008_texts_free(void)
{
    s32 k;
    for (k = 0; k <= 3; k++) s1st_text_free(TEXT_HANDLES[k]);
    return 0;
}

/* export 11: the icons loaded: 0x0605B2DC decompressed to 0x060BF000, then four 8 x 8 texts from its 64-byte images
 * (handles 0x0605CC90, layouts 0x0605CC60). Returns 0 */
ORIG(0x0605A5D8) s32 x008_icons_load(void)
{
    s32 i, h;
    s1st_decompress(0x0605B2DC, 0x060BF000);
    for (i = 0; i <= 3; i++) {
        h = s1st_handle_alloc();
        TEXT_HANDLES[i] = h;
        TEXT_LAYOUT[i] = s1st_handle_layout(h, 8, 8, 2, 0x060BF000 + i * 64, 64);
    }
    return 0;
}

/* a sprite command set up for a laid-out text (at vram, w x h) and linked into a list (X003 export 11, priority 2):
 * +12 v (0: 0xFFFF; -1: left as it is), +16 2, +20 0xA0, +22 0x2000 | m, +24 vram / 8, +26 (w / 8) << 8 | h, +44 0,
 * +46 bit 14 set. The handle and source arguments are unused. Returns 0 */
ORIG(0x0605A658) s32 x008_sprite_cmd_set(s32 list, u8 *c, s32 handle, u32 vram, s32 w, s32 h, u32 src, s32 m, s32 v)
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

/* an item kind's info window (0x0605B2D8) for a unit: made when there is none (X003 export 3 (0xFC, 66, 114, 89, 0)
 * and the icons; still none: 0), else cleared (X003 export 8 (0, 0, 0x82, 89)); one of the player's characters (0-59,
 * side +0x97 0) gets its class name (message 0x19F + class) and level ("L", 2 digits). When the unit may equip it (X002
 * export 42): attack, defence, agility, +0x89 and +0x88 (messages 0x9D-0x9F, 0xA2, 0xA0; 3 digits at x 50) and each
 * one's change with it worn (export 9; the item put in its place for a recompute, then put back). Otherwise a reason
 * at (10, 44): not equipment (-1), how many are carried (0x93D, argument kind 5) or none (0x93E); else 0x950 when it
 * could be worn once promoted (class + 32 for the asking), or 0x948. Returns X002 export 42's answer (the promoted
 * one's when that was asked) */
ORIG(0x0605A6E4) s32 x008_item_info(s32 unit, s32 kind)
{
    u32 *w = (u32 *)0x0605B2D8;
    s32 k, e, n, side = 1, a0, d0, g0, s89, s88, old;
    u8 *r;
    k = x002_equip_slot(kind);
    r = x002_record_stub(unit);
    if (!*w) {
        *w = x003_window_new(0xFC, 66, 114, 89, 0);
        x008_icons_load();
        if (!*w) return 0;
    } else
        x003_export8(*w, 0, 0, 0x82, 89);
    if (unit <= 59 && !r[0x97]) side = 0;
    if (!side) {
        x003_text_at(CLS_REC(r) + 0x19F, *w, 2, -4);
        x003_export28(8);
        x003_string(0x0605A6E0, *w, 86, -4);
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
        x008_value_change(*w, r[0x85], a0, 0, 1, 14);
        x008_value_change(*w, r[0x86], d0, 1, 1, 14);
        x008_value_change(*w, r[0x87], g0, 2, 1, 14);
        x008_value_change(*w, r[0x89], s89, 3, 1, 14);
        x008_value_change(*w, r[0x88], s88, 4, 1, 14);
        *(s16 *)(r + 44 + k * 2) = old;
        x002_recompute(unit);
    } else if (e == -1) {
        n = x008_item_count(unit, kind);
        if (n) {
            x003_msg_arg_set(n, 5);
            x003_text_at(0x93D, *w, 10, 44);
        } else
            x003_text_at(0x93E, *w, 10, 44);
    } else if (CLS_GT31(CLS_REC(r)))
        x003_text_at(0x948, *w, 10, 44);
    else {
        CLS_TRY(r);
        e = x002_can_equip(unit, kind);
        CLS_UNDO(r);
        x003_text_at(e ? 0x948 : 0x950, *w, 10, 44);
    }
    x003_style_reset();
    return e;
}

/* the window 0x0605B2D8 closed (X003 export 4) and the texts freed, when it is open */
ORIG(0x0605AA54) void x008_window_close(void)
{
    if (*(void **)0x0605B2D8) {
        x003_window_close_se(*(void **)0x0605B2D8);
        *(void **)0x0605B2D8 = 0;
        x008_texts_free();
    }
}

/* a question: message msg at (160, 152), X011's answer, the message windows closed; returns the answer */
ORIG(0x0605AA80) s32 x008_ask(s32 msg)
{
    s32 r;
    x003_say(msg, 0xA0, 0x98, 1);
    r = x011_answer();
    x003_close_all();
    return r;
}

/* the map objects (0x0605CCA0, 16) made from the event map 0x060B8000: for each cell of kind 3, each of the scene's
 * events (0x0605E00C) of kind 19 (+0 & 0xFFF) and that cell's id (+2) gets an object of code 0 at the cell's centre
 * (+92 4; 7 when +8 & 0xF0000 is 0x10000), facing +0 & 0xF000, +6 0x2800 when the event's flag (+4) is set, X005
 * export 22, its cell (+104, +106), +97 1; the cell's attribute low byte (0x060B6001) cleared, the object kept by
 * id */
ORIG(0x0605AAB4) void x008_map_objects_create(void)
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

/* map object k shaken: for 16 frames its angle +8 moves by the difference of two random values / 16, then is put
 * back */
ORIG(0x0605AC40) void x008_object_shake(s32 k)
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

/* export 7: map object k (a chest) shut: its lid's angle +6 through the 16 values of 0x0605B330 (0x2400 down to
 * 0, a bounce), a frame each, sound 0x20E at the ninth. Returns the last wait's r0 (4 k without the object) */
ORIG(0x0605ACCC) s32 x008_lid_shut(s32 k)
{
    u8 *o = OBJECTS[k];
    s32 i, r = k << 2;
    if (!o) return r;
    for (i = 0; i <= 15; i++) {
        *(s16 *)(o + 6) = ((const s16 *)0x0605B330)[i];
        if (i == 8) s1st_sound(0x20E);
        r = s1st_frame_wait(1);
    }
    return r;
}

/* export 8: map object k (a chest) opened: sound 0x20D, then its lid's angle +6 through the 16 values of 0x0605B350
 * (0x400 up to 0x2800), a frame each. Returns the last wait's r0 (4 k without the object) */
ORIG(0x0605AD30) s32 x008_lid_open(s32 k)
{
    u8 *o = OBJECTS[k];
    s32 i, r = k << 2;
    if (!o) return r;
    s1st_sound(0x20D);
    for (i = 0; i <= 15; i++) {
        *(s16 *)(o + 6) = ((const s16 *)0x0605B350)[i];
        r = s1st_frame_wait(1);
    }
    return r;
}

/* export 6: object k's byte +92 (0x0605CCA0) cleared when it exists; returns 4 k (what the original leaves) */
ORIG(0x0605AD84) s32 x008_object_clear92(s32 k)
{
    u8 *p = OBJECTS[k];
    if (p) p[92] = 0;
    return k << 2;
}

/* nothing: no X008 code calls it (X007's twin is called from its main loop) */
__attribute__((noipa)) ORIG(0x0605ADA0) void x008_nothing(void)
{
}

/* an icon record ({command, handle, layout, x, y, w, h}) made: a text handle for the image at src (1, 64 bytes a
 * row), a sprite command from X003 (none: -1) at (x, y), z (0: 0x10000), mode 2, colour 0xA8, its size (w / 8, h) and
 * address, linked into the window's list at priority 2; 0 */
ORIG(0x0605ADA4) s32 x008_icon_new(s32 list, u32 *rec, u32 src, s32 unused, s32 z)
{
    u8 *c;
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 1, src, 64);
    c = x003_cmd_new();
    rec[0] = (u32)c;
    if (!c)
        return -1;
    MEM16(c + 8) = rec[3];
    MEM16(rec[0] + 10) = rec[4];
    MEM32(rec[0] + 12) = z ? z : 0x10000;
    c = (u8 *)rec[0];
    MEM16(c + 16) = 2;
    MEM16(c + 20) = 0xA8;
    MEM16(c + 22) = 0;
    MEM16(c + 26) = ((s32)rec[5] / 8) << 8 | rec[6];
    MEM16(c + 24) = (s32)rec[2] >> 3;
    MEM16(c + 44) = 0;
    MEM16(c + 46) = 0;
    x003_cmd_link(list, (u8 *)rec[0], 2);
    return 0;
}

/* the 8 KB buffer filled with 0x90009000; 0 */
ORIG(0x0605AE80) s32 x008_fill_clear(void)
{
    u32 *p = (u32 *)FILL_BUF;
    s32 i;
    for (i = 0; i <= 0x7FF; i++)
        *p++ = 0x90009000;
    return 0;
}

/* the 8 KB buffer copied to dst (1ST's DMA copy) */
ORIG(0x0605AEA4) void x008_fill_copy(u32 dst)
{
    s1st_dma_copy(dst, FILL_BUF, 0x2000);
}

/* a portrait's file (0-3 FACE64A-D, 4 FACE64M): a monster's (bit 7) 4, else id / 20, at most 3 */
ORIG(0x0605AEC4) u32 x008_face_file(s32 p)
{
    u32 t;
    if (p & 0x80)
        return 4;
    t = p / 20;
    if (t > 3)
        t = 3;
    return t;
}

/* a unit's portrait: a character (0-59) its own number; a monster its class's (+0x78) group in the list 0x0605C374
 * (s16, groups split by 999, -1 ended) | 0x80; -1 when not listed */
ORIG(0x0605AEF8) s32 x008_portrait_of(u32 u)
{
    s16 *p = (s16 *)0x0605C374;
    s32 n = 0, c, k;
    if (u <= 59)
        return u;
    c = MON_ID(x002_record_stub(u));
#if OPT_WIDE_MONSTER_IDS
    /* the look row's portrait (phase 5; no 999 groups, no -1 end); a type without a row reads the list */
    if (mon_look_portrait((u16)c) != -2) return mon_look_portrait((u16)c);
#endif
    for (;;) {
        k = *p++;
        if (k == -1)
            return -1;
        if (k == c)
            return n | 0x80;
        if (k == 999)
            n++;
    }
}

/* portrait p (0x0605AEF8's: a character's id, or a monster group | 0x80) into a window as a 64 x 64 icon at (x, y):
 * mode 0 makes the icon (0x0605ADA4, from the cleared 8 KB buffer) and queues the load, mode 1 (the icon kept) flushes
 * the queue and waits a frame first; its file FACE64A-D (0xCD-0xD0, by 0x0605AEC4) at the offset 0x0605B374 gives for
 * (file, id, class tier), FACE64M (0xD2) at group x 0x2000; 8 KB read into the buffer, copied to the icon by
 * 0x0605AEA4. Another mode: -1 */
ORIG(0x0605AF48) s32 x008_portrait(s32 win, u32 *rec, u32 p, s32 x, s32 y, s32 mode)
{
    s32 files[5], off;
    files[0] = 0xCD;
    files[1] = 0xCE;
    files[2] = 0xCF;
    files[3] = 0xD0;
    files[4] = 0xD2;
    if (mode < 0 || mode > 1)
        return -1;
    rec[3] = x;
    rec[4] = y;
    rec[5] = 64;
    rec[6] = 64;
    if (p & 0x80)
        off = (p & 0x7F) * 0x2000;
    else {
        s32 t = x008_face_file(p);
        off = FACE_ADDR[p * 4 + (t << 8) + x002_class_tier_stub(p)];
    }
    if (!mode) {
        x008_icon_new(win, rec, FILL_BUF, 0x300, 0x10000);
        s1st_dma_copy(rec[2], FILL_BUF, 0x1000);
        s1st_load_cb(files[x008_face_file(p)], FILL_BUF, off, 0x2000, 0x0605AEA4, rec[2]);
    } else {
        s1st_load_flush();
        s1st_frame_wait(1);
        s1st_load_cb(files[x008_face_file(p)], FILL_BUF, off, 0x2000, 0x0605AEA4, rec[2]);
    }
    return 0;
}

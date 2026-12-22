/* X026 (S3 V1.001, base 0x06078000, file 0x1DB, 25,816 bytes): the HQ's party screen (Reserves). Loaded at 0x06078000
 * (X023, X025, X027, X033 and X044 share the address) by the HQ scenes, which call export 1 (0x0607A5A8; ENGINE_NOTES
 * "The party screen, X026"). Slots 0-3 are exports (0x06078000 + 12 k). The code is 0x06078030-0x0607D5E4, data after
 * it. Functions not in this file are still the original machine code (tools/decomp/hybrid.py). */
#include "sf3.h"
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC and the tier tests (the PC's 16-bit classes; wfix 2 Dec 2026) */
#include "banks.h"         /* OPT_SCENARIO_BANKS: the scenarios' own items' text (BANK_ITEM_NAME_MSG) */
#include "config_page.h"   /* OPT_SORT_HQ_BY_LEVEL's order (CFG_SORT) */
#include "blacksmith.h"    /* OPT_BLACKSMITH: a tempered weapon asks before the depot takes it (round 92 BS13 B) */
#include "spell_slots.h"   /* OPT_SPELL_SLOTS: the face's four spells through the accessor (SS_ID, SS_LV) */
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 5): SPELL_ICON_TAB, SPELL_NAME_MSG, SPELL_DESC_MSG */

/* 1ST */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_load_file      CALLF(FN1ST(0x060124F4), s32, (s32, u32))     /* a file loaded (id, address) */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (s32))          /* a handle freed */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out (handle, w,
                                                                      h, depth, source, 64) */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_debug_value    CALLF(FN1ST(0x0601431C), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_vdp_queue      CALLF(FN1ST(0x0601700C), s32, (u32, u32, s32))    /* a copy to VDP memory queued (source,
                                                                      destination, bytes): 0 when the queue (20) is full */

/* X002 (0x0602A000) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag           CALLF(0x0602A090, s32, (s32))          /* export 12: event flag n set */
#define x002_members        CALLF(0x0602A0F0, s32, (s32, s16 *))   /* export 20: the force listed (mode, out): count */
#define x002_nibble         CALLF(0x0602A0FC, u32, (u32))          /* export 21: a 4-bit field (a character's force at
                                                                      4 x id) */
#define x002_unbench        CALLF(0x0602A120, void, (s32))         /* export 24: out of the reserve (a full party
                                                                      benches its weakest first) */
#define x002_bench          CALLF(0x0602A12C, void, (s32))         /* export 25: into the reserve */
#define x002_party_resize   CALLF(0x0602A138, void, (s32))         /* export 26: the party trimmed to n */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))         /* export 36: a unit's current stats recomputed */
#define x002_class_tier     CALLF(0x0602A1BC, s32, (s32))          /* export 37: 2 above class 71, 1 above 31 */
#define x002_item           CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row (id & 0x1FF) */
#define x002_can_equip      CALLF(0x0602A1F8, s32, (s32, s32))     /* export 42: 0 when the unit may equip the kind */
#define x002_give_item      CALLF(0x0602A204, s32, (s32, s32))     /* export 43: an item into the first free slot (its
                                                                      slot, -1 full) */
#define x002_equip          CALLF(0x0602A21C, s32, (s32, s32))     /* export 45: the item in a slot put on */
#define x002_item_remove    CALLF(0x0602A228, s32, (s32, s32))     /* export 46: a unit's item slot emptied */
#define x002_deal_add       CALLF(0x0602A258, s32, (s32))          /* export 50: an item sold (its deals count up; HQ_SELL) */
#define x002_equip_slot     CALLF(0x0602A318, s32, (s32))          /* export 66: 0 weapon, 1 accessory, -1 not worn */
#define x002_depot_add      CALLF(0x0602A36C, void, (s32))         /* export 73: an item into the depot */
#define x002_depot_count    CALLF(0x0602A378, s32, (s32, s32))     /* export 74: how many the depot holds (item, mode) */
#define x002_depot_remove   CALLF(0x0602A384, void, (s32))         /* export 75: one taken out */

/* X003 (text and windows, 0x06036800) */
#define x003_export0        CALLF(0x06036800, s32, (s32))          /* the text system reset */
#define x003_export2        CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* a window (x, y, w, h, kind) */
#define x003_export3        CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* opens a window (x, y, w, h, kind):
                                                                      its handle */
#define x003_export6        CALLF(0x06036848, void, (u32))         /* a window's text cleared */
#define x003_export8        CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* a window's area cleared (window, x,
                                                                      y, w, h) */
#define x003_say            CALLF(0x060368A8, void, (s32, s32, s32, s32))   /* export 14: a message (id, x, y, flags) */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_string         CALLF(0x060368C0, s32, (u32, u32, s32, s32))   /* export 16: an ASCII string at (x, y) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_number         CALLF(0x060368E4, s32, (s32, s32, u32, s32, s32))   /* export 19: (value, digits, window,
                                                                      x, y) */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* export 23: a message argument (value, kind) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_colour         CALLF(0x0603692C, void, (s32))         /* export 25: the text colour (default 7) */
#define x003_number_style   CALLF(0x06036950, void, (s32))         /* export 28: 0x0603C608 (default 0) */
#define x003_export32       CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* a window's cursor (window, kind,
                                                                      w, h, 0) */
#define x003_export33       CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* its place (record, x, y, z) */
#define x003_export34       CALLF(0x06036998, void, (u32))         /* it removed */
#define x003_window_close_se CALLF(0x06036830, void, (u32))        /* export 4: a window closed, with its sound */
#define x003_close_all      CALLF(0x060369D4, void, (void))        /* export 39: the open message windows closed */

/* X008 (the field, 0x06054500) */
#define x008_value_change   CALLF(0x0605456C, void, (u32, s32, s32, s32, s32, s32))   /* export 9: a stat's new value
                                                                      with an up or down icon (window, new, old, row, ...) */
#define x008_export10       CALLF(0x06054578, void, (u32, s32, s32, s32, s32))   /* an icon in a window */
#define x008_icons_load     CALLF(0x06054584, s32, (void))         /* export 11: the four 8 x 8 icons */
#define x008_icons_free     CALLF(0x06054590, s32, (void))         /* export 12: their handles freed */
#define x008_char_count_item CALLF(0x060545D8, s32, (s32, s32))    /* export 18: how many of the item a character holds */

/* X017 (at 0x06088000 in the field) */
#define x017_export6        CALLF(0x06088048, void, (void))        /* the portraits' state cleared */
#define x017_face           CALLF(0x06088054, void, (u32, u32, s32, s32, s32, s32))   /* export 7: a member's 64 x 64
                                                                      face into a window (window, record, id, x, y, again) */

/* X021 (the field menus, 0x06068000) */
#define x021_icon_menu      CALLF(0x060680C0, s32, (u8 *, s32, void *))   /* export 16: the icon menu run */
#define x021_menu_open      CALLF(0x060680CC, s32, (u8 *))         /* export 17: its record made */
#define x021_question       CALLF(0x060680A8, s32, (s32, s32))     /* export 14: the yes/no question (mode, pos): 0 yes */
#define ITEM_ICONS21        ((u32 *)MEM32(0x0606803C))   /* data word 5: the items' icons in 0x002D0000 */

/* X033 at 0x06078000 (not in X026's company: the promotion panel copied from X023) */
#define x033_gains          CALLF(0x0607803C, u8 *, (s32))         /* export 5: a member's promotion gains */

/* X022 (the field library, 0x06070000) */
#define x022_portraits_reset CALLF(0x0607048C, void, (void))       /* export 97 */
#define x022_portraits_close_all CALLF(0x060704E0, void, (void))   /* export 104 */

/* X021 (the field menus, 0x06068000): data words */
#define DOTS_IMG            MEM32(0x06068024)       /* slot 3: 8 x 8 marks (the broken mark at +64) */

#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +0x102 the force, +0x104.. the
                                                                      button masks */
#define PAD_PRESS           MEM16(0x060214AE)       /* the pad: pressed this frame */
#define PAD_EDGE            MEM16(0x060214B0)       /* the pad: newly pressed (the GS button masks) */
#define PAD_REPEAT          MEM16(0x060214B4)       /* the pad: pressed, repeating when held */

/* the module's strings (in the code range) */
#define S_CNO_ERR           0x06078030              /* "CNO ERR" */
#define S_BLANK             0x06078200              /* 45 spaces: a debug line cleared */
#define S_NO_PALETTE        0x06078230              /* "ERROR : Can't send Palette" */
#define S_ICON_FIRST        0x060786B0              /* "ERROR : ID is over.   (ksGetIcon first)" */
#define S_ICON_SECOND       0x060786D8              /* "... (ksGetIcon second)" */
#define S_SPRITE_FIRST      0x06078D0C              /* "ERROR : Can't get Sprite (First)" */
#define S_SPRITE_SECOND     0x06078D30              /* "... (Second)" */
#define S_SPRITE_STATE      0x06078D54              /* "... (State)" */
#define S_LV                0x06079870              /* "Lv" */
#define S_HP                0x06079874              /* "HP" */
#define S_SLASH             0x06079878              /* "/" */
#define S_MP                0x0607987C              /* "MP" */
#define S_ITEM_NORMAL       0x0607AFB0              /* "ItemNomal" */
#define S_ITEM_EXTEND       0x0607AFBC              /* "ItemExtend" */
#define S_MAXHP             0x0607C8E8              /* "MAXHP" */
#define S_MAXMP             0x0607C8F0              /* "MAXMP" */

/* the module's tables (after the code) */
#define SPELL_ICONS         ((u32 *)SPELL_ICON_TAB(OPT_SCENARIO_BANKS ? BANK_X026_SPELL_ICONS : 0x0607D62C))     /* the spells' icons: offsets into 0x002E2A48 */
#define ITEM_ICONS          ((u32 *)(OPT_SCENARIO_BANKS ? BANK_X026_ITEM_ICONS : 0x0607D758))     /* the items' icons: offsets into 0x002D0000 */
#define DOT_IMG             0x0607DC08              /* an 8 x 8 image */
/* the depot's windows (in the module's data) */
#define WIN_A               MEM32(0x0607DC48)       /* the item's window */
#define WIN_B               MEM32(0x0607DC4C)       /* the count window */
#define WIN_C               MEM32(0x0607DC50)       /* the gold window */
#define WIN_LIST            MEM32(0x0607DC54)       /* the member list */
#define WIN_FACE            MEM32(0x0607DC58)       /* the member's face */
#define WIN_P               MEM32(0x0607DC5C)       /* the panel beside the list */
#define WIN_DC60            MEM32(0x0607DC60)       /* the slot picker's windows */
#define WIN_DC64            MEM32(0x0607DC64)
#define WIN_DC68            MEM32(0x0607DC68)
#define LIST_CURSOR         MEM32(0x0607DC6C)
#define ARROW_UP            MEM32(0x0607DC74)
#define ARROW_DN            MEM32(0x0607DC78)
#define LIST_CUR            MEMS32(0x0607DC7C)      /* the cursor's row (0-4) */
#define LIST_TOP            MEMS32(0x0607DC80)      /* the list's first member */

/* variables (after the module) */
#define DEBUG_VALUE         MEMS32(0x0607E4D8)
#define DOTS                0x0607E4DC              /* DOTS_IMG decompressed (128 bytes) */
#define SORT_I              MEMS32(0x0607E55C)      /* x026_sort's indices */
#define SORT_J              MEMS32(0x0607E560)
#define SORT_K              MEMS32(0x0607E564)
#define SORT_N              MEMS32(0x0607E568)
#define ERR_FLAG            MEMS32(0x0607E56C)
#define WIN_INFO            MEM32(0x0607E570)       /* the member's window (bottom) */
#define RESERVE             ((s16 *)0x0607E580)     /* the reserve's ids (X002 export 20 mode 2) */
#define STATE_CMDS          ((u8 **)0x0607E5B0)     /* the info window's 6 state sprites */
#define DOT_HANDLE          MEMS32(0x0607E5D4)      /* DOT_IMG laid out */
#define ACTIVE              ((s16 *)0x0607E5E0)     /* the party's ids (X002 export 20 mode 1) */
#define RESERVE_CMDS        ((u8 **)0x0607E610)     /* the reserve window's 9 face sprites */
#define FACES               ((u8 *)0x0607E640)      /* the faces: 76-byte records by member (FACE_*) */
#define WIN_RESERVE         MEM32(0x0607EC7C)
#define RESERVE_N           MEMS32(0x0607EC80)
#define ACTIVE_CMDS         ((u8 **)0x0607EC90)     /* the party window's 12 face sprites */
#define DOT_HANDLE0         MEMS32(0x0607ECC0)
#define LEAD_CELLS          ((s32 *)0x0607ECD0)     /* col, row of the hero (0, 0x14 or 7) and of Gracia (0x1F) */
#define WIN_ACTIVE          MEM32(0x0607ECE0)
#define CELL_XY             ((s32 *)0x0607ECF0)     /* the cursor's place by cell: [3 rows][7 cells] {x, y} */
#define CUR                 ((u8 *)0x0607EDA0)      /* the cursor (CUR_*), +10.. sizes */
#define CUR_LIST            CUR[0]                  /* the cell's list: 1 the party, 2 the reserve */
#define CUR_MODE            CUR[1]                  /* 1: the second cursor (CURSOR2) picks the member to swap with */
#define CUR_COL             (*(s16 *)(CUR + 2))
#define CUR_ROW             (*(s16 *)(CUR + 4))
#define CUR_Z               (*(s16 *)(CUR + 12))
#define CUR_SAVE_COL        (*(s16 *)(CUR + 6))     /* the first member picked (CUR_MODE 1) */
#define CUR_SAVE_ROW        (*(s16 *)(CUR + 8))
#define CUR_SIZE(k)         (*(s16 *)(CUR + 10 + 2 * (k)))   /* 36, 23, 34, 23, 40, 23 */
#define FACE_N              MEM16(0x0607EDB6)       /* face records used */
#define FACE_OFFS           ((s32 *)0x0607EDC0)     /* FACE32x's picture offsets: [64 characters][4 tiers] */
#define CURSOR              MEM32(0x0607F1C0)       /* the cursor (X003 export 32) */
#define CURSOR2             MEM32(0x0607F1C4)       /* the second cursor */
#define GRID                ((s16 *)0x0607F1D0)     /* the cells' ids: [3 rows][7] (cols 0-3 the party, 4-6 the
                                                       reserve; -1 empty) */
#define ACTIVE_N            MEMS32(0x0607F1FC)
#define ITEMS7              ((s32 *)0x0607F350)     /* the items panel's item words (6 and 0) */
#define SORT_TMP            ((s16 *)0x0607F370)     /* x026_sort's merge buffer */
/* OPT_RESERVES_ALWAYS (R11 B: the reserve scrolls; round 43, RA5 a: in pages, as the PD's Battle Mode): the whole reserve
 * (X002 export 20 mode 2, -1 ended) in the depot's merge buffer (312 bytes; the depot and the party screen are never open
 * together), the window showing RESERVE = a page of it, three of its rows from RES_TOP (0, 3, 6, ...) */
#define RES_ALL             SORT_TMP                /* up to 143 ids and the -1 */
#define RES_ALLN            MEMS32(0x0607F490)      /* how many */
#define RES_TOP             MEMS32(0x0607F494)      /* the window's first row (3 a row; 3 rows a page) */
#define DEPOT_MSG           MEMS32(0x0607F4A8)      /* the scene's first depot line */
#define MEMBER_IDS          ((s16 *)0x0607F580)     /* the members listed */
#define MEMBER_N            MEMS16(0x0607F61C)
#define LIST_P              (*(s32 **)0x0607F63C)   /* the depot picker's list (DEPOT_KINDS) */
#define ICON7(k)            ((s32 *)(0x0607F640 + 28 * (k)))   /* the icon records (28 bytes): +0 the command, +4 the
                                                       handle, +8 the layout, +12 x, +16 y, +20 w, +24 h */
#define ICON7_HANDLE(k)     (ICON7(k)[1])
#define DEPOT_POS           MEMS16(0x0607F704)      /* the depot lines' place (90) */
#define DEPOT_ARG           MEMS32(0x0607F708)      /* the scene's first depot label */
#define FACE_BUF            0x0607F730              /* the face's record for X017 export 7 (+4 its handle) */
#define DEPOT_KINDS         ((s32 *)0x0607F750)     /* the depot's kinds (equipment sorted first), 0 ended */

/* a face record (FACES + 76 k) */
#define FACE_ID(f)          (*(s16 *)((f) + 0))
#define FACE_HANDLE(f)      (*(s32 *)((f) + 4))     /* the 32 x 32 face */
#define FACE_LAYOUT(f)      (*(s32 *)((f) + 8))
#define FACE_ITEM(f, k)     (*(s32 *)((f) + 12 + 4 * (k)))   /* the two items (record +0x2C, +0x2E) */
#define FACE_ITEM_LAYOUT(f, k) (*(s32 *)((f) + 28 + 4 * (k)))
#define FACE_SPELL(f, k)    ((f)[36 + 2 * (k)])     /* the four spells (record +0x24..) */
#define FACE_SPELL_LAYOUT(f, k) (*(s32 *)((f) + 60 + 4 * (k)))

#define FACE_FILE           0x06090000              /* FACE32A/B/C loaded */
#define BUF                 0x060B0000              /* a picture decompressed */

ORIG(0x06078070) u8 *x026_rec_field(s32 id, s32 off);
ORIG(0x06078704) s32 x026_icons_load(void);
ORIG(0x06078C40) void x026_broken_mark(u32 dst, u32 item);
ORIG(0x06078348) void x026_lists(void);
ORIG(0x0607837C) void x026_faces_load(void);
ORIG(0x06078554) void x026_grid_build(void);
ORIG(0x06078CAC) void x026_windows_open(void);
ORIG(0x06078D78) void x026_sprites_make(void);
ORIG(0x060790A4) void x026_cells_draw(void);
ORIG(0x06079160) void x026_cursor_init(void);
ORIG(0x06079290) void x026_cursor_move(s32 dir);
ORIG(0x06079880) void x026_info_draw(s32 id);
ORIG(0x06079B78) void x026_cell_draw(s32 list, s32 idx, s32 id);
ORIG(0x06079F20) s32 x026_confirm(s32 key);
ORIG(0x0607A3F8) void x026_idle(void);
ORIG(0x0607A418) void x026_close(void);
ORIG(0x0607A67C) s32 x026_has_items(s32 id);
ORIG(0x0607AEA0) void x026_old_to_depot(s32 who, s32 m, s32 slot, s32 old);
ORIG(0x0607AF68) s32 x026_alt_line(s32 id);
ORIG(0x0607AFC8) s32 x026_depot_full(s32 item);
ORIG(0x0607B028) s32 x026_ailing(s32 id);
ORIG(0x0607B058) void x026_name_colour(s32 id);
ORIG(0x0607B0A8) s32 x026_member_pick(s32 mode, s32 m, s32 item);
ORIG(0x0607B380) s32 x026_panel(u32 win, s32 mode, s32 m, s32 item, s32 flag);
ORIG(0x0607B3DC) s32 x026_panel_equip(u32 win, s32 m, s32 item, s32 flag, s32 mode);
ORIG(0x0607B6DC) s32 x026_panel_items(u32 win, s32 m, s32 item, s32 flag, s32 mode);
ORIG(0x0607B7F4) s32 x026_panel_class(u32 win, s32 m, s32 item, s32 flag, s32 mode);
ORIG(0x0607B8B0) s32 x026_list_draw(u32 win, s32 top);
ORIG(0x0607B9E8) void x026_depot_init(void);
ORIG(0x0607BACC) void x026_depot_close(s32 all);
ORIG(0x0607BBE8) void x026_windows3_close(void);
ORIG(0x0607BC38) void x026_info_y(s32 k);
ORIG(0x0607BC78) void x026_item_window(s32 item);
ORIG(0x0607BE50) void x026_gold_draw(s32 n, s32 mode);
ORIG(0x0607BF20) void x026_icons7_free(void);
ORIG(0x0607BF94) void x026_face_close(s32 all);
ORIG(0x0607C044) s32 x026_slot_pick(s32 m, s32 mode);
ORIG(0x0607C4B8) void x026_icons_free_n(s32 n);
ORIG(0x0607C4FC) s32 x026_question(s32 msg, s32 y);
ORIG(0x0607C530) s32 x026_usable(s32 item, s32 slot, s32 mode);
ORIG(0x0607C5F0) s32 x026_item_list(u32 win, s32 *list, s32 x, s32 first, s32 n, s32 mode);
ORIG(0x0607C8D0) s32 x026_sign(s32 v);
ORIG(0x0607CC54) void x026_sort(s32 lo, s32 hi);
ORIG(0x0607CDC4) s32 x026_depot_count(void);
ORIG(0x0607CE58) s32 x026_depot_pick(s32 mode, s32 *prow, s32 *pcol);
ORIG(0x0607D3E8) s32 x026_icons_row(u32 win, s32 *list, s32 x, s32 y, s32 redo);
ORIG(0x0607D49C) s32 x026_icon_make(u32 win, s32 *rec, u32 img, s32 mode, s32 scale);
ORIG(0x0607D584) s32 x026_icon_redo(s32 *rec, u32 img, s32 scale);


/* OPT_RESERVES_ALWAYS: the reserve's window: three rows of RES_ALL from RES_TOP into RESERVE */
static inline __attribute__((always_inline)) void res_slice(void)
{
    s32 i, k = RES_TOP * 3, n = RES_ALLN - k;

    if (n > 9) n = 9;
    for (i = 0; i < n; i++) RESERVE[i] = RES_ALL[k + i];
    RESERVE[i] = -1;
    RESERVE_N = n;
}

/* OPT_RESERVES_ALWAYS: the reserve window's arrows (the PD's Battle Mode's places on the same window, its x026_arrows): up
 * while rows are above the window, down while rows are below it */
static inline __attribute__((always_inline)) void res_arrows(void)
{
    if (RES_TOP > 0) {
        if (!ARROW_UP) {
            ARROW_UP = x003_export32(WIN_RESERVE, 1, 0xC000, 0, 0);
            x003_export33(ARROW_UP, 60, -42, 0);
        }
    } else if (ARROW_UP) {
        x003_export34(ARROW_UP);
        ARROW_UP = 0;
    }
    if ((RES_TOP + 3) * 3 < RES_ALLN) {
        if (!ARROW_DN) {
            ARROW_DN = x003_export32(WIN_RESERVE, 1, 0x4000, 0, 0);
            x003_export33(ARROW_DN, 60, 42, 0);
        }
    } else if (ARROW_DN) {
        x003_export34(ARROW_DN);
        ARROW_DN = 0;
    }
}

/* OPT_RESERVES_ALWAYS: the faces' and icons' handles of a list's members freed (x026_close's, the icons of a member
 * without a face too: x026_icons_load makes them for every member) */
static inline __attribute__((always_inline)) void res_free(const s16 *list, s32 n)
{
    s32 i, id;
    s16 k;
    u8 *f;

    for (i = 0; i < n; i++) {
        id = list[i];
        for (k = 0; FACE_ID(FACES + k * 76) != id; k++);
        f = FACES + k * 76;
        if (FACE_OFFS[id * 4 + x002_class_tier(id)] > 0) s1st_text_free(FACE_HANDLE(f));
        s1st_text_free(*(s32 *)(f + 20));
        s1st_text_free(*(s32 *)(f + 24));
        s1st_text_free(*(s32 *)(f + 44));
        s1st_text_free(*(s32 *)(f + 48));
        s1st_text_free(*(s32 *)(f + 52));
        s1st_text_free(*(s32 *)(f + 56));
    }
}

/* an error left on the debug screen (nothing refers to it). OPT_RESERVES_ALWAYS: this slot holds the reserve's page turn
 * instead (round 43, RA5 a: "HQ reserves appears as original, just with scrolling with L/R"; the PD's Battle Mode's pages,
 * its x026_scroll): dir -1 / 1 a page back / on (L / R, x026_screen), -2 / 2 the same from the cursor past the reserve's top
 * / bottom row (x026_cursor_move: the cursor to the page's other end); nothing when there is no page that way. Every face
 * and icon freed and made again (the party from its cells, in their order; the reserve's page from RES_ALL), the cells
 * drawn, the arrows, the page sound (0x203, the PD's); a cursor in the reserve off an empty cell (up, then left), the
 * moving cursor (the second one while it picks) put on its cell and the member's window drawn. dir RES_CLOSE: the screen
 * closed (x026_close's work, the arrows removed first and every member's icons freed); dir RES_SORT (Sort HQ by Level): both lists
 * made again in the order now chosen, from the first page, the cursor left on its cell */
#define RES_CLOSE           0x7FFF
#define RES_SORT            0x7FFE
ORIG(0x06078038) void x026_cno_err(s32 dir)
{
    if (OPT(RESERVES_ALWAYS)) {
        s32 i, *xy;

        if (dir >= RES_SORT) {
            if (ARROW_UP) x003_export34(ARROW_UP);
            if (ARROW_DN) x003_export34(ARROW_DN);
            ARROW_UP = 0;
            ARROW_DN = 0;
        }
        if (dir < RES_SORT && (dir < 0 ? RES_TOP <= 0 : (RES_TOP + 3) * 3 >= RES_ALLN)) return;
        if (dir == RES_CLOSE) {
            x003_export34(CURSOR);
            x003_window_close_se(WIN_ACTIVE);
            x003_window_close_se(WIN_RESERVE);
            x003_window_close_se(WIN_INFO);
        } else if (dir != RES_SORT)
            RES_TOP += dir < 0 ? -3 : 3;
        res_free(ACTIVE, ACTIVE_N);
        res_free(RESERVE, RESERVE_N);
        s1st_text_free(DOT_HANDLE0);
        if (dir == RES_CLOSE) return;
        if (dir == RES_SORT)
            x026_lists();
        else {
            for (i = 0; i < 12 && GRID[(i >> 2) * 7 + (i & 3)] != -1; i++) ACTIVE[i] = GRID[(i >> 2) * 7 + (i & 3)];
            ACTIVE[i] = -1;
            ACTIVE_N = i;
            res_slice();
        }
        x026_grid_build();
        x026_icons_load();
        x026_faces_load();
        x026_cells_draw();
        res_arrows();
        s1st_sound(0x203);
        if (CUR_LIST == 2) {
            if (dir == 2) CUR_ROW = 0;
            if (dir == -2) CUR_ROW = 2;
            while (GRID[CUR_ROW * 7 + CUR_COL] == -1)
                if (CUR_ROW > 0) CUR_ROW--;
                else CUR_COL--;
        }
        xy = CELL_XY + CUR_ROW * 14 + CUR_COL * 2;
        x003_export33(CUR_MODE ? CURSOR2 : CURSOR, xy[0], xy[1], CUR_Z);
        x026_info_draw(GRID[CUR_ROW * 7 + CUR_COL]);
        return;
    }
    s1st_debug_value(DEBUG_VALUE, 10, 1);
    s1st_debug_print(S_CNO_ERR, 1, 1);
    ERR_FLAG = 0;
}

/* a member's record from +0x80 + off (off < 0: the fields before it) */
ORIG(0x06078070) u8 *x026_rec_field(s32 id, s32 off)
{
    return x002_record(id) + (off + 0x80);
}

/* its fields by size (nothing refers to these but the byte and the signed halfword) */
ORIG(0x0607808C) u16 x026_rec_u16(s32 id, s32 off)
{
    return *(u16 *)x026_rec_field(id, off);
}

ORIG(0x060780A0) u8 x026_rec_u8(s32 id, s32 off)
{
    return *x026_rec_field(id, off);
}

ORIG(0x060780B4) s16 x026_rec_s16(s32 id, s32 off)
{
    return *(s16 *)x026_rec_field(id, off);
}

ORIG(0x060780C8) s8 x026_rec_s8(s32 id, s32 off)
{
    return *(s8 *)x026_rec_field(id, off);
}

ORIG(0x060780DC) s32 x026_rec_s32(s32 id, s32 off)
{
    return *(s32 *)x026_rec_field(id, off);
}

ORIG(0x060780F0) u32 x026_rec_u32(s32 id, s32 off)
{
    return *(u32 *)x026_rec_field(id, off);
}

ORIG(0x0607824C) void x026_setup(void);

/* the screen: set up, then the pad until cancel leaves (export 1 calls it). OPT_RESERVES_ALWAYS (RA5 a): L and R turn the
 * reserve's pages (the PD's masks 8 and 0x80), unless the second cursor is in the party (the member picked first is then a
 * reserve cell of this page) */
ORIG(0x06078104) void x026_screen(void)
{
    x026_setup();
    x026_windows_open();
    x026_sprites_make();
    x026_cells_draw();
    x026_cursor_init();
    for (;;) {
        s1st_11560();
        x026_idle();
        if (PAD_PRESS & 0x4000) x026_cursor_move(0);
        if (PAD_PRESS & 0x8000) x026_cursor_move(1);
        if (PAD_PRESS & 0x1000) x026_cursor_move(2);
        if (PAD_PRESS & 0x2000) x026_cursor_move(3);
        if (OPT(RESERVES_ALWAYS) && (CUR_MODE == 0 || CUR_LIST == 2)) {
            if (PAD_PRESS & 8) x026_cno_err(-1);
            if (PAD_PRESS & 0x80) x026_cno_err(1);
        }
        /* Sort HQ by Level: X (free on this screen), with no member picked, steps the order: joined, highest level, lowest level */
        if (OPT(SORT_HQ_BY_LEVEL) && OPT(RESERVES_ALWAYS) && CUR_MODE == 0 && PAD_EDGE & 0x40) {
            s32 o = CFG_GET(CFG_SORT, CFG_DEF_SORT, CFG_LAST_SORT);
            o = o == CFG_LAST_SORT ? 0 : o + 1;
            CFG_STATE[CFG_B_E] = (CFG_STATE[CFG_B_E] & 15) | (o + 1) << 4;
            x026_cno_err(RES_SORT);
        }
        if (PAD_EDGE & *(u16 *)(GS + 0x104)) x026_confirm(1);
        if ((PAD_EDGE & *(u16 *)(GS + 0x106)) && x026_confirm(0) == -1) break;
        s1st_frame_wait(1);
    }
}

/* the lists, the grid, the icons, the force's FACE32 file (A, B, C by GS +0x102: its offsets and its palette into
 * CRAM 0x25F00200), the faces */
ORIG(0x0607824C) void x026_setup(void)
{
    s32 i, j;
    s32 *src;

    x026_lists();
    x026_grid_build();
    x026_icons_load();
    switch (GS[0x102]) {
    case 1: s1st_load_file(0xC9, FACE_FILE); break;
    case 2: s1st_load_file(0xCA, FACE_FILE); break;
    case 3: s1st_load_file(0xCB, FACE_FILE); break;
    }
    src = (s32 *)FACE_FILE;
    for (i = 0; i <= 63; i = (s8)(i + 1))
        for (j = 0; j <= 3; j = (s8)(j + 1)) FACE_OFFS[i * 4 + j] = *src++;
    if (!s1st_vdp_queue((u32)src, 0x25F00200, 0x200)) {
        s1st_debug_print(S_BLANK, 0, 27);
        s1st_debug_print(S_NO_PALETTE, 0, 27);
        for (;;);
    }
    x026_faces_load();
}

/* the party (X002 export 20 mode 1) and the reserve (mode 2). OPT_RESERVES_ALWAYS: the whole reserve in RES_ALL (sorted
 * whole with OPT_SORT_HQ_BY_LEVEL), its first three rows in RESERVE, no arrows yet */
ORIG(0x06078348) void x026_lists(void)
{
    ACTIVE_N = x002_members(1, ACTIVE);
    if (OPT(RESERVES_ALWAYS))
        RES_ALLN = x002_members(2, RES_ALL);
    else
        RESERVE_N = x002_members(2, RESERVE);
    if (OPT(SORT_HQ_BY_LEVEL)) {
        /* Sort HQ by Level: each list in level order (X002's effective level, as its force fit counts: +10 above class 31, +30
         * above 71), equal levels in id order (an insertion sort of the stable id order); the order chosen with X: 0 highest
         * first, 1 lowest first, 2 as they are (the order they joined) */
        s32 low = CFG_GET(CFG_SORT, CFG_DEF_SORT, CFG_LAST_SORT), l, i, j, n, lv, lj, id;
        s16 *a;
        for (l = low > 1 ? 2 : 0; l < 2; l++) {
            a = l ? (OPT(RESERVES_ALWAYS) ? RES_ALL : RESERVE) : ACTIVE;
            n = l ? (OPT(RESERVES_ALWAYS) ? RES_ALLN : RESERVE_N) : ACTIVE_N;
            for (i = 1; i < n; i++) {
                id = a[i];
                u8 *r = x002_record(id);
                lv = r[0x13] + (CLS_GT31(CLS_REC(r)) ? 10 : 0) + (CLS_GT71(CLS_REC(r)) ? 20 : 0);
                for (j = i - 1; j >= 0; j--) {
                    r = x002_record(a[j]);
                    lj = r[0x13] + (CLS_GT31(CLS_REC(r)) ? 10 : 0) + (CLS_GT71(CLS_REC(r)) ? 20 : 0);
                    if (low ? lj <= lv : lj >= lv) break;
                    a[j + 1] = a[j];
                }
                a[j + 1] = id;
            }
        }
    }
    if (OPT(RESERVES_ALWAYS)) {
        RES_TOP = 0;
        ARROW_UP = 0;
        ARROW_DN = 0;
        res_slice();
    }
}

/* each member's face from FACE32x (Rogan, 0x35, gets a debug value), into its record; then DOT_IMG */
ORIG(0x0607837C) void x026_faces_load(void)
{
    s32 i, id, tier;
    s16 k;
    u8 *f;

    for (i = 0; i < ACTIVE_N; i = (s8)(i + 1)) {
        id = ACTIVE[i];
        tier = x002_class_tier(id);
        if (FACE_OFFS[id * 4 + tier] > 0) {
            for (k = 0; FACE_ID(FACES + k * 76) != id; k++);
            s1st_decompress(FACE_OFFS[id * 4 + tier] + FACE_FILE, BUF);
            f = FACES + k * 76;
            FACE_ID(f) = id;
            FACE_HANDLE(f) = s1st_handle_alloc();
            FACE_LAYOUT(f) = s1st_handle_layout(FACE_HANDLE(f), 32, 32, 2, BUF, 64);
        }
    }
    for (i = 0; i < RESERVE_N; i = (s8)(i + 1)) {
        id = RESERVE[i];
        tier = x002_class_tier(id);
        if (FACE_OFFS[id * 4 + tier] > 0) {
            for (k = 0; FACE_ID(FACES + k * 76) != id; k++);
            s1st_decompress(FACE_OFFS[id * 4 + tier] + FACE_FILE, BUF);
            if (id == 0x35) s1st_debug_value(FACE_OFFS[id * 4 + tier], 19, 19);
            f = FACES + k * 76;
            FACE_ID(f) = id;
            FACE_HANDLE(f) = s1st_handle_alloc();
            FACE_LAYOUT(f) = s1st_handle_layout(FACE_HANDLE(f), 32, 32, 2, BUF, 64);
        }
    }
    DOT_HANDLE0 = s1st_handle_alloc();
    DOT_HANDLE = s1st_handle_layout(DOT_HANDLE0, 8, 8, 2, DOT_IMG, 64);
}

/* the grid: the party in 3 rows of 4, the reserve in 3 rows of 3 beside it (-1 empty); the hero's and Gracia's cells;
 * a face record per cell, in order (the ids past the list's end too) */
ORIG(0x06078554) void x026_grid_build(void)
{
    s32 i, col, row;

    FACE_N = 0;
    LEAD_CELLS[0] = -1;
    LEAD_CELLS[1] = -1;
    LEAD_CELLS[2] = -1;
    LEAD_CELLS[3] = -1;
    i = 0;
    for (row = 0; row <= 2; row = (s8)(row + 1))
        for (col = 0; col <= 3; col = (s8)(col + 1)) {
            if (i < ACTIVE_N) {
                GRID[row * 7 + col] = ACTIVE[i];
                if (ACTIVE[i] == 0) LEAD_CELLS[0] = col, LEAD_CELLS[1] = row;
                if (ACTIVE[i] == 0x14) LEAD_CELLS[0] = col, LEAD_CELLS[1] = row;
                if (ACTIVE[i] == 7) LEAD_CELLS[0] = col, LEAD_CELLS[1] = row;
                if (ACTIVE[i] == 0x1F) LEAD_CELLS[2] = col, LEAD_CELLS[3] = row;
            } else
                GRID[row * 7 + col] = -1;
            FACE_ID(FACES + FACE_N * 76) = ACTIVE[i];
            FACE_N++;
            i = (s8)(i + 1);
        }
    i = 0;
    for (row = 0; row <= 2; row = (s8)(row + 1))
        for (col = 0; col <= 2; col = (s8)(col + 1)) {
            GRID[row * 7 + col + 4] = i < RESERVE_N ? RESERVE[i] : -1;
            FACE_ID(FACES + FACE_N * 76) = RESERVE[i];
            FACE_N++;
            i = (s8)(i + 1);
        }
}

/* the face's four spells {id, level} from the record (+0x24..+0x2B); OPT_SPELL_SLOTS: slots 0-3 through the accessor (the HQ
 * face shows four until phase 2) */
#if OPT_SPELL_SLOTS
#define FACE_SPELLS_FILL(f, id)                                                                                      \
    do {                                                                                                             \
        s32 k_;                                                                                                      \
        for (k_ = 0; k_ < SS_SHOWN; k_++) {                                                                          \
            (f)[36 + 2 * k_] = (u8)SS_ID(id, (u8 *)0, k_);                                                                 \
            (f)[37 + 2 * k_] = SS_LV(id, (u8 *)0, k_);                                                                     \
        }                                                                                                            \
        (void)p;                                                                                                     \
    } while (0)
#else
#define FACE_SPELLS_FILL(f, id)                                                                                      \
        p = x026_rec_field(id, -92); f[36] = p[0]; f[37] = p[1];                                                     \
        p = x026_rec_field(id, -92); f[38] = p[2]; f[39] = p[3];                                                     \
        p = x026_rec_field(id, -92); f[40] = p[4]; f[41] = p[5];                                                     \
        p = x026_rec_field(id, -92); f[42] = p[6]; f[43] = p[7]
#endif

/* a face record's icons: its two items (record +0x2C, +0x2E; X026's item icons, the broken mark on bit 14) and its
 * four spells (+0x24..+0x2B: the ids at +0x24, +0x26, +0x28, +0x2A) */
#define ICONS_OF(list, n, err)                                                                                       \
    for (i = 0; i < (n); i++) {                                                                                      \
        id = (list)[i];                                                                                              \
        if ((u32)id > 63) {                                                                                          \
            s1st_debug_print(S_BLANK, 0, 27);                                                                        \
            s1st_debug_print(err, 0, 27);                                                                            \
            for (;;);                                                                                                \
        }                                                                                                            \
        for (k = 0; FACE_ID(FACES + k * 76) != id; k = (s16)(k + 1));                                                \
        f = FACES + k * 76;                                                                                          \
        *(s32 *)(f + 12) = *(s16 *)x026_rec_field(id, -84);                                                          \
        *(s32 *)(f + 16) = *(s16 *)(x026_rec_field(id, -84) + 2);                                                    \
        FACE_SPELLS_FILL(f, id);                                                                                     \
        s1st_decompress(ITEM_ICONS[*(s32 *)(f + 12) & ITEM_ID_MASK] + 0x002D0000, BUF);                                     \
        if (*(s32 *)(f + 12) & ITEM_ID_MASK) x026_broken_mark(BUF, *(s32 *)(f + 12));                                     \
        *(s32 *)(f + 20) = s1st_handle_alloc();                                                                      \
        PC_ICON_TEX(BUF, 24, 24);                                                                                   \
        *(s32 *)(f + 28) = s1st_handle_layout(*(s32 *)(f + 20), 24, 24, 2, BUF, 64);                                \
        s1st_decompress(ITEM_ICONS[*(s32 *)(f + 16) & ITEM_ID_MASK] + 0x002D0000, BUF);                                     \
        if (*(s32 *)(f + 16) & ITEM_ID_MASK) x026_broken_mark(BUF, *(s32 *)(f + 16));                                     \
        *(s32 *)(f + 24) = s1st_handle_alloc();                                                                      \
        PC_ICON_TEX(BUF, 24, 24);                                                                                   \
        *(s32 *)(f + 32) = s1st_handle_layout(*(s32 *)(f + 24), 24, 24, 2, BUF, 64);                                \
        for (j = 0; j < 4; j++) {                                                                                    \
            s1st_decompress(SPELL_ICONS[f[36 + 2 * j]] + 0x002E2A48, BUF);                                           \
            *(s32 *)(f + 44 + 4 * j) = s1st_handle_alloc();                                                          \
            PC_ICON_TEX(BUF, 24, 24);                                                                              \
            *(s32 *)(f + 60 + 4 * j) = s1st_handle_layout(*(s32 *)(f + 44 + 4 * j), 24, 24, 2, BUF, 64);           \
        }                                                                                                            \
    }

/* the icons of the party's and the reserve's records; returns the reserve's count (0 when empty) */
ORIG(0x06078704) s32 x026_icons_load(void)
{
    s32 i, j, id;
    s16 k;
    u8 *f, *p;

    ICONS_OF(ACTIVE, ACTIVE_N, S_ICON_FIRST)
    ICONS_OF(RESERVE, RESERVE_N, S_ICON_SECOND)
    return i;
}

/* the broken mark (DOTS_IMG's second 8 x 8) over a 24 x 24 icon at dst (row 16, col 16) when the item word has bit
 * 14 */
ORIG(0x06078C40) void x026_broken_mark(u32 dst, u32 item)
{
    s32 row, col;
    u8 *d;

    s1st_decompress(DOTS_IMG, DOTS);
    if (item & 0x4000) {
        d = (u8 *)(dst + 0x190);
        for (row = 0; row <= 7; row++) {
            for (col = 0; col <= 7; col++) *d++ = ((u8 *)DOTS)[64 + row * 8 + col];
            d += 16;
        }
    }
#if OPT_BLACKSMITH
    BS_SPARKLE(dst, item, BS_ITEM_CG);          /* a tempered weapon's sparkle top left (blacksmith.h; round 93 BS16) */
#endif
}

/* the three windows: the party's, the reserve's, the member's */
ORIG(0x06078CAC) void x026_windows_open(void)
{
    WIN_ACTIVE = x003_export2(0x5D, 0x48, 0x95, 0x65, 0);
    WIN_RESERVE = x003_export2(0xED, 0x48, 0x71, 0x65, 0);
    WIN_INFO = x003_export2(0x9C, 0xB0, 0x112, 0x51, 0);
}

/* a sprite command: DOT_IMG at (x, y) in a window's list */
static inline __attribute__((always_inline)) void cmd_fill(u8 *c, s32 x, s32 y, s32 mode)
{
    *(s16 *)(c + 8) = x;
    *(s16 *)(c + 10) = y;
    *(u32 *)(c + 12) = 0xFFFF;
    *(s16 *)(c + 16) = 2;
    *(s16 *)(c + 20) = 0xA0;
    *(s16 *)(c + 22) = mode;
    *(s16 *)(c + 26) = 0x108;
    *(s16 *)(c + 24) = DOT_HANDLE >> 3;
    *(s16 *)(c + 44) = 0;
    *(s16 *)(c + 46) = 0;
}

/* the sprite commands: 12 in the party's window, 9 in the reserve's, 6 in the member's */
ORIG(0x06078D78) void x026_sprites_make(void)
{
    s32 i;
    u8 *c;

    for (i = 0; i <= 11; i = (s8)(i + 1)) {
        c = ACTIVE_CMDS[i] = x003_cmd_new();
        if (!c) {
            s1st_debug_print(S_BLANK, 32, 27);
            s1st_debug_print(S_SPRITE_FIRST, 0, 27);
            for (;;);
        }
        cmd_fill(c, (s8)(i % 4) * 36 + 20, (s8)(i / 4) * 34 + 18, 0x2100);
        x003_cmd_link(WIN_ACTIVE, ACTIVE_CMDS[i], 2);
    }
    for (i = 0; i <= 8; i = (s8)(i + 1)) {
        c = RESERVE_CMDS[i] = x003_cmd_new();
        if (!c) {
            s1st_debug_print(S_BLANK, 32, 27);
            s1st_debug_print(S_SPRITE_SECOND, 0, 27);
            for (;;);
        }
        cmd_fill(c, (s8)(i % 3) * 36 + 20, (s8)(i / 3) * 34 + 18, 0x2100);
        x003_cmd_link(WIN_RESERVE, RESERVE_CMDS[i], 2);
    }
    for (i = 0; i <= 5; i = (s8)(i + 1)) {
        c = STATE_CMDS[i] = x003_cmd_new();
        if (!c) {
            s1st_debug_print(S_BLANK, 32, 27);
            s1st_debug_print(S_SPRITE_STATE, 0, 27);
            for (;;);
        }
        switch (i) {
        case 0: *(s16 *)(c + 8) = 0xC2; *(s16 *)(c + 10) = 0x29; break;
        case 1: *(s16 *)(c + 8) = 0xDE; *(s16 *)(c + 10) = 0x29; break;
        case 2: *(s16 *)(c + 8) = 0x102; *(s16 *)(c + 10) = 0x29; break;
        case 3: *(s16 *)(c + 8) = 0xC2; *(s16 *)(c + 10) = 0x43; break;
        case 4: *(s16 *)(c + 8) = 0xDE; *(s16 *)(c + 10) = 0x43; break;
        case 5: *(s16 *)(c + 8) = 0x102; *(s16 *)(c + 10) = 0x43; break;
        }
        cmd_fill(c, *(s16 *)(c + 8), *(s16 *)(c + 10), 0x2000);
        x003_cmd_link(WIN_INFO, STATE_CMDS[i], 2);
    }
}

/* every cell drawn (the party's, the reserve's), then the member's window for the first member */
ORIG(0x060790A4) void x026_cells_draw(void)
{
    s32 row, col, k;

    for (row = 0; row <= 2; row = (s8)(row + 1))
        for (col = 0; col <= 3; col = (s8)(col + 1)) {
            k = row * 4 + col;
            x026_cell_draw(1, k, k < ACTIVE_N ? ACTIVE[k] : -1);
        }
    for (row = 0; row <= 2; row = (s8)(row + 1))
        for (col = 0; col <= 2; col = (s8)(col + 1)) {
            k = row * 3 + col;
            x026_cell_draw(2, k, k < RESERVE_N ? RESERVE[k] : -1);
        }
    x026_cell_draw(3, -1, ACTIVE[0]);
}

/* the cursor: the cells' places (the party's from (2, -1), the reserve's from (0xA4, -1), 36 x 34 apart), on the
 * party's first cell, and the member's window for it */
ORIG(0x06079160) void x026_cursor_init(void)
{
    s32 row, col;
    s32 *xy;

    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 3; col++) {
            CELL_XY[row * 14 + col * 2] = 2 + col * 36;
            CELL_XY[row * 14 + col * 2 + 1] = -1 + row * 34;
        }
    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 2; col++) {
            CELL_XY[row * 14 + 8 + col * 2] = 0xA4 + col * 36;
            CELL_XY[row * 14 + 8 + col * 2 + 1] = -1 + row * 34;
        }
    CUR_LIST = 1;
    CUR_MODE = 0;
    CUR_COL = 0;
    CUR_ROW = 0;
    *(s16 *)(CUR + 10) = 36;
    *(s16 *)(CUR + 12) = 23;
    *(s16 *)(CUR + 14) = 34;
    *(s16 *)(CUR + 16) = 23;
    *(s16 *)(CUR + 18) = 40;
    *(s16 *)(CUR + 20) = 23;
    CURSOR = x003_export32(WIN_ACTIVE, 0, 36, 36, 0);
    xy = CELL_XY + CUR_ROW * 14 + CUR_COL * 2;
    x003_export33(CURSOR, xy[0], xy[1], CUR_Z);
    x026_info_draw(GRID[CUR_ROW * 7 + CUR_COL]);
    if (OPT(RESERVES_ALWAYS)) res_arrows();
}

/* a cursor put on the current cell (with the move sound) and the member's window for it */
static inline __attribute__((always_inline)) void cur_place(u32 cursor)
{
    s32 *xy;

    s1st_sound(0x200);
    xy = CELL_XY + CUR_ROW * 14 + CUR_COL * 2;
    x003_export33(cursor, xy[0], xy[1], CUR_Z);
    x026_info_draw(GRID[CUR_ROW * 7 + CUR_COL]);
}

/* the pad's direction (0 left, 1 right, 2 up, 3 down). The cursor goes over the party's cells and on into the
 * reserve's (right from column 3, when the reserve isn't empty, to its lowest filled row; left in the reserve skips
 * back over the empty cells to the party's); down onto an empty cell stays (the sound plays). With the second cursor
 * out (CUR_MODE 1) it stays in its list, on filled cells */
ORIG(0x06079290) void x026_cursor_move(s32 dir)
{
    s16 old;

    dir = (s8)dir;
    if (CUR_MODE == 0) {
        switch ((u32)dir) {
        case 0:
            if (--CUR_COL < 0) {
                CUR_COL = 0;
                break;
            }
            if (GRID[CUR_ROW * 7 + CUR_COL] == -1 && CUR_LIST == 2)
                do {
                    if (--CUR_COL < 0) {
                        CUR_COL = 3;
                        CUR_ROW--;
                    }
                } while (GRID[CUR_ROW * 7 + CUR_COL] == -1);
            cur_place(CURSOR);
            CUR_LIST = CUR_COL > 3 ? 2 : 1;
            break;
        case 1:
            old = CUR_COL;
            CUR_COL = old + 1;
            if (CUR_COL > 6) {
                CUR_COL = old;
                break;
            }
            if (GRID[CUR_ROW * 7 + CUR_COL] == -1) {
                if (CUR_LIST != 1) {
                    CUR_COL--;
                    break;
                }
                if (!RESERVE_N) {
                    CUR_COL = old;
                    break;
                }
                CUR_COL = 4;
                while (GRID[CUR_ROW * 7 + 4] == -1) CUR_ROW--;
            }
            cur_place(CURSOR);
            CUR_LIST = CUR_COL > 3 ? 2 : 1;
            break;
        case 2:
            if (OPT(RESERVES_ALWAYS) && CUR_LIST == 2 && CUR_ROW == 0 && RES_TOP > 0) {
                x026_cno_err(-2);             /* the reserve's page before, the cursor on its bottom row */
                break;
            }
            if (--CUR_ROW < 0) {
                CUR_ROW = 0;
                break;
            }
            cur_place(CURSOR);
            break;
        case 3:
            if (OPT(RESERVES_ALWAYS) && CUR_LIST == 2 && CUR_ROW == 2 && (RES_TOP + 3) * 3 < RES_ALLN) {
                x026_cno_err(2);              /* the next page, the cursor on its top row */
                break;
            }
            old = CUR_ROW;
            CUR_ROW = old + 1;
            if (CUR_ROW > 2) {
                CUR_ROW = old;
                break;
            }
            if (GRID[CUR_ROW * 7 + CUR_COL] == -1) CUR_ROW = old;
            cur_place(CURSOR);
            break;
        }
    }
    if (CUR_MODE != 1) return;
    switch ((u32)dir) {
    case 0:
        old = CUR_COL;
        CUR_COL = old - 1;
        if (CUR_LIST == 1) {
            if (CUR_COL < 0) {
                CUR_COL = 0;
                return;
            }
        } else if (CUR_COL <= 3) {
            CUR_COL = old;
            return;
        }
        cur_place(CURSOR2);
        break;
    case 1:
        old = CUR_COL;
        CUR_COL = old + 1;
        if (CUR_COL > (CUR_LIST == 1 ? 3 : 6) || GRID[CUR_ROW * 7 + CUR_COL] == -1) {
            CUR_COL = old;
            return;
        }
        cur_place(CURSOR2);
        break;
    case 2:
        if (OPT(RESERVES_ALWAYS) && CUR_LIST == 2 && CUR_ROW == 0 && RES_TOP > 0) {
            x026_cno_err(-2);
            break;
        }
        if (--CUR_ROW < 0) {
            CUR_ROW = 0;
            return;
        }
        cur_place(CURSOR2);
        break;
    case 3:
        if (OPT(RESERVES_ALWAYS) && CUR_LIST == 2 && CUR_ROW == 2 && (RES_TOP + 3) * 3 < RES_ALLN) {
            x026_cno_err(2);
            break;
        }
        old = CUR_ROW;
        CUR_ROW = old + 1;
        if (GRID[CUR_ROW * 7 + CUR_COL] == -1 || CUR_ROW > 2) {
            CUR_ROW = old;
            return;
        }
        cur_place(CURSOR2);
        break;
    }
}

/* the member's window: name, class, level, HP, MP, attack, defence, agility, move, critical, luck (X002 record),
 * then the items' and spells' icons (labels 0x4F, 0x58) */
ORIG(0x06079880) void x026_info_draw(s32 id)
{
    s16 k;
    LVL_L_DECL;                                 /* outside the #if: the PC turns option blocks into if blocks */

    id = (s16)id;
    x003_export6(WIN_INFO);
    x003_style_reset();
    x003_colour(6);
    x003_msg_arg_set(id, 1);
    x003_text_at(0x137, WIN_INFO, 4, 0);
    x003_colour(4);
    x003_text_at(x026_rec_u8(id, -8) + 0x19F, WIN_INFO, 106, 0);
    x003_colour(6);
#if OPT_FIX_LEVEL_LABEL                         /* "Lv" on the disc: an "L" built here (FIX_LEVEL_LABEL) */
    LVL_L_SET();
    x003_string(LVL_L_STR, WIN_INFO, 0xD2, 0);
#else
    x003_string(S_LV, WIN_INFO, 0xD2, 0);
#endif
    x003_number(x026_rec_u8(id, -109), 0, WIN_INFO, 0xE6, 0);
    x003_colour(14);
    x003_string(S_HP, WIN_INFO, 12, 20);
    x003_number(x026_rec_s16(id, 2), 2, WIN_INFO, 32, 20);
    x003_string(S_SLASH, WIN_INFO, 60, 20);
    x003_number(x026_rec_s16(id, -112), 2, WIN_INFO, 68, 20);
    x003_string(S_MP, WIN_INFO, 12, 35);
    x003_number(x026_rec_u8(id, 4), 2, WIN_INFO, 32, 35);
    x003_string(S_SLASH, WIN_INFO, 60, 35);
    x003_number(x026_rec_u8(id, -110), 2, WIN_INFO, 68, 35);
    x003_text_at(0x81, WIN_INFO, 106, 20);
    x003_number(x026_rec_u8(id, 5), 2, WIN_INFO, 0x98, 20);
    x003_text_at(0x82, WIN_INFO, 106, 35);
    x003_number(x026_rec_u8(id, 6), 2, WIN_INFO, 0x98, 35);
    x003_text_at(0x9F, WIN_INFO, 106, 50);
    x003_number(x026_rec_u8(id, 7), 2, WIN_INFO, 0x98, 50);
    x003_text_at(0xA0, WIN_INFO, 12, 50);
    x003_number(x026_rec_u8(id, 8), 1, WIN_INFO, 76, 50);
    x003_text_at(0xA2, WIN_INFO, 106, 65);
    x003_number(x026_rec_u8(id, 9), 1, WIN_INFO, 0xA0, 65);
    x003_text_at(0xA1, WIN_INFO, 12, 65);
    x003_number(x026_rec_u8(id, 21), 1, WIN_INFO, 76, 65);
    for (k = 0; *(volatile s16 *)(FACES + k * 76) != id; k++);     /* found and not used */
    x003_text_at(0x4F, WIN_INFO, 0xC2, 13);
    x026_cell_draw(3, 0, id);
    x026_cell_draw(3, 1, id);
    x026_cell_draw(3, 3, id);
    x026_cell_draw(3, 4, id);
    x003_text_at(0x58, WIN_INFO, 0xF2, 13);
    x026_cell_draw(3, -1, id);
}

/* a sprite command's picture: (mode +20, kind +26, the laid-out handle) */
#define CMD_PIC(c, mode, kind, handle)                                                                               \
    do {                                                                                                             \
        *(s16 *)((c) + 20) = (mode);                                                                                 \
        *(s16 *)((c) + 26) = (kind);                                                                                 \
        *(s16 *)((c) + 24) = (handle) >> 3;                                                                          \
        *(s16 *)((c) + 46) = 0;                                                                                      \
    } while (0)

/* a cell: list 1 the party's (idx 0-11), 2 the reserve's (0-8): the member's face, or the dot (an empty cell; a
 * member without a face, 0xE0); list 3 the member's window: its two items' and four spells' icons, or the dot (idx not
 * used) */
ORIG(0x06079B78) void x026_cell_draw(s32 list, s32 idx, s32 id)
{
    s16 k = 0;
    u8 *f, *c;

    list = (s8)list;
    if (id != -1 || FACE_OFFS[id * 4] != -1)
        while (FACE_ID(FACES + k * 76) != id) k++;
    if (list == 2 || list == 1) {
        u8 **cmds = list == 2 ? RESERVE_CMDS : ACTIVE_CMDS;
        if (id == -1)
            CMD_PIC(cmds[idx], 0xA0, 0x108, DOT_HANDLE);
        else if (FACE_OFFS[id * 4 + x002_class_tier(id)] == -1)
            CMD_PIC(cmds[idx], 0xE0, 0x108, DOT_HANDLE);
        else
            CMD_PIC(cmds[idx], 0xE0, 0x420, FACE_LAYOUT(FACES + k * 76));
    } else if (list == 3) {
        f = FACES + k * 76;
        c = STATE_CMDS[2];
        if (FACE_ITEM(f, 0)) CMD_PIC(c, 0xA0, 0x318, FACE_ITEM_LAYOUT(f, 0));
        else CMD_PIC(c, 0xA0, 0x108, DOT_HANDLE);
        c = STATE_CMDS[5];
        if (FACE_ITEM(f, 1)) CMD_PIC(c, 0xA0, 0x318, FACE_ITEM_LAYOUT(f, 1));
        else CMD_PIC(c, 0xA0, 0x108, DOT_HANDLE);
        c = STATE_CMDS[0];
        if (FACE_SPELL(f, 0)) CMD_PIC(c, 0xA0, 0x318, FACE_SPELL_LAYOUT(f, 0));
        else CMD_PIC(c, 0xA0, 0x108, DOT_HANDLE);
        c = STATE_CMDS[1];
        if (FACE_SPELL(f, 1)) CMD_PIC(c, 0xA0, 0x318, FACE_SPELL_LAYOUT(f, 1));
        else CMD_PIC(c, 0xA0, 0x108, DOT_HANDLE);
        c = STATE_CMDS[3];
        if (FACE_SPELL(f, 2)) CMD_PIC(c, 0xA0, 0x318, FACE_SPELL_LAYOUT(f, 2));
        else CMD_PIC(c, 0xA0, 0x108, DOT_HANDLE);
        c = STATE_CMDS[4];
        if (FACE_SPELL(f, 3)) CMD_PIC(c, 0xA0, 0x318, FACE_SPELL_LAYOUT(f, 3));
        else CMD_PIC(c, 0xA0, 0x108, DOT_HANDLE);
    }
}

/* OPT_RESERVES_ALWAYS (round 41, R5 "A, leaders and Gracia"; O127): every hero (0, 0x14, 7), the force's leader (game state
 * +0x100) and Gracia (0x1F) stay in the party: their party cells refuse confirm. The original locks one hero's cell and
 * Gracia's (LEAD_CELLS, the last hero x026_grid_build finds), so a force holding two heroes left one pickable. A hero in the
 * reserve (X002's fit keeps only +0x100) can still be brought in */
static inline __attribute__((always_inline)) s32 x026_locked(s32 id)
{
    return id == 0 || id == 0x14 || id == 7 || id == 0x1F || id == GS[0x100];
}

/* the pad's confirm (key 1) and cancel (0). Confirm on a cell other than the hero's and Gracia's picks it (the first
 * cursor stays there, a little bigger) and puts the second cursor on the other list's first cell (none when the
 * reserve is empty); confirm with the second cursor out swaps the two members (X002 exports 25 and 24, the cells,
 * the grid), both cursors big for 10 frames, then the cursor back on the first one. Cancel puts the second cursor
 * away, or leaves the screen (-1) */
__attribute__((optimize("no-bit-tests")))   /* x026_locked's == chain as compares: a bit mask needs libgcc's variable shift */
ORIG(0x06079F20) s32 x026_confirm(s32 key)
{
    s32 *xy;
    s16 *pr, *pc, *rr, *rc, t;

    key = (s8)key;
    if (key == 0) {
        if (CUR_MODE == 0) {
            x026_close();
            x022_portraits_close_all();
            x022_portraits_reset();
            return -1;
        }
        if (CUR_MODE != 1) return 0;
        s1st_sound(0x202);
        x003_export34(CURSOR2);
        CUR_COL = CUR_SAVE_COL;
        CUR_ROW = CUR_SAVE_ROW;
        *(s16 *)(CURSOR + 16) = CUR_SIZE(0);
        *(s16 *)(CURSOR + 18) = CUR_SIZE(0);
        xy = CELL_XY + CUR_ROW * 14 + CUR_COL * 2;
        x003_export33(CURSOR, xy[0], xy[1], CUR_Z);
        CUR_MODE = 0;
        CUR_LIST = CUR_LIST == 1 ? 2 : 1;
        x026_info_draw(GRID[CUR_ROW * 7 + CUR_COL]);
        return 0;
    }
    if (key != 1) return 0;
    if (OPT(RESERVES_ALWAYS) ? CUR_COL <= 3 && x026_locked(GRID[CUR_ROW * 7 + CUR_COL])
                             : (CUR_COL == LEAD_CELLS[0] && CUR_ROW == LEAD_CELLS[1]) ||
                                   (CUR_COL == LEAD_CELLS[2] && CUR_ROW == LEAD_CELLS[3])) {
        s1st_sound(0x202);
        return 0;
    }
    if (CUR_MODE == 0) {
        CUR_SAVE_COL = CUR_COL;
        CUR_SAVE_ROW = CUR_ROW;
        *(s16 *)(CURSOR + 16) = CUR_SIZE(2);
        *(s16 *)(CURSOR + 18) = CUR_SIZE(2);
        xy = CELL_XY + CUR_ROW * 14 + CUR_COL * 2;
        x003_export33(CURSOR, xy[0] + 1, xy[1] + 1, CUR_SIZE(3));
        CURSOR2 = x003_export32(WIN_ACTIVE, 0, CUR_SIZE(0), CUR_SIZE(0), 0);
        if (CUR_LIST == 1) {
            if (RESERVE_N <= 0) return 0;
            s1st_sound(0x201);
            CUR_COL = 4;
            CUR_ROW = 0;
            x003_export33(CURSOR2, CELL_XY[8], CELL_XY[9], CUR_Z);
            x026_info_draw(GRID[CUR_ROW * 7 + CUR_COL]);
            CUR_LIST = 2;
        } else {
            s1st_sound(0x201);
            CUR_COL = 0;
            CUR_ROW = 0;
            x003_export33(CURSOR2, CELL_XY[0], CELL_XY[1], CUR_Z);
            x026_info_draw(GRID[CUR_ROW * 7 + CUR_COL]);
            CUR_LIST = 1;
        }
        CUR_MODE = 1;
        return 0;
    }
    if (CUR_MODE != 1) return 0;
    s1st_sound(0x201);
    if (CUR_LIST == 1) {                    /* the party's cell (p) goes to the reserve, the reserve's (r) comes in */
        pr = &CUR_ROW, pc = &CUR_COL, rr = &CUR_SAVE_ROW, rc = &CUR_SAVE_COL;
    } else {
        pr = &CUR_SAVE_ROW, pc = &CUR_SAVE_COL, rr = &CUR_ROW, rc = &CUR_COL;
    }
    x002_bench(GRID[*pr * 7 + *pc]);
    x002_unbench(GRID[*rr * 7 + *rc]);
    x026_cell_draw(1, *pr * 4 + *pc, GRID[*rr * 7 + *rc]);
    x026_cell_draw(2, *rr * 3 + *rc - 4, GRID[*pr * 7 + *pc]);
    t = GRID[*rr * 7 + *rc];
    GRID[*rr * 7 + *rc] = GRID[*pr * 7 + *pc];
    GRID[*pr * 7 + *pc] = t;
    if (OPT(RESERVES_ALWAYS)) RES_ALL[RES_TOP * 3 + *rr * 3 + *rc - 4] = GRID[*rr * 7 + *rc];   /* the benched one in its place */
    *(s16 *)(CURSOR + 16) = CUR_SIZE(4);
    *(s16 *)(CURSOR + 18) = CUR_SIZE(4);
    *(s16 *)(CURSOR2 + 16) = CUR_SIZE(4);
    *(s16 *)(CURSOR2 + 18) = CUR_SIZE(4);
    xy = CELL_XY + CUR_SAVE_ROW * 14 + CUR_SAVE_COL * 2;
    x003_export33(CURSOR, xy[0] - 2, xy[1] - 2, CUR_SIZE(5));
    xy = CELL_XY + CUR_ROW * 14 + CUR_COL * 2;
    x003_export33(CURSOR2, xy[0] - 2, xy[1] - 2, CUR_SIZE(5));
    s1st_frame_wait(10);
    x003_export34(CURSOR);
    x003_export34(CURSOR2);
    CURSOR = x003_export32(WIN_ACTIVE, 0, CUR_SIZE(0), CUR_SIZE(0), 0);
    xy = CELL_XY + CUR_ROW * 14 + CUR_COL * 2;
    x003_export33(CURSOR, xy[0], xy[1], CUR_Z);
    CUR_COL = CUR_SAVE_COL;
    CUR_ROW = CUR_SAVE_ROW;
    xy = CELL_XY + CUR_ROW * 14 + CUR_COL * 2;
    x003_export33(CURSOR, xy[0], xy[1], CUR_Z);
    x026_info_draw(GRID[CUR_ROW * 7 + CUR_COL]);
    CUR_LIST = CUR_LIST == 1 ? 2 : 1;
    CUR_MODE = 0;
    return 0;
}

/* each frame: with the second cursor out, the first one's +22 cleared */
ORIG(0x0607A3F8) void x026_idle(void)
{
    if (CUR_MODE == 1) *(s16 *)(CURSOR + 22) = 0;
}

/* the screen closed: the cursor, the three windows, the faces' and their icons' handles (members with a face only),
 * the dot */
ORIG(0x0607A418) void x026_close(void)
{
    s32 i, id;
    s16 k;
    u8 *f;

    if (OPT(RESERVES_ALWAYS)) {             /* the arrows too, and every member's icons (x026_cno_err's close) */
        x026_cno_err(RES_CLOSE);
        return;
    }
    x003_export34(CURSOR);
    x003_window_close_se(WIN_ACTIVE);
    x003_window_close_se(WIN_RESERVE);
    x003_window_close_se(WIN_INFO);
    for (i = 0; i < ACTIVE_N; i = (s8)(i + 1)) {
        id = ACTIVE[i];
        if (FACE_OFFS[id * 4 + x002_class_tier(id)] > 0) {
            for (k = 0; FACE_ID(FACES + k * 76) != id; k++);
            f = FACES + k * 76;
            s1st_text_free(FACE_HANDLE(f));
            s1st_text_free(*(s32 *)(f + 20));
            s1st_text_free(*(s32 *)(f + 24));
            s1st_text_free(*(s32 *)(f + 44));
            s1st_text_free(*(s32 *)(f + 48));
            s1st_text_free(*(s32 *)(f + 52));
            s1st_text_free(*(s32 *)(f + 56));
        }
    }
    for (i = 0; i < RESERVE_N; i = (s8)(i + 1)) {
        id = RESERVE[i];
        if (FACE_OFFS[id * 4 + x002_class_tier(id)] > 0) {
            for (k = 0; FACE_ID(FACES + k * 76) != id; k++);
            f = FACES + k * 76;
            s1st_text_free(FACE_HANDLE(f));
            s1st_text_free(*(s32 *)(f + 20));
            s1st_text_free(*(s32 *)(f + 24));
            s1st_text_free(*(s32 *)(f + 44));
            s1st_text_free(*(s32 *)(f + 48));
            s1st_text_free(*(s32 *)(f + 52));
            s1st_text_free(*(s32 *)(f + 56));
        }
    }
    s1st_text_free(DOT_HANDLE0);
}

/* export 0: the party screen (the text reset, the party trimmed to 12) */
ORIG(0x0607A580) void x026_party_screen(void)
{
    x003_export0(0);
    x002_party_resize(12);
    x026_screen();
}

#define M_W(m, off)         (*(s32 *)((u8 *)(m) + (off)))

/* export 1: the HQ's menu (the record 0x0607F200; messages 0x42-0x45, images 0x0607DC84; X021's command menu, export
 * 18, with X026's images) through X021's icon menu. Returns the icon, -1 closed */
ORIG(0x0607A5A8) s32 x026_hq_menu(void)
{
    u8 *m = (u8 *)0x0607F200;
    s32 i, r, row, v;

    s1st_decompress(0x0607DC84, 0x060BE000);
    M_W(m, 0xDC) = 0;
    for (i = 0; i <= 3; i++) M_W(m, 0xF4 + 4 * i) = 0x42 + i;
    for (row = 0, v = 32; row <= 1; row++)
        for (i = 0; i <= 3; i++) M_W(m, 0x74 + 16 * row + 4 * i) = v++;
    x021_menu_open(m);
    r = x021_icon_menu(m, 0, 0);
    s1st_frame_wait(1);
    for (row = 0; row <= 1; row++)
        for (i = 0; i <= 3; i++) s1st_text_free(M_W(m, 32 + 16 * row + 4 * i));
    return r;
}

/* 1 when the member holds anything (record +0x30, +0x2C or +0x2E) */
ORIG(0x0607A67C) s32 x026_has_items(s32 id)
{
    if (*(s16 *)(x002_record(id) + 48)) return 1;
    if (*(s16 *)(x002_record(id) + 44)) return 1;
    if (*(s16 *)(x002_record(id) + 46)) return 1;
    return 0;
}

/* the gold changed by n (kept within 0-999,999), the coin sound, the gold window redrawn (nothing refers to it) */
ORIG(0x0607A6C4) void x026_gold_add(s32 n)
{
    s32 v = *(s32 *)(GS + 12) + n;

    *(s32 *)(GS + 12) = v;
    if (v < 0) *(s32 *)(GS + 12) = 0;
    if (*(s32 *)(GS + 12) > 999999) *(s32 *)(GS + 12) = 999999;
    s1st_sound(0x21C);
    x026_gold_draw(0, 0);
}

/* ---- the depot (exports 2 and 3) ------------------------------------------------------------------------------- */

#define x003_say_at(k)      x003_say(DEPOT_MSG + (k), DEPOT_POS, 20, 0x81)
#define WIN_CLEAR(w)        x003_export8((w), 0, 0, *(s16 *)((w) + 8), *(s16 *)((w) + 10))

/* OPT_HQ_SELL (options.h; plan K16, the owner's Skills sheet 6 Dec 2026): X in the withdraw's item list sells the item */
#define HQ_SELL_KEY         0x40                    /* the X button (the pad's raw bit; GS +0x10A, the field camera's zoom) */
#define HQ_SELL_MARK        0x10000                 /* x026_depot_pick's result: the item | this when X picked it */
#define HQ_SELL_MSG         0x87F                   /* shared line hq_sell (weapon-type name 0x81B + 100): "Sell the {item} for {price} gold?" */
#define HQ_NO_SALE_MSG      0x880                   /* shared line hq_no_sale (0x81B + 101): "The {item} can't be sold." */

#include "hq_sell.h"        /* OPT_HQ_SELL: the pending total (hqs_add) */
/* OPT_HQ_SELL: the depot's item sold as a shop buys it (x023_sell's rule, X023 0x060795A4: 3/4 of item row +0, rounded down,
 * or SELL_RETURN's share; a price of 0 refused, the shop's "never put a price on that"). The question with the item's name
 * (argument kind 2, {0014}) and the price (kind 5, {0016}); Yes: one copy out of the depot (X002 export 75), a rare item (row
 * +3 bit 4) into the deals as X023's sale does (export 50), the price onto the pending total (hq_sell.h: paid into the gold, capped at 999,999 as x023_gold_add, at the next
 * scene change, X002 / X039's leave window) with the shop's sale sound 0x276 (an effect of SEQ bank 0, loaded everywhere); No: nothing. The depot stores kinds, so no word here is tempered
 * (BLACKSMITH's 1.5 x sale price never applies) */
static inline __attribute__((always_inline)) void hq_sell(s32 item)
{
    u32 price = *(u16 *)x002_item(item);

    x003_msg_arg_set(item, 2);
    if (!price) {
        x003_say(HQ_NO_SALE_MSG, DEPOT_POS, 20, 0x81);
        return;
    }
    price = OPT(SELL_RETURN) ? price * OPT(SELL_RETURN) / 100 : price * 3 >> 2;
    x003_msg_arg_set(price, 5);
    if (x026_question(HQ_SELL_MSG, 0x73)) return;
    x002_depot_remove(item);
    x002_deal_add(item);
    hqs_add(GS, price);                 /* (round 94 HQS1: the gold waits; X002 pays it at the next scene change) */
    s1st_sound(0x276);
}

/* export 2: the depot's withdraw (msg the scene's first line, arg its first label). An item from the depot (-1
 * leaves), a member for it (-1 back to the items); the item into the member's bag (a full bag: the line +3 or +9,
 * another member); a usable item goes in at once; equipment the member can't wear asks first (+4 or +10), equipment
 * it can asks to put it on (+6; a cursed item's line 0x8BD), and then whether the old one goes to the depot (+8). The
 * line +7 when the depot is empty. Returns 0, -1 for an empty depot */
ORIG(0x0607A70C) s32 x026_withdraw(s32 msg, s32 arg)
{
    s32 pos[2], n, item, m = 0, who, slot, r, old, broken = 0;

    pos[0] = 0;
    pos[1] = 0;
    n = x026_depot_count();
    DEPOT_MSG = msg;
    DEPOT_ARG = arg;
    x026_depot_init();
    if (!n) {
        x003_say_at(7);
        return -1;
    }
    x003_say_at(0);
    for (;;) {
        item = x026_depot_pick(0, &pos[0], &pos[1]);
        x003_close_all();
        if (item == -1) break;
        if (OPT(HQ_SELL) && (item & HQ_SELL_MARK)) {    /* HQ_SELL: X on the item: offered for sale, then the list again */
            hq_sell(item ^ HQ_SELL_MARK);
            if (!x026_depot_count()) break;
            x003_say_at(0);
            goto again;
        }
        x002_item(item);
        x026_info_y(0);
        broken = 0;
    member_said:
        x003_say_at(2);
    member:
        m = x026_member_pick(0, m, item);
        x003_close_all();
        if (m == -1) {
            x026_depot_close(1);
            x003_say_at(0);
            m = 0;
            goto again;
        }
        who = MEMBER_IDS[m];
        slot = x002_give_item(who, item);
        if (slot == -1) {
            x003_msg_arg_set(who, 1);
            x003_say_at(x026_alt_line(who) ? 9 : 3);
            x026_item_window(item);
            x026_info_y(0);
            x008_icons_free();
            goto member;
        }
        if (x002_item(item)[2] == 1) {
            WIN_CLEAR(WIN_P);
            x026_panel_items(WIN_P, m, item, 0, 0);
            x003_say_at(5);
            x002_depot_remove(item);
            x003_close_all();
            goto next;
        }
        if (x002_can_equip(who, item)) {
            x026_windows3_close();
            x003_msg_arg_set(who, 1);
            r = x026_question(DEPOT_MSG + (x026_alt_line(who) ? 10 : 4), 0x73);
            x026_item_window(item);
            x026_info_y(0);
            if (r) {
                x002_item_remove(who, slot);
                x008_icons_free();
                goto member_said;
            }
            x002_depot_remove(item);
            WIN_CLEAR(WIN_P);
            x026_panel_items(WIN_P, m, item, 0, 0);
            x003_say_at(5);
            goto next;
        }
        x002_depot_remove(item);
        WIN_CLEAR(WIN_P);
        x026_panel_items(WIN_P, m, item, 0, 0);
        x003_say_at(5);
        x003_close_all();
        x026_windows3_close();
        old = *(s16 *)(x002_record(who) + 44 + 2 * x002_equip_slot(item));
        r = x002_item(old)[3];
        if (old & 0x4000) broken = 1;
        if (r & 9) goto next;
        x003_msg_arg_set(who, 1);
        if (x026_question(DEPOT_MSG + 6, 0x73)) goto next;
        old = *(s16 *)(x002_record(who) + 44 + 2 * x002_equip_slot(item));
        x002_equip(who, slot);
        if (x002_item(item)[3] & 1) {
            s1st_sound(0x104);
            x003_style_reset();
            x003_msg_arg_set(who, 1);
            x003_say(0x8BD, 0xA0, 112, 1);
        }
        WIN_CLEAR(WIN_P);
        x026_panel_items(WIN_P, m, item, 0, 0);
        s1st_frame_wait(10);
        x003_close_all();
        if (!broken && old) x026_old_to_depot(who, m, slot, old);
    next:
        x026_depot_close(1);
        if (!x026_depot_count()) break;
        x003_say_at(0);
    again:
        x026_info_y(1);
    }
    x026_windows3_close();
    return 0;
}

/* export 3: the depot's deposit. A member (-1 leaves) with something, then one of its items (-1 back): the key items
 * 0x100 and 0x12A (+5), cursed or locked equipment (+3), a broken item (+4) and an item the depot holds its most of
 * (+2) stay; the rest goes in (equipment taken off, the stats recomputed) */
ORIG(0x0607ABC4) s32 x026_deposit(s32 msg, s32 arg)
{
    s32 m = 0, who, k, w12, item;

    DEPOT_MSG = msg;
    DEPOT_ARG = arg;
    x026_depot_init();
    x003_say_at(0);
    for (;;) {
        x026_face_close(0);
        m = x026_member_pick(1, m, 0);
        if (m == -1) {
            x003_close_all();
            break;
        }
        s1st_frame_wait(2);
        who = MEMBER_IDS[m];
        if (!x026_has_items(who)) {
            x008_icons_free();
            continue;
        }
        x026_depot_close(0);
        for (;;) {
            k = x026_slot_pick(m, 1);
            x003_close_all();
            if (k == -1) {
                x026_windows3_close();
                x026_face_close(0);
                x003_say_at(1);
                break;
            }
            w12 = *(s16 *)(x002_record(who) + 44 + 2 * k);
            item = *(s16 *)(x002_record(who) + 44 + 2 * k) & ITEM_ID_MASK;
            if (item == 0x100 || item == 0x12A) {
                x003_msg_arg_set(item, 2);
                x003_say_at(5);
                x003_say_at(1);
                x026_windows3_close();
                break;
            }
            if (k <= 1 && ((x002_item(item)[3] & 1) || (x002_item(item)[3] & 8))) {
                x003_msg_arg_set(item, 2);
                x003_say_at(3);
                x003_say_at(1);
                x026_windows3_close();
                break;
            }
            if (w12 & 0x4000) {
                x003_say_at(4);
                x003_say_at(1);
                x026_windows3_close();
                break;
            }
            if (x026_depot_full(item)) {
                x003_msg_arg_set(item, 2);
                x003_say_at(2);
                x003_say_at(1);
                x026_windows3_close();
                break;
            }
#if OPT_BLACKSMITH
            /* a tempered weapon (blacksmith.h): the depot stores kinds, so it asks first (shared line 0x821, where the broken refusal
             * would play); yes stores it untempered (the word's bit 12 goes with the cleared slot), no keeps it in the hands / bag */
            if (BS_TEMPERED(w12) && x026_question(BS_STORE_MSG, 0x73)) {
                x003_say_at(1);
                x026_windows3_close();
                break;
            }
#endif
            if (k <= 1) {
                *(s16 *)(x002_record(who) + 44 + 2 * k) = 0;
                x002_recompute(who);
            } else
                x002_item_remove(who, k - 2);
            x026_icons7_free();
            x002_depot_add(item);
            x003_say_at(0);
            if (!x026_has_items(who)) {
                x026_windows3_close();
                break;
            }
        }
    }
    x026_depot_close(1);
    x026_windows3_close();
    return 0;
}

/* after equipping: the old equipment (in the bag's slot now) offered to the depot (+8) unless the depot holds more than
 * 8 of it or it is a key item */
ORIG(0x0607AEA0) void x026_old_to_depot(s32 who, s32 m, s32 slot, s32 old)
{
#ifdef PLATFORM_PC
    /* (P1b A, 15 Dec 2026; x002.c PC_COUNTS) not offered when the depot holds its most of the piece (PC_DEPOT_MOST, 99; the Base
     * editions 9), or more than 8 of a row flag 0x80 piece (the game's own rule for those, though the depot keeps 99 of them) */
    if (x002_depot_count(old, 0) > (x002_item(old)[3] & 0x80 ? 8 : PC_DEPOT_MOST - 1)) return;
#else
    if (x002_depot_count(old, 0) > 8) return;
#endif
    if (old == 0x100 || old == 0x12A) return;
    x003_msg_arg_set(old, 2);
    if (x026_question(DEPOT_MSG + 8, 0x73)) return;
    x026_item_window(old);
    x026_info_y(0);
    x002_item_remove(who, slot);
    WIN_CLEAR(WIN_P);
    x026_panel_items(WIN_P, m, 0, 0, 0);
    x002_depot_add(old);
}

/* 1 for a member that takes the other lines: Gracia (31), 0x35, or force 2's leader when the member is in force 2 */
ORIG(0x0607AF68) s32 x026_alt_line(s32 id)
{
    s32 f = (s8)x002_nibble(id * 4);

    if (id == 31 || id == 53) return 1;
    if (f != 2) return 0;
    return GS[0x100] == id;
}

/* 1 when the depot holds its most of the item (9, 99 for flag 0x80 items; debug lines "ItemNomal", "ItemExtend") */
ORIG(0x0607AFC8) s32 x026_depot_full(s32 item)
{
    s32 most;

    s1st_debug_print(S_ITEM_NORMAL, 15, 15);
    most = 9;
    if (x002_item(item)[3] & 0x80) {
        s1st_debug_print(S_ITEM_EXTEND, 15, 15);
        most = 99;
    }
#ifdef PLATFORM_PC
    else most = PC_DEPOT_MOST;                  /* (P1b A: 99, the Base editions 9; x002.c PC_COUNTS) */
    return x002_depot_count(item, 0) >= most;   /* (a count above the most, from a game saved with more: full as well) */
#else
    return x002_depot_count(item, 0) == most;
#endif
}

/* 1 for a member with a status (record +0xA6 above 0 or +0xA3 set) */
ORIG(0x0607B028) s32 x026_ailing(s32 id)
{
    u8 *rec = x002_record(id);

    if ((s8)rec[0xA6] > 0) return 1;
    if (rec[0xA3]) return 1;
    return 0;
}

/* a member's name colour: 3 down (HP 0), 5 with a status, else the default */
ORIG(0x0607B058) void x026_name_colour(s32 id)
{
    u8 *rec = x002_record(id);

    x003_style_reset();
    if (!*(s16 *)(rec + 0x82)) {
        x003_colour(3);
        return;
    }
    if (x026_ailing(id)) x003_colour(5);
}

/* a member picked from the list (mode passed to the panel; start the cursor's member; item the panel's): the face, the
 * list and the panel windows made once, then the pad (0x060214B4) up and down until confirm (the member's index) or
 * cancel (-1) */
ORIG(0x0607B0A8) s32 x026_member_pick(s32 mode, s32 m, s32 item)
{
    s32 moved = 0;
    u16 pad;

    x008_icons_load();
    if (!m) {
        LIST_TOP = 0;
        LIST_CUR = 0;
    }
    x017_export6();
    if (!WIN_FACE) {
        WIN_FACE = x003_export3(42, 0xAC, 64, 64, 2);
        if (!WIN_FACE) return m;
        x017_face(WIN_FACE, FACE_BUF, MEMBER_IDS[m], 32, 32, 0);
    }
    if (!WIN_LIST) {
        WIN_LIST = x003_export3(126, 0xB4, 79, 80, 0);
        if (!WIN_LIST) return m;
    }
    if (!WIN_P) {
        WIN_P = x003_export3(0xF3, 0xB4, 0x80, 80, 0);
        if (!WIN_P) return m;
        x026_panel(WIN_P, mode, m, item, 0);
    }
    if (!LIST_CURSOR) LIST_CURSOR = x003_export32(WIN_LIST, 0, 78, 15, 0);
    x026_list_draw(WIN_LIST, LIST_TOP);
    x003_export33(LIST_CURSOR, 0, LIST_CUR * 15 + 4, 6);
    for (;;) {
        s1st_frame_wait(1);
        s1st_11560();
        pad = PAD_REPEAT;
        if ((u16)(pad & *(u16 *)(GS + 0x106))) {
            s1st_load_wait();
            m = -1;
            s1st_sound(0x201);
            break;
        }
        if ((u16)(pad & *(u16 *)(GS + 0x104))) {
            s1st_load_wait();
            s1st_sound(0x201);
            break;
        }
        if (pad & 0x1000) {
            s1st_sound(0x200);
            if (m) {
                m--;
                moved = 1;
                LIST_CUR--;
            }
        }
        if (PAD_REPEAT & 0x2000) {
            s1st_sound(0x200);
            if (m < MEMBER_N - 1) {
                m++;
                moved = 1;
                LIST_CUR++;
            }
        }
        if (moved == 1) {
            if (LIST_CUR == -1) {
                LIST_TOP--;
                LIST_CUR = 0;
            } else if (LIST_CUR == 5) {
                LIST_TOP++;
                LIST_CUR = 4;
            }
            x026_list_draw(WIN_LIST, LIST_TOP);
            x026_panel(WIN_P, mode, m, item, 1);
            x017_face(WIN_FACE, FACE_BUF, MEMBER_IDS[m], 32, 32, 1);
            s1st_frame_wait(2);
            x003_export33(LIST_CURSOR, 0, LIST_CUR * 15 + 4, 6);
            moved = 0;
        }
    }
    s1st_load_wait();
    return m;
}

/* the panel beside the list by mode: 0, 3, 5 the equipment comparison, 1, 2, 4 the items, others the class (the
 * Reserves' "next class" panel no caller asks for) */
ORIG(0x0607B380) __attribute__((optimize("no-bit-tests"))) s32 x026_panel(u32 win, s32 mode, s32 m, s32 item,
                                                                       s32 flag)
{
    if (mode == 0 || mode == 3 || mode == 5)
        x026_panel_equip(win, m, item, flag, mode);
    else if (mode == 1 || mode == 2 || mode == 4)
        x026_panel_items(win, m, item, flag, mode);
    else
        x026_panel_class(win, m, item, flag, mode);
    return 0;
}

/* the equipment panel: attack, defence, agility, move and luck (labels 0x9D-0xA2) with the item worn for a moment,
 * the changes (X008 export 9); can_equip -1: the items panel and how many the member holds (0x93D, 0x93E); another
 * refusal: 0x950 (-5, -6) or 0x948. Returns can_equip's answer */
ORIG(0x0607B3DC) s32 x026_panel_equip(u32 win, s32 m, s32 item, s32 flag, s32 mode)
{
    s32 slot = x002_equip_slot(item), r, k;
    s16 *pid = &MEMBER_IDS[m];
    u8 *rec = x002_record(*pid);
    u32 o85, o86, o87, o89, o88;
    s16 was;

    r = x002_can_equip(*pid, item);
    if (r != 0 || slot == -1) {
        if (r == -1) {
            x026_panel_items(win, m, item, flag, mode);
            k = x008_char_count_item(MEMBER_IDS[m], item);
            x003_style_reset();
            if (k) {
                x003_msg_arg_set(k, 5);
                x003_text_at(0x93D, win, 10, 62);
            } else
                x003_text_at(0x93E, win, 10, 62);
        } else {
            WIN_CLEAR(win);
            x003_style_reset();
            x003_text_at((u32)(r + 6) > 1 ? 0x948 : 0x950, win, 10, 32);
        }
        x003_style_reset();
        return r;
    }
    WIN_CLEAR(win);
    x003_style_reset();
    x003_text_at(0x9D, win, 10, 2);
    x003_text_at(0x9E, win, 10, 17);
    x003_text_at(0x9F, win, 10, 32);
    x003_text_at(0xA2, win, 10, 47);
    x003_text_at(0xA0, win, 10, 62);
    x003_number_style(8);
    x003_number(rec[0x85], 3, win, 50, 2);
    x003_number(rec[0x86], 3, win, 50, 17);
    x003_number(rec[0x87], 3, win, 50, 32);
    x003_number(rec[0x89], 3, win, 50, 47);
    x003_number(rec[0x88], 3, win, 50, 62);
    o85 = rec[0x85];
    o86 = rec[0x86];
    o87 = rec[0x87];
    o89 = rec[0x89];
    o88 = rec[0x88];
    was = *(s16 *)(rec + 44 + 2 * slot);
    *(s16 *)(rec + 44 + 2 * slot) = item;
    x002_recompute(*pid);
    rec = x002_record(*pid);
    x008_value_change(win, rec[0x85], o85, 0, 1, 2);
    x008_value_change(win, rec[0x86], o86, 1, 1, 2);
    x008_value_change(win, rec[0x87], o87, 2, 1, 2);
    x008_value_change(win, rec[0x89], o89, 3, 1, 2);
    x008_value_change(win, rec[0x88], o88, 4, 1, 2);
    x003_style_reset();
    *(s16 *)(rec + 44 + 2 * slot) = was;
    x002_recompute(*pid);
    x003_style_reset();
    return r;
}

/* the items panel: the member's six item words (record +0x2C..+0x36) into ITEMS7 (the old icons freed), the labels
 * (arg +5, +6) unless flag, the list with icons */
ORIG(0x0607B6DC) s32 x026_panel_items(u32 win, s32 m, s32 item, s32 flag, s32 mode)
{
    u8 *rec = x002_record(MEMBER_IDS[m]);
    s32 k;

    x003_export8(win, 0, 16, *(s16 *)(win + 8), *(s16 *)(win + 10));
    for (k = 0; k <= 6; k++)
        if (ITEMS7[k] && ICON7_HANDLE(k) != -1) {
            s1st_text_free(ICON7_HANDLE(k));
            ICON7_HANDLE(k) = -1;
        }
    ITEMS7[0] = *(s16 *)(rec + 44);
    ITEMS7[1] = *(s16 *)(rec + 46);
    ITEMS7[2] = *(s16 *)(rec + 48);
    ITEMS7[3] = *(s16 *)(rec + 50);
    ITEMS7[4] = *(s16 *)(rec + 52);
    ITEMS7[5] = *(s16 *)(rec + 54);
    ITEMS7[6] = 0;
    if (!flag) {
        x003_text_at(DEPOT_ARG + 5, win, 8, -1);
        x003_text_at(DEPOT_ARG + 6, win, 54, -1);
    }
    x026_item_list(win, ITEMS7, 0, 0, 6, mode + 9);
    return 0;
}

/* the class panel: the class's name and, from level 10, an arrow (X008 export 10) and the class + 0x20 (else 0xA7F) */
ORIG(0x0607B7F4) s32 x026_panel_class(u32 win, s32 m, s32 item, s32 flag, s32 mode)
{
    u8 *rec = x002_record(MEMBER_IDS[m]);

    WIN_CLEAR(win);
    x003_text_at(CLS_REC(rec) + 0x19F, win, 8, 9);
    if (rec[0x13] <= 9) {
        x003_text_at(0xA7F, win, 8, 54);
        return 0;
    }
    x008_export10(win, 3, 32, 32, 5);
    x003_text_at(CLS_PROMO1(CLS_REC(rec)) + 0x19F, win, 8, 58);
    return 0;
}

/* the member list from top: five names (coloured by x026_name_colour), the arrows when it scrolls */
ORIG(0x0607B8B0) s32 x026_list_draw(u32 win, s32 top)
{
    s16 k;

    x003_export6(win);
    for (k = 0; k < MEMBER_N; ) {
        x026_name_colour(MEMBER_IDS[k + top]);
        x003_msg_arg_set(MEMBER_IDS[k + top], 1);
        x003_text_at(0x137, win, 6, (s16)(k * 15 + 4));
        k++;
        if (k > 4) break;
    }
    x003_style_reset();
    if (MEMBER_N > top + 5) {
        if (!ARROW_DN) {
            ARROW_DN = x003_export32(win, 1, 0x4000, 0, 0);
            x003_export33(ARROW_DN, -42, 33, 6);
        }
    } else if (ARROW_DN) {
        x003_export34(ARROW_DN);
        ARROW_DN = 0;
    }
    if (top > 0) {
        if (!ARROW_UP) {
            ARROW_UP = x003_export32(win, 1, 0xC000, 0, 0);
            x003_export33(ARROW_UP, -42, -33, 6);
        }
    } else if (ARROW_UP) {
        x003_export34(ARROW_UP);
        ARROW_UP = 0;
    }
    return 0;
}

/* the depot's state cleared: no windows, the line's place (90), the members (X002 export 20: mode 0 with flag 0x22E,
 * else 1), X017 export 6, the icon records */
ORIG(0x0607B9E8) void x026_depot_init(void)
{
    s16 k;

    WIN_A = 0;
    WIN_B = 0;
    WIN_C = 0;
    DEPOT_POS = 90;
    MEMBER_N = x002_members(x002_flag(0x22E) ? 0 : 1, MEMBER_IDS);
    x017_export6();
    for (k = 0; k <= 6; k++) {
        ICON7_HANDLE(k) = -1;
        ITEMS7[k] = 0;
    }
    *(s32 *)(FACE_BUF + 4) = -1;
    LIST_CURSOR = 0;
    ARROW_DN = 0;
    ARROW_UP = 0;
    WIN_LIST = 0;
    WIN_P = 0;
    WIN_DC60 = 0;
    WIN_FACE = 0;
}

/* the picker's windows closed (the panel, its icons, the cursor, the arrows, the list; X008's icons); with all the face
 * too */
ORIG(0x0607BACC) void x026_depot_close(s32 all)
{
    s16 k;

    if (WIN_P) {
        x003_window_close_se(WIN_P);
        WIN_P = 0;
    }
    for (k = 0; k <= 6; k++)
        if (ITEMS7[k] && ICON7_HANDLE(k) != -1) {
            s1st_text_free(ICON7_HANDLE(k));
            ICON7_HANDLE(k) = -1;
        }
    if (LIST_CURSOR) {
        x003_export34(LIST_CURSOR);
        LIST_CURSOR = 0;
    }
    if (ARROW_DN) {
        x003_export34(ARROW_DN);
        ARROW_DN = 0;
    }
    if (ARROW_UP) {
        x003_export34(ARROW_UP);
        ARROW_UP = 0;
    }
    if (WIN_LIST) {
        x003_window_close_se(WIN_LIST);
        WIN_LIST = 0;
    }
    x008_icons_free();
    if (all && WIN_FACE) {
        x003_window_close_se(WIN_FACE);
        s1st_load_wait();
        WIN_FACE = 0;
        if (*(s32 *)(FACE_BUF + 4) != -1) s1st_text_free(*(s32 *)(FACE_BUF + 4));
        *(s32 *)(FACE_BUF + 4) = -1;
    }
}

/* the three small windows (the item's, the count's, the gold's) closed */
ORIG(0x0607BBE8) void x026_windows3_close(void)
{
    if (WIN_A) {
        x003_window_close_se(WIN_A);
        WIN_A = 0;
    }
    if (WIN_B) {
        x003_window_close_se(WIN_B);
        WIN_B = 0;
    }
    if (WIN_C) {
        x003_window_close_se(WIN_C);
        WIN_C = 0;
    }
}

/* their height: 0x9B (k), 112 */
ORIG(0x0607BC38) void x026_info_y(s32 k)
{
    s16 y = k ? 0x9B : 112;

    if (WIN_A) *(s16 *)(WIN_A + 14) = y;
    if (WIN_B) *(s16 *)(WIN_B + 14) = y;
    if (WIN_C) *(s16 *)(WIN_C + 14) = y;
}

ORIG(0x0607BC90) void x026_item_info(s32 item, s32 a, s32 left, s32 c);

/* the item's window at the right */
ORIG(0x0607BC78) void x026_item_window(s32 item)
{
    x026_item_info(item, 1, 0, 2);
}

/* the item's window (at x 0xA5 with left, else 88): its name (0x51C + item), how many the depot holds; for
 * equipment (kind 10-99) the range (+7) low and, when it differs, high (+8) */
ORIG(0x0607BC90) void x026_item_info(s32 item, s32 a, s32 left, s32 c)
{
    s32 v;
    u8 *row;

    if (!WIN_A) {
        WIN_A = x003_export3(left ? 0xA5 : 88, 0x9B, 0x9C, 30, 0);
        if (!WIN_A) return;
    } else
        x003_export6(WIN_A);
    if (item == -1) return;
    x003_text_at(item + BANK_ITEM_NAME_MSG, WIN_A, 0, 0);
    x003_text_at(DEPOT_ARG, WIN_A, 80, 15);
    x003_number(x002_depot_count(item, 0), 2, WIN_A, 0x82, 15);
    row = x002_item(item);
    if ((u8)(row[2] - 10) > 89) return;
    x003_text_at(DEPOT_ARG + 7, WIN_A, 0, 15);
    v = row[5] & 15;
    x003_number(v, 1, WIN_A, 24, 15);
    if (row[5] >> 4 == v) return;
    x003_text_at(DEPOT_ARG + 8, WIN_A, 43, 15);
    x003_number(row[5] >> 4, 1, WIN_A, 44, 15);
}

/* a count window (labels arg +1, +2; nothing refers to it) */
ORIG(0x0607BDC0) void x026_count_window(s32 n)
{
    if (!WIN_B) {
        WIN_B = x003_export3(0xAA, 0x9A, 60, 30, 0);
        if (!WIN_B) return;
    } else
        x003_export6(WIN_B);
    x003_text_at(DEPOT_ARG + 1, WIN_B, 0, 0);
    x003_text_at(DEPOT_ARG + 2, WIN_B, 40, 15);
    x003_number(n, 2, WIN_B, 10, 15);
}

/* the gold window (labels arg +3, +4): the gold less n, at (0xD8, 0x9B) for modes 0 and 3, (0x10A, 0x9B) for 1, 2, 4,
 * 5 */
ORIG(0x0607BE50) void x026_gold_draw(s32 n, s32 mode)
{
    s32 gold = *(s32 *)(GS + 12), x = 0, y = 0;

    switch ((u32)mode) {
    case 0: case 3: x = 0xD8; y = 0x9B; break;
    case 1: case 2: case 4: case 5: x = 0x10A; y = 0x9B; break;
    }
    if (!WIN_C) {
        WIN_C = x003_export3(x, y, 84, 30, 0);
        if (!WIN_C) return;
    } else
        x003_export6(WIN_C);
    x003_text_at(DEPOT_ARG + 3, WIN_C, 0, -1);
    x003_text_at(DEPOT_ARG + 4, WIN_C, 72, 15);
    x003_number(gold - n, 6, WIN_C, 8, 15);
}

/* the items panel's icons freed and the list cursor removed */
ORIG(0x0607BF20) void x026_icons7_free(void)
{
    s16 k;

    for (k = 0; k <= 6; k++)
        if (ITEMS7[k] && ICON7_HANDLE(k) != -1) {
            s1st_text_free(ICON7_HANDLE(k));
            ICON7_HANDLE(k) = -1;
        }
    if (LIST_CURSOR) {
        x003_export34(LIST_CURSOR);
        LIST_CURSOR = 0;
    }
}

/* the slot picker's windows closed; with all the face too (its handle freed) */
ORIG(0x0607BF94) void x026_face_close(s32 all)
{
    if (all && WIN_FACE) {
        s1st_load_wait();
        x003_window_close_se(WIN_FACE);
        s1st_frame_wait(1);
        WIN_FACE = 0;
        s1st_text_free(*(s32 *)(FACE_BUF + 4));
        *(s32 *)(FACE_BUF + 4) = -1;
    }
    if (WIN_DC64) {
        x003_window_close_se(WIN_DC64);
        WIN_DC64 = 0;
    }
    if (WIN_DC60) {
        if (LIST_CURSOR) {
            x003_export34(LIST_CURSOR);
            LIST_CURSOR = 0;
        }
        x003_window_close_se(WIN_DC60);
        WIN_DC60 = 0;
    }
    if (WIN_DC68) {
        x003_window_close_se(WIN_DC68);
        WIN_DC68 = 0;
    }
}

/* one of a member's items picked (mode passed on to the item windows): the hands (2) in one window, the bag (4) in
 * the other ("nothing" 0x947, 0x93E), the item's name above (0x3A6 + item) and its window; the pad (0x060214AE) right
 * and left go round the filled slots. Returns the slot (0, 1 the hands, 2-5 the bag), -1 cancelled or nothing held */
ORIG(0x0607C044) s32 x026_slot_pick(s32 m, s32 mode)
{
    s32 k = -1, redraw = 1, a, b;
    u8 *rec = x002_record(MEMBER_IDS[m]);
    u16 pad;

    if (!WIN_DC68) {
        WIN_DC68 = x003_export3(0xA0, 119, 0x12C, 16, 0);
        if (!WIN_DC68) return k;
    } else
        WIN_CLEAR(WIN_DC68);
    if (!WIN_FACE) {
        WIN_FACE = x003_export3(42, 0xAC, 64, 64, 2);
        if (!WIN_FACE) return k;
        x017_face(WIN_FACE, FACE_BUF, MEMBER_IDS[m], 32, 32, 0);
    }
    if (!WIN_DC60) {
        WIN_DC60 = x003_export3(125, 0xC5, 77, 28, 0);
        if (!WIN_DC60) return k;
    } else
        WIN_CLEAR(WIN_DC60);
    if (!WIN_DC64) {
        WIN_DC64 = x003_export3(0xF3, 0xC5, 0x84, 28, 0);
        if (!WIN_DC64) return k;
    } else
        WIN_CLEAR(WIN_DC64);
    ITEMS7[0] = *(s16 *)(rec + 44);
    ITEMS7[1] = *(s16 *)(rec + 46);
    ITEMS7[2] = *(s16 *)(rec + 48);
    ITEMS7[3] = *(s16 *)(rec + 50);
    ITEMS7[4] = *(s16 *)(rec + 52);
    ITEMS7[5] = *(s16 *)(rec + 54);
    ITEMS7[6] = 0;
    a = x026_item_list(WIN_DC60, ITEMS7, 0, 0, 2, mode);
    b = x026_item_list(WIN_DC64, ITEMS7 + 2, 0, 2, 4, mode);
    if (!a) {
        x003_text_at(0x947, WIN_DC60, 0, 8);
        k = 0;
    } else
        k = a;
    if (!b)
        x003_text_at(0x93E, WIN_DC64, 10, 8);
    else
        k = 2;
    if (a + b == 0) {
        k = -1;
        x026_item_info(k, 1, mode, 2);
        do {
            s1st_frame_wait(1);
            s1st_11560();
            pad = PAD_PRESS;
        } while (!(u16)(pad & *(u16 *)(GS + 0x104)) && !(u16)(pad & *(u16 *)(GS + 0x106)));
        s1st_sound(0x201);
        return -1;
    }
    if (!LIST_CURSOR) LIST_CURSOR = x003_export32(WIN_DC60, 0, 28, 28, 0);
    if (!ITEMS7[k])
        do {
            if (++k > 5) k = 0;
        } while (!ITEMS7[k]);
    x026_item_info(ITEMS7[k] & ITEM_ID_MASK, 1, mode, 2);
    for (;;) {
        if (redraw) {
            x003_export6(WIN_DC68);
            x026_item_info(ITEMS7[k] & ITEM_ID_MASK, 1, mode, k);
            x003_text_at((ITEMS7[k] & ITEM_ID_MASK) + BANK_ITEM_DESC_MSG, WIN_DC68, 0, -1);
            if (LIST_CURSOR) x003_export33(LIST_CURSOR, k * 30 + (k > 1 ? 30 : 4), 0, 6);
            redraw = 0;
        }
        s1st_frame_wait(1);
        s1st_11560();
        pad = PAD_EDGE;
        if ((u16)(pad & *(u16 *)(GS + 0x104))) {
            s1st_sound(0x201);
            return k;
        }
        if ((u16)(pad & *(u16 *)(GS + 0x106))) {
            s1st_sound(0x201);
            return -1;
        }
        if ((PAD_PRESS & 0x8000) && k != -1) {
            s1st_sound(0x200);
            k++;
            if (!ITEMS7[k])
                do {
                    if (++k > 5) k = 0;
                } while (!ITEMS7[k]);
            redraw = 1;
        }
        if ((PAD_PRESS & 0x4000) && k != -1) {
            s1st_sound(0x200);
            if (--k < 0) k = 5;
            while (!ITEMS7[k])
                if (--k < 0) k = 5;
            redraw = 1;
        }
    }
}

/* the first n icon records' handles freed */
ORIG(0x0607C4B8) void x026_icons_free_n(s32 n)
{
    s32 k;

    for (k = 0; k < n; k++) {
        s1st_text_free(ICON7(k)[1]);
        ICON7(k)[1] = -1;
    }
}

/* a yes/no question: the message, X021's question (1, y). 0 yes */
ORIG(0x0607C4FC) s32 x026_question(s32 msg, s32 y)
{
    s32 r;

    x003_say(msg, 90, 20, 0x81);
    r = x021_question(1, y);
    x003_close_all();
    return r;
}

/* an item usable in a list by mode: 1 (deposit) not cursed (row +3 bit 0) or locked (bit 3) in the hands, not key
 * item 0x100; 2 broken (bit 14) and not locked in the hands; 4 items 101-103; 5 item 102; others all */
ORIG(0x0607C530) s32 x026_usable(s32 item, s32 slot, s32 mode)
{
    s32 id = item & ITEM_ID_MASK;
    u8 *row = x002_item(id);

    if (mode == 1) {
        if ((row[3] & 1) && slot <= 1) return 0;
        if ((row[3] & 8) && slot <= 1) return 0;
        return id != 0x100;
    }
    if (mode == 2) {
        if (!(item & 0x4000)) return 0;
        if (!(row[3] & 8)) return 1;
        return slot > 1;
    }
    if (mode == 4) {
        if (id > 103) return 0;
        return id >= 101;
    }
    if (mode != 5) return 1;
    return id == 102;
}

/* items with icons into window win: entries first to first + n - 1 from list (empty words skipped), each an icon
 * record: placed in a row 30 apart (mode up to 8), or two to a column 25 apart; X021's item icon with the equipped mark
 * (the hands, when usable; mode up to 8) and the broken mark (bit 14, when usable), greyed (+12 less 0x8000) when not
 * usable by mode (mode - 9 above 8). Returns how many were drawn */
ORIG(0x0607C5F0) s32 x026_item_list(u32 win, s32 *list, s32 x, s32 first, s32 n, s32 mode)
{
    u8 marks[128], icon[576];
    s32 i, count = 0, item, um = mode, row, col;
    s32 *rec;
    u8 *d, *s;

    if (um > 8) um -= 9;
    s1st_decompress(DOTS_IMG, (u32)marks);
    for (i = first; i < n + first; i++) {
        rec = ICON7(i);
        item = *list++;
        if (!(item & ITEM_ID_MASK)) continue;
        if (mode <= 8) {
            rec[3] = (i - first) * 30 + x + 16;
            rec[4] = 14;
        } else {
            rec[3] = (i - first) / 2 * 30 + x + ((i > 1 ? 24 : 10) + 8);
            rec[4] = i % 2 * 25 + 27;
        }
        rec[5] = 24;
        rec[6] = 24;
        s1st_decompress(ITEM_ICONS21[item & ITEM_ID_MASK] + 0x002D0000, (u32)icon);
        d = icon;
        s = marks;
        if (i <= 1 && x026_usable(item, i, um) && mode <= 8 && !OPT_BLACKSMITH)   /* the Blacksmith mod drops the worn items' "E" here too (round 95 BS18 A) */
            for (row = 0; row <= 7; row++, d += 16)
                for (col = 0; col <= 7; col++, d++, s++)
                    if (*s) *d = *s;
        d = icon + 0x180;
        if ((item & 0x4000) && x026_usable(item, i, um)) {
            d += 16;
            s = marks + 64;
            for (row = 0; row <= 7; row++, d += 16)
                for (col = 0; col <= 7; col++, d++, s++)
                    if (*s) *d = *s;
        }
#if OPT_BLACKSMITH
        BS_SPARKLE(icon, item, BS_ITEM_CG);     /* a tempered weapon's sparkle top left, over the marks (blacksmith.h; round 93 BS16) */
#endif
        if (rec[1] == -1)
            x026_icon_make(win, rec, (u32)icon, 0, 0x10000);
        else
            x026_icon_redo(rec, (u32)icon, 0x10000);
        if (!x026_usable(item, i, um)) *(s32 *)(rec[0] + 12) -= 0x8000;
        count++;
    }
    return count;
}

/* 0, 1 up or 2 down: a change's sign for X008 export 10's arrow */
ORIG(0x0607C8D0) s32 x026_sign(s32 v)
{
    if (!v) return 0;
    return v > 0 ? 1 : 2;
}

/* the promotion panel (a copy of X023's; nothing refers to it, and the gains come from X033 export 5 at 0x0607803C,
 * which in X026 is the middle of 0x06078038): the face, the name, the class and the next one, max HP, max MP, attack,
 * defence, agility (labels "MAXHP", "MAXMP", 0x9D-0x9F) now and with the gains, the arrows */
ORIG(0x0607C8F8) s32 x026_promo_panel(s32 m)
{
    s16 *pid = &MEMBER_IDS[m];
    u8 *rec = x002_record(*pid);
    u8 *g = x033_gains(*pid);

    if (!g) return 0;
    if (!WIN_FACE) {
        WIN_FACE = x003_export3(42, 0xAC, 64, 64, 2);
        if (!WIN_FACE) return 0;
        x017_face(WIN_FACE, FACE_BUF, *pid, 32, 32, 0);
    }
    if (!WIN_P) {
        WIN_P = x003_export3(0xC1, 0xB4, 0xE4, 80, 0);
        if (!WIN_P) return 0;
    }
    x026_name_colour(MEMBER_IDS[m]);
    x003_msg_arg_set(MEMBER_IDS[m], 1);
    x003_text_at(0x137, WIN_P, 4, 0);
    x003_style_reset();
    x003_text_at(CLS_REC(rec) + 0x19F, WIN_P, 8, 20);
    x008_export10(WIN_P, 3, 30, 48, 5);
    x003_text_at(CLS_PROMO1(CLS_REC(rec)) + 0x19F, WIN_P, 8, 58);
    x003_text_at(CLS_PROMO1(CLS_REC(rec)) + 0x19F, WIN_P, 8, 58);
    x003_style_reset();
    x003_string(S_MAXHP, WIN_P, 95, 0);
    x003_string(S_MAXMP, WIN_P, 95, 15);
    x003_text_at(0x9D, WIN_P, 95, 30);
    x003_text_at(0x9E, WIN_P, 95, 45);
    x003_text_at(0x9F, WIN_P, 95, 60);
    x003_number_style(8);
    x003_number(*(s16 *)(rec + 16), 3, WIN_P, 0x87, 0);
    x003_number(rec[18], 3, WIN_P, 0x87, 15);
    x003_number(rec[0x85], 3, WIN_P, 0x87, 30);
    x003_number(rec[0x86], 3, WIN_P, 0x87, 45);
    x003_number(rec[0x87], 3, WIN_P, 0x87, 60);
    x008_export10(WIN_P, x026_sign(*(s16 *)(g + 4)), 0xAF, 10, 5);
    x008_export10(WIN_P, x026_sign(*(s16 *)(g + 6)), 0xAF, 25, 5);
    x008_export10(WIN_P, x026_sign(*(s16 *)(g + 8)), 0xAF, 40, 5);
    x008_export10(WIN_P, x026_sign(*(s16 *)(g + 10)), 0xAF, 55, 5);
    x008_export10(WIN_P, x026_sign(*(s16 *)(g + 12)), 0xAF, 70, 5);
    x003_number(*(s16 *)(rec + 16) + *(s16 *)(g + 4), 3, WIN_P, 0xAF, 0);
    x003_number(rec[18] + *(s16 *)(g + 6), 3, WIN_P, 0xAF, 15);
    x003_number(rec[0x85] + *(s16 *)(g + 8), 3, WIN_P, 0xAF, 30);
    x003_number(rec[0x86] + *(s16 *)(g + 10), 3, WIN_P, 0xAF, 45);
    x003_number(rec[0x87] + *(s16 *)(g + 12), 3, WIN_P, 0xAF, 60);
    x003_style_reset();
    return 0;
}

/* the depot's kinds lo..hi merge-sorted by their row's kind byte (+2), through SORT_TMP and the SORT_ variables */
ORIG(0x0607CC54) void x026_sort(s32 lo, s32 hi)
{
    s32 mid;

    if (lo >= hi) return;
    mid = (lo + hi) / 2;
    x026_sort(lo, mid);
    x026_sort(mid + 1, hi);
    SORT_N = 0;
    SORT_I = lo;
    if (lo <= mid)
        do {
            SORT_TMP[SORT_N++] = DEPOT_KINDS[SORT_I++];
        } while (SORT_I <= mid);
    SORT_I = mid + 1;
    SORT_J = 0;
    SORT_K = lo;
    if (mid + 1 <= hi)
        do {
            u8 *a, *b;
            if (SORT_J >= SORT_N) break;
            a = x002_item(SORT_TMP[SORT_J]);
            b = x002_item(DEPOT_KINDS[SORT_I]);
            if (a[2] > b[2])
                DEPOT_KINDS[SORT_K++] = DEPOT_KINDS[SORT_I++];
            else
                DEPOT_KINDS[SORT_K++] = SORT_TMP[SORT_J++];
        } while (SORT_I <= hi);
    while (SORT_J < SORT_N) DEPOT_KINDS[SORT_K++] = SORT_TMP[SORT_J++];
}

/* the depot's kinds into DEPOT_KINDS: the equipment held (X002 export 66 not -1), sorted, then the other items; 0
 * after them. Returns how many */
ORIG(0x0607CDC4) s32 x026_depot_count(void)
{
    s32 n = 0, k;

    for (k = 0; k <= BANK_ITEM_LAST; k++)
        if (x002_equip_slot(k) != -1 && x002_depot_count(k, 0)) DEPOT_KINDS[n++] = k;
    x026_sort(0, n - 1);
    for (k = 0; k <= BANK_ITEM_LAST; k++)
        if (x002_equip_slot(k) == -1 && x002_depot_count(k, 0)) DEPOT_KINDS[n++] = k;
    DEPOT_KINDS[n] = 0;
    return n;
}

/* an item from the depot: pages of 7 icons (the window at (0xA0, 0xC9), the name above), the place kept in *prow and
 * *pcol (moved back to a held item first); right and left go round the page and on to the next or the last one, down
 * and up turn the page. Returns the item, -1 cancelled (the line +42 and -1 for an empty depot); OPT_HQ_SELL: X (after
 * confirm and cancel) returns the item | HQ_SELL_MARK (x026_withdraw offers it for sale) */
ORIG(0x0607CE58) s32 x026_depot_pick(s32 mode, s32 *prow, s32 *pcol)
{
    s32 n, last, row, col, shown = 7, idx, redraw = 0, sell = 0;
    u32 w;
    u16 pad;

    n = x026_depot_count();
    if (!n) {
        x003_say_at(42);
        return -1;
    }
    LIST_P = DEPOT_KINDS;
    for (;;) {
        if (x002_depot_count(LIST_P[*prow * 7 + *pcol], 0)) break;
        if (--*pcol >= 0) continue;
        *pcol = 6;
        if (--*prow >= 0) continue;
        *prow = 0;
        if (*pcol) continue;
        break;
    }
    last = (n - 1) / 7;
    row = *prow;
    col = *pcol;
    idx = row * 7 + col;
    x026_item_window(LIST_P[idx]);
    w = x003_export3(0xA0, 0xC9, 0x12C, 36, 0);
    if (!w) goto out;
    if (!WIN_DC68) {
        WIN_DC68 = x003_export3(0xA0, 119, 0x12C, 16, 0);
        if (!WIN_DC68) goto close;
    }
    shown = x026_icons_row(w, LIST_P + row * 7, 0, 0, 0);
    x003_text_at(LIST_P[idx] + BANK_ITEM_DESC_MSG, WIN_DC68, 0, 0);
    LIST_CURSOR = x003_export32(w, 0, 36, 36, 0);
    x003_export33(LIST_CURSOR, col * 44, 1, 6);
    if (last > row) {
        if (!ARROW_DN) ARROW_DN = x003_export32(w, 1, 0x4000, 0, 0);
        x003_export33(ARROW_DN, 0, 22, 6);
    }
    if (row > 0) {
        if (!ARROW_UP) ARROW_UP = x003_export32(w, 1, 0xC000, 0, 0);
        x003_export33(ARROW_UP, 0, -22, 6);
    }
    for (;;) {
        s1st_frame_wait(1);
        s1st_11560();
        pad = PAD_PRESS;
        if ((u16)(pad & *(u16 *)(GS + 0x104))) {
            s1st_sound(0x201);
            goto close;
        }
        if ((u16)(pad & *(u16 *)(GS + 0x106))) {
            s1st_sound(0x201);
            col = -1;
            goto close;
        }
        if (OPT(HQ_SELL) && (pad & HQ_SELL_KEY)) {      /* HQ_SELL: X picks the item for sale */
            s1st_sound(0x201);
            sell = HQ_SELL_MARK;
            goto close;
        }
        if (pad & 0x8000) {
            s1st_sound(0x200);
            if (col != shown - 1) {
                col++;
                redraw = 1;
            } else if (row >= last) {
                col = 0;
                redraw = 1;
            } else {
                col = 0;
                row++;
                redraw = 2;
            }
        }
        if (PAD_PRESS & 0x4000) {
            s1st_sound(0x200);
            if (col) {
                col--;
                redraw = 1;
            } else if (row > 0) {
                row--;
                col--;
                redraw = 2;
            } else {
                col = shown - 1;
                redraw = 1;
            }
        }
        if ((PAD_PRESS & 0x2000) && row != last) {
            row++;
            s1st_sound(0x200);
            redraw = 2;
            col = 0;
        }
        if ((PAD_PRESS & 0x1000) && row) {
            s1st_sound(0x200);
            redraw = 2;
            row--;
            col = 0;
        }
        if (!redraw) continue;
        if (redraw != 1) {
            if (LIST_CURSOR) {
                x003_export34(LIST_CURSOR);
                LIST_CURSOR = 0;
            }
            if (ARROW_DN) {
                x003_export34(ARROW_DN);
                ARROW_DN = 0;
            }
            if (ARROW_UP) {
                x003_export34(ARROW_UP);
                ARROW_UP = 0;
            }
            WIN_CLEAR(w);
            s1st_frame_wait(1);
            x026_icons_free_n(shown);
            s1st_frame_wait(1);
            shown = x026_icons_row(w, LIST_P + row * 7, 0, 0, 0);
            s1st_frame_wait(1);
            LIST_CURSOR = x003_export32(w, 0, 40, 40, 0);
            if (last > row) {
                if (!ARROW_DN) ARROW_DN = x003_export32(w, 1, 0x4000, 0, 0);
                x003_export33(ARROW_DN, 0, 22, 6);
            }
            if (row > 0) {
                if (!ARROW_UP) ARROW_UP = x003_export32(w, 1, 0xC000, 0, 0);
                x003_export33(ARROW_UP, 0, -22, 6);
            }
        }
        if (col > 7) col = 0;
        if (col < 0) col = shown - 1;
        x003_export6(WIN_DC68);
        idx = row * 7 + col;
        x026_item_info(LIST_P[idx], 1, 0, 2);
        x003_text_at(LIST_P[idx] + BANK_ITEM_DESC_MSG, WIN_DC68, 0, 0);
        x003_export33(LIST_CURSOR, col * 44, 1, 6);
        *pcol = col;
        *prow = row;
        redraw = 0;
    }
close:
    if (w) {
        x003_window_close_se(w);
        if (LIST_CURSOR) {
            x003_export34(LIST_CURSOR);
            LIST_CURSOR = 0;
        }
        if (ARROW_DN) {
            x003_export34(ARROW_DN);
            ARROW_DN = 0;
        }
        if (ARROW_UP) {
            x003_export34(ARROW_UP);
            ARROW_UP = 0;
        }
    }
out:
    x026_icons_free_n(shown);
    if (WIN_DC68) {
        x003_window_close_se(WIN_DC68);
        WIN_DC68 = 0;
    }
    if (col == -1) return -1;
    return DEPOT_KINDS[row * 7 + col] | sell;
}

/* up to 7 items of list (to the first 0) as icons from (x, y), 44 apart (X021's item icons into 0x060BE480; made, or
 * remade with redo). Returns how many */
ORIG(0x0607D3E8) s32 x026_icons_row(u32 win, s32 *list, s32 x, s32 y, s32 redo)
{
    s32 k = 0;
    s32 *rec = ICON7(0);

    while (*list) {
        rec[3] = x + 16;
        rec[4] = y + 15;
        rec[5] = 24;
        rec[6] = 24;
        s1st_decompress(ITEM_ICONS21[*list] + 0x002D0000, 0x060BE480);
        if (!redo)
            x026_icon_make(win, rec, 0x060BE480, 0, 0x10000);
        else
            x026_icon_redo(rec, 0x060BE480, 0x10000);
        list++;
        x += 44;
        if (++k > 6) break;
        rec += 7;
    }
    return k;
}

/* an icon record's picture laid out (+4 handle, +8 layout; w +20, h +24) and its sprite command made (+0; at +12,
 * +16, the scale, 0 for 1.0) and linked into win. -1 when X003 has no command free */
ORIG(0x0607D49C) s32 x026_icon_make(u32 win, s32 *rec, u32 img, s32 mode, s32 scale)
{
    u8 *c;

    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, img, 64);
    c = x003_cmd_new();
    rec[0] = (s32)c;
    if (!c) return -1;
    *(s16 *)(c + 8) = rec[3];
    *(s16 *)(c + 10) = rec[4];
    *(u32 *)(c + 12) = scale ? scale : 0x10000;
    *(s16 *)(c + 16) = 2;
    *(s16 *)(c + 20) = 0xA0;
    *(s16 *)(c + 22) = 0x2000 | mode;
    *(s16 *)(c + 26) = rec[5] / 8 << 8 | rec[6];
    *(s16 *)(c + 24) = rec[2] >> 3;
    *(s16 *)(c + 44) = 0;
    *(s16 *)(c + 46) = 0;
    x003_cmd_link(win, (u8 *)rec[0], 2);
    return 0;
}

/* an icon record's picture laid out again (the old handle freed), its command pointed at it with the scale */
ORIG(0x0607D584) s32 x026_icon_redo(s32 *rec, u32 img, s32 scale)
{
    s1st_text_free(rec[1]);
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, img, 64);
    *(s16 *)(rec[0] + 24) = rec[2] >> 3;
    *(s32 *)(rec[0] + 12) = scale;
    return 0;
}

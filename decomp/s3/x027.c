/* X027 (S3 V1.001, base 0x06078000, file 0x1DC, 24,948 bytes): the blacksmith. Loaded at 0x06078000 (X023, X025,
 * X026, X033 and X044 share the address) by the rooms with a blacksmith, which call the one export (slot 0,
 * 0x0607B608) with the first of its messages. A material (items 101, 102, 103, 286) and the gold for it buy a weapon
 * chosen at random for a member; it is collected on a later visit (the order kept in story flag bytes 0x600 and 0x610,
 * flag 0x210 set until a scene change). 42 of the 55 functions are X023's code at X027's addresses (the X008 icon
 * helpers, the item picker, the member list and its panels, the windows, the slot picker, the icon list, the promotion
 * panel and the table lookups: generated from x023.c by scratch make_x027.py; 19 of them nothing here calls); the 13
 * after them are X027's own. A compressed image follows the slot, the code is 0x060787CC-0x0607C454, data after it.
 * 55 functions, all in C. */
#include "sf3.h"
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_TRY/CLS_UNDO and the tier test (the PC's 16-bit classes; wfix 2 Dec 2026) */
#include "banks.h"         /* OPT_SCENARIO_BANKS: the scenarios' own items' text (BANK_ITEM_NAME_MSG) */
#include "blacksmith.h"    /* OPT_BLACKSMITH: the Temper mark */
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 5): SPELL_ICON_TAB, SPELL_NAME_MSG, SPELL_DESC_MSG */

#pragma GCC optimize("no-tree-switch-conversion")   /* constants chosen by an if chain stay code, not a .rodata
                                                       table (as x022.c) */
#define NO_TABLES           __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables")))   /* a value
                                                       chain kept as compares, no jump table in .rodata (as x008.c) */

/* 1ST */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_random         CALLF(FN1ST(0x060137BC), s32, (s32))          /* 0 .. n-1 */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (s32))          /* a handle freed */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out (handle, w,
                                                                      h, depth, source, 64) */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_debug_value    CALLF(FN1ST(0x0601431C), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_debug_number   CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_debug_mark     CALLF(FN1ST(0x060146C4), void, (void))        /* a debug text window (debug mode only) */

/* X002 (0x0602A000) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag           CALLF(0x0602A090, s32, (u32))          /* export 12: a story flag */
#define x002_flag_set       CALLF(0x0602A09C, s32, (u32))          /* export 13 */
#define x002_flag_byte      CALLF(0x0602A0C0, u32, (u32))          /* export 16: a flag byte */
#define x002_flag_byte_set  CALLF(0x0602A0CC, s32, (u32, u32))     /* export 17: (byte, value) */
#define x002_members        CALLF(0x0602A0F0, s32, (s32, s16 *))   /* export 20: the force listed (mode, out): count */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))         /* export 36: a unit's current stats recomputed */
#define x002_item           CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row (id & 0x1FF) */
#define x002_can_equip      CALLF(0x0602A1F8, s32, (s32, s32))     /* export 42: 0 when the unit may equip the item
                                                                      (-5, -6: a tier too low) */
#define x002_give_item      CALLF(0x0602A204, s32, (s32, s32))     /* export 43: an item into the first free slot (its
                                                                      slot, -1 full) */
#define x002_equip          CALLF(0x0602A21C, s32, (s32, s32))     /* export 45: the item in a slot put on */
#define x002_item_remove    CALLF(0x0602A228, s32, (s32, s32))     /* export 46: a unit's item slot emptied */
#define x002_deal_count     CALLF(0x0602A264, s32, (s32, s32))     /* export 51: the deals' count of a kind */
#define x002_equip_slot     CALLF(0x0602A318, s32, (s32))          /* export 66: 0 weapon, 1 accessory, -1 not worn */

/* X003 (text and windows, 0x06036800) */
#define x003_export3        CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* opens a window (x, y, w, h, kind):
                                                                      its handle */
#define x003_window_close_se CALLF(0x06036830, void, (u32))        /* export 4: a window closed, with its sound */
#define x003_export6        CALLF(0x06036848, void, (u32))         /* a window's text cleared */
#define x003_export8        CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* a window's area cleared (window, x,
                                                                      y, w, h) */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_say            CALLF(0x060368A8, void, (s32, s32, s32, s32))   /* export 14: a message (id, x, y, flags) */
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
#define x021_question       CALLF(0x060680A8, s32, (s32, s32))     /* export 14: the yes/no question (mode, pos): 0 yes */
#define x021_icon_compose   CALLF(0x060680B4, void, (u32, u32, s32))   /* export 15: an icon composed (frame, image,
                                                                      empty) into *0x06068054 */
#define ITEM_ICONS21        ((u32 *)MEM32(0x0606803C))   /* data word 5: the items' icons in 0x002D0000 */
#define DOTS_IMG            MEM32(0x06068024)       /* data word 3: 8 x 8 marks (the broken mark at +64) */

/* X022 (the field library, 0x06070000) */
#define x022_portrait_open  CALLF(0x060700F0, void, (s32, s32, s32, s32))   /* export 20: an actor's portrait (actor,
                                                                      x, y, flags) */

/* X033 at 0x06078000 (not loaded with X027: X023's promotion panel nothing calls) */
#define x033_gains          CALLF(0x0607803C, u8 *, (s32, s32))    /* export 5: a member's promotion gains (id, class) */

#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +12 the gold, +0x104.. the button
                                                                      masks */
#define GOLD                (*(s32 *)(GS + 12))
#define PAD_PRESS           MEM16(0x060214AE)       /* the pad: pressed this frame */
#define PAD_EDGE            MEM16(0x060214B0)       /* the pad: newly pressed (the GS button masks) */
#define PAD_REPEAT          MEM16(0x060214B4)       /* the pad: pressed, repeating when held */

/* the module's data and variables, X023's names at X027's addresses (scratch twinmap.py) */
#define S_LIST_DEBUG        0x06079544              /* "shopno" */
#define S_MAXHP             0x0607B138              /* "MAXHP" */
#define S_MAXMP             0x0607B140              /* "MAXMP" */
#define S_KAJIYA            0x0607B578              /* "kajiya_bkup" (the blacksmith's order) */
#define S_ALLMIGHTY         0x0607BC48              /* debug lines of x027_choose */
#define S_NOW_EQ_OK         0x0607BC54
#define S_EQ_LIST_CHK       0x0607BC60
#define S_BLANK8            0x0607BC6C
#define S_EQ_LIST_OK        0x0607BC78
#define S_CAN_NOT_2         0x0607BC84
#define S_MAKE              0x0607BC90
#define SHOP_LISTS          ((u32 **)0x0607CC94)    /* X023's shop lists copied (read only by the unused picker) */
#define PROMO2              ((s8 *)0x0607CDB0)      /* the second promotions copied (X024's) */
#define WIN_A               MEM32(0x0607CEA4)       /* the item's window */
#define WIN_B               MEM32(0x0607CEA8)       /* the count window */
#define WIN_C               MEM32(0x0607CEAC)       /* the gold window */
#define WIN_LIST            MEM32(0x0607CEB0)       /* the member list */
#define WIN_FACE            MEM32(0x0607CEB4)       /* the member's face */
#define WIN_P               MEM32(0x0607CEB8)       /* the panel beside the list */
#define WIN_D940            MEM32(0x0607CEBC)       /* the slot picker's windows (X023's names) */
#define WIN_D944            MEM32(0x0607CEC0)
#define WIN_NAME            MEM32(0x0607CEC4)
#define LIST_CURSOR         MEM32(0x0607CEC8)
#define ARROW_UP            MEM32(0x0607CED0)
#define ARROW_DN            MEM32(0x0607CED4)
#define LIST_CUR            MEMS32(0x0607CED8)
#define LIST_TOP            MEMS32(0x0607CEDC)
#define FOUND_K             MEMS32(0x0607CEE0)      /* the row a table lookup found (MATERIALS's) */
#define TABLE_D968          ((s16 *)0x0607CEE4)
#define TABLE_E2A0          ((s16 *)0x0607D81C)
#define E2A0_KEY            MEMS32(0x0607D828)
#define E2A0_VALUE          MEMS32(0x0607D82C)
#define MATERIALS           ((s16 *)0x0607D830)     /* 40-byte rows (MAT_*), -1 ended: what a material makes */
#define MARK_BUF            0x0607E174
#define LIST_REC            ((u32 *)0x0607E200)
#define LIST_ITEMS          ((u32 *)0x0607E270)
#define KEEPER              MEMS32(0x0607E284)
#define SHOP                MEMS32(0x0607E288)
#define PRICE7(k)           ((u32 *)(0x0607E2C0 + 28 * (k)))
#define DIGITS_IMG          0x0607EF80              /* (the unused picker's digits: here after the module) */
#define TAG_IMG             0x0607E384
#define LISTS_E620          ((u32 *)0x0607E3D0)
#define DEALS               ((u32 *)0x0607E880)
#define ICON7(k)            ((u32 *)(0x0607ED60 + 28 * (k)))
#define TAG_BUF             0x0607EE30
#define MODE                MEMS32(0x0607EF7C)
#define LABELS              MEMS32(0x0607EF90)      /* the first message: 12 labels, then the lines */
#define ITEMS7              ((s32 *)0x0607EFA0)
#define MEMBERS             ((s16 *)0x0607EFC0)
#define MEMBER_N            MEMS16(0x0607F03A)
#define MSG                 MEMS32(0x0607F03C)      /* X023's line base (the unused picker's) */
#define LIST_P              (*(u32 **)0x0607F040)
#define FACE_BUF            0x0607F050
#define ORDER               MEMS16(0x0607F070)      /* the weapon ordered (0 none) */
#define MSG2                MEMS32(0x0607F074)      /* the first message + 12: the lines */
#define VALUE_E16C          MEMS16(0x0607E16C)

#define BUF_FRAME           0x060BE180
#define BUF_ICON            0x060BE480

/* a material row (MATERIALS + 20 k halfwords) */
#define MAT_KEY(m)          (m)[0]                  /* the material item */
#define MAT_TYPE(m)         (m)[1]                  /* the weapon type it makes (0x81 any) */
#define MAT_WEAPON(m, k)    (m)[2 + 2 * (k)]        /* 8 weapons, 0 ended ... */
#define MAT_WEIGHT(m, k)    (m)[3 + 2 * (k)]        /* ... and their weights */
#define MAT_PRICE(m)        (*(s32 *)((m) + 18))    /* +36 */

#define SAY(k)              x003_say(MSG + (k), 87, 20, 0x81)
#define SAY2(k)             x003_say(MSG2 + (k), 87, 20, 0x81)
#define WIN_CLEAR(w)        x003_export8((w), 0, 0, *(s16 *)((w) + 8), *(s16 *)((w) + 10))
#define WIN_CLEAR8(w)       x003_export8((w), 0, 0, *(s16 *)((w) + 8), *(s16 *)((w) + 10) + 8)
#define PRICE(item)         (*(u16 *)x002_item(item))

#if OPT_BLACKSMITH
/* OPT_BLACKSMITH (the Blacksmith mod, 4 Dec 2026, phase 1; spec Work/incoming/blacksmith_2026-11-27/blacksmith_mod.tsv): the talk opens an icon menu
 * (X021's, the shop's four icons and images) of Craft (Give: x027_new_order as it is), Reforge (Take: a crafted weapon stands for its material),
 * Request (Special Deal: a craftable item bought at once) and Temper (Repair: x027_bs_temper, a shop weapon one attack rank up, blacksmith.h); the labels are the project's
 * own lines at the shared ids 0x81D-0x820 (data/text/shared_lines.csv, switch BLACKSMITH). The new code (x027_bs_*) is cut from the tails of
 * the dead functions' slots below (their bodies are a stub under the switch: nothing in X027 calls them: the unused shop picker x027_pick
 * with its icon row, price digits, deals and shop lists, and the four-icon helpers). Variables in the module's unused data zone (X023's
 * menu record, TAG_IMG ... LISTS_E620 and DEALS in the picker's names) */
#define x021_menu_open     CALLF(0x060680CC, s32, (u8 *))               /* X021 export 17: an icon menu's record made */
#define x021_icon_menu     CALLF(0x060680C0, s32, (u8 *, s32, void *))  /* export 16: the icon menu run (record, first icon, callback) */
#define BS_W(m, off)       (*(s32 *)((u8 *)(m) + (off)))                /* a menu record's word (X021's M_W) */
#define BS_MENU_IMG        0x0607800C                                   /* the shop menu's compressed images, as X023 holds them at 0x06078024 */
#define BS_MENU            ((u8 *)0x0607E3C0)                           /* the menu record (X023's address for it) */
#define BS_LABEL(k)        (0x81D + (k))                                /* Craft, Reforge, Temper, Request */
#define BS_REFORGE         MEMS32(0x0607E4D0)                           /* the order being made is a Reforge (1 picking, 2 forging); 3 Temper's pick */
#define BS_TEMPER          3
#define BS_REFUSED         4                                            /* (BS_REFORGE) Reforge: the slot just picked is refused (x027_slot_pick) */
/* the original's cut tempering lines (+28 "not suitable for tempering", +30 "To strengthen the {item} will cost you {n} gold coins", +32 "There we
 * go, all done"), in every smith bank; the Beer smith's banks (X1BEERIN 0x983, X1GLRM01 0x984) hold them one line earlier */
#define BS_TL(k)           ((k) - (LABELS <= 0x984))
#define BS_IN              MEMS32(0x0607E4D4)                           /* the menu is the way in: a cancel goes back to it */
#define BS_N               MEMS32(0x0607E4D8)                           /* its length */
#define BS_LIST            ((s16 *)0x0607E880)                          /* the Request list (113 items at most) */
#define BS_PRICE           ((u16 *)0x0607E980)                          /* and each one's price */
s32 x027_bs_crafted(s32 item);
s32 x027_bs_menu(void);
s32 x027_bs_pick(s32 n);
s32 x027_bs_request(void);
s32 x027_bs_talk(void);
s32 x027_bs_gamble(s32 back, s32 scen);
s32 x027_bs_temperable(s32 w);
s32 x027_bs_temper(void);
s32 x027_bs_temper_pay(s32 id, s16 *pw, s32 w);
#endif

ORIG(0x060787CC) s32 x027_icon_make(u32 list, u32 *rec, u32 src, s32 bank, s32 z);
ORIG(0x060788B4) s32 x027_icon_redo(u32 *rec, u32 src, s32 z);
ORIG(0x06078914) NO_TABLES s32 x027_icons4_draw(u32 win, s32 *list, s32 x, s32 y, s32 mode);
ORIG(0x06078A98) s32 x027_icons4_cursor(s32 k);
ORIG(0x06078B68) s32 x027_icons4_free(void);
ORIG(0x06078BA4) s32 x027_icons4_input(s32 k);
ORIG(0x06078C94) void x027_icon_mark(u8 *dst, u32 v);
ORIG(0x06078CFC) s32 x027_pick(s32 mode, s32 msg, s32 *prow, s32 *pcol);
ORIG(0x060792A4) s32 x027_icons_row(u32 win, u32 *list, s32 x, s32 y, s32 redo);
ORIG(0x060793DC) void x027_price_digits(s32 v);
ORIG(0x060794A8) u32 *x027_deals_list(void);
ORIG(0x0607954C) __attribute__((optimize("no-isolate-erroneous-paths-dereference", "no-delete-null-pointer-checks")))
u32 *x027_list(s32 mode, s32 *plast);
ORIG(0x0607964C) s32 x027_has_items(s32 id);
ORIG(0x06079694) s32 x027_ailing(s32 id);
ORIG(0x060796C4) void x027_name_colour(s32 id);
ORIG(0x06079714) s32 x027_member_pick(s32 mode, s32 m, s32 item);
ORIG(0x06079A10) NO_TABLES s32 x027_panel(u32 win, s32 mode, s32 m, s32 item, s32 flag);
ORIG(0x06079A64) s32 x027_panel_equip(u32 win, s32 m, s32 item, s32 flag, s32 mode);
ORIG(0x06079D64) s32 x027_panel_items(u32 win, s32 m, s32 item, s32 flag, s32 mode);
ORIG(0x06079E8C) s32 x027_panel_class(u32 win, s32 m, s32 item, s32 flag, s32 mode);
ORIG(0x06079F50) s32 x027_list_draw(u32 win, s32 top);
ORIG(0x0607A088) void x027_set_lines(s32 labels, s32 msg);
ORIG(0x0607A09C) void x027_windows_init(s32 quiet);
ORIG(0x0607A174) void x027_windows_close(s32 all);
ORIG(0x0607A298) void x027_windows3_close(void);
ORIG(0x0607A2E8) void x027_info_y(s32 k);
ORIG(0x0607A328) void x027_item_window(s32 item);
ORIG(0x0607A34C) NO_TABLES void x027_item_info(s32 item, s32 n, s32 mode, s32 slot);
ORIG(0x0607A5DC) void x027_count_window(s32 n);
ORIG(0x0607A66C) void x027_gold_draw(s32 n, s32 mode);
ORIG(0x0607A70C) void x027_icons7_free(void);
ORIG(0x0607A78C) void x027_face_close(s32 all);
ORIG(0x0607A834) s32 x027_slot_pick(s32 m, s32 mode);
ORIG(0x0607ACAC) void x027_icons_free_n(s32 n);
ORIG(0x0607AD08) s32 x027_question(s32 msg, s32 y);
ORIG(0x0607AD3C) s32 x027_usable(s32 item, s32 slot, s32 mode);
ORIG(0x0607ADF0) s32 x027_item_list(u32 win, s32 *list, s32 x, s32 first, s32 n, s32 mode);
ORIG(0x0607B0D0) s32 x027_sign(s32 v);
ORIG(0x0607B0E8) s32 x027_next_class(s32 id);
ORIG(0x0607B148) s32 x027_promo_panel(s32 m);
ORIG(0x0607B4A4) s32 x027_find_d968(s32 item);
ORIG(0x0607B4FC) s32 x027_find_e2a0(s32 item);
ORIG(0x0607B548) void x027_order_save(s32 v);
ORIG(0x0607B584) void x027_order_load(void);
ORIG(0x0607B5DC) void x027_gold_add(s32 n);
ORIG(0x0607B608) s32 x027_blacksmith(s32 msg);
ORIG(0x0607B6CC) s32 x027_equip_offer(s32 id, s32 m, s32 item, s32 slot);
ORIG(0x0607B80C) s32 x027_deliver(void);
ORIG(0x0607BA78) s32 x027_not_ready(void);
ORIG(0x0607BA9C) s32 x027_new_order(void);
ORIG(0x0607BC98) s32 x027_choose(s32 material, s32 who, s32 *pprice);
ORIG(0x0607C1B4) s32 x027_value_e16c(void);
ORIG(0x0607C1C0) s32 x027_forge(s32 id, s32 slot, s32 item);
ORIG(0x0607C3F8) s32 x027_zero(s32 id, s32 slot, s32 item);
ORIG(0x0607C3FC) s32 x027_material(s32 item);

/* (X023 0x060787E4) an icon record made (as X008 0x06059F24: image mode 2, colour 0xA0, bank 0x2000 | bank): its command at (x, y), z
 * (0: 0x10000), linked into the window's list; -1 without a free command, else 0 */
ORIG(0x060787CC) s32 x027_icon_make(u32 list, u32 *rec, u32 src, s32 bank, s32 z)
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

/* (X023 0x060788CC) an icon record given a new text handle for the image at src (as X008 0x0605A00C), its command's z; 0 */
ORIG(0x060788B4) s32 x027_icon_redo(u32 *rec, u32 src, s32 z)
{
    s1st_text_free(rec[1]);
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    MEM16(rec[0] + 24) = (s32)rec[2] >> 3;
    MEM32(rec[0] + 12) = z;
    return 0;
}

/* (X023 0x0607892C) X008's four icons around (x, y) (0x0605A06C), copied with its helpers (nothing refers to this one): the items
 * (modes 1, 3) or spells (2, 4) of list in X021's frame, an item given the broken mark; modes 1 and 2 make the icons,
 * 3 and 4 remake them; 0 */
ORIG(0x06078914) NO_TABLES s32 x027_icons4_draw(u32 win, s32 *list, s32 x, s32 y, s32 mode)
{
#if OPT_BLACKSMITH
    return 0;
#endif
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
    s1st_decompress(MEM32(0x06068000), BUF_FRAME);
    for (k = 0; k <= 3; k++, rec += 7, it++) {
        src = 0;
        *it = list[k] & ITEM_ID_MASK;
        rec[5] = 24;
        rec[6] = 24;
        if (mode == 1 || mode == 3)
            src = ITEM_ICONS21[*it];
        if (mode == 2 || mode == 4)
            src = ((u32 *)SPELL_ICON_TAB(MEM32(0x06068030)))[*it] + 0x12A48;
        s1st_decompress(src + 0x002D0000, BUF_ICON);
        x021_icon_compose(BUF_FRAME, BUF_ICON, *it == 0);
        if (mode == 1 || mode == 3)
            x027_icon_mark((u8 *)MEM32(0x06068054), (s16)list[k]);
        if (mode == 1 || mode == 2)
            x027_icon_make(win, rec, MEM32(0x06068054), 0, 0x10000);
        else if (mode == 3 || mode == 4)
            x027_icon_redo(rec, MEM32(0x06068054), 0x10000);
    }
    return 0;
}

/* (X023 0x06078AB0) the icon picked from icon k on (X008 0x0605A1F0; unused here): the one under the cursor pulses (z up to 0x15000 and
 * back), after a move it is set back (meant for the others). Confirmed: its number; cancelled, or no item at k: -1 */
ORIG(0x06078A98) s32 x027_icons4_cursor(s32 k)
{
#if OPT_BLACKSMITH
    return 0;
#endif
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
        r = x027_icons4_input(k);
        if (r > -1) {
            k = r;
            continue;
        }
        if (r == -1)
            return -1;
        return r == -2 ? k : 0;
    }
}

/* (X023 0x06078B80) a frame, then the four icons' texts freed (X008 0x0605A2C0; unused here); 0 */
ORIG(0x06078B68) s32 x027_icons4_free(void)
{
#if OPT_BLACKSMITH
    return 0;
#endif
    s32 i;
    u32 *p = LIST_REC;
    s1st_frame_wait(1);
    for (i = 0; i <= 3; i++, p += 7)
        s1st_text_free(p[1]);
    return 0;
}

/* (X023 0x06078BBC) the four icons' buttons (X008 0x0605A2FC; each with sound 0x201): cancel -1, confirm -2; up, left, right and down
 * go to icons 0-3 where they hold something; else k */
ORIG(0x06078BA4) s32 x027_icons4_input(s32 k)
{
#if OPT_BLACKSMITH
    return 0;
#endif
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

/* (X023 0x06078CAC) an item's icon at dst (24 bytes a row) given the broken mark when its word v has bit 14 (X008 0x0605A3EC): X021's
 * marks (*0x06068024) unpacked to MARK_BUF and the second 8 x 8 copied in at 0x190 */
ORIG(0x06078C94) void x027_icon_mark(u8 *dst, u32 v)
{
#if OPT_BLACKSMITH
    return;
#endif
    s32 r, c;
    u8 *src = (u8 *)MARK_BUF;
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

/* (X023 0x0607A630) an item from the list of mode (x027_list: 0 the shop's, 1 the deals; none: the line +42, or +22 for the deals;
 * msg isn't read): rows of 7 icons with their prices (the window at (0xA0, 0xC9), the name above), the place kept in
 * *prow and *pcol (moved back to an item first); right and left go round the row and on to the next or the last
 * one (the last wraps to the first), down and up change rows. Returns the item, -1 cancelled or no list */
ORIG(0x06078CFC) s32 x027_pick(s32 mode, s32 msg, s32 *prow, s32 *pcol)
{
#if OPT_BLACKSMITH
    return -1;
#endif
    s32 last, row, col, shown = 0, idx, redraw = 0;
    u32 w;
    u16 pad;

    LIST_P = x027_list(mode, &last);
    if (!LIST_P) {
        SAY(mode ? 22 : 42);
        return -1;
    }
    if (!*LIST_P) return -1;
    for (;;) {
        if (LIST_P[*prow * 7 + *pcol]) break;
        if (--*pcol >= 0) continue;
        *pcol = 6;
        if (--*prow >= 0) continue;
        *prow = 0;
        if (*pcol) continue;
        break;
    }
    row = *prow;
    col = *pcol;
    idx = row * 7 + col;
    x027_item_window(LIST_P[idx]);
    w = x003_export3(0xA0, 0xC9, 0x12C, 36, 0);
    if (!w) goto close;
    if (!WIN_NAME) {
        WIN_NAME = x003_export3(0xA0, 119, 0x12C, 16, 0);
        if (!WIN_NAME) goto close;
    }
    shown = x027_icons_row(w, LIST_P + row * 7, 0, 0, 0);
    x003_text_at(LIST_P[idx] + BANK_ITEM_DESC_MSG, WIN_NAME, 0, 0);
    LIST_CURSOR = x003_export32(w, 0, 40, 40, 0);
    x003_export33(LIST_CURSOR, col * 44, 1, 6);
    if (last > row) {
        if (!ARROW_DN) ARROW_DN = x003_export32(w, 1, 0x4000, 0, 0);
        x003_export33(ARROW_DN, 20, 26, 6);
    }
    if (row > 0) {
        if (!ARROW_UP) ARROW_UP = x003_export32(w, 1, 0xC000, 0, 0);
        x003_export33(ARROW_UP, 20, -22, 6);
    }
    for (;;) {
        s1st_frame_wait(1);
        s1st_11560();
        pad = PAD_EDGE;
        if ((u16)(pad & *(u16 *)(GS + 0x104))) {
            s1st_sound(0x201);
            goto close;
        }
        if ((u16)(pad & *(u16 *)(GS + 0x106))) {
            s1st_sound(0x201);
            col = -1;
            goto close;
        }
        if (PAD_PRESS & 0x8000) {
            s1st_sound(0x200);
            if (col != shown - 1) {
                col++;
                redraw = 1;
            } else if (row < last) {
                col = 0;
                row++;
                redraw = 2;
            } else if (last) {
                col = 0;
                row = 0;
                redraw = 2;
            } else {
                col = 0;
                redraw = 1;
            }
        }
        if (PAD_PRESS & 0x4000) {
            s1st_sound(0x200);
            if (col) {
                col--;
                redraw = 1;
            } else if (row > 0) {
                col--;
                row--;
                redraw = 2;
            } else if (last) {
                col = -1;
                row = last;
                redraw = 2;
            } else {
                col = shown - 1;
                redraw = 1;
            }
        }
        if ((PAD_PRESS & 0x2000) && row != last) {
            s1st_sound(0x200);
            row++;
            redraw = 2;
        }
        if ((PAD_PRESS & 0x1000) && row) {
            s1st_sound(0x200);
            redraw = 2;
            row--;
        }
        if (!redraw) continue;
        if (redraw == 1) {
            if (col > 7) col = 0;
            if (col < 0) col = shown - 1;
        } else {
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
            WIN_CLEAR8(w);
            s1st_frame_wait(1);
            x027_icons_free_n(shown);
            s1st_frame_wait(1);
            shown = x027_icons_row(w, LIST_P + row * 7, 0, 0, 0);
            s1st_frame_wait(1);
            LIST_CURSOR = x003_export32(w, 0, 40, 40, 0);
            if (last > row) {
                if (!ARROW_DN) ARROW_DN = x003_export32(w, 1, 0x4000, 0, 0);
                x003_export33(ARROW_DN, 20, 26, 6);
            }
            if (row > 0) {
                if (!ARROW_UP) ARROW_UP = x003_export32(w, 1, 0xC000, 0, 0);
                x003_export33(ARROW_UP, 20, -22, 6);
            }
            if (col > 7) col = 0;
            if (col < 0 || col > shown - 1) col = shown - 1;
        }
        x003_export6(WIN_NAME);
        idx = row * 7 + col;
        x027_item_info(LIST_P[idx], 1, 0, 2);
        x003_text_at(LIST_P[idx] + BANK_ITEM_DESC_MSG, WIN_NAME, 0, 0);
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
    x027_icons_free_n(shown);
    if (WIN_NAME) {
        x003_window_close_se(WIN_NAME);
        WIN_NAME = 0;
    }
    if (col == -1) return -1;
    return LIST_P[row * 7 + col];
}

/* (X023 0x0607ABD8) up to 7 items of list as icons at (x + 20 + 44 k, y + 15), each with its price tag below (y + 35; the digits
 * DIGITS_IMG drawn on TAG_IMG by x027_price_digits); redo remakes the records in place. Returns how many */
ORIG(0x060792A4) s32 x027_icons_row(u32 win, u32 *list, s32 x, s32 y, s32 redo)
{
#if OPT_BLACKSMITH
    return 0;
#endif
    s32 n, price;
    u32 *rec, *tag;

    s1st_decompress(DIGITS_IMG, BUF_FRAME);
    for (n = 0; list[n]; ) {
        rec = ICON7(n);
        rec[3] = x + 20;
        rec[4] = y + 15;
        tag = PRICE7(n);
        tag[3] = x + 20;
        tag[4] = y + 35;
        rec[5] = 24;
        rec[6] = 24;
        tag[5] = 32;
        tag[6] = 8;
        s1st_decompress(TAG_IMG, TAG_BUF);
        price = PRICE(list[n]);
        if (price > 999999) price = 999999;
        if (price < 0) price = 9;
        x027_price_digits(price);
        s1st_decompress(ITEM_ICONS21[list[n]] + 0x002D0000, BUF_ICON);
        if (!redo) {
            x027_icon_make(win, rec, BUF_ICON, 0, 0x10000);
            x027_icon_make(win, tag, TAG_BUF, 0, 0x10000);
        } else {
            x027_icon_redo(rec, BUF_ICON, 0x10000);
            x027_icon_redo(tag, TAG_BUF, 0x10000);
        }
        n++;
        x += 44;
        if (n > 6) break;
    }
    return n;
}

/* (X023 0x0607AD10) a price's digits (5, leading zeros left out) drawn into the tag TAG_BUF from BUF_FRAME's 8 x 8 digits (5 rows, the
 * 0 pixels see-through), 6 apart from x 2, rows 2-6 */
ORIG(0x060793DC) void x027_price_digits(s32 v)
{
#if OPT_BLACKSMITH
    return;
#endif
    s16 d[5];
    s32 seen = 0, k, r, c;
    u8 *src, *dst, b;

    for (k = 4; k >= 0; k--) {
        d[k] = v % 10;
        v /= 10;
    }
    for (k = 0; k <= 4; k++) {
        if (d[k]) seen = 1;
        if (!seen && !d[k]) continue;
        src = (u8 *)(BUF_FRAME + (d[k] << 6));
        for (r = 0; r <= 4; r++) {
            dst = (u8 *)(TAG_BUF + 2 + (r + 2) * 32 + k * 6);
            for (c = 0; c <= 7; c++, src++, dst++) {
                b = *src;
                if (b) *dst = b;
            }
        }
    }
}

/* (X023 0x0607ADDC) the deals this shop sells into DEALS (kinds 0-0x12B the deals hold: the weapon shop's weapons, the item shop's
 * others), 0 ended. Returns DEALS */
ORIG(0x060794A8) u32 *x027_deals_list(void)
{
#if OPT_BLACKSMITH
    return 0;
#endif
    s32 n = 0, k;

    if (!MODE) {
        for (k = 0; k <= BANK_ITEM_LAST; k++)
            if (x002_deal_count(k, 0) && !x002_equip_slot(k)) DEALS[n++] = k;
    } else {
        for (k = 0; k <= BANK_ITEM_LAST; k++)
            if (x002_deal_count(k, 0) && x002_equip_slot(k)) DEALS[n++] = k;
    }
    DEALS[n] = 0;
    return DEALS;
}

/* (X023 0x0607AE80) the item list of mode: 0 the shop's (SHOP_LISTS[list id]), 1 the deals, 2 LISTS_E620 + the list id; its last row
 * of 7 into *plast. Others read from address 0 and return 0 (nobody passes them) */
ORIG(0x0607954C) __attribute__((optimize("no-isolate-erroneous-paths-dereference", "no-delete-null-pointer-checks")))
u32 *x027_list(s32 mode, s32 *plast)
{
#if OPT_BLACKSMITH
    return 0;
#endif
    s32 shop = SHOP, k = shop % 100 + (shop > 99 ? 20 : 0), n = 0;
    u32 *list = 0, *p;

    s1st_debug_number(k, 20, 15);
    s1st_debug_print(S_LIST_DEBUG, 15, 15);
    if (mode == 1)
        list = x027_deals_list();
    else if (mode == 0)
        list = SHOP_LISTS[k];
    else if (mode == 2)
        list = LISTS_E620 + k;
    p = list;
    if (*(volatile u32 *)p++)
        do n++;
        while (*(volatile u32 *)p++);
    *plast = (n - 1) / 7;
    return list;
}

/* (X023 0x0607AF80) 1 when the member holds anything (record +0x30, +0x2C or +0x2E) */
ORIG(0x0607964C) s32 x027_has_items(s32 id)
{
    if (*(s16 *)(x002_record(id) + 48)) return 1;
    if (*(s16 *)(x002_record(id) + 44)) return 1;
    if (*(s16 *)(x002_record(id) + 46)) return 1;
    return 0;
}

/* (X023 0x0607AFC8) a member shown as ailing: status +0xA6 above 0 or +0xA3 set (as X008 0x06059910) */
ORIG(0x06079694) s32 x027_ailing(s32 id)
{
    u8 *r = x002_record(id);
    if ((s8)r[0xA6] > 0)
        return 1;
    if (r[0xA3])
        return 1;
    return 0;
}

/* (X023 0x0607AFF8) a member's name colour: 3 down (HP 0), 5 with a status, else the default */
ORIG(0x060796C4) void x027_name_colour(s32 id)
{
    u8 *rec = x002_record(id);

    x003_style_reset();
    if (!*(s16 *)(rec + 0x82)) {
        x003_colour(3);
        return;
    }
    if (x027_ailing(id)) x003_colour(5);
}

/* (X023 0x0607B048) a member picked from the list (as X026 0x0607B0A8; mode passed to the panel; m the cursor's member; item the
 * panel's): the panel, the face and the list windows made once, then the pad (0x060214B4) up and down until confirm
 * (the member's index) or cancel (-1); the list's arrows removed */
ORIG(0x06079714) s32 x027_member_pick(s32 mode, s32 m, s32 item)
{
    s32 moved = 0;
    u16 pad;

    x008_icons_load();
    if (!m) {
        LIST_TOP = 0;
        LIST_CUR = 0;
    }
    x017_export6();
    if (!WIN_P) {
        WIN_P = x003_export3(0xF3, 0xB4, 0x80, 80, 0);
        if (!WIN_P) goto out;
        x027_panel(WIN_P, mode, m, item, 0);
    }
    if (!WIN_FACE) {
        WIN_FACE = x003_export3(42, 0xAC, 64, 64, 2);
        if (!WIN_FACE) goto out;
        x017_face(WIN_FACE, FACE_BUF, MEMBERS[m], 32, 32, 0);
    }
    if (!WIN_LIST) {
        WIN_LIST = x003_export3(126, 0xB4, 79, 80, 0);
        if (!WIN_LIST) goto out;
    }
    if (!LIST_CURSOR) LIST_CURSOR = x003_export32(WIN_LIST, 0, 78, 15, 0);
    x027_list_draw(WIN_LIST, LIST_TOP);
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
            x027_list_draw(WIN_LIST, LIST_TOP);
            x027_panel(WIN_P, mode, m, item, 1);
            x017_face(WIN_FACE, FACE_BUF, MEMBERS[m], 32, 32, 1);
            s1st_frame_wait(2);
            x003_export33(LIST_CURSOR, 0, LIST_CUR * 15 + 4, 6);
            moved = 0;
        }
    }
out:
    if (ARROW_UP) {
        x003_export34(ARROW_UP);
        ARROW_UP = 0;
    }
    if (ARROW_DN) {
        x003_export34(ARROW_DN);
        ARROW_DN = 0;
    }
    return m;
}

/* (X023 0x0607B344) the panel beside the list by mode (the shop's: 0 buy, 1 sell, 2 repair, 3 the deals): 0 and 3 the equipment
 * comparison, 6 the class (nothing passes it), the other modes up to 7 the items */
ORIG(0x06079A10) NO_TABLES s32 x027_panel(u32 win, s32 mode, s32 m, s32 item, s32 flag)
{
    if (mode == 0 || mode == 3)
        x027_panel_equip(win, m, item, flag, mode);
    else if (mode == 6)
        x027_panel_class(win, m, item, flag, mode);
    else if ((u32)mode <= 7)
        x027_panel_items(win, m, item, flag, mode);
    return 0;
}

/* (X023 0x0607B398) the equipment panel (as X026 0x0607B3DC): attack, defence, agility, move and luck (labels 0x9D-0xA2) with the item
 * worn for a moment, the changes (X008 export 9); can_equip -1: the items panel and how many the member holds (0x93D,
 * 0x93E); another refusal: 0x950 (-5, -6) or 0x948. Returns can_equip's answer */
ORIG(0x06079A64) s32 x027_panel_equip(u32 win, s32 m, s32 item, s32 flag, s32 mode)
{
    s32 slot = x002_equip_slot(item), r, k;
    s16 *pid = &MEMBERS[m];
    u8 *rec = x002_record(*pid);
    u32 o85, o86, o87, o89, o88;
    s16 was;

    r = x002_can_equip(*pid, item);
    if (r != 0 || slot == -1) {
        if (r == -1) {
            x027_panel_items(win, m, item, flag, mode);
            k = x008_char_count_item(MEMBERS[m], item);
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

/* (X023 0x0607B698) the items panel: the old icons freed (their words cleared), the member's six item words (record +0x2C..+0x36) into
 * ITEMS7, the labels (+5, +6) unless flag, the list with icons (mode + 9: all in two columns) */
ORIG(0x06079D64) s32 x027_panel_items(u32 win, s32 m, s32 item, s32 flag, s32 mode)
{
    u8 *rec = x002_record(MEMBERS[m]);
    s32 k;

    for (k = 0; k <= 6; k++)
        if (ITEMS7[k] & ITEM_ID_MASK) {
            if (ICON7(k)[1] != (u32)-1) {
                s1st_text_free(ICON7(k)[1]);
                ICON7(k)[1] = -1;
            }
            ITEMS7[k] = 0;
        }
    x003_export8(win, 0, 16, *(s16 *)(win + 8), *(s16 *)(win + 10));
    ITEMS7[0] = *(s16 *)(rec + 44);
    ITEMS7[1] = *(s16 *)(rec + 46);
    ITEMS7[2] = *(s16 *)(rec + 48);
    ITEMS7[3] = *(s16 *)(rec + 50);
    ITEMS7[4] = *(s16 *)(rec + 52);
    ITEMS7[5] = *(s16 *)(rec + 54);
    ITEMS7[6] = 0;
    if (!flag) {
        x003_text_at(LABELS + 5, win, 8, -1);
        x003_text_at(LABELS + 6, win, 54, -1);
    }
    x027_item_list(win, ITEMS7, 0, 0, 6, mode + 9);
    return 0;
}

/* (X023 0x0607B7C0) the class panel (mode 6, which nothing passes): the class's name and, from level 10 below class 32, an arrow (X008
 * export 10) and the class + 0x20 (else 0x6A) */
ORIG(0x06079E8C) s32 x027_panel_class(u32 win, s32 m, s32 item, s32 flag, s32 mode)
{
    u8 *rec = x002_record(MEMBERS[m]), *cls;

    WIN_CLEAR(win);
    cls = rec + 0x78;
    x003_text_at(*cls + 0x19F, win, 8, 9);
    if (*cls > 31 || rec[0x13] <= 9) {
        x003_text_at(0x6A, win, 8, 54);
        return 0;
    }
    x008_export10(win, 3, 32, 39, 5);
    x003_text_at(*cls + 0x19F + 32, win, 8, 54);
    return 0;
}

/* (X023 0x0607B884) the member list from top: five names (0x137) in their colours, the arrows when there are more above or below */
ORIG(0x06079F50) s32 x027_list_draw(u32 win, s32 top)
{
    s16 k;

    x003_export6(win);
    for (k = 0; k < MEMBER_N; ) {
        x027_name_colour(MEMBERS[k + top]);
        x003_msg_arg_set(MEMBERS[k + top], 1);
        x003_text_at(0x137, win, 6, (s16)(k * 15 + 2));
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

/* (X023 0x0607B9BC) the shop's lines and labels set (nothing refers to it) */
ORIG(0x0607A088) void x027_set_lines(s32 labels, s32 msg)
{
    MSG = msg;
    LABELS = labels;
}

/* (X023 0x0607B9D0) the shop's state cleared: no windows, the keeper's portrait (X022 20) unless quiet, the members (X002 export 20
 * mode 0), X017 export 6, the icon records */
ORIG(0x0607A09C) void x027_windows_init(s32 quiet)
{
    s16 k;

    WIN_A = 0;
    WIN_B = 0;
    WIN_C = 0;
    if (!quiet) x022_portrait_open(KEEPER, 42, 52, 0x880);
    MEMBER_N = x002_members(0, MEMBERS);
    x017_export6();
    for (k = 0; k <= 6; k++) {
        ICON7(k)[1] = -1;
        ITEMS7[k] = 0;
    }
    *(s32 *)(FACE_BUF + 4) = -1;
    LIST_CURSOR = 0;
    ARROW_DN = 0;
    ARROW_UP = 0;
    WIN_LIST = 0;
    WIN_P = 0;
    WIN_D940 = 0;
    WIN_FACE = 0;
}

/* (X023 0x0607BAA8) the member list's windows closed (the cursor, the arrows, the list, the panel; X008's icons; the panel's icons and
 * words); with all the face too */
ORIG(0x0607A174) void x027_windows_close(s32 all)
{
    s16 k;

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
    if (WIN_P) {
        x003_window_close_se(WIN_P);
        WIN_P = 0;
    }
    x008_icons_free();
    for (k = 0; k <= 6; k++)
        if (ITEMS7[k]) {
            if (ICON7(k)[1] != (u32)-1) {
                s1st_text_free(ICON7(k)[1]);
                ICON7(k)[1] = -1;
            }
            ITEMS7[k] = 0;
        }
    if (all && WIN_FACE) {
        x003_window_close_se(WIN_FACE);
        s1st_load_wait();
        WIN_FACE = 0;
        if (*(s32 *)(FACE_BUF + 4) != -1) s1st_text_free(*(s32 *)(FACE_BUF + 4));
        *(s32 *)(FACE_BUF + 4) = -1;
    }
}

/* (X023 0x0607BBCC) the three small windows (the item's, the count's, the gold's) closed */
ORIG(0x0607A298) void x027_windows3_close(void)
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

/* (X023 0x0607BC1C) their height: 0x9B (k), 112 */
ORIG(0x0607A2E8) void x027_info_y(s32 k)
{
    s16 y = k ? 0x9B : 112;

    if (WIN_A) *(s16 *)(WIN_A + 14) = y;
    if (WIN_B) *(s16 *)(WIN_B + 14) = y;
    if (WIN_C) *(s16 *)(WIN_C + 14) = y;
}

/* (X023 0x0607BC5C) the item's window and the gold window */
ORIG(0x0607A328) void x027_item_window(s32 item)
{
    x027_item_info(item, 1, 0, 2);
    x027_gold_draw(0, 0);
}

/* (X023 0x0607BC80) the item's window (at x 88 for the shop's modes 0, 3 and 6, else 0xA5): its name (0x51C + item); then by
 * x027_usable: 2 or 3 the labels +10, +11; for 0 in mode 1 +7, 2 +8, 4, 5 and 7 +9; otherwise the price for n (mode 1
 * 3/4 of it, 2 a quarter, 5 and 7 E2A0_VALUE) between the labels +0 and +4, and for equipment (kind 10-99) the range
 * low (0xBC) and, when it differs, high (0xBD) */
ORIG(0x0607A34C) NO_TABLES void x027_item_info(s32 item, s32 n, s32 mode, s32 slot)
{
    s32 v, x, r, low;
    u8 *row;

    if (mode == 1) {
        v = PRICE(item & ITEM_ID_MASK) * n * 3 / 4;
        x = 0xA5;
    } else if (mode == 2) {
        v = (s32)(PRICE(item & ITEM_ID_MASK) * n) / 4;
        x = 0xA5;
    } else if (mode == 4) {
        v = PRICE(item & ITEM_ID_MASK) * n;
        x = 0xA5;
    } else if (mode == 5 || mode == 7) {
        x027_find_e2a0(item & ITEM_ID_MASK);
        v = E2A0_VALUE;
        x = 0xA5;
    } else {
        v = PRICE(item & ITEM_ID_MASK) * n;
        x = 88;
    }
    if (!WIN_A) {
        WIN_A = x003_export3(x, 0x9B, 0x9C, 30, 0);
        if (!WIN_A) return;
    } else
        x003_export6(WIN_A);
    if (item == -1) return;
    x003_text_at((item & ITEM_ID_MASK) + BANK_ITEM_NAME_MSG, WIN_A, 0, 0);
    r = x027_usable(item, slot, mode);
    if (r) {
        if (r == 2) {
            x003_text_at(LABELS + 10, WIN_A, 8, 16);
            return;
        }
        if (r == 3) {
            x003_text_at(LABELS + 11, WIN_A, 8, 16);
            return;
        }
    } else {
        if (mode == 1) {
            x003_text_at(LABELS + 7, WIN_A, 6, 16);
            return;
        }
        if (mode == 2) {
            x003_text_at(LABELS + 8, WIN_A, 6, 16);
            return;
        }
        if ((u32)(mode - 4) <= 1 || mode == 7) {
            x003_text_at(LABELS + 9, WIN_A, 8, 16);
            return;
        }
    }
    x003_text_at(LABELS, WIN_A, 70, 16);
#if OPT_FIX_PRICE_FIELD                         /* (options.h) clear of the English "PRICE" label */
    x003_number(v, 5, WIN_A, 99, 16);
#else
    x003_number(v, 7, WIN_A, 72, 16);
#endif
    x003_text_at(LABELS + 4, WIN_A, 0x90, 16);
    row = x002_item(item);
    if ((u8)(row[2] - 10) > 89) return;
    x003_text_at(0xBC, WIN_A, 0, 16);
    low = row[5] & 15;
    x003_number(low, 1, WIN_A, 24, 16);
    if (row[5] >> 4 == low) return;
    x003_text_at(0xBD, WIN_A, 43, 16);
    x003_number(row[5] >> 4, 1, WIN_A, 44, 16);
}

/* (X023 0x0607BF10) a count window (labels +1, +2; nothing refers to it) */
ORIG(0x0607A5DC) void x027_count_window(s32 n)
{
    if (!WIN_B) {
        WIN_B = x003_export3(0xAA, 0x9A, 60, 30, 0);
        if (!WIN_B) return;
    } else
        x003_export6(WIN_B);
    x003_text_at(LABELS + 1, WIN_B, 0, 0);
    x003_text_at(LABELS + 2, WIN_B, 40, 15);
    x003_number(n, 2, WIN_B, 10, 15);
}

/* (X023 0x0607BFA0) the gold window at (0xDD, 0x9B) (labels +3, +4): the gold less n */
ORIG(0x0607A66C) void x027_gold_draw(s32 n, s32 mode)
{
    s32 gold = GOLD;

    if (!WIN_C) {
        WIN_C = x003_export3(0xDD, 0x9B, 84, 30, 0);
        if (!WIN_C) return;
    } else
        x003_export6(WIN_C);
    x003_text_at(LABELS + 3, WIN_C, 0, -1);
    x003_text_at(LABELS + 4, WIN_C, 72, 15);
    x003_number(gold - n, 6, WIN_C, 8, 15);
}

/* (X023 0x0607C040) the item list's icons freed (their words cleared) and the list cursor removed */
ORIG(0x0607A70C) void x027_icons7_free(void)
{
    s16 k;

    for (k = 0; k <= 6; k++)
        if (ITEMS7[k]) {
            if (ICON7(k)[1] != (u32)-1) {
                s1st_text_free(ICON7(k)[1]);
                ICON7(k)[1] = -1;
            }
            ITEMS7[k] = 0;
        }
    if (LIST_CURSOR) {
        x003_export34(LIST_CURSOR);
        LIST_CURSOR = 0;
    }
}

/* (X023 0x0607C0C0) the slot picker's windows closed; with all the face too (its handle freed) */
ORIG(0x0607A78C) void x027_face_close(s32 all)
{
    if (all && WIN_FACE) {
        s1st_load_wait();
        x003_window_close_se(WIN_FACE);
        WIN_FACE = 0;
        s1st_text_free(*(s32 *)(FACE_BUF + 4));
        *(s32 *)(FACE_BUF + 4) = -1;
    }
    if (WIN_D944) {
        x003_window_close_se(WIN_D944);
        WIN_D944 = 0;
    }
    if (WIN_D940) {
        if (LIST_CURSOR) {
            x003_export34(LIST_CURSOR);
            LIST_CURSOR = 0;
        }
        x003_window_close_se(WIN_D940);
        WIN_D940 = 0;
    }
    if (WIN_NAME) {
        x003_window_close_se(WIN_NAME);
        WIN_NAME = 0;
    }
}

/* (X023 0x0607C168) one of a member's items picked (mode the shop's, passed on to the item windows): the hands (2) in one window, the
 * bag (4) in the other ("nothing" 0x947, 0x93E), the item's name above (0x3A6 + item) and its window; the pad right
 * and left go round the filled slots. Returns the slot (0, 1 the hands, 2-5 the bag), -1 cancelled or nothing held */
ORIG(0x0607A834) s32 x027_slot_pick(s32 m, s32 mode)
{
    s32 k = -1, redraw = 1, a, b;
    s16 *pid = &MEMBERS[m];
    u8 *rec = x002_record(*pid);
    u16 pad;

    if (!WIN_FACE) {
        WIN_FACE = x003_export3(42, 0xAC, 64, 64, 2);
        if (!WIN_FACE) return k;
        x017_face(WIN_FACE, FACE_BUF, *pid, 32, 32, 0);
    }
    if (!WIN_D940) {
        WIN_D940 = x003_export3(125, 0xC5, 77, 28, 0);
        if (!WIN_D940) return k;
    } else
        WIN_CLEAR(WIN_D940);
    if (!WIN_D944) {
        WIN_D944 = x003_export3(0xF3, 0xC5, 0x84, 28, 0);
        if (!WIN_D944) return k;
    } else
        WIN_CLEAR(WIN_D944);
    if (!WIN_NAME) {
        WIN_NAME = x003_export3(0xA0, 119, 0x12C, 16, 0);
        if (!WIN_NAME) return k;
    } else
        WIN_CLEAR(WIN_NAME);
    ITEMS7[0] = *(s16 *)(rec + 44);
    ITEMS7[1] = *(s16 *)(rec + 46);
    ITEMS7[2] = *(s16 *)(rec + 48);
    ITEMS7[3] = *(s16 *)(rec + 50);
    ITEMS7[4] = *(s16 *)(rec + 52);
    ITEMS7[5] = *(s16 *)(rec + 54);
    ITEMS7[6] = 0;
    a = x027_item_list(WIN_D940, ITEMS7, 0, 0, 2, mode);
    b = x027_item_list(WIN_D944, ITEMS7 + 2, 0, 2, 4, mode);
    if (!a) {
        x003_text_at(0x947, WIN_D940, 0, 8);
        k = 0;
    } else
        k = a;
    if (!b)
        x003_text_at(0x93E, WIN_D944, 10, 8);
    else
        k = 2;
    if (a + b == 0) {
        k = -1;
        x027_item_info(k, 1, mode, 2);
        do {
            s1st_frame_wait(1);
            s1st_11560();
            pad = PAD_EDGE;
        } while (!(u16)(pad & *(u16 *)(GS + 0x104)) && !(u16)(pad & *(u16 *)(GS + 0x106)));
        s1st_sound(0x201);
        return -1;
    }
    if (!LIST_CURSOR) LIST_CURSOR = x003_export32(WIN_D940, 0, 28, 28, 0);
    if (!ITEMS7[k])
        do {
            if (++k > 5) k = 0;
        } while (!ITEMS7[k]);
    x027_item_info(ITEMS7[k] & ITEM_ID_MASK, 1, mode, 2);
    s1st_frame_wait(1);
    for (;;) {
        if (redraw) {
            x003_export6(WIN_NAME);
            x027_item_info(ITEMS7[k], 1, mode, k);
            x003_text_at((ITEMS7[k] & ITEM_ID_MASK) + BANK_ITEM_DESC_MSG, WIN_NAME, 0, -1);
            if (LIST_CURSOR) x003_export33(LIST_CURSOR, k * 30 + (k > 1 ? 30 : 4), 0, 6);
            redraw = 0;
        }
        s1st_frame_wait(1);
        s1st_11560();
        if ((PAD_PRESS & 0x8000) && k != -1) {
            s1st_sound(0x200);
            k++;
            if (!(ITEMS7[k] & ITEM_ID_MASK))
                do {
                    if (++k > 5) k = 0;
                } while (!(ITEMS7[k] & ITEM_ID_MASK));
            redraw = 1;
        }
        if ((PAD_PRESS & 0x4000) && k != -1) {
            s1st_sound(0x200);
            if (--k < 0) k = 5;
            while (!(ITEMS7[k] & ITEM_ID_MASK))
                if (--k < 0) k = 5;
            redraw = 1;
        }
        pad = PAD_EDGE;
        if ((u16)(pad & *(u16 *)(GS + 0x104))) {
            s1st_sound(0x201);
#if OPT_BLACKSMITH
            /* Reforge: a slot this picker greys (x027_usable 0 on the whole item word: not a crafted weapon, broken (bit 14), or cursed or locked in
             * the hands) is marked refused (BS_REFUSED), which x027_material answers with 0: x027_new_order then refuses it with the
             * not-a-material line +3. x027_new_order reads only the kind (word & 0x1FF), so the word is tested here (the owner's BS2: "broken no
             * (must be repaired), and equipped+cursed no (must be priest cured)") */
            if (BS_REFORGE == 1 && !x027_usable(ITEMS7[k], k, mode)) BS_REFORGE = BS_REFUSED;
#endif
            return k;
        }
        if ((u16)(pad & *(u16 *)(GS + 0x106))) {
            s1st_sound(0x201);
            return -1;
        }
    }
}

/* (X023 0x0607C5E0) the first n icon records' and price tags' handles freed */
ORIG(0x0607ACAC) void x027_icons_free_n(s32 n)
{
    s32 k;

    for (k = 0; k < n; k++) {
        s1st_text_free(ICON7(k)[1]);
        s1st_text_free(PRICE7(k)[1]);
        ICON7(k)[1] = -1;
        PRICE7(k)[1] = -1;
    }
}

/* (X023 0x0607C63C) a yes/no question: the message, X021's question (1, y). 0 yes */
ORIG(0x0607AD08) s32 x027_question(s32 msg, s32 y)
{
    s32 r;

    x003_say(msg, 87, 20, 0x81);
    r = x021_question(1, y);
    x003_close_all();
    return r;
}

/* (X023 0x0607C670) an item usable in a list by the shop's mode: 1 (sell) not cursed (row +3 bit 0) or locked (bit 3) in the hands and
 * worth something; 2 (repair) broken (bit 14) and not locked in the hands; 4 and 5 the two lookups (2 or 3 when
 * found); others 0 */
ORIG(0x0607AD3C) s32 x027_usable(s32 item, s32 slot, s32 mode)
{
    s32 id = item & ITEM_ID_MASK;
    u8 *row = x002_item(id);

    if (mode == 1) {
        if ((row[3] & 1) && slot <= 1) return 0;
        if ((row[3] & 8) && slot <= 1) return 0;
        return *(u16 *)row != 0;
    }
    if (mode == 2) {
        if (!(item & 0x4000)) return 0;
        if ((row[3] & 8) && slot <= 1) return 0;
        return 1;
    }
#if OPT_BLACKSMITH
    if (mode == 4 && BS_REFORGE == BS_TEMPER) return x027_bs_temperable(item) ? 3 : 0;   /* Temper: a shop weapon not yet tempered (3: the label +11 "Temper Item", the original's unused one) */
    if (mode == 4 && BS_REFORGE) {   /* Reforge: a crafted weapon (not broken, not cursed or locked in the hands) stands for a material */
        if (item & 0x4000) return 0;   /* broken (bit 14): the owner's BS2, "broken no (must be repaired)" */
        if ((row[3] & 9) && slot <= 1) return 0;
        return x027_bs_crafted(id) ? 2 : 0;
    }
#endif
    if (mode == 4) return x027_find_d968(id);
    if (mode == 5) return x027_find_e2a0(id);
    return 0;
}

/* (X023 0x0607C724) items with icons into window win (as X026 0x0607C5F0): entries first to first + n - 1 from list (empty words
 * skipped), each an icon record: in a row 30 apart (mode up to 8), or two to a column 25 apart; X021's item icon with
 * the equipped mark (the hands, when usable; mode up to 8) and the broken mark (bit 14, when usable), greyed (+12 less
 * 0x8000) when not usable by mode (mode - 9 above 8). Returns how many were drawn */
ORIG(0x0607ADF0) s32 x027_item_list(u32 win, s32 *list, s32 x, s32 first, s32 n, s32 mode)
{
    u8 marks[128], icon[576];
    s32 i, count = 0, item, um = mode, row, col;
    u32 *rec;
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
        if (i <= 1 && x027_usable(item, i, um) && mode <= 8 && !OPT_BLACKSMITH)   /* the Blacksmith mod drops the worn items' "E" on its own pickers too (round 96 BS19 A) */
            for (row = 0; row <= 7; row++, d += 16)
                for (col = 0; col <= 7; col++, d++, s++)
                    if (*s) *d = *s;
        d = icon + 0x180;
        if ((item & 0x4000) && x027_usable(item, i, um)) {
            d += 16;
            s = marks + 64;
            for (row = 0; row <= 7; row++, d += 16)
                for (col = 0; col <= 7; col++, d++, s++)
                    if (*s) *d = *s;
        }
#if OPT_BLACKSMITH
        BS_SPARKLE(icon, item, BS_ITEM_CG);     /* a tempered weapon's sparkle top left, over the marks (blacksmith.h; round 93 BS16) */
#endif
        if (rec[1] == (u32)-1)
            x027_icon_make(win, rec, (u32)icon, 0, 0x10000);
        else
            x027_icon_redo(rec, (u32)icon, 0x10000);
        if (!x027_usable(item, i, um)) *(s32 *)(rec[0] + 12) -= 0x8000;
        count++;
    }
    return count;
}

/* (X023 0x0607CA04) 0, 1 up or 2 down: a change's sign for X008 export 10's arrow */
ORIG(0x0607B0D0) s32 x027_sign(s32 v)
{
    if (!v) return 0;
    return v > 0 ? 1 : 2;
}

/* (X023 0x0607CA1C) a character's next class (nothing refers to it): class + 32 up to class 31, else the second promotion's (PROMO2),
 * else the class */
ORIG(0x0607B0E8) s32 x027_next_class(s32 id)
{
    u8 cls = x002_record(id)[0x78];
    s8 *p;

    if (cls <= 31) return cls + 32;
    for (p = PROMO2; p[1] != -1; p += 4)
        if (p[1] == cls) return p[2];
    return cls;
}

/* (X023 0x0607CA7C) the promotion panel (X026 0x0607C8F8 is its copy; nothing refers to it, and the gains come from X033 export 5 at
 * 0x0607803C, which in X023 is the middle of the menu's image): the face, the name, the class and the next one, max
 * HP, max MP, attack, defence, agility (labels "MAXHP", "MAXMP", 0x9D-0x9F) now and with the gains, the arrows */
ORIG(0x0607B148) s32 x027_promo_panel(s32 m)
{
#if OPT_BLACKSMITH
    return 0;   /* the slot's tail holds x027_bs_gamble */
#endif
    s16 *pid = &MEMBERS[m];
    u8 *rec = x002_record(*pid), *cls;
    u8 *g = x033_gains(*pid, rec[0x78] + 32);

    if (!g) return 0;
    if (!WIN_FACE) {
        WIN_FACE = x003_export3(42, 0xAC, 64, 64, 2);
        if (!WIN_FACE) return 0;
        x017_face(WIN_FACE, FACE_BUF, *pid, 32, 32, 0);
    }
    if (!WIN_P) {
        WIN_P = x003_export3(0xC5, 0xB4, 0xDC, 80, 0);
        if (!WIN_P) return 0;
    }
    x027_name_colour(MEMBERS[m]);
    x003_msg_arg_set(MEMBERS[m], 1);
    x003_text_at(0x137, WIN_P, 4, 2);
    x003_style_reset();
    cls = rec + 120;
    x003_text_at(*cls + 0x19F, WIN_P, 8, 24);
    x008_export10(WIN_P, 3, 30, 48, 5);
    x003_text_at(*cls + 0x19F + 32, WIN_P, 8, 54);
    x003_style_reset();
    x003_string(S_MAXHP, WIN_P, 95, 2);
    x003_string(S_MAXMP, WIN_P, 95, 17);
    x003_text_at(0x9D, WIN_P, 95, 32);
    x003_text_at(0x9E, WIN_P, 95, 47);
    x003_text_at(0x9F, WIN_P, 95, 62);
    x003_number_style(8);
    x003_number(*(s16 *)(rec + 16), 3, WIN_P, 0x87, 2);
    x003_number(rec[18], 3, WIN_P, 0x87, 17);
    x003_number(rec[0x85], 3, WIN_P, 0x87, 32);
    x003_number(rec[0x86], 3, WIN_P, 0x87, 47);
    x003_number(rec[0x87], 3, WIN_P, 0x87, 62);
    x008_export10(WIN_P, x027_sign(*(s16 *)(g + 4)), 0xB5, 10, 0);
    x008_export10(WIN_P, x027_sign(*(s16 *)(g + 6)), 0xB5, 25, 1);
    x008_export10(WIN_P, x027_sign(*(s16 *)(g + 8)), 0xB5, 40, 2);
    x008_export10(WIN_P, x027_sign(*(s16 *)(g + 10)), 0xB5, 55, 3);
    x008_export10(WIN_P, x027_sign(*(s16 *)(g + 12)), 0xB5, 70, 4);
    x003_number(*(s16 *)(rec + 16) + *(s16 *)(g + 4), 3, WIN_P, 0xAF, 2);
    x003_number(rec[18] + *(s16 *)(g + 6), 3, WIN_P, 0xAF, 17);
    x003_number(rec[0x85] + *(s16 *)(g + 8), 3, WIN_P, 0xAF, 32);
    x003_number(rec[0x86] + *(s16 *)(g + 10), 3, WIN_P, 0xAF, 47);
    x003_number(rec[0x87] + *(s16 *)(g + 12), 3, WIN_P, 0xAF, 62);
    x003_style_reset();
    return 0;
}

/* (X023 0x0607CDD8) the item's row in TABLE_D968 (into FOUND_K): 2; else its row in TABLE_E2A0 (keyed by its +0): 3; else 0 */
ORIG(0x0607B4A4) s32 x027_find_d968(s32 item)
{
    s16 *p;
    s32 k;

    if (TABLE_D968[0] != -1)
        for (p = TABLE_D968, k = 0; ; k++) {
            if (*p == item) {
                FOUND_K = k;
                return 2;
            }
            p += 20;
            if (*p == -1) break;
        }
    if (TABLE_E2A0[0] != -1)
        for (p = TABLE_E2A0, k = 0; ; k++) {
            if (*p == item) {
                FOUND_K = k;
                return 3;
            }
            p += 6;
            if (*p == -1) break;
        }
    return 0;
}

/* (X023 0x0607CE30) the row of TABLE_E2A0 for E2A0_KEY and the item: its value (+8) into E2A0_VALUE, 1; else 0 (the table is empty) */
ORIG(0x0607B4FC) s32 x027_find_e2a0(s32 item)
{
    s16 *p = TABLE_E2A0;
    s32 off = 0;

    if (*p == -1) return 0;
    for (;;) {
        if (*p == E2A0_KEY && p[1] == item) {
            E2A0_VALUE = *(s32 *)(p + 4);
            return 1;
        }
        off += 12;
        p += 6;
        if (*(s16 *)((u8 *)TABLE_E2A0 + off) == -1) return 0;
    }
}

/* the order kept: v's high byte in flag byte 0x600, its low byte in 0x610 */
ORIG(0x0607B548) void x027_order_save(s32 v)
{
    x002_flag_byte_set(0x600, v >> 8);
    x002_flag_byte_set(0x610, v & 0xFF);
}

/* ORDER read back from flag bytes 0x600 and 0x610 (shown in debug mode with "kajiya_bkup") */
ORIG(0x0607B584) void x027_order_load(void)
{
    s32 hi = x002_flag_byte(0x600);

    ORDER = hi << 8 | x002_flag_byte(0x610);
    s1st_debug_number(ORDER, 15, 10);
    s1st_debug_print(S_KAJIYA, 5, 10);
}

/* the gold changed by n (kept within 0-999,999; no sound) */
ORIG(0x0607B5DC) void x027_gold_add(s32 n)
{
    u8 *gs = GS;
    s32 g = *(s32 *)(gs + 12) + n;

    *(s32 *)(gs + 12) = g;
    if (g < 0) *(s32 *)(gs + 12) = 0;
    gs = GS;
    if (*(s32 *)(gs + 12) > 999999) *(s32 *)(gs + 12) = 999999;
}

/* export 0: the blacksmith (msg its first line): the lists' state set up (x027_windows_init, no portrait); with an
 * order in, story flag 0x210 clear the weapon is ready (x027_deliver), set it isn't yet (x027_not_ready); else a new
 * order (x027_new_order): any answer but 0 sets flags 0x310 and 0x210, a forge cancelled (-1) too */
ORIG(0x0607B608) s32 x027_blacksmith(s32 msg)
{
#if OPT_BLACKSMITH
    s32 back = msg & BS_ARG_BACK, scen = (msg >> BS_ARG_SCEN_SHIFT) & 3;

    msg &= 0xFFFF;
#endif
    s1st_debug_mark();
    s1st_frame_wait(2);
    FOUND_K = 0;
    MSG2 = msg + 12;
    WIN_P = 0;
    WIN_FACE = 0;
    LABELS = msg;
    x027_windows_init(1);
    x027_order_load();
#if OPT_BLACKSMITH
    /* the Blacksmith mod: an order waiting is delivered (or not ready) as before; then the menu (x027_bs_talk), or from behind the counter the
     * greeting and the Gamble's offer (once a visit: x027_bs_gamble); from the front the Gamble may follow the menu at the Haggle's rate */
    BS_REFORGE = 0;
    BS_IN = 0;
    if (ORDER) {
        if (x002_flag(0x210)) {
            x027_not_ready();
            return 0;
        }
        if (!x027_deliver()) return 0;
    }
    if (back && !x002_flag(BS_VISIT_FLAG)) {
        SAY2(0);
        x027_bs_gamble(1, scen);
        return 0;
    }
    if (x027_bs_talk()) {
        x002_flag_set(0x310);
        x002_flag_set(0x210);
    } else
        x027_bs_gamble(0, scen);
    return 0;
#endif
    if (ORDER) {
        if (!x002_flag(0x210))
            x027_deliver();
        else
            x027_not_ready();
    } else if (x027_new_order()) {
        x002_flag_set(0x310);
        x002_flag_set(0x210);
    }
    return 0;
}

/* the weapon just handed over put on (+23 asked; as X023's 0x0607A334) unless the member can't, or the piece worn is
 * cursed or can't be taken off; a cursed one's line 0x8BD; the items panel. 0 */
ORIG(0x0607B6CC) s32 x027_equip_offer(s32 id, s32 m, s32 item, s32 slot)
{
    s32 e = x002_equip_slot(item);
    s32 old = *(s16 *)(x002_record(id) + 44 + 2 * e);

    if (x002_can_equip(id, item)) return 0;
    old &= ITEM_ID_MASK;
    if (x002_item(old)[3] & 1) return 0;
    if (x002_item(old)[3] & 8) return 0;
    x003_msg_arg_set(id, 1);
    if (x027_question(MSG2 + 23, 112)) return 0;
    x002_record(id);
    x002_equip(id, slot);
    if (x002_item(item)[3] & 1) {
        s1st_sound(0x104);
        x003_style_reset();
        x003_msg_arg_set(id, 1);
        x003_say(0x8BD, 0xA0, 112, 1);
    }
    WIN_CLEAR(WIN_P);
    x027_panel_items(WIN_P, m, item, 0, 0);
    return 0;
}

/* the order ready: when some member's fourth bag slot is free (else +17), its line (+16, or +15 after flag 0x310)
 * and a member for it (+20 none: 0); a full bag +18; a member who can't wear it even promoted is asked (+19); the
 * weapon given (+22), offered to put on (x027_equip_offer), the order cleared (+24). 1 when handed over */
ORIG(0x0607B80C) s32 x027_deliver(void)
{
    s32 m = 0, id, room = 0, k, r, slot;
    u8 *rec;

    for (k = 0; k < MEMBER_N; k++)
        if (!*(s16 *)(x002_record(MEMBERS[k]) + 54)) room = 1;
    if (!room) {
        SAY2(17);
        return 0;
    }
    r = x002_flag(0x310);
    x003_msg_arg_set(ORDER, 2);
    SAY2(r ? 15 : 16);
    for (;;) {
        m = x027_member_pick(0, m, ORDER);
        if (m == -1) {
            x027_windows3_close();
            x027_windows_close(1);
            x003_close_all();
            SAY2(20);
            return 0;
        }
        id = MEMBERS[m];
        x003_close_all();
        if (*(s16 *)(x002_record(id) + 54)) {
            x003_msg_arg_set(id, 1);
            SAY2(18);
            x008_icons_free();
            continue;
        }
        if (!x002_can_equip(id, ORDER)) break;
        rec = x002_record(id);
        CLS_TRY(rec);
        r = x002_can_equip(id, ORDER);
        rec = x002_record(id);
        CLS_UNDO(rec);
        if (!r) break;
        x003_msg_arg_set(id, 1);
        if (!x027_question(MSG2 + 19, 92)) break;
        SAY2(21);
        x008_icons_free();
    }
    x027_windows3_close();
    slot = x002_give_item(id, ORDER);
    WIN_CLEAR(WIN_P);
    x027_panel_items(WIN_P, m, ORDER, 0, 0);
    SAY2(22);
    x027_equip_offer(id, m, ORDER, slot);
    x027_windows_close(1);
    x027_order_save(0);
    SAY2(24);
    return 1;
}

/* the order not ready yet (+14). 0 */
ORIG(0x0607BA78) s32 x027_not_ready(void)
{
    SAY2(14);
    return 0;
}

/* a new order (+0): a member with items (none chosen: +1, +2), one of its items; a material (x027_material) goes on to
 * x027_forge, anything else +3. Returns the forge's answer (1 ordered, -1 not), else 0 */
ORIG(0x0607BA9C) s32 x027_new_order(void)
{
    s32 m = 0, result = 0, id, slot, item, kind;
    u8 *rec;

#if OPT_BLACKSMITH
    if (!BS_IN)   /* (the menu's talk said the greeting) */
#endif
    SAY2(0);
    for (;;) {
        s1st_debug_mark();
        s1st_frame_wait(2);
        E2A0_KEY = 0;
        s1st_frame_wait(1);
        x027_face_close(0);
        x027_windows3_close();
        m = x027_member_pick(4, m, 0);
        if (m == -1) {
            x027_windows_close(1);
            x003_close_all();
#if OPT_BLACKSMITH
            if (BS_IN) {   /* back to the menu */
                result = -2;
                break;
            }
#endif
            SAY2(1);
            SAY2(2);
            break;
        }
        id = MEMBERS[m];
        if (!x027_has_items(id)) continue;
        rec = x002_record(id);
        s1st_debug_number(id, 25, 5);
        x027_windows_close(0);
        slot = x027_slot_pick(m, 4);
        if (slot == -1) continue;
        x003_close_all();
        item = *(s16 *)(rec + 44 + 2 * slot) & ITEM_ID_MASK;
        s1st_debug_number(slot, 25, 6);
        s1st_debug_number(item, 25, 7);
        kind = x027_material(item);
        s1st_debug_number(FOUND_K, 25, 9);
        if (kind == 2) {
            result = x027_forge(id, slot, item);
            break;
        }
        if (kind == 3) {
            result = x027_zero(id, slot, item);
            break;
        }
        x027_windows3_close();
        x027_face_close(1);
        SAY2(3);
    }
    x027_windows3_close();
    x027_face_close(1);
    x003_close_all();
    return result;
}

#if OPT_SINGLE_WEAPON
/* the member's one weapon type under Single Weapon (the same draw as X002's x002_single_type and tools/builder/single_weapon.py:
 * the seed OPT_SINGLE_WEAPON, no division) out of its own types, record +0x5A-0x5D; 0 for none */
static u32 x027_single_type(const u8 *r, u32 id)
{
    u32 h = (u32)OPT_SINGLE_WEAPON ^ (id * 0x9E3779B1u), n = 0, i;
    h ^= h >> 15; h *= 0x85EBCA6Bu; h ^= h >> 13;
    for (i = 0; i < 4; i++)
        if (r[0x5A + i]) n++;
    if (!n) return 0;
    h = ((h >> 8) & 0xFFFF) * n >> 16;
    for (i = 0; i < 4; i++)
        if (r[0x5A + i] && !h--) return r[0x5A + i];
    return 0;
}
#endif

/* the weapon a material makes for a member (debug lines with story flag 0x128): the first of the material's rows
 * (MATERIALS from FOUND_K) whose type is any (0x81) or a worn weapon's kind; else the first whose type is one of the
 * member's 8 bytes at +0x5A (or 0x81); none: 0 ("CAN NOT 2"). Of that row's weapons the ones the member can wear
 * (none, below the top tier: then also those it could wear promoted, X002 export 42's -5 and -6), one at random by
 * their weights; *pprice the row's price (none: 0) */
ORIG(0x0607BC98) s32 x027_choose(s32 material, s32 who, s32 *pprice)
{
    s32 skills[9];
    s16 cands[8][2];
    s32 kinds[2], retry = 0, row = 0, found = 0, k, j, n, y, r, total, pick, w;
    u8 *rec = x002_record(who);
    s16 *mt;

    x027_material(material);
    if (x002_flag(0x128)) {
        s1st_debug_number(FOUND_K, 15, 10);
        s1st_debug_number(material, 15, 11);
    }
    kinds[0] = x002_item(*(s16 *)(rec + 44) & ITEM_ID_MASK)[2];
    kinds[1] = x002_item(*(s16 *)(rec + 46) & ITEM_ID_MASK)[2];
    for (k = 0; k <= 7; k++) {
        skills[k] = rec[90 + k];
        if (x002_flag(0x128)) s1st_debug_number(skills[k], 0, k + 15);
    }
    skills[8] = 0x81;
#if OPT_SINGLE_WEAPON
    if (who < 60) {   /* Single Weapon: the member's weapon types shrink to the drawn one (worn and own-type tests alike) */
        u32 d = x027_single_type(rec, who);
        for (k = 0; k <= 3; k++)
            if (skills[k] < 100 && skills[k] != d) skills[k] = 0;
        for (k = 0; k <= 1; k++)
            if (kinds[k] >= 10 && kinds[k] < 100 && kinds[k] != d) kinds[k] = 0;
    }
#endif
    if (x002_flag(0x128)) {
        s1st_debug_number(MAT_KEY(MATERIALS + 20 * FOUND_K), 0, 7);
        s1st_debug_number(FOUND_K, 0, 9);
        s1st_debug_number(material, 0, 10);
        s1st_debug_number(who, 0, 11);
        s1st_debug_number(kinds[0], 0, 12);
        s1st_debug_number(kinds[1], 0, 13);
    }
    /* a row for a worn weapon's kind */
    k = FOUND_K;
    mt = MATERIALS + 20 * k;
    if (MAT_KEY(mt) == material) {
        for (j = 0; ; j++) {
            if (x002_flag(0x128)) s1st_debug_number(k, 10, j + 15);
            if (MAT_TYPE(mt) == 0x81) {
                found = 1;
                s1st_debug_print(S_ALLMIGHTY, 15, 5);
            } else
                for (n = 0; n <= 1; n++)
                    if (MAT_TYPE(mt) == kinds[n]) {
                        found = 1;
                        s1st_debug_print(S_NOW_EQ_OK, 15, 5);
                        break;
                    }
            mt += 20;
            if (found) {
                s1st_debug_mark();
                s1st_frame_wait(1);
                s1st_debug_print(S_NOW_EQ_OK, 15, 5);
                row = k;
                goto chosen;
            }
            k++;
            if (MAT_KEY(mt) != material) break;
        }
    }
    /* a row for one of the member's types */
    s1st_debug_print(S_EQ_LIST_CHK, 15, 5);
    s1st_debug_number(MAT_TYPE(MATERIALS + 20 * FOUND_K), 20, 13);
    k = FOUND_K;
    for (mt = MATERIALS + 20 * k; MAT_KEY(mt) == material; mt += 20, k++) {
        if (x002_flag(0x128)) s1st_debug_number(MAT_TYPE(mt), 20, 13);
        for (j = 0; j <= 8; j++) {
            if (x002_flag(0x128)) {
                s1st_debug_number(j, 25, 6);
                s1st_debug_number(skills[j], 25, 7);
                s1st_frame_wait(30);
                s1st_debug_print(S_BLANK8, 25, 6);
                s1st_debug_print(S_BLANK8, 25, 7);
            }
            if (MAT_TYPE(mt) == skills[j]) {
                row = k;
                found = 1;
                s1st_debug_print(S_EQ_LIST_OK, 15, 5);
                break;
            }
        }
        if (found) break;
    }
chosen:
    mt = MATERIALS + 20 * row;
    s1st_debug_number(row, 28, 15);
    s1st_debug_number(MAT_TYPE(mt), 28, 16);
    for (k = 0; k <= 7; k++) s1st_debug_number(MAT_WEAPON(mt, k), 28, k + 18);
    if (!found) goto none;
    for (;;) {
        n = 0;
        for (k = 0, y = 3; k <= 7; k++, y++) {
            w = MAT_WEAPON(mt, k);
            if (!w) break;
            r = x002_can_equip(who, w);
            s1st_debug_number(r, 20, k + 18);
            if (!r) {
                cands[n][0] = w;
                s1st_debug_number(w, 25, y);
                cands[n][1] = MAT_WEIGHT(mt, k);
                n++;
            }
            if (retry && (u32)(r + 6) <= 1) {
                cands[n][0] = w;
                s1st_debug_number(w, 25, y);
                cands[n][1] = MAT_WEIGHT(mt, k);
                n++;
            }
        }
        if (n) break;
        if (retry || WIDE_SEL(CLASSES, rec[0x78] > 72, CLS_REC(rec) != 72 && CLS_GT71(CLS_REC(rec)))) goto none;
        retry = 1;
    }
    *pprice = MAT_PRICE(mt);
    for (total = 0, k = 0; k < n; k++) total += cands[k][1];
    r = s1st_random(total);
    for (k = 0; k < n; k++) {
        if (!(r > cands[k][1])) break;
        r -= cands[k][1];
    }
    pick = cands[k][0];
    s1st_debug_number(pick, 15, 20);
    s1st_debug_print(S_MAKE, 12, 20);
    return pick;
none:
    s1st_debug_print(S_CAN_NOT_2, 15, 6);
    *pprice = 0;
    return 0;
}

/* *VALUE_E16C (nothing refers to it) */
ORIG(0x0607C1B4) s32 x027_value_e16c(void)
{
    return VALUE_E16C;
}

/* forging with the material in member id's slot: its line (+25 for items 101-102 after story flag 0x3DF, else +5),
 * then +13 and a member to forge for (none: +6, -1); the weapon x027_choose picks (none, or a weapon for member 31:
 * +12 and another member); the price asked (+7; no +8, -1; gold short +9, -1); paid (+10): the material taken, the
 * gold, +11, the order kept (x027_order_save). 1 */
ORIG(0x0607C1C0) s32 x027_forge(s32 id, s32 slot, s32 item)
{
    s32 m = 0, who, weapon, price, line;
    u8 *rec = x002_record(id);
#if OPT_BLACKSMITH
    s32 mat = BS_REFORGE ? x027_bs_crafted(item) : item;   /* Reforge: the material the crafted weapon stands for */
#endif
#if OPT_BLACKSMITH
    if (BS_REFORGE) BS_REFORGE = 2;
#endif

    x003_close_all();
    x027_face_close(1);
    x027_windows3_close();
    if (BANK_S3_RULES && x002_flag(0x3DF) && (u32)(item - 101) <= 1) {
        x003_msg_arg_set(item, 2);
        SAY2(25);
    } else
        SAY2(5);
    line = 13;
    for (;;) {
        SAY2(line);
        m = x027_member_pick(4, m, 0);
        if (m == -1) {
            x027_windows_close(1);
            x003_close_all();
            SAY2(6);
            return -1;
        }
        who = MEMBERS[m];
#if OPT_BLACKSMITH
        weapon = x027_choose(mat, who, &price);
#else
        weapon = x027_choose(item, who, &price);
#endif
        if ((!x002_equip_slot(weapon) && who == 31) || !weapon) {
            x003_close_all();
            x003_msg_arg_set(who, 1);
            x003_msg_arg_set(item, 2);
            line = 12;
            continue;
        }
        break;
    }
#if OPT_BLACKSMITH
    if (BS_REFORGE) price += PRICE(mat) / 4;   /* Reforge: the crafting price + 1/4 of the material's purchase price */
#endif
    x027_windows3_close();
    x027_windows_close(1);
    x027_gold_draw(0, 1);
    x003_close_all();
    x003_msg_arg_set(who, 1);
    x003_msg_arg_set(price, 5);
    if (x027_question(MSG2 + 7, 80)) {
        SAY2(8);
        return -1;
    }
    if (GOLD < price) {
        SAY2(9);
        x027_windows3_close();
        return -1;
    }
    SAY2(10);
    if (slot <= 1) {
        *(s16 *)(rec + 44 + 2 * slot) = 0;
        x002_recompute(id);
    } else
        x002_item_remove(id, slot - 2);
    x027_gold_add(-price);
    x027_gold_draw(0, 1);
    SAY2(11);
    x027_order_save(weapon);
    return 1;
}

/* 0 (the new order's kind 3, which x027_material never answers) */
ORIG(0x0607C3F8) s32 x027_zero(s32 id, s32 slot, s32 item)
{
    return 0;
}

/* whether the item is a material: its row in MATERIALS (into FOUND_K): 2; else 0 (printed in debug mode) */
ORIG(0x0607C3FC) s32 x027_material(s32 item)
{
    s16 *p = MATERIALS;
    s32 k = 0;

#if OPT_BLACKSMITH
    if (BS_REFORGE == BS_REFUSED) {   /* Reforge: the slot picker refused the word (broken, cursed or locked in the hands): 0, and picking again */
        BS_REFORGE = 1;
        return 0;
    }
    if (BS_REFORGE == 1) return x027_bs_crafted(item) ? 2 : 0;   /* Reforge: a crafted weapon stands for its material (2: picked, x027_choose looks the material up) */
#endif
    s1st_debug_number(item, 20, 10);
    s1st_debug_number(*p, 20, 11);
    if (*p == -1) return 0;
    for (;;) {
        if (*p == item) {
            FOUND_K = k;
            return 2;
        }
        p += 20;
        if (*p == -1) return 0;
        k++;
    }
}

#if OPT_BLACKSMITH
/* ---- the Blacksmith mod (OPT_BLACKSMITH): helpers cut from the tails of the dead functions' stub slots ---- */

/* the material a crafted item is made from: the key of MATERIALS' row that lists it as a result (each of the 113 craftable items is in exactly
 * one row); 0 for an item no row lists */
HELPER(0x0607891C)
ORIG(0x0607891C) s32 x027_bs_crafted(s32 item)
{
    s16 *p;
    s32 k;

    if (!item) return 0;
    for (p = MATERIALS; *p != -1; p += 20)
        for (k = 0; k < 8 && MAT_WEAPON(p, k); k++)
            if (MAT_WEAPON(p, k) == item) return MAT_KEY(p);
    return 0;
}

/* the shop's icon menu (as x023_menu, X023 0x06078D14: the record BS_MENU, X021's menu 17 + 16, the images the module holds at 0x0607800C) with
 * this mod's labels: the icon up Craft, left Reforge, right Temper (Repair's), down Request. The choice 0 Craft, 1 Reforge, 2 Temper, 3 Request,
 * -1 closed */
HELPER(0x06078A9C)
ORIG(0x06078A9C) s32 x027_bs_menu(void)
{
    u8 *m = BS_MENU;
    s32 i, r, row, v;

    s1st_decompress(BS_MENU_IMG, 0x060BE000);
    BS_W(m, 0xDC) = 0;
    for (i = 0; i <= 3; i++) BS_W(m, 0xF4 + 4 * i) = BS_LABEL(i);
    for (row = 0, v = 48; row <= 1; row++)
        for (i = 0; i <= 3; i++) BS_W(m, 0x74 + 16 * row + 4 * i) = v++;
    x021_menu_open(m);
    r = x021_icon_menu(m, 0, 0);
    s1st_frame_wait(1);
    for (row = 0; row <= 1; row++)
        for (i = 0; i <= 3; i++) s1st_text_free(BS_W(m, 32 + 16 * row + 4 * i));
    return r;
}

/* the Request list (BS_LIST, BS_PRICE, n entries) as a window of five rows at the member list's place: each name (0x51C + id), its price and G, the
 * cursor, arrows when more are above or below, the item's description above; up and down move (the list's ends stop), confirm gives the entry, cancel
 * -1 */
HELPER(0x06078D00)
ORIG(0x06078D00) s32 x027_bs_pick(s32 n)
{
    s32 top = 0, cur = 0, k, y, sel = -1, draw = 1;
    u32 w, nw;
    u16 pad;

    w = x003_export3(160, 0xB4, 0x12C, 80, 0);
    if (!w) return -1;
    nw = x003_export3(0xA0, 119, 0x12C, 16, 0);
    LIST_CURSOR = x003_export32(w, 0, 0x128, 15, 0);
    for (;;) {
        if (draw) {
            x003_export6(w);
            x003_style_reset();
            for (k = 0; k < 5 && top + k < n; k++) {
                y = k * 15 + 2;
                x003_text_at(BS_LIST[top + k] + BANK_ITEM_NAME_MSG, w, 8, y);
                x003_number(BS_PRICE[top + k], 6, w, 214, y);
                x003_text_at(LABELS + 4, w, 266, y);
            }
            if (n > top + 5) {
                if (!ARROW_DN) {
                    ARROW_DN = x003_export32(w, 1, 0x4000, 0, 0);
                    x003_export33(ARROW_DN, -153, 33, 6);
                }
            } else if (ARROW_DN) {
                x003_export34(ARROW_DN);
                ARROW_DN = 0;
            }
            if (top > 0) {
                if (!ARROW_UP) {
                    ARROW_UP = x003_export32(w, 1, 0xC000, 0, 0);
                    x003_export33(ARROW_UP, -153, -33, 6);
                }
            } else if (ARROW_UP) {
                x003_export34(ARROW_UP);
                ARROW_UP = 0;
            }
            if (nw) {
                x003_export6(nw);
                x003_text_at(BS_LIST[top + cur] + BANK_ITEM_DESC_MSG, nw, 0, 0);
            }
            if (LIST_CURSOR) x003_export33(LIST_CURSOR, 0, cur * 15 + 4, 6);
            draw = 0;
        }
        s1st_frame_wait(1);
        s1st_11560();
        pad = PAD_EDGE;
        if ((u16)(pad & *(u16 *)(GS + 0x106))) {
            s1st_sound(0x201);
            break;
        }
        if ((u16)(pad & *(u16 *)(GS + 0x104))) {
            s1st_sound(0x201);
            sel = top + cur;
            break;
        }
        pad = PAD_REPEAT;
        if ((pad & 0x1000) && top + cur > 0) {
            s1st_sound(0x200);
            if (cur) cur--;
            else top--;
            draw = 1;
        }
        if ((pad & 0x2000) && top + cur < n - 1) {
            s1st_sound(0x200);
            if (cur < 4) cur++;
            else top++;
            draw = 1;
        }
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
    x003_window_close_se(w);
    if (nw) x003_window_close_se(nw);
    return sel;
}

/* Request: a member (+13), the list of every craftable item (MATERIALS' weapons) the member can equip now (x002_can_equip 0), each at its
 * purchase price + 1/2 of its material's (no material used; the owner's BS3, "Orichalcum only in Scn3 chapter 5 onwards": the Orichalcum rows only
 * once battle 317 is won, flag BS_CH5_FLAG 0x3E1); the one chosen asked for as a forge's price (+7), paid at once (+9 short of gold),
 * kept as the order (x027_order_save) and handed over by x027_deliver; 1 when ordered, -1 when refused for want of gold, -2 back to the menu */
HELPER(0x0607900C)
ORIG(0x0607900C) s32 x027_bs_request(void)
{
    s32 m = 0, who, n, k, w, sel, price;
    s16 *p;

    for (;;) {
        SAY2(13);
        m = x027_member_pick(4, m, 0);
        if (m == -1) {
            x027_windows_close(1);
            x003_close_all();
            return -2;
        }
        who = MEMBERS[m];
        n = 0;
        for (p = MATERIALS; *p != -1; p += 20)
            for (k = 0; k < 8 && (w = MAT_WEAPON(p, k)); k++)
                if (!x002_can_equip(who, w) && (MAT_KEY(p) != BS_ORICHALCUM || x002_flag(BS_CH5_FLAG))) {
                    BS_LIST[n] = w;
                    BS_PRICE[n++] = PRICE(w) + PRICE(MAT_KEY(p)) / 2;
                }
        BS_N = n;
        x027_windows3_close();
        x027_windows_close(1);
        x003_close_all();
        if (!n) {
            SAY2(2);
            return -2;
        }
        sel = x027_bs_pick(n);
        if (sel < 0) continue;
        w = BS_LIST[sel];
        price = BS_PRICE[sel];
        x027_gold_draw(0, 1);
        x003_close_all();
        x003_msg_arg_set(who, 1);
        x003_msg_arg_set(price, 5);
        if (x027_question(MSG2 + 7, 80)) {
            x027_windows3_close();
            continue;
        }
        if (GOLD < price) {
            SAY2(9);
            x027_windows3_close();
            return -1;
        }
        x027_gold_add(-price);
        x027_gold_draw(0, 1);
        x027_order_save(w);
        ORDER = w;
        x002_flag_set(0x310);
        x027_deliver();
        return 1;
    }
}

/* the talk with the Blacksmith mod: the greeting (+0), then the menu until something is ordered or it is closed (+2); a submenu cancelled returns
 * to the menu; the order's answer as x027_new_order's (nonzero sets the story flags 0x310 and 0x210; Temper answers 0: no order) */
HELPER(0x060791F8)
ORIG(0x060791F8) s32 x027_bs_talk(void)
{
    s32 k, r;

    SAY2(0);
    BS_IN = 1;
    for (;;) {
        k = x027_bs_menu();
        if (k < 0) {
            x003_close_all();
            SAY2(2);
            return 0;
        }
        BS_REFORGE = k == 1 ? 1 : k == 2 ? BS_TEMPER : 0;
        r = k == 3 ? x027_bs_request() : k == 2 ? x027_bs_temper() : x027_new_order();
        BS_REFORGE = 0;
        if (r != -2) return r;
        x003_close_all();
    }
}
/* Temper (the owner's round 88 BS5 shortcut): can the item word w be tempered: a weapon (type 10-99) that one of S3's shop lists sells
 * (SHOP_LISTS: X023's 40 lists as X027 keeps them), attack rank 1-3 (item row +8), not broken (bit 14) and not tempered yet (blacksmith.h) */
HELPER(0x06078BA8)
ORIG(0x06078BA8) s32 x027_bs_temperable(s32 w)
{
    s32 id = w & ITEM_ID_MASK, k;
    u32 *p;
    u8 *row = x002_item(id);

    if (w & (BS_TEMPER_MARK | 0x4000)) return 0;
    if ((u32)(row[2] - 10) > 89 || (u32)(row[8] - 1) > 2) return 0;
    for (k = 0; k < 40; k++)
        for (p = SHOP_LISTS[k]; *p; p++)
            if (*p == (u32)id) return 1;
    return 0;
}

/* Temper's payment for the item word w at pw (member id's hands or bag): the price, 3/4 of the purchase price (item row +0), asked with the cut
 * line +30 (No: 1, the member list again); short of gold +9; paid: the Temper mark set in the word, the member's stats recomputed (X002: the
 * weapon one attack rank up), the cut line +32 and the goodbye +24. 0 when the talk ends */
HELPER(0x06079550)
ORIG(0x06079550) s32 x027_bs_temper_pay(s32 id, s16 *pw, s32 w)
{
    s32 price = PRICE(w & ITEM_ID_MASK) * 3 / 4;

    x027_gold_draw(0, 1);
    x003_close_all();
    x003_msg_arg_set(w & ITEM_ID_MASK, 2);
    x003_msg_arg_set(price, 5);
    if (x027_question(MSG2 + BS_TL(30), 80)) {
        x027_windows3_close();
        return 1;
    }
    if (GOLD < price) {
        SAY2(9);
        x027_windows3_close();
        return 0;
    }
    x027_gold_add(-price);
    x027_gold_draw(0, 1);
    *pw = w | BS_TEMPER_MARK;
    x002_recompute(id);
    SAY2(BS_TL(32));
    x027_windows3_close();
    SAY2(24);
    return 0;
}

/* Temper (the owner's round 88 BS5 shortcut): a member (x027_member_pick), one of its items (the slot picker, mode 4 greys what can't be
 * tempered); not temperable: the cut line +28 and another pick; else x027_bs_temper_pay. 0 (no order: Temper sets no story flag), -2 back to
 * the menu */
HELPER(0x060792A8)
ORIG(0x060792A8) s32 x027_bs_temper(void)
{
    s32 m = 0, id, slot;
    s16 *pw;

    for (;;) {
        x027_face_close(0);
        x027_windows3_close();
        m = x027_member_pick(4, m, 0);
        if (m == -1) {
            x027_windows_close(1);
            x003_close_all();
            return -2;
        }
        id = MEMBERS[m];
        if (!x027_has_items(id)) continue;
        x027_windows_close(0);
        slot = x027_slot_pick(m, 4);
        if (slot == -1) continue;
        x003_close_all();
        x027_windows3_close();
        x027_face_close(1);
        pw = (s16 *)(x002_record(id) + 44 + 2 * slot);
        if (!x027_bs_temperable(*pw)) {
            SAY2(BS_TL(28));
            continue;
        }
        if (!x027_bs_temper_pay(id, pw, *pw)) return 0;
    }
}

/* Gamble (the owner's BS8, 27 Nov 2026: "Hey, I found this rough piece of ore ..." for 9,500; from behind the counter every visit, from the front at
 * the Haggle's rate, once a visit: flag BS_VISIT_FLAG, which a scene change clears; declining means re-entering the room). The chapter block's two
 * materials by scenario and chapter (the owner: S1 and S2 large and small mithril, S3 large and small mithril up to chapter 5, orichalcum and dark
 * matter from chapter 6, i.e. once battle 322 is won; "I'll define what's given" per block: edit the two constants below). The owner's round 99 BS21 B:
 * "every craftable item equally as likely": one of all the weapons the two materials' rows list, each with the same chance (no material step first).
 * Paid, kept as the order and handed over at once (x027_deliver, as the Request). back: 1 the offer is certain; 0 the Haggle's roll first.
 * scen: 0 S3, 1 S1, 2 S2. 1 when the offer was made */
HELPER(0x0607B14C)
ORIG(0x0607B14C) s32 x027_bs_gamble(s32 back, s32 scen)
{
    s16 *p;
    s32 a = 101, b = 102, n = 0, k, r, w = 0;

    if (x002_flag(BS_VISIT_FLAG)) return 0;
    if (!back && s1st_random(16) >= (OPT_HAGGLE_SIXTEENTHS ? OPT_HAGGLE_SIXTEENTHS : 2)) return 0;
    x002_flag_set(BS_VISIT_FLAG);
    if (!scen && x002_flag(BS_CH6_FLAG)) {
        a = 286;
        b = 103;
    }
    x027_gold_draw(0, 1);
    x003_close_all();
    x003_say(BS_GAMBLE_MSG, 87, 20, 0x81);
    x003_msg_arg_set(BS_GAMBLE_PRICE, 5);
    if (x027_question(BS_GAMBLE_MSG + 1, 80)) {
        x027_windows3_close();
        SAY2(2);
        return 1;
    }
    if (GOLD < BS_GAMBLE_PRICE) {
        SAY2(9);
        x027_windows3_close();
        return 1;
    }
    for (p = MATERIALS; *p != -1; p += 20)
        if (MAT_KEY(p) == a || MAT_KEY(p) == b)
            for (k = 0; k < 8 && MAT_WEAPON(p, k); k++) n++;
    r = s1st_random(n);
    for (p = MATERIALS; *p != -1; p += 20)
        if (MAT_KEY(p) == a || MAT_KEY(p) == b)
            for (k = 0; k < 8 && MAT_WEAPON(p, k); k++)
                if (!r--) w = MAT_WEAPON(p, k);
    x027_gold_add(-BS_GAMBLE_PRICE);
    x027_gold_draw(0, 1);
    x027_order_save(w);
    ORDER = w;
    x002_flag_set(0x310);
    x027_deliver();
    return 1;
}
#endif

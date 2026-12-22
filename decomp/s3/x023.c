/* X023 (S3 V1.001, base 0x06078000, file 0x1D8, 25,268 bytes): the town shops. Loaded at 0x06078000 (X025, X026,
 * X027, X033 and X044 share the address) by the shop rooms, which call export 1 (weapons, 0x06078E40) or 2 (items,
 * 0x06078E8C) with (keeper actor, shop id, first line, labels); export 0 (0x06078D14) is the shop's icon menu. Buying,
 * selling, repairs, the deals (items sold back, X002 exports 50-52), the rare item offered on leaving (the haggle
 * lists). Much of it is X026's code copied (the member list and its panels, the item windows, the slot picker, the
 * promotion panel), and the icon menu helpers are X008's. Slots 0-2 are exports (0x06078000 + 12 k); a compressed
 * image (the menu's icons) follows, the code is 0x060787E4-0x0607CE7C, data after it. 63 functions, all in C. */
#include "sf3.h"
#include "banks.h"         /* OPT_SCENARIO_BANKS: the scenarios' own items' text (BANK_ITEM_NAME_MSG) */
#include "blacksmith.h"    /* OPT_BLACKSMITH: a tempered weapon sells for 1.5 x (BS_SALE) */
#include "wide_ids.h"      /* OPT_WIDE_SHOPS: the shop id's sidecar (docs/WIDE_IDS.md) */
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

/* X002 (0x0602A000) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag           CALLF(0x0602A090, s32, (u32))          /* export 12: a story flag */
#define x002_flag_set       CALLF(0x0602A09C, s32, (u32))          /* export 13 */
#define x002_members        CALLF(0x0602A0F0, s32, (s32, s16 *))   /* export 20: the force listed (mode, out): count */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))         /* export 36: a unit's current stats recomputed */
#define x002_item           CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row (id & 0x1FF):
                                                                      +0 the price, +2 the kind (1 consumable), +3 the
                                                                      flags (1 cursed, 8 can't be taken off, 0x10 and
                                                                      0x20 rare) */
#define x002_can_equip      CALLF(0x0602A1F8, s32, (s32, s32))     /* export 42: 0 when the unit may equip the item */
#define x002_give_item      CALLF(0x0602A204, s32, (s32, s32))     /* export 43: an item into the first free slot (its
                                                                      slot, -1 full) */
#define x002_equip          CALLF(0x0602A21C, s32, (s32, s32))     /* export 45: the item in a slot put on */
#define x002_item_remove    CALLF(0x0602A228, s32, (s32, s32))     /* export 46: a unit's item slot emptied */
#define x002_deal_add       CALLF(0x0602A258, s32, (s32))          /* export 50: an item sold (its deals count up) */
#define x002_deal_count     CALLF(0x0602A264, s32, (s32, s32))     /* export 51: the deals' count of a kind */
#define x002_deal_remove    CALLF(0x0602A270, s32, (s32))          /* export 52: one bought back */
#define x002_equip_slot     CALLF(0x0602A318, s32, (s32))          /* export 66: 0 weapon, 1 accessory, -1 not worn */
#define x002_depot_count    CALLF(0x0602A378, s32, (s32, s32))     /* export 74: the depot's count of a kind */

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
#define DOTS_IMG            MEM32(0x06068024)       /* data word 3: 8 x 8 marks (the broken mark at +64) */
#define x021_icon_menu      CALLF(0x060680C0, s32, (u8 *, s32, void *))   /* export 16: the icon menu run */
#define x021_menu_open      CALLF(0x060680CC, s32, (u8 *))         /* export 17: its record made */
#define ITEM_ICONS21        ((u32 *)MEM32(0x0606803C))   /* data word 5: the items' icons in 0x002D0000 */

/* X022 (the field library, 0x06070000) */
#define x022_portrait_open  CALLF(0x060700F0, void, (s32, s32, s32, s32))   /* export 20: an actor's portrait (actor,
                                                                      x, y, flags) */
#define x022_portrait_close CALLF(0x060700FC, void, (s32))         /* export 21 */

/* X033 at 0x06078000 (not in X023's company: the promotion panel nothing calls) */
#define x033_gains          CALLF(0x0607803C, u8 *, (s32, s32))    /* export 5: a member's promotion gains (id, class) */

/* this module's export 0 through its slot (the shop calls its menu there) */
#define x023_slot0          CALLF(0x06078000, s32, (void))

#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +12 the gold, +0x104.. the button
                                                                      masks */
#define GOLD                (*(s32 *)(GS + 12))
#define PAD_PRESS           MEM16(0x060214AE)       /* the pad: pressed this frame */
#define PAD_EDGE            MEM16(0x060214B0)       /* the pad: newly pressed (the GS button masks) */
#define PAD_REPEAT          MEM16(0x060214B4)       /* the pad: pressed, repeating when held */

/* the module's data */
#define MENU_IMG            0x06078024              /* the icon menu's images (compressed) */
#define S_ADD_AME           0x06078F14              /* "Add AME" */
#define S_ADD_HIKARI        0x06078F20              /* "Add HIKARI" */
#define S_LIST_DEBUG        0x0607AE78              /* the list's debug label */
KEEP(0x0607AF70)
#define SHOP_LISTS          (*(u32 ***)0x0607AF70)  /* a literal of x023_list: the 41 shop lists (0x0607D718; u32
                                                       items, 0 ended). Scenes and builds point it at a copy (SDK
                                                       X023_SHOP_LISTS, SF3X build 39), so it stays in place (KEEP) */
#define S_MAXHP             0x0607CA6C              /* "MAXHP" */
#define S_MAXMP             0x0607CA74              /* "MAXMP" */
#define DIGITS_IMG          0x0607CE7C              /* the price digits, 8 x 8 (compressed) */
#define TAG_IMG             0x0607CEC0              /* the price tag, 32 x 8 (compressed) */
#define DEAL_LISTS          ((u32 **)0x0607D7BC)    /* the deals each town adds: {u32 flag, items..., 0} */
#define HAGGLE_LISTS        ((u32 **)0x0607D7F8)    /* the rare items offered on leaving: {u32 item, u32 flag} pairs,
                                                       0 ended */
#define PROMO2              ((s8 *)0x0607D834)      /* the second promotions: {character, class, next class, 0} rows,
                                                       0xFF ended (X024's table copied; CLASSES_AUDIT) */
#define WIN_A               MEM32(0x0607D928)       /* the item's window */
#define WIN_B               MEM32(0x0607D92C)       /* the count window */
#define WIN_C               MEM32(0x0607D930)       /* the gold window */
#define WIN_LIST            MEM32(0x0607D934)       /* the member list */
#define WIN_FACE            MEM32(0x0607D938)       /* the member's face */
#define WIN_P               MEM32(0x0607D93C)       /* the panel beside the list */
#define WIN_D940            MEM32(0x0607D940)       /* the slot picker's windows */
#define WIN_D944            MEM32(0x0607D944)
#define WIN_NAME            MEM32(0x0607D948)       /* the picked item's name (and the slot picker's) */
#define LIST_CURSOR         MEM32(0x0607D94C)
#define ARROW_UP            MEM32(0x0607D954)
#define ARROW_DN            MEM32(0x0607D958)
#define LIST_CUR            MEMS32(0x0607D95C)      /* the cursor's row (0-4) */
#define LIST_TOP            MEMS32(0x0607D960)      /* the list's first member */
#define FOUND_K             MEMS32(0x0607D964)      /* x023_find_d968 / x023_find_e2a0: the row found */
#define TABLE_D968          ((s16 *)0x0607D968)     /* 40-byte rows keyed by an item (s16 +0), -1 ended */
#define TABLE_E2A0          ((s16 *)0x0607E2A0)     /* 12-byte rows {s16 key, s16 item, ..., s32 value +8}, -1 ended
                                                       (the module's last bytes: empty, 0xFFFF) */
#define E2A0_KEY            MEMS32(0x0607E2AC)
#define E2A0_VALUE          MEMS32(0x0607E2B0)

/* variables (after the module) */
#define MARK_BUF            0x0607E2B4              /* the broken mark unpacked */
#define LIST_REC            ((u32 *)0x0607E340)     /* the 4 icon records (7 words each) of the X008 helpers */
#define LIST_ITEMS          ((u32 *)0x0607E3B0)     /* their items / spells (low 9 bits) */
#define MENU                ((u8 *)0x0607E3C0)      /* the icon menu's record (X021 export 17) */
#define KEEPER              MEMS32(0x0607E4D4)      /* the shopkeeper's actor */
#define SHOP                MEMS32(0x0607E4D8)      /* the shop id: list id % 100, + 20 for item shops (above 99) */
#define PRICE7(k)           ((u32 *)(0x0607E510 + 28 * (k)))   /* the price tags' icon records */
#define LISTS_E620          ((u32 *)0x0607E620)     /* x023_list's mode 2 (nothing passes it) */
#define DEALS               ((u32 *)0x0607EAD0)     /* the deals listed (x023_deals_list), 0 ended */
#define ICON7(k)            ((u32 *)(0x0607EFB0 + 28 * (k)))   /* the icon records (28 bytes): +0 the command, +4 the
                                                       handle, +8 the layout, +12 x, +16 y, +20 w, +24 h */
#define TAG_BUF             0x0607F080              /* a price tag drawn (32 x 8) */
#define MODE                MEMS32(0x0607F1CC)      /* 0 the weapon shop, 1 the item shop */
#define LABELS              MEMS32(0x0607F1D0)      /* the shop's first label */
#define ITEMS7              ((s32 *)0x0607F1E0)     /* the item list's words (a member's six and 0) */
#define MEMBERS             ((s16 *)0x0607F200)     /* the members listed */
#define MEMBER_N            MEMS16(0x0607F27A)
#define MSG                 MEMS32(0x0607F27C)      /* the shop's first line */
#define LIST_P              (*(u32 **)0x0607F280)   /* the item picker's list */
#define FACE_BUF            0x0607F290              /* the face's record for X017 export 7 (+4 its handle) */

#define BUF_FRAME           0x060BE180              /* the icon frame (X008 helpers), the digits (x023_icons_row) */
#define BUF_ICON            0x060BE480              /* an item's icon decompressed */

#define SAY(k)              x003_say(MSG + (k), 87, 20, 0x81)
#define WIN_CLEAR(w)        x003_export8((w), 0, 0, *(s16 *)((w) + 8), *(s16 *)((w) + 10))
#define WIN_CLEAR8(w)       x003_export8((w), 0, 0, *(s16 *)((w) + 8), *(s16 *)((w) + 10) + 8)
#define M_W(m, off)         (*(s32 *)((u8 *)(m) + (off)))
#define PRICE(item)         (*(u16 *)x002_item(item))
#if OPT_BLACKSMITH
#define BS_SALE(w, p)       (BS_TEMPERED(w) ? (p) * 3 / 2 : (p))   /* a tempered weapon (blacksmith.h) sells for 1.5 x the standard sale price (round 92 BS11) */
#else
#define BS_SALE(w, p)       (p)
#endif
#define SELL_PAID(p)        ((s32)((u32)(p) * OPT(SELL_RETURN) / 100))   /* OPT_SELL_RETURN: what a sale of price p pays
                                                                           (rounded down; options.h) */

ORIG(0x060787E4) s32 x023_icon_make(u32 list, u32 *rec, u32 src, s32 bank, s32 z);
ORIG(0x060788CC) s32 x023_icon_redo(u32 *rec, u32 src, s32 z);
ORIG(0x06078BBC) s32 x023_icons4_input(s32 k);
ORIG(0x06078CAC) void x023_icon_mark(u8 *dst, u32 v);
ORIG(0x06078DE8) void x023_gold_add(s32 n);
ORIG(0x06078ED8) s32 x023_held_by_any(s32 item);
ORIG(0x06078F2C) void x023_uniques(void);
ORIG(0x06078FCC) s32 x023_held_slot(s32 id, s32 item);
ORIG(0x0607902C) void x023_deals_unlock(void);
ORIG(0x060790D0) s32 x023_haggle_item(void);
ORIG(0x0607919C) s32 x023_shop(s32 shop, s32 msg);
ORIG(0x0607928C) s32 x023_buy(void);
ORIG(0x060795A4) s32 x023_sell(void);
ORIG(0x0607985C) void x023_forge(void);
ORIG(0x0607990C) s32 x023_repair(void);
ORIG(0x06079B64) s32 x023_deals(void);
ORIG(0x06079ED4) void x023_sell_old(s32 id, s32 m, s32 slot, s32 item);
ORIG(0x0607A004) s32 x023_offer(void);
ORIG(0x0607A334) s32 x023_equip_now(s32 id, s32 m, s32 item, s32 slot);
ORIG(0x0607A4D0) s32 x023_full_bag(s32 id, s32 m, s32 item);
ORIG(0x0607A630) s32 x023_pick(s32 mode, s32 msg, s32 *prow, s32 *pcol);
ORIG(0x0607ABD8) s32 x023_icons_row(u32 win, u32 *list, s32 x, s32 y, s32 redo);
ORIG(0x0607AD10) void x023_price_digits(s32 v);
ORIG(0x0607ADDC) u32 *x023_deals_list(void);
ORIG(0x0607AE80) __attribute__((optimize("no-isolate-erroneous-paths-dereference", "no-delete-null-pointer-checks")))
u32 *x023_list(s32 mode, s32 *plast);
ORIG(0x0607AF80) s32 x023_has_items(s32 id);
ORIG(0x0607AFC8) s32 x023_ailing(s32 id);
ORIG(0x0607AFF8) void x023_name_colour(s32 id);
ORIG(0x0607B048) s32 x023_member_pick(s32 mode, s32 m, s32 item);
ORIG(0x0607B344) NO_TABLES s32 x023_panel(u32 win, s32 mode, s32 m, s32 item, s32 flag);
ORIG(0x0607B398) s32 x023_panel_equip(u32 win, s32 m, s32 item, s32 flag, s32 mode);
ORIG(0x0607B698) s32 x023_panel_items(u32 win, s32 m, s32 item, s32 flag, s32 mode);
ORIG(0x0607B7C0) s32 x023_panel_class(u32 win, s32 m, s32 item, s32 flag, s32 mode);
ORIG(0x0607B884) s32 x023_list_draw(u32 win, s32 top);
ORIG(0x0607B9D0) void x023_windows_init(s32 quiet);
ORIG(0x0607BAA8) void x023_windows_close(s32 all);
ORIG(0x0607BBCC) void x023_windows3_close(void);
ORIG(0x0607BC1C) void x023_info_y(s32 k);
ORIG(0x0607BC5C) void x023_item_window(s32 item);
ORIG(0x0607BC80) NO_TABLES void x023_item_info(s32 item, s32 n, s32 mode, s32 slot);
ORIG(0x0607BFA0) void x023_gold_draw(s32 n, s32 mode);
ORIG(0x0607C040) void x023_icons7_free(void);
ORIG(0x0607C0C0) void x023_face_close(s32 all);
ORIG(0x0607C168) s32 x023_slot_pick(s32 m, s32 mode);
ORIG(0x0607C5E0) void x023_icons_free_n(s32 n);
ORIG(0x0607C63C) s32 x023_question(s32 msg, s32 y);
ORIG(0x0607C670) s32 x023_usable(s32 item, s32 slot, s32 mode);
ORIG(0x0607C724) s32 x023_item_list(u32 win, s32 *list, s32 x, s32 first, s32 n, s32 mode);
ORIG(0x0607CA04) s32 x023_sign(s32 v);
ORIG(0x0607CDD8) s32 x023_find_d968(s32 item);
ORIG(0x0607CE30) s32 x023_find_e2a0(s32 item);


/* an icon record made (as X008 0x06059F24: image mode 2, colour 0xA0, bank 0x2000 | bank): its command at (x, y), z
 * (0: 0x10000), linked into the window's list; -1 without a free command, else 0 */
ORIG(0x060787E4) s32 x023_icon_make(u32 list, u32 *rec, u32 src, s32 bank, s32 z)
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

/* an icon record given a new text handle for the image at src (as X008 0x0605A00C), its command's z; 0 */
ORIG(0x060788CC) s32 x023_icon_redo(u32 *rec, u32 src, s32 z)
{
    s1st_text_free(rec[1]);
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    MEM16(rec[0] + 24) = (s32)rec[2] >> 3;
    MEM32(rec[0] + 12) = z;
    return 0;
}

/* X008's four icons around (x, y) (0x0605A06C), copied with its helpers (nothing refers to this one): the items
 * (modes 1, 3) or spells (2, 4) of list in X021's frame, an item given the broken mark; modes 1 and 2 make the icons,
 * 3 and 4 remake them; 0 */
ORIG(0x0607892C) NO_TABLES s32 x023_icons4_draw(u32 win, s32 *list, s32 x, s32 y, s32 mode)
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
            x023_icon_mark((u8 *)MEM32(0x06068054), (s16)list[k]);
        if (mode == 1 || mode == 2)
            x023_icon_make(win, rec, MEM32(0x06068054), 0, 0x10000);
        else if (mode == 3 || mode == 4)
            x023_icon_redo(rec, MEM32(0x06068054), 0x10000);
    }
    return 0;
}

/* the icon picked from icon k on (X008 0x0605A1F0; unused here): the one under the cursor pulses (z up to 0x15000 and
 * back), after a move it is set back (meant for the others). Confirmed: its number; cancelled, or no item at k: -1 */
ORIG(0x06078AB0) s32 x023_icons4_cursor(s32 k)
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
        r = x023_icons4_input(k);
        if (r > -1) {
            k = r;
            continue;
        }
        if (r == -1)
            return -1;
        return r == -2 ? k : 0;
    }
}

/* a frame, then the four icons' texts freed (X008 0x0605A2C0; unused here); 0 */
ORIG(0x06078B80) s32 x023_icons4_free(void)
{
    s32 i;
    u32 *p = LIST_REC;
    s1st_frame_wait(1);
    for (i = 0; i <= 3; i++, p += 7)
        s1st_text_free(p[1]);
    return 0;
}

/* the four icons' buttons (X008 0x0605A2FC; each with sound 0x201): cancel -1, confirm -2; up, left, right and down
 * go to icons 0-3 where they hold something; else k */
ORIG(0x06078BBC) s32 x023_icons4_input(s32 k)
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

/* an item's icon at dst (24 bytes a row) given the broken mark when its word v has bit 14 (X008 0x0605A3EC): X021's
 * marks (*0x06068024) unpacked to MARK_BUF and the second 8 x 8 copied in at 0x190 */
ORIG(0x06078CAC) void x023_icon_mark(u8 *dst, u32 v)
{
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

/* export 0: the shop's icon menu (as X026's HQ menu, 0x0607A5A8: the record MENU, messages 0x4A-0x4D, the images
 * MENU_IMG) through X021's icon menu: 0 buy, 1 sell, 2 repair, 3 the deals; -1 closed */
ORIG(0x06078D14) s32 x023_menu(void)
{
    u8 *m = MENU;
    s32 i, r, row, v;

    s1st_decompress(MENU_IMG, 0x060BE000);
    M_W(m, 0xDC) = 0;
    for (i = 0; i <= 3; i++) M_W(m, 0xF4 + 4 * i) = 0x4A + i;
    for (row = 0, v = 48; row <= 1; row++)
        for (i = 0; i <= 3; i++) M_W(m, 0x74 + 16 * row + 4 * i) = v++;
    x021_menu_open(m);
    r = x021_icon_menu(m, 0, 0);
    s1st_frame_wait(1);
    for (row = 0; row <= 1; row++)
        for (i = 0; i <= 3; i++) s1st_text_free(M_W(m, 32 + 16 * row + 4 * i));
    return r;
}

/* the gold changed by n (kept within 0-999,999), the coin sound */
ORIG(0x06078DE8) void x023_gold_add(s32 n)
{
    u8 *gs = GS;
    s32 g = *(s32 *)(gs + 12) + n;

    if (g < 0) g = 0;
    if (g > 999999) g = 999999;
    *(s32 *)(gs + 12) = g;
    s1st_sound(0x276);
}

/* the gold changed and its window redrawn */
ORIG(0x06078E20) void x023_gold_change(s32 n)
{
    x023_gold_add(n);
    x023_gold_draw(0, 0);
}

/* OPT_WIDE_SHOPS (PLATFORM_PC only; docs/WIDE_IDS.md section 5): the shop id is a u16 (0xFFFF is the end mark, so ids 0-0xFFFE). The
 * id is a 32-bit word here already (SHOP, the parameters), so only what the id selects needs room: the item list row, the town
 * (deals, rare items) and the list itself. Sidecar PC_IDX_SHOPS: plane 0 (u16 per id) the row + 1, plane 1 (u16 per id) the town + 1,
 * sub-blocks 2-3 (u32 per row) the list's address. 0 in a plane (or an id of 0xFFFF and up) is the original's rule, so an
 * empty sidecar changes nothing: the town is id % 100, the row id % 100 (+20 from 100), the list SHOP_LISTS[row]. */
#ifdef PLATFORM_PC
static inline s32 x023_wide_town(s32 shop)
{
    u32 t = (u32)shop < WIDE_END_PC ? PC_IDX_U16(SHOPS, 1, shop) : 0;
    return t ? (s32)t - 1 : shop % 100;
}
static inline s32 x023_wide_row(s32 shop)
{
    u32 r = (u32)shop < WIDE_END_PC ? PC_IDX_U16(SHOPS, 0, shop) : 0;
    return r ? (s32)r - 1 : shop % 100 + (shop > 99 ? 20 : 0);
}
static inline u32 *x023_wide_list(s32 row)
{
    static u32 none[1];                             /* an empty list (the 0 item word ends it) */
    u32 p = (u32)row < WIDE_END_PC ? ((volatile u32 *)PC_IDX_SUB(SHOPS, 2))[row] : 0;
    /* a row of the original's 41 lists without an entry reads the original's list; a row past them with none is a data error: an empty list, not
     * SHOP_LISTS[row] past the table (wfix, 2 Dec 2026, review finding 14) */
    return p ? (u32 *)p : (u32)row < WIDE_CAP_ORIG_SHOPS ? SHOP_LISTS[row] : none;
}
#endif

/* export 1: a weapon shop (keeper the shopkeeper's actor, shop its id, msg its first line, labels its first label) */
ORIG(0x06078E40) void x023_weapon_shop(s32 keeper, s32 shop, s32 msg, s32 labels)
{
    MSG = msg;
    LABELS = labels;
    KEEPER = keeper;
    MODE = 0;
    SHOP = shop;
    x023_shop(shop, msg);
    s1st_frame_wait(1);
}

/* export 2: an item shop (as export 1) */
ORIG(0x06078E8C) void x023_item_shop(s32 keeper, s32 shop, s32 msg, s32 labels)
{
    MSG = msg;
    LABELS = labels;
    KEEPER = keeper;
    MODE = 1;
    SHOP = shop;
    x023_shop(shop, msg);
    s1st_frame_wait(1);
}

/* 1 when one of the 60 characters carries the item */
ORIG(0x06078ED8) s32 x023_held_by_any(s32 item)
{
    s32 i;

    for (i = 0; i < 60; i++)
        if (x023_held_slot(i, item) != -1) break;
    return i != 60;
}

/* after story flag 0x3EB, items 87 and 89 back into the deals when nobody has them (deals, depot, carried) */
ORIG(0x06078F2C) void x023_uniques(void)
{
    if (!BANK_S3_RULES || !x002_flag(0x3EB)) return;
    if (!(x002_deal_count(87, 0) + x002_depot_count(87, 0) + x023_held_by_any(87))) {
        x002_deal_add(87);
        s1st_debug_print(S_ADD_AME, 15, 10);
    }
    if (!(x002_deal_count(89, 0) + x002_depot_count(89, 0) + x023_held_by_any(89))) {
        x002_deal_add(89);
        s1st_debug_print(S_ADD_HIKARI, 15, 11);
    }
}

/* where a character carries the item: 0-3 the items (record +0x30..), 4-5 the worn ones (+0x2C, +0x2E); -1 */
ORIG(0x06078FCC) s32 x023_held_slot(s32 id, s32 item)
{
    u8 *rec = x002_record(id);
    s32 k;

    for (k = 0; k <= 3; k++)
        if (*(s16 *)(rec + 48 + 2 * k) == item) return k;
    for (k = 0; k <= 1; k++)
        if (*(s16 *)(rec + 44 + 2 * k) == item) return k + 4;
    return -1;
}

/* the deals of every town up to this shop's (list id % 100) added once (each list's flag), then x023_uniques */
ORIG(0x0607902C) void x023_deals_unlock(void)
{
    s32 town = WIDE_SEL(SHOPS, SHOP % 100, x023_wide_town(SHOP)), k;
    u32 *p, flag, item;

    for (k = 0; k <= town; k++) {
        p = DEAL_LISTS[k];
        flag = *p++;
        /* (15 Dec 2026) S1's and S2's banks: a list with flag 0 (the bank step's shared empty list) is skipped, its flag not set.
         * S3's own lists 0-1 are {0, no items}, so S3's engine sets flag 0 (bit 0 of Synbios's force nibble) at the first shop
         * opened; S1's and S2's engines never did. S3's bank as before */
        if (!flag && OPT_SCENARIO_BANKS && (BANK_ACTIVE == BANK_S1 || BANK_ACTIVE == BANK_S2)) continue;
        if (x002_flag(flag)) continue;
        x002_flag_set(flag);
        while ((item = *p++)) x002_deal_add(item);
    }
    x023_uniques();
}

/* the town's next rare item (town 14 uses list 7, 15 list 10): the first whose flag isn't set and which this shop
 * sells (the weapon shop weapons, the item shop the rest); its flag set. 0 when none */
ORIG(0x060790D0) s32 x023_haggle_item(void)
{
    s32 town = WIDE_SEL(SHOPS, SHOP % 100, x023_wide_town(SHOP));
    u32 *p, item, flag;

    if (town == 14) town = 7;
    if (town == 15) town = 10;
    p = HAGGLE_LISTS[town];
    for (;;) {
        item = *p++;
        flag = *p++;
        if (!item || !flag) return 0;
        if (x002_flag(flag)) continue;
        if (MODE ? x002_equip_slot(item) != 0 : x002_equip_slot(item) == 0) break;
    }
    x002_flag_set(flag);
    s1st_debug_value(flag, 15, 15);
    return item;
}

/* a shop: the windows, the greeting, the deals unlocked; the menu until it is closed (each choice then the line +8;
 * shop 101 doesn't buy: +45); leaving, the rare item's offer (x023_offer) or the line +9 */
ORIG(0x0607919C) s32 x023_shop(s32 shop, s32 msg)
{
    s32 r;

    x023_windows_init(0);
    SAY(0);
    x023_deals_unlock();
    for (;;) {
        r = x023_slot0();
        x003_close_all();
        if (r == -1) break;
        if (r == 0) x023_buy();
        else if (r == 1) {
            if (shop == 101) SAY(45);
            else x023_sell();
        } else if (r == 2) x023_repair();
        else if (r == 3) x023_deals();
        SAY(8);
    }
    if (!x023_offer()) SAY(9);
    return 0;
}

/* buying: an item from the shop's list (x023_pick), a member for it (gold short: +1); a full bag (+3, or worn at
 * once by x023_full_bag), a consumable, equipment the member can't wear (+4: kept or not), or equipment worn now
 * (x023_equip_now); +5 sold, +12 the next */
ORIG(0x0607928C) s32 x023_buy(void)
{
    s32 row = 0, col = 0, more, m = 0, item, price, id, slot, q;

    SAY(11);
    for (;;) {
        item = x023_pick(0, MSG + 11, &row, &col);
        x003_close_all();
        if (item == -1) break;
        price = PRICE(item);
        if (price > 999999) price = 999999;
        if (price < 0) price = 9;
        if (GOLD < price) {
            SAY(1);
            continue;
        }
        x023_info_y(0);
        more = 0;
again:
        SAY(2);
member:
        m = x023_member_pick(0, m, item);
        x003_close_all();
        if (m == -1) {
            x023_windows_close(1);
            SAY(12);
            m = 0;
            x023_info_y(1);
            continue;
        }
        id = MEMBERS[m];
        slot = x002_give_item(id, item);
        if (slot == -1) {
            if (x023_full_bag(id, m, item)) {
                x023_gold_add(-price);
                goto done;
            }
            x008_icons_free();
            x003_msg_arg_set(id, 1);
            SAY(3);
            x023_item_window(item);
            x023_info_y(0);
            goto member;
        }
        if (x002_item(item)[2] == 1) {
            x023_panel_items(WIN_P, m, item, 0, 0);
            x023_gold_change(-price);
            SAY(5);
            x003_close_all();
        } else if (x002_can_equip(id, item)) {
            x023_windows3_close();
            x003_msg_arg_set(id, 1);
            q = x023_question(MSG + 4, 112);
            x023_item_window(item);
            x023_info_y(0);
            if (q) {
                x002_item_remove(id, slot);
                goto again;
            }
            WIN_CLEAR8(WIN_P);
            x023_panel_items(WIN_P, m, item, 0, 0);
            x023_gold_change(-price);
            SAY(5);
        } else {
            WIN_CLEAR8(WIN_P);
            x023_panel_items(WIN_P, m, item, 0, 0);
            x023_gold_change(-price);
            SAY(5);
            x003_close_all();
            x023_windows3_close();
            x023_equip_now(id, m, item, slot);
        }
done:
        SAY(12);
        x023_windows_close(1);
        x023_info_y(1);
        if (more--) goto again;
    }
    x023_windows3_close();
    return 0;
}

/* selling: a member, one of the six slots (x023_slot_pick); worn and cursed (+14) or worth nothing (+44) refused;
 * else 3/4 of the price asked (OPT_SELL_RETURN: its share; +15, a rare item +18; yes +1, no +2), the item into the deals;
 * +21 the next slot */
ORIG(0x060795A4) s32 x023_sell(void)
{
    s32 m = 0, id, slot, item, price, line;
    s32 word;
    u8 *row;

    SAY(13);
    for (;;) {
        m = x023_member_pick(1, m, 0);
        if (m == -1) {
            x003_close_all();
            x023_windows_close(1);
            break;
        }
        id = MEMBERS[m];
        if (!x023_has_items(id)) {
            x008_icons_free();
            continue;
        }
        x023_windows_close(0);
        for (;;) {
            slot = x023_slot_pick(m, 1);
            if (slot == -1) {
                x023_windows3_close();
                x023_face_close(0);
                break;
            }
            x003_close_all();
            word = *(s16 *)(x002_record(id) + 44 + 2 * slot);
            item = word & ITEM_ID_MASK;
            if (slot <= 1 && (x002_item(item)[3] & 1)) {
                x003_msg_arg_set(item, 2);
                SAY(14);
            } else if (!PRICE(item)) {
                x003_msg_arg_set(item, 2);
                SAY(44);
            } else {
                x003_msg_arg_set(item, 2);
                if (OPT(SELL_RETURN))                    /* Items retain value: the setting's share (options.h) */
                    price = SELL_PAID(PRICE(item));
                else
                    price = (u32)(PRICE(item) * 3) >> 2;
                price = BS_SALE(word, price);
                if (price > 999999) price = 999999;
                if (price < 0) price = 9;
                x003_msg_arg_set(price, 5);
                row = x002_item(item);
                line = (row[3] & 0x10) || (x002_item(item)[3] & 0x20) ? MSG + 18 : MSG + 15;
                if (!x023_question(line, 88)) {
                    x003_say(line + 1, 87, 20, 0x81);
                    if (slot > 1)
                        x002_item_remove(id, slot - 2);
                    else {
                        *(s16 *)(x002_record(id) + 44 + 2 * slot) = 0;
                        x002_recompute(id);
                    }
                    x002_deal_add(item);
                    x023_gold_add(price);
                } else
                    x003_say(line + 2, 87, 20, 0x81);
                x003_close_all();
                SAY(21);
                if (!x023_has_items(id)) {
                    x023_face_close(0);
                    x023_windows3_close();
                    break;
                }
                x023_icons7_free();
                s1st_frame_wait(3);
                continue;
            }
            x023_icons7_free();
            SAY(21);
        }
    }
    x023_windows3_close();
    return 0;
}

/* the repair: the keeper's portrait closed, the hammer's sounds, the portrait back */
ORIG(0x0607985C) void x023_forge(void)
{
    x022_portrait_close(KEEPER);
    s1st_sound(0x250);
    s1st_frame_wait(7);
    s1st_sound(0x250);
    s1st_frame_wait(21);
    s1st_sound(0x251);
    s1st_frame_wait(7);
    s1st_sound(0x250);
    s1st_frame_wait(7);
    s1st_sound(0x251);
    s1st_frame_wait(40);
    s1st_sound(0x219);
    s1st_frame_wait(9);
    s1st_sound(0x219);
    s1st_frame_wait(9);
    s1st_sound(0x219);
    s1st_frame_wait(10);
    s1st_sound(0x219);
    s1st_frame_wait(15);
    s1st_sound(0x219);
    s1st_frame_wait(40);
    s1st_sound(0x215);
    s1st_frame_wait(30);
    x022_portrait_open(KEEPER, 44, 52, 0x880);
}

/* repairs: a member, a slot (none: +34); not broken (+26), worn and cursed (+27); a quarter of the price asked (+28;
 * no +29, gold short +30), the broken mark cleared (+31, the hammer, +32) */
ORIG(0x0607990C) s32 x023_repair(void)
{
    s32 m = 0, id, slot, item, price, line;
    s16 w;
    u8 *rec;

    SAY(25);
    for (;;) {
        m = x023_member_pick(2, m, 0);
        if (m == -1) {
            x003_close_all();
            break;
        }
        id = MEMBERS[m];
        if (!x023_has_items(id)) {
            x008_icons_free();
            continue;
        }
        x023_windows_close(0);
        rec = x002_record(id);
        slot = x023_slot_pick(m, 2);
        x003_close_all();
        if (slot == -1) {
            line = 34;
            goto said;
        }
        w = *(s16 *)(rec + 44 + 2 * slot);
        item = w & ITEM_ID_MASK;
        x003_msg_arg_set(w, 2);
        x003_close_all();
        if (!(w & 0x4000))
            line = 26;
        else if (slot <= 1 && (x002_item(item)[3] & 1)) {
            x003_msg_arg_set(item, 2);
            line = 27;
        } else {
            price = PRICE(item) >> 2;
            if (price > 999999) price = 999999;
            if (price < 0) price = 9;
            x003_msg_arg_set(price, 5);
            if (x023_question(MSG + 28, 88)) {
                x003_msg_arg_set(item, 2);
                line = 29;
            } else if (GOLD < price) {
                SAY(30);
                x023_face_close(0);
                x023_windows3_close();
                continue;
            } else {
                x003_msg_arg_set(item, 2);
                SAY(31);
                x023_gold_change(-price);
#if OPT_BLACKSMITH
                *(s16 *)(rec + 44 + 2 * slot) = w & ~0x4000;   /* only the crack cleared: a Temper mark (blacksmith.h) kept */
#else
                *(s16 *)(rec + 44 + 2 * slot) = item;
#endif
                x023_windows3_close();
                x023_face_close(1);
                x023_forge();
                x003_msg_arg_set(item, 2);
                line = 32;
            }
        }
said:
        SAY(line);
        x023_windows3_close();
        x023_face_close(0);
    }
    x023_windows3_close();
    x023_windows_close(1);
    x003_close_all();
    return 0;
}

/* 0 (nothing refers to it) */
ORIG(0x06079B60) s32 x023_zero(void)
{
    return 0;
}

/* the deals: as buying (x023_buy) from the items sold back (none: +22, else +23), each bought taken out of the deals;
 * leaves when they run out */
ORIG(0x06079B64) s32 x023_deals(void)
{
    s32 last, row = 0, col = 0, more, m = 0, item, price, id, slot, q;

    if (!*x023_list(1, &last)) {
        SAY(22);
        return 0;
    }
    SAY(23);
    for (;;) {
        item = x023_pick(1, MSG + 11, &row, &col);
        x003_close_all();
        if (item == -1) break;
        price = PRICE(item);
        if (GOLD < price) {
            SAY(1);
            continue;
        }
        x023_info_y(0);
        more = 0;
again:
        SAY(2);
member:
        m = x023_member_pick(3, m, item);
        x003_close_all();
        if (m == -1) {
            x023_windows_close(1);
            SAY(12);
            m = 0;
            x023_info_y(1);
            continue;
        }
        id = MEMBERS[m];
        slot = x002_give_item(id, item);
        if (slot == -1) {
            if (x023_full_bag(id, m, item)) {
                x023_gold_add(-price);
                x002_deal_remove(item);
                goto done;
            }
            x003_msg_arg_set(id, 1);
            SAY(3);
            x023_item_window(item);
            x023_info_y(0);
            x008_icons_free();
            goto member;
        }
        if (x002_item(item)[2] == 1) {
            x002_deal_remove(item);
            x023_panel_items(WIN_P, m, item, 0, 0);
            x023_gold_change(-price);
            SAY(5);
            x003_close_all();
        } else if (x002_can_equip(id, item)) {
            x023_windows3_close();
            x003_msg_arg_set(id, 1);
            q = x023_question(MSG + 4, 112);
            x023_item_window(item);
            x023_info_y(0);
            if (q) {
                x002_item_remove(id, slot);
                x008_icons_free();
                goto again;
            }
            x002_deal_remove(item);
            WIN_CLEAR8(WIN_P);
            x023_panel_items(WIN_P, m, item, 0, 0);
            x023_gold_change(-price);
            SAY(5);
        } else {
            x002_deal_remove(item);
            WIN_CLEAR8(WIN_P);
            x023_panel_items(WIN_P, m, item, 0, 0);
            x023_gold_change(-price);
            SAY(5);
            x003_close_all();
            x023_windows3_close();
            x023_equip_now(id, m, item, slot);
        }
done:
        if (!*x023_list(1, &last)) {
            x023_windows_close(1);
            break;
        }
        SAY(12);
        x023_windows_close(1);
        x023_info_y(1);
        if (more--) goto again;
    }
    x023_windows3_close();
    return 0;
}

/* the piece taken off for a new one offered back at 3/4 of its price (OPT_SELL_RETURN: its share; +41; sold: +16, kept:
 * +42); not items 0x100 and 0x12A, nor one worth nothing */
ORIG(0x06079ED4) void x023_sell_old(s32 id, s32 m, s32 slot, s32 item)
{
    s32 price;

    if (item == 0x12A || item == 0x100) return;
    price = PRICE(item);
    if (price > 999999) price = 999999;
    if (price < 0) price = 9;
    if (!price) return;
    x003_msg_arg_set(item, 2);
    if (OPT(SELL_RETURN))                                /* Items retain value (options.h) */
        price = SELL_PAID(price);
    else
        price = price * 3 / 4;
    price = BS_SALE(item, price);
    x003_msg_arg_set(price, 5);
    if (!x023_question(MSG + 41, 112)) {
        x002_item_remove(id, slot);
        WIN_CLEAR8(WIN_P);
        x023_panel_items(WIN_P, m, 0, 0, 0);
        x023_gold_draw(0, 0);
        x023_info_y(0);
        x023_gold_change(price);
        x002_deal_add(item);
        SAY(16);
    } else
        SAY(42);
}

/* leaving, one time in eight: the town's next rare item (x023_haggle_item) offered (+35, +36); refused (+37), no
 * member taking it (+37) or gold short (+38): it goes to the deals; else bought as in x023_buy (+40 the member). 1
 * when offered */
ORIG(0x0607A004) s32 x023_offer(void)
{
    s32 m = 0, item, price, id, slot, q;

#if OPT_HAGGLE_SIXTEENTHS
    if (s1st_random(16) >= OPT_HAGGLE_SIXTEENTHS) return 0;      /* HAGGLE_SIXTEENTHS (options.h) */
#else
    if (s1st_random(16) > 1) return 0;
#endif
    item = x023_haggle_item();
    if (!item) return 0;
    price = PRICE(item);
    SAY(35);
    x003_msg_arg_set(item, 2);
    x003_msg_arg_set(price, 5);
    x023_item_window(item);
    x023_info_y(1);
    if (x023_question(MSG + 36, 112)) {
        SAY(37);
        x002_deal_add(item);
        x023_windows3_close();
        return 1;
    }
    x023_info_y(0);
again:
    SAY(40);
member:
    m = x023_member_pick(0, m, item);
    x003_close_all();
    if (m == -1) {
        x023_windows_close(1);
        SAY(37);
        x002_deal_add(item);
        goto out;
    }
    price = PRICE(item);
    if (GOLD < price) {
        SAY(38);
        x002_deal_add(item);
        goto out;
    }
    id = MEMBERS[m];
    slot = x002_give_item(id, item);
    if (slot == -1) {
        if (x023_full_bag(id, m, item)) {
            x023_gold_add(-price);
            goto out;
        }
        x003_msg_arg_set(id, 1);
        SAY(3);
        x023_item_window(item);
        x023_info_y(0);
        x008_icons_free();
        goto member;
    }
    if (x002_item(item)[2] == 1) {
        SAY(5);
        x023_gold_change(-price);
        x003_close_all();
    } else if (x002_can_equip(id, item)) {
        x023_windows3_close();
        x003_msg_arg_set(id, 1);
        q = x023_question(MSG + 4, 112);
        x023_item_window(item);
        x023_info_y(0);
        if (q) {
            x008_icons_free();
            x002_item_remove(id, slot);
            goto again;
        }
        SAY(5);
        WIN_CLEAR8(WIN_P);
        x023_panel_items(WIN_P, m, item, 0, 0);
        x023_gold_change(-price);
    } else {
        SAY(5);
        WIN_CLEAR8(WIN_P);
        x023_panel_items(WIN_P, m, item, 0, 0);
        x023_gold_change(-price);
        x003_close_all();
        x023_windows3_close();
        x023_equip_now(id, m, item, slot);
    }
out:
    x023_windows_close(1);
    x023_windows3_close();
    return 1;
}

/* equipment just bought put on (+6 asked) unless the member can't, or the piece worn is cursed or can't be taken off
 * (0); worn: the clang, a cursed one's message (0x8BD), the items panel, +7; the old piece offered back
 * (x023_sell_old) unless it was broken. 0 not asked, else 1 */
ORIG(0x0607A334) s32 x023_equip_now(s32 id, s32 m, s32 item, s32 slot)
{
    s32 e = x002_equip_slot(item), broken = 0;
    s16 old = *(s16 *)(x002_record(id) + 44 + 2 * e);

    if (x002_can_equip(id, item)) return 0;
    if (x002_item(old)[3] & 1) return 0;
    if (x002_item(old)[3] & 8) return 0;
    if (old & 0x4000) broken = 1;
    x003_msg_arg_set(id, 1);
    if (x023_question(MSG + 6, 112)) return 1;
    old = *(s16 *)(x002_record(id) + 44 + 2 * e);
    x002_equip(id, slot);
    s1st_sound(0x219);
    if (x002_item(item)[3] & 1) {
        s1st_sound(0x104);
        x003_style_reset();
        x003_msg_arg_set(id, 1);
        x003_say(0x8BD, 0xA0, 112, 1);
    }
    WIN_CLEAR8(WIN_P);
    x023_panel_items(WIN_P, m, item, 0, 0);
    SAY(7);
    x003_close_all();
    if (!broken && old) x023_sell_old(id, m, slot, old);
    return 1;
}

/* a full bag and equipment the member can wear with nothing worn there: put on at once (+6 asked) through the fourth
 * item slot, whose item goes back into the bag. 1 when worn */
ORIG(0x0607A4D0) s32 x023_full_bag(s32 id, s32 m, s32 item)
{
    s32 e = x002_equip_slot(item);
    s16 old = *(s16 *)(x002_record(id) + 44 + 2 * e), last;
    u8 *rec = x002_record(id);

    if (x002_can_equip(id, item)) return 0;
    if (old) return 0;
    x023_windows3_close();
    x003_msg_arg_set(id, 1);
    if (x023_question(MSG + 6, 112)) return 0;
    last = *(s16 *)(rec + 54);
    *(s16 *)(rec + 54) = item;
    x002_equip(id, 3);
    if (last) x002_give_item(id, last);
    s1st_sound(0x219);
    if (x002_item(item)[3] & 1) {
        s1st_sound(0x104);
        x003_style_reset();
        x003_msg_arg_set(id, 1);
        x003_say(0x8BD, 0xA0, 112, 1);
    }
    WIN_CLEAR8(WIN_P);
    x023_panel_items(WIN_P, m, item, 0, 0);
    SAY(7);
    x003_close_all();
    return 1;
}

/* an item from the list of mode (x023_list: 0 the shop's, 1 the deals; none: the line +42, or +22 for the deals;
 * msg isn't read): rows of 7 icons with their prices (the window at (0xA0, 0xC9), the name above), the place kept in
 * *prow and *pcol (moved back to an item first); right and left go round the row and on to the next or the last
 * one (the last wraps to the first), down and up change rows. Returns the item, -1 cancelled or no list */
ORIG(0x0607A630) s32 x023_pick(s32 mode, s32 msg, s32 *prow, s32 *pcol)
{
    s32 last, row, col, shown = 0, idx, redraw = 0;
    u32 w;
    u16 pad;

    LIST_P = x023_list(mode, &last);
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
    x023_item_window(LIST_P[idx]);
    w = x003_export3(0xA0, 0xC9, 0x12C, 36, 0);
    if (!w) goto close;
    if (!WIN_NAME) {
        WIN_NAME = x003_export3(0xA0, 119, 0x12C, 16, 0);
        if (!WIN_NAME) goto close;
    }
    shown = x023_icons_row(w, LIST_P + row * 7, 0, 0, 0);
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
            x023_icons_free_n(shown);
            s1st_frame_wait(1);
            shown = x023_icons_row(w, LIST_P + row * 7, 0, 0, 0);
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
        x023_item_info(LIST_P[idx], 1, 0, 2);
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
    x023_icons_free_n(shown);
    if (WIN_NAME) {
        x003_window_close_se(WIN_NAME);
        WIN_NAME = 0;
    }
    if (col == -1) return -1;
    return LIST_P[row * 7 + col];
}

/* up to 7 items of list as icons at (x + 20 + 44 k, y + 15), each with its price tag below (y + 35; the digits
 * DIGITS_IMG drawn on TAG_IMG by x023_price_digits); redo remakes the records in place. Returns how many */
ORIG(0x0607ABD8) s32 x023_icons_row(u32 win, u32 *list, s32 x, s32 y, s32 redo)
{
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
        x023_price_digits(price);
        s1st_decompress(ITEM_ICONS21[list[n]] + 0x002D0000, BUF_ICON);
        if (!redo) {
            x023_icon_make(win, rec, BUF_ICON, 0, 0x10000);
            x023_icon_make(win, tag, TAG_BUF, 0, 0x10000);
        } else {
            x023_icon_redo(rec, BUF_ICON, 0x10000);
            x023_icon_redo(tag, TAG_BUF, 0x10000);
        }
        n++;
        x += 44;
        if (n > 6) break;
    }
    return n;
}

/* a price's digits (5, leading zeros left out) drawn into the tag TAG_BUF from BUF_FRAME's 8 x 8 digits (5 rows, the
 * 0 pixels see-through), 6 apart from x 2, rows 2-6 */
ORIG(0x0607AD10) void x023_price_digits(s32 v)
{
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

/* the deals this shop sells into DEALS (kinds 0-0x12B the deals hold: the weapon shop's weapons, the item shop's
 * others), 0 ended. Returns DEALS */
ORIG(0x0607ADDC) u32 *x023_deals_list(void)
{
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

/* the item list of mode: 0 the shop's (SHOP_LISTS[list id]), 1 the deals, 2 LISTS_E620 + the list id; its last row
 * of 7 into *plast. Others read from address 0 and return 0 (nobody passes them) */
ORIG(0x0607AE80) __attribute__((optimize("no-isolate-erroneous-paths-dereference", "no-delete-null-pointer-checks")))
u32 *x023_list(s32 mode, s32 *plast)
{
    s32 shop = SHOP, k = WIDE_SEL(SHOPS, shop % 100 + (shop > 99 ? 20 : 0), x023_wide_row(shop)), n = 0;
    u32 *list = 0, *p;

    s1st_debug_number(k, 20, 15);
    s1st_debug_print(S_LIST_DEBUG, 15, 15);
    if (mode == 1)
        list = x023_deals_list();
    else if (mode == 0)
        list = WIDE_SEL(SHOPS, SHOP_LISTS[k], x023_wide_list(k));
    else if (mode == 2)
        list = LISTS_E620 + k;
    p = list;
    if (*(volatile u32 *)p++)
        do n++;
        while (*(volatile u32 *)p++);
    *plast = (n - 1) / 7;
    return list;
}

/* 1 when the member holds anything (record +0x30, +0x2C or +0x2E) */
ORIG(0x0607AF80) s32 x023_has_items(s32 id)
{
    if (*(s16 *)(x002_record(id) + 48)) return 1;
    if (*(s16 *)(x002_record(id) + 44)) return 1;
    if (*(s16 *)(x002_record(id) + 46)) return 1;
    return 0;
}

/* a member shown as ailing: status +0xA6 above 0 or +0xA3 set (as X008 0x06059910) */
ORIG(0x0607AFC8) s32 x023_ailing(s32 id)
{
    u8 *r = x002_record(id);
    if ((s8)r[0xA6] > 0)
        return 1;
    if (r[0xA3])
        return 1;
    return 0;
}

/* a member's name colour: 3 down (HP 0), 5 with a status, else the default */
ORIG(0x0607AFF8) void x023_name_colour(s32 id)
{
    u8 *rec = x002_record(id);

    x003_style_reset();
    if (!*(s16 *)(rec + 0x82)) {
        x003_colour(3);
        return;
    }
    if (x023_ailing(id)) x003_colour(5);
}

/* a member picked from the list (as X026 0x0607B0A8; mode passed to the panel; m the cursor's member; item the
 * panel's): the panel, the face and the list windows made once, then the pad (0x060214B4) up and down until confirm
 * (the member's index) or cancel (-1); the list's arrows removed */
ORIG(0x0607B048) s32 x023_member_pick(s32 mode, s32 m, s32 item)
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
        x023_panel(WIN_P, mode, m, item, 0);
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
    x023_list_draw(WIN_LIST, LIST_TOP);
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
            x023_list_draw(WIN_LIST, LIST_TOP);
            x023_panel(WIN_P, mode, m, item, 1);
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

/* the panel beside the list by mode (the shop's: 0 buy, 1 sell, 2 repair, 3 the deals): 0 and 3 the equipment
 * comparison, 6 the class (nothing passes it), the other modes up to 7 the items */
ORIG(0x0607B344) NO_TABLES s32 x023_panel(u32 win, s32 mode, s32 m, s32 item, s32 flag)
{
    if (mode == 0 || mode == 3)
        x023_panel_equip(win, m, item, flag, mode);
    else if (mode == 6)
        x023_panel_class(win, m, item, flag, mode);
    else if ((u32)mode <= 7)
        x023_panel_items(win, m, item, flag, mode);
    return 0;
}

/* the equipment panel (as X026 0x0607B3DC): attack, defence, agility, move and luck (labels 0x9D-0xA2) with the item
 * worn for a moment, the changes (X008 export 9); can_equip -1: the items panel and how many the member holds (0x93D,
 * 0x93E); another refusal: 0x950 (-5, -6) or 0x948. Returns can_equip's answer */
ORIG(0x0607B398) s32 x023_panel_equip(u32 win, s32 m, s32 item, s32 flag, s32 mode)
{
    s32 slot = x002_equip_slot(item), r, k;
    s16 *pid = &MEMBERS[m];
    u8 *rec = x002_record(*pid);
    u32 o85, o86, o87, o89, o88;
    s16 was;

    r = x002_can_equip(*pid, item);
    if (r != 0 || slot == -1) {
        if (r == -1) {
            x023_panel_items(win, m, item, flag, mode);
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

/* the items panel: the old icons freed (their words cleared), the member's six item words (record +0x2C..+0x36) into
 * ITEMS7, the labels (+5, +6) unless flag, the list with icons (mode + 9: all in two columns) */
ORIG(0x0607B698) s32 x023_panel_items(u32 win, s32 m, s32 item, s32 flag, s32 mode)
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
    x023_item_list(win, ITEMS7, 0, 0, 6, mode + 9);
    return 0;
}

/* the class panel (mode 6, which nothing passes): the class's name and, from level 10 below class 32, an arrow (X008
 * export 10) and the class + 0x20 (else 0x6A) */
ORIG(0x0607B7C0) s32 x023_panel_class(u32 win, s32 m, s32 item, s32 flag, s32 mode)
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

/* the member list from top: five names (0x137) in their colours, the arrows when there are more above or below */
ORIG(0x0607B884) s32 x023_list_draw(u32 win, s32 top)
{
    s16 k;

    x003_export6(win);
    for (k = 0; k < MEMBER_N; ) {
        x023_name_colour(MEMBERS[k + top]);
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

/* the shop's lines and labels set (nothing refers to it) */
ORIG(0x0607B9BC) void x023_set_lines(s32 labels, s32 msg)
{
    MSG = msg;
    LABELS = labels;
}

/* the shop's state cleared: no windows, the keeper's portrait (X022 20) unless quiet, the members (X002 export 20
 * mode 0), X017 export 6, the icon records */
ORIG(0x0607B9D0) void x023_windows_init(s32 quiet)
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

/* the member list's windows closed (the cursor, the arrows, the list, the panel; X008's icons; the panel's icons and
 * words); with all the face too */
ORIG(0x0607BAA8) void x023_windows_close(s32 all)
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

/* the three small windows (the item's, the count's, the gold's) closed */
ORIG(0x0607BBCC) void x023_windows3_close(void)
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
ORIG(0x0607BC1C) void x023_info_y(s32 k)
{
    s16 y = k ? 0x9B : 112;

    if (WIN_A) *(s16 *)(WIN_A + 14) = y;
    if (WIN_B) *(s16 *)(WIN_B + 14) = y;
    if (WIN_C) *(s16 *)(WIN_C + 14) = y;
}

/* the item's window and the gold window */
ORIG(0x0607BC5C) void x023_item_window(s32 item)
{
    x023_item_info(item, 1, 0, 2);
    x023_gold_draw(0, 0);
}

/* the item's window (at x 88 for the shop's modes 0, 3 and 6, else 0xA5): its name (0x51C + item); then by
 * x023_usable: 2 or 3 the labels +10, +11; for 0 in mode 1 +7, 2 +8, 4, 5 and 7 +9; otherwise the price for n (mode 1
 * 3/4 of it or OPT_SELL_RETURN's share, 2 a quarter, 5 and 7 E2A0_VALUE) between the labels +0 and +4, and for equipment
 * (kind 10-99) the range low (0xBC) and, when it differs, high (0xBD) */
ORIG(0x0607BC80) NO_TABLES void x023_item_info(s32 item, s32 n, s32 mode, s32 slot)
{
    s32 v, x, r, low;
    u8 *row;

    if (mode == 1) {
        if (OPT(SELL_RETURN))                            /* Items retain value (options.h) */
            v = SELL_PAID(PRICE(item & ITEM_ID_MASK) * n);
        else
            v = PRICE(item & ITEM_ID_MASK) * n * 3 / 4;
        v = BS_SALE(item, v);
        x = 0xA5;
    } else if (mode == 2) {
        v = (s32)(PRICE(item & ITEM_ID_MASK) * n) / 4;
        x = 0xA5;
    } else if (mode == 4) {
        v = PRICE(item & ITEM_ID_MASK) * n;
        x = 0xA5;
    } else if (mode == 5 || mode == 7) {
        x023_find_e2a0(item & ITEM_ID_MASK);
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
    r = x023_usable(item, slot, mode);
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

/* a count window (labels +1, +2; nothing refers to it) */
ORIG(0x0607BF10) void x023_count_window(s32 n)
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

/* the gold window at (0xDD, 0x9B) (labels +3, +4): the gold less n */
ORIG(0x0607BFA0) void x023_gold_draw(s32 n, s32 mode)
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

/* the item list's icons freed (their words cleared) and the list cursor removed */
ORIG(0x0607C040) void x023_icons7_free(void)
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

/* the slot picker's windows closed; with all the face too (its handle freed) */
ORIG(0x0607C0C0) void x023_face_close(s32 all)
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

/* one of a member's items picked (mode the shop's, passed on to the item windows): the hands (2) in one window, the
 * bag (4) in the other ("nothing" 0x947, 0x93E), the item's name above (0x3A6 + item) and its window; the pad right
 * and left go round the filled slots. Returns the slot (0, 1 the hands, 2-5 the bag), -1 cancelled or nothing held */
ORIG(0x0607C168) s32 x023_slot_pick(s32 m, s32 mode)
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
    a = x023_item_list(WIN_D940, ITEMS7, 0, 0, 2, mode);
    b = x023_item_list(WIN_D944, ITEMS7 + 2, 0, 2, 4, mode);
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
        x023_item_info(k, 1, mode, 2);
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
    x023_item_info(ITEMS7[k] & ITEM_ID_MASK, 1, mode, 2);
    s1st_frame_wait(1);
    for (;;) {
        if (redraw) {
            x003_export6(WIN_NAME);
            x023_item_info(ITEMS7[k], 1, mode, k);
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
            return k;
        }
        if ((u16)(pad & *(u16 *)(GS + 0x106))) {
            s1st_sound(0x201);
            return -1;
        }
    }
}

/* the first n icon records' and price tags' handles freed */
ORIG(0x0607C5E0) void x023_icons_free_n(s32 n)
{
    s32 k;

    for (k = 0; k < n; k++) {
        s1st_text_free(ICON7(k)[1]);
        s1st_text_free(PRICE7(k)[1]);
        ICON7(k)[1] = -1;
        PRICE7(k)[1] = -1;
    }
}

/* a yes/no question: the message, X021's question (1, y). 0 yes */
ORIG(0x0607C63C) s32 x023_question(s32 msg, s32 y)
{
    s32 r;

    x003_say(msg, 87, 20, 0x81);
    r = x021_question(1, y);
    x003_close_all();
    return r;
}

/* an item usable in a list by the shop's mode: 1 (sell) not cursed (row +3 bit 0) or locked (bit 3) in the hands and
 * worth something; 2 (repair) broken (bit 14) and not locked in the hands; 4 and 5 the two lookups (2 or 3 when
 * found); others 0 */
ORIG(0x0607C670) s32 x023_usable(s32 item, s32 slot, s32 mode)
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
    if (mode == 4) return x023_find_d968(id);
    if (mode == 5) return x023_find_e2a0(id);
    return 0;
}

/* items with icons into window win (as X026 0x0607C5F0): entries first to first + n - 1 from list (empty words
 * skipped), each an icon record: in a row 30 apart (mode up to 8), or two to a column 25 apart; X021's item icon with
 * the equipped mark (the hands, when usable; mode up to 8) and the broken mark (bit 14, when usable), greyed (+12 less
 * 0x8000) when not usable by mode (mode - 9 above 8). Returns how many were drawn */
ORIG(0x0607C724) s32 x023_item_list(u32 win, s32 *list, s32 x, s32 first, s32 n, s32 mode)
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
        if (i <= 1 && x023_usable(item, i, um) && mode <= 8 && !OPT_BLACKSMITH)   /* the Blacksmith mod drops the worn items' "E" here too (round 95 BS18 A) */
            for (row = 0; row <= 7; row++, d += 16)
                for (col = 0; col <= 7; col++, d++, s++)
                    if (*s) *d = *s;
        d = icon + 0x180;
        if ((item & 0x4000) && x023_usable(item, i, um)) {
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
            x023_icon_make(win, rec, (u32)icon, 0, 0x10000);
        else
            x023_icon_redo(rec, (u32)icon, 0x10000);
        if (!x023_usable(item, i, um)) *(s32 *)(rec[0] + 12) -= 0x8000;
        count++;
    }
    return count;
}

/* 0, 1 up or 2 down: a change's sign for X008 export 10's arrow */
ORIG(0x0607CA04) s32 x023_sign(s32 v)
{
    if (!v) return 0;
    return v > 0 ? 1 : 2;
}

/* a character's next class (nothing refers to it): class + 32 up to class 31, else the second promotion's (PROMO2),
 * else the class */
ORIG(0x0607CA1C) s32 x023_next_class(s32 id)
{
    u8 cls = x002_record(id)[0x78];
    s8 *p;

    if (cls <= 31) return cls + 32;
    for (p = PROMO2; p[1] != -1; p += 4)
        if (p[1] == cls) return p[2];
    return cls;
}

/* the promotion panel (X026 0x0607C8F8 is its copy; nothing refers to it, and the gains come from X033 export 5 at
 * 0x0607803C, which in X023 is the middle of the menu's image): the face, the name, the class and the next one, max
 * HP, max MP, attack, defence, agility (labels "MAXHP", "MAXMP", 0x9D-0x9F) now and with the gains, the arrows */
ORIG(0x0607CA7C) s32 x023_promo_panel(s32 m)
{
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
    x023_name_colour(MEMBERS[m]);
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
    x008_export10(WIN_P, x023_sign(*(s16 *)(g + 4)), 0xB5, 10, 0);
    x008_export10(WIN_P, x023_sign(*(s16 *)(g + 6)), 0xB5, 25, 1);
    x008_export10(WIN_P, x023_sign(*(s16 *)(g + 8)), 0xB5, 40, 2);
    x008_export10(WIN_P, x023_sign(*(s16 *)(g + 10)), 0xB5, 55, 3);
    x008_export10(WIN_P, x023_sign(*(s16 *)(g + 12)), 0xB5, 70, 4);
    x003_number(*(s16 *)(rec + 16) + *(s16 *)(g + 4), 3, WIN_P, 0xAF, 2);
    x003_number(rec[18] + *(s16 *)(g + 6), 3, WIN_P, 0xAF, 17);
    x003_number(rec[0x85] + *(s16 *)(g + 8), 3, WIN_P, 0xAF, 32);
    x003_number(rec[0x86] + *(s16 *)(g + 10), 3, WIN_P, 0xAF, 47);
    x003_number(rec[0x87] + *(s16 *)(g + 12), 3, WIN_P, 0xAF, 62);
    x003_style_reset();
    return 0;
}

/* the item's row in TABLE_D968 (into FOUND_K): 2; else its row in TABLE_E2A0 (keyed by its +0): 3; else 0 */
ORIG(0x0607CDD8) s32 x023_find_d968(s32 item)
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

/* the row of TABLE_E2A0 for E2A0_KEY and the item: its value (+8) into E2A0_VALUE, 1; else 0 (the table is empty) */
ORIG(0x0607CE30) s32 x023_find_e2a0(s32 item)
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

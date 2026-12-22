/* X035 (S3 V1.001, base 0x06088000, file 0x1E0, 14,980 bytes): the field's equip screen. X008's item menu
 * (0x060586B0) loads it over X017 for "equip" and calls its exports: 0 the slot or use choice, 1 the item for a worn
 * slot, 2 and 3 the bag's "nothing" entry. Four export slots, then the code (0x06088030-0x06088B48: X008's two icon
 * helpers and an older item menu, unused, then X035's own), the icon images and BSS from 0x0608BA90. 11 functions, all
 * in C. */
#include "sf3.h"
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC and the tier tests (the PC's 16-bit classes; wfix 2 Dec 2026) */
#include "banks.h"         /* OPT_SCENARIO_BANKS: the scenarios' own items' text (BANK_ITEM_NAME_MSG) */

#pragma GCC optimize("no-tree-switch-conversion")   /* constants chosen by an if chain stay code, not a .rodata
                                                       table (as x022.c) */
#define NO_TABLES           __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables")))   /* a switch
                                                       kept as compares, no jump table in .rodata (as x008.c) */

/* 1ST */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (s32))          /* a handle freed */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out (handle, w,
                                                                      h, depth, source, 64) */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */

/* X002 (0x0602A000) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))         /* export 36: a unit's current stats recomputed */
#define x002_item           CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row */
#define x002_can_equip      CALLF(0x0602A1F8, s32, (s32, s32))     /* export 42: 0 when the unit may equip the item
                                                                      (-5, -6: a tier too low) */
#define x002_equip_slot     CALLF(0x0602A318, s32, (s32))          /* export 66: 0 weapon, 1 accessory, -1 not worn */

/* X003 (text and windows, 0x06036800) */
#define x003_export3        CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* opens a window (x, y, w, h, kind):
                                                                      its handle */
#define x003_export6        CALLF(0x06036848, void, (u32))         /* a window's text cleared */
#define x003_export8        CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* a window's area cleared (window, x,
                                                                      y, w, h) */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_string         CALLF(0x060368C0, s32, (u32, u32, s32, s32))   /* export 16: an ASCII string at (x, y) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_number         CALLF(0x060368E4, s32, (s32, s32, u32, s32, s32))   /* export 19: (value, digits, window,
                                                                      x, y) */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* export 23: a message argument (value, kind) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_number_style   CALLF(0x06036950, void, (s32))         /* export 28: 0x0603C608 (default 0) */

/* X008 (the field, 0x06054500) */
#define x008_value_change   CALLF(0x0605456C, void, (u32, s32, s32, s32, s32, s32))   /* export 9: a stat's new value
                                                                      with an up or down icon (window, new, old, row, ...) */
#define x008_export10       CALLF(0x06054578, void, (u32, s32, s32, s32, s32))   /* an icon in a window */

/* X021 (the field menus, 0x06068000) */
#define x021_item_pick      CALLF(0x0606806C, s32, (s32, s32, s32))   /* export 9: one of a unit's items (unit,
                                                                      callback, y): its slot, -1 cancel */
#define x021_icon_menu      CALLF(0x060680C0, s32, (u8 *, s32, void *))   /* export 16: the icon menu run */
#define x021_menu_open      CALLF(0x060680CC, s32, (u8 *))         /* export 17: its record made */

/* the module's data and variables */
#define S_AAAAA             0x0608826C              /* "aaaaa".."fffff" (8 bytes each): the old menu's debug lines */
#define S_CCCCC             0x06088274
#define S_DDDDD             0x0608827C
#define S_EEEEE             0x06088284
#define S_FFFFF             0x0608828C
#define S_LV                0x06088554              /* "LV" */
#define EQUIP_IMG           0x06088B48              /* the equip menu's icons (compressed) */
#define ITEMS_IMG           0x0608B1B0              /* the old item menu's icons (compressed) */
#define MENU                ((u8 *)0x0608BA90)      /* the equip menu's record (X021 export 17) */
#define MENU_ICONS          ((u32 *)0x0608BB04)     /* its icon ids (2 x 4) */
#define MENU_SEL            MEM32(0x0608BB6C)
#define MENU_MSGS           ((u32 *)0x0608BB84)     /* its labels */
#define MENU2               ((u8 *)0x0608BBA0)      /* the old item menu's record */
#define MENU2_DESC          MEM32(0x0608BCA8)
#define ITEMS4              ((s32 *)0x0608BED0)     /* the old item menu's four items */
#define STATE               ((s32 *)0x0608BF20)     /* {the panel's window, the member, the worn slot (2: none)} */
#define HILITE_CB           0x06088534              /* x035_equip_hilite, as X021 knows it */
#define PANEL_CB            0x06088558              /* x035_panel, likewise */

ORIG(0x06088408) void x035_item_info(u32 win, u32 win2, s32 who, s32 k);
ORIG(0x06088558) s32 x035_panel(s32 slot);
ORIG(0x06088178) s32 x035_equip_icons(void);

/* (X008 0x06059F24) an icon record made (image mode 2, colour 0xA0, bank 0x2000 | bank): its command at (x, y), z (0:
 * 0x10000), linked into the window's list; -1 without a free command, else 0 (unused here) */
ORIG(0x06088030) s32 x035_icon_new(s32 list, u32 *rec, u32 src, s32 bank, s32 z)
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

/* (X008 0x0605A00C) an icon record given a new text handle for the image at src, the command's +24 the layout >> 3,
 * its +12 z; 0 (unused here) */
ORIG(0x06088118) s32 x035_icon_remake(u32 *rec, u32 src, s32 z)
{
    s1st_text_free(rec[1]);
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    MEM16(rec[0] + 24) = (s32)rec[2] >> 3;
    MEM32(rec[0] + 12) = z;
    return 0;
}

/* the equip menu: its icons (0x06088B48 to 0x060BE000, ids 48-55) and labels (0x5A-0x5D), X021's icon menu with the
 * highlight callback; the eight icon handles freed after. Its answer: 0 the weapon, 2 the accessory, odd: use the
 * worn one, -1 cancelled */
ORIG(0x06088178) s32 x035_equip_icons(void)
{
    s32 k, r, c, n;

    s1st_decompress(EQUIP_IMG, 0x060BE000);
    MENU_SEL = 0;
    for (k = 0; k <= 3; k++)
        MENU_MSGS[k] = 0x5A + k;
    for (r = 0, n = 48; r <= 1; r++)
        for (c = 0; c <= 3; c++, n++)
            MENU_ICONS[r * 4 + c] = n;
    x021_menu_open(MENU);
    *(u32 *)(MENU + 0xD4) += 8;
    *(u32 *)(MENU + 0xBC) += 4;
    k = x021_icon_menu(MENU, 0, (void *)HILITE_CB);
    s1st_frame_wait(1);
    for (r = 0; r <= 1; r++)
        for (c = 0; c <= 3; c++)
            s1st_text_free(*(u32 *)(MENU + 32 + 16 * r + 4 * c));
    return k;
}

/* an older item menu (nothing calls it): the member's two worn items (k 0, 2) or four carried ones (1, 3) as X021
 * icons (0x0608B1B0 to 0x060BE180), the description window at sel (0: 0x9D), the callback cb; debug lines
 * "aaaaa".."fffff" between the steps. The menu's answer */
ORIG(0x06088294) NO_TABLES s32 x035_item_icons(s32 who, s32 cb, s32 sel, s32 k)
{
    s32 j, r, c;

    s1st_debug_print(S_AAAAA, 10, 15);
    s1st_frame_wait(5);
    if ((u32)k <= 3)
        switch (k) {
        case 0:
        case 2:
            for (j = 0; j <= 1; j++)
                ITEMS4[j] = *(s16 *)(x002_record(who) + 44 + 2 * j);
            ITEMS4[2] = 0;
            ITEMS4[3] = 0;
            break;
        case 1:
        case 3:
            for (j = 0; j <= 3; j++)
                ITEMS4[j] = *(s16 *)(x002_record(who) + 48 + 2 * j);
            break;
        }
    s1st_debug_print(S_CCCCC, 10, 15);
    s1st_frame_wait(5);
    s1st_decompress(ITEMS_IMG, 0x060BE180);
    MENU2_DESC = sel;
    if (!sel) MENU2_DESC = 0x9D;
    *(s32 *)(MENU2 + 0x104) = who;
    *(s32 *)(MENU2 + 0xDC) = 2;
    s1st_debug_print(S_DDDDD, 10, 15);
    s1st_frame_wait(5);
    s1st_debug_print(S_EEEEE, 10, 15);
    s1st_frame_wait(5);
    j = x021_icon_menu(MENU2, 0, (void *)cb);
    s1st_debug_print(S_FFFFF, 10, 15);
    s1st_frame_wait(5);
    s1st_frame_wait(1);
    for (r = 0; r <= 1; r++)
        for (c = 0; c <= 3; c++)
            s1st_text_free(*(u32 *)(MENU2 + 32 + 16 * r + 4 * c));
    return j;
}

/* worn slot k's item in the panel: in win (when another window than win2) the slot's label (0x61 + k) and the item's
 * name (0x51C + item; nothing: 0x5E); in win2 the name again, and for a weapon (kinds 10-99) its range (0xBC, the low
 * nibble of row +5, "-" 0xBD and the high one when they differ) */
ORIG(0x06088408) void x035_item_info(u32 win, u32 win2, s32 who, s32 k)
{
    s32 item = *(s16 *)(x002_record(who) + 44 + 2 * k) & ITEM_ID_MASK, name, lo;
    u8 *row;

    name = item ? item + BANK_ITEM_NAME_MSG : 0x5E;
    x003_style_reset();
    if (win != win2) {
        x003_export6(win);
        x003_text_at(k + 0x61, win, 6, 0);
        x003_text_at(name, win, 4, 16);
    }
    x003_export8(win2, 0, 20, 100, 100);
    x003_text_at(name, win2, 4, 14);
    row = x002_item(item);
    if ((u8)(row[2] - 10) > 89) return;
    x003_text_at(0xBC, win2, 12, 29);
    lo = row[5] & 15;
    x003_number(lo, 1, win2, 36, 29);
    if (lo == row[5] >> 4) return;
    x003_text_at(0xBC + 1, win2, 55, 29);
    x003_number(row[5] >> 4, 1, win2, 56, 29);
}

/* the equip menu's highlight (icon k): the worn slot it stands for (above 1: the accessory) and the panel without an
 * item. 0 */
ORIG(0x06088534) s32 x035_equip_hilite(s32 k)
{
    STATE[2] = k > 1;
    x035_panel(-1);
    return 0;
}

/* the panel for carried slot (-1 none) of the member (STATE): a window (0xC5, 68, 0xE0 x 88) unless STATE has one,
 * the name, class and level, ATK, DEF, AGL, LCK and MOV (0x9D..) with their values, the worn slot's item
 * (x035_item_info); with a carried item for slot k (0, 1) its verdict: worn piece can't come off 0x64 (0), the wrong
 * slot 0x63 (1), can't equip 0x5F or not yet (-5, -6) 0x65 (X002 export 42's answer), else its name, range and the
 * stats with it put on (X008 export 9, the record restored after). Returns X002 export 42's answer (0: it fits) */
ORIG(0x06088558) s32 x035_panel(s32 slot)
{
    u32 win = STATE[0];
    s32 who = STATE[1], k = STATE[2], item, r, lo, msg;
    s32 old[5];
    s16 saved;
    LVL_L_DECL;                                 /* outside the #if: the PC turns option blocks into if blocks */
    u8 *rec = x002_record(who), *row, *w;

    item = slot == -1 ? 0 : *(s16 *)(rec + 48 + 2 * slot);
    if (!win) {
        win = x003_export3(0xC5, 68, 0xE0, 88, 0);
        if (!win) return 0;
    } else
        x003_export8(win, 0, 0, 0xDA, 88);
    x003_msg_arg_set(who, 1);
    x003_text_at(0x137, win, 8, -2);
    if (who <= 127) {
        x003_text_at(CLS_REC(rec) + 0x19F, win, 86, -2);
#if OPT_FIX_LEVEL_LABEL                         /* "LV" on the disc: an "L" built here (FIX_LEVEL_LABEL) */
        LVL_L_SET();
        x003_string(LVL_L_STR, win, 0xAE, -2);
#else
        x003_string(S_LV, win, 0xAE, -2);
#endif
        x003_number(rec[19], 2, win, 0xBF, -2);
    }
    x003_style_reset();
    x003_text_at(0x9D, win, 113, 14);
    x003_text_at(0x9D + 1, win, 113, 29);
    x003_text_at(0x9D + 2, win, 113, 44);
    x003_text_at(0x9D + 5, win, 113, 59);
    x003_text_at(0x9D + 3, win, 113, 74);
    x003_number_style(8);
    x003_number(rec[0x85], 3, win, 0x96, 14);
    x003_number(rec[0x86], 3, win, 0x96, 29);
    x003_number(rec[0x87], 3, win, 0x96, 44);
    x003_number(rec[0x89], 3, win, 0x96, 59);
    x003_number(rec[0x88], 3, win, 0x96, 74);
    x035_item_info(win, win, who, k);
    if (k == 2 || !item) return 0;
    r = item == 0xFF ? 0 : x002_can_equip(who, item & ITEM_ID_MASK);
    x003_style_reset();
    if (x002_item(*(s16 *)(rec + 44 + 2 * k) & ITEM_ID_MASK)[3] & 8) {
        x003_text_at(0x64, win, 4, 59);
        return 0;
    }
    if (item != 0xFF && x002_equip_slot(item & ITEM_ID_MASK) != k) {
        x003_text_at(0x63, win, 4, 59);
        return 1;
    }
    if (r) {
        msg = (u32)(r + 6) > 1 ? 0x5F : 0x65;
        x003_text_at(msg, win, 4, 59);
        return r;
    }
    x003_text_at((item & ITEM_ID_MASK) + BANK_ITEM_NAME_MSG, win, 4, 59);
    row = x002_item(item);
    if ((u8)(row[2] - 10) <= 89) {
        x003_text_at(0xBC, win, 12, 74);
        lo = row[5] & 15;
        x003_number(lo, 1, win, 36, 74);
        if (lo != row[5] >> 4) {
            x003_text_at(0xBC + 1, win, 55, 74);
            x003_number(row[5] >> 4, 1, win, 56, 74);
        }
    }
    x008_export10(win, 3, 40, 53, 5);
    old[0] = rec[0x85];
    old[1] = rec[0x86];
    old[2] = rec[0x87];
    old[3] = rec[0x89];
    old[4] = rec[0x88];
    w = rec + 44 + 2 * k;
    saved = *(s16 *)w;
    *(s16 *)w = item == 0xFF ? 0 : item;
    x002_recompute(who);
    rec = x002_record(who);
    x008_value_change(win, rec[0x85], old[0], 0, 0, 14);
    x008_value_change(win, rec[0x86], old[1], 1, 0, 14);
    x008_value_change(win, rec[0x87], old[2], 2, 0, 14);
    x008_value_change(win, rec[0x89], old[3], 3, 0, 14);
    x008_value_change(win, rec[0x88], old[4], 4, 0, 14);
    x003_style_reset();
    *(s16 *)(rec + 44 + 2 * k) = saved;
    x002_recompute(who);
    return r;
}

/* export 1: the carried item for worn slot k (X021 export 9 with the panel): a cursed worn piece gives a buzz (0x202)
 * and the slot picked; the "nothing" entry (0xFF) as is; an item for another slot or one the member can't equip
 * buzzes and asks again. The carried slot, -1 cancelled */
ORIG(0x060889B4) s32 x035_item_pick(u32 win, s32 who, s32 k)
{
    u8 *rec = x002_record(who);
    s32 slot, w;

    for (;;) {
        STATE[0] = win;
        STATE[1] = who;
        STATE[2] = k;
        slot = x021_item_pick(who, PANEL_CB, 0);
        if (slot == -1) return slot;
        if (x002_item(*(s16 *)(rec + 44 + 2 * k) & ITEM_ID_MASK)[3] & 1) {
            s1st_sound(0x202);
            s1st_frame_wait(1);
            return slot;
        }
        w = *(s16 *)(rec + 48 + 2 * slot);
        if (w == 0xFF) return slot;
        if (x002_equip_slot(w & ITEM_ID_MASK) == k && !x002_can_equip(who, *(s16 *)(rec + 48 + 2 * slot) & ITEM_ID_MASK))
            return slot;
        s1st_sound(0x202);
        s1st_frame_wait(1);
    }
}

/* export 0: the equip menu for member who in window win (x035_equip_icons); STATE's worn slot from the answer (above 1:
 * the accessory). Its answer */
ORIG(0x06088AA4) s32 x035_equip_menu(u32 win, s32 who)
{
    s32 r;

    STATE[0] = win;
    STATE[1] = who;
    STATE[2] = 2;
    r = x035_equip_icons();
    if (r != -1) STATE[2] = r > 1;
    return r;
}

/* export 2: the bag's "nothing" entry (0xFF in the last carried slot) taken away */
ORIG(0x06088AD0) void x035_refresh(s32 who)
{
    s16 *p = (s16 *)(x002_record(who) + 54);

    if (*p == 0xFF) *p = 0;
}

/* export 3: before worn slot k is changed, a "nothing" entry (0xFF) put in the last carried slot when it is free and
 * the worn piece can be taken off (row +3 bit 3 clear) */
ORIG(0x06088AF4) void x035_nothing_entry(s32 who, s32 k)
{
    u8 *rec = x002_record(who);
    s16 w = *(s16 *)(rec + 44 + 2 * k);

    if (!w) return;
    if (x002_item(w & ITEM_ID_MASK)[3] & 8) return;
    if (!*(s16 *)(rec + 54)) *(s16 *)(rec + 54) = 0xFF;
}

/* X024 (S3 V1.001, base 0x0028C000, file 0x1D9, 8,996 bytes): the churches' library. Loaded at 0x0028C000 (work
 * RAM-L) by the 16 church scenes, which run one template (SCENE_API.md "X024 church"; X033 rides along at 0x06078000).
 * Exports 0 the church's icon menu, 1 the member list's state (and the priest's portrait), 2 a member picked from the
 * list, 3 the list closed, 4 the yes/no question, 5 the promotion screen, 6 the line and label bases, 7 whether a
 * member can be promoted (SF3X hooks it through its slot). Most of it is X023's code at X024's addresses (the icon
 * menu, the member list and its panels, the item windows, the icon list, the promotion panel; X008's four-icon helpers
 * with them): generated from x023.c by scratch make_x024.py, the rest written for X024. Slots 0-7 are exports
 * (0x0028C000 + 12 k); the code is 0x0028C060-0x0028DA9C, data after it. 37 functions, all in C. */
#include "sf3.h"
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC, the tier tests (the PC's 16-bit classes) */
#include "blacksmith.h"    /* OPT_BLACKSMITH: a tempered weapon's sparkle on its item icon (BS_SPARKLE) */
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
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (s32))          /* a handle freed */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out (handle, w,
                                                                      h, depth, source, 64) */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle */

/* X002 (0x0602A000) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag           CALLF(0x0602A090, s32, (u32))          /* export 12: a story flag */
#define x002_members        CALLF(0x0602A0F0, s32, (s32, s16 *))   /* export 20: the force listed (mode, out): count */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))         /* export 36: a unit's current stats recomputed */
#define x002_item           CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row (id & 0x1FF) */
#define x002_can_equip      CALLF(0x0602A1F8, s32, (s32, s32))     /* export 42: 0 when the unit may equip the item */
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
#define x021_icon_menu      CALLF(0x060680C0, s32, (u8 *, s32, void *))   /* export 16: the icon menu run */
#define x021_menu_open      CALLF(0x060680CC, s32, (u8 *))         /* export 17: its record made */
#define ITEM_ICONS21        ((u32 *)MEM32(0x0606803C))   /* data word 5: the items' icons in 0x002D0000 */
#define DOTS_IMG            MEM32(0x06068024)       /* data word 3: 8 x 8 marks (the broken mark at +64) */

/* X022 (the field library, 0x06070000) */
#define x022_portrait_open  CALLF(0x060700F0, void, (s32, s32, s32, s32))   /* export 20: an actor's portrait (actor,
                                                                      x, y, flags) */

/* X033 at 0x06078000 (loaded with the churches) */
#define x033_gains          CALLF(0x0607803C, u8 *, (s32, s32))    /* export 5: a member's promotion gains (id, class) */

#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +12 the gold, +0x104.. the button
                                                                      masks */
#define GOLD                (*(s32 *)(GS + 12))
#define PAD_PRESS           MEM16(0x060214AE)       /* the pad: pressed this frame */
#define PAD_EDGE            MEM16(0x060214B0)       /* the pad: newly pressed (the GS button masks) */
#define PAD_REPEAT          MEM16(0x060214B4)       /* the pad: pressed, repeating when held */

/* the module's data */
#define S_MAXHP             0x0028D738              /* "MAXHP" */
#define S_MAXMP             0x0028D740              /* "MAXMP" */
#define MENU_IMG            0x0028DA9C              /* the icon menu's images (compressed) */
#define PROMO2              ((s8 *)0x0028E1F4)      /* the second promotions: {character, class, next class, 0} rows,
                                                       0xFF ended (CLASSES_AUDIT "Second promotion") */
/* a second promotion row's class and next class: byte +1 / +2 (the PC's wide classes: the high bytes are CLASS_PL_P2 elements row * 2, row * 2 + 1) */
#ifdef PLATFORM_PC
#define P2_ROW(p)           (((u32)(p) - (u32)PROMO2) / 4u * 2u)
#endif
#define P2_CLS(p)           WIDE_SEL(CLASSES, ((p)[1]), pc_cls_row_get((const u8 *)(p) + 1, CLASS_PL_P2, P2_ROW(p)))
#define P2_NEXT(p)          WIDE_SEL(CLASSES, ((p)[2]), pc_cls_row_get((const u8 *)(p) + 2, CLASS_PL_P2, P2_ROW(p) + 1))
#define WIN_A               MEM32(0x0028E2E8)       /* the item's window */
#define WIN_B               MEM32(0x0028E2EC)       /* the count window */
#define WIN_C               MEM32(0x0028E2F0)       /* the gold window */
#define WIN_LIST            MEM32(0x0028E2F4)       /* the member list */
#define WIN_FACE            MEM32(0x0028E2F8)       /* the member's face */
#define WIN_P               MEM32(0x0028E2FC)       /* the panel beside the list */
#define WIN_D940            MEM32(0x0028E300)       /* the slot picker's windows (X023's names) */
#define WIN_D944            MEM32(0x0028E304)
#define WIN_NAME            MEM32(0x0028E308)
#define LIST_CURSOR         MEM32(0x0028E30C)
#define ARROW_UP            MEM32(0x0028E314)
#define ARROW_DN            MEM32(0x0028E318)
#define LIST_CUR            MEMS32(0x0028E31C)      /* the cursor's row (0-4) */
#define LIST_TOP            MEMS32(0x0028E320)      /* the list's first member */

/* variables (after the module) */
#define MARK_BUF            0x0028E324              /* the broken mark unpacked */
#define LIST_REC            ((u32 *)0x0028E3B0)     /* the 4 icon records (7 words each) of the X008 helpers */
#define LIST_ITEMS          ((u32 *)0x0028E420)     /* their items / spells (low 9 bits) */
#define MENU                ((u8 *)0x0028E430)      /* the icon menu's record (X021 export 17) */
#define LABELS              MEMS32(0x0028E540)      /* the first label */
#define ITEMS7              ((s32 *)0x0028E550)     /* the item list's words (a member's six and 0) */
#define KEEPER              MEMS32(0x0028E56C)      /* the actor whose portrait export 1 opens (X024 never sets it) */
#define PRICE7(k)           ((u32 *)(0x0028E5B0 + 28 * (k)))   /* X023's price tags' records (freed only) */
#define MEMBERS             ((s16 *)0x0028E680)     /* the members listed */
#define MEMBER_N            MEMS16(0x0028E72C)
#define ICON7(k)            ((u32 *)(0x0028E790 + 28 * (k)))   /* the icon records (28 bytes): +0 the command, +4 the
                                                       handle, +8 the layout, +12 x, +16 y, +20 w, +24 h */
#define MSG                 MEMS32(0x0028E74C)      /* the first line */
#define FACE_BUF            0x0028E880              /* the face's record for X017 export 7 (+4 its handle) */

#define BUF_FRAME           0x060BE180              /* the icon frame (X008 helpers) */
#define BUF_ICON            0x060BE480              /* an item's icon decompressed */

#define WIN_CLEAR(w)        x003_export8((w), 0, 0, *(s16 *)((w) + 8), *(s16 *)((w) + 10))
#define M_W(m, off)         (*(s32 *)((u8 *)(m) + (off)))

ORIG(0x0028C060) s32 x024_icon_make(u32 list, u32 *rec, u32 src, s32 bank, s32 z);
ORIG(0x0028C148) s32 x024_icon_redo(u32 *rec, u32 src, s32 z);
ORIG(0x0028C438) s32 x024_icons4_input(s32 k);
ORIG(0x0028C528) void x024_icon_mark(u8 *dst, u32 v);
ORIG(0x0028C6AC) s32 x024_ailing(s32 id);
ORIG(0x0028C6DC) void x024_name_colour(s32 id);
ORIG(0x0028CA28) s32 x024_panel(u32 win, s32 mode, s32 m, s32 item, s32 flag);
ORIG(0x0028CA60) s32 x024_panel_items(u32 win, s32 m, s32 item, s32 flag, s32 mode);
ORIG(0x0028CB88) s32 x024_panel_class(u32 win, s32 m, s32 item, s32 flag, s32 mode);
ORIG(0x0028CC40) s32 x024_list_draw(u32 win, s32 top);
ORIG(0x0028D03C) void x024_item_info(s32 item, s32 n, s32 mode, s32 slot);
ORIG(0x0028D0D0) void x024_gold_draw(s32 n, s32 mode);
ORIG(0x0028D32C) s32 x024_usable(s32 item, s32 slot, s32 mode);
ORIG(0x0028D330) s32 x024_item_list(u32 win, s32 *list, s32 x, s32 first, s32 n, s32 mode);
ORIG(0x0028D610) s32 x024_sign(s32 v);
ORIG(0x0028D628) s32 x024_can_promote(s32 id, s32 *pnew);

/* (X023 0x060787E4) an icon record made (as X008 0x06059F24: image mode 2, colour 0xA0, bank 0x2000 | bank): its command at (x, y), z
 * (0: 0x10000), linked into the window's list; -1 without a free command, else 0 */
ORIG(0x0028C060) s32 x024_icon_make(u32 list, u32 *rec, u32 src, s32 bank, s32 z)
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
ORIG(0x0028C148) s32 x024_icon_redo(u32 *rec, u32 src, s32 z)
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
ORIG(0x0028C1A8) NO_TABLES s32 x024_icons4_draw(u32 win, s32 *list, s32 x, s32 y, s32 mode)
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
            x024_icon_mark((u8 *)MEM32(0x06068054), (s16)list[k]);
        if (mode == 1 || mode == 2)
            x024_icon_make(win, rec, MEM32(0x06068054), 0, 0x10000);
        else if (mode == 3 || mode == 4)
            x024_icon_redo(rec, MEM32(0x06068054), 0x10000);
    }
    return 0;
}

/* (X023 0x06078AB0) the icon picked from icon k on (X008 0x0605A1F0; unused here): the one under the cursor pulses (z up to 0x15000 and
 * back), after a move it is set back (meant for the others). Confirmed: its number; cancelled, or no item at k: -1 */
ORIG(0x0028C32C) s32 x024_icons4_cursor(s32 k)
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
        r = x024_icons4_input(k);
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
ORIG(0x0028C3FC) s32 x024_icons4_free(void)
{
    s32 i;
    u32 *p = LIST_REC;
    s1st_frame_wait(1);
    for (i = 0; i <= 3; i++, p += 7)
        s1st_text_free(p[1]);
    return 0;
}

/* (X023 0x06078BBC) the four icons' buttons (X008 0x0605A2FC; each with sound 0x201): cancel -1, confirm -2; up, left, right and down
 * go to icons 0-3 where they hold something; else k */
ORIG(0x0028C438) s32 x024_icons4_input(s32 k)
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

/* (X023 0x06078CAC) an item's icon at dst (24 bytes a row) given the broken mark when its word v has bit 14 (X008 0x0605A3EC): X021's
 * marks (*0x06068024) unpacked to MARK_BUF and the second 8 x 8 copied in at 0x190 */
ORIG(0x0028C528) void x024_icon_mark(u8 *dst, u32 v)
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

/* export 0: the church's icon menu (as X023's, 0x06078D14: the record MENU, messages 0x66-0x69, the images MENU_IMG,
 * the icons' rows numbered from 40) through X021's icon menu. Returns the icon, -1 closed */
ORIG(0x0028C590) s32 x024_menu(void)
{
    u8 *m = MENU;
    s32 i, r, row, v;

    s1st_decompress(MENU_IMG, 0x060BE000);
    M_W(m, 0xDC) = 0;
    for (i = 0; i <= 3; i++) M_W(m, 0xF4 + 4 * i) = 0x66 + i;
    for (row = 0, v = 40; row <= 1; row++)
        for (i = 0; i <= 3; i++) M_W(m, 0x74 + 16 * row + 4 * i) = v++;
    x021_menu_open(m);
    r = x021_icon_menu(m, 0, 0);
    s1st_frame_wait(1);
    for (row = 0; row <= 1; row++)
        for (i = 0; i <= 3; i++) s1st_text_free(M_W(m, 32 + 16 * row + 4 * i));
    return r;
}

/* (X023 0x0607AF80) 1 when the member holds anything (record +0x30, +0x2C or +0x2E) */
ORIG(0x0028C664) s32 x024_has_items(s32 id)
{
    if (*(s16 *)(x002_record(id) + 48)) return 1;
    if (*(s16 *)(x002_record(id) + 44)) return 1;
    if (*(s16 *)(x002_record(id) + 46)) return 1;
    return 0;
}

/* (X023 0x0607AFC8) a member shown as ailing: status +0xA6 above 0 or +0xA3 set (as X008 0x06059910) */
ORIG(0x0028C6AC) s32 x024_ailing(s32 id)
{
    u8 *r = x002_record(id);
    if ((s8)r[0xA6] > 0)
        return 1;
    if (r[0xA3])
        return 1;
    return 0;
}

/* (X023 0x0607AFF8) a member's name colour: 3 down (HP 0), 5 with a status, else the default */
ORIG(0x0028C6DC) void x024_name_colour(s32 id)
{
    u8 *rec = x002_record(id);

    x003_style_reset();
    if (!*(s16 *)(rec + 0x82)) {
        x003_colour(3);
        return;
    }
    if (x024_ailing(id)) x003_colour(5);
}

/* (X023 0x0607B048) a member picked from the list (as X026 0x0607B0A8; mode passed to the panel; m the cursor's member; item the
 * panel's): the panel, the face and the list windows made once, then the pad (0x060214B4) up and down until confirm
 * (the member's index) or cancel (-1); the list's arrows removed */
ORIG(0x0028C72C) s32 x024_member_pick(s32 mode, s32 m, s32 item)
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
        x024_panel(WIN_P, mode, m, item, 0);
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
    x024_list_draw(WIN_LIST, LIST_TOP);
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
            x024_list_draw(WIN_LIST, LIST_TOP);
            x024_panel(WIN_P, mode, m, item, 1);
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

/* the panel beside the list by mode: 1 the items, 6 the class and the next one; others none */
ORIG(0x0028CA28) s32 x024_panel(u32 win, s32 mode, s32 m, s32 item, s32 flag)
{
    if (mode == 1)
        x024_panel_items(win, m, item, flag, mode);
    else if (mode == 6)
        x024_panel_class(win, m, item, flag, mode);
    return 0;
}

/* 0 (nothing refers to it) */
ORIG(0x0028CA5C) s32 x024_zero(void)
{
    return 0;
}

/* (X023 0x0607B698) the items panel: the old icons freed (their words cleared), the member's six item words (record +0x2C..+0x36) into
 * ITEMS7, the labels (+5, +6) unless flag, the list with icons (mode + 9: all in two columns) */
ORIG(0x0028CA60) s32 x024_panel_items(u32 win, s32 m, s32 item, s32 flag, s32 mode)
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
    x024_item_list(win, ITEMS7, 0, 0, 6, mode + 9);
    return 0;
}

/* the class panel: the class's name, and the next one (x024_can_promote) with an arrow (X008 export 10), or 0x6A when
 * the member can't be promoted */
ORIG(0x0028CB88) s32 x024_panel_class(u32 win, s32 m, s32 item, s32 flag, s32 mode)
{
    s16 *pid = &MEMBERS[m];
    u8 *rec = x002_record(*pid);
    s32 next;

    WIN_CLEAR(win);
    x003_text_at(CLS_REC(rec) + 0x19F, win, 8, 9);
    if (x024_can_promote(*pid, &next)) {
        x003_text_at(0x6A, win, 8, 54);
        return 0;
    }
    x008_export10(win, 3, 32, 39, 5);
    x003_text_at(next + 0x19F, win, 8, 54);
    return 0;
}

/* (X023 0x0607B884) the member list from top: five names (0x137) in their colours, the arrows when there are more above or below */
ORIG(0x0028CC40) s32 x024_list_draw(u32 win, s32 top)
{
    s16 k;

    x003_export6(win);
    for (k = 0; k < MEMBER_N; ) {
        x024_name_colour(MEMBERS[k + top]);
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
ORIG(0x0028CD78) void x024_set_lines(s32 labels, s32 msg)
{
    MSG = msg;
    LABELS = labels;
}

/* (X023 0x0607B9D0) the shop's state cleared: no windows, the keeper's portrait (X022 20) unless quiet, the members (X002 export 20
 * mode 0), X017 export 6, the icon records */
ORIG(0x0028CD8C) void x024_windows_init(s32 quiet)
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
ORIG(0x0028CE64) void x024_windows_close(s32 all)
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
ORIG(0x0028CF88) void x024_windows3_close(void)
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
ORIG(0x0028CFD8) void x024_info_y(s32 k)
{
    s16 y = k ? 0x9B : 112;

    if (WIN_A) *(s16 *)(WIN_A + 14) = y;
    if (WIN_B) *(s16 *)(WIN_B + 14) = y;
    if (WIN_C) *(s16 *)(WIN_C + 14) = y;
}

/* (X023 0x0607BC5C) the item's window and the gold window */
ORIG(0x0028D018) void x024_item_window(s32 item)
{
    x024_item_info(item, 1, 0, 2);
    x024_gold_draw(0, 0);
}

/* the item window's details: nothing here (X023's item window, 0x0607BC80, is what the shop draws) */
ORIG(0x0028D03C) void x024_item_info(s32 item, s32 n, s32 mode, s32 slot)
{
}

/* (X023 0x0607BF10) a count window (labels +1, +2; nothing refers to it) */
ORIG(0x0028D040) void x024_count_window(s32 n)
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
ORIG(0x0028D0D0) void x024_gold_draw(s32 n, s32 mode)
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
ORIG(0x0028D170) void x024_icons7_free(void)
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
ORIG(0x0028D1F0) void x024_face_close(s32 all)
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

/* 0 (nothing refers to it) */
ORIG(0x0028D298) s32 x024_zero2(void)
{
    return 0;
}

/* (X023 0x0607C5E0) the first n icon records' and price tags' handles freed */
ORIG(0x0028D29C) void x024_icons_free_n(s32 n)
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
ORIG(0x0028D2F8) s32 x024_question(s32 msg, s32 y)
{
    s32 r;

    x003_say(msg, 87, 20, 0x81);
    r = x021_question(1, y);
    x003_close_all();
    return r;
}

/* an item usable in a list: none here (the icon list greys every item) */
ORIG(0x0028D32C) s32 x024_usable(s32 item, s32 slot, s32 mode)
{
    return 0;
}

/* (X023 0x0607C724) items with icons into window win (as X026 0x0607C5F0): entries first to first + n - 1 from list (empty words
 * skipped), each an icon record: in a row 30 apart (mode up to 8), or two to a column 25 apart; X021's item icon with
 * the equipped mark (the hands, when usable; mode up to 8) and the broken mark (bit 14, when usable), greyed (+12 less
 * 0x8000) when not usable by mode (mode - 9 above 8). Returns how many were drawn */
ORIG(0x0028D330) s32 x024_item_list(u32 win, s32 *list, s32 x, s32 first, s32 n, s32 mode)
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
        if (i <= 1 && x024_usable(item, i, um) && mode <= 8 && !OPT_BLACKSMITH)   /* the Blacksmith mod drops the worn items' "E" here too (round 95 BS18 A) */
            for (row = 0; row <= 7; row++, d += 16)
                for (col = 0; col <= 7; col++, d++, s++)
                    if (*s) *d = *s;
        d = icon + 0x180;
        if ((item & 0x4000) && x024_usable(item, i, um)) {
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
            x024_icon_make(win, rec, (u32)icon, 0, 0x10000);
        else
            x024_icon_redo(rec, (u32)icon, 0x10000);
        if (!x024_usable(item, i, um)) *(s32 *)(rec[0] + 12) -= 0x8000;
        count++;
    }
    return count;
}

/* (X023 0x0607CA04) 0, 1 up or 2 down: a change's sign for X008 export 10's arrow */
ORIG(0x0028D610) s32 x024_sign(s32 v)
{
    if (!v) return 0;
    return v > 0 ? 1 : 2;
}

/* export 7: whether a member can be promoted, the new class into *pnew (the class itself first): above class 71 -1;
 * up to 31 from level 10 (else -2) to class + 32; between, with story flag 0x15F (else -3), the second promotion
 * table's row for the character and class (none: -1) from level 20 (else -2). 0 yes */
ORIG(0x0028D628) s32 x024_can_promote(s32 id, s32 *pnew)
{
    u8 *rec = x002_record(id);
    s8 *p = PROMO2;
    u32 cls;

    *pnew = CLS_REC(rec);
    cls = CLS_REC(rec);
    if (CLS_GT71(cls)) return -1;
    if (CLS_LE31(cls)) {
        if (rec[0x13] <= 9) return -2;
        *pnew = CLS_PROMO1(cls);
        return 0;
    }
    if (!x002_flag(0x15F)) return -3;
    for (;; p += 4) {
        if (*p == -1) return -1;
        if (*p != id || P2_CLS(p) != CLS_REC(rec)) continue;
        if (rec[0x13] <= 19) return -2;
        *pnew = P2_NEXT(p);
        return 0;
    }
}

/* a character's next class (nothing refers to it): class + 32 up to class 31, else the second promotion table's for
 * the character and class, else the class */
ORIG(0x0028D6DC) s32 x024_next_class(s32 id)
{
    u32 cls = CLS_REC(x002_record(id));
    s8 *p;

    if (CLS_LE31(cls)) return CLS_PROMO1(cls);
    for (p = PROMO2; *p != -1; p += 4)
        if (*p == id && P2_CLS(p) == (s32)cls) return P2_NEXT(p);
    return cls;
}

/* export 5: the promotion screen for list member m (X023's promotion panel, 0x0607CA7C): the new class from
 * x024_can_promote (its answer not checked) and X033 export 5's gains for it; the face, the name, the class and the
 * new one, max HP, max MP, attack, defence, agility (labels "MAXHP", "MAXMP", 0x9D-0x9F) now and with the gains, the
 * arrows */
ORIG(0x0028D748) s32 x024_promote_ui(s32 m)
{
    s16 *pid = &MEMBERS[m];
    u8 *rec = x002_record(*pid);
    s32 next;
    u8 *g;

    x024_can_promote(*pid, &next);
    g = x033_gains(*pid, next);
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
    x024_name_colour(MEMBERS[m]);
    x003_msg_arg_set(MEMBERS[m], 1);
    x003_text_at(0x137, WIN_P, 4, 2);
    x003_style_reset();
    x003_text_at(CLS_REC(rec) + 0x19F, WIN_P, 8, 24);
    x008_export10(WIN_P, 3, 30, 48, 5);
    x003_text_at(next + 0x19F, WIN_P, 8, 54);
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
    x008_export10(WIN_P, x024_sign(*(s16 *)(g + 4)), 0xB5, 10, 0);
    x008_export10(WIN_P, x024_sign(*(s16 *)(g + 6)), 0xB5, 25, 1);
    x008_export10(WIN_P, x024_sign(*(s16 *)(g + 8)), 0xB5, 40, 2);
    x008_export10(WIN_P, x024_sign(*(s16 *)(g + 10)), 0xB5, 55, 3);
    x008_export10(WIN_P, x024_sign(*(s16 *)(g + 12)), 0xB5, 70, 4);
    x003_number(*(s16 *)(rec + 16) + *(s16 *)(g + 4), 3, WIN_P, 0xAF, 2);
    x003_number(rec[18] + *(s16 *)(g + 6), 3, WIN_P, 0xAF, 17);
    x003_number(rec[0x85] + *(s16 *)(g + 8), 3, WIN_P, 0xAF, 32);
    x003_number(rec[0x86] + *(s16 *)(g + 10), 3, WIN_P, 0xAF, 47);
    x003_number(rec[0x87] + *(s16 *)(g + 12), 3, WIN_P, 0xAF, 62);
    x003_style_reset();
    return 0;
}

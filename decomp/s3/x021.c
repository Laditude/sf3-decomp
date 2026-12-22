/* X021 (S3 V1.001, base 0x06068000, file 0x1D6, 22,668 bytes): the field's menus, X011's twin outside battles (the
 * same address; loaded with the room modules for a town, and for shops, churches, the HQ). 34 functions, each the
 * same code as an X011 function (decomp/s3/x011.c, from which this file was made): the icon menus, the spell and item
 * picks, the item and command menus, the yes/no question; none of X011's status windows or land effect window.
 * Slots 8-18 are exports (0x06068000 + 12 k); slots 0-7 are data words as X011's (0 the icon frame, 1 the level marks,
 * 2 the status icons, 3 the broken mark, 4 and 5 the spell and item icon offsets, 6 the status icons' offsets, 7 the
 * icon buffer). The code is 0x060680E4-0x06069FCC, data after it. Exports by slot: docs/SCENE_API.md. Functions not
 * in this file are still the original machine code (tools/decomp/hybrid.py).
 *
 * The icon menus (exports 16, 17) work on a menu record (m): +0..+12 the four icons' sprite commands (up, left, right,
 * down), +16..+28 the spell-level marks, +32..+60 two rows of icon handles and +64..+92 their layouts, +96..+104
 * the level marks' handles and +108..+112 their layouts, +0x94/+0xA4 the icons' x and y, +0xB4..+0xD8 the windows'
 * layout (0x0606A664 by kind), +0xDC the kind (0 commands, 1 spells, 2 items, 3 items without descriptions), +0xE0
 * the level picked, +0xE4 each icon's blink phase, +0xF4 the command icons' messages, +0x104 the unit, +0x108 the
 * description window's y. */
#include "sf3.h"
#include "banks.h"         /* OPT_SCENARIO_BANKS: the scenarios' own items' text (BANK_ITEM_NAME_MSG) */
#include "wide_spells.h"   /* OPT_WIDE_SPELLS: 16-bit spell ids on the PC (SPELL_UGETI, SPELL_ICON_OFS) */
#include "spell_slots.h"   /* OPT_SPELL_SLOTS: a unit's spell slot k (SS_ID, SS_LV); the menu's four boxes are slots 0-3 until phase 2 */
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 5): SPELL_ICON_TAB, SPELL_NAME_MSG, SPELL_DESC_MSG */
#include "blacksmith.h"    /* OPT_BLACKSMITH: a tempered weapon's sparkle on its item icon (BS_SPARKLE) */
#include "double_press.h" /* OPT_DOUBLE_PRESS_SELECT: dp_hit, the four-icon menus' double press */

/* X002 (0x0602A000) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_spell_row      CALLF(0x0602A1D4, u8 *, (s32))         /* export 39: a spell's row */

/* X003 (text and windows, 0x06036800) */
#define x003_export2        CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* a window (x, y, w, h, kind) */
#define x003_window_new     CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* export 3: (x, y, w, h, 0) */
#define x003_window_close_se CALLF(0x06036830, void, (u32))       /* export 4: a window closed, with its sound */
#define x003_export6        CALLF(0x06036848, void, (u32))         /* a window's text cleared */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_string         CALLF(0x060368C0, s32, (u32, u32, s32, s32))   /* export 16: an ASCII string at (x, y) */
#define x003_say            CALLF(0x060368A8, void, (s32, s32, s32, s32))   /* export 14: a message (id, x, y, flags) */
#define x003_string2        CALLF(0x060368CC, s32, (u32, u32, s32, s32))   /* export 17: an ASCII string at (x, y) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_number         CALLF(0x060368E4, s32, (s32, s32, u32, s32, s32))   /* export 19: (value, digits, window,
                                                                      x, y) */
#define x003_number2        CALLF(0x060368F0, s32, (s32, s32, u32, s32, s32))   /* export 20: (value, digits, window,
                                                                      x, y) */
#define x003_text_params_reset CALLF(0x06036908, void, (void))     /* export 22: the message parameters cleared */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* export 23: a message argument (value, kind) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_msg_width      CALLF(0x0603695C, s32, (u32))          /* export 29: a message's width as laid out */
#define x003_export32       CALLF(0x06036980, s32, (u32, s32, s32, s32, s32))   /* a window's arrows (window, 1,
                                                                      0x8000, 0, 0) */
#define x003_export33       CALLF(0x0603698C, void, (s32, s32, s32, s32))
#define x003_export34       CALLF(0x06036998, void, (s32))

/* 1ST */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out (handle, w,
                                                                      h, 2, source, 64) */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (s32))          /* a handle freed */
#define s1st_task_add       CALLF(FN1ST(0x06010C64), s32, (u32, s32))     /* a task (function, priority) */
#define s1st_task_remove    CALLF(FN1ST(0x06010D14), s32, (u32))          /* a task removed by its function */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */

#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +0x104.. the button masks */
#define PAD_PRESSED         (*(s16 *)0x060214AE)
#define PAD_REPEAT          (*(s16 *)0x060214B4)                   /* pressed, repeating while held */
#define PAD_EDGE            (*(u16 *)0x060214B0)   /* newly down this frame (double_press.h) */
#define VBLANKS             (*(u32 *)0x060214CC)   /* 1ST's V-blank count */

/* X021's own data (module variables through plain pointers: decomp/README.md) */
#define LAST_DIR            (*(s32 *)0x0606D90C)    /* the icon the pad last moved to (0 up, 1 left, 2 right, 3 down) */
#define MSG_STATE           (*(s32 *)0x0606DB98)    /* the description window: 0 none, 1 to open, 2 open, 4 to close */
#define DESC_WIN            (*(u32 *)0x0606D910)
#define SAVED_WIN           ((u32 *)0x0606DB80)     /* the icon window's first two words, kept */
#define SAVED_ICONS         ((u32 *)0x0606DB88)     /* the four icons' first words, kept */
#define SAVED_LVL           ((u32 *)0x0606DB60)     /* the label window's first two words and the level marks' */
#define ENTRIES             ((u32 *)0x0606DDC0)     /* the item menus' entries (item words) */
#define SPELL_ID(k)         (*(s32 *)(0x0606DDE0 + 8 * (k)))   /* the spell menu's entries: spell, level */
#define SPELL_LVL(k)        (*(s32 *)(0x0606DDE4 + 8 * (k)))
#define PAD3                ((u16 *)0x0606D918)
#define ICON_BUF            ((u8 *)0x0606D920)      /* 24 x 24 bytes: an icon composed */
#define SPIN_T              (*(s32 *)0x0606A5D4)
#define SPIN_DIR            (*(u8 *)0x0606A5D8)
#define BLINK_T             (*(s32 *)0x0606A5DC)
#define BLINK_LIM           (*(s32 *)0x0606A5E0)
#define ICON_X              ((s32 *)0x0606A5E4)     /* the icons' x by kind (4 each) */
#define ICON_Y              ((s32 *)0x0606A624)
#define LAYOUT              ((s32 *)0x0606A664)     /* the windows' layout by kind (10 words each) */
/* the icon offset tables (0x06069FF8, 0x0606A124) through the data words 4 and 5, which hold them. The original reads
 * its own literal words (+0x10A8, +0x10BC), which the C's code covers; SF3X's patch (not the translation's) re-aims
 * word 5 and that literal at its own table (0x060F8CC0: docs/MODULES.md), so a build that moves a table changes the
 * data word alone */
#define SPELL_ICONS         ((u32 *)SPELL_ICON_TAB(MEM32(0x06068030)))   /* the spells' icons in 0x002D0000 + 0x12A48 */
#define ITEM_ICONS          ((u32 *)MEM32(0x0606803C))   /* the items' icons in 0x002D0000 */

/* the menu record */
#define M_ICON(m, k)        (((u8 **)(m))[k])
#define M_LVL(m, k)         (((u8 **)(m))[4 + (k)])
#define M_W(m, off)         (*(s32 *)((u8 *)(m) + (off)))

/* the yes/no question */
#define Q_SEL               (*(s8 *)0x0606D348)     /* 0 yes, 1 no */
#define Q_DIR               (*(s8 *)0x0606D349)     /* the chosen icon's pulse: 0 growing, 1 shrinking */
#define Q_CMD               ((u8 **)0x0606E130)     /* the two icons' sprite commands */
#define Q_WIN               ((u32 *)0x0606E138)     /* the yes and no windows and the label's */
#define Q_LAY               ((s32 *)0x0606E150)     /* the icons' layouts (yes 0, 1; no 2, 3: the blink's two) */
#define Q_HND               ((s32 *)0x0606E160)

/* text inside the code range (strings the text calls take): data, so KEEP() ends the slot before each and its
 * bytes stay (ENTRY() until 11 Nov 2026, which made each a function start: code to relink) */
KEEP(0x06068E38)

s32 x021_slide(u8 *m, u32 w2, u32 w1, s32 st);
s32 x021_desc(u8 *m, s32 sel);
s32 x021_input(u8 *m, s32 *sel, s32 *changed, s32 max, s32 mode);
void x021_label(u8 *m, u32 w1, u32 w2, s32 sel);
s32 x021_level_pick(u32 w1, u8 *m, s32 sel, u32 cb);
void x021_icon_spin(u8 *m, s32 sel, s32 mode);
void x021_icon_focus(u8 *m, s32 sel, s32 keep);
void x021_icons_relink(u32 *w, u8 **icons, s32 sel);
void x021_levels(u32 w, u8 *m, s32 n, s32 idx);
void x021_blink(u8 *m, s32 n, s32 mode);
void x021_layout(u8 *m);
s32 x021_icon_cmds(u8 *m);
void x021_spell_mp(u32 w, s32 unused, s32 idx, s32 lvl);
u8 *x021_compose(const u8 *a, const u8 *b, s32 mode);
void x021_icons_build(u8 *m);
void x021_broken_mark(u8 *buf, s32 item);
s32 x021_slide_step(u8 *m, u32 w2, u32 w1, s32 mode);
void x021_place(u8 *m, u32 w2, u32 w1, s32 mode);
s32 x021_menu_open(u8 *m);
s32 x021_icon_menu(u8 *m, s32 sel, u32 cb);
s32 x021_level_marks(u8 *m);
s32 x021_question(s32 mode, s32 pos);
s32 x021_question_input(void);
s32 x021_cmd_set(u32 win, u8 *c, s32 handle, s32 layout, s32 w, s32 h, u32 src, s32 flags, s32 scale);
s32 x021_enabled(u8 *m, s32 k);

/* ---- the icon menus ------------------------------------------------------------------------------------------- */

/* export 16: an icon menu (the menu record m, the icon to start on, a function called with each icon shown): two
 * windows (+0xBC.. the label's, +0xB4.. the icons'; kind 1 keeps the label window's and the level marks' first
 * words), the icons slid in from the middle, then each frame the chosen icon pulses; a change shows the description
 * (kinds other than 0), the label and calls the function; confirm or cancel (-1) slides them back. The spell menu
 * (kind 1) then picks the level (+0xE0; a cancel slides back in). GS +0xFE off (description shown) opens the
 * description window at the start. Returns the icon, -1 cancelled or no window */
ORIG(0x060680E4) s32 x021_icon_menu(u8 *m, s32 sel, u32 cb)
{
    u32 *w1, *w2;
    s32 st = 2, changed, k;
#if OPT_DOUBLE_PRESS_SELECT
    u32 dp_stamp = 0;
    u32 dp_last = 0;
#endif
    u8 *c;
    LAST_DIR = 0;
    MSG_STATE = 0;
    if (M_W(m, 0xDC) && !GS[0xFE]) MSG_STATE = 1;
    s1st_11560();
    w1 = (u32 *)x003_export2(M_W(m, 0xBC), M_W(m, 0xC0), M_W(m, 0xD4), M_W(m, 0xD8), 0);
    if (!w1) return -1;
    w2 = (u32 *)x003_export2(M_W(m, 0xB4), M_W(m, 0xB8), M_W(m, 0xCC), M_W(m, 0xD0), 1);
    if (!w2) return -1;
    *(s16 *)((u8 *)w2 + 22) = 2;
    SAVED_WIN[0] = w2[0];
    SAVED_WIN[1] = w2[1];
    for (k = 0; k <= 3; k++) {
        SAVED_ICONS[k] = *(u32 *)M_ICON(m, k);
        x003_cmd_link((u32)w2, M_ICON(m, k), 2);
    }
    if (M_W(m, 0xDC) == 1) {
        SAVED_LVL[0] = w1[0];
        SAVED_LVL[1] = w1[1];
        for (k = 0; k <= 3; k++) SAVED_LVL[2 + k] = *(u32 *)M_LVL(m, k);
    }
    changed = 1;
    if (M_W(m, 0xDC)) x021_desc(m, sel);
    for (;;) {
        if (st) st = x021_slide(m, (u32)w2, (u32)w1, st);
        if (M_W(m, 0xDC) == 1 && sel != -1 && st == -1) {
            k = x021_level_pick((u32)w1, m, sel, cb);
            M_W(m, 0xE0) = k;
            st = -1;
            if (k == -1) {
                st = 2;
                changed = 1;
            }
        }
        if (st == -1) break;
        if (!st) {
            x021_icon_spin(m, sel, 0);
            if (changed) {
                x021_icon_focus(m, sel, 0);
                if (M_W(m, 0xDC)) x021_desc(m, sel);
                x021_label(m, (u32)w1, (u32)w2, sel);
                if (cb) CALLF(cb, void, (s32))(sel);
                changed = 0;
            }
#if OPT_DOUBLE_PRESS_SELECT
            if (dp_hit(PAD_EDGE, VBLANKS, &dp_stamp, &dp_last, sel)) {
                s1st_sound(0x201);
                st = 1;
            } else
#endif
            if (x021_input(m, &sel, &changed, 0, 0) == 1) st = 1;
        }
        s1st_frame_wait(1);
    }
    if (M_W(m, 0xDC) == 1)
        for (k = SPELL_LVL(LAST_DIR); k <= 3; k++) {
            c = M_LVL(m, k);
            if (*(s16 *)(c + 4) != 2) x003_cmd_link((u32)w1, c, 2);
        }
    x003_window_close_se((u32)w1);
    x003_window_close_se((u32)w2);
    if (MSG_STATE) {
        x003_window_close_se(DESC_WIN);
        MSG_STATE = 0;
    }
    if (M_W(m, 0xDC) == 1) {
        s1st_text_free(M_W(m, 96));
        s1st_text_free(M_W(m, 100));
        s1st_text_free(M_W(m, 104));
    }
    return sel;
}

/* the label window for icon sel: kind 0 the command's message (+0xF4), 1 the spell's level marks and MP, 2 and 3
 * the item's name (0x51C + item); then the icons linked with sel on top */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x060683BC) void x021_label(u8 *m, u32 w1, u32 w2, s32 sel)
{
    x003_export6(w1);
    x003_style_reset();
    switch (M_W(m, 0xDC)) {
    case 0:
        x003_text_at(M_W(m, 0xF4 + 4 * sel), w1, 2, 0);
        break;
    case 1:
        x021_levels(w1, m, SPELL_LVL(sel), sel);
        x021_spell_mp(w1, M_W(m, 0x104), sel, 0);
        break;
    case 2:
    case 3:
        x003_text_at((ENTRIES[sel] & ITEM_ID_MASK) + BANK_ITEM_NAME_MSG, w1, 0, 0);
        break;
    }
    x021_icons_relink((u32 *)w2, (u8 **)m, sel);
}

/* the pad in a menu: cancel (GS +0x106) sets -1 and confirm (+0x104) ends it (1, sound 0x201); +0x10E toggles the
 * description window (kinds other than 0; GS +0xFE remembers it); mode 0 moves to the icon of the direction pressed
 * (up 0, down 3, right 2, left 1; not to an empty one, 0x06069474), mode 1 steps a count (right up to max, left down to
 * 1); other modes only the buttons. Returns 1 when the menu ends, else 0 */
ORIG(0x06068498) s32 x021_input(u8 *m, s32 *sel, s32 *changed, s32 max, s32 mode)
{
    s16 pad;
    s1st_11560();
    pad = PAD_PRESSED;
    if ((u16)(*(s16 *)(GS + 0x106) & pad)) {
        s1st_sound(0x201);
        *sel = -1;
        return 1;
    }
    if ((u16)(*(s16 *)(GS + 0x104) & pad)) {
        s1st_sound(0x201);
        return 1;
    }
    if ((u16)(*(s16 *)(GS + 0x10E) & pad)) {
        s1st_sound(0x201);
        if (M_W(m, 0xDC)) {
            if (!MSG_STATE) {
                GS[0xFE] = 0;
                MSG_STATE = 1;
            } else {
                GS[0xFE] = 1;
                MSG_STATE = 4;
            }
            *changed = 1;
        }
    }
    if (mode) {
        if (mode != 1) return 0;
    } else {
        if (PAD_REPEAT & 0x1000) {
            s1st_sound(0x200);
            if (x021_enabled(m, 0) != -1) {
                *sel = 0;
                *changed = 1;
                LAST_DIR = 0;
            }
        }
        if (PAD_REPEAT & 0x2000) {
            s1st_sound(0x200);
            if (x021_enabled(m, 3) != -1) {
                *sel = 3;
                *changed = 1;
                LAST_DIR = 3;
            }
        }
    }
    if (PAD_REPEAT & 0x8000) {
        s1st_sound(0x200);
        if (x021_enabled(m, 2) != -1) {
            if (!mode) *sel = 2;
            LAST_DIR = 2;
        }
        if (mode == 1 && *sel < max) *sel += 1;
        *changed = 1;
    }
    if (PAD_REPEAT & 0x4000) {
        s1st_sound(0x200);
        if (x021_enabled(m, 1) != -1) {
            if (!mode) *sel = 1;
            LAST_DIR = 1;
        }
        if (mode == 1 && *sel > 1) *sel -= 1;
        *changed = 1;
    }
    return 0;
}

/* a spell's level picked (the spell menu's icon sel): the icon held large, the window's arrows (X003 0x06036980,
 * 0x0603698C), the level marks blinking; left and right step from the highest level down to 1, each change shows the
 * marks, the level's MP and calls the function with (level << 8) + sel. Returns the level, -1 cancelled */
ORIG(0x06068680) s32 x021_level_pick(u32 w1, u8 *m, s32 sel, u32 cb)
{
    s32 lvl, changed = 1, mode = 1, h;
    lvl = SPELL_LVL(sel);
    x021_icon_focus(m, sel, 1);
    h = x003_export32(w1, 1, 0x8000, 0, 0);
    x003_export33(h, -96, 0, 6);
    x003_export33(h, -60, 8, 6);
    for (;;) {
        if (*(s32 *)(M_ICON(m, sel) + 12) <= 0x14FFE) x021_icon_spin(m, sel, 1);
        x021_blink(m, lvl, mode);
        mode = 0;
        if (changed) {
            x021_blink(m, lvl, 1);
            x021_desc(m, sel);
            x003_export6(w1);
            x003_style_reset();
            x021_levels(w1, m, lvl, sel);
            x021_spell_mp(w1, M_W(m, 0x104), sel, lvl);
            if (cb) CALLF(cb, void, (s32))((lvl << 8) + sel);
            changed = 0;
        }
        s1st_frame_wait(1);
        if (x021_input(m, &lvl, &changed, SPELL_LVL(sel), 1)) break;
    }
    x021_blink(m, lvl, 1);
    s1st_frame_wait(1);
    x003_export34(h);
    return lvl;
}

/* the chosen icon pulses: mode 0 between 0x10000 and 0x15000 (+12, 0x1000 a frame), mode 1 held at 0x15000;
 * every 9th call its blink phase (+0xE4) turns and its colour (+24) follows (+64 or +80 by the phase) */
ORIG(0x060687EC) void x021_icon_spin(u8 *m, s32 sel, s32 mode)
{
    s32 *z, *f;
    if (mode == 0 || mode == 1) {
        z = (s32 *)(M_ICON(m, sel) + 12);
        if (SPIN_DIR == 0) *z += 0x1000;
        if (SPIN_DIR == 1) *z -= 0x1000;
        if (*z > 0x14FFF) SPIN_DIR = 1;
        if (*z <= (mode == 0 ? 0xFFFE : 0x14FFE)) SPIN_DIR = 0;
    }
    if (++SPIN_T > 8) {
        f = (s32 *)(m + 0xE4 + 4 * sel);
        *f = !*f;
        SPIN_T = 0;
        *(s16 *)(M_ICON(m, sel) + 24) = *(s32 *)(m + 64 + 16 * *f + 4 * sel) >> 3;
    }
}

/* icon sel's size (+12: 0x15000 when keep, else 0x10000); the others back to their colour (phase 0) and size */
ORIG(0x06068900) void x021_icon_focus(u8 *m, s32 sel, s32 keep)
{
    s32 k;
    *(s32 *)(M_ICON(m, sel) + 12) = keep ? 0xFFFF : 0x14FFF;
    for (k = 0; k <= 3; k++) {
        if (k == sel) continue;
        if (M_W(m, 0xE4 + 4 * k)) {
            M_W(m, 0xE4 + 4 * k) = 0;
            *(s16 *)(M_ICON(m, k) + 24) = M_W(m, 64 + 4 * k) >> 3;
        }
        if (*(s32 *)(M_ICON(m, k) + 12) != 0xFFFF) *(s32 *)(M_ICON(m, k) + 12) = 0xFFFF;
    }
}

/* the icons' window and commands back to their kept first words, then linked again with icon sel last (on top) */
ORIG(0x06068960) void x021_icons_relink(u32 *w, u8 **icons, s32 sel)
{
    s32 k;
    w[0] = SAVED_WIN[0];
    w[1] = SAVED_WIN[1];
    for (k = 0; k <= 3; k++) *(u32 *)icons[k] = SAVED_ICONS[k];
    for (k = 0; k <= 3; k++)
        if (k != sel) x003_cmd_link((u32)w, icons[k], 2);
    x003_cmd_link((u32)w, icons[sel], 2);
}

/* the level marks of spell entry idx linked into window w: levels below n lit (+108's colour), the others +112's */
ORIG(0x060689D8) void x021_levels(u32 w, u8 *m, s32 n, s32 idx)
{
    s32 cnt = SPELL_LVL(idx), k;
    for (k = 0; k < cnt; k++) {
        *(s16 *)(M_LVL(m, k) + 24) = (k < n ? M_W(m, 108) : M_W(m, 112)) >> 3;
        x003_cmd_link(w, M_LVL(m, k), 2);
    }
}

/* the first n level marks blink (+24 from +108; mode 1 restarts the timer at 12). As the original, both of the
 * timer's next limits test the same colour, so it ends at 2; with n 0 the test reads address 8 */
ORIG(0x06068A48) void x021_blink(u8 *m, s32 n, s32 mode)
{
    u8 *p = 0;
    u16 a = 0, b = 0;
    s32 k;
    if ((s8)mode == 1) {
        for (k = 0; k < n; k++) {
            p = M_LVL(m, k) + 16;
            a = (u16)(M_W(m, 108) >> 3);
            *(u16 *)(p + 8) = a;
        }
        BLINK_T = 0;
        BLINK_LIM = 12;
    }
    if (++BLINK_T > BLINK_LIM) {
        for (k = 0; k < n; k++) {
            p = M_LVL(m, k) + 16;
            b = (u16)(M_W(m, 108) >> 3);
            a = b;
            *(u16 *)(p + 8) = b;
        }
        BLINK_T = 0;
        if (*(u16 *)(p + 8) == a) BLINK_LIM = 10;
        if (*(u16 *)(p + 8) == b) BLINK_LIM = 2;
    }
}

/* export 17: an icon menu made (its layout, icon images and commands); -1 when no command was free, else 0 */
ORIG(0x06068B00) s32 x021_menu_open(u8 *m)
{
    x021_layout(m);
    x021_icons_build(m);
    return x021_icon_cmds(m) == -1 ? -1 : 0;
}

/* a menu's layout by its kind: blink phases cleared, the icons' x and y (0x0606A5E4, 0x0606A624), the windows'
 * ten words (0x0606A664) */
ORIG(0x06068B30) void x021_layout(u8 *m)
{
    s32 k;
    for (k = 0; k <= 3; k++) M_W(m, 0xE4 + 4 * k) = 0;
    for (k = 0; k <= 3; k++) {
        M_W(m, 0x94 + 4 * k) = ICON_X[M_W(m, 0xDC) * 4 + k];
        M_W(m, 0xA4 + 4 * k) = ICON_Y[M_W(m, 0xDC) * 4 + k];
    }
    for (k = 0; k <= 9; k++) M_W(m, 0xB4 + 4 * k) = LAYOUT[M_W(m, 0xDC) * 10 + k];
}

/* the four icons' sprite commands: at their x, y, scale 0xFFFF, the size from +0xC4, +0xC8, colour +64; -1 when X003
 * has none free */
ORIG(0x06068C58) s32 x021_icon_cmds(u8 *m)
{
    s32 k;
    u8 *c;
    for (k = 0; k <= 3; k++) {
        c = x003_cmd_new();
        M_ICON(m, k) = c;
        if (!c) return -1;
        *(s16 *)(c + 8) = M_W(m, 0x94 + 4 * k);
        *(s16 *)(c + 10) = M_W(m, 0xA4 + 4 * k);
        *(s32 *)(c + 12) = 0xFFFF;
        *(s16 *)(c + 16) = 2;
        *(s16 *)(c + 20) = 0xA0;
        *(s16 *)(c + 22) = 0x2000;
        *(s16 *)(c + 26) = M_W(m, 0xC4) / 8 << 8 | M_W(m, 0xC8);
        *(s16 *)(c + 24) = M_W(m, 64 + 4 * k) >> 3;
        *(s16 *)(c + 44) = 0;
        *(s16 *)(c + 46) |= 0x4000;
    }
    return 0;
}

/* the spell menu's level marks: three 16 x 8 images (0x060BE000 + 0x80 k: handles +96, layouts +108) and four
 * commands at x 9 + 16 k, y 24 (+16..+28); -1 when X003 has none free */
ORIG(0x06068D18) s32 x021_level_marks(u8 *m)
{
    s32 k, h, off = 0, x = 9;
    u8 *c;
    for (k = 0; k <= 2; k++, off += 0x80) {
        h = s1st_handle_alloc();
        M_W(m, 96 + 4 * k) = h;
        M_W(m, 108 + 4 * k) = s1st_handle_layout(h, 16, 8, 2, 0x060BE000 + off, 64);
    }
    for (k = 0; k <= 3; k++, x += 16) {
        c = x003_cmd_new();
        M_LVL(m, k) = c;
        if (!c) return -1;
        *(s16 *)(c + 8) = x;
        *(s16 *)(c + 10) = 24;
        *(s32 *)(c + 12) = 0xFFFF;
        *(s16 *)(c + 16) = 2;
        *(s16 *)(c + 20) = 0xA0;
        *(s16 *)(c + 22) = 0x2000;
        *(s16 *)(c + 26) = 0x208;
        *(s16 *)(c + 24) = M_W(m, 108) >> 3;
        *(s16 *)(c + 44) = 0;
        *(s16 *)(c + 46) |= 0x4000;
    }
    return 0;
}

/* a pad word's edges (0x0606D918: +0 the last, +2 this one, +4 newly pressed). Nothing in X021 refers to it (calls
 * captured at this address came from X021, the field's menus at the same base) */
ORIG(0x06068E18) void x021_pad_edges(s32 v)
{
    u16 *p = PAD3;
    p[1] = (u16)v;
    p[2] = (p[0] ^ (u16)v) & (u16)v;
    p[0] = (u16)v;
}

/* the spell entry idx's name (0x4D2 + spell) and its MP at level lvl (0: the entry's) in window w: "MP" at x 74 and
 * the cost (row byte 6 + 4 (level - 1)) right-aligned at 72 or 76. The second argument is unused */
ORIG(0x06068E3C) void x021_spell_mp(u32 w, s32 unused, s32 idx, s32 lvl)
{
    s32 spell = SPELL_ID(idx), mp, x;
    if (!lvl) lvl = SPELL_LVL(idx);
    mp = x002_spell_row((s16)spell)[(lvl - 1) * 4 + 6];
    x = mp > 9 ? 72 : 76;
    x003_text_at(SPELL_MENU_NAME_MSG(spell), w, 0, 0);
    x003_string(0x06068E38, w, 74, 0);
    x003_number(mp, 0, w, x, 14);
}

/* export 15: a 24 x 24 icon composed into 0x0606D920 (data word 7): mode 0 b over a (b's 0 bytes transparent), 1 a
 * alone, others nothing */
ORIG(0x06068ED8) u8 *x021_compose(const u8 *a, const u8 *b, s32 mode)
{
    u8 *o = ICON_BUF;
    s32 y, x;
    for (y = 0; y <= 23; y++)
        for (x = 0; x <= 23; x++, o++) {
            if (mode == 0) {
                *o = *b ? *b : *a;
                b++;
                a++;
            } else if (mode == 1) {
                *o = *a;
                a++;
            } else
                a++;
        }
    return ICON_BUF;
}

/* the icons' images, two rows (handles +32, +48; layouts +64, +80): kind 0 from 0x060BE000 (0x300 each), kind 1
 * each spell's icon over the frame 0x060BE180 (none: the frame), kinds 2 and 3 each item's (with the broken mark) */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x06068F3C) void x021_icons_build(u8 *m)
{
    s32 row, k, id;
    s32 *h, *t;
    u8 *buf;
    for (row = 0; row <= 1; row++)
        for (k = 0; k <= 3; k++) {
            h = (s32 *)(m + 32 + 16 * row + 4 * k);
            t = (s32 *)(m + 64 + 16 * row + 4 * k);
            *h = s1st_handle_alloc();
            switch (M_W(m, 0xDC)) {
            case 0:
                PC_ICON_TEX(0x060BE000 + (row * 4 + k) * 0x300, M_W(m, 0xC4), M_W(m, 0xC8));
                *t = s1st_handle_layout(*h, M_W(m, 0xC4), M_W(m, 0xC8), 2, 0x060BE000 + (row * 4 + k) * 0x300, 64);
                break;
            case 1:
                id = SPELL_ID(k);
                if (id) {
                    if (id < 0) id = 0;
                    s1st_decompress(SPELL_ICON_OFS(SPELL_ICONS, id) + 0x12A48 + 0x2D0000, 0x060BE480);
                    buf = x021_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 0);
                } else
                    buf = x021_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 1);
                PC_ICON_TEX(buf, M_W(m, 0xC4), M_W(m, 0xC8));
                *t = s1st_handle_layout(*h, M_W(m, 0xC4), M_W(m, 0xC8), 2, (u32)buf, 64);
                break;
            case 2:
            case 3:
                id = ENTRIES[k] & ITEM_ID_MASK;
                if (id) {
                    if (id < 0) id = 0;
                    s1st_decompress(ITEM_ICONS[id] + 0x2D0000, 0x060BE480);
                    buf = x021_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 0);
                    x021_broken_mark(buf, (s16)ENTRIES[k]);
                } else
                    buf = x021_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 1);
                PC_ICON_TEX(buf, M_W(m, 0xC4), M_W(m, 0xC8));
                *t = s1st_handle_layout(*h, M_W(m, 0xC4), M_W(m, 0xC8), 2, (u32)buf, 64);
                break;
            }
        }
}

/* the menus' slide: state 1 the icons home then 4, 2 in the middle then 3; 3 sliding out (0 when there), 4 sliding
 * in (-1 when there); others 0 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x060690D0) s32 x021_slide(u8 *m, u32 w2, u32 w1, s32 st)
{
    s32 r;
    switch (st) {
    case 1:
        x021_place(m, w2, w1, 0);
        return 4;
    case 2:
        x021_place(m, w2, w1, 1);
        return 3;
    case 3:
        return x021_slide_step(m, w2, w1, 0) ? 0 : 3;
    case 4:
        r = x021_slide_step(m, w2, w1, 1);
        return r ? r : 4;
    }
    return 0;
}

/* the menu's icons and fields read again at each use, as the original does (a garbage record whose icons overlap it
 * then changes the same way) */
#define V_ICON(m, k)        (((u8 *volatile *)(m))[k])
#define V_S16(p)            (*(volatile s16 *)(p))
#define V_W(m, off)         (*(volatile s32 *)((u8 *)(m) + (off)))

/* one step of the slide: mode 0 the icons out from the middle to their places (up 6, left and right 16 a frame), mode
 * 1 back to the middle (y 24, x 48); -1 when all four are there, else 0 */
ORIG(0x06069134) s32 x021_slide_step(u8 *m, u32 w2, u32 w1, s32 mode)
{
    s32 d0 = 0, d1 = 0, d2 = 0, d3 = 0;
    if (mode == 0) {
        V_S16(V_ICON(m, 0) + 10) -= 6;
        V_S16(V_ICON(m, 1) + 8) -= 16;
        V_S16(V_ICON(m, 2) + 8) += 16;
        V_S16(V_ICON(m, 3) + 10) += 6;
        if (V_S16(V_ICON(m, 0) + 10) < V_W(m, 0xA4)) {
            d0 = 1;
            V_S16(V_ICON(m, 0) + 10) = V_W(m, 0xA4);
        }
        if (V_S16(V_ICON(m, 1) + 8) < V_W(m, 0x98)) {
            d1 = 1;
            V_S16(V_ICON(m, 1) + 8) = V_W(m, 0x98);
        }
        if (V_S16(V_ICON(m, 2) + 8) > V_W(m, 0x9C)) {
            d2 = 1;
            V_S16(V_ICON(m, 2) + 8) = V_W(m, 0x9C);
        }
        if (V_S16(V_ICON(m, 3) + 10) > V_W(m, 0xB0)) {
            d3 = 1;
            V_S16(V_ICON(m, 3) + 10) = V_W(m, 0xB0);
        }
    } else if (mode == 1) {
        V_S16(V_ICON(m, 0) + 10) += 6;
        V_S16(V_ICON(m, 1) + 8) += 16;
        V_S16(V_ICON(m, 2) + 8) -= 16;
        V_S16(V_ICON(m, 3) + 10) -= 6;
        if (V_S16(V_ICON(m, 0) + 10) > 24) {
            d0 = 1;
            V_S16(V_ICON(m, 0) + 10) = 24;
        }
        if (V_S16(V_ICON(m, 1) + 8) > 48) {
            d1 = 1;
            V_S16(V_ICON(m, 1) + 8) = 48;
        }
        if (V_S16(V_ICON(m, 2) + 8) <= 47) {
            d2 = 1;
            V_S16(V_ICON(m, 2) + 8) = 48;
        }
        if (V_S16(V_ICON(m, 3) + 10) <= 23) {
            d3 = 1;
            V_S16(V_ICON(m, 3) + 10) = 24;
        }
    }
    if (d0 != 1 || d1 != 1 || d2 != 1 || d3 != 1) return 0;
    return -1;
}

/* the icons placed: mode 0 at their places, mode 1 in the middle (y 24, x 48) */
ORIG(0x060692A0) void x021_place(u8 *m, u32 w2, u32 w1, s32 mode)
{
    if (mode == 0) {
        V_S16(V_ICON(m, 0) + 10) = V_W(m, 0xA4);
        V_S16(V_ICON(m, 1) + 8) = V_W(m, 0x98);
        V_S16(V_ICON(m, 2) + 8) = V_W(m, 0x9C);
        V_S16(V_ICON(m, 3) + 10) = V_W(m, 0xB0);
    } else if (mode == 1) {
        V_S16(V_ICON(m, 0) + 10) = 24;
        V_S16(V_ICON(m, 1) + 8) = 48;
        V_S16(V_ICON(m, 2) + 8) = 48;
        V_S16(V_ICON(m, 3) + 10) = 24;
    }
}

/* the description window (spells 0x35C + spell, items 0x3A6 + item) by its state: 1 opens it as wide as the widest
 * of the four (y +0x108 for items, else 0xA0; -1 when there is none), 1 and 2 show icon sel's, 4 closes it */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x06069300) s32 x021_desc(u8 *m, s32 sel)
{
    s32 w = 0, max = 0;
    s8 k;
    switch (MSG_STATE) {
    case 1:
        for (k = 0; k <= 3; k++) {
            if (M_W(m, 0xDC) == 1) w = (s16)x003_msg_width(SPELL_DESC_MSG(SPELL_ID(k)));
            if (M_W(m, 0xDC) == 2) w = (s16)x003_msg_width((ENTRIES[k] & ITEM_ID_MASK) + BANK_ITEM_DESC_MSG);
            max = (s16)((s16)w >= max ? w : max);
        }
        DESC_WIN = x003_export2(0xA0, M_W(m, 0xDC) == 2 ? M_W(m, 0x108) : 0xA0, max + 6, 16, 0);
        if (!DESC_WIN) return -1;
        MSG_STATE = 2;
        /* fall through */
    case 2:
        x003_export6(DESC_WIN);
        x003_style_reset();
        if (M_W(m, 0xDC) == 1) x003_text_at(SPELL_DESC_MSG(SPELL_ID(sel)), DESC_WIN, 2, 0);
        if (M_W(m, 0xDC) == 2) x003_text_at((ENTRIES[sel] & ITEM_ID_MASK) + BANK_ITEM_DESC_MSG, DESC_WIN, 2, 0);
        return 0;
    case 4:
        x003_window_close_se(DESC_WIN);
        MSG_STATE = 0;
        return 0;
    }
    return 0;
}

/* icon k can be chosen: kind 0 unless its message (+0xF4) is 0x22, kind 1 a spell there, kind 2 an item there;
 * -1 when not, else 0 */
ORIG(0x06069474) s32 x021_enabled(u8 *m, s32 k)
{
    s32 kind = M_W(m, 0xDC);
    if (kind == 1) return SPELL_ID(k) ? 0 : -1;
    if (kind > 1) {
        if (kind == 2) return ENTRIES[k] & ITEM_ID_MASK ? 0 : -1;
        return 0;
    }
    if (kind == 0) return M_W(m, 0xF4 + 4 * k) == 0x22 ? -1 : 0;
    return 0;
}

/* the broken mark: for an item word with bit 14, the 8 x 8 image after the data word 0x06068024 points to
 * (decompressed to 0x0606D88C, +64) laid over the icon's lower right (row 16, column 16) */
ORIG(0x060694E4) void x021_broken_mark(u8 *buf, s32 item)
{
    u8 *src = (u8 *)0x0606D88C, *d;
    s32 y, x;
#if OPT_BLACKSMITH
    BS_SPARKLE(buf, item, BS_ITEM_CG);          /* a tempered weapon's sparkle top left (blacksmith.h; round 93 BS16) */
#endif
    if (!((u32)item >> 8 << 2 >> 8 & 1)) return;
    s1st_decompress(*(u32 *)0x06068024, (u32)src);
    d = buf + 0x190;
    for (y = 0; y <= 7; y++, d += 16)
        for (x = 0; x <= 7; x++) *d++ = src[64 + y * 8 + x];
}
/* ---- the menus ------------------------------------------------------------------------------------------------ */
#define FREE_ICONS(m)                                                                                                 \
    for (row = 0; row <= 1; row++)                                                                                   \
        for (i = 0; i <= 3; i++) s1st_text_free(M_W(m, 32 + 16 * row + 4 * i))

/* export 8: one of a unit's spells picked (the record 0x0606E020, kind 1): the spells without row byte 3 (+0x24 byte
 * pairs: spell, level) as entries, the level marks (0x0606CF1C) and frame (0x0606C648) images; the level picked into
 * *lvl; the description window at y 0x9D. Returns the entry, -1 cancelled or with no first spell (+0x24 0) */
ORIG(0x06069708) s32 x021_spell_pick(s32 unit, s32 *lvl, u32 cb)
{
    u8 *m = (u8 *)0x0606E020;
    s32 i, n = 0, spell, r, row;
    if (!SS_ID(unit, x002_record(unit), 0)) return -1;
    for (i = 0; i <= 3; i++) {
        SPELL_ID(i) = 0;
        SPELL_LVL(i) = 0;
    }
    for (i = 0; i < SS_SHOWN; i++) {
        spell = SS_ID(unit, x002_record(unit), i);
        if (!x002_spell_row((s16)spell)[3]) {
            SPELL_ID(n) = spell;
            SPELL_LVL(n) = SS_LV(unit, x002_record(unit), i);
            n++;
        }
    }
    M_W(m, 0xE0) = 0;
    s1st_decompress(0x0606CF1C, 0x060BE000);
    s1st_decompress(0x0606C648, 0x060BE180);
    M_W(m, 0x108) = 0x9D;
    M_W(m, 0x104) = unit;
    M_W(m, 0xDC) = 1;
    x021_menu_open(m);
    x021_level_marks(m);
    r = x021_icon_menu(m, 0, cb);
    s1st_frame_wait(1);
    for (row = 0; row <= 1; row++) {
        for (i = 0; i <= 3; i++) s1st_text_free(M_W(m, 32 + 16 * row + 4 * i));
        s1st_text_free(M_W(m, 96 + 4 * row));
    }
    *lvl = M_W(m, 0xE0);
    return r;
}

/* export 9: one of a unit's items picked (the record 0x0606DE00, kind 2; the description window at y, 0: 0x9D):
 * starting on the first, or on the fourth when only that one is there; no items: -1 (X011 says message 0x953 first).
 * Returns the slot, -1 cancelled */
ORIG(0x06069870) s32 x021_item_pick(s32 unit, u32 cb, s32 y)
{
    u8 *m = (u8 *)0x0606DE00;
    s32 start = 0, i, r, row;
    if (!*(s16 *)(x002_record(unit) + 48)) {
        start = 3;
        if (!*(s16 *)(x002_record(unit) + 54)) return -1;
    }
    for (i = 0; i <= 3; i++) ENTRIES[i] = *(s16 *)(x002_record(unit) + 48 + 2 * i);
    s1st_decompress(0x0606C648, 0x060BE180);
    M_W(m, 0x108) = y ? y : 0x9D;
    M_W(m, 0x104) = unit;
    M_W(m, 0xDC) = 2;
    x021_menu_open(m);
    r = x021_icon_menu(m, start, cb);
    s1st_frame_wait(1);
    FREE_ICONS(m);
    return r;
}

/* export 18: the field's command menu (the record 0x0606E170; messages 0x42-0x45, images 0x0606B74A; X011's map
 * menu). Returns the icon, -1 closed */
ORIG(0x06069EF0) s32 x021_field_menu(void)
{
    u8 *m = (u8 *)0x0606E170;
    s32 i, r, row, v;
    MSG_STATE = 0;
    s1st_decompress(0x0606B74A, 0x060BE000);
    M_W(m, 0xDC) = 0;
    for (i = 0; i <= 3; i++) M_W(m, 0xF4 + 4 * i) = 0x42 + i;
    for (row = 0, v = 32; row <= 1; row++)
        for (i = 0; i <= 3; i++) M_W(m, 0x74 + 16 * row + 4 * i) = v++;
    x021_menu_open(m);
    r = x021_icon_menu(m, 0, 0);
    s1st_frame_wait(1);
    FREE_ICONS(m);
    return r;
}

/* ---- more menus and the question ---------------------------------------------------------------------------- */

/* export 10: the field's main menu (the record 0x0606DCB0; messages 0x3E-0x41, images 0x0606AF4E; X011 has the same
 * menu at export 10, unused in battle). Returns the icon, -1 closed */
ORIG(0x0606954C) s32 x021_main_menu(void)
{
    u8 *m = (u8 *)0x0606DCB0;
    s32 i, r, row, v;
    MSG_STATE = 0;
    s1st_decompress(0x0606AF4E, 0x060BE000);
    M_W(m, 0xDC) = 0;
    for (i = 0; i <= 3; i++) M_W(m, 0xF4 + 4 * i) = 0x3E + i;
    for (row = 0, v = 16; row <= 1; row++)
        for (i = 0; i <= 3; i++) M_W(m, 0x74 + 16 * row + 4 * i) = v++;
    x021_menu_open(m);
    r = x021_icon_menu(m, 0, 0);
    s1st_frame_wait(1);
    FREE_ICONS(m);
    return r;
}

/* export 11: the item menu (use, give, equip, drop: messages 0x56-0x59, images 0x0606BF36; the record 0x0606DBA0).
 * Returns the icon, -1 closed */
ORIG(0x06069628) s32 x021_item_menu(void)
{
    u8 *m = (u8 *)0x0606DBA0;
    s32 i, r, row, v;
    MSG_STATE = 0;
    s1st_decompress(0x0606BF36, 0x060BE000);
    M_W(m, 0xDC) = 0;
    for (i = 0; i <= 3; i++) M_W(m, 0xF4 + 4 * i) = 0x56 + i;
    for (row = 0, v = 24; row <= 1; row++)
        for (i = 0; i <= 3; i++) M_W(m, 0x74 + 16 * row + 4 * i) = v++;
    x021_menu_open(m);
    r = x021_icon_menu(m, 0, 0);
    s1st_frame_wait(1);
    FREE_ICONS(m);
    s1st_frame_wait(1);
    return r;
}

/* the question at its usual place (a copy of export 12 after export 9; nothing refers to it) */
ORIG(0x0606996C) s32 x021_answer0(void)
{
    return x021_question(0, 0);
}

/* export 12: the yes/no question at its usual place (0x060699A8 (0, 0)) */
ORIG(0x06069980) s32 x021_answer(void)
{
    return x021_question(0, 0);
}

/* export 13: the yes/no question at place pos (0x060699A8 (0, pos)) */
ORIG(0x06069994) s32 x021_answer_at(s32 pos)
{
    return x021_question(0, pos);
}

/* export 14: the yes/no question: two icon windows (yes at x 107, no at 0xD6; 32 x 24) and the label's (0xA0; 48 x 16,
 * message 0x77 or 0x78) at y 212 - 168 pos (mode 0) or pos; the chosen icon blinks (every 7 frames) and pulses, left
 * and right choose (0x06069D54). Returns the choice (0 yes, 1 no) on confirm, 1 on cancel, -1 when X003 has no
 * command free */
ORIG(0x060699A8) s32 x021_question(s32 mode, s32 pos)
{
    u8 blink[2];
    s8 t = 0, i, j;
    s32 y, r;
    u8 *c;
    Q_SEL = 0;
    Q_DIR = 0;
    blink[0] = 0;
    blink[1] = 0;
    Q_CMD[0] = x003_cmd_new();
    if (!Q_CMD[0]) return -1;
    Q_CMD[1] = x003_cmd_new();
    if (!Q_CMD[1]) return -1;
    *(s16 *)(Q_CMD[0] + 8) = 16;
    *(s16 *)(Q_CMD[0] + 10) = 12;
    *(s16 *)(Q_CMD[1] + 8) = 16;
    *(s16 *)(Q_CMD[1] + 10) = 12;
    s1st_decompress(0x0606CFA0, 0x060BE000);
    for (i = 0; i <= 1; i++)
        for (j = 0; j <= 1; j++) {
            Q_HND[2 * i + j] = s1st_handle_alloc();
            PC_ICON_TEX(0x060BE000 + i * 0x600 + j * 0x300, 32, 24);
            Q_LAY[2 * i + j] = s1st_handle_layout(Q_HND[2 * i + j], 32, 24, 2, 0x060BE000 + i * 0x600 + j * 0x300, 64);
        }
    if (!mode) {
        y = pos * -168 + 0xD4;
        Q_WIN[0] = x003_export2(107, y, 32, 24, 1);
        Q_WIN[1] = x003_export2(0xD6, y, 32, 24, 1);
        Q_WIN[2] = x003_export2(0xA0, y, 48, 16, 0);
    } else {
        Q_WIN[0] = x003_export2(107, pos, 32, 24, 1);
        Q_WIN[1] = x003_export2(0xD6, pos, 32, 24, 1);
        Q_WIN[2] = x003_export2(0xA0, pos, 48, 16, 0);
    }
    *(s16 *)(Q_WIN[0] + 22) = 3;
    *(s16 *)(Q_WIN[1] + 22) = 4;
    *(s16 *)(Q_WIN[2] + 22) = 5;
    x021_cmd_set(Q_WIN[0], Q_CMD[0], Q_HND[0], Q_LAY[0], 32, 24, 0x060BE000, 0, 0x10000);
    x021_cmd_set(Q_WIN[1], Q_CMD[1], Q_HND[2], Q_LAY[2], 32, 24, 0x060BE600, 0, 0x10000);
    x003_export6(Q_WIN[2]);
    x003_style_reset();
    x003_text_at(0x77, Q_WIN[2], 8, 0);
    do {
        t = (s8)(t + 1);
        if (t > 6) {
            if (Q_SEL == 0) {
                blink[0] = !blink[0];
                *(s16 *)(Q_CMD[0] + 24) = Q_LAY[blink[0]] >> 3;
            } else if (Q_SEL == 1) {
                blink[1] = !blink[1];
                *(s16 *)(Q_CMD[1] + 24) = Q_LAY[2 + blink[1]] >> 3;
            }
            t = 0;
        }
        if (Q_DIR == 0) *(s32 *)(Q_CMD[Q_SEL] + 12) += 0x1000;
        if (Q_DIR == 1) *(s32 *)(Q_CMD[Q_SEL] + 12) -= 0x1000;
        c = Q_CMD[Q_SEL];
        if (*(s32 *)(c + 12) > 0x14FFF) Q_DIR = 1;
        if (*(s32 *)(c + 12) <= 0xFFFE) Q_DIR = 0;
        if (Q_SEL == 0)
            *(s32 *)(Q_CMD[1] + 12) = 0x10000;
        else if (Q_SEL == 1)
            *(s32 *)(Q_CMD[0] + 12) = 0x10000;
        s1st_frame_wait(1);
        r = (s8)x021_question_input();
    } while (r > -1);
    x003_window_close_se(Q_WIN[0]);
    x003_window_close_se(Q_WIN[1]);
    x003_window_close_se(Q_WIN[2]);
    s1st_frame_wait(1);
    s1st_text_free(Q_HND[0]);
    s1st_text_free(Q_HND[1]);
    s1st_text_free(Q_HND[2]);
    s1st_text_free(Q_HND[3]);
    if (r == -1) return Q_SEL;
    return r == -2;
}

/* the question's pad: left to yes (label 0x77), right to no (0x78), sound 0x201; confirm (GS +0x104) -1, cancel
 * (+0x106) -2, else 0 */
ORIG(0x06069D54) s32 x021_question_input(void)
{
    s16 pad;
    s1st_11560();
    pad = PAD_REPEAT;
    if (pad & 0x4000) {
        s1st_sound(0x201);
        if (Q_SEL == 1) {
            x003_export6(Q_WIN[2]);
            x003_style_reset();
            x003_text_at(0x77, Q_WIN[2], 8, 0);
        }
        if (Q_SEL > 0) Q_SEL = Q_SEL - 1;
        return 0;
    }
    if (pad & 0x8000) {
        s1st_sound(0x201);
        if (!Q_SEL) {
            x003_export6(Q_WIN[2]);
            x003_style_reset();
            x003_text_at(0x78, Q_WIN[2], 6, 0);
        }
        if (Q_SEL <= 0) Q_SEL = Q_SEL + 1;
        return 0;
    }
    if ((u16)(*(s16 *)(GS + 0x104) & *(s16 *)0x060214B0)) {
        s1st_sound(0x201);
        return -1;
    }
    if ((u16)(*(s16 *)(GS + 0x106) & *(s16 *)0x060214B0)) {
        s1st_sound(0x201);
        return -2;
    }
    return 0;
}

/* a sprite command set for a laid-out image and linked into a window: scale (0: 0xFFFF, -1: kept), 2, 0xA0,
 * 0x2000 | flags, the size w / 8 << 8 | h, the layout >> 3, +46 bit 14. The handle and source are unused. Returns 0 */
ORIG(0x06069E68) s32 x021_cmd_set(u32 win, u8 *c, s32 handle, s32 layout, s32 w, s32 h, u32 src, s32 flags, s32 scale)
{
    if (scale == 0)
        *(s32 *)(c + 12) = 0xFFFF;
    else if (scale != -1)
        *(s32 *)(c + 12) = scale;
    *(s16 *)(c + 16) = 2;
    *(s16 *)(c + 20) = 0xA0;
    *(s16 *)(c + 22) = 0x2000 | flags;
    *(s16 *)(c + 26) = w / 8 << 8 | (u16)h;
    *(s16 *)(c + 24) = layout >> 3;
    *(s16 *)(c + 44) = 0;
    *(s16 *)(c + 46) |= 0x4000;
    x003_cmd_link(win, c, 2);
    return 0;
}

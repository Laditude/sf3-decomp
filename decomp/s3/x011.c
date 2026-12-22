/* X011 (S3 V1.001, base 0x06068000, file 0x1CD, 27,736 bytes): the battle menus, loaded for the whole battle (X021,
 * the field's menus, takes its place outside battles; the combat scene's heap can overwrite it and X007 reads it
 * again).
 * Slots 8-23, 25 and 26 are exports (0x06068000 + 12 k); slots 0-7 and 24 are data words (X015 reads 2, 6 and 24:
 * 0 the icon frame, 1 the level marks, 2 the status icons, 3 the broken mark, 4 and 5 the spell and item icon
 * offsets, 6 the status icons' offsets, 7 the icon buffer, 24 the name plate's image). The code is
 * 0x06068144-0x0606B954, data after it. Exports by slot: docs/SCENE_API.md. Functions not in this file are still the
 * original machine code (tools/decomp/hybrid.py).
 *
 * The icon menus (exports 16, 17) work on a menu record (m): +0..+12 the four icons' sprite commands (up, left, right,
 * down), +16..+28 the spell-level marks, +32..+60 two rows of icon handles and +64..+92 their layouts, +96..+104
 * the level marks' handles and +108..+112 their layouts, +0x94/+0xA4 the icons' x and y, +0xB4..+0xD8 the windows'
 * layout (0x0606BFEC by kind), +0xDC the kind (0 commands, 1 spells, 2 items, 3 items without descriptions), +0xE0
 * the level picked, +0xE4 each icon's blink phase, +0xF4 the command icons' messages, +0x104 the unit, +0x108 the
 * description window's y. */
#include "sf3.h"
#include "transl_values.h"  /* TRV(): the translation's engine values (docs/TRANSLATION_CHANGES.md) */
#include "banks.h"         /* OPT_SCENARIO_BANKS: the scenarios' own items' text (BANK_ITEM_NAME_MSG) */
#include "hp_display.h"   /* OPT_SHOW_HIGH_HP, OPT_HIDDEN_HP: the HP numbers of the status windows */
#include "wide_spells.h"   /* OPT_WIDE_SPELLS: 16-bit spell ids on the PC (SPELL_UGETI, SPELL_ICON_OFS) */
#include "spell_slots.h"   /* OPT_SPELL_SLOTS: a unit's spell slot k (SS_ID, SS_LV); the menu's four boxes are slots 0-3 until phase 2 */
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 5): SPELL_ICON_TAB, SPELL_NAME_MSG, SPELL_DESC_MSG */
#include "blacksmith.h"    /* OPT_BLACKSMITH: a tempered weapon's sparkle on its item icon (BS_SPARKLE) */
#include "damage_estimate.h" /* OPT_DAMAGE_ESTIMATE: the section X007 asks for on side 1's HP bar (de_paint) */
#include "double_press.h" /* OPT_DOUBLE_PRESS_SELECT: dp_hit, the four-icon menus' double press */
#include "widescreen.h"   /* the PC's widescreen (W1): the status and land effect windows at the wide corners (WIDE_LEFT, WIDE_RIGHT) */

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

/* X011's own data (module variables through plain pointers: decomp/README.md) */
#define LAST_DIR            (*(s32 *)0x0606ECD8)    /* the icon the pad last moved to (0 up, 1 left, 2 right, 3 down) */
#define MSG_STATE           (*(s32 *)0x0606F428)    /* the description window: 0 none, 1 to open, 2 open, 4 to close */
#define DESC_WIN            (*(u32 *)0x0606F1A0)
#define SAVED_WIN           ((u32 *)0x0606F410)     /* the icon window's first two words, kept */
#define SAVED_ICONS         ((u32 *)0x0606F418)     /* the four icons' first words, kept */
#define SAVED_LVL           ((u32 *)0x0606F3F0)     /* the label window's first two words and the level marks' */
#define ENTRIES             ((u32 *)0x0606F770)     /* the item menus' entries (item words) */
#define SPELL_ID(k)         (*(s32 *)(0x0606F790 + 8 * (k)))   /* the spell menu's entries: spell, level */
#define SPELL_LVL(k)        (*(s32 *)(0x0606F794 + 8 * (k)))
#define PAD3                ((u16 *)0x0606F1A8)
#define ICON_BUF            ((u8 *)0x0606F1B0)      /* 24 x 24 bytes: an icon composed */
#define SPIN_T              (*(s32 *)0x0606BF5C)
#define SPIN_DIR            (*(u8 *)0x0606BF60)
#define BLINK_T             (*(s32 *)0x0606BF64)
#define BLINK_LIM           (*(s32 *)0x0606BF68)
#define ICON_X              ((s32 *)0x0606BF6C)     /* the icons' x by kind (4 each) */
#define ICON_Y              ((s32 *)0x0606BFAC)
#define LAYOUT              ((s32 *)0x0606BFEC)     /* the windows' layout by kind (10 words each) */
/* the icon offset tables (0x0606B980, 0x0606BAAC) through the data words 4 and 5, which hold them. The original reads
 * its own literal words (+0x1108, +0x111C), which the C's code covers; SF3X's patch (not the translation's) re-aims
 * word 5 and that literal at its own table (0x060F8CC0: docs/MODULES.md), so a build that moves a table changes the
 * data word alone */
#define SPELL_ICONS         ((u32 *)SPELL_ICON_TAB(MEM32(0x06068030)))   /* the spells' icons in 0x002D0000 + 0x12A48 */
#define ITEM_ICONS          ((u32 *)MEM32(0x0606803C))   /* the items' icons in 0x002D0000 */

/* the menu record */
#define M_ICON(m, k)        (((u8 **)(m))[k])
#define M_LVL(m, k)         (((u8 **)(m))[4 + (k)])
#define M_W(m, off)         (*(s32 *)((u8 *)(m) + (off)))

/* the status windows: a record per side (0x0606F9D0 + 0x108 side): +0 the window, then sprite records of 7 words
 * (command, handle, layout, x, y, w, h): +4 the HP gauge, +0x20 the MP gauge, +0x3C and +0x58 their labels, +0x74 the
 * name plate, +0x90 + 28 k three status icons; +0xE4/+0xE6 the width, +0xE8 HP, +0xEA MP, +0xEC max HP, +0xEE max MP
 * (as the gauges show them: the hundreds counted off), +0xF0.. the same as they are, +0xFC the unit, +0x100 its level,
 * +0x101/+0x102 HP's and MP's hundreds, +0x103 1 for monsters and other sides, +0x104 the side's colour */
#define SIDE(sd)            ((u8 *)0x0606F9D0 + (sd) * 0x108)
#define GBUF                ((u8 *)0x0606ECDC)      /* a gauge's or plate's image */
#define GA(k)               (*(s32 *)(0x0606F8C0 + 4 * (k)))     /* the gauge's colour indices: full */
#define GB(k)               (*(s32 *)(0x0606FBE0 + 4 * (k)))     /* the gauge's colour indices: empty */
#define LAND_WIN            (*(u32 *)0x0606F18C)    /* the land effect window */
#define LAND_REC            (*(u8 **)0x0606F190)
#define LAND_UNIT           (*(s32 *)0x0606F194)
#define LAND_X              (*(u32 *)0x0606F198)
#define LAND_Y              (*(u32 *)0x0606F19C)

/* the yes/no question */
#define Q_SEL               (*(s8 *)0x0606E6CC)     /* 0 yes, 1 no */
#define Q_DIR               (*(s8 *)0x0606E6CD)     /* the chosen icon's pulse: 0 growing, 1 shrinking */
#define Q_CMD               ((u8 **)0x0606FE10)     /* the two icons' sprite commands */
#define Q_WIN               ((u32 *)0x0606FE18)     /* the yes and no windows and the label's */
#define Q_LAY               ((s32 *)0x0606FE30)     /* the icons' layouts (yes 0, 1; no 2, 3: the blink's two) */
#define Q_HND               ((s32 *)0x0606FE40)

/* text inside the code range (strings the text calls take): data, so KEEP() ends the slot before each and its
 * bytes stay (ENTRY() until 11 Nov 2026, which made each a function start: code to relink) */
KEEP(0x06068E98)
KEEP(0x06069AC4)
KEEP(0x0606A290)
KEEP(0x0606A294)
KEEP(0x0606A298)
KEEP(0x0606B7EC)
KEEP(0x0606B7F0)

s32 x011_slide(u8 *m, u32 w2, u32 w1, s32 st);
s32 x011_desc(u8 *m, s32 sel);
s32 x011_input(u8 *m, s32 *sel, s32 *changed, s32 max, s32 mode);
void x011_label(u8 *m, u32 w1, u32 w2, s32 sel);
s32 x011_level_pick(u32 w1, u8 *m, s32 sel, u32 cb);
void x011_icon_spin(u8 *m, s32 sel, s32 mode);
void x011_icon_focus(u8 *m, s32 sel, s32 keep);
void x011_icons_relink(u32 *w, u8 **icons, s32 sel);
void x011_levels(u32 w, u8 *m, s32 n, s32 idx);
void x011_blink(u8 *m, s32 n, s32 mode);
void x011_layout(u8 *m);
s32 x011_icon_cmds(u8 *m);
void x011_spell_mp(u32 w, s32 unused, s32 idx, s32 lvl);
u8 *x011_compose(const u8 *a, const u8 *b, s32 mode);
void x011_icons_build(u8 *m);
void x011_broken_mark(u8 *buf, s32 item);
s32 x011_slide_step(u8 *m, u32 w2, u32 w1, s32 mode);
void x011_place(u8 *m, u32 w2, u32 w1, s32 mode);
s32 x011_menu_open(u8 *m);
s32 x011_icon_menu(u8 *m, s32 sel, u32 cb);
s32 x011_level_marks(u8 *m);
s32 x011_status(s32 unit, s32 side);
void x011_snapshot(s32 unit, s32 side);
s32 x011_name_width(s32 side);
s32 x011_gauge_len(s32 side);
s32 x011_status_list(s32 unit, s8 *out, s32 mode);
s32 x011_bar_label(u32 win, s32 *rec, s32 which);
s32 x011_name_plate(u32 win, s32 *rec, const u8 *img, s32 side);
s32 x011_gauge_colors(s32 *a, s32 *b, s32 k);
void x011_gauge(u32 win, s32 *rec, s32 cur, s32 max, const u8 *img, s32 mode);
void x011_readout(s32 side);
s32 x011_status_icons(s32 side);
s32 x011_name_arg(s32 unit, s32 mode);
s32 x011_image_out(u32 win, s32 *rec, u32 src, s32 flags, s32 scale);
s32 x011_land_open(s32 unit, s32 x, s32 y);
s32 x011_question(s32 mode, s32 pos);
s32 x011_question_input(void);
s32 x011_cmd_set(u32 win, u8 *c, s32 handle, s32 layout, s32 w, s32 h, u32 src, s32 flags, s32 scale);
void x011_land_close(void);
s32 x011_enabled(u8 *m, s32 k);

/* ---- the icon menus ------------------------------------------------------------------------------------------- */

/* export 16: an icon menu (the menu record m, the icon to start on, a function called with each icon shown): two
 * windows (+0xBC.. the label's, +0xB4.. the icons'; kind 1 keeps the label window's and the level marks' first
 * words), the icons slid in from the middle, then each frame the chosen icon pulses; a change shows the description
 * (kinds other than 0), the label and calls the function; confirm or cancel (-1) slides them back. The spell menu
 * (kind 1) then picks the level (+0xE0; a cancel slides back in). GS +0xFE off (description shown) opens the
 * description window at the start. Returns the icon, -1 cancelled or no window */
ORIG(0x06068144) s32 x011_icon_menu(u8 *m, s32 sel, u32 cb)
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
    if (M_W(m, 0xDC)) x011_desc(m, sel);
    for (;;) {
        if (st) st = x011_slide(m, (u32)w2, (u32)w1, st);
        if (M_W(m, 0xDC) == 1 && sel != -1 && st == -1) {
            k = x011_level_pick((u32)w1, m, sel, cb);
            M_W(m, 0xE0) = k;
            st = -1;
            if (k == -1) {
                st = 2;
                changed = 1;
            }
        }
        if (st == -1) break;
        if (!st) {
            x011_icon_spin(m, sel, 0);
            if (changed) {
                x011_icon_focus(m, sel, 0);
                if (M_W(m, 0xDC)) x011_desc(m, sel);
                x011_label(m, (u32)w1, (u32)w2, sel);
                if (cb) CALLF(cb, void, (s32))(sel);
                changed = 0;
            }
#if OPT_DOUBLE_PRESS_SELECT
            if (dp_hit(PAD_EDGE, VBLANKS, &dp_stamp, &dp_last, sel)) {
                s1st_sound(0x201);
                st = 1;
            } else
#endif
            if (x011_input(m, &sel, &changed, 0, 0) == 1) st = 1;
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
ORIG(0x0606841C) void x011_label(u8 *m, u32 w1, u32 w2, s32 sel)
{
    x003_export6(w1);
    x003_style_reset();
    switch (M_W(m, 0xDC)) {
    case 0:
        x003_text_at(M_W(m, 0xF4 + 4 * sel), w1, 2, 0);
        break;
    case 1:
        x011_levels(w1, m, SPELL_LVL(sel), sel);
        x011_spell_mp(w1, M_W(m, 0x104), sel, 0);
        break;
    case 2:
    case 3:
        x003_text_at((ENTRIES[sel] & ITEM_ID_MASK) + BANK_ITEM_NAME_MSG, w1, 0, 0);
        break;
    }
    x011_icons_relink((u32 *)w2, (u8 **)m, sel);
}

/* the pad in a menu: cancel (GS +0x106) sets -1 and confirm (+0x104) ends it (1, sound 0x201); +0x10E toggles the
 * description window (kinds other than 0; GS +0xFE remembers it); mode 0 moves to the icon of the direction pressed
 * (up 0, down 3, right 2, left 1; not to an empty one, 0x060694D4), mode 1 steps a count (right up to max, left down to
 * 1); other modes only the buttons. Returns 1 when the menu ends, else 0 */
ORIG(0x060684F8) s32 x011_input(u8 *m, s32 *sel, s32 *changed, s32 max, s32 mode)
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
            if (x011_enabled(m, 0) != -1) {
                *sel = 0;
                *changed = 1;
                LAST_DIR = 0;
            }
        }
        if (PAD_REPEAT & 0x2000) {
            s1st_sound(0x200);
            if (x011_enabled(m, 3) != -1) {
                *sel = 3;
                *changed = 1;
                LAST_DIR = 3;
            }
        }
    }
    if (PAD_REPEAT & 0x8000) {
        s1st_sound(0x200);
        if (x011_enabled(m, 2) != -1) {
            if (!mode) *sel = 2;
            LAST_DIR = 2;
        }
        if (mode == 1 && *sel < max) *sel += 1;
        *changed = 1;
    }
    if (PAD_REPEAT & 0x4000) {
        s1st_sound(0x200);
        if (x011_enabled(m, 1) != -1) {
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
ORIG(0x060686E0) s32 x011_level_pick(u32 w1, u8 *m, s32 sel, u32 cb)
{
    s32 lvl, changed = 1, mode = 1, h;
    lvl = SPELL_LVL(sel);
    x011_icon_focus(m, sel, 1);
    h = x003_export32(w1, 1, 0x8000, 0, 0);
    x003_export33(h, -96, 0, 6);
    x003_export33(h, -60, 8, 6);
    for (;;) {
        if (*(s32 *)(M_ICON(m, sel) + 12) <= 0x14FFE) x011_icon_spin(m, sel, 1);
        x011_blink(m, lvl, mode);
        mode = 0;
        if (changed) {
            x011_blink(m, lvl, 1);
            x011_desc(m, sel);
            x003_export6(w1);
            x003_style_reset();
            x011_levels(w1, m, lvl, sel);
            x011_spell_mp(w1, M_W(m, 0x104), sel, lvl);
            if (cb) CALLF(cb, void, (s32))((lvl << 8) + sel);
            changed = 0;
        }
        s1st_frame_wait(1);
        if (x011_input(m, &lvl, &changed, SPELL_LVL(sel), 1)) break;
    }
    x011_blink(m, lvl, 1);
    s1st_frame_wait(1);
    x003_export34(h);
    return lvl;
}

/* the chosen icon pulses: mode 0 between 0x10000 and 0x15000 (+12, 0x1000 a frame), mode 1 held at 0x15000;
 * every 9th call its blink phase (+0xE4) turns and its colour (+24) follows (+64 or +80 by the phase) */
ORIG(0x0606884C) void x011_icon_spin(u8 *m, s32 sel, s32 mode)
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
ORIG(0x06068960) void x011_icon_focus(u8 *m, s32 sel, s32 keep)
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
ORIG(0x060689C0) void x011_icons_relink(u32 *w, u8 **icons, s32 sel)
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
ORIG(0x06068A38) void x011_levels(u32 w, u8 *m, s32 n, s32 idx)
{
    s32 cnt = SPELL_LVL(idx), k;
    for (k = 0; k < cnt; k++) {
        *(s16 *)(M_LVL(m, k) + 24) = (k < n ? M_W(m, 108) : M_W(m, 112)) >> 3;
        x003_cmd_link(w, M_LVL(m, k), 2);
    }
}

/* the first n level marks blink (+24 from +108; mode 1 restarts the timer at 12). As the original, both of the
 * timer's next limits test the same colour, so it ends at 2; with n 0 the test reads address 8 */
ORIG(0x06068AA8) void x011_blink(u8 *m, s32 n, s32 mode)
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
ORIG(0x06068B60) s32 x011_menu_open(u8 *m)
{
    x011_layout(m);
    x011_icons_build(m);
    return x011_icon_cmds(m) == -1 ? -1 : 0;
}

/* a menu's layout by its kind: blink phases cleared, the icons' x and y (0x0606BF6C, 0x0606BFAC), the windows'
 * ten words (0x0606BFEC) */
ORIG(0x06068B90) void x011_layout(u8 *m)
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
ORIG(0x06068CB8) s32 x011_icon_cmds(u8 *m)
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
ORIG(0x06068D78) s32 x011_level_marks(u8 *m)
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

/* a pad word's edges (0x0606F1A8: +0 the last, +2 this one, +4 newly pressed). Nothing in X011 refers to it (calls
 * captured at this address came from X021, the field's menus at the same base) */
ORIG(0x06068E78) void x011_pad_edges(s32 v)
{
    u16 *p = PAD3;
    p[1] = (u16)v;
    p[2] = (p[0] ^ (u16)v) & (u16)v;
    p[0] = (u16)v;
}

/* the spell entry idx's name (0x4D2 + spell) and its MP at level lvl (0: the entry's) in window w: "MP" at x 74 and
 * the cost (row byte 6 + 4 (level - 1)) right-aligned at 72 or 76. The second argument is unused */
ORIG(0x06068E9C) void x011_spell_mp(u32 w, s32 unused, s32 idx, s32 lvl)
{
    s32 spell = SPELL_ID(idx), mp, x;
    if (!lvl) lvl = SPELL_LVL(idx);
    mp = x002_spell_row((s16)spell)[(lvl - 1) * 4 + 6];
    x = mp > 9 ? 72 : 76;
    x003_text_at(SPELL_MENU_NAME_MSG(spell), w, 0, 0);
    x003_string(0x06068E98, w, 74, 0);
    x003_number(mp, 0, w, x, 14);
}

/* export 15: a 24 x 24 icon composed into 0x0606F1B0 (data word 7): mode 0 b over a (b's 0 bytes transparent), 1 a
 * alone, others nothing */
ORIG(0x06068F38) u8 *x011_compose(const u8 *a, const u8 *b, s32 mode)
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
ORIG(0x06068F9C) void x011_icons_build(u8 *m)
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
                    buf = x011_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 0);
                } else
                    buf = x011_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 1);
                PC_ICON_TEX(buf, M_W(m, 0xC4), M_W(m, 0xC8));
                *t = s1st_handle_layout(*h, M_W(m, 0xC4), M_W(m, 0xC8), 2, (u32)buf, 64);
                break;
            case 2:
            case 3:
                id = ENTRIES[k] & ITEM_ID_MASK;
                if (id) {
                    if (id < 0) id = 0;
                    s1st_decompress(ITEM_ICONS[id] + 0x2D0000, 0x060BE480);
                    buf = x011_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 0);
                    x011_broken_mark(buf, (s16)ENTRIES[k]);
                } else
                    buf = x011_compose((u8 *)0x060BE180, (u8 *)0x060BE480, 1);
                PC_ICON_TEX(buf, M_W(m, 0xC4), M_W(m, 0xC8));
                *t = s1st_handle_layout(*h, M_W(m, 0xC4), M_W(m, 0xC8), 2, (u32)buf, 64);
                break;
            }
        }
}

/* the menus' slide: state 1 the icons home then 4, 2 in the middle then 3; 3 sliding out (0 when there), 4 sliding
 * in (-1 when there); others 0 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x06069130) s32 x011_slide(u8 *m, u32 w2, u32 w1, s32 st)
{
    s32 r;
    switch (st) {
    case 1:
        x011_place(m, w2, w1, 0);
        return 4;
    case 2:
        x011_place(m, w2, w1, 1);
        return 3;
    case 3:
        return x011_slide_step(m, w2, w1, 0) ? 0 : 3;
    case 4:
        r = x011_slide_step(m, w2, w1, 1);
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
ORIG(0x06069194) s32 x011_slide_step(u8 *m, u32 w2, u32 w1, s32 mode)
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
ORIG(0x06069300) void x011_place(u8 *m, u32 w2, u32 w1, s32 mode)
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
ORIG(0x06069360) s32 x011_desc(u8 *m, s32 sel)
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
ORIG(0x060694D4) s32 x011_enabled(u8 *m, s32 k)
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
 * (decompressed to 0x0606EC58, +64) laid over the icon's lower right (row 16, column 16) */
ORIG(0x06069544) void x011_broken_mark(u8 *buf, s32 item)
{
    u8 *src = (u8 *)0x0606EC58, *d;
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

/* the 8 icon handles of a menu freed (+32..+60) */
#define FREE_ICONS(m)                                                                                                 \
    for (row = 0; row <= 1; row++)                                                                                   \
        for (i = 0; i <= 3; i++) s1st_text_free(M_W(m, 32 + 16 * row + 4 * i))

/* export 18: the battle command menu (the record 0x0606F440; attack, magic, item, special: messages 0x4E-0x51,
 * images 0x0606C1D8) starting on icon start. A special 1-4 (the 4th from the sheet's start) puts its icon from
 * 0x0606CA22 (0x300 bytes a row) and message 0x51 + special in the fourth place. The first argument is unused.
 * Returns the icon, -1 cancelled */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests",
                        "no-tree-loop-distribute-patterns")))
ORIG(0x060695AC) s32 x011_battle_menu(s32 unit, s32 start, s32 special, u32 cb)
{
    u8 *m = (u8 *)0x0606F440, *src;
    s32 k = (s8)special, i, row, r;
    PAD3[0] = 0;
    if (k) {
        src = (u8 *)0x060BE000;
        s1st_decompress(0x0606CA22, 0x060BE000);
        if (k != 4) src += k * 3 << 8;
        for (i = 0; i <= 0x2FF; i++) ((u8 *)0x060B9000)[i] = src[i];
        src = (u8 *)0x060BEC00;
        if (k != 4) src += k * 3 << 8;
        for (i = 0; i <= 0x2FF; i++) ((u8 *)0x060B9300)[i] = src[i];
    }
    s1st_decompress(0x0606C1D8, 0x060BE000);
    if (k) {
        for (i = 0; i <= 0x2FF; i++) ((u8 *)0x060BE900)[i] = ((u8 *)0x060B9000)[i];
        for (i = 0; i <= 0x2FF; i++) ((u8 *)0x060BF500)[i] = ((u8 *)0x060B9300)[i];
    }
    M_W(m, 0xDC) = 0;
    if (k < 0) k = 0;
    if (k > 4) k = 4;
    for (i = 0; i <= 3; i++) M_W(m, 0xF4 + 4 * i) = 0x4E + i;
    for (row = 0, r = 0; row <= 1; row++)
        for (i = 0; i <= 3; i++) M_W(m, 0x74 + 16 * row + 4 * i) = r++;
    switch (k) {
    case 1:
        M_W(m, 0x100) = 0x52;
        break;
    case 2:
        M_W(m, 0x100) = 0x53;
        break;
    case 3:
        M_W(m, 0x100) = 0x54;
        break;
    case 4:
        M_W(m, 0x100) = 0x55;
        break;
    }
    x011_menu_open(m);
    r = x011_icon_menu(m, start, cb);
    s1st_frame_wait(1);
    FREE_ICONS(m);
    return r;
}

/* export 8: one of a unit's spells picked (the record 0x0606F660, kind 1): the spells without row byte 3 (+0x24 byte
 * pairs: spell, level) as entries, the level marks (0x0606E2A0) and frame (0x0606D9CA) images; the level picked into
 * *lvl. Returns the entry, -1 cancelled */
ORIG(0x06069790) s32 x011_spell_pick(s32 unit, s32 *lvl, u32 cb)
{
    u8 *m = (u8 *)0x0606F660;
    s32 i, n = 0, spell, r, row;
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
    s1st_decompress(0x0606E2A0, 0x060BE000);
    s1st_decompress(0x0606D9CA, 0x060BE180);
    M_W(m, 0x104) = unit;
    M_W(m, 0xDC) = 1;
    x011_menu_open(m);
    x011_level_marks(m);
    r = x011_icon_menu(m, 0, cb);
    s1st_frame_wait(1);
    for (row = 0; row <= 1; row++) {
        for (i = 0; i <= 3; i++) s1st_text_free(M_W(m, 32 + 16 * row + 4 * i));
        s1st_text_free(M_W(m, 96 + 4 * row));
    }
    *lvl = M_W(m, 0xE0);
    return r;
}

/* export 9: one of a unit's items picked (the record 0x0606F550, kind 2; the description window at y, 0: 0xA0):
 * starting on the first, or on the fourth when only that one is there; no items: message 0x953 and -1. Returns the
 * slot, -1 cancelled */
ORIG(0x060698D8) s32 x011_item_pick(s32 unit, u32 cb, s32 y)
{
    u8 *m = (u8 *)0x0606F550;
    s32 start = 0, i, r, row;
    if (!*(s16 *)(x002_record(unit) + 48)) {
        start = 3;
        if (!*(s16 *)(x002_record(unit) + 54)) {
            x003_say(0x953, 0xA0, 0x8C, 1);
            return -1;
        }
    }
    for (i = 0; i <= 3; i++) ENTRIES[i] = *(s16 *)(x002_record(unit) + 48 + 2 * i);
    M_W(m, 0x108) = y ? y : 0xA0;
    s1st_decompress(0x0606D9CA, 0x060BE180);
    M_W(m, 0x104) = unit;
    M_W(m, 0xDC) = 2;
    x011_menu_open(m);
    r = x011_icon_menu(m, start, cb);
    s1st_frame_wait(1);
    FREE_ICONS(m);
    return r;
}

/* export 21: the battle map's menu (the record 0x0606F7B0; messages 0x46-0x49, images 0x0606DA14). Returns the icon,
 * -1 closed */
ORIG(0x060699E8) s32 x011_map_menu(void)
{
    u8 *m = (u8 *)0x0606F7B0;
    s32 i, r, row, v;
    MSG_STATE = 0;
    s1st_decompress(0x0606DA14, 0x060BE000);
    M_W(m, 0xDC) = 0;
    for (i = 0; i <= 3; i++) M_W(m, 0xF4 + 4 * i) = 0x46 + i;
    for (row = 0, v = 32; row <= 1; row++)
        for (i = 0; i <= 3; i++) M_W(m, 0x74 + 16 * row + 4 * i) = v++;
    x011_menu_open(m);
    r = x011_icon_menu(m, 0, 0);
    s1st_frame_wait(1);
    FREE_ICONS(m);
    return r;
}

/* export 23: a test of the status windows: characters 0 and 1 given HP 20/30 and 16/20, MP 20/120 and 110/120, both
 * windows shown, a debug print, then frames forever */
ORIG(0x06069ACC) void x011_status_test(void)
{
    *(s16 *)(x002_record(0) + 0x82) = 20;
    *(s16 *)(x002_record(0) + 16) = 30;
    *(s16 *)(x002_record(1) + 0x82) = 16;
    *(s16 *)(x002_record(1) + 16) = 20;
    x002_record(0)[0x84] = 20;
    x002_record(0)[18] = 120;
    x002_record(1)[0x84] = 110;
    x002_record(1)[18] = 120;
    x011_status(0, 0);
    x011_status(1, 1);
    s1st_debug_print(0x06069AC4, 0, 22);
    for (;;) s1st_frame_wait(1);
}

/* ---- the status windows --------------------------------------------------------------------------------------- */

/* export 19: a unit's status window on side 0 (top right, with the land effect window) or 1 (bottom left): the
 * snapshot (0x06069F80), the side's colour (+0x104: sides 0, 7, 8 0, 9 2, 6 3, others 1), as wide as the name or the
 * gauges (and the status icons, 9 each and 6), the HP and MP labels (0x0606C090) and gauges (when there is a maximum),
 * the name plate (0x0606EBD0), the readout and the icons. Returns 0 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests",
                        "no-tree-loop-distribute-patterns")))
ORIG(0x06069B60) s32 x011_status(s32 unit, s32 side)
{
    s8 icons[4];
    u8 *S, *r;
    s32 sd = (s8)side, n = 0, k, dx = 0;
    s16 w, w2;
    icons[0] = 0;
    icons[1] = 0;
    icons[2] = 0;
    if (sd < 0) sd = 0;
    if (sd > 1) sd = 1;
    if (unit < 0) unit = 0;
    S = SIDE(sd);
    S[0x103] = 0;
    r = x002_record(unit);
    if (unit <= 59 && !r[0x97])
        S[0x103] = 0;
    else
        S[0x103] = 1;
    switch (r[0x97]) {
    case 0:
    case 7:
    case 8:
        S[0x104] = 0;
        break;
    case 6:
        S[0x104] = 3;
        break;
    case 9:
        S[0x104] = 2;
        break;
    default:
        S[0x104] = 1;
    }
    for (k = 0; k <= 0xFF; k = (s16)(k + 1)) ((u8 *)0x0606F8D0)[k] = 0;
    x011_snapshot(unit, sd);
    w = x011_name_width(sd);
    w2 = x011_gauge_len(sd);
    *(s16 *)(S + 0xE4) = w;
    *(s16 *)(S + 0xE6) = w2;
    x011_status_list(unit, icons, 0);
    for (k = 0; k <= 2; k++)
        if (icons[k]) n++;
    if (n > 0) w = w + 6 + n * 9;
    if (w < w2) w = w2;
    *(s16 *)(S + 0xE4) = w;
    *(s16 *)(S + 0xE6) = w;
    if (sd == 0) {
        dx = -14;
        *(u32 *)S = x003_window_new(WIDE_RIGHT(0x126 - w / 2), 39, w, 34, 0);     /* (W1: the PC's out by its pad) */
    } else if (sd == 1) {
        dx = 14;
        *(u32 *)S = x003_window_new(WIDE_LEFT(w / 2 + 10), 0xC9, w, 34, 0);
    }
    s1st_decompress(0x0606C090, 0x060BAD00);
    x011_bar_label(*(u32 *)S, (s32 *)(S + 0x3C), 0);
    x011_bar_label(*(u32 *)S, (s32 *)(S + 0x58), 1);
    s1st_decompress(0x0606EBD0, 0x060BE480);
    HPD_CRAM();
    HPD_X011_TABLE((u8 *)0x060BE480);
    x011_name_plate(*(u32 *)S, (s32 *)(S + 0x74), (u8 *)0x060BE480, sd);
    if (*(s16 *)(S + 0xEC) > 0) {
        x011_gauge_colors((s32 *)0x0606F8C0, (s32 *)0x0606FBE0, (s8)S[0x101]);
        x011_gauge(*(u32 *)S, (s32 *)(S + 4), (s8)*(s16 *)(S + 0xE8), (s8)*(s16 *)(S + 0xEC), (u8 *)0x060BE480, 0);
    }
    if (S[0xEE]) {
        x011_gauge_colors((s32 *)0x0606F8C0, (s32 *)0x0606FBE0, (s8)S[0x102]);
        x011_gauge(*(u32 *)S, (s32 *)(S + 0x20), (s8)S[0xEA], (s8)S[0xEE], (u8 *)0x060BE480, 1);
    }
    x011_readout(sd);
    x011_status_icons(sd);
    if (sd == 0) x011_land_open(unit, WIDE_RIGHT(dx + 0x134 - w - 27), 39);
    return 0;
}

/* export 20: a side's status window closed: the window, a frame, the gauges' handles (when shown), the icons', labels'
 * and plate's; side 0 also the land effect window. Returns 0 */
ORIG(0x06069EDC) s32 x011_status_close(s32 side)
{
    s32 sd = (s8)side;
    u8 *S = SIDE(sd);
    x003_window_close_se(*(u32 *)S);
    s1st_frame_wait(1);
    if (*(s16 *)(S + 0xEC) > 0) s1st_text_free(*(s32 *)(S + 8));
    if (S[0xEE]) s1st_text_free(*(s32 *)(S + 36));
    s1st_text_free(*(s32 *)(S + 0x94));
    s1st_text_free(*(s32 *)(S + 0xB0));
    s1st_text_free(*(s32 *)(S + 0xCC));
    s1st_text_free(*(s32 *)(S + 64));
    s1st_text_free(*(s32 *)(S + 92));
    s1st_text_free(*(s32 *)(S + 120));
    if (!sd) x011_land_close();
    return 0;
}

/* a unit's numbers taken for a side's window (record +0x82 HP, +16 max HP, +0x84 MP, +18 max MP, +19 the level; kept
 * as they are at +0xF0..), the hundreds counted (0-5 each), then the shown values cut to 0-99: HP of 100-599 by its
 * hundreds, above 599 99, max HP 99 at most and HP no more than it; MP the same (unsigned) */
ORIG(0x06069F80) void x011_snapshot(s32 unit, s32 side)
{
    u8 *S = SIDE((s8)side);
    s16 *hp = (s16 *)(S + 0xE8), *hpmax = (s16 *)(S + 0xEC);
    u8 *mp = S + 0xEA, *mpmax = S + 0xEE;
    *hp = *(s16 *)(x002_record(unit) + 0x82);
    *hpmax = *(s16 *)(x002_record(unit) + 16);
    *mp = x002_record(unit)[0x84];
    *mpmax = x002_record(unit)[18];
    *(s32 *)(S + 0xFC) = unit;
    S[0x100] = x002_record(unit)[19];
    *(s16 *)(S + 0xF0) = *hp;
    *(s16 *)(S + 0xF4) = *hpmax;
    if (HPD_ENEMY(x002_record(unit))) *(s16 *)(S + 0xF0) = *(s16 *)(S + 0xF4) = 0x7FFF;   /* Hidden HP: x011_readout prints them as ??? */
    S[0xF2] = *mp;
    S[0xF6] = *mpmax;
    if ((s16)(*hp / 100) >= 0) S[0x101] = 0;
    if ((s16)(*hp / 100) > 0) S[0x101] = 1;
    if ((s16)(*hp / 100) > 1) S[0x101] = 2;
    if ((s16)(*hp / 100) > 2) S[0x101] = 3;
    if ((s16)(*hp / 100) > 3) S[0x101] = 4;
    if ((s16)(*hp / 100) > 4) S[0x101] = 5;
    S[0x102] = 0;
    if ((u8)(*mp / 100)) S[0x102] = 1;
    if ((u8)(*mp / 100) > 1) S[0x102] = 2;
    if ((u8)(*mp / 100) > 2) S[0x102] = 3;
    if ((u8)(*mp / 100) > 3) S[0x102] = 4;
    if ((u8)(*mp / 100) > 4) S[0x102] = 5;
#if OPT_SHOW_HIGH_HP
    /* the bands 6-9 (600-999) and the over band above 999 (hp_display.h) */
    if (*hp > 599) S[0x101] = HPD_TIER(*hp, (s16)(*hp / 100));
#endif
    if (*hp < 0) *hp = 0;
    if ((u16)(*hp - 100) <= HPD_CAP - 100) *hp = *hp - *hp / 100 * 100;
    if (*hp > HPD_CAP) *hp = 99;
    if (*hpmax > 99) *hpmax = 99;
    if (*hp > *hpmax) *hp = *hpmax;
    if (*mp > 99) *mp = *mp - *mp / 100 * 100;
    if (*mpmax > 99) *mpmax = 99;
    if (*mp > *mpmax) *mp = *mpmax;
}

/* a side's window text: the name (message 0x137 with the unit as argument) at x 1, for characters (+0x103 0) also the
 * class (0x19F + class), "L" and the level (2 digits); "/" between HP and MP and their maximums at the right (+0xE4;
 * "???" for values above 599, Show High HP 9,999) */
ORIG(0x0606A29C) void x011_readout(s32 side)
{
    s32 sd = (s8)side, w = 0, cw = 0, x, k;
    u8 *S;
    if (sd < 0) sd = 0;
    if (sd > 1) sd = 1;
    S = SIDE(sd);
    x003_export6(*(u32 *)S);
    x003_style_reset();
#if OPT_HIDDEN_HP
    if (S[0x103] <= 1) {                    /* the two kinds' shared name call (the first kind's discarded x002_record call is gone; its class text follows for kind 0): Hidden HP's bytes for the Bestiary's room */
        x011_name_arg(*(s32 *)(S + 0xFC), 0);
        w = x003_msg_width(0x137);
        x011_name_arg(*(s32 *)(S + 0xFC), 0);
        x003_text_at(0x137, *(u32 *)S, 1, 0);
        if (S[0x103] == 0) {
            k = MON_CLASS_MSG(MON_ID(x002_record(*(s32 *)(S + 0xFC))));
            cw = x003_msg_width(k);
            x003_text_at(k, *(u32 *)S, w + 9, 0);
            x = (s16)(cw + w + 12);
            x003_string(0x0606A290, *(u32 *)S, x + 6, 0);
            x003_number((s8)S[0x100], TRV(X011_LEVEL_DIGITS), *(u32 *)S, (s8)S[0x100] > 9 ? x + 10 : x, 0);   /* 3 digits in the translation */
        }
    }
#else
    if (S[0x103] == 1) {
        x002_record(*(s32 *)(S + 0xFC));      /* (a call whose result the original ignores) */
        x011_name_arg(*(s32 *)(S + 0xFC), 0);
        w = x003_msg_width(0x137);
        x011_name_arg(*(s32 *)(S + 0xFC), 0);
        x003_text_at(0x137, *(u32 *)S, 1, 0);
    }
    if (S[0x103] == 0) {
        x011_name_arg(*(s32 *)(S + 0xFC), 0);
        w = x003_msg_width(0x137);
        x011_name_arg(*(s32 *)(S + 0xFC), 0);
        x003_text_at(0x137, *(u32 *)S, 1, 0);
        k = MON_CLASS_MSG(MON_ID(x002_record(*(s32 *)(S + 0xFC))));
        cw = x003_msg_width(k);
        x003_text_at(k, *(u32 *)S, w + 9, 0);
    }
    x = (s16)(cw + w + 12);
    if (S[0x103] == 0) {
        x003_string(0x0606A290, *(u32 *)S, x + 6, 0);
        x003_number((s8)S[0x100], TRV(X011_LEVEL_DIGITS), *(u32 *)S, (s8)S[0x100] > 9 ? x + 10 : x, 0);   /* 3 digits in the translation */
    }
#endif
    S = SIDE(sd);
    x003_string2(0x0606A294, *(u32 *)S, *(s16 *)(S + 0xE4) - 37, 16);
    x003_string2(0x0606A294, *(u32 *)S, *(s16 *)(S + 0xE4) - 37, 24);
    if (*(s16 *)(S + 0xF0) > HPD_MAX)
        x003_string2(0x0606A298, *(u32 *)S, *(s16 *)(S + 0xE4) - 62, 15);
    else
        x003_number2(*(s16 *)(S + 0xF0), 3, *(u32 *)S, *(s16 *)(S + 0xE4) - 70, 15);
    if (*(s16 *)(S + 0xF4) > HPD_MAX)
        x003_string2(0x0606A298, *(u32 *)S, *(s16 *)(S + 0xE4) - 27, 15);
    else
        x003_number2(*(s16 *)(S + 0xF4), 3, *(u32 *)S, *(s16 *)(S + 0xE4) - 35, 15);
#if OPT_HIDDEN_HP
    if (S[0x104] == 1) {                    /* Hidden HP: an enemy (the plate colour 1 = sides 1-5; x011_status_open): its MP pair as ???; its HP pair was made 32,767 */
        x003_string2(0x0606A298, *(u32 *)S, *(s16 *)(S + 0xE4) - 62, 24);
        x003_string2(0x0606A298, *(u32 *)S, *(s16 *)(S + 0xE4) - 27, 24);
        return;
    }
#endif
    x003_number2(S[0xF2], 3, *(u32 *)S, *(s16 *)(S + 0xE4) - 70, 24);
    x003_number2(S[0xF6], 3, *(u32 *)S, *(s16 *)(S + 0xE4) - 35, 24);
}

/* a side's gauges' width: the larger maximum (HP or MP), 0-99, + 87, at least 90 */
ORIG(0x0606A4FC) s32 x011_gauge_len(s32 side)
{
    s32 sd = (s8)side, v;
    u8 *S;
    if (sd < 0) sd = 0;
    if (sd > 1) sd = 1;
    S = SIDE(sd);
    v = *(s16 *)(S + 0xEC);
    if (v < S[0xEE]) v = S[0xEE];
    v = (s16)v;
    if (v < 0) v = 0;
    if (v > 99) v = 99;
    v = (s16)(v + 87);
    if (v < 90) v = 90;
    return (s16)v;
}

/* a side's text width: the name's (message 0x137), for characters also the class's; + 10 (other units), + 52 (a
 * level above 9) or + 42 */
ORIG(0x0606A550) s32 x011_name_width(s32 side)
{
    s32 sd = (s8)side;
    u8 *S;
    s16 a = 0, b = 0, w;
    if (sd < 0) sd = 0;
    if (sd > 1) sd = 1;
    S = SIDE(sd);
    if (S[0x103] == 1) {
        x002_record(*(s32 *)(S + 0xFC));
        x011_name_arg(*(s32 *)(S + 0xFC), 0);
        a = x003_msg_width(0x137);
    }
    if (S[0x103] == 0) {
        x011_name_arg(*(s32 *)(S + 0xFC), 0);
        a = x003_msg_width(0x137);
        b = x003_msg_width(MON_CLASS_MSG(MON_ID(x002_record(*(s32 *)(S + 0xFC)))));
    }
    w = a + b;
    if (S[0x103] == 1) return (s16)(w + 10);
    if (x002_record(*(s32 *)(S + 0xFC))[19] > 9) return (s16)(w + 52);
    return (s16)(w + 42);
}

/* the message parameters cleared and a unit set as argument (mode 0: kind 1, 1: kind 3, others none). Returns 0 */
ORIG(0x0606A63C) s32 x011_name_arg(s32 unit, s32 mode)
{
    x003_text_params_reset();
    if (mode == 0)
        x003_msg_arg_set(unit, 1);
    else if (mode == 1)
        x003_msg_arg_set(unit, 3);
    return 0;
}

/* a gauge drawn into 0x0606ECDC and shown (rec: w the maximum + 9 padded to 8, h 10, x w / 2 + 17, y 21 or 30 for
 * mode 1): ten rows of a frame (img +4, +34..+36) round cur filled columns (the colours 0x0606F8C0) and the empty rest
 * up to max (0x0606FBE0: none, or img + its second index) */
ORIG(0x0606A678) void x011_gauge(u32 win, s32 *rec, s32 cur, s32 max, const u8 *img, s32 mode)
{
    s32 c = (s8)cur, m = (s8)max, pad, w, row, col, n = 0;
    u32 r3, r2;
    u8 *o;
    pad = (m + 9) % 8;
    if (pad > 0) pad = 8 - pad;
    w = pad + 9 + m;
    rec[5] = w;
    rec[6] = 10;
    rec[3] = w / 2 + 17;
    rec[4] = (s8)mode ? 30 : 21;
    for (row = 0; row <= 9; row++) {
        r3 = row - 3;
        r2 = row - 2;
        for (col = 0; col < w; col++, n++) {
            o = GBUF + n;
            if (col > 4 && col < c + 5 && r3 < 4) {
                if (row == 3 || row == 6)
                    *o = img[GA(2)];
                else if ((u32)(row - 4) < 2)
                    *o = img[GA(1)];
                if (col == 5) *o = img[GA(0)];
                if (col == c + 4) *o = img[GA(2)];
            }
            if (col >= c + 5 && col < m + 5 && r3 < 4) *o = GB(0) ? img[GB(1)] : 0;
            if (col == 0 || col == m + 8) *o = r2 < 6 ? img[4] : 0;
            if (col == 1 || col == m + 7) {
                if (row == 0 || row == 9) *o = 0;
                if (row == 1 || row == 8) *o = img[4];
                if (row == 2 || row == 7) *o = img[36];
                if (r3 < 4) *o = img[35];
            }
            if (col == 2) {
                if (row == 0 || row == 9) *o = img[4];
                if (row == 1 || row == 8) *o = img[36];
                if (row == 7) *o = img[35];
                if (r2 < 5) *o = img[34];
            }
            if (col == m + 6) {
                if (row == 0 || row == 9) *o = img[4];
                if (row == 1 || row == 8) *o = img[36];
                if (r2 < 6) *o = img[35];
            }
            if (col == 3) {
                if (row == 0 || row == 9) *o = img[4];
                if (row == 1) *o = img[34];
                if (row == 2 || row == 7) *o = img[36];
                if (row == 8) *o = img[35];
                if (r3 < 4) *o = img[4];
            }
            if (col == m + 5) {
                if (row == 0 || row == 9) *o = img[4];
                if (row == 1 || row == 8) *o = img[35];
                if (r2 < 6) *o = img[36];
            }
            if (col == 4) {
                *o = img[4];
                if (row == 1) *o = img[34];
                if (r2 < 5) *o = img[4];
                if (row == 7) *o = img[36];
                if (row == 8) *o = img[35];
            }
            if (col > 4 && col < m + 5) {
                if (row == 0 || row == 9) *o = img[4];
                if (row == 1) *o = img[34];
                if (row == 8) *o = img[35];
                if (row == 2) *o = img[4];
                if (row == 7) *o = img[36];
            }
            if (col > m + 8 && col < w) *o = 0;
        }
    }
    if (OPT(DAMAGE_ESTIMATE) && !(s8)mode && rec == (s32 *)(SIDE(1) + 4))
        de_paint(GBUF, w, c, m, img, (const s32 *)0x0606F8C0, (const s32 *)0x0606FBE0);
    x011_image_out(win, rec, (u32)GBUF, 0, 0x10000);
}

/* the HP (which 0) or MP (1) label: 16 x 8 from 0x060BAD00 (+0x80 for MP) at x 8, y 21 or 30. Returns 0 */
ORIG(0x0606AA24) s32 x011_bar_label(u32 win, s32 *rec, s32 which)
{
    s32 k = (s8)which;
    if (k < 0) k = 0;
    if (k > 1) k = 1;
    rec[5] = 16;
    rec[6] = 8;
    rec[3] = 8;
    rec[4] = k ? 30 : 21;
    x011_image_out(win, rec, (k ? 0x80 : 0) + 0x060BAD00, 0, 0x10000);
    return 0;
}

/* the name plate: 7 rows as wide as the name (padded to 8) in the side's colour (img + 40, 43, 51 or 21 by +0x104:
 * the outer rows +2, then +1, +0, the middle img[0]), at x w / 2 + 2, y 10. Returns 0 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x0606AA78) s32 x011_name_plate(u32 win, s32 *rec, const u8 *img, s32 side)
{
    u8 *S = SIDE((s8)side), *d;
    s16 w, pad, row, col, o = 0;
    s32 base = 0;
    x011_name_arg(*(s32 *)(S + 0xFC), 0);
    w = x003_msg_width(0x137);
    pad = (s16)(w - w / 8 * 8);
    if (pad) pad = (s16)(8 - pad);
    switch (S[0x104]) {
    case 0:
        base = 40;
        break;
    case 1:
        base = 43;
        break;
    case 2:
        base = 51;
        break;
    case 3:
        base = 21;
        break;
    }
    for (row = 0; row <= 6; row = (s16)(row + 1))
        for (col = 0; col < w + pad; col = (s16)(col + 1), o = (s16)(o + 1)) {
            d = *(u8 **)0x0606C08C + o;
            if (row == 0 || row == 6) *d = img[base + 2];
            if (row == 1 || row == 5) *d = img[base + 1];
            if (row == 2 || row == 4) *d = img[base];
            if (row == 3) *d = img[0];
            if (col >= w) *d = 0;
        }
    rec[5] = w + pad;
    rec[6] = 7;
    rec[3] = (w + pad) / 2 + 2;
    rec[4] = 10;
    x011_image_out(win, rec, *(u32 *)0x0606C08C, 0, 0x10000);
    return 0;
}

/* a side's three status icons (rec +0x90 + 28 k: 16 x 16 at y 10, x the width - 6 - 10 k): each listed status's image
 * (0x0606B954's offsets into 0x0606E6D0, decompressed to 0x060BE000), the empty 0x0606F8D0 for the rest. Returns 0 */
ORIG(0x0606AC10) s32 x011_status_icons(s32 side)
{
    s8 icons[4];
    u8 *S;
    s32 k, x, off = 0;
    s32 *rec;
    s16 w;
    for (k = 0; k <= 2; k++) icons[k] = 0;
    S = SIDE(side);
    x011_status_list(*(s32 *)(S + 0xFC), icons, 0);
    w = *(s16 *)(S + 0xE4);
    for (k = 0, x = 6; k <= 2; k++, off += 28, x += 10) {
        rec = (s32 *)(S + 0x90 + off);
        rec[5] = 16;
        rec[6] = 16;
        rec[4] = 10;
        rec[3] = w - x;
        if (icons[k]) {
            s1st_decompress(*(u32 *)(0x0606B954 + 4 * icons[k]) + 0x0606E6D0, 0x060BE000);
            x011_image_out(*(u32 *)S, rec, 0x060BE000, 0, 0x10000);
        } else
            x011_image_out(*(u32 *)S, rec, 0x0606F8D0, 0, 0x10000);
    }
    return 0;
}

/* export 22: a unit's statuses as icon numbers into out (3 at most): asleep (+0x9E) 1, or the first of +0xA2 5,
 * +0xA4 7, +0x9F 2, +0xA8 9, +0xA9 10; then cursed (+0xA6 bit 0) 8, poisoned (+0xA3) 6, +0xA1 4, +0xA0 3. Mode 1 stops
 * at the first and returns 1; else returns 0 */
#define ADD_ICON(v)                                                                                                   \
    do {                                                                                                              \
        out[n] = (v);                                                                                                 \
        n++;                                                                                                          \
        if (mode == 1) return 1;                                                                                      \
    } while (0)
ORIG(0x0606AD28) s32 x011_status_list(s32 unit, s8 *out, s32 mode)
{
    u8 *r = x002_record(unit);
    s32 n = 0;
    if ((s8)r[0x9E] > 0) ADD_ICON(1);
    if ((s8)r[0xA2] > 0 && !*out) ADD_ICON(5);
    if ((s8)r[0xA4] > 0 && !*out) ADD_ICON(7);
    if ((s8)r[0x9F] > 0 && !*out) ADD_ICON(2);
    if ((s8)r[0xA8] > 0 && !*out) ADD_ICON(9);
    if ((s8)r[0xA9] > 0 && !*out) ADD_ICON(10);
    if ((r[0xA6] & 1) && n <= 2) ADD_ICON(8);
    if ((s8)r[0xA3] > 0 && n <= 2) ADD_ICON(6);
    if ((s8)r[0xA1] > 0 && n <= 2) ADD_ICON(4);
    if ((s8)r[0xA0] > 0 && n <= 2) ADD_ICON(3);
    return 0;
}

/* a gauge's colour indices by its hundreds k (full a, empty b): 0 {1, 2, 3} / none, 1-5 {0x30 + 3 (k - 1), ..} over
 * the last band; k < 0 clears both and returns -1 */
__attribute__((optimize("no-jump-tables", "no-tree-switch-conversion", "no-bit-tests")))
ORIG(0x0606AE7C) s32 x011_gauge_colors(s32 *a, s32 *b, s32 k)
{
    s32 i;
    if (k < 0) {
        for (i = 0; i <= 2; i++) {
            *a++ = 0;
            *b++ = 0;
        }
        return -1;
    }
    switch (k) {
    case 0:
        a[0] = 1;
        a[1] = 2;
        a[2] = 3;
        b[0] = 0;
        b[1] = 0;
        b[2] = 0;
        break;
    case 1:
        a[0] = 0x30;
        a[1] = 0x31;
        a[2] = 0x32;
        b[0] = 1;
        b[1] = 2;
        b[2] = 3;
        break;
    case 2:
        a[0] = 0x33;
        a[1] = 0x34;
        a[2] = 0x35;
        b[0] = 0x30;
        b[1] = 0x31;
        b[2] = 0x32;
        break;
    case 3:
        a[0] = 0x36;
        a[1] = 0x37;
        a[2] = 0x38;
        b[0] = 0x33;
        b[1] = 0x34;
        b[2] = 0x35;
        break;
    case 4:
        a[0] = 0x39;
        a[1] = 0x3A;
        a[2] = 0x3B;
        b[0] = 0x36;
        b[1] = 0x37;
        b[2] = 0x38;
        break;
#if OPT_SHOW_HIGH_HP
    case 5:
    case 6:
    case 7:
    case 8:                             /* bands 5-8 (orange, purple, teal, white): indices 0x40 + 3 (k - 5), the band below's as the empty part (hp_display.h) */
        for (i = 0; i <= 2; i++) {
            a[i] = 0x40 + 3 * (k - 5) + i;
            b[i] = (k == 5 ? 0x39 : 0x40 + 3 * (k - 6)) + i;
        }
        break;
    case 9:                             /* band 9 = grey, the original band 5's indices; the empty part is band 8's */
        for (i = 0; i <= 2; i++) {
            a[i] = 0x3C + i;
            b[i] = 0x49 + i;
        }
        break;
#else
    case 5:
        a[0] = 0x3C;
        a[1] = 0x3D;
        a[2] = 0x3E;
        b[0] = 0x39;
        b[1] = 0x3A;
        b[2] = 0x3B;
        break;
#endif
    }
    return 0;
}

/* an image shown in a window: a handle laid out (rec w, h; 2, src, 64) and a sprite command (x, y, scale (0: 0x10000),
 * 2, 0xA0, 0x2000 | flags, size, colour) linked in. -1 when X003 has no command free, else 0 */
ORIG(0x0606B6A4) s32 x011_image_out(u32 win, s32 *rec, u32 src, s32 flags, s32 scale)
{
    u8 *c;
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    rec[0] = (s32)x003_cmd_new();
    if (!rec[0]) return -1;
    c = (u8 *)rec[0];
    *(s16 *)(c + 8) = rec[3];
    *(s16 *)(c + 10) = rec[4];
    *(s32 *)(c + 12) = scale ? scale : 0x10000;
    *(s16 *)(c + 16) = 2;
    *(s16 *)(c + 20) = 0xA0;
    *(s16 *)(c + 22) = 0x2000 | flags;
    *(s16 *)(c + 26) = rec[5] / 8 << 8 | rec[6];
    *(s16 *)(c + 24) = rec[2] >> 3;
    *(s16 *)(c + 44) = 0;
    *(s16 *)(c + 46) = 0;
    x003_cmd_link(win, c, 2);
    return 0;
}

/* an image laid out again for a shown sprite record (the old handle freed) with a new scale. Nothing in X011 refers
 * to it. Returns 0 */
ORIG(0x0606B78C) s32 x011_image_redo(s32 *rec, u32 src, s32 scale)
{
    s1st_text_free(rec[1]);
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, src, 64);
    *(s16 *)((u8 *)rec[0] + 24) = rec[2] >> 3;
    *(s32 *)((u8 *)rec[0] + 12) = scale;
    return 0;
}

/* the land effect window's task: when the unit's cell changes, the battle file's slot 38 (unit, the cell's terrain)
 * shown as "LE" and the percentage */
ORIG(0x0606B7F4) void x011_land_task(void)
{
    u32 x = LAND_REC[0x7C], y = LAND_REC[0x7E];
    s32 v;
    if (LAND_X == x && LAND_Y == y) return;
    LAND_X = x;
    LAND_Y = y;
    v = CALLF(0x0605E1C8, s32, (s32, s32))(LAND_UNIT, *(s16 *)(0x060B6000 + y * 128 + x * 2) & 15);
    x003_export6(LAND_WIN);
    x003_string(0x0606B7EC, LAND_WIN, 4, 0);
    x003_number2(v, 3, LAND_WIN, -19, 20);
    x003_string(0x0606B7F0, LAND_WIN, 17, 17);
}

/* export 25: the land effect window for a unit at (x, y) (26 x 34) and its task (priority 0x100). Returns the task's */
ORIG(0x0606B8B4) s32 x011_land_open(s32 unit, s32 x, s32 y)
{
    LAND_REC = x002_record(unit);
    LAND_WIN = x003_export2(x, y, 0x1A, 0x22, 0);
    LAND_X = -1;
    LAND_Y = -1;
    LAND_UNIT = unit;
    return s1st_task_add(0x0606B7F4, 0x100);
}

/* export 26: the land effect window closed and its task removed */
ORIG(0x0606B928) void x011_land_close(void)
{
    s1st_task_remove(0x0606B7F4);
    x003_window_close_se(LAND_WIN);
}

/* ---- more menus and the question ---------------------------------------------------------------------------- */

/* export 10: an icon menu (the record 0x0606FD00; messages 0x3E-0x41) whose images it decompresses from 0x0606F430,
 * among X011's variables; nothing in the captured play called it. Returns the icon, -1 closed */
ORIG(0x0606AF64) s32 x011_menu10(void)
{
    u8 *m = (u8 *)0x0606FD00;
    s32 i, r, row, v;
    MSG_STATE = 0;
    s1st_decompress(0x0606F430, 0x060BE000);
    M_W(m, 0xDC) = 0;
    for (i = 0; i <= 3; i++) M_W(m, 0xF4 + 4 * i) = 0x3E + i;
    for (row = 0, v = 16; row <= 1; row++)
        for (i = 0; i <= 3; i++) M_W(m, 0x74 + 16 * row + 4 * i) = v++;
    x011_menu_open(m);
    r = x011_icon_menu(m, 0, 0);
    s1st_frame_wait(1);
    FREE_ICONS(m);
    return r;
}

/* export 11: the item menu (use, give, equip, drop: messages 0x56-0x59, images 0x0606D2B8; the record 0x0606FBF0).
 * Returns the icon, -1 closed */
ORIG(0x0606B040) s32 x011_item_menu(void)
{
    u8 *m = (u8 *)0x0606FBF0;
    s32 i, r, row, v;
    MSG_STATE = 0;
    s1st_decompress(0x0606D2B8, 0x060BE000);
    M_W(m, 0xDC) = 0;
    for (i = 0; i <= 3; i++) M_W(m, 0xF4 + 4 * i) = 0x56 + i;
    for (row = 0, v = 24; row <= 1; row++)
        for (i = 0; i <= 3; i++) M_W(m, 0x74 + 16 * row + 4 * i) = v++;
    x011_menu_open(m);
    r = x011_icon_menu(m, 0, 0);
    s1st_frame_wait(1);
    FREE_ICONS(m);
    s1st_frame_wait(1);
    return r;
}

/* the question at its usual place (a copy of export 12 at the end of export 11's slot; nothing refers to it) */
ORIG(0x0606B120) s32 x011_answer0(void)
{
    return x011_question(0, 0);
}

/* export 12: the yes/no question at its usual place (0x0606B15C (0, 0)) */
ORIG(0x0606B134) s32 x011_answer(void)
{
    return x011_question(0, 0);
}

/* export 13: the yes/no question at place pos (0x0606B15C (0, pos)) */
ORIG(0x0606B148) s32 x011_answer_at(s32 pos)
{
    return x011_question(0, pos);
}

/* export 14: the yes/no question: two icon windows (yes at x 107, no at 0xD6; 32 x 24) and the label's (0xA0; 48 x 16,
 * message 0x77 or 0x78) at y 212 - 168 pos (mode 0) or pos; the chosen icon blinks (every 7 frames) and pulses, left
 * and right choose (0x0606B508). Returns the choice (0 yes, 1 no) on confirm, 1 on cancel, -1 when X003 has no
 * command free */
ORIG(0x0606B15C) s32 x011_question(s32 mode, s32 pos)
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
    s1st_decompress(0x0606E324, 0x060BE000);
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
    x011_cmd_set(Q_WIN[0], Q_CMD[0], Q_HND[0], Q_LAY[0], 32, 24, 0x060BE000, 0, 0x10000);
    x011_cmd_set(Q_WIN[1], Q_CMD[1], Q_HND[2], Q_LAY[2], 32, 24, 0x060BE600, 0, 0x10000);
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
        r = (s8)x011_question_input();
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
ORIG(0x0606B508) s32 x011_question_input(void)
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
ORIG(0x0606B61C) s32 x011_cmd_set(u32 win, u8 *c, s32 handle, s32 layout, s32 w, s32 h, u32 src, s32 flags, s32 scale)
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

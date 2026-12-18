/* X018 (S3 V1.001, base 0x06088000, file 0x1D4, 9,576 bytes): the options menu and the debug menu's tools. Loaded at
 * 0x06088000 (X014, X017, X032 and X035 share the address): the field's options button loads it over X017 and calls
 * export 0 (X008 0x060567CC's word 4; X017 is loaded back after); in debug mode X003's debug menu (export 40) instead,
 * whose "Cfg", "Flg", "Snd", "Prm" (X033 loaded), "Itm" and "Scn" call exports 0-5. The pad bits are the raw ones:
 * B (0x0100) leaves every screen, A and C (0x0400, 0x0200) act. Six export slots, then the strings "No.",
 * "1", "0"; the code is 0x06088054-0x06089F00, data after it (the second promotions, the skill steps, the sound
 * test's limits, the voices, the options' limits, two compressed images). 12 functions, all in C. */
#include "sf3.h"
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC and the tier tests (the PC's 16-bit classes; wfix 2 Dec 2026) */
#include "banks.h"         /* BANK_PLACE_MSG: the scenes' names */
#include "config_page.h"   /* OPT_CONFIG_PAGE: the second page (L / R) */

#pragma GCC optimize("no-tree-switch-conversion")   /* constants chosen by an if chain stay code, not a .rodata
                                                       table (as x022.c) */
#define NO_TABLES           __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables")))   /* a switch
                                                       kept as compares, no jump table in .rodata (as x008.c) */

/* 1ST */
#define s1st_E59C           CALLF(FN1ST(0x0600E59C), void, (s32, s32))    /* (0, the transparence option) */
#define s1st_task_add       CALLF(FN1ST(0x06010C64), s32, (u32, s32))     /* a frame task (function, priority) */
#define s1st_task_remove    CALLF(FN1ST(0x06010D14), s32, (u32))          /* a task removed by its function */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_load_file      CALLF(FN1ST(0x060124F4), s32, (s32, u32))     /* a file loaded (id, address; dbg8's debug menu) */
#define s1st_load_part      CALLF(FN1ST(0x060124DC), s32, (s32, u32, u32, u32))   /* part of a file queued (id, address,
                                                                      offset, bytes) */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (s32))          /* a handle freed */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out (handle, w,
                                                                      h, depth, source, 64): its VRAM address */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle */
#define s1st_clear_words    CALLF(FN1ST(0x0601706C), void, (u32, s32))    /* n words cleared */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* signed a / b (0 for b = 0) */

/* X002 (0x0602A000) */
#define x002_chapter_file   CALLF(0x0602A048, u32, (void))         /* export 6: the chapter's file id */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag           CALLF(0x0602A090, s32, (u32))          /* export 12: a story flag */
#define x002_flag_set       CALLF(0x0602A09C, s32, (u32))          /* export 13 */
#define x002_flag_clear     CALLF(0x0602A0A8, s32, (u32))          /* export 14 */
#define x002_party_resize   CALLF(0x0602A138, void, (s32))         /* export 26: the party trimmed to n (dbg8's debug menu) */
#define x002_nibble         CALLF(0x0602A0FC, u32, (u32))          /* export 21: a 4-bit field (the force at 4 x id) */
#define x002_nibble_set     CALLF(0x0602A108, s32, (u32, u32))     /* export 22: a force nibble (4 x id) set */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))         /* export 36: a unit's current stats recomputed */
#define x002_item           CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row */
#define x002_give_force     CALLF(0x0602A210, s32, (s32))          /* export 44: an item to the leader, else a member */
#define x002_depot_add      CALLF(0x0602A36C, void, (s32))         /* export 73: an item into the depot */

/* X003 (text and windows, 0x06036800) */
#define x003_export2        CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* a window (x, y, w, h, kind) */
#define x003_window_close_se CALLF(0x06036830, void, (u32))        /* export 4: a window closed, with its sound */
#define x003_export6        CALLF(0x06036848, void, (u32))         /* a window's text cleared */
#define x003_export8        CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* a window's area cleared (window, x,
                                                                      y, w, h) */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_string         CALLF(0x060368C0, s32, (u32, u32, s32, s32))   /* export 16: an ASCII string at (x, y) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_number         CALLF(0x060368E4, s32, (s32, s32, u32, s32, s32))   /* export 19: (value, digits, window,
                                                                      x, y) */
#define x003_number_wide    CALLF(0x060368FC, s32, (s32, s32, u32, s32, s32))   /* export 21: in full-width digits */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_colour         CALLF(0x0603692C, void, (s32))         /* export 25: the text colour (default 7) */
#define x003_export32       CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* a window's cursor (window, kind,
                                                                      w, h, 0) */
#define x003_export33       CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* its place (record, x, y, z) */
#define x003_palette        CALLF(0x060369EC, void, (u32))         /* export 41: the windows' palette from a file */

/* X033 at 0x06078000 (the debug menu loads it for "Prm") */
#define x033_set_class      CALLF(0x0607800C, s32, (s32, s32))     /* export 1: a character's class set */
#define x033_apply_exp      CALLF(0x06078024, s16 *, (s32))        /* export 3: pending EXP past 99 made a level */
#define x033_weapon_exp     CALLF(0x06078030, s16 *, (s32))        /* export 4: the worn weapon's skill raised */

/* X039 (the voice streams, 0x060C0000) */
#define x039_voice          CALLF(0x060C0100, void, (s32, s32))    /* export 0: a voice clip started (file, clip) */
#define x039_export2        CALLF(0x060C0118, void, (void))        /* export 2: it stopped */

#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +12 the gold, +16 the scene,
                                                                      +18 its entry, +0xF5.. the options */
#define GOLD                (*(s32 *)(GS + 12))
#define REGIONS             MEM32(0x0602A06C)      /* X002's region words (the field's): +4 the exit word */
#define PAD_HOLD            MEM16(0x060214AC)      /* the pad: held */
#define PAD_PRESS           MEM16(0x060214AE)      /* the pad: pressed this frame */
#define OPTIONS_PLUS        MEM8(0x060214D1)       /* set by X032 for a cleared save: the difficulty options and the
                                                      sound test offered */
/* option DIFFICULTY_ALWAYS: the difficulty row is offered whether or not OPTIONS_PLUS is set; the sound test (Down past the
 * last row) still follows the flag alone */
#if OPT_DIFFICULTY_ALWAYS
#define DIFF_SHOWN          1
#else
#define DIFF_SHOWN          OPTIONS_PLUS
#endif

/* the module's data and variables */
#define S_NO                0x06088048              /* "No." */
#define S_ONE               0x0608804C              /* "1" */
#define S_ZERO              0x06088050              /* "0" */
#define S_NAME              0x060883B4              /* "Name", "Team", "Class", "Level", "Skill" (8 bytes each) */
#define S_TEAM              0x060883BC
#define S_CLASS             0x060883C4
#define S_LEVEL             0x060883CC
#define S_SKILL             0x060883D4
#define S_MUSIC             0x06088A68              /* "MUSIC", "JINGLE", "S.E.", "VOICE" (8 bytes each) */
#define S_JINGLE            0x06088A70
#define S_SE                0x06088A78
#define S_VOICE             0x06088A80
#define S_ALL_ITEMS         0x06088D80              /* "All Item Honjin" */
#define PROMO2              ((s8 *)0x06089F00)      /* the second promotions: {character, class, next class, 0}, -1
                                                       ended (as X024's) */
/* a second promotion row's class and next class (X024's P2_CLS / P2_NEXT: the PC's wide classes keep the high bytes in CLASS_PL_P2 at row * 2, row * 2 + 1;
 * this copy of the table has X024's row order) */
#ifdef PLATFORM_PC
#define P2_ROW(p)           (((u32)(p) - (u32)PROMO2) / 4u * 2u)
#endif
#define P2_CLS(p)           WIDE_SEL(CLASSES, ((p)[1]), pc_cls_row_get((const u8 *)(p) + 1, CLASS_PL_P2, P2_ROW(p)))
#define P2_NEXT(p)          WIDE_SEL(CLASSES, ((p)[2]), pc_cls_row_get((const u8 *)(p) + 2, CLASS_PL_P2, P2_ROW(p) + 1))
#define SKILL_STEPS         ((s16 *)0x06089FF4)     /* a weapon skill's points to its next level: 70, 150, 250, 250 */
#define SOUND_MAX           ((s32 *)0x06089FFC)     /* the sound test's last ids: music 0x47, jingles 9, effects 0x95,
                                                       voices 0x222 */
#define VOICES              ((s16 *)0x0608A00C)     /* a voice's clip in VOICE.DAT (0x1BF) */
#define KNOB_IMG            0x0608A454              /* the sliders' knob, 16 x 16 (compressed) */
#define TRACK_IMG           0x0608A512              /* their track, 80 x 8 (compressed) */
#define OPTION_MAX          ((u8 *)0x0608A55C)      /* the options' last values: 3, 1, 23, 15, 15, 1, 1, 1, 1, 1, 3 */
#define TRACK_HANDLE        MEMS32(0x0608A568)
#define KNOB_HANDLE         MEMS32(0x0608A56C)
#define TRACK_VRAM          MEMS32(0x0608A570)
#define KNOB_VRAM           MEMS32(0x0608A574)
#define BARS                ((Bar *)0x0608A580)     /* 16 sliders */
#define PALETTE_BUF         0x0608A6C0              /* the chapter file's first 0x800 bytes (the windows' palette) */
#define BUF_IMG             0x060B0000              /* an image decompressed */
#define BARS_TASK           0x060891DC              /* x018_bars_task, as the task list knows it */

typedef struct {            /* a slider (20 bytes) */
    s16 x, y;               /* its place in the window */
    s16 cur, start;         /* the knob's offset: where it goes, where it came from */
    s16 count, steps;       /* the frames of the move so far, of the whole (0: still) */
    u8 *track, *knob;       /* the two sprite commands (track 0: the slot is free) */
} Bar;

ORIG(0x06088A88) void x018_sound_test(void);
ORIG(0x060891DC) void x018_bars_task(void);
ORIG(0x06089278) void x018_bars_init(void);
ORIG(0x06089330) void x018_bars_free(void);
ORIG(0x06089364) Bar *x018_bar_new(u32 win, s32 x, s32 y, s32 v);
ORIG(0x060894CC) void x018_bar_move(Bar *b, s32 target, s32 steps);
#if CFG_PAGES
typedef struct OpCtx OpCtx;
ORIG(0x060894F8) void x018_labels(u32 win, const OpCtx *c);
#else
ORIG(0x060894F8) void x018_labels(u32 win);
#endif

/* (x018room, 25 Nov 2026) With OPT_STRIP_DEBUG the debug menu's tools Flg, Prm, Itm and Scn (exports 1, 3, 4, 5) are empty
 * functions, their export stubs kept, as X003's debug menu (x003_debug_menu, the only caller) is: nothing reaches them then.
 * The sound test (export 2) stays, the options' way to it with 0x060214D1 set. 3,128 bytes of the options' region freed in
 * every build without the Tweak Retail debug mode (3,584 in the all-in-one, whose Scn has the scenario row) */

/* export 1, the flags (debug "Flg"): 8 x 8 story flags from the first shown (full-width numbers at the left), the
 * cursor moved by the pad (past an edge the page scrolls by 8; left at the top-left corner scrolls on, +8, not back),
 * A clears the flag under the cursor, C sets it, R and L (0x80, 0x08) page by 64, X, Y and Z (0x40, 0x20, 0x10) jump
 * to flags 0x400, 0x800 and 0xC00; B or Start (0x0900) leaves */
ORIG(0x06088054) void x018_flags(void)
{
#if !OPT_STRIP_DEBUG                                /* (x018room) the debug menu's tool: see above */
    u32 win, cursor, s;
    s32 base = 0, col = 0, row = 0, flags = 3, k, r, b, p;

    win = x003_export2(0xA0, 120, 0xB0, 0x98, 0);
    if (!win) return;
    cursor = x003_export32(win, 0, 16, 16, 0);
    s1st_11560();
    s1st_frame_wait(1);
    for (;;) {
        if (flags & 1) {
            x003_export6(win);
            x003_style_reset();
            x003_string(S_NO, win, 8, 4);
            for (k = 0; k <= 7; k++)
                x003_number(k, 1, win, 40 + 16 * k, 4);
            for (r = 0; r <= 7; r++) {
                x003_colour(7);
                x003_number_wide(base + 8 * r, 4, win, 8, 20 + 16 * r);
                for (b = 0; b <= 7; b++) {
                    if (x002_flag(base + 8 * r + b)) {
                        x003_colour(7);
                        s = S_ONE;
                    } else {
                        x003_colour(15);
                        s = S_ZERO;
                    }
                    x003_string(s, win, 48 + 16 * b, 20 + 16 * r);
                }
            }
        }
        if (flags & 2)
            x003_export33(cursor, col * 16 + 44, (row + 1) * 16 + 4, 6);
        flags = 0;
        s1st_frame_wait(1);
        s1st_11560();
        p = PAD_PRESS;
        if (p & 0x0900) break;
        if (p & 0x0400) {
            x002_flag_clear(base + row * 8 + col);
            flags = 1;
        }
        if (PAD_PRESS & 0x0200) {
            x002_flag_set(base + row * 8 + col);
            flags |= 1;
        }
        if ((PAD_PRESS & 0x80) && base <= 0xFBF) {
            base += 64;
            flags |= 1;
        }
        if ((PAD_PRESS & 0x08) && base > 63) {
            base -= 64;
            flags |= 1;
        }
        if (PAD_PRESS & 0x8000) {
            if (++col > 7) {
                col = 0;
                if (++row > 7) {
                    row = 7;
                    if (base <= 0xFBF) {
                        base += 8;
                        flags |= 1;
                    }
                } else
                    flags |= 2;
            } else
                flags += 2;
        }
        if (PAD_PRESS & 0x4000) {
            if (--col < 0) {
                col = 7;
                if (--row < 0) {
                    row = 0;
                    if (base > col) {
                        base += 8;
                        flags |= 1;
                    }
                } else
                    flags |= 2;
            } else
                flags += 2;
        }
        if (PAD_PRESS & 0x1000) {
            if (--row < 0) {
                row = 0;
                if (base > 7) {
                    base -= 8;
                    flags |= 1;
                }
            } else
                flags += 2;
        }
        if (PAD_PRESS & 0x2000) {
            if (++row > 7) {
                row = 7;
                if (base <= 0xFBF) {
                    base += 8;
                    flags |= 1;
                }
            } else
                flags += 2;
        }
        p = PAD_PRESS;
        if (p & 0x40) {
            base = 0x400;
            flags |= 1;
        }
        if (p & 0x20) {
            base = 0x800;
            flags |= 1;
        }
        if (p & 0x10) {
            base = 0xC00;
            flags |= 1;
        }
    }
    x003_window_close_se(win);
    s1st_frame_wait(1);
#endif
}

/* a character's row of the promotion tool at y: id, name, force nibble, class (message 0x19F + class), level, and the
 * skill of its weapon's kind (of the four {kind, level} pairs at +98: none 9, no weapon 8) */
static inline __attribute__((always_inline)) void x018_member_row(u32 win, s32 id, s32 y)
{
    u8 *rec = x002_record(id), *s = rec + 98;
    s32 kind = x002_item(*(s16 *)(rec + 44))[2], j, v;

    x003_number(id, 2, win, 0, y);
    x003_string((u32)x002_record(id), win, 40, y);
    x003_number(x002_nibble(id * 4), 2, win, 104, y);
    x003_text_at(CLS_REC(rec) + 0x19F, win, 0x90, y);
    x003_number(rec[19], 2, win, 0xC8, y);
    if (kind) {
        for (j = 0; j <= 3; j++, s += 4)
            if (s[0] == kind) break;
        v = j > 3 ? 9 : s[1];
    } else
        v = 8;
    x003_number(v, 1, win, 0x100, y);
}

#if !OPT_STRIP_DEBUG
/* (dbr, 4 Dec 2026) X003's debug menu's window and cursor, moved here from X003 (x003_debug_menu: 632 bytes of its 15,400 free
 * with Retail debug mode on) and reached through export 3 (Prm, x018_promote(pick, &row)) with a first argument: the menu's nine names (X003's table at
 * 0x0603B608) in a window, the cursor moved by up / down (B leaves: -1; A, C, Start pick), the window closed. SEL is the
 * row the cursor starts on; the pick is returned and X003 runs it (some tests load files over this module). (dbg8, 15 Dec 2026)
 * Without the cartridge export 3 with pick 2 runs the menu itself (x018_promote below) */
static inline __attribute__((always_inline)) s32 x018_dbg_pick(s32 sel)
{
    u32 win, cur;
    s32 i, y, moved, p;

    win = x003_export2(160, 120, 160, 200, 0);
    if (!win) return -1;
    x003_style_reset();
    for (i = 0, y = 4; i <= 8; i++, y += 16)
        x003_string(MEM32(0x0603B608 + i * 4), win, 16, y);
    cur = x003_export32(win, 0, 120, 16, 0);
    moved = 1;
    while (PAD_HOLD)
        s1st_frame_wait(1);
    s1st_11560();
    s1st_frame_wait(1);
    y = sel * 16 + 4;
    for (;;) {
        if (moved) {
            x003_export33(cur, 8, y, 6);
            moved = 0;
        }
        s1st_frame_wait(1);
        s1st_11560();
        p = (s16)PAD_PRESS;
        if (p & 0x100) {
            sel = -1;
            break;
        }
        if (p & 0x600)
            break;
        if ((p & 0x1000) && sel > 0) {
            y -= 16;
            sel--;
            moved = 1;
        }
        if (!(PAD_PRESS & 0x2000) || sel > 7)
            continue;
        y += 16;
        sel++;
        moved = 1;
    }
    x003_window_close_se(win);
    return sel;
}
#endif

/* export 3, the characters (debug "Prm"; X033 loaded at 0x06078000): ten characters from 20 (R and L page by 10, up
 * to 59), four columns; A or C on the team cycles the force nibble 0-3 (+8 with Start, 0x0800, held), on the class
 * promotes (class + 32 up to 31, else the second promotion's next, none: level 1 again; X033 export 1; characters 31,
 * 47 and 46 get items 0x12A, 0x104 and 0x102 in hand), on the level gives 100 EXP through X033 export 3 (ten times
 * with Start held), on the skill fills the worn weapon's kind's points to its step and raises it (X033 export 4);
 * then HP and MP full. B leaves */
ORIG(0x060883DC) NO_TABLES void x018_promote(s32 pick, s32 *sel)
{
#if !OPT_STRIP_DEBUG                                /* (x018room) the debug menu's tool: see above */
    u32 win, cursor;
    s32 top = 20, col = 0, row = 0, flags, k, id, kind, c, v, j;
    u8 *rec, *s;
    s8 *p;

#if OPT_DEBUG_ROOM
    if (pick) {                                     /* (dbr) X003's debug menu's pick (the row in, the pick out) */
#if OPT_CART_CODE
        *sel = x018_dbg_pick(*sel);                 /* (the cartridge's body, debug_room.h cart_debug_menu, runs the rest) */
        return;
#else
        for (;;) {
            /* (dbg8, 15 Dec 2026) without the cartridge (pick 2, from debug_room.h dbg_menu_resident, 1ST's s1st_debug_menu): the
             * menu runs here and the tools that are this module's own with it, in the original menu's order of calls; back with -1
             * (B) or with Sav (4) and Lod (5), which load X032 over this module and run in the caller */
            k = *sel = x018_dbg_pick(*sel);
            s1st_load_wait();
            s1st_frame_wait(1);
            if (k == -1)
                return;
            s1st_load_wait();
            if (k == 4 || k == 5)
                return;
            if (k == 0)
                CALLF(0x0608803C, void, (void))();             /* export 5, Scn */
            else if (k == 1)
                CALLF(0x0608800C, void, (void))();             /* export 1, Flg */
            else if (k == 2) {
                s1st_load_file(0x1DF, 0x06078000);              /* X033 */
                CALLF(0x06088024, void, (s32, s32 *))(0, 0);   /* export 3, Prm */
            } else if (k == 3)
                CALLF(0x06088030, void, (void))();             /* export 4, Itm */
            else if (k == 6)
                CALLF(0x06088018, void, (void))();             /* export 2, Snd */
            else if (k == 7)
                x002_party_resize(12);                          /* 12P */
            else if (k == 8)
                CALLF(0x06088000, void, (void))();             /* export 0, Cfg (the options) */
            s1st_load_wait();
        }
#endif
    }
#endif
    win = x003_export2(0xA0, 120, 0x12C, 0xC8, 0);
    if (!win) return;
    cursor = x003_export32(win, 0, 16, 16, row);
    flags = 6;
    s1st_11560();
    s1st_frame_wait(1);
    for (;;) {
        if (flags & 4) {
            x003_export6(win);
            x003_style_reset();
            x003_string(S_NO, win, 8, 4);
            x003_string(S_NAME, win, 40, 4);
            x003_string(S_TEAM, win, 96, 4);
            x003_string(S_CLASS, win, 0x90, 4);
            x003_string(S_LEVEL, win, 0xC8, 4);
            x003_string(S_SKILL, win, 0xF8, 4);
            for (k = 0; k <= 9; k++)
                x018_member_row(win, top + k, (k + 1) * 16 + 4);
        }
        if (flags & 1) {
            k = (row + 1) * 16;
            x003_export8(win, 0, k, 0x12C, k + 16);
            x003_style_reset();
            x018_member_row(win, top + row, k + 4);
        }
        if (flags & 2)
            x003_export33(cursor, col * 48 + 120, (row + 1) * 16 + 4, 6);
        flags = 0;
        s1st_frame_wait(1);
        s1st_11560();
        id = top + row;
        rec = x002_record(id);
        kind = x002_item(*(s16 *)(rec + 44))[2];
        v = PAD_PRESS;
        if (v & 0x0100) break;
        if (v & 0x0600) {
            switch (col) {
            case 0:
                if (PAD_HOLD & 0x0800)
                    v = ((x002_nibble(id * 4) + 1) & 3) | 8;
                else
                    v = (x002_nibble(id * 4) + 1) & 3;
                x002_nibble_set(id * 4, v);
                break;
            case 1:
                c = CLS_REC(rec);
                if (CLS_LE31(c))
                    c = CLS_PROMO1(c);
                else
                    for (p = PROMO2; p[0] != -1; p += 4)
                        if (p[0] == id && P2_CLS(p) == c) {
                            c = P2_NEXT(p);
                            break;
                        }
                if (c == CLS_REC(rec)) rec[19] = 1;
                x033_set_class(id, c);
                if (id == 31) {
                    *(s16 *)(x002_record(31) + 44) = 0x12A;
                    x002_recompute(31);
                }
                if (id == 47) {
                    *(s16 *)(x002_record(47) + 44) = 0x104;
                    x002_recompute(47);
                }
                if (id == 46) {
                    *(s16 *)(x002_record(46) + 44) = 0x102;
                    x002_recompute(46);
                }
                break;
            case 2:
                rec[0x95] = 100;
                x033_apply_exp(id);
                if (PAD_HOLD & 0x0800)
                    for (j = 0; j <= 8; j++) {
                        rec[0x95] = 100;
                        x033_apply_exp(id);
                    }
                break;
            case 3:
                s = rec + 98;
                for (j = 0; j <= 3; j++, s += 4)
                    if (s[0] == kind) break;
                if (j <= 3 && kind) {
                    *(s16 *)(s + 2) = SKILL_STEPS[s[1]];
                    x033_weapon_exp(id);
                }
                break;
            }
            *(s16 *)(rec + 0x82) = *(s16 *)(rec + 16);
            rec[0x84] = rec[18];
            flags |= 1;
        }
        if ((PAD_PRESS & 0x80) && top <= 49) {
            top += 10;
            flags |= 4;
        }
        if ((PAD_PRESS & 0x08) && top > 9) {
            top -= 10;
            flags |= 4;
        }
        if (PAD_PRESS & 0x8000) {
            if (++col > 2) col = 3;
            flags += 2;
        }
        if (PAD_PRESS & 0x4000) {
            if (--col < 0) col = 0;
            flags += 2;
        }
        if (PAD_PRESS & 0x1000) {
            if (--row < 0)
                row = 0;
            else
                flags += 2;
        }
        if (PAD_PRESS & 0x2000) {
            if (++row > 9)
                row = 9;
            else
                flags += 2;
        }
    }
    x003_window_close_se(win);
    s1st_frame_wait(1);
#endif
}

/* export 2, the sound test (debug "Snd"; from the options below the last item when 0x060214D1 is set): music,
 * jingles (0x100 +), effects (0x200 + with C; A sends the three 0xFB-0xFD instead) and voices (X039 export 0 with
 * VOICE.DAT's clip); right and left step the row's id by 1, R and L by 10 (within 0 and SOUND_MAX), A or C plays,
 * X, Y and Z send 0xF0, 0xFB, 0xFB; B leaves (the voice stopped) */
ORIG(0x06088A88) NO_TABLES void x018_sound_test(void)
{
    s32 val[4], row = 0, flags = 1, k, p;
    u32 win, cursor;

    val[0] = val[1] = val[2] = val[3] = 0;
    win = x003_export2(0xA0, 120, 120, 64, 0);
    if (!win) return;
    cursor = x003_export32(win, 0, 112, 16, 0);
    s1st_11560();
    s1st_frame_wait(1);
    for (;;) {
        k = flags;
        flags = 0;
        if (k) {
            x003_export6(win);
            x003_style_reset();
            x003_string(S_MUSIC, win, 8, 2);
            x003_string(S_JINGLE, win, 8, 18);
            x003_string(S_SE, win, 8, 34);
            x003_string(S_VOICE, win, 8, 50);
            for (k = 0; k <= 3; k++)
                x003_number(val[k], 2, win, 80, 2 + 16 * k);
            x003_export33(cursor, 4, row * 16 + 2, 6);
        }
        s1st_frame_wait(1);
        s1st_11560();
        p = PAD_PRESS;
        if (p & 0x0100) break;
        if (p & 0x40) s1st_sound(0xF0);
        if (PAD_PRESS & 0x20) s1st_sound(0xFB);
        if (PAD_PRESS & 0x10) s1st_sound(0xFB);
        if ((PAD_PRESS & 0x0600) && (u32)row <= 3)
            switch (row) {
            case 0:
                s1st_load_wait();
                s1st_sound(val[0]);
                break;
            case 1:
                s1st_sound(val[1] + 0x100);
                break;
            case 2:
                if (PAD_PRESS & 0x0200)
                    s1st_sound(val[2] + 0x200);
                else {
                    s1st_sound(0xFB);
                    s1st_sound(0xFC);
                    s1st_sound(0xFD);
                }
                break;
            case 3:
                x039_export2();
                x039_voice(0x1BF, VOICES[val[3]]);
                break;
            }
        if (PAD_PRESS & 0x8000) {
            if (++val[row] > SOUND_MAX[row]) val[row] = SOUND_MAX[row];
            flags |= 2;
        }
        if (PAD_PRESS & 0x4000) {
            if (--val[row] < 0) val[row] = 0;
            flags |= 2;
        }
        if (PAD_PRESS & 0x80) {
            if ((val[row] += 10) > SOUND_MAX[row]) val[row] = SOUND_MAX[row];
            flags |= 2;
        }
        if (PAD_PRESS & 0x08) {
            if ((val[row] -= 10) < 0) val[row] = 0;
            flags |= 2;
        }
        p = PAD_PRESS;
        if (p & 0x1000) {
            row = (row - 1) & 3;
            flags += 2;
        }
        if (p & 0x2000) {
            row = (row + 1) & 3;
            flags += 2;
        }
    }
    x039_export2();
    x003_window_close_se(win);
    s1st_frame_wait(1);
}

/* export 4, the items (debug "Itm"): three rows; A or C on the first gives the item shown (1-0x12B, right
 * and left by 1, R and L by 10 on any row) to the force, on the second sets the gold to 999,999, on the third puts
 * every item 1-0x12B into the depot (sound 0x101); B leaves */
ORIG(0x06088D90) void x018_items(void)
{
#if !OPT_STRIP_DEBUG                                /* (x018room) the debug menu's tool: see above */
    u32 win, cursor;
    s32 item = 1, row = 0, n = 0, flags = 1, k;

    win = x003_export2(0xA0, 120, 0xF0, 48, 0);
    if (!win) return;
    cursor = x003_export32(win, 0, 0xE8, 16, 0);
    s1st_11560();
    s1st_frame_wait(1);
    for (;;) {
        k = flags;
        flags = 0;
        if (k) {
            x003_export6(win);
            x003_style_reset();
            x003_number(item, 2, win, 8, 2);
            x003_text_at(item + 0x51C, win, 40, 2);
            x003_text_at(0x35, win, 40, 18);
            x003_string(S_ALL_ITEMS, win, 40, 34);
            x003_export33(cursor, 4, row * 16 + 2, 6);
        }
        s1st_frame_wait(1);
        s1st_11560();
        k = PAD_PRESS;
        if (k & 0x0100) break;
        if (k & 0x0600) {
            if (row == 0)
                x002_give_force(item);
            else if (row == 1)
                GOLD = 999999;
            else
                for (k = 1; k <= 0x12B; k++)
                    x002_depot_add(k);
            s1st_sound(0x101);
        }
        if (PAD_PRESS & 0x8000) {
            if (!row) {
                if (++item > 0x12B) item = 0x12B;
                flags |= 2;
            } else if (n <= 98) {
                n++;
                flags += 2;
            }
        }
        if (PAD_PRESS & 0x4000) {
            if (!row) {
                if (--item < 0) item = 0;
                flags |= 2;
            } else if (n) {
                n--;
                flags += 2;
            }
        }
        if (PAD_PRESS & 0x08) {
            if ((item -= 10) < 0) item = 0;
            flags |= 2;
        }
        if (PAD_PRESS & 0x80) {
            if ((item += 10) > 0x12B) item = 0x12B;
            flags |= 2;
        }
        if (PAD_PRESS & 0x1000) {
            if (row > 0) row--;
            flags += 2;
        }
        if (PAD_PRESS & 0x2000) {
            if (row <= 1) row++;
            flags += 2;
        }
    }
    x003_window_close_se(win);
    s1st_frame_wait(1);
#endif
}

/* (23 Nov 2026, the all-in-one Definitive: banks_build.py BANKS_ALL builds the engine with -DBANK_ALL=1) the scene
 * select reaches every scenario on the disc: a third row, the bank (Scenario 3, 1, 2: the layer's banks 0, 1, 2), and the
 * scene's range that bank's rows (S3's 169, S1's 173, S2's 206: SCENARIO_BANKS.md section 1). While S3's bank is the
 * active one its rows are named as before (messages 0x2B3 + n and the place 0x20A + n of the scene's text); the other
 * banks' as "S1 row" / "S2 row" and the number. (16 Dec 2026, pn1; the owner's answer PN 2 "A") The active bank's rows also
 * show their place, 0x20A + n of the text loaded: the build puts each scenario's own place names there in its ported text
 * banks (tools/text/place_names.py; S1's rows 169-172 and S2's 169-205 at 0x2B3 and up, so S3's labels only while S3's
 * bank is active: with an S1 or S2 bank active S3's rows read "S3 row" and the number, no place). With EXTENDED_SPELLS
 * the ids from 0x2D1 are the new spells' names, which the build leaves there: no place for S2's rows 199-205 (DBG_PLACE).
 * A or C in another bank than the
 * active one: the game state's version word that bank's (S1 0xF310, S2 0xF321, S3 0xF331: SAVE_FORMAT.md 11.1.1) and the
 * bank read in as a save of it would be (the layer's bank_after_load: its block, directory and swaps; the campaign
 * cleared, one scenario), then the warp as before. Compiled only into the all-in-one with the layer, and out with
 * STRIP_DEBUG (nothing reaches the debug menu then).
 * (17 Dec 2026, pn1; the lead's PN-C "B") The Definitive Standalones S1 and S2 (the layer, no BANK_ALL, the debug menu) name
 * their rows the same way: "S1 row" / "S2 row", the number and the place 0x20A + n of the text loaded (their own names, the
 * build's place_names.py). Their range stays 0 to 0xA8; with S3's or the PD's bank active (`sa` 0) as before */
#ifndef BANK_ALL
#define BANK_ALL            0
#endif
#define DBG_BANKS           (OPT_SCENARIO_BANKS && BANK_ALL && !OPT_STRIP_DEBUG)
#define DBG_SA              (OPT_SCENARIO_BANKS && !BANK_ALL && !OPT_STRIP_DEBUG)
#define DBG_ROWS(b)         ((b) == 0 ? 169 : (b) == 1 ? 173 : 206)
#define DBG_WORD(b)         ((b) == 0 ? 0xF331 : (b) == 1 ? 0xF310 : 0xF321)
/* the active bank's row n has its place at 0x20A + n (above): every row, but with EXTENDED_SPELLS none at 0x2D1 or past it
 * (place_names.py SPELL0; the scene select of a build without the layer, `banks` 0, is as before) */
#define DBG_PLACE(n)        (!OPT_EXTENDED_SPELLS || !banks || (n) + BANK_PLACE_MSG < 0x2D1)
/* (pn1's Beetle check, 16 Dec 2026) the place after "Sn row" and a three-digit row: at 88 it covered the number's third
 * digit (the digits end at 92: "S1 row 11Flagard" for row 113), so at 96 with the layer; a build without it, `banks` 0,
 * as before (88) */
#define DBG_PLACE_X         (banks || sa ? 96 : 88)
/* the labels as words in the code (a hybrid module has no data of its own outside its functions): "S1 row", and
 * "Scenario 1" for the scenario row, written into a buffer on the stack */
static inline __attribute__((always_inline)) void dbg_label(u32 *t, s32 bank, s32 which)
{
    if (which) {
        t[0] = 0x5363656E;                                  /* "Scen" */
        t[1] = 0x6172696F;                                  /* "ario" */
        t[2] = 0x20300000 + ((bank ? bank : 3) << 16);      /* " n" */
    } else {
        t[0] = 0x53302072 + (bank << 16);                   /* "Sn r" */
        t[1] = 0x6F770000;                                  /* "ow" */
    }
}

/* export 5, the scene select (debug "Scn"): the scene (game state +16: right and left by 1 up to 0xA8, R and L by 5;
 * its names, messages 0x2B3 + n and 0x20A + n) and an entry (+18, unbounded); up or down switches the row. A or C
 * goes there (the field's exit word 999), B puts the scene back and leaves */
ORIG(0x06088FE0) void x018_scenes(void)
{
#if !OPT_STRIP_DEBUG                                /* (x018room) the debug menu's tool: see above */
    u32 win, cursor;
    s32 old = *(s16 *)(GS + 16), scene = old, sub = 0, col = 0, flags = 1, k;
    s32 bank = 0, cur = 0, last = 0xA8, banks = DBG_BANKS && BANK_LAYER_READY;
    s32 sa = DBG_SA && BANK_LAYER_READY && (u32)(BANK_ACTIVE - 1) <= 1 ? BANK_ACTIVE : 0;  /* a Standalone S1 or S2: 1, 2 */
    u32 label[3];

    if (banks) {
        bank = cur = BANK_ACTIVE;
        if ((u32)bank > 2) bank = cur = 0;
        last = DBG_ROWS(bank) - 1;
    }
    win = x003_export2(0xA0, 120, 0xF0, banks ? 48 : 32, 0);
    if (!win) return;
    cursor = x003_export32(win, 0, 0xE8, 16, 0);
    s1st_11560();
    s1st_frame_wait(1);
    for (;;) {
        k = flags;
        flags = 0;
        if (k) {
            x003_export6(win);
            x003_style_reset();
            if ((banks && (bank || cur)) || sa || OPT_EXTENDED_SPELLS) {      /* (EXTENDED_SPELLS: S3's labels 0x2B3-0x35B are emptied, the names of the new spells take 0x2D1-0x33C: the row number, as the other banks') */
                dbg_label(label, sa ? sa : bank ? bank : 3, 0);
                x003_string((u32)label, win, 8, 2);
                x003_number(scene, 3, win, 64, 2);
                if (bank == cur && DBG_PLACE(scene))
                    x003_text_at(scene + BANK_PLACE_MSG, win, DBG_PLACE_X, 2);
            } else {
                x003_text_at(scene + 0x2B3, win, 8, 2);
                x003_text_at(scene + BANK_PLACE_MSG, win, 88, 2);
            }
            x003_number(sub, 2, win, 8, 18);
            if (banks) {
                dbg_label(label, bank, 1);
                x003_string((u32)label, win, 8, 34);
            }
            x003_export33(cursor, 4, col * 16 + 2, 6);
            *(s16 *)(GS + 16) = scene;
        }
        s1st_frame_wait(1);
        s1st_11560();
        k = PAD_PRESS;
        if (k & 0x0100) {
            *(s16 *)(GS + 16) = old;
            break;
        }
        if (k & 0x0600) {
            if (banks && bank != cur) {            /* into the other bank (its directory, tables and builds) */
                MEM32(GS) = DBG_WORD(bank);
                bank_after_load(0, DBG_WORD(bank));
            }
            *(s16 *)(GS + 16) = scene;
            *(s16 *)(GS + 18) = sub;
            MEM32(REGIONS + 4) = 999;
            break;
        }
        if (k & 0x8000) {
            if (banks && col == 2) {
                bank = bank == 2 ? 0 : bank + 1;
                last = DBG_ROWS(bank) - 1;
                if (scene > last) scene = last;
                flags = 2;
            } else if (col) {
                sub++;
                flags = 2;
            } else if (DBG_BANKS ? scene < last : scene <= 0xA7) {
                scene++;
                flags = 2;
            }
        }
        if (PAD_PRESS & 0x4000) {
            if (banks && col == 2) {
                bank = bank == 0 ? 2 : bank - 1;
                last = DBG_ROWS(bank) - 1;
                if (scene > last) scene = last;
                flags += 2;
            } else if (col) {
                sub--;
                flags += 2;
            } else if (scene > 0) {
                scene--;
                flags += 2;
            }
        }
        if (PAD_PRESS & 0x80) {
            if (banks && col == 2) {
            } else if (col) {
                sub += 5;
                flags += 2;
            } else if (DBG_BANKS ? scene <= last - 5 : scene <= 0xA2) {
                scene += 5;
                flags += 2;
            }
        }
        if (PAD_PRESS & 0x08) {
            if (banks && col == 2) {
            } else if (col) {
                sub -= 5;
                flags += 2;
            } else if (scene > 5) {
                scene -= 5;
                flags += 2;
            }
        }
        if (PAD_PRESS & 0x3000) {
            if (banks) col = col == 2 ? 0 : col + 1;
            else col ^= 1;
            flags += 2;
        }
    }
    x003_window_close_se(win);
    s1st_frame_wait(1);
#endif
}

/* the sliders' frame task: each moving knob a frame further, x + start + (cur - start) x count / steps */
ORIG(0x060891DC) void x018_bars_task(void)
{
    Bar *b = BARS;
    s32 k;

    for (k = 0; k <= 15; k++, b++) {
        if (!b->track || !b->steps) continue;
        b->count++;
        MEM16(b->knob + 8) = b->x + b->start + s1st_div(b->count * (b->cur - b->start), b->steps);
        MEM16(b->knob + 46) = 0;
        if (b->count == b->steps) b->steps = 0;
    }
}

/* the sliders' images (the track 80 x 8, the knob 16 x 16), their records cleared, the frame task added */
ORIG(0x06089278) void x018_bars_init(void)
{
    TRACK_HANDLE = s1st_handle_alloc();
    s1st_decompress(TRACK_IMG, BUF_IMG);
    TRACK_VRAM = s1st_handle_layout(TRACK_HANDLE, 80, 8, 2, BUF_IMG, 64);
    KNOB_HANDLE = s1st_handle_alloc();
    s1st_decompress(KNOB_IMG, BUF_IMG);
    KNOB_VRAM = s1st_handle_layout(KNOB_HANDLE, 16, 16, 2, BUF_IMG, 64);
    s1st_clear_words((u32)BARS, 80);
    s1st_task_add(BARS_TASK, 0x105);
}

/* the task removed, the images' handles freed */
ORIG(0x06089330) void x018_bars_free(void)
{
    s1st_task_remove(BARS_TASK);
    s1st_text_free(TRACK_HANDLE);
    s1st_text_free(KNOB_HANDLE);
}

/* a slider in a free record at (x, y) of the window with its knob at v (0-63): the track at x + 32 and the knob at
 * x + v, both a line lower (y + 8); 0 when all 16 are taken */
ORIG(0x06089364) Bar *x018_bar_new(u32 win, s32 x, s32 y, s32 v)
{
    Bar *b = BARS;
    u8 *c;
    s32 k;

    for (k = 0; k <= 15; k++, b++)
        if (!b->track) break;
    if (k == 16) return 0;
    c = x003_cmd_new();
    if (c) {
        MEM16(c + 8) = x + 32;
        MEM16(c + 10) = y + 8;
        MEM32(c + 12) = 0x10000;
        MEM16(c + 16) = 2;
        MEM16(c + 18) = 0;
        MEM16(c + 20) = 32;
        MEM16(c + 22) = 0x2000;
        MEM16(c + 24) = TRACK_VRAM >> 3;
        MEM16(c + 26) = 0x0A08;
        MEM16(c + 44) = 0;
        x003_cmd_link(win, c, 2);
        b->track = c;
    }
    c = x003_cmd_new();
    if (c) {
        MEM16(c + 8) = x + v;
        MEM16(c + 10) = y + 8;
        MEM32(c + 12) = 0x10000;
        MEM16(c + 16) = 2;
        MEM16(c + 18) = 0;
        MEM16(c + 20) = 32;
        MEM16(c + 22) = 0x2000;
        MEM16(c + 24) = KNOB_VRAM >> 3;
        MEM16(c + 26) = 0x0210;
        MEM16(c + 44) = 0;
        x003_cmd_link(win, c, 2);
    }
    b->knob = c;
    b->x = x;
    b->y = y;
    b->cur = v;
    b->start = v;
    b->count = 0;
    b->steps = 0;
    return b;
}

/* the knob sent to target over steps frames (at least 1) */
ORIG(0x060894CC) void x018_bar_move(Bar *b, s32 target, s32 steps)
{
    if (steps <= 0) steps = 1;
    if (b) {
        b->start = b->cur;
        b->cur = target;
        b->steps = steps;
        b->count = 0;
    }
}

#if !CFG_PAGES                                      /* (options1: with the pages, x018_labels is theirs, below) */
/* the options' title (message 0xFA) and labels (0xFB + item; the difficulty only while 0x060214D1 is set) */
ORIG(0x060894F8) void x018_labels(u32 win)
{
    s32 k;

    x003_style_reset();
    x003_text_at(0xFA, win, 8, 4);
    for (k = 0; k <= 9; k++)
        x003_text_at(0xFB + k, win, 16, 20 + 16 * k);
    if (DIFF_SHOWN)
        x003_text_at(0xFB + 10, win, 16, 0xB4);
}
#endif

/* the difficulty's two flags: the menu's value is bit 0 + 2 x bit 1. The game (X012) reads 0x11D as 1 and 0x11C as 2, but the
 * original menu set 0x11C for its second entry and 0x11D for its third, so "Hard" played as Harder and the reverse; with
 * OPT_FIX_DIFFICULTY_ORDER bit 0 is 0x11D */
#if OPT_FIX_DIFFICULTY_ORDER
#define DIFF_BIT0 0x11D
#define DIFF_BIT1 0x11C
#else
#define DIFF_BIT0 0x11C
#define DIFF_BIT1 0x11D
#endif

#if CFG_PAGES
/* (OPT_CONFIG_PAGE: 24 Nov 2026 a second page, 26 Nov 2026 options1 the user's three pages; config_page.h) the rows,
 * Walcuray's levels and the words, one block (x018_cfg). A row is four bytes:
 *   [0] where its value lives: below 0x80 the game state's byte 0xF0 + it, else the event flag byte (it & 0x7F) (the
 *       flags at 0x06030FA0: the new rows' bytes 0x38-0x3A, the difficulty's 0x23)
 *   [1] its last value
 *   [2] its default: the value of a stored field of 0 (OP_PLUS rows)
 *   [3] bits 0-2 the field's shift, bits 3-5 its width less 1, OP_PLUS the field holding the value + 1 (0: the default; a
 *       whole byte of it is Walcuray's driver level + 1, levels[value]) rather than the value itself (the original's bytes,
 *       the difficulty's two flags), OP_NUM the value shown as a number rather than by name
 * The text: the three pages' titles, then each row's label, help line and (none for OP_NUM) its values' names, 0-ended
 * (config_page_text.h, from the wording). The rows in page order, page 1's, 2's, then 3's; n[] the rows of each */
#include "config_page_text.h"
#define OP_PLUS             0x40
#define OP_NUM              0x80
#define OP_GS(o)            ((o) - 0xF0)
#define OP_FLAG(b)          (0x80 | (b))
#define OP_DIFF_AT          OP_FLAG(0x23)       /* the difficulty: flags 0x11C and 0x11D, bits 4 and 5 of flag byte 0x23 */
#define OP_ROW(at, last, def, kind, shift, width)   { (at), (last), (def), (kind) | ((width) - 1) << 3 | (shift) },
#define OP_BYTE(o, last, kind)  OP_ROW(OP_GS(o), last, 0, kind, 0, 8)       /* an original's byte: the value itself */
#define OP_FIELD(k, last, def, kind)    OP_ROW(OP_FLAG((k) >> 8), last, def, OP_PLUS | (kind), (k) & 15, (k) >> 4 & 15)
#define OP_CFG(k, last, def)    OP_ROW(OP_GS((k) >> 8), last, def, OP_PLUS, (k) & 7, (k) & 8 ? 8 : 4)

/* page 1 */
#if CFG_HAS_SPEED
#define OPR_SPEED           OP_BYTE(0xFC, 3 + CFG_HAS_INSTANT, 0)
#if CFG_HAS_INSTANT
#define OPX_SPEED           CFGT_SPEED CFGT_SPEED_INSTANT
#else
#define OPX_SPEED           CFGT_SPEED
#endif
#else
#define OPR_SPEED
#define OPX_SPEED
#endif
#if CFG_HAS_TEXT_PAUSE                              /* (options2a, round 40 I1: a new row; after Message Speed, 24 Nov "whatever
                                                       order is convenient") */
#define OPR_TEXTPAUSE       OP_CFG(CFG_TEXT_PAUSE, CFG_LAST_TEXT_PAUSE, CFG_DEF_TEXT_PAUSE)
#define OPX_TEXTPAUSE       CFGT_TEXTPAUSE
#else
#define OPR_TEXTPAUSE
#define OPX_TEXTPAUSE
#endif
#if CFG_HAS_SHADOW
#define OPR_SHADOW          OP_BYTE(0xF8, 1, 0)
#define OPX_SHADOW          CFGT_SHADOW
#else
#define OPR_SHADOW
#define OPX_SHADOW
#endif
#if CFG_HAS_COLOUR
#define OPR_COLOUR          OP_BYTE(0xF5, 23, OP_NUM)
#define OPX_COLOUR          CFGT_COLOUR
#else
#define OPR_COLOUR
#define OPX_COLOUR
#endif
#if CFG_HAS_BRIGHT
#define OPR_BRIGHT          OP_BYTE(0xF6, 15, OP_NUM)
#define OPX_BRIGHT          CFGT_BRIGHT
#else
#define OPR_BRIGHT
#define OPX_BRIGHT
#endif
#if CFG_HAS_TRANS
#define OPR_TRANS           OP_BYTE(0xF9, 15, OP_NUM)
#define OPX_TRANS           CFGT_TRANS
#else
#define OPR_TRANS
#define OPX_TRANS
#endif
#if CFG_HAS_GUIDE
#define OPR_GUIDE           OP_BYTE(0x11D, 1, 0)
#define OPX_GUIDE           CFGT_GUIDE
#else
#define OPR_GUIDE
#define OPX_GUIDE
#endif
#if CFG_HAS_MESSAGE
#define OPR_MESSAGE         OP_BYTE(0xFB, 1, 0)
#define OPX_MESSAGE         CFGT_MESSAGE
#else
#define OPR_MESSAGE
#define OPX_MESSAGE
#endif
#if CFG_HAS_SKIP
#define OPR_SKIP            OP_FIELD(CFG_F_BATTLE_SKIP, CFG_LAST_ONOFF, CFG_DEF_BATTLE_SKIP, 0)
#define OPX_SKIP            CFGT_SKIP
#else
#define OPR_SKIP
#define OPX_SKIP
#endif
#if CFG_HAS_SMART
#define OPR_SMART           OP_FIELD(CFG_F_SMART_TARGET, CFG_LAST_ONOFF, CFG_DEF_SMART_TARGET, 0)
#define OPX_SMART           CFGT_SMART
#else
#define OPR_SMART
#define OPX_SMART
#endif
/* page 2 */
#if CFG_HAS_SKY
#define OPR_SKY             OP_FIELD(CFG_F_SKY_TINT, CFG_LAST_SKY_TINT, CFG_DEF_SKY_TINT, OP_NUM)
#define OPX_SKY             CFGT_SKY
#else
#define OPR_SKY
#define OPX_SKY
#endif
#if CFG_HAS_STRENGTH
#define OPR_STRENGTH        OP_FIELD(CFG_F_STRENGTH, CFG_LAST_STRENGTH, CFG_DEF_STRENGTH, OP_NUM)
#define OPX_STRENGTH        CFGT_STRENGTH
#else
#define OPR_STRENGTH
#define OPX_STRENGTH
#endif
#if CFG_HAS_SOUND
#define OPR_SOUND           OP_BYTE(0xFD, 1 + CFG_HAS_MUTE, 0)
#if CFG_HAS_MUTE
#define OPX_SOUND           CFGT_SOUND CFGT_SOUND_MUTE
#else
#define OPX_SOUND           CFGT_SOUND
#endif
#else
#define OPR_SOUND
#define OPX_SOUND
#endif
#if CFG_HAS_BSOUNDS
#define OPR_BSOUNDS         OP_FIELD(CFG_F_BATTLE_SOUNDS, CFG_LAST_ONOFF, CFG_DEF_SOUNDS, 0)
#define OPX_BSOUNDS         CFGT_BSOUNDS
#else
#define OPR_BSOUNDS
#define OPX_BSOUNDS
#endif
#if CFG_HAS_MSOUNDS
#define OPR_MSOUNDS         OP_FIELD(CFG_F_MENU_SOUNDS, CFG_LAST_ONOFF, CFG_DEF_SOUNDS, 0)
#define OPX_MSOUNDS         CFGT_MSOUNDS
#else
#define OPR_MSOUNDS
#define OPX_MSOUNDS
#endif
#if CFG_HAS_MAPSOUNDS
#define OPR_MAPSOUNDS       OP_FIELD(CFG_F_MAP_SOUNDS, CFG_LAST_ONOFF, CFG_DEF_SOUNDS, 0)
#define OPX_MAPSOUNDS       CFGT_MAPSOUNDS
#else
#define OPR_MAPSOUNDS
#define OPX_MAPSOUNDS
#endif
#if CFG_HAS_VOICES
#define OPR_VOICES          OP_BYTE(0xFA, 1, 0)
#define OPX_VOICES          CFGT_VOICES
#else
#define OPR_VOICES
#define OPX_VOICES
#endif
#if CFG_HAS_ZOOM
#define OPR_ZOOM            OP_FIELD(CFG_F_AUTO_ZOOM, CFG_LAST_AUTO_ZOOM, CFG_DEF_AUTO_ZOOM, 0)
#define OPX_ZOOM            CFGT_ZOOM
#else
#define OPR_ZOOM
#define OPX_ZOOM
#endif
#if CFG_HAS_CAMERA
#define OPR_CAMERA          OP_BYTE(0x11B, 1, 0)
#define OPX_CAMERA          CFGT_CAMERA
#else
#define OPR_CAMERA
#define OPX_CAMERA
#endif
#if CFG_HAS_ORIENTATE
#define OPR_ORIENTATE       OP_FIELD(CFG_F_ORIENTATE, CFG_LAST_ORIENTATE, CFG_DEF_ORIENTATE, 0)
#define OPX_ORIENTATE       CFGT_ORIENTATE
#else
#define OPR_ORIENTATE
#define OPX_ORIENTATE
#endif
#if CFG_HAS_DK                                      /* (fu3) the master row and the ten hotkey rows: page 4 (the master its first row since DH2 A) */
#define OPR_DKM             OP_FIELD(CFG_F_DK_MASTER, 1, CFG_DEF_DK, 0)
#define OPX_DKM             CFGT_DKM
#define OPR_DK_WIN          OP_FIELD(CFG_F_DK_WIN, 1, CFG_DEF_DK, 0)
#define OPX_DK_WIN          CFGT_DK_WIN
#define OPR_DK_DEFEAT       OP_FIELD(CFG_F_DK_DEFEAT, 1, CFG_DEF_DK, 0)
#define OPX_DK_DEFEAT       CFGT_DK_DEFEAT
#define OPR_DK_TARGET       OP_FIELD(CFG_F_DK_TARGET, 1, CFG_DEF_DK, 0)
#define OPX_DK_TARGET       CFGT_DK_TARGET
#define OPR_DK_ACTIVE       OP_FIELD(CFG_F_DK_ACTIVE, 1, CFG_DEF_DK, 0)
#define OPX_DK_ACTIVE       CFGT_DK_ACTIVE
#define OPR_DK_WALK         OP_FIELD(CFG_F_DK_WALK, 1, CFG_DEF_DK, 0)
#define OPX_DK_WALK         CFGT_DK_WALK
#define OPR_DK_CONTROL      OP_FIELD(CFG_F_DK_CONTROL, 1, CFG_DEF_DK, 0)
#define OPX_DK_CONTROL      CFGT_DK_CONTROL
#define OPR_DK_MENU         OP_FIELD(CFG_F_DK_MENU, 1, CFG_DEF_DK, 0)
#define OPX_DK_MENU         CFGT_DK_MENU
#define OPR_DK_PAUSE        OP_FIELD(CFG_F_DK_PAUSE, 1, CFG_DEF_DK, 0)
#define OPX_DK_PAUSE        CFGT_DK_PAUSE
#define OPR_DK_CUT          OP_FIELD(CFG_F_DK_CUT, 1, CFG_DEF_DK, 0)
#define OPX_DK_CUT          CFGT_DK_CUT
#define OPR_DK_SKIP         OP_FIELD(CFG_F_DK_SKIP, 1, CFG_DEF_DK, 0)
#define OPX_DK_SKIP         CFGT_DK_SKIP
#else
#define OPR_DKM
#define OPX_DKM
#define OPR_DK_WIN
#define OPX_DK_WIN
#define OPR_DK_DEFEAT
#define OPX_DK_DEFEAT
#define OPR_DK_TARGET
#define OPX_DK_TARGET
#define OPR_DK_ACTIVE
#define OPX_DK_ACTIVE
#define OPR_DK_WALK
#define OPX_DK_WALK
#define OPR_DK_CONTROL
#define OPX_DK_CONTROL
#define OPR_DK_MENU
#define OPX_DK_MENU
#define OPR_DK_PAUSE
#define OPX_DK_PAUSE
#define OPR_DK_CUT
#define OPX_DK_CUT
#define OPR_DK_SKIP
#define OPX_DK_SKIP
#endif
#if CFG_HAS_DIFFICULTY                              /* (page 2's last row: x018_options leaves it out while 0x060214D1 is clear) */
#define OPR_DIFFICULTY      OP_ROW(OP_DIFF_AT, 3, 0, 0, 4, 2)
#define OPX_DIFFICULTY      CFGT_DIFFICULTY
#else
#define OPR_DIFFICULTY
#define OPX_DIFFICULTY
#endif
/* page 3 (the second page of 24 Nov) */
#if CFG_HAS_CURSOR
#define OPR_CURSOR          OP_CFG(CFG_CURSOR, CFG_LAST_CURSOR, CFG_DEF_CURSOR)
#define OPX_CURSOR          CFGT_CURSOR
#else
#define OPR_CURSOR
#define OPX_CURSOR
#endif
#if CFG_HAS_PALETTE
#define OPR_PALETTE         OP_CFG(CFG_PALETTE, CFG_LAST_PALETTE, CFG_DEF_PALETTE)
#define OPX_PALETTE         CFGT_PALETTE
#else
#define OPR_PALETTE
#define OPX_PALETTE
#endif
#if CFG_HAS_WALCURAY
#define OPR_WALCURAY        OP_CFG(CFG_WALCURAY, CFG_LAST_WALCURAY, CFG_DEF_WALCURAY)
#define OPX_WALCURAY        CFGT_WALCURAY
#else
#define OPR_WALCURAY
#define OPX_WALCURAY
#endif
#if CFG_HAS_TINTS
#define OPR_TINTS           OP_CFG(CFG_TINTS, CFG_LAST_TINTS, CFG_DEF_TINTS)
#define OPX_TINTS           CFGT_TINTS
#else
#define OPR_TINTS
#define OPX_TINTS
#endif
#if CFG_HAS_FRIEND
#define OPR_FRIEND          OP_CFG(CFG_FRIEND, CFG_LAST_FRIEND, CFG_DEF_FRIEND)
#define OPX_FRIEND          CFGT_FRIEND
#else
#define OPR_FRIEND
#define OPX_FRIEND
#endif
/* Unbroken Music's four towns rows (page 3, after the Friendship Counter): a bit each of +0x118's high nibble, not stored + 1 (a
 * nibble has no room for four fields of two bits): the row's value is the bit XOR the build's default (its [2]; read and
 * stored with CFG_HAS_TOWNS' two XORs below), so a nibble of 0 is the build's default for every place */
#define OP_TOWN(i, def)     OP_ROW(OP_GS(CFG_B_D), 1, def, 0, 4 + (i), 1)
#if CFG_HAS_TOWN_HQ
#define OPR_TOWN_HQ         OP_TOWN(0, OPT_UNBROKEN_MUSIC_HQ == 2)
#define OPX_TOWN_HQ         CFGT_TOWN_HQ
#else
#define OPR_TOWN_HQ
#define OPX_TOWN_HQ
#endif
#if CFG_HAS_TOWN_SMITH
#define OPR_TOWN_SMITH      OP_TOWN(1, OPT_UNBROKEN_MUSIC_BLACKSMITH == 2)
#define OPX_TOWN_SMITH      CFGT_TOWN_SMITH
#else
#define OPR_TOWN_SMITH
#define OPX_TOWN_SMITH
#endif
#if CFG_HAS_TOWN_PUB
#define OPR_TOWN_PUB        OP_TOWN(2, OPT_UNBROKEN_MUSIC_PUB == 2)
#define OPX_TOWN_PUB        CFGT_TOWN_PUB
#else
#define OPR_TOWN_PUB
#define OPX_TOWN_PUB
#endif
#if CFG_HAS_TOWN_CHURCH
#define OPR_TOWN_CHURCH     OP_TOWN(3, OPT_UNBROKEN_MUSIC_CHURCH == 2)
#define OPX_TOWN_CHURCH     CFGT_TOWN_CHURCH
#else
#define OPR_TOWN_CHURCH
#define OPX_TOWN_CHURCH
#endif
/* the Difficulty page (difficulty-config, 3 Dec 2026: the user's Difficulty page, DECISIONS "Difficulty Config"; dfc1 16 Dec 2026: its
 * values in the flag bytes 0x1FB-0x1FF, config_page.h): the AI row (Standard, Hard, Hardest, Insane = the engine's flags 0x11C /
 * 0x11D as page 2's row had them; Custom = Standard's flags and the Custom bit), All Stats (a button row: left / right step the
 * five percent rows by 10 %, the knob back in the middle: no value of its own; its field, bits 4-5 of 0x1FF, is never stored, and
 * flag 0xFFF, bit 7, must stay clear: config_page.h), then the rows' values: a field XOR its default
 * (OP_FAR rows: x018_cfg_open and x018_cfg_store XOR the row's [2]) */
#if CFG_HAS_DCFG
#define OP_FAR(b)           OP_FLAG((b) - CFG_FAR)                  /* a flag byte 0x1C0-0x1FF (op_byte) */
#define OP_XFLD(k, last, def)   OP_ROW(OP_FAR((k) >> 8), last, def, 0, (k) & 15, (k) >> 4 & 15)
#define OPR_DCFG            OP_ROW(OP_DIFF_AT, 4, 0, 0, 4, 2) \
                            OP_ROW(OP_FAR(CFG_FB_DC5), 2, 1, 0, 4, 2) \
                            OP_XFLD(CFG_F_DC_HP, CFG_DC_LAST_PCT, CFG_DC_DEF_PCT) OP_XFLD(CFG_F_DC_MP, CFG_DC_LAST_PCT, CFG_DC_DEF_PCT) \
                            OP_XFLD(CFG_F_DC_ATK, CFG_DC_LAST_PCT, CFG_DC_DEF_PCT) OP_XFLD(CFG_F_DC_DEF, CFG_DC_LAST_PCT, CFG_DC_DEF_PCT) \
                            OP_XFLD(CFG_F_DC_AGI, CFG_DC_LAST_PCT, CFG_DC_DEF_PCT) \
                            OP_XFLD(CFG_F_DC_LUCK, CFG_DC_LAST_PT, CFG_DC_DEF_PT) OP_XFLD(CFG_F_DC_MOVE, CFG_DC_LAST_PT, CFG_DC_DEF_PT) \
                            OP_XFLD(CFG_F_DC_HPREG, CFG_DC_LAST_REGEN, 0) OP_XFLD(CFG_F_DC_MPREG, CFG_DC_LAST_REGEN, 0)
#define OPX_DCFG            CFGT_DC_AI CFGT_DC_ALL CFGT_DC_HP CFGT_DC_MP CFGT_DC_ATK CFGT_DC_DEF CFGT_DC_AGI \
                            CFGT_DC_LUCK CFGT_DC_MOVE CFGT_DC_HPREG CFGT_DC_MPREG
#define OP_DC_FIRST         (CFG_ROWS - CFG_ROWS_DC)                 /* the page's first row (the AI row): the last page */
#define OP_ALL              (OP_DC_FIRST + 1)                        /* All Stats' row; the five percent rows follow it */
#define OP_TITLE_DC         CFGT_TITLE_DC
#else
#define OPR_DCFG
#define OPX_DCFG
#define OP_TITLE_DC
#endif
#if CFG_HAS_DK
#define OP_TITLES           CFGT_TITLES CFGT_TITLE4 OP_TITLE_DC
#else
#define OP_TITLES           CFGT_TITLES OP_TITLE_DC
#endif
#define OP_TEXT             OP_TITLES                                                                                 \
                            OPX_SPEED OPX_TEXTPAUSE OPX_SHADOW OPX_COLOUR OPX_BRIGHT OPX_TRANS OPX_GUIDE OPX_MESSAGE OPX_SKIP OPX_SMART \
                            OPX_SKY OPX_STRENGTH OPX_SOUND OPX_BSOUNDS OPX_MSOUNDS OPX_MAPSOUNDS OPX_VOICES OPX_ZOOM       \
                            OPX_CAMERA OPX_ORIENTATE OPX_DIFFICULTY                                                       \
                            OPX_CURSOR OPX_PALETTE OPX_WALCURAY OPX_TINTS OPX_FRIEND                                             \
                            OPX_TOWN_HQ OPX_TOWN_SMITH OPX_TOWN_PUB OPX_TOWN_CHURCH                                    \
                            OPX_DKM OPX_DK_WIN OPX_DK_DEFEAT OPX_DK_TARGET OPX_DK_ACTIVE OPX_DK_WALK OPX_DK_CONTROL OPX_DK_MENU OPX_DK_PAUSE OPX_DK_CUT OPX_DK_SKIP \
                            OPX_DCFG

typedef struct {
    u8 n[CFG_PAGE_N];                       /* each page's rows */
    u8 levels[CFG_LAST_WALCURAY + 1];       /* Walcuray's driver level for each value (CFG_LEVELS) */
    u8 row[CFG_ROWS][4];
    char text[sizeof(OP_TEXT)];
} CfgPage;

HELPER(0x06089D50)
ORIG(0x06089D50) const CfgPage x018_cfg = { { CFG_ROWS_1, CFG_ROWS_2, CFG_ROWS_3 CFG_ROWS_4_INIT CFG_ROWS_DC_INIT }, CFG_LEVELS,
    { OPR_SPEED OPR_TEXTPAUSE OPR_SHADOW OPR_COLOUR OPR_BRIGHT OPR_TRANS OPR_GUIDE OPR_MESSAGE OPR_SKIP OPR_SMART
      OPR_SKY OPR_STRENGTH OPR_SOUND OPR_BSOUNDS OPR_MSOUNDS OPR_MAPSOUNDS OPR_VOICES OPR_ZOOM OPR_CAMERA OPR_ORIENTATE
      OPR_DIFFICULTY
      OPR_CURSOR OPR_PALETTE OPR_WALCURAY OPR_TINTS OPR_FRIEND
      OPR_TOWN_HQ OPR_TOWN_SMITH OPR_TOWN_PUB OPR_TOWN_CHURCH
      OPR_DKM OPR_DK_WIN OPR_DK_DEFEAT OPR_DK_TARGET OPR_DK_ACTIVE OPR_DK_WALK OPR_DK_CONTROL OPR_DK_MENU OPR_DK_PAUSE OPR_DK_CUT OPR_DK_SKIP
      OPR_DCFG }, OP_TEXT };

#define OP_PAGE_MAX         12                  /* a page's rows at most (pages 2 and 4: 11, the window's room; BARS holds 16) */
struct OpCtx {                                  /* the page on screen (x018_options' stack) */
    const char *title;
    s32 first, n;                               /* its first row in x018_cfg, its rows shown */
    const char *s[OP_PAGE_MAX];                 /* each row's words: its label, help line, values' names */
    Bar *bars[OP_PAGE_MAX];
    u8 v[OP_PAGE_MAX];                          /* each row's value */
};

/* the string after the N strings from S */
static inline __attribute__((always_inline)) const char *cfg_skip(const char *s, s32 n)
{
    while (n-- > 0)
        while (*s++)
            ;
    return s;
}

/* where a row's value lives (its [0]). (CFG_HAS_DCFG) a flag byte 0x40-0x7F, which no options row names (the scene, place and
 * battle-won flags), is flag byte + CFG_FAR: the Difficulty page's 0x1FB-0x1FF (OP_FAR) */
static inline __attribute__((always_inline)) u8 *op_byte(u32 at)
{
#if CFG_HAS_DCFG
    if ((at & 0xC0) == 0xC0)
        return (u8 *)0x06030FA0 + CFG_FAR + (at & 0x7F);
#endif
    return at & 0x80 ? (u8 *)0x06030FA0 + (at & 0x7F) : GS + 0xF0 + at;
}

/* row W's field: its mask in place (returned) and its lowest bit (*U, 1 << the shift). Loops, not variable shifts: the
 * SH-2 has no shift by a register (GCC would call libgcc's __ashlsi3, which the modules don't link) */
static inline __attribute__((always_inline)) u32 op_field(const u8 *w, u32 *u)
{
    u32 j, a = 1, m = 1;
    for (j = w[3] & 7; j; j--)
        a += a;
    for (j = w[3] >> 3 & 7; j; j--)
        m += m + 1;
    *u = a;
    return m * a;
}

/* the page's title and its rows' labels (on opening, and again after a Message Shadow change) */
ORIG(0x060894F8) void x018_labels(u32 win, const OpCtx *c)
{
    s32 k;

    x003_style_reset();
    x003_string((u32)c->title, win, 8, 4);
    for (k = 0; k < c->n; k++)
        x003_string((u32)c->s[k], win, 16, 20 + 16 * k);
}

/* page PAGE's window filled: C's rows (from c->first, c->n of them) each with its words, its value (V: the stored one;
 * an OP_PLUS field of 0 or past the last, the row's default; an original's byte past the last, the last) and its slider
 * (BARS), then the title and the labels. In x018_promote's dead tail (the options' slot has no room for it) */
HELPER(0x06088934)
ORIG(0x06088934) void x018_cfg_open(u32 win, s32 page, OpCtx *c)
{
    const CfgPage *pg = &x018_cfg;
    const char *t = pg->text;
    const u8 *w;
    u32 b, m, u;
    s32 k, j;

    c->title = cfg_skip(t, page);
    t = cfg_skip(t, CFG_PAGE_N);
    for (k = 0; k < c->first + c->n; k++) {
        w = pg->row[k];
        if (k >= c->first) {
            j = k - c->first;
            c->s[j] = t;
            m = op_field(w, &u);
            for (b = *op_byte(w[0]) & m; u > 1; u >>= 1)
                b >>= 1;                            /* the field's value */
            if (w[3] & OP_PLUS) {
                b--;
                if (m == 0xFF) {                    /* Walcuray's level: its value */
                    for (m = 0; m <= w[1] && pg->levels[m] != b; m++)
                        ;
                    b = m;
                }
                if (b > w[1])
                    b = w[2];
            } else {
                if (OPT(FIX_DIFFICULTY_ORDER) && w[0] == OP_DIFF_AT)
                    b = (b >> 1 | b << 1) & 3;      /* (DIFF_BIT0 is 0x11D: bit 5) */
                if (CFG_HAS_TOWNS && w[0] == OP_GS(CFG_B_D))
                    b ^= w[2];                      /* (a towns row: the bit differs from the build's default) */
#if CFG_HAS_DCFG
                if ((w[0] & 0xC0) == 0xC0)
                    b ^= w[2];                      /* (the Difficulty page's fields: the slider position XOR its default) */
                if (w[0] == OP_DIFF_AT && (CFG_FLAGS[CFG_FB_DC5] & CFG_DC_CUSTOM))
                    b = 4;                          /* the AI row: Custom */
#endif
                if (b > w[1])
                    b = w[1];
            }
            c->v[j] = b;
            c->bars[j] = x018_bar_new(win, 0xA0, 20 + 16 * j, s1st_div(b * 63, w[1]));
        }
        t = cfg_skip(t, 2 + (w[3] & OP_NUM ? 0 : w[1] + 1));   /* past the label, the help line and the names */
    }
    x018_labels(win, c);
}

/* row K's value V into its place (the value, or the value + 1, or Walcuray's level + 1, in the row's field); the row's [0]
 * returned (x018_options' effects of the original's rows). In x018_flags' dead tail */
HELPER(0x06088340)
ORIG(0x06088340) s32 x018_cfg_store(s32 k, s32 v)
{
    const CfgPage *pg = &x018_cfg;
    const u8 *w = pg->row[k];
    u8 *p = op_byte(w[0]);
    u32 u, m = op_field(w, &u), x = v;

#if CFG_HAS_DCFG
    if (w[0] == OP_DIFF_AT) {                       /* the AI row: Custom is Standard's flags and the Custom bit */
        CFG_FLAGS[CFG_FB_DC5] = (CFG_FLAGS[CFG_FB_DC5] & ~CFG_DC_CUSTOM) | (v == 4 ? CFG_DC_CUSTOM : 0);
        if (v == 4) x = 0;
    }
#endif
    if (w[3] & OP_PLUS)
        x = (m == 0xFF ? pg->levels[v] : v) + 1;
    else if (OPT(FIX_DIFFICULTY_ORDER) && w[0] == OP_DIFF_AT)
        x = (x >> 1 | x << 1) & 3;
    if (CFG_HAS_TOWNS && !(w[3] & OP_PLUS) && w[0] == OP_GS(CFG_B_D))
        x ^= w[2];
#if CFG_HAS_DCFG
    if ((w[0] & 0xC0) == 0xC0)
        x ^= w[2];
#endif
    *p = (*p & ~m) | x * u;
    return w[0];
}
#endif

/* export 0, the options: the chapter file's palette part loaded, a window with the labels, a slider per option (the
 * difficulty's off the window unless 0x060214D1 is set) and the cursor; up and down move it (help message 0x106 +
 * item at the top), left and right change the value within OPTION_MAX, which goes to the game state at once: message
 * speed +0xFC (0x113 + v), message shadow +0xF8, window colour +0xF5 and brightness +0xF6 (the palette reloaded),
 * transparence +0xF9 (1ST 0x0600E59C), sound +0xFD (0x117 + v; command 0xF4 stereo, 0xF5 mono), voice +0xFA, auto
 * camera +0x11B (flag 0x125 set when off), battle guide +0x11D, battle message +0xFB, and the difficulty in flags
 * 0x11C and 0x11D (0x119 + v); a shadow change redraws the labels. Down on the last item (0x060214D1 set) opens the
 * sound test and then the options again on that item. B leaves. 0.
 * (OPT_CONFIG_PAGE; options1, 26 Nov 2026) the user's three pages instead (config_page.h): each page a window as the
 * original's, its title and rows from x018_cfg (x018_cfg_open: each row's label, slider and value, a name or a number; the
 * row's help line at the top); left and right change the row's value within its last, which goes to its place at once
 * (x018_cfg_store) with the original's effects for the original's rows (the labels redrawn for Message Shadow, the palette
 * for Window Colour and Brightness, 1ST 0x0600E59C for Transparency, the stereo / mono command for Sound Channel, flag 0x125
 * for Auto Camera Angle). R closes the window and opens the next page, L the one before (round 32: "L/R ok"; a page with no
 * row is passed over), each page's cursor kept. Page 2's last row, the difficulty, only while 0x060214D1 is set, and Down
 * past it then opens the sound test, as the original's last row does. B leaves. 0.
 * (o180, 18 Dec 2026; OPEN_ISSUES O180) The chapter file's palette part is read when the options open and after the sound test,
 * as the original reads it, but not at a page turn: PALETTE_BUF still holds it (x003_window_colours only reads it). Read again at
 * each turn, a turn in the frame the last read ended started a second read of the file before GFS had finished its handle, which
 * never completed (1ST's CD error screen; ENGINE_NOTES "Two reads of one file in a row"; Beetle, turns 10 V-blanks apart) */
#if CFG_PAGES
ORIG(0x060895C8) s32 x018_options(void)
{
    const CfgPage *pg = &x018_cfg;
    const u8 *w;
    OpCtx c;
    u8 keep[CFG_PAGE_N];
    u32 win, cursor;
    s32 page = 0, dir = 1, tries = 0, item, flags, test = 0, k;

    keep[0] = keep[1] = keep[2] = 0;
#if CFG_HAS_DK
    keep[3] = 0;
#endif
#if CFG_HAS_DCFG
    keep[CFG_PAGE_N - 1] = 0;
#endif
    for (;;) {
        c.first = 0;
        for (k = 0; k < page; k++)
            c.first += pg->n[k];
        c.n = pg->n[page];
        if (CFG_HAS_DIFFICULTY && page == 1 && !DIFF_SHOWN)
            c.n--;                                  /* (the difficulty: page 2's last row) */
        if (c.n <= 0) {                             /* no row on this page: the next one the same way */
            if (++tries > 3)
                return 0;
            page += dir;
            if (page > CFG_PAGE_N - 1) page = 0;
            if (page < 0) page = CFG_PAGE_N - 1;
            continue;
        }
        tries = 0;
        if (test != 2)                              /* (O180) not at a page turn: PALETTE_BUF still holds the part */
            s1st_load_part(x002_chapter_file(), PALETTE_BUF, 0, 0x800);
        win = x003_export2(0xA0, 120, 300, 200, 0);
        if (!win) return 0;
        x018_bars_init();
        x018_cfg_open(win, page, &c);
        cursor = x003_export32(win, 0, 0x90, 16, 0);
        item = keep[page];
        if (item >= c.n) item = c.n - 1;
        flags = 5;                                  /* (nothing is written until a value changes) */
        while (PAD_HOLD)
            s1st_frame_wait(1);
        s1st_11560();
        s1st_frame_wait(1);
        test = 0;
        for (;;) {
            if (flags & 2) {                        /* a value changed: the knob moved, the value stored, its effect */
                w = pg->row[c.first + item];
                x018_bar_move(c.bars[item], s1st_div(c.v[item] * 63, w[1]), (u32)s1st_div(63, w[1]) >> 3);
#if CFG_HAS_DCFG
                if (c.first + item == OP_ALL) {     /* All Stats: the five percent rows 10 % lower / higher (within -50 to +100), the knob back */
                    for (k = 1; k <= 5; k++) {
                        s32 nv = c.v[item + k] + c.v[item] - 1;
                        if (nv < 0 || nv > CFG_DC_LAST_PCT) nv = c.v[item + k];
                        c.v[item + k] = nv;
                        x018_cfg_store(c.first + item + k, nv);
                        x018_bar_move(c.bars[item + k], s1st_div(nv * 63, CFG_DC_LAST_PCT), (u32)s1st_div(63, CFG_DC_LAST_PCT) >> 3);
                    }
                    c.v[item] = 1;
                    x018_bar_move(c.bars[item], s1st_div(c.v[item] * 63, w[1]), (u32)s1st_div(63, w[1]) >> 3);
                    flags |= 4;
                    k = 0;
                } else
#endif
                k = x018_cfg_store(c.first + item, c.v[item]);
                if (k == OP_GS(0xF8)) {             /* Message Shadow: the title and the labels drawn again */
                    x003_export8(win, 0, 0, 0x168, 16);
                    x003_export8(win, 0, 16, 0x96, 0xC0);
                    x018_labels(win, &c);
                    flags |= 1;
                }
                if ((u32)(k - OP_GS(0xF5)) <= 1) {  /* Window Colour, Brightness */
                    s1st_load_wait();
                    x003_palette(PALETTE_BUF);
                }
                if (k == OP_GS(0xF9)) s1st_E59C(0, GS[0xF9]);
                if (k == OP_GS(0xFD)) s1st_sound(GS[0xFD] ? 0xF4 : 0xF5);
                if (k == OP_GS(0x11B)) {
                    x002_flag_clear(0x125);
                    if (!c.v[item]) x002_flag_set(0x125);
                }
            }
            if (flags & 6) {                        /* every row's value: its name, or its number */
                x003_export8(win, 0xF0, 16, 0x168, 0xC0);
                x003_style_reset();
                for (k = 0; k < c.n; k++) {
                    if (pg->row[c.first + k][3] & OP_NUM)
                        x003_number(c.v[k], 2, win, 0xE8, 20 + 16 * k);
                    else
                        x003_string((u32)cfg_skip(c.s[k], 2 + c.v[k]), win, 0xF0, 20 + 16 * k);
                }
            }
            if (flags & 1) {                        /* the row's help line and the cursor */
                x003_export8(win, 104, 0, 0x168, 16);
                x003_string((u32)cfg_skip(c.s[item], 1), win, 104, 4);
                x003_export33(cursor, 8, item * 16 + 20, 6);
            }
            s1st_frame_wait(1);
            s1st_11560();
            flags = 0;
            k = PAD_PRESS;
            if (k & 0x0100) break;
            if (k & 0x0088) {                       /* R the next page, L the one before */
                dir = k & 0x0080 ? 1 : -1;
                test = 2;
                break;
            }
            if (k & 0x1000) {
                s1st_sound(0x200);
                if (item > 0) {
                    item--;
                    flags = 1;
                }
            }
            if (PAD_PRESS & 0x2000) {
#if CFG_HAS_DCFG
                if (page == CFG_PAGE_N - 1 && OPTIONS_PLUS && item == c.n - 1) {   /* (the Difficulty page's last row: page 2's has gone) */
#else
                if (CFG_HAS_DIFFICULTY && OPTIONS_PLUS && page == 1 && item == c.n - 1) {
#endif
                    s1st_sound(0x201);
                    test = 1;
                    break;
                }
                s1st_sound(0x200);
                if (item < c.n - 1) {
                    item++;
                    flags |= 1;
                }
            }
            if (PAD_PRESS & 0x4000) {
                s1st_sound(0x201);
                if (c.v[item]) {
                    c.v[item]--;
                    flags |= 2;
                }
            }
            if (PAD_PRESS & 0x8000) {
                s1st_sound(0x201);
                if (c.v[item] < pg->row[c.first + item][1]) {
                    c.v[item]++;
                    flags |= 2;
                }
            }
        }
        keep[page] = item;
        x018_bars_free();
        x003_window_close_se(win);
        if (!test) return 0;
        if (test == 2) {                            /* the other page, its cursor where it was */
            page += dir;
            if (page > CFG_PAGE_N - 1) page = 0;
            if (page < 0) page = CFG_PAGE_N - 1;
            continue;
        }
        /* (options2a; round 40 Mu1: Mute "Doesn't include ... sound test") the sound test heard: with Mute, Sound Channel
         * Stereo meanwhile (1ST's pump sets the master volume from it), and the sound rows' byte 0 (their defaults, On) */
        k = CFG_ON(SOUND_MUTE) && GS[0xFD] == 2;
        if (k) {
            GS[0xFD] = 1;
            s1st_sound(0xF4);
        }
        flags = CFG_FLAGS[CFG_FB_C];                    /* (O180: not test, which stays 1, so the part is read again) */
        if (CFG_ON(BATTLE_SOUNDS) || CFG_ON(MENU_SOUNDS) || CFG_ON(MAP_SOUNDS))
            CFG_FLAGS[CFG_FB_C] = flags & 3;            /* (bits 0-1 Smart Target's) */
        x018_sound_test();
        if (CFG_ON(BATTLE_SOUNDS) || CFG_ON(MENU_SOUNDS) || CFG_ON(MAP_SOUNDS))
            CFG_FLAGS[CFG_FB_C] = flags;
        if (k) {
            GS[0xFD] = 2;
            s1st_sound(0xF4);
        }
    }
}
#else
/* (12 Dec 2026) the PC's page is this one, the original's; with Instant text (CFG_ON, the PC only here) Message Speed goes on to Instant (4), which the
 * Config page can start a game with */
#define OPTION_LAST(k)      (CFG_ON(INSTANT_TEXT) && !(k) ? 4 : OPTION_MAX[k])
ORIG(0x060895C8) s32 x018_options(void)
{
    u8 v[11], *pv;
    Bar *bars[11];
    u32 win, cursor;
    s32 item = 0, last, flags, test, dy, k, steps;

    for (;;) {
        test = 0;
        last = 9;
        if (DIFF_SHOWN) last = 10;
        s1st_load_part(x002_chapter_file(), PALETTE_BUF, 0, 0x800);
        win = x003_export2(0xA0, 120, 300, 200, test);
        if (!win) return 0;
        x018_bars_init();
        v[0] = GS[0xFC];
        v[1] = GS[0xF8];
        v[2] = GS[0xF5];
        v[3] = GS[0xF6];
        v[4] = GS[0xF9];
        v[5] = GS[0xFD];
        v[6] = GS[0xFA];
        v[7] = GS[0x11B];
        v[8] = GS[0x11D];
        v[9] = GS[0xFB];
        k = x002_flag(DIFF_BIT0);
        v[10] = x002_flag(DIFF_BIT1) * 2 + k;
        x018_labels(win);
        dy = 0;
        if (!DIFF_SHOWN) dy = 10;
        for (k = 0; k <= 9; k++) {
            steps = s1st_div(v[k] * 63, OPTION_LAST(k));
            bars[k] = x018_bar_new(win, 0xA0, 20 + 16 * k, steps);
        }
        steps = s1st_div(v[10] * 63, OPTION_MAX[10]);
        bars[10] = x018_bar_new(win, 0xA0, dy * 10 + 0xB4, steps);
        cursor = x003_export32(win, 0, 0x90, 16, test);
        flags = 3;
        while (PAD_HOLD)
            s1st_frame_wait(1);
        s1st_11560();
        s1st_frame_wait(1);
        pv = v + item;
        for (;;) {
            if (flags & 2) {
                steps = (u32)s1st_div(63, OPTION_LAST(item)) >> 3;
                k = s1st_div(*pv * 63, OPTION_LAST(item));
                x018_bar_move(bars[item], k, steps);
                x003_export8(win, 0xF0, 16, 0x168, 0xC0);
                GS[0xF8] = v[1];
                x003_style_reset();
                x003_text_at(v[1] + 0x111, win, 0xF0, 36);
                GS[0xFC] = v[0];
                if (CFG_ON(INSTANT_TEXT) && v[0] == 4)
                    x003_string((u32)"Instant", win, 0xF0, 20);
                else
                    x003_text_at(v[0] + 0x113, win, 0xF0, 20);
                GS[0xF5] = v[2];
                x003_number(v[2], 2, win, 0xE8, 52);
                GS[0xF6] = v[3];
                x003_number(v[3], 2, win, 0xE8, 68);
                GS[0xF9] = v[4];
                x003_number(v[4], 2, win, 0xE8, 84);
                GS[0xFD] = v[5];
                x003_text_at(v[5] + 0x117, win, 0xF0, 100);
                GS[0xFA] = v[6];
                x003_text_at(v[6] + 0x111, win, 0xF0, 116);
                GS[0x11B] = v[7];
                x002_flag_clear(0x125);
                if (!v[7]) x002_flag_set(0x125);
                x003_text_at(v[7] + 0x111, win, 0xF0, 0x84);
                GS[0x11D] = v[8];
                x003_text_at(v[8] + 0x111, win, 0xF0, 0x94);
                GS[0xFB] = v[9];
                x003_text_at(v[9] + 0x111, win, 0xF0, 0xA4);
                x002_flag_clear(DIFF_BIT0);
                x002_flag_clear(DIFF_BIT1);
                if (v[10] & 1) x002_flag_set(DIFF_BIT0);
                if (v[10] & 2) x002_flag_set(DIFF_BIT1);
                if (DIFF_SHOWN) x003_text_at(v[10] + 0x119, win, 0xF0, 0xB4);
                if (item == 1) {
                    x003_export8(win, 0, 0, 0x168, 16);
                    x003_export8(win, 0, 16, 0x96, 0xC0);
                    x018_labels(win);
                    flags |= 1;
                }
                if ((u32)(item - 2) <= 1) {
                    s1st_load_wait();
                    x003_palette(PALETTE_BUF);
                }
                if (item == 4) s1st_E59C(0, GS[0xF9]);
                if (item == 5) s1st_sound(GS[0xFD] ? 0xF4 : 0xF5);
            }
            if (flags & 1) {
                x003_export8(win, 104, 0, 0x168, 16);
                x003_text_at(item + 0x106, win, 104, 4);
                x003_export33(cursor, 8, item * 16 + 20, 6);
            }
            s1st_frame_wait(1);
            s1st_11560();
            flags = 0;
            k = PAD_PRESS;
            if (k & 0x0100) break;
            if (k & 0x1000) {
                s1st_sound(0x200);
                if (item > 0) {
                    item--;
                    pv--;
                    flags = 1;
                }
            }
            if (PAD_PRESS & 0x2000) {
                if (OPTIONS_PLUS && item == last) {
                    s1st_sound(0x201);
                    test = 1;
                    break;
                }
                s1st_sound(0x200);
                if (item < last) {
                    item++;
                    pv++;
                    flags |= 1;
                }
            }
            if (PAD_PRESS & 0x4000) {
                s1st_sound(0x201);
                if (*pv) {
                    (*pv)--;
                    flags |= 2;
                }
            }
            if (PAD_PRESS & 0x8000) {
                s1st_sound(0x201);
                if (*pv < OPTION_LAST(item)) {
                    (*pv)++;
                    flags |= 2;
                }
            }
        }
#ifdef PLATFORM_PC
        /* (13 Dec 2026, the owner: closing the options with B, every slider glitched for a frame or two) the sliders' images
         * freed only once the window's last list is drawn: the list the frame wait above made (all the sliders' sprites, on
         * TRACK_VRAM / KNOB_VRAM) is drawn from the next V-blank-in, and on the PC the code after B (instant loads, the CPU
         * budget) runs before VDP1's memory is taken for it, so a texture laid out in the freed blocks showed in every slider.
         * The frame task off first (it would touch the knobs' freed elements), the window closed, one frame (its list has no
         * slider), then the images freed (x018_bars_free removes the task again: harmless). The Saturn's order is the disc's */
        s1st_task_remove(BARS_TASK);
        x003_window_close_se(win);
        s1st_frame_wait(1);
        x018_bars_free();
#else
        x018_bars_free();
        x003_window_close_se(win);
#endif
        if (!test) return 0;
        x018_sound_test();
    }
}
#endif

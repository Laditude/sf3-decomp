/* X018 (S3 V1.001, base 0x06088000, file 0x1D4, 9,576 bytes): the options menu and the debug menu's tools. Loaded at
 * 0x06088000 (X014, X017, X032 and X035 share the address): the field's options button loads it over X017 and calls
 * export 0 (X008 0x060567CC's word 4; X017 is loaded back after); in debug mode X003's debug menu (export 40) instead,
 * whose "Cfg", "Flg", "Snd", "Prm" (X033 loaded), "Itm" and "Scn" call exports 0-5. The pad bits are the raw ones:
 * B (0x0100) leaves every screen, A and C (0x0400, 0x0200) act. Six export slots, then the strings "No.",
 * "1", "0"; the code is 0x06088054-0x06089F00, data after it (the second promotions, the skill steps, the sound
 * test's limits, the voices, the options' limits, two compressed images). 12 functions, all in C. */
#include "sf3.h"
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
ORIG(0x060894F8) void x018_labels(u32 win);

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
    x003_text_at(rec[120] + 0x19F, win, 0x90, y);
    x003_number(rec[19], 2, win, 0xC8, y);
    if (kind) {
        for (j = 0; j <= 3; j++, s += 4)
            if (s[0] == kind) break;
        v = j > 3 ? 9 : s[1];
    } else
        v = 8;
    x003_number(v, 1, win, 0x100, y);
}

/* export 3, the characters (debug "Prm"; X033 loaded at 0x06078000): ten characters from 20 (R and L page by 10, up
 * to 59), four columns; A or C on the team cycles the force nibble 0-3 (+8 with Start, 0x0800, held), on the class
 * promotes (class + 32 up to 31, else the second promotion's next, none: level 1 again; X033 export 1; characters 31,
 * 47 and 46 get items 0x12A, 0x104 and 0x102 in hand), on the level gives 100 EXP through X033 export 3 (ten times
 * with Start held), on the skill fills the worn weapon's kind's points to its step and raises it (X033 export 4);
 * then HP and MP full. B leaves */
ORIG(0x060883DC) NO_TABLES void x018_promote(void)
{
#if !OPT_STRIP_DEBUG                                /* (x018room) the debug menu's tool: see above */
    u32 win, cursor;
    s32 top = 20, col = 0, row = 0, flags, k, id, kind, c, v, j;
    u8 *rec, *s;
    s8 *p;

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
                c = rec[120];
                if (c <= 31)
                    c += 32;
                else
                    for (p = PROMO2; p[0] != -1; p += 4)
                        if (p[0] == id && p[1] == c) {
                            c = p[2];
                            break;
                        }
                if (c == rec[120]) rec[19] = 1;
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
 * scene's range that bank's rows (S3's 169, S1's 173, S2's 206: SCENARIO_BANKS.md section 1). S3's rows are named as
 * before (messages 0x2B3 + n and the place 0x20A + n of the scene's text); the other banks' as "S1 row" / "S2 row" and the
 * number (their discs' own scene names are not in the text the engine has loaded). A or C in another bank than the
 * active one: the game state's version word that bank's (S1 0xF310, S2 0xF321, S3 0xF331: SAVE_FORMAT.md 11.1.1) and the
 * bank read in as a save of it would be (the layer's bank_after_load: its block, directory and swaps; the campaign
 * cleared, one scenario), then the warp as before. Compiled only into the all-in-one with the layer, and out with
 * STRIP_DEBUG (nothing reaches the debug menu then) */
#ifndef BANK_ALL
#define BANK_ALL            0
#endif
#define DBG_BANKS           (OPT_SCENARIO_BANKS && BANK_ALL && !OPT_STRIP_DEBUG)
#define DBG_ROWS(b)         ((b) == 0 ? 169 : (b) == 1 ? 173 : 206)
#define DBG_WORD(b)         ((b) == 0 ? 0xF331 : (b) == 1 ? 0xF310 : 0xF321)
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
            if (banks && bank) {
                dbg_label(label, bank, 0);
                x003_string((u32)label, win, 8, 2);
                x003_number(scene, 3, win, 64, 2);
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

/* the options' title (message 0xFA) and labels (0xFB + item; the difficulty only while 0x060214D1 is set) */
ORIG(0x060894F8) void x018_labels(u32 win)
{
    s32 k;

    x003_style_reset();
    x003_text_at(0xFA, win, 8, 4);
    for (k = 0; k <= 9; k++)
        x003_text_at(0xFB + k, win, 16, 20 + 16 * k);
    if (OPTIONS_PLUS)
        x003_text_at(0xFB + 10, win, 16, 0xB4);
}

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

#if CFG_ITEMS
/* (OPT_CONFIG_PAGE, 24 Nov 2026) the second page (config_page.h): its rows, Walcuray's levels and its words, a block in
 * x018_promote's dead tail. A row: {its game-state byte less 0xF0, its last value, its default, its place: 0 the low nibble,
 * 4 the high one, 8 the byte; + 1 when a value is stored as Walcuray's level (levels[value]) rather than as itself}; the
 * text: the title, then each row's label, help line and value names, 0-ended (config_page_text.h, from the wording) */
#define CFG_ROW(k, last, def, lv)  { ((k) >> 8) - 0xF0, (last), (def), ((k) & 15) | (lv) }
#include "config_page_text.h"
#if CFG_HAS_CURSOR
#define CFGR_CURSOR         CFG_ROW(CFG_CURSOR, CFG_LAST_CURSOR, CFG_DEF_CURSOR, 0),
#define CFGX_CURSOR         CFGT_CURSOR
#else
#define CFGR_CURSOR
#define CFGX_CURSOR
#endif
#if CFG_HAS_ENEMY
#define CFGR_ENEMY          CFG_ROW(CFG_ENEMY, CFG_LAST_ENEMY, CFG_DEF_ENEMY, 0),
#define CFGX_ENEMY          CFGT_ENEMY
#else
#define CFGR_ENEMY
#define CFGX_ENEMY
#endif
#if CFG_HAS_PALETTE
#define CFGR_PALETTE        CFG_ROW(CFG_PALETTE, CFG_LAST_PALETTE, CFG_DEF_PALETTE, 0),
#define CFGX_PALETTE        CFGT_PALETTE
#else
#define CFGR_PALETTE
#define CFGX_PALETTE
#endif
#if CFG_HAS_WALCURAY
#define CFGR_WALCURAY       CFG_ROW(CFG_WALCURAY, CFG_LAST_WALCURAY, CFG_DEF_WALCURAY, 1),
#define CFGX_WALCURAY       CFGT_WALCURAY
#else
#define CFGR_WALCURAY
#define CFGX_WALCURAY
#endif
#if CFG_HAS_TINTS
#define CFGR_TINTS          CFG_ROW(CFG_TINTS, CFG_LAST_TINTS, CFG_DEF_TINTS, 0),
#define CFGX_TINTS          CFGT_TINTS
#else
#define CFGR_TINTS
#define CFGX_TINTS
#endif
#if CFG_HAS_FRIEND
#define CFGR_FRIEND         CFG_ROW(CFG_FRIEND, CFG_LAST_FRIEND, CFG_DEF_FRIEND, 0),
#define CFGX_FRIEND         CFGT_FRIEND
#else
#define CFGR_FRIEND
#define CFGX_FRIEND
#endif
#define CFG_TEXT            CFGT_TITLE CFGX_CURSOR CFGX_ENEMY CFGX_PALETTE CFGX_WALCURAY CFGX_TINTS CFGX_FRIEND

typedef struct {
    u8 row[CFG_ITEMS][4];
    u8 levels[12];
    char text[sizeof(CFG_TEXT)];
} CfgPage;

HELPER(0x06089D50)
ORIG(0x06089D50) const CfgPage x018_cfg = { { CFGR_CURSOR CFGR_ENEMY CFGR_PALETTE CFGR_WALCURAY CFGR_TINTS CFGR_FRIEND }, CFG_LEVELS,
                                             CFG_TEXT };

/* the string after the N strings from S */
static inline __attribute__((always_inline)) const char *cfg_skip(const char *s, s32 n)
{
    while (n-- > 0)
        while (*s++)
            ;
    return s;
}

/* the second page's window filled: the title, then each row's label (its place in S), value (V: the stored one, else the
 * row's default) and slider (BARS). In x018_promote's dead tail (the options' slot has no room for it) */
HELPER(0x06088934)
ORIG(0x06088934) void x018_cfg_open(u32 win, u8 *v, Bar **bars, const char **s)
{
    const CfgPage *pg = &x018_cfg;
    const char *t = pg->text;
    const u8 *w;
    u32 b;
    s32 k, j;
    x003_style_reset();
    x003_string((u32)t, win, 8, 4);
    for (k = 0; k < CFG_ITEMS; k++) {
        w = pg->row[k];
        s[k] = t = cfg_skip(t, 1);
        x003_string((u32)t, win, 16, 20 + 16 * k);
        b = CFG_STATE[0xF0 + w[0]];                 /* the stored value (0: the build's default) */
        if (w[3] & 4)
            b >>= 4;
        else if (!(w[3] & 8))
            b &= 15;
        b--;
        if (w[3] & 1) {                             /* Walcuray's level: its value */
            for (j = 0; j <= w[1] && pg->levels[j] != b; j++)
                ;
            b = j;
        }
        v[k] = b <= w[1] ? b : w[2];
        bars[k] = x018_bar_new(win, 0xA0, 20 + 16 * k, s1st_div(v[k] * 63, w[1]));
        t = cfg_skip(t, 2 + w[1]);                  /* past the label, the help and all but the last value's name */
    }
}

/* row K's value V into the game state: V + 1, or Walcuray's level + 1, in the row's nibble or byte. In x018_flags' dead tail */
HELPER(0x06088340)
ORIG(0x06088340) void x018_cfg_store(s32 k, s32 v)
{
    const CfgPage *pg = &x018_cfg;
    const u8 *w = pg->row[k];
    u8 *p = CFG_STATE + 0xF0 + w[0];
    u32 x = (w[3] & 1 ? pg->levels[v] : v) + 1;
    if (w[3] & 8)
        *p = x;
    else if (w[3] & 4)
        *p = (*p & 15) | x << 4;
    else
        *p = (*p & 0xF0) | x;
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
 * (OPT_CONFIG_PAGE, 24 Nov 2026) L or R closes the window and opens the second page (page 1) in a new one, and back, each
 * page's cursor kept: the same window, sliders and keys, its rows from x018_cfg (the title, each row's label, a slider, the
 * value's name; the row's help line at the top); a change goes to the game state at once (the value + 1, or Walcuray's
 * level + 1, in the row's nibble or byte: config_page.h), and nothing is written until a value changes (0 stays "the
 * build's default"). No sound test from the second page */
ORIG(0x060895C8) s32 x018_options(void)
{
    u8 v[11], *pv;
    Bar *bars[11];
    u32 win, cursor;
    s32 item = 0, last, flags, test, dy, k, steps;
#if CFG_ITEMS
    const CfgPage *pg = &x018_cfg;
    const char *s[CFG_ITEMS];
    const u8 *w;
    s32 page = 0, other = 0;
#endif

    for (;;) {
        test = 0;
        last = 9;
        if (OPTIONS_PLUS) last = 10;
        s1st_load_part(x002_chapter_file(), PALETTE_BUF, 0, 0x800);
        win = x003_export2(0xA0, 120, 300, 200, test);
        if (!win) return 0;
        x018_bars_init();
#if CFG_ITEMS
        if (page) {                                 /* the second page: the title, then each row's label, value and slider */
            last = CFG_ITEMS - 1;
            x018_cfg_open(win, v, bars, s);
        } else
#endif
        {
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
        if (!OPTIONS_PLUS) dy = 10;
        for (k = 0; k <= 9; k++) {
            steps = s1st_div(v[k] * 63, OPTION_MAX[k]);
            bars[k] = x018_bar_new(win, 0xA0, 20 + 16 * k, steps);
        }
        steps = s1st_div(v[10] * 63, OPTION_MAX[10]);
        bars[10] = x018_bar_new(win, 0xA0, dy * 10 + 0xB4, steps);
        }
        cursor = x003_export32(win, 0, 0x90, 16, test);
        flags = 3;
#if CFG_ITEMS
        if (page) flags = 5;                        /* (the second page writes nothing until a value changes) */
#endif
        while (PAD_HOLD)
            s1st_frame_wait(1);
        s1st_11560();
        s1st_frame_wait(1);
        pv = v + item;
        for (;;) {
#if CFG_ITEMS
            if (page) {
                w = pg->row[item];
                if (flags & 2) {                    /* a value changed: the knob moved, the game state written */
                    x018_bar_move(bars[item], s1st_div(*pv * 63, w[1]), (u32)s1st_div(63, w[1]) >> 3);
                    x018_cfg_store(item, *pv);
                }
                if (flags & 6) {                    /* every value's name */
                    x003_export8(win, 0xF0, 16, 0x168, 0xC0);
                    x003_style_reset();
                    for (k = 0; k < CFG_ITEMS; k++)
                        x003_string((u32)cfg_skip(s[k], 2 + v[k]), win, 0xF0, 20 + 16 * k);
                }
                if (flags & 1) {                    /* the row's help line and the cursor */
                    x003_export8(win, 104, 0, 0x168, 16);
                    x003_string((u32)cfg_skip(s[item], 1), win, 104, 4);
                    x003_export33(cursor, 8, item * 16 + 20, 6);
                }
            } else
#endif
            {
            if (flags & 2) {
                steps = (u32)s1st_div(63, OPTION_MAX[item]) >> 3;
                k = s1st_div(*pv * 63, OPTION_MAX[item]);
                x018_bar_move(bars[item], k, steps);
                x003_export8(win, 0xF0, 16, 0x168, 0xC0);
                GS[0xF8] = v[1];
                x003_style_reset();
                x003_text_at(v[1] + 0x111, win, 0xF0, 36);
                GS[0xFC] = v[0];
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
                if (OPTIONS_PLUS) x003_text_at(v[10] + 0x119, win, 0xF0, 0xB4);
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
            }
            s1st_frame_wait(1);
            s1st_11560();
            flags = 0;
            k = PAD_PRESS;
            if (k & 0x0100) break;
#if CFG_ITEMS
            if (k & 0x0088) {                       /* L or R: the other page */
                test = 2;
                break;
            }
#endif
            if (k & 0x1000) {
                s1st_sound(0x200);
                if (item > 0) {
                    item--;
                    pv--;
                    flags = 1;
                }
            }
            if (PAD_PRESS & 0x2000) {
                if (OPTIONS_PLUS && item == last
#if CFG_ITEMS
                    && !page
#endif
                    ) {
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
                if (*pv <
#if CFG_ITEMS
                    (page ? pg->row[item][1] : OPTION_MAX[item])
#else
                    OPTION_MAX[item]
#endif
                    ) {
                    (*pv)++;
                    flags |= 2;
                }
            }
        }
        x018_bars_free();
        x003_window_close_se(win);
        if (!test) return 0;
#if CFG_ITEMS
        if (test == 2) {                            /* the other page, its cursor where it was */
            page ^= 1;
            k = item;
            item = other;
            other = k;
            continue;
        }
#endif
        x018_sound_test();
    }
}

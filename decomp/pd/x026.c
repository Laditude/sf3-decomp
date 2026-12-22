/* X026 of the Premium Disc (PDJP 6106979 V1.000, file 0x19E, base 0x06078000, 12,824 bytes): Battle Mode's member
 * selection, loaded at 0x06078000 by the Special Battle hub (scene 23, X1BTLPRE.BIN, which calls export 0 and reads
 * no result). The chosen members on the left (3 rows of 4, the hero first and fixed), the force's characters on the
 * right (a 3 x 3 grid, 9 a page, L/R or the cursor past the top or bottom row turning the pages; arrows when there
 * are more pages), the member under the cursor below: name, class, level, HP, MP, attack, defence, agility, move and
 * the rest, its two items' and four spells' icons. A grown version of S3's X026 party screen (decomp/s3/x026.c): its
 * first functions (0x06078038-0x06078104), the HQ menu, the icon helpers and the gold add are the same code at other
 * addresses.
 *
 * Exports (0x06078000 + 12 k): 0 (0x06078104) the screen, until cancel: every force member (X002 force nibble not
 * 0) is put in the reserve (nibble 9) at set-up; confirm on a roster character chooses it (nibble 1; at most 12, the
 * hero included), on a chosen one (not the hero) takes it out again (nibble 9). 1 (0x0607A094) S3's HQ menu (X021's
 * icon menu, labels 0x42-0x45); 2 and 3 (0x0607A348, 0x0607A34C) return 0 (S3's depot withdraw and deposit,
 * emptied); no module or scene file of the PD calls 1-3. Code 0x06078030-0x0607A360 (dead: 0x06078038 and the record
 * readers nothing calls, 0x0607A168-0x0607A35C after export 1), data after it (the icon tables 0x0607A3A8 /
 * 0x0607A4D4, the dot 0x0607A984, the menu's images 0x0607A9C4); variables after the file from 0x0607B218 (below:
 * FACES, GRID, CUR ...).
 *
 * The PD's own module on S3's engine (decomp/pd/pd.h): 1ST's functions and data by S3's addresses (PFN1ST, PD_1ST),
 * the file ids by PDV (FACE32D: PD 0xA9, S3 0xCC; X013: 0x192, 0x1CF; X017: 0x196, 0x1D3). The shared messages it
 * names (0x137, 0x19F + class, 0x81, 0x82, 0x9F-0xA2, 0x4F, 0x58, 0x42-0x45) have the same number in both (the class
 * names from class 0x6B on don't: data/pd_standalone/shared_text.json). Built for the original PD's places with
 * HYBRID_EXTRA_CFLAGS=-DPD_DISC_LAYOUT (tools/decomp/hybrid.py on Work/PD/X026.BIN, --ovl 02700000) and tested
 * against it on states of the original PD (emu/funcdiff.py: captures from Work/tmp/pdphase2/nav9/hub3.state and from
 * the hub's last line before the screen, export 0 on pad paths with FACE32D --load'ed, the dead code on set
 * arguments; --nargs for the PD's 1ST addresses); without the flag the same C builds for the PD Standalone (S3's
 * places). */
#include "sf3.h"
#include "pd.h"
#include "spell_slots.h"   /* OPT_SPELL_SLOTS: the face's four spells through the accessor (SS_ID, SS_LV) */

/* 1ST (S3's addresses, pd.h) */
#define s1st_11560          CALLF(PFN1ST(0x06011560), void, (void))       /* an empty function */
#define s1st_frame_wait     CALLF(PFN1ST(0x060111C0), s32, (s32))         /* n frames */
#define s1st_E59C           CALLF(PFN1ST(0x0600E59C), void, (s32, s32))   /* SGL's byte table 0x060FFDC8: [i] = v */
#define s1st_load_file      CALLF(PFN1ST(0x060124F4), s32, (s32, u32))    /* a file loaded (id, address) */
#define s1st_sound          CALLF(PFN1ST(0x060128E8), s32, (s32))         /* a sound command queued */
#define s1st_decompress     CALLF(PFN1ST(0x06012FF8), s32, (u32, u32))    /* (source, destination) */
#define s1st_text_free      CALLF(PFN1ST(0x060139F8), s32, (s32))         /* a handle freed */
#define s1st_handle_layout  CALLF(PFN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out
                                                                      (handle, w, h, depth, source, 64) */
#define s1st_handle_alloc   CALLF(PFN1ST(0x06013C38), s32, (void))        /* a sprite handle */
#define s1st_debug_print    CALLF(PFN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_debug_value    CALLF(PFN1ST(0x0601431C), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_vdp_queue      CALLF(PFN1ST(0x0601700C), s32, (u32, u32, s32))    /* a copy to VDP memory queued (source,
                                                                      destination, bytes): 0 when the queue is full */
#define PAD_PRESS           MEM16(PD_1ST(0x060214AE))   /* the pad: held */
#define PAD_EDGE            MEM16(PD_1ST(0x060214B0))   /* the pad: newly pressed (the GS button masks) */

/* X002 (0x0602A000) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_nibble         CALLF(0x0602A0FC, u32, (u32))          /* export 21: a 4-bit field (a character's force at
                                                                      4 x id: its group, bit 3 the reserve) */
#define x002_nibble_set     CALLF(0x0602A108, s32, (u32, u32))     /* export 22: that field set */
#define x002_force_fit      CALLF(0x0602A138, s32, (s32))          /* export 26: the active force brought to n (12: the
                                                                      next battle's limit with OPT_RESERVES_ALWAYS) */
#define x002_class_tier     CALLF(0x0602A1BC, s32, (s32))          /* export 37: 2 above class 71, 1 above 31 */
#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +12 the gold, +0x104.. the button
                                                                      masks */

/* X003 (text and windows, 0x06036800) */
#define x003_export0        CALLF(0x06036800, s32, (s32))          /* the text system reset */
#define x003_export2        CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* a window (x, y, w, h, kind) */
#define x003_window_close_se CALLF(0x06036830, void, (u32))        /* export 4: a window closed, with its sound */
#define x003_export6        CALLF(0x06036848, void, (u32))         /* a window's text cleared */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_string         CALLF(0x060368C0, s32, (u32, u32, s32, s32))   /* export 16: an ASCII string at (x, y) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_number         CALLF(0x060368E4, s32, (s32, s32, u32, s32, s32))   /* export 19: (value, digits, window,
                                                                      x, y) */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* export 23: a message argument (value, kind) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_colour         CALLF(0x0603692C, void, (s32))         /* export 25: the text colour */
#define x003_export32       CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* a window's cursor (window, kind,
                                                                      w, h, 0) */
#define x003_export33       CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* its place (record, x, y, z) */
#define x003_export34       CALLF(0x06036998, void, (u32))         /* it removed */

/* X021 (the field menus, 0x06068000) */
#define x021_icon_menu      CALLF(0x060680C0, s32, (u8 *, s32, void *))   /* export 16: the icon menu run */
#define x021_menu_open      CALLF(0x060680CC, s32, (u8 *))         /* export 17: its record made */
#define DOTS_IMG            MEM32(0x06068024)       /* data word 3: 8 x 8 marks (the broken mark at +64) */

/* the module's strings (in the code range) */
#define S_CNO_ERR           0x06078030              /* "CNO ERR" */
#define S_LV                0x0607931C              /* "Lv" */
#define S_HP                0x06079320              /* "HP" */
#define S_SLASH             0x06079324              /* "/" */
#define S_MP                0x06079328              /* "MP" */

/* the module's tables (after the code) */
#define SPELL_ICONS         ((u32 *)0x0607A3A8)     /* the spells' icons: offsets into 0x002E2A32 */
#define ITEM_ICONS          ((u32 *)0x0607A4D4)     /* the items' icons: offsets into 0x002D0000 */
#define SPELL_CG            0x002E2A32
#define ITEM_CG             0x002D0000
#define DOT_IMG             0x0607A984              /* an 8 x 8 image (an empty cell) */
#define MENU_IMG            0x0607A9C4              /* the HQ menu's icons (compressed) */

/* variables (after the module) */
#define DEBUG_VALUE         (*(s32 *)0x0607B218)
#define DOTS                0x0607B21C              /* DOTS_IMG decompressed (128 bytes) */
#define ERR_FLAG            (*(s32 *)0x0607B29C)
#define WIN_INFO            MEM32(0x0607B2A0)       /* the member's window (bottom) */
#define PAGES               MEMS8(0x0607B2A4)       /* the roster's pages (9 characters each) */
#define ICON_CMDS           ((u8 **)0x0607B2B0)     /* the member window's 6 icons: spells 0, 1, item 0, spells 2,
                                                       3, item 1 */
#define DOT_LAYOUT          MEMS32(0x0607B2C8)      /* DOT_IMG laid out */
#define GRID_CMDS           ((u8 **)0x0607B2D0)     /* the roster window's 9 face sprites */
#define PAGE                MEMS8(0x0607B2F4)       /* the roster's page shown */
#define PAGE_FIRST(p)       (*(s8 *)(0x0607B300 + 2 * (p)))   /* a page's first and last character */
#define PAGE_LAST(p)        (*(s8 *)(0x0607B301 + 2 * (p)))
#define FACES               ((u8 *)0x0607B310)      /* the characters 0-59: 76-byte records (FACE_*) */
#define WIN_ROSTER          MEM32(0x0607C4E0)       /* the roster's window (right) */
#define PAGE0_N             MEM8(0x0607C4E4)        /* the characters on the first page (at most 9) */
#define CHOSEN_CMDS         ((u8 **)0x0607C4F0)     /* the chosen window's 12 face sprites */
#define ARROWS              ((u32 *)0x0607C520)     /* the roster's page arrows (up, down) */
#define DOT_HANDLE          MEMS32(0x0607C528)
#define HERO_CELL           ((s8 *)0x0607C52C)      /* the hero's cell: col, row (0, 0) */
#define WIN_CHOSEN          MEM32(0x0607C530)       /* the chosen members' window (left) */
#define CELL_X(r, c)        (*(s16 *)(0x0607C540 + (r) * 28 + (c) * 4))   /* the cursor's place by cell: [3 rows][7] */
#define CELL_Y(r, c)        (*(s16 *)(0x0607C542 + (r) * 28 + (c) * 4))
#define CUR                 ((s8 *)0x0607C598)      /* the cursor */
#define CUR_LIST            CUR[0]                  /* the cell's list: 1 the chosen, 2 the roster */
#define CUR_MODE            CUR[1]
#define CUR_COL             CUR[2]                  /* 0-3 the chosen, 4-6 the roster */
#define CUR_ROW             CUR[3]
#define CUR_W               (*(s16 *)(CUR + 4))     /* 36 */
#define CUR_Z               (*(s16 *)(CUR + 6))     /* 23 */
#define FACE_OFFS           ((s32 *)0x0607C5A0)     /* FACE32D's picture offsets: [60 characters][4 tiers] */
#define CURSOR              MEM32(0x0607C960)       /* the cursor (X003 export 32) */
#define GRID                ((s8 *)0x0607C970)      /* the cells' ids: [3 rows][7] (cols 0-3 the chosen, 4-6 the
                                                       roster page; -1 empty) */
#define CHOSEN_N            MEM8(0x0607C985)        /* the members chosen (the hero too) */
#define MENU                ((u8 *)0x0607C990)      /* the HQ menu's record (X021) */

/* a face record (FACES + 76 id) */
#define FACE(id)            (FACES + (id) * 76)
#define FACE_FLAG(f)        (*(s8 *)((f) + 0))      /* -1 not in the force, 0 in the roster, 1 chosen */
#define FACE_PAGE(f)        (*(s8 *)((f) + 1))      /* its roster page */
#define FACE_HANDLE(f)      (*(s32 *)((f) + 4))     /* the 32 x 32 face (-1 none) */
#define FACE_LAYOUT(f)      (*(s32 *)((f) + 8))
#define FACE_ITEM(f, k)     (*(s32 *)((f) + 12 + 4 * (k)))   /* the two items (record +0x2C, +0x2E) */
#define FACE_ITEM_H(f, k)   (*(s32 *)((f) + 20 + 4 * (k)))   /* their 24 x 24 icons (-1 none) */
#define FACE_ITEM_L(f, k)   (*(s32 *)((f) + 28 + 4 * (k)))
#define FACE_SPELL(f, k)    ((f)[36 + 2 * (k)])     /* the four spells (record +0x24..: id, level) */
#define FACE_SPELL_H(f, k)  (*(s32 *)((f) + 44 + 4 * (k)))   /* their icons (-1 none) */
#define FACE_SPELL_L(f, k)  (*(s32 *)((f) + 60 + 4 * (k)))

#define FACE_FILE           0x06080000              /* FACE32D loaded */
#define BUF                 0x060B0000              /* an icon decompressed */
#define M_W(m, off)         (*(s32 *)((u8 *)(m) + (off)))

ORIG(0x06078070) u8 *x026_rec_field(s32 id, s32 off);
ORIG(0x060780A0) u8 x026_rec_u8(s32 id, s32 off);
ORIG(0x060780B4) s16 x026_rec_s16(s32 id, s32 off);
ORIG(0x06078224) void x026_setup(void);
ORIG(0x060782FC) void x026_roster(void);
ORIG(0x06078400) void x026_grid_build(void);
ORIG(0x060784DC) void x026_face_fill(s32 id);
ORIG(0x060787B4) void x026_broken_mark(u32 dst, u32 item);
ORIG(0x06078820) void x026_faces_load(s32 mode);
ORIG(0x060789B0) void x026_dot_make(void);
ORIG(0x060789F4) void x026_windows_open(void);
ORIG(0x06078A54) void x026_sprites_make(void);
ORIG(0x06078D48) void x026_cells_draw(void);
ORIG(0x06078E14) void x026_cursor_init(void);
ORIG(0x06078F6C) void x026_cell_draw(s32 list, s32 idx, s32 id);
ORIG(0x0607932C) void x026_info_draw(s32 id);
ORIG(0x060795F0) void x026_cursor_move(s32 dir);
ORIG(0x06079984) void x026_arrows(s32 k);
ORIG(0x06079A28) void x026_scroll(s32 dir, s32 move);
ORIG(0x06079C98) s32 x026_confirm(s32 key);
ORIG(0x06079EFC) void x026_cells_redraw(void);
ORIG(0x06079F9C) void x026_close(void);
ORIG(0x0607A35C) __attribute__((noipa)) void x026_gold_draw(s32 n, s32 mode);


/* an error left on the debug screen (nothing refers to it) */
ORIG(0x06078038) void x026_cno_err(void)
{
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

/* export 0: the screen, set up, then the pad until cancel leaves (left, right, up, down move the cursor, L and R turn
 * the roster's pages, confirm adds or takes out a member); then closed */
ORIG(0x06078104) void x026_screen(void)
{
    x003_export0(0);
    x026_setup();
    x026_windows_open();
    x026_sprites_make();
    x026_cells_draw();
    x026_cursor_init();
    for (;;) {
        s1st_11560();
        if (PAD_PRESS & 0x4000) x026_cursor_move(0);
        if (PAD_PRESS & 0x8000) x026_cursor_move(1);
        if (PAD_PRESS & 0x1000) x026_cursor_move(2);
        if (PAD_PRESS & 0x2000) x026_cursor_move(3);
        if (PAD_PRESS & 8) x026_cursor_move(4);
        if (PAD_PRESS & 0x80) x026_cursor_move(5);
        if ((u16)(PAD_EDGE & *(u16 *)(GS + 0x104))) x026_confirm(1);
        if ((u16)(PAD_EDGE & *(u16 *)(GS + 0x106)) && x026_confirm(0) == -1) break;
        s1st_frame_wait(1);
    }
    x026_close();
}

/* the face records emptied, SGL's byte [-5] = 19, the roster and the grid, FACE32D (its offsets, its palette into
 * CRAM 0x25F00200), the hero's face, the dot */
ORIG(0x06078224) void x026_setup(void)
{
    s32 i, j;
    s32 *src;
    u8 *f;

    for (i = 0; i <= 59; i++) {
        f = FACE(i);
        FACE_HANDLE(f) = -1;
        FACE_ITEM_H(f, 0) = -1;
        FACE_ITEM_H(f, 1) = -1;
        FACE_SPELL_H(f, 0) = -1;
        FACE_SPELL_H(f, 1) = -1;
        FACE_SPELL_H(f, 2) = -1;
        FACE_SPELL_H(f, 3) = -1;
    }
    s1st_E59C(-5, 19);
    x026_roster();
    x026_grid_build();
    if (OPT(RESERVES_ALWAYS)) {                 /* the chosen ones (x026_roster) in id order, the hero too (RA2) */
        j = 0;
        for (i = 0; i <= 59; i++)
            if (FACE_FLAG(FACE(i)) == 1 && j <= 11) {
                GRID[(j >> 2) * 7 + (j & 3)] = i;
                j++;
            }
    }
    s1st_load_file(PDV(0xCC, 0xA9), FACE_FILE);         /* FACE32D.DAT */
    src = (s32 *)FACE_FILE;
    for (i = 0; i <= 59; i++)
        for (j = 0; j <= 3; j++) FACE_OFFS[i * 4 + j] = *src++;
    if (!s1st_vdp_queue((u32)(src + 16), 0x25F00200, 0x200)) for (;;);
    x026_faces_load(0);
    x026_dot_make();
}

/* the roster: the hero chosen; every other character with a force nibble put in the reserve (9) and on a page (9
 * a page: each page's first and last), the rest marked out of the force. OPT_RESERVES_ALWAYS (the user, round 41, R10 B:
 * the picker takes the new reserve/limit logic): the force kept as it is (group 1, active or reserve), then fitted to the
 * next battle's limit by X002 (12 on the PD: the lowest levels to the reserve, the highest brought in, the leader kept),
 * and its active members chosen. Round 42, RA2 ("there should really be no rule for the PD, any team should be viable and
 * the highest ID member would be the leader for those battles"): the hero (0) is no longer chosen and fixed; he is on the
 * pages with the others (id 0 first) and active only as the force has him. The leader: x012_battle_deploy */
ORIG(0x060782FC) void x026_roster(void)
{
    s32 id, k;
    u8 *f;

    FACE_FLAG(FACES) = 1;
    CHOSEN_N = OPT(RESERVES_ALWAYS) ? 0 : 1;
    PAGE0_N = 0;
    PAGE = 0;
    PAGES = 0;
    k = 0;
    for (id = OPT(RESERVES_ALWAYS) ? 0 : 1; id <= 59; id++) {
        f = FACE(id);
        if (x002_nibble(id * 4)) {
            if (OPT(RESERVES_ALWAYS)) x002_nibble_set(id * 4, (x002_nibble(id * 4) & 8) | 1);
            else x002_nibble_set(id * 4, 9);
            FACE_FLAG(f) = 0;
            FACE_PAGE(f) = PAGE;
            if (PAGE0_N <= 8) PAGE0_N++;
            if (k == 0) PAGE_FIRST(PAGE) = id;
            k = (s8)(k + 1);
            PAGE_LAST(PAGE) = id;
            if (k > 8) {
                PAGES++;
                k = 0;
                PAGE++;
            }
        } else
            FACE_FLAG(f) = -1;
    }
    if (k > 0) PAGES++;
    PAGE = 0;
    if (OPT(RESERVES_ALWAYS)) {
        x002_force_fit(12);
        for (id = 0; id <= 59; id++) {
            f = FACE(id);
            if (FACE_FLAG(f) == 0 && !(x002_nibble(id * 4) & 8)) {
                FACE_FLAG(f) = 1;
                CHOSEN_N++;
            }
        }
    }
}

/* the grid: the chosen cells empty but the hero's (0, 0); the roster cells the force's first 9. OPT_RESERVES_ALWAYS
 * (RA2): no hero cell (HERO_CELL -1, -1), the hero on the roster's pages; x026_setup fills the chosen cells */
ORIG(0x06078400) void x026_grid_build(void)
{
    s32 row, col, id;

    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 3; col++) GRID[row * 7 + col] = -1;
    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 2; col++) GRID[row * 7 + 4 + col] = -1;
    HERO_CELL[0] = OPT(RESERVES_ALWAYS) ? -1 : 0;
    HERO_CELL[1] = OPT(RESERVES_ALWAYS) ? -1 : 0;
    if (!OPT(RESERVES_ALWAYS)) GRID[0] = 0;
    row = 0;
    col = 0;
    for (id = OPT(RESERVES_ALWAYS) ? 0 : 1; id <= 59; id++) {
        if (FACE_FLAG(FACE(id)) == -1) continue;
        GRID[row * 7 + 4 + col] = id;
        if (id >= 59) return;
        col = (s8)(col + 1);
        if (col > 2) {
            row = (s8)(row + 1);
            col = 0;
            if (row > 2) return;
        }
    }
}

/* an item's or a spell's icon decompressed into BUF and laid out (24 x 24) */
#define ICON_MAKE(h, l, src)                                                                                           \
    do {                                                                                                               \
        s1st_decompress((src), BUF);                                                                                   \
        h = s1st_handle_alloc();                                                                                       \
        l = s1st_handle_layout(h, 24, 24, 2, BUF, 64);                                                                 \
    } while (0)

/* a character's record read into its face record (its items, its spells and their levels) and the icons it hasn't
 * got made: the items' (a broken one with the mark), the spells' */
ORIG(0x060784DC) void x026_face_fill(s32 id)
{
    u8 *f, *p;
    s32 k, it;

    id = (s8)id;
    f = FACE(id);
    if (FACE_FLAG(f) == -1) return;
    FACE_ITEM(f, 0) = *(s16 *)x026_rec_field(id, -84);
    FACE_ITEM(f, 1) = *(s16 *)(x026_rec_field(id, -84) + 2);
#if OPT_SPELL_SLOTS
    for (k = 0; k < SS_SHOWN; k++) {                  /* slots 0-3 through the accessor (the face shows four until phase 2) */
        f[36 + 2 * k] = (u8)SS_ID(id, (u8 *)0, k);
        f[37 + 2 * k] = SS_LV(id, (u8 *)0, k);
    }
    (void)p;
#else
    for (k = 0; k <= 6; k += 2) {
        p = x026_rec_field(id, -92);
        f[36 + k] = p[k];
        f[37 + k] = p[k + 1];
    }
#endif
    for (k = 0; k <= 1; k++)
        if (FACE_ITEM_H(f, k) == -1) {
            it = FACE_ITEM(f, k);
            s1st_decompress(ITEM_ICONS[it & ITEM_ID_MASK] + ITEM_CG, BUF);
            if (FACE_ITEM(f, k) & ITEM_ID_MASK) x026_broken_mark(BUF, FACE_ITEM(f, k));
            FACE_ITEM_H(f, k) = s1st_handle_alloc();
            FACE_ITEM_L(f, k) = s1st_handle_layout(FACE_ITEM_H(f, k), 24, 24, 2, BUF, 64);
        }
    for (k = 0; k <= 3; k++)
        if (FACE_SPELL_H(f, k) == -1)
            ICON_MAKE(FACE_SPELL_H(f, k), FACE_SPELL_L(f, k), SPELL_ICONS[FACE_SPELL(f, k)] + SPELL_CG);
}

/* a broken item's icon (item bit 14) gets the mark (8 x 8) at its bottom right (dst: a 24 x 24 picture) */
ORIG(0x060787B4) void x026_broken_mark(u32 dst, u32 item)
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
}

/* the faces: mode 0 the hero's, then (0, 1) those of the roster page's characters not chosen yet; 2 those of the
 * characters on other pages, not chosen, freed (with their icons) */
ORIG(0x06078820) void x026_faces_load(s32 mode)
{
    s32 id, *off;
    u8 *f;

    mode = (s8)mode;
    if (mode == 0 && FACE_HANDLE(FACES) == -1) {
        off = FACE_OFFS + (s8)x002_class_tier(0);
        if (*off > 0) {
            FACE_HANDLE(FACES) = s1st_handle_alloc();
            FACE_LAYOUT(FACES) = s1st_handle_layout(FACE_HANDLE(FACES), 32, 32, 2, *off + FACE_FILE, 64);
            x026_face_fill(0);
        }
    }
    if (mode == 2) {
        for (id = 1; id <= 59; id++) {
            f = FACE(id);
            if (FACE_PAGE(f) != PAGE && FACE_FLAG(f) == 0 && FACE_HANDLE(f) != -1) {
                s1st_text_free(FACE_HANDLE(f));
                FACE_HANDLE(f) = -1;
                s1st_text_free(FACE_ITEM_H(f, 0));
                FACE_ITEM_H(f, 0) = -1;
                s1st_text_free(FACE_ITEM_H(f, 1));
                FACE_ITEM_H(f, 1) = -1;
                s1st_text_free(FACE_SPELL_H(f, 0));
                FACE_SPELL_H(f, 0) = -1;
                s1st_text_free(FACE_SPELL_H(f, 1));
                FACE_SPELL_H(f, 1) = -1;
                s1st_text_free(FACE_SPELL_H(f, 2));
                FACE_SPELL_H(f, 2) = -1;
                s1st_text_free(FACE_SPELL_H(f, 3));
                FACE_SPELL_H(f, 3) = -1;
            }
        }
        return;
    }
    for (id = 1; id <= 59; id++) {
        f = FACE(id);
        if (((FACE_PAGE(f) == PAGE && FACE_FLAG(f) == 0) || (OPT(RESERVES_ALWAYS) && FACE_FLAG(f) == 1)) &&
            FACE_HANDLE(f) == -1) {
            off = FACE_OFFS + id * 4 + (s8)x002_class_tier(id);
            if (*off > 0) {
                FACE_HANDLE(f) = s1st_handle_alloc();
                FACE_LAYOUT(f) = s1st_handle_layout(FACE_HANDLE(f), 32, 32, 2, *off + FACE_FILE, 64);
                x026_face_fill(id);
            }
        }
    }
}

/* the dot (an empty cell) laid out */
ORIG(0x060789B0) void x026_dot_make(void)
{
    s32 h = s1st_handle_alloc();

    DOT_HANDLE = h;
    DOT_LAYOUT = s1st_handle_layout(h, 8, 8, 2, DOT_IMG, 64);
}

/* the three windows: the chosen members', the roster's, the member's */
ORIG(0x060789F4) void x026_windows_open(void)
{
    WIN_CHOSEN = x003_export2(0x5D, 0x48, 0x95, 0x65, 0);
    WIN_ROSTER = x003_export2(0xED, 0x48, 0x71, 0x65, 0);
    WIN_INFO = x003_export2(0x9C, 0xB0, 0x112, 0x51, 0);
}

/* a sprite command: the dot at (x, y) */
static inline __attribute__((always_inline)) void cmd_fill(u8 *c, s32 x, s32 y, s32 mode)
{
    *(s16 *)(c + 8) = x;
    *(s16 *)(c + 10) = y;
    *(u32 *)(c + 12) = 0xFFFF;
    *(s16 *)(c + 16) = 2;
    *(s16 *)(c + 20) = 0xA0;
    *(s16 *)(c + 22) = mode;
    *(s16 *)(c + 26) = 0x108;
    *(s16 *)(c + 24) = DOT_LAYOUT >> 3;
    *(s16 *)(c + 44) = 0;
    *(s16 *)(c + 46) = 0;
}

/* the sprite commands: 12 in the chosen window, 9 in the roster's, 6 in the member's (none free: a hang) */
ORIG(0x06078A54) void x026_sprites_make(void)
{
    s32 i;
    u8 *c;

    for (i = 0; i <= 11; i++) {
        c = CHOSEN_CMDS[i] = x003_cmd_new();
        if (!c) for (;;);
        cmd_fill(c, (s8)(i % 4) * 36 + 20, (s8)(i / 4) * 34 + 18, 0x2100);
        x003_cmd_link(WIN_CHOSEN, c, 2);
    }
    for (i = 0; i <= 8; i++) {
        c = GRID_CMDS[i] = x003_cmd_new();
        if (!c) for (;;);
        cmd_fill(c, (s8)(i % 3) * 36 + 20, (s8)(i / 3) * 34 + 18, 0x2100);
        x003_cmd_link(WIN_ROSTER, c, 2);
    }
    for (i = 0; i <= 5; i++) {
        c = ICON_CMDS[i] = x003_cmd_new();
        if (!c) for (;;);
        cmd_fill(c, i % 3 == 0 ? 0xC2 : i % 3 == 1 ? 0xDE : 0x102, i < 3 ? 41 : 67, 0x2000);
        x003_cmd_link(WIN_INFO, c, 2);
    }
}

/* every cell drawn (the chosen ones, the roster's first page), then the member's icons for the hero */
ORIG(0x06078D48) void x026_cells_draw(void)
{
    s32 row, col, k;

    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 3; col++) {
            k = row * 4 + col;
            x026_cell_draw(1, k, k < CHOSEN_N ? GRID[row * 7 + col] : -1);
        }
    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 2; col++) {
            k = row * 3 + col;
            x026_cell_draw(2, k, k < PAGE0_N ? GRID[row * 7 + 4 + col] : -1);
        }
    x026_cell_draw(3, -1, 0);
}

/* the cursor: the cells' places (the chosen ones' from (2, -1), the roster's from (0xA4, -1), 36 x 34 apart), on the
 * roster's first cell, the member's window for it, the down arrow when there are more pages */
ORIG(0x06078E14) void x026_cursor_init(void)
{
    s32 row, col;

    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 3; col++) {
            CELL_X(row, col) = col * 36 + 2;
            CELL_Y(row, col) = row * 34 - 1;
        }
    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 2; col++) {
            CELL_X(row, col + 4) = col * 36 + 0xA4;
            CELL_Y(row, col + 4) = row * 34 - 1;
        }
    CUR_LIST = 2;
    CUR_MODE = 0;
    CUR_COL = 4;
    CUR_ROW = 0;
    CUR_W = 36;
    CUR_Z = 23;
    CURSOR = x003_export32(WIN_CHOSEN, 0, 36, 36, 0);
    x003_export33(CURSOR, CELL_X(CUR_ROW, CUR_COL), CELL_Y(CUR_ROW, CUR_COL), CUR_Z);
    x026_info_draw(GRID[CUR_ROW * 7 + CUR_COL]);
    if (PAGES > 1) x026_arrows(1);
}

/* a command shows the dot, or a picture (+20 its colour mode, +26 its size) */
static inline __attribute__((always_inline)) void cmd_pic(u8 *c, s32 a, s32 size, s32 layout)
{
    *(s16 *)(c + 20) = a;
    *(s16 *)(c + 26) = size;
    *(s16 *)(c + 24) = layout >> 3;
    *(s16 *)(c + 46) = 0;
}
#define cmd_dot(c, a)       cmd_pic((c), (a), 0x108, DOT_LAYOUT)
/* the member window's icon: the item's or spell's (24 x 24), the dot when there is none */
#define cmd_icon(c, has, layout) ((has) ? cmd_pic((c), 0xA0, 0x318, (layout)) : cmd_dot((c), 0xA0))

/* a cell drawn: list 1 a chosen member's face (cell idx), 2 a roster face (greyed when chosen), the dot when empty
 * (-1) or with no picture; list 3 the member id's six icons in the member's window */
ORIG(0x06078F6C) void x026_cell_draw(s32 list, s32 idx, s32 id)
{
    u8 *f, *c;

    list = (s8)list;
    if (list == 1) {
        c = CHOSEN_CMDS[idx];
        if (id == -1)
            cmd_dot(c, 0xA0);
        else if (FACE_OFFS[id * 4 + (s8)x002_class_tier(id)] == -1)
            cmd_dot(CHOSEN_CMDS[idx], 0xE0);
        else
            cmd_pic(CHOSEN_CMDS[idx], 0xE0, 0x420, FACE_LAYOUT(FACE(id)));
    } else if (list == 2) {
        c = GRID_CMDS[idx];
        if (id == -1)
            cmd_dot(c, 0xA0);
        else if (FACE_OFFS[id * 4 + (s8)x002_class_tier(id)] == -1)
            cmd_dot(GRID_CMDS[idx], 0xE0);
        else {
            f = FACE(id);
            c = GRID_CMDS[idx];
            if (FACE_FLAG(f) == 1) {
                *(s16 *)(c + 22) = 0x2900;
                *(s16 *)(c + 20) = 0xE0;
            }
            if (FACE_FLAG(f) == 0) {
                *(s16 *)(c + 22) = 0x2100;
                *(s16 *)(c + 20) = 0xE0;
            }
            *(s16 *)(c + 26) = 0x420;
            *(s16 *)(c + 24) = FACE_LAYOUT(f) >> 3;
            *(s16 *)(c + 46) = 0;
        }
    } else if (list == 3) {
        f = FACE(id);
        cmd_icon(ICON_CMDS[2], FACE_ITEM(f, 0), FACE_ITEM_L(f, 0));
        cmd_icon(ICON_CMDS[5], FACE_ITEM(f, 1), FACE_ITEM_L(f, 1));
        cmd_icon(ICON_CMDS[0], FACE_SPELL(f, 0), FACE_SPELL_L(f, 0));
        cmd_icon(ICON_CMDS[1], FACE_SPELL(f, 1), FACE_SPELL_L(f, 1));
        cmd_icon(ICON_CMDS[3], FACE_SPELL(f, 2), FACE_SPELL_L(f, 2));
        cmd_icon(ICON_CMDS[4], FACE_SPELL(f, 3), FACE_SPELL_L(f, 3));
    }
}

/* the member's window: name, class, level, HP, MP, attack, defence, agility, move and the rest (X002 record), then
 * the spells' and items' icons (labels 0x4F, 0x58) */
ORIG(0x0607932C) void x026_info_draw(s32 id)
{
    id = (s16)id;
    x003_export6(WIN_INFO);
    x003_style_reset();
    x003_colour(6);
    x003_msg_arg_set(id, 1);
    x003_text_at(0x137, WIN_INFO, 4, 0);
    x003_colour(4);
    x003_text_at(x026_rec_u8(id, -8) + 0x19F, WIN_INFO, 106, 0);
    x003_colour(6);
    x003_string(S_LV, WIN_INFO, 0xD2, 0);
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
    x003_text_at(0x4F, WIN_INFO, 0xC2, 13);
    x026_cell_draw(3, 0, id);
    x026_cell_draw(3, 1, id);
    x026_cell_draw(3, 3, id);
    x026_cell_draw(3, 4, id);
    x003_text_at(0x58, WIN_INFO, 0xF2, 13);
    x026_cell_draw(3, -1, id);
}

/* the cursor put on the current cell (with the move sound) and the member's window for it */
static inline __attribute__((always_inline)) void cur_place(void)
{
    s1st_sound(0x200);
    x003_export33(CURSOR, CELL_X(CUR_ROW, CUR_COL), CELL_Y(CUR_ROW, CUR_COL), CUR_Z);
    x026_info_draw(GRID[CUR_ROW * 7 + CUR_COL]);
}

/* the pad: 0 left, 1 right, 2 up, 3 down, 4 L, 5 R. Left from the roster onto an empty chosen cell goes back to the
 * last chosen member; right from the chosen ones onto an empty cell goes to the roster's column 0 (its lowest filled
 * row), stays when the roster is empty; up past the top / down past the bottom of the roster turns the page (the
 * cursor to the other end), down onto an empty cell stays; L / R turn the page */
ORIG(0x060795F0) void x026_cursor_move(s32 dir)
{
    s32 old, c;

    dir = (s8)dir;
    if (dir == 0) {
        c = (s8)(CUR_COL - 1);
        CUR_COL = c;
        if (c < 0) {
            CUR_COL = 0;
            return;
        }
        if (GRID[CUR_ROW * 7 + c] == -1 && CUR_LIST == 2)
            do {
                if (--CUR_COL < 0) {
                    CUR_COL = 3;
                    CUR_ROW--;
                }
            } while (GRID[CUR_ROW * 7 + CUR_COL] == -1);
        cur_place();
        CUR_LIST = CUR_COL > 3 ? 2 : 1;
    } else if (dir == 1) {
        old = CUR_COL;
        c = (s8)(old + 1);
        CUR_COL = c;
        if (c > 6) {
            CUR_COL = old;
            return;
        }
        if (GRID[CUR_ROW * 7 + c] == -1) {
            if (CUR_LIST != 1) {
                CUR_COL--;
                return;
            }
            if (!PAGE0_N) {
                CUR_COL = old;
                return;
            }
            CUR_COL = 4;
            while (GRID[CUR_ROW * 7 + 4] == -1) CUR_ROW--;
        }
        cur_place();
        CUR_LIST = CUR_COL > 3 ? 2 : 1;
    } else if (dir == 2) {
        old = CUR_ROW;
        c = (s8)(old - 1);
        CUR_ROW = c;
        if (c < 0) {
            CUR_ROW = old;
            if (CUR_LIST == 2 && PAGES > 1) x026_scroll(0, 1);
            return;
        }
        cur_place();
    } else if (dir == 3) {
        old = CUR_ROW;
        c = (s8)(old + 1);
        CUR_ROW = c;
        if (c > 2) {
            CUR_ROW = old;
            if (CUR_LIST == 2 && PAGES > 1) x026_scroll(1, 1);
            return;
        }
        if (GRID[c * 7 + CUR_COL] == -1) {
            CUR_ROW = old;
            return;
        }
        cur_place();
    } else if (dir == 4) {
        if (PAGES > 1) x026_scroll(0, 0);
    } else if (dir == 5) {
        if (PAGES > 1) x026_scroll(1, 0);
    }
}

/* the roster's page arrows: 0 the up one made, 1 the down one, 2 / 3 removed */
ORIG(0x06079984) void x026_arrows(s32 k)
{
    u32 a;

    k = (s8)k;
    if (k == 0) {
        a = ARROWS[0] = x003_export32(WIN_ROSTER, 1, 0xC000, 0, 0);
        x003_export33(a, 60, -42, 0);
    }
    if (k == 1) {
        ARROWS[1] = x003_export32(WIN_ROSTER, 1, 0x4000, 0, 0);
        x003_export33(ARROWS[1], 60, 42, 0);
    }
    if (k == 2) x003_export34(ARROWS[0]);
    if (k == 3) x003_export34(ARROWS[1]);
}

/* the roster's page turned (dir 0 back, 1 on; move: the cursor row with it, to the other end), the arrows kept
 * right, the page's characters into the roster cells; the cursor off an empty cell (up, then left), the faces of
 * the page loaded and of the others freed, the cells and the member's window drawn */
ORIG(0x06079A28) void x026_scroll(s32 dir, s32 move)
{
    s32 row, col, id;

    dir = (s8)dir;
    move = (s8)move;
    if (dir == 0) {
        if (!PAGE) return;
        if (PAGE == PAGES - 1) x026_arrows(1);
        if (!--PAGE) x026_arrows(2);
        if (move) CUR_ROW += 2;
    }
    if (dir == 1) {
        if (PAGE == PAGES - 1) return;
        if (!PAGE) x026_arrows(0);
        if (++PAGE == PAGES - 1) x026_arrows(3);
        if (move) CUR_ROW -= 2;
    }
    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 2; col++) GRID[row * 7 + 4 + col] = -1;
    s1st_sound(0x203);
    id = PAGE_FIRST(PAGE);
    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 2; col++) {
            if (id > PAGE_LAST(PAGE)) continue;
            while (FACE_FLAG(FACE(id)) == -1) id = (s8)(id + 1);
            GRID[row * 7 + 4 + col] = id;
            id = (s8)(id + 1);
        }
    if (GRID[CUR_ROW * 7 + CUR_COL] == -1)
        for (;;) {
            if (--CUR_ROW < 0) CUR_ROW = 0;
            if (GRID[CUR_ROW * 7 + CUR_COL] != -1) break;
            if (!CUR_ROW) {
                do CUR_COL--; while (GRID[CUR_COL] == -1);
                break;
            }
        }
    x026_faces_load(1);
    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 2; col++) x026_cell_draw(2, row * 3 + col, GRID[row * 7 + 4 + col]);
    x026_faces_load(2);
    x003_export33(CURSOR, CELL_X(CUR_ROW, CUR_COL), CELL_Y(CUR_ROW, CUR_COL), CUR_Z);
    x026_info_draw(GRID[CUR_ROW * 7 + CUR_COL]);
}

/* key 1 (confirm): on a chosen member (not the hero) it goes back to the roster (force nibble 9; the chosen ones
 * after it move up a cell), on a roster character not chosen it is chosen (nibble 1, the first empty chosen cell;
 * at most 12; else the buzz). Returns 0; -1 for key 0 (cancel: the screen ends). OPT_RESERVES_ALWAYS (RA2): any chosen
 * member can be taken out but the last one (a battle needs one) */
ORIG(0x06079C98) s32 x026_confirm(s32 key)
{
    s32 c, r, pc, pr;

    key = (s8)key;
    if (key == 1) {
        if (CUR_LIST == 1) {
            if ((CUR_COL == HERO_CELL[0] && CUR_ROW == HERO_CELL[1]) || (OPT(RESERVES_ALWAYS) && CHOSEN_N <= 1)) {
                s1st_sound(0x202);
                return 0;
            }
            s1st_sound(0x201);
            c = CUR_COL;
            r = CUR_ROW;
            pc = c;
            pr = r;
            x002_nibble_set(GRID[r * 7 + c] * 4, 9);
            FACE_FLAG(FACE(GRID[r * 7 + c])) = 0;
            GRID[r * 7 + c] = -1;
            CHOSEN_N--;
            for (;;) {
                c = (s8)(c + 1);
                if (c > 3) {
                    r = (s8)(r + 1);
                    if (r > 2) break;
                    c = 0;
                }
                GRID[pr * 7 + pc] = GRID[r * 7 + c];
                GRID[r * 7 + c] = -1;
                pr = r;
                pc = c;
            }
            x026_cells_redraw();
            r = CUR_ROW;
            if (GRID[r * 7 + CUR_COL] == -1) {
                if (--CUR_COL < 0) {
                    CUR_COL = 3;
                    CUR_ROW = r - 1;
                }
                x003_export33(CURSOR, CELL_X(CUR_ROW, CUR_COL), CELL_Y(CUR_ROW, CUR_COL), CUR_Z);
            }
        }
        if (CUR_LIST == 2) {
            if (CHOSEN_N > 11) {
                s1st_sound(0x202);
                return 0;
            }
            c = CUR_COL;
            r = CUR_ROW;
            if (FACE_FLAG(FACE(GRID[r * 7 + c]))) {
                s1st_sound(0x202);
                return 0;
            }
            s1st_sound(0x201);
            x002_nibble_set(GRID[r * 7 + c] * 4, 1);
            FACE_FLAG(FACE(GRID[r * 7 + c])) = 1;
            pc = 0;
            pr = 0;
            do {
                pc = (s8)(pc + 1);
                if (pc > 3) {
                    pc = 0;
                    pr = (s8)(pr + 1);
                }
            } while (GRID[pr * 7 + pc] != -1);
            GRID[pr * 7 + pc] = GRID[r * 7 + c];
            CHOSEN_N++;
            x026_cells_redraw();
        }
    }
    return key ? 0 : -1;
}

/* every chosen and roster cell drawn again */
ORIG(0x06079EFC) void x026_cells_redraw(void)
{
    s32 row, col;

    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 3; col++) x026_cell_draw(1, row * 4 + col, GRID[row * 7 + col]);
    for (row = 0; row <= 2; row++)
        for (col = 0; col <= 2; col++) x026_cell_draw(2, row * 3 + col, GRID[row * 7 + 4 + col]);
}

/* the screen closed: the cursor, the windows, every face and icon freed, the modules it overwrote (X013 at
 * 0x06080000, X017 at 0x06088000) loaded again, SGL's byte [-5] = 31. (OPT_RESERVES_ALWAYS, RA2: the battle's leader, the
 * highest id chosen, is set when the battle deploys, x012_battle_deploy, not here: the hub's field places game state
 * +0x100's map object when it is entered, and only the hero's is on the PD's disc: "CD READ ERROR" for another) */
ORIG(0x06079F9C) void x026_close(void)
{
    s32 id, k;
    u8 *f;

    x003_export34(CURSOR);
    x003_window_close_se(WIN_CHOSEN);
    x003_window_close_se(WIN_ROSTER);
    x003_window_close_se(WIN_INFO);
    for (id = 0; id <= 59; id++) {
        f = FACE(id);
        if (FACE_FLAG(f) == -1) continue;
        if (FACE_HANDLE(f) != -1) s1st_text_free(FACE_HANDLE(f));
        for (k = 0; k <= 1; k++)
            if (FACE_ITEM_H(f, k) != -1) s1st_text_free(FACE_ITEM_H(f, k));
        for (k = 0; k <= 3; k++)
            if (FACE_SPELL_H(f, k) != -1) s1st_text_free(FACE_SPELL_H(f, k));
    }
    s1st_text_free(DOT_HANDLE);
    s1st_load_file(PDV(0x1CF, 0x192), 0x06080000);     /* X013.BIN */
    s1st_load_file(PDV(0x1D3, 0x196), 0x06088000);     /* X017.BIN */
    s1st_E59C(-5, 31);
}

/* export 1: S3's HQ menu (the record MENU; messages 0x42-0x45, images MENU_IMG) through X021's icon menu. Returns
 * the icon, -1 closed (nothing on the PD calls it) */
ORIG(0x0607A094) s32 x026_hq_menu(void)
{
    u8 *m = MENU;
    s32 i, r, row, v;

    s1st_decompress(MENU_IMG, 0x060BE000);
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

/* ---- dead code after export 1 (S3's depot helpers; nothing refers to it) --------------------------------------- */

/* an icon record (+0 the command, +4 the handle, +8 the layout, +12 x, +16 y, +20 w, +24 h): the picture laid out, a
 * sprite command for it in a window's list (-1: none free) */
ORIG(0x0607A168) s32 x026_icon_make(u32 win, s32 *rec, u32 img, s32 mode, s32 scale)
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
    *(s16 *)(c + 46) |= 0x4000;
    x003_cmd_link(win, (u8 *)rec[0], 2);
    return 0;
}

/* an icon record's picture laid out again (the old handle freed), its command pointed at it with the scale */
ORIG(0x0607A258) s32 x026_icon_redo(s32 *rec, u32 img, s32 scale)
{
    s1st_text_free(rec[1]);
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 2, img, 64);
    *(s16 *)(rec[0] + 24) = rec[2] >> 3;
    *(s32 *)(rec[0] + 12) = scale;
    return 0;
}

/* 1 when the member holds anything (record +0x30, +0x2C or +0x2E) */
ORIG(0x0607A2B8) s32 x026_has_items(s32 id)
{
    if (*(s16 *)(x002_record(id) + 48)) return 1;
    if (*(s16 *)(x002_record(id) + 44)) return 1;
    if (*(s16 *)(x002_record(id) + 46)) return 1;
    return 0;
}

/* the gold changed by n (kept within 0-999,999), the coin sound, the gold window "redrawn" (an empty function) */
ORIG(0x0607A300) void x026_gold_add(s32 n)
{
    s32 *gold = (s32 *)(GS + 12);
    s32 v = *gold + n;

    *gold = v;
    if (v < 0) *gold = 0;
    if (*gold > 999999) *gold = 999999;
    s1st_sound(0x21C);
    x026_gold_draw(0, 0);
}

/* exports 2 and 3: S3's depot withdraw and deposit, emptied */
ORIG(0x0607A348) s32 x026_export2(void)
{
    return 0;
}

ORIG(0x0607A34C) s32 x026_export3(void)
{
    return 0;
}

/* empty functions (S3's depot helpers emptied) */
ORIG(0x0607A350) void x026_empty_A350(void)
{
}

ORIG(0x0607A354) s32 x026_zero_A354(void)
{
    return 0;
}

ORIG(0x0607A358) s32 x026_zero_A358(void)
{
    return 0;
}

/* S3's gold window redraw, emptied (gold_add calls it: noipa, so the call stays) */
ORIG(0x0607A35C) __attribute__((noipa)) void x026_gold_draw(s32 n, s32 mode)
{
}

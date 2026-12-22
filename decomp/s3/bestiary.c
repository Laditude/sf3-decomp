/* The HQ Bestiary (switch OPT_HQ_BESTIARY; docs/BESTIARY.md): an overlay of its own, linked at 0x06078000 (the HQ's
 * overlay slot) by tools/decomp/bestiary_build.py and on the disc in X004.BIN's place. The HQ scenes load and call it
 * when the leader examines the back of the bookcase (hq_bestiary.h). Everything but the chapters is read at run time
 * from the game: X019's monster rows and X007's sprite sheet tables (read once when it opens), the monster's sheets in
 * ENEMY.CHP / ENEMYS.CHP (on selection), X013's creature lists and X017's portrait groups (both resident in the
 * field), the bank's names and words; the chapters' lists and each entry's battles come from the data block the build
 * appends (tools/data/bestiary.py). Drawing is the game's: X003's windows, text and sprite commands, X017's icons,
 * level marks and portraits. The layout is the user's final mockups' (Work/analysis/mockups_2026-11-16a, layout A;
 * the record pages of rounds 3-6): positions are screen pixels of the 320 x 224 picture, turned into window
 * coordinates here. Its memory (bestiary.h) is the overlay slot up to X013 (0x06080000); nothing stays resident. */
#include "sf3.h"
#include "bestiary.h"
#include "text_icons.h"                                 /* OPT_POISON_ELEMENT: the bank's Poison icon (ICON_POISON) */
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 5): SPELL_ICON_TAB, SPELL_NAME_MSG, SPELL_DESC_MSG */
#if OPT_BESTIARY_TRACKERS
#include "bestiary_trackers.h" /* OPT_BESTIARY_TRACKERS: the counters the record's STATUS page shows (the code block's bt_rec) */
#endif

/* OPT_FIX_LEVEL_LABEL (options.h): the level label reads "L" as the engine's other windows do */
#if OPT_FIX_LEVEL_LABEL
#define LV_LOW "L"
#define LV_UP "L"
#else
#define LV_LOW "Lv"
#define LV_UP "LV"
#endif

/* ---- the engine ------------------------------------------------------------------------------------------------ */
/* 1ST */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_flush     CALLF(FN1ST(0x06011F7C), void, (void))        /* the loader emptied, its open files closed */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* part of a file loaded now (id, to,
                                                                      byte offset (a sector's), bytes) */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_decompress2    CALLF(FN1ST(0x060130F0), void, (u32, u32))    /* a sprite frame (source, destination) */
#define s1st_tex_free       CALLF(FN1ST(0x060139F8), s32, (s32))          /* a texture handle freed */
#define s1st_tex_set        CALLF(FN1ST(0x06013A80), u32, (s32, s32, s32, s32, u32, s32))   /* (handle, w, h, shift,
                                                                      source (0 none), kind): its VRAM, 0 none */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* the first free texture handle (640: none) */
#define s1st_dma_copy       CALLF(FN1ST(0x06016E04), s32, (u32, u32, s32))    /* (destination, source, bytes) */
/* X002 (resident) */
#define x002_flag           CALLF(0x0602A090, s32, (u32))          /* export 12: a story flag */
#define x002_spell_row      CALLF(0x0602A1D4, u8 *, (s32))         /* export 39: a spell's row */
#define x002_item_row       CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a character's record (its name from +0) */
/* X003 (text and windows, resident) */
#define x003_window         CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* export 2: (centre x, y, w, h, kind),
                                                                      the window sound */
#define x003_window_close   CALLF(0x06036830, void, (u32))         /* export 4: with its sound */
#define x003_clear_rect     CALLF(0x06036860, void, (u32, s32, s32, s32, s32))  /* export 8: the elements inside removed */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: an element (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: added to a window as type */
#define x003_print_codes    CALLF(0x060368B4, void, (s16 *, u32, s32, s32))   /* export 15: codes at (x, y), 0 ended */
#define x003_string         CALLF(0x060368C0, s32, (const char *, u32, s32, s32))   /* export 16: ASCII at (x, y) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: colour 7, size 16 ... */
#define x003_colour         CALLF(0x0603692C, void, (s32))         /* export 25: the text colour */
#define x003_msg_width      CALLF(0x0603695C, s32, (u32))          /* export 29: a message's width */
#define x003_cursor_new     CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* export 32: (window, 0 a box, w, h) */
#define x003_cursor_move    CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* export 33: (cursor, x, y, colour) */
#define x003_cursor_free    CALLF(0x06036998, void, (u32))         /* export 34 */
/* two functions no export reaches: their places in the image's builds of X003 and X017 (packed builds may move them,
 * relinked ones do: bestiary_build.py --modules passes them; the defaults are the original's) */
#ifndef BST_X003_GLYPH
#define BST_X003_GLYPH      0x06038CA8
#endif
#ifndef BST_X017_ICON
#define BST_X017_ICON       0x0608A28C
#endif
#define x003_glyph          CALLF(BST_X003_GLYPH, u16 *, (u16 *, s32)) /* a 16 x 14 character texture from 13 rows */
/* X017 (status screens, resident in the field) */
#define x017_icon           CALLF(BST_X017_ICON, s32,(u32, s32 *, s32, s32, s32, s32, s32))   /* (window, record, id, centre
                                                                      x, y, kind: 0 an item, 1 a spell, extra: 1 E) */
#define x017_marks          CALLF(0x0608803C, s32, (u32, s32 *, s32, s32, s32, s32))   /* export 5: four level marks */
#define x017_face_draw      CALLF(0x06088054, s32, (u32, s32 *, u32, s32, s32, s32))   /* export 7: a 64 x 64 portrait */
#define NPC_FACES           ((const s16 *)0x0608E8C8)   /* X017: monster ids by FACE64M portrait, groups ended by 999 */
#define MARKS_IMG           MEM32(0x0606800C)           /* X021's data word 1: the level marks (X017 reads them) */
/* the game's data */
#define GS                  ((u8 *)MEM32(0x0602A054))   /* +0x104 confirm, +0x106 cancel */
#define PAD_PRESSED         MEM16(0x060214AE)
#define PAD_REPEAT          MEM16(0x060214B4)
#define ALIASES             ((const u8 *)0x06041824)    /* X005: monster -> map sprite pairs, 0xFF ended (export 39) */
#define FONT                (MEM32(0x00200000))          /* the bank's font: 26 bytes a code from 32, u16 width first */
#define BODY_COLOUR         (MEM16(0x25F00E1A) | 0x8000)    /* the window palette's body colour (CRAM 0x70D) */
#define MSG_MONSTER         0x648                       /* the bank's shared part (TEXT_BANKS.md) */
#define MSG_SPELL           0x4D2
#define MSG_ITEM            0x51C
#define MSG_SPECIAL         0x71B
#define MSG_TYPE            0x81B
#define MSG_SPELL_TEXT      0x35C
#define MSG_ITEM_TEXT       0x3A6
#define COL_TAB_OFF         5                           /* X003's text colours: the record's other tabs (as X017) */
#define COL_YELLOW          6                           /* the labels (round 10) */
#define COL_WHITE           7
#define COL_ORANGE          9                           /* a weakness (negative resistance); Erth */
#define COL_GREY            15                          /* unmet entries */

extern const u8 bst_block[];                            /* the data block (bestiary_build.py) */
extern u8 bst_bss[], bst_bss_end[];

/* ---- the state ------------------------------------------------------------------------------------------------- */
typedef struct {
    u32 h;                                              /* X003's window, 0 none */
    s16 ox, oy;                                         /* its inside's top left on screen */
} Win;

typedef struct {                                        /* an entry's run-time data, read when the Bestiary opens */
    u8 row[BST_ROW_BYTES];                              /* its X019 row */
    u8 hud[4], map[4];                                  /* X007: its sprite's sheets {u16 sector, u16 size / 16} */
} Ent;

enum { W_LIST, W_NAME, W_PORT, W_SPR, W_STAT, W_MAG, W_EQU, W_RES, W_MAIN };
enum { V_PORT, V_MOVE, V_WEAK, V_BIG, V_TABS, V_DESC, V_REC };
enum { R_PORT, R_WALK, R_SPELL, R_EQU = R_SPELL + 3, R_RES = R_EQU + 3, R_MARKS = R_RES + 7,
       R_COUNT = R_MARKS + 12 };

static struct {
    Win w[W_MAIN];
    u32 cursor;
    s32 rec[R_COUNT][7];                                /* X017's sprite records: [1] the texture handle */
    const u8 *ent[BST_ENTRIES_MAX];                     /* the chapters' entries (the block's) */
    u8 cstart[BST_CHAPTERS_MAX + 1];                    /* each chapter's first entry */
    s16 chapters, chapter, sel, top, n, entries;        /* n: the chapter's entries; sel: the entry (-1 none) */
    s16 pend;                                           /* frames to the pictures' loading (-1 none due) */
    Ent *tab;                                           /* the entries' rows and sheets */
    /* the walk */
    u8 *walk;                                           /* its element (0: none) */
    s16 wseq[8], wtime[8], wn, wk, wtick;               /* its frames (their place in the texture) and times */
    u16 wsrca, wstep;                                   /* the texture's address / 8, a frame's step */
} G;

/* each entry met (1) or not (0), in the block's order: a symbol of its own (bestiary.map), which the test
 * (emu/bestiary_test.py) reads */
static u8 bst_met[BST_ENTRIES_MAX];

/* ---- small helpers --------------------------------------------------------------------------------------------- */
/* a string's width in the bank's font */
static s32 width(const char *s)
{
    s32 w = 0;
    while (*s) w += MEM16(FONT + (*s++ - 32) * 26);
    return w;
}

static char *num(s32 v, char *buf)
{
    char t[12];
    s32 k = 0, i = 0;
    if (v < 0) {
        buf[i++] = '-';
        v = -v;
    }
    do {
        t[k++] = '0' + v % 10;
        v /= 10;
    } while (v);
    while (k) buf[i++] = t[--k];
    buf[i] = 0;
    return buf;
}

/* a window by its outer rectangle on screen (the mockups'): X003 centres the inside (w - 16 x h - 16); kind 2 (no
 * shading: X003's shading is a VDP2 window over each line's span of shaded windows, which darkens the RGB sprites in
 * it) gets the body the shading would give as two half-transparent polygons in the body colour (the turn strip's) */
static void win_open(Win *w, const u16 *r)
{
    s32 x = r[0], y = r[1], ww = r[2], hh = r[3], k, x0, y0;
    u8 *c;
    s16 *q;
    w->ox = x + 8;
    w->oy = y + 8;
    w->h = x003_window(x + 8 + (ww - 16) / 2, y + 16 + (hh - 16) / 2, ww - 16, hh - 16, r[4]);
    if (!w->h || !r[4]) return;
    x0 = x + 8 - 160;
    y0 = y + 16 - 120;
    for (k = 0; k < 2; k++) {
        if (!(c = x003_cmd_new())) return;
        MEM16(c + 16) = 4;                              /* a polygon, half-transparent */
        MEM16(c + 20) = 0xEB;
        MEM16(c + 22) = BODY_COLOUR;
        MEM16(c + 24) = 0x0C700 >> 3;
        MEM16(c + 26) = 0x420;
        q = (s16 *)(c + 28);
        q[0] = q[6] = x0;
        q[2] = q[4] = x0 + ww - 17;
        q[1] = q[3] = y0;
        q[5] = q[7] = y0 + hh - 17;
        x003_cmd_link(w->h, c, 3);
    }
}

static void win_close(Win *w)
{
    if (w->h) x003_window_close(w->h);
    w->h = 0;
}

/* a screen-placed shape (type 3, as X003 queues it): the VDP1 command cmd (4 a polygon, 5 its outline, 6 a line) of the
 * 15-bit colour col over screen (x0, y0)-(x1, y1); clear: placed inside the window (+8, +10) so that win_clear removes it
 * with the window's text, else at (0, 0) as the frame's parts (kept) */
static void shape(Win *w, s32 cmd, s32 x0, s32 y0, s32 x1, s32 y1, u16 col, s32 clear)
{
    u8 *c;
    s16 *q;
    if (!w->h || !(c = x003_cmd_new())) return;
    if (clear) {
        MEM16(c + 8) = x0 - w->ox + 2;
        MEM16(c + 10) = y0 - w->oy + 2;
    }
    MEM16(c + 16) = cmd;
    MEM16(c + 20) = 0xE8;
    MEM16(c + 22) = col;
    q = (s16 *)(c + 28);
    q[0] = q[6] = x0 - 160;
    q[2] = q[4] = x1 - 160;
    q[1] = q[3] = y0 + 8 - 120;
    q[5] = q[7] = y1 + 8 - 120;
    x003_cmd_link(w->h, c, 3);
}

/* everything inside a window removed (X003 export 8 spares the frame, whose parts sit at (0, 0); the bodies are
 * screen-placed, outside) */
static void win_clear(Win *w)
{
    if (w->h) x003_clear_rect(w->h, -1, -1, 400, 400);
}

/* text with its first column and row at screen (x, y) (X003 draws a character's row 0 at the window's (x + 1, y + 3)) */
static void text(Win *w, const char *s, s32 x, s32 y, s32 col)
{
    if (!w->h) return;
    x003_colour(col);
    x003_string(s, w->h, x - w->ox - 1, y - w->oy - 3);
}

static void text_r(Win *w, const char *s, s32 xr, s32 y, s32 col)
{
    text(w, s, xr - width(s), y, col);
}

static void text_c(Win *w, const char *s, s32 x, s32 span, s32 y, s32 col)
{
    text(w, s, x + (span - width(s)) / 2, y, col);
}

static void msg(Win *w, s32 m, s32 x, s32 y, s32 col)
{
    if (!w->h) return;
    x003_colour(col);
    x003_text_at(m, w->h, x - w->ox - 1, y - w->oy - 3);
}

static void number_r(Win *w, s32 v, s32 xr, s32 y, s32 col)
{
    char b[12];
    text_r(w, num(v, b), xr, y, col);
}

static void rec_free(s32 *r)
{
    if (r[1] > 0 && r[1] < 0x280) s1st_tex_free(r[1]);
    r[1] = 0;
}

/* every picture's texture freed; a portrait still loading first waited for (X017's read copies it into the texture
 * when it ends) */
static void recs_free(void)
{
    s32 k;
    s1st_load_wait();
    for (k = 0; k < R_COUNT; k++) rec_free(G.rec[k]);
}

/* an icon (24 x 24) with its top left at screen (x, y): X017's maker (kind 0 an item, 1 a spell; extra 1 the E mark). A
 * spell icon the disc leaves without a picture (blank, a solid tile, or a number on one: 2 colours at most; real icons
 * have 4 or more) gets the placeholder the user chose (15 Nov 2026): a dark tile, a grey edge, a "?" */
static void glyph(Win *w, const u16 *rows, s32 n, s32 x, s32 y, s32 col);
static const u16 Q_ROWS[10] = { 0x7000, 0x8800, 0x0800, 0x1000, 0x2000, 0x2000, 0, 0x2000 };

static void icon(Win *w, s32 *r, s32 id, s32 x, s32 y, s32 kind, s32 extra)
{
    const u8 *p = (const u8 *)0x060BE480;               /* X017's icon buffer: the icon as decompressed */
    s32 k, j, n = 0;
    u8 seen[3];
    rec_free(r);
    if (!w->h) return;
    x017_icon(w->h, r, id, x - w->ox + 12, y - w->oy + 12, kind, extra);
    if (kind != 1) return;
    for (k = 0; k < 576 && n < 3; k++) {
        for (j = 0; j < n && seen[j] != p[k]; j++);
        if (p[k] && j == n) seen[n++] = p[k];
    }
    if (n > 2) return;
    for (k = 0; k < 288; k++) ((volatile u16 *)r[2])[k] = 0;
    shape(w, 4, x + 2, y + 2, x + 21, y + 21, 0x8000 | 5 << 10 | 4 << 5 | 3, 1);
    shape(w, 5, x + 2, y + 2, x + 21, y + 21, 0x8000 | 20 << 10 | 19 << 5 | 18, 1);
    glyph(w, Q_ROWS, 8, x + 10, y + 7, 7);
}

/* a character of its own (n rows of 16 columns, MSB the first, as the font's rows) through X003's glyph maker (its
 * shadow made as for the font's), placed as text is: its first column and row at screen (x, y). X003's character
 * element (0x06038970) with these rows: the drop's d and the chapter arrows (the JP font has no arrows) */
static void glyph(Win *w, const u16 *rows, s32 n, s32 x, s32 y, s32 col)
{
    u16 g[13];
    u8 *e;
    s32 k;
    u32 slot;
    if (!w->h || !(e = x003_cmd_new())) return;
    for (k = 0; k < 13; k++) g[k] = k && k <= n ? rows[k - 1] : 0;
    slot = (u16)(((u32)e - MEM32(0x0603AF7C)) / 48 * 16 + MEMS16(0x0603C60C));
    MEM16(e + 8) = x - w->ox - 1 + 6;
    MEM16(e + 10) = y - w->oy - 3 + 8;
    MEM32(e + 12) = 0x10000;
    MEM16(e + 16) = 2;
    MEM16(e + 20) = 0x808;
    MEM16(e + 22) = MEM16(0x0603C640) + col * 4;
    MEM16(e + 26) = 0x20E;
    MEM16(e + 24) = slot;
    MEM16(e + 46) = 2;
    s1st_dma_copy(0x25C00000 + slot * 8, (u32)x003_glyph(g, 2), 0x80);
    x003_cmd_link(w->h, e, 1);
}

/* part of a file read now. The loader is flushed and given a frame first (as X017's and X025's portrait reloads do):
 * a file left open after a read keeps its read-ahead, and a part read from it at another place came a sector late */
static void part_load(s32 file, u32 to, s32 off, s32 bytes)
{
    s1st_load_flush();
    s1st_frame_wait(1);
    s1st_load_at(file, to, off, bytes);
}

/* ---- the data -------------------------------------------------------------------------------------------------- */
/* the block indexed and "met" worked out (a battle the entry is placed in has been won: flag 0x380 + its id); each
 * entry's X019 row and sprite sheets read (X019 in 6 KB parts a sector apart, X007's sectors 15-17). 0: no block, or
 * more entries than the table holds */
static s32 data_load(void)
{
    const u8 *b = bst_block, *p, *al;
    s32 c, k, i, n = 0, last = 0, off, start;
    u8 *t;
    G.chapters = 0;
    if (MEM32((u32)b) != BST_MAGIC) return 0;
    G.chapters = b[5] > BST_CHAPTERS_MAX ? BST_CHAPTERS_MAX : b[5];
    p = b + 8 + b[5];
    if ((u32)p & 1) p++;
    for (c = 0; c < G.chapters; c++) {
        G.cstart[c] = n;
        for (k = 0; k < b[8 + c] && n < BST_ENTRIES_MAX; k++, n++) {
            G.ent[n] = p;
            bst_met[n] = 0;
            for (i = 0; i < p[1]; i++)
                if (x002_flag(0x380 + (p[2 + i] & 0x7F))) bst_met[n] = 1;
            if (p[0] > last) last = p[0];
            p += 2 + p[1];
        }
    }
    G.cstart[c] = n;
    G.entries = n;
#ifdef PLATFORM_PC
    /* the PC: the table's own place in the extension region (pc_sizes.h PC_SZ_BST_TABLE; this overlay's .bss is in the
     * PC program's data region, not below BST_SHEET: the owner's P19/P20, 14 Dec 2026) */
    _Static_assert(BST_ENTRIES_MAX * sizeof(Ent) <= PC_SZ_BST_TABLE_BYTES, "PC_SZ_BST_TABLE too small");
    G.tab = (Ent *)PC_SZ_BST_TABLE;
#else
    G.tab = (Ent *)(((u32)bst_bss_end + 3) & ~3);
    if ((u32)(G.tab + n) > BST_SHEET) return 0;
#endif
    for (start = 0x800; start < BST_ROW_OFF + (last + 1) * BST_ROW_BYTES; start += 0x1000) {
        off = BST_ROW_OFF + (last + 1) * BST_ROW_BYTES - start;
        part_load(BST_X019_FILE, BST_SHEET, start, off < 0x1800 ? off : 0x1800);
        for (k = 0; k < n; k++) {
            off = BST_ROW_OFF + G.ent[k][0] * BST_ROW_BYTES - start;
            if (off >= 0 && off + BST_ROW_BYTES <= 0x1800)
                for (i = 0, t = (u8 *)BST_SHEET + off; i < BST_ROW_BYTES; i++) G.tab[k].row[i] = t[i];
        }
    }
    part_load(BST_X007_FILE, BST_SHEET, BST_X007_OFF, BST_X007_BYTES);
    al = ALIASES;                       /* the map sprite: X005's alias pairs (the disc's: WIDE_MONSTER_IDS' look rows are
                                           battle-only), or a scenario bank's own in its X007 build (as X005 export 39
                                           takes them in its battles) */
    off = MEM32(BST_BATTLE + 16) - 0x0605C400;
    if (MEM32(BST_BATTLE) == BST_BATTLE_MAGIC && MEM16(BST_BATTLE + 4) - 1u < 3 && off > 0 && off < 0x208)
        al = (const u8 *)(BST_BATTLE + off);
    for (k = 0; k < n; k++) {
        for (c = G.ent[k][0], p = al; p[0] != 0xFF; p += 2)
            if (p[0] == G.ent[k][0]) {
                c = p[1];
                break;
            }
        for (i = 0; i < 4; i++) {
            G.tab[k].hud[i] = c > 191 ? 0 : *(u8 *)(BST_HUD_TABLE + 4 * c + i);
            G.tab[k].map[i] = c > 191 ? 0 : *(u8 *)(BST_MAP_TABLE + 4 * c + i);
        }
    }
    return 1;
}

static u8 *row_of(s32 sel)
{
    return G.tab[G.cstart[G.chapter] + sel].row;
}

/* ---- pictures -------------------------------------------------------------------------------------------------- */
/* an RGB image element (end codes on: VDP1 stops a line at them, so the frames' edges never show) of w x h at the
 * texture address (bytes) vram, its top left at screen (x, y) */
static u8 *image(Win *w, u32 vram, s32 iw, s32 ih, s32 x, s32 y)
{
    u8 *c;
    if (!w->h || !(c = x003_cmd_new())) return 0;
    MEM16(c + 8) = x - w->ox + iw / 2;
    MEM16(c + 10) = y - w->oy + ih / 2;
    MEM32(c + 12) = 0x10000;
    MEM16(c + 16) = 2;
    MEM16(c + 20) = 0x28;
    MEM16(c + 22) = 0;
    MEM16(c + 24) = (vram - 0x25C00000) >> 3;
    MEM16(c + 26) = iw / 8 << 8 | ih;
    x003_cmd_link(w->h, c, 2);
    return c;
}

/* frame f of the sheet whose first sector is at BST_SHEET (the file's sector sec) decompressed to VRAM at dst; 0 when
 * it can't be (no frame, past the first sector's table, more than the buffer) */
static s32 frame_load(s32 file, s32 sec, u32 tab, s32 f, u32 dst)
{
    u32 off, next, s;
    if (tab + 4 * f + 8 > 0x800 || !(off = MEM32(BST_SHEET + tab + 4 * f))) return 0;
    next = MEM32(BST_SHEET + tab + 4 * f + 4);
    s = off & ~0x7FF;
    if (next <= off || next - s > BST_END - BST_FRAME) next = s + (BST_END - BST_FRAME);
    part_load(file, BST_FRAME, sec * 0x800 + s, next - s);
    s1st_decompress2(BST_FRAME + off - s, dst);
    return 1;
}

/* a sheet's frames into one texture (record r), shown in the screen box (bx, by, bw, bh) centred by their drawn pixels
 * (bit 15). walk: ENEMYS.CHP's map set and its walk script (the second, S1: frames and times to its first command; 4
 * frames at most), else ENEMY.CHP's HUD figure, frame 0. The texture keeps the frames one under the other */
static void sheet_show(Win *w, s32 *r, const u8 *t, s32 walk, s32 bx, s32 by, s32 bw, s32 bh)
{
    s32 file = walk ? BST_MAP_FILE : BST_HUD_FILE, sec = t[0] << 8 | t[1], iw, ih, n = 0, k, x, y, b[4], wn = 0;
    s16 fr[4], seq[8], tm[8];
    u32 tab, anim, sc, vram;
    const u16 *s, *p;
    u8 *e;
    rec_free(r);
    if (!(t[2] | t[3])) return;
    part_load(file, BST_SHEET, sec * 0x800, 0x800);
    iw = MEM16(BST_SHEET + 2);
    ih = MEM16(BST_SHEET + 4);
    tab = MEM32(BST_SHEET + 16);
    anim = MEM32(BST_SHEET + 20);
    if (iw <= 0 || ih <= 0 || iw > 64 || ih > 64 || (iw & 7) || tab >= 0x800) return;
    if (walk && anim && anim + 8 <= 0x800 && (sc = MEM32(BST_SHEET + anim + 4)) && sc < 0x7F0)
        for (s = (const u16 *)(BST_SHEET + sc); s[0] < 0xF0 && wn < 8 && (u32)s < BST_SHEET + 0x7FC; s += 2) {
            for (k = 0; k < n && fr[k] != s[0]; k++);
            if (k == n) {
                if (n == 4) break;
                fr[n++] = s[0];
            }
            seq[wn] = k;
            tm[wn++] = s[1] ? s[1] : 1;
        }
    if (!n) fr[n++] = 0;
    r[1] = s1st_handle_alloc();
    if (r[1] >= 0x280 || !(vram = s1st_tex_set(r[1], iw, ih * n, 1, 0, 64))) {
        r[1] = 0;
        return;
    }
    for (k = 0; k < n; k++)
        if (!frame_load(file, sec, tab, fr[k], vram + iw * ih * 2 * k)) return;
    b[0] = iw;
    b[1] = ih;
    b[2] = b[3] = -1;
    for (k = 0, p = (const u16 *)vram; k < n; k++)
        for (y = 0; y < ih; y++)
            for (x = 0; x < iw; x++)
                if (*p++ & 0x8000) {
                    if (x < b[0]) b[0] = x;
                    if (y < b[1]) b[1] = y;
                    if (x > b[2]) b[2] = x;
                    if (y > b[3]) b[3] = y;
                }
    if (b[2] < 0) return;
    k = wn ? seq[0] : 0;
    e = image(w, vram + iw * ih * 2 * k, iw, ih, bx + (bw - (b[2] + 1 - b[0])) / 2 - b[0],
              by + (bh - (b[3] + 1 - b[1])) / 2 - b[1]);
    if (!walk || !e || wn < 2) return;
    G.walk = e;
    for (k = 0; k < wn; k++) {
        G.wseq[k] = seq[k];
        G.wtime[k] = tm[k];
    }
    G.wn = wn;
    G.wk = 0;
    G.wtick = tm[0];
    G.wsrca = (vram - 0x25C00000) >> 3;
    G.wstep = iw * ih * 2 >> 3;
}

static void walk_tick(void)
{
    if (!G.walk || --G.wtick > 0) return;
    if (++G.wk >= G.wn) G.wk = 0;
    G.wtick = G.wtime[G.wk];
    MEM16(G.walk + 24) = G.wsrca + G.wstep * G.wseq[G.wk];
}

/* the monster's portrait into the 64 x 64 box at screen (x, y): its FACE64M one (X017's groups: export 7 reads it in,
 * as X017's pages do), else its HUD figure's first frame (the sprite portrait) centred on the window's body */
static void portrait(Win *w, s32 *r, s32 sel, s32 x, s32 y)
{
    const s16 *p = NPC_FACES;
    s32 id = G.ent[G.cstart[G.chapter] + sel][0], k = 0;
    for (; *p != -1; p++) {
        if (*p == id) {
            rec_free(r);
            if (w->h) x017_face_draw(w->h, r, 0x80 | k, x - w->ox + 32, y - w->oy + 32, 0);
            return;
        }
        if (*p == 999) k++;
    }
    sheet_show(w, r, G.tab[G.cstart[G.chapter] + sel].hud, 0, x, y, 64, 64);
}

/* ---- the main screen -------------------------------------------------------------------------------------------- */
/* the windows (mockup round 10, layout A): x, y, w, h, kind (2: the RGB pictures' rows, see win_open) */
static const u16 MAIN_WIN[W_MAIN][5] = {
    { 0, 0, 124, 171, 2 },                              /* the list (to the resistances' top, 3 px over; kind 2: its
                                                           heading's rule is RGB) */
    { 121, 0, 199, 28, 0 },                             /* the name and level */
    { 121, 25, 80, 88, 2 },                             /* the portrait */
    { 198, 25, 56, 88, 2 },                             /* the walk */
    { 251, 25, 69, 88, 2 },                             /* the stats (its row has pictures: no shaded window right of
                                                           them) */
    { 121, 110, 109, 61, 0 },                           /* Magic */
    { 227, 110, 93, 61, 0 },                            /* Equipment */
    { 0, 168, 320, 56, 0 },                             /* the resistances */
};
#define LIST_ROWS           9
#define ROW_Y               34
#define ROW_STEP            14
static const char *const STAT_LABEL[6] = { "HP", "MP", "ATK", "DEF", "AGL", "MOV" };
static const u8 STAT_OFF[6] = { 0, 2, 4, 5, 6, 7 };    /* X019 row: +0 u16 HP, then bytes */
/* fire, ice, spark, wind, earth (Golem), light, dark: the record's MAGIC row's order (the user, 16 Nov) */
static const u8 ELEM_SPELL[7] = { 1, 2, 3, 4, 0x36, 9, 5 };
static const u8 ELEM_OFF[7] = { 0x0D, 0x0E, 0x0F, 0x10, 0x0C, 0x11, 0x12 };
static const u16 EQU_X[3] = { 236, 261, 286 };          /* weapon, accessory (centred: 25 to each), the item */
/* the drop's mark: the font's d at half its height (round 10, 4 x 5); the chapter arrows (the English font's, rows 2-10) */
static const u16 D_ROWS[5] = { 0x1000, 0x7000, 0x9000, 0x9000, 0x7000 };
static const u16 ARROW_ROWS[2][11] = {
    { 0, 0, 0x0800, 0x1800, 0x3800, 0x7F80, 0xFF80, 0x7F80, 0x3800, 0x1800, 0x0800 },
    { 0, 0, 0x0800, 0x0C00, 0x0E00, 0xFF00, 0xFF80, 0xFF00, 0x0E00, 0x0C00, 0x0800 } };

static void wins_open(Win *w, const u16 (*r)[5], s32 n)
{
    s32 k;
    for (k = 0; k < n; k++) win_open(&w[k], r[k]);
}

/* the windows closed, and waited for until X003 has freed them (it frees a window when its closing animation ends: the
 * next screen's windows need the slots, 12 in all) */
static void wins_close(Win *w, s32 n)
{
    s32 k, t, used;
    G.walk = 0;
    if (G.cursor) x003_cursor_free(G.cursor);
    G.cursor = 0;
    for (k = 0; k < n; k++) win_close(&w[k]);
    for (t = 0; t < 30; t++) {
        s1st_frame_wait(1);
        for (k = used = 0; k < 12; k++) used += MEM32(0x0603BEC0 + 56 * k + 4) != 0;
        if (!used) break;
    }
    recs_free();
}

static void list_draw(void)
{
    Win *w = &G.w[W_LIST];
    s32 k, e;
    char t[16];
    static const char head[] = "Chapter ";
    win_clear(w);
    for (k = 0; head[k]; k++) t[k] = head[k];
    num(G.chapter + 1, t + k);
    text_c(w, t, 0, 124, 10, COL_YELLOW);
    glyph(w, ARROW_ROWS[0], 11, 10, 10, COL_WHITE);
    glyph(w, ARROW_ROWS[1], 11, 106, 10, COL_WHITE);
    for (k = 0; k < LIST_ROWS && G.top + k < G.n; k++) {
        e = G.cstart[G.chapter] + G.top + k;
        if (bst_met[e])
            msg(w, MSG_MONSTER + G.ent[e][0], 12, ROW_Y + ROW_STEP * k, COL_WHITE);
        else
            text(w, "?????", 12, ROW_Y + ROW_STEP * k, COL_GREY);
    }
    x003_cursor_move(G.cursor, G.sel < 0 ? -300 : 6 - w->ox + 2,     /* the box's border from (6, row - 3) */
                     ROW_Y - w->oy - 1 + ROW_STEP * (G.sel - G.top), 6);
}

/* (OPT_POISON_ELEMENT; the owner's round 95, 2A) the Poison column's head centred on screen (cx, cy): the bank's Poison
 * element icon (text_icons.h ICON_POISON, 16 x 16, drawn by X003 as a character, as the status page's resistance row
 * draws it) when X003 draws icon codes and the bank's icon block holds it, else the word "Psn" (the status page's) */
static void psn_head(Win *w, s32 cx, s32 cy)
{
    s16 c[2];
    if (!w->h) return;
    if (TI_ICONS && ICON_BANK_HAS() && ICON_HAS(ICON_POISON)) {
        c[0] = ICON_POISON;
        c[1] = 0;
        x003_print_codes(c, w->h, cx - 8 - w->ox - 1, cy - 8 - w->oy - 3);
    } else
        text(w, "Psn", cx - width("Psn") / 2, cy - 5, COL_WHITE);
}

/* the selected monster's page: text and icons at once, its pictures (sheets read from the CD) when the cursor has
 * rested (G.pend) */
static void page_draw(void)
{
    Win *w = G.w;
    u8 *r;
    s32 k, n, x, v, sp[3], lv[3], it[3], drop;
    char b[12];
    for (k = W_NAME; k < W_MAIN; k++) win_clear(&w[k]);
    recs_free();
    G.walk = 0;
    G.pend = -1;
    if (G.sel < 0) return;
    r = row_of(G.sel);
    G.pend = 6;
    /* the name and level */
    msg(&w[W_NAME], MSG_MONSTER + G.ent[G.cstart[G.chapter] + G.sel][0], 130, 8, COL_WHITE);
    num(r[3], b);
    text_r(&w[W_NAME], b, 312, 8, COL_WHITE);
    text_r(&w[W_NAME], LV_LOW, 312 - width(b) - 3, 8, COL_YELLOW);
    /* the stats */
    for (k = 0; k < 6; k++) {
        text(&w[W_STAT], STAT_LABEL[k], 259, 33 + 12 * k, COL_YELLOW);
        number_r(&w[W_STAT], k ? r[STAT_OFF[k]] : r[0] << 8 | r[1], 312, 33 + 12 * k, COL_WHITE);
    }
    /* Magic: the spells centred by count, 30 apart, each level a digit at its icon's bottom right */
    text_c(&w[W_MAG], "Magic", 121, 109, 119, COL_YELLOW);
    for (k = n = 0; k < 3; k++)
        if (r[0x14 + 2 * k]) {
            sp[n] = r[0x14 + 2 * k];
            lv[n++] = r[0x15 + 2 * k];
        }
    x = 121 + (109 - (30 * (n - 1) + 24)) / 2;
    for (k = 0; k < n; k++, x += 30) {
        icon(&w[W_MAG], G.rec[R_SPELL + k], sp[k], x, 135, 1, 0);
        num(lv[k], b);
        text(&w[W_MAG], b, x + 24 - width(b), 135 + 13, COL_WHITE);
    }
    /* Equipment: weapon, accessory, the carried item (the drop when it isn't worn); the d on the drop */
    text_c(&w[W_EQU], "Equipment", 227, 93, 119, COL_YELLOW);
    it[0] = (r[0x1C] << 8 | r[0x1D]) & ITEM_ID_MASK;
    it[1] = (r[0x1E] << 8 | r[0x1F]) & ITEM_ID_MASK;
    drop = (r[0x3A] << 8 | r[0x3B]) & ITEM_ID_MASK;
    it[2] = drop && drop != it[0] && drop != it[1] ? drop : 0;
    for (k = 0; k < 3; k++)
        if (it[k]) icon(&w[W_EQU], G.rec[R_EQU + k], it[k], EQU_X[k], 135, 0, 0);
    if (drop) glyph(&w[W_EQU], D_ROWS, 5, EQU_X[drop == it[0] ? 0 : drop == it[1] ? 1 : 2] + 20, 135 + 19, COL_WHITE);
    /* the resistances */
#if OPT_POISON_ELEMENT
    /* OPT_POISON_ELEMENT (options.h; the owner's round 95, 2A): eight columns of 38 from x 8, Poison last (the row's +0x13):
     * its element icon centred where the spell icons are, else "Psn" (psn_head) */
    for (k = 0, x = 8; k < 8; k++, x += 38) {
        if (k < 7) icon(&w[W_RES], G.rec[R_RES + k], ELEM_SPELL[k], x + 7, 177, 1, 0);
        else psn_head(&w[W_RES], x + 19, 189);
        v = (s8)r[k < 7 ? ELEM_OFF[k] : 0x13];
        num(v, b);
        text_c(&w[W_RES], b, x, 38, 203, v < 0 ? COL_ORANGE : COL_WHITE);
    }
#else
    for (k = 0, x = 9; k < 7; k++, x += 43) {
        icon(&w[W_RES], G.rec[R_RES + k], ELEM_SPELL[k], x + 9, 177, 1, 0);
        v = (s8)r[ELEM_OFF[k]];
        num(v, b);
        text_c(&w[W_RES], b, x, 43, 203, v < 0 ? COL_ORANGE : COL_WHITE);
    }
#endif
}

/* the pictures: the walk, the portrait (or the sprite portrait) */
static void page_pictures(void)
{
    sheet_show(&G.w[W_SPR], G.rec[R_WALK], G.tab[G.cstart[G.chapter] + G.sel].map, 1, 206, 33, 40, 72);
    portrait(&G.w[W_PORT], G.rec[R_PORT], G.sel, 129, 37);
}

/* the entry after (dir 1) or before (-1) from that is met, -1 none */
static s32 step(s32 from, s32 dir)
{
    s32 k = from + dir, base = G.cstart[G.chapter];
    for (; k >= 0 && k < G.n; k += dir)
        if (bst_met[base + k]) return k;
    return -1;
}

static void chapter_set(s32 c)
{
    G.chapter = c;
    G.n = G.cstart[c + 1] - G.cstart[c];
    G.sel = step(-1, 1);
    G.top = 0;
}

static void main_open(void)
{
    wins_open(G.w, MAIN_WIN, W_MAIN);
    if (G.w[W_LIST].h) G.cursor = x003_cursor_new(G.w[W_LIST].h, 0, 109, 14, 0);   /* a box 112 x 18 (+3, +4) */
    shape(G.w, 6, 8, 27, 115, 27, 0x8000, 0);           /* the heading's rule: the frame's dark, gold, dark rows */
    shape(G.w, 6, 8, 28, 115, 28, 0xBA75, 0);           /* (kept by list_draw's clearing) */
    shape(G.w, 6, 8, 29, 115, 29, 0x8000, 0);
}

static void record(void);

/* the overlay's entry (0x06078000 jumps here): the Bestiary until cancel */
void bst_main(void)
{
    s32 k, redraw;
    u16 pad;
    u8 *p;
    for (p = bst_bss; p < bst_bss_end; p++) *p = 0;
    if (!data_load()) return;
    chapter_set(0);
    main_open();
    redraw = 3;
    for (;;) {
        if (redraw & 1) {
            if (G.sel >= 0 && G.sel < G.top) G.top = G.sel;
            if (G.sel >= G.top + LIST_ROWS) G.top = G.sel - LIST_ROWS + 1;
            list_draw();
        }
        if (redraw & 2) page_draw();
        redraw = 0;
        s1st_frame_wait(1);
        walk_tick();
        if (G.pend > 0 && !--G.pend) page_pictures();
        pad = PAD_PRESSED;
        if (pad & MEM16(GS + 0x106)) {
            s1st_sound(0x201);
            break;
        }
        if ((pad & MEM16(GS + 0x104)) && G.sel >= 0) {
            s1st_sound(0x201);
            wins_close(G.w, W_MAIN);
            record();
            main_open();
            redraw = 3;
        } else if (PAD_REPEAT & 0x3000) {
            k = step(G.sel, PAD_REPEAT & 0x1000 ? -1 : 1);
            if (k >= 0) {
                s1st_sound(0x200);
                G.sel = k;
                redraw = 3;
            }
        } else if (pad & 0xC000) {
            s1st_sound(0x200);
            k = G.chapter + (pad & 0x8000 ? 1 : -1);
            chapter_set(k < 0 ? G.chapters - 1 : k >= G.chapters ? 0 : k);
            redraw = 3;
        }
    }
    wins_close(G.w, W_MAIN);
    s1st_load_flush();
}

/* ---- the record: STATUS / MAGIC / ITEM, laid out as the battle's status pages (X017), no Friendship tab ------------- */
/* the windows (round 4-6): the portrait, the movement type, WEAK TO, the page, the tabs, the description line */
static const u16 REC_WIN[V_REC][5] = {
    { 0, 6, 80, 80, 2 }, { 0, 83, 80, 30, 0 }, { 0, 110, 80, 80, 0 }, { 77, 24, 240, 166, 0 }, { 77, 6, 240, 26, 0 },
    { 0, 187, 317, 30, 0 },
};
/* the movement types (the data's names: tools/data/monsters.py MOVEMENT) */
static const char *const MOVE_NAME[13] = { "Unknown", "Normal", "Centaur", "Beast", "Tank", "Flying", "Floating",
                                           "Aquatic", "Archer", "Bowknight", "Elf", "Mage", "Healer" };
static const char *const WEAK_NAME[5] = { "Magic", "Holy", "Demon", "Vandal", "Arrows" };
#define CREATURES(k)        ((const u8 *)((k) == 0 ? 0x06086C98 : (k) == 1 ? 0x06086CB8 : (k) == 2 ? 0x06086CDC \
                                                          : 0x06086CF8))   /* X013: lists 5-8, u8 ids, 0-ended */
/* the status page's stats under HP and MP: the game's labels (X017) and the row's values; GOLD for EXP */
static const u16 REC_STAT_MSG[6] = { 0x9D, 0x9E, 0x9F, 0xA2, 0xA0, 0 };
static const u8 REC_STAT_OFF[6] = { 4, 5, 6, 8, 7, 0x38 };

static Win V[V_REC];

static void record_head(Win *w, s32 id, const u8 *r, s32 lv)
{
    char b[12];
    msg(w, MSG_MONSTER + id, 90, 37, COL_WHITE);
    if (!lv) return;
    text(w, LV_UP, 90, 63, COL_WHITE);
    text_r(w, num(r[3], b), 156, 63, COL_WHITE);
}

#if OPT_BESTIARY_TRACKERS
/* ---- the Bestiary Trackers (bestiary_trackers.h): the right half of the STATUS page ----------------------------------- */
/* the scenario whose counters the entries are: the block's entry count is each scenario's own (bestiary_ids.h's, held against the data by
 * `bestiary.py ids --check`); -1: none (the Premium Disc's) */
#define TRK_X       188                                 /* the right half: the left column's stats end at 178 */
#define TRK_XR      312
static void tracker_page(Win *w, s32 id)
{
    s32 scen = G.entries == BT_N_S3 ? BT_SCEN_S3 : G.entries == BT_N_S1 ? BT_SCEN_S1 : G.entries == BT_N_S2 ? BT_SCEN_S2 : -1;
    s32 k, c, tot, m, x, y, wd[BT_CHARS], n, ok, fit;
    u32 bits = 0;
    s16 px[BT_CHARS], py[BT_CHARS], mx = 0, my = 0;
    const u8 *r = 0;
    char nm[BT_CHARS][14], more[16];
    if (scen >= 0 && CART_CODE_READY()) r = CART_CALL(bt_rec, u8 *, (s32, s32))(scen, id);
    if (!r) return;                                      /* no cartridge (the builder refuses that): nothing to show */
    text(w, "Damage Dealt", TRK_X, 76, COL_YELLOW);
    number_r(w, MEM16(r), TRK_XR, 76, COL_WHITE);
    text(w, "Damage Taken", TRK_X, 89, COL_YELLOW);
    number_r(w, MEM16(r + 2), TRK_XR, 89, COL_WHITE);
    text(w, "Defeated", TRK_X, 102, COL_YELLOW);
    number_r(w, MEM16(r + 4), TRK_XR, 102, COL_WHITE);
    text(w, "Losses", TRK_X, 128, COL_YELLOW);
    /* (ag2b: the bit of character c taken from a byte shifted one place a step, a constant shift: the SH-2 has no variable shift and the
     * overlay links with no libgcc, so `byte >> (c & 7)` was an undefined __ashrsi3) */
    for (c = tot = 0; c < BT_CHARS; c++, bits >>= 1) {
        if (!(c & 7)) bits = r[6 + (c >> 3)];
        if (bits & 1) {                                  /* the names as the records hold them (printable ASCII; the others '?') */
            const u8 *q = x002_record(c);
            for (k = 0; k < 12 && q[k]; k++) nm[tot][k] = q[k] >= 32 && q[k] < 127 ? q[k] : '?';
            nm[tot][k] = 0;
            wd[tot] = width(nm[tot]) + 9;
            tot++;
        }
    }
    if (!tot) {
        text(w, "-", TRK_X, 141, COL_WHITE);
        return;
    }
    /* the names in order on up to three lines; when they don't all fit, as many as leave room for "+n more" (BT3 A) */
    for (m = tot; m >= 0; m--) {
        num(tot - m, more + 1);
        more[0] = '+';
        k = 0;
        while (more[k]) k++;
        for (n = 0; "more"[n]; n++) more[k + 1 + n] = "more"[n];
        more[k] = ' ';
        more[k + 1 + n] = 0;
        ok = 1;
        for (c = 0, x = TRK_X, y = 141; c <= m && ok; c++) {
            fit = c < m ? wd[c] : tot > m ? width(more) : 0;
            if (c == m && !fit) break;
            if (x + fit > TRK_XR + 8) {
                x = TRK_X;
                y += 13;
            }
            if (y > 167) ok = 0;
            else if (c < m) {
                px[c] = x;
                py[c] = y;
            } else {
                mx = x;
                my = y;
            }
            x += fit;
        }
        if (ok) break;
    }
    for (c = 0; c < m; c++) text(w, nm[c], px[c], py[c], COL_WHITE);
    if (tot > m) text(w, more, mx, my, COL_WHITE);
}
#endif

/* a page of the record (tab 0 STATUS, 1 MAGIC, 2 ITEM) with the choice sel on it (MAGIC: the spell, ITEM: the item) */
static void record_page(s32 tab, s32 sel, s32 id, const u8 *r)
{
    Win *w = &V[V_BIG];
    s32 k, n, x, v, y, it[3], sp[3], lv[3];
    u8 *q;
    char b[12];
    win_clear(w);
    win_clear(&V[V_DESC]);
    win_clear(&V[V_TABS]);
    for (k = R_SPELL; k < R_COUNT; k++) rec_free(G.rec[k]);
    for (k = 0, x = 88; k < 3; k++) {                   /* the tabs (the translation's spacing: 13 after each) */
        msg(&V[V_TABS], 0x99 + k, x, 14, k == tab ? COL_WHITE : COL_TAB_OFF);
        x += x003_msg_width(0x99 + k) + 13;
    }
    x003_style_reset();
    record_head(w, id, r, tab < 2);
    if (G.cursor) x003_cursor_free(G.cursor);
    G.cursor = 0;
    if (tab == 0) {
        for (k = 0; k < 2; k++) {
            text(w, k ? "MP" : "HP", 90, 76 + 13 * k, COL_WHITE);
            v = k ? r[2] : r[0] << 8 | r[1];
            text_r(w, num(v, b), 153 - width("/"), 76 + 13 * k, COL_WHITE);
            text(w, "/", 153 - width("/"), 76 + 13 * k, COL_WHITE);
            text_r(w, b, 178, 76 + 13 * k, COL_WHITE);
        }
        for (k = 0; k < 6; k++) {
            if (REC_STAT_MSG[k]) msg(w, REC_STAT_MSG[k], 90, 102 + 13 * k, COL_YELLOW);
            else text(w, "GOLD", 90, 102 + 13 * k, COL_YELLOW);
            number_r(w, k == 5 ? r[0x38] << 8 | r[0x39] : r[REC_STAT_OFF[k]], 178, 102 + 13 * k, COL_WHITE);
        }
#if OPT_BESTIARY_TRACKERS
        tracker_page(w, id);                            /* the right half: the four counters */
#endif
        return;
    }
    if (tab == 1) {
        for (k = n = 0; k < 3; k++)
            if (r[0x14 + 2 * k]) {
                sp[n] = r[0x14 + 2 * k];
                lv[n++] = r[0x15 + 2 * k];
            }
        text(w, LV_UP, 90, 78, COL_WHITE);
        text(w, "MP", 114, 78, COL_WHITE);
        msg(w, 0xBA, 138, 78, COL_WHITE);
        s1st_decompress(MARKS_IMG, 0x060BE000);
        for (k = 0; k < n; k++) {
            icon(w, G.rec[R_SPELL + k], sp[k], 183, 34 + 24 * k, 1, 0);
            msg(w, SPELL_MENU_NAME_MSG(sp[k]), 204, 37 + 24 * k, COL_WHITE);
            if (w->h) x017_marks(w->h, G.rec[R_MARKS + 4 * k], lv[k], 205 - w->ox + 8, 49 + 24 * k - w->oy + 4, 0);
        }
        if (n) {
            q = x002_spell_row(sp[sel]);
            for (k = 0, y = 91; k < lv[sel]; k++, y += 13) {
                number_r(w, k + 1, 104, y, COL_WHITE);
                number_r(w, q[6 + 4 * k], 128, y, COL_WHITE);
                v = q[7 + 4 * k];
                if (v <= 0) text_r(w, "-----", 168, y, COL_WHITE);
                else if (v > 0xFE) text_r(w, "MAX", 168, y, COL_WHITE);
                else number_r(w, v, 168, y, COL_WHITE);
            }
            msg(&V[V_DESC], SPELL_DESC_MSG(sp[sel]), 9, 197, COL_WHITE);
            G.cursor = x003_cursor_new(w->h, 0, 24, 24, 0);
            x003_cursor_move(G.cursor, 183 - w->ox - 2 + 2, 34 + 24 * sel - w->oy, 6);
        }
        msg(w, 0xA8, 90, 145, COL_YELLOW);
        msg(w, 0x9E, 90, 161, COL_YELLOW);
        x = x003_msg_width(0xA8);
        n = x003_msg_width(0x9E);
        x = 90 + (x > n ? x : n) + 3;
#if OPT_POISON_ELEMENT
        {   /* OPT_POISON_ELEMENT (the owner's round 95, 2A): an eighth column, "Psn" over the row's +0x13 (the status page's
             * word); the gaps are 5 as before unless the eight columns would pass the page's inside (x 309): then as much
             * as fits */
            s32 g, cw;
            for (k = n = 0; k < 8; k++) {
                v = (s8)r[k < 7 ? ELEM_OFF[k] : 0x13];
                y = width(num(v, b));
                cw = k == 4 ? width("Erth") : k == 7 ? width("Psn") : x003_msg_width(0xA9 + k - (k > 4));
                n += y > cw ? y : cw;
            }
            g = (309 - x - n) / 7;
            if (g > 5) g = 5;
            if (g < 1) g = 1;
            for (k = 0; k < 8; k++) {
                v = (s8)r[k < 7 ? ELEM_OFF[k] : 0x13];
                num(v, b);
                n = k == 4 ? width("Erth") : k == 7 ? width("Psn") : x003_msg_width(0xA9 + k - (k > 4));
                y = width(b) - n;
                if (y > 0) x += y / 2;
                if (k == 4) text(w, "Erth", x, 145, COL_ORANGE);
                else if (k == 7) text(w, "Psn", x, 145, COL_WHITE);
                else msg(w, 0xA9 + k - (k > 4), x, 145, COL_WHITE);
                text_c(w, b, x, n, 161, COL_WHITE);
                x += n + g + (y > 0 ? y - y / 2 : 0);
            }
        }
#else
        for (k = 0; k < 7; k++) {                       /* the game's six element names, Erth between Wnd and Lght; a */
            v = (s8)r[ELEM_OFF[k]];                     /* column as wide as its name or its value, 5 apart */
            num(v, b);
            n = k == 4 ? width("Erth") : x003_msg_width(0xA9 + k - (k > 4));
            y = width(b) - n;
            if (y > 0) x += y / 2;
            if (k == 4) text(w, "Erth", x, 145, COL_ORANGE);
            else msg(w, 0xA9 + k - (k > 4), x, 145, COL_WHITE);
            text_c(w, b, x, n, 161, COL_WHITE);
            x += n + 5 + (y > 0 ? y - y / 2 : 0);
        }
#endif
        return;
    }
    /* ITEM: the weapon's type, range and the monster's specials; the weapon, the accessory and the drop (again) */
    it[0] = (r[0x1C] << 8 | r[0x1D]) & ITEM_ID_MASK;
    it[1] = (r[0x1E] << 8 | r[0x1F]) & ITEM_ID_MASK;
    it[2] = (r[0x3A] << 8 | r[0x3B]) & ITEM_ID_MASK;
    msg(w, 0xAF, 90, 54, COL_YELLOW);
    text(w, "RNG", 90, 85, COL_YELLOW);
    msg(w, 0xB0, 144, 85, COL_YELLOW);
    text_r(w, "-", 162, 100, COL_WHITE);
    if (it[0]) {
        q = x002_item_row(it[0]);
        msg(w, MSG_TYPE + q[2], 90, 69, COL_WHITE);
        number_r(w, q[5] >> 4, 118, 100, COL_WHITE);
    } else {
        text(w, "-", 90, 69, COL_WHITE);
        text_r(w, "-", 118, 100, COL_WHITE);
    }
    msg(w, 0xB1, 90, 116, COL_YELLOW);
    for (k = n = 0; k < 4; k++) {
        v = r[0x28 + k];
        for (x = 0; x < k && r[0x28 + x] != v; x++);
#if OPT_EXTENDED_SPECIALS
        /* the special's name by its full id (registry_specials.h; a mark from 0x6800 past 255, which X003 answers from the
         * specials block). The row is the disc's X019 row of the scenario's own monster id, whose byte is the whole id:
         * the high bits of a special past 255 live only in the battle bank's column (EXTENDED_SPECIALS.md 3.2), with
         * the master table's low byte, which the disc rows do not share (S2's Tybalt: 0xC4 here, 0x100 = 0x00 + bits there) */
        if (v && x == k) msg(w, SPEC_NAME_MSG(v), 90, 130 + 13 * n++, COL_WHITE);
#else
        if (v && x == k) msg(w, MSG_SPECIAL + v, 90, 130 + 13 * n++, COL_WHITE);
#endif
    }
    if (!n) text(w, "-", 90, 130, COL_WHITE);
    for (k = n = 0; k < 3; k++) {
        if (!it[k]) continue;
        icon(w, G.rec[R_EQU + k], it[k], 181, 34 + 24 * k, 0, k < 2);
        msg(w, MSG_ITEM + it[k], 202, 40 + 24 * k, COL_WHITE);
        if (n++ == sel) {
            msg(&V[V_DESC], MSG_ITEM_TEXT + it[k], 9, 197, COL_WHITE);
            G.cursor = x003_cursor_new(w->h, 0, 24, 24, 0);
            x003_cursor_move(G.cursor, 181 - w->ox, 34 + 24 * k - w->oy, 6);
        }
    }
}

/* the record of the selected monster until cancel: left / right the tabs, up / down the spell or item */
static void record(void)
{
    s32 id = G.ent[G.cstart[G.chapter] + G.sel][0], tab = 0, sel = 0, k, n, cats;
    const u8 *r = row_of(G.sel), *l;
    u16 pad;
    wins_open(V, REC_WIN, V_REC);
    /* the left column: the movement type, WEAK TO (the creature categories, Arrows for fliers: up to 3) */
    text(&V[V_MOVE], r[0x41] < 13 ? MOVE_NAME[r[0x41]] : "-", 11, 92, COL_WHITE);
    text(&V[V_WEAK], "WEAK TO", 11, 119, COL_YELLOW);
    for (k = n = 0; k < 5 && n < 3; k++) {
        cats = 0;
        if (k < 4) {
            for (l = CREATURES(k); *l; l++)
                if (*l == id) cats = 1;
        } else
            cats = (u8)(r[0x41] - 5) <= 1;
        if (cats) text(&V[V_WEAK], WEAK_NAME[k], 11, 135 + 13 * n++, COL_WHITE);
    }
    if (!n) text(&V[V_WEAK], "-", 11, 135, COL_WHITE);
    record_page(0, 0, id, r);
    portrait(&V[V_PORT], G.rec[R_PORT], G.sel, 8, 14);
    for (;;) {
        s1st_frame_wait(1);
        pad = PAD_PRESSED;
        if (pad & MEM16(GS + 0x106)) {
            s1st_sound(0x201);
            break;
        }
        if (pad & 0xC000) {
            tab = tab + (pad & 0x8000 ? 1 : 2);
            if (tab > 2) tab -= 3;
            sel = 0;
        } else if (PAD_REPEAT & 0x3000 && tab) {
            for (k = n = 0; k < 3; k++)
                n += tab == 1 ? r[0x14 + 2 * k] != 0 : ((k < 2 ? r[0x1C + 2 * k] << 8 | r[0x1D + 2 * k]
                                                               : r[0x3A] << 8 | r[0x3B]) & ITEM_ID_MASK) != 0;
            k = sel + (PAD_REPEAT & 0x1000 ? -1 : 1);
            if (k < 0 || k >= n) continue;
            sel = k;
        } else
            continue;
        s1st_sound(0x200);
        record_page(tab, sel, id, r);
    }
    wins_close(V, V_REC);
}

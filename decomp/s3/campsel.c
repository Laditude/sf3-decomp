/* The Campaign select (switch OPT_CAMPAIGN_SELECT; decomp/include/campsel.h): an overlay at 0x06078000 that the
 * Definitive's title scene loads and calls when Start is pressed. Three windows after the user's mockups (15 Nov 2026,
 * Work/analysis/mockups_2026-11-15g/campaign_select.html, the 320 x 224 picture): a wide top window with the chosen
 * campaign's title (its art waits for the title-art mod: the name stands in, as the mockup does for entries with no art),
 * the list of the entries with the engine's selection box, and a two-line info window under it. The engine's own
 * windows, text and cursor (X003), as the Bestiary draws them; nothing stays resident.
 *
 * Returns 1 when an open entry was chosen (its choice byte, campsel.h CAMPSEL_CHOICE, is set for the new game), 0 when
 * the player backed out (the title goes on). Up and down move (held: repeat), the confirm buttons choose, cancel backs
 * out; an entry that isn't open is shown in grey, its info line says so, and choosing it only sounds the refusal. */
#include "sf3.h"
#include "campsel.h"

#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_file_load_wait CALLF(FN1ST(0x060124F4), s32, (s32, u32))     /* a file loaded now (id, to) */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define x003_reset          CALLF(0x06036800, void, (s32))         /* export 0: the text system reset (0: full size) */
#define x003_window         CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* export 2: (centre x, y, w, h, kind) */
#define x003_window_close   CALLF(0x06036830, void, (u32))         /* export 4: with its sound */
#define x003_clear_rect     CALLF(0x06036860, void, (u32, s32, s32, s32, s32))  /* export 8: the elements inside removed */
#define x003_string         CALLF(0x060368C0, s32, (const char *, u32, s32, s32))   /* export 16: ASCII at (x, y) */
#define x003_colour         CALLF(0x0603692C, void, (s32))         /* export 25: the text colour */
#define x003_cursor_new     CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* export 32: (window, 0 a box, w, h) */
#define x003_cursor_move    CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* export 33: (cursor, x, y, colour) */
#define x003_cursor_free    CALLF(0x06036998, void, (u32))         /* export 34 */
#define GS                  ((u8 *)MEM32(0x0602A054))   /* +0x104 confirm, +0x106 cancel */
#define PAD_PRESSED         MEM16(0x060214AE)
#define PAD_REPEAT          MEM16(0x060214B4)
#define FONT                (MEM32(0x00200000))          /* the bank's font: 26 bytes a code from 32, u16 width first */
#define COL_YELLOW          6
#define COL_WHITE           7
#define COL_GREY            15

/* the layout (screen pixels, the mockup's): outer rectangles x, y, w, h */
#define TOP_X   73
#define TOP_Y   1
#define TOP_W   174
#define TOP_H   64
#define GAP     2                       /* the windows overlap by their frames */
#define LIST_Y  (TOP_Y + TOP_H - GAP)
#define ROW     13
#define LIST_H  (CAMPSEL_ENTRIES * ROW + 16)
#define INFO_X  4
#define INFO_W  312
#define INFO_H  40
#define INFO_Y  (LIST_Y + LIST_H - GAP)

typedef struct { u8 open, action; u16 name, info, off; } Entry;
typedef struct { u32 magic, count; Entry e[CAMPSEL_ENTRIES]; } Block;

typedef struct { u32 h; s32 ox, oy; } Win;

extern const Block cs_block;            /* the data block (campsel_build.py) */
#if OPT_SAVE_UNIFIED
static const u32 cs_word[3] = { 0xF331, 0xF310, 0xF321 };   /* banks 0-2's words (SAVE_FORMAT.md 11.1.1) */
#endif

static s32 width(const char *s)
{
    s32 w = 0;
    while (*s) w += MEM16(FONT + (*s++ - 32) * 26);
    return w;
}

static void win_open(Win *w, s32 x, s32 y, s32 ww, s32 hh)
{
    w->ox = x + 8;
    w->oy = y + 8;
    w->h = x003_window(x + 8 + (ww - 16) / 2, y + 16 + (hh - 16) / 2, ww - 16, hh - 16, 0);
}

/* text with its first column and row at screen (x, y) (X003 draws a character's row 0 at the window's (x + 1, y + 3)) */
static void text(Win *w, const char *s, s32 x, s32 y, s32 col)
{
    if (!w->h) return;
    x003_colour(col);
    x003_string(s, w->h, x - w->ox - 1, y - w->oy - 3);
}

static void text_c(Win *w, const char *s, s32 x, s32 span, s32 y, s32 col)
{
    text(w, s, x + (span - width(s)) / 2, y, col);
}

static const char *str(u32 at)
{
    return (const char *)&cs_block + at;
}

/* a description over two lines of the info window: the first line takes the words that fit (296 px), the rest is the
 * second */
static void info_draw(Win *w, const char *s, s32 col)
{
    char a[96], b[96];
    s32 n, len = 0, fit = 0, brk, k;
    while (s[len] && len < 90) len++;
    for (n = 1; n <= len; n++) {
        for (k = 0; k < n; k++) a[k] = s[k];
        a[n] = 0;
        if (width(a) > INFO_W - 16) break;
        fit = n;
    }
    brk = len;
    if (fit < len) {                                /* the last space inside what fits */
        for (brk = fit; brk > 0 && s[brk] != ' '; brk--) ;
        if (!brk) brk = fit;
    }
    for (k = 0; k < brk; k++) a[k] = s[k];
    a[brk] = 0;
    n = brk;
    while (s[n] == ' ') n++;
    for (k = 0; s[n + k] && k < 90; k++) b[k] = s[n + k];
    b[k] = 0;
    text_c(w, a, INFO_X, INFO_W, INFO_Y + 8, col);
    text_c(w, b, INFO_X, INFO_W, INFO_Y + 8 + 12, col);
}

static void draw(Win *top, Win *list, Win *info, u32 cursor, s32 sel)
{
    const Entry *e = &cs_block.e[sel];
    s32 k;
    x003_clear_rect(top->h, -1, -1, 400, 400);
    x003_clear_rect(info->h, -1, -1, 400, 400);
    text_c(top, str(e->name), TOP_X, TOP_W, TOP_Y + (TOP_H - 12) / 2, e->open ? COL_YELLOW : COL_GREY);
    for (k = 0; k < CAMPSEL_ENTRIES; k++)
        text_c(list, str(cs_block.e[k].name), TOP_X, TOP_W, LIST_Y + 8 + k * ROW, cs_block.e[k].open ? COL_WHITE : COL_GREY);
    info_draw(info, str(e->open ? e->info : e->off), e->open ? COL_WHITE : COL_GREY);
    x003_cursor_move(cursor, TOP_X + 6 - list->ox + 2, LIST_Y + 8 + sel * ROW - list->oy - 1, 6);   /* the box's border from (6, row - 3) */
}

s32 cs_main(void)
{
    Win top, list, info;
    u32 cursor;
    s32 sel = 0, res = 0, k, redraw = 1, wait;
    u16 pad;
    if (cs_block.magic != CAMPSEL_MAGIC) return 0;
    /* (23 Nov 2026, found on the all-in-one's image) the text system reset first (X003 export 0, x003_init: the window
     * table, the element pool, the cells and X003's two drawing tasks): at the title X003's state is not usable. X002's
     * opening (export 71) loads the movie player X009 to 0x06037000, over X003's upper code and its variables (the
     * window table 0x0603BEC0 and the pool are past X003's file, so the title's reload of X003 (file 0x1C6) leaves the
     * player's code there), and its task reset removed X003's tasks: every window slot read as taken, x003_window
     * returned 0, and the first call on that window (export 8) followed garbage links (1ST's address error report).
     * The title draws no X003 window of its own; Gabriel's room after it resets the text system as before */
    x003_reset(0);
    win_open(&top, TOP_X, TOP_Y, TOP_W, TOP_H);
    win_open(&list, TOP_X, LIST_Y, TOP_W, LIST_H);
    win_open(&info, INFO_X, INFO_Y, INFO_W, INFO_H);
    cursor = x003_cursor_new(list.h, 0, TOP_W - 12 - 3, 14, 0);
    for (k = CAMPSEL_ENTRIES - 1; k >= 0; k--)      /* the cursor starts on the first open entry */
        if (cs_block.e[k].open && cs_block.e[k].action >= CAMPSEL_ACT_BANK && cs_block.e[k].action < CAMPSEL_ACT_OPTIONS) sel = k;
    MEM8(CAMPSEL_CHOICE) = 0;
    s1st_frame_wait(2);                             /* (the Start that opened the list is over) */
    for (;;) {
        if (redraw) {
            draw(&top, &list, &info, cursor, sel);
            redraw = 0;
        }
        s1st_frame_wait(1);
        pad = PAD_PRESSED;
        if (pad & MEM16(GS + 0x106)) {
            s1st_sound(0x201);
            break;
        }
        if (pad & (MEM16(GS + 0x104) | 0x800)) {
            const Entry *e = &cs_block.e[sel];
            if (!e->open) {
                s1st_sound(0x202);
                continue;
            }
            s1st_sound(0x201);
            MEM8(CAMPSEL_CHOICE) = e->action;
#if OPT_SAVE_UNIFIED
            /* (23 Nov 2026, the all-in-one Definitive) the game state's version word the chosen scenario's own, as each
             * bank's new game writes it: X032's file menu in Gabriel's room lists that scenario's files by the word's
             * digit (SF3DEF<n>, SFORCE3<n>), and a file read goes to its bank by the word (banks.c bank_after_load), as
             * the Standalones' power-on word does (BANK_BOOT_WORD) */
            if ((u32)(e->action - CAMPSEL_ACT_BANK) < 3) MEM32(GS) = cs_word[e->action - CAMPSEL_ACT_BANK];
#endif
            res = 1;
            break;
        }
        if (PAD_REPEAT & 0x3000) {
            k = sel + (PAD_REPEAT & 0x1000 ? -1 : 1);
            if (k < 0) k = CAMPSEL_ENTRIES - 1;
            if (k >= CAMPSEL_ENTRIES) k = 0;
            s1st_sound(0x200);
            sel = k;
            redraw = 1;
        }
    }
    x003_cursor_free(cursor);
    x003_window_close(top.h);
    x003_window_close(list.h);
    x003_window_close(info.h);
    for (wait = 0; wait < 30; wait++) {             /* X003 frees a window when its closing animation ends */
        s1st_frame_wait(1);
        for (k = 0; k < 12; k++)
            if (MEM32(0x0603BEC0 + 56 * k + 4)) break;
        if (k == 12) break;
    }
    return res;
}

/* The Campaign select (switch OPT_CAMPAIGN_SELECT; decomp/include/campsel.h): an overlay at 0x06078000 that a scene opens
 * with CAMPSEL_OPEN: the generic Gabriel's room (S3's X1DREAM, scene 1 entry 1) after the title's Start, the user's flow of
 * 23 Nov 2026 (playtest P2). The user's final mockup round (15 Nov 2026, Work/analysis/mockups_2026-11-15g/
 * campaign_select.html, round 7; its geometry is round 5's, the banners rounds 5-7's, its background Gabriel's room) on
 * the 320 x 224 screen: a top window (73, 1, 174 x 64) with the chosen entry's banner (160 x 52 at (80, 7): the scenario's
 * title screen, the Premium Disc's title or its Mode Select picture, the Synchronology's art) or, for an entry with none,
 * its name; the list window under it (73, 64, 174 x 120: eight rows of 13 px, the engine's box cursor, 162 x 18 at its
 * widest); the two-line info window (4, 183, 312 x 40). The windows slot together: each starts on the last row of the one
 * above (round 5). The engine's own windows, text and cursor (X003), as the Bestiary draws them; nothing stays resident.
 *
 * The banners are read from the overlay's own file (after its code part, campsel.h) into the top of 1ST's VDP1 texture
 * map when the list opens, and freed when it closes. Measured at S3's title (23 Nov 2026, the list's first place): the
 * title's own pictures sit outside the map (its 320 x 224 picture at 0x25C30000-0x25C52FFF, "PRESS START BUTTON" at
 * 0x25C20000-0x25C22FFF), X003's cells and the map's handles end at 0x25C1E2FF, and the top of the map up to 0x25C7D000
 * is free: the six banners take 0x25C64800-0x25C7CFFF. Wherever the top blocks are not free the entries show their names.
 *
 * Up and down move (held: repeat), the confirm buttons choose, cancel backs out; an entry that isn't open is shown in
 * grey, its info line says so, and choosing it only sounds the refusal. Returns CAMPSEL_STAY or CAMPSEL_LEAVE with the
 * next scene written (campsel.h CAMPSEL_OPEN). */
#include "sf3.h"
#include "campsel.h"
#if OPT_SAVE_UNIFIED
#include "save_global.h"
#endif

#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_flush     CALLF(FN1ST(0x06011F7C), void, (void))        /* the loader emptied, its open files closed */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* part of a file loaded now (id, to,
                                                                      byte offset (a sector's), bytes) */
#define s1st_load_file      CALLF(FN1ST(0x060124F4), s32, (s32, u32))     /* a whole file loaded now (id, to) */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_tex_free       CALLF(FN1ST(0x060139F8), s32, (s32))          /* a texture handle freed (its map blocks too) */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* the first free texture handle (640: none) */
#define x003_reset          CALLF(0x06036800, void, (s32))         /* export 0: the text system reset (0: full size) */
#define x003_window         CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* export 2: (centre x, y, w, h, kind) */
#define x003_window_close   CALLF(0x06036830, void, (u32))         /* export 4: with its sound */
#define x003_clear_rect     CALLF(0x06036860, void, (u32, s32, s32, s32, s32))  /* export 8: the elements inside removed */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: an element (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: added to a window as type */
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
/* 1ST's texture records (1st.c): the map (a handle per 256 bytes of VDP1 memory from 0x25C0C300, 0x70D of them, -1
 * free) and each handle's CG address / 8 (0: the handle is free) */
#define TEX_MAP(i)          MEMS16(0x06028320 + (i) * 2)
#define TEX_BLOCKS          0x70D
#define TEX_CG(h)           MEM16(MEM32(0x06021920) + (h) * 2)
/* X003's windows: +54 the kind (0: shaded by the VDP2 window X003 builds from the shaded windows' spans, which
 * darkens the RGB sprites inside, as the Bestiary found; 2: a frame without shading), and the flag that has the spans
 * rebuilt at the next frame (x003.c x003_task2) */
#define WIN_KIND(w)         MEM8((w) + 54)
#define X003_SPANS_DIRTY    MEM32(0x0603C860)
/* the overlay slot past the code and block (campsel_build.py checks they end below it): the banners' read buffer */
#define CS_BUF              0x06079000
#define CS_BUF_BYTES        (0x06080000 - CS_BUF)       /* 14 sectors */

/* the layout (screen pixels, the mockup's): outer rectangles x, y, w, h */
#define TOP_X   73
#define TOP_Y   1
#define TOP_W   174
#define TOP_H   64
#define OVER    1                       /* a window starts on the last row of the one above (its frame's top row is clear) */
#define LIST_Y  (TOP_Y + TOP_H - OVER)
#define ROW     13
#define LIST_H  (CAMPSEL_ENTRIES * ROW + 16)
#define INFO_X  4
#define INFO_W  312
#define INFO_H  40
#define INFO_Y  (LIST_Y + LIST_H - OVER)
#define BAN_X   (TOP_X + 7)             /* the banner: 3 px of the frame's blue at the sides, 2 above and below */
#define BAN_Y   (TOP_Y + 6)
/* the box cursor: X003's pulse (0x0603B5D8) grows it by d = -1 .. 2 a side; on the screen (Beetle) a box of w x h at
 * (x, y) covers x - d - 1 .. x + w + d and y - d - 1 .. y + h + d, so at its widest the mockup's 162 x 18 from (79, row + 5)
 * (measured 23 Nov 2026: a 158 x 14 box at (81, row + 7) came out 158 to 164 wide) */
#define CUR_W   (TOP_W - 18)
#define CUR_H   12

typedef struct { u8 open, action, banner, pad; u16 name, info, off, pad2; } Entry;
typedef struct { u32 magic, count, art_off, art_bytes; Entry e[CAMPSEL_ENTRIES]; } Block;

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

/* an RGB picture element of w x h at the VDP1 address vram, its top left at screen (x, y) (the Bestiary's image()) */
static void image(Win *w, u32 vram, s32 iw, s32 ih, s32 x, s32 y)
{
    u8 *c;
    if (!w->h || !(c = x003_cmd_new())) return;
    MEM16(c + 8) = x - w->ox + iw / 2;
    MEM16(c + 10) = y - w->oy + ih / 2;
    MEM32(c + 12) = 0x10000;
    MEM16(c + 16) = 2;
    MEM16(c + 20) = 0x28;
    MEM16(c + 22) = 0;
    MEM16(c + 24) = (vram - 0x25C00000) >> 3;
    MEM16(c + 26) = iw / 8 << 8 | ih;
    x003_cmd_link(w->h, c, 2);
}

/* the banners read from the file into VDP1 memory at art: through the overlay slot's free part (CS_BUF, whole sectors a
 * read) and copied by the CPU. Each part read as the Bestiary's part_load does: the loader flushed and given a frame
 * first (ENGINE_NOTES "partial reads": 1ST keeps the file open in a load slot after the scene's read of the code part;
 * without the flush the next read of it, at 0x8000, never ended on the title (Beetle, 23 Nov 2026: its record stayed at
 * "reading", nothing arrived) */
static void art_read(s32 file, u32 art)
{
    u32 done, n, k;
    for (done = 0; done < cs_block.art_bytes; done += n) {
        n = cs_block.art_bytes - done;
        if (n > CS_BUF_BYTES) n = CS_BUF_BYTES;
        s1st_load_flush();
        s1st_frame_wait(1);
        s1st_load_at(file, CS_BUF, cs_block.art_off + done, n);
        for (k = 0; k < n; k += 4)
            MEM32(art + done + k) = MEM32(CS_BUF + k);
    }
}

/* VDP1 memory for the banners at the top of 1ST's texture map, marked there as handle h's (the allocator's own record,
 * so nothing is given it while the list is up; s1st_tex_free gives it back): its address, 0 when those blocks aren't
 * free. Not the allocator's first fit: the scene's pictures outside the map lie in its lower part (see above) */
static u32 art_alloc(s32 h, u32 bytes)
{
    s32 n = (bytes + 0xFF) >> 8, i;
    if (h >= 0x280 || n > TEX_BLOCKS) return 0;
    for (i = TEX_BLOCKS - n; i < TEX_BLOCKS; i++)
        if (TEX_MAP(i) != -1) return 0;
    for (i = TEX_BLOCKS - n; i < TEX_BLOCKS; i++)
        TEX_MAP(i) = h;
    TEX_CG(h) = (0xC300 + ((TEX_BLOCKS - n) << 8)) >> 3;
    return 0x25C0C300 + ((TEX_BLOCKS - n) << 8);
}

/* a description over two lines of the info window: the first line takes the words that fit (296 px), the rest is the
 * second; each line centred (round 3) */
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

/* the top window: the entry's banner over the whole body (the window unshaded, so the picture keeps its colours), or
 * its name centred over the shaded body as the list's (an entry with no banner, or no banners read) */
static void top_draw(Win *top, const Entry *e, u32 art)
{
    s32 kind = 0;
    x003_clear_rect(top->h, -1, -1, 400, 400);
    if (art && e->banner != CAMPSEL_NO_BANNER) {
        image(top, art + e->banner * CAMPSEL_BANNER_BYTES, CAMPSEL_BANNER_W, CAMPSEL_BANNER_H, BAN_X, BAN_Y);
        kind = 2;
    } else
        text_c(top, str(e->name), TOP_X, TOP_W, TOP_Y + (TOP_H - 12) / 2, e->open ? COL_YELLOW : COL_GREY);
    if (top->h && WIN_KIND(top->h) != kind) {
        WIN_KIND(top->h) = kind;
        X003_SPANS_DIRTY = 1;
    }
}

/* the list's names once (names: the first draw), the top and info windows for the entry, the cursor moved to it. (23 Nov 2026: the
 * first version wrote the names again at every move without removing the old ones; X003's 255 elements ran out after
 * two moves, and the info window's lines and the top window's name were left out) */
static void draw(Win *top, Win *list, Win *info, u32 cursor, s32 sel, u32 art, s32 names)
{
    const Entry *e = &cs_block.e[sel];
    s32 k;
    top_draw(top, e, art);
    x003_clear_rect(info->h, -1, -1, 400, 400);
    for (k = 0; names && k < CAMPSEL_ENTRIES; k++)
        text_c(list, str(cs_block.e[k].name), TOP_X, TOP_W, LIST_Y + 8 + k * ROW, cs_block.e[k].open ? COL_WHITE : COL_GREY);
    info_draw(info, str(e->open ? e->info : e->off), e->open ? COL_WHITE : COL_GREY);
    x003_cursor_move(cursor, TOP_X + 9 - list->ox, LIST_Y + 8 + sel * ROW - list->oy, 6);   /* its corner (82, row + 8) */
}

#if OPT_SAVE_UNIFIED
/* the Options entry (O25; the user's rules, 23 Nov 2026: SF3GLOBAL is written from the main menu only, and the Sound follows
 * the Saturn's own setting until set there): the stored options into the game state (X032 export 2, SG_SHOW; X032 is
 * resident at 0x06088000, Gabriel's room loaded it), X018 (file 0x1D4, which shares the address) loaded over it and its
 * options menu (export 0, 0x060895C8) run on the game state (each change is written there at once; B leaves), X032
 * (file 0x1DE) loaded again with its export 11 (the backup library, as the room's boot runs it), and SG_WRITE: the game
 * state's options into the resident copy and the file. S3's file ids: the list opens in S3's room only */
#define CS_F_X018   0x1D4
#define CS_F_X032   0x1DE
static void options_run(void)
{
    s32 k;
    SG_CALL(SG_SHOW);
    s1st_load_file(CS_F_X018, 0x06088000);
    CALLF(0x060895C8, void, (void))();
    s1st_load_file(CS_F_X032, 0x06088000);
    CALLF(0x06088084, void, (void))();
    /* (options1, 26 Nov 2026) the options pages' new rows (event flag bytes 0x38-0x3A) into the resident copy's spare bytes:
     * SG_WRITE writes the block whole, its own copy (sg_prep) takes the game state's bytes only and has no room left */
    for (k = 0; k < SG_NEW_BYTES; k++)
        ((u8 *)SG_RAM_OPT)[SG_O_NEW + k] = SG_FLAGS[SG_NEW_AT + k];
    SG_CALL(SG_WRITE);
}
#endif

/* where the list leaves to (campsel.h CAMPSEL_OPEN): the game state's scene and entry */
static s32 leave(s32 scene, s32 entry)
{
    MEM16(GS + 0x10) = scene;
    MEM16(GS + 0x12) = entry;
    return CAMPSEL_LEAVE;
}

s32 cs_main(s32 file, s32 flags)
{
    Win top, list, info;
    u32 cursor, art = 0;
    s32 sel = 0, res, k, redraw = 2, wait, hart = 0x280, act = -1;
    u16 pad;
#if OPT_SAVE_UNIFIED
    s32 opt_sel = -1;
#endif
    if (cs_block.magic != CAMPSEL_MAGIC) return CAMPSEL_STAY;
    /* (23 Nov 2026, found on the all-in-one's image, with the list on the title's Start) the text system reset first (X003 export 0, x003_init: the window
     * table, the element pool, the cells and X003's two drawing tasks): at the title X003's state is not usable. X002's
     * opening (export 71) loads the movie player X009 to 0x06037000, over X003's upper code and its variables (the
     * window table 0x0603BEC0 and the pool are past X003's file, so the title's reload of X003 (file 0x1C6) leaves the
     * player's code there), and its task reset removed X003's tasks: every window slot read as taken, x003_window
     * returned 0, and the first call on that window (export 8) followed garbage links (1ST's address error report).
     * The title draws no X003 window of its own; Gabriel's room after it resets the text system as before: there
     * (S3's X1DREAM, the list's place since 23 Nov 2026) X003 is the room's own, and its reset would free the room's
     * kind-64 textures (x003_init's s1st_tex_reset(64): X1DREAM's three 16 x 16 sprites), so no reset there */
    if (flags & CAMPSEL_RESET_X003) x003_reset(0);
    /* the banners: the file's art part (49 sectors for six) into VDP1 memory */
    if (cs_block.art_bytes && file > 0 && (hart = s1st_handle_alloc()) < 0x280
        && (art = art_alloc(hart, cs_block.art_bytes)) != 0)
        art_read(file, art);
#if OPT_SAVE_UNIFIED
again:                                              /* (after the options menu: the list drawn anew) */
#endif
    win_open(&top, TOP_X, TOP_Y, TOP_W, TOP_H);
    win_open(&list, TOP_X, LIST_Y, TOP_W, LIST_H);
    win_open(&info, INFO_X, INFO_Y, INFO_W, INFO_H);
    cursor = x003_cursor_new(list.h, 0, CUR_W, CUR_H, 0);
    for (k = CAMPSEL_ENTRIES - 1; k >= 0; k--)      /* the cursor starts on the first open entry */
        if (cs_block.e[k].open && cs_block.e[k].action >= CAMPSEL_ACT_BANK && cs_block.e[k].action < CAMPSEL_ACT_OPTIONS) sel = k;
#if OPT_SAVE_UNIFIED
    if (opt_sel >= 0) sel = opt_sel;                /* the cursor stays on the Options entry */
    redraw = 2;
#endif
    MEM8(CAMPSEL_CHOICE) = 0;
    s1st_frame_wait(2);                             /* (a button that opened the list is over) */
    for (;;) {
        if (redraw) {
            draw(&top, &list, &info, cursor, sel, art, redraw == 2);
            redraw = 0;
        }
        s1st_frame_wait(1);
        pad = PAD_PRESSED;
        if (pad & MEM16(GS + 0x106)) {
            s1st_sound(0x201);
            break;                                  /* (act -1: back to the title) */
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
            act = e->action;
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
#if OPT_SAVE_UNIFIED
    if (act == CAMPSEL_ACT_OPTIONS) {
        options_run();
        opt_sel = sel;
        act = -1;
        goto again;
    }
#endif
    if (art) s1st_tex_free(hart);                   /* (the windows gone: no command reads the banners) */
    /* where it goes (the user, 23 Nov 2026): Scenario 3 goes on in S3's room (its file menu); Scenario 1 or 2 into its
     * own Gabriel scene (the S3 bank file's portal CAMPSEL_ROOM_SCENE + bank); the Synchronology into its room, S3's as
     * the placeholder (entered again, the choice byte set, so the list stays shut); backed out, the title */
    if (act < 0) res = leave(0, 1);
    else if (act == CAMPSEL_ACT_SYNC) res = leave(1, 1);
    else if ((u32)(act - CAMPSEL_ACT_BANK - 1) < 2) res = leave(CAMPSEL_ROOM_SCENE + act - CAMPSEL_ACT_BANK, 1);
    else res = CAMPSEL_STAY;
    return res;
}

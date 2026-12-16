/* X025 (S3 V1.001, base 0x06078000, file 0x1DA, 10,868 bytes): the HQ's bookcase (the advisor's records). Loaded at
 * 0x06078000 (X023, X026, X027, X033 and X044 share the address) by the HQ scenes, which first load the HQ's text
 * (file 0x300 at 0x00200000) and afterwards reload their own bank (SCENE_API.md "X025 / X026 / X027"). Slot 0 is the
 * one export (0x06078058); the code is 0x0607800C-0x06078C24, then the 198 source entries (0x06078C24) and the
 * portraits' offsets. 9 functions, all in C; three are X008's (the icon maker and the 8 KB buffer's clear and copy). */
#include "sf3.h"
#include "wide_classes.h"   /* OPT_WIDE_CLASSES: CLS_REC and the tier tests (the PC's 16-bit classes; wfix 2 Dec 2026) */

#pragma GCC optimize("no-tree-switch-conversion")   /* constants chosen by an if chain stay code, not a .rodata
                                                       table (as x022.c) */
#define NO_TABLES           __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables")))   /* a value
                                                       chain kept as compares, no jump table in .rodata (as x008.c) */

/* 1ST */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_flush     CALLF(FN1ST(0x06011F7C), void, (void))        /* every queued read dropped */
#define s1st_load_cb        CALLF(FN1ST(0x06012238), s32, (s32, u32, s32, s32, u32, u32))   /* part of a file queued (id,
                                                                      buffer, offset, bytes, done callback, its arg) */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (s32))          /* a handle freed */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out (handle, w,
                                                                      h, depth, source, 64) */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle */
#define s1st_debug_value    CALLF(FN1ST(0x0601431C), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_debug_number   CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_dma_copy       CALLF(FN1ST(0x06016E04), void, (u32, u32, s32))   /* (destination, source, bytes) */

/* X002 (0x0602A000) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag           CALLF(0x0602A090, s32, (u32))          /* export 12: a story flag */
#define x002_nibble         CALLF(0x0602A0FC, u32, (u32))          /* export 21: a 4-bit field (a character's force at
                                                                      4 x id: joined when its low 3 bits aren't 0) */
#define x002_class_tier     CALLF(0x0602A1BC, s32, (s32))          /* export 37: 2 above class 71, 1 above 31 */

/* X003 (text and windows, 0x06036800) */
#define x003_export2        CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* a window (x, y, w, h, kind) */
#define x003_window_close_se CALLF(0x06036830, void, (u32))        /* export 4: a window closed, with its sound */
#define x003_export8        CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* a window's area cleared (window, x,
                                                                      y, w, h) */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* export 23: a message argument (value, kind) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_number_style   CALLF(0x06036950, void, (s32))         /* export 28: 0x0603C608 (default 0) */
#define x003_msg_size       CALLF(0x06036968, void, (s32, s32 *, s32 *))   /* export 30: a message's width, height */
#define x003_msg_width      CALLF(0x0603695C, s32, (u32))          /* export 29: a message's width (it expands the
                                                                      message into the code buffer from 0, 0-ended) */
#define x003_print_codes    CALLF(0x060368B4, void, (s16 *, u32, s32, s32))   /* export 15: codes (0-ended) at (x, y) */
#define TEXT_CODES          ((s16 *)0x0603C660)     /* X003's code buffer */
#define FONT_WIDTH(c)       MEMS16(MEM32(0x00200000) + ((c) - 32) * 26)   /* a character's advance in the loaded bank's
                                                                      font (as x003_char) */
#define x003_export32       CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* a window's cursor (window, kind,
                                                                      w, h, 0) */
#define x003_export33       CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* its place (record, x, y, z) */
#define x003_export34       CALLF(0x06036998, void, (u32))         /* it removed */

#define PAD_PRESS           MEM16(0x060214AE)       /* the pad: pressed this frame */

/* the module's data */
#define SRC                 ((s16 *)0x06078C24)     /* 198 entries of 8 halfwords (ENTRY_*); 0x7FFF at +0 starts a
                                                       section */
#define TOP                 MEMS32(0x06079884)      /* the list's first entry */
#define CUR                 MEMS32(0x06079888)      /* the cursor's row (0-3) */
#define SECTION             MEMS32(0x0607988C)      /* the section of TOP + CUR */
#define FILL_BUF            MEM32(0x06079890)       /* an 8 KB buffer */
#define FACE_ADDR           ((u32 *)0x06079894)     /* a character portrait's offset in its file, by (face file, id,
                                                       class tier) (as X008's) */
#define FACE_OFFS2          ((u32 *)0x0607A5C4)     /* a portrait's offset in file 0xD1 by its number (p & 0x1000) */
#define WIN_MAIN            MEM32(0x0607AA74)       /* the entry's text */
#define WIN_FACE            MEM32(0x0607AA78)       /* its portrait */
#define WIN_LIST            MEM32(0x0607AA7C)       /* the list (4 rows) */
#define WIN_INFO            MEM32(0x0607AA80)       /* its details */
#define WIN_TITLE           MEM32(0x0607AA84)       /* the sections */
#define ENTRIES             ((s16 *)0x0607AA8C)     /* the entries shown (as SRC) */
#define COUNT               MEMS32(0x0607B6EC)
#define SECTIONS            ((s32 *)0x0607B6F4)     /* the sections' first entries (16, -1 ended) */
#define ARROW_UP            MEM32(0x0607B734)
#define ARROW_DN            MEM32(0x0607B738)
#define LIST_CURSOR         MEM32(0x0607B73C)
#define TITLE_CURSOR        MEM32(0x0607B740)
#define PORTRAIT            ((u32 *)0x0607B750)     /* the portrait's icon record */

/* an entry (ENTRIES / SRC + 8 k halfwords) */
#define E_ID(e)             (e)[0]                  /* the portrait (a character's id; 0x1000: FACE_OFFS2's) */
#define E_COND(e)           (e)[1]                  /* the condition: kind << 12 | argument */
#define E_LIST(e)           (e)[2]                  /* the list's label: 0x1000 the character's name, else 0x4E6 + */
#define E_TITLE(e)          (e)[3]                  /* 0x535 + */
#define E_INFO1(e)          (e)[4]                  /* 0x1000 | id: the name (0x425), else 0x5F0 + */
#define E_INFO2(e)          (e)[5]                  /* 0x1000: the character's class, else 0x64E + */
#define E_INFO3(e)          (e)[6]                  /* 0x6AD + */
#define E_TEXT(e)           (e)[7]                  /* 0x42B + : the main text */

#if OPT_BOOKCASE_ORDERED
#include "bookcase_sort.h"   /* the sort, a HELPER in X039 (resident): X025's room can't hold it */
/* Bookcase ordered (options.h): an entry copied keeps its section (SECTION, counted by the copy) in its condition word,
 * which nothing reads after the copy; once all are copied X039's x039_bc_sort sorts them by their list names within each
 * section, their names kept in the 8 KB portrait buffer (cleared by x025_fill_clear at the first page) */
#define BOOKCASE_MARK(dst)  ((dst)[1] = SECTION)
#define BOOKCASE_SORT()     x039_bookcase_sort(ENTRIES, COUNT, (u8 *)FILL_BUF)
#else
#define BOOKCASE_MARK(dst)  ((void)0)
#define BOOKCASE_SORT()     ((void)0)
#endif

/* Bookcase sections (options.h OPT_BOOKCASE_SECTIONS): the 198 rows in the new sections' order over the table (data, no
 * function's text), from bookcase_sections_gen.h (tools/builder/bookcase_sections.py: the player's disc's rows, game data
 * made for each build; no file, the original's table). x025_section_labels draws the labels (from x025_page_draw),
 * x025_bookcase places the wider tab cursor */
#if OPT_BOOKCASE_SECTIONS && defined(__has_include)
#if __has_include("bookcase_sections_gen.h")
DATA_AT(0x06078C24) const u8 x025_sections_rows[198 * 16] = {
#include "bookcase_sections_gen.h"
};
#endif
#endif

/* Bookcase pool fix (options.h OPT_FIX_BOOKCASE_POOL; catalog bookcase-pool-fix; 15 Dec 2026, bc7). X003's 256 elements hold
 * every letter, frame part and icon of every window; the five bookcase windows take 40 for their frames (8 each:
 * x003_window_open attaches them first, types 16-23) and the longest pages need more than the 216 left (the portrait takes
 * one), so x003_elem_alloc found none and x003_char drew nothing: the last letters drawn were lost (a text's last '.', a
 * list's last letters). With the fix, once the windows are open (x039_bcp_lend), the frame parts' records (12 words each)
 * are copied over SRC, which nothing reads once x025_bookcase has copied it (every caller loads X025 again before calling
 * it), and linked into the windows in their elements' place (x003_task draws an element from its record and its window,
 * never from where it lies: the same commands). The 40 elements are left of type 0 on no list: x003_elem_alloc's own way
 * out of an empty free list (the first element of type 0 in the pool freed, then taken) lends them only when the free list
 * is empty, i.e. only where the original lost a letter, and a lent element's 128-byte texture slot (0x25C00000 + slot x 8,
 * slot = its index x 16 + *0x0603C60C) is its own, unused while it was a frame part. Each clear (x039_bcp_clear: X003
 * export 8 as the original's calls) then takes the lent elements it freed off the free list again, so the free list stays
 * the original's and every other letter takes the element (and texture slot) it took before; x025_close first
 * (x039_bcp_restore) unlinks the lent elements from every list (not freed) and copies each record back into its element,
 * linked in the record's place, so the windows close and free their elements in the original's order (the free list
 * after the bookcase the original's). The functions are in X039 (resident wherever X025 runs; X025's room, 260 bytes in
 * the relinked builds, can't hold their 460). RAM: 40 records of 13 words (the element's 12, then its address: 2,080
 * bytes) and a byte a 16 bytes of the pool (768: 1 for a frame part's element), 2,848 bytes from 0x06078C24, in SRC's
 * 3,168. (15 Dec 2026, hqs9) The lending itself (bcp_lend below, 148 bytes as X039's x039_bcp_lend) is X025's own code now,
 * inline in x025_page_draw, its only caller: the all-in-one's relinked X039 was 78 bytes over with Sell from HQ storage
 * (HQ_SELL) as well, and X025 had 252 bytes spare there; the clears and the restore stay in X039 */
#if OPT_FIX_BOOKCASE_POOL
#include "bookcase_sort.h"   /* the clears and the restore, HELPERs in X039 (resident): X025's room can't hold them */
#define BCP_WINS            ((u32 *)0x0607AA74)     /* WIN_MAIN, WIN_FACE, WIN_LIST, WIN_INFO, WIN_TITLE */
#define BCP_AREA            ((u32 *)0x06078C24)     /* over SRC: the frame parts' records, then the map */
#define BCP_N               40                      /* (as decomp/s3/x039.c's: the records, the pool, the map) */
#define BCP_POOL            MEM32(0x0603AF7C)
#define BCP_MAP(area)       ((u8 *)(area) + BCP_N * 52)
/* once the five windows are open (x025_page_draw): each window's first elements of type 16 and more (its frame parts:
 * x003_window_open attaches them first, the clears never take them) copied to the next record, the element's address
 * after it, the record linked in the element's place (the window's last element too, +4), the element marked in the map
 * and left of type 0 (+4) and on no list: X003's x003_elem_alloc takes such an element (the first of type 0 in the pool)
 * only when its free list is empty. (X039's x039_bcp_lend until 15 Dec 2026, hqs9: the same C) */
static inline __attribute__((always_inline)) void bcp_lend(u32 *wins, u32 *area)
{
    u32 *p, *e, *r = area;
    u8 *map = BCP_MAP(area);
    s32 k, i;
    for (k = 0; k < 192; k++)
        ((u32 *)map)[k] = 0;
    for (k = 0; k < 5; k++) {
        if (!(p = (u32 *)wins[k])) continue;
        while ((e = (u32 *)*p) != 0 && MEMS16((u32)e + 4) >= 16 && r != (u32 *)map) {
            for (i = 0; i < 12; i++)
                r[i] = e[i];
            r[12] = (u32)e;
            map[((u32)e - BCP_POOL) >> 4] = 1;
            e[1] = 0;
            if (((u32 *)wins[k])[1] == (u32)e)
                ((u32 *)wins[k])[1] = (u32)r;
            *p = (u32)r;
            p = r;
            r += 13;
        }
    }
}
#define BCP_LEND()          bcp_lend(BCP_WINS, BCP_AREA)
#define BCP_RESTORE()       x039_bcp_restore(BCP_WINS, BCP_AREA)
#define BCP_CLEAR(win)      x039_bcp_clear(win, BCP_WINS, BCP_AREA)
#else
#define BCP_LEND()          ((void)0)
#define BCP_RESTORE()       ((void)0)
#define BCP_CLEAR(win)      x003_export8(win, 0, 0, *(s16 *)((win) + 8) + 64, *(s16 *)((win) + 10))
#endif

ORIG(0x0607800C) s32 x025_section(void);
ORIG(0x060785E0) void x025_page_draw(void);
ORIG(0x060788F4) void x025_close(void);
ORIG(0x0607895C) s32 x025_icon_new(s32 list, u32 *rec, u32 src, s32 unused, s32 z);
ORIG(0x06078A38) s32 x025_fill_clear(void);
ORIG(0x06078A5C) void x025_fill_copy(u32 dst);
ORIG(0x06078A7C) u32 x025_face_file(s32 p);
ORIG(0x06078AA0) s32 x025_portrait(s32 win, u32 *rec, u32 p, s32 x, s32 y, s32 mode);

/* SECTION set to the last section starting at or before TOP + CUR; 4 when it changed, else 0 */
ORIG(0x0607800C) s32 x025_section(void)
{
    s32 old = SECTION, idx = TOP + CUR, k;
    s32 *p = SECTIONS;

    for (k = 0; k <= 15; k++, p++) {
        if (*p == -1) break;
        if (idx >= *p) SECTION = k;
    }
    return old == SECTION ? 0 : 4;
}

/* export 0: the bookcase. The entries whose conditions hold copied from SRC (under story flag 0x170 all of them; an
 * entry repeating the last copied one's portrait left out; by E_COND's kind: 1 the character joined, 2 a story flag
 * set, 3 one clear, 5 joined and promoted twice, others always), the sections noted; then the page (x025_page_draw),
 * the list's 4 rows and the section cursor redrawn as needed: up and down move the cursor (the list scrolls), right
 * and R the next section with entries, left and L the previous one (from the first, the top); cancel (0x700) closes
 * (x025_close) */
ORIG(0x06078058) NO_TABLES void x025_bookcase(void)
{
    s16 *src = SRC, *dst = ENTRIES, *e, last = -1;
    s32 k, c, id, redraw, s, found, start, y;
    u16 pad;

    TOP = 0;
    CUR = 0;
    SECTION = 0;
    ARROW_UP = 0;
    ARROW_DN = 0;
    for (k = 0; k <= 0xC5; k++) ENTRIES[8 * k] = -1;
    for (k = 0; k <= 15; k++) SECTIONS[k] = -1;
    COUNT = 0;
    for (k = 0; k <= 0xC5; k++, src += 8) {
#if OPT_FIX_S2_BOOKCASE
        if (E_ID(src) == -1) break;         /* (S2's bank) the table's end: Scenario 2's 137 rows, then -1 rows (S3's has none) */
#endif
        if (E_ID(src) == 0x7FFF) {
            SECTIONS[SECTION++] = COUNT;
            continue;
        }
        if (!x002_flag(0x170)) {
            if (E_ID(src) == last) continue;
            id = E_ID(src) & 0xFFF;
            c = (s16)(E_COND(src) / 4096);
            if (c == 1) {
                if (!(x002_nibble(id * 4) & 7)) continue;
            } else if (c == 2) {
                if (!x002_flag(E_COND(src) & 0xFFF)) continue;
            } else if (c == 3) {
                if (x002_flag(E_COND(src) & 0xFFF)) continue;
            } else if (c == 5) {
                if (!(x002_nibble(id * 4) & 7)) continue;
                if (x002_class_tier(id) <= 1) continue;
            }
        }
        for (c = 0; c <= 3; c++) ((u32 *)dst)[c] = ((u32 *)src)[c];
        BOOKCASE_MARK(dst);
        dst += 8;
        last = E_ID(src);
        COUNT++;
    }
    BOOKCASE_SORT();
    WIN_MAIN = 0;
    PORTRAIT[1] = -1;
    x025_section();
    redraw = 7;
    for (;;) {
        if (redraw & 1) {
            x025_page_draw();
            if (TOP + 4 < COUNT) {
                if (!ARROW_DN) {
                    ARROW_DN = x003_export32(WIN_LIST, 1, 0x4000, 0, 0);
                    x003_export33(ARROW_DN, 0, 34, 6);
                }
            } else if (ARROW_DN) {
                x003_export34(ARROW_DN);
                ARROW_DN = 0;
            }
            if (TOP) {
                if (!ARROW_UP) {
                    ARROW_UP = x003_export32(WIN_LIST, 1, 0xC000, 0, 0);
                    x003_export33(ARROW_UP, 0, -34, 6);
                }
            } else if (ARROW_UP) {
                x003_export34(ARROW_UP);
                ARROW_UP = 0;
            }
            x003_export33(LIST_CURSOR, 0, CUR * 16, 6);
        }
        if (redraw & 2) {
            BCP_CLEAR(WIN_LIST);
            x003_style_reset();
            e = ENTRIES + 8 * TOP;
            for (k = 0, y = 0; k <= 3; k++, y += 16, e += 8) {
                if (TOP + k >= COUNT) break;
                if (E_LIST(e) == -1) continue;
                if (E_LIST(e) == 0x1000) {
                    x003_msg_arg_set(E_ID(e) & 0xFFF, 1);
                    x003_text_at(0x137, WIN_LIST, 0, y);
                } else
                    x003_text_at((E_LIST(e) + 0x4E6) & 0xFFF, WIN_LIST, 0, y);
            }
            x003_style_reset();
        }
#if OPT_BOOKCASE_SECTIONS
        if (redraw & 4) x003_export33(TITLE_CURSOR, SECTION * 28 - 1, 0, 6);    /* (sections) 22 wide, on the label's centre */
#else
        if (redraw & 4) x003_export33(TITLE_CURSOR, SECTION * 28, 0, 6);
#endif
        s1st_frame_wait(1);
        s1st_11560();
        redraw = 0;
        pad = PAD_PRESS;
        if (pad & 0x0700) {
            s1st_sound(0x201);
            break;
        }
        if (pad & 0x1000) {
            s1st_sound(0x200);
            if (CUR > 0) {
                CUR--;
                redraw = 1;
            } else if (TOP > 0) {
                TOP--;
                redraw = 3;
            }
            redraw |= x025_section();
        }
        if (PAD_PRESS & 0x2000) {
            s1st_sound(0x200);
            c = CUR;
            if (c > 2) {
                if (TOP + c < COUNT - 1) {
                    TOP++;
                    redraw = 3;
                }
            } else if (TOP + c < COUNT - 1) {
                CUR = c + 1;
                redraw = 1;
            }
            redraw |= x025_section();
        }
        if (PAD_PRESS & 0x8080) {
            s1st_sound(0x200);
            found = 0;
            for (s = SECTION + 1; s <= 15; s++) {
                start = SECTIONS[s];
                if (start == -1 || start >= COUNT) break;
                if (start == SECTIONS[s + 1]) continue;
                SECTION = s;
                TOP = start;
                CUR = 0;
                found = 1;
                break;
            }
            if (found) redraw = 7;
        }
        if (PAD_PRESS & 0x4008) {
            s1st_sound(0x200);
            s = SECTION;
            if (!s && !TOP) continue;
            start = SECTIONS[s];
            for (s--; s > -1; s--)
                if (SECTIONS[s] != start) break;
            if (s > -1) {
                SECTION = s;
                TOP = SECTIONS[s];
            } else {
                SECTION = 0;
                TOP = 0;
            }
            CUR = 0;
            redraw = 7;
        }
    }
    x025_close();
}

#if OPT_BOOKCASE_SECTIONS
/* (sections) the tabs' labels: message 0x426 one line a section (shared_lines.csv bc_sections), each centred on its tab's
 * 28 pixels (x 28 k + 10, the cursor's 22 around it) in the font's own widths (as x003_char advances). Export 29
 * expands the message into the code buffer (0-ended); each line's new-line code (3) is made its end, and export 15
 * prints it. A HELPER in the dead tail of x025_bookcase's slot (0x06078058, 1,416 bytes; its C 1,280 with
 * BOOKCASE_ORDERED, 1,288 with FIX_S2_BOOKCASE too: the helper's 128 bytes from 0x06078560 end at the slot's end, so
 * the two fill it exactly): x025_page_draw's slot (788 bytes, its C 700) can't hold the loop as well */
HELPER(0x06078560)
__attribute__((noinline, noclone))
ORIG(0x06078560) void x025_section_labels(u32 win)
{
    s16 *bt = TEXT_CODES, *bs;
    s32 x = 10, w, c;
    x003_msg_width(0x426);
    do {
        for (bs = bt, w = 0; (c = *bt++) > 3; )
            w += FONT_WIDTH(c);
        bt[-1] = 0;
        x003_print_codes(bs, win, x - (w >> 1), 0);
        x += 28;
    } while (c == 3);
}
#endif


/* the entry at TOP + CUR: the windows made the first time (the sections, the portrait, the list, the details, the
 * text; X003 export 2), else the text's and the details' cleared; the details' labels 0x427-0x42A and values (E_TITLE,
 * E_INFO1-3), the text (E_TEXT) with its window's height and place fitted to it, the portrait (x025_portrait, made the
 * first time, else reloaded) */
ORIG(0x060785E0) void x025_page_draw(void)
{
    s32 idx = TOP + CUR, mode, sz[2], v;
    s16 *e = ENTRIES + 8 * idx;

    if (idx >= COUNT) return;
    if (!WIN_MAIN) {
        mode = 0;
        WIN_TITLE = x003_export2(0xA0, 30, 0x12C, 16, 0);
        WIN_FACE = x003_export2(42, 83, 64, 64, 2);
        WIN_LIST = x003_export2(125, 83, 76, 64, 0);
        WIN_INFO = x003_export2(0xF3, 83, 0x86, 64, 0);
        WIN_MAIN = x003_export2(0xA0, 0xB0, 0x12C, 96, 0);
        if (!WIN_MAIN) return;
        BCP_LEND();                                     /* (pool fix) the frames' elements lent out */
        x025_fill_clear();
#if OPT_BOOKCASE_SECTIONS
        TITLE_CURSOR = x003_export32(WIN_TITLE, 0, 22, 16, 0);
#else
        TITLE_CURSOR = x003_export32(WIN_TITLE, 0, 16, 16, 0);
#endif
        LIST_CURSOR = x003_export32(WIN_LIST, 0, 72, 16, 0);
        x003_style_reset();
#if OPT_BOOKCASE_SECTIONS
        x025_section_labels(WIN_TITLE);                /* (sections) the labels, one a tab */
#else
        x003_number_style(28);
        x003_text_at(0x426, WIN_TITLE, 0, 0);
#endif
    } else {
        mode = 1;
        BCP_CLEAR(WIN_MAIN);
        BCP_CLEAR(WIN_INFO);
    }
    x003_style_reset();
    x003_text_at(0x427, WIN_INFO, 0, 0);
    x003_text_at(0x428, WIN_INFO, 0, 16);
    x003_text_at(0x429, WIN_INFO, 0, 32);
    x003_text_at(0x42A, WIN_INFO, 0, 48);
    x003_text_at(E_TITLE(e) + 0x535, WIN_INFO, 32, 0);
    v = E_INFO1(e);
    if (v != -1) {
        if (v & 0x1000) {
            x003_msg_arg_set(v & 0xFFF, 1);
            x003_text_at(0x425, WIN_INFO, 32, 16);
        } else
            x003_text_at((v & 0xFFF) + 0x5F0, WIN_INFO, 32, 16);
    }
    v = E_INFO2(e);
    if (v != -1) {
        if (v == 0x1000)
            x003_text_at(CLS_REC(x002_record(E_ID(e) & 63)) + 0x19F, WIN_INFO, 32, 32);
        else
            x003_text_at(v + 0x64E, WIN_INFO, 32, 32);
    }
    v = E_INFO3(e);
    if (v != -1) x003_text_at(v + 0x6AD, WIN_INFO, 32, 48);
    x003_msg_size(E_TEXT(e) + 0x42B, &sz[0], &sz[1]);
    x003_text_at(E_TEXT(e) + 0x42B, WIN_MAIN, 0, 0);
    sz[1] -= 16;
    *(s16 *)(WIN_MAIN + 10) = sz[1];
    *(s16 *)(WIN_MAIN + 14) = 0xB0 - (96 - sz[1]) / 2;
    x025_portrait(WIN_FACE, PORTRAIT, E_ID(e), 32, 32, mode);
}

/* the windows closed (once made) and the portrait's handle freed */
ORIG(0x060788F4) void x025_close(void)
{
    u32 *w __attribute__((unused)) = (u32 *)0x0607AA74;    /* (sections; declared outside the #if) */
#if OPT_BOOKCASE_SECTIONS
    /* (sections) the same closes in the same order through one base in a register (WIN_MAIN's word; indexed loads, as
     * the original): the C fits its own slot (104 bytes), as the packed layout needs, the room it moved the longer C
     * into (x025_bookcase's tail) holding x025_section_labels */
    __asm__("" : "+r"(w));
    if (w[0]) {
        BCP_RESTORE();                      /* (pool fix) the frames back in their own elements */
        x003_window_close_se(w[0]);         /* WIN_MAIN */
        x003_window_close_se(w[1]);         /* WIN_FACE */
        x003_window_close_se(w[3]);         /* WIN_INFO */
        x003_window_close_se(w[2]);         /* WIN_LIST */
        x003_window_close_se(w[4]);         /* WIN_TITLE */
        w[0] = 0;
    }
#else
    if (WIN_MAIN) {
        BCP_RESTORE();                      /* (pool fix) the frames back in their own elements */
        x003_window_close_se(WIN_MAIN);
        x003_window_close_se(WIN_FACE);
        x003_window_close_se(WIN_INFO);
        x003_window_close_se(WIN_LIST);
        x003_window_close_se(WIN_TITLE);
        WIN_MAIN = 0;
    }
#endif
    if (PORTRAIT[1] != (u32)-1) s1st_text_free(PORTRAIT[1]);
}

/* an icon record made (as X008 0x0605ADA4): a text handle for the image at src (1, 64 bytes a row), a sprite command
 * from X003 (none: -1) at (x, y), z (0: 0x10000), mode 2, colour 0xA8, its size and address, linked into the window's
 * list at priority 2; 0 */
ORIG(0x0607895C) s32 x025_icon_new(s32 list, u32 *rec, u32 src, s32 unused, s32 z)
{
    u8 *c;
    rec[1] = s1st_handle_alloc();
    rec[2] = s1st_handle_layout(rec[1], rec[5], rec[6], 1, src, 64);
    c = x003_cmd_new();
    rec[0] = (u32)c;
    if (!c)
        return -1;
    MEM16(c + 8) = rec[3];
    MEM16(rec[0] + 10) = rec[4];
    MEM32(rec[0] + 12) = z ? z : 0x10000;
    c = (u8 *)rec[0];
    MEM16(c + 16) = 2;
    MEM16(c + 20) = 0xA8;
    MEM16(c + 22) = 0;
    MEM16(c + 26) = ((s32)rec[5] / 8) << 8 | rec[6];
    MEM16(c + 24) = (s32)rec[2] >> 3;
    MEM16(c + 44) = 0;
    MEM16(c + 46) = 0;
    x003_cmd_link(list, (u8 *)rec[0], 2);
    return 0;
}

/* the 8 KB buffer filled with 0x90009000 (as X008 0x0605AE80); 0 */
ORIG(0x06078A38) s32 x025_fill_clear(void)
{
    u32 *p = (u32 *)FILL_BUF;
    s32 i;
    for (i = 0; i <= 0x7FF; i++)
        *p++ = 0x90009000;
    return 0;
}

/* the 8 KB buffer copied to dst (1ST's DMA copy; as X008 0x0605AEA4) */
ORIG(0x06078A5C) void x025_fill_copy(u32 dst)
{
    s1st_dma_copy(dst, FILL_BUF, 0x2000);
}

/* a portrait's file: id / 20 (FACE64A-D), above 3 the fifth (0xD1) */
ORIG(0x06078A7C) u32 x025_face_file(s32 p)
{
    u32 t = p / 20;

    return t > 3 ? 4 : t;
}

/* portrait p into a window as a 64 x 64 icon at (x, y) (X008 0x0605AF48 with other files): a character's from FACE64A-D
 * (0xCD-0xD0) at FACE_ADDR's offset for (file, id, class tier), p | 0x1000 from file 0xD1 at FACE_OFFS2[p & 0xFFF]
 * (its number, number - 120 and offset printed in debug mode); mode 0 makes the icon (x025_icon_new, from the cleared
 * buffer) and queues the load, mode 1 flushes the queue and waits a frame first; 8 KB read into the buffer, copied to
 * the icon by x025_fill_copy. Another mode: -1 */
ORIG(0x06078AA0) s32 x025_portrait(s32 win, u32 *rec, u32 p, s32 x, s32 y, s32 mode)
{
    s32 files[5], off, k;

    files[0] = 0xCD;
    files[1] = 0xCE;
    files[2] = 0xCF;
    files[3] = 0xD0;
    files[4] = 0xD1;
    if (mode < 0 || mode > 1)
        return -1;
    rec[3] = x;
    rec[4] = y;
    rec[5] = 64;
    rec[6] = 64;
    if (p & 0x1000) {
        k = p & 0xFFF;
        off = FACE_OFFS2[k];
        s1st_debug_number(k, 31, 25);
        s1st_debug_number(k - 120, 31, 26);
        s1st_debug_value(off, 31, 27);
    } else {
        s32 t = x025_face_file(p);
        off = FACE_ADDR[p * 4 + (t << 8) + x002_class_tier(p)];
    }
    if (!mode) {
        x025_icon_new(win, rec, FILL_BUF, 0x300, 0x10000);
        s1st_dma_copy(rec[2], FILL_BUF, 0x1000);
        s1st_load_cb(files[x025_face_file(p)], FILL_BUF, off, 0x2000, 0x06078A5C, rec[2]);
    } else {
        s1st_load_flush();
        s1st_frame_wait(1);
        s1st_load_cb(files[x025_face_file(p)], FILL_BUF, off, 0x2000, 0x06078A5C, rec[2]);
    }
    return 0;
}

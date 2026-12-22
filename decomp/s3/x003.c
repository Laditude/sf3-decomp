/* X003 (S3 V1.001, base 0x06036800, file 0x1C6, 20,012 bytes): the text and window system, resident in the field and
 * in battle. Slots 0-42 are exports (0x06036800 + 12 k); the code is 0x06036A04-0x0603ACC8, data after it, variables
 * past the file's end from 0x0603B62C. Windows: 12 x 56 bytes at 0x0603BEC0; their parts and text are elements of
 * 48 bytes from a pool (*0x0603AF7C), linked from the window (+0 the first, +4 the last one's link), each with its own
 * VDP1 texture slot. Messages: Huffman-coded by the character before, expanded into a buffer of 16-bit codes
 * (TEXT_BUF) and typed by a task into text streams. All 83 functions are here (the 67 the disassembler finds and 16
 * it doesn't); 14 don't fit their slots and are linked in the overflow area (0x02706800), a jump left in the slot. */
#include "sf3.h"
#include "transl_values.h"  /* TRV(): the translation's engine values (docs/TRANSLATION_CHANGES.md) */
#include "banks.h"         /* OPT_SCENARIO_BANKS: the scenarios' own items' text (BANK_ITEM_NAME_MSG) */
#include "wide_spells.h"   /* OPT_WIDE_SPELLS: text code 21 takes the whole id */
#include "text_icons.h"    /* TI_COLOURS (colours 17, 18), TI_ICONS (the icon codes) */
#include "widescreen.h"    /* OPT_WIDESCREEN_2D: the windows drawn 3/4 as wide about the centre (x003_task, x003_task2) */
#include "config_page.h"   /* (options2a) Text Pause (x003_expand) and Instant, Message Speed 4 (x003_task) */
#include "first_person_view.h"  /* OPT_FIRST_PERSON_VIEW: the sky outdoors in the field's first person (FPV_ACTIVE, FP2) */
#include "cart_map.h"          /* CART_CALL: the cartridge code block (the spell and debug hooks, x03r) */
#if OPT_DEBUG_ROOM && !OPT_STRIP_DEBUG && (defined(PLATFORM_PC) || !OPT_CART_CODE)
#include "debug_room.h"    /* the debug menu's body (the PC); DBG_AT_MENU, 1ST's copy of its resident part (dbg8) */
#endif
#include "registry_spells.h"    /* OPT_EXTENDED_SPELLS: x003_spell_x, the extra row's reader for X013, X012 and X008 (phase 4) */
#include "intro_once.h"    /* OPT_INTRO_ONCE: a name heading shown the first time only (x003_expand, x003_msg_window) */
#if OPT_FIRST_PERSON
#include "first_person.h"  /* the indoor and night battles (x003_fp_kind) */
#define x006_fp_ceiling CALLF(0x06047330, s32, (u8 *))   /* X006 HELPER: the kind, an indoor ceiling */
#endif

/* (xsfit3, 18 Dec 2026) X003's room in the Definitive builds (SCENARIO_BANKS: the relink links every function's C, and the
 * items' text is a hole in the module's region): the file is compiled without jump tables (x003_expand, 0x060379D8,
 * 0x06039608, 0x06038F88 and 0x06037700 lose theirs; a function without a braf also has its calls relaxed,
 * tools/decomp/sh_noalign.py) and without loop-invariant motion. PC Native's choice (the owner's plan, Changing Weather):
 * 22 functions 308 bytes smaller, 3 functions 16 bytes larger, 292 bytes fewer in all (16,284 -> 15,992). That choice
 * with the original US Scenario 1, whose items' text is 1,600 bytes (the translation's 1,544), left X003 12 bytes in pieces
 * too small for its 500-byte function 0x06036B40 (PC Native's Saturn build, 18 Dec). The same C, compiled otherwise: what the
 * game does is unchanged. Without SCENARIO_BANKS (the Base build, the packed builds) the objects are as before */
#if OPT_SCENARIO_BANKS && !defined(PLATFORM_PC)
#pragma GCC optimize("no-jump-tables", "no-move-loop-invariants")
#endif

#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state */
#define NO_BIT_TESTS        __attribute__((optimize("no-bit-tests")))   /* a chain of == lowered to a bit mask
                                                                      needs libgcc's variable shift */
#define WINDOWS             0x0603BEC0                             /* 12 windows x 56 bytes */
#define POOL                MEM32(0x0603AF7C)                      /* the element pool (48 bytes each) */
#define POOL_END            MEM32(0x0603C2F8)                      /* past its last element */
#define FREE_HEAD           MEM32(0x0603C1C0)                      /* the free list */
#define TEXT_BUF            0x0603C660                             /* the message's codes (u16) */
#define MOUTH               MEM32(0x06023ADC)                      /* the speaker's mouth (lip flap) */
#define FREE_TAIL           MEM32(0x0603C1C4)                      /* its last element's link (the head's address
                                                                      when empty) */

/* 1ST */
#define s1st_E59C           CALLF(FN1ST(0x0600E59C), void, (s32, s32))
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_memcpy         CALLF(0x06020F08, void, (void *, const void *, u32))
#define s1st_vdp_queue      CALLF(FN1ST(0x0601700C), s32, (u32, u32, s32))    /* a copy to VDP memory queued (source,
                                                                      destination, bytes) */
#define s1st_clear_words    CALLF(FN1ST(0x0601706C), void, (u32, s32))    /* n words cleared */
#define s1st_dma_copy       CALLF(FN1ST(0x06016E04), s32, (u32, u32, s32))    /* (destination, source, bytes) */
#define s1st_16ED4          CALLF(FN1ST(0x06016ED4), void, (u32, u32, s32))
#define s1st_13814          CALLF(FN1ST(0x06013814), s32, (s32))
#define s1st_task_add       CALLF(FN1ST(0x06010C64), s32, (u32, s32))     /* a task (function, priority) */
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* a VDP1 texture slot laid out
                                                                      (handle, w, h, depth, source, 64) */
#define s1st_print_str      CALLF(FN1ST(0x0600D298), void, (u32, u32))    /* an ASCII string into text cells */
#define s1st_055BC          CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))   /* the matrix translated */
#define s1st_156F0          CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))   /* the matrix scaled */
#define s1st_09B54          CALLF(FN1ST(0x06009B54), void, (s32))         /* the matrix turned about z */
#define s1st_09BCC          CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))   /* a point (x, y, z) to the screen */
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_15620          CALLF(0x06015620, void, (void))        /* the matrix pushed */
#define s1st_15650          CALLF(0x06015650, void, (void))        /* the matrix popped */
#define s1st_15676          CALLF(0x06015676, void, (void))
#define s1st_9D0C           CALLF(FN1ST(0x06009D0C), void, (s32, s32))
#define s1st_14720          CALLF(FN1ST(0x06014720), void, (void))
#define s1st_171C4          CALLF(0x060171C4, void, (u8 *, s32))   /* a sprite command queued (command, depth) */
#define s1st_shr            CALLF(0x06020D3C, u32, (u32, s32))     /* r4 >> r5, unsigned */
#define s1st_divfx          CALLF(FN1ST(0x06005530), s32, (s32, s32))     /* SGL's slDivFX: (b << 16) / a, the divider */
#define s1st_random         CALLF(FN1ST(0x060137BC), s32, (s32))          /* 0 .. n-1 */
#define s1st_rand16         CALLF(FN1ST(0x0600E820), s32, (void))         /* a random 16-bit value */
#define s1st_E884           CALLF(FN1ST(0x0600E884), void, (s32, u32))    /* a number as eight full-width digit codes */
#define s1st_CB1C           CALLF(FN1ST(0x0600CB1C), void, (u32))
#define s1st_CB28           CALLF(FN1ST(0x0600CB28), void, (s32, s32))
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* signed a / b (0 for b = 0) */
#define s1st_09A64          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_15740          CALLF(FN1ST(0x06015740), s32, (u32))          /* a polygon list drawn */
#define s1st_05544          CALLF(FN1ST(0x06005544), void, (u16 *, s32))  /* a sprite command drawn at a depth */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_load_file      CALLF(FN1ST(0x060124F4), s32, (s32, u32))     /* a file loaded (id, address) */
#define s1st_queue_load     CALLF(FN1ST(0x060124BC), void, (s32, u32))    /* a file queued (id, address) */

/* X002 */
#define x002_flag           CALLF(0x0602A090, s32, (u32))          /* export 12: a story flag */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */
#define x002_flag_set       CALLF(0x0602A09C, s32, (u32))          /* export 13 */
#define x002_flag_clear     CALLF(0x0602A0A8, s32, (u32))          /* export 14 */
#define x002_party_resize   CALLF(0x0602A138, void, (s32))         /* export 26: the party trimmed to n */

/* X003's own export slots (the debug menu calls through them) */
#define X003(k)             (0x06036800 + 12 * (k))

ORIG(0x06036EF0) void x003_cells_init(s32 small);
ORIG(0x06036FA8) void x003_copy8(u32 *src, u32 *dst);
ORIG(0x060388C4) void x003_text_reset(void);
ORIG(0x06037000) u8 *x003_window_open(s32 x, s32 y, s32 w, s32 h, s32 kind);
ORIG(0x06037348) void x003_window_close(u8 *win);
ORIG(0x0603752C) void x003_elem_attach(u8 *win, u8 *e, s32 type);
ORIG(0x06037550) void x003_elem_free(u8 *e);
ORIG(0x0603757C) u8 *x003_elem_alloc(void);
ORIG(0x06037608) void x003_elem_remove(u8 *link, u8 *e);
ORIG(0x060388FC) void x003_style_reset(void);
ORIG(0x06038970) s32 x003_char(u8 *win, s32 code, s32 x, s32 y);
ORIG(0x06038B60) s32 x003_digit(u8 *win, s32 ch, s32 x, s32 y);
ORIG(0x06038CA8) u16 *x003_glyph(u16 *g, s32 st);
ORIG(0x06038E60) void x003_shade(s8 *p, s32 d);
ORIG(0x06038E80) void x003_outline(s8 *p);
ORIG(0x06038F34) void x003_colours(s32 c);
ORIG(0x06038F48) void x003_digits(u8 *s, u8 *win, s32 x, s32 y);
ORIG(0x06038F88) void x003_print_codes(s16 *codes, u8 *win, s32 x, s32 y);
ORIG(0x06039078) void x003_print_str(u8 *s, u8 *win, s32 x, s32 y);
ORIG(0x0603910C) u8 *x003_number_str(s32 v, s32 digits);
ORIG(0x060392F0) void x003_open(s32 msg);
ORIG(0x0603935C) s32 x003_huff(void);
ORIG(0x060394F4) s32 x003_huff2(void);
ORIG(0x060397D4) void x003_args_clear(void);
ORIG(0x06039824) u32 x003_arg_take(s32 type);
ORIG(0x06039854) void x003_name_cat(u8 *dst, s32 unit, s32 max);
ORIG(0x060398B4) s32 x003_expand(void);
ORIG(0x06039C60) void x003_put_codes(s16 *p);
ORIG(0x06039C94) void x003_msg_to(s32 msg, u16 *buf);
ORIG(0x06039470) s32 x003_code2(void);
ORIG(0x06039494) void x003_open2(s32 msg);
ORIG(0x06039608) void x003_measure(s32 idx, s32 *w, s32 *h);
ORIG(0x06037650) u32 *x003_style_new(u32 a, u32 b, u32 c, u32 d);
ORIG(0x0603A4B4) void x003_hand(s32 x, s32 y, s32 a, s32 z, s32 s);
ORIG(0x0603A5AC) void x003_box(s32 x0, s32 y0, s32 x1, s32 y1, s32 colour);
ORIG(0x0603A854) u8 *x003_cursor_new(u32 win, s32 kind, s32 a, s32 b);
ORIG(0x0603A8EC) void x003_cursor_move(u8 *r, s32 x, s32 y, s32 z);
ORIG(0x0603A958) void x003_cursor_free(u8 *r);
ORIG(0x0603A970) void x003_cursors_free(u8 *win);
ORIG(0x0603A9B0) void x003_cursors(void);
ORIG(0x0603ABC4) void x003_expand1(u8 *buf, u16 *g);

/* the element pool: 127 elements (small) or 255, each linked to the next; the rest of the area from POOL_END on */
ORIG(0x06036A04) void x003_elems_init(s32 small)
{
    s32 n = small ? 127 : 255, i;
    u32 last;
    POOL_END = POOL + (small ? 0x1800 : 0x3000);
    for (i = 0; i < n; i++)
        MEM32(POOL + i * 48) = POOL + (i + 1) * 48;
    last = POOL + n * 48;
    MEM32(last) = 0;
    FREE_TAIL = last;
    FREE_HEAD = POOL;
}

/* export 0: the text system reset (windows, the pool, the styles, the cells; small: half the pool and cell area),
 * then its two tasks: the windows' drawing (0x060379D8) and the text's (0x06039F7C) */
ORIG(0x06036A70) void x003_init(s32 small)
{
    s32 i;
    s1st_clear_words(WINDOWS, 0xA8);
    s1st_clear_words(POOL, 0xC00);
    s1st_clear_words(0x0603C160, 24);
    for (i = 0; i <= 31; i++)
        MEM32(0x0603C870 + i * 4) = 0;
    for (i = 0; i <= 3; i++)
        MEM16(0x0603C870 + 20 + i * 32) = -1;
    x003_text_reset();
    x003_elems_init(small);
    s1st_13814(64);
    x003_cells_init(small);
    MEM32(0x0603C860) = 1;
    MEM32(0x0603C618) = 0x10000;
    MEM32(0x0603C600) = 0;
    s1st_task_add(0x060379D8, 0x100);
    s1st_task_add(0x06039F7C, 0);
}

/* export 41: the windows' palette from a file loaded at 0x002E0000 (word 0 the packed colours, word 3's table +0x124
 * 32 more), turned by the hue *GS+0xF5 (24 steps, the table 0x0603B30C of 96) and lightened by *GS+0xF6 - 8, to
 * colour RAM 0x25F00E00 (256) and 0x25F001C0 (32) */
ORIG(0x06036B40) void x003_window_colours(u8 *file)
{
    u16 *c = (u16 *)0x060BC000;
    u8 *t = (u8 *)0x0603B30C;
    s32 k, add, i, r, g, b, x, y, z, t0, t1, t2;
    s1st_E59C(0, GS[0xF9]);
    s1st_decompress((u32)file + MEM32(file) - 0x2E0000, 0x060BC000);
    s1st_memcpy((void *)0x060BC200,
                (void *)((u32)file + MEM32((u32)file + MEM32(file + 12) - 0x2E0000 + 0x124) - 0x2E0000), 64);
    k = (GS[0xF5] + 12) % 24 * 4;
    add = GS[0xF6] - 8;
    for (i = 0; i <= 0x11F; i++, c++) {
        r = *c & 31;
        g = *c >> 5 & 31;
        b = *c >> 10 & 31;
        t0 = t[k % 96];
        t1 = t[(k + 32) % 96];
        t2 = t[(k + 64) % 96];
        x = (t0 * r + t2 * g + t1 * b) / 31 + add;
        y = (t1 * r + t0 * g + t2 * b) / 31 + add;
        z = (t2 * r + t1 * g + t0 * b) / 31 + add;
        if (x > 31)
            x = 31;
        if (x < 0)
            x = 0;
        if (y > 31)
            y = 31;
        if (y < 0)
            y = 0;
        if (z > 31)
            z = 31;
        if (z < 0)
            z = 0;
        *c = z << 10 | y << 5 | x;
    }
    s1st_vdp_queue(0x060BC000, 0x25F00E00, 0x200);
    s1st_vdp_queue(0x060BC200, 0x25F001C0, 64);
}

/* export 1: the text graphics from the file at 0x002E0000: the palette (export 41), the font to VDP2 0x25E42000, the
 * frame cells (+0x71007100 each) to 0x25E5A000, the window part tables to 0x0603C1D0, 0x600 bytes to VDP1 0x25C0BD00 */
ORIG(0x06036DB0) void x003_graphics_load(void)
{
    s32 i;
    x003_window_colours((u8 *)0x002E0000);
    s1st_decompress(MEM32(0x002E0004), 0x06090200);
    s1st_dma_copy(0x25E42000, 0x06090200, 0x14A00);
    s1st_decompress(MEM32(0x002E0008), 0x06090200);
    for (i = 0; i <= 0x7FF; i++)
        MEM32(0x06090200 + i * 4) = MEM32(0x06090200 + i * 4) + 0x71007100;
    s1st_dma_copy(0x25E5A000, 0x06090200, 0x2000);
    s1st_memcpy((void *)0x0603C1D0, (void *)MEM32(0x002E000C), 0x128);
    s1st_memcpy((void *)0x25C0BD00, (void *)MEM32(0x0603C2F4), 0x600);
    s1st_16ED4(0x0603AF80, 0x25F00000, 0x1C0);
    s1st_decompress(0x0603B140, 0x0600D7A8);
}

/* five cell words: 0, 0x2000 | v, 0x2400 | v, 0x2008, 0x2408 */
ORIG(0x06036E84) void x003_cell5(u16 *p, u32 v)
{
    p[0] = 0;
    p[1] = 0x2000 | v;
    p[2] = 0x2400 | v;
    p[3] = 0x2008;
    p[4] = 0x2408;
}

/* export 42: the cursor's colour word (0x240F, or 0x2407 for 0) and its texture slot 0x274 laid out again */
ORIG(0x06036EB0) void x003_cursor_colour(s32 k)
{
    MEM16(0x0603C3E4) = k ? 0x240F : 0x2407;
    s1st_handle_layout(0x274, 16, 24, 1, 0x0603C300, 64);
}

/* the cell table 0x0603C300 (17 x 32 bytes) and its 24th row, texture slots 0x275 (the text area: 0x800 or 0x1000
 * rows) and 0x274 (the cells), their VDP1 addresses / 8 kept */
ORIG(0x06036EF0) void x003_cells_init(s32 small)
{
    s32 i;
    for (i = 0; i <= 16; i++)
        x003_cell5((u16 *)(0x0603C300 + i * 32), i);
    x003_cell5((u16 *)0x0603C5E0, 23);
    MEM16(0x0603C60C) = s1st_handle_layout(0x275, 16, small ? 0x800 : 0x1000, 3, 0, 64) / 8;
    MEM16(0x0603C640) = s1st_handle_layout(0x274, 16, 24, 1, 0x0603C300, 64) / 8;
}

ORIG(0x06036FA8) void x003_copy8(u32 *src, u32 *dst)
{
    s32 i;
    for (i = 0; i <= 7; i++)
        *dst++ = *src++;
}

/* export 2: export 3 with the window sound 0x203 */
ORIG(0x06036FBC) u8 *x003_window_open_se(s32 x, s32 y, s32 w, s32 h, s32 kind)
{
    s1st_sound(0x203);
    return x003_window_open(x, y, w, h, kind);
}

/* export 3: a free window at the centre (x, y), w x h: its position at +12 (and the two earlier frames' +24, +36),
 * size +8, scale +16 and turn +20 from 0x0603C618 / 0x0603C600, the opening animation (+48..+52), kind +54 (bit 0: no
 * frame); its frame parts from the tables at 0x0603C1D0 (types 16-19: 4 x 32 bytes, corners) and 0x0603C250
 * (20-23: 4 x 40 bytes with an offset and scale, the edges). 0: none free */
ORIG(0x06037000) u8 *x003_window_open(s32 x, s32 y, s32 w, s32 h, s32 kind)
{
    u8 *win = 0, *p = (u8 *)WINDOWS, *e, *t;
    s32 i;
    for (i = 0; i <= 11; i++, p += 56)
        if (!MEM32(p + 4)) {
            win = p;
            break;
        }
    if (!win)
        return 0;
    MEM16(win + 36) = x;
    MEM16(win + 38) = y;
    MEM16(win + 24) = x;
    MEM16(win + 26) = y;
    MEM16(win + 12) = x;
    MEM16(win + 14) = y;
    MEM16(win + 8) = w;
    MEM16(win + 10) = h;
    MEM32(win) = 0;
    MEM32(win + 4) = (u32)win;
    MEM16(win + 52) = 4;
    MEM16(win + 48) = 0;
    MEM16(win + 50) = 4;
    MEM16(win + 20) = MEM32(0x0603C600);
    MEM32(win + 16) = MEM32(0x0603C618);
    MEM16(win + 44) = MEM16(win + 20);
    MEM32(win + 40) = MEM32(win + 16);
    MEM16(win + 32) = MEM16(win + 20);
    MEM32(win + 28) = MEM32(win + 16);
    MEM16(win + 34) = 0;
    win[54] = kind;
    MEM16(win + 22) = 1;
    if (kind & 1)
        return win;
    for (i = 0; i <= 3; i++) {
        t = (u8 *)0x0603C1D0 + i * 32;
        if (MEM16(t) && (e = x003_elem_alloc()) != 0) {
            MEM16(e + 8) = 0;
            MEM16(e + 10) = 0;
            MEM32(e + 12) = 0x10000;
            x003_copy8((u32 *)t, (u32 *)(e + 16));
            x003_elem_attach(win, e, 16 + i);
        }
    }
    for (i = 0; i <= 3; i++) {
        t = (u8 *)0x0603C250 + i * 40;
        if (MEM16(t) && (e = x003_elem_alloc()) != 0) {
            MEM16(e + 8) = MEM16(t + 32);
            MEM16(e + 10) = MEM16(t + 34);
            MEM32(e + 12) = MEM32(t + 36);
            x003_copy8((u32 *)t, (u32 *)(e + 16));
            x003_elem_attach(win, e, 20 + i);
        }
    }
    return win;
}

/* export 4: export 5 with the window sound 0x203 */
ORIG(0x06037324) void x003_window_close_se(u8 *win)
{
    s1st_sound(0x203);
    x003_window_close(win);
}

/* export 5: the closing animation started (+48..+52), every element freed, then 0x0603A970 */
ORIG(0x06037348) void x003_window_close(u8 *win)
{
    MEM16(win + 52) = 8;
    MEM16(win + 48) = 4;
    MEM16(win + 50) = 0;
    while (MEM32(win))
        x003_elem_remove(win, (u8 *)MEM32(win));
    x003_cursors_free(win);
}

/* a window's elements freed and the window cleared (the task's, for a window whose closing ended: +50 = 99) */
ORIG(0x06037390) void x003_window_free(u8 *win)
{
    s32 i;
    while (MEM32(win))
        x003_elem_remove(win, (u8 *)MEM32(win));
    for (i = 0; i <= 13; i++)
        MEM32(win + i * 4) = 0;
}

/* export 6: the text removed (elements of type 0 and 1), the frame kept */
ORIG(0x060373C8) void x003_window_clear(u8 *win)
{
    u8 *p = win, *e;
    while ((e = (u8 *)MEM32(p)) != 0) {
        if (MEMS16(e + 4) > 1)
            p = e;
        else
            x003_elem_remove(p, e);
    }
    MEM32(win + 4) = (u32)p;
}

/* export 7: the elements tagged tag (+10) removed */
ORIG(0x06037408) void x003_remove_tag(u8 *win, s32 tag)
{
    u8 *p = win, *e;
    while ((e = (u8 *)MEM32(p)) != 0) {
        if (MEMS16(e + 10) == tag)
            x003_elem_remove(p, e);
        else
            p = e;
    }
    MEM32(win + 4) = (u32)p;
}

/* export 8: the elements inside (x0 + 2, y0 + 2)-(x1 - 2, y1 - 2) removed */
ORIG(0x06037448) void x003_remove_rect(u8 *win, s32 x0, s32 y0, s32 x1, s32 y1)
{
    u8 *p = win, *e;
    s32 x, y;
    while ((e = (u8 *)MEM32(p)) != 0) {
        x = MEMS16(e + 8);
        if (x >= x0 + 2 && x <= x1 - 2 && (y = MEMS16(e + 10)) >= y0 + 2 && y <= y1 - 2)
            x003_elem_remove(p, e);
        else
            p = e;
    }
    MEM32(win + 4) = (u32)p;
}

/* export 9: the elements inside (x0 + 2, y0 + 2)-(x1 - 2, y1 - 2) moved by (dx, dy), their +46 high bit cleared */
ORIG(0x060374B4) void x003_move_rect(u8 *win, s32 x0, s32 y0, s32 x1, s32 y1, s32 dx, s32 dy)
{
    u8 *e = win;
    s32 x, y;
    while ((e = (u8 *)MEM32(e)) != 0) {
        x = MEMS16(e + 8);
        if (x >= x0 + 2 && x <= x1 - 2 && (y = MEMS16(e + 10)) >= y0 + 2 && y <= y1 - 2) {
            MEM16(e + 8) = x + dx;
            MEM16(e + 10) = MEM16(e + 10) + dy;
            MEM16(e + 46) = MEM16(e + 46) & 0x7FFF;
        }
    }
}

/* export 13: the last element's link found again */
ORIG(0x06037518) void x003_tail_fix(u8 *win)
{
    u8 *p = win;
    while (MEM32(p))
        p = (u8 *)MEM32(p);
    MEM32(win + 4) = (u32)p;
}

/* export 11: e added after the window's last element as type */
ORIG(0x0603752C) void x003_elem_attach(u8 *win, u8 *e, s32 type)
{
    if (!win)
        return;
    MEM16(e + 4) = type;
    MEM16(e + 46) = MEM16(e + 46) & 0x7FFF;
    MEM32(MEM32(win + 4)) = (u32)e;
    MEM32(win + 4) = (u32)e;
}

/* an element back to the free list's end (only one of the pool) */
ORIG(0x06037550) void x003_elem_free(u8 *e)
{
    u32 pool = POOL;
    if ((u32)e < pool || (u32)e >= pool + 0x3000)
        return;
    MEM32(FREE_TAIL) = (u32)e;
    FREE_TAIL = (u32)e;
    MEM32(e) = 0;
}

/* export 10: an element from the free list, cleared; with none, the first one in the pool of type 0 (taken and never
 * attached) is freed first. 0: none */
ORIG(0x0603757C) u8 *x003_elem_alloc(void)
{
    u8 *e = (u8 *)FREE_HEAD, *p;
    if (!e) {
        for (p = (u8 *)POOL; (u32)p < POOL_END; p += 48)
            if (!MEM16(p + 4)) {
                x003_elem_free(p);
                break;
            }
        e = (u8 *)FREE_HEAD;
        if (!e)
            return 0;
    }
    FREE_HEAD = MEM32(e);
    if (!MEM32(e))
        FREE_TAIL = 0x0603C1C0;
    MEM32(0x0603B36C) = MEM32(e);
    s1st_clear_words((u32)e, 12);
    return e;
}

/* export 12: e, after link, unlinked and freed ("sprNULL" printed for a null one) */
ORIG(0x06037608) void x003_elem_remove(u8 *link, u8 *e)
{
    if (!e || !link)
        s1st_print_str(0x06037600, 0x25E58082);
    MEM32(link) = MEM32(e);
    x003_elem_free(e);
    MEM16(e + 4) = 0;
}

/* a text stream (3 x 32 bytes at 0x0603C160) for the task to type: {window a, x c, y d, the code index b, 0, colour 7,
 * +24 2, size 16}; 0: none free */
ORIG(0x06037650) u32 *x003_style_new(u32 a, u32 b, u32 c, u32 d)
{
    u32 *r = 0, *p = (u32 *)0x0603C160;
    s32 i;
    for (i = 0; i <= 2; i++, p += 8)
        if (!p[0]) {
            r = p;
            break;
        }
    if (r) {
        r[0] = a;
        r[1] = c;
        r[2] = d;
        r[3] = b;
        r[4] = 0;
        r[5] = 7;
        r[6] = 2;
        r[7] = 16;
    }
    return r;
}

/* export 39: every open window marked auto-close (+55) closed */
ORIG(0x06037698) void x003_close_all(void)
{
    u8 *w = (u8 *)WINDOWS;
    s32 i;
    for (i = 0; i <= 11; i++, w += 56)
        if (MEM32(w + 4) && w[55])
            x003_window_close(w);
}

/* a style record's colour, +24 and size to 0x0603C614, 0x0603C648, 0x0603C644 */
ORIG(0x060376E0) void x003_style_use(u8 *r)
{
    MEM32(0x0603C614) = MEM32(r + 20);
    MEM32(0x0603C648) = MEM32(r + 24);
    MEM32(0x0603C644) = MEM32(r + 28);
}

/* an element's animation step by its kind (+34, 1-6): turns (+20), scale (+16) and a drop (+14); +46 frames left,
 * then the kind -1 */
ORIG(0x06037700) void x003_anim_step(u8 *e)
{
    s32 k = MEMS16(e + 34);
    if (k == 1) {
        MEM16(e + 20) = MEM16(e + 20) + 0x800;
        MEM16(e + 14) = MEM16(e + 14) + MEMS16(e + 8) * MEMS32(e + 16) / 0x80000;
    } else if (k == 2)
        MEM16(e + 20) = MEM16(e + 20) + 0x1000;
    else if (k == 3)
        MEM32(e + 16) = MEM32(e + 16) + 0x2000;
    else if (k == 4) {
        if (MEMS16(e + 46) > 3)
            MEM32(e + 16) = MEM32(e + 16) + 0x3000;
        else
            MEM32(e + 16) = MEM32(e + 16) - 0x3000;
    } else if (k == 5) {
        MEM16(e + 20) = MEM16(e + 20) + 0x2000;
        MEM32(e + 16) = MEM32(e + 16) + 0x8000;
    } else if (k == 6) {
        MEM16(e + 20) = MEM16(e + 20) + 0x2000;
        MEM32(e + 16) = MEMS32(e + 16) / 2;
    }
    MEM16(e + 46) = MEM16(e + 46) - 1;
    if (MEMS16(e + 46) <= 0)
        MEM16(e + 34) = -1;
}

/* a sprite command's four corners: the element's place (+8, +10) and scale (+12), turned (*0x0603C2F0 bit 0) and
 * pulsed (bit 1: the table 0x0603B458 by the frame count *0x0603B370 % 10), the square (-0x400..0x300) projected */
ORIG(0x060377EC) void x003_sprite_corners(u8 *e, u8 *cmd)
{
    s32 v[3];
    s32 s;
    s1st_055BC(MEMS16(e + 8), MEMS16(e + 10), 0);
    s = MEM32(e + 12);
    s1st_156F0(s, s, s);
    if (MEM16(0x0603C2F0))
        MEM16(cmd + 30) = 0x4000;
    if (MEM16(0x0603C2F0) & 1)
        s1st_09B54((s16)(MEM32(0x0603B370) << 11));
    if (MEM16(0x0603C2F0) & 2) {
        s = MEM32(0x0603B458 + MEMS32(0x0603B370) % 10 * 4);
        s1st_156F0(s, s, s);
    }
    s1st_156F0(0x100, 0x100, 0x100);
    s1st_09BCC(-0x400, -0x400, 0, v);
    MEM16(cmd + 12) = v[0];
    MEM16(cmd + 14) = v[1];
    s1st_09BCC(0x300, -0x400, 0, v);
    MEM16(cmd + 16) = v[0];
    MEM16(cmd + 18) = v[1];
    s1st_09BCC(0x300, 0x300, 0, v);
    MEM16(cmd + 20) = v[0];
    MEM16(cmd + 22) = v[1];
    s1st_09BCC(-0x400, 0x300, 0, v);
    MEM16(cmd + 24) = v[0];
    MEM16(cmd + 26) = v[1];
}

/* a window's frames moved on: the drawn one (+36..+44) from the last (+24..+32), that from the current (+12..+20);
 * a change sets 0x0603C860 = 2 and 0x0603B630 = 1 */
ORIG(0x06037924) void x003_window_commit(u8 *w)
{
    if (MEM32(w + 36) != MEM32(w + 24) || MEMS16(w + 44) != MEMS16(w + 32) || MEM32(w + 40) != MEM32(w + 28))
        MEM32(0x0603C860) = 2;
    MEM16(w + 36) = MEM16(w + 24);
    MEM16(w + 38) = MEM16(w + 26);
    MEM16(w + 44) = MEM16(w + 32);
    MEM32(w + 40) = MEM32(w + 28);
    if (MEM32(w + 24) != MEM32(w + 12) || MEMS16(w + 32) != MEMS16(w + 20) || MEM32(w + 28) != MEM32(w + 16))
        MEM32(0x0603B630) = 1;
    MEM16(w + 24) = MEM16(w + 12);
    MEM16(w + 26) = MEM16(w + 14);
    MEM16(w + 32) = MEM16(w + 20);
    MEM32(w + 28) = MEM32(w + 16);
}

/* the pad's held buttons */
ORIG(0x060379CC) u32 x003_pad(void)
{
    return MEM16(0x060214AC);
}

/* the text state reset: the code buffer's index, 0x0603C610, 0x0603C654, the style (export 24), the arguments
 * (export 22) */
ORIG(0x060388C4) void x003_text_reset(void)
{
    MEM32(0x0603C64C) = 0;
    MEM32(0x0603C610) = 0;
    MEM32(0x0603C654) = 0;
    x003_style_reset();
    x003_args_clear();
}

/* export 24: colour 7, size 16, no fixed advance, +24 style 2, scale 1.0, no turn */
ORIG(0x060388FC) void x003_style_reset(void)
{
    MEM32(0x0603C614) = 7;
    MEM32(0x0603C644) = 16;
    MEM32(0x0603C608) = 0;
    MEM32(0x0603C648) = 2;
    MEM32(0x0603C618) = 0x10000;
    MEM32(0x0603C600) = 0;
}

/* export 25: the text colour */
ORIG(0x0603893C) void x003_colour(s32 c)
{
    MEM32(0x0603C614) = c;
}

/* export 26: the style flags (bit 0 bold, 4 shaken, 8 spun) */
ORIG(0x06038948) void x003_style(s32 s)
{
    MEM32(0x0603C648) = s;
}

/* export 27: the size (16 the normal) */
ORIG(0x06038954) void x003_size(s32 s)
{
    MEM32(0x0603C644) = s;
}

/* export 28: a fixed advance (0: each character's own width) */
ORIG(0x06038960) void x003_advance(s32 a)
{
    MEM32(0x0603C608) = a;
}

/* export 35: a character (a code: 32-255 the font at *0x00200000, 26 bytes each with its width; above, 24-byte glyphs
 * at *0x0020000C, 14 wide) as an element of the window at (x, y), its 16 x 16 texture made (0x06038CA8) and copied to
 * the element's VDP1 slot; a dakuten mark (0xDE, 0xDF) goes over the character before. Its advance (-1: no element
 * free) */
ORIG(0x06038970) s32 x003_char(u8 *win, s32 code, s32 x, s32 y)
{
    u16 g[13];
    s32 adv = MEM32(0x0603C608), st = MEM32(0x0603C648), colour = MEM32(0x0603C614), size = MEM32(0x0603C644);
    s32 dy = 0, w, i;
    u32 slot;
    u16 *src, *dst;
    u8 *e = x003_elem_alloc();
    if (!e)
        return -1;
    slot = (u16)(((u32)e - POOL) / 48 * 16 + MEMS16(0x0603C60C));
#if TI_COLOURS
    /* colours 17 and 18 (text_icons.h) made as they are used: their LUT rows (RAM and VDP1) and CRAM entries, which
     * the original leaves unset (x003_cells_init and x003_graphics_load stay the original's code in packed builds) */
    w = colour & ~TI_LOCK;
    if ((u32)(w - TI_TEAL) <= TI_PURPLE - TI_TEAL) {
        src = (u16 *)(TI_LUT_TABLE + w * 32);
        dst = (u16 *)TI_LUT_VRAM(w);
        x003_cell5(src, w);
        for (i = 0; i <= 4; i++)
            dst[i] = src[i];
        MEM16(0x25F00000 + w * 2) = w == TI_TEAL ? TI_TEAL_RGB : TI_PURPLE_RGB;
    }
#endif
#if TI_ICONS
    /* an icon code with the bank's icon block (text_icons.h): its LUT rows into the table and VDP1, its 16 x 16
     * texture through the glyph buffer (the SCU's DMA does not read work RAM-L), drawn 2 higher than a glyph */
    if (ICON_IS(code) && ICON_BANK_HAS()) {
        u8 *b = ICON_BLOCK;
#if OPT_POISON_ELEMENT
        u32 k = code - ICON_CODE0, r = ICON_ROW_OF(b, k), n = b[5];      /* the ninth's row at +7 (text_icons.h) */
#else
        u32 k = code - ICON_CODE0, r = b[8 + k], n = b[5];
#endif
        if (k >= b[4] || r >= n || n > ICON_ROWS) {
            x003_elem_free(e);
            return ICON_W;
        }
        for (i = 0; i < (s32)n * 16; i++) {
            MEM16(TI_LUT_TABLE + ICON_ROW0 * 32 + i * 2) = MEM16(b + 16 + i * 2);
            MEM16(TI_LUT_VRAM(ICON_ROW0) + i * 2) = MEM16(b + 16 + i * 2);
        }
        for (i = 0; i < 32; i++)
            MEM32(0x0603B634 + i * 4) = MEM32(b + 16 + n * 32 + k * 128 + i * 4);
        for (i = 0; i < b[6]; i++)              /* the block's added colours (the Earth icon's) into colour RAM */
            MEM16(0x25F00000 + MEM16(ICON_EXTRA(b) + i * 4) * 2) = MEM16(ICON_EXTRA(b) + i * 4 + 2);
        MEM16(e + 8) = x + size / 2 - 2;
        MEM16(e + 10) = y + size / 2 - 2;
        MEM32(e + 12) = size * 0x1000;
        MEM16(e + 16) = 2;
        MEM16(e + 20) = 0x808;
        MEM16(e + 22) = MEM16(0x0603C640) + (ICON_ROW0 + r) * 4;
        MEM16(e + 26) = 0x20E;
        MEM16(e + 24) = slot;
        MEM16(e + 44) = 0;
        MEM16(e + 46) = st;
        s1st_dma_copy(0x25C00000 + slot * 8, 0x0603B634, 0x80);
        x003_elem_attach(win, e, 1);
        return ICON_W;
    }
#endif
    if (code > 255) {
        src = (u16 *)(MEM32(0x0020000C) + (code - 0x100) * 24);
        w = 14;
        g[12] = 0;
        dst = g;
    } else {
        src = (u16 *)(MEM32(0x00200000) + (code - 32) * 26);
        g[0] = 0;
        w = *src++;
        dst = g + 1;
    }
    for (i = 0; i <= 11; i++)
        *dst++ = *src++;
    if (st & 1)
        w++;
    if (!adv)
        adv = w;
    if (code == 32) {
        x003_elem_free(e);
        return adv;
    }
    if ((u32)(code - 0xDE) <= 1) {
        x = x + 1 - adv;
        adv = 1;
        dy = 2;
    }
    MEM16(e + 8) = x + size / 2 - 2;
    MEM16(e + 10) = y + size / 2 - dy;
    MEM32(e + 12) = size * 0x1000;
    MEM16(e + 16) = 2;
    MEM16(e + 20) = 0x808;
    MEM16(e + 22) = MEM16(0x0603C640) + colour * 4;
    MEM16(e + 26) = 0x20E;
    MEM16(e + 24) = slot;
    MEM16(e + 44) = 0;
    MEM16(e + 46) = st;
    s1st_dma_copy(0x25C00000 + slot * 8, (u32)x003_glyph(g, st), 0x80);
    x003_elem_attach(win, e, 1);
    return adv;
}

/* a digit, '/' or '?' (8 x 7 from 0x0600D7A8) as an element at (x, y); any other character: nothing. Its advance 8
 * (-1: no element free) */
ORIG(0x06038B60) s32 x003_digit(u8 *win, s32 ch, s32 x, s32 y)
{
    s32 st = MEM32(0x0603C648), size = MEM32(0x0603C644), k;
    u32 slot;
    u8 *e = x003_elem_alloc();
    if (!e)
        return -1;
    slot = (u16)(((u32)e - POOL) / 48 * 16 + MEMS16(0x0603C60C));
    if (ch == 47)
        k = 10;
    else if (ch == 63)
        k = 11;
    else {
        k = ch - 48;
        if ((u32)k > 9) {
            x003_elem_free(e);
            return 8;
        }
    }
    MEM16(e + 8) = x + size / 2 - 2;
    MEM16(e + 10) = y + size / 2 - 2;
    MEM32(e + 12) = (size << 11) - 1;
    MEM16(e + 16) = 2;
    MEM16(e + 20) = 0xA0;
    MEM16(e + 22) = 0x2000;
    MEM16(e + 26) = 0x107;
    MEM16(e + 24) = slot;
    MEM16(e + 44) = 0;
    MEM16(e + 46) = st;
    s1st_dma_copy(0x25C00000 + slot * 8, 0x0600D7A8 + k * 64, 64);
    x003_elem_attach(win, e, 1);
    return 8;
}

/* a glyph (13 rows of 16 bits) to a 16 x 16 texture of 4-bit pixels at 0x0603B634: drawn in a byte-a-pixel buffer
 * (0x0603ABC4; bold twice a pixel apart), outlined (0x06038E80), with the shadow option *GS+0xF8 drawn a row down
 * and shaded; packed four pixels a word, the row ended by an end code (0xFFFF) after its last pixels when its last
 * four are empty */
#define PACK(v)             ((u16)((((v) & 0x00FF00FF) | ((v) & 0x00FF00FF) >> 8) \
                                   | ((((v) >> 4) & 0x00FF00FF) | (((v) >> 4) & 0x00FF00FF) >> 8)))
ORIG(0x06038CA8) u16 *x003_glyph(u16 *g, s32 st)
{
    u32 buf[68];
    u32 *p = buf;
    u16 *o = (u16 *)0x0603B634, *last;
    s32 r, k;
    u32 v;
    s1st_clear_words((u32)buf, 68);
    st &= 1;
    if (GS[0xF8])
        st |= 2;
    k = st & 3;
    if (k == 0) {
        x003_colours(1);
        x003_expand1((u8 *)buf, g);
        x003_outline((s8 *)buf);
    } else if (k == 1) {
        x003_colours(1);
        x003_expand1((u8 *)buf, g);
        x003_expand1((u8 *)buf + 1, g);
        x003_outline((s8 *)buf);
    } else if (k == 2) {
        x003_colours(3);
        x003_expand1((u8 *)buf + 17, g);
        x003_outline((s8 *)buf);
        x003_shade((s8 *)buf, -2);
    } else {
        x003_colours(3);
        x003_expand1((u8 *)buf + 18, g);
        x003_expand1((u8 *)buf + 17, g);
        x003_outline((s8 *)buf);
        x003_shade((s8 *)buf, -2);
    }
    for (r = 0; r <= 15; r++) {
        last = o;
        v = *p++;
        if (v) {
            *o++ = PACK(v);
            last = o;
        } else
            *o++ = 0;
        v = *p++;
        if (v) {
            *o++ = PACK(v);
            last = o;
        } else
            *o++ = 0;
        v = *p++;
        if (v) {
            *o++ = PACK(v);
            last = o;
        } else
            *o++ = 0;
        v = *p++;
        if (v)
            *o = PACK(v);
        else
            *last = 0xFFFF;
        o++;
    }
    return (u16 *)0x0603B634;
}

/* the shadow: each pixel of the 240 from the one a row down and a pixel right, d added */
ORIG(0x06038E60) void x003_shade(s8 *p, s32 d)
{
    s32 i, v;
    for (i = 0; i <= 0xEF; i++, p++) {
        v = p[17];
        if (v)
            *p = v + d;
    }
}

/* the outline: empty pixels beside a fill pixel (*0x0603C650) that has a fill pixel diagonally above or below get the
 * outline colour (*0x0603C604); the first column skipped. The top row looks above the buffer, at the stack below it,
 * as the original does */
ORIG(0x06038E80) void x003_outline(s8 *p)
{
    s32 out = MEM8(0x0603C604), fill = MEM8(0x0603C650);
    s16 n;
    for (n = 0xE0; n; n--, p++) {
        if (!(n & 15) || p[0] != fill)
            continue;
#if OPT_FIX_GLYPH_OUTLINE
        if (n < 0xD1 && p[-17] == fill) {
#else
        if (p[-17] == fill) {
#endif
            if (!p[-16] && p[-1] != fill)
                p[-16] = out;
            if (!p[-1] && p[-16] != fill)
                p[-1] = out;
        }
        if (p[15] == fill) {
            if (!p[-1] && p[16] != fill)
                p[-1] = out;
            if (!p[16] && p[-1] != fill)
                p[16] = out;
        }
    }
}

/* the fill colour and the outline's (fill + 1) */
ORIG(0x06038F34) void x003_colours(s32 c)
{
    MEM8(0x0603C650) = c;
    MEM8(0x0603C604) = c + 1;
}

/* export 17: an ASCII string of digits as digit elements, 8 apart */
ORIG(0x06038F48) void x003_digits(u8 *s, u8 *win, s32 x, s32 y)
{
    s32 c;
    if (!s)
        return;
    while ((c = *s++) != 0) {
        x003_digit(win, c, x, y);
        x += 8;
    }
}

/* export 15: a string of codes in the window from (x, y) (0: the code buffer, ended at its index first): characters
 * (above 30), 3 a new line, 7 the style reset, 8-10 colour, style, size from the next code; 11, 12, 15, 17 skip one
 * code, 14, 28 two, the rest nothing */
ORIG(0x06038F88) NO_BIT_TESTS void x003_print_codes(s16 *codes, u8 *win, s32 x, s32 y)
{
    s32 x0 = x, c, k;
#if TI_NAME_END
    s32 c0 = MEM32(0x0603C614);     /* the colour at the start: where a cursed name's end returns to (x003_expand) */
#endif
    if (!codes) {
        codes = (s16 *)TEXT_BUF;
        k = MEM32(0x0603C64C);
        MEM16(TEXT_BUF + k * 2) = 0;
        MEM32(0x0603C64C) = (u8)(k + 1);
    }
    while ((c = *codes++) != 0) {
        if (c > 30) {
            x += x003_char(win, c, x, y);
            continue;
        }
        if ((u32)(c - 3) > 25)
            continue;
        if (c == 3) {
            x = x0;
            y += 16;
        } else if (c == 7)
            x003_style_reset();
#if TI_COLOURS
        else if (c == 8) {                      /* (text_icons.h TI_LOCK: a colour kept over the codes' own) */
            if (!(MEM32(0x0603C614) & TI_LOCK))
#if TI_NAME_END
                MEM32(0x0603C614) = *codes == (s16)0xFFFE ? c0 : *codes;
#else
                MEM32(0x0603C614) = *codes;
#endif
            codes++;
        }
#else
        else if (c == 8)
            MEM32(0x0603C614) = *codes++;
#endif
        else if (c == 9)
            MEM32(0x0603C648) = *codes++;
        else if (c == 10)
            MEM32(0x0603C644) = *codes++;
        else if (c == 11 || c == 12 || c == 15 || c == 17)
            codes++;
        else if (c == 14 || c == 28)
            codes += 2;
    }
}

/* export 16: an ASCII string printed (as codes) */
ORIG(0x06039078) void x003_print_str(u8 *s, u8 *win, s32 x, s32 y)
{
    u16 buf[256];
    u16 *p = buf;
    while (*s)
        *p++ = *s++;
    *p = 0;
    x003_print_codes((s16 *)buf, win, x, y);
}

/* export 18: a message expanded into the code buffer and printed */
ORIG(0x060390B0) void x003_print_msg(s32 msg, u8 *win, s32 x, s32 y)
{
    s32 k;
    x003_open(msg);
    MEM32(0x0603C64C) = 0;
    x003_expand();
    k = MEM32(0x0603C64C);
    MEM16(TEXT_BUF + k * 2) = 0;
    MEM32(0x0603C64C) = (u8)(k + 1);
    x003_print_codes((s16 *)TEXT_BUF, win, x, y);
}

/* a number as text at 0x0603B6B4 (12 digits, leading zeros as spaces, '-' before the first digit): the last digits + 1
 * characters, or with digits 0 from the first non-space (digits above 11: 12) */
ORIG(0x0603910C) u8 *x003_number_str(s32 v, s32 digits)
{
    u8 *buf = (u8 *)0x0603B6B4, *p, *q;
    s32 neg = 0, i;
    if (v < 0) {
        neg = 1;
        v = -v;
    }
    if (digits <= 0)
        digits = 0;
    if (digits > 11)
        digits = 12;
    buf[0] = 32;
    for (p = buf + 12; p > buf; p--) {
        *p = v % 10 + 48;
        v /= 10;
    }
    buf[13] = 0;
    for (i = 1, p = buf + 1, q = buf; i <= 12; i++, p++, q++) {
        if (*p != '0') {
            if (neg)
                *q = '-';
            break;
        }
        if (i != 12)
            *p = ' ';
    }
    if (digits)
        return buf + 12 - digits;
    for (i = 0; i <= 11 && buf[i] == ' '; i++)
        ;
    return buf + i;
}

/* export 20: a number in digit elements */
ORIG(0x060391D0) void x003_number_digits(s32 v, s32 digits, u8 *win, s32 x, s32 y)
{
    x003_digits(x003_number_str(v, digits), win, x, y);
}

/* export 19: a number in characters */
ORIG(0x06039200) void x003_number(s32 v, s32 digits, u8 *win, s32 x, s32 y)
{
    x003_print_str(x003_number_str(v, digits), win, x, y);
}

/* export 21: a number in full-width digits (1ST 0x0600E884: eight codes at 0x0603B6C4, halved), its last n (1-8, else
 * 8) printed */
ORIG(0x06039230) void x003_number_wide(s32 v, s32 n, u8 *win, s32 x, s32 y)
{
    u16 *p = (u16 *)0x0603B6C4;
    s32 i;
    if ((u32)(n - 1) > 7)
        n = 8;
    s1st_E884(v, (u32)p);
    for (i = 0; i <= 7; i++, p++)
        *p = *p >> 1;
    MEM16(0x0603B6D4) = 0;
    x003_print_codes((s16 *)(0x0603B6D4 - n * 2), win, x, y);
}

/* a bit from a stream (*pp, *mask), the mask moved on (no caller found: the decoders read their bits in line) */
ORIG(0x060392A0) s32 x003_bit(u8 **pp, u8 *mask)
{
    s32 b = (**pp & *mask) ? 1 : 0;
    *mask = *mask >> 1;
    if (!*mask) {
        (*pp)++;
        *mask = 0x80;
    }
    return b;
}

/* a 16-bit code from the message stream: two characters */
ORIG(0x060392CC) s32 x003_code(void)
{
    s32 a;
    if (X003_RAW_TEXT && MEM32(0x0603B6E0) >= 0x06000000) {   /* an appended item's text: its codes as they are */
        a = *(u16 *)MEM32(0x0603B6E0);                               /* (x003_open, banks.h BANK_ITEM_OPEN) */
        MEM32(0x0603B6E0) += 2;
        return a;
    }
    a = x003_huff();
    return (u16)(a << 8) + x003_huff();
}

/* an item's mark: msg from 0x6000 (BANK_ITEM_MARK); with either Extension on, only 0x6000-0x63FF (0x6400 up is a monster's
 * name, 0x6900 up a special's) */
#define ITEM_MARK(m)    (OPT_WIDE_MONSTER_IDS || OPT_EXTENDED_SPECIALS ? (u32)((m) - BANK_ITEM_MARK) < 0x400 : (m) >= BANK_ITEM_MARK)

/* Weapon rank (options.h OPT_WEAPON_RANK): the description sites name an item's description by its mark (0x6200 + id,
 * banks.h BANK_ITEM_DESC_MSG) with the switch, banks or not. x003_open, opening a description mark of a weapon (its row,
 * X002 export 41: type 10-99), keeps the open message's flag 0x0603B6D8 (1 while it is open; only X003 reads it, as zero
 * or not) at 1 | WR_ARMED | the row's attack rank (+8) << 16 | its spell rank (+9) << 24; x003_expand then puts
 * " (A/S)" into the code buffer before the description's first space or its end code, whichever comes first (the type
 * name the description starts with: "Rod (A/C) - Dispel L1", "Knife (C/-)"), and takes WR_ARMED off: rank 1 C, 2 B,
 * 3 A, 4 S, 0 "-" (the user: 12-13 Nov and 24 Nov 2026) */
#if OPT_WEAPON_RANK
#define x002_item_row       CALLF(0x0602A1EC, u8 *, (s32))         /* X002 export 41: an item's 24-byte row */
#define WR_ARMED            0x100
#define WR_LETTER(r)        ((r) == 0 ? '-' : (r) > 3 ? 'S' : 'D' - (r))
#endif
/* the mark resolved to S3's message without the banks' text table (no item past 299 then): the names 0x51C + id, the
 * descriptions 0x3A6 + id */
#define WR_PLAIN_OPEN(msg)  ((msg) = ((msg) & ITEM_ID_MASK) + ((msg) & 0x200 ? 0x3A6 : 0x51C), 0u)

/* (17 Nov 2026) in the scenarios' images with the Extended monster list, x003_open and x003_open2 ask one helper for a
 * mark's text (x003_mark_at) instead of each holding the three look-ups: X003's code then ends before the scenarios'
 * items' text with EXTENDED_SPECIALS on too (WIDE_MONSTER_IDS.md, "Room") */
#define X003_MARKS_SHARED   (OPT_SCENARIO_BANKS && OPT_WIDE_MONSTER_IDS)
#if X003_MARKS_SHARED
/* the address of a mark's text: a wide monster id's name, a special past 255's name, an appended item's name or
 * description; 0 for any other message (*pm, an item mark of S3's own items, changed to S3's message: BANK_ITEM_OPEN).
 * In the dead tail of x003_window_open's slot (its C 348 of 804 bytes) */
HELPER(0x06037160)
__attribute__((noinline, noclone))
ORIG(0x06037160) u32 x003_mark_at(s32 *pm)
{
    s32 msg = *pm;
    u32 at;
    if (MON_NAME_IS(msg)) return mon_name_open(msg);
    if (SPEC_NAME_IS(msg)) return spec_name_open(msg);
    if (!ITEM_MARK(msg)) return 0;
    at = BANK_ITEM_OPEN(msg);
    *pm = msg;
    return at;
}
#endif

/* a message opened for the decoder: its block (*(*0x00200024 + msg / 256 * 4)), the message msg % 256 in it (each a
 * length byte, then the bits) */
ORIG(0x060392F0) void x003_open(s32 msg)
{
    u8 *p;
    s32 i, n;
#if (OPT_NEW_ATTACK_TARGETING && OPT_ATTACK_AREA == 1) || (BANK_SYNC && OPT_SCENARIO_BANKS)
    if ((u32)msg >= 0x06000000) {          /* (ATTACK_AREA mode A, CP7) a message given as the address of its codes (x012_area_notes' notice);
                                            * (BANK_SYNC, 16 Dec 2026) the Synchronology's chapter summaries (sync_chapters.h) */
        MEM32(0x0603B6D8) = 1;
        MEM32(0x0603B6E0) = (u32)msg;
        return;
    }
#endif
#if OPT_WEAPON_RANK
    u32 one = 1;                  /* the open flag: with a weapon's description mark its ranks to add (WR_ARMED) */
    if (ITEM_MARK(msg) && (msg & 0x200)) {
        p = x002_item_row(msg & ITEM_ID_MASK);
        if ((u32)(p[2] - 10) < 90) one = 1 | WR_ARMED | p[8] << 16 | p[9] << 24;
    }
#define ONE one
#else
#define ONE 1
#endif
#if X003_MARKS_SHARED
    u32 at = x003_mark_at(&msg);
    if (at) {
        MEM32(0x0603B6D8) = ONE;
        MEM32(0x0603B6E0) = at;
        return;
    }
#else
    if (MON_NAME_IS(msg)) {   /* a wide monster id's name (registry_monsters.h) */
        MEM32(0x0603B6D8) = 1;
        MEM32(0x0603B6E0) = mon_name_open(msg);
        return;
    }
    if (SPEC_NAME_IS(msg)) {  /* a special past 255's name (registry_specials.h) */
        MEM32(0x0603B6D8) = 1;
        MEM32(0x0603B6E0) = spec_name_open(msg);
        return;
    }
    if ((OPT_SCENARIO_BANKS || OPT_WEAPON_RANK) && ITEM_MARK(msg)) {   /* an item's name or description (banks.h) */
        u32 at = OPT_SCENARIO_BANKS ? BANK_ITEM_OPEN(msg) : WR_PLAIN_OPEN(msg);
        if (at) {
            MEM32(0x0603B6D8) = ONE;
            MEM32(0x0603B6E0) = at;
            return;
        }
    }
#endif
#ifdef PLATFORM_PC
    p = (u8 *)sf3_pc_item_text(msg, OPT(WEAPON_TEXT), 0);      /* Item descriptions: the text of the row's choice (sf3.h) */
    if (p) {
        MEM32(0x0603B6D8) = ONE;
        MEM32(0x0603B6E0) = (u32)p;
        return;
    }
#endif
    MEM32(0x0603B6D8) = ONE;
#undef ONE
    MEM8(0x0603B6DC) = 0;
    MEM8(0x0603B6E4) = 0x80;
    p = (u8 *)MEM32(MEM32(0x00200024) + msg / 256 * 4);
    n = (u8)msg;
    for (i = 0; i < n; i++)
        p += *p + 1;
    MEM32(0x0603B6E0) = (u32)(p + 1);
}

/* the next character: the tree of the character before (*(*0x00200018 + prev * 8): leaves, the tree's bits in
 * pre-order, 1 a leaf) walked by the stream's bits (1: the left subtree skipped, its leaves counted) */
ORIG(0x0603935C) s32 x003_huff(void)
{
    u8 tmask = 0x80, smask = MEM8(0x0603B6E4);
    u32 *t = (u32 *)(MEM32(0x00200018) + MEM8(0x0603B6DC) * 8);
    u8 *leaves = (u8 *)t[0], *tree = (u8 *)t[1], *st = (u8 *)MEM32(0x0603B6E0);
    s32 n = 0, depth, bit, c;
    for (;;) {
        bit = (*tree & tmask) ? 1 : 0;
        tmask >>= 1;
        if (!tmask) {
            tree++;
            tmask = 0x80;
        }
        if (bit == 1)
            break;
        bit = (*st & smask) ? 1 : 0;
        smask >>= 1;
        if (!smask) {
            st++;
            smask = 0x80;
        }
        if (bit == 1) {
            depth = 0;
            do {
                bit = (*tree & tmask) ? 1 : 0;
                tmask >>= 1;
                if (!tmask) {
                    tree++;
                    tmask = 0x80;
                }
                if (bit) {
                    n++;
                    depth--;
                } else
                    depth++;
            } while (depth >= 0);
        }
    }
    c = leaves[n];
    MEM8(0x0603B6DC) = c;
    MEM32(0x0603B6E0) = (u32)st;
    MEM8(0x0603B6E4) = smask;
    return c;
}

/* the second decoder's code (its state at 0x0603B6E5-0x0603B6EC) */
ORIG(0x06039470) s32 x003_code2(void)
{
    s32 a;
    if (X003_RAW_TEXT && MEM32(0x0603B6E8) >= 0x06000000) {   /* an appended item's text (x003_code) */
        a = *(u16 *)MEM32(0x0603B6E8);
        MEM32(0x0603B6E8) += 2;
        return a;
    }
    a = (u8)x003_huff2();
    return (a << 8) + (u8)x003_huff2();
}

/* a message opened for the second decoder */
ORIG(0x06039494) void x003_open2(s32 msg)
{
    u8 *p;
    s32 i, n;
#if X003_MARKS_SHARED
    u32 at = x003_mark_at(&msg);
    if (at) {
        MEM32(0x0603B6E8) = at;
        return;
    }
#else
    if (MON_NAME_IS(msg)) {   /* a wide monster id's name (x003_open) */
        MEM32(0x0603B6E8) = mon_name_open(msg);
        return;
    }
    if (SPEC_NAME_IS(msg)) {  /* a special past 255's name (x003_open) */
        MEM32(0x0603B6E8) = spec_name_open(msg);
        return;
    }
    if (OPT_SCENARIO_BANKS && ITEM_MARK(msg)) {   /* an item's name or description (x003_open) */
        u32 at = BANK_ITEM_OPEN(msg);
        if (at) {
            MEM32(0x0603B6E8) = at;
            return;
        }
    }
#endif
#ifdef PLATFORM_PC
    p = (u8 *)sf3_pc_item_text(msg, OPT(WEAPON_TEXT), 1);      /* (x003_open) */
    if (p) {
        MEM32(0x0603B6E8) = (u32)p;
        return;
    }
#endif
    MEM8(0x0603B6E5) = 0;
    MEM8(0x0603B6EC) = 0x80;
    p = (u8 *)MEM32(MEM32(0x00200024) + msg / 256 * 4);
    n = (u8)msg;
    for (i = 0; i < n; i++)
        p += *p + 1;
    MEM32(0x0603B6E8) = (u32)(p + 1);
}

/* the second decoder's next character */
ORIG(0x060394F4) s32 x003_huff2(void)
{
    u8 tmask = 0x80, smask = MEM8(0x0603B6EC);
    u32 *t = (u32 *)(MEM32(0x00200018) + MEM8(0x0603B6E5) * 8);
    u8 *leaves = (u8 *)t[0], *tree = (u8 *)t[1], *st = (u8 *)MEM32(0x0603B6E8);
    s32 n = 0, depth, bit, c;
    for (;;) {
        bit = (*tree & tmask) ? 1 : 0;
        tmask >>= 1;
        if (!tmask) {
            tree++;
            tmask = 0x80;
        }
        if (bit == 1)
            break;
        bit = (*st & smask) ? 1 : 0;
        smask >>= 1;
        if (!smask) {
            st++;
            smask = 0x80;
        }
        if (bit == 1) {
            depth = 0;
            do {
                bit = (*tree & tmask) ? 1 : 0;
                tmask >>= 1;
                if (!tmask) {
                    tree++;
                    tmask = 0x80;
                }
                if (bit) {
                    n++;
                    depth--;
                } else
                    depth++;
            } while (depth >= 0);
        }
    }
    c = leaves[n];
    MEM8(0x0603B6E5) = c;
    MEM32(0x0603B6E8) = (u32)st;
    MEM8(0x0603B6EC) = smask;
    return c;
}

/* the code buffer from index idx measured: the widest line (*w) and the height (*h: 16 a line, 8 more for a wait
 * arrow), with the window's turn and scale codes taken into 0x0603C600 / 0x0603C618 (the first of each) */
ORIG(0x06039608) void x003_measure(s32 idx, s32 *w, s32 *h)
{
    s32 line = 0, max = 0, c, a, st, fixed, k;
    *w = 0;
    *h = 16;
    MEM32(0x0603C618) = 0x10000;
    MEM32(0x0603C600) = 0;
    for (;;) {
        c = MEM16(TEXT_BUF + idx * 2);
        idx = (u8)(idx + 1);
        st = MEM32(0x0603C648);
        fixed = MEM32(0x0603C608);
        if (c == 0)
            return;
        if (c == 1) {
            *h += 8;
            return;
        }
        if (c == 2 || c == 30)
            return;
        if (c == 11) {
            a = MEM16(TEXT_BUF + idx * 2);
            if (!MEM32(0x0603C600))
                MEM32(0x0603C600) = (s32)((u32)a << 16) / 36;
            idx = (u8)(idx + 1);
            continue;
        }
        if (c == 12) {
            a = MEM16(TEXT_BUF + idx * 2);
            if (MEM32(0x0603C618) == 0x10000)
                MEM32(0x0603C618) = (s32)((u32)a << 16) / 10;
            idx = (u8)(idx + 1);
            continue;
        }
        if (c == 8 || c == 9 || c == 10 || c == 15 || c == 17) {
            idx = (u8)(idx + 1);
            continue;
        }
        if (c == 14 || c == 28) {
            idx = (u8)(idx + 1);
            idx = (u8)(idx + 1);
            continue;
        }
        if (c == 3) {
            line = 0;
            *h += 16;
            continue;
        }
        if (c <= 31)
            continue;
        if ((u16)(c - 0xDE) <= 1)
            line = (s16)(line + 1);
        else {
#if TI_ICONS
            k = ICON_IS(c) && ICON_BANK_HAS() ? ICON_W : c > 255 ? 14 : MEMS16(MEM32(0x00200000) + (c - 32) * 26);
#else
            k = c > 255 ? 14 : MEMS16(MEM32(0x00200000) + (c - 32) * 26);
#endif
            if (st & 1)
                k++;
            if (!fixed)
                fixed = k;
            line = (s16)(line + fixed);
        }
        if (max < line) {
            max = line;
            *w = max;
        }
    }
}

/* export 22: the eight message arguments cleared */
ORIG(0x060397D4) void x003_args_clear(void)
{
    s32 i;
    for (i = 0; i <= 7; i++) {
        MEM32(0x0603C620 + i * 4) = 0;
        MEM8(0x0603C658 + i) = 0;
    }
}

/* export 23: a message argument (value, type: 1 a unit, 2 an item, 3 a class, 4 a spell, 5 a number, 6 a place, 7, 8)
 * in the first free of the eight */
ORIG(0x060397F8) void x003_arg_set(u32 v, s32 type)
{
    s32 i;
    for (i = 0; i <= 7; i++)
        if (!MEM8(0x0603C658 + i)) {
            MEM32(0x0603C620 + i * 4) = v;
            MEM8(0x0603C658 + i) = type;
            return;
        }
}

/* the first argument of a type taken (its slot freed): its value, 0 for none */
ORIG(0x06039824) u32 x003_arg_take(s32 type)
{
    s32 i;
    u32 v;
    for (i = 0; i <= 7; i++)
        if (MEMS8(0x0603C658 + i) == type) {
            v = MEM32(0x0603C620 + i * 4);
            MEM32(0x0603C620 + i * 4) = 0;
            MEM8(0x0603C658 + i) = 0;
            return v;
        }
    return 0;
}

/* a unit's name (its record's first bytes) added to dst, at most max characters (a dakuten after one not counted) */
ORIG(0x06039854) void x003_name_cat(u8 *dst, s32 unit, s32 max)
{
    u8 *src = x002_record(unit);
    s32 i, c;
    while (*dst)
        dst++;
    for (i = 0; i < max; i++) {
        c = *src++;
        if (!c)
            break;
        *dst++ = c;
        if ((u8)(*src + 34) <= 1)
            *dst++ = *src++;
    }
    *dst = 0;
}

#define PUT(v)              do { k = MEM32(0x0603C64C); MEM16(TEXT_BUF + k * 2) = (v); \
                                 MEM32(0x0603C64C) = (u8)(k + 1); } while (0)
/* the open message expanded into the code buffer from its index: codes 8-12 and 15 keep their next code - 1, 16-26
 * and 28 are replaced (16 the leader's name, 17 a unit's by the next code, 18-25 the arguments by type: a unit's name
 * (a monster's by message 0x648 + its kind), class 0x19F + n, item 0x51C + n, spell 0x4D2 + n, a number, place
 * 0x20A + n, 0x71B + n, 0x185 + n; 26 three names, 28 a name of a length); 0, 1, 2, 30 end it (kept; 0 clears
 * 0x0603B6D8). Its first index. (options2a, 27 Nov 2026; options.h OPT_MENU_TEXT_PAUSE, round 40 I1) the writers' pauses,
 * codes 4 (sixty frames), 5 and 6 (up to 15 or 60 frames or a button), left out of the buffer with Text Pause Off, and with
 * Story outside a story cutscene (flag 0x116: x022_begin to x022_end); code 14's two numbers pass as they are.
 * (OPT_INTRO_ONCE, 13 Dec 2026) a name heading at the start ({0008}-{000A} with their value, the name: {0010}, {0011} and
 * its id, or written out; ':', {0007} or not, {0003}) left out when its mark is set, else kept and its mark left for
 * x003_msg_window (intro_once.h); hs: 1 the start, 2 in a written-out name, 3 after a coded one, 4 after the ':', 5 after
 * its {0007}, 0 no heading (codes 8-12, 15 and 19-28 leave it: a written-out name's hash then finds no entry) */
ORIG(0x060398B4) s32 x003_expand(void)
{
    /* the original's frame keeps w (24 codes) right before name (16 bytes), and a name decoded into w can be longer
     * than 24 codes: the fan translation's place names 0x217, 0x21C, 0x21E, 0x279 (26 codes) and 0x299 (24), with
     * their end code one or three codes further. There they run on into name, which
     * nothing reads after them (10 Nov 2026: as two separate arrays the end code landed elsewhere in the C's frame,
     * and entering scenes 143 and 111 left the field loop busy for good, flag 0x104 set, the window elements
     * misallocated; the whole-system lockstep's two stalls). Kept together, as the original lays them out */
    struct { u16 w[24]; u8 name[16]; } fr;
#define w (fr.w)
#define name (fr.name)
    s32 start = MEM32(0x0603C64C), code, k, i, a, b, n14 = 0;
    u8 *rec, *s;
#if TI_NAME_END
    s32 cur = -1;       /* the colour the message has set so far (-1: none: the window's own) */
#endif
#if IO_ON
    s32 hs = 1, hm = IO_NONE;           /* (intro_once.h) the heading's state, its mark */
    u32 hh = 0;                         /* a written-out name's hash */
    if (OPT(INTRO_ONCE))
        IO_PENDING = IO_NONE;
#endif
    for (;;) {
        code = x003_code();
#if OPT_WEAPON_RANK
        a = MEM32(0x0603B6D8);    /* a weapon's description: " (A/S)" before its first space or its end (x003_open) */
        if ((a & WR_ARMED) && (code == ' ' || code == 0 || code == 1 || code == 2 || code == 30)) {
            MEM32(0x0603B6D8) = a & ~WR_ARMED;
            w[0] = ' ';
            w[1] = '(';
            w[2] = WR_LETTER((u32)a >> 16 & 0xFF);
            w[3] = '/';
            w[4] = WR_LETTER((u32)a >> 24);
            w[5] = ')';
            w[6] = 0;
            x003_put_codes((s16 *)w);
        }
#endif
        if (code == 0) {
            MEM32(0x0603B6D8) = 0;
            break;
        }
        if (code == 1 || code == 2 || code == 30)
            break;
        if ((code >= 8 && code <= 12) || code == 15) {
            PUT(code);
            a = x003_code() - 1;
            PUT(a);
#if TI_NAME_END
            if (code == 8)
                cur = a;
#endif
            continue;
        }
#if TI_NAME_END
        if (code == 7)
            cur = 7;
#endif
        if (!((code >= 16 && code <= 26) || code == 28)) {
            if (CFG_ON(TEXT_PAUSE)) {                       /* (options2a) Text Pause */
                if (n14)
                    n14--;
                else if (code == 14)
                    n14 = 2;
                else if ((u32)(code - 4) <= 2) {
                    a = CFG_V_TEXT_PAUSE;
                    if (a == 0 || (a == 1 && !x002_flag(0x116)))
                        continue;
                }
            }
#if IO_ON
            if (OPT(INTRO_ONCE) && hs) {                    /* (intro_once.h) a heading */
                if (code == 3 && hs >= 4) {                 /* its line feed */
                    hs = 0;
                    if (hm >= 0 && io_marked(hm)) {                /* (in any bank) */
                        MEM32(0x0603C64C) = start;          /* shown before: left out */
                        continue;
                    }
                    IO_PENDING = hm;                        /* x003_msg_window marks it */
                } else if (code == ':') {
                    if (hs == 2)
                        hm = io_name_mark(hh);
                    hs = hs == 2 || hs == 3 ? 4 : 0;
                } else if (code == 7 && hs == 4)
                    hs = 5;
                else if (code >= ' ' && hs <= 2) {
                    hh = hh * IO_HASH_MUL + code;
                    hs = 2;
                } else
                    hs = 0;
            }
#endif
            PUT(code);
            continue;
        }
        if (code == 16 || code == 17 || code == 18) {
            if (code == 16)
                a = GS[0x100];
            else if (code == 17)
                a = x003_code() - 1;
            else
                a = x003_arg_take(1);
#if IO_ON
            if (code != 18 && hs == 1 && (u32)a < IO_FIRST_NAME) {   /* (intro_once.h) a coded name: the unit id */
                hm = a;
                hs = 3;
            } else
                hs = 0;
#endif
            if (code == 18 && a > 59) {
                rec = x002_record(a);
                x003_msg_to(MON_NAME_MSG(MON_ID(rec)), w);
                goto put;
            }
            rec = x002_record(a);
            for (i = 0; i <= 14; i++)
                name[i] = rec[i];
        } else if (code == 19) {
            x003_msg_to(x003_arg_take(3) + 0x19F, w);
            goto put;
        } else if (code == 20) {
            x003_msg_to((x003_arg_take(2) & ITEM_ID_MASK) + BANK_ITEM_NAME_MSG, w);
#if TI_NAME_END
            /* a cursed name's end {8, 0xFFFE} (tools/text/item_text.py mode 2) = the colour before its purple: the
             * message's last colour code, else left for x003_print_codes (its entry colour) and the stream (7) */
            for (i = 0; w[i]; i++)
                if (w[i] == 8 && w[i + 1] == 0xFFFE && cur >= 0)
                    w[++i] = cur;
                else if (w[i] == 8 || w[i] == 9 || w[i] == 10 || w[i] == 11 || w[i] == 12 || w[i] == 15)
                    i++;
                else if (w[i] == 14)
                    i += 2;
#endif
            goto put;
        } else if (code == 21) {
            x003_msg_to(bank_spell_msg(x003_arg_take(4) & WIDE_SEL(SPELLS, 127, 0xFFFF)), w);   /* 0x4D2 + spell (banks.h) */
            goto put;
        } else if (code == 22) {
            s = x003_number_str(x003_arg_take(5), 0);
            for (i = 0; i <= 13; i++) {
                w[i] = s[i];
                if (!w[i])
                    break;
            }
            goto put;
        } else if (code == 23) {
            x003_msg_to(x003_arg_take(6) + BANK_PLACE_MSG, w);   /* (banks.h: 0x20A; the PD Standalone 0x20B) */
            goto put;
        } else if (code == 24) {
            x003_msg_to(SPEC_NAME_MSG(x003_arg_take(7)), w);      /* 0x71B + id; past 255 a mark */
            goto put;
        } else if (code == 25) {
            x003_msg_to(x003_arg_take(8) + 0x185, w);
            goto put;
        } else if (code == 26) {
            name[0] = 0;                 /* the original's 2 + 1 + 2 characters (the translation's 2 + 2 + 3:
                                          * docs/TRANSLATION_CHANGES.md, read from the player's disc) */
            x003_name_cat(name, 7, 2);
            x003_name_cat(name, 20, TRV(X003_NAME_CAT_U20));
            x003_name_cat(name, 0, TRV(X003_NAME_CAT_U0));
        } else {
            a = x003_code();
            b = x003_code();
            name[0] = 0;
            x003_name_cat(name, a - 1, b - 1);
        }
        for (i = 0; i <= 14; i++)
            w[i] = name[i];
    put:
        x003_put_codes((s16 *)w);
    }
    PUT(code);
    return start;
}
#undef w
#undef name

/* a string of codes added to the code buffer */
ORIG(0x06039C60) void x003_put_codes(s16 *p)
{
    s32 k;
    while (*p) {
        k = MEM32(0x0603C64C);
        MEM16(TEXT_BUF + k * 2) = *p++;
        MEM32(0x0603C64C) = (u8)(k + 1);
    }
}

/* OPT_WIDESCREEN_2D: an element's corners at 3/4 (x003_wide_corners, after x003_task2); a plain declaration keeps the
 * sections' order */
s32 x003_wide_corners(u8 *cmd, s32 t);

/* the task (priority 0x100, every frame): the three text streams (0x0603C160, 8 words: window, x, y, the code index
 * into TEXT_BUF, a counter, colour, +24, size) typed by their codes (0 the end: the window closed; 1, 2 wait for a
 * button, 1 with the arrow: a tap moves on at once, a held button after 20 calls, at once with TEXT_HOLD_ADVANCE; 3 a new line; 4 sixty frames; 5, 6 up to 15 or 60 frames or a button; 7 the style reset;
 * 8-10 colour, +24, size; 11, 12 the window's turn and scale; 14 x (twice: the second wins; with FIX_TEXT_CODE_14 y); 15 the window's
 * animation; 29 a random mouth; 30 the end, the window left to the next close-all; the rest characters, a few a frame
 * by the text speed *GS+0xFC, each setting the mouth). A stream whose window is opening or closing, or every other
 * frame at speed 0 with no button held, waits (the loop's counter moves on, the stream doesn't: the later streams
 * wait too; with FIX_TEXT_STREAMS_WAIT the next stream goes on). Then the windows freed after closing (+50 = 99), sorted by layer (+22), top and left (a window stacked
 * below another at the same x takes its key) and drawn: each element's sprite command placed by its type (1 a
 * character, shaken by flag 4, spun by 8; 2 an image; 16-19 the edges; 20-23 the corners), unchanged ones (flag
 * 0x8000) only queued again. Story flag 0x10A hides them all. */
#define CORNER(x, y, off)   do { s1st_09BCC(x, y, 0, v); MEM16(cmd + (off)) = v[0]; MEM16(cmd + (off) + 2) = v[1]; } \
                            while (0)
/* (options2a, 27 Nov 2026; options.h OPT_MENU_INSTANT_TEXT) x003_instant_on in x003_cursors' section, which the relink lays
 * out after the functions pinned at 0x06038600-0x06038788: x003_task and the others laid before those pins had 48 bytes
 * left in the all-in-one (OPEN_ISSUES O104), so x003_task only calls it */
#if defined(PLATFORM_PC) || CFG_HAS_INSTANT
static s32 x003_instant_on(s32 code) __attribute__((section(".orig.0x0603A9B0"), noinline, used, no_reorder));
#define CURSORS_ORDER       __attribute__((no_reorder))   /* (x003_cursors first in its section) */
#else
s32 x003_instant_on(s32 code);                           /* (not built: the call is dropped with the switch off) */
#define CURSORS_ORDER
#endif
ORIG(0x060379D8) void x003_task(void)
{
    u8 *wins[12];
    s32 keys[12], v[3];
    u32 *rec;
    u8 *w, *o, *e, *cmd;
    s32 i, j, k, n, go, act, code, nx, fc, depth, dy, ady, mask, f, t, a, b, hw, hh;
    u32 base = MEM32(0x060FFC68);
    depth = s1st_shr(base, MEM8(0x060FFCAC)) + 0x1000;
    s1st_divfx(base, depth);
    MEM32(0x0603B370) = MEM32(0x0603B370) + 1;
    depth += 0x10000;
    rec = (u32 *)0x0603C160;
    for (i = 0; i <= 2; i++) {
        if (!rec[0])
            goto next;
#if OPT_FIX_TEXT_STREAMS_WAIT
        if (MEM16(rec[0] + 52))
            goto next;
        if (!x003_pad() && !GS[0xFC] && (MEM32(0x0603B370) & 1))
            goto next;
#else
        if (MEM16(rec[0] + 52))
            continue;
        if (!x003_pad() && !GS[0xFC] && (MEM32(0x0603B370) & 1))
            continue;
#endif
        if (MEMS16(rec[0] + 34)) {
            x003_anim_step((u8 *)rec[0]);
            goto next;
        }
        x003_style_use((u8 *)rec);
        go = 1;
        act = 0;
        for (;;) {
            code = MEM16(TEXT_BUF + rec[3] * 2);
            if (code == 0) {
                MOUTH = 0;
                act = 1;
                go = 0;
            } else if (code == 1 || code == 2) {
                MOUTH = 0;
                if (code == 1 && !rec[4]) {
                    e = x003_cursor_new(rec[0], 1, 0x4000, 0);
                    x003_cursor_move(e, 0, (s16)(MEMS16(rec[0] + 10) / 2 - 2), 7);
                }
                if (!(MEM16(0x060214AC) & 0xFF8)) {
                    rec[4] = 20;
                    goto next;
                }
                rec[4] = rec[4] + 1;
                if (!OPT(TEXT_HOLD_ADVANCE) && (s32)rec[4] <= 19)   /* (options.h) held: the original's 20 calls a page, or at once */
                    goto next;
                if (OPT(QUIET_TEXT_CLICK) != 1)     /* (options.h) the message window's click left out (1), or the windows' swish (2) */
                    s1st_sound(OPT(QUIET_TEXT_CLICK) ? 0x203 : 0x201);
                rec[4] = 0;
                act = 1;
                go = 0;
            } else if (code == 3) {
                rec[1] = 0;
                rec[2] = rec[2] + 16;
                go = 0;
            } else if (code == 4) {
                if ((s32)rec[4] > 59)
                    rec[4] = 0;
                else {
                    rec[4] = rec[4] + 1;
                    goto next;
                }
            } else if (code == 5 || code == 6) {
                MOUTH = 0;
                if ((s32)rec[4] > (code == 5 ? 14 : 59) || MEM16(0x060214AC))
                    rec[4] = 0;
                else {
                    rec[4] = rec[4] + 1;
                    goto next;
                }
            } else if (code == 7) {
                rec[5] = 7;
                rec[6] = 2;
                rec[7] = 16;
                x003_style_use((u8 *)rec);
            } else if (code == 8) {
                rec[3] = (u8)(rec[3] + 1);
                rec[5] = MEM16(TEXT_BUF + rec[3] * 2);
#if TI_NAME_END
                if (rec[5] == 0xFFFE)       /* a cursed name's end with no colour before it (x003_expand) */
                    rec[5] = 7;
#endif
                x003_style_use((u8 *)rec);
            } else if (code == 9) {
                rec[3] = (u8)(rec[3] + 1);
                rec[6] = MEM16(TEXT_BUF + rec[3] * 2);
                x003_style_use((u8 *)rec);
            } else if (code == 10) {
                rec[3] = (u8)(rec[3] + 1);
                rec[7] = MEM32(0x0603B374 + MEM16(TEXT_BUF + rec[3] * 2) * 4);
                x003_style_use((u8 *)rec);
            } else if (code == 11) {
                rec[3] = (u8)(rec[3] + 1);
                MEM16(rec[0] + 20) = (s32)((u32)MEMS16(TEXT_BUF + rec[3] * 2) << 16) / 36;
                MEM32(0x0603C860) = 4;
            } else if (code == 12) {
                rec[3] = (u8)(rec[3] + 1);
                MEM32(rec[0] + 16) = (s32)((u32)MEMS16(TEXT_BUF + rec[3] * 2) << 16) / 10;
                MEM32(0x0603C860) = 4;
            } else if (code == 14) {
                rec[3] = (u8)(rec[3] + 1);
                rec[1] = MEM16(TEXT_BUF + rec[3] * 2);
                rec[3] = (u8)(rec[3] + 1);
#if OPT_FIX_TEXT_CODE_14
                rec[2] = MEM16(TEXT_BUF + rec[3] * 2);
#else
                rec[1] = MEM16(TEXT_BUF + rec[3] * 2);
#endif
            } else if (code == 15) {
                rec[3] = (u8)(rec[3] + 1);
                MEM16(rec[0] + 34) = MEM16(TEXT_BUF + rec[3] * 2);
                k = MEMS16(rec[0] + 34);
                if (k == 1)
                    MEM16(rec[0] + 46) = 4;
                else if (k == 3)
                    MEM16(rec[0] + 46) = 8;
                else if (k == 4)
                    MEM16(rec[0] + 46) = 6;
                else if (k == 2 || k == 5 || k == 6)
                    MEM16(rec[0] + 46) = 16;
                go = 0;
            } else if (code == 29)
                MOUTH = s1st_random(5) + 1;
            else if (code == 30) {
                MOUTH = 0;
                rec[4] = 0;
                act = 2;
                go = 0;
            } else {
                k = x003_char((u8 *)rec[0], code, rec[1], rec[2]);
                rec[1] = rec[1] + k;
                nx = MEM16(TEXT_BUF + (u8)(rec[3] + 1) * 2);
                if ((u32)(nx - 0xDE) > 1) {
                    if (code == 32)
                        go = 0;
                    fc = GS[0xFC];
                    if (fc != 3 && x003_pad()) {
                        if (!(MEM32(0x0603B480) & 3))
                            go = 0;
                    } else if (fc == 2) {
                        if (MEM32(0x0603B480) & 1)
                            go = 0;
                    } else if (fc <= 1)
                        go = 0;
                    MEM32(0x0603B480) = MEM32(0x0603B480) + 1;
                }
                if (code > 47) {
                    if (code > 255)
                        MOUTH = code % 6;
                    else if (MEMS8(0x0603B358 + code) >= 0)
                        MOUTH = MEMS8(0x0603B358 + code);
                }
            }
            rec[3] = (u8)(rec[3] + 1);
            if (!go && !(CFG_ON(INSTANT_TEXT) && x003_instant_on(code)))   /* (Instant: on to the window's end) */
                break;
        }
        if (act) {
            if (act == 1)
                x003_window_close((u8 *)rec[0]);
            else
                MEM8(rec[0] + 55) = 1;
            for (k = 0; k <= 7; k++)
                rec[k] = 0;
            break;                                          /* the original reuses the loop's counter here */
        }
    next:
        rec += 8;
    }
    for (k = 0, w = (u8 *)WINDOWS; k <= 11; k++, w += 56)
        if (MEM32(w + 4) && MEMS16(w + 50) == 99)
            x003_window_free(w);
    if (x002_flag(0x10A))
        s1st_9D0C(0, 0);
    else {
        s1st_9D0C(0, 4);
        n = 0;
        for (k = 0, w = (u8 *)WINDOWS; k <= 11; k++, w += 56) {
            if (!MEM32(w + 4))
                continue;
            keys[n] = (MEMS16(w + 22) << 24) + ((MEMS16(w + 14) - MEMS16(w + 10) / 2) << 12) + MEMS16(w + 12)
                      - MEMS16(w + 8) / 2;
            for (j = 0; j < n; j++) {
                o = wins[j];
                dy = MEMS16(w + 14) - MEMS16(o + 14);
                if (MEMS16(w + 12) == MEMS16(o + 12)) {
                    ady = dy < 0 ? -dy : dy;
                    if (ady <= (MEMS16(w + 10) + MEMS16(o + 10)) / 2 + 16 && dy > 0)
                        keys[n] = keys[j];
                }
            }
            wins[n] = w;
            n++;
        }
        for (i = n - 2; i >= 0; i--)
            for (j = n - 2; j >= 0; j--)
                if (keys[j + 1] < keys[j]) {
                    t = keys[j + 1];
                    keys[j + 1] = keys[j];
                    keys[j] = t;
                    o = wins[j];
                    wins[j] = wins[j + 1];
                    wins[j + 1] = o;
                }
        s1st_15676();
        s1st_055BC(-160, -120, 0);
        for (k = 0; k < n; k++) {
            if (keys[k] == 0x7FFFFFFF)
                continue;
            mask = 0;
            MEM32(0x0603B630) = 0;
            w = wins[k];
            x003_window_commit(w);
            s1st_15620();
            s1st_055BC(MEMS16(w + 12), MEMS16(w + 14), 0);
            s1st_156F0(MEM32(w + 16), MEM32(w + 16), MEM32(w + 16));
            s1st_09B54(MEMS16(w + 20));
            s1st_055BC(-MEMS16(w + 8) / 2, -MEMS16(w + 10) / 2, 0);
            if (!MEM32(0x0603B630) && !MEMS16(w + 34))
                mask = 0x8000;
            for (e = (u8 *)MEM32(w); e; e = (u8 *)MEM32(e)) {
                cmd = e + 16;
                f = MEM16(e + 46);
                if (!(f & mask)) {
                    if (!(f & 0x400C))
                        MEM16(e + 46) = f | 0x8000;
                    s1st_15620();
                    t = MEMS16(e + 4);
                    if (t == 1) {
                        s1st_055BC(MEMS16(e + 8), MEMS16(e + 10), 0);
                        s1st_156F0(MEM32(e + 12), MEM32(e + 12), MEM32(e + 12));
                        if (MEM16(cmd + 30) & 4) {
                            a = s1st_rand16();
                            b = s1st_rand16();
                            dy = a % 3 - b % 3;
                            a = s1st_rand16();
                            b = s1st_rand16();
                            s1st_055BC(a % 3 - b % 3, dy, 0);
                        }
                        if (MEM16(cmd + 30) & 8)
                            s1st_09ADC((s16)(MEM32(0x0603B370) << 10));
                        CORNER(-5, -6, 12);
                        CORNER(10, -6, 16);
                        CORNER(10, 7, 20);
                        CORNER(-5, 7, 24);
                    } else if (t == 2) {
                        s1st_055BC(MEMS16(e + 8), MEMS16(e + 10), 0);
                        s1st_156F0(MEM32(e + 12), MEM32(e + 12), MEM32(e + 12));
                        f = MEM16(cmd + 10);
                        hw = (f >> 8) * 4;
                        hh = (f & 0xFF) >> 1;
                        CORNER(-hw, -hh, 12);
                        CORNER(hw - 1, -hh, 16);
                        CORNER(hw - 1, hh - 1, 20);
                        CORNER(-hw, hh - 1, 24);
                    } else if (t == 16) {
                        a = MEMS16(w + 8);
                        CORNER(-1, -8, 12);
                        CORNER(a, -8, 16);
                        CORNER(a, -1, 20);
                        CORNER(-1, -1, 24);
                    } else if (t == 17) {
                        a = MEMS16(w + 8);
                        b = MEMS16(w + 10);
                        CORNER(-1, b, 12);
                        CORNER(a, b, 16);
                        CORNER(a, b + 7, 20);
                        CORNER(-1, b + 7, 24);
                    } else if (t == 18) {
                        b = MEMS16(w + 10);
                        CORNER(-8, -1, 12);
                        CORNER(-1, -1, 16);
                        CORNER(-1, b, 20);
                        CORNER(-8, b, 24);
                    } else if (t == 19) {
                        a = MEMS16(w + 8);
                        b = MEMS16(w + 10);
                        CORNER(a, -1, 12);
                        CORNER(a + 7, -1, 16);
                        CORNER(a + 7, b, 20);
                        CORNER(a, b, 24);
                    } else if (t >= 20 && t <= 23) {
                        if (t == 20)
                            s1st_055BC(-4, -4, 0);
                        else if (t == 21)
                            s1st_055BC(MEMS16(w + 8) + 4, -4, 0);
                        else if (t == 22)
                            s1st_055BC(MEMS16(w + 8) + 4, MEMS16(w + 10) + 4, 0);
                        else
                            s1st_055BC(-4, MEMS16(w + 10) + 4, 0);
                        x003_sprite_corners(e, cmd);
                    }
                    (void)(WIDE_2D_ON && x003_wide_corners(cmd, t));   /* widescreen C: the corners just made (an && */
                                                                       /* folded away: an if moved the switch-off code) */
                    s1st_15650();
                }
                s1st_171C4(cmd, depth);
            }
            s1st_15650();
        }
        x003_cursors();
        s1st_15650();
    }
    for (k = 0, w = (u8 *)WINDOWS; k <= 11; k++, w += 56)
        if (MEM32(w + 4) && MEMS16(w + 34) == -1)
            MEM16(w + 34) = 0;
    s1st_14720();
}

#if OPT_FIRST_PERSON || OPT_FIRST_PERSON_VIEW
/* OPT_FIRST_PERSON (X006's first person; here in the dead tail of x003_task's slot, as X006's tails have no room left in the
 * Definitive build), after the polygon map each frame (x006_frame; also for a map drawing its blocks by its own hook 1, as S3's
 * Flagship Deck does): what is above the horizon in first person (camera mode GS +0x11E = 3), on the back screen, one colour a
 * line (240 words in 1ST's back-colour slot 0x25E59E00, the table address with its per-line bit in SGL's copy of VDP2 register
 * 0xAC, 0x060FFD6C, and in the register), by the battle's kind (X006's x006_fp_ceiling): indoors its ceiling over a dim vault, dark
 * grey at the top (7 of 31) to black at line 127 and below; a day sky deep blue at the top to pale at line 127; a night sky the
 * day's at half each channel, dark navy to a slate horizon (a map's scrolling plane, header byte 0 bit 3, is a ground: the
 * sea, Garzel's mist, drawn below the horizon over the back screen). The table is written when its first word isn't the
 * wanted one. Out of first person a table of ours is put back as 1ST left it (0x0600DED0: one colour, the slot's first word
 * black; its other words zero, as the display's set-up cleared them). OPT_FIRST_PERSON_VIEW (FP2, round 89): the day sky while the
 * field's first person is in force (FPV_ACTIVE; indoors it never is, FP1), from x006_frame too */
static inline __attribute__((always_inline)) void x003_sky_set(s32 k)
{
    volatile u16 *t = (u16 *)0x25E59E00;
    s32 i, c, v;
    u32 want, now = MEM32(0x060FFD6C);
#if OPT_FIRST_PERSON_VIEW
    if (k < 0 && MEM8(FPV_ACTIVE))      /* the field's first person (FP2): the day sky (the field has no battle kind); FP8: the night sky on the night list */
        k = MEM8(FPV_ACTIVE) & FPV_NIGHT ? 2 : 0;
#endif
    want = k < 0 ? 0x12F2CF00 : 0x92F2CF00;
    for (i = 0; i < 240; i++) {
        c = i < 128 ? i : 127;
        v = k == 1 ? ((127 - c) >> 4) * (1 << 10 | 1 << 5 | 1) : (20 << 10 | 8 << 5 | 4) + ((c >> 4) << 10) + ((c >> 3) << 5) + (c >> 3);
        if (k == 2)
            v = v >> 1 & (15 << 10 | 15 << 5 | 15);
        if (k < 0)
            v = 0;
        if (!i && (k < 0 ? now != 0x92F2CF00 : now == want && t[0] == v))
            return;
        t[i] = (u16)v;
    }
    MEM32(0x060FFD6C) = want;
    MEM32(0x25F800AC) = want;           /* (registers 0xAC, 0xAE in one write, as SGL's DMA of its copy writes them) */
}
#endif

#if OPT_FIRST_PERSON
HELPER(0x06038740)
ORIG(0x06038740) void x003_fp_sky(void)
{
    x003_sky_set(x006_fp_ceiling((u8 *)MEM32(0x0602A054)));
}
#endif

#if OPT_FIRST_PERSON_VIEW && !OPT_FIRST_PERSON
/* FIRST_PERSON_VIEW alone (FP2): the same with no battle kind, the day sky while the field's first person is in force. Here,
 * after EXTENDED_SPECIALS' x003_spec_in_list (0x06038710, 120 bytes: the relink keeps it whole at its pin, over 0x06038740), in
 * the room x003_fp_kind takes with FIRST_PERSON */
HELPER(0x06038788)
ORIG(0x06038788) void x003_fpv_sky(void)
{
    x003_sky_set(-1);
}
#endif

#if OPT_FIRST_PERSON
/* OPT_FIRST_PERSON (X006's first-person sky): a battle's kind by its id (GS +0x18), 0 a day sky, 1 indoors, 2 a night sky
 * (data/first_person_indoor.csv, data/first_person_night.csv -> first_person.h). Here, in the dead tail of x003_task's slot
 * (X003 is resident wherever X006 runs), as X006's tails have no room left in the Definitive build */
HELPER(0x0603882C)
ORIG(0x0603882C) s32 x003_fp_kind(s32 battle)
{
    return fp_kind(battle);
}
#endif

#if OPT_EXTENDED_SPECIALS
/* OPT_EXTENDED_SPECIALS (docs/EXTENDED_SPECIALS.md): the two readers of the specials past 255 that X013 calls (registry_specials.h
 * SPEC_FULL, SPEC_ROW), here in the dead tail of x003_task's slot, before FIRST_PERSON's helpers: X013's tails have no room left
 * with every switch, and X003 is resident wherever X013 runs. The full special k of a unit's record (k = 0-11 the record's twelve,
 * 12 the weapon's): a monster's first four with their high bits from +0x7F, a character's class specials with theirs from the
 * specials block (the character's, data), a character's weapon special with +0x7F bits 0-1 */
HELPER(0x06038600)
__attribute__((noinline, noclone))
ORIG(0x06038600) s32 x003_spec_full(s32 unit, const u8 *r, s32 k)
{
    return spec_full(unit, r, k);
}

/* a special's row of table A: X013's own (0x06086D18) below 256, the specials block's past 255 (4 zero bytes without one) */
HELPER(0x06038690)
__attribute__((noinline, noclone))
ORIG(0x06038690) const s8 *x003_spec_row(s32 id)
{
    return spec_row(id);
}

/* phase 4: the effect code of a special past 255 (x013_special_fx calls it for those): the block row's descriptor | 0x8000,
 * -1 for none (no row, or 0xFFFF) */
HELPER(0x060386D0)
__attribute__((noinline, noclone))
ORIG(0x060386D0) s32 x003_spec_fx(u32 id)
{
    return spec_fx(id);
}

/* phase 4: whether a special is on one of X013's 16 status lists (x013_in_list jumps here): the list's bytes below 256, the
 * specials block row's status flags past 255. Its 120 bytes are more than the 48 left here before FIRST_PERSON's helpers
 * (0x06038740): with that switch hybrid.py --pack places them in a free part and leaves a jump at this address */
HELPER(0x06038710)
__attribute__((noinline, noclone))
ORIG(0x06038710) s32 x003_spec_in_list(s32 id, const u8 *list)
{
    return spec_in_list(id, list);
}
#endif

#if OPT_EXTENDED_SPELLS
/* OPT_EXTENDED_SPELLS (docs/EXTENDED_SPELLS.md, phase 4): the extra row of a spell past 73, read for X013's, X012's and X008's id-keyed sites
 * (registry_spells.h SPX_*: behaves as, animation spell and level, split flag, after-hit status; spell_x's f codes). Here, in the dead tail
 * of x003_task's slot after FIRST_PERSON's helpers, as X013's tails have no room for a body at every site and X003 is resident wherever the
 * three modules run */
HELPER(0x06038850)
__attribute__((noinline, noclone))
ORIG(0x06038850) s32 x003_spell_x(s32 id, s32 f)
{
#if OPT_CART_CODE && !defined(PLATFORM_PC)
    /* (x03r, 10 Dec 2026) the body is the cartridge code block's cart_spell_x (the Extended Spells need the cartridge): this is a hook, 164 bytes less */
    return CART_CALL(cart_spell_x, s32, (s32, s32))(id, f);
#else
    return spell_x(id, f);
#endif
}

/* phase 5: the menu icon table (registry_spells.h SPELL_ICON_TAB): the block's 128 entries, or the module's own table the caller passes */
HELPER(0x06038898)
__attribute__((noinline, noclone))
ORIG(0x06038898) const u32 *x003_spell_icons(const u32 *game)
{
#if OPT_CART_CODE && !defined(PLATFORM_PC)
    return CART_CALL(cart_spell_icons, const u32 *, (const u32 *))(game);       /* (x03r: the cartridge code block's cart_spell_icons) */
#else
    return spell_icon_table(game);
#endif
}
#endif

/* export 31: a message decoded (the second decoder) into a buffer of codes, 0-ended; codes 8-12 and 15 keep their
 * next code - 1, 14 two */
ORIG(0x06039C94) void x003_msg_to(s32 msg, u16 *buf)
{
    s32 c;
    x003_open2(msg);
    while ((c = x003_code2()) != 0) {
        *buf++ = c;
        if ((c >= 8 && c <= 12) || c == 14 || c == 15) {
            if (c == 14)
                *buf++ = x003_code2() - 1;
            *buf++ = x003_code2() - 1;
        }
    }
    *buf = 0;
}

/* export 29: a message's width as laid out */
ORIG(0x06039D0C) s32 x003_msg_width(s32 msg)
{
    s32 wh[2];
    x003_open(msg);
    MEM32(0x0603C64C) = 0;
    x003_measure(x003_expand(), &wh[0], &wh[1]);
    return wh[0];
}

/* export 30: a message's size (*w, *h) at the window scale it sets, its arguments kept for the message itself */
ORIG(0x06039D44) void x003_msg_size(s32 msg, s32 *w, s32 *h)
{
    u32 v[8];
    u8 t[8];
    s32 i;
    for (i = 0; i <= 7; i++) {
        v[i] = MEM32(0x0603C620 + i * 4);
        t[i] = MEM8(0x0603C658 + i);
    }
    x003_open(msg);
    MEM32(0x0603C64C) = 0;
    x003_measure(x003_expand(), w, h);
    *w = *w * MEMS32(0x0603C618) / 0x10000;
    *h = *h * MEMS32(0x0603C618) / 0x10000;
    for (i = 0; i <= 7; i++) {
        MEM32(0x0603C620 + i * 4) = v[i];
        MEM8(0x0603C658 + i) = t[i];
    }
}

/* export 14: a message in windows sized to its text (flags: bit 0 wait until each is typed, bit 7 (x, y) the top left
 * corner, else the centre, kept on screen; bits 8-11 the window's kind), one window per part (the parts split by a
 * wait code), the typing given to a text stream; the arguments cleared at the end. (OPT_INTRO_ONCE) the name heading a
 * part keeps is marked shown (intro_once.h: only here, not when X022 measures the message first). The PC's widescreen (W3 (3),
 * widescreen.h WIDE_DLG_DX): each window, placed and kept on the 4:3 screen as here, then moved out by the pad towards the
 * nearer edge (a dialogue's window keeps its distance from that edge): placed by its top-left corner (the keepers), by the
 * x given; placed by its centre, by its centre after the clamp, and not at all within 8 dots of 160 (v2, WIDE_DLG_MSG_DX:
 * the centred messages and a line without a portrait in the middle stay); a speaker's window that X022 gives a move
 * (WIDE_DLG_GO in FLAGS, v3), by that move: it goes with its portrait */
ORIG(0x06039E04) void x003_msg_window(s32 msg, s32 x, s32 y, s32 flags)
{
    s32 wh[2], kind = (flags & 0xF00) >> 8, topleft = flags & 0x80, wait = flags & 1, idx, s, hw, hh, cx, cy;
    u8 *win;
    u32 *rec;
#ifdef PLATFORM_PC
    s32 wdx = topleft ? WIDE_DLG_DX(x) : WIDE_DLG_GO_OF(flags);   /* (W3 (3), the PC) placed by the top-left corner: the x
                                                   given, every part; v3: X022's move, with the speaker's portrait */
    s32 wgo = topleft || WIDE_DLG_GOES(flags);
#endif
    x003_open(msg);
    for (;;) {
        idx = x003_expand();
        if (!MEM16(TEXT_BUF + idx * 2))
            break;
#if IO_ON
        if (OPT(INTRO_ONCE) && (s32)IO_PENDING >= 0) {     /* (intro_once.h) a heading shown: marked */
            x002_flag_set(IO_FLAG_BASE + IO_PENDING);
            IO_PENDING = IO_NONE;
        }
#endif
        x003_measure(idx, &wh[0], &wh[1]);
        wh[0] = (wh[0] + 1) & 0x7FFF;
        s = MEM32(0x0603C618);
        hw = wh[0] * s / 0x20000;
        hh = wh[1] * s / 0x20000;
        if (topleft) {
            x += hw;
            y += hh;
        }
        cx = x;
        if (cx + hw > 312)
            cx = 312 - hw;
        if (cx - hw <= 7)
            cx = hw + 8;
        cy = y;
        if (cy + hh > 232)
            cy = 232 - hh;
        if (cy - hh <= 7)
            cy = hh + 8;
#ifdef PLATFORM_PC
        cx += wgo ? wdx : WIDE_DLG_MSG_DX(cx);  /* (W3 (3)) placed on the 4:3 screen as the original, then out by the pad;
                                                   by its centre: that centre's side, the middle zone stays (v2); with a
                                                   portrait: the pair's move (v3) */
#endif
        win = x003_window_open(cx, cy, wh[0], wh[1], kind);
        if (win && (rec = x003_style_new((u32)win, idx, 0, 0)) != 0 && wait && rec[0])
            do
                s1st_frame_wait(1);
            while (rec[0]);
        if (!MEM32(0x0603B6D8))
            break;
        s1st_frame_wait(2);
    }
    x003_args_clear();
}

/* the second task (priority 0, every frame): the shading behind the windows, a span a screen line (0x0603B6F0,
 * 240 x {start, end} in half pixels) copied to VDP2 0x25E57C00 the frame after it's rebuilt; each window's open and
 * close count (+52) stepped (at 0 a closed one is marked +50 = 99 for freeing); the spans rebuilt when a window
 * moved (*0x0603C860 1, or 2 unless *0x060FFC13): each window without a kind, at its open or close stage's size, its
 * rectangle (turned: its four projected corners, the edges between them) merged in, the top and bottom lines 2 half
 * pixels in from the ends. The cursor's colour cycles (0x0603B484, 32 words). The PC's widescreen (W1, widescreen.h): a
 * span is held to -2 pad .. 640 + 2 pad (s16, half pixels from the 4:3 screen's left edge), so a corner box moved out by
 * the pad keeps its shading; the renderer reads the table so */
ORIG(0x06039F7C) void x003_task2(void)
{
    s32 pt[12];
    u8 *w;
    u16 *p;
    s32 k, a, b, t, d, r, hw, hh, x0, x1, y0, y1, line, xl, xr, q;
    if (MEM32(0x0603B4C4)) {
        s1st_CB1C(0xA5E57C00);
        s1st_CB28(0, 3);
        s1st_dma_copy(0x25E57C00, 0x0603B6F0, 0x3C0);
        MEM32(0x0603B4C4) = 0;
    }
    for (k = 0, w = (u8 *)WINDOWS; k <= 11; k++, w += 56)
        if (MEM32(w + 4) && MEMS16(w + 52)) {
            MEM16(w + 52) = MEM16(w + 52) - 1;
            MEM32(0x0603C860) = 1;
            if (!MEM16(w + 52) && !MEM16(w + 50))
                MEM16(w + 50) = 99;
        }
    k = MEM32(0x0603C860);
    if (k != 1 && (k != 2 || MEM8(0x060FFC13)))
        goto tail;
    MEM32(0x0603C860) = 0;
    s1st_15620();
    for (k = 0; k <= 0xEF; k++)
        MEM32(0x0603B6F0 + k * 4) = ((u32)(0x2F0 + 2 * WIDE_PAD) << 16) | (u16)WIDE_SPAN_MIN;   /* none: the start past the end
                                                    (752, the end 0; the PC: 752 + 2 pad, the end -2 pad (W3 (3): a window wholly
                                                    left of the 4:3 edge, a portrait moved out, keeps its own end, not 0)) */
    for (k = 0, w = (u8 *)WINDOWS; k <= 11; k++, w += 56) {
        if (!MEM32(w + 4) || w[54] || MEMS16(w + 50) == 99)
            continue;
        a = MEMS16(w + 48);
        b = MEMS16(w + 50);
        t = MEMS16(w + 52);
        d = b - a;
        if (d < 0)
            d = a - b;
        if (t > d)
            r = d;
        else if (t - a >= 0)
            r = d - (t - a);
        else
            r = d - (a - t);
        hw = s1st_div((MEMS16(w + 8) + 4) * r, d) / 2;
        hh = s1st_div((MEMS16(w + 10) + 4) * r, d) / 2;
        s1st_15676();
        s1st_055BC(MEMS16(w + 12), MEMS16(w + 14), 0);
        s1st_156F0(MEM32(w + 40), MEM32(w + 40), MEM32(w + 40));
        s1st_09B54(MEMS16(w + 44));
        if (!(MEM16(w + 44) & 0x3FFF)) {
            s1st_09BCC(-hw, -hh, 0, pt);
            s1st_09BCC(hw - 1, hh, 0, pt + 3);
            if (WIDE_2D_ON) {                               /* widescreen C: screen x at 3/4 about the centre, as */
                pt[0] = WIDE_2D_SCREEN_X(pt[0]);            /* x003_task's frames */
                pt[3] = WIDE_2D_SCREEN_X(pt[3]);
            }
            x0 = pt[0] + WIDE_DX;                          /* OPT_WIDESCREEN_352: + 16, the 2D re-centred */
            y0 = pt[1];
            y1 = pt[4];
            x1 = pt[3] + WIDE_DX;
            if (y0 > y1) {
                t = y0;
                y0 = y1;
                y1 = t;
            }
            if (x0 > x1) {
                t = x0;
                x0 = x1;
                x1 = t;
            }
            x0 *= 2;
            x1 *= 2;
            if (y0 < 0)
                y0 = 0;
            if (y0 > 240)
                y0 = 240;
            if (y1 < 0)
                y1 = 0;
            if (y1 > 240)
                y1 = 240;
            if (x0 < WIDE_SPAN_MIN)                         /* 0; the PC -2 pad (its corner boxes, W1) */
                x0 = WIDE_SPAN_MIN;
            if (x0 > WIDE_SPAN_MAX)                         /* 640; OPT_WIDESCREEN_352 704; the PC 640 + 2 pad */
                x0 = WIDE_SPAN_MAX;
            if (x1 < WIDE_SPAN_MIN)
                x1 = WIDE_SPAN_MIN;
            if (x1 > WIDE_SPAN_MAX)
                x1 = WIDE_SPAN_MAX;
            p = (u16 *)(0x0603B6F4 + y0 * 4);
            for (line = y0 + 1; line < y1 - 1; line++, p += 2) {
                if ((s16)p[0] > x0)
                    p[0] = x0;
                if ((s16)p[1] < x1)
                    p[1] = x1;
            }
            x0 += 2;
            x1 -= 2;
            p = (u16 *)(0x0603B6F0 + y0 * 4);
            if ((s16)p[0] > x0)
                p[0] = x0;
            if ((s16)p[1] < x1)
                p[1] = x1;
            p = (u16 *)(0x0603B6EC + y1 * 4);
            if ((s16)p[0] > x0)
                p[0] = x0;
            if ((s16)p[1] < x1)
                p[1] = x1;
        } else {
            q = MEMS16(w + 44) & 0xC000;
            q = q == 0 ? 0 : q == 0x4000 ? 1 : q == 0x8000 ? 2 : 3;
            s1st_09BCC(-hw, -hh, 0, pt + q * 3);
            s1st_09BCC(hw - 1, -hh, 0, pt + ((q + 1) & 3) * 3);
            s1st_09BCC(hw - 1, hh, 0, pt + ((q + 2) & 3) * 3);
            s1st_09BCC(-hw, hh, 0, pt + ((q + 3) & 3) * 3);
            if (WIDE_2D_ON)                                 /* widescreen C: the four corners' screen x at 3/4 */
                for (q = 0; q < 12; q += 3)
                    pt[q] = WIDE_2D_SCREEN_X(pt[q]);
            y0 = pt[1];
            if (y0 < 0)
                y0 = 0;
            if (y0 > 240)
                y0 = 240;
            y1 = pt[7];
            if (y1 < 0)
                y1 = 0;
            if (y1 > 240)
                y1 = 240;
            p = (u16 *)(0x0603B6F0 + y0 * 4);
            for (line = y0; line < y1; line++, p += 2) {
                if (line < pt[10])
                    xl = pt[0] - s1st_div((pt[0] - pt[9]) * (line - pt[1]), pt[10] - pt[1]);
                else
                    xl = pt[9] + s1st_div((pt[6] - pt[9]) * (line - pt[10]), pt[7] - pt[10]);
                xl = (xl + WIDE_DX) * 2;                    /* OPT_WIDESCREEN_352: + 16 */
                if (line < pt[4])
                    xr = pt[0] + s1st_div((pt[3] - pt[0]) * (line - pt[1]), pt[4] - pt[1]);
                else
                    xr = pt[3] - s1st_div((pt[3] - pt[6]) * (line - pt[4]), pt[7] - pt[4]);
                xr = (xr + WIDE_DX) * 2;
                if (xl < WIDE_SPAN_MIN)
                    xl = WIDE_SPAN_MIN;
                if (xl > WIDE_SPAN_MAX)
                    xl = WIDE_SPAN_MAX;
                if (xr < WIDE_SPAN_MIN)
                    xr = WIDE_SPAN_MIN;
                if (xr > WIDE_SPAN_MAX)
                    xr = WIDE_SPAN_MAX;
                if ((s16)p[0] > xl)
                    p[0] = xl;
                if ((s16)p[1] < xr)
                    p[1] = xr;
            }
        }
        s1st_15650();
    }
    MEM32(0x0603B4C4) = 1;
    s1st_15650();
tail:
    k = MEM32(0x0603BAB0);
    MEM32(0x0603BAB0) = k + 1;
    MEM16(0x25F0002E) = MEM16(0x0603B484 + (k & 31) * 2);
}

#if OPT_WIDESCREEN_2D && !OPT_WIDESCREEN_352
/* OPT_WIDESCREEN_2D (widescreen.h): the four corners x003_task has just made for an element (types 1, 2, 16-23; type 3 is
 * queued as it stands), x at 3/4; returns 0. In the dead tail of x003_task2's slot (its C 1,220 of 1,336 bytes with the
 * switch): inlined in x003_task (+68 bytes) it pushed x003_char past the helpers pinned at 0x06038600 in the relinked
 * engine (the original's order then leaves 2,400 bytes unused and X003 no longer fits). Not with OPT_WIDESCREEN_352
 * (WIDE_2D_ON is 0 there: the 2D is re-centred, not narrowed) */
HELPER(0x0603A450)
__attribute__((noinline, noclone))
ORIG(0x0603A450) s32 x003_wide_corners(u8 *cmd, s32 t)
{
    s32 j;
    if (t == 1 || t == 2 || (t >= 16 && t <= 23))
        for (j = 12; j <= 24; j += 4)
            MEM16(cmd + j) = WIDE_2D_X(MEMS16(cmd + j));
    return 0;
}
#endif

/* the 3D hand (the polygon list 0x0603B5C4) at the screen point (x, y), turned by a, tilted by the frame clock
 * *0x060214CC, scale s */
ORIG(0x0603A4B4) void x003_hand(s32 x, s32 y, s32 a, s32 z, s32 s)
{
    s32 depth = s1st_shr(MEM32(0x060FFC68), MEM8(0x060FFCAC)) + 0x1000, r, tilt;
    a = (s16)a;
    s = (s32)((u32)(s << 8) >> 1) << 8;
    tilt = (s16)(MEM32(0x060214CC) << 10);
    s1st_15676();
    r = s1st_shr(0x10000, MEM8(0x060FFCAC));
    s1st_156F0(r, r, 0x10000);
    s1st_055BC((x - 160) << 16, (y - 120) << 16, depth);
    s1st_09B54((s16)(0x8000 - a));
    s1st_09A64(tilt);
    s1st_156F0(s, s, s);
    s1st_15740(0x0603B5C4);
    s1st_15650();
}

/* the hand at scale 8 (no caller found) */
ORIG(0x0603A594) void x003_hand8(s32 x, s32 y, s32 a, s32 z)
{
    x003_hand(x, y, (s16)a, z, 8);
}

/* a box: a dark half-transparent polygon (x0, y0)-(x1, y1) behind, its outline in a colour as two polylines */
ORIG(0x0603A5AC) void x003_box(s32 x0, s32 y0, s32 x1, s32 y1, s32 colour)
{
    u16 c[16];
    s32 depth = s1st_shr(MEM32(0x060FFC68), MEM8(0x060FFCAC)) + 0x1000;
    c[1] = 0;
    c[4] = 0;
    c[5] = 0;
    c[14] = 0;
    c[15] = 0;
    x0 -= 160;
    x1 -= 160;
    y0 -= 120;
    y1 -= 120;
    c[6] = x0;
    c[7] = y0;
    c[8] = x1;
    c[9] = y0;
    c[10] = x1;
    c[11] = y1;
    c[12] = x0;
    c[13] = y1;
    c[0] = 4;
    c[3] = 0xF39C;
    c[2] = 0xEB;
    s1st_05544(c, depth + 0x20000);
    c[0] = 5;
    c[2] = 0xE8;
    c[3] = 0x2000 | colour;
    c[6] = x0 - 1;
    c[7] = y0;
    c[8] = x1 + 1;
    c[9] = y0;
    c[10] = x1 + 1;
    c[11] = y1;
    c[12] = x0 - 1;
    c[13] = y1;
    s1st_05544(c, depth);
    c[6] = x0;
    c[7] = y0 - 1;
    c[8] = x1;
    c[9] = y0 - 1;
    c[10] = x1;
    c[11] = y1 + 1;
    c[12] = x0;
    c[13] = y1 + 1;
    s1st_05544(c, depth);
}

/* a line as a flat polygon from (x0, y) to (x1, y) (no caller found) */
ORIG(0x0603A790) void x003_line(s32 x0, s32 y, s32 x1, s32 colour)
{
    u16 c[16];
    s32 depth = s1st_shr(MEM32(0x060FFC68), MEM8(0x060FFCAC)) + 0x1000;
    c[0] = 4;
    c[1] = 0;
    c[2] = 0xE0;
    c[3] = colour | 0x4000;
    c[4] = 0;
    c[5] = 0;
    c[14] = 0;
    c[15] = 0;
    x0 -= 160;
    y -= 120;
    x1 -= 160;
    c[6] = x0;
    c[7] = y;
    c[8] = x1;
    c[9] = y;
    c[10] = x1;
    c[11] = y;
    c[12] = x0;
    c[13] = y;
    s1st_05544(c, depth);
}

/* export 32: a cursor of a window (4 x 32 bytes at 0x0603C870): kind 0 a box a x b, 1 the hand turned by a; not yet
 * placed (+20 = -1). 0: none free */
ORIG(0x0603A854) u8 *x003_cursor_new(u32 win, s32 kind, s32 a, s32 b)
{
    u8 *r = 0, *p = (u8 *)0x0603C870;
    s32 i;
    kind = (s16)kind;
    a = (s16)a;
    b = (s16)b;
    for (i = 0; i <= 3; i++, p += 32)
        if (!MEM32(p)) {
            r = p;
            break;
        }
    if (!r)
        return 0;
    MEM32(r) = win;
    MEM16(r + 26) = kind;
    if (kind == 0) {
        MEM16(r + 16) = a;
        MEM16(r + 18) = b;
        MEM16(r + 20) = -1;
        MEM16(r + 22) = 0;
        MEM16(r + 28) = 0;
    } else if (kind == 1) {
        MEM16(r + 16) = 0;
        MEM16(r + 18) = 0;
        MEM16(r + 20) = -1;
        MEM16(r + 22) = 0;
        MEM16(r + 28) = a;
    }
    return r;
}

/* export 33: a cursor moved to (x, y) in its window (the first time at once, then in 3 steps), its colour or scale z */
ORIG(0x0603A8EC) void x003_cursor_move(u8 *r, s32 x, s32 y, s32 z)
{
    x = (s16)x;
    y = (s16)y;
    z = (s16)z;
    if (!r)
        return;
    if (MEMS16(r + 20) == -1) {
        MEM16(r + 12) = x;
        MEM16(r + 14) = y;
        MEM16(r + 4) = x;
        MEM16(r + 6) = y;
        MEM16(r + 20) = 0;
    } else {
        MEM16(r + 12) = MEM16(r + 8);
        MEM16(r + 14) = MEM16(r + 10);
        MEM16(r + 20) = 3;
    }
    MEM16(r + 22) = 15;
    MEM16(r + 8) = x;
    MEM16(r + 10) = y;
    MEM16(r + 24) = z;
}

/* export 34: a cursor removed */
ORIG(0x0603A958) void x003_cursor_free(u8 *r)
{
    s32 i;
    if (!r)
        return;
    for (i = 0; i <= 7; i++)
        MEM32(r + i * 4) = 0;
}

/* a window's cursors removed */
ORIG(0x0603A970) void x003_cursors_free(u8 *win)
{
    u8 *p = (u8 *)0x0603C870;
    s32 i;
    for (i = 0; i <= 3; i++, p += 32)
        if (MEM32(p) == (u32)win)
            x003_cursor_free(p);
}

/* the cursors stepped and drawn: a closed window's removed; a move eased (0x0603B5F8, eighths); the pulse (+22,
 * 10..0, 0x0603B5D8) sizing the box or the hand */
ORIG(0x0603A9B0) CURSORS_ORDER void x003_cursors(void)
{
    u8 *p = (u8 *)0x0603C870, *w;
    s16 k;
    s32 t, m, f, cx, cy, left, top, d, x, y;
    MEM16(0x0603B600) = MEM16(0x0603B600) - 0x400;
    for (k = 0; k <= 3; k++, p += 32) {
        w = (u8 *)MEM32(p);
        if (!w)
            continue;
        if (!MEM32(w + 4)) {
            x003_cursor_free(p);
            continue;
        }
        t = MEMS16(p + 20);
        if (t == -1)
            continue;
        if (t) {
            MEM16(p + 20) = t - 1;
            m = MEMS16(0x0603B5F8 + (s16)(t - 1) * 2);
            MEM16(p + 4) = (MEMS16(p + 8) - MEMS16(p + 12)) * m / 8 + MEMS16(p + 12);
            MEM16(p + 6) = (MEMS16(p + 10) - MEMS16(p + 14)) * m / 8 + MEMS16(p + 14);
        }
        MEM16(p + 22) = MEM16(p + 22) - 1;
        if (MEMS16(p + 22) < 0)
            MEM16(p + 22) = 10;
        f = MEMS16(0x0603B5D8 + MEMS16(p + 22) * 2);
        cx = MEMS16(w + 12);
        cy = MEMS16(w + 14);
        left = cx - MEMS16(w + 8) / 2;
        top = cy - MEMS16(w + 10) / 2;
        if (MEMS16(p + 26) == 0) {
            d = (s16)(f - 9);
            x = MEMS16(p + 4) + left;
            y = MEMS16(p + 6) + top;
            x003_box((s16)(x - d), (s16)(y - d), (s16)(MEMS16(p + 16) + x + d - 1),
                     (s16)(MEMS16(p + 18) + y + d - 1), MEMS16(p + 24));
        } else if (MEMS16(p + 26) == 1)
            x003_hand((s16)(MEMS16(p + 4) + cx), (s16)(MEMS16(p + 6) + cy), MEMS16(p + 28), MEMS16(p + 24), f);
    }
}

#if defined(PLATFORM_PC) || CFG_HAS_INSTANT
/* (options2a; OPT_MENU_INSTANT_TEXT) whether a stream typing with Message Speed's Instant (GS +0xFC 4) goes on in this frame
 * where it would stop: after a character, a space (32) or a new line (3); not at a window's end (codes 0, 30) or its
 * animation (15). (28 Nov 2026, textbug) Nor after a wait for a button (1, 2) has been answered: the task has set the window
 * to close (act 1), and going on read the codes past the message's end, stale buffer words typed as 14-wide kanji
 * until a 0 came (hundreds of glyphs, the pool of 255 elements used up and the text typed again round the 256-code
 * ring: Gabriel's room, the Fey dialogue, Message Speed Instant, A at the page's end) */
static s32 x003_instant_on(s32 code)
{
    return CFG_ON(INSTANT_TEXT) && GS[0xFC] == 4 && (u32)code > 2 && code != 30 && code != 15;   /* (not 0, 1, 2) */
}
#endif

/* a glyph's 13 rows of bits as fill-colour pixels, a byte each, 16 a row */
ORIG(0x0603ABC4) void x003_expand1(u8 *buf, u16 *g)
{
    s32 row;
    u8 fill = MEM8(0x0603C650);
    u32 v;
    u8 *p;
    for (row = 13; row; row--, buf += 16) {
        v = (u32)*g++ << 16;
        for (p = buf; v; v <<= 1, p++)
            if (v & 0x80000000)
                *p = fill;
    }
}

/* export 36: the window palette counted as not dimmed */
ORIG(0x0603ABF0) void x003_undim_reset(void)
{
    MEM32(0x0603B604) = 0;
}

/* export 37: the window palette dimmed (kept at 0x0603BAB4, half at 0x0603BCB4 to colour RAM) once; the cursor's
 * colour 1 */
ORIG(0x0603ABFC) void x003_dim(void)
{
    u32 v;
    s32 i;
    if (!MEM32(0x0603B604)) {
        for (i = 0; i <= 127; i++) {
            v = MEM32(0x25F00E00 + i * 4);
            MEM32(0x0603BAB4 + i * 4) = v;
            MEM32(0x0603BCB4 + i * 4) = v >> 1 & 0x39CE39CE;
        }
        s1st_vdp_queue(0x0603BCB4, 0x25F00E00, 0x200);
        MEM32(0x0603B604) = 1;
    }
    x003_cursor_colour(1);
}

/* export 38: the window palette restored; the cursor's colour 0 */
ORIG(0x0603AC64) void x003_undim(void)
{
    if (MEM32(0x0603B604) == 1) {
        s1st_vdp_queue(0x0603BAB4, 0x25F00E00, 0x200);
        MEM32(0x0603B604) = 0;
    }
    x003_cursor_colour(0);
}

/* export 40: a debug menu of nine tests (the names at 0x0603B608), the cursor moved by up / down, confirm runs the
 * test (an overlay's entry, some after loading files), cancel leaves. Its callers (X008 x008_field, X007 x007_map_look)
 * call it only in debug mode, so with OPT_STRIP_DEBUG (the byte read as 0) nothing calls it: an empty function then,
 * its export stub kept */
ORIG(0x0603ACC8) void x003_debug_menu(void)
{
#if !OPT_STRIP_DEBUG
#if OPT_DEBUG_ROOM && OPT_CART_CODE
    /* (x03r, 10 Dec 2026) the body is the cartridge code block's cart_debug_menu (debug_room.h, the same code): X003 keeps the hook. Without the
     * cartridge the menu does nothing */
#ifdef PLATFORM_PC
    cart_debug_menu();
#else
    if (CART_HOOK_READY())                         /* (xsfit) no test where 1ST's boot loads the block (cart_map.h CART_CODE_AT_BOOT) */
        CART_CALL(cart_debug_menu, void, (void))();
#endif
#elif OPT_DEBUG_ROOM
    /* (dbg8, 15 Dec 2026) the menu without the cartridge: X018's export 3 (pick 2) shows it and runs X018's own tools, the part
     * that must outlive X018 (Sav, Lod: X032 is loaded over it) is 1ST's s1st_debug_menu (debug_room.h dbg_menu_resident, a HELPER
     * at DBG_AT_MENU, named by FN1ST for the whole-game link). The dispatch of 4 Dec (dbr) was 352 bytes of X003, which left X003 200
     * bytes over with the owner's Definitive set; now X003 keeps this call (the window and cursor went to X018 then, 632 bytes) */
#ifdef PLATFORM_PC
    dbg_menu_resident();
#else
    _Static_assert(DBG_AT_MENU == 0x06018330, "debug_room.h DBG_AT_MENU is 1st.c's s1st_debug_menu");
    CALLF(FN1ST(0x06018330), void, (void))();
#endif
#else
    u8 *win, *cur;
    s32 sel = 0, i, y, moved, p;
    for (;;) {
        win = CALLF(X003(2), u8 *, (s32, s32, s32, s32, s32))(160, 120, 160, 200, 0);
        if (!win)
            return;
        CALLF(X003(24), void, (void))();
        for (i = 0, y = 4; i <= 8; i++, y += 16)
            CALLF(X003(16), void, (u32, u8 *, s32, s32))(MEM32(0x0603B608 + i * 4), win, 16, y);
        cur = CALLF(X003(32), u8 *, (u8 *, s32, s32, s32, s32))(win, 0, 120, 16, 0);
        moved = 1;
        while (MEM16(0x060214AC))
            s1st_frame_wait(1);
        s1st_11560();
        s1st_frame_wait(1);
        y = sel * 16 + 4;
        for (;;) {
            if (moved) {
                CALLF(X003(33), void, (u8 *, s32, s32, s32))(cur, 8, y, 6);
                moved = 0;
            }
            s1st_frame_wait(1);
            s1st_11560();
            p = MEMS16(0x060214AE);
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
            if (!(MEM16(0x060214AE) & 0x2000) || sel > 7)
                continue;
            y += 16;
            sel++;
            moved = 1;
        }
        CALLF(X003(4), void, (u8 *))(win);
        s1st_load_wait();
        s1st_frame_wait(1);
        if (sel == -1)
            return;
        s1st_load_wait();
        if (sel == 0)
            CALLF(0x0608803C, void, (void))();
        else if (sel == 1)
            CALLF(0x0608800C, void, (void))();
        else if (sel == 2) {
            s1st_load_file(0x1DF, 0x06078000);
            CALLF(0x06088024, void, (void))();
        } else if (sel == 3)
            CALLF(0x06088030, void, (void))();
        else if (sel == 4) {
            s1st_load_file(0x1DE, 0x06088000);
            x002_flag_set(0x109);
            CALLF(0x0608806C, void, (void))();
            x002_flag_clear(0x109);
            s1st_queue_load(0x1D4, 0x06088000);
            s1st_load_file(0xE5, 0x002D0000);
        } else if (sel == 5) {
            s1st_queue_load(0x1DE, 0x06088000);
            s1st_load_file(0x1DF, 0x06078000);
            CALLF(0x06088060, void, (void))();
            s1st_queue_load(0x1D4, 0x06088000);
            s1st_load_file(0xE5, 0x002D0000);
            MEM32(MEM32(0x0602A06C) + 4) = 999;
        } else if (sel == 6)
            CALLF(0x06088018, void, (void))();
        else if (sel == 7)
            x002_party_resize(12);
        else if (sel == 8)
            CALLF(0x06088000, void, (void))();
    }
#endif
#endif
}

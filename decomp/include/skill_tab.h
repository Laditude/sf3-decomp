/* The SKILL tab (Skill Tree phase 3, st3, 7 Dec 2026; OPT_SKILL_TREE; skill tree spec v2 sections 3, 4 and 6, docs/ENGINE_NOTES.md
 * "The SKILL tab"): the status window's fifth tab, drawn for one character from the Skill Tree's state (skill_state.h): the five
 * trees as rows, the three promotion tiers as columns, a frame for each step that is open and, beside it, the gems it has earned
 * (a levelled step's level, a choice step's picked options), and the character's unspent points. VIEW ONLY: spending is phase 4.
 *
 * The code is a function of the cartridge code block (_CART.BIN, cart_map.h CART_FUNCS entry skill_tab; this file is its body, as
 * cart_test.h is the test function's), not an overlay of its own: the 4 MB cartridge is where the code lives, so X017 needs no
 * work-RAM range for it while the status pages run (the spec's measured load range, 9.4, is not needed), and X017 holds only the
 * hook (x017.c, #if OPT_SKILL_TREE: the tab count, the name, the case that calls it). The data it reads is in the block's
 * read-only part (skt_char_words: skill_tab_data.h / the build's skill_tab_gen.h) and the state at SK_ADDR (cache-through).
 *
 * skill_tab(win, unit, mode, arg): mode 0 draws the tab into the status page's window `win`: the head's rest on its ONE line (X017 drew the
 * name: x017_page_clear + x017_page_head; arg = the class's message id), the points, the trees; mode 1 only frees what an earlier drawing
 * took (3 sprite handles; the commands go with the window's clearing); mode 4 draws the tab bar's five words (unit = the page shown, arg =
 * the translation's tab advance, x offset and y packed as three bytes). Returns 0, or -1 when X003 had no sprite command free (what was
 * drawn stays).
 *
 * The rules (spec v2): a step is DRAWN when it has a kind for this character (skt_char_words) and is open: step 1 of a tree
 * always; step n + 1 when the character's class tier (X002 export 37: 0 unpromoted, 1 promoted, 2 Innovator) is at least n and
 * step n is at level 4 (a levelled step) or has a kind of choice (nothing more is needed) or is blank for the character (SK5 A).
 * With OPT_SKILL_TREE_ALL_VISIBLE a step of a tier the character can still reach is drawn from the start, a step not open yet in
 * the locked look (SK7 B: tiers the class line never reaches stay hidden). The gems: a levelled step's four places, lowest level
 * at the bottom (SS6), bought ones filled, the others the unbought mark; a choice step's picked options only.
 *
 * THE LOOK: the agreed mockups' (st5, 7 Dec; the layout numbers are below): M5-3's page with N3's tree. The ART is a placeholder (phase 5
 * replaces it): the frame is the game's own empty 24 x 24 icon frame at 1:1, the gem the game's own level mark 1:1 without its black ring (13 x 6,
 * the decided gem), red as the game draws it (the spec's light grey / option colours come with the art), the tree names plain text. */
#ifndef SKILL_TAB_H
#define SKILL_TAB_H

#include "cart_map.h"
#include "skill_state.h"
#if defined(__has_include) && __has_include("skill_tab_gen.h")
#include "skill_tab_gen.h"                              /* the build's own (tools/builder/skill_tree.py, recipes.with_skill_tree) */
#else
#include "skill_tab_data.h"                             /* the committed one: data/skills/characters.csv */
#endif

/* the tab's own state in the cartridge: SK_ADDR + SKT_STATE: u32 1 while sprites are shown, then the three sprite handles
 * (gem, unbought gem, frame). Past the points' 544 bytes and the HQ abilities' flags (about 60: phase 6) */
#define SKT_STATE       0x280
#define SKT_MEM(i)      MEM32(SK_ADDR + SKT_STATE + 4 * (i))
_Static_assert(SKT_STATE >= SK_BYTES + 60 && SKT_STATE + 16 <= CART_SKILL_STATE_BYTES, "skill tab: its state's place");

/* the page window's drawing, in SCREEN pixels of the 320 x 224 picture as the agreed mockups M5-3 (the page) and N3 (the tree's look) have
 * them (Worknalysis\mockups_2026-12-03 / -12-04, pictures.json): the head on ONE line (X017's x017_page_head, PAGE_MODE 4), rows from
 * y 48, 26 apart, each a 24 x 24 icon frame with its 4-gem stack 27 px right of it, three tier columns 66 apart (N3-1: 110 / 176 / 242),
 * the tree names at x 90. The window's own origin differs for sprites and for text (a sprite's screen position is its window position
 * + (85, 14) minus its half size (a sprite command is placed by its CENTRE: measured on the VDP1 command list, 7 Dec), a text's glyph top is its window y + 17 and its x + 86: measured on the MAGIC page and the head), so the layout is written
 * in screen pixels and converted here */
#define SKT_SPR_OX      85
#define SKT_SPR_OY      14
#define SKT_TXT_OX      86
#define SKT_TXT_OY      17
#define SKT_ROW_Y       48                              /* the first tree row's icon top (M5-3: Y0 48) */
#define SKT_ROW_H       26                              /* the rows' pitch (M5-3 / N3-1: 26) */
#define SKT_LABEL_X     90                              /* the tree names (M5-3: x 90, y row + 6) */
#define SKT_LABEL_DY    6
#define SKT_COL_X       136                             /* the first tier's icon; N3-1's tiers are 66 apart: the third's gems end at x 308, the window's inner edge is 309 */
#define SKT_COL_W       66
#define SKT_GEM_X       27                              /* the gem stack beside its icon (N3-1: icon x + 27); each gem 13 x 6 drawn as a 16 x 6 texture, four touching = 24 */
#define SKT_GEM_H       6
#define SKT_PTS_X       260                             /* "PTS" on the head's line, the number to its right ending at x 306 (N3-1) */
#define SKT_PTS_NUM_X   274
#define SKT_HEAD_Y      35                              /* the head line's glyph top (M5-3), used by X017's x017_page_head */
#define SKT_HEAD_CLASS_X 140                            /* M5-3: the class, "LV" and the level on the head's line (x of the glyphs) */
#define SKT_HEAD_LV_X   214
#define SKT_HEAD_LVN_X  228                             /* (the number field is as wide as its digits: "30" starts at its x + 8) */
#define SKT_SCALE_1     0x10000
#define SKT_COLOUR_YELLOW 6                             /* X003's text colours (ENGINE_NOTES "X003's text colours"): 6 yellow, 7 white */
#define SKT_COLOUR_WHITE  7
/* the buffers the game decompresses its menu images to (X017 x017_unit_view / x017_page_magic): the level marks (16 x 8 each, three) and
 * the icon frame (24 x 24). The tab compacts the first two marks in place to the DECIDED gem (4 Dec): the mark's 16 x 8 texture has a white
 * ring (rows 0 and 7, columns 0 and 14), a black ring inside it (rows 1 and 6, columns 1 and 13) and the colour inside; the black ring is
 * cut out, leaving 13 x 6 (rows 0 2 3 4 5 7, columns 0 2-12 14), kept in a 16 x 6 texture (column 15 is the mark's empty padding) */
#define SKT_MARKS_BUF   0x060BE000
#define SKT_FRAME_BUF   0x060BE180
#define SKT_UNBOUGHT    0x060BE080                      /* the second of the marks: the unbought look (checked in real play) */

/* X003's exports (their jump table's fixed addresses), 1ST's functions (pinned in every image's 1ST: cart_build.py checks) and the
 * menu images' pointers (X021's data words 0x06068000: slot 0 the icon frame, slot 1 the level marks; the status page's own code
 * reads them as these) */
#define SKT_CLEAR_AREA  CALLF(0x06036860, void, (u32, s32, s32, s32, s32))   /* X003 export 8: a window's area cleared */
#define SKT_CMD_NEW     CALLF(0x06036878, u8 *, (void))                      /* export 10: a sprite command (0: none free) */
#define SKT_CMD_LINK    CALLF(0x06036884, void, (u32, u8 *, s32))            /* export 11: (list, command, priority) */
#define SKT_STRING      CALLF(0x060368C0, s32, (u32, u32, s32, s32))         /* export 16: an ASCII string at (x, y) */
#define SKT_NUMBER      CALLF(0x060368E4, s32, (s32, s32, u32, s32, s32))    /* export 19: (value, digits, window, x, y) */
#define SKT_STYLE_RESET CALLF(0x06036920, void, (void))                      /* export 24 */
#define SKT_COLOUR      CALLF(0x0603692C, void, (s32))                       /* export 25: the text colour */
#define SKT_TEXT_AT     CALLF(0x060368D8, void, (s32, u32, s32, s32))        /* export 18: (message, window, x, y) */
#define SKT_MSG_WIDTH   CALLF(0x0603695C, s32, (s32))                        /* export 29: a message's width as laid out */
#define SKT_NUM_STYLE   CALLF(0x06036950, void, (s32))                       /* export 28: the digits' advance (8: fixed) */
#define SKT_DECOMPRESS  CALLF(FN1ST(0x06012FF8), s32, (u32, u32))            /* (source, destination) */
#define SKT_HANDLE_ALLOC CALLF(FN1ST(0x06013C38), s32, (void))
#define SKT_HANDLE_LAYOUT CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* (handle, w, h, 2, source, 64) */
#define SKT_HANDLE_FREE CALLF(FN1ST(0x060139F8), s32, (s32))
#define SKT_RECORD      CALLF(0x0602A084, u8 *, (s32))                       /* X002: a unit's 0xB0-byte record */
#define SKT_FRAME_IMG   MEM32(0x06068000)
#define SKT_MARKS_IMG   MEM32(0x0606800C)

/* a step's frame or gem as a sprite command in the window's list (x017_image_out's fields): LAYOUT the handle's layout (already
 * made, shared by every command of the same image), W x H the texture's size, SCALE 0x10000 = 1.0. -1: no command free */
static inline __attribute__((always_inline)) s32 skt_sprite(u32 win, s32 x, s32 y, s32 layout, s32 w, s32 h, s32 scale)
{
    u8 *c = SKT_CMD_NEW();
    if (!c) return -1;
    *(s16 *)(c + 8) = x + (w >> 1) - SKT_SPR_OX;        /* (x, y: the top left in screen pixels; the command is placed by the centre) */
    *(s16 *)(c + 10) = y + (h >> 1) - SKT_SPR_OY;
    *(s32 *)(c + 12) = scale;
    *(s16 *)(c + 16) = 2;
    *(s16 *)(c + 20) = 0xA0;
    *(s16 *)(c + 22) = 0x2000;
    *(s16 *)(c + 26) = (w >> 3) << 8 | h;
    *(s16 *)(c + 24) = layout >> 3;
    *(s16 *)(c + 44) = 0;
    *(s16 *)(c + 46) = 0;
    SKT_CMD_LINK(win, c, 2);
    return 0;
}

/* the tree names (the page's room is 6 letters before the first frame) */
static const char skt_tree_names[5][8] = { "Friend", "Magic", "Phys", "Class", "Effect" };
static const char skt_points_name[] = "PTS";

/* the tab bar (mode 4): the five words STATUS MAGIC ITEM FRIEND SKILL, the translation's messages 0x99-0x9B and the build's own FRIEND and SKILL
 * (the translation's FRIENDSHIP, message 0x9C, is left as it is: it is too long for five names), the first at the translation's place and
 * the others after the previous word's pen width and a gap of 9 (mockup M1-5: widths 44 + 37 + 27 + 43 + 33, x 88 to 308, the bar's inner
 * edge 309). The word of the page shown (unit = PAGE_MODE) in white, the others in colour 5, as X017's own loop. arg: the translation's
 * X017_TAB_ADV, X017_TAB_XOFS and X017_TAB_Y as three signed bytes */
static const char skt_tab_name[] = "SKILL";
static const char skt_tab_friend[] = "FRIEND";
static const char skt_lv[] = "LV";
static const char skt_l[] = "L";                        /* (FIX_LEVEL_LABEL, D16, 10 Dec 2026: every level label reads "L"; both here, so the PC can switch while it runs) */
#define SKT_TAB_GAP     9
#define SKT_TAB_NAME_W  33
#define SKT_TAB_FRIEND_W 43

/* the gem: the first two marks (bought, unbought) compacted in place to 16 x 6 texels a mark (see SKT_MARKS_BUF) */
static inline __attribute__((always_inline)) void skt_gem_texture(u8 *m)
{
    u8 t[16];
    s32 d, j;
    static const u8 rows[6] = { 0, 2, 3, 4, 5, 7 };
    for (d = 0; d < 6; d++) {
        u8 *src = m + 16 * rows[d], *o = m + 16 * d;
        for (j = 0; j < 16; j++) t[j] = src[j];
        o[0] = t[0];
        for (j = 1; j < 12; j++) o[j] = t[j + 1];
        o[12] = t[14];
        o[13] = o[14] = o[15] = t[15];
    }
}

CART_FN s32 skill_tab(u32 win, s32 unit, s32 mode, s32 arg)
{
    s32 g[3], lay[3], tree, step, slot, kind, nib, open, prev_ok, tier, maxt, x, y, i, n, lock, rc = 0, v;
    u32 w, kw, m;
    u8 *s;
    if (mode == 4) {
        s32 k, tx = (s8)arg, ox = (s8)(arg >> 8), ty = (s8)(arg >> 16), pw = 0;
        SKT_STYLE_RESET();
        for (k = 0; k < 5; k++) {
            SKT_COLOUR(5);
            tx += k ? SKT_TAB_GAP + pw : 0;             /* (the first word: x = the translation's advance, as its own loop) */
            if (unit == k) SKT_STYLE_RESET();
            if (k < 3) {
                SKT_TEXT_AT(0x99 + k, win, tx + ox, ty);
                pw = SKT_MSG_WIDTH(0x99 + k);
            } else {
                SKT_STRING((u32)(k == 3 ? skt_tab_friend : skt_tab_name), win, tx + ox, ty);
                pw = k == 3 ? SKT_TAB_FRIEND_W : SKT_TAB_NAME_W;
            }
        }
        return 0;
    }
    if (SKT_MEM(0)) {                                   /* an earlier drawing's sprites: the area cleared, the handles freed */
        SKT_CLEAR_AREA(win, 4, 30, 0xF0, 0xB4);         /* (from under the head's line: the head is X017's) */
        for (i = 1; i <= 3; i++) SKT_HANDLE_FREE((s32)SKT_MEM(i));
        SKT_MEM(0) = 0;
    }
    if (mode != 0) return 0;                            /* (1: only the freeing above) */
    SKT_STYLE_RESET();
    if ((u32)unit >= SKT_TAB_CHARS || !CART_PRESENT()) {        /* no skills: a guest, an enemy */
        SKT_STRING((u32)"-----", win, SKT_LABEL_X - SKT_TXT_OX, SKT_ROW_Y - SKT_TXT_OY);
        return 0;
    }
    s = sk_ensure(unit, SKT_RECORD(unit));              /* (the points set if nothing has set them yet; 0: no cartridge) */
    if (!s) return 0;
    SKT_STYLE_RESET();                                  /* the head's rest: the class (message arg), "LV" and the level, the points */
    SKT_TEXT_AT(arg, win, SKT_HEAD_CLASS_X - SKT_TXT_OX, SKT_HEAD_Y - SKT_TXT_OY);
#if OPT_FIX_LEVEL_LABEL
    SKT_STRING((u32)skt_l, win, SKT_HEAD_LV_X - SKT_TXT_OX, SKT_HEAD_Y - SKT_TXT_OY);
#else
    SKT_STRING((u32)skt_lv, win, SKT_HEAD_LV_X - SKT_TXT_OX, SKT_HEAD_Y - SKT_TXT_OY);
#endif
    SKT_COLOUR(SKT_COLOUR_YELLOW);
    SKT_STRING((u32)skt_points_name, win, SKT_PTS_X - SKT_TXT_OX, SKT_HEAD_Y - SKT_TXT_OY);
    SKT_STYLE_RESET();
    SKT_NUM_STYLE(8);
    SKT_NUMBER(SKT_RECORD(unit)[0x13], 2, win, SKT_HEAD_LVN_X - SKT_TXT_OX, SKT_HEAD_Y - SKT_TXT_OY);
    SKT_NUMBER(s[8], 3, win, SKT_PTS_NUM_X - SKT_TXT_OX, SKT_HEAD_Y - SKT_TXT_OY);
    SKT_STYLE_RESET();
    w = skt_char_words[unit];
    kw = w;                                             /* (shifted 2 bits a slot: no variable shifts, the block has no libgcc) */
    maxt = (w >> 30) + 1;                               /* the highest tier the class line reaches, 1-3 */
    tier = SK_TIER(unit);                               /* the class tier now, 0-2 */
    SKT_DECOMPRESS(SKT_FRAME_IMG, SKT_FRAME_BUF);
    SKT_DECOMPRESS(SKT_MARKS_IMG, SKT_MARKS_BUF);
    skt_gem_texture((u8 *)SKT_MARKS_BUF);
    skt_gem_texture((u8 *)SKT_UNBOUGHT);
    g[0] = SKT_HANDLE_ALLOC(); lay[0] = SKT_HANDLE_LAYOUT(g[0], 16, 6, 2, SKT_MARKS_BUF, 64);
    g[1] = SKT_HANDLE_ALLOC(); lay[1] = SKT_HANDLE_LAYOUT(g[1], 16, 6, 2, SKT_UNBOUGHT, 64);
    g[2] = SKT_HANDLE_ALLOC(); lay[2] = SKT_HANDLE_LAYOUT(g[2], 24, 24, 2, SKT_FRAME_BUF, 64);
    for (i = 0; i < 3; i++) SKT_MEM(1 + i) = g[i];
    SKT_MEM(0) = 1;
    SKT_COLOUR(SKT_COLOUR_YELLOW);
    for (tree = 0; tree < 5; tree++) {
        y = SKT_ROW_Y + SKT_ROW_H * tree;
        SKT_STRING((u32)skt_tree_names[tree], win, SKT_LABEL_X - SKT_TXT_OX, y + SKT_LABEL_DY - SKT_TXT_OY);
    }
    SKT_STYLE_RESET();
    for (tree = 0; tree < 5; tree++) {
        y = SKT_ROW_Y + SKT_ROW_H * tree;
        prev_ok = 1;
        for (step = 0; step < 3; step++) {
            slot = 3 * tree + step;
            kind = kw & 3;
            kw >>= 2;
            v = s[slot >> 1];
            nib = (slot & 1) ? v & 15 : v >> 4;
            open = prev_ok && tier >= step;
            prev_ok = kind != 1 || nib == 4;            /* a blank step or a choice step opens the next by the tier alone */
            if (!kind) continue;
            lock = !open;
            if (lock && (!OPT_SKILL_TREE_ALL_VISIBLE || step >= maxt)) continue;
            x = SKT_COL_X + SKT_COL_W * step;
            if (skt_sprite(win, x, y, lay[2], 24, 24, SKT_SCALE_1)) { rc = -1; break; }
            if (lock) continue;                         /* the locked look: the frame alone, no gems (a dimmed frame is not made yet) */
            if (kind == 1) {                            /* four places, the lowest level at the bottom */
                for (i = 0; i < 4; i++)
                    if (skt_sprite(win, x + SKT_GEM_X, y + SKT_GEM_H * (3 - i), i < nib ? lay[0] : lay[1], 16, SKT_GEM_H, SKT_SCALE_1)) { rc = -1; break; }
            } else {                                    /* a choice: the picked options, one gem each */
                for (i = n = 0, m = 1; i < 4; i++, m <<= 1)
                    if (nib & m) {
                        if (skt_sprite(win, x + SKT_GEM_X, y + SKT_GEM_H * (3 - n), lay[0], 16, SKT_GEM_H, SKT_SCALE_1)) { rc = -1; break; }
                        n++;
                    }
            }
            if (rc) break;
        }
        if (rc) break;
    }
    return rc;
}

#endif

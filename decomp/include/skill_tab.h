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
 * skill_tab(win, unit, mode, arg): mode 0 draws the tab into the status page's window `win` (below the head, which X017 drew:
 * x017_page_clear + x017_page_head), mode 1 only frees what an earlier drawing took (3 sprite handles; the commands go with
 *  the window's clearing), mode 2 draws the tab's name "SKILL" on the tab bar at x = unit, y = arg and returns its width. Returns 0, or -1 when X003 had no sprite command free (what was drawn stays).
 *
 * The rules (spec v2): a step is DRAWN when it has a kind for this character (skt_char_words) and is open: step 1 of a tree
 * always; step n + 1 when the character's class tier (X002 export 37: 0 unpromoted, 1 promoted, 2 Innovator) is at least n and
 * step n is at level 4 (a levelled step) or has a kind of choice (nothing more is needed) or is blank for the character (SK5 A).
 * With OPT_SKILL_TREE_ALL_VISIBLE a step of a tier the character can still reach is drawn from the start, a step not open yet in
 * the locked look (SK7 B: tiers the class line never reaches stay hidden). The gems: a levelled step's four places, lowest level
 * at the bottom (SS6), bought ones filled, the others the unbought mark; a choice step's picked options only.
 *
 * THE LOOK IS A PLACEHOLDER (phase 5 is the art): the frame is the game's own 24 x 24 icon frame at 2/3 size (16 x 16), the gem
 * the game's own level mark (16 x 8) at half size (8 x 4), the tree names plain text. Nothing here is the owner's art. */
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

/* the page window's drawing: where (window pixels; the head above y 54 is X017's) */
#define SKT_ROW_Y       72                              /* the first tree row (play: the head's "L" line ends at about 56 on a sprite's scale, so the rows start under it) */
#define SKT_ROW_H       20                              /* the rows' pitch: five rows end at 72 + 4 * 20 + 16 = 168 of the window's 168 */
#define SKT_LABEL_X     2
#define SKT_LABEL_DY    (-9)                            /* a text's y is 13 below a sprite's of the same y (play, 7 Dec: the window's text origin lies lower): the label's offset to the frame's centre */
#define SKT_COL_X       64                              /* the first tier's frame; the next 56 on (the 6-letter names end at about 56) */
#define SKT_COL_W       56
#define SKT_FRAME       16                              /* a frame's size on the page: the game's 24 x 24 at 2/3 */
#define SKT_FRAME_SCALE 0xAAAA
#define SKT_GEM_X       14                              /* a gem stack's x beside its frame; each gem 8 x 4, 4 px apart */
#define SKT_GEM_SCALE   0x8000
#define SKT_GEM_PITCH   4
#define SKT_GEM_DY      (-6)                            /* a scaled sprite is placed by its centre: the stack drawn 6 px low beside its frame (play), moved up */
#define SKT_LOCK_SCALE  0x8000                          /* the locked look (all visible, not open): the frame at half size, no gems */
/* the buffers the game decompresses its menu images to (X017 x017_unit_view / x017_page_magic): the level marks (16 x 8 each, three) and
 * the icon frame (24 x 24) */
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
    *(s16 *)(c + 8) = x;
    *(s16 *)(c + 10) = y;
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
static const char skt_points_name[] = "Points";

/* the tab's name on the tab bar (mode 2: at x = unit, y = arg; returns its width) */
static const char skt_tab_name[] = "SKILL";
#define SKT_TAB_NAME_W  38

CART_FN s32 skill_tab(u32 win, s32 unit, s32 mode, s32 arg)
{
    s32 g[3], lay[3], tree, step, slot, kind, nib, open, prev_ok, tier, maxt, x, y, i, n, lock, rc = 0, v;
    u32 w, kw, m;
    u8 *s;
    if (mode == 2) {
        SKT_STRING((u32)skt_tab_name, win, unit, arg);
        return SKT_TAB_NAME_W;
    }
    if (SKT_MEM(0)) {                                   /* an earlier drawing's sprites: the area cleared, the handles freed */
        SKT_CLEAR_AREA(win, 4, 54, 0xF0, 0xB4);
        for (i = 1; i <= 3; i++) SKT_HANDLE_FREE((s32)SKT_MEM(i));
        SKT_MEM(0) = 0;
    }
    if (mode != 0) return 0;                            /* (1: only the freeing above) */
    SKT_STYLE_RESET();
    SKT_NUM_STYLE(8);
    if ((u32)unit >= SKT_TAB_CHARS || !CART_PRESENT()) {        /* no skills: a guest, an enemy */
        SKT_STRING((u32)"-----", win, 112, 20);
        return 0;
    }
    s = sk_ensure(unit, SKT_RECORD(unit));              /* (the points set if nothing has set them yet; 0: no cartridge) */
    if (!s) return 0;
    SKT_STRING((u32)skt_points_name, win, 112, 20);
    SKT_NUMBER(s[8], 3, win, 168, 20);
    w = skt_char_words[unit];
    kw = w;                                             /* (shifted 2 bits a slot: no variable shifts, the block has no libgcc) */
    maxt = (w >> 30) + 1;                               /* the highest tier the class line reaches, 1-3 */
    tier = SK_TIER(unit);                               /* the class tier now, 0-2 */
    SKT_DECOMPRESS(SKT_FRAME_IMG, SKT_FRAME_BUF);
    SKT_DECOMPRESS(SKT_MARKS_IMG, SKT_MARKS_BUF);
    g[0] = SKT_HANDLE_ALLOC(); lay[0] = SKT_HANDLE_LAYOUT(g[0], 16, 8, 2, SKT_MARKS_BUF, 64);
    g[1] = SKT_HANDLE_ALLOC(); lay[1] = SKT_HANDLE_LAYOUT(g[1], 16, 8, 2, SKT_UNBOUGHT, 64);
    g[2] = SKT_HANDLE_ALLOC(); lay[2] = SKT_HANDLE_LAYOUT(g[2], 24, 24, 2, SKT_FRAME_BUF, 64);
    for (i = 0; i < 3; i++) SKT_MEM(1 + i) = g[i];
    SKT_MEM(0) = 1;
    for (tree = 0; tree < 5; tree++) {
        y = SKT_ROW_Y + SKT_ROW_H * tree;
        SKT_STRING((u32)skt_tree_names[tree], win, SKT_LABEL_X, y + SKT_LABEL_DY);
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
            if (lock) {
                if (skt_sprite(win, x + 2, y + 2, lay[2], 24, 24, SKT_LOCK_SCALE)) { rc = -1; break; }
                continue;
            }
            if (skt_sprite(win, x, y, lay[2], 24, 24, SKT_FRAME_SCALE)) { rc = -1; break; }
            if (kind == 1) {                            /* four places, the lowest level at the bottom */
                for (i = 0; i < 4; i++)
                    if (skt_sprite(win, x + SKT_GEM_X, y + SKT_GEM_DY + SKT_GEM_PITCH * (3 - i), i < nib ? lay[0] : lay[1], 16, 8, SKT_GEM_SCALE)) { rc = -1; break; }
            } else {                                    /* a choice: the picked options, one gem each */
                for (i = n = 0, m = 1; i < 4; i++, m <<= 1)
                    if (nib & m) {
                        if (skt_sprite(win, x + SKT_GEM_X, y + SKT_GEM_DY + SKT_GEM_PITCH * (3 - n), lay[0], 16, 8, SKT_GEM_SCALE)) { rc = -1; break; }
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

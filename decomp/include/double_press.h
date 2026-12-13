/* double_press.h: OPT_DOUBLE_PRESS_SELECT (options.h; catalog tweaks/ease-of-use/double-press-select), the four-icon menus'
 * double press. Included by x011.c (x011_icon_menu, the battle menus), x021.c (x021_icon_menu, the town menus: shop, priest,
 * HQ, blacksmith, equip ...) and x032.c, S3's and the PD's (x032_menu_run, the save and file menus). A header of its own (not
 * options.h) so option_index.py counts the uses as uses of the switch.
 *
 * dp_hit(edge, now, &stamp, &last, sel): the menu loop calls it once a frame in mode 0 (an icon pick) before the pad is read.
 * edge is 1ST's pad edge word (0x060214B0, the buttons newly down this frame: a held direction never repeats in it), now 1ST's
 * V-blank count (0x060214CC, +1 a V-blank, 60 a second on an NTSC Saturn). A fresh press of one direction (up 0x1000 -> icon 0,
 * down 0x2000 -> 3, right 0x8000 -> 2, left 0x4000 -> 1) that is the same direction as the previous fresh press, within
 * DOUBLE_PRESS_FRAMES V-blanks of it, with the cursor already on that icon (the first press moved it there, or it was there)
 * returns 1: the caller confirms as the confirm button does. Any other direction (a diagonal too) or a later press starts the
 * count again. The state is two locals of the menu loop, so nothing lives in RAM and a menu starts fresh. Off: no code. */
#ifndef DOUBLE_PRESS_H
#define DOUBLE_PRESS_H

#define DOUBLE_PRESS_FRAMES 20      /* one third of a second at 60 V-blanks a second (the owner, 13 Dec 2026: "1/3 is good") */

#if OPT_DOUBLE_PRESS_SELECT
static inline __attribute__((always_inline)) s32 dp_hit(u32 edge, u32 now, u32 *stamp, u32 *last, s32 sel)
{
    /* the direction of icon sel: 0 up 0x1000, 1 left 0x4000, 2 right 0x8000, 3 down 0x2000 (compares, not a shift by a
     * variable count: the SH-2 has none, gcc would call libgcc's __ashlsi3, which the modules don't link; and tests of
     * sel's bits, not a ternary chain on its value, which gcc makes into a table in .rodata that the hybrid can't link:
     * decomp/README.md, no-tree-switch-conversion) */
    u32 want = (sel & 2) ? ((sel & 1) ? 0x2000 : 0x8000) : ((sel & 1) ? 0x4000 : 0x1000);
    edge &= 0xF000;
    if (!edge) return 0;
    if (edge == want && *last == want && now - *stamp <= DOUBLE_PRESS_FRAMES) {
        *last = 0;
        return 1;
    }
    *last = edge;
    *stamp = now;
    return 0;
}
#endif

#endif

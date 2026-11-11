/* X1DREAM.BIN: the scene's own code (the rest is the library's) */
#include "scene.h"

/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605E06C) void sc_list_draw_0605E06C(void)
{
    s1st_05544(0x06060CFC, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605E094) void sc_list_draw_0605E094(void)
{
    s1st_05544(0x06060D1C, MEM32(0x06023A18) + 0xA0000);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F84C(void);

ORIG(0x0605F84C) void f_0605F84C(void)
{
  int gold;
  u8 *pa;
  u8 *pb;
  int id;
  int found;
  int n;
  s16 *p;
  u16 *item;
  int total;
  int use;
  s32 (*fn)();

  gold = *(int *)((*(volatile u32 *)0x0602A054) + 0xc);
  pa = (u8 *)(*(volatile u32 *)0x0602A390);
  pb = (u8 *)(*(volatile u32 *)0x0602A39C);
  id = 1;
  do {
    found = 0;
    n = 0;
    p = (s16 *)0x06060f34;
    do {
      if (*p == -1) break;
      n = n + 1;
      if (*p == id) {
        found = 1;
        break;
      }
      p = p + 3;
    } while (n < 0x100);
    total = *pa + *pb;
    s1st_debug_print_dec(*pa, 10, 8);
    s1st_debug_print_dec(*pb, 10, 9);
    item = (u16 *)x002_item_data(id);
    s1st_debug_print_dec(id, 10, 10);
    s1st_debug_print(0x605f82c, 10, 10);
    if (found) {
      use = total;
      if (total > p[2]) {
        use = p[2];
      }
      if (p[2] < 0x10) {
        s1st_debug_print_dec(use, 10, 0xb);
        s1st_debug_print(0x605f834, 10, 0xb);
        fn = (s32 (*)())0x0602a108;
      }
      else {
        s1st_debug_print_dec(use, 10, 0xb);
        s1st_debug_print(0x605f83c, 10, 0xb);
        fn = (s32 (*)())0x0602a0cc;
      }
      fn(p[1], use);
      total = total - use;
    }
    else {
      s1st_debug_print_dec(total, 10, 0xb);
    }
    if (!found || total > 0) {
      gold = gold + ((int)(*item * total * 4)) / 3;
    }
    *pa = 0;
    pa = pa + 1;
    *pb = 0;
    s1st_debug_print(0x605f844, 10, 0xc);
    s1st_debug_print_dec(gold, 10, 0xd);
    pb = pb + 1;
    if ((*(volatile s8 *)0x06023A1E) != 0) {
      s1st_wait_frames(10);
    }
    id = id + 1;
  } while (id <= 0xfe);
  x002_flagbyte_set(0x6c0, gold & 0xff);
  x002_flagbyte_set(0x6c8, (gold >> 8) & 0xff);
  x002_flagbyte_set(0x6d0, (gold >> 16) & 0xff);
  x002_flagbyte_set(0x6d8, (gold >> 24) & 0xff);
  *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = 500;
  id = 0x600;
  do {
    x002_flag_clear(id);
    id = id + 1;
  } while (id < 0x67f);
}


/* X1STACH.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define f_0605FD60 ((s32 (*)())FN(0x0605FD60))
undefined4 f_0605E160(void);
void f_0605E218(int param_1,int param_2);

ORIG(0x0605E160) undefined4 f_0605E160(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xb) {
    x002_cutscene_begin();
    x022_cutscene_start(0x606141c);
    x022_set_talk(0x60614b8);
    x002_cutscene_end();
    x006_light_tint(-10,-10,-7);
    f_0605FD60(1,0x28,2,8);
    f_0605FD60(1,0x27,2,8);
    f_0605FD60(1,0x26,2,8);
    f_0605FD60(1,0x25,2,8);
  }
  return 0;
}

ORIG(0x0605E218) void f_0605E218(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x060614F4) != 0) {
    x003_window_close_se((*(volatile u32 *)0x060614F4));
    (*(volatile u32 *)0x060614F4) = 0;
  }
  (*(volatile u32 *)0x060614F4) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x98b,(*(volatile u32 *)0x060614F4),0,-1);
  x003_print_msg(0x98c,(*(volatile u32 *)0x060614F4),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x060614F4),8,0xf);
  return;
}


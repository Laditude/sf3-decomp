/* X1BTLP04.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define f_0605F7F0 ((s32 (*)())FN(0x0605F7F0))
undefined4 f_0605E854(void);
undefined4 f_06060B38(short param_1);

ORIG(0x0605E854) undefined4 f_0605E854(void)
{
  int iVar1;
  
  s1st_DEC0(0x100000);
  iVar1 = f_0605F7F0(0x2000);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x006_light_tint(0,0,1);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  return 0;
}

ORIG(0x06060B38) undefined4 f_06060B38(short param_1)
{
  if ((0x7f < param_1) && (1 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f))) {
    x012_unit_set_ai_mode((int)param_1,1);
  }
  return 0;
}


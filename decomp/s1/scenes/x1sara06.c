/* X1SARA06.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605EACC ((s32 (*)())FN(0x0605EACC))
#define f_0605EB4C ((s32 (*)())FN(0x0605EB4C))
#define f_0605EEF4 ((s32 (*)())FN(0x0605EEF4))
void f_0605E110(void);

ORIG(0x0605E110) void f_0605E110(void)
{
  undefined4 pipe_r0;
  
  (*(char *volatile *)0x0605F41C) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x0605F41C) & 2U) == 0) || (((int)*(*(char *volatile *)0x0605F41C) & 0x80U) != 0)) {
    (*(volatile u32 *)0x0605F414) = 0x29210c;
    (*(volatile u16 *)0x0605F40C) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x0605F414) = 0x60a000c;
    (*(volatile u16 *)0x0605F40C) = (*(volatile s16 *)0x060A0008);
  }
  f_0605EACC();
  f_0605EB4C(0x605f35c);
  f_0605EEF4(0xc4,0xc0000);
  pipe_r0 = ((s32 (*)())x006_set_hooks)(0x605f37c);
  return;
}


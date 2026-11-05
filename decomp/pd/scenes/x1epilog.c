/* X1EPILOG.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E06C ((s32 (*)())0x0605E06C)
void f_0605E328(void);

ORIG(0x0605E328) void f_0605E328(void)
{
  (*(volatile u32 *)0x0605FFEC) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0605FFE0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x0605FFEC),0x140,0xe0,1,0,0x40);
  (*(volatile u32 *)0x0605FFE8) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0605FFF0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x0605FFE8),0x140,0xe0,1,0,0x40);
  if ((*(volatile u32 *)0x0605FFE0) == 0) {
    s1st_debug_print(0x605e314,10,0xb);
  }
  else {
    (*(code *)0x24312a8)(0x9d,(*(volatile u32 *)0x0605FFE0),0,0x46000);
  }
  (*(volatile u32 *)0x0605FFE4) = 0;
  f_0605E06C(0x605ff4c,0,0,0x140,0xe0,(*(volatile u32 *)0x0605FFE0),0);
  s1st_task_add(0x605e144,0x100);
  return;
}


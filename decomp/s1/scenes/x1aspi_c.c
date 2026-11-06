/* X1ASPI_C.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EF48 ((s32 (*)())0x0605EF48)
int f_0605E084(void);
void f_0605E1BC(int param_1,int param_2);

ORIG(0x0605E084) int f_0605E084(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0);
  f_0605EF48(0x3d,0xa15);
  x022_actor_turn_to(0x3d,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1BC) void f_0605E1BC(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06060534) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06060534));
    (*(volatile u32 *)0x06060534) = 0;
  }
  (*(volatile u32 *)0x06060534) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x987,(*(volatile u32 *)0x06060534),0,-1);
  x003_print_msg(0x988,(*(volatile u32 *)0x06060534),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06060534),8,0xf);
  return;
}


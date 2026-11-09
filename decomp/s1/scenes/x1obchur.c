/* X1OBCHUR.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EFB0 ((s32 (*)())FN(0x0605EFB0))
int f_0605E084(void);
undefined4 f_0605E1A0(void);
void f_0605E224(int param_1,int param_2);

ORIG(0x0605E084) int f_0605E084(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,(u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)));
  f_0605EFB0(0x3d,0x9fd);
  (*(code *)0x2431250)(0x158,0x6088000);
  x022_actor_turn_to(0x3d,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1A0) undefined4 f_0605E1A0(void)
{
  int iVar1;
  uint uVar2;
  
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 1) {
    x022_set_talk(0x60605c4);
  }
  uVar2 = x002_force_nibble_get(0x38);
  if ((uVar2 & 7) != 0) {
    x022_actor_set_anim(0xe,2);
    x022_actor_run_script(0xe,0x6060400);
  }
  return 0;
}

ORIG(0x0605E224) void f_0605E224(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x0606061C) != 0) {
    x003_window_close_se((*(volatile u32 *)0x0606061C));
    (*(volatile u32 *)0x0606061C) = 0;
  }
  (*(volatile u32 *)0x0606061C) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x96f,(*(volatile u32 *)0x0606061C),0,-1);
  x003_print_msg(0x970,(*(volatile u32 *)0x0606061C),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x0606061C),8,0xf);
  return;
}


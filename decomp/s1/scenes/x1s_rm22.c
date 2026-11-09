/* X1S_RM22.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FBF4 ((s32 (*)())FN(0x0605FBF4))
int f_0605E1BC(void);
int f_0605E1E8(void);
int f_0605E214(void);
int f_0605E240(void);
int f_0605E26C(void);
int f_0605E298(void);
int f_0605E2C4(void);
undefined4 f_0605E2F0(void);

ORIG(0x0605E1BC) int f_0605E1BC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBF4(0x98c);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1E8) int f_0605E1E8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBF4(0x98d);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E214) int f_0605E214(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBF4(0x98e);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E240) int f_0605E240(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBF4(0x98f);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E26C) int f_0605E26C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBF4(0x990);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E298) int f_0605E298(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBF4(0x991);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2C4) int f_0605E2C4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBF4(0x98b);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2F0) undefined4 f_0605E2F0(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
    x022_actor_set_pos(0x49,0x10000000,0x10000000);
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 8) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  return 0;
}


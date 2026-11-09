/* X1S_RM02.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F624 ((s32 (*)())FN(0x0605F624))
#define f_0605FD5C ((s32 (*)())FN(0x0605FD5C))
void f_0605E098(void);
void f_0605E108(void);
int f_0605E178(void);
int f_0605E32C(void);
int f_0605E358(void);
int f_0605E384(void);
int f_0605E3B0(void);
int f_0605E3DC(void);
undefined4 f_0605E408(void);

ORIG(0x0605E098) void f_0605E098(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  (*(volatile u32 *)0x06023B04) = 0x982;
  x022_say(0x3d,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x984;
  }
  x022_say(0x3d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E108) void f_0605E108(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,0);
  (*(volatile u32 *)0x06023B04) = 0x98d;
  x022_say(0x46,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x98f;
  }
  x022_say(0x46,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E178) int f_0605E178(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0xe);
  *(undefined1 *)(iVar1 + 99) = 0;
  f_0605F624(0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E32C) int f_0605E32C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FD5C(0x997);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E358) int f_0605E358(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FD5C(0x998);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E384) int f_0605E384(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FD5C(0x999);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E3B0) int f_0605E3B0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FD5C(0x99a);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E3DC) int f_0605E3DC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FD5C(0x994);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E408) undefined4 f_0605E408(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
    x022_actor_set_pos(0xe,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 8) {
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
    x022_actor_set_pos(0x49,0x10000000,0x10000000);
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  }
  return 0;
}


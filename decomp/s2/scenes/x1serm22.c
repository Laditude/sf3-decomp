/* X1SERM22.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605FF08 ((s32 (*)())FN(0x0605FF08))
void f_0605E06C(void);
void f_0605E114(void);
void f_0605E178(void);
int f_0605E2FC(void);
int f_0605E328(void);
int f_0605E354(void);
int f_0605E3AC(void);
int f_0605E3D8(void);
int f_0605E404(void);
undefined4 f_0605E430(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x805);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x987;
    x022_say(0x42,0x80);
    x022_wait(0x14);
    x022_actor_turn_toward(0x42,0x14);
    x022_wait(3);
    x022_say(0x42,0x80);
    x002_flag_set(0x805);
  }
  else {
    x022_actor_turn_toward(0x42,0x14);
    x022_wait(3);
    (*(volatile u32 *)0x06023B04) = 0x989;
    x022_say(0x42,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E114) void f_0605E114(void)
{
  x002_cutscene_begin();
  x022_actor_boing(0x49,1);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x990;
  x022_say(0x49,0x80);
  x022_wait(0x3c);
  x022_say(0x49,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E178) void f_0605E178(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x992;
  x022_say(0x4a,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x993;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x994;
  }
  x022_say(0x4a,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2FC) int f_0605E2FC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FF08(0x9a1);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E328) int f_0605E328(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FF08(0x9a2);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E354) int f_0605E354(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FF08(0x9a3);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E3AC) int f_0605E3AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FF08(0x9a5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E3D8) int f_0605E3D8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FF08(0x9a6);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E404) int f_0605E404(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FF08(0x9a0);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E430) undefined4 f_0605E430(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 8) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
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
  return 0;
}


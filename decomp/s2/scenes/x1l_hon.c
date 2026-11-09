/* X1L_HON.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605E290 ((s32 (*)())FN(0x0605E290))
#define f_06060820 ((s32 (*)())FN(0x06060820))
void f_0605E06C(void);
void f_0605E108(void);
int f_0605E14C(void);
int f_0605E1B8(void);
int f_0605E224(void);
undefined4 f_0605E2F4(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_balloon(0x40,4);
  s1st_sound_cmd(0x243);
  x022_actor_hop(0x40,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E108) void f_0605E108(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06060820(0x996);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E14C) int f_0605E14C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x98d;
  x022_say(0x3d,0x80);
  x022_actor_run_script(0x3d,0x6060900);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1B8) int f_0605E1B8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3e,0x14);
  x022_actor_boing(0x3e,2);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x022_say(0x3e,0x80);
  x022_actor_run_script(0x3e,0x6060900);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E224) int f_0605E224(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3f,0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x98f;
  x022_say(0x3f,0x80);
  x022_actor_run_script(0x3f,0x6060900);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2F4) undefined4 f_0605E2F4(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x3d);
  *(undefined2 *)(iVar1 + 0x66) = 0;
  iVar1 = x022_actor_get(0x3e);
  *(undefined2 *)(iVar1 + 0x66) = 10;
  iVar1 = x022_actor_get(0x3f);
  *(undefined2 *)(iVar1 + 0x66) = 0x14;
  f_0605E290(0x40);
  return 0;
}


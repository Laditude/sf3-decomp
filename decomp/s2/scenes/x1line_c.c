/* X1LINE_C.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605E234 ((s32 (*)())FN(0x0605E234))
#define f_0605F060 ((s32 (*)())FN(0x0605F060))
int f_0605E06C(void);
void f_0605E158(void);
void f_0605E1D8(void);
undefined4 f_0605E298(void);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F060(0x3d,0xa28);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E158) void f_0605E158(void)
{
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0x14);
  (*(volatile u32 *)0x06023B04) = 0x988;
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1D8) void f_0605E1D8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_balloon(0x41,4);
  s1st_sound_cmd(0x243);
  x022_actor_hop(0x41,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E298) undefined4 f_0605E298(void)
{
  f_0605E234(0x41);
  return 0;
}


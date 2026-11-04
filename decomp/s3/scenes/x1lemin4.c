/* X1LEMIN4.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E0BC(void);
void f_0605E1F8(void);

ORIG(0x0605E0BC) int f_0605E0BC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x47,7);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x022_say(0x47,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1F8) void f_0605E1F8(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    x022_actor_set_pos(0x4b,0x10000000,0x10000000);
  }
  if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 3U)) {
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
    x022_actor_set_pos(0x49,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 7) {
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 9) {
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E118(void);
int f_0605E174(void);

ORIG(0x0605E118) int f_0605E118(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x48,7);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x98f;
  x022_say(0x48,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E174) int f_0605E174(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x49,7);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x990;
  x022_say(0x49,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}


/* X1SERM23.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FB78 ((s32 (*)())FN(0x0605FB78))
void f_0605E06C(void);
int f_0605E1B8(void);
undefined4 f_0605E1E4(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3f,0x14);
  x022_wait(3);
  iVar1 = x002_flag_test(0x412);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x804);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x97e;
      x022_say(0x3f,0x80);
      x022_wait(10);
      x022_say(-1,0x80);
      iVar1 = x022_give_item_force(0x4a,-1);
      if (iVar1 == -1) {
        s1st_sound_cmd(0x108);
        (*(volatile u32 *)0x06023B04) = 0x9a8;
        x022_say(-1,0x80);
        x002_depot_add(0x4a);
      }
      x002_flag_set(0x804);
      goto LAB_0605e108;
    }
    (*(volatile u32 *)0x06023B04) = 0x980;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x981;
  }
  x022_say(0x3f,0x80);
LAB_0605e108:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1B8) int f_0605E1B8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FB78(0x9a7);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1E4) undefined4 f_0605E1E4(void)
{
  int iVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  iVar1 = x022_actor_get(0x44);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
  }
  return 0;
}


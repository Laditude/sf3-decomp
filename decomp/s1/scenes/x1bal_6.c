/* X1BAL_6.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F66C ((s32 (*)())FN(0x0605F66C))
int f_0605E0B4(void);
undefined4 f_0605E0EC(void);
void f_0605E148(void);

ORIG(0x0605E0B4) int f_0605E0B4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F66C(1,7,0x29,0x2b,5,0x7a5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0EC) undefined4 f_0605E0EC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x002_flag_test(0x406);
  if (iVar2 == 0) {
    f_0605E148();
    x002_flag_set(0x406);
  }
  return 0;
}

ORIG(0x0605E148) void f_0605E148(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x968;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_speed(0x3d,0xa0000,0x50000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x2600000,0x3700000);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_hop(0x3d,1);
  x022_wait(6);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(3);
  x022_actor_turn_to(0x3d,0);
  x022_wait(0x3c);
  x022_say(0x3d,0x80);
  x022_wait(0x1e);
  x002_cutscene_end();
  return;
}


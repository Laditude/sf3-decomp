/* X1S_RM03.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F96C ((s32 (*)())FN(0x0605F96C))
void f_0605E080(void);
int f_0605E154(void);
undefined4 f_0605E180(void);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,0);
  (*(volatile u32 *)0x06023B04) = 0x97b;
  x022_say(0x46,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
  }
  x022_say(0x46,0x80);
  x022_actor_turn_to(0x46,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E154) int f_0605E154(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F96C(0x99b);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E180) undefined4 f_0605E180(void)
{
  int iVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    iVar1 = x022_actor_get(0x3d);
    *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  }
  else {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_anim(0x41,2);
    x022_actor_set_anim(0x42,2);
    x022_actor_set_anim(0x43,2);
    x022_actor_set_anim(0x44,2);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
  }
  return 0;
}


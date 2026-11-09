/* X1SHIEF3.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EFEC ((s32 (*)())FN(0x0605EFEC))
#define f_0605F064 ((s32 (*)())FN(0x0605F064))
undefined4 f_0605E07C(void);

ORIG(0x0605E07C) undefined4 f_0605E07C(void)
{
  int iVar1;
  
  f_0605EFEC(0x5a,0x605f184);
  f_0605EFEC(2,0x605f184);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    x002_prefetch_exit(1);
    x002_cutscene_begin();
    x022_actor_set_pos(0,0x1500000,0x2f00000);
    x022_actor_turn_to(0,0);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x022_camera_follow(0,0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_wait(0x1e);
    x022_actor_turn_to(0,-0x8000);
    x022_wait(10);
    iVar1 = (*(volatile u32 *)0x0603CA80);
    *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0xaaa;
    *(word *)(iVar1 + 2) = 0x5000;
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1500000,0x2500000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0xe70000,0x2500000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0xe70000,0x35f0000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    iVar1 = (*(volatile u32 *)0x0603CA80);
    *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x38e;
    *(word *)(iVar1 + 2) = 0x5000;
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1500000,0x3b50000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1500000,0x3fc0000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    f_0605EFEC(2,0x605f530);
    f_0605F064(2);
    f_0605EFEC(2,0x605f584);
    f_0605EFEC(0x19,0x605f1ac);
    f_0605F064(0x19);
    f_0605EFEC(0x19,0x605f184);
    x022_wait(10);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1500000,0x4600000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  }
  return 0;
}


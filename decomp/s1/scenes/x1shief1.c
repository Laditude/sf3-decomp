/* X1SHIEF1.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F09C ((s32 (*)())FN(0x0605F09C))
#define f_0605F114 ((s32 (*)())FN(0x0605F114))
undefined4 f_0605E07C(void);

ORIG(0x0605E07C) undefined4 f_0605E07C(void)
{
  int iVar1;
  
  f_0605F09C(3,0x605f234);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    x002_cutscene_begin();
    x002_prefetch_exit(1);
    x022_actor_set_pos(0,0x1100000,0x1b00000);
    x022_actor_turn_to(0,0);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x022_camera_follow(0,0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_wait(0x1e);
    iVar1 = (*(volatile u32 *)0x0603CA80);
    *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0xaaa;
    *(word *)(iVar1 + 2) = 0x3000;
    x022_camera_move(0x1100000,-1,0x3300000,1);
    x022_camera_wait();
    x022_wait(0xf);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x022_camera_follow(0,1);
    x022_camera_wait();
    x022_wait(0x28);
    x022_actor_turn_to(0,-0x8000);
    x022_wait(10);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1100000,0x1700000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1b00000,0x1700000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1b00000,0x2100000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1100000,0x2600000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1100000,0x3700000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_wait(0x28);
    x022_actor_turn_to(0,-0x8000);
    x022_wait(10);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1100000,0x3300000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    f_0605F09C(3,0x605f5e0);
    f_0605F114(3);
    f_0605F09C(3,0x605f634);
    x022_wait(10);
    iVar1 = (*(volatile u32 *)0x0603CA80);
    *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x38e;
    *(word *)(iVar1 + 2) = 0x5000;
    x022_wait(0x1e);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1100000,0x3100000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_wait(0x1e);
    f_0605F09C(0x31,0x605f25c);
    f_0605F114(0x31);
    f_0605F09C(0x31,0x605f234);
    x022_wait(10);
    x022_actor_turn_to(0,0);
    x022_wait(0x28);
    x022_actor_boing(0,2);
    x022_wait(0x14);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1100000,0x3b00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  }
  return 0;
}


/* X1SHIEF4.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F13C ((s32 (*)())FN(0x0605F13C))
undefined4 f_0605E07C(void);

ORIG(0x0605E07C) undefined4 f_0605E07C(void)
{
  int iVar1;
  int iVar2;
  word *pwVar3;
  
  x002_cutscene_begin();
  f_0605F13C(0xc,0x605f2d4);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    iVar1 = x005_obj_create(0,0x1700000,0,0x2900000);
    if (iVar1 != 0) {
      *(undefined1 *)(iVar1 + 0x5c) = 4;
      *(undefined2 *)(iVar1 + 8) = 0;
      iVar2 = x002_flag_test(0x51d);
      if (iVar2 != 0) {
        *(word *)(iVar1 + 6) = 0x2800;
      }
      x005_obj_stop(iVar1);
    }
    x022_actor_set_pos(0,0x1700000,0x1b00000);
    x022_actor_turn_to(0,0);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
    x022_camera_follow(0,0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_wait(0x1e);
    iVar2 = x022_actor_get(0);
    if (iVar2 != 0) {
      x022_actor_set_pos(0x3d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
    }
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x1500000,0x1f60000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x9c7;
    x022_say(0x3d,0x80);
    x022_wait(0x14);
    x002_prefetch_exit(1);
    x022_actor_set_anim(0,3);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(0x14);
    iVar2 = x002_flag_test(0x51d);
    if (iVar2 != 0) {
      x002_cutscene_end();
      *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
      return 0;
    }
    x022_actor_set_anim(0x3d,2);
    iVar2 = x022_actor_get(0);
    if (iVar2 != 0) {
      x022_actor_walk_to(0x3d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
    }
    x022_actor_wait_move(0x3d);
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_wait(10);
    x022_actor_turn_to(0,0);
    x022_wait(0x14);
    iVar2 = (*(volatile u32 *)0x0603CA80);
    *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x71c;
    *(word *)(iVar2 + 2) = 0xb000;
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1700000,0x2700000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_wait(0x14);
    s1st_sound_cmd(0x20d);
    pwVar3 = (word *)(iVar1 + 6);
    *pwVar3 = 0x400;
    x022_wait(1);
    *pwVar3 = 0x800;
    x022_wait(1);
    *pwVar3 = 0xc00;
    x022_wait(1);
    *pwVar3 = 0x1000;
    x022_wait(1);
    *pwVar3 = 0x1400;
    x022_wait(1);
    *pwVar3 = 0x1800;
    x022_wait(1);
    *pwVar3 = 0x1c00;
    x022_wait(1);
    *pwVar3 = 0x2000;
    x022_wait(1);
    *pwVar3 = 0x2200;
    x022_wait(1);
    *pwVar3 = 0x2400;
    x022_wait(1);
    *pwVar3 = 0x2500;
    x022_wait(1);
    *pwVar3 = 0x2600;
    x022_wait(1);
    *pwVar3 = 0x2680;
    x022_wait(1);
    *pwVar3 = 0x2780;
    x022_wait(1);
    *pwVar3 = 0x2800;
    x022_wait(1);
    x022_wait(0x32);
    iVar1 = x022_give_item_force(0xad,0);
    if (iVar1 == -1) {
      (*(volatile u32 *)0x06023B04) = 0x9d8;
      x022_say(0x3d,0x80);
      x002_depot_add(0xad);
    }
    x002_flag_set(0x51d);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  }
  x002_cutscene_end();
  return 0;
}


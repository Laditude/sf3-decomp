/* X1FURIN3.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E24C(void);

ORIG(0x0605E24C) undefined4 f_0605E24C(void)
{
  word wVar1;
  undefined2 *puVar2;
  int iVar3;
  int a0;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xe) {
    x002_prefetch_exit(0xf);
    x002_cutscene_begin();
    x022_actor_set_anim(0,0);
    x022_actor_set_pos(0,0x10000000,0x10000000);
    iVar3 = x002_promotion_tier(0);
    a0 = 0x3e;
    if (iVar3 == 0) {
      a0 = 0x3d;
      iVar3 = 0x3e;
    }
    else {
      iVar3 = 0x3d;
    }
    x022_actor_set_pos(iVar3,0x10000000,0x10000000);
    x022_actor_set_anim(a0,4);
    x022_actor_run_script(0x3f,0x60604e0);
    iVar3 = x022_actor_get(0x3f);
    *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
    iVar3 = x022_actor_get(0x3f);
    *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
    puVar2 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0xe000;
    *(*(u16 *volatile *)0x0603CA20) = *puVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_camera_follow(1,0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_wait(0x1e);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_actor_boing(2,1);
    x022_wait(10);
    x022_actor_turn_toward(2,1);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x99e;
    x022_say(2,0x80);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_actor_turn_toward(1,2);
    x022_wait(10);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_wait(10);
    x022_actor_boing(3,1);
    x022_wait(10);
    x022_actor_turn_toward(3,1);
    x022_wait(10);
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_wait(0x1e);
    x022_actor_turn_toward(1,3);
    x022_wait(10);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_wait(10);
    x022_actor_set_anim(3,4);
    x022_actor_wait_anim(3);
    x022_wait(10);
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_set_anim(1,3);
    x022_actor_set_anim(2,3);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(3);
    x022_wait(10);
    x022_actor_turn_to(1,0);
    x022_actor_turn_to(2,0);
    x022_actor_turn_to(3,0);
    x022_wait(0x5a);
    x022_actor_boing(a0,1);
    x022_wait(0x14);
    iVar3 = x002_promotion_tier(0);
    if (iVar3 == 0) {
      wVar1 = 0x800;
    }
    else {
      wVar1 = 0x971;
    }
    x022_say((int)(short)wVar1,0x80);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_actor_boing(2,1);
    x022_actor_boing(3,1);
    x022_wait(0x14);
    x022_actor_set_anim(a0,5);
    x022_actor_wait_anim(a0);
    iVar3 = x022_actor_get(a0);
    if (iVar3 != 0) {
      x022_actor_set_pos(0,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
    }
    x022_actor_set_pos(a0,0x10000000,0x10000000);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_actor_boing(2,1);
    x022_actor_boing(3,1);
    x022_wait(0x14);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_wait(10);
    x022_say(0,0x80);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_actor_boing(2,1);
    x022_actor_boing(3,1);
    x022_wait(0x14);
    iVar3 = x022_actor_get(0);
    *(undefined1 *)(iVar3 + 0x62) = 0;
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x4100000,0x34a0000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_wait(0x1e);
    iVar3 = x022_actor_get(0);
    *(undefined1 *)(iVar3 + 0x62) = 1;
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_wait(10);
    x022_actor_turn_to(0,-0x8000);
    x022_wait(0x14);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_wait(0x1e);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_wait(10);
    x022_actor_boing(2,1);
    x022_actor_boing(3,1);
    x022_wait(10);
    x022_say(2,0x80);
    x022_wait(10);
    x022_actor_turn_toward(0,2);
    x022_wait(10);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_actor_boing(2,1);
    x022_actor_boing(3,1);
    x022_wait(10);
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_turn_toward(0,3);
    x022_wait(10);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_wait(10);
    x022_say(0,0x80);
    x022_wait(10);
    x022_actors_face_each_other(2,3);
    x022_wait(10);
    x022_actor_set_anim(2,3);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(3);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_actor_turn_toward(1,0);
    x022_actor_turn_toward(2,0);
    x022_actor_turn_toward(3,0);
    x022_wait(10);
    x022_actor_set_anim(1,3);
    x022_actor_set_anim(2,3);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(3);
    x022_wait(10);
    x022_say(1,0x80);
    x022_wait(10);
    x022_actor_turn_to(0,-0x8000);
    x022_wait(10);
    x022_actor_set_anim(0,3);
    x022_actor_set_anim(1,3);
    x022_actor_set_anim(2,3);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(3);
    x022_wait(10);
    x022_actor_set_anim(1,2);
    iVar3 = x022_actor_get(0);
    if (iVar3 != 0) {
      x022_actor_walk_to(1,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
    }
    x022_actor_set_anim(2,2);
    iVar3 = x022_actor_get(0);
    if (iVar3 != 0) {
      x022_actor_walk_to(2,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
    }
    x022_actor_set_anim(3,2);
    iVar3 = x022_actor_get(0);
    if (iVar3 != 0) {
      x022_actor_walk_to(3,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
    }
    x022_actor_wait_move(3);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_actor_set_pos(1,0x10000000,0x10000000);
    x022_actor_set_pos(2,0x10000000,0x10000000);
    x022_actor_set_pos(3,0x10000000,0x10000000);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  }
  return 0;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605F9D8) void sc_card_stile_draw(void)
{
    s1st_05544(0x06061040, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605FA00) void sc_card_end_draw(void)
{
    s1st_05544(0x06061060, MEM32(0x06023A18) + 0xA0000);
}

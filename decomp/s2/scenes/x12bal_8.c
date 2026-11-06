/* X12BAL_8.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E070(void);
void f_0605E2B4(void);
void f_0605E3C8(void);
void f_0605E418(void);

ORIG(0x0605E070) int f_0605E070(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x022_actor_get(0x18);
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x97e;
    x022_actors_face_each_other(0x14,0x18);
    x022_actor_stop(0x18);
    *(dword *)(iVar1 + 0x1c) = 0x10000;
    *(dword *)(iVar1 + 0x20) = 0x10000;
    x022_wait(0x3c);
    x022_actor_boing(0x18,2);
    x022_wait(0x14);
    x022_say(0x18,0x80);
    x022_wait(0x1e);
    x022_actor_boing(0x18,2);
    x022_wait(0x14);
    x022_say(0x18,0x80);
    x022_wait(0x1e);
    x022_actor_boing(0x18,3);
    x022_wait(0x14);
    x022_say(0x18,0x80);
    x022_actor_set_anim(0x18,1);
    iVar2 = 0;
    do {
      *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0x1000;
      x022_wait(1);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0x10);
    iVar2 = 0;
    do {
      *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0x1000;
      x022_wait(1);
      iVar2 = iVar2 + 1;
    } while (0xf >= iVar2);
    x022_actor_hop(0x18,((s32)(0xf < iVar2)));
    x022_wait(0x14);
    iVar2 = 0;
    do {
      *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0x1000;
      x022_wait(1);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0x10);
    iVar2 = 0;
    do {
      *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0x1000;
      x022_wait(1);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0x10);
    *(dword *)(iVar1 + 0x2c) = 0xfffb0000;
    x022_wait(0x14);
    iVar2 = 0;
    do {
      *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0x1000;
      x022_wait(1);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0x10);
    *(dword *)(iVar1 + 0x2c) = 0xfff60000;
    x022_wait(10);
    x022_actor_turn_toward(0x18,0x14);
    x022_say(0x18,0x80);
    x022_actor_set_anim(0x18,4);
    x022_actor_wait_anim(0x18);
    x022_say(0x18,0x80);
    x022_actor_set_anim(0x18,3);
    x022_actor_wait_anim(0x18);
    x022_say(0x18,0x80);
    x022_join_force(0x18,1);
    x022_say(0x18,0x80);
    x022_actor_boing(0x14,1);
    x022_wait(10);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x18,3);
    x022_actor_wait_anim(0x18);
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x18,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_wait_move(0x18);
    x022_actor_set_pos(0x18,0x10000000,0x10000000);
    x002_flag_set(0x821);
    x002_flag_set(0x140);
    iVar1 = x002_cutscene_end();
  }
  return iVar1;
}

ORIG(0x0605E2B4) void f_0605E2B4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x985;
  x022_actors_face_each_other(0x14,0x19);
  x022_say(0x19,0x80);
  x022_join_force(0x19,1);
  x022_say(0x19,0x80);
  x022_actor_boing(0x14,1);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x19,0x80);
  x022_actor_set_anim(0x19,3);
  x022_actor_wait_anim(0x19);
  x022_say(0x19,0x80);
  x022_actor_boing(0x14,1);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_set_anim(0x19,3);
  x022_actor_wait_anim(0x19);
  iVar1 = x022_actor_get(0x14);
  if (iVar1 != 0) {
    x022_actor_walk_to(0x19,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_wait_move(0x19);
  x022_actor_set_pos(0x19,0x10000000,0x10000000);
  x002_flag_set(0x822);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3C8) void f_0605E3C8(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97b;
  x022_say(0x18,0x80);
  x002_flag_set(0x827);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E418) void f_0605E418(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97c;
  x022_actor_turn_toward(0x19,0x14);
  x022_say(0x19,0x80);
  x002_flag_set(0x826);
  x002_cutscene_end();
  return;
}


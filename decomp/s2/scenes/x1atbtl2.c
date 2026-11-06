/* X1ATBTL2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_unit_obj ((s32 (*)())0x0605450C)
#define x008_unit_obj_slot ((s32 (*)())0x0605453C)
#define f_0605E414 ((s32 (*)())0x0605E414)
undefined4 f_0605E06C(void);
void f_0605E0F4(int param_1);
void f_0605E190(uint param_1);
void f_0605E258(int param_1);
void f_0605E314(int param_1);
void f_0605E370(void);
void f_0605E3C0(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 9) {
    x002_flag_clear(0x10f);
    x002_flag_clear(0x113);
    x002_cutscene_begin();
    f_0605E414();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605E0F4) void f_0605E0F4(int param_1)
{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  short *psVar4;
  
  if (param_1 != -1) {
    psVar4 = (short *)0x60613ec;
    iVar3 = 0;
    do {
      iVar3 = iVar3 + 1;
      if (*psVar4 == param_1) break;
      psVar4 = psVar4 + 0xe;
    } while (iVar3 < 0x3c);
    iVar3 = x002_promotion_tier(param_1);
    uVar1 = psVar4[iVar3 * 4 + 2];
    uVar2 = psVar4[iVar3 * 4 + 3];
    (*(volatile u32 *)0x06062C40) = (*(volatile u32 *)0x06062C40) + (uint)uVar2 * -0x10;
    s1st_debug_print_hex((*(volatile u32 *)0x06062C40),0x20,2);
    (*(code *)0x2431200)
              ((int)psVar4[1],(*(volatile u32 *)0x06062C40),(uint)uVar1 << 0xb,(uint)uVar2 * 0x10,0x605e0c8,
               (*(volatile u32 *)0x06062C40));
  }
  return;
}

ORIG(0x0605E190) void f_0605E190(uint param_1)
{
  int a0;
  int a0_00;
  int *piVar1;
  
  a0 = x008_unit_obj(param_1);
  if (a0 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
  }
  else {
    x022_camera_move(*(int *)(a0 + 0xc),-1,*(int *)(a0 + 0x14),1);
    x022_camera_wait();
    a0_00 = x005_obj_create(param_1 | 0x1000,*(int *)(a0 + 0xc),*(int *)(a0 + 0x10),
                            *(int *)(a0 + 0x14));
    if ((a0_00 != 0) && (a0 != 0)) {
      x005_obj_set_anim(a0_00,1);
      x005_obj_stop(a0_00);
      piVar1 = (int *)x008_unit_obj_slot(param_1);
      *piVar1 = a0_00;
      x005_obj_free(a0);
    }
    x022_actor_hop(param_1,1);
    x022_wait(5);
    x022_actor_turn_toward(param_1,0x14);
    x022_say(param_1,0x80);
  }
  return;
}

ORIG(0x0605E258) void f_0605E258(int param_1)
{
  int iVar1;
  word wVar2;
  
  iVar1 = x008_unit_obj(param_1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
  }
  else {
    if (*(int *)(iVar1 + 0xc) < (int)0x4c00001) {
      wVar2 = 0xfbbc;
    }
    else {
      wVar2 = 0x444;
    }
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = wVar2;
    x022_camera_move(*(int *)(iVar1 + 0xc),-1,*(int *)(iVar1 + 0x14) - 0xa00000,1);
    x022_actor_set_speed(param_1,0xa0000,0x50000);
    x022_actor_walk_to(param_1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14) - 0xa00000);
    x022_actor_wait_move(param_1);
    x022_actor_hop(param_1,1);
    x022_say(param_1,0x80);
  }
  return;
}

ORIG(0x0605E314) void f_0605E314(int param_1)
{
  int iVar1;
  
  iVar1 = x008_unit_obj(param_1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
  }
  else {
    x022_camera_move(*(int *)(iVar1 + 0xc),-1,*(int *)(iVar1 + 0x14),1);
    x022_camera_wait();
    x022_actor_hop(param_1,1);
    x022_say(param_1,0x80);
  }
  return;
}

ORIG(0x0605E370) void f_0605E370(void)
{
  word *pwVar1;
  undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())x022_camera_move)(0x4d00000,0,0x5500000,0);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xec00;
  pwVar1[1] = 0x888;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  return;
}

ORIG(0x0605E3C0) void f_0605E3C0(void)
{
  word *pwVar1;
  undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())x022_camera_move)(0x5700000,0xff800000,0x5b00000,0);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xf045;
  pwVar1[1] = 0xf778;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  return;
}


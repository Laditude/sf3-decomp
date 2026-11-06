/* X1STRI_H.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E490 ((s32 (*)())0x0605E490)
#define f_0605E710 ((s32 (*)())0x0605E710)
#define f_0605E858 ((s32 (*)())0x0605E858)
int f_0605E090(void);
void f_0605E1D0(word param_1,int param_2,int param_3);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E224(void);
undefined4 f_0605E328(void);
undefined4 f_0605E378(void);
undefined4 f_0605E3C8(void);
void f_0605E424(void);
void f_0605E44C(void);

ORIG(0x0605E090) int f_0605E090(void)
{
  int iVar1;
  int iVar2;
  
  x002_cutscene_begin();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    x022_actors_face_each_other(1,0);
    iVar1 = f_0605E858(1,0xa08);
    iVar2 = (*(volatile u32 *)0x06023B04);
    if (iVar1 != 0) goto LAB_0605e0f6;
    iVar1 = 1;
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x0605FC4C);
  }
  else {
    x022_actors_face_each_other(0x3d,0);
    iVar1 = f_0605E858(0x3d,0x9f6);
    iVar2 = (*(volatile u32 *)0x06023B04);
    if (iVar1 != 0) goto LAB_0605e0f6;
    iVar1 = 0x3d;
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x0605FC4C);
  }
  (*(volatile u32 *)0x0605FC4C) = (*(volatile u32 *)0x06023B04);
  if ((*(volatile u32 *)0x06023B04) != 0) {
    x022_say(iVar1,0x80);
    iVar2 = (*(volatile u32 *)0x06023B04);
  }
LAB_0605e0f6:
  (*(volatile u32 *)0x06023B04) = iVar2;
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605E1D0) void f_0605E1D0(word param_1,int param_2,int param_3)
{
  int iVar1;
  
  if ((param_1 == 0xe1) && (iVar1 = x002_flag_test(0x45e), iVar1 != 0)) {
    f_0605E490();
    x002_remove_item(param_2,param_3);
    x002_flag_set(0x46f);
  }
  return;
}

ORIG(0x0605E224) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E224(void)
{
  int iVar1;
  uint uVar2;
  code *pcVar3;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x390);
  if (iVar1 != 0) {
    x022_cutscene_start(0x605f9f4);
  }
  iVar1 = x002_flag_test(0x45e);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  f_0605E710(0x605fa54);
  (*(volatile u32 *)0x06023AA4) = 0x605fa54;
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    pcVar3 = (code *)0x605e328;
    break;
  case 2:
    pcVar3 = (code *)0x605e378;
    break;
  case 3:
    pcVar3 = (code *)0x605e3c8;
    break;
  case 4:
    pcVar3 = (code *)0x605e424;
    break;
  case 5:
    pcVar3 = (code *)0x605e44c;
    break;
  default:
    goto switchD_0605e27a_default;
  }
  (*pcVar3)();
switchD_0605e27a_default:
  uVar2 = x002_force_nibble_get(0x38);
  if ((uVar2 & 7) != 0) {
    x022_actor_set_anim(0xe,2);
    x022_actor_run_script(0xe,0x605f8bc);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E328) undefined4 f_0605E328(void)
{
  s32 extraout_r0;
  int iVar1;
  undefined4 pipe_r0;
  undefined4 extraout_r0_00;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(0x402);
  if (iVar1 == 0) {
    pipe_r0 = ((s32 (*)())x022_set_talk)(0x605fc60);
    (*(volatile u32 *)0x0605FC4C) = 0x966;
    uVar2 = pipe_r0;
  }
  else {
    extraout_r0 = x022_set_talk(0x605fccc);
    (*(volatile u32 *)0x0605FC4C) = 0x96b;
    uVar2 = extraout_r0_00;
  }
  return uVar2;
}

ORIG(0x0605E378) undefined4 f_0605E378(void)
{
  s32 extraout_r0;
  int iVar1;
  undefined4 pipe_r0;
  undefined4 extraout_r0_00;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(0x41c);
  if (iVar1 == 0) {
    pipe_r0 = ((s32 (*)())x022_set_talk)(0x605fd44);
    (*(volatile u32 *)0x0605FC4C) = 0x982;
    uVar2 = pipe_r0;
  }
  else {
    extraout_r0 = x022_set_talk(0x605fdb0);
    (*(volatile u32 *)0x0605FC4C) = 0x992;
    uVar2 = extraout_r0_00;
  }
  return uVar2;
}

ORIG(0x0605E3C8) undefined4 f_0605E3C8(void)
{
  s32 extraout_r0;
  int iVar1;
  undefined4 pipe_r0;
  undefined4 extraout_r0_00;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(0x464);
  if (iVar1 == 0) {
    pipe_r0 = ((s32 (*)())x022_set_talk)(0x605fe1c);
    (*(volatile u32 *)0x0605FC4C) = 0x997;
    uVar2 = pipe_r0;
  }
  else {
    extraout_r0 = x022_set_talk(0x605fee8);
    (*(volatile u32 *)0x0605FC4C) = 0x9a4;
    (*(volatile u32 *)0x0605FC50) = 0x9b1;
    uVar2 = extraout_r0_00;
  }
  return uVar2;
}

ORIG(0x0605E424) void f_0605E424(void)
{
  undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())x022_set_talk)(0x605ffe4);
  (*(volatile u32 *)0x0605FC4C) = 0x9cc;
  return;
}

ORIG(0x0605E44C) void f_0605E44C(void)
{
  undefined4 pipe_r0;
  
  x022_set_talk(0x60600b0);
  (*(volatile u32 *)0x0605FC4C) = 0x9d8;
  (*(volatile u32 *)0x0605FC50) = 0x9e4;
  pipe_r0 = ((s32 (*)())x022_actor_set_pos)(0x3d,0x10000000,0x10000000);
  return;
}


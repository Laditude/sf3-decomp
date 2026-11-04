/* X1GUILD.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_tex_addr ((s32 (*)())0x06013BEC)
#define f_0605F88C ((s32 (*)())0x0605F88C)
#define f_0605F904 ((s32 (*)())0x0605F904)
void f_0605E06C(void);
void f_0605E114(void);
void f_0605E1EC(void);
void f_0605E2A0(void);
void f_0605E3C0(void);
void f_0605E494(void);
void f_0605E548(void);
void f_0605E5FC(void);
void f_0605E6C0(void);
void f_0605E784(void);
void f_0605E848(void);
undefined4 f_0605E90C(void);
void f_060616F0(undefined4 param_1,uint param_2);
int f_06061BA0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
void f_06061BF0(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5d00000,0x2900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E114) void f_0605E114(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F88C(0x1f5,0x6063074);
  f_0605F88C(0x1f8,0x6063014);
  f_0605F904(0x1f5);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3100000,0x4d00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1EC) void f_0605E1EC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  f_0605F88C(0x23a,0x6063014);
  f_0605F904(0x23a);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_run_script(7,0x6061d94);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2A0) void f_0605E2A0(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  f_0605F88C(0x239,0x6063014);
  f_0605F904(0x239);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5300000,0x2900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3C0) void f_0605E3C0(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_task_remove(0x605e364);
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F88C(0x238,0x6063074);
  f_0605F904(0x238);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4900000,0x4e00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E494) void f_0605E494(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  f_0605F88C(0x1f9,0x6063074);
  f_0605F904(0x1f9);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_run_script(7,0x6061d68);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E548) void f_0605E548(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F88C(0x237,0x6063074);
  f_0605F904(0x237);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_run_script(7,0x6061d3c);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5FC) void f_0605E5FC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F88C(0x1f7,0x6063074);
  f_0605F904(0x1f7);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5500000,0x3300000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6C0) void f_0605E6C0(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605F88C(0x1f6,0x6063014);
  f_0605F904(0x1f6);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5100000,0x4200000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E784) void f_0605E784(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605F88C(500,0x6063014);
  f_0605F904(500);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2d00000,0x3900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E848) void f_0605E848(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xd);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605F88C(0x231,0x6063014);
  f_0605F904(0x231);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2b00000,0x1f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E90C) undefined4 f_0605E90C(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x060658D8) = 0;
  (*(volatile u32 *)0x060658D4) = x022_actor_get(7);
  s1st_task_add(0x605e364,0x100);
  x002_cutscene_end();
  return 0;
}

ORIG(0x060616F0) void f_060616F0(undefined4 param_1,uint param_2)
{
  uint uVar1;
  int iVar2;
  
  uVar1 = param_2 + ((param_2 & 0x80000000) != 0);
  (*(volatile u32 *)0x06065850) =
       ((int)uVar1 >> 1) +
       (((int)uVar1 >> 1) / 0x18 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) * -0x18
  ;
  (*(volatile u32 *)0x0606582C) = (*(volatile u32 *)0x0606355C);
  (*(volatile u32 *)0x06065830) = (*(volatile u32 *)0x06065850) * 0x30 + (*(volatile u32 *)0x0606382C);
  (*(volatile u32 *)0x06065838) = (0x18 - (*(volatile u32 *)0x06065850)) * 0x18;
  (*(volatile u32 *)0x0606583C) = 0;
  param_2 = param_2 * 2;
  (*(volatile u32 *)0x06065844) = (*(volatile u32 *)0x0606355C) + (0x17 - (*(volatile u32 *)0x06065850)) * 0x30;
  (*(volatile u32 *)0x06065848) = (*(volatile u32 *)0x0606382C);
  (*(volatile u32 *)0x0606584C) = (*(volatile u32 *)0x0606382C);
  (*(volatile u32 *)0x06065850) = (*(volatile u32 *)0x06065850) * 0x18;
  (*(volatile u32 *)0x06065854) = 0;
  (*(volatile u32 *)0x06065858) = 0;
  (*(volatile u32 *)0x0606585C) = (*(volatile u32 *)0x0606382C);
  (*(volatile u32 *)0x06065860) = (*(volatile u32 *)0x0606382C);
  (*(volatile u32 *)0x06065864) = (*(volatile u32 *)0x06063830);
  (*(volatile u32 *)0x06065868) = 0x240;
  (*(volatile u32 *)0x0606586C) = 1;
  (*(volatile u32 *)0x06065870) = 0;
  iVar2 = param_2 + ((int)param_2 / 0x18 + ((int)param_2 >> 0x1f) +
                    (uint)((param_2 & 0x80000000) != 0)) * -0x18;
  (*(volatile u32 *)0x06065878) = (*(volatile u32 *)0x06063598);
  (*(volatile u32 *)0x06065874) = (*(volatile u32 *)0x06063830) + iVar2 * 0x30;
  (*(volatile u32 *)0x06065834) = (*(volatile u32 *)0x06065830);
  (*(volatile u32 *)0x0606587C) = s1st_tex_addr(0x19);
  (*(volatile u32 *)0x0606587C) = (*(volatile u32 *)0x0606587C) + iVar2 * 0x30;
  (*(volatile u32 *)0x06065880) = (0x18 - iVar2) * 0x18;
  (*(volatile u32 *)0x06065884) = 4;
  (*(volatile u32 *)0x06065890) = (*(volatile u32 *)0x06063598) + (0x17 - iVar2) * 0x30;
  (*(volatile u32 *)0x0606588C) = (*(volatile u32 *)0x06063830);
  (*(volatile u32 *)0x06065894) = s1st_tex_addr(0x19);
  (*(volatile u32 *)0x06065898) = iVar2 * 0x18;
  (*(volatile u32 *)0x0606589C) = 4;
  return;
}

ORIG(0x06061BA0) int f_06061BA0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5)
{
  int iVar1;
  
  (*(volatile u32 *)0x06066F58) = param_5;
  (*(volatile u8 *)0x06066F5C) = 0;
  (*(volatile u32 *)0x06066F60) = param_1;
  (*(volatile u32 *)0x06066F64) = param_3;
  (*(volatile u32 *)0x06066F68) = param_2;
  (*(volatile u32 *)0x06066F6C) = param_4;
  iVar1 = s1st_task_add(0x6061bf0,0x100);
  return iVar1;
}

ORIG(0x06061BF0) void f_06061BF0(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = (*(volatile u32 *)0x06066F68) - *(int *)((*(volatile u32 *)0x06066F60) + 0xc);
  iVar4 = (*(volatile u32 *)0x06066F64) - *(int *)((*(volatile u32 *)0x06066F60) + 0x10);
  iVar3 = s1st_slMulFX(iVar3,iVar3);
  iVar4 = s1st_slMulFX(iVar4,iVar4);
  iVar1 = s1st_slMulFX(*(int *)((*(volatile u32 *)0x06066F60) + 0x18),*(int *)((*(volatile u32 *)0x06066F60) + 0x18));
  iVar2 = s1st_slMulFX((*(volatile u32 *)0x06066F6C),(*(volatile u32 *)0x06066F6C));
  if (iVar3 + iVar4 < iVar1 + iVar2) {
    if ((*(volatile u8 *)0x06066F5C) != '\0') {
      return;
    }
    (*(volatile u8 *)0x06066F5C) = 1;
    iVar3 = (*(volatile u32 *)0x06066F58);
  }
  else {
    if ((*(volatile u8 *)0x06066F5C) != '\x01') {
      return;
    }
    (*(volatile u8 *)0x06066F5C) = 0;
    iVar3 = 0xfb;
  }
  s1st_sound_cmd(iVar3);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E364(void);

ORIG(0x0605E364) int f_0605E364(void)
{
  if ((*(volatile u32 *)0x060658D8) < 10) {
    (*(volatile u32 *)0x060658D8) = (*(volatile u32 *)0x060658D8) + 1;
  }
  if ((((*(volatile u32 *)0x060658D8) == 10) && (*(int *)((*(volatile u32 *)0x060658D4) + 0xc) + 0xfb9fffffU < 0x3fffff)) &&
     (*(int *)((*(volatile u32 *)0x060658D4) + 0x14) + 0xfb31ffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 7;
    return 10;
  }
  return (*(volatile u32 *)0x060658D8);
}


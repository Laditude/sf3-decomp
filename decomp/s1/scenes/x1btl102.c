/* X1BTL102.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_fade_white ((s32 (*)())0x06014284)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x006_light_set_level ((s32 (*)())0x06043D9C)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_obj_replace ((s32 (*)())0x06054638)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605E258 ((s32 (*)())0x0605E258)
#define f_0605E470 ((s32 (*)())0x0605E470)
#define f_06060450 ((s32 (*)())0x06060450)
#define f_06061EAC ((s32 (*)())0x06061EAC)
undefined1 f_0605E344(int param_1);
undefined4 f_0605E360(int param_1);
void f_0605E714(void);
void f_0605E76C(void);
void f_0605E7A4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E8D0(void);
void f_0605E9B4(void);
undefined4 f_0605EB34(void);
undefined4 f_0605F86C(undefined4 param_1);
undefined4 f_0605FC5C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_06060310(void);
undefined4 f_06060360(void);
undefined4 f_060603B8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_06060504(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_060606F0(int param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_060608F0(undefined2 param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
int f_06061C9C(int param_1);
void f_06061D4C(int param_1,undefined2 *param_2,undefined2 param_3);

ORIG(0x0605E344) undefined1 f_0605E344(int param_1)
{
  if ((int)0xffe7ffff < *(int *)(param_1 + 0x10)) {
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -0x4000;
    return 1;
  }
  return 0;
}

ORIG(0x0605E360) undefined4 f_0605E360(int param_1)
{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x10) + 0xa000;
  *(int *)(param_1 + 0x10) = iVar1;
  if (iVar1 < (int)0xffff0001) {
    return 1;
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  return 0;
}

ORIG(0x0605E714) void f_0605E714(void)
{
  if ((*(volatile s32 *)0x06065674) < (int)0x9800) {
    (*(volatile s32 *)0x06065674) = (*(volatile s32 *)0x06065674) + 0x480;
    (*(volatile u32 *)0x0606567C) = (*(volatile u32 *)0x0606567C) + 0x480;
  }
  (*(volatile s32 *)0x06065678) = (*(volatile s32 *)0x06065678) + 0x400;
  if ((int)0xffff < (*(volatile s32 *)0x06065678)) {
    s1st_task_remove(0x605e714);
  }
  return;
}

ORIG(0x0605E76C) void f_0605E76C(void)
{
  (*(volatile s32 *)0x06065678) = (*(volatile s32 *)0x06065678) + -0xc00;
  if ((*(volatile s32 *)0x06065678) < 1) {
    s1st_task_remove(0x605e76c);
    s1st_task_remove(0x605e5e8);
  }
  return;
}

ORIG(0x0605E7A4) void f_0605E7A4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int a1;
  int unaff_r12;
  int in_pr;
  
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF0) = 0x5f;
  a1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_white(0x5f,(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x006_light_set_level(0x10000);
  x002_flag_set(0x111);
  x012_cost_fill(1,a1,param_3,param_4,in_pr,unaff_r12);
  x002_flag_clear(0x111);
  *(undefined1 *)((*(volatile u32 *)0x06065660) + 0x5c) = 0;
  s1st_task_remove(0x605e3dc);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_task_add(0x605e76c,0x100);
  return;
}

ORIG(0x0605E8D0) void f_0605E8D0(void)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  do {
    iVar2 = uVar3 * 0xc;
    *(dword *)(iVar2 + 0x6065684) = 0x4000000;
    iVar1 = (uVar3 + 1) * -0x50000;
    *(int *)(iVar2 + 0x6065688) = iVar1;
    *(dword *)(iVar2 + 0x606568c) = 0x2040000;
    *(dword *)(iVar2 + 0x6065564) = 0xc000;
    *(dword *)(iVar2 + 0x6065568) = 0x10000;
    *(dword *)(iVar2 + 0x606556c) = 0xc000;
    *(dword *)(iVar2 + 0x60656fc) = 0x3f00000;
    *(int *)(iVar2 + 0x6065700) = iVar1;
    *(dword *)(iVar2 + 0x6065704) = 0x1e40000;
    *(dword *)(iVar2 + 0x60655dc) = 0xc000;
    *(dword *)(iVar2 + 0x60655e0) = 0x10000;
    uVar3 = uVar3 + 1 & 0xff;
    *(dword *)(iVar2 + 0x60655e4) = 0xc000;
  } while (uVar3 < 10);
  (*(volatile u32 *)0x06065558) = f_06061C9C(0x606284c);
  s1st_task_add(0x605e860,0x100);
  (*(volatile u8 *)0x06065670) = 0;
  s1st_task_add(0x605e9b4,0x100);
  return;
}

ORIG(0x0605E9B4) void f_0605E9B4(void)
{
  dword *pdVar1;
  bool bVar2;
  dword *pdVar3;
  int iVar4;
  uint uVar5;
  
  bVar2 = false;
  uVar5 = 0;
  do {
    iVar4 = uVar5 * 0xc;
    pdVar3 = (dword *)(iVar4 + 0x6065684);
    if (*pdVar3 != 0x10000000) {
      s1st_15620();
      s1st_slTranslate(*pdVar3,*(int *)(iVar4 + 0x6065688),*(int *)(iVar4 + 0x606568c));
      s1st_slScale(*(int *)(iVar4 + 0x6065564),*(int *)(iVar4 + 0x6065568),
                   *(int *)(iVar4 + 0x606556c));
      s1st_slPutPolygon(0x606284c);
      s1st_15650();
      bVar2 = true;
    }
    if (*(dword *)(iVar4 + 0x6065688) != 0x10000000) {
      s1st_15620();
      s1st_slTranslate(*(int *)(iVar4 + 0x60656fc),*(int *)(iVar4 + 0x6065700),
                       *(int *)(iVar4 + 0x6065704));
      s1st_slScale(*(int *)(iVar4 + 0x60655dc),*(int *)(iVar4 + 0x60655e0),
                   *(int *)(iVar4 + 0x60655e4));
      s1st_slPutPolygon(0x606284c);
      s1st_15650();
      bVar2 = true;
    }
    pdVar1 = (dword *)(iVar4 + 0x6065700);
    *(dword *)(iVar4 + 0x6065688) = *(int *)(iVar4 + 0x6065688) + 0x10000;
    *pdVar1 = *pdVar1 + 0x10000;
    if ((*(volatile u8 *)0x06065670) < 0x2d) {
      if ((int)0xfffeffff < *(int *)(iVar4 + 0x6065688)) {
        *(dword *)(iVar4 + 0x6065688) = 0xffce0000;
      }
      if ((int)0xfffeffff < (int)*pdVar1) {
        *pdVar1 = 0xffce0000;
      }
    }
    else {
      if ((int)0xfffeffff < *(int *)(iVar4 + 0x6065688)) {
        *pdVar3 = 0x10000000;
        *(dword *)(iVar4 + 0x6065688) = 0xfffe0000;
        *(dword *)(iVar4 + 0x606568c) = 0x10000000;
      }
      if ((int)0xfffeffff < (int)*pdVar1) {
        *(dword *)(iVar4 + 0x60656fc) = 0x10000000;
        *pdVar1 = 0xfffe0000;
        *(dword *)(iVar4 + 0x6065704) = 0x10000000;
      }
    }
    if (uVar5 == 0) {
      (*(volatile u8 *)0x06065670) = (*(volatile u8 *)0x06065670) + 1;
    }
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 10);
  if (!bVar2) {
    s1st_task_remove(0x605e860);
    s1st_task_remove(0x605e9b4);
  }
  return;
}

ORIG(0x0605EB34) undefined4 f_0605EB34(void)
{
  short *psVar1;
  short *psVar2;
  int iVar3;
  int a4;
  dword dVar4;
  word *pwVar5;
  dword dVar6;
  int iVar7;
  int a3;
  dword dVar8;
  dword a2;
  short sVar9;
  int unaff_r14;
  int a1;
  int in_pr;
  int in_stack_ffffffdc;
  
  iVar3 = x002_flag_test(0x411);
  if (iVar3 == 0) {
    iVar3 = x002_get_unit_record(4);
    *(undefined1 *)(iVar3 + 0x96) = 0;
    *(undefined1 *)(iVar3 + 0x97) = 5;
    x007_map_reset();
    x012_range_from_cost(0x6062aa0,0x2d0000);
    (*(code *)0x2431260)(0x437,0x210000);
    x005_sprite_register_sheet(0x210000);
    x002_flag_set(0x131);
    x012_battle_deploy();
    psVar2 = (*(s16 *volatile *)0x0603CA80);
    dVar8 = 0x5900000;
    pwVar5 = (word *)((*(s16 *volatile *)0x0603CA80) + 1);
    *pwVar5 = 0;
    psVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    a4 = (int)*psVar2;
    *pwVar5 = 0x1555;
    *psVar1 = *psVar2;
    iVar7 = 0;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x012_ai_return_home_ex(0x4000000,-1,0x5900000,0,a4,in_stack_ffffffdc);
    x012_e36(4,7);
    x012_e36(0x46,5);
    x012_e36(0x41,0);
    iVar3 = (*(volatile u32 *)0x06023AF4);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x012_list_adjacent(1,iVar3,dVar8,iVar7);
    x012_list_adjacent(0x3d,iVar3,dVar8,iVar7);
    x012_list_adjacent(4,iVar3,dVar8,iVar7);
    x012_e36(0,2);
    x012_AI(0,0x4000000,0x5900000,iVar7,a4);
    x012_e36(0x3d,2);
    dVar8 = 0x5b00000;
    x012_AI(0x3d,0x3e00000,0x5b00000,iVar7,a4);
    x012_e36(1,2);
    x012_AI(1,0x4200000,0x5b00000,iVar7,a4);
    x012_unit_slot_flags(1);
    x012_e36(1,1);
    x012_e36(0,1);
    x012_e36(0x3d,1);
    iVar3 = 1;
    x012_e36(1,1);
    x012_cost_fill(0xf,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x985;
    a1 = 0x80;
    iVar3 = a1;
    x012_e19(-1,0x80,dVar8,iVar7);
    x012_cost_fill(10,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    x012_unit_has_held_triggers(0);
    x012_unit_has_held_triggers(0x3d);
    iVar3 = 1;
    x012_unit_has_held_triggers(1);
    x012_cost_fill(0xf,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    psVar1 = (*(s16 *volatile *)0x0603CA80);
    psVar1[4] = 0;
    psVar1[5] = 2;
    psVar1[6] = 0;
    psVar1[7] = 2;
    psVar1[10] = 0x7fff;
    x012_ai_follow_order(0x20000,0x10000,dVar8,iVar7,a4);
    psVar1 = (*(s16 *volatile *)0x0603CA80);
    sVar9 = (short)a4 - 0xaaa;
    *(*(s16 *volatile *)0x0603CA80) = sVar9;
    psVar1[1] = 0x6000;
    x012_ai_return_home_ex(0x4020000,-1,0x5080000,1,a4,in_stack_ffffffdc);
    x012_occ_clear();
    psVar1 = (*(s16 *volatile *)0x0603CA80);
    dVar8 = 0x4880000;
    iVar7 = 1;
    iVar3 = -1;
    psVar1[8] = 0;
    psVar1[9] = 0xf;
    *(dword *)(psVar1 + 2) = 0xfe800000;
    x012_ai_return_home_ex(0x4020000,-1,0x4880000,1,a4,in_stack_ffffffdc);
    x012_occ_clear();
    x012_cost_fill(0x3c,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    x012_ai_follow_order(0x120000,0x90000,dVar8,iVar7,a4);
    psVar1 = (*(s16 *volatile *)0x0603CA80);
    iVar7 = 1;
    dVar8 = 0x5700000;
    iVar3 = -1;
    psVar1[8] = 0;
    psVar1[9] = 3;
    *(dword *)(psVar1 + 2) = 0xfe000000;
    *psVar1 = (short)a4;
    psVar1[1] = 0x1000;
    x012_ai_return_home_ex(0x4000000,-1,0x5700000,1,a4,in_stack_ffffffdc);
    x012_occ_clear();
    x012_cost_fill(5,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    iVar3 = 1;
    x012_monster(0x3d,1,dVar8,iVar7,a4,in_stack_ffffffdc,in_pr,unaff_r14);
    x012_cost_fill(10,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    x012_unit_slot_param(0x3d);
    iVar3 = -0x8000;
    x012_unit_slot_param(1);
    x012_cost_fill(10,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    iVar3 = 0;
    x012_unit_set_trigger_mask(1,0);
    x012_cost_fill(5,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x986;
    iVar3 = a1;
    x012_e19(1,0x80,dVar8,iVar7);
    x012_cost_fill(10,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    iVar3 = -0x8000;
    x012_unit_slot_param(1);
    x012_cost_fill(10,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    iVar3 = 4;
    x012_e36(0x3d,4);
    x012_cost_fill(10,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x987;
    iVar3 = a1;
    x012_e19(0x3d,0x80,dVar8,iVar7);
    x012_cost_fill(10,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    iVar3 = 4;
    x012_e36(0x3d,4);
    x012_unit_set_ai_mode(0x3d,iVar3);
    x012_cost_fill(10,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    psVar1 = (*(s16 *volatile *)0x0603CA80);
    dVar8 = 0x55e0000;
    iVar3 = 1;
    *(*(s16 *volatile *)0x0603CA80) = sVar9;
    psVar1[1] = 0x6000;
    x012_ai_return_home_ex(0x4140000,-1,0x55e0000,1,a4,in_stack_ffffffdc);
    x012_occ_clear();
    x012_ai_follow_order(0x20000,0x10000,dVar8,iVar3,a4);
    a3 = 1;
    x012_ai_return_home_ex(0x4000000,-1,0x4100000,1,a4,in_stack_ffffffdc);
    f_06060450(0x3e,0x420,0x490);
    f_06060450(0x3f,0x3f0,0x450);
    iVar7 = 0x410;
    f_06060450(0x40, 0x410, 0x410);
    x012_occ_clear();
    dVar8 = 0x50000;
    x012_ai_follow_order(0xa0000,0x50000,iVar7,a3,a4);
    x012_cost_fill(0x1e,dVar8,iVar7,a3,a4,in_stack_ffffffdc);
    iVar3 = 1;
    x012_unit_has_held_triggers(4);
    x012_cost_fill(0x14,iVar3,iVar7,a3,a4,in_stack_ffffffdc);
    iVar3 = 3;
    x012_unit_has_held_triggers(4);
    x012_cost_fill(0x1e,iVar3,iVar7,a3,a4,in_stack_ffffffdc);
    iVar3 = 5;
    x012_e36(4,5);
    x012_unit_set_ai_mode(4,iVar3);
    x012_cost_fill(0x1e,iVar3,iVar7,a3,a4,in_stack_ffffffdc);
    iVar3 = 0x3d;
    x012_unit_set_trigger_mask(4,0x3d);
    x012_cost_fill(0x28,iVar3,iVar7,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x988;
    iVar3 = a1;
    x012_e19(4,0x80,iVar7,a3);
    x012_cost_fill(10,iVar3,iVar7,a3,a4,in_stack_ffffffdc);
    iVar3 = 0x44;
    x012_unit_set_trigger_mask(4,0x44);
    x012_cost_fill(10,iVar3,iVar7,a3,a4,in_stack_ffffffdc);
    iVar3 = 0;
    FUN_06070474(4, 0x0);
    x012_cost_fill(10,iVar3,iVar7,a3,a4,in_stack_ffffffdc);
    iVar3 = 2;
    x012_unit_has_held_triggers(4);
    x012_cost_fill(10,iVar3,iVar7,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x989;
    iVar3 = a1;
    x012_e19(4,0x80,iVar7,a3);
    x012_cost_fill(10,iVar3,iVar7,a3,a4,in_stack_ffffffdc);
    dVar4 = 0x1e0000;
    dVar8 = 0x3c0000;
    x012_ai_follow_order(0x3c0000,0x1e0000,iVar7,a3,a4);
    iVar3 = x012_occ_build(dVar8,dVar4);
    *(undefined1 *)(iVar3 + 0x5d) = 0;
    psVar1 = (*(s16 *volatile *)0x0603CA80);
    iVar3 = 1;
    *(*(s16 *volatile *)0x0603CA80) = (short)a4;
    psVar1[1] = 0x3111;
    x012_ai_strategy_magic(0x44,1,iVar7,a3,a4,in_stack_ffffffdc);
    x012_occ_clear();
    x012_cost_fill(0x19,iVar3,iVar7,a3,a4,in_stack_ffffffdc);
    x012_e36(4,1);
    iVar3 = 3;
    x012_e36(0x45,3);
    x012_unit_set_ai_mode(0x45,iVar3);
    x012_cost_fill(10,iVar3,iVar7,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x98a;
    x012_e19(0x45,0x80,iVar7,a3);
    dVar4 = 0x2500000;
    dVar8 = 0x4000000;
    x012_AI(0x44,0x4000000,0x2500000,a3,a4);
    x012_unit_slot_flags(0x44);
    x012_cost_fill(5,dVar8,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = x012_unit_path_to(0x42,dVar8,dVar4,a3,a4,in_stack_ffffffdc);
    *(undefined1 *)(iVar3 + 0x62) = 0;
    a2 = 0x1f00000;
    dVar4 = 0x4000000;
    dVar8 = a2;
    x012_AI(0x42,0x4000000,0x1f00000,a3,a4);
    x012_unit_slot_flags(0x42);
    x012_cost_fill(0x14,dVar4,dVar8,a3,a4,in_stack_ffffffdc);
    iVar3 = x012_unit_path_to(0x43,dVar4,dVar8,a3,a4,in_stack_ffffffdc);
    *(undefined1 *)(iVar3 + 0x62) = 0;
    dVar6 = 0x2100000;
    dVar4 = 0x3f00000;
    dVar8 = dVar4;
    x012_AI(0x43,0x3f00000,0x2100000,a3,a4);
    x012_unit_slot_flags(0x43);
    x012_cost_fill(5,dVar8,dVar6,a3,a4,in_stack_ffffffdc);
    iVar3 = -0x6aab;
    x012_unit_slot_param(0x44);
    x012_cost_fill(10,iVar3,dVar6,a3,a4,in_stack_ffffffdc);
    iVar3 = 2;
    x012_unit_has_held_triggers(0x43);
    x012_cost_fill(0x14,iVar3,dVar6,a3,a4,in_stack_ffffffdc);
    dVar6 = 0x2000000;
    dVar8 = dVar4;
    x012_AI(0x43,0x3f00000,0x2000000,a3,a4);
    x012_unit_slot_flags(0x43);
    x012_cost_fill(0x14,dVar8,dVar6,a3,a4,in_stack_ffffffdc);
    dVar6 = 0x1f80000;
    dVar8 = dVar4;
    x012_AI(0x43,0x3f00000,0x1f80000,a3,a4);
    x012_unit_slot_flags(0x43);
    x012_cost_fill(0x14,dVar8,dVar6,a3,a4,in_stack_ffffffdc);
    dVar8 = dVar4;
    x012_AI(0x43,0x3f00000,0x1f00000,a3,a4);
    x012_unit_slot_flags(0x43);
    x012_cost_fill(0x14,dVar8,a2,a3,a4,in_stack_ffffffdc);
    dVar6 = 0x1e80000;
    dVar8 = dVar4;
    x012_AI(0x43,0x3f00000,0x1e80000,a3,a4);
    x012_unit_slot_flags(0x43);
    x012_cost_fill(0x14,dVar8,dVar6,a3,a4,in_stack_ffffffdc);
    dVar8 = 0x1e00000;
    x012_AI(0x43,0x3f00000,0x1e00000,a3,a4);
    x012_unit_slot_flags(0x43);
    x012_cost_fill(0x2d,dVar4,dVar8,a3,a4,in_stack_ffffffdc);
    iVar3 = 2;
    x012_unit_has_held_triggers(0x42);
    x012_cost_fill(10,iVar3,dVar8,a3,a4,in_stack_ffffffdc);
    iVar3 = 0x42;
    x012_unit_set_trigger_mask(0x44,0x42);
    x012_cost_fill(0xf,iVar3,dVar8,a3,a4,in_stack_ffffffdc);
    dVar4 = 0x2000000;
    dVar8 = 0x4000000;
    x012_AI(0x42,0x4000000,0x2000000,a3,a4);
    x012_unit_slot_flags(0x42);
    x012_cost_fill(10,dVar8,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x98b;
    iVar3 = a1;
    x012_e19(0x42,0x80,dVar4,a3);
    x012_cost_fill(0x14,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 6;
    x012_e36(0x46,6);
    x012_unit_set_ai_mode(0x46,iVar3);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 0x44;
    x012_unit_set_trigger_mask(0x45,0x44);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 0x45;
    x012_unit_set_trigger_mask(0x44,0x45);
    x012_cost_fill(0x14,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 3;
    x012_e36(0x44,3);
    x012_unit_set_ai_mode(0x44,iVar3);
    x012_cost_fill(0xf,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 3;
    x012_e36(0x45,3);
    x012_unit_set_ai_mode(0x45,iVar3);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x98c;
    iVar3 = a1;
    x012_e19(0x45,0x80,dVar4,a3);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    x012_unit_slot_param(0x45);
    iVar3 = -0x8000;
    x012_unit_slot_param(0x44);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    x012_e36(0x45,5);
    x005_obj_set_script((*(volatile u32 *)0x06065554),0x60620a4);
    ((s32 (*)())f_0605E470)();
    dVar8 = 0x60621e8;
    x012_path_dirs(0x45,0x60621e8,dVar4,a3,a4,in_stack_ffffffdc);
    x012_ai_return_home(0x45,dVar8,dVar4,a3,a4);
    (*(code *)0x2718428)(0x45,1);
    x005_obj_set_script((*(volatile u32 *)0x06065554),0x606215c);
    dVar8 = 0x60621fc;
    x012_path_dirs(0x45,0x60621fc,dVar4,a3,a4,in_stack_ffffffdc);
    x012_cost_fill(10,dVar8,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x46);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 6;
    x012_e36(0x46,6);
    x012_unit_set_ai_mode(0x46,iVar3);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x98d;
    iVar3 = a1;
    x012_e19(0x46,0x80,dVar4,a3);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    FUN_06070474(0x45,0);
    x012_unit_has_held_triggers(0x45);
    iVar3 = 1;
    x012_e36(0x45,1);
    x012_cost_fill(0xf,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    x012_path_dirs(0x45,0x60621fc,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 0x46;
    x012_unit_set_trigger_mask(0x45,0x46);
    x012_cost_fill(0x1e,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x98e;
    iVar3 = a1;
    x012_e19(0x45,0x80,dVar4,a3);
    x012_cost_fill(0x1e,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = -0x8000;
    x012_unit_slot_param(0x45);
    x012_cost_fill(5,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x98f;
    iVar3 = a1;
    x012_e19(0x45,0x80,dVar4,a3);
    x012_cost_fill(0x32,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x990;
    iVar3 = a1;
    x012_e19(0x41,0x80,dVar4,a3);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x42);
    x012_cost_fill(0x1e,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x991;
    iVar3 = a1;
    x012_e19(0x42,0x80,dVar4,a3);
    x012_cost_fill(0xf,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 0x45;
    x012_monster(0x44,0x45,dVar4,a3,a4,in_stack_ffffffdc,in_pr,unaff_r14);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    x012_unit_set_trigger_mask(0x45,0x41);
    iVar3 = 0x41;
    x012_unit_set_trigger_mask(0x44,0x41);
    x012_cost_fill(5,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 1;
    x012_ai_strategy_magic(0x41,1,dVar4,a3,a4,in_stack_ffffffdc);
    x012_occ_clear();
    x012_cost_fill(0x1e,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    x012_e36(0x41,2);
    iVar3 = 0x41;
    x012_unit_set_trigger_mask(4,0x41);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 2;
    x012_unit_has_held_triggers(0x41);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x992;
    x012_e19(0x41,0x80,dVar4,a3);
    x012_unit_slot_param(0x45);
    iVar3 = -0x8000;
    x012_unit_slot_param(0x44);
    x012_cost_fill(0x14,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x993;
    iVar3 = a1;
    x012_e19(0x45,0x80,dVar4,a3);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 5;
    x012_e36(0x45,5);
    x012_unit_set_ai_mode(0x45,iVar3);
    f_0605E8D0();
    x012_ai_strategy_magic(0x44,1,dVar4,a3,a4,in_stack_ffffffdc);
    (*(code *)0x2718428)(0x42,1);
    iVar3 = 1;
    (*(code *)0x2718428)(0x43);
    s1st_sound_cmd(0x246);
    x012_cost_fill(3,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    s1st_sound_cmd(0x246);
    x012_occ_clear();
    x012_cost_fill(0xf,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    x012_path_dirs(0x42,0x6061fb4,dVar4,a3,a4,in_stack_ffffffdc);
    x012_path_dirs(0x43,0x6061fb4,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x994;
    iVar3 = a1;
    x012_e19(0x42,0x80,dVar4,a3);
    x012_ai_return_home(0x43,iVar3,dVar4,a3,a4);
    dVar4 = 0x10000000;
    x012_ai_strategy_item(0x42,0x10000000,0x10000000,a3,a4);
    x012_ai_strategy_item(0x43,0x10000000,0x10000000,a3,a4);
    (*(code *)0x2718428)(0x45,0);
    x005_obj_set_script((*(volatile u32 *)0x06065554),0x6062180);
    ((s32 (*)())f_0605E7A4)();
    dVar8 = 0x6062294;
    x012_path_dirs(0x45,0x6062294,dVar4,a3,a4,in_stack_ffffffdc);
    x012_ai_return_home(0x45,dVar8,dVar4,a3,a4);
    x012_e36(0x45,1);
    (*(volatile u32 *)0x06023B04) = 0x995;
    iVar3 = a1;
    x012_e19(0x41,0x80,dVar4,a3);
    x012_list_adjacent(0x44,iVar3,dVar4,a3);
    (*(volatile u32 *)0x06023B04) = 0x996;
    iVar3 = a1;
    x012_e19(0x3d,0x80,dVar4,a3);
    x012_cost_fill(0xf,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    x012_unit_has_held_triggers(0x44);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x45);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    x012_unit_set_trigger_mask(0x44,0x45);
    iVar3 = 0x44;
    x012_unit_set_trigger_mask(0x45,0x44);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x997;
    iVar3 = a1;
    x012_e19(0x44,0x80,dVar4,a3);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 3;
    x012_e36(0x45,3);
    x012_unit_set_ai_mode(0x45,iVar3);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x998;
    x012_e19(0x45,0x80,dVar4,a3);
    x012_unit_slot_param(0x44);
    iVar3 = 0;
    x012_unit_slot_param(0x45);
    x012_cost_fill(0x1e,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 4;
    x012_e36(0x44,4);
    x012_unit_set_ai_mode(0x44,iVar3);
    (*(volatile u32 *)0x06023B04) = 0x999;
    iVar3 = a1;
    x012_e19(0x44,0x80,dVar4,a3);
    x012_cost_fill(0x1e,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x99a;
    x012_e19(4,0x80,dVar4,a3);
    iVar3 = 0x44;
    x012_unit_set_trigger_mask(4,0x44);
    x012_cost_fill(0x14,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    x012_unit_has_held_triggers(0x44);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x45);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 1;
    x012_ai_strategy_magic(4,1,dVar4,a3,a4,in_stack_ffffffdc);
    x012_occ_clear();
    x012_cost_fill(5,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x99b;
    iVar3 = a1;
    x012_e19(4,0x80,dVar4,a3);
    x012_cost_fill(0x14,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 1;
    x012_ai_strategy_magic(0x44,1,dVar4,a3,a4,in_stack_ffffffdc);
    x012_occ_clear();
    x012_cost_fill(0xf,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    x012_unit_set_trigger_mask(0x44,0x45);
    iVar3 = 0x44;
    x012_unit_set_trigger_mask(0x45,0x44);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x99c;
    x012_e19(0x44,0x80,dVar4,a3);
    iVar3 = 3;
    x012_e36(0x45,3);
    x012_unit_set_ai_mode(0x45,iVar3);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x99d;
    iVar3 = a1;
    x012_e19(0x45,0x80,dVar4,a3);
    x012_cost_fill(0xf,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    iVar3 = 3;
    x012_e36(0x44,3);
    x012_unit_set_ai_mode(0x44,iVar3);
    iVar3 = 3;
    x012_e36(0x45,3);
    x012_unit_set_ai_mode(0x45,iVar3);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    x012_unit_slot_param(0x44);
    iVar3 = 0;
    x012_unit_slot_param(0x45);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x99e;
    x012_e19(0x3d,0x80,dVar4,a3);
    x012_unit_set_trigger_mask(0,0x3d);
    iVar3 = 0x3d;
    x012_unit_set_trigger_mask(1,0x3d);
    x012_cost_fill(10,iVar3,dVar4,a3,a4,in_stack_ffffffdc);
    dVar8 = 0x5500000;
    iVar7 = 1;
    iVar3 = -1;
    (*(s16 *volatile *)0x0603CA80)[1] = 0x1555;
    x012_ai_return_home_ex(0x4000000,-1,0x5500000,1,a4,in_stack_ffffffdc);
    x012_occ_clear();
    x012_cost_fill(0xf,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    iVar3 = 4;
    x012_e36(0x3d,4);
    x012_unit_set_ai_mode(0x3d,iVar3);
    x012_list_adjacent(1,iVar3,dVar8,iVar7);
    (*(volatile u32 *)0x06023B04) = 0x99f;
    iVar3 = a1;
    x012_e19(0x3d,0x80,dVar8,iVar7);
    x012_cost_fill(10,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    x012_e36(0x3d,2);
    dVar8 = 0x5700000;
    x012_AI(0x3d,0x3e00000,0x5700000,iVar7,a4);
    x012_unit_slot_flags(0x3d);
    iVar3 = 1;
    x012_e36(0x3d,1);
    x012_cost_fill(0xf,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    iVar3 = 2;
    x012_unit_has_held_triggers(0x3d);
    x012_cost_fill(0x14,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    x012_unit_has_held_triggers(0);
    FUN_06070474(0,0);
    x012_unit_has_held_triggers(1);
    iVar3 = 0;
    FUN_06070474(1, 0x0);
    x012_cost_fill(10,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    iVar3 = 1;
    x012_monster(0,1,dVar8,iVar7,a4,in_stack_ffffffdc,in_pr,unaff_r14);
    x012_cost_fill(0xf,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    x012_unit_set_trigger_mask(1,0x3d);
    iVar3 = 0x3d;
    x012_unit_set_trigger_mask(0,0x3d);
    x012_cost_fill(0x1e,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    iVar3 = 4;
    x012_e36(1,4);
    x012_unit_set_ai_mode(1,iVar3);
    x012_cost_fill(10,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x9a0;
    x012_e19(1,0x80,dVar8,iVar7);
    x012_cost_fill(0x14,a1,dVar8,iVar7,a4,in_stack_ffffffdc);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x3d);
    x012_cost_fill(0xf,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    iVar3 = 0;
    x012_unit_set_trigger_mask(0x3d,0);
    x012_cost_fill(0x14,iVar3,dVar8,iVar7,a4,in_stack_ffffffdc);
    (*(volatile u32 *)0x06023B04) = 0x9a1;
    x012_e19(0x3d,0x80,dVar8,iVar7);
    (*(code *)0x2431250)(0x153,0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    iVar3 = x002_flag_test(0x131);
    if (iVar3 != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
    x002_flag_set(0x411);
  }
  return 0;
}

ORIG(0x0605F86C) undefined4 f_0605F86C(undefined4 param_1)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  int a3;
  int unaff_r14;
  int a1;
  int in_pr;
  
  (*(volatile u32 *)0x06065774) = param_1;
  iVar1 = x002_flag_test(0x416);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x114), iVar1 != 0)) {
    iVar1 = x002_flag_test(0x417);
    if (iVar1 == 0) {
      x002_cutscene_begin();
      iVar1 = 1;
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
      x012_ai_return_home_ex(0x4000000,-1,0x2800000,1,in_pr,unaff_r14);
      x012_occ_clear();
      x012_AI(0x8a,0x4100000,0x1b00000,iVar1,in_pr);
      x012_AI(0x8c,0x3d00000,0x2700000,iVar1,in_pr);
      dVar3 = 0x2900000;
      x012_AI(0x8b,0x3d00000,0x2900000,iVar1,in_pr);
      dVar2 = 0x3f00000;
      x012_AI(0x8d,0x3f00000,0x2900000,iVar1,in_pr);
      x012_cost_fill(8,dVar2,dVar3,iVar1,in_pr,unaff_r14);
      x012_AI(0x8c,0x3d00000,0x2500000,iVar1,in_pr);
      x012_AI(0x8b,0x3d00000,0x2700000,iVar1,in_pr);
      x012_AI(0x8d,0x3d00000,0x2900000,iVar1,in_pr);
      x012_unit_slot_flags(0x8d);
      x012_AI(0x8c,0x3d00000,0x1f00000,iVar1,in_pr);
      x012_AI(0x8b,0x3d00000,0x2100000,iVar1,in_pr);
      x012_AI(0x8d,0x3d00000,0x2300000,iVar1,in_pr);
      x012_unit_slot_flags(0x8d);
      x012_AI(0x8c,0x3f00000,0x1f00000,iVar1,in_pr);
      x012_AI(0x8b,0x3d00000,0x1f00000,iVar1,in_pr);
      x012_AI(0x8d,0x3d00000,0x2100000,iVar1,in_pr);
      x012_unit_slot_flags(0x8d);
      x012_AI(0x8c,0x4100000,0x1f00000,iVar1,in_pr);
      x012_AI(0x8b,0x3f00000,0x1f00000,iVar1,in_pr);
      x012_AI(0x8d,0x3d00000,0x1f00000,iVar1,in_pr);
      x012_unit_slot_flags(0x8d);
      x012_unit_slot_param(0x8a);
      x012_unit_slot_param(0x8c);
      x012_unit_slot_param(0x8b);
      x012_unit_slot_param(0x8d);
      FUN_06070480(0x8a);
      FUN_06070480(0x8c);
      FUN_06070480(0x8b);
      FUN_06070480(0x8d);
      x002_flag_set(0x417);
      x002_cutscene_end();
    }
    else {
      x002_cutscene_begin();
      dVar2 = 0x2800000;
      a3 = 1;
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
      x012_ai_return_home_ex(0x4000000,-1,0x2800000,1,in_pr,unaff_r14);
      x012_occ_clear();
      iVar1 = 0;
      x012_unit_slot_param(0x8a);
      x012_cost_fill(10,iVar1,dVar2,a3,in_pr,unaff_r14);
      (*(volatile u32 *)0x06023B04) = 0x9ae;
      a1 = 0x80;
      iVar1 = a1;
      x012_e19(0x8a,0x80,dVar2,a3);
      x012_cost_fill(5,iVar1,dVar2,a3,in_pr,unaff_r14);
      iVar1 = -0x8000;
      x012_unit_slot_param(0x8a);
      x012_cost_fill(10,iVar1,dVar2,a3,in_pr,unaff_r14);
      dVar3 = 0xb00000;
      dVar2 = 0x4100000;
      x012_AI(0x8a,0x4100000,0xb00000,a3,in_pr);
      x012_cost_fill(0x1e,dVar2,dVar3,a3,in_pr,unaff_r14);
      iVar1 = 0;
      FUN_06070474(0x8b, 0x0);
      x012_cost_fill(0xf,iVar1,dVar3,a3,in_pr,unaff_r14);
      iVar1 = 2;
      x012_unit_has_held_triggers(0x8b);
      x012_cost_fill(10,iVar1,dVar3,a3,in_pr,unaff_r14);
      (*(volatile u32 *)0x06023B04) = 0x9af;
      iVar1 = a1;
      x012_e19(0x8b,0x80,dVar3,a3);
      x012_cost_fill(5,iVar1,dVar3,a3,in_pr,unaff_r14);
      iVar1 = 2;
      x012_unit_has_held_triggers(0x8b);
      x012_cost_fill(10,iVar1,dVar3,a3,in_pr,unaff_r14);
      iVar1 = 3;
      x012_e36(0x8b,3);
      x012_unit_set_ai_mode(0x8b,iVar1);
      (*(volatile u32 *)0x06023B04) = 0x9b0;
      x012_e19(0x8b,0x80,dVar3,a3);
      x012_cost_fill(0xf,a1,dVar3,a3,in_pr,unaff_r14);
      x012_AI(0x8c,0x4100000,0xb00000,a3,in_pr);
      x012_AI(0x8b,0x3f00000,0xb00000,a3,in_pr);
      dVar2 = 0x3d00000;
      dVar3 = 0xb00000;
      x012_AI(0x8d,0x3d00000,0xb00000,a3,in_pr);
      x012_cost_fill(0x3c,dVar2,dVar3,a3,in_pr,unaff_r14);
      dVar2 = 0x10000000;
      x012_ai_strategy_item(0x8a,0x10000000,0x10000000,a3,in_pr);
      x012_ai_strategy_item(0x8c,0x10000000,0x10000000,a3,in_pr);
      x012_ai_strategy_item(0x8b,0x10000000,0x10000000,a3,in_pr);
      x012_ai_strategy_item(0x8d,0x10000000,0x10000000,a3,in_pr);
      FUN_06070480(0x8a);
      FUN_06070480(0x8c);
      FUN_06070480(0x8b);
      FUN_06070480(0x8d);
      x007_unit_obj_replace(0x8a,dVar2);
      iVar1 = x002_get_unit_record(0x8a);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      iVar1 = x002_get_unit_record(0x8a);
      *(undefined1 *)(iVar1 + 0x98) = 0;
      x007_unit_obj_replace(0x8c,dVar2);
      iVar1 = x002_get_unit_record(0x8c);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      iVar1 = x002_get_unit_record(0x8c);
      *(undefined1 *)(iVar1 + 0x98) = 0;
      x007_unit_obj_replace(0x8b,dVar2);
      iVar1 = x002_get_unit_record(0x8b);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      iVar1 = x002_get_unit_record(0x8b);
      *(undefined1 *)(iVar1 + 0x98) = 0;
      x007_unit_obj_replace(0x8d,dVar2);
      iVar1 = x002_get_unit_record(0x8d);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      iVar1 = x002_get_unit_record(0x8d);
      *(undefined1 *)(iVar1 + 0x98) = 0;
      x002_cutscene_end();
      x002_flag_set(0x416);
    }
  }
  return 0;
}

ORIG(0x0605FC5C) undefined4 f_0605FC5C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int unaff_r9;
  int in_pr;
  
  f_06061EAC();
  iVar1 = x002_flag_test(0x412);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x8e);
    if (*(short *)(iVar1 + 0x82) < 1) {
      x002_cutscene_begin();
      x012_ai_strategy_magic(0x8e,1,param_3,param_4,in_pr,unaff_r9);
      x012_occ_clear();
      (*(volatile u32 *)0x06023B04) = 0x9a2;
      x012_e19(0x8e,0x80,param_3,param_4);
      x002_cutscene_end();
      x002_flag_set(0x412);
    }
  }
  iVar1 = x002_flag_test(0x413);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(4);
    if (*(short *)(iVar1 + 0x82) < 1) {
      x002_cutscene_begin();
      x012_ai_strategy_magic(4,1,param_3,param_4,in_pr,unaff_r9);
      x012_occ_clear();
      (*(volatile u32 *)0x06023B04) = 0x9a3;
      x012_e19(4,0x80,param_3,param_4);
      x002_cutscene_end();
      x002_flag_set(0x413);
    }
  }
  iVar1 = f_0605E258();
  if (iVar1 != 0) {
    iVar1 = x002_get_unit_record(0x8e);
    *(undefined1 *)(iVar1 + 0x99) = 0;
    *(undefined2 *)(iVar1 + 0x82) = 0;
  }
  return 0;
}

ORIG(0x06060310) undefined4 f_06060310(void)
{
  x002_flag_clear(0x412);
  x002_flag_clear(0x413);
  x002_flag_clear(0x414);
  x002_flag_clear(0x415);
  x002_flag_clear(0x416);
  x002_flag_clear(0x417);
  x002_force_set(4,0);
  return 0;
}

ORIG(0x06060360) undefined4 f_06060360(void)
{
  x002_flag_clear(0x412);
  x002_flag_clear(0x413);
  x002_flag_clear(0x414);
  x002_flag_clear(0x415);
  x002_flag_clear(0x416);
  x002_flag_clear(0x417);
  x002_force_set(4,0);
  return 0;
}

ORIG(0x060603B8) undefined4 f_060603B8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x412);
  if (((iVar1 == 0) && (iVar1 = x002_flag_test(0x414), iVar1 == 0)) ||
     ((iVar1 = x002_flag_test(0x413), iVar1 == 0 && (iVar1 = x002_flag_test(0x10), iVar1 == 0)))) {
    iVar1 = x002_flag_test(0x202);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x9b9;
      goto LAB_06060404;
    }
  }
  (*(volatile u32 *)0x06023B04) = 0x9ba;
LAB_06060404:
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x06060504) int f_06060504(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword a1;
  int a2;
  int a3;
  int a1_00;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x415);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(4);
    *(undefined1 *)(iVar1 + 0x96) = 1;
    *(undefined1 *)(iVar1 + 0x97) = 0;
    iVar1 = x002_get_unit_record(0x8e);
    *(undefined1 *)(iVar1 + 0x96) = 1;
    *(undefined1 *)(iVar1 + 0x97) = 0;
    (*(volatile u16 *)0x060654CC) = 4;
    (*(volatile u16 *)0x060654CE) = 1;
    (*(volatile u16 *)0x060654D0) = 0xffff;
    x002_cutscene_begin();
    x012_range_from_cost(0x60654cc,0x2d0000);
    x012_ai_strategy_magic(4,1,param_3,param_4,in_pr,unaff_r14);
    x012_occ_clear();
    a3 = 0;
    a2 = -1;
    x012_ai_return_home_ex(-1,-1,-1,0,in_pr,unaff_r14);
    iVar1 = (*(volatile u32 *)0x06065774);
    x012_unit_set_trigger_mask(4,(*(volatile u32 *)0x06065774));
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    (*(volatile u32 *)0x06023B04) = 0x9a7;
    a1_00 = 0x80;
    x012_e19(4,0x80,a2,a3);
    a1 = 0x6064484;
    x012_path_dirs(4,0x6064484,a2,a3,in_pr,unaff_r14);
    x012_ai_return_home(4,a1,a2,a3,in_pr);
    x012_cost_fill(10,a1,a2,a3,in_pr,unaff_r14);
    (*(volatile u32 *)0x06023B04) = 0x9a8;
    iVar1 = a1_00;
    x012_e19(4,0x80,a2,a3);
    x012_cost_fill(5,iVar1,a2,a3,in_pr,unaff_r14);
    (*(volatile u32 *)0x06023B04) = 0x9a9;
    iVar1 = a1_00;
    x012_e19(0x3c,0x80,a2,a3);
    x012_cost_fill(5,iVar1,a2,a3,in_pr,unaff_r14);
    (*(volatile u32 *)0x06023B04) = 0x9aa;
    iVar1 = a1_00;
    x012_e19(4,0x80,a2,a3);
    x012_cost_fill(5,iVar1,a2,a3,in_pr,unaff_r14);
    (*(volatile u32 *)0x06023B04) = 0x9b3;
    iVar1 = a1_00;
    x012_e19(0,0x80,a2,a3);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    s1st_load_wait();
    iVar1 = x012_unit_path_to(4,iVar1,a2,a3,in_pr,unaff_r14);
    x005_obj_set_sprite(iVar1,-1);
    iVar1 = 3;
    x012_e36(4,3);
    x012_unit_set_ai_mode(4,iVar1);
    x012_cost_fill(5,iVar1,a2,a3,in_pr,unaff_r14);
    (*(volatile u32 *)0x06023B04) = 0x9ab;
    x012_e19(4,0x80,a2,a3);
    x012_cost_fill(5,a1_00,a2,a3,in_pr,unaff_r14);
    (*(code *)0x27180e0)(4,1);
    iVar1 = x002_get_unit_record(4);
    *(undefined1 *)(iVar1 + 0x96) = 0;
    (*(volatile u32 *)0x06023B04) = 0x9ad;
    x012_e19(4,0x80,a2,a3);
    (*(code *)0x2718184)(4);
    x002_scene_load_files(99);
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x415);
  }
  return iVar1;
}

ORIG(0x060606F0) int f_060606F0(int param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int a2;
  dword a2_00;
  int a3;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x414);
  if (iVar1 == 0) {
    (*(volatile u16 *)0x060654D4) = (undefined2)param_1;
    (*(volatile u16 *)0x060654D6) = 1;
    (*(volatile u16 *)0x060654D8) = 0xffff;
    x002_cutscene_begin();
    x012_range_from_cost(0x60654d4,0x2d0000);
    x012_ai_strategy_magic(0x8e,1,param_3,param_4,in_pr,unaff_r14);
    x012_occ_clear();
    a3 = 0;
    a2 = -1;
    x012_ai_return_home_ex(-1,-1,-1,0,in_pr,unaff_r14);
    iVar1 = param_1;
    x012_unit_set_trigger_mask(0x8e,param_1);
    x012_cost_fill(0xf,iVar1,a2,a3,in_pr,unaff_r14);
    (*(volatile u32 *)0x06023B04) = 0x9a4;
    iVar1 = 0x80;
    x012_e19(0x8e,0x80,a2,a3);
    s1st_load_wait();
    iVar1 = x012_unit_path_to(param_1,iVar1,a2,a3,in_pr,unaff_r14);
    x005_obj_set_sprite(iVar1,-1);
    iVar1 = 3;
    x012_e36(param_1,3);
    x012_unit_set_ai_mode(param_1,iVar1);
    iVar1 = 3;
    x012_e36(0x8e,3);
    x012_unit_set_ai_mode(0x8e,iVar1);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = -0x8000;
    x012_unit_slot_param(0x8e);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    (*(volatile u32 *)0x06023B04) = 0x9a5;
    iVar1 = 0x80;
    x012_e19(0x8e,0x80,a2,a3);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x8e);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = param_1;
    x012_unit_set_trigger_mask(0x8e,param_1);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 3;
    x012_e36(0x8e,3);
    x012_unit_set_ai_mode(0x8e,iVar1);
    (*(volatile u32 *)0x06023B04) = 0x9a6;
    iVar1 = 0x80;
    x012_e19(0x8e,0x80,a2,a3);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 0;
    x012_unit_slot_param(0x8e);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    x012_e36(0x8e,2);
    a2_00 = 0x7300000;
    x012_AI(0x8e,0x4000000,0x7300000,a3,in_pr);
    x012_unit_slot_flags(0x8e);
    iVar1 = 1;
    x012_e36(0x8e,1);
    x012_cost_fill(0x3c,iVar1,a2_00,a3,in_pr,unaff_r14);
    FUN_06070480(0x8e);
    x007_unit_obj_replace(0x8e,iVar1);
    iVar1 = x002_get_unit_record(0x8e);
    *(undefined1 *)(iVar1 + 0x99) = 0;
    iVar1 = x002_get_unit_record(0x8e);
    *(undefined1 *)(iVar1 + 0x98) = 0;
    (*(code *)0x2718184)(param_1);
    x002_scene_load_files(99);
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x414);
  }
  return iVar1;
}

ORIG(0x060608F0) undefined4 f_060608F0(undefined2 param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  switch(param_1) {
  case 0x83:
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 2) {
      *param_4 = 99;
      param_4[3] = 0;
      param_4[4] = 0xffff;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      return 1;
    }
    break;
  case 0x84:
  case 0x85:
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\0') goto switchD_06060908_caseD_8a;
    break;
  case 0x8a:
  case 0x8b:
  case 0x8c:
  case 0x8d:
switchD_06060908_caseD_8a:
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    *param_5 = 0xffff;
    param_5[1] = 0xffff;
    return 1;
  }
  return 0;
}

ORIG(0x06061C9C) int f_06061C9C(int param_1)
{
  short sVar1;
  int iVar2;
  word *pwVar3;
  int iVar4;
  int iVar5;
  short *psVar6;
  ushort *puVar7;
  int iVar8;
  
  iVar8 = *(int *)(param_1 + 0xc);
  iVar2 = iVar8;
  if (iVar8 < 0) {
    iVar2 = iVar8 + 7;
  }
  pwVar3 = (word *)0x60b0000;
  iVar4 = 0;
  if (0 < iVar8 << 2) {
    do {
      *pwVar3 = 0x4210;
      iVar4 = iVar4 + 1;
      pwVar3 = pwVar3 + 1;
    } while (iVar4 < iVar8 << 2);
  }
  iVar4 = s1st_vdp1_slot_find_free();
  iVar2 = s1st_vdp1_slot_alloc(iVar4,8,((iVar2 >> 3) + 1) * 8,2,0x60b0000,-1);
  iVar4 = iVar2 + 0xda400000;
  if (iVar4 < 0) {
    iVar4 = iVar2 + -0x25bffff9;
  }
  iVar5 = 0;
  if (0 < iVar8) {
    psVar6 = (short *)(*(int *)(param_1 + 0x10) + 8);
    puVar7 = (ushort *)(*(int *)(param_1 + 0x10) + 4);
    do {
      sVar1 = (short)iVar5;
      iVar5 = iVar5 + 1;
      *puVar7 = *puVar7 | 4;
      *psVar6 = (short)(iVar4 >> 3) + sVar1;
      psVar6 = psVar6 + 6;
      puVar7 = puVar7 + 6;
    } while (iVar5 < iVar8);
  }
  return iVar2;
}

ORIG(0x06061D4C) void f_06061D4C(int param_1,undefined2 *param_2,undefined2 param_3)
{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0xc);
  iVar1 = 0;
  if (0 < iVar2) {
    do {
      *param_2 = param_3;
      iVar1 = iVar1 + 1;
      param_2 = param_2 + 1;
    } while (iVar1 < iVar2);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_decompress ((s32 (*)())0x06012FF8)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_06061400 ((s32 (*)())0x06061400)
#define f_06061480 ((s32 (*)())0x06061480)
#define f_06061828 ((s32 (*)())0x06061828)
void f_06060A2C(void);
int f_06061B80(int param_1,int param_2,int param_3);

ORIG(0x06060A2C) void f_06060A2C(void)
{
  (*(byte *volatile *)0x06065790) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06065790) & 2) == 0) {
    (*(volatile u32 *)0x06065788) = 0x29210c;
    (*(volatile u16 *)0x06065784) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06065788) = 0x60a000c;
    (*(volatile u16 *)0x06065784) = (*(volatile s16 *)0x060A0008);
  }
  f_06061400();
  f_06061480(0x6063f5c);
  f_06061828(0xc4,0xc0000);
  x006_set_hooks(0x6063f7c);
  (*(volatile u32 *)0x06065554) = ((s32 (*)())f_06061B80)(0x18,0x18,0x60648a4,(*(volatile u32 *)0x0606578C));
  return;
}

ORIG(0x06061B80) int f_06061B80(int param_1,int param_2,int param_3)
{
  int iVar1;
  int a0;
  word *pwVar2;
  int iVar3;
  undefined2 *puVar4;
  short *psVar5;
  
  pwVar2 = (word *)0x60b0000;
  iVar3 = 0;
  do {
    *pwVar2 = 0x4210;
    iVar3 = iVar3 + 1;
    pwVar2 = pwVar2 + 1;
  } while (iVar3 < 0x10);
  iVar3 = s1st_vdp1_slot_find_free();
  iVar3 = s1st_vdp1_slot_alloc(iVar3,8,8,2,0x60b0000,-1);
  iVar1 = iVar3 + 0xda400000;
  if (iVar1 < 0) {
    iVar1 = iVar3 + -0x25bffff9;
  }
  s1st_decompress(param_3,0x60b0000);
  iVar3 = 0;
  psVar5 = &(*(volatile u16 *)0x06064058);
  puVar4 = &(*(volatile u16 *)0x06064052);
  do {
    a0 = s1st_vdp1_slot_find_free();
    s1st_vdp1_slot_alloc(a0,param_1,param_2,1,param_1 * param_2 * iVar3 * 2 + 0x60b0000,0);
    *puVar4 = (short)a0;
    *psVar5 = (short)(iVar1 >> 3) + (short)iVar3;
    psVar5 = psVar5 + 6;
    puVar4 = puVar4 + 6;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 4);
  iVar3 = x005_obj_alloc();
  if (iVar3 != 0) {
    *(dword *)(iVar3 + 0x18) = 0x100000;
    *(undefined1 *)(iVar3 + 0x5c) = 2;
    *(dword *)(iVar3 + 0x58) = 0x6064080;
    x005_obj_set_script(iVar3,0x6064094);
  }
  return iVar3;
}


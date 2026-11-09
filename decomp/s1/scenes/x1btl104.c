/* X1BTL104.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605FC90 ((s32 (*)())FN(0x0605FC90))
#define f_0605FF04 ((s32 (*)())FN(0x0605FF04))
undefined4 f_0605E4B0(void);
bool f_0605E878(void);

ORIG(0x0605E4B0) undefined4 f_0605E4B0(void)
{
  short sVar1;
  short *psVar2;
  int iVar3;
  char cVar4;
  int a4;
  int iVar5;
  int iVar6;
  short *psVar7;
  dword a2;
  int iVar8;
  int unaff_r14;
  int in_pr;
  int in_stack_ffffffdc;
  
  iVar3 = x002_flag_test(0x410);
  if (iVar3 == 0) {
    x007_map_reset();
    x012_range_from_cost(0x6060128,0x2d0000);
    x022_cutscene_start(0x06060134);
    psVar7 = (*(s16 *volatile *)0x0603CA80);
    iVar8 = 200;
    iVar5 = 0xc80000;
    iVar6 = 0;
    (*(s16 *volatile *)0x0603CA80)[1] = 0;
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    sVar1 = *psVar7;
    a4 = (int)sVar1;
    x012_ai_return_home_ex(0x4240000,-1,0xc80000,0,a4,in_stack_ffffffdc);
    psVar7 = (*(s16 *volatile *)0x0603CA80);
    *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfd555556;
    *psVar7 = sVar1 - 0xaaa;
    iVar3 = (*(volatile u32 *)0x06023AF4);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x012_list_adjacent(0,iVar3,iVar5,iVar6);
    x012_list_adjacent(0x78,iVar3,iVar5,iVar6);
    x012_list_adjacent(1,iVar3,iVar5,iVar6);
    cVar4 = '\0';
    do {
      iVar8 = iVar8 + 10;
      iVar5 = iVar8 * 0x10000;
      iVar6 = 0;
      iVar3 = -1;
      x012_ai_return_home_ex(0x4240000,-1,iVar5,0,a4,in_stack_ffffffdc);
      psVar7 = (*(s16 *volatile *)0x0603CA80);
      *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = *(int *)((*(s16 *volatile *)0x0603CA80) + 2) + 0x369d0;
      *psVar7 = *psVar7 + 0x4c;
      x012_cost_fill(1,iVar3,iVar5,iVar6,a4,in_stack_ffffffdc);
      cVar4 = cVar4 + '\x01';
    } while (cVar4 < '\x14');
    cVar4 = '\0';
    do {
      iVar8 = iVar8 + 6;
      iVar5 = iVar8 * 0x10000;
      iVar6 = 0;
      iVar3 = -1;
      x012_ai_return_home_ex(0x4240000,-1,iVar5,0,a4,in_stack_ffffffdc);
      psVar7 = (*(s16 *volatile *)0x0603CA80);
      *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = *(int *)((*(s16 *volatile *)0x0603CA80) + 2) + 0x369d0;
      *psVar7 = *psVar7 + 0x4c;
      x012_cost_fill(1,iVar3,iVar5,iVar6,a4,in_stack_ffffffdc);
      cVar4 = cVar4 + '\x01';
    } while (cVar4 < '\x1e');
    x012_cost_fill(10,iVar3,iVar5,iVar6,a4,in_stack_ffffffdc);
    cVar4 = '\0';
    do {
      psVar7 = (*(s16 *volatile *)0x0603CA80);
      *(*(s16 *volatile *)0x0603CA80) = *(*(s16 *volatile *)0x0603CA80) + -0x48;
      psVar7[1] = psVar7[1] + 0x85;
      x012_cost_fill(1,iVar3,iVar5,iVar6,a4,in_stack_ffffffdc);
      psVar7 = (*(s16 *volatile *)0x0603CA80);
      cVar4 = cVar4 + '\x01';
    } while (cVar4 < '\x0f');
    (*(s16 *volatile *)0x0603CA80)[1] = 0x7d2;
    iVar3 = 0;
    *(*(u16 *volatile *)0x0603CA20) = *psVar7;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x012_ai_strategy_magic(0,0,iVar5,(int)psVar7,a4,in_stack_ffffffdc);
    psVar2 = (*(s16 *volatile *)0x0603CA80);
    *(*(s16 *volatile *)0x0603CA80) = (short)a4;
    *(dword *)(psVar2 + 2) = 0xfe000000;
    x012_cost_fill(0xf,iVar3,iVar5,(int)psVar7,a4,in_stack_ffffffdc);
    x012_ai_strategy_item(0x3d,0x4240000,0x2440000,(int)psVar7,a4);
    x012_ai_strategy_item(1,0x4240000,0x2440000,(int)psVar7,a4);
    a2 = 0x2240000;
    x012_AI(0x3d,0x4440000,0x2240000,(int)psVar7,a4);
    x012_AI(1,0x4040000,0x2240000,(int)psVar7,a4);
    x012_unit_slot_flags(0x3d);
    x012_unit_slot_flags(1);
    x012_unit_slot_param(0x3d,0x0);
    iVar3 = 0;
    x012_unit_slot_param(1,0x0);
    x012_cost_fill(0x1e,iVar3,a2,(int)psVar7,a4,in_stack_ffffffdc);
    x012_e36(1,0);
    (*(volatile u32 *)0x06023B04) = 0x985;
    iVar3 = 0x80;
    x012_e19(1,0x80,a2,(int)psVar7);
    x012_cost_fill(10,iVar3,a2,(int)psVar7,a4,in_stack_ffffffdc);
    x012_unit_set_trigger_mask(0,1);
    x012_unit_set_trigger_mask(0x3d,1);
    x012_e36(0,0);
    iVar3 = 0;
    x012_e36(0x3d,0);
    x012_cost_fill(5,iVar3,a2,(int)psVar7,a4,in_stack_ffffffdc);
    x012_e36(0,3);
    iVar3 = 3;
    x012_e36(0x3d,3);
    x012_unit_set_ai_mode(0x3d,iVar3);
    x012_unit_set_trigger_mask(0x3d,0);
    (*(volatile u32 *)0x06023B04) = 0x986;
    iVar3 = 0x80;
    x012_e19(0x3d,0x80,a2,(int)psVar7);
    x012_cost_fill(0xf,iVar3,a2,(int)psVar7,a4,in_stack_ffffffdc);
    iVar3 = 0x3d;
    x012_unit_set_trigger_mask(0,0x3d);
    x012_cost_fill(5,iVar3,a2,(int)psVar7,a4,in_stack_ffffffdc);
    iVar3 = 3;
    x012_e36(0,3);
    x012_unit_set_ai_mode(0,iVar3);
    x012_cost_fill(10,iVar3,a2,(int)psVar7,a4,in_stack_ffffffdc);
    iVar3 = -0x8000;
    x012_unit_slot_param(0,-0x8000);
    x012_cost_fill(0xf,iVar3,a2,(int)psVar7,a4,in_stack_ffffffdc);
    iVar3 = 1;
    x012_monster(0x3d,1,a2,(int)psVar7,a4,in_stack_ffffffdc,in_pr,unaff_r14);
    x012_cost_fill(5,iVar3,a2,(int)psVar7,a4,in_stack_ffffffdc);
    x012_e36(0x3d,3);
    iVar3 = 3;
    x012_e36(1,3);
    x012_unit_set_ai_mode(1,iVar3);
    x012_cost_fill(0xf,iVar3,a2,(int)psVar7,a4,in_stack_ffffffdc);
    x012_unit_slot_param(0,0x0);
    x012_unit_slot_param(0x3d,0x0);
    x012_unit_slot_param(1,0x0);
    x012_e36(0,1);
    x012_e36(0x3d,1);
    iVar3 = 1;
    x012_e36(1,1);
    x012_cost_fill(0xf,iVar3,a2,(int)psVar7,a4,in_stack_ffffffdc);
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
    x002_flag_set(0x410);
  }
  return 0;
}

ORIG(0x0605E878) bool f_0605E878(void)
{
  bool bVar1;
  short sVar2;
  
  sVar2 = f_0605FF04(0);
  bVar1 = sVar2 != 1;
  if (bVar1) {
    f_0605FC90();
  }
  return !bVar1 && sVar2 == 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605EB1C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605EB1C) undefined4 f_0605EB1C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98b;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E8A0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E8A0) undefined4 f_0605E8A0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  dword dVar3;
  int iVar4;
  word *a3;
  int unaff_r13 = (int)({ int v; __asm__ volatile ("mov r13,%0" : "=r"(v) : : "r13"); v; });
  int unaff_r14 = (int)({ int v; __asm__ volatile ("mov r14,%0" : "=r"(v) : : "r14"); v; });
  int a1;
  int in_pr = (int)(__builtin_return_address(0));
  int in_stack_ffffffdc;
  
  x002_cutscene_begin();
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  dVar3 = 0x2d0000;
  x012_range_from_cost(0x6060128,0x2d0000);
  x012_list_adjacent(0);
  x012_list_adjacent(0x78);
  x012_list_adjacent(1);
  x012_battle_deploy(0x60601f4);
  x012_ai_return_home_ex(0x3a00000,-1,0x5a00000,0,in_stack_ffffffdc,in_pr);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  dVar3 = 0x603ca20;
  a3 = (*(s16 *volatile *)0x0603CA80) + 1;
  *a3 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *a3 = 0x7d2;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar4 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e,iVar4,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  x012_unit_slot_param(1, -0x8000);
  x012_e36(1,0);
  (*(volatile u32 *)0x06023B04) = 0x987;
  a1 = 0x80;
  iVar4 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(0xf,iVar4,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  iVar4 = 0x3d;
  x012_monster(0,0x3d,dVar3,(int)a3,in_stack_ffffffdc,in_pr,unaff_r14,unaff_r13);
  x012_cost_fill(5,iVar4,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  x012_e36(0,3);
  iVar4 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_unit_slot_param(1, 0x0);
  x012_unit_set_trigger_mask(0,1);
  iVar4 = 1;
  x012_unit_set_trigger_mask(0x3d,1);
  x012_cost_fill(10,iVar4,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  (*(volatile u32 *)0x06023B04) = 0x988;
  iVar4 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10,iVar4,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  iVar4 = 1;
  x012_unit_set_trigger_mask(0x3d,1);
  x012_cost_fill(10,iVar4,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  (*(volatile u32 *)0x06023B04) = 0x989;
  iVar4 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(0x1e,iVar4,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  x012_e36(0x3d,2);
  dVar3 = 0x6200000;
  x012_AI(0x3d,0x3d00000,0x6200000,(int)a3,in_stack_ffffffdc);
  x012_unit_slot_flags(0x3d);
  iVar4 = 0;
  x012_e36(0x3d,0);
  x012_cost_fill(10,iVar4,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  x012_unit_set_trigger_mask(0,0x3d);
  iVar4 = 1;
  x012_unit_set_trigger_mask(0x3d,1);
  x012_cost_fill(0x1e,iVar4,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  (*(volatile u32 *)0x06023B04) = 0x98a;
  x012_e19(0x3d,0x80);
  x012_cost_fill(5,a1,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  x012_unit_set_trigger_mask(0,0x3d);
  iVar4 = 0x3d;
  x012_unit_set_trigger_mask(1,0x3d);
  x012_cost_fill(5,iVar4,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  x012_e36(0,3);
  iVar4 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1);
  x012_cost_fill(0xf,iVar4,dVar3,(int)a3,in_stack_ffffffdc,in_pr);
  x012_e36(0,2);
  x012_AI(0,0x3d00000,0x6200000,(int)a3,in_stack_ffffffdc);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x4700000,0x7600000,(int)a3,in_stack_ffffffdc);
  x012_e36(1,2);
  x012_AI(1,0x3d00000,0x6000000,(int)a3,in_stack_ffffffdc);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return 0;
}


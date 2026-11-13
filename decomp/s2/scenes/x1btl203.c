/* X1BTL203.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define f_0605F67C ((s32 (*)())FN(0x0605F67C))
#define f_0605FA38 ((s32 (*)())FN(0x0605FA38))
#define f_0605FB88 ((s32 (*)())FN(0x0605FB88))
#define f_0605FBE4 ((s32 (*)())FN(0x0605FBE4))
#define f_0605FC88 ((s32 (*)())FN(0x0605FC88))
#define f_0605FD08 ((s32 (*)())FN(0x0605FD08))
#define f_0605FD9C ((s32 (*)())FN(0x0605FD9C))
#define f_0605FDF8 ((s32 (*)())FN(0x0605FDF8))
#define f_0605FE48 ((s32 (*)())FN(0x0605FE48))
#define f_060600DC ((s32 (*)())FN(0x060600DC))
#define f_06060DD8 ((s32 (*)())FN(0x06060DD8))
#define f_06061A70 ((s32 (*)())FN(0x06061A70))
undefined4 f_0605E1EC(void);
undefined4 f_0605E8AC(undefined4 param_1,int param_2,int param_3,int param_4);
undefined4 f_0605EA04(int param_1);
undefined4 f_0605EEE8(void);
undefined4 f_0605EF10(void);
int f_0605EF7C(uint param_1,undefined4 param_2,int param_3,int param_4);
void f_0605EFE8(void);
void f_0605F840(int param_1,undefined4 param_2,int param_3,int param_4);
void f_0605FAA0(void);
undefined4 f_06061364(short param_1);
undefined4 f_060613A4(short param_1);
undefined4 f_0606142C(void);

ORIG(0x0605E1EC) undefined4 f_0605E1EC(void)
{
  word *pwVar1;
  word *pwVar2;
  int iVar3;
  word *pwVar4;
  int iVar5;
  dword dVar6;
  int iVar7;
  dword a2;
  dword dVar8;
  int unaff_r12;
  int unaff_r13;
  int unaff_r14;
  int in_pr;
  
  iVar3 = x002_flag_test(0x807);
  if (iVar3 == 0) {
    x007_map_reset();
    x012_range_from_cost(0x6061f04,0x2d0000);
    x022_cutscene_start(0x06061DCC);
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    iVar7 = 0;
    (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
    *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x012_ai_return_home_ex(0x2b00000,-1,0x3700000,0,in_pr,unaff_r14);
    *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe660000;
    *(*(u32 *volatile *)0x0603CA2C) = 0xfe660000;
    x012_ai_strategy_item(0x14,0x2100000,0x3400000,iVar7,in_pr);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x012_e36(0x14,2);
    dVar8 = 0x3500000;
    dVar6 = dVar8;
    x012_AI(0x14,0x2600000,0x3500000,iVar7,in_pr);
    x012_unit_slot_flags(0x14);
    x012_e36(0x14,1);
    iVar3 = 0x4000;
    x012_unit_slot_param(0x14,0x4000);
    x012_cost_fill(0x1e,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    (*(volatile u32 *)0x06023B04) = 0x990;
    iVar5 = 0x80;
    x012_e19(0x3e,0x80,dVar6,iVar7);
    x012_cost_fill(0x14,iVar5,dVar6,iVar7,in_pr,unaff_r14);
    iVar3 = x012_unit_path_to(0x14,iVar5,dVar6,iVar7,in_pr,unaff_r14);
    if (iVar3 != 0) {
      dVar6 = *(dword *)(iVar3 + 0x14);
      iVar5 = *(int *)(iVar3 + 0xc);
      x012_ai_strategy_item(0x3d,iVar5,dVar6,iVar7,in_pr);
    }
    iVar3 = x012_unit_path_to(0x14,iVar5,dVar6,iVar7,in_pr,unaff_r14);
    if (iVar3 != 0) {
      x012_ai_strategy_item(0x15,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14),iVar7,in_pr);
    }
    x012_e36(0x3d,2);
    x012_AI(0x3d,0x2600000,0x3300000,iVar7,in_pr);
    x012_e36(0x15,2);
    x012_AI(0x15,0x2400000,0x3500000,iVar7,in_pr);
    x012_unit_slot_flags(0x15);
    x012_e36(0x15,1);
    iVar3 = 0x15;
    x012_monster(0x3d,0x15,dVar8,iVar7,in_pr,unaff_r14,unaff_r13,unaff_r12);
    x012_cost_fill(0x14,iVar3,dVar8,iVar7,in_pr,unaff_r14);
    iVar3 = 3;
    x012_unit_has_held_triggers(0x15, 0x3);
    x012_cost_fill(10,iVar3,dVar8,iVar7,in_pr,unaff_r14);
    x012_unit_slot_param(0x3d,0x4000);
    x012_unit_slot_param(0x15,0x4000);
    x012_e19(0x15,0x80,dVar8,iVar7);
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    iVar5 = 1;
    dVar6 = 0x33d0000;
    (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
    *(dword *)(pwVar1 + 2) = 0xfe000000;
    iVar3 = -1;
    x012_ai_return_home_ex(0x3300000,-1,0x33d0000,1,in_pr,unaff_r14);
    x012_occ_clear();
    x012_cost_fill(0x1e,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 0;
    FUN_06070474(0x40, 0x0);
    x012_cost_fill(10,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 2;
    x012_unit_has_held_triggers(0x40, 0x2);
    x012_cost_fill(10,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 0x6000;
    x012_unit_slot_param(0x40,0x6000);
    x012_cost_fill(0x14,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 0x80;
    x012_e19(0x40,0x80,dVar6,iVar5);
    x012_cost_fill(0x14,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[10] = 0x1c71;
    pwVar1[1] = 0x6000;
    pwVar1[4] = 0;
    pwVar1[5] = 3;
    *pwVar1 = 0xf100;
    pwVar1[8] = 0;
    pwVar1[9] = 0x3c;
    *(dword *)(pwVar1 + 2) = 0xfe660000;
    x012_ai_follow_order(0x30000,0x18000,dVar6,iVar5,in_pr);
    dVar6 = 0x2500000;
    iVar7 = 1;
    iVar3 = -1;
    x012_ai_return_home_ex(0x4b00000,-1,0x2500000,1,in_pr,unaff_r14);
    x012_cost_fill(0x1e,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    s1st_sound_cmd(0x109);
    x012_occ_clear();
    a2 = 0x20000;
    dVar6 = a2;
    x012_unit_path_to_partial(0x44,0x40000,0x20000,iVar7,in_pr,unaff_r14);
    dVar8 = 0x6061fa8;
    x012_path_dirs(0x44,0x6061fa8,dVar6,iVar7,in_pr,unaff_r14);
    x012_cost_fill(0x14,dVar8,dVar6,iVar7,in_pr,unaff_r14);
    dVar6 = a2;
    x012_unit_path_to_partial(0x45,0x40000,0x20000,iVar7,in_pr,unaff_r14);
    dVar8 = 0x60620e0;
    x012_path_dirs(0x45,0x60620e0,dVar6,iVar7,in_pr,unaff_r14);
    x012_cost_fill(0x14,dVar8,dVar6,iVar7,in_pr,unaff_r14);
    x012_unit_path_to_partial(0x46,0x40000,0x20000,iVar7,in_pr,unaff_r14);
    dVar6 = 0x6062214;
    x012_path_dirs(0x46,0x6062214,a2,iVar7,in_pr,unaff_r14);
    x012_cost_fill(0x3c,dVar6,a2,iVar7,in_pr,unaff_r14);
    iVar3 = x012_unit_path_to(0x46,dVar6,a2,iVar7,in_pr,unaff_r14);
    *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
    x012_e36(0x46,2);
    x012_AI(0x46,0x5000000,0x2100000,iVar7,in_pr);
    x012_unit_slot_flags(0x46);
    x012_e36(0x46,1);
    dVar8 = 0x10000;
    x012_unit_path_to_partial(0x43,0x20000,0x10000,iVar7,in_pr,unaff_r14);
    dVar6 = 0x6061f10;
    x012_path_dirs(0x43,0x6061f10,dVar8,iVar7,in_pr,unaff_r14);
    x012_ai_return_home(0x43,dVar6,dVar8,iVar7,in_pr);
    x012_e36(0x43,2);
    dVar8 = 0x2300000;
    dVar6 = 0x4f00000;
    x012_AI(0x43,0x4f00000,0x2300000,iVar7,in_pr);
    x012_cost_fill(0xf,dVar6,dVar8,iVar7,in_pr,unaff_r14);
    x012_e36(0x46,2);
    dVar6 = 0x2100000;
    x012_AI(0x46,0x4f00000,0x2100000,iVar7,in_pr);
    x012_unit_slot_flags(0x46);
    iVar3 = 1;
    x012_e36(0x46,1);
    x012_cost_fill(0x1e,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    x012_e36(0x43,1);
    iVar5 = -0x8000;
    iVar3 = iVar5;
    x012_unit_slot_param(0x43,-0x8000);
    x012_cost_fill(0x14,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x44, 0x1);
    x012_cost_fill(3,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x46, 0x1);
    x012_cost_fill(3,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x45, 0x1);
    x012_cost_fill(0x1e,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x43, 0x1);
    x012_cost_fill(0x14,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    x012_unit_has_held_triggers(0x44, 0x1);
    x012_unit_has_held_triggers(0x46, 0x1);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x45, 0x1);
    x012_cost_fill(0x14,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    iVar3 = -0x2000;
    x012_unit_slot_param(0x43,-0x2000);
    x012_cost_fill(0x1e,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    iVar3 = 0x80;
    x012_e19(0x43,0x80,dVar6,iVar7);
    x012_cost_fill(5,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    iVar3 = 3;
    x012_e36(0x43,3);
    x012_unit_set_ai_mode(0x43,iVar3);
    x012_e19(0x43,0x80,dVar6,iVar7);
    x012_unit_slot_param(0x43,-0x8000);
    x012_cost_fill(0xf,iVar5,dVar6,iVar7,in_pr,unaff_r14);
    iVar3 = 0x80;
    x012_e19(0x43,0x80,dVar6,iVar7);
    x012_cost_fill(10,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    x012_e36(0x44,3);
    x012_e36(0x45,3);
    iVar3 = 3;
    x012_e36(0x46,3);
    x012_unit_set_ai_mode(0x46,iVar3);
    x012_cost_fill(0x1e,iVar3,dVar6,iVar7,in_pr,unaff_r14);
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
    *pwVar1 = 0xec00;
    iVar3 = -1;
    *(*(u16 *volatile *)0x0603CA20) = 0xec00;
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    (*(u16 *volatile *)0x0603CA20)[1] = *pwVar4;
    *pwVar4 = 0x7000;
    *pwVar1 = *pwVar2;
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    *(dword *)(pwVar1 + 2) = 0xfe000000;
    dVar6 = 0x33d0000;
    *(*(u32 *volatile *)0x0603CA2C) = 0xfe000000;
    iVar5 = 0;
    x012_ai_return_home_ex(0x3300000,-1,0x33d0000,0,in_pr,unaff_r14);
    x012_cost_fill(0x1e,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 3;
    x012_unit_has_held_triggers(0x40, 0x3);
    x012_cost_fill(0xf,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 3;
    x012_e36(0x40,3);
    x012_unit_set_ai_mode(0x40,iVar3);
    iVar3 = 0x80;
    x012_e19(0x40,0x80,dVar6,iVar5);
    x012_cost_fill(10,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = -0x4000;
    x012_unit_slot_param(0x40,-0x4000);
    x012_cost_fill(0xf,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 0x80;
    x012_e19(0x40,0x80,dVar6,iVar5);
    x012_cost_fill(0x1e,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
    iVar5 = 0;
    dVar6 = 0x3700000;
    *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    *(dword *)(pwVar1 + 2) = 0xfe660000;
    *(*(u32 *volatile *)0x0603CA2C) = 0xfe660000;
    iVar3 = -1;
    x012_ai_return_home_ex(0x2b00000,-1,0x3700000,0,in_pr,unaff_r14);
    x012_cost_fill(0x1e,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x3d, 0x1);
    x012_cost_fill(10,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    x012_e19(0x3d,0x80,dVar6,iVar5);
    iVar3 = 0x14;
    x012_monster(0x15,0x14,dVar6,iVar5,in_pr,unaff_r14,unaff_r13,unaff_r12);
    x012_cost_fill(0x14,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 0x5000;
    x012_unit_slot_param(0x15,0x5000);
    x012_unit_slot_param(0x14,0x5000);
    x012_cost_fill(10,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 0x80;
    x012_e19(0x14,0x80,dVar6,iVar5);
    x012_cost_fill(10,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x15, 0x1);
    x012_cost_fill(10,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    iVar3 = 0x80;
    x012_e19(0x15,0x80,dVar6,iVar5);
    x012_cost_fill(5,iVar3,dVar6,iVar5,in_pr,unaff_r14);
    x012_e36(0x3d,3);
    iVar3 = 3;
    x012_e36(0x14,3);
    x012_unit_set_ai_mode(0x14,iVar3);
    x012_e19(0x3d,0x80,dVar6,iVar5);
    bank_s2_file_load(0x16a,0);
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
    x002_flag_set(0x807);
  }
  return 0;
}

ORIG(0x0605E8AC) undefined4 f_0605E8AC(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  dword a2;
  int a3;
  int a1;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x301);
  if (iVar1 != 0) {
    iVar1 = x002_flag_test(0x814);
    if (((iVar1 == 0) && (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02')) &&
       (iVar1 = x002_flag_test(0x813), iVar1 != 0)) {
      x002_cutscene_begin();
      a1 = 0x100;
      iVar1 = x012_unit_path_to(0x100,param_2,param_3,param_4);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      iVar1 = x012_unit_path_to(0x101,param_2,param_3,param_4);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      a2 = 0x5320000;
      a3 = 1;
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
      iVar1 = -1;
      x012_ai_return_home_ex(0x3e90000,-1,0x5320000,1);
      x012_occ_clear();
      x012_cost_fill(0x1e,iVar1,a2,a3);
      (*(volatile u32 *)0x06023B04) = 0x9bc;
      x012_e19(-1,0x80,a2,a3);
      s1st_task_add(FN(0x0605FAA0),0x100);
      x012_cost_fill(0x3c,a1,a2,a3);
      iVar1 = x012_unit_path_to(0x100,a1,a2,a3);
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar1 = x012_unit_path_to(0x101,a1,a2,a3);
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar1 = f_06060DD8(0xff);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      x012_cost_fill(0x14,a1,a2,a3);
      s1st_task_remove(FN(0x0605FAA0));
      x012_cost_fill(0x28,a1,a2,a3);
      x002_flag_set(0x814);
      ((s32 (*)())f_0605EFE8)(0);
      x002_cutscene_end();
    }
  }
  return 0;
}

ORIG(0x0605EA04) undefined4 f_0605EA04(int param_1)
{
  int iVar1;
  undefined1 uVar2;
  
  f_0605FB88();
  iVar1 = f_0605FBE4(param_1);
  if (iVar1 != 0) {
    uVar2 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar2 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar1 = x012_unit_move_to_group(param_1,(int)uVar2,iVar1);
    x007_unit_vanish(param_1);
    if (iVar1 == 0) {
      iVar1 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
  }
  iVar1 = f_0605FC88();
  if (iVar1 == 0) {
    f_0605FD08();
    x002_flag_set(0x813);
  }
  f_0605FE48();
  return 0;
}

ORIG(0x0605EEE8) undefined4 f_0605EEE8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    x002_flag_set(0x814);
  }
  return 0;
}

ORIG(0x0605EF10) undefined4 f_0605EF10(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    x002_flag_set(0x814);
  }
  return 0;
}

ORIG(0x0605EF7C) int f_0605EF7C(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605FBE4();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9c1;
      x012_e19(0x3c,0x80,param_3,param_4);
      x002_cutscene_end();
      iVar2 = iVar1;
    }
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}

ORIG(0x0605EFE8) void f_0605EFE8(void)
{
  int iVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar1 = x002_flag_test(0x814);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x301);
      if (iVar1 != 0) {
        f_0605FD9C(0x1f,0x29);
        f_060600DC(0xff,0xfa,0xf6);
      }
    }
    else {
      f_0605FDF8(0x1f,0x29);
      iVar1 = x002_flag_test(0x813);
      if (iVar1 != 0) {
        iVar1 = f_06060DD8(0xff);
        *(undefined1 *)(iVar1 + 0x5c) = 0;
      }
    }
    iVar1 = x002_flag_test(0x813);
    if (iVar1 == 0) {
      iVar1 = f_06060DD8(0x100);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      iVar1 = f_06060DD8(0x101);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
    }
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    (*(volatile u8 *)0x060B67A7) = 2;
    (*(volatile u8 *)0x060B83D3) = 0x6a;
    (*(volatile u8 *)0x060B67A9) = 2;
    (*(volatile u8 *)0x060B83D4) = 0x6a;
  }
  return;
}

ORIG(0x0605F840) void f_0605F840(int param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int a2;
  dword dVar2;
  dword dVar3;
  int unaff_r14;
  int in_pr;
  
  x002_cutscene_begin();
  x003_msg_arg_set(param_1,1);
  (*(volatile u32 *)0x06023B04) = 0x9ba;
  x012_e19(-1,0x80,param_3,param_4);
  iVar1 = f_0605FA38(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_1));
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9bf;
    x012_e19(-1,0x80,param_3,param_4);
  }
  else {
    s1st_sound_cmd(0x222);
    a2 = 0xf6;
    iVar1 = 0xfa;
    f_060600DC(0xff, 0xfa, 0xf6);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
    x012_cost_fill(0x3c,iVar1,a2,param_4);
    dVar2 = 0x5910000;
    x012_ai_strategy_item(0x3d,0x33d0000,0x5910000,param_4);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,2,dVar2,param_4);
    dVar3 = 0x5c10000;
    dVar2 = 0x35f0000;
    x012_AI(0x3d,0x35f0000,0x5c10000,param_4);
    x012_unit_slot_flags(0x3d);
    x012_cost_fill(10,dVar2,dVar3,param_4);
    x012_unit_set_trigger_mask(0x3d,param_1);
    iVar1 = 0x80;
    x012_e19(0x3d,0x80,dVar3,param_4);
    x012_cost_fill(10,iVar1,dVar3,param_4);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,2,dVar3,param_4);
    dVar3 = 0x5e70000;
    dVar2 = 0x3710000;
    x012_AI(0x3d,0x3710000,0x5e70000,param_4);
    x012_unit_slot_flags(0x3d);
    x012_cost_fill(10,dVar2,dVar3,param_4);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3,dVar3,param_4);
    dVar3 = 0x5ab0000;
    dVar2 = 0x3930000;
    x012_AI(0x3d,0x3930000,0x5ab0000,param_4);
    x012_unit_slot_flags(0x3d);
    x012_cost_fill(10,dVar2,dVar3,param_4);
    iVar1 = 10;
    f_0605F67C(0x3d,0x390,0x530, 0xa);
    dVar3 = 0x10000000;
    dVar2 = dVar3;
    x012_ai_strategy_item(0x3d,0x10000000,0x10000000,iVar1);
    x012_cost_fill(0x14,dVar3,dVar2,iVar1);
    (*(volatile u32 *)0x06023B04) = 0x9c0;
    x012_e19(0x3c,0x80,dVar2,iVar1);
    x002_flag_set(0x301);
    ((s32 (*)())f_0605EFE8)(0);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FAA0) void f_0605FAA0(void)
{
  int iVar1;
  int iVar2;
  int a0;
  int iVar3;
  int a0_00;
  int iVar4;
  int iVar5;
  
  iVar1 = s1st_rand16();
  iVar2 = s1st___sdivsi3(iVar1,0x60);
  a0 = s1st_rand16();
  iVar3 = s1st___sdivsi3(a0,0x60);
  a0_00 = s1st_rand16();
  iVar5 = 0x3b9;
  iVar4 = s1st___sdivsi3(a0_00,0x60);
  iVar1 = x005_obj_create(0x1186,(a0_00 + iVar4 * -0x60 + iVar5) * 0x10000,
                          (a0 + iVar3 * -0x60 + -0xf8) * 0x10000,
                          (iVar1 + iVar2 * -0x60 + 0x502) * 0x10000);
  if (iVar1 != 0) {
    x005_obj_set_anim(iVar1,1);
    x005_obj_set_script(iVar1,0x6062808);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    *(undefined1 *)(iVar1 + 0x61) = 0;
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = s1st_rand_n(100);
    if (iVar1 < 0x32) {
      s1st_sound_cmd(0x223);
    }
  }
  return;
}

ORIG(0x06061364) undefined4 f_06061364(short param_1)
{
  int iVar1;
  
  if (param_1 == 0x84) {
    iVar1 = x002_get_unit_record(0x84);
    if (2 < *(byte *)(iVar1 + 1)) {
      x012_unit_set_ai_mode(0x84,1);
    }
  }
  return 0;
}

ORIG(0x060613A4) undefined4 f_060613A4(short param_1)
{
  int iVar1;
  
  iVar1 = (int)param_1;
  if (iVar1 < 0x86) {
    if (iVar1 < 0x84) {
      return 0;
    }
    iVar1 = x002_get_unit_record(iVar1);
    if ((ushort)(*(byte *)(iVar1 + 0x98) - 1) < 4) {
      return 0;
    }
    iVar1 = x002_flag_test(0x301);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

ORIG(0x0606142C) undefined4 f_0606142C(void)
{
  f_06061A70(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_1),0xffffffff);
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x006_light_set_level ((s32 (*)())0x06043D9C)
undefined4 f_0605EAB8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605EF40(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605EAB8) undefined4 f_0605EAB8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  dword dVar3;
  undefined2 *a3;
  int a1;


  int a1_00;


  
  x002_cutscene_begin();
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_range_from_cost(0x6062338,0x2d0000);
  x012_battle_deploy(0x60622d8);
  iVar2 = 0;
  x012_ai_strategy_magic(0x14,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  dVar3 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x002_flag_set(0x13f);
  s1st_DEC0(0x100000);
  x006_light_set_level(0x8000);
  x002_flag_set(0x111);
  x012_cost_fill(1);
  x002_flag_clear(0x111);
  iVar2 = x002_flag_test(0x813);
  if (iVar2 == 0) {
    iVar2 = f_06060DD8(0x100);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_06060DD8(0x101);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    f_060600DC(0xff,0xf6,0xfa);
  }
  else {
    iVar2 = f_06060DD8(0xff);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
  }
  (*(volatile u32 *)0x06023AF0) = 0x4f;
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_in(0x4f,0x3c);
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF0) = 0x10;
  (*(volatile u32 *)0x06023AF4) = 1;
  iVar1 = -0xff;
  iVar2 = iVar1;
  x012_unit_clear_status(-0xff, -0xff, -0xff);
  x012_cost_fill(1);
  s1st_DEC0(0x10);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  iVar2 = -0xa0;
  iVar1 = iVar2;
  x012_unit_clear_status(-0xa0, -0xa0, -0xa0);
  s1st_sound_cmd(0xc);
  s1st_fade_wait();
  x012_cost_fill(0x1e);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_cost_fill(10);
  iVar2 = 0x14;
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_cost_fill(3);
  x012_unit_set_trigger_mask(0x14,0x15);
  iVar2 = 0x15;
  x012_unit_set_trigger_mask(0x3d,0x15);
  x012_cost_fill(0x14);
  (*(volatile u32 *)0x06023B04) = 0x99f;
  a1 = 0x80;
  iVar2 = a1;
  x012_e19(0x15,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_cost_fill(5);
  iVar2 = 0x14;
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(3);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(0x14,0x3d);
  x012_cost_fill(5);
  iVar2 = 4;
  x012_e36(0x14,4);
  x012_unit_set_ai_mode(0x14);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_cost_fill(5);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(0x15,0x3d);
  x012_cost_fill(0xf);
  x012_e19(0x15,0x80);
  a1_00 = 0x2000;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  x012_unit_slot_param(0x14, 0x2000);
  x012_unit_slot_param(0x15, 0x2000);
  iVar2 = a1_00;
  x012_unit_slot_param(0x3d, 0x2000);
  x012_cost_fill(0x1e);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_e19(0x14,0x80);
  iVar2 = 0x15;
  x012_monster(0x3d,0x15);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  s1st_sound_cmd(0x272);
  x012_cost_fill(0x2d);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_cost_fill(10);
  iVar2 = 0x15;
  x012_unit_set_trigger_mask(0x14,0x15);
  x012_cost_fill(3);
  x012_e19(0x14,0x80);
  x012_cost_fill(5);
  iVar2 = 0x14;
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_cost_fill(3);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(0x14,0x3d);
  x012_cost_fill(3);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_e19(0x15,0x80);
  iVar2 = 0x14;
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_cost_fill(3);
  x012_e36(0x3d,3);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_unit_slot_param(0x14, 0x2000);
  x012_unit_slot_param(0x3d, 0x2000);
  x012_unit_slot_param(0x15, 0x2000);
  x012_cost_fill(10);
  x012_path_dirs(0x14,0x6062344);
  dVar3 = 0x606243c;
  x012_path_dirs(0x15,0x606243c);
  x012_cost_fill(10);
  dVar3 = 0x60623c0;
  x012_path_dirs(0x3d,0x60623c0);
  x012_ai_return_home(0x3d);
  x012_e19(-1,0x80);
  s1st_sound_cmd(0xf0);
  x012_unit_clear_status(0, 0x0, 0x0);
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF0) = 0x73;
  x012_unit_clear_status(0xff, 0xff, 0xff);
  s1st_fade_wait();
  x002_flag_set(0x100);
  x002_flag_clear(0x13f);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EF40) undefined4 f_0605EF40(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9c3;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_sqrtfx ((s32 (*)())FN1ST(0x0600A6E4))
#define x007_unit_obj ((s32 (*)())0x0605450C)
#undef f_0605F67C
bool f_0605F0D0(int param_1);
void f_0605F67C(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605F0D0) bool f_0605F0D0(int param_1)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,060368A8=0,06036914=0,0605F67C=0,06070000=0,060700E4=0,06070168=0,0607018C=0,060701A4=0,060701D4=0,060701E0=0,06070210=0,06070264=0,0607027C=0,06070288=0 --nargs 0602A330=0,0602A33C=0,060368A8=4,06036914=2,0605F67C=4,06070000=1,060700E4=2,06070168=2,0607018C=3,060701A4=3,060701D4=2,060701E0=2,06070210=2,06070264=2,0607027C=4,06070288=0 */
  /* cutscene: the engine calls and the child fix at 0605F67C are stubbed so the grid runs the whole sequence; each call's arguments are compared */
  if (param_1 == 1) {
    x002_cutscene_begin();
    *(u16 *)((*(u32 *)0x0603CA80) + 2) = 0x2000;
    x012_ai_return_home_ex(0x5500000,-1,0x5700000,1);
    x012_occ_clear();
    x012_cost_fill(0x1e);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_path_dirs(0x3d,0x60624b8);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3e,3);
    x012_path_dirs(0x3e,0x60625ec);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3f,3);
    x012_path_dirs(0x3f,0x60626e8);
    x012_cost_fill(0x78);
    (*(volatile u32 *)0x06023B04) = 0x99c;
    x012_unit_has_held_triggers(0x3d, 0x2);
    x012_cost_fill(10);
    x012_e19(0x3d,0x80);
    x012_unit_has_held_triggers(0x3e, 0x1);
    x012_cost_fill(10);
    x012_e19(0x3e,0x80);
    x012_cost_fill(10);
    x012_unit_has_held_triggers(0x3f, 0x2);
    x012_cost_fill(10);
    x012_e19(0x3f,0x80);
    x012_cost_fill(0x1e);
    x012_unit_has_held_triggers(0x3d, 0x2);
    x012_unit_has_held_triggers(0x3e, 0x2);
    x012_unit_has_held_triggers(0x3f, 0x2);
    x012_cost_fill(0x14);
    x012_unit_slot_param(0x3d, -0x4000);
    x012_unit_slot_param(0x3f, -0x4000);
    x012_cost_fill(5);
    x012_unit_slot_param(0x3e, 0x4000);
    x012_cost_fill(5);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x5100000,0x5700000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3e,2);
    x012_AI(0x3e,0x5b00000,0x5700000);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x4d00000,0x5700000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3e,3);
    x012_AI(0x3e,0x5d00000,0x5900000);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x4b00000,0x5900000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3e,3);
    x012_AI(0x3e,0x5d00000,0x5d00000);
    x012_cost_fill(10);
    *(u16 *)((*(u32 *)0x0603CA80) + 2) = 0xd000;
    x012_ai_follow_order(0x20000,0x10000);
    x012_ai_return_home_ex(0x4700000,-1,0x5300000,1);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3f,3);
    x012_AI(0x3f,0x5100000,0x5500000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x4900000,0x5b00000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3f,3);
    x012_AI(0x3f,0x4d00000,0x5500000);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x4500000,0x5b00000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3f,3);
    x012_AI(0x3f,0x4900000,0x5500000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x4300000,0x5d00000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3f,3);
    x012_AI(0x3f,0x4700000,0x5700000);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x3f00000,0x5d00000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3f,3);
    x012_AI(0x3f,0x4500000,0x5900000);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x3d00000,0x5f00000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3f,3);
    x012_AI(0x3f,0x4300000,0x5b00000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x3900000,0x5f00000);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3f,3);
    x012_AI(0x3f,0x3f00000,0x5b00000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x3900000,0x6300000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3f,3);
    x012_AI(0x3f,0x3b00000,0x5b00000);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,2);
    x012_AI(0x3d,0x3900000,0x6700000);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3f,1);
    x012_AI(0x3f,0x3900000,0x5b00000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x3900000,0x6b00000);
    x012_cost_fill(10);
    x012_unit_slot_param(0x3f, -0x4000);
    x012_cost_fill(10);
    s1st_sound_cmd(0x22e);
    x012_ai_approach_attack(0x3d,3);
    x012_AI(0x3d,0x3900000,0x6f00000);
    x012_cost_fill(10);
    f_0605F67C(0x3f,0x347,0x594, 0xa);
    x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
    x012_ai_strategy_item(0x3e,0x10000000,0x10000000);
    x012_ai_strategy_item(0x3f,0x10000000,0x10000000);
    x012_cost_fill(0x3c);
    x012_ai_follow_order(0xa0000,0x50000);
    *(u16 *)((*(u32 *)0x0603CA80) + 2) = 0x2000;
    x012_ai_return_home_ex(0x5500000,-1,0x5700000,1);
    x012_occ_clear();
    x012_cost_fill(0x1e);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(10);
    x012_ai_strategy_item(0x83,0x5100000,0x5500000);
    x012_path_dirs(0x83,0x60655e8);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(10);
    x012_ai_strategy_item(0x81,0x5100000,0x5900000);
    x012_path_dirs(0x81,0x60655e8);
    x012_cost_fill(5);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(10);
    x012_ai_strategy_item(0x82,0x5500000,0x5500000);
    x012_path_dirs(0x82,0x60655e8);
    x012_cost_fill(0x1e);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(10);
    x012_ai_strategy_item(0x80,0x5300000,0x5700000);
    x012_path_dirs(0x80,0x60655e8);
    x012_cost_fill(0x1e);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x003_msg_arg_set(0x80,1);
    x003_msg_window(0x97c,0xa0,0x90,1);
    x002_cutscene_end();
    return 1;
  }
  return 0;
}

ORIG(0x0605F67C) void f_0605F67C(int param_1,int param_2,int param_3,int param_4)
{
  /* funcdiff: --args 61,839,1428,10;63,0,0,3;62,1000,-50,2;61,839,1428,1;61,5,7,7 */
  /* the grid's large step counts run the frame loop to the step limit and the two versions stop apart; these step counts end */
  int *o;
  int iVar1;
  int iVar2;
  int a0_00;
  int a0_01;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar9;
  
  o = (int *)x007_unit_obj(param_1);
  iVar1 = o[3];
  iVar2 = o[4];
  iVar9 = o[5];
  a0_00 = s1st_slDivFX(param_4 << 0x10,param_2 * 0x10000 - iVar1);
  a0_01 = s1st_slDivFX(param_4 << 0x10,param_3 * 0x10000 - iVar9);
  iVar3 = s1st___sdivsi3(0xb4,param_4);
  iVar4 = s1st_sqrtfx((param_2 - iVar1) * (param_2 - iVar1) + (param_3 - iVar9) * (param_3 - iVar9))
  ;
  iVar4 = s1st_slDivFX(0x10000,iVar4);
  iVar5 = s1st_slAtan(param_3 * 0x10000 - o[5],param_2 * 0x10000 - o[3]
                     );
  x005_obj_stop(o);
  o[10] = 0;
  o[11] = 0;
  o[12] = 0;
  o[15] = 0x80000000;
  o[16] = 0x80000000;
  o[17] = 0x80000000;
  *(short *)((u8 *)o + 8) = (short)iVar5;
  iVar5 = 0;
  do {
    o[7] = o[7] + 0x2000;
    o[8] = o[8] + -0x2000;
    s1st_wait_frames(2);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  iVar5 = 0;
  s1st_wait_frames(3);
  do {
    o[7] = o[7] + -0x2000;
    o[8] = o[8] + 0x2000;
    s1st_wait_frames(1);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  iVar5 = 1;
  s1st_sound_cmd(0x22f);
  if (1 < param_4) {
    do {
      iVar6 = s1st_slMulFX(a0_00,iVar5 << 0x10);
      o[3] = iVar6 + iVar1;
      iVar6 = ((s32 (*)())FN1ST(0x060057E0))((int)(short)((iVar3 * iVar5 * 0x10000) / 360));
      iVar6 = s1st_slMulFX(iVar6,-iVar4);
      o[4] = iVar6 + iVar2;
      iVar6 = s1st_slMulFX(a0_01,iVar5 << 0x10);
      o[5] = iVar6 + iVar9;
      s1st_wait_frames(1);
      iVar5 = iVar5 + 1;
    } while (iVar5 < param_4);
  }
  o[3] = param_2;
  o[4] = iVar2;
  o[5] = param_3;
  s1st_wait_frames(1);
  return;
}


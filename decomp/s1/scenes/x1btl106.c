/* X1BTL106.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_print_str ((s32 (*)())0x0600D298)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605F2DC ((s32 (*)())0x0605F2DC)
#define f_06060460 ((s32 (*)())0x06060460)
#define f_060604E0 ((s32 (*)())0x060604E0)
#define f_06060658 ((s32 (*)())0x06060658)
#define f_060606F0 ((s32 (*)())0x060606F0)
#define f_06060768 ((s32 (*)())0x06060768)
#define f_06060820 ((s32 (*)())0x06060820)
#define f_06060888 ((s32 (*)())0x06060888)
#define f_06060E38 ((s32 (*)())0x06060E38)
#define f_06060F64 ((s32 (*)())0x06060F64)
#define f_06060FE0 ((s32 (*)())0x06060FE0)
void f_0605E258(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E328(void);
undefined1 f_0605E36C(void);
undefined4 f_0605E460(int param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E574(void);
undefined4 f_0605E59C(void);
undefined4 f_0605E5B0(void);
undefined4 f_0605E5CC(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E644(undefined4 param_1,undefined4 param_2,int param_3);
void f_0605F210(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F7D0(short param_1,int param_2,int param_3,undefined2 *param_4,undefined2 *param_5);
void f_0605F9D0(void);

ORIG(0x0605E258) void f_0605E258(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int unaff_r11;
  int in_pr;
  
  iVar1 = x002_flag_test(0x282);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x281);
    if (iVar1 == 0) {
      iVar1 = x002_get_unit_record(6);
      *(undefined1 *)(iVar1 + 0x96) = 1;
      *(undefined1 *)(iVar1 + 0x97) = 0;
      x002_cutscene_begin();
      x012_ai_strategy_magic(6,1,param_3,param_4,in_pr,unaff_r11);
      x012_occ_clear();
      iVar1 = (*(volatile u32 *)0x06064B68);
      x012_unit_set_trigger_mask(6,(*(volatile u32 *)0x06064B68));
      x012_cost_fill(0x14,iVar1,param_3,param_4,in_pr,unaff_r11);
      (*(volatile u32 *)0x06023B04) = 0x998;
      x012_e19(6,0x80,param_3,param_4);
      (*(code *)0x27180e0)(6,1);
      iVar1 = x002_get_unit_record(6);
      *(undefined1 *)(iVar1 + 0x96) = 0;
      x002_cutscene_end();
      x002_flag_set(0x281);
    }
  }
  return;
}

ORIG(0x0605E328) undefined4 f_0605E328(void)
{
  int iVar1;
  
  x002_flag_set(0x22d);
  iVar1 = x002_flag_test(0x41e);
  if (iVar1 == 0) {
    ((s32 (*)())f_0605E644)();
    x002_flag_set(0x41e);
  }
  return 0;
}

ORIG(0x0605E36C) undefined1 f_0605E36C(void)
{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined1 uVar5;
  
  iVar2 = x002_flag_test(0x280);
  if (iVar2 == 0) {
    iVar2 = x002_flag_test(0x114);
    if ((iVar2 != 0) && (iVar2 = x002_flag_test(0x200), iVar2 != 0)) {
      x002_flag_set(0x283);
    }
    iVar2 = x002_flag_test(0x283);
    if ((iVar2 != 0) && (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == *(char *)((*(volatile u32 *)0x0602A054) + 0x102))) {
      ((s32 (*)())f_0605F210)();
      x002_flag_set(0x280);
    }
  }
  uVar5 = 0;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x01') {
    bVar1 = false;
    iVar2 = 0x81;
    do {
      iVar3 = x002_get_unit_record(iVar2);
      if ((((*(char *)(iVar3 + 0x97) != '\t') &&
           (uVar4 = x012_unit_slot_flags((int)(short)iVar2), (uVar4 & 0x40) == 0)) &&
          (*(char *)(iVar3 + 0x98) == '\x01')) && (0 < *(short *)(iVar3 + 0x82))) {
        bVar1 = true;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0xbc);
    uVar5 = 0;
    if (!bVar1) {
      uVar5 = 1;
    }
  }
  return uVar5;
}

ORIG(0x0605E460) undefined4 f_0605E460(int param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  uint a1;
  int unaff_r9;
  int in_pr;
  
  f_06060E38();
  iVar1 = x002_flag_test(0x281);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(6);
    if ((*(short *)(iVar1 + 0x82) < 1) &&
       (iVar1 = x002_get_unit_record(6), *(char *)(iVar1 + 0x99) != '\0')) {
      x002_cutscene_begin();
      x012_ai_strategy_magic(6,1,param_3,param_4,in_pr,unaff_r9);
      x012_occ_clear();
      (*(volatile u32 *)0x06023B04) = 0x99a;
      x012_e19(6,0x80,param_3,param_4);
      x002_cutscene_end();
      x002_flag_set(0x282);
    }
  }
  iVar1 = f_06060888(param_1);
  if (iVar1 != 0) {
    iVar2 = x002_flag_test(0x22d);
    if (iVar2 != 0) {
      a1 = 4;
      if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
        a1 = (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
      }
      iVar1 = x012_unit_move_to_group((int)(short)param_1,a1,(int)(short)iVar1);
      x007_unit_vanish(param_1);
      if ((short)iVar1 == 0) {
        iVar1 = x002_get_unit_record(param_1);
        *(undefined2 *)(iVar1 + 0x82) = 0;
        *(undefined1 *)(iVar1 + 0x99) = 0;
      }
    }
  }
  return 0;
}

ORIG(0x0605E574) undefined4 f_0605E574(void)
{
  (*(volatile u32 *)0x06064B68) = 0;
  ((s32 (*)())f_0605E258)();
  f_0605F2DC();
  return 0;
}

ORIG(0x0605E59C) undefined4 f_0605E59C(void)
{
  x002_force_set(6,0);
  return 0;
}

ORIG(0x0605E5B0) undefined4 f_0605E5B0(void)
{
  x002_force_set(6,0);
  return 0;
}

ORIG(0x0605E5CC) undefined4 f_0605E5CC(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x282);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x281), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x9a7;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a8;
  }
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E644) void f_0605E644(undefined4 param_1,undefined4 param_2,int param_3)
{
  short sVar1;
  short *psVar2;
  int iVar3;
  dword dVar4;
  int iVar5;
  dword dVar6;
  dword dVar7;
  int unaff_r12;
  int unaff_r13;
  int unaff_r14;
  int in_pr;
  
  x007_map_reset();
  dVar4 = 0x2d0000;
  x012_range_from_cost(0x60617e4,0x2d0000);
  x022_cutscene_start(0x06061694);
  psVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(volatile u32 *)0x06023B04) = 0x985;
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *psVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar3 = x012_unit_path_to(0x3e,dVar4,param_3,0x603ca80,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x012_unit_path_to(0x3f,dVar4,param_3,0,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x012_unit_path_to(0x40,dVar4,param_3,0,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x012_unit_path_to(0x41,dVar4,param_3,0,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x012_unit_path_to(0x46,dVar4,param_3,0,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x012_unit_path_to(0x42,dVar4,param_3,0,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x012_unit_path_to(0x43,dVar4,param_3,0,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x012_unit_path_to(0x44,dVar4,param_3,0,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x012_unit_path_to(0x45,dVar4,param_3,0,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x012_unit_path_to(6,dVar4,param_3,0,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x012_e36(6,5);
  iVar3 = f_06060658(0x96);
  *(dword *)(iVar3 + 0x10) = 0xffbffffe;
  f_06060820(0x96,0xb00000,0x1000000,0x6060820);
  iVar3 = f_06060658(0x97);
  *(dword *)(iVar3 + 0x10) = 0xffbffffe;
  f_06060820(0x97,0xc00000,0xf00000,0x6060820);
  iVar3 = f_06060658(0x98);
  *(dword *)(iVar3 + 0x10) = 0xffbffffe;
  f_06060820(0x98,0xa00000,0xf00000,0x6060820);
  iVar3 = f_06060658(0x99);
  *(dword *)(iVar3 + 0x10) = 0xffbffffe;
  f_06060820(0x99,0xb00000,0xf00000,0x6060820);
  iVar3 = f_06060658(0x9a);
  *(dword *)(iVar3 + 0x10) = 0xffbffffe;
  f_06060820(0x9a,0xb00000,0xe00000,0x6060820);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x012_unit_path_to_partial(0,0x20000,0x10000,0x607015c,in_pr,unaff_r14);
  x012_e36(0,2);
  dVar4 = 0x700000;
  x012_AI(0,0xf00000,0x700000,0x607018c,in_pr);
  dVar6 = 0x6070198;
  x012_unit_slot_flags(0);
  iVar3 = 1;
  x012_e36(0,1);
  x012_cost_fill(0x1e,iVar3,dVar4,dVar6,in_pr,unaff_r14);
  x012_ai_strategy_item(1,0xf00000,0x700000,0x60701a4,in_pr);
  x012_e36(1,2);
  dVar6 = 0x500000;
  x012_AI(1,0xd00000,0x500000,0x607018c,in_pr);
  x012_unit_slot_flags(1);
  x012_e36(1,1);
  x012_unit_slot_param(1);
  x012_ai_strategy_item(0x3d,0xf00000,0x700000,0x60701a4,in_pr);
  x012_e36(0x3d,2);
  dVar4 = dVar6;
  x012_AI(0x3d,0x1100000,0x500000,0x607018c,in_pr);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  iVar3 = 0;
  dVar7 = 0x6070210;
  x012_unit_slot_param(0x3d);
  x012_cost_fill(0x1e,iVar3,dVar4,dVar7,in_pr,unaff_r14);
  x012_monster(0,1,dVar4,dVar7,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_e36(0,3);
  iVar3 = 3;
  x012_e36(1,3);
  dVar7 = 0x60701bc;
  x012_unit_set_ai_mode(1,iVar3);
  x012_cost_fill(0x1e,iVar3,dVar4,dVar7,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0,0x3d);
  x012_unit_set_trigger_mask(1,0x3d);
  x012_e36(0,3);
  iVar3 = 3;
  x012_e36(1,3);
  dVar7 = 0x60701bc;
  x012_unit_set_ai_mode(1,iVar3);
  x012_cost_fill(0x1e,iVar3,dVar4,dVar7,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3d,1);
  iVar3 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar3);
  x012_unit_set_trigger_mask(0x3d,0);
  iVar3 = 3;
  x012_e36(0x3d,3);
  dVar7 = 0x60701bc;
  x012_unit_set_ai_mode(0x3d,iVar3);
  x012_cost_fill(0x1e,iVar3,dVar4,dVar7,in_pr,unaff_r14);
  x012_unit_path_to_partial(0x3d,0x20000,0x10000,0x607015c,in_pr,unaff_r14);
  x012_e36(0x3d,2);
  dVar4 = dVar6;
  x012_AI(0x3d,0x1300000,0x500000,0x607018c,in_pr);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_unit_has_held_triggers(0x3d);
  x012_unit_set_trigger_mask(0x3d,0x3e);
  iVar3 = 0x80;
  dVar7 = 0x60700e4;
  x012_e19(0x3d,0x80,dVar4,0x60700e4);
  iVar3 = x012_unit_path_to(0x3d,iVar3,dVar4,dVar7,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x1100000,0x500000,0x607018c,in_pr);
  dVar4 = 0x6070198;
  x012_unit_slot_flags(0x3d);
  iVar3 = 1;
  x012_e36(0x3d,1);
  x012_cost_fill(1,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x3d,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_unit_set_trigger_mask(1,0x3d);
  x012_unit_has_held_triggers(0);
  x012_unit_has_held_triggers(1);
  iVar3 = 0x3e;
  dVar4 = 0x60701f8;
  x012_unit_set_trigger_mask(0x3d,0x3e);
  x012_cost_fill(0x1e,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  x012_ai_strategy_item(0x3e,0x1700000,0xc00000,0x60701a4,in_pr);
  dVar4 = 0x40000;
  dVar6 = 0x20000;
  dVar7 = 0x607015c;
  x012_unit_path_to_partial(0x3e,0x40000,0x20000,0x607015c,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x3e,dVar4,dVar6,dVar7,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x012_unit_path_to(0x3e,dVar4,dVar6,1,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_e36(0x3e,2);
  dVar6 = 0xa00000;
  x012_AI(0x3e,0x1700000,0xa00000,0x607018c,in_pr);
  dVar4 = 0x6070198;
  x012_unit_slot_flags(0x3e);
  iVar5 = 1;
  x012_e36(0x3e,1);
  x012_cost_fill(1,iVar5,dVar6,dVar4,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x3e,iVar5,dVar6,dVar4,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x012_cost_fill(0xf,iVar5,dVar6,dVar4,in_pr,unaff_r14);
  x012_unit_has_held_triggers(0x3e);
  x012_e19(0x3e,0x80,dVar6,0x60700e4);
  dVar4 = 0x60701f8;
  x012_unit_set_trigger_mask(0x3e,0x3f);
  iVar3 = 1;
  x012_ai_strategy_magic(0x3f,1,dVar6,dVar4,in_pr,unaff_r14);
  dVar4 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x5000;
  x012_occ_clear();
  x012_cost_fill(0x1e,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x3f,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  dVar4 = 0x606117c;
  dVar7 = 0x6070168;
  x012_path_dirs(0x3f,0x606117c,dVar6,0x6070168,in_pr,unaff_r14);
  x012_cost_fill(0x3c,dVar4,dVar6,dVar7,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3f,0x3e);
  x012_e19(0x3f,0x80,dVar6,0x60700e4);
  x012_unit_set_trigger_mask(0x3f,0x40);
  iVar5 = 3;
  x012_e36(0x3f,3);
  dVar4 = 0x60701bc;
  x012_unit_set_ai_mode(0x3f,iVar5);
  iVar3 = x012_unit_path_to(0x40,iVar5,dVar6,dVar4,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x012_unit_path_to(0x43,iVar5,dVar6,1,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x012_unit_path_to(0x44,iVar5,dVar6,1,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x012_unit_path_to(0x45,iVar5,dVar6,1,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = 1;
  x012_ai_strategy_magic(0x40,1,dVar6,1,in_pr,unaff_r14);
  dVar4 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x012_occ_clear();
  x012_cost_fill(0x1e,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x43,0x40);
  x012_unit_has_held_triggers(0x43);
  x012_unit_set_trigger_mask(0x44,0x40);
  x012_unit_has_held_triggers(0x44);
  x012_unit_set_trigger_mask(0x45,0x40);
  iVar3 = 2;
  dVar4 = 0x60701e0;
  x012_unit_has_held_triggers(0x45);
  x012_cost_fill(0x1e,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x40,0x3f);
  iVar3 = 3;
  x012_e36(0x40,3);
  dVar4 = 0x60701bc;
  x012_unit_set_ai_mode(0x40,iVar3);
  x012_cost_fill(0xf,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  iVar3 = 0x41;
  dVar4 = 0x60701f8;
  x012_unit_set_trigger_mask(0x40,0x41);
  x012_cost_fill(0xf,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  iVar3 = 0x80;
  dVar4 = 0x60700e4;
  x012_e19(0x3f,0x80,dVar6,0x60700e4);
  iVar3 = x012_unit_path_to(0x41,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = 1;
  x012_ai_strategy_magic(0x41,1,dVar6,1,in_pr,unaff_r14);
  dVar4 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  x012_occ_clear();
  x012_cost_fill(0x3c,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  x012_unit_has_held_triggers(0x41);
  iVar3 = 0x80;
  dVar4 = 0x60700e4;
  x012_e19(0x41,0x80,dVar6,0x60700e4);
  x012_cost_fill(0xf,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  iVar3 = 2;
  dVar4 = 0x60701e0;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0xf,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  f_060606F0(0x96,0x60613dc);
  iVar5 = -0x8000;
  dVar4 = 0x6070210;
  iVar3 = iVar5;
  x012_unit_slot_param(0x41);
  iVar3 = x012_unit_path_to(0x41,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar4 = 0x1300000;
  x012_AI(0x41,0xb00000,0x1300000,0x607018c,in_pr);
  dVar6 = 0x6070198;
  x012_unit_slot_flags(0x41);
  iVar3 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar3,dVar4,dVar6,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x41,iVar3,dVar4,dVar6,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  f_06060768(0x96);
  dVar6 = 0x10000000;
  dVar4 = dVar6;
  f_06060820(0x96,0x10000000,0x10000000,0x6060820);
  x012_e19(0x41,0x80,dVar4,0x60700e4);
  x012_e36(0x41,2);
  dVar4 = 0x1100000;
  x012_AI(0x41,0xb00000,0x1100000,0x607018c,in_pr);
  dVar7 = 0x6070198;
  x012_unit_slot_flags(0x41);
  iVar3 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(0x1e,iVar3,dVar4,dVar7,in_pr,unaff_r14);
  x012_unit_has_held_triggers(0x41);
  dVar7 = 0x6070210;
  x012_unit_slot_param(0x41);
  iVar3 = x012_unit_path_to(0x41,iVar5,dVar4,dVar7,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar4 = 0x1300000;
  x012_AI(0x41,0xb00000,0x1300000,0x607018c,in_pr);
  dVar7 = 0x6070198;
  x012_unit_slot_flags(0x41);
  iVar5 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar5,dVar4,dVar7,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x41,iVar5,dVar4,dVar7,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x012_cost_fill(0xf,iVar5,dVar4,dVar7,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x41,iVar5,dVar4,dVar7,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar4 = 0x1500000;
  x012_AI(0x41,0xb00000,0x1500000,0x607018c,in_pr);
  dVar7 = 0x6070198;
  x012_unit_slot_flags(0x41);
  iVar3 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar3,dVar4,dVar7,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x41,iVar3,dVar4,dVar7,in_pr,unaff_r14);
  iVar5 = 0x80;
  dVar7 = 0x60700e4;
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x012_e19(0x41,0x80,dVar4,0x60700e4);
  x012_cost_fill(0x1e,iVar5,dVar4,dVar7,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(6,iVar5,dVar4,dVar7,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x012_e36(6,5);
  f_060606F0(0x97,0x606147c);
  f_060606F0(0x98,0x606151c);
  f_060606F0(0x9a,0x60615bc);
  f_06060768(0x9a);
  f_06060820(0x97,0x10000000,0x10000000,0x6060820);
  f_06060820(0x98,0x10000000,0x10000000,0x6060820);
  f_06060820(0x99,0x10000000,0x10000000,0x6060820);
  f_06060820(0x9a,0x10000000,0x10000000,0x6060820);
  x012_unit_has_held_triggers(0x41);
  x012_e19(0x41,0x80,dVar6,0x60700e4);
  x012_e19(6,0x80,dVar6,0x60700e4);
  x012_unit_has_held_triggers(0x41);
  iVar3 = 0x80;
  dVar4 = 0x60700e4;
  x012_e19(0x41,0x80,dVar6,0x60700e4);
  x012_cost_fill(0xf,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  iVar3 = 2;
  dVar4 = 0x60701e0;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0xf,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x41,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar4 = 0x1300000;
  x012_AI(0x41,0xb00000,0x1300000,0x607018c,in_pr);
  dVar6 = 0x6070198;
  x012_unit_slot_flags(0x41);
  iVar5 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar5,dVar4,dVar6,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x41,iVar5,dVar4,dVar6,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x012_cost_fill(0x1e,iVar5,dVar4,dVar6,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x41,iVar5,dVar4,dVar6,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar6 = 0x1100000;
  x012_AI(0x41,0xb00000,0x1100000,0x607018c,in_pr);
  dVar4 = 0x6070198;
  x012_unit_slot_flags(0x41);
  iVar3 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x41,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  dVar4 = 0x60611cc;
  dVar7 = 0x6070168;
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x012_path_dirs(6,0x60611cc,dVar6,0x6070168,in_pr,unaff_r14);
  x012_cost_fill(0x1e,dVar4,dVar6,dVar7,in_pr,unaff_r14);
  x012_e19(6,0x80,dVar6,0x60700e4);
  iVar3 = 0x41;
  dVar4 = 0x60701f8;
  x012_unit_set_trigger_mask(6,0x41);
  iVar3 = x012_unit_path_to(6,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_e36(6,2);
  dVar4 = 0xe00000;
  x012_AI(6,0xb00000,0xe00000,0x607018c,in_pr);
  dVar6 = 0x6070198;
  x012_unit_slot_flags(6);
  iVar5 = 1;
  x012_e36(6,1);
  x012_cost_fill(1,iVar5,dVar4,dVar6,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(6,iVar5,dVar4,dVar6,in_pr,unaff_r14);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x012_cost_fill(0xf,iVar5,dVar4,dVar6,in_pr,unaff_r14);
  iVar3 = 8;
  x012_e36(6,8);
  x012_cost_fill(10,iVar3,dVar4,dVar6,in_pr,unaff_r14);
  x012_e36(6,2);
  dVar6 = 0xf00000;
  x012_AI(6,0xb00000,0xf00000,0x607018c,in_pr);
  x012_unit_slot_flags(6);
  x012_e36(6,1);
  dVar4 = 0x60611f0;
  dVar7 = 0x6070168;
  x012_path_dirs(6,0x60611f0,dVar6,0x6070168,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x41,dVar4,dVar6,dVar7,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x012_unit_path_to(0x46,dVar4,dVar6,0,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  dVar4 = 0x6061274;
  dVar7 = 0x6070168;
  x012_path_dirs(0x46,0x6061274,dVar6,0x6070168,in_pr,unaff_r14);
  x012_cost_fill(4,dVar4,dVar6,dVar7,in_pr,unaff_r14);
  s1st_sound_cmd(0x218);
  x012_tile_is_free(3,dVar4);
  (*(volatile s32 *)0x06064B6C) = 0x20;
  do {
    sVar1 = (short)(*(volatile s32 *)0x06064B6C) * 0x80;
    if (((*(volatile s32 *)0x06064B6C) & 1) == 0) {
      sVar1 = (short)(*(volatile s32 *)0x06064B6C) * -0x80;
    }
    *(*(s16 *volatile *)0x0603CA80) = sVar1 + 0xec00U;
    *(*(u16 *volatile *)0x0603CA20) = sVar1 + 0xec00U;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x012_cost_fill(1,dVar4,dVar6,dVar7,in_pr,unaff_r14);
    (*(volatile s32 *)0x06064B6C) = (*(volatile s32 *)0x06064B6C) - 1;
  } while (-1 < (int)(*(volatile s32 *)0x06064B6C));
  dVar7 = 0x6070180;
  x012_ai_return_home(0x46,dVar4,dVar6,0x6070180,in_pr);
  x012_cost_fill(0x1e,dVar4,dVar6,dVar7,in_pr,unaff_r14);
  iVar3 = x012_unit_path_to(0x42,dVar4,dVar6,dVar7,in_pr,unaff_r14);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x012_unit_set_trigger_mask(0x40,6);
  x012_unit_set_trigger_mask(0x43,6);
  x012_unit_set_trigger_mask(0x44,6);
  x012_unit_set_trigger_mask(0x45,6);
  iVar3 = 1;
  x012_ai_strategy_magic(0x42,1,dVar6,0x607024c,in_pr,unaff_r14);
  dVar4 = 0x6070288;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x012_occ_clear();
  x012_cost_fill(0x1e,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  x012_monster(0x40,0x45,dVar6,dVar4,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_monster(0x43,0x44,dVar6,dVar4,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_monster(0x42,0x40,dVar6,dVar4,in_pr,unaff_r14,unaff_r13,unaff_r12);
  iVar3 = 0x80;
  x012_e19(0x40,0x80,dVar6,dVar4);
  x012_cost_fill(0xf,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  x012_e19(0x40,0x80,dVar6,dVar4);
  x012_unit_has_held_triggers(0x43);
  x012_unit_has_held_triggers(0x44);
  x012_unit_has_held_triggers(0x45);
  iVar3 = 3;
  x012_e36(0x42,3);
  x012_unit_set_ai_mode(0x42,iVar3);
  dVar7 = 0x60701b0;
  x012_e36(0x42,1);
  dVar4 = 0x6061320;
  x012_path_dirs(0x42,0x6061320,dVar6,dVar7,in_pr,unaff_r14);
  dVar7 = 0x6070180;
  x012_ai_return_home(0x42,dVar4,dVar6,0x6070180,in_pr);
  x012_cost_fill(0x1e,dVar4,dVar6,dVar7,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x42,0);
  x012_unit_has_held_triggers(0x42);
  x012_e19(0x42,0x80,dVar6,dVar7);
  x012_unit_set_trigger_mask(0x42,0x40);
  x012_e19(0x42,0x80,dVar6,dVar7);
  iVar3 = 2;
  x012_unit_has_held_triggers(0x40);
  x012_cost_fill(0xf,iVar3,dVar6,dVar7,in_pr,unaff_r14);
  iVar3 = 0x44;
  x012_unit_set_trigger_mask(0x40,0x44);
  x012_cost_fill(0xf,iVar3,dVar6,dVar7,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x40,0x43);
  x012_e19(0x40,0x80,dVar6,dVar7);
  iVar3 = 1;
  x012_ai_strategy_magic(0,1,dVar6,0x607024c,in_pr,unaff_r14);
  dVar4 = 0x6070288;
  x012_occ_clear();
  x012_cost_fill(0xf,iVar3,dVar6,dVar4,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(1,0x3d);
  x012_e19(1,0x80,dVar6,dVar4);
  x012_monster(0,0x3d,dVar6,dVar4,in_pr,unaff_r14,unaff_r13,unaff_r12);
  iVar3 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar3);
  iVar3 = 3;
  x012_e36(0x3d,3);
  dVar4 = 0x60701bc;
  x012_unit_set_ai_mode(0x3d,iVar3);
  x012_e19(0x3d,0x80,dVar6,dVar4);
  iVar3 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1,iVar3);
  iVar3 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar3);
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
  return;
}

ORIG(0x0605F210) void f_0605F210(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int unaff_r11;
  int in_pr;
  
  x002_cutscene_begin();
  x012_ai_strategy_magic(0x80,1,param_3,param_4,in_pr,unaff_r11);
  x012_occ_clear();
  (*(volatile u32 *)0x06023B04) = 0x997;
  x012_e19(0x80,0x80,param_3,param_4);
  x012_unit_path_to_partial(0x80,0x20000,0x10000,param_4,in_pr,unaff_r11);
  x012_e36(0x80,2);
  x012_AI(0x80,0x2900000,0x2500000,param_4,in_pr);
  x012_unit_slot_flags(0x80);
  x012_e36(0x80,1);
  x012_unit_path_to_partial(0x80,0x40000,0x20000,param_4,in_pr,unaff_r11);
  x012_unit_slot_param(0x80);
  FUN_06070480(0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F7D0) undefined4 f_0605F7D0(short param_1,int param_2,int param_3,undefined2 *param_4,undefined2 *param_5)
{
  uint uVar1;
  undefined4 uVar2;
  short sVar3;
  undefined1 uVar4;
  int iVar5;
  
  iVar5 = (int)param_1;
  if (iVar5 == 0x86) {
    uVar4 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x03';
    if (!(bool)uVar4) {
      return 0;
    }
LAB_0605f96c:
    x012_unit_set_ai_mode(iVar5,(int)uVar4);
    uVar2 = 0;
  }
  else {
    if (iVar5 < 0x87) {
      if (iVar5 != 6) {
        return 0;
      }
      iVar5 = x012_ai_approach_attack(6,param_2,param_3,(int)param_4,(int)param_5,2);
      if ((short)iVar5 == 1) {
        return 1;
      }
      iVar5 = x002_get_unit_record(6);
      iVar5 = x012_ai_attack_from(6,(int)*(undefined1 *)(iVar5 + 0x7c),
                                  (int)*(undefined1 *)(iVar5 + 0x7e),(int)param_4,param_2,param_3,10
                                 );
      if ((short)iVar5 == 1) {
        *param_5 = 0xffff;
        param_5[1] = 0xffff;
        return 1;
      }
    }
    else {
      if (iVar5 != 0x89) {
        if (iVar5 != 0x8a) {
          return 0;
        }
        sVar3 = f_06060F64(3);
        if ((sVar3 == 0) && (sVar3 = f_06060F64(4), sVar3 == 0)) {
          iVar5 = x002_flag_test(0x11e);
          if (iVar5 != 0) {
            iVar5 = s1st_text_cell_addr(10,10);
            s1st_print_str(0x605f7cc,iVar5);
            s1st_wait_frames(10);
          }
          iVar5 = x012_e36(0x8a,0);
          if ((short)iVar5 != 1) {
            return 0;
          }
          iVar5 = x012_ai_trigger_param(0x8a,0);
          x012_unit_set_ai_mode(0x8a,(int)(short)iVar5);
          x012_ai_approach_attack(0x8a,param_2,param_3,(int)param_4,(int)param_5,0);
          return 1;
        }
        uVar4 = 0xf;
        goto LAB_0605f96c;
      }
      uVar1 = x012_e41(0x89);
      if ((uVar1 & 1) != 0) {
        return 0;
      }
      sVar3 = f_06060FE0(0x89,6,0);
      if (sVar3 == 1) {
        uVar1 = x012_e41(0x89);
        x012_unit_set_trigger_mask(0x89,uVar1 & 1);
        return 0;
      }
    }
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    *param_5 = 0xffff;
    param_5[1] = 0xffff;
    uVar2 = 1;
  }
  return uVar2;
}

ORIG(0x0605F9D0) void f_0605F9D0(void)
{
  uint uVar1;
  dword dVar2;
  
  (*(byte *volatile *)0x06064B7C) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06064B7C) & 2) == 0) {
    (*(volatile u32 *)0x06064B78) = 0x29210c;
    (*(volatile u16 *)0x06064B74) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06064B78) = 0x60a000c;
    (*(volatile u16 *)0x06064B74) = (*(volatile s16 *)0x060A0008);
  }
  f_06060460();
  uVar1 = (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x101);
  if (uVar1 == 1) {
    dVar2 = 0x6064a58;
  }
  else {
    if (uVar1 != 4) {
      return;
    }
    dVar2 = 0x6064ad0;
  }
  uVar1 = f_060604E0(dVar2);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_060703e4 ((s32 (*)())0x060703E4)
#define FUN_06070468 ((s32 (*)())0x06070468)
#undef f_0605F2DC
void f_0605F2DC(void);

ORIG(0x0605F2DC) void f_0605F2DC(void)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  undefined2 *a3;
  int a1;




  
  (*(code *)0x2431250)(0x15c,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  x012_range_from_cost(0x60617e4,0x2d0000);
  x012_battle_deploy(0x60617f0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  dVar3 = 0x6023af0;
  (*(volatile u32 *)0x06023B04) = 0x99b;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_monster(0,1);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  iVar1 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1);
  x012_e19(1,0x80);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_e19(0x3e,0x80);
  x012_unit_set_trigger_mask(0,0x3e);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(1,0x3e);
  x012_cost_fill(0xf);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e36(0x3e,1);
  x012_e19(0x3e,0x80);
  iVar1 = 1;
  x012_monster(0,1);
  x012_cost_fill(0xf);
  iVar1 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_unit_set_trigger_mask(0,0x3e);
  x012_unit_set_trigger_mask(1,0x3e);
  x012_e19(0x3e,0x80);
  dVar2 = 0x606139c;
  x012_path_dirs(0x3e,0x606139c);
  x012_cost_fill(0x2d);
  x012_e19(0x3e,0x80);
  FUN_060703e4(0,0x1003e,0x60619b0);
  FUN_060703e4(1,0x1003e,0x60619b0);
  FUN_060703e4(0x3d,0x1003e,0x60619b0);
  x012_unit_path_to_partial(0x3e,0x80000,0x10000);
  x012_e36(0x3e,2);
  dVar3 = 0xb00000;
  dVar2 = 0x1700000;
  x012_AI(0x3e,0x1700000,0xb00000);
  x012_cost_fill(0x3c);
  x012_path_xy(0);
  x012_path_xy(1);
  x012_path_xy(0x3d);
  iVar1 = 1;
  x012_monster(0,1);
  x012_cost_fill(0xf);
  x012_unit_set_trigger_mask(0,0x3d);
  x012_unit_set_trigger_mask(1,0x3d);
  x012_e19(1,0x80);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  a1 = -0x4000;
  x012_unit_slot_param(0x3d, -0x4000);
  x012_e19(0x3d,0x80);
  iVar1 = a1;
  x012_unit_slot_param(1);
  x012_cost_fill(0xf);
  x012_unit_slot_param(0);
  x012_cost_fill(0xf);
  iVar1 = 0x5a;
  x012_cell_taken(0xffbc0000,0x5a);
  x012_cost_fill(0x5a);
  x012_cost_fill(0x1e);
  iVar1 = 0x3c;
  x012_cell_taken(0x160000,0x3c);
  x012_cost_fill(0x3c);
  x012_unit_set_trigger_mask(1,0x3d);
  x012_unit_set_trigger_mask(0,0x3d);
  iVar1 = 4;
  x012_e36(1,4);
  x012_unit_set_ai_mode(1);
  iVar1 = 4;
  x012_e36(0,4);
  x012_unit_set_ai_mode(0);
  x012_e19(0,0x80);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  x012_e19(0x3d,0x80);
  x012_unit_has_held_triggers(1, 0x2);
  x012_e19(1,0x80);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  x012_cost_fill(0xf);
  x012_unit_slot_param(0x3d, 0x2000);
  x012_e19(0x3d,0x80);
  x012_unit_set_trigger_mask(0x3d,0);
  x012_e19(0x3d,0x80);
  x012_monster(0,1);
  iVar1 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  x012_e36(1,2);
  x012_AI(1,0x2900000,0x1b00000);
  x012_unit_slot_flags(1);
  x012_e36(1,1);
  x012_ai_strategy_item(1,0x10000000,0x10000000);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2900000,0x1b00000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}


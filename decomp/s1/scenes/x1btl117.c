/* X1BTL117.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_object_id_alloc ((s32 (*)())0x06054530)
#define x007_statics_place ((s32 (*)())0x06054518)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define f_0605E258 ((s32 (*)())FN(0x0605E258))
#define f_0605E2FC ((s32 (*)())FN(0x0605E2FC))
#define f_0605E37C ((s32 (*)())FN(0x0605E37C))
#define f_0605E4E8 ((s32 (*)())FN(0x0605E4E8))
#define f_0605EE20 ((s32 (*)())FN(0x0605EE20))
#define f_0605EED4 ((s32 (*)())FN(0x0605EED4))
#define f_06060488 ((s32 (*)())FN(0x06060488))
#define f_06060500 ((s32 (*)())FN(0x06060500))
#define f_06060620 ((s32 (*)())FN(0x06060620))
#define f_0606081C ((s32 (*)())FN(0x0606081C))
int f_0605E4B0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E568(int param_1,undefined4 param_2,undefined4 param_3,int param_4);
void f_0605E7D8(void);
void f_0605E810(void);
void f_0605E848(void);
void f_0605E890(void);
undefined4 f_0605E8D8(void);
undefined4 f_0605EA18(int param_1);
undefined4 f_0605EC30(void);
undefined4 f_0605EC78(void);
int f_0605ED00(uint param_1,undefined4 param_2,int param_3,int param_4);
void f_0605ED6C(void);
void f_0605F434(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F61C(void);
undefined4 f_0605F64C(short param_1);

ORIG(0x0605E4B0) int f_0605E4B0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9ac;
  x012_e19(-1,0x80,param_3,param_4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E568) void f_0605E568(int param_1,undefined4 param_2,undefined4 param_3,int param_4)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  dword a1;
  int iVar4;
  dword dVar5;
  dword dVar6;
  
  iVar1 = x007_object_id_alloc();
  x002_cutscene_begin();
  iVar2 = f_0605E4E8(BANK_ITEM_S1(ITEM_S1_RUIN_MAP_4),&(*(u8 *)((u8 *)pipe_frame + 0x0)),&(*(u8 *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 0x12;
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9ad;
    s1st_load_wait();
    x012_e19(-1,0x80,iVar4,param_4);
  }
  else {
    iVar2 = 0;
    s1st_debug_print(0x605e560,0,0x12);
    s1st_sound_cmd(0x232);
    x012_list_adjacent(0x3c,iVar2,iVar4,param_4);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x003_msg_arg_set(param_1,1);
    (*(volatile u32 *)0x06023B04) = 0x9a9;
    s1st_load_wait();
    x012_e19(-1,0x80,iVar4,param_4);
    iVar2 = iVar1;
    x007_statics_place(0x6060c18,iVar1);
    x012_cost_fill(5,iVar2,iVar4,param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar6 = 0x607024c;
    x012_ai_strategy_magic(iVar1,1,iVar4,0x607024c,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar5 = 0x2300000;
    x012_AI(iVar1,0x4b00000,0x2300000,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)));
    iVar2 = 3;
    x012_ai_approach_attack(iVar1,3,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(5,iVar2,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    x012_e19(iVar1,0x80,dVar5,dVar6);
    x012_unit_path_to_partial(iVar1,0x30000,0x10000,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar5 = 0x2500000;
    x012_AI(iVar1,0x4d00000,0x2500000,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)));
    iVar2 = 3;
    x012_ai_approach_attack(iVar1,3,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(5,iVar2,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar5 = 0x2700000;
    x012_AI(iVar1,0x4f00000,0x2700000,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)));
    iVar2 = 3;
    x012_ai_approach_attack(iVar1,3,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(5,iVar2,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar6 = 0x607024c;
    x012_ai_strategy_magic(param_1,1,dVar5,0x607024c,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar5 = 0x2900000;
    x012_AI(iVar1,0x4d00000,0x2900000,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)));
    iVar2 = 3;
    x012_ai_approach_attack(iVar1,3,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    iVar4 = 0;
    x012_occ_clear();
    x002_flag_set(0x552);
    x002_flag_set(0x301);
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(10,iVar2,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    do {
      iVar3 = x012_unit_path_to(iVar1,iVar2,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      *(int *)(iVar3 + 0x1c) = *(int *)(iVar3 + 0x1c) + -0x1000;
      iVar3 = x012_unit_path_to(iVar1,iVar2,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      *(int *)(iVar3 + 0x20) = *(int *)(iVar3 + 0x20) + -0x1000;
      iVar3 = x012_unit_path_to(iVar1,iVar2,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      *(int *)(iVar3 + 0x24) = *(int *)(iVar3 + 0x24) + -0x1000;
      iVar3 = x012_unit_path_to(iVar1,iVar2,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      *(short *)(iVar3 + 6) = *(short *)(iVar3 + 6) + 0xe000;
      s1st_wait_frames(1);
      iVar4 = iVar4 + 1;
    } while (iVar4 < 8);
    a1 = 0x10000000;
    dVar5 = a1;
    x012_ai_strategy_item(iVar1,0x10000000,0x10000000,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)));
    x012_cost_fill(0x28,a1,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    (*(volatile u32 *)0x06023B04) = 0x9a6;
    iVar1 = 0x80;
    x012_e19(0x3c,0x80,dVar5,dVar6);
    x002_flag_set(0x22d);
    x012_cost_fill(5,iVar1,dVar5,dVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    ((s32 (*)())f_0605ED6C)(0);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7D8) void f_0605E7D8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060488(0x79,0x6060bd0);
  f_06060500(0x77);
  iVar1 = x002_cutscene_end();
  return;
}

ORIG(0x0605E810) void f_0605E810(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060488(0x79,0x6060bf4);
  f_06060500(0x77);
  iVar1 = x002_cutscene_end();
  return;
}

ORIG(0x0605E848) void f_0605E848(void)
{
  x002_cutscene_begin();
  f_06060488(0x77,0x6060bd0);
  f_06060488(0x78,0x6060bf4);
  f_06060500(0x77);
  f_06060500(0x78);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E890) void f_0605E890(void)
{
  x002_cutscene_begin();
  f_06060488(0x77,0x6060bf4);
  f_06060488(0x78,0x6060bd0);
  f_06060500(0x77);
  f_06060500(0x78);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8D8) undefined4 f_0605E8D8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x490);
  if (iVar1 == 0) {
    x007_map_reset();
    x012_range_from_cost(0x6060da8,0x2d0000);
    x022_cutscene_start(0x06060CA0);
    ((s32 (*)())f_0605EED4)();
    x002_flag_set(0x490);
    bank_s1_file_load(0x153,0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    iVar1 = x002_flag_test(0x131);
    if (iVar1 != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
  }
  return 0;
}

ORIG(0x0605EA18) undefined4 f_0605EA18(int param_1)
{
  uint uVar1;
  int iVar2;
  undefined1 uVar3;
  
  f_0606081C();
  f_06060620();
  uVar1 = f_0605E258(param_1);
  uVar1 = uVar1 & 0xffff;
  if ((uVar1 != 0) && (iVar2 = x002_flag_test(0x22d), iVar2 != 0)) {
    if (uVar1 == 4) {
      f_0605E848();
    }
    if (uVar1 == 5) {
      f_0605E7D8();
    }
    uVar3 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar3 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar2 = x012_unit_move_to_group(param_1,(int)uVar3,uVar1);
    x007_unit_vanish(param_1);
    if (iVar2 == 0) {
      iVar2 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar2 + 0x82) = 0;
      *(undefined1 *)(iVar2 + 0x99) = 0;
    }
    if (uVar1 == 4) {
      f_0605E890();
    }
    if (uVar1 == 5) {
      f_0605E810();
    }
  }
  iVar2 = f_0605E2FC();
  if (iVar2 == 0) {
    f_0605E37C();
    x002_flag_set(0x300);
  }
  return 0;
}

ORIG(0x0605EC30) undefined4 f_0605EC30(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    x002_cutscene_begin();
    x002_flag_set(0x301);
    ((s32 (*)())f_0605EE20)(0);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605EC78) undefined4 f_0605EC78(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    x002_cutscene_begin();
    x002_flag_set(0x301);
    ((s32 (*)())f_0605EE20)(0);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605ED00) int f_0605ED00(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605E258();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9a7;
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

ORIG(0x0605ED6C) void f_0605ED6C(void)
{
  int iVar1;
  code *pcVar2;
  
  iVar1 = x002_flag_test(0x553);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x552);
    if (iVar1 == 0) {
      return;
    }
    pcVar2 = (code *)FN(0x0605EDB8);
  }
  else {
    pcVar2 = (code *)FN(0x0605EDEC);
  }
  (*pcVar2)(0x26,0x14);
  return;
}

ORIG(0x0605F434) void f_0605F434(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 06070000=0,060700E4=0,0607018C=0,06070198=0,060701A4=0,060701B0=0,060701E0=0,060701F8=0,06070210=0,0607024C=0,06070288=0 --nargs 06070000=1,060700E4=2,0607018C=3,06070198=1,060701A4=3,060701B0=2,060701E0=2,060701F8=2,06070210=2,0607024C=2,06070288=0,027180E0=2 --stub-captured */
  /* scene_test's automatic stubs, with the port's hook 0x027180E0 compared by the two registers it reads (r6 and r7
   * are set inside before use) */
  int iVar1;
  dword dVar2;
  int a1;
  int unaff_r14;
  int in_pr;
  
  (*(volatile u32 *)0x06023B04) = 0x9a1;
  s1st_sound_cmd(0xf0);
  a1 = 0x80;
  iVar1 = a1;
  x012_e19(0xf,0x80,param_3,param_4);
  s1st_sound_cmd(0x1e);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 0xf;
  x012_unit_set_trigger_mask(0,0xf);
  x012_cost_fill(10,iVar1,param_3,param_4);
  x012_ai_strategy_magic(0xf,1,param_3,param_4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x012_occ_clear();
  s1st_task_add(FN(0x0605F61C),0x100);
  x012_e36(0xf,2);
  dVar2 = 0x3f00000;
  x012_AI(0xf,0x4500000,0x3f00000,param_4);
  x012_unit_slot_flags(0xf);
  x012_e36(0xf,1);
  s1st_task_remove(FN(0x0605F61C));
  iVar1 = 2;
  x012_unit_has_held_triggers(0xf, 0x2);
  x012_cost_fill(0x14,iVar1,dVar2,param_4);
  s1st_task_add(FN(0x0605F61C),0x100);
  x012_e36(0xf,2);
  dVar2 = 0x3500000;
  x012_AI(0xf,0x4f00000,0x3500000,param_4);
  x012_unit_slot_flags(0xf);
  x012_e36(0xf,1);
  s1st_task_remove(FN(0x0605F61C));
  iVar1 = 1;
  x012_unit_has_held_triggers(0xf, 0x1);
  x012_cost_fill(10,iVar1,dVar2,param_4);
  iVar1 = a1;
  x012_e19(0xf,0x80,dVar2,param_4);
  x012_cost_fill(10,iVar1,dVar2,param_4);
  iVar1 = 0x1000;
  x012_unit_slot_param(0xf,0x1000);
  x012_cost_fill(0x14,iVar1,dVar2,param_4);
  iVar1 = -0x8000;
  x012_unit_slot_param(0xf,-0x8000);
  x012_cost_fill(5,iVar1,dVar2,param_4);
  iVar1 = -0x1000;
  x012_unit_slot_param(0xf,-0x1000);
  x012_cost_fill(0x14,iVar1,dVar2,param_4);
  iVar1 = 0;
  x012_unit_set_trigger_mask(0xf,0);
  x012_cost_fill(10,iVar1,dVar2,param_4);
  iVar1 = a1;
  x012_e19(0xf,0x80,dVar2,param_4);
  x012_cost_fill(10,iVar1,dVar2,param_4);
  iVar1 = 2;
  x012_unit_has_held_triggers(0xf, 0x2);
  x012_cost_fill(10,iVar1,dVar2,param_4);
  iVar1 = a1;
  x012_e19(0xf,0x80,dVar2,param_4);
  x012_cost_fill(10,iVar1,dVar2,param_4);
  iVar1 = 1;
  bank_s1_x022_join(0xf,1);   /* the port's hook reads r5 too (its low nibble and a mask; every other file passes
                                  * it); 11 Nov 2026: the 1 was left out */
  x012_cost_fill(10,iVar1,dVar2,param_4);
  x012_e19(0xf,0x80,dVar2,param_4);
  x012_cost_fill(10,a1,dVar2,param_4);
  s1st_task_add(FN(0x0605F61C),0x100);
  x012_e36(0xf,2);
  x012_AI(0xf,0x5300000,0x3100000,param_4);
  x012_unit_slot_flags(0xf);
  x012_e36(0xf,1);
  s1st_task_remove(FN(0x0605F61C));
  x012_ai_strategy_item(0xf,0x10000000,0x10000000,param_4);
  return;
}

ORIG(0x0605F61C) void f_0605F61C(void)
{
  if ((*(volatile s16 *)0x06060E64) == 0) {
    s1st_sound_cmd(0x209);
    (*(volatile s16 *)0x06060E64) = 0x12;
  }
  (*(volatile s16 *)0x06060E64) = (*(volatile s16 *)0x06060E64) + -1;
  return;
}

ORIG(0x0605F64C) undefined4 f_0605F64C(short param_1)
{
  int iVar1;
  int iVar2;
  
  if (param_1 == 0x98) {
    iVar1 = x002_get_unit_record(0x98);
    iVar2 = x002_flag_test(0x261);
    if ((iVar2 != 0) || (*(short *)(iVar1 + 0x10) != *(short *)(iVar1 + 0x82))) {
      x012_unit_set_ai_mode(0x98,0xf);
    }
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0606070C ((s32 (*)())FN(0x0606070C))
#undef f_0605EE20
void f_0605EE20(void);

ORIG(0x0605EE20) void f_0605EE20(void)
{
  int iVar1;
  dword a3;
  dword a2;
  int unaff_r10;
  int in_pr;
  
  iVar1 = x002_flag_test(0x553);
  if (iVar1 == 0) {
    x002_flag_set(0x553);
    x002_flag_clear(0x301);
    a2 = 0x2900000;
    x012_ai_return_home_ex(0x4d00000,-1,0x2900000,1,in_pr,unaff_r10);
    x012_occ_clear();
    a3 = 0x300000;
    f_0606070C(0x4d00000,0xff380000,0x2900000,0x300000,0x6666,0x3c);
    (*(volatile u32 *)0x06023B04) = 0x9ab;
    x012_e19(-1,0x80,a2,a3);
    ((s32 (*)())f_0605ED6C)(0);
    x002_flag_clear(0x22d);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070468 ((s32 (*)())0x06070468)
undefined4 f_0605EB2C(void);
void f_0605F1E8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605EB2C) undefined4 f_0605EB2C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x552);
  if (iVar1 == 1) {
    x002_flag_set(0x553);
    x002_flag_clear(0x301);
  }
  iVar1 = x002_flag_test(0x491);
  if (iVar1 == 0) {
    bank_s1_file_load(0x15c,0);
    s1st_fade_to_black(0x73,0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    FUN_06070468();
    x012_range_from_cost(0x6060da8,0x2d0000);
    bank_s1_file_load_wait(0x459,0x210000);
    x005_sprite_register_sheet(0x210000);
    x002_flag_set(0x131);
    x012_battle_deploy(0x6060dbc);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    ((s32 (*)())f_0605F1E8)();
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605F1E8) void f_0605F1E8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int a3;
  dword a1;

  int a1_00;





  dword dVar2;

  
  (*(volatile u32 *)0x06023B04) = 0x999;
  x012_ai_follow_order(0xe0000,0x70000,param_3,param_4);
  dVar2 = 0x3100000;
  a3 = 1;
  iVar1 = -1;
  x012_ai_return_home_ex(0x5700000,-1,0x3100000,1);
  x012_occ_clear();
  x012_cost_fill(0x18);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 2;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_cost_fill(10);
  a1_00 = 0x80;
  iVar1 = a1_00;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_cost_fill(10);
  iVar1 = a1_00;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0, 0x1);
  x012_unit_has_held_triggers(1, 0x1);
  x012_unit_has_held_triggers(2, 0x1);
  iVar1 = 1;
  x012_unit_has_held_triggers(3, 0x1);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_cost_fill(6);
  x012_unit_has_held_triggers(0x3d, 0x3);
  iVar1 = a1_00;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_ai_move_and_act
            (0x3d);
  x012_cost_fill(5);
  iVar1 = 1;
  x012_unit_has_held_triggers(2, 0x1);
  x012_cost_fill(10);
  iVar1 = a1_00;
  x012_e19(2,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(3, 0x1);
  x012_cost_fill(10);
  iVar1 = a1_00;
  x012_e19(3,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0,4);
  x012_unit_set_ai_mode(0);
  iVar1 = a1_00;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(10);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(1,4);
  x012_unit_set_ai_mode(1);
  iVar1 = a1_00;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  x012_unit_slot_param(1, 0x4000);
  x012_e19(1,0x80);
  x012_cost_fill(10);
  x012_e36(1,2);
  x012_AI(1,0x5300000,0x3100000);
  x012_e36(3,2);
  x012_AI(3,0x5300000,0x3100000);
  x012_e36(2,2);
  x012_AI(2,0x5300000,0x3100000);
  x012_unit_slot_flags(2);
  x012_e36(2,1);
  a1 = 0x10000000;
  x012_ai_strategy_item(1,0x10000000,0x10000000);
  x012_ai_strategy_item(3,0x10000000,0x10000000);
  dVar2 = a1;
  x012_ai_strategy_item(2,0x10000000,0x10000000);
  x012_cost_fill(10);
  iVar1 = x002_flag_test(0x42f);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x460), iVar1 == 1)) {
    ((s32 (*)())f_0605F434)();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605EED4
undefined4 f_0605ECC8(void);
void f_0605EED4(void);

ORIG(0x0605ECC8) undefined4 f_0605ECC8(void)
{
  /* funcdiff: --stub 060700E4=0 --nargs 060700E4=2 */
  /* cutscene: the X022 exports are stubbed so the grid runs the whole sequence */
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a8;
  x022_say(0x3c, 0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EED4) void f_0605EED4(void)
{
  /* funcdiff: --stub 060701E0=0,060701B0=0,06070210=0,060701F8=0,060701BC=0,06070198=0,0607018C=0,0607027C=0,06070294=0x060E0000,06070264=0,06070288=0,060700E4=0,06070000=0 --nargs 060701E0=2,060701B0=2,06070210=2,060701F8=2,060701BC=1,06070198=1,0607018C=3,0607027C=4,06070294=0,06070264=2,06070288=0,060700E4=2,06070000=1 */
  /* cutscene: the X022 exports are stubbed so the grid runs the whole sequence */
  s16 *cam;

  (*(volatile u32 *)0x06023B04) = 0x985;
  *((u8 *)x022_camera_obj() + 0x5d) = 0;
  x022_camera_set_speed(0xe0000, 0x70000);
  x022_camera_move(0x2900000, 0xff3c0000, 0x5700000, 0);
  cam = (*(s16 *volatile *)0x0603CA80);
  cam[1] = 0;
  (*(s16 *volatile *)0x0603CA20)[0] = cam[0];
  (*(s16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_turn_toward(2, 3);
  x022_actor_turn_toward(3, 2);
  x022_wait(0xa);
  x022_actor_turn_to(2, 0x7000);
  x022_actor_turn_to(3, 0x7000);
  x022_wait(0xa);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  x022_say(2, 0x80);
  x022_wait(0xa);
  x022_actor_boing(3, 2);
  x022_wait(0xa);
  x022_say(3, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(0, 1);
  x022_actor_turn_toward(1, 0);
  x022_wait(0xa);
  x022_actor_set_anim(0, 4);
  x022_actor_wait_anim(0);
  x022_say(0, 0x80);
  x022_wait(0xa);
  x022_actor_turn_to(0, 0x7000);
  x022_actor_turn_to(1, 0x7000);
  x022_wait(0xa);
  x022_camera_move(0x5100000, 0xff3b0000, 0x3100000, 1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
  x022_camera_wait();
  x022_wait(0x20);
  x022_actor_boing(0x3d, 2);
  x022_wait(0xa);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  x022_say(1, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3d, 2);
  x022_wait(0xa);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  x022_say(0, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3d, 2);
  x022_wait(0xa);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  x022_say(2, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3d, 2);
  x022_wait(0xa);
  x022_actor_set_anim(0x3d, 2);
  x022_actor_walk_to(0x3d, 0x5300000, 0x3500000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d, 1);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  x022_say(0, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3d, 1);
  x022_wait(0xa);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  x022_say(1, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3d, 1);
  x022_wait(0xa);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  x022_say(0, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3d, 1);
  x022_wait(0xa);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  x022_actor_turn_to(0x3d, 0);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d, -0x8000);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d, -0x3000);
  x022_wait(0xa);
  x022_actor_boing(0x3d, 1);
  x022_wait(0xa);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  x022_camera_move(0x2900000, 0xff3c0000, 0x5700000, 1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  x022_camera_wait();
  x022_wait(0x20);
  x022_say(0, 0x80);
  x022_wait(0xa);
  x022_actor_set_anim(1, 4);
  x022_actor_wait_anim(1);
  x022_say(1, 0x80);
  x022_wait(0xa);
}


/* X1BTL56.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_060545e4 ((s32 (*)())0x060545E4)
#define f_0605EC10 ((s32 (*)())FN(0x0605EC10))
#define f_0605F38C ((s32 (*)())FN(0x0605F38C))
undefined4 f_0605E06C(void);
void f_0605F250(void);
bool f_0605F2CC(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F84C(int param_1);
void f_0605F864(int param_1,char param_2);
void f_0605F8B8(short param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  code *pcVar2;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
      f_0605F38C();
    }
    else {
      iVar1 = x002_flag_test(0x3b8);
      if (iVar1 == 0) {
        iVar1 = x002_flag_test(0x886);
        if (iVar1 == 0) {
          x002_flag_set(0x886);
          pcVar2 = (code *)FN(0x0605E12C);
        }
        else {
          pcVar2 = (code *)FN(0x0605F99C);
        }
        (*pcVar2)();
        x002_flagbyte_set(0x8b0,0);
        x002_flagbyte_set(0x8b8,0);
      }
      else {
        iVar1 = x002_flag_test(0x887);
        if (iVar1 == 0) {
          x002_flag_set(0x887);
          ((s32 (*)())f_0605EC10)();
        }
        else {
          iVar1 = x002_flag_test(0x88f);
          if (iVar1 == 0) {
            f_0605F250();
          }
        }
      }
    }
  }
  return 0;
}

ORIG(0x0605F250) void f_0605F250(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = x002_flagbyte_get(0x8b0);
  iVar2 = (int)(char)iVar1;
  iVar1 = x002_flagbyte_get(0x8b8);
  iVar3 = (char)iVar1 * 0x40;
  iVar1 = iVar3 + iVar2;
  *(undefined1 *)(iVar1 + 0x60b8000) = 0x3f;
  *(undefined1 *)(iVar2 + iVar3 + 0x60b7fc0) = 0x3f;
  *(undefined1 *)(iVar2 + iVar3 + 0x60b8040) = 0x3f;
  *(undefined1 *)(iVar1 + 0x60b8001) = 0x3f;
  *(undefined1 *)(iVar1 + 0x60b7fc1) = 0x3f;
  *(undefined1 *)(iVar1 + 0x60b8041) = 0x3f;
  *(undefined1 *)(iVar1 + 0x60b7fff) = 0x3f;
  *(undefined1 *)(iVar1 + 0x60b7fbf) = 0x3f;
  *(undefined1 *)(iVar1 + 0x60b803f) = 0x3f;
  return;
}

ORIG(0x0605F2CC) bool f_0605F2CC(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = x002_flag_test(0x88f);
  if (iVar1 == 0) {
    x002_flag_set(0x88f);
    x012_mark_weapon_range(0xf1,0,param_3,param_4);
    iVar2 = x002_flagbyte_get(0x8b0);
    iVar3 = (int)(char)iVar2;
    iVar2 = x002_flagbyte_get(0x8b8);
    iVar4 = (char)iVar2 * 0x40;
    iVar2 = iVar4 + iVar3;
    *(undefined1 *)(iVar2 + 0x60b8000) = 0;
    *(undefined1 *)(iVar4 + 0x60b7fc0 + iVar3) = 0;
    *(undefined1 *)(iVar4 + 0x60b8040 + iVar3) = 0;
    *(undefined1 *)(iVar2 + 0x60b8001) = 0;
    *(undefined1 *)(iVar2 + 0x60b7fc1) = 0;
    *(undefined1 *)(iVar2 + 0x60b8041) = 0;
    *(undefined1 *)(iVar2 + 0x60b7fff) = 0;
    *(undefined1 *)(iVar2 + 0x60b7fbf) = 0;
    *(undefined1 *)(iVar2 + 0x60b803f) = 0;
    x002_flag_clear(0x141);
  }
  return iVar1 == 0;
}

ORIG(0x0605F84C) undefined4 f_0605F84C(int param_1)
{
  *(byte *)(param_1 + 0x5d) = *(byte *)(param_1 + 0x5d) | 2;
  *(dword *)(param_1 + 0x2c) = 0xffe80000;
  return 0;
}

ORIG(0x0605F864) void f_0605F864(int param_1,char param_2)
{
  int iVar1;
  uint uVar2;
  
  iVar1 = x002_get_unit_record(param_1);
  uVar2 = x002_force_nibble_get(param_1 << 2);
  if (((uVar2 & 7) != 0) && (0 < *(short *)(iVar1 + 0x82))) {
    *(char *)(iVar1 + 0x95) = *(char *)(iVar1 + 0x95) + param_2;
    FUN_060545e4(param_1);
  }
  return;
}

ORIG(0x0605F8B8) void f_0605F8B8(short param_1,undefined4 param_2,int param_3,int param_4)
{
  int a0;
  
  a0 = (int)(short)(param_1 * 10);
  (*(code *)0x2431210)(0x17a,0x6078000);
  (*(volatile u32 *)0x06023B04) = 0x99e;
  x003_msg_arg_set((s16)(a0),5);
  x012_e19(-1,0x80,param_3,param_4);
  s1st_sound_cmd(0x276);
  s1st_load_wait();
  f_0605F864(0x14,(s16)(a0));
  f_0605F864(0x15,(s16)(a0));
  f_0605F864(0x16,(s16)(a0));
  f_0605F864(0x17,(s16)(a0));
  f_0605F864(0x18,(s16)(a0));
  f_0605F864(0x19,(s16)(a0));
  f_0605F864(0x1a,(s16)(a0));
  f_0605F864(0x1b,(s16)(a0));
  f_0605F864(0x1c,(s16)(a0));
  f_0605F864(0x1d,(s16)(a0));
  f_0605F864(0x1e,(s16)(a0));
  f_0605F864(0x1f,(s16)(a0));
  f_0605F864(0x20,(s16)(a0));
  f_0605F864(0x21,(s16)(a0));
  (*(code *)0x2431210)(0x16f,0x6088000);
  s1st_load_wait();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_request_refresh ((s32 (*)())0x06043D48)
#define FUN_0607045c ((s32 (*)())0x0607045C)
#define f_06060BEC ((s32 (*)())FN(0x06060BEC))
#undef f_0605EC10
#undef f_0605F38C
void f_0605E12C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605EC10(undefined4 param_1,undefined4 param_2,dword param_3,int param_4);
void f_0605F38C(void);

ORIG(0x0605E12C) void f_0605E12C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  undefined2 *puVar1;
  int iVar2;
  dword dVar3;
  undefined2 *a2;
  int iVar4;
  dword dVar5;
  int a3;
  int unaff_r13 = (int)({ int v; __asm__ volatile ("mov r13,%0" : "=r"(v) : : "r13"); v; });
  int unaff_r14 = (int)({ int v; __asm__ volatile ("mov r14,%0" : "=r"(v) : : "r14"); v; });
  int a1;
  int in_pr = (int)(__builtin_return_address(0));
  int a4;
  
  a4 = 0;
  x002_cutscene_begin();
  dVar3 = 0x270000;
  x012_range_from_cost(0x6062168,0x270000);
  s1st_load_wait();
  x012_battle_deploy(0x6062000);
  iVar2 = x012_unit_path_to(0x40,dVar3,param_3,param_4,a4,in_pr);
  *(dword *)(iVar2 + 0x1c) = *(int *)(iVar2 + 0x1c) - 0x9999;
  iVar2 = x012_unit_path_to(0x40,dVar3,param_3,param_4,a4,in_pr);
  *(dword *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) - 0x9999;
  iVar2 = x012_unit_path_to(0x43,dVar3,param_3,param_4,a4,in_pr);
  *(dword *)(iVar2 + 0x1c) = *(int *)(iVar2 + 0x1c) - 0x9999;
  iVar2 = x012_unit_path_to(0x43,dVar3,param_3,param_4,a4,in_pr);
  *(dword *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) - 0x9999;
  iVar2 = x012_unit_path_to(0x41,dVar3,param_3,param_4,a4,in_pr);
  *(dword *)(iVar2 + 0x1c) = *(int *)(iVar2 + 0x1c) - 0x9999;
  iVar2 = x012_unit_path_to(0x41,dVar3,param_3,param_4,a4,in_pr);
  *(dword *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) - 0x9999;
  iVar2 = x012_unit_path_to(0x42,dVar3,param_3,param_4,a4,in_pr);
  *(dword *)(iVar2 + 0x1c) = *(int *)(iVar2 + 0x1c) - 0x9999;
  iVar2 = x012_unit_path_to(0x42,dVar3,param_3,param_4,a4,in_pr);
  *(dword *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) - 0x9999;
  iVar2 = x012_unit_path_to(0x40,dVar3,param_3,param_4,a4,in_pr);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x43,dVar3,param_3,param_4,a4,in_pr);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x41,dVar3,param_3,param_4,a4,in_pr);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x42,dVar3,param_3,param_4,a4,in_pr);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x012_ai_return_home_ex(0x4100000,-1,0x3f00000,0,a4,in_pr);
  a2 = (*(s16 *volatile *)0x0603CA80);
  dVar5 = 0x603ca20;
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0xa000;
  *puVar1 = *a2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = 1;
  x012_ai_strategy_magic(0x14,1,(int)a2,dVar5,a4,in_pr);
  x012_cost_fill(0x14,iVar2,(int)a2,dVar5,a4,in_pr);
  x012_e36(0x20,2);
  dVar3 = 0x2900000;
  x012_AI(0x20,0x2b00000,0x2900000,dVar5,a4);
  x012_e36(0x14,2);
  x012_AI(0x14,0x2900000,0x2900000,dVar5,a4);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  x012_unit_slot_flags(0x20);
  iVar2 = 1;
  x012_e36(0x20,1);
  x012_cost_fill(0x1e,iVar2,dVar3,dVar5,a4,in_pr);
  x012_unit_set_trigger_mask(0x14,0x3e);
  x012_unit_set_trigger_mask(0x20,0x3e);
  (*(volatile u32 *)0x06023B04) = 0x966;
  a1 = 0x80;
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(0x10,iVar2,dVar3,dVar5,a4,in_pr);
  x012_unit_has_held_triggers(0x20, 0x1);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_ai_return_home(0x14,iVar2,dVar3,dVar5,a4);
  x012_unit_slot_param(0x20, 0x2000);
  x012_unit_slot_param(0x14, 0x2000);
  x012_ai_strategy_item(0x15,0x2900000,0x2900000,dVar5,a4);
  x012_ai_strategy_item(0x3d,0x2900000,0x2900000,dVar5,a4);
  x012_ai_strategy_item(0x1d,0x2900000,0x2900000,dVar5,a4);
  x012_e36(0x15,2);
  x012_AI(0x15,0x2700000,0x2900000,dVar5,a4);
  x012_AI(0x1d,0x2700000,0x2700000,dVar5,a4);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2900000,0x2700000,dVar5,a4);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_e36(0x15,1);
  x012_e36(0x1d,1);
  x012_unit_slot_param(0x14, 0x2000);
  x012_unit_slot_param(0x1d, 0x2000);
  x012_unit_slot_param(0x3d, 0x2000);
  x012_unit_slot_param(0x15, 0x2000);
  a3 = 0;
  iVar4 = 0x78;
  x012_occ_get(0,0xaa0000, 0x78, 0x0);
  iVar2 = 1;
  x012_ai_strategy_magic(0x45,1,iVar4,a3,a4,in_pr);
  x012_cost_fill(0x82,iVar2,iVar4,a3,a4,in_pr);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10,iVar2,iVar4,a3,a4,in_pr);
  x012_e19(0x1d,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f,iVar2,iVar4,a3,a4);
  iVar4 = 0xa5;
  x012_round_begin(0x3f,0x80,0xa5);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_ai_return_home(0x3e,iVar2,iVar4,a3,a4);
  x012_e19(0x3e,0x80);
  s1st_sound_cmd(0);
  dVar3 = 0x4d00000;
  x012_ai_strategy_item(0x21,0x5500000,0x4d00000,a3,a4);
  x012_e19(0x21,0x80);
  s1st_sound_cmd(0x17);
  iVar2 = 0x3f;
  x012_monster(0x3e,0x3f,dVar3,a3,a4,in_pr,unaff_r14,unaff_r13);
  x012_cost_fill(0x18,iVar2,dVar3,a3,a4,in_pr);
  x012_unit_set_trigger_mask(0x3e,0x21);
  x012_unit_set_trigger_mask(0x3f,0x21);
  x012_e19(0x14,0x80);
  x012_e19(0x15,0x80);
  x012_e36(0x21,2);
  dVar5 = 0x5100000;
  dVar3 = 0x5100000;
  x012_AI(0x21,0x5100000,0x5100000,a3,a4);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  x012_cost_fill(10,dVar3,dVar5,a3,a4,in_pr);
  x012_unit_set_trigger_mask(0x21,0x3e);
  x012_e36(0x21,1);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x21, 0x1);
  x012_ai_return_home(0x21,iVar2,dVar5,a3,a4);
  iVar2 = a1;
  x012_e19(0x21,0x80);
  x012_cost_fill(0x10,iVar2,dVar5,a3,a4,in_pr);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_e19(0x3e,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x21, 0x1);
  x012_ai_return_home(0x21,iVar2,dVar5,a3,a4);
  iVar2 = x012_unit_path_to(0x21,iVar2,dVar5,a3,a4,in_pr);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x21,2);
  dVar3 = 0x4f00000;
  x012_AI(0x21,0x5100000,0x4f00000,a3,a4);
  x012_unit_slot_flags(0x21);
  iVar2 = 1;
  x012_e36(0x21,1);
  x012_cost_fill(1,iVar2,dVar3,a3,a4,in_pr);
  iVar2 = x012_unit_path_to(0x21,iVar2,dVar3,a3,a4,in_pr);
  iVar4 = 4;
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f);
  x012_cost_fill(0x10,iVar4,dVar3,a3,a4,in_pr);
  iVar4 = 0xa5;
  x012_round_begin(0x3f,0x80,0xa5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x21, 0x1);
  x012_ai_return_home(0x21,iVar2,iVar4,a3,a4);
  x012_cost_fill(10,iVar2,iVar4,a3,a4,in_pr);
  iVar2 = 4;
  x012_e36(0x21,4);
  x012_unit_set_ai_mode(0x21);
  x012_cost_fill(0x10,iVar2,iVar4,a3,a4,in_pr);
  x012_e19(0x21,0x80);
  x012_e36(0x3e,4);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_ai_return_home(0x3e,iVar2,iVar4,a3,a4);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(0x10,iVar2,iVar4,a3,a4,in_pr);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  iVar4 = 0xa5;
  x012_round_begin(0x3f,0x80,0xa5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x21, 0x1);
  x012_ai_return_home(0x21,iVar2,iVar4,a3,a4);
  iVar2 = 4;
  x012_e36(0x21,4);
  x012_unit_set_ai_mode(0x21);
  x012_unit_has_held_triggers(0x21, 0x3);
  x012_ai_strategy_item(0x44,0x5700000,0x4f00000,a3,a4);
  x012_unit_path_to_partial(0x44,0xa0000,0x50000,a3,a4,in_pr);
  dVar5 = 0x5300000;
  dVar3 = 0x5100000;
  x012_AI(0x44,0x5300000,0x5100000,a3,a4);
  x012_ai_approach_attack(0x44,3,dVar3,a3,a4,in_pr);
  x012_unit_set_trigger_mask(0x44,0x3e);
  x012_e19(0x44,0x80);
  iVar2 = 0x3f;
  x012_monster(0x3e,0x3f,dVar3,a3,a4,in_pr,unaff_r14,unaff_r13);
  x012_cost_fill(10,iVar2,dVar3,a3,a4,in_pr);
  x012_unit_set_trigger_mask(0x3e,0x21);
  iVar2 = 0x21;
  x012_unit_set_trigger_mask(0x3f,0x21);
  x012_cost_fill(10,iVar2,dVar3,a3,a4,in_pr);
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_unit_has_held_triggers(0x3f, 0x1);
  iVar4 = 0xa5;
  x012_round_begin(0x3f,0x80,0xa5);
  iVar2 = 0x3f;
  x012_monster(0x3e,0x3f,iVar4,a3,a4,in_pr,unaff_r14,unaff_r13);
  x012_cost_fill(10,iVar2,iVar4,a3,a4,in_pr);
  iVar2 = 0x21;
  x012_unit_set_trigger_mask(0x3f,0x21);
  x012_cost_fill(10,iVar2,iVar4,a3,a4,in_pr);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  iVar4 = 0xa5;
  iVar2 = a1;
  x012_round_begin(0x3f,0x80,0xa5);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  iVar2 = x012_unit_path_to(0x41,iVar2,iVar4,a3,a4,in_pr);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x012_path_dirs(0x41,0x6061f30,iVar4,a3,a4,in_pr);
  dVar3 = 0x5100000;
  x012_AI(0x41,0x5100000,0x5100000,a3,a4);
  iVar2 = 0x21;
  x012_unit_set_trigger_mask(0x41,0x21);
  iVar2 = x012_unit_path_to(0x42,iVar2,dVar3,a3,a4,in_pr);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x012_path_dirs(0x42,0x6061f30,dVar3,a3,a4,in_pr);
  dVar3 = dVar5;
  x012_AI(0x42,0x5100000,0x5300000,a3,a4);
  iVar2 = 2;
  x012_ai_approach_attack(0x42,2,dVar3,a3,a4,in_pr);
  iVar2 = x012_unit_path_to(0x40,iVar2,dVar3,a3,a4,in_pr);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x012_path_dirs(0x40,0x6061f30,dVar3,a3,a4,in_pr);
  x012_e36(0x40,2);
  dVar3 = dVar5;
  x012_AI(0x40,0x5500000,0x5300000,a3,a4);
  x012_unit_set_trigger_mask(0x40,0x21);
  x012_e36(0x42,1);
  iVar2 = 0x21;
  x012_unit_set_trigger_mask(0x42,0x21);
  iVar2 = x012_unit_path_to(0x43,iVar2,dVar3,a3,a4,in_pr);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x012_path_dirs(0x43,0x6061f30,dVar3,a3,a4,in_pr);
  x012_e36(0x40,1);
  x012_unit_set_trigger_mask(0x40,0x21);
  x012_e36(0x43,2);
  x012_AI(0x43,0x5300000,0x5300000,a3,a4);
  x012_unit_slot_flags(0x43);
  x012_e36(0x43,1);
  x012_unit_set_trigger_mask(0x43,0x21);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x41, 0x1);
  x012_ai_return_home(0x41,iVar2,dVar5,a3,a4);
  x012_e19(0x41,0x80);
  x012_unit_set_trigger_mask(0x21,0x41);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x21, 0x1);
  x012_ai_return_home(0x21,iVar2,dVar5,a3,a4);
  x012_e19(0x21,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40,iVar2,dVar5,a3,a4);
  x012_e19(0x40,0x80);
  x012_unit_set_trigger_mask(0x21,0x40);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x21, 0x1);
  x012_ai_return_home(0x21,iVar2,dVar5,a3,a4);
  iVar2 = 4;
  x012_e36(0x21,4);
  x012_unit_set_ai_mode(0x21);
  x012_e19(0x21,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x43, 0x1);
  x012_ai_return_home(0x43,iVar2,dVar5,a3,a4);
  x012_e19(0x43,0x80);
  x012_unit_set_trigger_mask(0x21,0x3f);
  x012_unit_set_trigger_mask(0x40,0x3f);
  x012_unit_set_trigger_mask(0x43,0x3f);
  x012_unit_set_trigger_mask(0x41,0x3f);
  x012_unit_set_trigger_mask(0x44,0x3f);
  x012_unit_set_trigger_mask(0x42,0x3f);
  x012_ai_strategy_magic(0x3e,1,dVar5,a3,a4,in_pr);
  iVar2 = 0x3f;
  x012_monster(0x3e,0x3f,dVar5,a3,a4,in_pr,unaff_r14,unaff_r13);
  x012_cost_fill(10,iVar2,dVar5,a3,a4,in_pr);
  x012_e19(0x3e,0x80);
  iVar2 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f);
  iVar4 = 0xa5;
  x012_round_begin(0x3f,0x80,0xa5);
  x012_unit_set_trigger_mask(0x3e,0x21);
  x012_unit_set_trigger_mask(0x3f,0x21);
  iVar2 = 1;
  x012_ai_strategy_magic(0x45,1,iVar4,a3,a4,in_pr);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x6000;
  x012_cost_fill(0x1e,iVar2,iVar4,a3,a4,in_pr);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  x012_unit_has_held_triggers(0x40, 0x2);
  x012_unit_has_held_triggers(0x43, 0x2);
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_unit_has_held_triggers(0x44, 0x2);
  x012_unit_has_held_triggers(0x42, 0x2);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x21, 0x2);
  x012_cost_fill(0x1e,iVar2,iVar4,a3,a4,in_pr);
  x012_e19(0x14,0x80);
  x012_unit_set_trigger_mask(0x40,0x14);
  x012_unit_set_trigger_mask(0x43,0x14);
  x012_unit_set_trigger_mask(0x41,0x14);
  x012_unit_set_trigger_mask(0x44,0x14);
  x012_unit_set_trigger_mask(0x42,0x14);
  x012_unit_set_trigger_mask(0x3e,0x14);
  x012_unit_set_trigger_mask(0x3f,0x14);
  x012_unit_set_trigger_mask(0x21,0x14);
  iVar2 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f);
  iVar4 = 0xa5;
  x012_round_begin(0x3f,0x80,0xa5);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar2 = 1;
  x012_ai_strategy_magic(0x20,1,iVar4,a3,a4,in_pr);
  x012_cost_fill(0x14,iVar2,iVar4,a3,a4,in_pr);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  x012_cost_fill(0x14,iVar2,iVar4,a3,a4,in_pr);
  x012_occ_clear();
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d,iVar2,iVar4,a3,a4);
  x012_e19(0x3d,0x80);
  iVar2 = 4;
  x012_e36(0x15,4);
  x012_unit_set_ai_mode(0x15);
  x012_e19(0x15,0x80);
  x012_cost_fill(10,a1,iVar4,a3,a4,in_pr);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d,iVar2,iVar4,a3,a4);
  x012_unit_set_trigger_mask(0x1d,0x14);
  x012_e19(0x1d,0x80);
  x012_unit_set_trigger_mask(0x14,0x1d);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(10,iVar2,iVar4,a3,a4,in_pr);
  iVar2 = 0x3e;
  x012_unit_set_trigger_mask(0x14,0x3e);
  x012_cost_fill(10,iVar2,iVar4,a3,a4,in_pr);
  x012_unit_set_trigger_mask(0x20,0x14);
  x012_list_spell_targets(0x20,0x80,iVar4,a3,a4);
  iVar2 = FUN_0607045c(0x14,0);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x986;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x987;
    x012_list_spell_targets(0x20,0x80,iVar4,a3,a4);
    iVar2 = FUN_0607045c(0x14,0);
    if (iVar2 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x988;
      a4 = 1;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x989;
    }
  }
  x012_e19(0x20,0x80);
  if (a4 == 0) {
    x002_flag_set(0x888);
    iVar2 = 1;
    x012_ai_return_home_ex(0x2f00000,-1,0x3300000,1,a4,in_pr);
    (*(s16 *volatile *)0x0603CA80)[1] = 0xc000;
    x012_e36(0x20,2);
    dVar5 = 0x3700000;
    dVar3 = 0x2b00000;
  }
  else {
    x002_flag_clear(0x888);
    iVar2 = 1;
    x012_ai_return_home_ex(0x3100000,-1,0x3100000,1,a4,in_pr);
    (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
    x012_e36(0x20,2);
    dVar5 = 0x2d00000;
    dVar3 = 0x3900000;
  }
  x012_AI(0x20,dVar3,dVar5,iVar2,a4);
  x012_unit_slot_flags(0x20);
  iVar4 = 1;
  x012_e36(0x20,1);
  x012_cost_fill(0x10,iVar4,dVar5,iVar2,a4,in_pr);
  x012_unit_set_trigger_mask(0x20,0x14);
  iVar4 = 3;
  x012_e36(0x20,3);
  x012_unit_set_ai_mode(0x20);
  x012_e36(0x14,3);
  x012_e36(0x15,3);
  iVar4 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10,iVar4,dVar5,iVar2,a4,in_pr);
  x012_unit_slot_param(0x20, 0x2000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC10) void f_0605EC10(undefined4 param_1,undefined4 param_2,dword param_3,int param_4)
{
  int iVar1;
  word wVar2;
  int iVar3;
  dword dVar4;
  int a3;
  dword dVar5;
  uint uVar6;
  int a1;
  undefined4 uVar7;
  int a4;
  int a5;
  
  a4 = 0x2b;
  a5 = 0x12;
  x002_cutscene_begin();
  x012_range_from_cost(0x6062234,0x268000);
  s1st_load_wait();
  x012_battle_deploy(0x6062174);
  iVar1 = x002_flag_test(0x88e);
  wVar2 = 0;
  if (iVar1 != 0) {
    param_3 = 0x10000000;
    x012_ai_strategy_item(0x21,0x10000000,0x10000000,param_4,a4);
    wVar2 = 0xa000;
  }
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = wVar2;
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x10,iVar1,param_3,param_4,a4,a5);
  iVar1 = x002_flagbyte_get(0x8b0);
  uVar6 = (uint)(iVar1 != 0);
  iVar1 = x002_flag_test(0x88a);
  if (iVar1 != 0) {
    uVar6 = uVar6 + 1;
  }
  iVar1 = x002_flag_test(0x88b);
  if (iVar1 != 0) {
    uVar6 = uVar6 + 1;
  }
  iVar1 = x002_flag_test(0x88c);
  if (iVar1 != 0) {
    uVar6 = uVar6 + 1;
  }
  iVar1 = x002_flag_test(0x88d);
  if (iVar1 != 0) {
    uVar6 = uVar6 + 1;
  }
  if (uVar6 < 5) {
    ((s32 (*)())f_0605F8B8)(5 - uVar6);
  }
  iVar1 = x002_flag_test(0x88e);
  if (iVar1 != 0) {
    uVar6 = uVar6 + 1;
  }
  (*(volatile u32 *)0x06023B04) = 0x98a;
  iVar1 = 1;
  x012_unit_has_held_triggers(0x20, 0x1);
  x012_ai_return_home(0x20,iVar1,param_3,param_4,a4);
  iVar1 = -0x2000;
  x012_unit_slot_param(0x20, -0x2000);
  x012_cost_fill(10,iVar1,param_3,param_4,a4,a5);
  iVar1 = 4;
  x012_e36(0x20,4);
  x012_unit_set_ai_mode(0x20);
  x012_e19(0x20,0x80);
  iVar1 = 4;
  x012_e36(0x1d,4);
  x012_unit_set_ai_mode(0x1d);
  x012_cost_fill(0x10,iVar1,param_3,param_4,a4,a5);
  x012_e19(0x1d,0x80);
  iVar1 = x002_flag_test(0x88e);
  iVar3 = 1;
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98c;
    iVar1 = 1;
    x012_unit_has_held_triggers(0x21, 0x1);
    x012_ai_return_home(0x21,iVar1,param_3,param_4,a4);
    x012_e19(0x21,0x80);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3d, 0x1);
    x012_ai_return_home(0x3d,iVar1,param_3,param_4,a4);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98d;
    x012_unit_has_held_triggers(0x3d, 0x1);
    x012_ai_return_home(0x3d,iVar3,param_3,param_4,a4);
    x012_e19(0x3d,0x80);
  }
  (*(volatile u32 *)0x06023B04) = 0x98e;
  iVar1 = 0x15;
  x012_unit_set_trigger_mask(0x14,0x15);
  x012_cost_fill(10,iVar1,param_3,param_4,a4,a5);
  iVar3 = 0x80;
  x012_e19(0x15,0x80);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10,iVar1,param_3,param_4,a4,a5);
  x012_unit_set_trigger_mask(0x14,0x3d);
  iVar1 = iVar3;
  x012_e19(0x3d,0x80);
  x012_cost_fill(0x10,iVar1,param_3,param_4,a4,a5);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x20, 0x1);
  x012_cost_fill(0x10,iVar1,param_3,param_4,a4,a5);
  iVar1 = 3;
  x012_e36(0x20,3);
  x012_unit_set_ai_mode(0x20);
  iVar1 = iVar3;
  x012_e19(0x20,0x80);
  x012_cost_fill(0x10,iVar1,param_3,param_4,a4,a5);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x15,0x3d);
  x012_cost_fill(0xf,iVar1,param_3,param_4,a4,a5);
  iVar1 = 0x15;
  x012_unit_set_trigger_mask(0x3d,0x15);
  x012_cost_fill(0x1e,iVar1,param_3,param_4,a4,a5);
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_list_spell_targets(0x15,0x80,param_3,param_4,a4);
  iVar1 = FUN_0607045c(0x14,0);
  x012_e19(0x14,0x80);
  x012_cost_fill(10,iVar3,param_3,param_4,a4,a5);
  x012_e36(0x15,3);
  x012_e36(0x3d,3);
  x012_e36(0x20,3);
  iVar3 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x1e,iVar3,param_3,param_4,a4,a5);
  x012_e19(0x3e,0x80);
  iVar3 = -0x6000;
  x012_unit_slot_param(0x15, -0x6000);
  x012_unit_slot_param(0x3d,-0x6000);
  x012_unit_slot_param(0x20,-0x6000);
  x012_unit_slot_param(0x14,-0x6000);
  x012_cost_fill(10,iVar3,param_3,param_4,a4,a5);
  dVar5 = 0x2b00000;
  a3 = 1;
  iVar3 = -1;
  dVar4 = dVar5;
  x012_ai_return_home_ex(0x2900000,-1,0x2b00000,1,a4,a5);
  x012_cost_fill(0x14,iVar3,dVar4,a3,a4,a5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
  x012_e36(0x3e,2);
  x012_AI(0x3e,0x2900000,0x2b00000,a3,a4);
  x012_unit_slot_flags(0x3e);
  iVar3 = 1;
  x012_e36(0x3e,1);
  x012_cost_fill(0x14,iVar3,dVar5,a3,a4,a5);
  x012_occ_clear();
  iVar3 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_ai_return_home(0x3e,iVar3,dVar5,a3,a4);
  x012_e19(0x3e,0x80);
  iVar3 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_ai_return_home(0x3e,iVar3,dVar5,a3,a4);
  if (uVar6 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x995;
  }
  else if (uVar6 == 6) {
    (*(volatile u32 *)0x06023B04) = 0x997;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x996;
  }
  iVar3 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_ai_return_home(0x3e,iVar3,dVar5,a3,a4);
  a1 = 0x80;
  x012_e19(0x3e,0x80);
  (*(volatile u32 *)0x06023B04) = 0x998;
  x012_e19(0x3e,0x80);
  iVar3 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_ai_return_home(0x3e,iVar3,dVar5,a3,a4);
  x012_cost_fill(0x1e,iVar3,dVar5,a3,a4,a5);
  x012_e36(0x3e,2);
  dVar4 = 0x2700000;
  x012_AI(0x3e,0x2300000,0x2700000,a3,a4);
  iVar3 = 1;
  x012_ai_strategy_magic(0x14,1,dVar4,a3,a4,a5);
  x012_cost_fill(0x14,iVar3,dVar4,a3,a4,a5);
  dVar5 = 0x10000000;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  dVar4 = dVar5;
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000,a3,a4);
  x012_cost_fill(0x14,dVar5,dVar4,a3,a4,a5);
  x012_occ_clear();
  x012_cost_fill(0x1e,dVar5,dVar4,a3,a4,a5);
  x012_cost_fill(0x3c,dVar5,dVar4,a3,a4,a5);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x99b;
  }
  x012_list_spell_targets(0x15,0x80,dVar4,a3,a4);
  x012_cost_fill(10,a1,dVar4,a3,a4,a5);
  iVar3 = FUN_0607045c(0x14,0);
  uVar7 = 2;
  if ((char)((iVar1 != 0) + (iVar3 != 0)) == '\x01') {
    a4 = 0x23;
    a5 = 0x17;
  }
  else {
    uVar7 = 1;
    x002_flag_set(0x90c);
  }
  iVar1 = 0x80;
  x012_e19(0x14,0x80);
  x012_cost_fill(10,iVar1,dVar4,a3,a4,a5);
  x012_e36(0x15,3);
  x012_e36(0x1d,3);
  x012_e36(0x20,3);
  x012_e36(0x21,3);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10,iVar1,dVar4,a3,a4,a5);
  x012_e36(0x14,2);
  x012_AI(0x14,0x5100000,0x5300000,a3,a4);
  x012_e36(0x15,2);
  x012_AI(0x15,0x5100000,0x5300000,a3,a4);
  x012_e36(0x20,2);
  x012_AI(0x20,0x5100000,0x5300000,a3,a4);
  x012_e36(0x21,2);
  x012_AI(0x21,0x5100000,0x5300000,a3,a4);
  x012_e36(0x1d,2);
  x012_AI(0x1d,0x5100000,0x5300000,a3,a4);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x5100000,0x5300000,a3,a4);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  dVar5 = 0x10000000;
  x012_ai_strategy_item(0x15,0x10000000,0x10000000,a3,a4);
  x012_ai_strategy_item(0x1d,0x10000000,0x10000000,a3,a4);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000,a3,a4);
  x012_ai_strategy_item(0x21,0x10000000,0x10000000,a3,a4);
  dVar4 = dVar5;
  x012_ai_strategy_item(0x20,0x10000000,0x10000000,a3,a4);
  x012_cost_fill(10,dVar5,dVar4,a3,a4,a5);
  x012_e36(0x14,2);
  x012_AI(0x14,(a4 * 0x20 + 0x10) * 0x10000,((0x3f - a5) * 0x20 + 0x10) * 0x10000,a3,a4);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = uVar7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F38C) void f_0605F38C(void)
{
  undefined2 *puVar1;
  int iVar2;
  dword dVar3;
  int a3;
  dword dVar4;
  dword a1;
  dword a2;
  int iVar5;


  
  x002_cutscene_begin();
  dVar4 = 0x210000;
  (*(code *)0x2431220)(0x4ba, 0x210000);
  x005_sprite_register_sheet(0x210000);
  dVar3 = 0x6062240;
  x012_battle_deploy(0x6062240);
  iVar2 = x012_occ_build();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  a3 = 0;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x012_ai_return_home_ex(0x5b60000,0xff380000,0x5ab0000,0);
  dVar3 = 0x27100000;
  x012_ai_strategy_item(0x14,0x27100000,0x27100000);
  x012_path_dirs(0x14,0x60622d0);
  x012_path_dirs(0x3d,0x60622d0);
  x012_path_dirs(0x41,0x60622d0);
  x012_path_dirs(0x3e,0x60622d0);
  x012_path_dirs(0x3f,0x60622d0);
  x012_path_dirs(0x40,0x60622d0);
  x006_request_refresh(0);
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e);
  x012_ai_strategy_item(0x3d,0x5b80000,0x5f00000);
  dVar4 = 0x10000;
  x012_unit_path_to_partial(0x3d,0x30000,0x10000);
  dVar3 = 0x606230c;
  x012_path_dirs(0x3d,0x606230c);
  x012_ai_return_home(0x3d);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x6100000,0x5e20000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  iVar5 = -0x4000;
  x012_unit_slot_param(0x3d, -0x4000);
  x012_ai_strategy_item(0x14,0x5b80000,0x5f00000);
  dVar4 = 0x10000;
  x012_unit_path_to_partial(0x14,0x30000,0x10000);
  dVar3 = 0x606230c;
  x012_path_dirs(0x14,0x606230c);
  x012_ai_return_home(0x14);
  x012_e36(0x14,2);
  dVar3 = 0x60f0000;
  x012_AI(0x14,0x60f0000,0x60f0000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  iVar2 = iVar5;
  x012_unit_slot_param(0x14,-0x4000);
  x012_cost_fill(0x14);
  x012_ai_strategy_item(0x41,0x5b80000,0x5f00000);
  a2 = 0x20000;
  dVar4 = 0x10000;
  x012_unit_path_to_partial(0x41,0x20000,0x10000);
  dVar3 = 0x606230c;
  x012_path_dirs(0x41,0x606230c);
  x012_ai_return_home(0x41);
  x012_e36(0x41,2);
  dVar3 = 0x5f50000;
  x012_AI(0x41,0x5f20000,0x5f50000);
  x012_unit_slot_flags(0x41);
  iVar2 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(0x3c);
  x012_unit_slot_param(0x41,-0x4000);
  x012_cost_fill(0x14);
  x012_ai_strategy_item(0x3e,0x5b00000,0x5f80000);
  x012_ai_strategy_item(0x3f,0x5b00000,0x5e80000);
  x012_ai_strategy_item(0x40,0x5b00000,0x5f00000);
  x012_unit_path_to_partial(0x3e,0x20000,0x10000);
  x012_unit_path_to_partial(0x3f,0x20000,0x10000);
  dVar4 = 0x10000;
  x012_unit_path_to_partial(0x40,0x20000,0x10000);
  x012_path_dirs(0x3e,0x606230c);
  x012_path_dirs(0x3f,0x606230c);
  dVar3 = 0x606230c;
  x012_path_dirs(0x40,0x606230c);
  x012_ai_return_home(0x40);
  x012_e36(0x3e,1);
  x012_e36(0x3f,1);
  iVar2 = 1;
  x012_e36(0x40,1);
  x012_cost_fill(0x1e);
  x012_e36(0x41,3);
  x012_e36(0x14,3);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10);
  x012_unit_slot_param(0x3d, 0x7000);
  x012_unit_slot_param(0x14,0x7000);
  x012_unit_slot_param(0x41,0x7000);
  x012_unit_slot_param(0x3e, 0x6000);
  x012_unit_slot_param(0x40,0x6000);
  x012_unit_slot_param(0x3f,0x6000);
  x012_ai_follow_order(0x20000,0x10000);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  iVar5 = 1;
  (*(s16 *volatile *)0x0603CA80)[10] = 0x600;
  puVar1[1] = 0x7000;
  x012_ai_return_home_ex(0x6830000,0xff390000,0x40d0000,1);
  dVar3 = a2;
  x012_unit_path_to_partial(0x3d,0x40000,0x20000);
  a1 = 0x6062360;
  x012_path_dirs(0x3d,0x6062360);
  dVar4 = a2;
  x012_unit_path_to_partial(0x14,0x40000,0x20000);
  dVar3 = a1;
  x012_path_dirs(0x14,0x6062360);
  x012_cost_fill(0x32);
  dVar4 = a2;
  x012_unit_path_to_partial(0x41,0x40000,0x20000);
  dVar3 = a1;
  x012_path_dirs(0x41,0x6062360);
  x012_cost_fill(10);
  dVar4 = a2;
  x012_unit_path_to_partial(0x3e,0x40000,0x20000);
  dVar3 = a1;
  x012_path_dirs(0x3e,0x6062360);
  x012_cost_fill(10);
  dVar4 = a2;
  x012_unit_path_to_partial(0x40,0x40000,0x20000);
  dVar3 = a1;
  x012_path_dirs(0x40,0x6062360);
  x012_cost_fill(10);
  x012_unit_path_to_partial(0x3f,0x40000,0x20000);
  x012_path_dirs(0x3f,0x6062360);
  x012_ai_return_home(0x3f);
  x012_cost_fill(0x5a);
  s1st_sound_cmd(0xf0);
  s1st_sound_cmd(0x271);
  (*(volatile u32 *)0x06023B04) = 0x99d;
  iVar2 = 0x80;
  x012_e19(0x89e,0x80);
  x002_prefetch_exit(0xf);
  x012_cost_fill(10);
  s1st_sound_cmd(0x32);
  x012_ai_follow_order(0x30000,0x18000);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x800;
  puVar1[1] = 0xe000;
  x012_ai_strategy_heal(0x68,1);
  dVar3 = 0x606245c;
  f_06060BEC(0x68, 0x606245c);
  x012_cost_fill(0xb4);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x78);
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F99C(void);

ORIG(0x0605F99C) void f_0605F99C(void)
{
  bool bVar1;
  undefined2 *puVar2;
  int iVar3;
  int a1;
  undefined2 *a2;
  dword dVar4;
  dword dVar5;


  
  bVar1 = false;
  x002_cutscene_begin();
  x012_battle_deploy(0x606253c);
  x012_ai_return_home_ex(0x4100000,-1,0x3f00000,0);
  a2 = (*(s16 *volatile *)0x0603CA80);
  dVar4 = 0x603ca20;
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  puVar2 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0xa000;
  *puVar2 = *a2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar3 = 1;
  x012_ai_strategy_magic(0x14,1);
  x012_cost_fill(0x14);
  x012_e36(0x20,2);
  dVar5 = 0x2900000;
  x012_AI(0x20,0x2b00000,0x2900000);
  x012_e36(0x14,2);
  x012_AI(0x14,0x2900000,0x2900000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  x012_unit_slot_flags(0x20);
  iVar3 = 1;
  x012_e36(0x20,1);
  (*(volatile u32 *)0x06023B04) = 0x985;
  x012_cost_fill(0x1e);
  x012_unit_set_trigger_mask(0x20,0x14);
  x012_list_spell_targets(0x20,0x80);
  iVar3 = FUN_0607045c(0x14,0);
  if (iVar3 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x986;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x987;
    x012_list_spell_targets(0x20,0x80);
    iVar3 = FUN_0607045c(0x14,0);
    if (iVar3 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x988;
      bVar1 = true;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x989;
    }
  }
  x012_e19(0x20,0x80);
  if (bVar1) {
    x002_flag_clear(0x888);
    iVar3 = 1;
    x012_ai_return_home_ex(0x3100000,-1,0x3100000,1);
    (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
    x012_e36(0x20,2);
    dVar4 = 0x2d00000;
    dVar5 = 0x3900000;
  }
  else {
    x002_flag_set(0x888);
    iVar3 = 1;
    x012_ai_return_home_ex(0x2f00000,-1,0x3300000,1);
    (*(s16 *volatile *)0x0603CA80)[1] = 0xc000;
    x012_e36(0x20,2);
    dVar4 = 0x3700000;
    dVar5 = 0x2b00000;
  }
  x012_AI(0x20,dVar5,dVar4);
  x012_unit_slot_flags(0x20);
  a1 = 1;
  x012_e36(0x20,1);
  x012_cost_fill(0x10);
  x012_unit_set_trigger_mask(0x20,0x14);
  iVar3 = 3;
  x012_e36(0x20,3);
  x012_unit_set_ai_mode(0x20);
  x012_e36(0x14,3);
  x012_unit_slot_param(0x20, 0x2000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}


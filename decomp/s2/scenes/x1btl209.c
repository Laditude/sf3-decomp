/* X1BTL209.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_E590 ((s32 (*)())0x0600E590)
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define f_0605E1EC ((s32 (*)())0x0605E1EC)
#define f_0605F9F4 ((s32 (*)())0x0605F9F4)
#define f_0605FD98 ((s32 (*)())0x0605FD98)
#define f_06060B54 ((s32 (*)())0x06060B54)
#define f_06061504 ((s32 (*)())0x06061504)
#define f_06061688 ((s32 (*)())0x06061688)
#define f_0606172C ((s32 (*)())0x0606172C)
#define f_060617AC ((s32 (*)())0x060617AC)
#define f_06061840 ((s32 (*)())0x06061840)
#define f_0606189C ((s32 (*)())0x0606189C)
#define f_060618EC ((s32 (*)())0x060618EC)
#define f_06061F50 ((s32 (*)())0x06061F50)
undefined4 f_0605E1F8(void);
undefined4 f_0605E230(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E2D0(int param_1);
undefined4 f_0605E458(void);
undefined4 f_0605E490(void);
int f_0605E50C(uint param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E578(void);
void f_0605E6F0(void);
int f_0605F944(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605FCB8(void);
undefined4 f_060610E0(short param_1);
undefined1 f_06061184(short param_1);
undefined4 f_06061250(void);

ORIG(0x0605E1F8) undefined4 f_0605E1F8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x850);
  if (iVar1 == 0) {
    f_0605E6F0();
    x002_flag_set(0x850);
  }
  return 0;
}

ORIG(0x0605E230) undefined4 f_0605E230(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar1 = x002_flag_test(0x852);
    if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x215), iVar1 != 0)) {
      ((s32 (*)())f_0605F9F4)(0x78);
    }
    iVar1 = x002_flag_test(0x853);
    if (iVar1 != 0) {
      x002_flag_clear(0x853);
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9ae;
      x012_e19(-1,0x80,param_3,param_4);
      ((s32 (*)())f_0605FCB8)(0);
      x002_cutscene_end();
    }
  }
  return 0;
}

ORIG(0x0605E2D0) undefined4 f_0605E2D0(int param_1)
{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 uVar6;
  
  iVar2 = f_06061688();
  if ((iVar2 != 0) && (iVar3 = x002_flag_test(0x22d), iVar3 != 0)) {
    uVar6 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar6 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar2 = x012_unit_move_to_group((s16)((int)(short)param_1),(u8)((int)uVar6),(s16)((int)(short)iVar2));
    x007_unit_vanish(param_1);
    if ((short)iVar2 == 0) {
      iVar2 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar2 + 0x82) = 0;
      *(undefined1 *)(iVar2 + 0x99) = 0;
    }
  }
  iVar2 = f_0606172C();
  if (iVar2 == 0) {
    f_060617AC();
    x002_flag_set(0x853);
  }
  f_060618EC();
  iVar2 = 0;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar3 = 0x80;
    do {
      iVar4 = x002_get_unit_record(iVar3);
      if ((*(char *)(iVar4 + 0x98) == '\x02') && (0 < *(short *)(iVar4 + 0x82))) {
        cVar1 = *(char *)(iVar4 + 0x97);
        if ((cVar1 != '\0') &&
           ((((cVar1 != '\x03' && (cVar1 != '\a')) && (cVar1 != '\b')) &&
            ((cVar1 != '\t' && (uVar5 = x012_unit_slot_flags(iVar3), (uVar5 & 0x40) == 0)))))) {
          iVar2 = iVar2 + 1;
        }
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0xbc);
    if ((iVar2 == 0) && (iVar2 = x002_flag_test(0x22d), iVar2 != 0)) {
      f_060617AC();
      x002_flag_set(0x853);
      x002_cutscene_begin();
      ((s32 (*)())f_0605FCB8)(0);
      x002_cutscene_end();
    }
  }
  return 0;
}

ORIG(0x0605E458) undefined4 f_0605E458(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    x002_cutscene_begin();
    ((s32 (*)())f_0605FCB8)(0);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605E490) undefined4 f_0605E490(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    x002_cutscene_begin();
    ((s32 (*)())f_0605FCB8)(0);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605E50C) int f_0605E50C(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_06061688();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9a9;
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

ORIG(0x0605E578) undefined4 f_0605E578(void)
{
  int iVar1;
  
  (*(volatile u16 *)0x060FFDA0) = 0x2024;
  f_0605E1EC(0);
  s1st_E590(0x42);
  s1st_set_sys_byte(-7,0);
  s1st_set_sys_byte(5,0xf);
  x003_cursor_colour(0);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar1 = x002_flag_test(0x22d);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x852);
      if (iVar1 != 0) {
        f_0606189C(0x17,0x1e);
        iVar1 = f_06060B54(8);
        *(undefined1 *)(iVar1 + 0x5c) = 0;
        iVar1 = f_06060B54(0x8f);
        *(undefined1 *)(iVar1 + 0x5c) = 0;
        iVar1 = f_06060B54(0x90);
        *(undefined1 *)(iVar1 + 0x5c) = 3;
        iVar1 = f_06060B54(0x91);
        *(undefined1 *)(iVar1 + 0x5c) = 3;
        goto LAB_0605e630;
      }
    }
    else {
      f_06061840(0x17);
      f_06061504(0x8f,0xa2,0xa1);
    }
    iVar1 = f_06060B54(0x90);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_06060B54(0x91);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
LAB_0605e630:
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    (*(volatile u8 *)0x060B6A3D) = 2;
    (*(volatile u8 *)0x060B851E) = 0x6a;
    (*(volatile u8 *)0x060B6A3F) = 2;
    (*(volatile u8 *)0x060B851F) = 0x6a;
    (*(volatile u8 *)0x060B6FC5) = 2;
    (*(volatile u8 *)0x060B87E2) = 0x6a;
    (*(volatile u8 *)0x060B6F45) = 2;
    (*(volatile u8 *)0x060B87A2) = 0x6a;
    (*(volatile u8 *)0x060B6D9D) = 2;
    (*(volatile u8 *)0x060B86CE) = 0x6a;
    (*(volatile u8 *)0x060B6D9F) = 2;
    (*(volatile u8 *)0x060B86CF) = 0x6a;
  }
  return 0;
}

ORIG(0x0605E6F0) void f_0605E6F0(void)
{
  u32 pipe_frame[3];   /* the stack locals: five halfwords */
  undefined2 *puVar1;
  int iVar2;
  dword dVar3;
  int iVar4;
  undefined2 *a2;
  dword dVar5;
  int iVar6;
  dword a2_00;
  int unaff_r12;
  int unaff_r13;
  int unaff_r14;
  int in_pr;
  int a4;
  int a5;
  int a6;
  
  a4 = 0x140001;
  a5 = 0x150001;
  a6 = ((u32)((u32)(u16)(0xffff) << 16) | (u32)(u16)(0));
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x14;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0x15;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 0xffff;
  x007_map_reset(0);
  x022_load_char_sprites((int)&(*(u8 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
  x022_cutscene_start(0x060622EC);
  dVar3 = 0x2900000;
  iVar4 = -1;
  x012_ai_return_home_ex(0x2900000,-1,0x2b00000,0,a4,a5);
  a2 = (*(s16 *volatile *)0x0603CA80);
  dVar5 = 0x603ca20;
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *puVar1 = *a2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x012_occ_build(dVar3,iVar4);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x012_unit_path_to(0x44,iVar4,(int)a2,dVar5,a4,a5);
  *(dword *)(iVar2 + 0x1c) = *(int *)(iVar2 + 0x1c) - 0xcccc;
  iVar2 = x012_unit_path_to(0x44,iVar4,(int)a2,dVar5,a4,a5);
  *(dword *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) - 0xcccc;
  iVar2 = x012_unit_path_to(0x44,iVar4,(int)a2,dVar5,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  x012_cost_fill(0x1e,iVar2,(int)a2,dVar5,a4,a5);
  x012_e36(0x14,2);
  dVar3 = 0x2b00000;
  x012_AI(0x14,0x2b00000,0x2b00000,dVar5,a4);
  x012_unit_slot_flags(0x14);
  iVar2 = 1;
  x012_e36(0x14,1);
  x012_cost_fill(0x1e,iVar2,dVar3,dVar5,a4,a5);
  iVar4 = 0x4000;
  iVar2 = iVar4;
  x012_unit_slot_param(0x14);
  x012_cost_fill(0x18,iVar2,dVar3,dVar5,a4,a5);
  iVar2 = 0;
  x012_unit_slot_param(0x14);
  x012_cost_fill(0x18,iVar2,dVar3,dVar5,a4,a5);
  iVar2 = 0x2000;
  x012_unit_slot_param(0x14);
  x012_cost_fill(0x18,iVar2,dVar3,dVar5,a4,a5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x14);
  x012_cost_fill(0xc,iVar2,dVar3,dVar5,a4,a5);
  x012_ai_strategy_item(0x15,0x2b00000,0x2b00000,dVar5,a4);
  x012_ai_strategy_item(0x3d,0x2b00000,0x2b00000,dVar5,a4);
  x012_e36(0x15,2);
  x012_AI(0x15,0x2900000,0x2b00000,dVar5,a4);
  x012_e36(0x3d,2);
  dVar3 = 0x2900000;
  x012_AI(0x3d,0x2b00000,0x2900000,dVar5,a4);
  x012_unit_slot_flags(0x3d);
  iVar2 = 0;
  x012_unit_slot_param(0x15);
  x012_cost_fill(10,iVar2,dVar3,dVar5,a4,a5);
  x012_unit_slot_param(0x3d);
  x012_cost_fill(10,iVar4,dVar3,dVar5,a4,a5);
  iVar2 = -0x4000;
  x012_unit_slot_param(0x15);
  x012_cost_fill(10,iVar2,dVar3,dVar5,a4,a5);
  iVar2 = 0;
  x012_unit_slot_param(0x3d);
  x012_cost_fill(10,iVar2,dVar3,dVar5,a4,a5);
  iVar2 = 0x14;
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_cost_fill(0x10,iVar2,dVar3,dVar5,a4,a5);
  iVar2 = 0x2000;
  x012_unit_slot_param(0x3d);
  x012_cost_fill(0x18,iVar2,dVar3,dVar5,a4,a5);
  (*(volatile u32 *)0x06023B04) = 0x990;
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_cost_fill(10,iVar2,dVar3,dVar5,a4,a5);
  iVar2 = 0x80;
  x012_e19(0x3d,0x80,dVar3,dVar5);
  x012_cost_fill(0x10,iVar2,dVar3,dVar5,a4,a5);
  x012_ai_strategy_magic(0x3f,1,dVar3,dVar5,a4,a5);
  dVar3 = 0xff880000;
  iVar6 = 0;
  iVar4 = 0x3c;
  iVar2 = 0;
  x012_occ_get(0,0xff880000);
  x012_unit_is_boss(iVar2);
  x012_cost_fill(0x24,dVar3,iVar4,iVar6,a4,a5);
  x012_e36(0x3e,2);
  dVar5 = 0x4b00000;
  dVar3 = 0x4700000;
  x012_AI(0x3e,0x4700000,0x4b00000,iVar6,a4);
  x012_cost_fill(0x10,dVar3,dVar5,iVar6,a4,a5);
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x4700000,0x4b00000,iVar6,a4);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,2);
  x012_AI(0x3e,0x4700000,0x5500000,iVar6,a4);
  x012_e36(0x40,2);
  x012_AI(0x40,0x4700000,0x4b00000,iVar6,a4);
  x012_unit_slot_flags(0x3f);
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x4500000,0x5300000,iVar6,a4);
  x012_unit_slot_flags(0x40);
  x012_e36(0x40,2);
  x012_AI(0x40,0x4700000,0x5100000,iVar6,a4);
  x012_e36(0x41,2);
  x012_AI(0x41,0x4900000,0x4b00000,iVar6,a4);
  x012_e36(0x42,2);
  x012_AI(0x42,0x4b00000,0x4b00000,iVar6,a4);
  x012_e36(0x43,2);
  dVar5 = 0x4d00000;
  x012_AI(0x43,0x4d00000,0x4b00000,iVar6,a4);
  x012_e36(0x41,2);
  x012_AI(0x41,0x4700000,0x4b00000,iVar6,a4);
  x012_e36(0x42,2);
  x012_AI(0x42,0x4700000,0x4b00000,iVar6,a4);
  x012_e36(0x43,2);
  x012_AI(0x43,0x4700000,0x4b00000,iVar6,a4);
  x012_e36(0x41,2);
  x012_AI(0x41,0x4700000,0x4f00000,iVar6,a4);
  x012_e36(0x42,2);
  dVar3 = 0x4700000;
  x012_AI(0x42,0x4700000,0x4d00000,iVar6,a4);
  iVar2 = x012_unit_path_to(0x44,dVar3,dVar5,iVar6,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  dVar3 = 0x60622b8;
  x012_path_dirs(0x44,0x60622b8,dVar5,iVar6,a4,a5);
  x012_unit_slot_flags(0x41);
  x012_cost_fill(0x14,dVar3,dVar5,iVar6,a4,a5);
  dVar5 = 0x5700000;
  dVar3 = 0x4500000;
  x012_AI(0x44,0x4500000,0x5700000,iVar6,a4);
  x012_cost_fill(10,dVar3,dVar5,iVar6,a4,a5);
  FUN_06070474(0x3e,0);
  FUN_06070474(0x3f,0);
  x012_unit_has_held_triggers(0x41);
  x012_unit_has_held_triggers(0x42);
  x012_unit_has_held_triggers(0x43);
  iVar6 = 0;
  dVar3 = 0x5500000;
  iVar2 = -1;
  x012_ai_return_home_ex(0x4500000,-1,0x5500000,0,a4,a5);
  x012_cost_fill(0x18,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x44,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x44,2);
  dVar3 = 0x5600000;
  x012_AI(0x44,0x4500000,0x5600000,iVar6,a4);
  x012_unit_slot_flags(0x44);
  iVar2 = 1;
  x012_e36(0x44,1);
  x012_cost_fill(1,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x44,iVar2,dVar3,iVar6,a4,a5);
  dVar3 = 0x5500000;
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_AI(0x44,0x4500000,0x5500000,iVar6,a4);
  iVar2 = 1;
  x012_e41(0x44);
  s1st_sound_cmd(0x217);
  x012_cost_fill(10,iVar2,dVar3,iVar6,a4,a5);
  x012_e41(0x44);
  iVar2 = 1;
  x012_ai_approach_attack(0x3f,1,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3f,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3f,2);
  dVar3 = 0x5200000;
  x012_AI(0x3f,0x4500000,0x5200000,iVar6,a4);
  x012_unit_slot_flags(0x3f);
  iVar4 = 1;
  x012_e36(0x3f,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3f,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_cost_fill(10,iVar4,dVar3,iVar6,a4,a5);
  x012_unit_set_trigger_mask(0x3e,0x44);
  x012_unit_set_trigger_mask(0x3f,0x44);
  x012_unit_set_trigger_mask(0x40,0x44);
  x012_unit_set_trigger_mask(0x41,0x44);
  x012_unit_set_trigger_mask(0x42,0x44);
  x012_unit_set_trigger_mask(0x43,0x44);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3f);
  x012_cost_fill(10,iVar2,dVar3,iVar6,a4,a5);
  x012_e19(0x3f,0x80,dVar3,iVar6);
  x012_e36(0x3e,2);
  x012_AI(0x3e,0x4700000,0x5500000,iVar6,a4);
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x4500000,0x5300000,iVar6,a4);
  x012_e36(0x41,2);
  x012_AI(0x41,0x4300000,0x5700000,iVar6,a4);
  x012_e36(0x43,2);
  x012_AI(0x43,0x4300000,0x5300000,iVar6,a4);
  x012_e36(0x40,2);
  x012_AI(0x40,0x4500000,0x5100000,iVar6,a4);
  x012_e36(0x42,2);
  dVar3 = 0x5100000;
  x012_AI(0x42,0x4700000,0x5100000,iVar6,a4);
  x012_unit_slot_flags(0x43);
  x012_unit_set_trigger_mask(0x3e,0x44);
  x012_unit_set_trigger_mask(0x3f,0x44);
  x012_unit_set_trigger_mask(0x40,0x44);
  x012_unit_set_trigger_mask(0x41,0x44);
  x012_unit_set_trigger_mask(0x42,0x44);
  x012_unit_set_trigger_mask(0x43,0x44);
  x012_unit_has_held_triggers(0x41);
  x012_unit_has_held_triggers(0x42);
  iVar2 = 3;
  x012_unit_has_held_triggers(0x43);
  x012_cost_fill(10,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3e,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3e,2);
  dVar3 = 0x5500000;
  x012_AI(0x3e,0x4600000,0x5500000,iVar6,a4);
  x012_unit_slot_flags(0x3e);
  iVar4 = 1;
  x012_e36(0x3e,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3e,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  s1st_sound_cmd(0x217);
  iVar2 = x012_unit_path_to(0x3f,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3f,2);
  dVar3 = 0x5400000;
  x012_AI(0x3f,0x4500000,0x5400000,iVar6,a4);
  x012_unit_slot_flags(0x3f);
  iVar4 = 1;
  x012_e36(0x3f,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3f,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(0x41,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar3 = 0x5500000;
  x012_AI(0x41,0x4400000,0x5500000,iVar6,a4);
  x012_unit_slot_flags(0x41);
  iVar4 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x41,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  s1st_sound_cmd(0x216);
  iVar2 = x012_unit_path_to(0x3e,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3e,2);
  dVar3 = 0x5500000;
  x012_AI(0x3e,0x4700000,0x5500000,iVar6,a4);
  x012_unit_slot_flags(0x3e);
  iVar2 = 1;
  x012_e36(0x3e,1);
  x012_cost_fill(1,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3e,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_unit_has_held_triggers(0x40);
  x012_unit_has_held_triggers(0x42);
  iVar2 = 3;
  x012_unit_has_held_triggers(0x43);
  s1st_sound_cmd(0x217);
  iVar2 = x012_unit_path_to(0x3f,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3f,2);
  dVar3 = 0x5300000;
  x012_AI(0x3f,0x4500000,0x5300000,iVar6,a4);
  x012_unit_slot_flags(0x3f);
  iVar4 = 1;
  x012_e36(0x3f,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3f,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(0x41,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar3 = 0x5700000;
  x012_AI(0x41,0x4300000,0x5700000,iVar6,a4);
  x012_unit_slot_flags(0x41);
  iVar2 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x41,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_unit_has_held_triggers(0x41);
  s1st_sound_cmd(0x216);
  x012_unit_has_held_triggers(0x42);
  x012_unit_has_held_triggers(0x43);
  x012_e36(0x43,2);
  x012_AI(0x43,0x4300000,0x5500000,iVar6,a4);
  x012_e36(0x40,2);
  dVar3 = 0x5300000;
  x012_AI(0x40,0x4700000,0x5300000,iVar6,a4);
  x012_unit_slot_flags(0x40);
  x012_unit_set_trigger_mask(0x40,0x44);
  iVar2 = 0x44;
  x012_unit_set_trigger_mask(0x43,0x44);
  iVar2 = x012_unit_path_to(0x3e,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3e,2);
  dVar3 = 0x5500000;
  x012_AI(0x3e,0x4600000,0x5500000,iVar6,a4);
  x012_unit_slot_flags(0x3e);
  iVar4 = 1;
  x012_e36(0x3e,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3e,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(0x3f,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3f,2);
  dVar3 = 0x5280000;
  x012_AI(0x3f,0x4500000,0x5280000,iVar6,a4);
  x012_unit_slot_flags(0x3f);
  iVar4 = 1;
  x012_e36(0x3f,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3f,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(0x41,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar3 = 0x5700000;
  x012_AI(0x41,0x4300000,0x5700000,iVar6,a4);
  x012_unit_slot_flags(0x41);
  iVar4 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x41,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  s1st_sound_cmd(0x217);
  iVar2 = x012_unit_path_to(0x3e,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3e,2);
  dVar3 = 0x5500000;
  x012_AI(0x3e,0x4600000,0x5500000,iVar6,a4);
  x012_unit_slot_flags(0x3e);
  iVar4 = 1;
  x012_e36(0x3e,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3e,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(0x3f,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3f,2);
  dVar3 = 0x5400000;
  x012_AI(0x3f,0x4500000,0x5400000,iVar6,a4);
  x012_unit_slot_flags(0x3f);
  iVar2 = 1;
  x012_e36(0x3f,1);
  x012_cost_fill(1,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3f,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  s1st_sound_cmd(0x216);
  x012_e41(0x44);
  iVar2 = 2;
  x012_ai_approach_attack(0x44,2,dVar3,iVar6,a4,a5);
  x012_cost_fill(10,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = 0;
  x012_e41(0x44);
  iVar2 = x012_unit_path_to(0x41,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar3 = 0x5680000;
  x012_AI(0x41,0x4400000,0x5680000,iVar6,a4);
  x012_unit_slot_flags(0x41);
  iVar2 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x41,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_unit_has_held_triggers(0x41);
  x012_ai_approach_attack(0x42,1,dVar3,iVar6,a4,a5);
  iVar2 = 3;
  x012_unit_has_held_triggers(0x43);
  iVar2 = x012_unit_path_to(0x3e,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3e,2);
  dVar3 = 0x5500000;
  x012_AI(0x3e,0x4700000,0x5500000,iVar6,a4);
  x012_unit_slot_flags(0x3e);
  iVar2 = 1;
  x012_e36(0x3e,1);
  x012_cost_fill(1,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3e,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_e36(0x42,2);
  dVar3 = 0x5100000;
  x012_AI(0x42,0x4500000,0x5100000,iVar6,a4);
  iVar2 = 0x44;
  x012_unit_set_trigger_mask(0x42,0x44);
  iVar2 = x012_unit_path_to(0x3f,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3f,2);
  dVar3 = 0x5300000;
  x012_AI(0x3f,0x4500000,0x5300000,iVar6,a4);
  x012_unit_slot_flags(0x3f);
  iVar4 = 1;
  x012_e36(0x3f,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3f,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(0x41,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar3 = 0x5700000;
  x012_AI(0x41,0x4300000,0x5700000,iVar6,a4);
  x012_unit_slot_flags(0x41);
  iVar2 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x41,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  s1st_sound_cmd(0x217);
  x012_e41(0x44);
  iVar2 = 2;
  x012_ai_approach_attack(0x44,2,dVar3,iVar6,a4,a5);
  x012_cost_fill(0x10,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = 0;
  x012_e41(0x44);
  iVar2 = x012_unit_path_to(0x3e,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3e,2);
  dVar3 = 0x5500000;
  x012_AI(0x3e,0x4600000,0x5500000,iVar6,a4);
  x012_unit_slot_flags(0x3e);
  iVar2 = 1;
  x012_e36(0x3e,1);
  x012_cost_fill(1,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3e,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_unit_has_held_triggers(0x41);
  x012_unit_has_held_triggers(0x42);
  iVar2 = 3;
  x012_unit_has_held_triggers(0x43);
  iVar2 = x012_unit_path_to(0x3f,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3f,2);
  dVar3 = 0x5300000;
  x012_AI(0x3f,0x4500000,0x5300000,iVar6,a4);
  x012_unit_slot_flags(0x3f);
  iVar4 = 1;
  x012_e36(0x3f,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3f,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(0x41,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar3 = 0x5680000;
  x012_AI(0x41,0x4400000,0x5680000,iVar6,a4);
  x012_unit_slot_flags(0x41);
  iVar2 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x41,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  s1st_sound_cmd(0x217);
  x012_e41(0x44);
  iVar2 = 2;
  x012_ai_approach_attack(0x44,2,dVar3,iVar6,a4,a5);
  x012_cost_fill(10,iVar2,dVar3,iVar6,a4,a5);
  iVar2 = 3;
  x012_unit_has_held_triggers(0x44);
  x012_cost_fill(0x14,iVar2,dVar3,iVar6,a4,a5);
  x012_ai_move_and_act(0x44,iVar2,dVar3,iVar6,a4,a5,a6,in_pr,unaff_r14,unaff_r13,unaff_r12);
  iVar2 = x012_unit_path_to(0x3e,iVar2,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3e,2);
  dVar3 = 0x5500000;
  x012_AI(0x3e,0x4700000,0x5500000,iVar6,a4);
  x012_unit_slot_flags(0x3e);
  iVar4 = 1;
  x012_e36(0x3e,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3e,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(0x3f,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x3f,2);
  dVar3 = 0x5300000;
  x012_AI(0x3f,0x4500000,0x5300000,iVar6,a4);
  x012_unit_slot_flags(0x3f);
  iVar4 = 1;
  x012_e36(0x3f,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x3f,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(0x41,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x41,2);
  dVar3 = 0x5700000;
  x012_AI(0x41,0x4300000,0x5700000,iVar6,a4);
  x012_unit_slot_flags(0x41);
  iVar4 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(1,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = x012_unit_path_to(0x41,iVar4,dVar3,iVar6,a4,a5);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_unit_slot_flags(0x41);
  x012_cost_fill(0x10,iVar4,dVar3,iVar6,a4,a5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3f);
  x012_cost_fill(8,iVar2,dVar3,iVar6,a4,a5);
  x012_e19(0x3f,0x80,dVar3,iVar6);
  x012_unit_has_held_triggers(0x3e);
  iVar2 = 0x80;
  x012_e19(0x41,0x80,dVar3,iVar6);
  x012_cost_fill(0x1e,iVar2,dVar3,iVar6,a4,a5);
  x012_e36(0x3e,3);
  x012_e36(0x3f,3);
  x012_e36(0x40,3);
  x012_e36(0x42,3);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x43);
  x012_cost_fill(8,iVar2,dVar3,iVar6,a4,a5);
  x012_e36(0x3e,2);
  a2_00 = 0x6300000;
  dVar5 = 0x4700000;
  dVar3 = a2_00;
  x012_AI(0x3e,0x4700000,0x6300000,iVar6,a4);
  x012_cost_fill(0x10,dVar5,dVar3,iVar6,a4,a5);
  x012_e36(0x3f,2);
  dVar5 = 0x4700000;
  dVar3 = a2_00;
  x012_AI(0x3f,0x4700000,0x6300000,iVar6,a4);
  x012_cost_fill(0x10,dVar5,dVar3,iVar6,a4,a5);
  x012_e36(0x40,2);
  dVar5 = 0x4700000;
  dVar3 = a2_00;
  x012_AI(0x40,0x4700000,0x6300000,iVar6,a4);
  x012_cost_fill(8,dVar5,dVar3,iVar6,a4,a5);
  x012_e36(0x41,2);
  dVar3 = 0x4700000;
  x012_AI(0x41,0x4700000,0x6300000,iVar6,a4);
  x012_cost_fill(8,dVar3,a2_00,iVar6,a4,a5);
  x012_e36(0x42,2);
  x012_AI(0x42,0x4700000,0x6100000,iVar6,a4);
  x012_e36(0x43,2);
  x012_AI(0x43,0x4700000,0x6100000,iVar6,a4);
  x012_unit_slot_flags(0x42);
  x012_ai_return_home_ex(0x2900000,-1,0x2b00000,1,a4,a5);
  iVar6 = 0;
  iVar4 = 0x3c;
  iVar2 = 0;
  x012_occ_get(0,0x780000);
  x012_unit_is_boss(iVar2);
  x012_occ_clear();
  iVar2 = 0x15;
  x012_monster(0x14,0x15,iVar4,iVar6,a4,a5,a6,in_pr);
  x012_cost_fill(0x18,iVar2,iVar4,iVar6,a4,a5);
  x012_e19(0x14,0x80,iVar4,iVar6);
  iVar2 = 4;
  x012_e36(0x15,4);
  x012_unit_set_ai_mode(0x15,iVar2);
  x012_e19(0x15,0x80,iVar4,iVar6);
  iVar2 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar2);
  x012_e19(0x3d,0x80,iVar4,iVar6);
  iVar2 = 0x3d;
  x012_monster(0x15,0x3d,iVar4,iVar6,a4,a5,a6,in_pr);
  x012_cost_fill(0x18,iVar2,iVar4,iVar6,a4,a5);
  iVar2 = 4;
  x012_e36(0x15,4);
  x012_unit_set_ai_mode(0x15,iVar2);
  x012_e19(0x15,0x80,iVar4,iVar6);
  iVar2 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar2);
  x012_e19(0x3d,0x80,iVar4,iVar6);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x14);
  x012_cost_fill(0x18,iVar2,iVar4,iVar6,a4,a5);
  iVar2 = 0x15;
  x012_monster(0x14,0x15,iVar4,iVar6,a4,a5,a6,in_pr);
  x012_cost_fill(0x10,iVar2,iVar4,iVar6,a4,a5);
  x012_e19(0x14,0x80,iVar4,iVar6);
  iVar2 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar2);
  x012_e19(0x3d,0x80,iVar4,iVar6);
  iVar2 = 0x15;
  x012_monster(0x14,0x15,iVar4,iVar6,a4,a5,a6,in_pr);
  x012_cost_fill(0x10,iVar2,iVar4,iVar6,a4,a5);
  x012_monster(0x14,0x3d,iVar4,iVar6,a4,a5,a6,in_pr);
  iVar2 = 0x3d;
  x012_monster(0x15,0x3d,iVar4,iVar6,a4,a5,a6,in_pr);
  x012_cost_fill(0x10,iVar2,iVar4,iVar6,a4,a5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_cost_fill(0x18,iVar2,iVar4,iVar6,a4,a5);
  iVar2 = 0x80;
  x012_e19(0x3d,0x80,iVar4,iVar6);
  x012_cost_fill(0x10,iVar2,iVar4,iVar6,a4,a5);
  x012_e36(0x14,3);
  x012_e36(0x15,3);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar2);
  x012_cost_fill(10,iVar2,iVar4,iVar6,a4,a5);
  (*(code *)0x2431210)(0x16a,0);
  x002_scene_load_files(1);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  s1st_hook_reset();
  s1st_task_off();
  s1st_callbacks_reset();
  x002_scene_load_files(2);
  iVar2 = x002_flag_test(0x131);
  if (iVar2 != 0) {
    x002_scene_load_files(0xc);
  }
  s1st_dsp_release();
  s1st_load_wait();
  return;
}

ORIG(0x0605F944) int f_0605F944(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9ad;
  x012_e19(-1,0x80,param_3,param_4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FCB8) void f_0605FCB8(void)
{
  int iVar1;
  dword a2;
  dword a3;
  int unaff_r9;
  int in_pr;
  
  iVar1 = x002_flag_test(0x852);
  if (iVar1 != 0) {
    x012_ai_return_home_ex(0x3100000,-1,0x4200000,1,in_pr,unaff_r9);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x012_occ_clear();
    a3 = 0x300000;
    a2 = 0x3c00000;
    f_0605FD98(0x3000000,0xff2e0000,0x3c00000,0x300000,0x6666,0x3c);
    iVar1 = f_06060B54(0x8f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_06060B54(0x90);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_06060B54(0x91);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    (*(volatile u32 *)0x06023B04) = 0x9ac;
    x012_e19(-1,0x80,a2,a3);
    x002_flag_clear(0x22d);
    ((s32 (*)())f_0605E578)(0);
  }
  return;
}

ORIG(0x060610E0) undefined4 f_060610E0(short param_1)
{
  int iVar1;
  int a1;
  
  switch((int)param_1) {
  case 0x84:
    iVar1 = x002_flag_test(0x852);
LAB_0606115a:
    if (iVar1 == 0) {
      return 0;
    }
    break;
  default:
    goto switchD_060610fe_caseD_85;
  case 0x8e:
  case 0x8f:
  case 0x90:
    iVar1 = x002_flag_test(0x852);
    a1 = 0xf;
    if (iVar1 == 0) {
      return 0;
    }
    goto LAB_06061160;
  case 0x93:
  case 0x94:
    iVar1 = x002_flag_test(0x216);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x217);
      goto LAB_0606115a;
    }
  }
  a1 = 1;
LAB_06061160:
  x012_unit_set_ai_mode((s16)((int)param_1),a1);
switchD_060610fe_caseD_85:
  return 0;
}

ORIG(0x06061184) undefined1 f_06061184(short param_1)
{
  int iVar1;
  
  iVar1 = (int)param_1;
  if (iVar1 < 0x95) {
    if (iVar1 < 0x93) {
      return 0;
    }
    iVar1 = x002_get_unit_record(iVar1);
    if (*(byte *)(iVar1 + 0x98) < 0x80) {
      return 0;
    }
    iVar1 = x002_flag_test(0x852);
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = x002_flag_test(0x212);
    if (((iVar1 != 0) && (iVar1 = x012_AI(1,0,0,0,0), (short)iVar1 == 0)) &&
       (iVar1 = x012_AI(7,0,0,0,0), (short)iVar1 == 0)) {
      return 1;
    }
  }
  return 0;
}

ORIG(0x06061250) undefined4 f_06061250(void)
{
  f_06061F50(0x1e1,0xffffffff);
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E4D0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E4D0) undefined4 f_0605E4D0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a7;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}


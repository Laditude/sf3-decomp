/* X1BTL215.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_06061424 ((s32 (*)())FN(0x06061424))
#define f_06062388 ((s32 (*)())FN(0x06062388))
#define f_06062428 ((s32 (*)())FN(0x06062428))
#define f_06062618 ((s32 (*)())FN(0x06062618))
#define f_06062CB4 ((s32 (*)())FN(0x06062CB4))
#define f_06062EDC ((s32 (*)())FN(0x06062EDC))
void f_0605E1F8(void);
undefined4 f_0605E610(void);
undefined4 f_0605F194(void);
undefined4 f_0605F1B4(void);
undefined4 f_0605F250(void);
void f_0605F628(int param_1);
void f_0605F7A8(int param_1);
void f_0605FFD0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_06061658(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5);
undefined4 f_060618A8(short param_1);
undefined4 f_06061A14(void);
undefined4 f_06061A44(void);
undefined4 f_06061AD8(void);
undefined1 f_06061AEC(undefined2 *param_1,int param_2,int param_3);

ORIG(0x0605E1F8) void f_0605E1F8(void)
{
  int iVar1;
  dword dVar2;
  undefined2 *a3;
  int iVar3;
  int unaff_r12;
  int unaff_r13;
  dword a2;
  int a1;
  int unaff_r14;
  int in_pr;
  
  x007_map_reset();
  x012_range_from_cost(0x60643fc,0x2d0000);
  x022_cutscene_start(0x06064384);
  (*(volatile u32 *)0x06023B04) = 0x990;
  dVar2 = 0x7100000;
  x012_ai_return_home_ex(0x1900000,-1,0x7100000,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  (*(s16 *volatile *)0x0603CA80)[1] = 0x800;
  x012_cost_fill(0x32,iVar1,dVar2,(int)a3);
  x012_e36(0x20,2);
  dVar2 = 0x6d00000;
  x012_AI(0x20,0x1900000,0x6d00000,(int)a3);
  x012_unit_slot_flags(0x20);
  iVar1 = 1;
  x012_e36(0x20,1);
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3);
  iVar1 = 3;
  x012_e36(0x20,3);
  x012_unit_set_ai_mode(0x20,iVar1);
  x012_cost_fill(10,iVar1,dVar2,(int)a3);
  iVar1 = 0x80;
  x012_e19(0x20,0x80,dVar2,(int)a3);
  x012_cost_fill(10,iVar1,dVar2,(int)a3);
  iVar1 = 4;
  x012_e36(0x15,4);
  x012_unit_set_ai_mode(0x15,iVar1);
  x012_cost_fill(0x14,iVar1,dVar2,(int)a3);
  iVar1 = 0x80;
  x012_e19(0x15,0x80,dVar2,(int)a3);
  x012_cost_fill(0x14,iVar1,dVar2,(int)a3);
  x012_e36(0x20,2);
  a2 = 0x6f00000;
  dVar2 = a2;
  x012_AI(0x20,0x1900000,0x6f00000,(int)a3);
  x012_unit_slot_flags(0x20);
  iVar1 = 1;
  x012_e36(0x20,1);
  x012_cost_fill(10,iVar1,dVar2,(int)a3);
  iVar1 = 4;
  x012_e36(0x20,4);
  x012_unit_set_ai_mode(0x20,iVar1);
  x012_cost_fill(10,iVar1,dVar2,(int)a3);
  iVar1 = 0x80;
  x012_e19(0x20,0x80,dVar2,(int)a3);
  x012_cost_fill(0x14,iVar1,dVar2,(int)a3);
  iVar1 = 4;
  x012_e36(0x14,4);
  x012_unit_set_ai_mode(0x14,iVar1);
  x012_cost_fill(0x14,iVar1,dVar2,(int)a3);
  iVar1 = 0x15;
  x012_unit_set_trigger_mask(0x14,0x15);
  x012_cost_fill(10,iVar1,dVar2,(int)a3);
  iVar1 = 0x80;
  x012_e19(0x14,0x80,dVar2,(int)a3);
  x012_cost_fill(0x14,iVar1,dVar2,(int)a3);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_cost_fill(10,iVar1,dVar2,(int)a3);
  iVar1 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15,iVar1);
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x1700000,0x6f00000,(int)a3);
  x012_unit_slot_flags(0x3d);
  iVar1 = 1;
  x012_e36(0x3d,1);
  x012_cost_fill(0x14,iVar1,a2,(int)a3);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar1);
  a1 = -0x8000;
  x012_unit_slot_param(0x20,-0x8000);
  x012_unit_slot_param(0x14,-0x8000);
  iVar1 = a1;
  x012_unit_slot_param(0x15,-0x8000);
  x012_cost_fill(0x14,iVar1,a2,(int)a3);
  iVar1 = 0x80;
  x012_e19(0x3d,0x80,a2,(int)a3);
  x012_cost_fill(0x14,iVar1,a2,(int)a3);
  dVar2 = 0x5b00000;
  iVar3 = 1;
  iVar1 = -1;
  x012_ai_return_home_ex(0x1900000,-1,0x5b00000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  x012_occ_clear();
  x012_cost_fill(10,iVar1,dVar2,iVar3);
  x012_ai_follow_order(0x50000,0x28000,dVar2,iVar3);
  dVar2 = 0x4700000;
  iVar3 = 1;
  iVar1 = -1;
  x012_ai_return_home_ex(0x1900000,-1,0x4700000,1);
  x012_occ_clear();
  x012_cost_fill(0x1e,iVar1,dVar2,iVar3);
  x012_ai_follow_order(0x80000,0x40000,dVar2,iVar3);
  x012_ai_return_home_ex(0x1900000,-1,0x5500000,1);
  x012_occ_clear();
  iVar3 = 1;
  dVar2 = 0x7100000;
  iVar1 = -1;
  x012_ai_return_home_ex(0x1900000,-1,0x7100000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x800;
  x012_occ_clear();
  x012_cost_fill(0x14,iVar1,dVar2,iVar3);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x20,0x3d);
  x012_cost_fill(0x14,iVar1,dVar2,iVar3);
  iVar1 = 4;
  x012_e36(0x20,4);
  x012_unit_set_ai_mode(0x20,iVar1);
  x012_cost_fill(0x14,iVar1,dVar2,iVar3);
  iVar1 = 0x80;
  x012_e19(0x20,0x80,dVar2,iVar3);
  x012_cost_fill(0x1e,iVar1,dVar2,iVar3);
  iVar1 = 0x15;
  x012_monster(0x14,0x15,dVar2,iVar3);
  x012_cost_fill(10,iVar1,dVar2,iVar3);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14,iVar1);
  x012_cost_fill(10,iVar1,dVar2,iVar3);
  iVar1 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15,iVar1);
  x012_cost_fill(0x14,iVar1,dVar2,iVar3);
  x012_unit_slot_param(0x14,-0x8000);
  x012_unit_slot_param(0x15,-0x8000);
  x012_unit_slot_param(0x20,-0x8000);
  x012_cost_fill(0x14,a1,dVar2,iVar3);
  iVar1 = 0x80;
  x012_e19(0x15,0x80,dVar2,iVar3);
  x012_cost_fill(0x1e,iVar1,dVar2,iVar3);
  iVar1 = x002_give_item(0x1b,0xef);
  if (iVar1 == -1) {
    iVar1 = x002_get_unit_record(0x1b);
    x002_depot_add((int)(short)(*(ushort *)(iVar1 + 0x36) & 0x1ff));
    x002_remove_item(0x1b,3);
    x002_give_item(0x1b,0xef);
  }
  bank_s2_file_load(0x16a,0);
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
  return;
}

ORIG(0x0605E610) undefined4 f_0605E610(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x890);
  if (iVar1 == 0) {
    x002_flag_set(0x890);
    f_0605E1F8();
  }
  x002_flag_clear(0x892);
  x002_flag_clear(0x893);
  x002_flag_clear(0x894);
  return 0;
}

ORIG(0x0605F194) undefined4 f_0605F194(void)
{
  x002_force_nibble_set(0x6c,0);
  f_06062428();
  return 0;
}

ORIG(0x0605F1B4) undefined4 f_0605F1B4(void)
{
  x002_force_nibble_set(0x6c,0);
  f_06062428();
  return 0;
}

ORIG(0x0605F250) undefined4 f_0605F250(void)
{
  int iVar1;
  undefined1 *puVar2;
  
  iVar1 = x002_flag_test(0x892);
  if (iVar1 != 0) {
    f_06062618(0x1a,0x27,5,0x17,0xd,0xe);
    f_06062CB4(0x1a,0x27,5,0x17,0xd,0xe);
  }
  iVar1 = x002_flag_test(0x893);
  if (iVar1 != 0) {
    f_06062618(0x1a,0x35,5,0x23,0xd,8);
    f_06062CB4(0x1a,0x35,5,0x23,0xd,8);
  }
  iVar1 = x002_flag_test(0x894);
  if (iVar1 != 0) {
    f_06062618(0x1e,0x21,9,0x2a,10,3);
    f_06062CB4(0x1e,0x21,9,0x2a,10,3);
  }
  iVar1 = x002_flag_test(0x290);
  if (iVar1 == 0) {
    f_06062618(0x18,0x24,0xc,0x2f,3,3);
    iVar1 = f_06061424(0x2000);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  else {
    (*(volatile u16 *)0x06066C20) = 0x4210;
    (*(volatile u16 *)0x06066C22) = 0x4210;
    (*(volatile u16 *)0x06066C24) = 0x4210;
    (*(volatile u16 *)0x06066C26) = 0x4210;
  }
  iVar1 = 0;
  puVar2 = (undefined1 *)0x60b602b;
  do {
    *puVar2 = 0;
    iVar1 = iVar1 + 1;
    puVar2 = puVar2 + 0x80;
  } while (iVar1 < 0x40);
  return 0;
}

ORIG(0x0605F628) void f_0605F628(int param_1)
{
  int iVar1;
  dword a1;
  int a2;
  int a3;
  int unaff_r10;
  int in_pr;
  
  iVar1 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar1 + 0x99) = 1;
  *(undefined1 *)(iVar1 + 0x98) = 2;
  *(undefined1 *)(iVar1 + 0x9a) = 0xf0;
  a3 = 1;
  x012_ai_return_home_ex
            (((uint)*(byte *)(iVar1 + 0x7c) * 0x20 + 0x10) * 0x10000,-1,
             ((uint)*(byte *)(iVar1 + 0x7e) * 0x20 + 0x10) * 0x10000,1,in_pr,unaff_r10);
  x012_occ_clear();
  a2 = ((uint)*(byte *)(iVar1 + 0x7e) * 0x20 + 0x10) * 0x10000;
  x012_ai_strategy_item(param_1,((uint)*(byte *)(iVar1 + 0x7c) * 0x20 + 0x10) * 0x10000,a2,a3)
  ;
  FUN_06070480(param_1);
  s1st_sound_cmd(0x22f);
  a1 = 0x6066150;
  x012_path_dirs(param_1,0x6066150,a2,a3);
  x012_ai_return_home(param_1,a1,a2,a3);
  x012_cost_fill(0x10,a1,a2,a3);
  x003_msg_arg_set(param_1,1);
  x003_msg_window(0x97c,0xa0,0x90,1);
  return;
}

ORIG(0x0605F7A8) void f_0605F7A8(int param_1)
{
  int iVar1;
  short sVar2;
  
  sVar2 = (short)*(int *)(param_1 + 0x6c);
  iVar1 = s1st_cos((s16)((int)sVar2));
  *(int *)(param_1 + 0xc) = *(short *)(param_1 + 0x68) * 0x10000 + iVar1 * 8;
  iVar1 = s1st_sin((s16)((int)sVar2));
  *(int *)(param_1 + 0x14) = *(short *)(param_1 + 0x6a) * 0x10000 + iVar1 * 8;
  *(int *)(param_1 + 0x6c) = (int)(short)(sVar2 + 0x2d8);
  return;
}

ORIG(0x0605FFD0) void f_0605FFD0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  uint uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  int unaff_r13;
  int in_pr;
  
  uVar3 = 0x10;
  x002_cutscene_begin();
  x012_ai_strategy_magic(0x80,1,param_3,param_4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7777;
  s1st_sound_cmd(0x21f);
  iVar1 = 0x20;
  x005_camera_shake(0x20000,0x20);
  x012_cost_fill(0x40,iVar1,param_3,param_4);
  uVar5 = 0x10;
  s1st_sound_cmd(0x227);
  uVar4 = 0x10;
  uVar2 = 0;
  do {
    (*(volatile u32 *)0x06066C14) = (*(volatile u32 *)0x06066C14) + -0x40;
    (*(volatile u32 *)0x06066C44) = (*(volatile u32 *)0x06066C44) + -0x40;
    (*(volatile u32 *)0x06066C40) = (*(volatile u32 *)0x06066C40) + -0x40;
    if ((uVar2 & 3) == 0) {
      uVar3 = (ushort)(char)((char)uVar3 + -1);
    }
    if ((uVar2 & 0xf) == 0) {
      uVar5 = (ushort)(char)((char)uVar5 + -1);
    }
    if (uVar2 + ((int)uVar2 / 0x15 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -0x15 == 0) {
      uVar4 = (ushort)(char)((char)uVar4 + -1);
    }
    (*(volatile u16 *)0x06066C20) = uVar3 & 0x1f | (uVar4 & 0x1f) << 10 | (uVar5 & 0x1f) << 5;
    (*(volatile u16 *)0x06066C22) = (*(volatile u16 *)0x06066C20);
    (*(volatile u16 *)0x06066C24) = (*(volatile u16 *)0x06066C20);
    (*(volatile u16 *)0x06066C26) = (*(volatile u16 *)0x06066C20);
    x012_cost_fill(1,iVar1,param_3,param_4);
    uVar2 = uVar2 + 1;
  } while ((int)uVar2 < 0x40);
  iVar1 = f_06061424(0x2000);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x005_camera_shake(0,0);
  s1st_sound_cmd(0x220);
  x002_cutscene_end();
  return;
}

ORIG(0x06061658) undefined4 f_06061658(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5)
{
  u32 pipe_frame[50];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  undefined1 uVar2;
  uint uVar3;
  
  (*(int *)((u8 *)pipe_frame + 0x98)) = param_3;
  if (param_1 == 0x20) {
    iVar1 = x002_get_unit_record(0x20);
    iVar1 = x002_get_unit_record((u8)((uint)*(byte *)(iVar1 + 0x47)));
    if (*(short *)(iVar1 + 0x82) < 1) {
      iVar1 = x002_get_unit_record(0x20);
      uVar2 = f_06062EDC();
      *(undefined1 *)(iVar1 + 0x47) = uVar2;
    }
  }
  if (param_1 != 0x80) {
    return 0;
  }
  x002_get_unit_record(0x80);
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  iVar1 = x002_get_unit_record(0x80);
  uVar3 = (uint)*(byte *)(iVar1 + 2);
  if (-1 < (int)uVar3) {
    if (uVar3 < 2) {
      iVar1 = x012_AI(8,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x94)),0,0);
      if ((short)iVar1 == 1) {
        if (((short *)((u8 *)pipe_frame + 0x94))[0] == 1) {
          *param_4 = 1;
          param_4[1] = 0x38;
          param_4[2] = 1;
          param_4[3] = 1;
          param_4[4] = ((short *)((u8 *)pipe_frame + 0x0))[0];
          param_4[5] = 0xffff;
          uVar3 = uVar3 + 1 & 0xff;
        }
        else {
          if (((short *)((u8 *)pipe_frame + 0x94))[0] < 2) {
            return 0;
          }
          *param_4 = 1;
          param_4[1] = 0x38;
          param_4[2] = 1;
          param_4[3] = 1;
          iVar1 = s1st_rand_n((int)((short *)((u8 *)pipe_frame + 0x94))[0]);
          param_4[4] = ((short *)((u8 *)pipe_frame + 0x0))[iVar1];
          param_4[5] = 0xffff;
          uVar3 = uVar3 + 1 & 0xff;
        }
        goto LAB_06061862;
      }
    }
    else {
      if (uVar3 != 2) {
        return 0;
      }
      (*(short * *)((u8 *)pipe_frame + 0x9C)) = ((short *)((u8 *)pipe_frame + 0x94));
      iVar1 = x012_AI(8,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)(*(short * *)((u8 *)pipe_frame + 0x9C)),0,0);
      if ((short)iVar1 == 1) {
        if (*(*(short * *)((u8 *)pipe_frame + 0x9C)) == 1) {
          *param_4 = 1;
          param_4[1] = 0x39;
          param_4[2] = 1;
        }
        else {
          if (*(*(short * *)((u8 *)pipe_frame + 0x9C)) < 2) {
            return 0;
          }
          *param_4 = 1;
          param_4[1] = 0x39;
          param_4[2] = 1;
          iVar1 = s1st_rand_n((int)*(*(short * *)((u8 *)pipe_frame + 0x9C)));
          ((short *)((u8 *)pipe_frame + 0x0))[0] = ((short *)((u8 *)pipe_frame + 0x0))[iVar1];
        }
        iVar1 = x012_list_spell_targets((int)((short *)((u8 *)pipe_frame + 0x0))[0],0x39,1,(int)(param_4 + 4),(*(int *)((u8 *)pipe_frame + 0x98)));
        param_4[3] = (short)iVar1;
        uVar3 = 3;
LAB_06061862:
        uVar2 = (undefined1)uVar3;
        if (2 < uVar3) {
          uVar2 = 0;
        }
        iVar1 = x002_get_unit_record(0x80);
        *(undefined1 *)(iVar1 + 2) = uVar2;
        return 1;
      }
    }
  }
  return 0;
}

ORIG(0x060618A8) undefined4 f_060618A8(short param_1)
{
  short sVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int a0;
  
  a0 = (int)param_1;
  iVar3 = x002_get_unit_record((s16)(a0));
  if (0x7f < *(byte *)(iVar3 + 0x98)) {
    iVar3 = 0;
    sVar1 = (*(volatile s16 *)0x060657A4);
    while (sVar1 != -1) {
      if (*(short *)(iVar3 * 2 + 0x60657a4) == a0) {
        iVar4 = x002_flag_test(0x211);
        if (iVar4 != 0) {
          return 1;
        }
        iVar4 = x002_flag_test(0x892);
        if (iVar4 != 0) {
          return 1;
        }
      }
      iVar3 = (int)(short)((short)iVar3 + 1);
      sVar1 = *(short *)(iVar3 * 2 + 0x60657a4);
    }
    iVar3 = 0;
    sVar1 = (*(volatile s16 *)0x060657AA);
    while (sVar1 != -1) {
      if (*(short *)(iVar3 * 2 + 0x60657aa) == a0) {
        iVar4 = x002_flag_test(0x893);
        if (iVar4 != 0) {
          return 1;
        }
        iVar4 = x002_flag_test(0x216);
        if (iVar4 != 0) {
          return 1;
        }
      }
      iVar3 = (int)(short)((short)iVar3 + 1);
      sVar1 = *(short *)(iVar3 * 2 + 0x60657aa);
    }
    iVar3 = 0;
    sVar1 = (*(volatile s16 *)0x060657B2);
    while (sVar1 != -1) {
      if (*(short *)(iVar3 * 2 + 0x60657b2) == a0) {
        iVar4 = x002_flag_test(0x217);
        bVar2 = iVar4 == 0;
        if (!bVar2) {
          return 1;
        }
        iVar4 = 0x84;
        do {
          iVar5 = x002_get_unit_record(iVar4);
          if ((*(byte *)(iVar5 + 0x98) < 0x80) && (0 < *(short *)(iVar5 + 0x82))) {
            bVar2 = false;
          }
          iVar4 = (int)(short)((short)iVar4 + 1);
        } while (iVar4 < 0x91);
        if (bVar2) {
          return 1;
        }
      }
      iVar3 = (int)(short)((short)iVar3 + 1);
      sVar1 = *(short *)(iVar3 * 2 + 0x60657b2);
    }
  }
  return 0;
}

ORIG(0x06061A14) undefined4 f_06061A14(void)
{
  x002_flag_clear(0x139);
  x002_flag_clear(0x135);
  x002_flag_set(0x13a);
  return 1;
}

ORIG(0x06061A44) undefined4 f_06061A44(void)
{
  int iVar1;
  undefined1 uVar2;
  
  iVar1 = x002_get_unit_record(0x80);
  *(undefined1 *)(iVar1 + 0x45) = 0x20;
  f_06062388();
  iVar1 = x002_get_unit_record(0x20);
  uVar2 = f_06062EDC();
  *(undefined1 *)(iVar1 + 0x47) = uVar2;
  iVar1 = x002_get_unit_record(0x1b);
  *(undefined1 *)(iVar1 + 0x96) = 0;
  return 1;
}

ORIG(0x06061AD8) undefined4 f_06061AD8(void)
{
  x012_region_triggers_round();
  return 0xffffffff;
}

ORIG(0x06061AEC) undefined1 f_06061AEC(undefined2 *param_1,int param_2,int param_3)
{
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  
  iVar4 = x002_get_unit_record(0x1b);
  if ((((0x7f < *(byte *)(iVar4 + 0x98)) &&
       (iVar4 = x002_get_unit_record(0x89), *(byte *)(iVar4 + 0x98) < 0x80)) &&
      (iVar4 = x002_get_unit_record(0x8a), *(byte *)(iVar4 + 0x98) < 0x80)) &&
     ((iVar4 = x002_get_unit_record(0x8b), *(byte *)(iVar4 + 0x98) < 0x80 &&
      (iVar4 = x002_get_unit_record(0x8c), *(byte *)(iVar4 + 0x98) < 0x80)))) {
    iVar4 = x002_get_unit_record(0x89);
    sVar1 = *(short *)(iVar4 + 0x82);
    iVar4 = x002_get_unit_record(0x8a);
    sVar2 = *(short *)(iVar4 + 0x82);
    iVar4 = x002_get_unit_record(0x8b);
    sVar3 = *(short *)(iVar4 + 0x82);
    iVar4 = x002_get_unit_record(0x8c);
    if (((sVar1 < 1) && ((sVar2 < 1 && (sVar3 < 1)))) && (*(short *)(iVar4 + 0x82) < 1)) {
      iVar4 = x012_unit_place(0x1b,param_2,param_3,1);
      if ((short)iVar4 == 1) {
        *param_1 = 0x1b;
        param_1[1] = 0xffff;
        return 1;
      }
      return 0;
    }
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605F1DC(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_06061A9C(word param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);

ORIG(0x0605F1DC) undefined4 f_0605F1DC(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x290);
  if (iVar1 == 0) {
    iVar1 = x002_force_nibble_get(0x6c);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x9bd;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9be;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9bf;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x06061A9C) int f_06061A9C(word param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7)
{
  u32 pipe_frame[4];   /* the stack locals at Ghidra's offsets */
  int iVar1;

  
  if (param_1 == 0x80) {
    ((short *)((u8 *)pipe_frame + 0x0))[0] = 0;
    x012_AI(8,param_7,(int)((short *)((u8 *)pipe_frame + 0x0)),0,0);
    iVar1 = (int)((short *)((u8 *)pipe_frame + 0x0))[0];
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_0605FAC8 ((s32 (*)())FN(0x0605FAC8))
#define f_060633A8 ((s32 (*)())FN(0x060633A8))
void f_0605E66C(int param_1);
undefined4 f_0605E830(void);
undefined4 f_0605E9E0(void);
void f_0605F384(void);
undefined4 f_0605F71C(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E66C) void f_0605E66C(int param_1)
{
  /* funcdiff: --stub 06070000=0,06062618=0,06062CB4=0 --nargs 06070000=1 */
  /* the cost_fill wait is answered and the two in-file cutscene helpers (wait loops) are stubbed, so the grid runs the whole sequence and compares their register arguments */
  word *pwVar1;
  int i;
  int sel = (s16)param_1;

  x002_cutscene_begin();
  if (sel == 1) {
    x012_ai_return_home_ex(0x1500000,-1,0x4700000,1);
    pwVar1 = (*(u16 *volatile *)0x0603CA80);
    *(*(u16 *volatile *)0x0603CA80) = 0xd000;
    *(dword *)(pwVar1 + 2) = 0xfd000000;
    x012_occ_clear();
    s1st_sound_cmd(0x241);
    x012_cost_fill(0x1e);
    i = 0;
    do {
      f_06062618(0x1a,(s16)(i + 0x27),5,(s16)(i + 0x17),0xd,1);
      x012_cost_fill(5);
      i++;
    } while (i < 0xe);
    f_06062CB4(0x1a,0x27,5,0x17,0xd,0xe);
  }
  else if (sel == 2) {
    x012_ai_return_home_ex(0x1500000,-1,0x2f00000,1);
    pwVar1 = (*(u16 *volatile *)0x0603CA80);
    *(*(u16 *volatile *)0x0603CA80) = 0xd000;
    *(dword *)(pwVar1 + 2) = 0xfd000000;
    x012_occ_clear();
    s1st_sound_cmd(0x241);
    x012_cost_fill(0x1e);
    i = 0;
    do {
      f_06062618(0x1a,(s16)(i + 0x35),5,(s16)(i + 0x23),0xd,1);
      x012_cost_fill(5);
      i++;
    } while (i < 8);
    f_06062CB4(0x1a,0x35,5,0x23,0xd,8);
  }
  else {
    x012_ai_return_home_ex(0x1500000,-1,0x2100000,1);
    pwVar1 = (*(u16 *volatile *)0x0603CA80);
    *(*(u16 *volatile *)0x0603CA80) = 0xd000;
    *(dword *)(pwVar1 + 2) = 0xfd000000;
    x012_occ_clear();
    s1st_sound_cmd(0x241);
    x012_cost_fill(0x1e);
    i = 0;
    do {
      f_06062618(0x1e,(s16)(i + 0x21),9,(s16)(i + 0x2a),10,1);
      x012_cost_fill(5);
      i++;
    } while (i < 3);
    f_06062CB4(0x1e,0x21,9,0x2a,10,3);
  }
  x012_cost_fill(0x14);
  x002_cutscene_end();
}

ORIG(0x0605E830) undefined4 f_0605E830(void)
{
  /* funcdiff: --stub 0605E66C=0,0605FFD0=0 */
  /* the two cutscene children (wait loops) are stubbed, so the grid runs to the end and compares their arguments */
  short sVar1;
  short sVar2;
  short sVar3;
  bool bVar4;
  bool bVar5;
  int iVar6;
  undefined4 uVar7;
  
  if (DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) != '\0') {
    if (((*(volatile s16 *)0x060214BA) & 0x40) != 0) {
      f_0605E66C(1);
      x002_flag_set(0x892);
    }
    if (((*(volatile s16 *)0x060214BA) & 0x20) != 0) {
      f_0605E66C(2);
      x002_flag_set(0x893);
    }
    if (((*(volatile s16 *)0x060214BA) & 0x10) != 0) {
      f_0605E66C(3);
      x002_flag_set(0x894);
    }
  }
  iVar6 = x002_get_unit_record(0x87);
  bVar4 = 0 < *(short *)(iVar6 + 0x82);
  iVar6 = x002_get_unit_record(0x88);
  bVar5 = 0 < *(short *)(iVar6 + 0x82);
  iVar6 = x002_get_unit_record(0x84);
  sVar1 = *(short *)(iVar6 + 0x82);
  iVar6 = x002_get_unit_record(0x85);
  sVar2 = *(short *)(iVar6 + 0x82);
  iVar6 = x002_get_unit_record(0x86);
  sVar3 = *(short *)(iVar6 + 0x82);
  iVar6 = x002_flag_test(0x211);
  if ((iVar6 != 0) && (iVar6 = x002_flag_test(0x892), iVar6 == 0)) {
    x002_flag_set(0x892);
    s1st_debug_print(0x605e818,10,0x14);
    f_0605E66C(1);
  }
  iVar6 = x002_flag_test(0x216);
  if (iVar6 != 0) {
    if (bVar5 || bVar4) goto LAB_0605e95a;
    iVar6 = x002_flag_test(0x893);
    if (iVar6 == 0) {
      x002_flag_set(0x893);
      s1st_debug_print(0x605e820,10,0x14);
      f_0605E66C(2);
    }
  }
  if (((!bVar5 && !bVar4) && (sVar3 < 1 && (sVar2 < 1 && sVar1 < 1))) &&
     (iVar6 = x002_flag_test(0x894), iVar6 == 0)) {
    x002_flag_set(0x894);
    s1st_debug_print(0x605e828,10,0x14);
    f_0605E66C(3);
  }
LAB_0605e95a:
  iVar6 = x002_get_unit_record(0x80);
  uVar7 = 0;
  if (*(short *)(iVar6 + 0x82) < 1) {
    iVar6 = x002_get_unit_record(0x80);
    uVar7 = 0;
    if (*(char *)(iVar6 + 0x99) != '\0') {
      ((s32 (*)())f_0605FFD0)();
      uVar7 = 1;
    }
  }
  return uVar7;
}

ORIG(0x0605E9E0) undefined4 f_0605E9E0(void)
{
  /* funcdiff: --stub 06070000=0,06062618=0,06062CB4=0 --nargs 06070000=1 */
  /* the cost_fill wait is answered and the two in-file cutscene helpers (wait loops) are stubbed, so the grid runs the whole sequence and compares their register arguments */
  int iVar1;
  int iVar2;
  int iVar3;
  u16 *pwVar;

  bank_s2_file_load(0x173,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  x012_range_from_cost(0x606449c,0x2d0000);
  x012_battle_deploy(0x606440c);
  f_06062618(0x2a,0,0,0,0x15,0x40);
  iVar1 = x012_unit_path_to(0x1b);
  *(undefined1 *)(iVar1 + 0x5d) = 0x15;
  iVar1 = x012_unit_path_to(0x1b);
  *(dword *)(iVar1 + 0x50) = 0x80000;
  iVar2 = x012_unit_path_to(0x1b);
  iVar3 = s1st_rand16();
  iVar1 = iVar3;
  if (iVar3 < 0) {
    iVar1 = iVar3 + 0x1f;
  }
  *(int *)(iVar2 + 0x48) = iVar3 + (iVar1 >> 5) * -0x20;
  (*(volatile u32 *)0x06023B04) = 0x9a9;
  x012_ai_return_home_ex(0x1900000,-1,0x1300000,0);
  pwVar = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x800;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar1 = f_06061424(0x2000);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x012_cost_fill(0xf);
  x006_invalidate_stream();
  x006_rebuild_blocks();
  x012_cost_fill(0x19);
  x012_unit_has_held_triggers(0x20, 2);
  x012_ai_return_home(0x20);
  x012_cost_fill(0x14);
  x012_e19(0x20, 0x80);
  x012_cost_fill(0xa);
  x012_unit_has_held_triggers(0x3d, 2);
  x012_ai_return_home(0x3d);
  x012_cost_fill(0xa);
  x012_e19(0x3d, 0x80);
  x012_cost_fill(0xa);
  x012_unit_set_trigger_mask(0x20, 0x3d);
  x012_cost_fill(0x14);
  x012_e36(0x20, 4);
  x012_unit_set_ai_mode(0x20);
  x012_cost_fill(0xa);
  x012_e19(0x20, 0x80);
  x012_cost_fill(0xa);
  x012_unit_set_trigger_mask(0x15, 0x1b);
  x012_cost_fill(0xa);
  x012_e19(0x15, 0x80);
  x012_cost_fill(0xa);
  x012_unit_has_held_triggers(0x1b, 2);
  x012_ai_return_home(0x1b);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x1b, 0x14);
  x012_cost_fill(0x14);
  x012_e19(0x1b, 0x80);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x14, 0x1b);
  x012_unit_set_trigger_mask(0x3d, 0x1b);
  x012_cost_fill(0x1e);
  x012_e36(0x14, 4);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0xa);
  x012_e19(0x14, 0x80);
  x012_cost_fill(0x14);
  x012_e36(0x1b, 3);
  x012_unit_set_ai_mode(0x1b);
  x012_cost_fill(0x1e);
  x012_e19(0x1b, 0x80);
  x012_cost_fill(0x14);
  x012_monster(0x14, 0x15);
  x012_cost_fill(0x1e);
  x012_unit_set_trigger_mask(0x14, 0x1b);
  x012_unit_set_trigger_mask(0x15, 0x1b);
  x012_cost_fill(0xa);
  x012_e36(0x14, 3);
  x012_e36(0x15, 3);
  x012_unit_set_ai_mode(0x15);
  x012_cost_fill(0x14);
  x012_e36(0x1b, 3);
  x012_unit_set_ai_mode(0x1b);
  x012_cost_fill(0x14);
  x012_e19(0x1b, 0x80);
  x012_cost_fill(0xa);
  x012_unit_has_held_triggers(0x3d, 2);
  x012_ai_return_home(0x3d);
  x012_cost_fill(0x1e);
  x012_unit_set_trigger_mask(0x3d, 0x14);
  x012_cost_fill(0xa);
  x012_e19(0x3d, 0x80);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x14, 0x3d);
  x012_cost_fill(0xa);
  x012_e36(0x14, 3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x14);
  x012_e36(0x1b, 2);
  x012_AI(0x1b, 0x1b00000, 0x1100000);
  x012_unit_slot_flags(0x1b);
  x012_e36(0x1b, 1);
  x012_unit_slot_param(0x1b, 0);
  x012_cost_fill(0x14);
  x012_e36(0x1b, 4);
  x012_unit_set_ai_mode(0x1b);
  x012_cost_fill(0xa);
  x012_unit_slot_param(0x14, -32768);
  x012_unit_slot_param(0x3d, -32768);
  x012_cost_fill(0x14);
  x012_e19(0x1b, 0x80);
  x012_cost_fill(0x14);
  x012_unit_has_held_triggers(0x15, 2);
  x012_ai_return_home(0x15);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x15, 0x1b);
  x012_cost_fill(0xa);
  x012_e19(0x15, 0x80);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x3d, 0x14);
  x012_cost_fill(0xa);
  x012_e19(0x3d, 0x80);
  x012_cost_fill(0x14);
  x012_monster(0x14, 0x3d);
  x012_cost_fill(0x14);
  x012_e36(0x14, 3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x1e);
  x012_unit_slot_param(0x14, -32768);
  x012_cost_fill(0x1e);
  x012_e19(0x14, 0x80);
  x012_cost_fill(0x14);
  x012_unit_has_held_triggers(0x1b, 2);
  x012_ai_return_home(0x1b);
  x012_cost_fill(0xa);
  x012_e19(0x1b, 0x80);
  x012_cost_fill(0x14);
  x012_unit_has_held_triggers(0x20, 2);
  x012_ai_return_home(0x20);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x3d, 0x1b);
  x012_e36(0x20, 2);
  x012_AI(0x20, 0x1d00000, 0x1900000);
  x012_unit_slot_flags(0x20);
  x012_e36(0x20, 1);
  x012_e36(0x20, 2);
  x012_AI(0x20, 0x1d00000, 0x1500000);
  x012_unit_slot_flags(0x20);
  x012_e36(0x20, 1);
  x012_unit_set_trigger_mask(0x20, 0x1b);
  x012_cost_fill(0x14);
  x012_e19(0x20, 0x80);
  x012_cost_fill(0x14);
  x012_e36(0x1b, 2);
  x012_AI(0x1b, 0x1d00000, 0x1100000);
  x012_unit_slot_flags(0x1b);
  x012_e36(0x1b, 1);
  x012_unit_set_trigger_mask(0x1b, 0x20);
  x012_e36(0x1b, 3);
  x012_unit_set_ai_mode(0x1b);
  x012_cost_fill(0xa);
  x012_e19(0x1b, 0x80);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x15, 0x1b);
  x012_e36(0x15, 3);
  x012_unit_set_ai_mode(0x15);
  x012_cost_fill(0xa);
  x012_unit_set_trigger_mask(0x15, 0x14);
  x012_cost_fill(0xa);
  x012_e19(0x15, 0x80);
  x012_cost_fill(0x14);
  x012_e36(0x14, 3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x14);
  x012_e36(0x3d, 2);
  x012_AI(0x3d, 0x1b00000, 0x1200000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d, 1);
  x012_e36(0x3d, 2);
  x012_AI(0x3d, 0x1900000, 0x1200000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d, 1);
  x012_unit_set_trigger_mask(0x3d, 0x14);
  x012_cost_fill(0x14);
  x012_e36(0x3d, 3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(0xa);
  x012_e19(0x3d, 0x80);
  x012_cost_fill(0x14);
  x012_e36(0x14, 3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x14);
  x012_e36(0x20, 2);
  x012_AI(0x20, 0x1b00000, 0x1400000);
  x012_unit_slot_flags(0x20);
  x012_e36(0x20, 1);
  x012_unit_slot_param(0x20, -16384);
  x012_cost_fill(0x14);
  x012_e19(0x20, 0x80);
  x012_cost_fill(0xa);
  x012_unit_set_trigger_mask(0x14, 0x20);
  x012_cost_fill(0x14);
  x012_e36(0x14, 3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x14);
  x012_unit_slot_param(0x14, -32768);
  x012_cost_fill(0xa);
  x012_unit_path_to_partial(0x15, 0x60000, 0x30000);
  x012_unit_path_to_partial(0x3d, 0x60000, 0x30000);
  x012_unit_path_to_partial(0x20, 0x60000, 0x30000);
  x012_unit_path_to_partial(0x1b, 0x60000, 0x30000);
  x012_e36(0x15, 2);
  x012_AI(0x15, 0x1900000, 0x1500000);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15, 1);
  x012_ai_strategy_item(0x15, 0x10000000, 0x10000000);
  x012_e36(0x3d, 2);
  x012_AI(0x3d, 0x1900000, 0x1500000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d, 1);
  x012_ai_strategy_item(0x3d, 0x10000000, 0x10000000);
  x012_e36(0x20, 2);
  x012_AI(0x20, 0x1900000, 0x1500000);
  x012_unit_slot_flags(0x20);
  x012_e36(0x20, 1);
  x012_ai_strategy_item(0x20, 0x10000000, 0x10000000);
  x012_e36(0x1b, 2);
  x012_AI(0x1b, 0x1900000, 0x1500000);
  x012_unit_slot_flags(0x1b);
  x012_e36(0x1b, 1);
  x012_ai_strategy_item(0x1b, 0x10000000, 0x10000000);
  x012_cost_fill(0x14);
  x012_e36(0x14, 2);
  x012_AI(0x14, 0x1900000, 0x900000);
  x012_cost_fill(0xa);
  x002_cutscene_end();
  x002_force_party_resize(0xc);
  x002_flag_set(0x891);
  f_06062428();
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x003_msg_window(0x9bc,0xa0,0x64,0x101);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  /* (18 Dec 2026, syc12) the Synchronology (the owner's SYC11 "A)"): no S2 "Chapter 3 End" card or jingle;
   * the summary above shows, and what the card leaves is done (scene.h SYNC_OWN_END_CARD: flag 0x119, the heal and the save offer) */
  if (bank_sync_on()) SYNC_OWN_END_CARD(); else f_060633A8(3,1);
  (*(volatile u16 *)0x060FFDA0) = 0x2024;
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  return 0;
}

ORIG(0x0605F384) void f_0605F384(void)
{
  /* funcdiff: --stub 06070000=0 --nargs 06070000=1 */
  /* the cost_fill wait of a wait-loop cutscene is answered, so the grid runs the whole sequence (one argument) */
  dword dVar1;
  int iVar2;

  int iVar3;
  int a1;


  
  s1st_debug_print(0x605f378,0xf,0x13);
  x002_cutscene_begin();
  x012_battle_tables_mask(0x60644ac);
  dVar1 = 0x10000000;
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  (*(volatile u32 *)0x06023B04) = 0x997;
  a1 = 0x80;
  iVar2 = a1;
  x012_e19(0x1b,0x80);
  x012_cost_fill(0x14);
  x012_e19(0x3d,0x80);
  iVar3 = 1;
  x012_ai_return_home_ex(0x1700000,-1,0x4900000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x012_occ_clear();
  x012_unit_path_to_partial(0x1b,0x60000,0x30000);
  x012_ai_strategy_item(0x1b,0x2700000,0x5900000);
  x012_e36(0x1b,2);
  dVar1 = 0x4900000;
  x012_AI(0x1b,0x1700000,0x4900000);
  x012_unit_slot_flags(0x1b);
  iVar2 = a1;
  x012_e19(0x14,0x80);
  x012_cost_fill(0xf);
  iVar2 = 0x14;
  x012_unit_set_trigger_mask(0x1b,0x14);
  x012_cost_fill(0x14);
  iVar2 = 3;
  x012_e36(0x1b,3);
  x012_unit_set_ai_mode(0x1b);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x1b,0x80);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x1b,3);
  x012_unit_set_ai_mode(0x1b);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x1b,0x80);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(0x14);
  iVar2 = 3;
  x012_e36(0x1b,3);
  x012_unit_set_ai_mode(0x1b);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x1b,0x80);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(0x14);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x1b, 0x2);
  x012_ai_return_home(0x1b);
  x012_cost_fill(0x14);
  iVar2 = -0x8000;
  x012_unit_slot_param(0x1b, -0x8000);
  x012_cost_fill(0x1e);
  dVar1 = 0x2500000;
  iVar3 = 1;
  iVar2 = -1;
  x012_ai_return_home_ex(0x1b00000,-1,0x2500000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  x012_occ_clear();
  x012_cost_fill(0x1e);
  iVar2 = a1;
  x012_e19(0x1b,0x80);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(0xf);
  iVar3 = 1;
  dVar1 = 0x4900000;
  iVar2 = -1;
  x012_ai_return_home_ex(0x1700000,-1,0x4900000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x012_occ_clear();
  x012_cost_fill(0x1e);
  iVar2 = 3;
  x012_e36(0x1b,3);
  x012_unit_set_ai_mode(0x1b);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x1b,0x80);
  x012_cost_fill(0x14);
  iVar2 = 0x14;
  x012_unit_set_trigger_mask(0x1b,0x14);
  x012_cost_fill(0x14);
  iVar2 = 3;
  x012_e36(0x1b,3);
  x012_unit_set_ai_mode(0x1b);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x1b,0x80);
  x012_cost_fill(0x14);
  iVar3 = 0x101;
  x012_map_terrain(0x1b,0x101);
  iVar2 = x002_get_unit_record(0x1b);
  *(undefined1 *)(iVar2 + 0x99) = 1;
  iVar2 = x002_get_unit_record(0x1b);
  *(undefined1 *)(iVar2 + 0x98) = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
  x012_cost_fill(0x14);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F71C) undefined4 f_0605F71C(int param_1,int param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 0605F384=0,0605FAC8=0,0605F628=0 */
  /* the two cutscene children (wait loops) and the helper are stubbed, so the grid compares the calls and returns */
  undefined4 uVar1;
  code *pcVar2;
  
  if (param_1 == 1) {
    ((s32 (*)())f_0605F384)(param_1,param_2,param_3,param_4);
    uVar1 = 1;
  }
  else {
    if (param_1 == 2) {
      x002_cutscene_begin();
      f_0605F628(0x87);
      f_0605F628(0x88);
      pcVar2 = (code *)0x602a33c;
    }
    else if (param_1 == 3) {
      x002_cutscene_begin();
      f_0605F628(0x84);
      f_0605F628(0x85);
      f_0605F628(0x86);
      pcVar2 = (code *)0x602a33c;
    }
    else {
      if (param_1 != 4) {
        return 0;
      }
      ((s32 (*)())f_0605FAC8)(param_1,param_2,param_3,param_4);
      return 2;
    }
    (*pcVar2)();
    uVar1 = 2;
  }
  return uVar1;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x06063324) void sc_card_stile_draw(void)
{
    s1st_05544(0x060669A8, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0606334C) void sc_card_end_draw(void)
{
    s1st_05544(0x060669C8, MEM32(0x06023A18) + 0xA0000);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define x007_unit_obj_slot ((s32 (*)())0x0605453C)
#undef f_0605FAC8
void f_0605F808(void);
void f_0605FAC8(void);

/* 17 Nov 2026: a cutscene task (added and removed with X022 in); the port read its 0x0607xxxx calls as X012's slots (retarget.py had no state for a task): they are S2's X022 slots, here S3's actor_get (28; S2 26), actor_set_pos (35; S2 33) and actor_run_script (30; S2 28), where S3's 26 is say_at, which loads a portrait and waits frames inside the task pass (docs/ENGINE_NOTES.md, the battle-77 draw-job queue overflow) */
ORIG(0x0605F808) void f_0605F808(void)
{
  /* funcdiff: --set 06066A00=00000020,06064570=00000000,060E0000=060E01000000,060E0100=00000010 --stub 06070150=0x060E0000,060701A4=0,06070168=0 --nargs 06070150=1,060701A4=3,06070168=2 (the draft passed with 06070138, 0607018C, 06070150: the port's old readings) */
  /* the grid's zero in the divisor word sends both versions into the library's divide-by-zero wait (the game sets it to 32, 64 or 16); the region-trigger lookup answers a valid record (table pointer, index 0, entry 0x10) so the body runs instead of the callee's search loop (apart at the step limit); AI and path_to stubbed, their arguments compared */
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  uint uVar7;
  int a2;
  int *a3;
  int a1;
  
  if ((*(volatile s32 *)0x06064570) < 1) {
    s1st_sound_cmd(0x278);
    iVar1 = s1st_rand16();
    iVar2 = s1st_rand16();
    iVar1 = iVar1 >> 4;
    iVar4 = (*(volatile u32 *)0x06066A00);
    a1 = (*(volatile u32 *)0x06066A00);
    iVar3 = s1st___sdivsi3(iVar1,(*(volatile u32 *)0x06066A00));
    iVar1 = iVar1 - iVar3 * iVar4;
    iVar2 = iVar2 >> 4;
    iVar4 = s1st___sdivsi3(iVar2,a1);
    iVar2 = iVar2 - iVar4 * a1;
    (*(volatile s32 *)0x06064570) = ((int)(iVar1 + iVar2 + (uint)((iVar1 + iVar2 & 0x80000000U) != 0)) >> 1) + 8;
    iVar4 = 0;
    do {
      piVar5 = (int *)x022_actor_get((int)*(short *)(iVar4 * 2 + 0x6064560));
      if (*(int *)(*piVar5 + *(short *)(piVar5 + 1) * 4) == 0x10) {
        a2 = (int)(*(volatile s16 *)0x06066A04) << 0x10;
        x022_actor_set_pos((int)*(short *)(iVar4 * 2 + 0x6064560),(int)(*(volatile s16 *)0x060669FC) << 0x10,a2);
        iVar2 = s1st_rand16();
        iVar3 = s1st_rand16();
        iVar2 = iVar2 >> 4;
        iVar1 = iVar2;
        if (iVar2 < 0) {
          iVar1 = iVar2 + 0x1f;
        }
        iVar3 = iVar3 >> 4;
        iVar6 = iVar3;
        if (iVar3 < 0) {
          iVar6 = iVar3 + 0x1f;
        }
        uVar7 = iVar3 + (iVar6 >> 5) * -0x20 + iVar2 + (iVar1 >> 5) * -0x20;
        piVar5[3] = piVar5[3] + (0x10 - ((int)(uVar7 + ((uVar7 & 0x80000000) != 0)) >> 1)) * 0x10000
        ;
        iVar2 = s1st_rand16();
        iVar3 = s1st_rand16();
        iVar2 = iVar2 >> 4;
        iVar1 = iVar2;
        if (iVar2 < 0) {
          iVar1 = iVar2 + 0x1f;
        }
        iVar3 = iVar3 >> 4;
        iVar6 = iVar3;
        if (iVar3 < 0) {
          iVar6 = iVar3 + 0x1f;
        }
        uVar7 = iVar3 + (iVar6 >> 5) * -0x20 + iVar2 + (iVar1 >> 5) * -0x20;
        iVar1 = piVar5[3];
        piVar5[5] = piVar5[5] + (0x10 - ((int)(uVar7 + ((uVar7 & 0x80000000) != 0)) >> 1)) * 0x10000
        ;
        if (iVar1 < 0) {
          iVar1 = iVar1 + 0xffff;
        }
        *(short *)(piVar5 + 0x1a) = (short)((uint)iVar1 >> 0x10);
        iVar1 = piVar5[5];
        if (iVar1 < 0) {
          iVar1 = iVar1 + 0xffff;
        }
        *(short *)((int)piVar5 + 0x6a) = (short)((uint)iVar1 >> 0x10);
        iVar2 = s1st_rand16();
        iVar3 = s1st_rand16();
        a3 = piVar5 + 0x1b;
        iVar2 = iVar2 >> 4;
        iVar1 = iVar2;
        if (iVar2 < 0) {
          iVar1 = iVar2 + 7;
        }
        iVar3 = iVar3 >> 4;
        iVar6 = iVar3;
        if (iVar3 < 0) {
          iVar6 = iVar3 + 7;
        }
        uVar7 = iVar3 + (iVar6 >> 3) * -8 + iVar2 + (iVar1 >> 3) * -8;
        *a3 = ((int)(uVar7 + ((uVar7 & 0x80000000) != 0)) >> 1) * 0x2000;
        piVar5[4] = 0x200000;
        iVar1 = s1st_rand16();
        iVar2 = s1st_rand16();
        iVar2 = iVar2 + iVar1;
        if (iVar2 < 0) {
          iVar2 = iVar2 + 7;
        }
        iVar1 = (iVar2 >> 3) + 0x4ccc;
        piVar5[7] = iVar1;
        piVar5[8] = iVar1;
        x022_actor_run_script((int)*(short *)(iVar4 * 2 + 0x6064560),0x60644dc);
        return;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 6);
  }
  else {
    (*(volatile s32 *)0x06064570) = (*(volatile s32 *)0x06064570) + -1;
  }
  return;
}

ORIG(0x0605FAC8) void f_0605FAC8(void)
{
  /* funcdiff: --stub 06070000=0,06062618=0,0607006C=0,06070150=0x060E0000,060701B0=0,0607027C=0,060702B8=0,06070288=0,060702AC=0,060700E4=0,060702A0=0,060701A4=0,06070480=0,06070354=0,06070168=0,06070180=0 --nargs 06070000=1,0607006C=1,06070150=1,060701B0=2,0607027C=4,060702B8=2,06070288=0,060702AC=0,060700E4=2,060702A0=4,060701A4=3,06070480=1,06070354=3,06070168=2,06070180=1 */
  /* the cost_fill wait and the in-file cutscene helper (wait loops) are answered, and the battle library exports the cutscene calls are stubbed (unit_path_to answers a scratch address), so the grid runs the whole sequence and each call's arguments are compared */
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  dword dVar4;
  dword dVar5;
  int iVar6;
  ushort uVar7;
  int a0;
  ushort uVar8;
  ushort uVar9;
  uint uVar10;
  int iVar11;


  
  iVar1 = x002_flag_test(0x290);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    s1st_sound_cmd(0xf0);
    iVar1 = x007_unit_obj(0x3d);
    if (iVar1 != 0) {
      iVar1 = x012_unit_path_to(0x3d);
      x005_obj_free(iVar1);
      puVar2 = (undefined4 *)x007_unit_obj_slot(0x3d);
      *puVar2 = 0;
    }
    iVar1 = 0;
    x012_battle_tables_mask(0x6064574);
    do {
      iVar6 = iVar1 + 0x3d;
      iVar3 = x012_unit_path_to(iVar6);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
      iVar3 = x012_unit_path_to(iVar6);
      *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
      x012_e36(iVar6,1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 6);
    (*(volatile u32 *)0x06066A00) = 0x40;
    (*(volatile u16 *)0x060669FC) = 0x1b0;
    iVar1 = 0x100;
    (*(volatile u16 *)0x06066A04) = 0x1f0;
    s1st_task_add(FN(0x0605F808),0x100);
    x012_cost_fill(0x3c);
    (*(volatile u32 *)0x06066A00) = 0x20;
    x012_cost_fill(0x1e);
    dVar5 = 0x2100000;
    iVar3 = 1;
    x012_ai_return_home_ex(0x1b00000,-1,0x2100000,1);
    dVar4 = 0xa80000;
    iVar1 = 0x40;
    x012_cell_taken(0xa80000,0x40);
    x012_occ_clear();
    x012_unit_is_boss();
    x012_cost_fill(0x20);
    (*(volatile u32 *)0x06023B04) = 0x9a5;
    x012_e19(0x14,0x80);
    iVar1 = (*(volatile u32 *)0x0603CA80);
    iVar6 = 0;
    iVar3 = 0x40;
    *(undefined4 *)((*(volatile u32 *)0x0603CA80) + 0x10) = 0x20;
    *(dword *)(iVar1 + 4) = 0xfe800000;
    iVar1 = 0;
    x012_occ_get(0xa0000,0,0x40,0);
    (*(volatile u32 *)0x06066A00) = 0x10;
    x012_cost_fill(0x40);
    s1st_sound_cmd(5);
    s1st_sound_cmd(0x21f);
    iVar1 = 0x20;
    x005_camera_shake(0x20000,0x20);
    x012_cost_fill(0x40);
    uVar9 = 0;
    iVar1 = f_06061424(0x2000);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar1 + 0x99) = 1;
    *(undefined1 *)(iVar1 + 0x98) = 2;
    *(undefined1 *)(iVar1 + 0x9a) = 0xf7;
    iVar3 = ((uint)*(byte *)(iVar1 + 0x7e) * 0x20 + 0x10) * 0x10000;
    iVar1 = ((uint)*(byte *)(iVar1 + 0x7c) * 0x20 + 0x10) * 0x10000;
    x012_ai_strategy_item(0x80,iVar1,iVar3);
    FUN_06070480(0x80);
    (*(volatile u32 *)0x06066C14) = 0x9ea;
    (*(volatile u32 *)0x06066C44) = 0x3ea;
    (*(volatile u32 *)0x06066C40) = 0x9ea;
    uVar8 = 0xc;
    uVar7 = 0x13;
    uVar10 = 0;
    do {
      (*(volatile u32 *)0x06066C14) = (*(volatile u32 *)0x06066C14) + 0x20;
      (*(volatile u32 *)0x06066C44) = (*(volatile u32 *)0x06066C44) + 0x20;
      (*(volatile u32 *)0x06066C40) = (*(volatile u32 *)0x06066C40) + 0x20;
      if ((uVar10 & 3) == 0) {
        uVar9 = (ushort)(char)((char)uVar9 + '\x01');
      }
      if ((uVar10 & 0xf) == 0) {
        uVar8 = (ushort)(char)((char)uVar8 + '\x01');
      }
      if ((int)uVar10 % 0x15 == 0) {
        uVar7 = (ushort)(char)((char)uVar7 + -1);
      }
      (*(volatile u16 *)0x06066C20) = uVar9 & 0x1f | (uVar7 & 0x1f) << 10 | (uVar8 & 0x1f) << 5;
      (*(volatile u16 *)0x06066C22) = (*(volatile u16 *)0x06066C20);
      (*(volatile u16 *)0x06066C24) = (*(volatile u16 *)0x06066C20);
      (*(volatile u16 *)0x06066C26) = (*(volatile u16 *)0x06066C20);
      x012_cost_fill(1);
      uVar10 = uVar10 + 1;
    } while ((int)uVar10 < 0x40);
    iVar3 = 0;
    s1st_sound_cmd(0x241);
    iVar1 = 0x2f;
    f_06062618(0x1b,0x24,0xc,0x2f,3,3);
    s1st_task_remove(FN(0x0605F808));
    do {
      dVar4 = 0x10000000;
      dVar5 = 0x10000000;
      x012_ai_strategy_item(iVar3 + 0x3d,0x10000000,0x10000000);
      iVar6 = x012_unit_path_to(iVar3 + 0x3d);
      *(undefined4 *)(iVar6 + 0x70) = 0;
      iVar3 = iVar3 + 1;
    } while (iVar3 < 6);
    iVar11 = 0;
    s1st_sound_cmd(0xf0);
    x005_camera_shake(0,0);
    s1st_sound_cmd(0x220);
    iVar6 = 0;
    x012_occ_get(0xfff60000,0x240000, 0x80, 0x0);
    iVar3 = 0xdc;
    iVar1 = iVar3;
    x012_unit_clear_status(0xdc, 0xdc, 0xdc);
    do {
      (*(volatile u32 *)0x06066C44) = (*(volatile u32 *)0x06066C44) + 0x20;
      x012_cost_fill(1);
      iVar11 = iVar11 + 1;
    } while (iVar11 < 0x30);
    iVar11 = 0;
    iVar3 = (*(volatile u32 *)0x06023AF4);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfe000000;
    x012_cost_fill(0x1e);
    x002_play_scene_music();
    iVar3 = 0x3c;
    x012_e19(0x3c,0x80);
    x012_unit_is_boss();
    do {
      a0 = iVar11 + 0x81;
      iVar1 = x002_get_unit_record(a0);
      *(undefined1 *)(iVar1 + 0x99) = 1;
      *(undefined1 *)(iVar1 + 0x98) = 2;
      *(undefined1 *)(iVar1 + 0x9a) = 0xf0;
      iVar6 = 1;
      x012_ai_return_home_ex
                (((uint)*(byte *)(iVar1 + 0x7c) * 0x20 + 0x10) * 0x10000,-1,
                 ((uint)*(byte *)(iVar1 + 0x7e) * 0x20 + 0x10) * 0x10000,1);
      iVar11 = iVar11 + 1;
      x012_occ_clear();
      iVar3 = ((uint)*(byte *)(iVar1 + 0x7e) * 0x20 + 0x10) * 0x10000;
      iVar1 = ((uint)*(byte *)(iVar1 + 0x7c) * 0x20 + 0x10) * 0x10000;
      x012_ai_strategy_item(a0,iVar1,iVar3);
      FUN_06070480(a0);
      iVar1 = x012_unit_path_to(a0);
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      s1st_sound_cmd(0x22f);
      dVar4 = 0x6066150;
      x012_path_dirs(a0,0x6066150);
      x012_ai_return_home(a0);
      x012_cost_fill(0x10);
    } while (iVar11 < 3);
    x012_e19(0x3c,0x80);
    x012_e19(0x1b,0x80);
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x290);
  }
  return;
}


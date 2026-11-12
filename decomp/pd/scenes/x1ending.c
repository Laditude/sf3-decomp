/* X1ENDING.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_9CF8 ((s32 (*)())FN1ST(0x06009CF8))
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_CD5C ((s32 (*)())FN1ST(0x0600CD5C))
#define s1st_CF84 ((s32 (*)())FN1ST(0x0600CF84))
#define s1st_D108 ((s32 (*)())FN1ST(0x0600D108))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_tex_free ((s32 (*)())FN1ST(0x060139F8))
#define x008_unit_obj_slot ((s32 (*)())0x0605453C)
#define f_0605EBEC ((s32 (*)())FN(0x0605EBEC))
#define f_0605ECD4 ((s32 (*)())FN(0x0605ECD4))
#define f_0605EF20 ((s32 (*)())FN(0x0605EF20))
void f_0605F0A4(void);
void f_0605F148(void);
undefined4 f_0605F188(void);
void f_0605F928(int param_1,int param_2,undefined4 param_3);
undefined4 f_0605FA08(int param_1);
void f_0605FADC(void);

ORIG(0x0605F0A4) void f_0605F0A4(void)
{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  int *piVar4;
  
  piVar4 = (int *)0x606341c;
  iVar1 = (*(volatile u32 *)0x0606341C) + -1;
  if ((*(volatile u32 *)0x0606341C) == 0) {
    (*(volatile s32 *)0x0606340C) = (*(volatile s32 *)0x0606340C) + 0x10000;
    s1st_A234((*(volatile u32 *)0x06063408),(*(volatile s32 *)0x0606340C));
    if (((*(volatile s32 *)0x0606340C) & 0xffff) != 0) {
      return;
    }
    uVar2 = (*(volatile s32 *)0x0606340C);
    if ((int)(*(volatile s32 *)0x0606340C) < 0) {
      uVar2 = (*(volatile s32 *)0x0606340C) + 0xffff;
    }
    puVar3 = (undefined4 *)(((int)(short)(uVar2 >> 0x10) + 0x14U & 0xff) * 0x200 + 0x25e60000);
    iVar1 = 0;
    do {
      *puVar3 = 0;
      iVar1 = iVar1 + 1;
      puVar3 = (undefined4 *)((uint)(puVar3 + 1) & 0x1ffff | 0x25e60000);
    } while (iVar1 < 0x80);
    if ((*(volatile u32 *)0x06063418) + 1 != 9) {
      (*(volatile u32 *)0x06063418) = (*(volatile u32 *)0x06063418) + 1;
      return;
    }
    (*(volatile u32 *)0x06063418) = 0;
    piVar4 = (int *)0x6063414;
    iVar1 = (*(volatile u32 *)0x06063414) + 1;
  }
  *piVar4 = iVar1;
  return;
}

ORIG(0x0605F148) void f_0605F148(void)
{
  if ((*(volatile u32 *)0x06063414) != 0) {
    (*(volatile u32 *)0x06063414) = (*(volatile u32 *)0x06063414) + -1;
    f_0605EF20((*(volatile u32 *)0x06063420),(*(volatile u32 *)0x06063420) * 9);
    (*(volatile u32 *)0x06063420) = (*(volatile u32 *)0x06063420) + 1;
  }
  return;
}

ORIG(0x0605F188) undefined4 f_0605F188(void)
{
  bool bVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  uint *puVar10;
  int *piVar11;
  undefined2 uVar12;
  
  bVar1 = true;
  x002_cutscene_begin();
  x002_flag_set(0x113);
  puVar10 = (uint *)0x6024340;
  iVar2 = x022_actor_get((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x100));
  x005_obj_free(iVar2);
  iVar2 = 0;
  puVar3 = (undefined4 *)x008_unit_obj_slot((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x100));
  *puVar3 = 0;
  iVar8 = 0;
  do {
    uVar7 = *puVar10 & 0xffff0000;
    if (((int)0x6043cff < (int)uVar7) && ((int)uVar7 < (int)0x6048d00)) {
      s1st_task_remove(*puVar10);
    }
    iVar8 = iVar8 + 1;
    puVar10 = puVar10 + 2;
  } while (0x13 >= iVar8);
  s1st_DEC0((uint)(0x13 < iVar8));
  s1st_DEC0(0x100000);
  s1st_09D0C(1,7);
  s1st_09D0C(5,0);
  s1st_CD5C(0);
  s1st_D108(1,0);
  s1st_A234(0,0);
  s1st_set_sys_byte(1,2);
  s1st_CF84(0x10,2,0x25e60000);
  s1st_9CF8(1,2);
  s1st_set_sys_byte(-5,4);
  s1st_set_sys_byte(-6,8);
  s1st_set_sys_byte(-3,0xc);
  s1st_set_sys_byte(-4,0x10);
  s1st_set_sys_byte(-1,0x14);
  s1st_set_sys_byte(-2,0x1c);
  iVar8 = 0;
  f_0605EBEC();
  do {
    f_0605ECD4(iVar8);
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x100);
  s1st_fade_in(0x73,0x1e);
  s1st_wait_frames(0x5a);
  puVar3 = (undefined4 *)0x6048d00;
  iVar8 = 0;
  do {
    *puVar3 = 0;
    iVar8 = iVar8 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar8 < 0x2e00);
  bank_pd_file_load_wait(0x1a9,0x6048d00);
  s1st_wait_frames(0x1e);
  (*(volatile u32 *)0x06064D7C) = 0;
  s1st_task_add(FN(0x0605F0A4),0);
  s1st_task_add(FN(0x0605F148),0x100);
  s1st_wait_frames(0x3c);
  iVar8 = 2;
  iVar4 = x022_camera_obj();
  *(undefined1 *)(iVar4 + 0x5d) = 0;
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_camera_move(0,0xff380000,0,0);
  iVar4 = (*(volatile s32 *)0x06061A54);
  (*(volatile u32 *)0x06064D90) = 0xffffffff;
  (*(volatile u32 *)0x06064D94) = 0xffffffff;
  (*(volatile u32 *)0x06064D98) = 0xffffffff;
  (*(volatile u32 *)0x06064D9C) = 0xffffffff;
  (*(volatile u32 *)0x06064DA0) = 0xffffffff;
  (*(volatile u32 *)0x06064DA4) = 0xffffffff;
  (*(volatile u32 *)0x06064DA8) = 0xffffffff;
  (*(volatile u32 *)0x06064DAC) = 0xffffffff;
  f_0605F928((*(volatile u32 *)0x06061A5C),(*(volatile u32 *)0x06061A60),0x280000);
  (*(volatile s32 *)0x06064D80) = 0;
  s1st_task_add(FN(0x0605FADC),0x100);
  (*(volatile u16 *)0x0606343C) = (undefined2)iVar4;
  (*(volatile u32 *)0x06063444) = 0xff740000;
  (*(volatile u32 *)0x06064D88) = s1st_vdp1_slot_find_free();
  (*(volatile s32 *)0x06064D78) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06064D88),0x10,0x10,2,0x60b0000,0);
  (*(volatile u16 *)0x06064D70) = 0x39ce;
  (*(volatile u16 *)0x06064D72) = 0x39ce;
  (*(volatile u16 *)0x06064D74) = 0x39ce;
  (*(volatile u16 *)0x06064D76) = 0x39ce;
  s1st_dma_copy((*(volatile s32 *)0x06064D78),0x6064d70,8);
  s1st_wait_frames(0xe);
  while ((*(volatile u32 *)0x06064D7C) == 0) {
    while ((*(volatile s32 *)0x06064D80) < 0xf) {
      s1st_wait_frames(1);
    }
    (*(volatile s32 *)0x06064D80) = 0;
    if (bVar1) {
      iVar9 = 0;
      x022_actors_add(0x606343c);
      *(int *)((*(volatile s32 *)0x06061A54) * 4 + 0x6064d90) = iVar4;
      do {
        if ((*(int *)(iVar9 * 4 + 0x6064d90) == iVar4) &&
           (iVar5 = x022_actor_get(iVar4), iVar5 != 0)) {
          iVar5 = x022_actor_get(iVar4);
          *(word *)(*(int *)(iVar5 + 0x58) + 4) = 0x42c;
          iVar6 = x022_actor_get(iVar4);
          iVar5 = (*(volatile s32 *)0x06064D78);
          if ((*(volatile s32 *)0x06064D78) < 0) {
            iVar5 = (*(volatile s32 *)0x06064D78) + 7;
          }
          *(short *)(*(int *)(iVar6 + 0x58) + 0x1c) = (short)(iVar5 >> 3);
        }
        iVar9 = iVar9 + 1;
      } while (iVar9 < 8);
    }
    bVar1 = false;
    iVar9 = x002_flag_test(0x300);
    if (iVar9 == 0) {
      iVar2 = iVar2 + 1;
    }
    s1st_debug_print(0x605f180,0x13,0xb);
    s1st_debug_print_dec(iVar2,0x13,0xc);
    s1st_wait_frames(1);
    iVar9 = 0;
    do {
      if ((*(int *)(iVar9 * 4 + 0x6064d90) == iVar4) && (iVar5 = x022_actor_get(iVar4), iVar5 != 0))
      {
        if ((*(volatile s32 *)0x06061A54) == 0) {
          x022_actor_run_script(iVar4,0x606346c);
        }
        if ((*(volatile s32 *)0x06061A54) == 1) {
          x022_actor_run_script(iVar4,0x606353c);
        }
        if ((*(volatile s32 *)0x06061A54) == 2) {
          x022_actor_run_script(iVar4,0x606346c);
        }
        if ((*(volatile s32 *)0x06061A54) == 3) {
          x022_actor_run_script(iVar4,0x606353c);
        }
        if ((*(volatile s32 *)0x06061A54) == 4) {
          x022_actor_run_script(iVar4,0x606346c);
        }
        if ((*(volatile s32 *)0x06061A54) == 5) {
          x022_actor_run_script(iVar4,0x606353c);
        }
        if ((*(volatile s32 *)0x06061A54) == 6) {
          x022_actor_run_script(iVar4,0x606346c);
        }
        if ((*(volatile s32 *)0x06061A54) == 7) {
          x022_actor_run_script(iVar4,0x606353c);
        }
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 < 8);
    iVar8 = iVar8 + 2;
    (*(volatile s32 *)0x06061A54) = (*(volatile s32 *)0x06061A54) + 1;
    if (7 < (*(volatile s32 *)0x06061A54)) {
      (*(volatile s32 *)0x06061A54) = 0;
    }
    piVar11 = (int *)(iVar8 * 4 + 0x6061a5c);
    if (*piVar11 == -1) {
      iVar2 = 0xaf0;
      x002_flag_set(0x300);
    }
    iVar4 = (*(volatile s32 *)0x06061A54);
    if (iVar2 < 0xaf0) {
      uVar12 = (undefined2)(*(volatile s32 *)0x06061A54);
      if ((*(volatile s32 *)0x06061A54) == 0) {
        f_0605F928(*piVar11,(&(*(volatile u32 *)0x06061A60))[iVar8],0x210000);
        (*(volatile u16 *)0x0606343C) = 0;
        (*(volatile u32 *)0x06063444) = 0xff740000;
      }
      if ((*(volatile s32 *)0x06061A54) == 1) {
        f_0605F928(*piVar11,(&(*(volatile u32 *)0x06061A60))[iVar8],0x220000);
        (*(volatile u32 *)0x06063444) = 0x8c0000;
        (*(volatile u16 *)0x0606343C) = uVar12;
      }
      if ((*(volatile s32 *)0x06061A54) == 2) {
        f_0605F928(*piVar11,(&(*(volatile u32 *)0x06061A60))[iVar8],0x230000);
        (*(volatile u32 *)0x06063444) = 0xff740000;
        (*(volatile u16 *)0x0606343C) = uVar12;
      }
      if ((*(volatile s32 *)0x06061A54) == 3) {
        f_0605F928(*piVar11,(&(*(volatile u32 *)0x06061A60))[iVar8],0x240000);
        (*(volatile u32 *)0x06063444) = 0x8c0000;
        (*(volatile u16 *)0x0606343C) = uVar12;
      }
      if ((*(volatile s32 *)0x06061A54) == 4) {
        f_0605F928(*piVar11,(&(*(volatile u32 *)0x06061A60))[iVar8],0x250000);
        (*(volatile u32 *)0x06063444) = 0xff740000;
        (*(volatile u16 *)0x0606343C) = uVar12;
      }
      if ((*(volatile s32 *)0x06061A54) == 5) {
        f_0605F928(*piVar11,(&(*(volatile u32 *)0x06061A60))[iVar8],0x260000);
        (*(volatile u32 *)0x06063444) = 0x8c0000;
        (*(volatile u16 *)0x0606343C) = uVar12;
      }
      if ((*(volatile s32 *)0x06061A54) == 6) {
        f_0605F928(*piVar11,(&(*(volatile u32 *)0x06061A60))[iVar8],0x270000);
        (*(volatile u32 *)0x06063444) = 0xff740000;
        (*(volatile u16 *)0x0606343C) = uVar12;
      }
      if ((*(volatile s32 *)0x06061A54) == 7) {
        f_0605F928(*piVar11,(&(*(volatile u32 *)0x06061A60))[iVar8],0x280000);
        (*(volatile u32 *)0x06063444) = 0x8c0000;
        (*(volatile u16 *)0x0606343C) = uVar12;
      }
      bVar1 = true;
    }
    iVar9 = 0;
    do {
      piVar11 = (int *)(iVar9 * 4 + 0x6064d90);
      if (((*piVar11 != -1) && (iVar5 = x022_actor_get(*piVar11), iVar5 != 0)) &&
         (iVar5 = x022_actor_get(*piVar11), *(short *)(iVar5 + 0x68) != 0)) {
        iVar5 = x022_actor_get(*piVar11);
        x005_obj_free(iVar5);
        puVar3 = (undefined4 *)x008_unit_obj_slot(*piVar11);
        *puVar3 = 0;
        *piVar11 = -1;
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 < 8);
  }
  s1st_wait_frames(0x3c);
  s1st_tex_free((*(volatile u32 *)0x06064D88));
  s1st_task_remove(FN(0x0605FADC));
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0);
  iVar2 = 0;
  do {
    s1st_wait_frames(1);
    iVar8 = (*(volatile u32 *)0x0602A054);
    iVar2 = iVar2 + 1;
    if (((*(volatile s16 *)0x060214AC) & 0x800) != 0) break;
  } while (iVar2 < 0xd2);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x1b;
  *(undefined2 *)(iVar8 + 0x12) = 1;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  s1st_fade_in(0x73,1);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  s1st_09D0C(1,0);
  bank_pd_file_load(0x192,0x6080000);
  bank_pd_file_load(0x196,0x6088000);
  bank_pd_file_load_wait(0x1a4,bank_pd_x039_base);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F928) void f_0605F928(int param_1,int param_2,undefined4 param_3)
{
  ushort uVar1;
  int iVar2;
  short *psVar3;
  uint a0;
  
  psVar3 = (short *)0x6060d34;
  iVar2 = 0;
  do {
    iVar2 = iVar2 + 1;
    if (*psVar3 == param_1) break;
    psVar3 = psVar3 + 0xe;
  } while (iVar2 < 0x3c);
  uVar1 = psVar3[param_2 * 2 + 2];
  a0 = (uint)(ushort)psVar3[param_2 * 2 + 3] << 4;
  if (0xffff < a0) {
    s1st_sound_cmd(0x246);
    s1st_debug_print(0x605f918,0x13,0x13);
    s1st_debug_print_dec(param_1,0x13,0x14);
    s1st_debug_print_hex((uint)uVar1 << 0xb,0x13,0x15);
    s1st_debug_print_hex(a0,0x13,0x16);
    s1st_wait_frames(0x5a);
  }
  bank_pd_file_load_cb((int)psVar3[1],param_3,(uint)uVar1 << 0xb,a0,FN(0x0605F8FC),param_3);
  s1st_load_wait();
  return;
}

ORIG(0x0605FA08) undefined4 f_0605FA08(int param_1)
{
  int a0;
  int a0_00;
  int a0_01;
  ushort *puVar1;
  ushort *puVar2;
  short *psVar3;
  
  a0_00 = 0;
  a0_01 = 0;
  psVar3 = &(*(volatile s16 *)0x060613C6);
  puVar2 = &(*(volatile u16 *)0x060613DA);
  puVar1 = &(*(volatile u16 *)0x060613D8);
  do {
    if (a0_01 != 0x29) {
      a0 = (uint)*puVar2 * 0x10;
      a0_00 = a0_00 + a0;
      if ((int)0x7ffff < a0_00) {
        (*(volatile u8 *)0x06061A58) = 0xff;
        return 0xffffffff;
      }
      bank_pd_file_load_cb((int)*psVar3,param_1,(uint)*puVar1 * 0x800,a0,FN(0x0605F8FC),param_1);
      param_1 = param_1 + a0;
      s1st_debug_print_dec(a0_01,0x13,0xe);
      s1st_debug_print_hex(a0,0x13,0xf);
      s1st_debug_print_dec(a0_00,0x13,0x10);
      s1st_debug_print_hex(a0_00,0x13,0x11);
    }
    a0_01 = a0_01 + 1;
    psVar3 = psVar3 + 0xe;
    puVar2 = puVar2 + 0xe;
    puVar1 = puVar1 + 0xe;
  } while (a0_01 < 0x3c);
  (*(volatile u8 *)0x06061A58) = 1;
  return 0;
}

ORIG(0x0605FADC) void f_0605FADC(void)
{
  (*(volatile u32 *)0x06064D80) = (*(volatile u32 *)0x06064D80) + 1;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F8FC(undefined2 *param_1);

ORIG(0x0605F8FC) void f_0605F8FC(undefined2 *param_1)
{
  /* funcdiff: --args 0x060E0000,0,0,0;0x060E0100,1,0,0 */  /* the grid's junk argument points into the file's own code; a pointer to scratch memory instead (same in both) */
  *param_1 = (short)(*(volatile u32 *)0x06061A54);
  x005_sprite_register_sheet((int)param_1);
  asm volatile("");
  return;
}


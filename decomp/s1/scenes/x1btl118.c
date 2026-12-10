/* X1BTL118.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "map_header.h"   /* MAPHDR_S12: the header offsets the original code names, on the converted maps (wtr1) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define FUN_06070468 ((s32 (*)())0x06070468)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605E86C ((s32 (*)())FN(0x0605E86C))
#define f_0605EA98 ((s32 (*)())FN(0x0605EA98))
#define f_0605F1C8 ((s32 (*)())FN(0x0605F1C8))
#define f_0605FF78 ((s32 (*)())FN(0x0605FF78))
#define f_0605FFF8 ((s32 (*)())FN(0x0605FFF8))
#define f_060603A0 ((s32 (*)())FN(0x060603A0))
#define f_06060C48 ((s32 (*)())FN(0x06060C48))
undefined4 f_0605E4B0(void);
undefined4 f_0605E5D0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E624(void);
bool f_0605E660(void);
undefined4 f_0605E728(void);
undefined4 f_0605E7F4(void);
int f_0605EC80(void);
void f_0605F0EC(void);
undefined4 f_0605F234(void);
int f_0605F278(short param_1,int param_2,int param_3,int param_4,int param_5);
undefined1 f_0605F320(short param_1);
void f_0605F400(void);
undefined4 f_0605F4F8(void);
void f_060607E4(void);
void f_06060A90(void);

ORIG(0x0605E4B0) undefined4 f_0605E4B0(void)
{
  u32 pipe_frame[9];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 3;
  (*(undefined2 *)((u8 *)pipe_frame + 0xA)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = 0xffff;
  iVar1 = x002_flag_test(0x492);
  if (iVar1 == 0) {
    x007_map_reset();
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x022_cutscene_start(0x06060EBC);
    ((s32 (*)())f_0605E86C)();
    x002_flag_set(0x492);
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

ORIG(0x0605E5D0) undefined4 f_0605E5D0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  word wVar1;
  int iVar2;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x992;
  iVar2 = x002_promotion_tier(1);
  if (iVar2 == 0) {
    wVar1 = 0x801;
  }
  else {
    wVar1 = 0x83d;
  }
  x012_e19((int)(short)wVar1,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E624) undefined4 f_0605E624(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x489);
  if (iVar1 == 0) {
    x002_flag_clear(0x494);
  }
  return 0;
}

ORIG(0x0605E660) bool f_0605E660(void)
{
  int iVar1;
  
  s1st_debug_print(0x605e650,0,10);
  s1st_debug_print_dec
            ((int)*(short *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c),0,0xb);
  iVar1 = x002_flag_test(0x283);
  if ((iVar1 == 0) && (iVar1 = x002_get_unit_record(0x80), *(short *)(iVar1 + 0x82) < 1)) {
    x002_flag_set(0x489);
    x002_flag_set(0x283);
  }
  iVar1 = f_0605F234();
  if (iVar1 == 1) {
    x002_cutscene_begin();
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
  }
  return iVar1 == 1;
}

ORIG(0x0605E728) undefined4 f_0605E728(void)
{
  u32 pipe_frame[8];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0xA)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = 3;
  (*(undefined2 *)((u8 *)pipe_frame + 0xE)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = 0xffff;
  iVar1 = x002_flag_test(0x493);
  if (iVar1 == 0) {
    bank_s1_file_load(0x15c,0);
    s1st_fade_to_black(0x73,0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    FUN_06070468();
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x022_cutscene_start(0x06060F34);
    ((s32 (*)())f_0605EA98)();
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605E7F4) undefined4 f_0605E7F4(void)
{
  x002_flag_clear(0x489);
  return 0;
}

ORIG(0x0605EC80) int f_0605EC80(void)
{
  u32 pipe_frame[15];   /* the stack locals at Ghidra's offsets */
  undefined1 uVar1;
  word wVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  dword dVar7;
  int iVar8;
  undefined1 *a2;
  undefined1 *puVar9;
  dword dVar10;
  int iVar11;
  int iVar12;
  word *pwVar13;
  int iVar14;
  short *psVar15;
  
  iVar3 = x002_flag_test(0x494);
  if (iVar3 == 1) {
    iVar3 = 0;
  }
  else {
    iVar3 = 0;
    if ((*(volatile s16 *)0x060C8000) == 0x80) {
      iVar14 = 0;
      x002_cutscene_begin();
      iVar3 = 0;
      psVar15 = (short *)0x60c8000;
      do {
        iVar12 = (int)*psVar15;
        puVar9 = &(*(u8 *)((u8 *)pipe_frame + 0x2));
        if (iVar12 == -1) break;
        puVar9 = &(*(u8 *)((u8 *)pipe_frame + 0x0));
        a2 = &(*(u8 *)((u8 *)pipe_frame + 0x2));
        f_06060C48(iVar12,(int)puVar9,(int)a2);
        iVar4 = x012_unit_path_to(iVar12,(int)puVar9,(int)a2);
        *(undefined1 *)(iVar4 + 0x5c) = 0;
        puVar9 = (undefined1 *)(((short)(*(int *)((u8 *)pipe_frame + 0x0)) * 0x20 + 0x10) * 0x10000);
        x012_ai_strategy_item
                  (iVar12,((short)((uint)(*(int *)((u8 *)pipe_frame + 0x0)) >> 0x10) * 0x20 + 0x10) * 0x10000,
                   (int)puVar9);
        psVar15 = psVar15 + 1;
        iVar14 = iVar14 + 1;
        iVar3 = iVar3 + 1;
      } while (iVar14 < 0x20);
      if (iVar3 != 0) {
        (*(volatile u32 *)0x06063BF8) = 0x10000;
        s1st_task_add(FN(0x0605F0EC),0x100);
        s1st_sound_cmd(0x21f);
        iVar12 = 0x40;
        x005_camera_shake(0x10000,0x40);
        iVar14 = 0x20;
        x012_cost_fill(0x20,iVar12,(int)puVar9);
        iVar14 = x012_occ_build(iVar14,iVar12);
        *(undefined1 *)(iVar14 + 0x5d) = 0;
        iVar4 = 1;
        dVar10 = 0x4300000;
        x012_ai_return_home_ex(0x3f00000,0,0x4300000,1,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
        dVar7 = 0x480000;
        iVar12 = 0x30;
        x012_cell_taken(0x480000,0x30,dVar10,iVar4);
        x012_occ_clear();
        iVar14 = x012_occ_build(dVar7,iVar12);
        x012_cost_fill(0x20,iVar12,dVar10,iVar4,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
        *(undefined4 *)(iVar14 + 0x38) = 0x4000;
        *(dword *)(iVar14 + 0x34) = 0x10000;
        iVar11 = 1;
        dVar7 = 0x4300000;
        x012_ai_return_home_ex(0x3f00000,0x400000,0x4300000,1,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
        iVar4 = 0x40;
        x012_cell_taken(0xc00000,0x40,dVar7,iVar11);
        x012_occ_clear();
        x012_cost_fill(0x20,iVar4,dVar7,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
        *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfeaaaaab;
        x012_cost_fill(0x30,iVar4,dVar7,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
        s1st_sound_cmd(0x224);
        iVar12 = x012_unit_path_to(0x80,iVar4,dVar7,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
        if (iVar12 != 0) {
          uVar1 = *(undefined1 *)(iVar12 + 0x5d);
          uVar5 = *(undefined4 *)(iVar12 + 0x38);
          uVar6 = *(undefined4 *)(iVar12 + 0x34);
          *(undefined1 *)(iVar12 + 0x5d) = 0;
          *(dword *)(iVar12 + 0x10) = 0x400000;
          *(dword *)(iVar12 + 0x40) = 0x400000;
          *(word *)(iVar12 + 8) = 0x8000;
          iVar4 = x012_unit_path_to(0x80,iVar4,dVar7,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          *(undefined1 *)(iVar4 + 0x5c) = 1;
          iVar4 = (*(volatile u32 *)0x06063C18);
          f_0605F1C8(0x80,1,iVar4);
          x012_path_dirs(0x80,0x6060fac,iVar4,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          iVar8 = 0x40;
          x012_cell_taken(0xa00000,0x40,iVar4,iVar11);
          x012_cost_fill(8,iVar8,iVar4,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          *(dword *)(iVar14 + 0x38) = 0x8000;
          *(dword *)(iVar14 + 0x34) = 0x50000;
          x012_ai_return_home_ex(0x4300000,0xffd00000,0x3900000,1,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          dVar7 = 0xffe00000;
          iVar11 = 0;
          iVar4 = 0x40;
          x012_occ_get(0x80000,0xffe00000, 0x40, 0x0);
          x012_cost_fill(8,dVar7,iVar4,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfe000000;
          x012_ai_return_home(0x80,dVar7,iVar4,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)));
          x012_occ_clear();
          x012_cost_fill(0x40,dVar7,iVar4,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          iVar14 = 2;
          x012_unit_has_held_triggers(0x80, 0x2);
          s1st_sound_cmd(0x225);
          x012_cost_fill(0x40,iVar14,iVar4,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          x012_ai_return_home_ex(0x4300000,0xffb00000,0x3b00000,1,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          dVar7 = 0xfff80000;
          iVar4 = 0;
          iVar14 = 0x20;
          x012_occ_get(0x80000,0xfff80000, 0x20, 0x0);
          x012_cost_fill(0x18,dVar7,iVar14,iVar4,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          dVar10 = 0x6061088;
          dVar7 = dVar10;
          x012_path_dirs(0x81,0x6061088,iVar14,iVar4,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          iVar11 = x012_unit_path_to(0x81,dVar7,iVar14,iVar4,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          *(undefined1 *)(iVar11 + 0x5c) = 1;
          x012_cost_fill(0x18,dVar7,iVar14,iVar4,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          x012_path_dirs(0x82,0x6061088,iVar14,iVar4,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          iVar11 = x012_unit_path_to(0x82,dVar10,iVar14,iVar4,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          *(undefined1 *)(iVar11 + 0x5c) = 1;
          x012_cost_fill(0x18,dVar10,iVar14,iVar4,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          pwVar13 = (word *)0x60c8000;
          wVar2 = (*(volatile s16 *)0x060C8000);
          while (wVar2 != 0xffff) {
            if (0x82 < (short)wVar2) {
              dVar7 = 0x6062c24;
              x012_path_dirs((int)(short)wVar2,0x6062c24,iVar14,iVar4,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
              iVar11 = x012_unit_path_to((int)(short)*pwVar13,dVar7,iVar14,iVar4,(*(int *)((u8 *)pipe_frame + 0x0)),
                                         iVar3);
              *(undefined1 *)(iVar11 + 0x5c) = 1;
              x012_cost_fill(0x18,dVar7,iVar14,iVar4,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
            }
            pwVar13 = pwVar13 + 1;
            wVar2 = *pwVar13;
          }
          x012_ai_return_home_ex(0x4300000,0xffd00000,0x3900000,1,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          dVar7 = 0xfff80000;
          iVar11 = 0;
          iVar4 = 0x20;
          x012_occ_get(0xfff80000,0x80000, 0x20, 0x0);
          iVar8 = 0;
          x012_occ_clear();
          x012_unit_is_boss(dVar7);
          iVar14 = 0x40;
          x005_camera_shake(0,0x40);
          s1st_sound_cmd(0x220);
          x012_cost_fill(0x40,iVar14,iVar4,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          x012_cell_taken(0xf80000,0x40,iVar4,iVar11);
          dVar7 = 0x6061038;
          x012_path_dirs(0x80,0x6061038,iVar4,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          x012_cost_fill(0x10,dVar7,iVar4,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
          do {
            (*(volatile u32 *)0x06063BF8) = (*(volatile u32 *)0x06063BF8) - 0x400;
            x012_cost_fill(1,dVar7,iVar4,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
            iVar8 = iVar8 + 1;
            dVar7 = 0;
          } while (iVar8 < 0x40);
          iVar14 = (*(volatile u32 *)0x06063C18);
          f_0605F1C8(0x80,0,iVar14);
          x012_ai_return_home(0x80,dVar7,iVar14,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)));
          *(undefined1 *)(iVar12 + 0x5d) = uVar1;
          *(undefined4 *)(iVar12 + 0x38) = uVar5;
          *(undefined4 *)(iVar12 + 0x34) = uVar6;
          FUN_06070480(0x80);
          x012_cost_fill(0x20,dVar7,iVar14,iVar11,(*(int *)((u8 *)pipe_frame + 0x0)),iVar3);
        }
        s1st_task_remove(FN(0x0605F0EC));
        x002_flag_set(0x494);
      }
      x002_cutscene_end();
    }
  }
  return iVar3;
}

ORIG(0x0605F0EC) void f_0605F0EC(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  
  iVar1 = s1st_slMulFX(0x90000,(*(volatile u32 *)0x06063BF8));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = s1st_slMulFX(0x80000,0x10000 - (*(volatile u32 *)0x06063BF8));
  iVar3 = (*(volatile u32 *)0x06063BF8);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  iVar5 = (int)(short)((uint)iVar2 >> 0x10);
  iVar2 = s1st_cos((int)(*(volatile s16 *)0x06061100));
  iVar3 = s1st_slMulFX(iVar2,iVar3);
  iVar3 = s1st_slMulFX(iVar3,6);
  iVar2 = iVar3 + 0x8000;
  if (iVar2 < 0) {
    iVar2 = iVar3 + 0x17fff;
  }
  sVar4 = (short)((uint)iVar2 >> 0x10);
  (*(volatile s16 *)0x06061100) = (*(volatile s16 *)0x06061100) + 0x5b0;
  (*(volatile u16 *)0x06063C0C) =
       (ushort)((iVar5 + 8U & 0x1f) << 10) | (ushort)((iVar5 + sVar4 + 8 & 0x1fU) << 5) |
       (short)((uint)iVar1 >> 0x10) + sVar4 + 0x10 & 0x1fU;
  (*(volatile u16 *)0x06063C0E) = (*(volatile u16 *)0x06063C0C);
  (*(volatile u16 *)0x06063C10) = (*(volatile u16 *)0x06063C0C);
  (*(volatile u16 *)0x06063C12) = (*(volatile u16 *)0x06063C0C);
  return;
}

ORIG(0x0605F234) undefined4 f_0605F234(void)
{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = x002_get_unit_record(0);
  cVar1 = *(char *)(iVar2 + 0x7c);
  iVar2 = x002_get_unit_record(0);
  if ((3 < (byte)(cVar1 - 0x2aU)) || (uVar3 = 1, 1 < (byte)(*(char *)(iVar2 + 0x7e) - 0x16U))) {
    uVar3 = 0;
  }
  return uVar3;
}

ORIG(0x0605F278) int f_0605F278(short param_1,int param_2,int param_3,int param_4,int param_5)
{
  int iVar1;
  
  if (param_1 == 0x80) {
    iVar1 = x012_AI(0,0,0,0,0);
    if ((short)iVar1 == 0) {
      x012_ai_return_home_ex(0x80,param_2,param_3,param_4,param_5,2);
      return 1;
    }
    iVar1 = x002_get_unit_record(0x80);
    if (*(short *)(iVar1 + 0x82) != *(short *)(iVar1 + 0x10)) {
      iVar1 = x012_ai_strategy_magic(0x80,param_2,param_3,param_4,param_5,1);
      return (int)(short)iVar1;
    }
  }
  return 0;
}

ORIG(0x0605F320) undefined1 f_0605F320(short param_1)
{
  int iVar1;
  
  if (param_1 == 0x84) {
    iVar1 = x002_get_unit_record(0x84);
    if (*(byte *)(iVar1 + 0x98) < 0x80) {
      return 0;
    }
    iVar1 = x012_AI(0xb,0,0,0,0);
    if ((short)iVar1 == 0) {
      return 1;
    }
  }
  return 0;
}

ORIG(0x0605F400) void f_0605F400(void)
{
  word *pwVar1;
  int iVar2;
  
  (*(byte *volatile *)0x06063C1C) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06063C1C) & 2) == 0) {
    (*(volatile u32 *)0x06063C14) = 0x29210c;
    (*(volatile u16 *)0x06063C04) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06063C14) = 0x60a000c;
    (*(volatile u16 *)0x06063C04) = (*(volatile s16 *)0x060A0008);
  }
  f_0605FF78();
  f_0605FFF8(0x60625b4);
  f_060603A0(0x24d,0x100000);
  x006_set_hooks(0x60625d4);
  iVar2 = 0;
  pwVar1 = (word *)0x6063c0c;
  do {
    *pwVar1 = 0x295f;
    iVar2 = iVar2 + 1;
    pwVar1 = pwVar1 + 1;
  } while (iVar2 < 4);
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063C18) = s1st_vdp1_slot_alloc(iVar2,8,8,2,0x6063c0c,0);
  return;
}

ORIG(0x0605F4F8) undefined4 f_0605F4F8(void)
{
  f_0605F400();
  s1st_task_add(FN(0x06060068),0x100);
  s1st_task_add(FN(0x0606046C),10);
  s1st_task_add(FN(0x0605F4D4),10);
  f_06060A90();
  return 0;
}

ORIG(0x060607E4) void f_060607E4(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  ushort uVar5;
  int iVar6;
  ushort *puVar7;
  int iVar8;
  ushort *puVar9;
  
  iVar6 = 0;
  puVar9 = (ushort *)0x6063008;
  do {
    iVar8 = 0;
    puVar7 = puVar9;
    do {
      if (iVar6 == 0) {
        uVar5 = 0xffff;
        if (((int)(iVar8 - 0x40U) < 0x29) || ((iVar8 - 0x40U & 4) != 0)) goto LAB_0606086c;
        *puVar7 = 0;
      }
      else {
        iVar1 = iVar8 + -0x40;
        if (iVar1 < 0) {
          iVar1 = 0;
        }
        iVar2 = iVar1 * 3;
        if (iVar2 < 0) {
          iVar2 = iVar2 + 3;
        }
        iVar2 = iVar2 >> 2;
        if (0x1f < iVar2) {
          iVar2 = 0x1f;
        }
        iVar3 = iVar1;
        if (iVar1 < 0) {
          iVar3 = iVar1 + 3;
        }
        uVar4 = iVar3 >> 2;
        if (iVar1 < 0) {
          iVar1 = iVar1 + 3;
        }
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        uVar5 = (ushort)((uVar4 & 0x1f) << 10) | (ushort)((iVar1 >> 2 & 0x1fU) << 5) |
                (ushort)iVar2 & 0x1f | 0x8000;
LAB_0606086c:
        *puVar7 = uVar5;
      }
      iVar8 = iVar8 + 1;
      puVar7 = puVar7 + 1;
    } while (0x7f >= iVar8);
    puVar9 = puVar9 + 0x80;
    iVar6 = iVar6 + 1;
    if ((int)(uint)(0x7f < iVar8) < iVar6) {
      return;
    }
  } while( true );
}

ORIG(0x06060A90) void f_06060A90(void)
{
  int iVar1;
  dword a1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  f_060607E4();
  s1st_dsp_job_new(0x11,0x6062dfc,FN(0x06060898),1);
  iVar3 = 0;
  do {
    s1st_dsp_job_chain(0x22,iVar3 + 0x6062e24,0);
    iVar1 = s1st_tex_addr((int)*(undefined2 *)(iVar2 * 2 + 0x6062f8c));
    *(int *)((int)&(*(volatile u32 *)0x06062E54) + iVar3) = iVar1;
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x3c;
  } while (iVar2 < 3);
  iVar2 = 0;
  a1 = 0x6063b08;
  do {
    *(undefined4 *)(a1 + 0x10) = 3;
    *(undefined4 *)(a1 + 0x14) = 1;
    s1st_dsp_job_chain(0x33,a1,0);
    iVar2 = iVar2 + 1;
    a1 = a1 + 0x18;
  } while (iVar2 < 4);
  (*(volatile u32 *)0x06063B08) = s1st_tex_addr(0x15);
  (*(volatile u32 *)0x06063B0C) = s1st_tex_addr(0x1c);
  (*(volatile u32 *)0x06063B10) = s1st_tex_addr(0xc);
  (*(volatile u32 *)0x06063B14) = 0x400;
  (*(volatile u32 *)0x06063B20) = s1st_tex_addr(0x16);
  (*(volatile u32 *)0x06063B24) = s1st_tex_addr(0x1a);
  (*(volatile u32 *)0x06063B28) = s1st_tex_addr(0xd);
  (*(volatile u32 *)0x06063B2C) = 0x200;
  (*(volatile u32 *)0x06063B38) = s1st_tex_addr(0x17);
  (*(volatile u32 *)0x06063B38) = (*(volatile u32 *)0x06063B38) + 0x1000;
  (*(volatile u32 *)0x06063B3C) = s1st_tex_addr(0x1b);
  (*(volatile u32 *)0x06063B40) = s1st_tex_addr(0xe);
  (*(volatile u32 *)0x06063B40) = (*(volatile u32 *)0x06063B40) + 0x1000;
  (*(volatile u32 *)0x06063B44) = 0x800;
  (*(volatile u32 *)0x06063B50) = s1st_tex_addr(0x18);
  (*(volatile u32 *)0x06063B50) = (*(volatile u32 *)0x06063B50) + 0x800;
  (*(volatile u32 *)0x06063B54) = s1st_tex_addr(0x1c);
  iVar2 = s1st_tex_addr(0x11);
  (*(volatile u32 *)0x06063B58) = iVar2 + 0x800;
  (*(volatile u32 *)0x06063B5C) = 0x400;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605EA98
void f_0605EA98(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605EA98) void f_0605EA98(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  undefined2 *a3;
  int a1;

  dword a2;

  
  (*(volatile u32 *)0x06023B04) = 0x98c;
  iVar1 = x012_occ_build(param_1,param_2);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_follow_order(0xe0000,0x70000);
  a2 = 0x2f00000;
  x012_ai_return_home_ex(0x4f00000,0xffa00000,0x2f00000,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  dVar2 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 2;
  x012_unit_has_held_triggers(2, 0x2);
  x012_cost_fill(10);
  a1 = 0x80;
  iVar1 = a1;
  x012_e19(2,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(2,3);
  iVar1 = 2;
  x012_unit_set_trigger_mask(3,2);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(2,0);
  iVar1 = 0;
  x012_unit_set_trigger_mask(3,0);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_e19(3,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_set_trigger_mask(0,1);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(1,4);
  x012_unit_set_ai_mode(1);
  iVar1 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  x012_e36(0,3);
  iVar1 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1);
  x012_e19(1,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(2,3);
  iVar1 = 2;
  x012_unit_set_trigger_mask(3,2);
  x012_cost_fill(10);
  x012_AI(2,0x4f00000,0x2f00000);
  x012_AI(3,0x4f00000,0x2f00000);
  dVar2 = 0x4f00000;
  x012_AI(1,0x4f00000,0x2f00000);
  x012_cost_fill(0x14);
  x012_ai_strategy_item(2,0x10000000,0x10000000);
  x012_ai_strategy_item(3,0x10000000,0x10000000);
  x012_ai_strategy_item(1,0x10000000,0x10000000);
  x012_e36(0,2);
  x012_AI(0,0x5900000,0x2f00000);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define f_0606040C ((s32 (*)())FN(0x0606040C))
#undef f_0605E86C
void f_0605E86C(void);
void f_0605F38C(void);

ORIG(0x0605E86C) void f_0605E86C(void)
{
  /* funcdiff: --stub 060701E0=0,060701B0=0,06070210=0,060701F8=0,060701BC=0,0607027C=0,06070294=0x060E0000,06070264=0,06070288=0,060700E4=0,06070000=0 --nargs 060701E0=2,060701B0=2,06070210=2,060701F8=2,060701BC=1,0607027C=4,06070294=0,06070264=2,06070288=0,060700E4=2,06070000=1 */
  /* cutscene: the X022 exports are stubbed so the grid runs the whole sequence */
  s16 *cam;

  (*(volatile u32 *)0x06023B04) = 0x985;
  *((u8 *)x022_camera_obj() + 0x5d) = 0;
  x022_camera_set_speed(0x60000, 0x30000);
  x022_camera_move(0x2f00000, 0xa00000, 0xf00000, 0);
  cam = (*(s16 *volatile *)0x0603CA80);
  cam[1] = 0x7000;
  (*(s16 *volatile *)0x0603CA20)[0] = cam[0];
  (*(s16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x20);
  x022_camera_move(0x2300000, 0xffa00000, 0x2900000, 1);
  x022_wait(5);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  x022_camera_wait();
  x022_wait(0xa);
  x022_actor_turn_to(2, 0);
  x022_wait(0xa);
  x022_actor_turn_to(2, -0x8000);
  x022_wait(0xa);
  x022_actor_turn_to(2, 0x4000);
  x022_wait(0xa);
  x022_actor_turn_to(2, 0x7000);
  x022_wait(0xa);
  x022_actor_boing(2, 2);
  x022_wait(0xa);
  x022_say(2, 0x80);
  x022_wait(0xa);
  x022_actor_turn_to(3, 0x7000);
  x022_wait(0xa);
  x022_actor_set_anim(3, 3);
  x022_actor_wait_anim(3);
  x022_actor_set_anim(3, 1);
  x022_say(3, 0x80);
  x022_wait(0xa);
  x022_actor_set_anim(1, 4);
  x022_actor_wait_anim(1);
  x022_actor_turn_toward(1, 2);
  x022_wait(0xa);
  x022_actor_set_anim(1, 4);
  x022_actor_wait_anim(1);
  x022_say(1, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(2, 3);
  x022_actor_turn_toward(3, 2);
  x022_wait(0xa);
  x022_actor_boing(2, 1);
  x022_wait(5);
  x022_say(2, 0x80);
  x022_wait(0xa);
  x022_actor_set_anim(3, 3);
  x022_actor_wait_anim(3);
  x022_actor_set_anim(3, 1);
  x022_say(3, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(0, 2);
  x022_wait(0xa);
  x022_say(0, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(1, 0);
  x022_wait(0xa);
  x022_actor_set_anim(1, 3);
  x022_actor_wait_anim(1);
  x022_say(1, 0x80);
  x022_wait(0xa);
  s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
}

ORIG(0x0605F38C) void f_0605F38C(void)
{
  s32 a;
  s32 b;

  (*(volatile s16 *)0x060625C8) = (*(volatile s16 *)0x060625C8) + 1;
  x006_light_set_vector((*(volatile s32 *)0x060625D0),(int)*(short *)((*(volatile u32 *)0x06063C1C) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)0x060625CC));
  a = (*(volatile s32 *)0x060625CC);
  (*(volatile s32 *)0x060625CC) = a;
  b = (*(volatile s32 *)0x060625D0) + 0x1999;
  (*(volatile s32 *)0x060625D0) = b;
  if ((int)0x75300000 < a) {
    (*(volatile s32 *)0x060625CC) = 0;
  }
  if ((int)0x75300000 < b) {
    (*(volatile s32 *)0x060625D0) = 0;
  }
  f_0606040C(0x4ccc);
  return;
}


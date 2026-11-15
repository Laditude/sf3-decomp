/* X1BTL111.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_isqrt ((s32 (*)())FN1ST(0x0600A6B8))
#define x006_map_model_new ((s32 (*)())0x06043D3C)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define x007_unit_obj_replace ((s32 (*)())0x06054638)
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_0605E888 ((s32 (*)())FN(0x0605E888))
#define f_0605FF88 ((s32 (*)())FN(0x0605FF88))
#define f_06060008 ((s32 (*)())FN(0x06060008))
#define f_06060180 ((s32 (*)())FN(0x06060180))
#define f_06060218 ((s32 (*)())FN(0x06060218))
#define f_06060290 ((s32 (*)())FN(0x06060290))
#define f_060602C8 ((s32 (*)())FN(0x060602C8))
#define f_06060348 ((s32 (*)())FN(0x06060348))
#define f_060603B0 ((s32 (*)())FN(0x060603B0))
#define f_06060698 ((s32 (*)())FN(0x06060698))
#define f_060609D4 ((s32 (*)())FN(0x060609D4))
#define f_06060AB8 ((s32 (*)())FN(0x06060AB8))
#define f_06060B30 ((s32 (*)())FN(0x06060B30))
#define f_06060CC8 ((s32 (*)())FN(0x06060CC8))
undefined4 f_0605E4B0(void);
undefined4 f_0605E4D8(undefined4 param_1,dword param_2,int param_3,int param_4);
undefined4 f_0605E620(void);
undefined4 f_0605E6FC(void);
undefined4 f_0605E790(void);
void f_0605EB38(ushort param_1,short param_2,short param_3,short param_4);
int f_0605EE50(void);
int f_0605EF90(short param_1,int param_2,int param_3,short *param_4,short *param_5);
undefined4 f_0605F09C(short param_1,int param_2,int param_3,undefined2 *param_4,int param_5);
void f_0605F30C(void);

ORIG(0x0605E4B0) undefined4 f_0605E4B0(void)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(10);
  *(undefined1 *)(iVar1 + 0x96) = 1;
  return 0;
}

ORIG(0x0605E4D8) undefined4 f_0605E4D8(undefined4 param_1,dword param_2,int param_3,int param_4)
{
  u32 pipe_frame[24];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  uint uVar2;
  int a0;
  uint uVar3;
  
  uVar2 = 0xffffffff;
  uVar3 = 0;
  do {
    iVar1 = x002_get_unit_record(uVar3 + 0x80);
    if (*(char *)(iVar1 + 0x9a) == '\x01') {
      *(undefined4 *)(&(*(u8 *)((u8 *)pipe_frame + 0x0)) + uVar3 * 4) = 1;
      *(undefined2 *)(iVar1 + 0x82) = 0;
      *(char *)(iVar1 + 0x9a) = '\0';
      x002_flag_set(uVar3 + 0x280);
      uVar2 = uVar3;
    }
    else {
      if ((*(short *)(iVar1 + 0x82) < 1) && (iVar1 = x002_flag_test(uVar3 + 0x280), iVar1 == 0)) {
        x002_flag_set(uVar3 + 0x43d);
      }
      *(undefined4 *)(&(*(u8 *)((u8 *)pipe_frame + 0x0)) + uVar3 * 4) = 0;
    }
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < 0x10);
  if (uVar2 != 0xffffffff) {
    uVar2 = 0;
    x002_cutscene_begin();
    do {
      if (*(int *)(&(*(u8 *)((u8 *)pipe_frame + 0x0)) + uVar2 * 4) == 1) {
        param_2 = 0x6060f08;
        x012_path_dirs(uVar2 + 0x80,0x6060f08,param_3,param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      }
      uVar2 = uVar2 + 1 & 0xffff;
    } while (uVar2 < 0x10);
    x012_cost_fill(0x3c,param_2,param_3,param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    uVar2 = 0;
    do {
      if (*(int *)(&(*(u8 *)((u8 *)pipe_frame + 0x0)) + uVar2 * 4) == 1) {
        a0 = uVar2 + 0x80;
        x007_unit_obj_replace(a0,param_2);
        iVar1 = x002_get_unit_record(a0);
        *(undefined1 *)(iVar1 + 0x99) = 0;
        iVar1 = x002_get_unit_record(a0);
        *(undefined1 *)(iVar1 + 0x98) = 0;
      }
      uVar2 = uVar2 + 1 & 0xffff;
    } while (uVar2 < 0x10);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605E620) undefined4 f_0605E620(void)
{
  u32 pipe_frame[8];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 7;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0xA)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = 0xffff;
  iVar1 = x002_flag_test(0x49b);
  if (iVar1 == 0) {
    bank_s1_file_load(0x15c,0);
    s1st_fade_to_black(0x73,0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    FUN_06070468();
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x022_cutscene_start(0x06061030);
    ((s32 (*)())f_0605E888)();
    x002_flag_set(0x49b);
    x002_cutscene_end();
  }
  iVar1 = x002_get_unit_record(10);
  *(undefined1 *)(iVar1 + 0x96) = 0;
  return 0;
}

ORIG(0x0605E6FC) undefined4 f_0605E6FC(void)
{
  x002_flag_clear(0x43d);
  x002_flag_clear(0x43e);
  x002_flag_clear(0x43f);
  x002_flag_clear(0x440);
  x002_flag_clear(0x441);
  x002_flag_clear(0x442);
  x002_flag_clear(0x443);
  x002_flag_clear(0x444);
  x002_flag_clear(0x445);
  x002_flag_clear(0x446);
  x002_flag_clear(0x447);
  x002_flag_clear(0x448);
  x002_flag_clear(0x449);
  x002_flag_clear(0x44a);
  x002_flag_clear(1099);
  x002_flag_clear(0x44c);
  return 0;
}

ORIG(0x0605E790) undefined4 f_0605E790(void)
{
  x002_flag_clear(0x43d);
  x002_flag_clear(0x43e);
  x002_flag_clear(0x43f);
  x002_flag_clear(0x440);
  x002_flag_clear(0x441);
  x002_flag_clear(0x442);
  x002_flag_clear(0x443);
  x002_flag_clear(0x444);
  x002_flag_clear(0x445);
  x002_flag_clear(0x446);
  x002_flag_clear(0x447);
  x002_flag_clear(0x448);
  x002_flag_clear(0x449);
  x002_flag_clear(0x44a);
  x002_flag_clear(1099);
  x002_flag_clear(0x44c);
  return 0;
}

ORIG(0x0605EB38) void f_0605EB38(ushort param_1,short param_2,short param_3,short param_4)
{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int a0;
  int a1;
  int iVar5;
  int iVar6;
  int a3;
  int iVar7;
  undefined1 *puVar8;
  short *psVar9;
  
  a0 = (int)(short)param_1;
  a1 = (int)param_2;
  if (param_1 < 5) {
    iVar2 = x012_occ_build(a0,a1);
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    a3 = 1;
    iVar2 = a0 * 8;
    iVar5 = 0;
    iVar6 = (int)*(short *)(((u8 *)0x060611AE) + iVar2) << 0x10;
    x012_ai_return_home_ex((int)*(short *)(iVar2 + 0x60611acU) << 0x10,0,iVar6,1,a0,a1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x888 - *(short *)(((u8 *)0x060611B0) + iVar2);
    x012_cost_fill(0x20,iVar5,iVar6,a3,a0,a1);
    x012_occ_clear();
    iVar5 = f_06060180(0x4000);
    *(short *)(iVar5 + 8) = *(short *)(((u8 *)0x060611B0) + iVar2);
    iVar6 = (int)*(short *)(((u8 *)0x060611AE) + iVar2) << 0x10;
    iVar5 = (int)*(short *)(iVar2 + 0x60611acU) << 0x10;
    f_06060348(0x4000,iVar5,iVar6);
    x002_flag_set((int)*(short *)(iVar2 + 0x60611b2));
    iVar2 = 0;
    do {
      uVar3 = iVar2 + 0x10U & 0x1f;
      (*(volatile u16 *)0x06063184) = (ushort)(uVar3 << 10) | (ushort)(uVar3 << 5) | (ushort)uVar3 | 0x8000;
      (*(volatile u16 *)0x06063186) = (*(volatile u16 *)0x06063184);
      (*(volatile u16 *)0x06063188) = (*(volatile u16 *)0x06063184);
      (*(volatile u16 *)0x0606318A) = (*(volatile u16 *)0x06063184);
      x012_cost_fill(1,iVar5,iVar6,a3,a0,a1);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0xf);
    iVar2 = 0;
    do {
      (*(volatile u16 *)0x06063184) = 0xf7bd;
      (*(volatile u16 *)0x06063186) = 0xf7bd;
      (*(volatile u16 *)0x06063188) = 0xf7bd;
      (*(volatile u16 *)0x0606318A) = 0xf7bd;
      x012_cost_fill(1,iVar5,iVar6,a3,a0,a1);
      (*(volatile u16 *)0x06063184) = 0xffff;
      (*(volatile u16 *)0x06063186) = 0xffff;
      (*(volatile u16 *)0x06063188) = 0xffff;
      (*(volatile u16 *)0x0606318A) = 0xffff;
      x012_cost_fill(1,iVar5,iVar6,a3,a0,a1);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 4);
    iVar2 = 0;
    s1st_sound_cmd(0x220);
    do {
      psVar9 = (short *)(iVar2 * 2 + 0x6061230);
      f_06060218((int)*psVar9,0x60610dc);
      iVar5 = f_06060180((int)*psVar9);
      iVar6 = s1st_rand16();
      *(dword *)(iVar5 + 0x2c) = iVar6 * -2 - 0xd0000;
      uVar3 = s1st_rand16();
      iVar6 = uVar3 + ((int)uVar3 / 0x30 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0))
                      * -0x30 + 0x48;
      if ((a0 + iVar2 & 1U) != 0) {
        iVar6 = -iVar6;
      }
      uVar3 = s1st_rand16();
      iVar7 = uVar3 + ((int)uVar3 / 0x30 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0))
                      * -0x30 + 0x48;
      if (iVar2 < 4) {
        iVar7 = -iVar7;
      }
      iVar4 = s1st_isqrt(iVar6 * iVar6 + iVar7 * iVar7);
      iVar4 = s1st_slDivFX(0x400000,iVar4 << 0x10);
      *(int *)(iVar5 + 0x38) = iVar4;
      *(int *)(iVar5 + 0x34) = iVar4;
      iVar7 = iVar7 << 0x10;
      iVar6 = iVar6 << 0x10;
      f_060602C8((int)*psVar9, iVar6, iVar7);   /* the object moved to (x, z) (11 Nov 2026: x and z were left out) */
      iVar2 = iVar2 + 1;
    } while (iVar2 < 7);
    iVar2 = x012_unit_path_to(a1,iVar6,iVar7,a3,a0,a1);
    puVar8 = (undefined1 *)(iVar2 + 0x5c);
    uVar1 = *puVar8;
    *puVar8 = 0;
    *(undefined4 *)(iVar2 + 0x1c) = 0;
    *(undefined4 *)(iVar2 + 0x20) = 0;
    *(undefined4 *)(iVar2 + 0x24) = 0;
    iVar6 = (param_4 * 0x20 + 0x10) * 0x10000;
    iVar5 = (param_3 * 0x20 + 0x10) * 0x10000;
    x012_ai_strategy_item(a1,iVar5,iVar6,a3,a0);
    *puVar8 = uVar1;
    iVar7 = 0;
    do {
      *(int *)(iVar2 + 0x1c) = *(int *)(iVar2 + 0x1c) + 0x1000;
      *(int *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) + 0x1000;
      *(int *)(iVar2 + 0x24) = *(int *)(iVar2 + 0x24) + 0x1000;
      *(short *)(iVar2 + 8) = *(short *)(iVar2 + 8) + 0x2000;
      x012_cost_fill(2,iVar5,iVar6,a3,a0,a1);
      iVar7 = iVar7 + 1;
    } while (iVar7 < 0x10);
    f_06060290(0x94);
    (*(volatile u16 *)0x06063184) = 0xc210;
    (*(volatile u16 *)0x06063186) = 0xc210;
    (*(volatile u16 *)0x06063188) = 0xc210;
    (*(volatile u16 *)0x0606318A) = 0xc210;
    f_06060B30(0x60628d4);
  }
  return;
}

ORIG(0x0605EE50) int f_0605EE50(void)
{
  u32 pipe_frame[11];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  dword dVar4;
  int iVar5;
  short *psVar6;
  int iVar7;
  
  psVar6 = (short *)0x60c8000;
  if ((*(volatile s16 *)0x060C8000) == -1) {
    iVar1 = 0;
  }
  else {
    iVar1 = 0;
    x002_cutscene_begin();
    iVar7 = 0;
    do {
      iVar3 = (int)*psVar6;
      if (iVar3 == -1) break;
      psVar6 = psVar6 + 1;
      f_06060CC8(iVar3,&(*(short *)((u8 *)pipe_frame + 0x0)),((short *)((u8 *)pipe_frame + 0x2)));
      iVar5 = -1;
      switch(iVar3) {
      case 0x8a:
        iVar2 = x002_flag_test(0x2a1);
        if (iVar2 == 0) {
          dVar4 = 0x60611d6;
          iVar5 = 0;
LAB_0605ef12:
          f_060609D4(dVar4);
        }
        break;
      case 0x8b:
        iVar2 = x002_flag_test(0x2a2);
        if (iVar2 == 0) {
          dVar4 = 0x60611e8;
          iVar5 = 1;
          goto LAB_0605ef12;
        }
        break;
      case 0x8c:
        iVar2 = x002_flag_test(0x2a4);
        if (iVar2 == 0) {
          dVar4 = 0x606120c;
          iVar5 = 3;
          goto LAB_0605ef12;
        }
        break;
      case 0x8d:
        iVar2 = x002_flag_test(0x2a5);
        if (iVar2 == 0) {
          iVar5 = 4;
          dVar4 = 0x606121e;
          goto LAB_0605ef12;
        }
        break;
      case 0x8e:
        iVar2 = x002_flag_test(0x2a3);
        if (iVar2 == 0) {
          dVar4 = 0x60611fa;
          iVar5 = 2;
          goto LAB_0605ef12;
        }
      }
      if (iVar5 != -1) {
        f_0605EB38(iVar5,iVar3,(int)(*(short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x2))[0]);
        iVar1 = iVar1 + 1;
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < 0x20);
    x002_cutscene_end();
  }
  return iVar1;
}

ORIG(0x0605EF90) int f_0605EF90(short param_1,int param_2,int param_3,short *param_4,short *param_5)
{
  int iVar1;
  short sVar2;
  int iVar3;
  
  if (param_1 != 10) {
    return 0;
  }
  iVar1 = x012_ai_approach_attack(10,param_2,param_3,(int)param_4,(int)param_5,0);
  if ((short)iVar1 == 1) {
    if (*param_4 != 99) {
      *param_4 = 3;
      iVar1 = x002_get_unit_record(10);
      iVar3 = 0;
      do {
        sVar2 = (short)iVar3;
        if (*(word *)(iVar1 + 0x2c + iVar3 * 2) == BANK_ITEM_S1(ITEM_S1_ELBESEM_ORB_BOUND)) break;
        sVar2 = sVar2 + 1;
        iVar3 = (int)sVar2;
      } while (iVar3 < 4);
      param_4[1] = sVar2;
      sVar2 = (*(code *)0x27183d4)((int)param_4[4],0x2c,1,param_4 + 4,param_3);
      param_4[3] = sVar2;
      return 1;
    }
    if (*param_5 != -1) {
      return 1;
    }
  }
  iVar1 = f_0605F09C(10,param_2,param_3,param_4,param_5);
  if ((iVar1 != 1) &&
     (iVar1 = x012_ai_strategy_heal(10,param_2,param_3,(int)param_4,(int)param_5), (short)iVar1 != 1
     )) {
    iVar1 = x012_ai_follow_order(10,param_2,param_3,(int)param_4,(int)param_5);
    return (int)(short)iVar1;
  }
  return 1;
}

ORIG(0x0605F09C) undefined4 f_0605F09C(short param_1,int param_2,int param_3,undefined2 *param_4,int param_5)
{
  u32 pipe_frame[158];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  undefined4 uVar2;
  short sVar4;
  int iVar3;
  undefined2 uVar5;
  short *psVar6;
  int iVar7;
  int iVar8;
  
  (*(int *)((u8 *)pipe_frame + 0x24C)) = (int)param_1;
  (*(int *)((u8 *)pipe_frame + 0x244)) = param_3;
  (*(undefined2 * *)((u8 *)pipe_frame + 0x248)) = param_4;
  x012_unit_move_range((*(int *)((u8 *)pipe_frame + 0x24C)),param_2,param_3);
  iVar1 = x012_list_targets_for((*(int *)((u8 *)pipe_frame + 0x24C)),0x2c,1,param_2,(*(int *)((u8 *)pipe_frame + 0x244)),(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((undefined1 *)((u8 *)pipe_frame + 0x1B0)));
  iVar1 = (int)(short)iVar1;
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar8 = 0;
    if (0 < iVar1) {
      do {
        sVar4 = (*(code *)0x27183d4)((*(int *)((u8 *)pipe_frame + 0x24C)),0x2c,1,((short *)((u8 *)pipe_frame + 0x90)),(*(int *)((u8 *)pipe_frame + 0x244)));
        psVar6 = ((short *)((u8 *)pipe_frame + 0x120)) + iVar8;
        *psVar6 = 0;
        iVar7 = 0;
        if (0 < sVar4) {
          do {
            iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x90))[iVar7]);
            if (MON_LEGACY((char *)iVar3) == 'F') {
              *psVar6 = *psVar6 + 1;
            }
            iVar7 = (int)(short)((short)iVar7 + 1);
          } while (iVar7 < sVar4);
        }
        iVar8 = (int)(short)((short)iVar8 + 1);
      } while (iVar8 < iVar1);
    }
    sVar4 = 0;
    iVar8 = 0;
    iVar7 = 0;
    if (0 < iVar1) {
      do {
        if (sVar4 < ((short *)((u8 *)pipe_frame + 0x120))[iVar7]) {
          iVar8 = iVar7;
          sVar4 = ((short *)((u8 *)pipe_frame + 0x120))[iVar7];
        }
        iVar7 = (int)(short)((short)iVar7 + 1);
      } while (iVar7 < iVar1);
    }
    *(*(undefined2 * *)((u8 *)pipe_frame + 0x248)) = 3;
    iVar1 = x002_get_unit_record((*(int *)((u8 *)pipe_frame + 0x24C)));
    iVar7 = 0;
    do {
      sVar4 = (short)iVar7;
      if (*(word *)(iVar1 + 0x2c + iVar7 * 2) == BANK_ITEM_S1(ITEM_S1_ELBESEM_ORB_BOUND)) break;
      sVar4 = sVar4 + 1;
      iVar7 = (int)sVar4;
    } while (iVar7 < 4);
    (*(undefined2 * *)((u8 *)pipe_frame + 0x248))[1] = sVar4;
    uVar5 = (*(code *)0x27183d4)((int)((short *)((u8 *)pipe_frame + 0x0))[iVar8],0x2c,1,(*(undefined2 * *)((u8 *)pipe_frame + 0x248)) + 4,(*(int *)((u8 *)pipe_frame + 0x244)));
    (*(undefined2 * *)((u8 *)pipe_frame + 0x248))[3] = uVar5;
    x012_ai_move_to_attack((*(int *)((u8 *)pipe_frame + 0x24C)),param_2,(*(int *)((u8 *)pipe_frame + 0x244)),(int)(*(undefined2 * *)((u8 *)pipe_frame + 0x248)),param_5);
    uVar2 = 1;
  }
  return uVar2;
}

ORIG(0x0605F30C) void f_0605F30C(void)
{
  word *pwVar1;
  int iVar2;
  
  (*(byte *volatile *)0x0606318C) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x0606318C) & 2) == 0) {
    (*(volatile u32 *)0x06063180) = 0x29210c;
    (*(volatile u16 *)0x06063174) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06063180) = 0x60a000c;
    (*(volatile u16 *)0x06063174) = (*(volatile s16 *)0x060A0008);
  }
  f_0605FF88();
  f_06060008(0x6062820);
  x006_set_hooks(0x60628c4);
  f_060603B0(0x83,0x100000);
  (*(volatile u32 *)0x06063178) = x006_map_model_new(0);
  if ((*(volatile u32 *)0x06063178) == 0) {
    s1st_debug_print(0x605f2f4,10,10);
  }
  else {
    *(undefined1 *)((*(volatile u32 *)0x06063178) + 0x5c) = 0;
  }
  iVar2 = 0;
  pwVar1 = (word *)0x6063184;
  do {
    *pwVar1 = 0x4210;
    iVar2 = iVar2 + 1;
    pwVar1 = pwVar1 + 1;
  } while (iVar2 < 4);
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0606317C) = s1st_vdp1_slot_alloc(iVar2,8,8,2,0x6063184,0);
  f_06060698(0x94,(*(volatile u32 *)0x0606317C));
  f_06060698(0x95,(*(volatile u32 *)0x0606317C));
  f_06060698(0xa3,(*(volatile u32 *)0x0606317C));
  f_06060698(0x96,(*(volatile u32 *)0x0606317C));
  f_06060698(0x97,(*(volatile u32 *)0x0606317C));
  f_06060698(0x98,(*(volatile u32 *)0x0606317C));
  f_06060698(0x99,(*(volatile u32 *)0x0606317C));
  f_06060AB8(0x60628d4);
  iVar2 = x002_flag_test(0x2a1);
  if (iVar2 != 0) {
    f_060609D4(0x60611d6);
  }
  iVar2 = x002_flag_test(0x2a2);
  if (iVar2 != 0) {
    f_060609D4(0x60611e8);
  }
  iVar2 = x002_flag_test(0x2a3);
  if (iVar2 != 0) {
    f_060609D4(0x60611fa);
  }
  iVar2 = x002_flag_test(0x2a4);
  if (iVar2 != 0) {
    f_060609D4(0x606120c);
  }
  iVar2 = x002_flag_test(0x2a5);
  if (iVar2 != 0) {
    f_060609D4(0x606121e);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E888
void f_0605E888(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E888) void f_0605E888(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  dword a2;
  undefined2 *a3;
  int a3_00;


  
  (*(volatile u32 *)0x06023B04) = 0x985;
  iVar1 = x012_occ_build(param_1,param_2);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_follow_order(0xe0000,0x70000);
  x012_ai_strategy_magic(0,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(10);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  iVar1 = 0x80;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(10,3);
  x012_unit_set_ai_mode(10);
  iVar1 = 0;
  x012_unit_slot_param(10, 0x0);
  x012_cost_fill(10);
  x012_unit_slot_param(1, 0x0);
  iVar1 = 0x80;
  x012_e19(10,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(7, 0x2);
  x012_cost_fill(10);
  iVar1 = 0;
  x012_unit_slot_param(7, 0x0);
  x012_cost_fill(10);
  iVar1 = 0x80;
  x012_e19(7,0x80);
  x012_cost_fill(10);
  iVar1 = -0x8000;
  x012_unit_slot_param(7, -0x8000);
  x012_cost_fill(10);
  iVar1 = 0x80;
  x012_e19(7,0x80);
  x012_cost_fill(10);
  iVar1 = 0;
  x012_unit_slot_param(7, 0x0);
  x012_cost_fill(10);
  x012_e36(7,2);
  x012_AI(7,0x4300000,0x5100000);
  x012_e36(10,2);
  x012_AI(10,0x4500000,0x5100000);
  x012_unit_slot_flags(10);
  x012_e36(10,1);
  x012_e36(7,1);
  a2 = 0x4d00000;
  a3_00 = 1;
  x012_ai_return_home_ex(0x3f00000,0,0x4d00000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  x012_occ_clear();
  iVar1 = 0x80;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  x012_unit_slot_param(7,-0x8000);
  x012_unit_slot_param(10,-0x8000);
  x012_unit_set_trigger_mask(0x3d,0);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(0x14);
  iVar1 = 0x1000;
  x012_unit_slot_param(0x3d, 0x1000);
  x012_cost_fill(10);
  iVar1 = 0x80;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(10,7);
  x012_unit_set_trigger_mask(7,10);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(1,0x3d);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(10,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(7,0x3d);
  x012_cost_fill(10);
  iVar1 = 0x80;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0,1);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(1,0x3d);
  x012_cost_fill(10);
  iVar1 = 0x80;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(10,3);
  x012_unit_set_ai_mode(10);
  iVar1 = 0x80;
  x012_e19(10,0x80);
  x012_cost_fill(10);
  bank_s1_x022_join(10,1);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  iVar1 = 0x80;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  return;
}


/* X1BTL128.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "map_header.h"   /* MAPHDR_S12: the header offsets the original code names, on the converted maps (wtr1) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define x007_unit_obj_replace ((s32 (*)())0x06054638)
#define f_0605EBEC ((s32 (*)())FN(0x0605EBEC))
#define f_0605EE28 ((s32 (*)())FN(0x0605EE28))
#define f_0605F0B0 ((s32 (*)())FN(0x0605F0B0))
#define f_0605F758 ((s32 (*)())FN(0x0605F758))
#define f_06060320 ((s32 (*)())FN(0x06060320))
#define f_060603A0 ((s32 (*)())FN(0x060603A0))
#define f_060609A0 ((s32 (*)())FN(0x060609A0))
#define f_06060A08 ((s32 (*)())FN(0x06060A08))
#define f_06061388 ((s32 (*)())FN(0x06061388))
undefined4 f_0605E258(int param_1);
undefined4 f_0605E2A0(void);
void f_0605E378(int param_1);
undefined4 f_0605E388(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E7D8(void);
void f_0605E808(char param_1);
void f_0605F05C(int param_1);
void f_0605F06C(int param_1);
undefined4 f_0605FA34(short param_1);
undefined4 f_0605FB80(void);
bool f_0605FB94(void);
int f_0605FC28(short param_1,int param_2,int param_3,int param_4,int param_5,int param_6,short *param_7,int param_8);
void f_0605FCA4(short param_1);
int f_0605FD4C(undefined4 param_1,short *param_2,int param_3);
void f_0605FF54(int param_1);
void f_0605FFD4(void);
void f_060600D4(void);
void f_060601CC(void);
void f_060601F0(void);
dword f_060609CC(void);
undefined4 f_06060AB4(short param_1);
dword f_06060B1C(int param_1);
int f_060611C0(short param_1,short param_2,short param_3,short param_4,short param_5,int param_6, int param_7);
int f_06061290(short param_1,short param_2,short param_3,short param_4,short param_5,int param_6, int param_7);

ORIG(0x0605E258) undefined4 f_0605E258(int param_1)
{
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) - *(int *)(param_1 + 0x34);
  *(dword *)(param_1 + 0x44) = 0x80000000;
  *(dword *)(param_1 + 0x40) = 0x80000000;
  *(dword *)(param_1 + 0x3c) = 0x80000000;
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + 0x800;
  return 1;
}

ORIG(0x0605E2A0) undefined4 f_0605E2A0(void)
{
  int iVar1;
  undefined4 uVar2;
  
  (*(volatile u32 *)0x06061BD8) = x012_find_boss(0x0);
  iVar1 = x002_flag_test(0x283);
  if ((((iVar1 == 0) && (iVar1 = x002_flag_test(0x282), iVar1 != 0)) &&
      (iVar1 = x002_flag_test(0x114), iVar1 != 0)) &&
     (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == *(char *)((*(volatile u32 *)0x0602A054) + 0x102))) {
    x002_flag_set(0x283);
    uVar2 = f_0605EE28();
  }
  else {
    iVar1 = x002_flag_test(0x282);
    if (((iVar1 == 0) && (iVar1 = x002_flag_test(0x281), iVar1 != 0)) &&
       (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == *(char *)((*(volatile u32 *)0x0602A054) + 0x102))) {
      ((s32 (*)())f_0605EBEC)();
      x002_flag_set(0x282);
      x002_flag_clear(0x22d);
    }
    uVar2 = 0;
  }
  return uVar2;
}

ORIG(0x0605E378) void f_0605E378(int param_1)
{
  *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(param_1 + 0x50);
  *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(param_1 + 0x50);
  return;
}

ORIG(0x0605E388) undefined4 f_0605E388(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  dword a1;
  int unaff_r10;
  int in_pr;
  
  iVar1 = x002_get_unit_record(0x13);
  if (*(short *)(iVar1 + 0x82) < 1) {
    iVar1 = x002_flag_test(0x285);
    if (iVar1 == 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x98c;
      x012_e19(0x13,0x80,param_3,param_4);
      a1 = 0x6061f8c;
      x012_path_dirs(0x13,0x6061f8c,param_3,param_4,in_pr,unaff_r10);
      x012_ai_return_home(0x13,a1,param_3,param_4,in_pr);
      x007_unit_obj_replace(0x13,a1);
      iVar1 = x002_get_unit_record(0x13);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      iVar1 = x002_get_unit_record(0x13);
      *(undefined1 *)(iVar1 + 0x98) = 0;
      x002_cutscene_end();
      x002_flag_set(0x285);
    }
  }
  (*(volatile u32 *)0x06061BD8) = x012_find_boss(0x0);
  iVar1 = x002_get_unit_record((*(volatile u32 *)0x06061BD8));
  if (*(short *)(iVar1 + 0x82) < 1) {
    iVar2 = x002_flag_test(0x281);
    if (iVar2 == 0) {
      ((s32 (*)())f_0605F758)();
      f_0605F0B0();
      x002_flag_set(0x281);
      *(undefined2 *)((*(volatile u32 *)0x0602A054) + *(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + 0x2e) = 0xffff;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
  }
  return 0;
}

ORIG(0x0605E7D8) void f_0605E7D8(void)
{
  if ((*(volatile s16 *)0x060620F4) == 0) {
    s1st_sound_cmd(0x256);
    (*(volatile s16 *)0x060620F4) = 0x40;
  }
  else {
    (*(volatile s16 *)0x060620F4) = (*(volatile s16 *)0x060620F4) + -1;
  }
  return;
}

ORIG(0x0605E808) void f_0605E808(char param_1)
{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  s1st_wait_frames(0xc);
  iVar4 = 1;
  do {
    iVar3 = 0;
    uVar1 = iVar4 + 4U & 0x1f;
    do {
      iVar2 = param_1 * 4 + iVar3;
      iVar3 = iVar3 + 1;
      *(ushort *)(iVar2 * 2 + 0x60668f4) = (ushort)(uVar1 << 5) | 0x4000 | (ushort)uVar1;
    } while (iVar3 < 4);
    s1st_wait_frames(4);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0xd);
  return;
}

ORIG(0x0605F05C) void f_0605F05C(int param_1)
{
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) - 0x16c;
  return;
}

ORIG(0x0605F06C) void f_0605F06C(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06062210));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1f;
  }
  *(int *)(param_1 + 0x1c) = (iVar1 >> 5) + 0x147a;
  (*(volatile s16 *)0x06062210) = (*(volatile s16 *)0x06062210) + 0xb60;
  return;
}

ORIG(0x0605FA34) undefined4 f_0605FA34(short param_1)
{
  byte bVar1;
  bool bVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar4 = (int)param_1;
  bVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f);
  switch(iVar4) {
  case 0x80:
    if (bVar1 != 6) {
      return 0;
    }
    iVar4 = x002_get_unit_record(iVar4);
    bVar2 = 0x7f < *(byte *)(iVar4 + 0x98);
    break;
  default:
    return 0;
  case 0x87:
    iVar4 = x002_get_unit_record(iVar4);
    if (0 < *(short *)(iVar4 + 0x82)) {
      return 0;
    }
    if (bVar1 != 0xb) {
      if (bVar1 < 0xc) {
        if (bVar1 != 4) {
          return 0;
        }
        return 1;
      }
      bVar2 = bVar1 == 0x11;
      break;
    }
    goto LAB_0605fb6a;
  case 0x88:
    iVar4 = x002_get_unit_record(iVar4);
    if (0 < *(short *)(iVar4 + 0x82)) {
      return 0;
    }
    if (bVar1 == 0xc) goto LAB_0605fb6a;
    if (bVar1 < 0xd) {
LAB_0605fb5c:
      if (bVar1 != 5) {
        return 0;
      }
      return 1;
    }
    bVar2 = bVar1 == 0x12;
    break;
  case 0x89:
  case 0x8a:
  case 0x8b:
    iVar4 = x002_get_unit_record(iVar4);
    if (0 < *(short *)(iVar4 + 0x82)) {
      return 0;
    }
    if (bVar1 == 0xe) goto LAB_0605fb6a;
    if (bVar1 < 0xf) {
      if (bVar1 != 7) {
        return 0;
      }
      return 1;
    }
    bVar2 = bVar1 == 0x14;
    break;
  case 0x8c:
    iVar4 = x002_get_unit_record(iVar4);
    if (0 < *(short *)(iVar4 + 0x82)) {
      return 0;
    }
    if (bVar1 == 0x10) goto LAB_0605fb6a;
    if (bVar1 < 0x11) {
      if (bVar1 != 10) {
        return 0;
      }
      return 1;
    }
    bVar2 = bVar1 == 0x16;
    break;
  case 0x8d:
    iVar4 = x002_get_unit_record(iVar4);
    if (0 < *(short *)(iVar4 + 0x82)) {
      return 0;
    }
    if (bVar1 == 10) goto LAB_0605fb6a;
    if (bVar1 < 0xb) goto LAB_0605fb5c;
    bVar2 = bVar1 == 0xf;
  }
  uVar3 = 0;
  if (bVar2) {
LAB_0605fb6a:
    uVar3 = 1;
  }
  return uVar3;
}

ORIG(0x0605FB80) undefined4 f_0605FB80(void)
{
  f_0605FCA4(0x13);
  return 1;
}

ORIG(0x0605FB94) bool f_0605FB94(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar1 = x002_get_unit_record(iVar3 + 0x9e);
    *(undefined1 *)(iVar1 + 0x96) = 0;
    iVar2 = x002_flag_test(iVar3 + 0x680);
    if (iVar2 == 0) {
      *(undefined2 *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x98) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 4);
  iVar3 = 0x81;
  do {
    iVar1 = x002_get_unit_record(iVar3);
    *(undefined1 *)(iVar1 + 0x98) = 1;
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (0x8d >= iVar3);
  return 0x8d < iVar3;
}

ORIG(0x0605FC28) int f_0605FC28(short param_1,int param_2,int param_3,int param_4,int param_5,int param_6,short *param_7,int param_8)
{
  int iVar1;
  short sVar2;
  
  if (param_1 == 0x80) {
    /* r5 = stack arg 7 (@sp+8), r6 = stack arg 8 (@sp+12) */
    sVar2 = f_0605FD4C(0x80,param_7,param_8);
    iVar1 = (int)sVar2;
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}

ORIG(0x0605FCA4) void f_0605FCA4(short param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int a0;
  
  a0 = (int)param_1;
  sVar2 = bank_s1_force_list(2,((short *)((u8 *)pipe_frame + 0x2)) + 1);
  iVar4 = (int)sVar2;
  bVar1 = false;
  iVar3 = 0;
  if (0 < iVar4) {
    do {
      if (((short *)((u8 *)pipe_frame + 0x2))[iVar3 + 1] == a0) {
        bVar1 = true;
      }
      iVar3 = (int)(short)((short)iVar3 + 1);
    } while (iVar3 < iVar4);
  }
  if ((!bVar1) && (x002_force_bench(a0), 1 < iVar4)) {
    x002_force_unbench((int)((short *)((u8 *)pipe_frame + 0x2))[iVar4]);
  }
  iVar3 = x002_get_unit_record(a0);
  *(undefined2 *)(iVar3 + 0x82) = *(undefined2 *)(iVar3 + 0x10);
  if (1 < iVar4) {
    iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x2))[iVar4]);
    *(undefined2 *)(iVar3 + 0x82) = *(undefined2 *)(iVar3 + 0x10);
  }
  return;
}

ORIG(0x0605FD4C) int f_0605FD4C(undefined4 param_1,short *param_2,int param_3)
{
  u32 pipe_frame[47];   /* the stack locals at Ghidra's offsets */
  undefined2 uVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int a5;   /* the fifth argument at the shared call (9 Nov 2026: the calls below passed four of their seven) */

  iVar8 = 0;
  uVar1 = f_06061388(1,0);
  switch(uVar1) {
  case 1:
    uVar7 = 3;
    iVar5 = 0x11;
    iVar8 = 0xf;
    a5 = 3;
    goto LAB_0605fde8;
  case 2:
  case 3:
  case 4:
    sVar4 = f_06061388(1,0);
    iVar5 = (int)(short)(*(short *)(sVar4 * 2 + 0x6064e6a) + 3);
    sVar4 = f_06061388(1,0);
    uVar7 = 1;
    iVar8 = (int)(short)(*(short *)(sVar4 * 2 + 0x6064e64) + 0xf);
    a5 = 0x1b;
LAB_0605fde8:
    sVar4 = ((s32 (*)())f_060611C0)(0x80,iVar8,iVar5,uVar7,a5,param_2,param_3);
    iVar8 = (int)sVar4;
    param_2[iVar8] = -1;
    break;
  case 5:
    sVar4 = ((s32 (*)())f_060611C0)(0x80,0xc,0x16,1,8,param_2,param_3);
    sVar2 = ((s32 (*)())f_060611C0)(0x80,0xd,0x11,1,6,param_2 + sVar4,param_3);
    sVar3 = ((s32 (*)())f_060611C0)(0x80,0xe,0x11,1,1,param_2 + (short)(sVar4 + sVar2),param_3);
    iVar8 = (int)(short)(sVar4 + sVar2 + sVar3);
    param_2[iVar8] = -1;
    break;
  case 6:
    iVar8 = x002_get_unit_record((int)(*(volatile s16 *)0x06066AB0));
    sVar4 = ((s32 (*)())f_06061290)(0x80,*(undefined1 *)(iVar8 + 0x7c),*(undefined1 *)(iVar8 + 0x7e),3,0,
                                     (int)pipe_frame,param_3);
    iVar8 = (int)sVar4;
    iVar6 = 1;
    iVar5 = 0;
    *param_2 = (*(volatile s16 *)0x06066AB0);
    if (0 < iVar8) {
      do {
        if (((short *)((u8 *)pipe_frame + 0x0))[iVar5] != (*(volatile s16 *)0x06066AB0)) {
          param_2[iVar6] = ((short *)((u8 *)pipe_frame + 0x0))[iVar5];
          iVar6 = (int)(short)((short)iVar6 + 1);
        }
        iVar5 = (int)(short)((short)iVar5 + 1);
      } while (iVar5 < iVar8);
    }
    param_2[iVar8] = -1;
    if (param_3 != 0) {
      sVar4 = bank_s1_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
      iVar8 = (int)sVar4;
      iVar6 = 1;
      iVar5 = 0;
      *param_2 = (*(volatile s16 *)0x06066AB0);
      if (0 < iVar8) {
        do {
          if (((short *)((u8 *)pipe_frame + 0x0))[iVar5] != (*(volatile s16 *)0x06066AB0)) {
            param_2[iVar6] = ((short *)((u8 *)pipe_frame + 0x0))[iVar5];
            iVar6 = (int)(short)((short)iVar6 + 1);
          }
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < iVar8);
      }
      param_2[iVar8] = -1;
    }
  }
  return iVar8;
}

ORIG(0x0605FF54) void f_0605FF54(int param_1)
{
  word wVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x280);
  wVar1 = 0x51e;
  if (iVar2 != 0) {
    wVar1 = 0x147;
  }
  iVar2 = s1st_sin((int)(*(volatile s16 *)0x06064CB4));
  iVar2 = s1st_slMulFX((int)(short)wVar1,iVar2);
  *(dword *)(param_1 + 0x1c) = iVar2 + 0x10000;
  iVar2 = s1st_cos((int)(*(volatile s16 *)0x06064CB4));
  iVar2 = s1st_slMulFX((int)(short)wVar1,iVar2);
  *(dword *)(param_1 + 0x24) = iVar2 + 0x10000;
  (*(volatile s16 *)0x06064CB4) = (*(volatile s16 *)0x06064CB4) + 0x38e;
  return;
}

ORIG(0x0605FFD4) void f_0605FFD4(void)
{
  int iVar1;
  int *piVar2;
  
  iVar1 = x002_flag_test(0x284);
  if (iVar1 == 0) goto LAB_06060056;
  piVar2 = (int *)0x6064e4c;
  if ((*(volatile s32 *)0x06064E4C) == 0x10000) {
    s1st_sound_cmd(0x23f);
  }
  if ((*(volatile s32 *)0x06064E4C) == 0x100000) {
    s1st_sound_cmd(0x240);
  }
  if ((*(volatile s32 *)0x06064E4C) == 0x200000) {
    if ((*(volatile u32 *)0x06064E48) != 0x200000) {
      (*(volatile u32 *)0x06064E48) = 0x200000;
      s1st_09D0C(5,6);
      s1st_set_sys_byte(5,0);
      goto LAB_06060056;
    }
    piVar2 = (int *)0x6064e50;
    if (0x47 < (*(volatile s32 *)0x06064E50)) goto LAB_06060056;
    iVar1 = (*(volatile s32 *)0x06064E50);
    if ((*(volatile s32 *)0x06064E50) < 0) {
      iVar1 = (*(volatile s32 *)0x06064E50) + 3;
    }
    s1st_set_sys_byte(5,(iVar1 >> 2) + 6U & 0xffff);
    iVar1 = (*(volatile s32 *)0x06064E50) + 1;
  }
  else {
    iVar1 = (*(volatile s32 *)0x06064E4C) + 0x4000;
  }
  *piVar2 = iVar1;
LAB_06060056:
  (*(volatile s32 *)0x06064E44) = (*(volatile s32 *)0x06064E44) - (*(volatile s32 *)0x06064E4C);
  if ((int)0x40000000 < (*(volatile s32 *)0x06064E44)) {
    (*(volatile s32 *)0x06064E44) = (*(volatile s32 *)0x06064E44) + -0x4000;
  }
  x006_light_set_vector
            ((*(volatile s32 *)0x06064E44),((int)*(short *)((*(volatile u32 *)0x06066910) + MAPHDR_S12(0x46)) - (*(volatile u32 *)0x06064E48)) * 0x10000,
             (int)*(short *)((*(volatile u32 *)0x06066910) + MAPHDR_S12(0x48)) << 0x10);
  return;
}

ORIG(0x060600D4) void f_060600D4(void)
{
  int iVar1;
  word *pwVar2;
  
  (*(volatile u32 *)0x06066910) = *(*(u32 *volatile *)0x00290000);
  (*(volatile u32 *)0x0606690C) = 0x29210c;
  (*(volatile u16 *)0x060668E4) = (*(volatile s16 *)0x00292108);
  f_060609A0();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x01') {
    f_06060320();
    f_06060A08(0x6064dcc);
    x006_set_hooks(0x6064e54);
    iVar1 = s1st_vdp1_slot_find_free();
    pwVar2 = (word *)0x60668f4;
    (*(volatile u32 *)0x060668E8) = s1st_vdp1_slot_alloc(iVar1,8,8,2,0x60668f4,0);
    iVar1 = 0;
    do {
      *pwVar2 = 0x4084;
      iVar1 = iVar1 + 1;
      pwVar2 = pwVar2 + 1;
    } while (iVar1 < 0xc);
    f_060603A0(0,(*(volatile u32 *)0x060668E8));
    f_060603A0(1,(*(volatile u32 *)0x060668E8) + 8);
    f_060603A0(2,(*(volatile u32 *)0x060668E8) + 0x10);
  }
  else if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    f_06060A08(0x6064e1c);
  }
  return;
}

ORIG(0x060601CC) void f_060601CC(void)
{
  undefined2 uVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined2 *puVar4;
  
  iVar3 = 0;
  puVar2 = (undefined2 *)0x60668f4;
  puVar4 = (*(volatile u32 *)0x060668E8);
  do {
    uVar1 = *puVar2;
    puVar2 = puVar2 + 1;
    iVar3 = iVar3 + 1;
    *puVar4 = uVar1;
    puVar4 = puVar4 + 1;
  } while (iVar3 < 0x10);
  return;
}

ORIG(0x060601F0) void f_060601F0(void)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = (*(volatile s32 *)0x06064E64) + -1;
  bVar1 = (*(volatile s32 *)0x06064E64) < 0;
  (*(volatile s32 *)0x06064E64) = iVar2;
  if (bVar1) {
    s1st_sound_cmd(0x228);
    (*(volatile s32 *)0x06064E64) = 0x168;
  }
  return;
}

ORIG(0x060609CC) dword f_060609CC(void)
{
  dword dVar1;
  int iVar2;
  
  dVar1 = 0x6053500;
  iVar2 = 0;
  do {
    iVar2 = iVar2 + 1;
    if (*(dword *)(dVar1 + 0x1c) == 0x7fffffff) {
      return dVar1;
    }
    dVar1 = dVar1 + 0x24;
  } while (iVar2 < 0x60);
  return 0;
}

ORIG(0x06060AB4) undefined4 f_06060AB4(short param_1)
{
  undefined4 *puVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = 0;
  puVar1 = (*(volatile u32 *)0x06066AAC);
  do {
    psVar2 = (short *)*puVar1;
    if (psVar2 == (short *)0x0) {
      return 0;
    }
    iVar5 = puVar1[1];
    iVar3 = 0;
    do {
      if (*psVar2 == -1) break;
      iVar3 = iVar3 + 1;
      if (*psVar2 == param_1) {
        return *(undefined4 *)(iVar5 + 0x34);
      }
      iVar5 = iVar5 + 0x38;
      psVar2 = psVar2 + 4;
    } while (iVar3 < 0x60);
    iVar4 = iVar4 + 1;
    puVar1 = puVar1 + 5;
    if (0x5f < iVar4) {
      return 0;
    }
  } while( true );
}

ORIG(0x06060B1C) dword f_06060B1C(int param_1)
{
  code *pcVar1;
  dword dVar2;
  
  if (param_1 < 0x4000) {
    pcVar1 = (code *)FN(0x06060AB4);
    param_1 = (int)(short)param_1;
  }
  else {
    param_1 = param_1 + -0x4000;
    pcVar1 = (code *)FN(0x06060AF8);
  }
  dVar2 = (*pcVar1)(param_1);
  if (dVar2 == 0) {
    dVar2 = 0x6065028;
  }
  return dVar2;
}

ORIG(0x060611C0) int f_060611C0(short param_1,short param_2,short param_3,short param_4,short param_5,int param_6, int param_7)
{
  int iVar1;
  int iVar2;
  int a1;
  int a0;
  int iVar3;
  int iVar4;
  short pipe_r0;
  
  iVar2 = (int)param_2;
  iVar4 = (int)param_3;
  iVar3 = 0;
  if (param_7 != 0) {
    x012_range_clear(param_7);
  }
  x012_occ_clear();
  pipe_r0 = ((s32 (*)())x012_occ_build)((int)param_1,3);
  a1 = iVar4;
  a0 = iVar2;
  if (iVar2 < param_4 + iVar2) {
    do {
      for (; a1 < iVar4 + param_5; a1 = (int)(short)((short)a1 + 1)) {
        iVar1 = x012_occ_get(a0,a1);
        pipe_r0 = (short)iVar1;
        if ((pipe_r0 != 0xff) && ((int)pipe_r0 != (int)param_1)) {
          *(short *)(iVar3 * 2 + param_6) = pipe_r0;
          iVar3 = (int)(short)((short)iVar3 + 1);
        }
        if (param_7 != 0) {
          x012_range_cell_set(param_7,a0,a1);
        }
      }
      a0 = (int)(short)((short)a0 + 1);
      a1 = iVar4;
    } while (a0 < iVar2 + param_4);
  }
  return iVar3;
}

ORIG(0x06061290) int f_06061290(short param_1,short param_2,short param_3,short param_4,short param_5,int param_6, int param_7)
{
  short pipe_r0;
  int iVar1;
  short sVar4;
  int iVar2;
  int iVar3;
  short sVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar8 = 0;
  if (param_7 != 0) {
    x012_range_clear(param_7);
  }
  x012_occ_clear();
  pipe_r0 = ((s32 (*)())x012_occ_build)((int)param_1,3);
  iVar1 = -(int)param_4;
  while( true ) {
    sVar5 = (short)iVar1;
    iVar1 = (int)sVar5;
    if (param_4 < iVar1) break;
    sVar4 = sVar5;
    if (iVar1 < 0) {
      sVar4 = -sVar5;
    }
    iVar2 = -(int)(short)(param_4 - sVar4);
    while( true ) {
      iVar7 = (int)(short)iVar2;
      if ((short)(param_4 - sVar4) < iVar7) break;
      iVar3 = iVar7;
      if (iVar7 < 0) {
        iVar3 = -iVar7;
      }
      iVar6 = iVar1;
      if (iVar1 < 0) {
        iVar6 = -iVar1;
      }
      if ((int)param_5 <= iVar3 + iVar6) {
        iVar3 = (int)(short)(param_2 + (short)iVar2);
        iVar2 = x012_occ_get(iVar3,(int)(short)(param_3 + sVar5));
        pipe_r0 = (short)iVar2;
        if ((pipe_r0 != 0xff) && ((int)pipe_r0 != (int)param_1)) {
          *(short *)(iVar8 * 2 + param_6) = pipe_r0;
          iVar8 = (int)(short)((short)iVar8 + 1);
        }
        if (param_7 != 0) {
          x012_range_cell_set(param_7,iVar3,(int)(short)(param_3 + sVar5));
        }
      }
      iVar2 = iVar7 + 1;
    }
    iVar1 = iVar1 + 1;
  }
  return iVar8;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define FUN_06070414 ((s32 (*)())0x06070414)
#define f_0605E774 ((s32 (*)())FN(0x0605E774))
#define f_06060B50 ((s32 (*)())FN(0x06060B50))
#define f_06060C10 ((s32 (*)())FN(0x06060C10))
undefined4 f_0605E53C(undefined4 param_1,undefined4 param_2,int param_3);
void f_0605E878(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605ECAC(short param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E53C) undefined4 f_0605E53C(undefined4 param_1,undefined4 param_2,int param_3)
{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined1 *puVar4;
  dword a1;
  int iVar5;


  
  puVar3 = (undefined4 *)0x6064fb4;
  uVar2 = 0;
  iVar5 = 0x1c;
  do {
    *puVar3 = 0;
    uVar2 = uVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (uVar2 < 0x1d);
  x005_camera_set_target(0x6064fb4);
  iVar1 = x002_flag_test(0x2f0);
  if (iVar1 != 0) {
    x002_flag_clear(0x2f0);
    x002_flag_set(0x310);
  }
  iVar1 = x002_flag_test(0x2f1);
  if (iVar1 != 0) {
    x002_flag_clear(0x2f0);
    x002_flag_set(0x311);
  }
  x002_cutscene_begin();
  x012_battle_tables_mask(0x6061ff4);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x01') {
    a1 = 0x606209c;
    x012_path_dirs(0x3d,0x606209c);
    iVar1 = x012_unit_path_to(0x3d);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar5 = x012_unit_path_to(0x3d);
    *(byte *)(iVar5 + 0x5c) = *(byte *)(iVar5 + 0x5c) | 0x40;
    FUN_06070414((*(volatile u32 *)0x060668EC),0x60620bc);
    f_06060B50(0x4002,0x6061c04);
    iVar5 = x002_flag_test(0x280);
    if (iVar5 == 1) {
      f_0605E774();
      iVar5 = x002_flag_test(0x310);
      if (iVar5 != 0) {
        f_06060C10(0x2002,0x10000000,0x10000000);
      }
      iVar5 = x002_flag_test(0x311);
      if (iVar5 != 0) {
        f_06060C10(0x2001,0x10000000,0x10000000);
      }
    }
    else {
      f_06060B50(0x2000,0x6064cc8);
      f_06060C10(0x2001,0x10000000,0x10000000);
      f_06060C10(0x2002,0x10000000,0x10000000);
    }
    iVar5 = 0xc;
    puVar4 = (undefined1 *)0x60b6f19;
    do {
      *puVar4 = 0;
      iVar5 = iVar5 + 1;
      puVar4 = puVar4 + 2;
    } while (iVar5 < 0x15);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E878) void f_0605E878(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int a1;


  
  s1st_sound_cmd(0x220);
  a1 = 0x10;
  x005_camera_shake(0x20000,0x10);
  x012_cost_fill(0x14,a1,param_3,param_4);
  x005_camera_shake(0,0);
  return;
}

ORIG(0x0605ECAC) void f_0605ECAC(short param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  int a0;


  
  a0 = (int)param_1;
  iVar1 = x002_get_unit_record((s16)(a0));
  if ((((iVar1 != 0) && (0 < *(short *)(iVar1 + 0x82))) && (*(char *)(iVar1 + 0x98) == '\x01')) &&
     ((*(char *)(iVar1 + 0x99) != '\0' &&
      ((4 < (byte)(*(char *)(iVar1 + 0x7c) - 0xeU) || (6 < (byte)(*(char *)(iVar1 + 0x7e) - 0x17U)))
      )))) {
    iVar2 = x012_unit_path_to(a0);
    uVar3 = s1st_rand16();
    *(uint *)(iVar2 + 0x34) = (uVar3 & 0x3ff) * 0x100 + 0x8000;
    x012_path_dirs(a0,0x6061bdc);
    *(short *)(iVar1 + 0x82) = 0;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_C91C ((s32 (*)())FN1ST(0x0600C91C))
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define x006_request_refresh ((s32 (*)())0x06043D48)
#define FUN_0607042c ((s32 (*)())0x0607042C)
#define f_0605E8B0 ((s32 (*)())FN(0x0605E8B0))
#define f_060603C4 ((s32 (*)())FN(0x060603C4))
#define f_0606049C ((s32 (*)())FN(0x0606049C))
#define f_06060B90 ((s32 (*)())FN(0x06060B90))
#define f_060619D0 ((s32 (*)())FN(0x060619D0))
#undef f_0605E774
#undef f_0605EBEC
#undef f_0605EE28
#undef f_0605F0B0
#undef f_0605F758
#undef f_06060A08
undefined4 f_0605E4B8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E6D8(int param_1);
void f_0605E774(void);
void f_0605EBEC(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605ED54(int param_1);
undefined4 f_0605EE28(void);
void f_0605F0B0(void);
void f_0605F758(void);
int f_0605FC4C(short param_1,undefined4 param_2,undefined4 param_3);
undefined4 f_06060220(void);
void f_06060860(ushort *param_1,int param_2);
void f_06060A08(int *param_1);

ORIG(0x0605E4B8) undefined4 f_0605E4B8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = 0x3c;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    iVar1 = x002_get_unit_record(0x13);
    if (*(short *)(iVar1 + 0x82) < 1) {
      (*(volatile u32 *)0x06023B04) = 0x9a2;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9a1;
    }
    x012_e19(0x13,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a0;
    x012_e19(0x3c,0x80);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E6D8) undefined4 f_0605E6D8(int param_1)
{
  /* funcdiff: --stub 0605E8B0=0 */
  /* f_0605E8B0 is a 300-call cutscene tested on its own; on the grid it runs to the step limit (original and C stop in different places), which says nothing of this caller's work */
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  if (param_1 == 1) {
    iVar1 = x002_flag_test(0x280);
    uVar2 = 0;
    if (iVar1 == 0) {
      f_0605E8B0();
      x002_flag_set(0x280);
      iVar1 = ((s32 (*)())0x0605450C)(0x80);
      iVar3 = x002_get_unit_record(0x80);
      *(uint *)(iVar1 + 0xc) = (uint)*(byte *)(iVar3 + 0x7c) * 0x200000 + 0x100000;
      uVar2 = 1;
      *(uint *)(iVar1 + 0x14) = (uint)*(byte *)(iVar3 + 0x7e) * 0x200000 + 0x100000;
      *(dword *)(iVar1 + 0x3c) = 0x80000000;
      *(dword *)(iVar1 + 0x44) = 0x80000000;
      *(undefined4 *)(iVar1 + 0x2c) = 0;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

ORIG(0x0605E774) void f_0605E774(void)
{
  /* funcdiff: --stub 060603C4=0 */
  /* f_060603C4 (a LIB function, tested on its own) is compiled with another frame; the stack bytes it leaves behind (060A2055) are its work, not this function's */
  f_060603C4(0,0x2000,4,4);
  f_060603C4(0,0x2001,4,4);
  f_060603C4(0,0x2002,4,4);
  f_060603C4(1,0x2000,2,8);
  f_060603C4(1,0x2001,2,8);
  f_060603C4(1,0x2002,2,8);
  __asm__ volatile("");
  return;
}

ORIG(0x0605EBEC) void f_0605EBEC(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  (*(volatile u16 *)0x06064D5A) = 0x91d0;
  x002_cutscene_begin();
  x012_cell_taken(0xa0000,0x30);
  x012_ai_return_home_ex(0x1f00000,-1,0x3500000,1);
  x012_occ_clear();
  x012_unit_is_boss();
  x012_cost_fill(0x10);
  (*(volatile u32 *)0x06023B04) = 0x993;
  s1st_sound_cmd(0x24f);
  x012_cost_fill(0x3c);
  s1st_sound_cmd(0x250);
  x012_e19(0x87e,0x80);
  x012_e19(0,0x80);
  x012_e19(0x3c,0x80);
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED54) undefined4 f_0605ED54(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = f_06060B1C(0x4002);
  iVar2 = s1st_rand16();
  iVar2 = iVar2 >> 4;
  iVar3 = *(int *)(iVar1 + 0xc) + (iVar2 % 0x40) * 0x10000;
  *(int *)(param_1 + 0x3c) = iVar3;
  *(int *)(param_1 + 0xc) = iVar3;
  iVar2 = s1st_rand16();
  iVar2 = iVar2 >> 4;
  iVar3 = *(int *)(iVar1 + 0x10) - (iVar2 % 0x80) * 0x10000;
  *(int *)(param_1 + 0x40) = iVar3;
  *(int *)(param_1 + 0x10) = iVar3;
  iVar2 = s1st_rand16();
  iVar2 = iVar2 >> 4;
  iVar3 = *(int *)(iVar1 + 0x14) + (iVar2 % 0xb4 - 0x5a) * 0x10000;
  *(int *)(param_1 + 0x44) = iVar3;
  *(int *)(param_1 + 0x14) = iVar3;
  return 0;
}

ORIG(0x0605EE28) undefined4 f_0605EE28(void)
{
  /* funcdiff: --steps 2000000 */
  /* the grid's short default stops both versions inside the same wait loops at different places; funcdiff's own 2M steps run both to the same stop */
  u32 pipe_frame[32];   /* the force list is read into the first 124 bytes (the original frame is 4 bytes more: it keeps r14 for the loop counters) */
  short *psVar6;
  int iVar3;
  int iVar5;
  int iVar7;
  
  x002_cutscene_begin();
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfd000000;
  x012_ai_return_home_ex(0x1f00000,-1,0x2900000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  x012_cost_fill(0x3c);
  s1st_sound_cmd(0xf0);
  x002_flag_set(0x284);
  iVar7 = 0;
  x012_cost_fill(0x62);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x28);
  s1st_sound_cmd(0x241);
  x005_camera_shake(0x40000,-1);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x1e);
  s1st_fade_wait();
  x012_cost_fill(0x48);
  f_06060B50(0x4002,0x6061ea4);
  f_06060B50(0x2001,0x6061f40);
  f_06060B50(0x2002,0x6061f04);
  s1st_sound_cmd(0x227);
  x012_cost_fill(0x3c);
  do {
    iVar5 = iVar7 + 0x3e;
    x012_path_dirs(iVar5,0x60620f8);
    iVar3 = x012_unit_path_to(iVar5);
    *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
    iVar3 = x012_unit_path_to(iVar5);
    *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
    x012_cost_fill(4);
    iVar7 = iVar7 + 1;
  } while (iVar7 < 5);
  iVar3 = 0x81;
  do {
    ((s32 (*)())f_0605ECAC)((s16)((int)(short)iVar3));
    iVar3 = iVar3 + 1;
  } while (0xbb >= iVar3);
  iVar3 = bank_s1_force_list(1,pipe_frame);
  psVar6 = (short *)pipe_frame;
  iVar7 = 0;
  if (0 < iVar3) {
    do {
      ((s32 (*)())f_0605ECAC)((int)*psVar6);
      psVar6 = psVar6 + 1;
      iVar7 = iVar7 + 1;
    } while (iVar7 < iVar3);
  }
  iVar3 = 0;
  do {
    iVar7 = s1st_rand16();
    s1st_sound_cmd((iVar7 >> 4) % 4 + 0x224);
    iVar5 = s1st_rand16();
    iVar5 = iVar5 >> 4;
    x012_cost_fill(iVar5 % 0x10 + 8);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x14);
  iVar3 = x002_get_unit_record(0);
  if (*(short *)(iVar3 + 0x82) < 1) {
    x002_cutscene_end();
    return 2;
  }
  iVar3 = x002_get_unit_record(0x80);
  *(undefined2 *)(iVar3 + 0x82) = 0;
  x002_cutscene_end();
  return 1;
}

ORIG(0x0605F0B0) void f_0605F0B0(void)
{
  /* funcdiff: --stack-fill 0013 --stub 06014090=0,0602A330=0,0602A33C=0,06070000=0,06070060=0,060700E4=0,06070150=0x60e0000,06070168=0,06070180=0,0607018C=0,06070198=0,060701B0=0,060701E0=0,06070210=0,06070270=0,0607027C=0,06070288=0,06070294=0x60e0000,060702A0=0,060702B8=0,06070414=0,0607042C=0 --nargs 06014090=0,0602A330=0,0602A33C=0,06070000=1,06070060=1,060700E4=2,06070150=1,06070168=2,06070180=1,0607018C=3,06070198=1,060701B0=2,060701E0=2,06070210=2,06070270=0,0607027C=4,06070288=0,06070294=0,060702A0=4,060702B8=2,06070414=2,0607042C=1 --stub-captured */
  /* the cutscene's stubs (scene_test's automatic ones) and a filled stack: the force list (port thunk 6) can hold
   * fewer than three members besides 0x13, and the three-member list at +0x14 is then read unset, as the original
   * does (the test states' list is empty: three stack words as actor ids in both versions; 11 Nov 2026) */
  u32 pipe_frame[16];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  undefined2 *puVar2;
  undefined2 *a1;
  undefined1 *puVar3;
  int iVar4;
  dword dVar5;
  int iVar6;
  dword dVar7;
  short *psVar8;
  word *pwVar9;
  dword a3;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  int iVar14;
  int iVar15;
  undefined1 *puVar16;
  undefined1 *puVar17;
  undefined1 *puVar18;
  
  puVar3 = &(*(u8 *)((u8 *)pipe_frame + 0x0));
  psVar8 = (short *)&(*(u8 *)((u8 *)pipe_frame + 0x0));
  puVar16 = &(*(u8 *)((u8 *)pipe_frame + 0x0));
  puVar17 = &(*(u8 *)((u8 *)pipe_frame + 0x0));
  puVar10 = &(*(u8 *)((u8 *)pipe_frame + 0x0));
  puVar18 = &(*(u8 *)((u8 *)pipe_frame + 0x0));
  puVar11 = &(*(u8 *)((u8 *)pipe_frame + 0x0));
  puVar12 = &(*(u8 *)((u8 *)pipe_frame + 0x0));
  puVar13 = &(*(u8 *)((u8 *)pipe_frame + 0x0));
  x002_cutscene_begin();
  bank_s1_force_list(2,&(*(u8 *)((u8 *)pipe_frame + 0x0)));
  iVar6 = 0;
  iVar14 = 0;
  iVar4 = 0x18;
  do {
    sVar1 = *psVar8;
    if ((sVar1 == -1) || (iVar6 == 3)) break;
    if (sVar1 != 0x13) {
      *(short *)(puVar3 + 0x14) = sVar1;
      if (sVar1 < 0x3c) {
        *(short *)(iVar4 + 0x60622d8) = sVar1;
      }
      iVar4 = iVar4 + 0x18;
      puVar3 = puVar3 + 2;
      iVar6 = iVar6 + 1;
    }
    iVar14 = iVar14 + 1;
    psVar8 = psVar8 + 1;
  } while (iVar14 < 0x22);
  x012_battle_deploy(0x60622d8);
  a1 = (*(s16 *volatile *)0x0603CA80);
  pwVar9 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar9 = 0;
  puVar2 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar9 = 0xa4fb;
  *puVar2 = *a1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar4 = x012_occ_build(0x603ca80,(int)a1);
  *(undefined1 *)(iVar4 + 0x5d) = 0;
  dVar7 = 0x4d00000;
  iVar6 = 0;
  x012_ai_return_home_ex(0xf00000,0xfec00000,0x4d00000,0,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x006_request_refresh(4);
  (*(volatile u16 *)0x06064D5A) = 0xf7bd;
  iVar4 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x060668D4) = x012_unit_path_to(0x13,iVar4,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_cost_fill(0x1e,iVar4,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 1;
  x012_unit_has_held_triggers(0x13, 0x1);
  x012_cost_fill(0x18,iVar4,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 0;
  do {
    iVar14 = 1;
    x012_unit_has_held_triggers((int)*(short *)(puVar16 + 0x14), 0x1);
    iVar4 = iVar4 + 1;
    puVar16 = puVar16 + 2;
  } while (iVar4 < 3);
  x012_cost_fill(0x18,iVar14,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_e36(0x13,0);
  x012_unit_slot_param(0x13, -0x8000);
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x012_e19(0x13,0x80);
  iVar4 = 2;
  x012_unit_has_held_triggers(0x13, 0x2);
  x012_cost_fill(0x20,iVar4,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_e19(0x13,0x80);
  x012_e36(0x13,2);
  dVar7 = 0x4e80000;
  x012_AI(0x13,0xf00000,0x4e80000,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)));
  x012_unit_slot_flags(0x13);
  iVar4 = 1;
  x012_e36(0x13,1);
  x012_cost_fill(0x10,iVar4,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 0;
  do {
    iVar14 = 3;
    x012_unit_has_held_triggers(0x13, 0x3);
    x012_cost_fill(8,iVar14,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar5 = 0x6062194;
    f_06060B50(0x1f2, 0x6062194);
    f_06060B90(0x1f2);
    x012_cost_fill(0x10,dVar5,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    iVar4 = iVar4 + 1;
  } while (iVar4 < 4);
  iVar4 = 0;
  x012_unit_slot_param(0x13, 0x0);
  x012_cost_fill(0x10,iVar4,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 0;
  do {
    iVar14 = 0;
    x012_unit_slot_param((int)*(short *)(puVar17 + 0x14), 0x0);
    iVar4 = iVar4 + 1;
    puVar17 = puVar17 + 2;
  } while (iVar4 < 3);
  x012_cost_fill(0x10,iVar14,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_e36(0x13,1);
  dVar5 = 0x6062128;
  x012_path_dirs(0x13,0x6062128,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  s1st_sound_cmd(0xf2);
  iVar14 = 8;
  x012_cost_fill(8,dVar5,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = x012_occ_build();
  *(dword *)(iVar4 + 0x38) = 0x8000;
  iVar4 = x012_occ_build();
  *(dword *)(iVar4 + 0x34) = 0x40000;
  x012_ai_return_home_ex(0xd00000,0xfee00000,0x5b00000,1,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar14 = 0;
  iVar6 = 0x40;
  x012_occ_get(0xc0000,0x260000, 0x40, 0x0);
  x012_occ_clear();
  s1st_sound_cmd(0x21f);
  iVar4 = 0x10;
  x005_camera_shake(0x10000,0x10);
  x012_cost_fill(0x10,iVar4,iVar6,iVar14,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 0x10;
  x005_camera_shake(0x20000,0x10);
  x012_cost_fill(0x10,iVar4,iVar6,iVar14,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 0x10;
  x005_camera_shake(0x30000,0x10);
  x012_cost_fill(0x10,iVar4,iVar6,iVar14,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x002_flag_set(0x2a0);
  x002_flag_clear(0x2a1);
  x012_cost_fill(0x30,iVar4,iVar6,iVar14,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 0x10;
  x005_camera_shake(0x50000,0x10);
  x012_cost_fill(0x10,iVar4,iVar6,iVar14,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x002_flag_set(0x2a1);
  x002_flag_clear(0x2a2);
  x012_cost_fill(0x20,iVar4,iVar6,iVar14,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x002_flag_set(0x2a2);
  x002_flag_clear(0x2a3);
  x012_cost_fill(0x20,iVar4,iVar6,iVar14,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x002_flag_set(0x2a3);
  x002_flag_clear(0x2a4);
  iVar15 = 0;
  x002_flag_set(0x2a5);
  x012_cost_fill(0x10,iVar4,iVar6,iVar14,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 0x10;
  x005_camera_shake(0x20000,0x10);
  x012_cost_fill(8,iVar4,iVar6,iVar14,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  do {
    x012_unit_slot_param((int)*(short *)(puVar10 + 0x14), 0x2800);
    iVar15 = iVar15 + 1;
    puVar10 = puVar10 + 2;
  } while (2 >= iVar15);
  x012_ai_return_home_ex
            (0x3900000,0xff500000,0x5d00000,(uint)(2 < iVar15),(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar14 = 0xb4;
  iVar15 = 0;
  x012_occ_get(0xfff40000,0xfff60000, 0xb4, 0x0);
  iVar4 = 0x10;
  x005_camera_shake(0x10000,0x10);
  s1st_sound_cmd(0x220);
  x012_cost_fill(8,iVar4,iVar14,iVar15,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar6 = 0x10;
  x005_camera_shake(0,0x10);
  x012_cost_fill(0x10,iVar6,iVar14,iVar15,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  s1st_sound_cmd(0x228);
  iVar4 = 0xd8;
  x012_cost_fill(0xd8,iVar6,iVar14,iVar15,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_unit_move_range();
  dVar7 = 0x4f00000;
  iVar6 = 1;
  x012_ai_return_home_ex(0xf00000,0xfe900000,0x4f00000,1,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_cell_taken(0xffb00000,0x40);
  x012_occ_clear();
  iVar4 = 0x4000;
  x012_unit_slot_param(0x13, 0x4000);
  x012_cost_fill(0x10,iVar4,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 0;
  do {
    iVar14 = -0x8000;
    x012_unit_slot_param((int)*(short *)(puVar18 + 0x14), -0x8000);
    iVar4 = iVar4 + 1;
    puVar18 = puVar18 + 2;
  } while (iVar4 < 3);
  x012_cost_fill(0x10,iVar14,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 3;
  x012_unit_has_held_triggers(0x13, 0x3);
  x012_cost_fill(0x18,iVar4,dVar7,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  s1st_sound_cmd(0x24f);
  iVar4 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  iVar6 = (*(volatile u32 *)0x060668EC);
  a3 = 0x80000000;
  *(short *)((*(volatile u32 *)0x060668EC) + 8) = (short)iVar4;
  iVar4 = (*(volatile u32 *)0x060668D4);
  dVar5 = 0x6062214;
  *(undefined4 *)(iVar6 + 0xc) = *(undefined4 *)((*(volatile u32 *)0x060668D4) + 0xc);
  *(dword *)(iVar6 + 0x3c) = 0x80000000;
  *(dword *)(iVar6 + 0x10) = *(int *)(iVar4 + 0x10) - 0x220000;
  *(dword *)(iVar6 + 0x40) = 0x80000000;
  *(dword *)(iVar6 + 0x14) = *(int *)(iVar4 + 0x14) - 0x80000;
  *(dword *)(iVar6 + 0x44) = 0x80000000;
  FUN_06070414(iVar6, dVar5);
  FUN_0607042c((*(volatile u32 *)0x060668EC));
  s1st_sound_cmd(0x250);
  x012_cost_fill(0x10,dVar5,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  dVar5 = 0x606226c;
  FUN_06070414((*(volatile u32 *)0x060668EC), 0x606226c);
  x012_cost_fill(0x1e,dVar5,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_e36(0x13,1);
  dVar5 = 0x6062158;
  x012_path_dirs(0x13,0x6062158,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_ai_return_home(0x13,dVar5,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)));
  iVar4 = 1;
  x012_unit_has_held_triggers(0x13, 0x1);
  x012_cost_fill(0x18,iVar4,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_unit_slot_param(0x13, 0x0);
  x012_e19(0x13,0x80);
  iVar4 = 2;
  x012_unit_has_held_triggers(0x13, 0x2);
  x012_cost_fill(0x20,iVar4,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_e19(0x13,0x80);
  x012_unit_slot_param(0x13, 0x4000);
  iVar4 = 0;
  do {
    iVar6 = 1;
    x012_unit_has_held_triggers((int)*(short *)(puVar11 + 0x14), 0x1);
    iVar4 = iVar4 + 1;
    puVar11 = puVar11 + 2;
  } while (iVar4 < 3);
  x012_cost_fill(0x20,iVar6,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 1;
  x012_unit_has_held_triggers(0x13, 0x1);
  x012_cost_fill(0x18,iVar4,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_e19(0x13,0x80);
  x012_e36(0x13,1);
  dVar5 = 0x6061f8c;
  x012_path_dirs(0x13,0x6061f8c,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_cost_fill(0x20,dVar5,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  x012_cell_taken(0xffc80000,0x30);
  iVar4 = 0;
  do {
    iVar6 = 0x4000;
    x012_unit_slot_param((int)*(short *)(puVar12 + 0x14), 0x4000);
    iVar4 = iVar4 + 1;
    puVar12 = puVar12 + 2;
  } while (iVar4 < 3);
  x012_cost_fill(0x40,iVar6,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 0;
  do {
    iVar6 = 1;
    x012_unit_has_held_triggers((int)*(short *)(puVar13 + 0x14), 0x1);
    iVar4 = iVar4 + 1;
    puVar13 = puVar13 + 2;
  } while (iVar4 < 3);
  x012_cost_fill(0x20,iVar6,dVar7,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  iVar4 = 0;
  do {
    psVar8 = ((short *)((u8 *)pipe_frame + 0x14)) + iVar4;
    x012_e36((int)*psVar8,2);
    x012_AI((int)*psVar8,0xe00000,0x5300000,a3,(*(int *)((u8 *)pipe_frame + 0x0)));
    x012_unit_slot_flags((int)*psVar8);
    x012_e36((int)*psVar8,1);
    x012_e36((int)*psVar8,2);
    x012_AI((int)*psVar8,0xe00000,0x6500000,a3,(*(int *)((u8 *)pipe_frame + 0x0)));
    iVar4 = iVar4 + 1;
  } while (iVar4 < 3);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605F758) void f_0605F758(void)
{
  /* funcdiff: --steps 2000000 */
  /* the grid's short default stops both versions inside the same wait loops at different places; with funcdiff's own 2M steps original and C run to the same stop in all 12 runs */
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  x002_cutscene_begin();
  x012_ai_strategy_magic((*(volatile u32 *)0x06061BD8),1);
  x012_occ_clear();
  (*(volatile u32 *)0x06023B04) = 0x98d;
  x012_e19((*(volatile u32 *)0x06061BD8),0x80);
  do {
    iVar1 = x002_get_unit_record(iVar2 + 0x80);
    if ((((iVar1 != 0) && (*(char *)(iVar1 + 0x98) == '\x04')) && (0 < *(short *)(iVar1 + 0x82))) &&
       (*(char *)(iVar1 + 0x97) != '\0')) {
      x012_ai_move_and_act(iVar2 + 0x80);
      *(short *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x3c);
  iVar2 = 0;
  x012_ai_move_and_act((*(volatile u32 *)0x06061BD8));
  x012_ai_return_home_ex(-1,-1,-1,0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  do {
    if ((*(s16 *volatile *)0x0602A360)[iVar2] == -1) break;
    x002_depot_add((int)(*(s16 *volatile *)0x0602A360)[iVar2]);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 10);
  *(*(s16 *volatile *)0x0602A360) = 0xffff;
  return;
}

ORIG(0x0605FC4C) int f_0605FC4C(short param_1,undefined4 param_2,undefined4 param_3)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,06070024=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,06070024=3,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  short sVar2;
  int iVar1;
  
  sVar2 = f_06061388(1,0);
  if (sVar2 < 1) {
    f_06061388(0,0);
    iVar1 = -1;
  }
  else {
    s1st_wait_frames(10);
    sVar2 = f_0605FD4C((s16)((int)param_1),param_3,0);
    iVar1 = (int)sVar2;
    f_06061388(0,0);
  }
  return iVar1;
}

ORIG(0x06060220) undefined4 f_06060220(void)
{
  /* funcdiff: --nargs 0600FF80=1 */
  /* 0600FF80 sets the SR interrupt mask from r4 alone; r5-r7 are leftovers of the code before it */
  int a0;
  
  f_060600D4();
  s1st_task_add(FN(0x06060A70),0x100);
  (*(volatile u32 *)0x060668EC) = x005_obj_alloc();
  if ((*(volatile u32 *)0x060668EC) != 0) {
    *(undefined1 *)((*(volatile u32 *)0x060668EC) + 0x5c) = 2;
    a0 = (*(volatile u32 *)0x060668EC);
    *(dword *)((*(volatile u32 *)0x060668EC) + 0x10) = 0xd8f00000;
    *(dword *)(a0 + 0x40) = 0x80000000;
    *(dword *)(a0 + 0x58) = 0x6064d60;
    x005_obj_set_script(a0,0x6064cb0);
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x01') {
    s1st_task_add(FN(0x060601CC),10);
  }
  else if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    x002_flag_clear(0x2a1);
    x002_flag_clear(0x2a2);
    x002_flag_clear(0x2a3);
    x002_flag_clear(0x2a4);
    s1st_wait_frames(1);
    x002_flag_set(0x2a1);
    x002_flag_set(0x2a2);
    x002_flag_set(0x2a3);
    x002_flag_set(0x2a4);
    f_060619D0();
  }
  return 0;
}

ORIG(0x06060860) void f_06060860(ushort *param_1,int param_2)
{
  /* funcdiff: --steps 2000000 */
  /* the grid's short default stops both versions inside the same loop at different places; funcdiff's own 2M steps run both to the same stop */
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = x002_flag_test(0x113);
  if (iVar3 != 1) {
    s1st_15620();
    sVar1 = *(short *)((*(volatile u32 *)0x06066910) + 0x10);
    uVar2 = *param_1;
    while (uVar2 != 0xffff) {
      if (-1 < (short)*param_1) {
        s1st_CC60(param_2 + 4);
        (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0;
        (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0;
        (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0;
        iVar4 = *(int *)(param_2 + 0x34);
        iVar3 = sVar1 * 0x20000;
        if ((*param_1 & 0x2000) != 0) {
          iVar3 = *(int *)(iVar4 + 0x18);
        }
        iVar3 = s1st_C91C((int)&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),iVar3);
        if ((((-1 < iVar3) && (*(short *)(iVar4 + 0x68) == 0)) &&
            (iVar3 = *(int *)(iVar4 + 0x58), iVar3 != 0)) && (iVar3 - 0x200001U < 0x5eeffff)) {
          s1st_slPutPolygon(iVar3);
        }
      }
      param_1 = param_1 + 4;
      param_2 = param_2 + 0x38;
      uVar2 = *param_1;
    }
    s1st_15650();
  }
  return;
}

ORIG(0x06060A08) void f_06060A08(int *param_1)
{
  /* funcdiff: --stub 0606049C=0 */
  /* f_0606049C builds one object per entry and is tested on its own; here its call arguments (five, the last on the stack) are what this loop does */
  int iVar1;
  
  if (((int)*(*(s8 *volatile *)0x06066910) & 0x80U) == 0) {
    (*(volatile u32 *)0x06066AA8) = 0x29210c;
  }
  else {
    (*(volatile u32 *)0x06066AA8) = 0x60a000c;
  }
  iVar1 = *param_1;
  (*(volatile u32 *)0x06066AAC) = param_1;
  while (iVar1 != 0) {
    f_0606049C(*param_1,param_1[1],param_1[2],param_1[3],param_1[4]);
    param_1 = param_1 + 5;
    iVar1 = *param_1;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E8B0
void f_0605E8B0(void);

ORIG(0x0605E8B0) void f_0605E8B0(void)
{
  int iVar1;
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x985;
  s1st_sound_cmd(0xf0);
  x012_cost_fill(0x1e);
  s1st_task_add(FN(0x0605E7D8),0x100);
  x012_cost_fill(0x3c);
  iVar1 = x012_occ_build();
  *(undefined4 *)(iVar1 + 0x38) = 0x3333;
  *(dword *)(iVar1 + 0x34) = 0x40000;
  x012_ai_return_home_ex(0x900000,0xffc00000,0x1500000,1);
  x012_cell_taken(0xa0000,0x30);
  x012_unit_is_boss();
  x012_occ_get(0xfff20000,0,0x20,0);
  x012_occ_clear();
  x012_cost_fill(0x1e);
  x012_e19(0,0x80);
  f_06060B50(0x2000, 0x6061c18);
  s1st_sound_cmd(0x233);
  x012_cost_fill(0x20);
  s1st_sound_cmd(0x16);
  x012_cost_fill(0x34);
  s1st_task_remove(FN(0x0605E7D8));
  x012_ai_return_home_ex(0x1f80000,0xffd00000,0x1d80000,1);
  x012_occ_get(0x1a0000,0xffba0000,0x48,0);
  x012_occ_clear();
  f_06060B90(0x2000);
  s1st_sound_cmd(0x241);
  x012_cost_fill(0x20);
  f_06060B50(0x2002,0x6061d6c);
  f_0605E808(2);
  f_06060B90(0x2002);
  ((s32 (*)())f_0605E878)();
  f_060603C4(0,0x2002,4,4);
  f_060603C4(1,0x2002,2,8);
  f_06060B50(0x2001,0x6061ca4);
  f_0605E808(1);
  f_06060B90(0x2001);
  ((s32 (*)())f_0605E878)();
  f_060603C4(0,0x2001,4,4);
  f_060603C4(1,0x2001,2,8);
  x012_cost_fill(0x30);
  s1st_sound_cmd(0x241);
  f_06060B50(0x2000, 0x6061c48);
  x012_cost_fill(0x32);
  f_0605E808(0);
  f_06060B90(0x2000);
  f_060603C4(0,0x2000,4,4);
  f_060603C4(1,0x2000, 0x2, 0x8);
  x012_e19(0x3c,0x80);
  f_06060B50(0x4002,0x6061e40);
  f_06060B50(0x2002,0x6061df8);
  f_06060B50(0x2001, 0x6061d24);
  x012_cost_fill(0x10);
  x005_camera_shake(0x20000,0x10);
  x012_cost_fill(0x1e);
  x005_camera_shake(0x30000,0x10);
    s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x012_cost_fill(6);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_06060B90(0x4002);
    s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x012_cost_fill(6);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x012_cost_fill(0x20);
  f_06060B50(0x4002, 0x6061e80);
  x012_cost_fill(0x10);
  x005_camera_shake(0,0x10);
  x012_cost_fill(0x20);
  x012_occ_get(0xfff40000,0,0x30,0);
  x012_e19(0x87e,0x80);
  s1st_sound_cmd(0xf1);
  x012_e19(0x87e,0x80);
  x012_e19(0x3c,0x80);
  x012_e19(0x87e,0x80);
  x012_e19(0x87e,0x80);
  RS_PLAY(0x22);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define f_06060938 ((s32 (*)())FN(0x06060938))
#undef f_0606049C
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) int f_0605F87C(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4,undefined2 *param_5);
int f_0606049C(ushort *param_1,ushort *param_2,int param_3,int param_4,int param_5);
void f_06060738(short *param_1,int param_2);
undefined4 f_06060C78(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);

ORIG(0x0605F87C) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) int f_0605F87C(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4,undefined2 *param_5)
{
  short sVar2;
  int iVar1;
  int a0;
  
  a0 = (int)param_1;
  (*(volatile u16 *)0x06066AB0) = 0;
  switch(a0) {
  case 0x80:
    sVar2 = ((s32 (*)())f_06060C78)((s16)(a0), param_2, param_3, param_4, param_5);
    return (int)sVar2;
  case 0x81:
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 2) goto LAB_0605f930;
    iVar1 = x012_AI(0,0,0,0,0);
    if ((short)iVar1 == 0) {
      iVar1 = 0xf;
      goto LAB_0605fa18;
    }
    goto LAB_0605fa14;
  case 0x82:
  case 0x84:
  case 0x86:
    if (1 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
      (*(volatile u16 *)0x06066AB0) = 0;
      return 0;
    }
LAB_0605f930:
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    *param_5 = 0xffff;
    param_5[1] = 0xffff;
    return 1;
  case 0x83:
  case 0x85:
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 2) goto LAB_0605f930;
    iVar1 = x002_get_unit_record(0x81);
    sVar2 = *(short *)(iVar1 + 0x82);
    break;
  default:
    goto switchD_0605f8a2_caseD_87;
  case 0x89:
  case 0x8a:
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 3) {
LAB_0605f9a0:
      *param_4 = 99;
      param_4[3] = 0;
      param_4[4] = 0xffff;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      return 1;
    }
    iVar1 = x002_get_unit_record(0x8b);
    sVar2 = *(short *)(iVar1 + 0x82);
    break;
  case 0x8b:
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 3) goto LAB_0605f9a0;
    iVar1 = x012_AI(1,0,0,0,0);
    if ((short)iVar1 != 0) goto LAB_0605fa14;
    iVar1 = 0xf;
    goto LAB_0605fa18;
  case 0x8c:
    iVar1 = x002_get_unit_record(0x88);
    sVar2 = *(short *)(iVar1 + 0x82);
  }
  iVar1 = 0xf;
  if (0 < sVar2) {
LAB_0605fa14:
    iVar1 = 0;
  }
LAB_0605fa18:
  x012_unit_set_ai_mode((s16)(a0),iVar1);
switchD_0605f8a2_caseD_87:
  return 0;
}

ORIG(0x0606049C) int f_0606049C(ushort *param_1,ushort *param_2,int param_3,int param_4,int param_5)
{
  /* funcdiff: --steps 2000000 --args 0x60E0000,0x60E1000,0x10000,0x20000,0x30000;0x60E0000,0x60E1000,0,0x7000000,0xFFFF0000 --set 060E0000=FFFE,060E0002=0000,060E0004=00112233,060E0008=0001,060E000A=FF,060E000C=00445566,060E0010=2002,060E0012=05,060E0014=00778899,060E0018=FFFF */
  /* the grid's junk list pointers never reach the 0xFFFF end of a real list, so both versions stop in the loop at different places; this list (the 0xFFFE kind, a record of each table, end) and its output records sit in scratch memory */
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  undefined4 *puVar1;
  int iVar2;
  uint *puVar3;
  
  if (*param_1 == 0xffff) {
    iVar2 = -1;
  }
  else {
    (*(undefined2 * *)((u8 *)pipe_frame + 0x24)) = &(*(undefined2 *)((u8 *)pipe_frame + 0x18));
    (*(int *)((u8 *)pipe_frame + 0x20)) = param_3;
    (*(int *)((u8 *)pipe_frame + 0x2C)) = param_4;
    do {
      puVar1 = (undefined4 *)x005_obj_alloc();
      if (puVar1 == (undefined4 *)0x0) {
        *param_1 = 0xfffd;
      }
      else {
        *(undefined4 **)(param_2 + 0x1a) = puVar1;
        *param_2 = *param_1;
        *(undefined1 *)(param_2 + 1) = *(undefined1 *)(param_1 + 1);
        *(undefined1 *)((int)param_2 + 3) = 0;
        if (*param_1 == 0xfffe) {
          puVar1[0x16] = 0;
          puVar1[3] = (*(int *)((u8 *)pipe_frame + 0x20));
          puVar1[4] = (*(int *)((u8 *)pipe_frame + 0x2C));
          puVar1[5] = param_5;
          puVar1[0xf] = (*(int *)((u8 *)pipe_frame + 0x20));
          puVar1[0x10] = (*(int *)((u8 *)pipe_frame + 0x2C));
          puVar1[0x11] = param_5;
          *(undefined2 *)((int)puVar1 + 6) = 0;
          *(word *)(puVar1 + 2) = 0x8000;
          *(undefined2 *)((int)puVar1 + 10) = 0;
          puVar1[7] = 0x10000;
          puVar1[8] = 0x10000;
          puVar1[9] = 0x10000;
          *puVar1 = *(undefined4 *)(param_1 + 2);
          *(undefined2 *)(puVar1 + 1) = 0;
          *(undefined1 *)(puVar1 + 0x17) = 3;
          puVar1[0x14] = (*(int *)((u8 *)pipe_frame + 0x2C));
        }
        else {
          iVar2 = (*(volatile u32 *)0x0606690C);
          if ((*param_1 & 0x2000) != 0) {
            iVar2 = (*(volatile u32 *)0x06066AA8);
          }
          puVar3 = (uint *)(iVar2 + ((int)(short)*param_1 & 0xdfffU) * 0x3c);
          if ((*(ushort *)((int)puVar3 + 0x3a) & 8) != 0) {
            *(byte *)((int)param_2 + 3) = *(byte *)((int)param_2 + 3) | 1;
          }
          (*(uint *)((u8 *)pipe_frame + 0x28)) = *puVar3;
          *puVar3 = (*(uint *)((u8 *)pipe_frame + 0x28)) | 0x80000000;
          if (*(char *)(param_1 + 1) == -1) {
            (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar3 + 8) * -0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*(short *)((int)puVar3 + 0x22) << 0x10;
            (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar3 + 9) * -0x10000;
            *(*(undefined2 * *)((u8 *)pipe_frame + 0x24)) = *(undefined2 *)((int)puVar3 + 0x26);
            (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)(puVar3 + 10) + 0x8000;
          }
          else {
            (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar3 + 8) * -0x10000 - (*(int *)((u8 *)pipe_frame + 0x20));
            (*(int *)((u8 *)pipe_frame + 0x4)) = *(short *)((int)puVar3 + 0x22) * 0x10000 - (*(int *)((u8 *)pipe_frame + 0x2C));
            (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar3 + 9) * -0x10000 - param_5;
            s1st_15676();
            s1st_09ADC(-0x8000);
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
            s1st_15650();
            *(*(undefined2 * *)((u8 *)pipe_frame + 0x24)) = *(undefined2 *)((int)puVar3 + 0x26);
            (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)(puVar3 + 10);
          }
          (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(undefined2 *)((int)puVar3 + 0x2a);
          (*(uint *)((u8 *)pipe_frame + 0xC)) = puVar3[0xb];
          (*(uint *)((u8 *)pipe_frame + 0x10)) = puVar3[0xc];
          (*(uint *)((u8 *)pipe_frame + 0x14)) = puVar3[0xd];
          puVar1[3] = (*(int *)((u8 *)pipe_frame + 0x0));
          puVar1[4] = (*(int *)((u8 *)pipe_frame + 0x4));
          puVar1[5] = (*(int *)((u8 *)pipe_frame + 0x8));
          *(undefined2 *)((int)puVar1 + 6) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x24));
          *(short *)(puVar1 + 2) = (*(short *)((u8 *)pipe_frame + 0x1A));
          *(undefined2 *)((int)puVar1 + 10) = (*(undefined2 *)((u8 *)pipe_frame + 0x1C));
          puVar1[7] = (*(uint *)((u8 *)pipe_frame + 0xC));
          puVar1[8] = (*(uint *)((u8 *)pipe_frame + 0x10));
          puVar1[9] = (*(uint *)((u8 *)pipe_frame + 0x14));
          puVar1[0x16] = (*(uint *)((u8 *)pipe_frame + 0x28)) & 0x7fffffff;
          *puVar1 = *(undefined4 *)(param_1 + 2);
          *(undefined2 *)(puVar1 + 1) = 0;
          *(undefined1 *)(puVar1 + 0x17) = 3;
          puVar1[0xf] = puVar1[3];
          puVar1[0x10] = puVar1[4];
          puVar1[0x11] = puVar1[5];
          puVar1[0x14] = puVar1[4];
          *(undefined2 *)(puVar1 + 0x1a) = 0;
        }
      }
      param_1 = param_1 + 4;
      iVar2 = (int)(short)*param_1;
      param_2 = param_2 + 0x1c;
    } while (iVar2 != -1);
  }
  return iVar2;
}

ORIG(0x06060738) void f_06060738(short *param_1,int param_2)
{
  /* funcdiff: --steps 2000000 --args 0x60E0000,0x60E1000,0,0 --set 060E0000=0000,060E0008=FFFD,060E0010=0001,060E0018=FFFF,060E1002=FF,060E1003=00,060E1034=060E2000,060E1072=01,060E1073=01,060E10A4=060E2100,060E2006=1234,060E2008=0456,060E200A=0789,060E200C=000100000002000000030000,060E201C=000400000005000000060000,060E2100=00000000,060E2106=2345,060E2108=0567,060E210A=089A,060E210C=000700000008000000090000,060E211C=000A0000000B0000000C0000 */
  /* the grid's junk list pointers never reach the -1 end of a real list, so both versions stop in the loop at different places; this list (id 0, a skipped -3, id 1, end) sits in scratch memory with the two objects it walks, one linked and adding the angle */
  u32 pipe_frame[9];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar2;
  int iVar3;
  
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x20)) = (int)(short)iVar1;
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  if (*param_1 != -1) {
    sVar2 = *param_1;
    iVar1 = param_2;
    do {
      if (sVar2 != -3) {
        iVar3 = *(int *)(iVar1 + 0x34);
        (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = *(undefined4 *)(iVar3 + 0xc);
        (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = *(undefined4 *)(iVar3 + 0x10);
        (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = *(undefined4 *)(iVar3 + 0x14);
        (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = *(undefined2 *)(iVar3 + 6);
        (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)(iVar3 + 8);
        (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(undefined2 *)(iVar3 + 10);
        (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = *(undefined4 *)(iVar3 + 0x1c);
        (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = *(undefined4 *)(iVar3 + 0x20);
        (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = *(undefined4 *)(iVar3 + 0x24);
        s1st_15620();
        if (*(char *)(iVar1 + 2) != -1) {
          s1st_CC60(param_2 + *(char *)(iVar1 + 2) * 0x38 + 4);
        }
        if (*(char *)(iVar1 + 3) != '\0') {
          (*(short *)((u8 *)pipe_frame + 0x1A)) = (*(short *)((u8 *)pipe_frame + 0x1A)) + (short)(*(int *)((u8 *)pipe_frame + 0x20));
        }
        f_06060938(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)),&(*(undefined4 *)((u8 *)pipe_frame + 0xC)));
        s1st_0A274(iVar1 + 4);
        s1st_15650();
      }
      param_1 = param_1 + 4;
      sVar2 = *param_1;
      iVar1 = iVar1 + 0x38;
    } while (sVar2 != -1);
  }
  return;
}

ORIG(0x06060C78) undefined4 f_06060C78(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  /* funcdiff: --steps 2000000 */
  /* the grid's short default stops both versions inside the same loop at different places; funcdiff's own 2M steps run both to the same stop */
  u32 pipe_frame[188];   /* the stack locals at Ghidra's offsets */
  byte bVar1;
  bool bVar2;
  int iVar3;
  short sVar4;
  short *psVar5;
  int iVar6;
  int iVar7;
  
  (*(int *)((u8 *)pipe_frame + 0x2EC)) = (int)param_1;
  iVar3 = x002_get_unit_record((*(int *)((u8 *)pipe_frame + 0x2EC)));
  iVar6 = 0;
  do {
    ((char *)((u8 *)pipe_frame + 0x0))[iVar6] = '\x01';
    iVar6 = (int)(short)((short)iVar6 + 1);
  } while (iVar6 < 3);
  if ((*(byte *)(iVar3 + 0x46) & 0x40) != 0) {
    ((char *)((u8 *)pipe_frame + 0x0))[0] = '\0';
  }
  if (((int)(char)*(byte *)(iVar3 + 0x46) & 0x80U) != 0) {
    ((char *)((u8 *)pipe_frame + 0x0))[1] = '\0';
  }
  iVar3 = x002_get_unit_record((*(int *)((u8 *)pipe_frame + 0x2EC)));
  bVar1 = *(byte *)(iVar3 + 2);
  if (bVar1 == 1) {
    iVar3 = x002_get_unit_record((*(int *)((u8 *)pipe_frame + 0x2EC)));
    *(undefined1 *)(iVar3 + 2) = 2;
    if (((char *)((u8 *)pipe_frame + 0x0))[1] == '\x01') {
      sVar4 = ((s32 (*)())f_060611C0)((*(int *)((u8 *)pipe_frame + 0x2EC)),0xf,0x11,3,3,param_4 + 4,0);
      param_4[3] = sVar4;
      *param_4 = 1;
      param_4[1] = 0x2e;
      param_4[2] = 1;
      param_4[(short)param_4[3] + 4] = 0xffff;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      f_06061388(0,1);
      return 1;
    }
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      iVar3 = x002_get_unit_record((*(int *)((u8 *)pipe_frame + 0x2EC)));
      *(undefined1 *)(iVar3 + 2) = 1;
      if (((char *)((u8 *)pipe_frame + 0x0))[0] == '\x01') {
        iVar3 = 0;
        (*(short * *)((u8 *)pipe_frame + 0x2E8)) = ((short *)((u8 *)pipe_frame + 0x4));
        do {
          sVar4 = ((s32 (*)())f_060611C0)((*(int *)((u8 *)pipe_frame + 0x2EC)),(int)(short)(*(short *)(iVar3 * 2 + 0x6064e68) + 0xf),
                             (int)(short)(*(short *)(iVar3 * 2 + 0x6064e6e) + 3),1,0x1b,
                             (int)((u8 *)(*(short * *)((u8 *)pipe_frame + 0x2E8)) + iVar3 * 0x92),0);
          ((short *)((u8 *)pipe_frame + 0x24C))[iVar3] = sVar4;
          iVar3 = (int)(short)((short)iVar3 + 1);
        } while (iVar3 < 3);
        ((short *)((u8 *)pipe_frame + 0x24C))[3] = 0;
        ((short *)((u8 *)pipe_frame + 0x24C))[3] = ((short *)((u8 *)pipe_frame + 0x24C))[3] + (short)((s32 (*)())f_060611C0)((*(int *)((u8 *)pipe_frame + 0x2EC)),0xc,0x16,1,8,(int)((short *)((u8 *)pipe_frame + 0x1BA) + ((short *)((u8 *)pipe_frame + 0x24C))[3]),0);
        ((short *)((u8 *)pipe_frame + 0x24C))[3] = ((short *)((u8 *)pipe_frame + 0x24C))[3] + (short)((s32 (*)())f_060611C0)((*(int *)((u8 *)pipe_frame + 0x2EC)),0xd,0x11,1,6,(int)((short *)((u8 *)pipe_frame + 0x1BA) + ((short *)((u8 *)pipe_frame + 0x24C))[3]),0);
        ((short *)((u8 *)pipe_frame + 0x24C))[3] = ((short *)((u8 *)pipe_frame + 0x24C))[3] + (short)((s32 (*)())f_060611C0)((*(int *)((u8 *)pipe_frame + 0x2EC)),0xe,0x11,1,1,(int)((short *)((u8 *)pipe_frame + 0x1BA) + ((short *)((u8 *)pipe_frame + 0x24C))[3]),0);
        sVar4 = 0;
        do {
          iVar3 = s1st_rand_n(4);
          iVar6 = (int)(short)iVar3;
          iVar7 = 0;
          if (((short *)((u8 *)pipe_frame + 0x24C))[iVar6] != 0) {
            bVar2 = false;
            if (0 < ((short *)((u8 *)pipe_frame + 0x24C))[iVar6]) {
              do {
                if (((short *)((u8 *)pipe_frame + 0x4))[iVar6 * 0x49 + iVar7] < 0x80) {
                  bVar2 = true;
                  break;
                }
                iVar7 = (int)(short)((short)iVar7 + 1);
              } while (iVar7 < ((short *)((u8 *)pipe_frame + 0x24C))[iVar6]);
            }
            if (bVar2) {
              iVar7 = 0;
              if (0 < ((short *)((u8 *)pipe_frame + 0x24C))[iVar6]) {
                do {
                  param_4[iVar7 + 4] = ((short *)((u8 *)pipe_frame + 0x4))[iVar6 * 0x49 + iVar7];
                  iVar7 = (int)(short)((short)iVar7 + 1);
                } while (iVar7 < ((short *)((u8 *)pipe_frame + 0x24C))[iVar6]);
              }
              *param_4 = 1;
              param_4[1] = 0x2f;
              param_4[2] = 1;
              sVar4 = ((short *)((u8 *)pipe_frame + 0x24C))[iVar6];
              iVar3 = (int)(short)((short)iVar3 + 2);
              param_4[3] = sVar4;
              goto LAB_06061126;
            }
          }
          sVar4 = sVar4 + 1;
        } while (sVar4 < 0x1e);
      }
    }
  }
  else if (bVar1 == 2) {
    iVar3 = x002_get_unit_record((*(int *)((u8 *)pipe_frame + 0x2EC)));
    *(undefined1 *)(iVar3 + 2) = 0;
    ((short *)((u8 *)pipe_frame + 0x24C))[0] = bank_s1_force_list(1,((short *)((u8 *)pipe_frame + 0x4)));
    ((short *)((u8 *)pipe_frame + 0x24C))[1] = 0;
    iVar3 = 0;
    if (0 < ((short *)((u8 *)pipe_frame + 0x24C))[0]) {
      do {
        iVar6 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x4))[iVar3]);
        if (0 < *(short *)(iVar6 + 0x82)) {
          ((short *)((u8 *)pipe_frame + 0x96))[((short *)((u8 *)pipe_frame + 0x24C))[1]] = ((short *)((u8 *)pipe_frame + 0x4))[iVar3];
          ((short *)((u8 *)pipe_frame + 0x24C))[1] = ((short *)((u8 *)pipe_frame + 0x24C))[1] + 1;
        }
        iVar3 = (int)(short)((short)iVar3 + 1);
      } while (iVar3 < ((short *)((u8 *)pipe_frame + 0x24C))[0]);
    }
    if (0 < ((short *)((u8 *)pipe_frame + 0x24C))[0]) {
      iVar3 = s1st_rand_n((int)((short *)((u8 *)pipe_frame + 0x24C))[1]);
      (*(volatile s16 *)0x06066AB0) = ((short *)((u8 *)pipe_frame + 0x96))[(short)iVar3];
      iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x96))[(short)iVar3]);
      *param_4 = 1;
      param_4[1] = 0x2d;
      param_4[2] = 1;
      sVar4 = ((s32 (*)())f_06061290)((*(int *)((u8 *)pipe_frame + 0x2EC)),(u8)(*(undefined1 *)(iVar3 + 0x7c)),(u8)(*(undefined1 *)(iVar3 + 0x7e)),3,0,(int)((short *)((u8 *)pipe_frame + 0x254)),0);
      psVar5 = param_4 + 3;
      *psVar5 = sVar4;
      iVar3 = 1;
      iVar6 = 0;
      param_4[4] = (*(volatile s16 *)0x06066AB0);
      if (0 < *psVar5) {
        do {
          if (((short *)((u8 *)pipe_frame + 0x254))[iVar6] != (*(volatile s16 *)0x06066AB0)) {
            param_4[iVar3 + 4] = ((short *)((u8 *)pipe_frame + 0x254))[iVar6];
            iVar3 = (int)(short)((short)iVar3 + 1);
          }
          iVar6 = (int)(short)((short)iVar6 + 1);
        } while (iVar6 < *psVar5);
      }
      sVar4 = param_4[3];
      iVar3 = 6;
LAB_06061126:
      param_4[sVar4 + 4] = 0xffff;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      f_06061388(0,iVar3);
      return 1;
    }
  }
  *param_4 = 99;
  param_4[1] = 0;
  param_4[2] = 0;
  param_4[3] = 0;
  param_4[4] = 0xffff;
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  f_06061388(0,0);
  return 1;
}


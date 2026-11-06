/* X1BTL128.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())0x06009D0C)
#define s1st_cos ((s32 (*)())0x060057E0)
#define s1st_sin ((s32 (*)())0x06005804)
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define x007_unit_obj_replace ((s32 (*)())0x06054638)
#define f_0605EBEC ((s32 (*)())0x0605EBEC)
#define f_0605EE28 ((s32 (*)())0x0605EE28)
#define f_0605F0B0 ((s32 (*)())0x0605F0B0)
#define f_0605F758 ((s32 (*)())0x0605F758)
#define f_06060320 ((s32 (*)())0x06060320)
#define f_060603A0 ((s32 (*)())0x060603A0)
#define f_060609A0 ((s32 (*)())0x060609A0)
#define f_06060A08 ((s32 (*)())0x06060A08)
#define f_06061388 ((s32 (*)())0x06061388)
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
int f_0605FC28(short param_1);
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
  
  (*(volatile u32 *)0x06061BD8) = x012_find_boss();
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
  (*(volatile u32 *)0x06061BD8) = x012_find_boss();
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

ORIG(0x0605FC28) int f_0605FC28(short param_1)
{
  int iVar1;
  short sVar2;
  undefined4 in_stack_00000008;
  undefined4 in_stack_0000000c;
  
  if (param_1 == 0x80) {
    sVar2 = f_0605FD4C(0x80,in_stack_00000008,in_stack_0000000c);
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
  sVar2 = (*(code *)0x2431270)(2,((short *)((u8 *)pipe_frame + 0x2)) + 1);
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
  
  iVar8 = 0;
  uVar1 = f_06061388(1,0);
  switch(uVar1) {
  case 1:
    uVar7 = 3;
    iVar5 = 0x11;
    iVar8 = 0xf;
    goto LAB_0605fde8;
  case 2:
  case 3:
  case 4:
    sVar4 = f_06061388(1,0);
    iVar5 = (int)(short)(*(short *)(sVar4 * 2 + 0x6064e6a) + 3);
    sVar4 = f_06061388(1,0);
    uVar7 = 1;
    iVar8 = (int)(short)(*(short *)(sVar4 * 2 + 0x6064e64) + 0xf);
LAB_0605fde8:
    sVar4 = ((s32 (*)())f_060611C0)(0x80,iVar8,iVar5,uVar7);
    iVar8 = (int)sVar4;
    param_2[iVar8] = -1;
    break;
  case 5:
    sVar4 = ((s32 (*)())f_060611C0)(0x80,0xc,0x16,1);
    sVar2 = ((s32 (*)())f_060611C0)(0x80,0xd,0x11,1);
    sVar3 = ((s32 (*)())f_060611C0)(0x80,0xe,0x11, 0x1);
    iVar8 = (int)(short)(sVar4 + sVar2 + sVar3);
    param_2[iVar8] = -1;
    break;
  case 6:
    iVar8 = x002_get_unit_record((int)(*(volatile s16 *)0x06066AB0));
    sVar4 = ((s32 (*)())f_06061290)(0x80,*(undefined1 *)(iVar8 + 0x7c),*(undefined1 *)(iVar8 + 0x7e),3);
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
      sVar4 = (*(code *)0x2431270)(1,((short *)((u8 *)pipe_frame + 0x0)));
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
            ((*(volatile s32 *)0x06064E44),((int)*(short *)((*(volatile u32 *)0x06066910) + 0x46) - (*(volatile u32 *)0x06064E48)) * 0x10000,
             (int)*(short *)((*(volatile u32 *)0x06066910) + 0x48) << 0x10);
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
    pcVar1 = (code *)0x6060ab4;
    param_1 = (int)(short)param_1;
  }
  else {
    param_1 = param_1 + -0x4000;
    pcVar1 = (code *)0x6060af8;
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
#define f_0605E774 ((s32 (*)())0x0605E774)
#define f_06060B50 ((s32 (*)())0x06060B50)
#define f_06060C10 ((s32 (*)())0x06060C10)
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


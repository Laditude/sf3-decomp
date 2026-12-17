/* X1BTLPRE.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "widescreen.h"    /* the PC's widescreen (W2): side bars (WIDE_BARS) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
#define s1st_debug_mark ((s32 (*)())FN1ST(0x060146C4))
#define f_0605E2CC ((s32 (*)())FN(0x0605E2CC))
int f_0605E06C(void);
void f_0605E1B0(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5,int param_6, ushort param_7);
void f_0605E358(void);
void f_0605E394(void);
void f_0605E3C4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E8AC(int param_1,undefined4 param_2,int param_3,int param_4);
void f_0605EC64(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605ECD8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605ED60(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605EEB4(void);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  bool bVar1;
  int iVar2;
  char cVar3;
  int pipe_r0;
  dword dVar4;
  
  x002_flag_set(0x108);
  x002_flag_set(0x10c);
  x002_flag_clear(0x10d);
  s1st_05544(0x60623b0,(*(volatile u32 *)0x06023A18) + 0xa0000);
  (*(volatile s32 *)0x060606B0) = (*(volatile s32 *)0x060606B0) + -1;
  if ((*(volatile s32 *)0x060606B0) < 0) {
    iVar2 = s1st_rand_n(0x5a);
    (*(volatile s32 *)0x060606B0) = iVar2 + 0x1e;
  }
  cVar3 = (*(volatile s32 *)0x060606B0) < 4;
  if ((*(volatile s32 *)0x060606B0) < 3) {
    cVar3 = '\x02';
  }
  if ((*(volatile s32 *)0x060606B0) < 1) {
    cVar3 = '\x01';
  }
  if ((*(volatile u32 *)0x060606A8) != 0) {
    cVar3 = '\x02';
  }
  if (cVar3 == '\x01') {
    dVar4 = 0x6062410;
LAB_0605e0ec:
    s1st_05544(dVar4,(*(volatile u32 *)0x06023A18) + 0xa0000);
  }
  else if (cVar3 == '\x02') {
    dVar4 = 0x6062430;
    goto LAB_0605e0ec;
  }
  iVar2 = 0;
  if ((*(volatile u32 *)0x06023ADC) != 0) {
    bVar1 = false;
    if ((*(volatile u32 *)0x060606AC) == 0) goto LAB_0605e13a;
    (*(volatile s32 *)0x060606B4) = (*(volatile s32 *)0x060606B4) + -1;
    if ((*(volatile s32 *)0x060606B4) < 0) {
      iVar2 = s1st_rand_n(5);
      (*(volatile s32 *)0x060606B4) = iVar2 + 7;
    }
    iVar2 = 1;
    if ((*(volatile s32 *)0x060606B4) < 9) {
      iVar2 = 2;
    }
    if ((*(volatile s32 *)0x060606B4) < 6) {
      iVar2 = 1;
    }
    if ((*(volatile s32 *)0x060606B4) < 3) {
      iVar2 = 0;
    }
  }
  bVar1 = iVar2 == 1;
LAB_0605e13a:
  if (bVar1) {
    dVar4 = 0x60623d0;
  }
  else {
    if (iVar2 != 2) {
      return iVar2;
    }
    dVar4 = 0x60623f0;
  }
  pipe_r0 = ((s32 (*)())s1st_05544)(dVar4,(*(volatile u32 *)0x06023A18) + 0xa0000);
  return pipe_r0;
}

ORIG(0x0605E1B0) void f_0605E1B0(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5,int param_6, ushort param_7)
{
  short sVar1;
  uint uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  
  *param_1 = 2;
  param_1[1] = 0;
  param_1[2] = param_7 | 0xa8;
  param_1[3] = 0;
  if (param_6 != 0) {
    if (param_6 < 0) {
      param_6 = param_6 + 7;
    }
    param_1[4] = (short)(param_6 >> 3);
  }
  uVar2 = param_4;
  if ((int)param_4 < 0) {
    uVar2 = param_4 + 7;
  }
  param_1[5] = (ushort)(((int)uVar2 >> 3) << 8) | (ushort)param_5;
  sVar3 = (short)((int)(param_4 + ((param_4 & 0x80000000) != 0)) >> 1);
  sVar4 = param_2 - sVar3;
  param_1[6] = sVar4;
  sVar1 = (short)((int)(param_5 + ((param_5 & 0x80000000) != 0)) >> 1);
  sVar5 = param_3 - sVar1;
  param_1[7] = sVar5;
  sVar3 = sVar3 + param_2 + -1;
  param_1[8] = sVar3;
  param_1[9] = sVar5;
  param_1[10] = sVar3;
  sVar3 = param_3 + sVar1 + -1;
  param_1[0xb] = sVar3;
  param_1[0xc] = sVar4;
  param_1[0xd] = sVar3;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  return;
}

ORIG(0x0605E358) void f_0605E358(void)
{
  bank_pd_file_load(0x1a1,0x6088000);
  bank_pd_file_load(0x1a2,0x6078000);
  s1st_load_wait();
  return;
}

ORIG(0x0605E394) void f_0605E394(void)
{
  bank_pd_file_load(0xb7,0x2d0000);
  bank_pd_file_load(0x19a,0x6070000);
  return;
}

ORIG(0x0605E3C4) void f_0605E3C4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_load_wait();
  (*(volatile u32 *)0x060606A8) = 0;
  (*(volatile u32 *)0x060606AC) = 1;
  (*(volatile u32 *)0x06023B04) = 0x9a8;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_e19(0x3d,0x80,param_3,param_4);
  (*(volatile u32 *)0x06023B04) = 0x9ab;
  x012_e19(0x3d,0x80,param_3,param_4);
  iVar1 = f_0605E2CC();
  if (iVar1 != 0) {
    x012_e19(0x3d,0x80,param_3,param_4);
  }
  return;
}

/* X032's export 28 (S3's files; 29, 0x0608815C, the PD's own): the PD's X032 has two export slots more than S3's, at
 * 0x06088150 and 0x0608815C. The port's retarget mapped the PD's 0x06088150 to 0x06088148 (inside S3's slot 27): the
 * PD Standalone carries the PD's own X032 (decomp/pd/x032.c), so the PD's address (17 Nov 2026; the retargeted
 * original this file is tested against still names 0x06088148 there) */
#define X032_MODE_S3 0x06088150

ORIG(0x0605E8AC) undefined4 f_0605E8AC(int param_1,undefined4 param_2,int param_3,int param_4)
{
  word wVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  char cVar5;
  
  if (param_1 == 0) goto LAB_0605e8c4;
LAB_0605eaa2:
  bank_pd_file_load(0x19e,0x6078000);
  f_0605EEB4();
  (*(volatile u32 *)0x06023B04) = 0x9ae;
  x012_e19(0x3d,0x80,param_3,param_4);
  s1st_load_wait();
  x033_new_game();
  (*(volatile u32 *)0x06023B04) = 0x9af;
  x012_e19(0x3d,0x80,param_3,param_4);
  iVar3 = f_0605E2CC();
  if (iVar3 == 0) {
    x002_flag_clear(0x109);
    iVar2 = x002_force_nibble_get(0xe8);
    iVar3 = (*(volatile u32 *)0x0602A054);
    if (iVar2 == 1) {
      (*(volatile u32 *)0x06023B04) = 0x9b2;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9b0;
    }
    *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 4;
    *(undefined2 *)(iVar3 + 0x14) = 0x17;
    *(undefined1 *)((*(volatile u32 *)0x0602A060) + 0xc) = 99;
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
    x012_e19(0x3d,0x80,param_3,param_4);
switchD_0605e976_default:
    uVar4 = 0;
  }
  else {
    f_0605E358();
    s1st_wait_frames(10);
    s1st_load_wait();
    uVar4 = 1;
    if (param_1 == 0) {
LAB_0605e8c4:
      s1st_debug_mark();
      s1st_wait_frames(1);
      (*(code *)0x6088084)();
      (*(code *)0x608815c)();
      iVar3 = (*(code *)0x60880c0)(1,0);
      iVar2 = (*(code *)0x60880c0)(0,0);
      uVar4 = 1;
      if (iVar3 + iVar2 < 1) {
        uVar4 = 0;
        (*(code *)X032_MODE_S3)();
        iVar3 = (*(code *)0x60880c0)(1,0);
        iVar2 = (*(code *)0x60880c0)(0,0);
        if (iVar3 + iVar2 < 1) {
          (*(volatile u32 *)0x06023B04) = 0x9b3;
          x012_e19(0x3d,0x80,param_3,param_4);
          iVar3 = (*(volatile u32 *)0x0602A054);
          *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x1b;
          *(undefined2 *)(iVar3 + 0x12) = 7;
          *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
          goto switchD_0605e976_default;
        }
      }
      (*(volatile u32 *)0x06023B04) = 0x9ad;
      x012_e19(0x3d,0x80,param_3,param_4);
      uVar4 = (*(code *)0x6088024)(uVar4);
      s1st_wait_frames(3);
      switch(uVar4) {
      case 0:
        goto switchD_0605e976_caseD_0;
      case 1:
        (*(code *)0x608815c)();
        cVar5 = (*(code *)0x6088048)(0,1);
        if (cVar5 != -1) {
          if (*(char *)((*(volatile u32 *)0x0602A054) + 0xfd) == '\0') {
            wVar1 = 0xf5;
          }
          else {
            wVar1 = 0xf4;
          }
          s1st_sound_cmd((int)(short)wVar1);
          (*(volatile u32 *)0x060214CC) = *(undefined4 *)((*(volatile u32 *)0x0602A054) + 4);
          (*(volatile u32 *)0x06023B04) = 0x9b1;
          x012_e19(0x3d,0x80,param_3,param_4);
          *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
          goto switchD_0605e976_default;
        }
        goto LAB_0605e8c4;
      case 2:
      case 3:
        (*(code *)0x6088120)();
        (*(code *)0x608815c)();
        (*(code *)0x6088048)(0,(int)(char)uVar4);
        goto LAB_0605e8c4;
      case 0xffffffff:
        (*(volatile u32 *)0x06023B04) = 0x9b4;
        x012_e19(0x3d,0x80,param_3,param_4);
        iVar3 = (*(volatile u32 *)0x0602A054);
        *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x1b;
        *(undefined2 *)(iVar3 + 0x12) = 7;
        *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
      default:
        goto switchD_0605e976_default;
      }
    }
  }
  return uVar4;
switchD_0605e976_caseD_0:
  iVar3 = 0;
  x002_new_game();
  do {
    x002_flag_clear(iVar3);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0xf0);
  (*(code *)X032_MODE_S3)();
  (*(code *)0x6088120)();
  cVar5 = (*(code *)0x6088048)(0,8);
  if (cVar5 != -1) goto LAB_0605e9e2;
  goto LAB_0605e8c4;
LAB_0605e9e2:
  ((s32 (*)())f_0605E394)();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0xfd) == '\0') {
    wVar1 = 0xf5;
  }
  else {
    wVar1 = 0xf4;
  }
  s1st_sound_cmd((int)(short)wVar1);
  (*(volatile u32 *)0x060214CC) = 0;
  param_4 = 0;
  *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0xff) = 0;
  *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100) = 0;
  *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102) = 1;
  *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x101) = 1;
  iVar3 = x002_flag_test(0xcf0);
  if ((iVar3 != 0) && (iVar3 = x002_flag_test(0xcf1), iVar3 == 0)) {
    x002_force_join(0x3b);
  }
  s1st_load_wait();
  goto LAB_0605eaa2;
}

ORIG(0x0605EC64) void f_0605EC64(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9bf;
  x012_e19(0x3d,0x80,param_3,param_4);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  return;
}

ORIG(0x0605ECD8) void f_0605ECD8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9c0;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_e19(0x3d,0x80,param_3,param_4);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  s1st_sound_cmd(0xf0);
  s1st_fade_wait();
  return;
}

ORIG(0x0605ED60) void f_0605ED60(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x060606A8) = 0;
  (*(volatile u32 *)0x06023B04) = 0x9b6;
  x012_e19(0x3d,0x80,param_3,param_4);
  iVar1 = f_0605E2CC();
  if (iVar1 == 0) {
    f_0605EEB4();
    (*(volatile u32 *)0x06023B04) = 0x9ba;
    x012_e19(0x3d,0x80,param_3,param_4);
    iVar1 = f_0605E2CC();
    if (iVar1 == 0) {
      ((s32 (*)())f_0605E8AC)(0);
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9b7;
      x012_e19(0x3d,0x80,param_3,param_4);
      iVar1 = f_0605E2CC();
      if (iVar1 == 0) {
        *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 4;
        *(undefined1 *)((*(volatile u32 *)0x0602A060) + 0xc) = 99;
        *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
        (*(volatile u32 *)0x06023B04) = 0x9b9;
        x012_e19(0x3d,0x80,param_3,param_4);
      }
      else {
        do {
          iVar1 = ((s32 (*)())f_0605E8AC)(1);
          if (iVar1 == 0) {
            return;
          }
          (*(volatile u32 *)0x06023B04) = 0x9ba;
          x012_e19(0x3d,0x80,param_3,param_4);
          iVar1 = f_0605E2CC();
        } while (iVar1 != 0);
        ((s32 (*)())f_0605E8AC)(0);
      }
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b8;
    x012_e19(0x3d,0x80,param_3,param_4);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    s1st_sound_cmd(0xf0);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
  }
  return;
}

ORIG(0x0605EEB4) void f_0605EEB4(void)
{
  int iVar1;
  int a0;
  
  a0 = 1;
  do {
    iVar1 = x002_force_nibble_get(a0 << 2);
    if (1 < iVar1) {
      x002_force_nibble_set(a0 << 2,9);
    }
    iVar1 = x002_get_unit_record(a0);
    *(undefined2 *)(iVar1 + 0x82) = 1;
    iVar1 = x002_get_unit_record(a0);
    *(undefined1 *)(iVar1 + 0x9a) = 0;
    iVar1 = x002_get_unit_record(a0);
    *(undefined1 *)(iVar1 + 0xa3) = 0;
    a0 = (int)(short)((short)a0 + 1);
  } while (a0 < 0x3c);
  x002_force_heal(-1);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_CD5C ((s32 (*)())FN1ST(0x0600CD5C))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x007_unit_obj_slot ((s32 (*)())0x0605453C)
undefined4 f_0605E45C(void);

ORIG(0x0605E45C) undefined4 f_0605E45C(void)
{
  short sVar1;
  undefined2 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  int a1;
  int a2;
  int a3;
  int iVar5;
  uint *puVar6;
  int a4;
  int a5;
  
  puVar6 = (uint *)0x6024340;
  a4 = 0;
  a5 = 0;
  (*(volatile u32 *)0x060214C8) = FN1ST(0x06011684);
  iVar5 = 0;
  do {
    uVar4 = *puVar6 & 0xffff0000;
    if (((int)0x6043cff < (int)uVar4) && ((int)uVar4 < (int)0x6048d00)) {
      s1st_task_remove(*puVar6);
    }
    iVar5 = iVar5 + 1;
    puVar6 = puVar6 + 2;
  } while (0x13 >= iVar5);
  s1st_wait_frames((uint)(0x13 < iVar5));
  s1st_DEC0(1);
  s1st_DEC0(0x10);
  s1st_09D0C(1,2);
  s1st_09D0C(5,1);
  s1st_CD5C(0);
  s1st_09D0C(-7,2);
  s1st_09D0C(-5,1);
  s1st_09D0C(-6,2);
  s1st_A234(0,0);
  WIDE_BARS(1);   /* the PC's widescreen (W2): RBG0's 512 x 256 picture and a 320 x 224 VDP1 picture (file 0xB4): black side bars */
  s1st_task_add(FN(0x0605E2F0),0x100);
  (*(volatile u32 *)0x06062398) = s1st_vdp1_slot_find_free();
  iVar5 = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06062398),0x140,0xe0,1,0,0x20);
  f_0605E1B0(0x60623b0,0,0,0x140,0xe0,iVar5,0);
  bank_pd_file_load_wait(0xb4,iVar5);
  (*(volatile u32 *)0x0606239C) = s1st_vdp1_slot_find_free();
  iVar5 = s1st_vdp1_slot_alloc((*(volatile u32 *)0x0606239C),0x18,0x20,1,0,0x20);
  f_0605E1B0(0x60623d0,10,0xffffffe0,0x18,0x20,iVar5,0);
  (*(volatile u32 *)0x060623A0) = s1st_vdp1_slot_find_free();
  iVar5 = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060623A0),0x18,0x18,1,0,0x20);
  f_0605E1B0(0x60623f0,10,0xffffffe0,0x18,0x20,iVar5,0);
  (*(volatile u32 *)0x060623A4) = s1st_vdp1_slot_find_free();
  iVar5 = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060623A4),0x20,0x10,1,0,0x20);
  f_0605E1B0(0x6062410,8,0xffffffc6,0x20,0x10,iVar5,0);
  (*(volatile u32 *)0x060623A8) = s1st_vdp1_slot_find_free();
  iVar5 = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060623A8),0x20,0x10,1,0,0x20);
  a3 = 0x20;
  a2 = -0x3a;
  f_0605E1B0(0x6062430,8,0xffffffc6,0x20,0x10,iVar5,0);
  s1st_task_add(FN(0x0605E27C),0x100);
  /* the pad 2 code B + X + Z (lib_xdisc.c sc_dream_0605E3D8, debug mode on): its task only with the debug code (OPT_STRIP_DEBUG) */
  if (OPT_DEBUG_PAD1 || DEBUG_ONLY((*(volatile s8 *)0x06023A10) != '\0')) {
    s1st_task_add(FN(0x0605E280),0x100);
  }
  s1st_load_wait();
  x002_cutscene_begin();
  a1 = 0x178;
  s1st_task_add(FN(0x0605E06C),0x178);
  x002_flag_clear(0x10f);
  iVar5 = x012_unit_path_to((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x100),a1,a2,a3,a4,a5);
  *(undefined1 *)(iVar5 + 0x5c) = 0;
  iVar5 = x012_unit_path_to((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x100),a1,a2,a3,a4,a5);
  x005_obj_free(iVar5);
  puVar3 = (undefined4 *)x007_unit_obj_slot((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x100));
  *puVar3 = 0;
  x012_ai_return_home_ex(0,-1,0,0,a4,a5);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0;
  puVar2[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar5 = x002_flag_test(0x15a);
  if (iVar5 != 0) {
    a4 = 1;
  }
  iVar5 = x002_flag_test(0x15b);
  if (iVar5 != 0) {
    a5 = 1;
  }
  f_0605E358();
  s1st_wait_frames(1);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x10) == 0x17) {
    sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
    if (sVar1 == 9) {
      ((s32 (*)())f_0605ECD8)();
    }
    else if (sVar1 == 5) {
      ((s32 (*)())f_0605EC64)();
    }
    else if (sVar1 == 4) {
      ((s32 (*)())f_0605ED60)();
    }
    else {
      ((s32 (*)())f_0605E3C4)();
      ((s32 (*)())f_0605E8AC)(0);
    }
  }
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_sound_cmd(0xf0);
  f_0605E394();
  bank_pd_file_load(0x192,0x6080000);
  bank_pd_file_load(0x196,0x6088000);
  s1st_fade_wait();
  s1st_load_wait();
  iVar5 = x002_chapter_file_id();
  bank_pd_s3_file_load_part_wait(iVar5,0x6061b98,0,0x800);
  x003_window_palette(0x6061b98);
  s1st_wait_frames(1);
  x002_flag_clear(0x15a);
  x002_flag_clear(0x15b);
  if (a4 != 0) {
    x002_flag_set(0x15a);
  }
  if (a5 != 0) {
    x002_flag_set(0x15b);
  }
  WIDE_BARS(0);
  return 0;
}


/* The pad code B + X + Z (lib_xdisc.c sc_dream_0605E3D8's copy at 0x0605E280) read on pad 1 as well as pad 2 (OPT_DEBUG_PAD1, the
 * Tweak Retail debug mode; the user, 23 Nov 2026: "Have the controller combination work for controller 1 since it's an enabled
 * option so the controller 2 barrier is unneccessary"): pad 1's held word 0x060214AC has the buttons as pad 2's 0x060214BA does.
 * The rest is the original's: debug mode off, then the byte, 0x06023AC2, SGL 0x06009D0C(3, 6) and sound 0x246 */
#if OPT_DEBUG_PAD1
ORIG(0x0605E280) void dream_debug_code(void)
{
  if (((*(volatile u8 *)0x06023A1E) == ' ') && ((*(volatile u16 *)0x060214BA) == 0x150 || (*(volatile u16 *)0x060214AC) == 0x150)) {
    (*(volatile u8 *)0x06023A1E) = 1;
    (*(volatile u8 *)0x06023AC2) = 1;
    ((s32 (*)())FN1ST(0x06009D0C))(3, 6);
    s1st_sound_cmd(0x246);
  }
}
#endif

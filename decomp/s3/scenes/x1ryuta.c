/* X1RYUTA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_C91C ((s32 (*)())0x0600C91C)
#define s1st_CC60 ((s32 (*)())0x0600CC60)
#define s1st_isqrt ((s32 (*)())0x0600A6B8)
#define s1st_sin ((s32 (*)())0x06005804)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define FUN_06010dc0 ((s32 (*)())0x06010DC0)
#define FUN_0601296c ((s32 (*)())0x0601296C)
#define FUN_06014324 ((s32 (*)())0x06014324)
#define FUN_06014390 ((s32 (*)())0x06014390)
#define FUN_06014428 ((s32 (*)())0x06014428)
#define FUN_0601565c ((s32 (*)())0x0601565C)
#define FUN_0601568c ((s32 (*)())0x0601568C)
#define FUN_060156b2 ((s32 (*)())0x060156B2)
#define FUN_0601577c ((s32 (*)())0x0601577C)
#define FUN_06016e40 ((s32 (*)())0x06016E40)
#define FUN_06020e36 ((s32 (*)())0x06020E36)
#define FUN_06020e50 ((s32 (*)())0x06020E50)
#define FUN_06044550 ((s32 (*)())0x06044550)
void f_0605E310(void);
int f_0605EB94(void);
undefined4 f_0605F4C8(short *param_1,int param_2);
void f_0605F6B8(void);
dword f_0605F6E4(void);
dword f_0605FA4C(int param_1);
void f_0605FC80(int param_1,int param_2);
void f_0605FD4C(void);
undefined4 f_0605FFBC(int param_1);
undefined4 f_060602B8(void);
undefined4 f_06060B64(void);
void f_06060FDC(uint param_1,int param_2);

ORIG(0x0605E310) void f_0605E310(void)
{
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xff000000;
  x022_wait(10);
  FUN_0601296c(0x246);
  x022_wait(2);
  x022_actor_boing(0x41,7);
  x022_ask_yes_no(0x41,0);
  x022_wait(1);
  a1 = 3;
  x022_actor_wait_anim_id(0x41,3);
  x022_wait(10);
  x022_actors_face_each_other(0x41,a1);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB94) int f_0605EB94(void)
{
  int iVar1;
  
  (*(code *)((u32)0x06070198))(0x4a,2);
  iVar1 = (*(code *)((u32)0x06070138))(0x4b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  return iVar1;
}

ORIG(0x0605F4C8) undefined4 f_0605F4C8(short *param_1,int param_2)
{
  u32 pipe_frame[20];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar1 = x002_flag_test(0x113);
  if (iVar1 == 1) {
    uVar4 = 1;
  }
  else {
    FUN_0601565c();
    iVar1 = *(short *)((*(volatile u32 *)0x06063428) + 0x10) * 0x20000;
    (*(int *)((u8 *)pipe_frame + 0x18)) = (int)(*(volatile u16 *)0x060635F0) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(*(volatile u16 *)0x06063634) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x20)) = (int)(*(volatile u16 *)0x060635F8) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x24)) = (int)(*(volatile u16 *)0x060635FA) << 0x10;
    if (*param_1 != -1) {
      do {
        if (-1 < *param_1) {
          s1st_CC60(param_2 + 4);
          if ((*(volatile u8 *)0x06063638) == '\x01') {
            FUN_0601565c();
            s1st_slCalcPoint(0,0,0,(int)&(*(int *)((u8 *)pipe_frame + 0xC)));
            s1st_CC60(0x6063600);
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0xC)),(*(int *)((u8 *)pipe_frame + 0x10)),(*(int *)((u8 *)pipe_frame + 0x14)),(int)&(*(int *)((u8 *)pipe_frame + 0xC)));
            FUN_0601568c();
            if (((((*(int *)((u8 *)pipe_frame + 0xC)) < (*(int *)((u8 *)pipe_frame + 0x18))) || ((*(int *)((u8 *)pipe_frame + 0x14)) < (*(int *)((u8 *)pipe_frame + 0x1C)))) || ((*(int *)((u8 *)pipe_frame + 0x20)) < (*(int *)((u8 *)pipe_frame + 0xC)))) ||
               ((*(int *)((u8 *)pipe_frame + 0x24)) < (*(int *)((u8 *)pipe_frame + 0x14)))) goto LAB_0605f618;
          }
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0;
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0;
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0;
          if (*(char *)((int)param_1 + 3) == '\x01') {
            iVar2 = s1st_C91C((int)&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),iVar1);
            if (-1 < iVar2) {
              iVar2 = *(int *)(*(int *)(param_2 + 0x34) + 0x20);
LAB_0605f602:
              if ((iVar2 != 0) && (iVar2 - 0x200001U < 0x5eeffff)) {
                FUN_0601577c();
              }
            }
          }
          else {
            iVar2 = *(int *)(param_2 + 0x34);
            if ((*(byte *)(iVar2 + 0x5c) & 0xf) == 3) {
              iVar3 = s1st_C91C((int)&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),iVar1);
              if (-1 < iVar3) {
                iVar2 = *(int *)(iVar2 + 0x58);
                goto LAB_0605f602;
              }
            }
          }
        }
LAB_0605f618:
        param_1 = param_1 + 4;
        param_2 = param_2 + 0x38;
      } while (*param_1 != -1);
    }
    uVar4 = FUN_0601568c();
  }
  return uVar4;
}

ORIG(0x0605F6B8) void f_0605F6B8(void)
{
  int iVar1;
  int iVar2;
  
  (*(volatile u32 *)0x060635F4) = 0x6053400;
  iVar2 = 0;
  iVar1 = 0;
  do {
    iVar2 = iVar2 + 1;
    *(dword *)((*(volatile u32 *)0x060635F4) + iVar1 + 0x1c) = 0x7fffffff;
    iVar1 = iVar1 + 0x24;
  } while (iVar2 < 0x60);
  return;
}

ORIG(0x0605F6E4) dword f_0605F6E4(void)
{
  bool bVar1;
  dword dVar2;
  int iVar3;
  dword dVar4;
  
  dVar4 = 0;
  dVar2 = 0x6053400;
  iVar3 = 0;
  do {
    if (*(dword *)(dVar2 + 0x1c) == 0x7fffffff) {
      bVar1 = dVar2 == 0;
      dVar4 = dVar2;
      goto LAB_0605f708;
    }
    iVar3 = iVar3 + 1;
    dVar2 = dVar2 + 0x24;
  } while (iVar3 < 0x60);
  bVar1 = true;
LAB_0605f708:
  if (bVar1) {
    FUN_06014428(0xb);
  }
  return dVar4;
}

ORIG(0x0605FA4C) dword f_0605FA4C(int param_1)
{
  code *pcVar1;
  dword dVar2;
  int iVar3;
  
  if (param_1 < 0x4000) {
    pcVar1 = (code *)0x605f808;
    iVar3 = (int)(short)param_1;
  }
  else {
    iVar3 = param_1 + -0x4000;
    pcVar1 = (code *)0x605f860;
  }
  dVar2 = (*pcVar1)(iVar3);
  if (dVar2 == 0) {
    FUN_06014324(0x605fa30,10,10);
    FUN_06014390(param_1,10,0xb);
    dVar2 = 0x6063394;
  }
  return dVar2;
}

ORIG(0x0605FC80) void f_0605FC80(int param_1,int param_2)
{
  int iVar1;
  int a0;
  int iVar2;
  int *piVar3;
  
  piVar3 = (int *)0x6063e90;
  if (param_2 < 0) {
    param_2 = param_2 + 0x1ff;
  }
  a0 = 0;
  FUN_06020e36(param_2);
  iVar2 = 0;
  do {
    a0 = (int)(short)((short)a0 + (short)param_2);
    iVar1 = s1st_sin(a0);
    iVar1 = s1st_slMulFX(param_1,iVar1);
    *piVar3 = iVar1;
    iVar2 = iVar2 + 1;
    piVar3 = piVar3 + 1;
  } while (iVar2 < 0x200);
  return;
}

ORIG(0x0605FD4C) void f_0605FD4C(void)
{
  if ((*(volatile u8 *)0x060FFC13) == '\0') {
    FUN_06016e40(0x25e20000,0x6063690,0x800);
  }
  return;
}

ORIG(0x0605FFBC) undefined4 f_0605FFBC(int param_1)
{
  int iVar1;
  int iVar2;
  dword dVar3;
  code *pcVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = *(int *)(param_1 + 0x6c);
  if (iVar2 != 0) {
    iVar1 = *(int *)(iVar2 + 0xc) - *(int *)(param_1 + 0xc);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xffff;
    }
    iVar1 = (int)(short)((uint)iVar1 >> 0x10);
    iVar2 = *(int *)(iVar2 + 0x14) - *(int *)(param_1 + 0x14);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xffff;
    }
    iVar6 = (int)(short)((uint)iVar2 >> 0x10);
    iVar2 = s1st_isqrt(iVar1 * iVar1 + iVar6 * iVar6);
    iVar5 = (int)*(short *)(param_1 + 0x68);
    if (iVar2 < iVar5) {
      iVar2 = 1;
    }
    else {
      dVar3 = 0x100000;
      pcVar4 = (code *)0x6020e50;
      iVar2 = FUN_06020e50(iVar1 * 0x100000,iVar5);
      iVar1 = *(int *)(param_1 + 0xc);
      iVar5 = (*pcVar4)(iVar6 * dVar3,iVar5);
      x005_obj_move_to(param_1,iVar1 + iVar2,*(int *)(param_1 + 0x10),
                       *(int *)(param_1 + 0x14) + iVar5);
      iVar2 = 2;
    }
    x005_obj_set_anim(param_1,iVar2);
  }
  return 1;
}

ORIG(0x060602B8) undefined4 f_060602B8(void)
{
  (*(volatile u32 *)0x060646C0) = FUN_06044550();
  return (*(volatile u32 *)0x060646C0);
}

ORIG(0x06060B64) undefined4 f_06060B64(void)
{
  undefined4 uVar1;
  
  uVar1 = 1;
  if ((*(volatile u8 *)0x060FFC13) != '\x01') {
    FUN_06016e40(0x25f00800,0x60646d0,0x200);
    uVar1 = FUN_06010dc0(0x6060b64);
  }
  return uVar1;
}

ORIG(0x06060FDC) void f_06060FDC(uint param_1,int param_2)
{
  u32 pipe_frame[9];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  dword dVar2;
  word wVar3;
  uint uVar4;
  dword dVar5;
  
  uVar4 = param_1 & 0xffff;
  wVar3 = 0;
  (*(int *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(dword *)((u8 *)pipe_frame + 0x4)) = 0;
  dVar5 = 0x40000;
  (*(dword *)((u8 *)pipe_frame + 0x8)) = 0;
  if ((param_1 & 0x80) != 0) {
    dVar5 = 0xc0000;
  }
  if ((param_1 & 0xf000) != 0) {
    if ((uVar4 >> 0xc & 1) == 0) {
      if ((uVar4 >> 0xd & 1) == 0) {
        if (uVar4 >> 0xf == 0) {
          if ((uVar4 >> 0xe & 1) != 0) {
            wVar3 = 0x4000;
          }
        }
        else {
          wVar3 = 0xc000;
        }
      }
      else if (uVar4 >> 0xf == 0) {
        if ((uVar4 >> 0xe & 1) != 0) {
          wVar3 = 0x2000;
        }
      }
      else {
        wVar3 = 0xe000;
      }
    }
    else if (uVar4 >> 0xf == 0) {
      wVar3 = 0x8000;
      if ((uVar4 >> 0xe & 1) != 0) {
        wVar3 = 0x6000;
      }
    }
    else {
      wVar3 = 0xa000;
    }
    sVar1 = *(short *)((*(volatile u32 *)0x0603CA20) + 2);
    (*(int *)((u8 *)pipe_frame + 0x0)) = 0;
    (*(dword *)((u8 *)pipe_frame + 0x8)) = dVar5;
    FUN_060156b2();
    s1st_09ADC((int)(short)(sVar1 + wVar3 + 0x8000));
    s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(dword *)((u8 *)pipe_frame + 0x4)),(*(dword *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
    FUN_0601568c();
  }
  dVar2 = -dVar5;
  if (((param_1 & 0x20) == 0) && (dVar2 = (*(dword *)((u8 *)pipe_frame + 0x4)), (uVar4 >> 8 & 1) != 0)) {
    dVar2 = dVar5;
  }
  (*(dword *)((u8 *)pipe_frame + 0x4)) = dVar2;
  *(int *)(param_2 + 0xc) = *(int *)(param_2 + 0xc) + (*(int *)((u8 *)pipe_frame + 0x0));
  *(dword *)(param_2 + 0x10) = *(int *)(param_2 + 0x10) + (*(dword *)((u8 *)pipe_frame + 0x4));
  *(dword *)(param_2 + 0x14) = *(int *)(param_2 + 0x14) + (*(dword *)((u8 *)pipe_frame + 0x8));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605FCEC(int param_1);

ORIG(0x0605FCEC) void f_0605FCEC(int param_1)
{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  piVar1 = (int *)0x6063690;
  iVar5 = (int)(short)((ushort)((uint)(*(volatile u32 *)0x060624DC) >> 0x10) & 0x1ff);
  (*(volatile u32 *)0x060624DC) = (*(volatile u32 *)0x060624DC) + param_1;
  iVar3 = 0;
  piVar4 = (int *)0x6023a80;
  piVar2 = (int *)(iVar5 * 4 + 0x6063e90);
  do {
    iVar5 = iVar5 + 1;
    *piVar1 = *piVar4 + *piVar2;
    piVar1 = piVar1 + 1;
    piVar2 = piVar2 + 1;
    if (0x1ff < iVar5) {
      iVar5 = 0;
      piVar2 = (int *)0x6063e90;
    }
    iVar3 = iVar3 + 1;
    piVar4 = piVar4 + 1;
  } while (iVar3 < 0x200);
  return;
}


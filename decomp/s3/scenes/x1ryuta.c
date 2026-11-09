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
    pcVar1 = (code *)FN(0x0605F808);
    iVar3 = (int)(short)param_1;
  }
  else {
    iVar3 = param_1 + -0x4000;
    pcVar1 = (code *)FN(0x0605F860);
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
    uVar1 = FUN_06010dc0(FN(0x06060B64));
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
  iVar5 = (int)(short)((ushort)((uint)(*(volatile s32 *)0x060624DC) >> 0x10) & 0x1ff);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_0600fb90 ((s32 (*)())0x0600FB90)
#define FUN_06010d10 ((s32 (*)())0x06010D10)
#define FUN_06013cb8 ((s32 (*)())0x06013CB8)
#define FUN_0601429c ((s32 (*)())0x0601429C)
#define FUN_060142c0 ((s32 (*)())0x060142C0)
#define FUN_06014358 ((s32 (*)())0x06014358)
#define FUN_06044538 ((s32 (*)())0x06044538)
#define f_0605E9D0 ((s32 (*)())0x0605E9D0)
#define f_06060110 ((s32 (*)())0x06060110)
#define f_060601E8 ((s32 (*)())FN(0x060601E8))
#define f_06060228 ((s32 (*)())FN(0x06060228))
#define f_06060998 ((s32 (*)())0x06060998)
#define f_06060BC8 ((s32 (*)())0x06060BC8)
void f_0605E204(void);
undefined4 f_06060304(void);

ORIG(0x0605E204) void f_0605E204(void)
{
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_boing(0x40,7);
  x022_ask_yes_no(0x40,0);
  x022_wait(10);
  x022_actor_wait_anim_id(0x40,3);
  x022_wait(10);
  ((s32 (*)())f_0605E9D0)(0x4b);
  a1 = 1;
  x022_actor_hop(0x40,1);
  x022_wait(10);
  FUN_0601296c(0x246);
  x022_wait(10);
  x022_actors_face_each_other(0x40,a1);
  x022_wait(1);
  (*(volatile u32 *)0x06023A44) = 0x8c;
  FUN_060142c0((*(volatile u32 *)0x06023A40),0x8c);
  FUN_0601296c(0x280);
  x022_wait(4);
  FUN_0601296c(0x280);
  x022_wait(8);
  FUN_0601296c(0x280);
  x022_wait(8);
  FUN_0601296c(0x280);
  x022_wait(8);
  FUN_0601296c(0x280);
  x022_wait(0x10);
  FUN_0601296c(0x280);
  FUN_0601429c((*(volatile u32 *)0x06023A40),(*(volatile u32 *)0x06023A44));
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x06060304) undefined4 f_06060304(void)
{
  u32 pipe_frame[22];   /* the stack locals at Ghidra's offsets */
  word wVar1;
  short sVar2;
  ushort uVar3;
  bool bVar4;
  int *piVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  undefined4 pipe_r0;
  short *psVar9;
  dword dVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  
  iVar6 = x002_flag_test(0x13e);
  if (iVar6 == 1) {
    iVar6 = x002_flag_test(0x110);
    if (iVar6 == 0) {
      f_06060998();
      uVar7 = FUN_06010d10(FN(0x06060B64),0);
      return uVar7;
    }
    uVar7 = ((s32 (*)())f_06060BC8)();
    return uVar7;
  }
  iVar8 = x002_flag_test(0x110);
  piVar5 = (*(u8 *volatile *)0x060646C0);
  iVar6 = (*(volatile u32 *)0x06063428);
  if (iVar8 == 0) {
    return 0;
  }
  if (((*(volatile u16 *)0x060214F6) & 0x800) != 0) {
    *(undefined2 *)((*(u8 *volatile *)0x060646C0) + 8) = **(undefined2 **)((*(volatile u32 *)0x06063428) + 8);
    *(undefined2 *)((int)piVar5 + 0x22) = *(undefined2 *)(*(int *)(iVar6 + 8) + 2);
  }
  iVar6 = x002_flag_test(0x112);
  if (iVar6 != 0) {
    if ((*(volatile s16 *)0x06063366) != -1) {
      *(short *)((int)(*(u8 *volatile *)0x060646C0) + (*(volatile s16 *)0x06063364) * 2 + 0x26) = (*(volatile s16 *)0x06063366);
    }
    if (((*(volatile u16 *)0x060214F6) & 0x800) != 0) {
      iVar6 = 0;
      if (((*(volatile u16 *)0x060214F6) & 8) == 0) {
        *(undefined2 *)((int)(*(u8 *volatile *)0x060646C0) + (*(volatile s16 *)0x06063364) * 2 + 0x26) =
             *(undefined2 *)(*(int *)((*(volatile u32 *)0x06063428) + 4) + (*(volatile s16 *)0x06063364) * 2);
      }
      else {
        do {
          *(undefined2 *)((int)(*(u8 *volatile *)0x060646C0) + iVar6 * 2 + 0x26) =
               *(undefined2 *)(iVar6 * 2 + *(int *)((*(volatile u32 *)0x06063428) + 4));
          iVar6 = (int)(short)((short)iVar6 + 1);
        } while (iVar6 < 0x20);
      }
    }
    uVar7 = 0;
    if (((*(volatile s16 *)0x06063360) == 0) || (((*(volatile u16 *)0x060214F6) & 0x80) != 0)) {
      uVar12 = 0;
      uVar11 = 0;
      if (((*(volatile u16 *)0x060214F6) & 0x40) == 0) {
        if (((*(volatile u16 *)0x060214F6) & 0x400) != 0) {
          uVar7 = 0xffffffff;
        }
      }
      else {
        uVar7 = 1;
      }
      if (((*(volatile u16 *)0x060214F6) & 0x20) == 0) {
        if (((*(volatile u16 *)0x060214F6) & 0x100) != 0) {
          uVar12 = 0xffffffff;
        }
      }
      else {
        uVar12 = 1;
      }
      if (((*(volatile u16 *)0x060214F6) & 0x10) == 0) {
        if (((*(volatile u16 *)0x060214F6) & 0x200) != 0) {
          uVar11 = 0xffffffff;
        }
      }
      else {
        uVar11 = 1;
      }
      if ((*(volatile u16 *)0x060214F6) != 0) {
        (*(volatile s16 *)0x06063360) = 3;
      }
      if (((*(volatile u16 *)0x060214F6) & 0x2000) == 0) {
        if ((((*(volatile u16 *)0x060214F6) & 0x1000) != 0) && ((*(volatile s16 *)0x06063364) = (*(volatile s16 *)0x06063364) + -1, (*(volatile s16 *)0x06063364) < 0))
        {
          (*(volatile s16 *)0x06063364) = 0;
        }
      }
      else {
        (*(volatile s16 *)0x06063364) = (*(volatile s16 *)0x06063364) + 1;
        if (0x1f < (*(volatile s16 *)0x06063364)) {
          (*(volatile s16 *)0x06063364) = 0x1f;
        }
      }
      iVar6 = 0;
      if (((*(volatile u16 *)0x060214F6) & 8) == 0) {
        f_06060228(uVar7,uVar12,uVar11,(int)(*(u8 *volatile *)0x060646C0) + (*(volatile s16 *)0x06063364) * 2 + 0x26);
      }
      else {
        do {
          f_06060228(uVar7,uVar12,uVar11,(int)(*(u8 *volatile *)0x060646C0) + iVar6 * 2 + 0x26);
          iVar6 = (int)(short)((short)iVar6 + 1);
        } while (iVar6 < 0x20);
      }
    }
    (*(volatile s16 *)0x06063366) = -1;
    if (((*(volatile u16 *)0x060214F6) & 0x4000) != 0) {
      psVar9 = (short *)((int)(*(u8 *volatile *)0x060646C0) + (*(volatile s16 *)0x06063364) * 2 + 0x26);
      (*(volatile s16 *)0x06063366) = *psVar9;
      *psVar9 = 0x1f;
    }
    iVar6 = 0;
    f_060601E8();
    FUN_06014324(0x60602d4,0x1c,0xd);
    do {
      if ((((*(volatile s16 *)0x06063364) == 0) && (iVar6 == 0)) || (((*(volatile s16 *)0x06063364) == 0x1f && (iVar6 == 2)))) {
        iVar8 = 0;
        do {
          FUN_06014324(0x60602e4,iVar8 + 0x1c,iVar6 + 0xe);
          iVar8 = (int)(short)((short)iVar8 + 1);
        } while (iVar8 < 0xd);
      }
      else {
        iVar8 = iVar6 + 0xe;
        uVar3 = *(ushort *)((int)(*(u8 *volatile *)0x060646C0) + ((*(volatile s16 *)0x06063364) + iVar6) * 2 + 0x24);
        FUN_06014390(uVar3 >> 10 & 0x1f,0x20,iVar8);
        FUN_06014390(uVar3 >> 5 & 0x1f,0x1d,iVar8);
        FUN_06014390(uVar3 & 0x1f,0x1a,iVar8);
        FUN_06014390((int)(*(volatile s16 *)0x06063364) + iVar6 + -1,0x16,iVar8);
        if (iVar6 == 1) {
          FUN_06014324(0x60602e8,0x1a,0xf);
        }
      }
      iVar6 = (int)(short)((short)iVar6 + 1);
    } while (iVar6 < 3);
    goto LAB_06060794;
  }
  if (((*(volatile u16 *)0x060214F6) & 0x1000) == 0) {
    if (((*(volatile u16 *)0x060214F6) & 0x2000) != 0) {
      sVar2 = *(short *)((*(u8 *volatile *)0x060646C0) + 8);
      wVar1 = 0xfd28;
      goto LAB_060603b4;
    }
  }
  else {
    wVar1 = 0x2d8;
    sVar2 = *(short *)((*(u8 *volatile *)0x060646C0) + 8);
LAB_060603b4:
    *(word *)((*(u8 *volatile *)0x060646C0) + 8) = sVar2 + wVar1;
  }
  if (((*(volatile u16 *)0x060214F6) & 0x4000) == 0) {
    if (((int)(short)(*(volatile u16 *)0x060214F6) & 0x8000U) != 0) {
      sVar2 = *(short *)((int)(*(u8 *volatile *)0x060646C0) + 0x22);
      wVar1 = 0xfd28;
      goto LAB_060603e2;
    }
  }
  else {
    wVar1 = 0x2d8;
    sVar2 = *(short *)((int)(*(u8 *volatile *)0x060646C0) + 0x22);
LAB_060603e2:
    *(word *)((int)(*(u8 *volatile *)0x060646C0) + 0x22) = sVar2 + wVar1;
  }
  bVar4 = false;
  if (((*(volatile s16 *)0x06063360) != 0) && ((*(volatile s16 *)0x06063362) != 0xc)) goto LAB_06060794;
  if (((*(volatile u16 *)0x060214F6) & 0x40) == 0) {
    if (((*(volatile u16 *)0x060214F6) & 0x400) != 0) {
      iVar6 = *(*(u8 *volatile *)0x060646C0);
      dVar10 = 0xfff80000;
      goto LAB_06060464;
    }
  }
  else {
    dVar10 = 0x80000;
    iVar6 = *(*(u8 *volatile *)0x060646C0);
LAB_06060464:
    *(*(u8 *volatile *)0x060646C0) = iVar6 + dVar10;
    bVar4 = true;
  }
  if (((*(volatile u16 *)0x060214F6) & 0x10) == 0) {
    bVar4 = !bVar4;
    if (((*(volatile u16 *)0x060214F6) & 0x200) != 0) {
      iVar6 = (*(u8 *volatile *)0x060646C0)[2];
      dVar10 = 0xfff80000;
      goto LAB_06060492;
    }
  }
  else {
    dVar10 = 0x80000;
    iVar6 = (*(u8 *volatile *)0x060646C0)[2];
LAB_06060492:
    (*(u8 *volatile *)0x060646C0)[2] = iVar6 + dVar10;
    bVar4 = false;
  }
  if (bVar4) {
    (*(volatile s16 *)0x06063362) = 0;
    (*(volatile s16 *)0x06063360) = 0;
  }
  else {
    (*(volatile s16 *)0x06063362) = (*(volatile s16 *)0x06063362) + 4;
    if (0xc < (*(volatile s16 *)0x06063362)) {
      (*(volatile s16 *)0x06063362) = 0xc;
    }
    (*(volatile s16 *)0x06063360) = 4;
  }
LAB_06060794:
  if (0 < (*(volatile s16 *)0x06063360)) {
    (*(volatile s16 *)0x06063360) = (*(volatile s16 *)0x06063360) + -1;
  }
  (*(volatile u32 *)0x06063410) = 0x3c0000;
  (*(volatile u32 *)0x06063414) = 0x100000;
  (*(volatile u32 *)0x06063418) = 0xf00000;
  s1st_CC60((int)((*(u8 *volatile *)0x060646C0) + 0x1a));
  FUN_0600fb90();
  s1st_slCalcPoint((*(volatile u32 *)0x06063410),(*(volatile u32 *)0x06063414),(*(volatile u32 *)0x06063418),(int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
  s1st_CC60((int)((*(u8 *volatile *)0x060646C0) + 0x1a));
  ((dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  f_06060110(0x606334c,((undefined1 *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),(*(u8 *volatile *)0x060646C0) + 8);
  FUN_06014358((int)*(short *)((*(u8 *volatile *)0x060646C0) + 8),0x20,0x16);
  FUN_06014358((int)*(short *)((int)(*(u8 *volatile *)0x060646C0) + 0x22),0x20,0x17);
  FUN_06044538(*(*(u8 *volatile *)0x060646C0),(*(u8 *volatile *)0x060646C0)[1],(*(u8 *volatile *)0x060646C0)[2]);
  FUN_06014358((*(volatile u16 *)0x060FFC76),0x20,2);
  FUN_06014324(0x60602ec,0x1e,2);
  FUN_06014358((*(volatile u16 *)0x060FFC74),0x20,3);
  FUN_06014324(0x60602f4,0x1e,3);
  FUN_06014358((*(volatile u16 *)0x060FFCA4),0x20,4);
  FUN_06014324(0x60602fc,0x1e,4);
  iVar6 = FUN_06013cb8(0x1d,0x19);
  s1st_SGL(*(*(u8 *volatile *)0x060646C0),iVar6);
  iVar6 = FUN_06013cb8(0x1d,0x1a);
  pipe_r0 = ((s32 (*)())s1st_SGL)((*(u8 *volatile *)0x060646C0)[2],iVar6);
  return pipe_r0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E850(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E8C8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E940(undefined4 param_1,int param_2);
void f_0605E988(undefined4 param_1,int param_2);

ORIG(0x0605E850) void f_0605E850(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int a1;


  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_tint(0x28,1);
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xff000000;
  x022_wait(10);
  a1 = 0xb;
  x022_ask_yes_no(0x28,0xb);
  x022_wait(0x3c);
  x022_actors_face_each_other(0x28);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8C8) void f_0605E8C8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int a1;


  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_tint(0x38,1);
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xff000000;
  x022_wait(10);
  a1 = 0xb;
  x022_ask_yes_no(0x38,0xb);
  x022_wait(0x3c);
  x022_actors_face_each_other(0x38);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E940) void f_0605E940(undefined4 param_1,int param_2)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x4a);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E988) void f_0605E988(undefined4 param_1,int param_2)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x4b);
  x022_wait(1);
  x002_cutscene_end();
  return;
}


/* X1RYUTA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_C91C ((s32 (*)())FN1ST(0x0600C91C))
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_isqrt ((s32 (*)())FN1ST(0x0600A6B8))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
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
#define f_0605E9D0 ((s32 (*)())FN(0x0605E9D0))
#define f_06060110 ((s32 (*)())FN(0x06060110))
#define f_060601E8 ((s32 (*)())FN(0x060601E8))
#define f_06060228 ((s32 (*)())FN(0x06060228))
#define f_06060998 ((s32 (*)())FN(0x06060998))
#define f_06060BC8 ((s32 (*)())FN(0x06060BC8))
void f_0605E204(void);
undefined4 f_06060304(void);

ORIG(0x0605E204) void f_0605E204(void)
{
  /* funcdiff: --stub 0601296C=0,0602A330=0,0602A33C=0,06070000=0,06070138=0x060E0000,060701C8=0,060701D4=0,060701E0=0,06070204=0,0607045C=0 --nargs 0601296C=1,0602A330=0,0602A33C=0,06070000=1,06070138=1,060701C8=2,060701D4=2,060701E0=2,06070204=2,0607045C=2 --stub-captured */
  /* scene_test's automatic stubs and, as in this file's other cutscenes, 0x0601296C: the original calls into the
   * middle of 1ST's sound pump (0x0601293C), which then runs on the caller's r1, r8, r10 and r12 (f_0605E9D0's too;
   * 11 Nov 2026) */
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09B54 ((s32 (*)())FN1ST(0x06009B54))
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define FUN_06011250 ((s32 (*)())0x06011250)
#define FUN_06013800 ((s32 (*)())0x06013800)
#define FUN_060140cc ((s32 (*)())0x060140CC)
#define FUN_06014278 ((s32 (*)())0x06014278)
#define FUN_060156c6 ((s32 (*)())0x060156C6)
#define FUN_0601572c ((s32 (*)())0x0601572C)
#define FUN_06016f10 ((s32 (*)())0x06016F10)
#define f_0605ECEC ((s32 (*)())FN(0x0605ECEC))
#define f_060608E8 ((s32 (*)())FN(0x060608E8))
#define f_060615F8 ((s32 (*)())FN(0x060615F8))
#undef f_0605E9D0
#undef f_06060110
#undef f_06060998
#undef f_06060BC8
void f_0605E06C(void);
void f_0605E0F4(void);
void f_0605E17C(void);
void f_0605E3AC(void);
void f_0605E434(void);
void f_0605E4BC(void);
void f_0605E544(void);
void f_0605E5CC(void);
void f_0605E6B8(void);
void f_0605E740(void);
void f_0605E7C8(void);
void f_0605E9D0(int param_1);
void f_0605EAFC(int param_1,int param_2,int param_3,int param_4);
void f_0605EC0C(int param_1);
void f_0605EC7C(int param_1);
undefined4 f_0605ED68(void);
int f_0605EDB4(u16 *param_1,u8 *param_2,int param_3,int param_4,int param_5);
void f_0605F344(short *param_1,int param_2);
void f_0605F650(int *param_1,short *param_2,undefined4 *param_3);
void f_06060110(int param_1,int *param_2,undefined4 *param_3,short *param_4);
undefined4 f_060601A8(int param_1,int param_2);
void f_06060998(void);
void f_06060BC8(void);
void f_06060E90(void);
void f_06061208(void);
void f_060614F0(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  /* funcdiff: --stub 0601296C=0,0602A330=0,0602A33C=0,0602A09C=0,060701E0=0,060701C8=0,06070204=0,0607045C=0,06070000=0 --nargs 0601296C=1,0602A330=0,0602A33C=0,0602A09C=1,060701E0=2,060701C8=2,06070204=1,0607045C=2,06070000=1 */
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  FUN_0601296c(0x246);
  x022_wait(2);
  x022_actor_boing(0x3d,7);
  x022_ask_yes_no(0x3d,0);
  x022_wait(1);
  a1 = 3;
  x022_actor_wait_anim_id(0x3d,3);
  x022_wait(10);
  x022_actors_face_each_other(0x3d);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0F4) void f_0605E0F4(void)
{
  /* funcdiff: --stub 0601296C=0,0602A330=0,0602A33C=0,0602A09C=0,060701E0=0,060701C8=0,06070204=0,0607045C=0,06070000=0 --nargs 0601296C=1,0602A330=0,0602A33C=0,0602A09C=1,060701E0=2,060701C8=2,06070204=1,0607045C=2,06070000=1 */
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  FUN_0601296c(0x246);
  x022_wait(2);
  x022_actor_boing(0x3e,7);
  x022_ask_yes_no(0x3e,0);
  x022_wait(1);
  a1 = 3;
  x022_actor_wait_anim_id(0x3e,3);
  x022_wait(10);
  x022_actors_face_each_other(0x3e);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E17C) void f_0605E17C(void)
{
  /* funcdiff: --stub 0601296C=0,0602A330=0,0602A33C=0,0602A09C=0,060701E0=0,060701C8=0,06070204=0,0607045C=0,06070000=0 --nargs 0601296C=1,0602A330=0,0602A33C=0,0602A09C=1,060701E0=2,060701C8=2,06070204=1,0607045C=2,06070000=1 */
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  FUN_0601296c(0x246);
  x022_wait(2);
  x022_actor_boing(0x3f,7);
  x022_ask_yes_no(0x3f,0);
  x022_wait(1);
  a1 = 3;
  x022_actor_wait_anim_id(0x3f,3);
  x022_wait(10);
  x022_actors_face_each_other(0x3f);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3AC) void f_0605E3AC(void)
{
  /* funcdiff: --stub 0601296C=0,0602A330=0,0602A33C=0,0602A09C=0,060701E0=0,060701C8=0,06070204=0,0607045C=0,06070000=0 --nargs 0601296C=1,0602A330=0,0602A33C=0,0602A09C=1,060701E0=2,060701C8=2,06070204=1,0607045C=2,06070000=1 */
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  FUN_0601296c(0x246);
  x022_wait(2);
  x022_actor_boing(0x42,7);
  x022_ask_yes_no(0x42,0);
  x022_wait(1);
  a1 = 3;
  x022_actor_wait_anim_id(0x42,3);
  x022_wait(10);
  x022_actors_face_each_other(0x42);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E434) void f_0605E434(void)
{
  /* funcdiff: --stub 0601296C=0,0602A330=0,0602A33C=0,0602A09C=0,060701E0=0,060701C8=0,06070204=0,0607045C=0,06070000=0 --nargs 0601296C=1,0602A330=0,0602A33C=0,0602A09C=1,060701E0=2,060701C8=2,06070204=1,0607045C=2,06070000=1 */
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  FUN_0601296c(0x246);
  x022_wait(2);
  x022_actor_boing(0x43,7);
  x022_ask_yes_no(0x43,0);
  x022_wait(1);
  a1 = 3;
  x022_actor_wait_anim_id(0x43,3);
  x022_wait(10);
  x022_actors_face_each_other(0x43);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4BC) void f_0605E4BC(void)
{
  /* funcdiff: --stub 0601296C=0,0602A330=0,0602A33C=0,0602A09C=0,060701E0=0,060701C8=0,06070204=0,0607045C=0,06070000=0 --nargs 0601296C=1,0602A330=0,0602A33C=0,0602A09C=1,060701E0=2,060701C8=2,06070204=1,0607045C=2,06070000=1 */
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  FUN_0601296c(0x246);
  x022_wait(2);
  x022_actor_boing(0x44,7);
  x022_ask_yes_no(0x44,0);
  x022_wait(1);
  a1 = 3;
  x022_actor_wait_anim_id(0x44,3);
  x022_wait(10);
  x022_actors_face_each_other(0x44);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E544) void f_0605E544(void)
{
  /* funcdiff: --stub 0601296C=0,0602A330=0,0602A33C=0,0602A09C=0,060701E0=0,060701C8=0,06070204=0,0607045C=0,06070000=0 --nargs 0601296C=1,0602A330=0,0602A33C=0,0602A09C=1,060701E0=2,060701C8=2,06070204=1,0607045C=2,06070000=1 */
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  FUN_0601296c(0x246);
  x022_wait(2);
  x022_actor_boing(0x45,7);
  x022_ask_yes_no(0x45,0);
  x022_wait(1);
  a1 = 3;
  x022_actor_wait_anim_id(0x45,3);
  x022_wait(10);
  x022_actors_face_each_other(0x45);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5CC) void f_0605E5CC(void)
{
  /* funcdiff: --stub 0601296C=0,0601429C=0,060142C0=0,0602A330=0,0602A33C=0,0602A09C=0,060701E0=0,060701D4=0,060701C8=0,06070204=0,06070000=0 --nargs 0601296C=1,0601429C=2,060142C0=2,0602A330=0,0602A33C=0,0602A09C=1,060701E0=2,060701D4=2,060701C8=2,06070204=1,06070000=1 */
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_boing(0x46,7);
  x022_actor_wait_anim_id(0x46,3);
  x022_wait(10);
  a1 = 1;
  x022_actor_hop(0x46,1);
  FUN_0601296c(0x246);
  x022_wait(10);
  x022_actors_face_each_other(0x46);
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

ORIG(0x0605E6B8) void f_0605E6B8(void)
{
  /* funcdiff: --stub 0601296C=0,0602A330=0,0602A33C=0,0602A09C=0,060701E0=0,060701C8=0,06070204=0,0607045C=0,06070000=0 --nargs 0601296C=1,0602A330=0,0602A33C=0,0602A09C=1,060701E0=2,060701C8=2,06070204=1,0607045C=2,06070000=1 */
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  FUN_0601296c(0x246);
  x022_wait(2);
  x022_actor_boing(0x47,7);
  x022_ask_yes_no(0x47,0);
  x022_wait(1);
  a1 = 3;
  x022_actor_wait_anim_id(0x47,3);
  x022_wait(10);
  x022_actors_face_each_other(0x47);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E740) void f_0605E740(void)
{
  /* funcdiff: --stub 0601296C=0,0602A330=0,0602A33C=0,0602A09C=0,060701E0=0,060701C8=0,06070204=0,0607045C=0,06070000=0 --nargs 0601296C=1,0602A330=0,0602A33C=0,0602A09C=1,060701E0=2,060701C8=2,06070204=1,0607045C=2,06070000=1 */
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  FUN_0601296c(0x246);
  x022_wait(2);
  x022_actor_boing(0x48,7);
  x022_ask_yes_no(0x48,0);
  x022_wait(1);
  a1 = 3;
  x022_actor_wait_anim_id(0x48,3);
  x022_wait(10);
  x022_actors_face_each_other(0x48);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7C8) void f_0605E7C8(void)
{
  /* funcdiff: --stub 0601296C=0,0602A330=0,0602A33C=0,0602A09C=0,060701E0=0,060701C8=0,06070204=0,0607045C=0,06070000=0 --nargs 0601296C=1,0602A330=0,0602A33C=0,0602A09C=1,060701E0=2,060701C8=2,06070204=1,0607045C=2,06070000=1 */
  int a1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  FUN_0601296c(0x246);
  x022_wait(2);
  x022_actor_boing(0x49,7);
  x022_ask_yes_no(0x49,0);
  x022_wait(1);
  a1 = 3;
  x022_actor_wait_anim_id(0x49,3);
  x022_wait(10);
  x022_actors_face_each_other(0x49);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9D0) void f_0605E9D0(int param_1)
{
  /* funcdiff: --stub 0601296C=0,06070138=0x060E0000,06070000=0 --nargs 0601296C=1,06070138=1,06070000=1 */
  int r;

  FUN_0601296c(0x248);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 1;
  x022_wait(3);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 0;
  x022_wait(1);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 1;
  x022_wait(3);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 0;
  x022_wait(1);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 1;
  x022_wait(3);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 0;
  x022_wait(1);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 1;
  x022_wait(3);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 0;
  x022_wait(1);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 1;
  x022_wait(3);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 0;
  x022_wait(1);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 1;
  x022_wait(3);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 0;
  x022_wait(1);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 1;
  x022_wait(3);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 0;
  x022_wait(1);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 1;
  x022_wait(3);
  r = x022_say_at(param_1);
  *(u8 *)(r + 0x5c) = 0;
  x022_wait(1);
  return;
}

ORIG(0x0605EAFC) void f_0605EAFC(int param_1,int param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 06014278=0,0601429C=0,0602A330=0,0602A33C=0,06070264=0,06070288=0,06070000=0 --nargs 06014278=2,0601429C=2,0602A330=0,0602A33C=0,06070264=2,06070288=0,06070000=1 */
  int pipe_r0;
  
  x002_cutscene_begin();
  pipe_r0 = ((s32 (*)())x022_camera_move)();
  *(undefined1 *)(pipe_r0 + 0x5d) = 0;
  FUN_0601429c((*(volatile u32 *)0x06023A40),(*(volatile u32 *)0x06023A44));
  x022_camera_wait();
  x022_camera_set_speed(0x4100000,0xffe00000);
  x022_wait(0xb4);
  FUN_06014278((*(volatile u32 *)0x06023A40),(*(volatile u32 *)0x06023A44));
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC0C) void f_0605EC0C(int param_1)
{
  /* funcdiff: --stub 06020E50=0x1234,06013800=0x1FF --nargs 06020E50=2,06013800=1 --set 060623E8=FE00 */
  /* 06020E50 is an older 1ST address landing mid-function now: stubbed, its two arguments compare; the set makes the angle wrap so the random branch runs */
  int iVar1;
  undefined2 uVar2;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x060623E8));
  uVar2 = FUN_06020e50(iVar1 + 0x10000,(*(volatile u32 *)0x060623EC));
  *(undefined2 *)(param_1 + 6) = uVar2;
  (*(volatile s16 *)0x060623E8) = (*(volatile s16 *)0x060623E8) + 0x200;
  if ((*(volatile s16 *)0x060623E8) == 0) {
    iVar1 = FUN_06013800(0x100);
    (*(volatile u32 *)0x060623EC) = 0x40;
    if (0xa0 < iVar1) {
      (*(volatile u32 *)0x060623EC) = 0x30;
    }
  }
  return;
}

ORIG(0x0605EC7C) void f_0605EC7C(int param_1)
{
  /* funcdiff: --stub 06020E50=0x1234,06013800=0x1FF --nargs 06020E50=2,06013800=1 --set 06062410=FE00 */
  /* same as the twin at 0605EC0C */
  int iVar1;
  undefined2 uVar2;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06062410));
  uVar2 = FUN_06020e50(iVar1 + 0x10000,(*(volatile u32 *)0x06062414));
  *(undefined2 *)(param_1 + 6) = uVar2;
  (*(volatile s16 *)0x06062410) = (*(volatile s16 *)0x06062410) + 0x200;
  if ((*(volatile s16 *)0x06062410) == 0) {
    iVar1 = FUN_06013800(0x100);
    (*(volatile u32 *)0x06062414) = 0x40;
    if (0xa0 < iVar1) {
      (*(volatile u32 *)0x06062414) = 0x30;
    }
  }
  return;
}

ORIG(0x0605ED68) undefined4 f_0605ED68(void)
{
  /* funcdiff: --stub 0605ECEC=0,06010D10=0 --nargs 0605ECEC=0,06010D10=2 */
  /* scene start (library) differs on its own in this state: its map header pointer is not set; stubbed, only the two calls here are compared */
  f_0605ECEC();
  FUN_06010d10(FN(0x0605F7C4),0x100);
  FUN_06010d10(FN(0x06060304),0x100);
  return 0;
}

ORIG(0x0605EDB4) int f_0605EDB4(u16 *param_1,u8 *param_2,int param_3,int param_4,int param_5)
{
  /* funcdiff: --args 0x06090000,0x06091000,0x1000,0x2000,0x3000 --stub 0603C984=0x060E0000/0x060E1000/0x060E2000/0x060E3000/0,0605F6E4=0x060E4000/0x060E5000/0,06014324=0,060156B2=0,0601568C=0,0601572C=0 --nargs 0603C984=0,0605F6E4=0,06014324=3,060156B2=0,0601568C=0,0601572C=3 --set 06090000=0001ff001122334400020001223344552003000033445566fffeff004455667700040300556677880005ff01667788990006ff00778899aa0007ff018899aabbffff000000000000,06095000=01000000000000000000000000000000000000000000000000000000000000000007fffd000b0005fff70003000100000000400000020000000000000100000100000000000000000000000000000000000000000000000000000000006bffcb0029010500770043000108000000c0000001f00000000008010000020000000000000000000000000000000000000000000000000000000000cfff990047020500f7008300011000000140000001e0000000000001000003000000000000000000000000000000000000000000000000000000000133ff6700650305017700c3000118000001c0000001d0000000000801000004000000000000000000000000000000000000000000000000000000000197ff350083040501f7010300012000000240000001c00000000000010000050000000000000000000000000000000000000000000000000000000001fbff0300a1050502770143000128000002c0000001b000000000000100000600000000000000000000000000000000000000000000000000000000025ffed100bf060502f7018300013000000340000001a00000000000010000070000000000000000000000000000000000000000000000000000000002c3fe9f00dd0705037701c3000138000003c0000001900000000000,06096000=0100000a0000000000000000000000000000000000000000000000000000000003effe0901370a0504f70283000150000005400000016000000000000100000b000000000000000000000000000000000000000000000000000000000453fdd701550b05057702c3000158000005c00000015000000000000100000c0000000000000000000000000000000000000000000000000000000004b7fda501730c0505f70303000160000006400000014000000000000100000d00000000000000000000000000000000000000000000000000000000051bfd7301910d0506770343000168000006c00000013000000000000100000e00000000000000000000000000000000000000000000000000000000057ffd4101af0e0506f70383000170000007400000012000000000000100000f0000000000000000000000000000000000000000000000000000000005e3fd0f01cd0f05077703c3000178000007c000000110000000000001000010000000000000000000000000000000000000000000000000000000000647fcdd01eb100507f7040300018000000840000001000000000000010000110000000000000000000000000000000000000000000000000000000006abfcab0209110508770443000188000008c0000000f00000000000,06063424=06095000,0606363C=06096000 */
  /* older 1ST addresses (landing mid-function now), the object allocator and the record allocator are stubbed, their arguments compare; the list holds an entry of each kind, the last two of them failing to allocate; the tables are valid records */
  s32 v[3];
  s32 sc0, sc1, sc2;
  s16 ang_a, ang_b, ang_c;
  u8 *e;
  u8 *o;
  u8 *p;
  u8 *r5;
  s32 *rec;
  s32 *obj;
  u32 base;
  u32 saved;
  int id;
  int ref;
  int ret;
  s32 t0, t1, t2;

  rec = (s32 *)0;
  obj = (s32 *)0;
  if ((s16)*param_1 == -1) {
    return -1;
  }
  e = (u8 *)param_1;
  o = param_2;
  do {
    if (e[3] == 1) {
      rec = (s32 *)f_0605F6E4();
      if (rec == (s32 *)0) {
        *(u16 *)e = 0xfffd;
        FUN_06014324(0x605eda0,0x18,0x18);
        goto next;
      }
      *(s32 **)(o + 0x34) = rec;
    }
    else {
      obj = (s32 *)x005_obj_alloc();
      if (obj == (s32 *)0) {
        *(u16 *)e = 0xfffd;
        FUN_06014324(0x605eda0,0x18,0x18);
        goto next;
      }
      *(s32 **)(o + 0x34) = obj;
    }
    *(u16 *)o = *(u16 *)e;
    o[2] = e[2];
    o[3] = 0;
    if (*(s16 *)e == -2) {
      obj[0x16] = 0;
      obj[3] = param_3;
      obj[4] = param_4;
      obj[5] = param_5;
      obj[0xf] = 0x80000000;
      obj[0x10] = 0x80000000;
      obj[0x11] = 0x80000000;
      obj[10] = 0;
      obj[0xb] = 0;
      obj[0xc] = 0;
      *(s16 *)((u8 *)obj + 6) = 0;
      *(s16 *)((u8 *)obj + 8) = 0x8000;
      *(s16 *)((u8 *)obj + 10) = 0;
      obj[7] = 0x10000;
      obj[8] = 0x10000;
      obj[9] = 0x10000;
      obj[0] = *(s32 *)(e + 4);
      *(s16 *)((u8 *)obj + 4) = 0;
      *((u8 *)obj + 0x5c) = 3;
      obj[0xd] = 0x40000;
      obj[0xe] = 0x20000;
      obj[0x13] = 0x20000;
      obj[0x12] = 0x4000;
      obj[0x14] = param_4;
      goto next;
    }
    if ((*(u16 *)e & 0x2000) != 0) {
      base = *(volatile u32 *)0x0606363C;
    }
    else {
      base = *(volatile u32 *)0x06063424;
    }
    if (base < 0x6000000) {
      base = base | 0x20000000;
    }
    p = (u8 *)(base + ((int)*(s16 *)e & 0xdfff) * 0x3c);
    if ((*(u16 *)(p + 0x3a) & 8) != 0) {
      o[3] = o[3] | 1;
    }
    saved = *(u32 *)p;
    *(u32 *)p = saved | 0x80000000;
    ref = *(s8 *)(e + 2);
    if (ref == -1) {
      v[0] = *(s16 *)(p + 0x20) * -0x10000;
      v[1] = *(s16 *)(p + 0x22) << 16;
      v[2] = *(s16 *)(p + 0x24) * -0x10000;
      ang_a = *(s16 *)(p + 0x26);
      ang_b = *(s16 *)(p + 0x28) + 0x8000;
      ang_c = *(s16 *)(p + 0x2a);
      sc0 = *(s32 *)(p + 0x2c);
      sc1 = *(s32 *)(p + 0x30);
      sc2 = *(s32 *)(p + 0x34);
    }
    else {
      id = (int)*(s16 *)((u8 *)param_1 + ref * 8);
      if (id == -2) {
        v[0] = *(s16 *)(p + 0x20) * -0x10000 - param_3;
        v[1] = (*(s16 *)(p + 0x22) << 16) - param_4;
        v[2] = *(s16 *)(p + 0x24) * -0x10000 - param_5;
        FUN_060156b2();
        s1st_09ADC(-0x8000);
        s1st_slCalcPoint(v[0],v[1],v[2],v);
        FUN_0601568c();
        ang_a = *(s16 *)(p + 0x26);
        ang_b = *(s16 *)(p + 0x28);
        ang_c = *(s16 *)(p + 0x2a);
        sc0 = *(s32 *)(p + 0x2c);
        sc1 = *(s32 *)(p + 0x30);
        sc2 = *(s32 *)(p + 0x34);
      }
      else {
        if ((id & 0x2000) != 0) {
          base = *(volatile u32 *)0x0606363C;
        }
        else {
          base = *(volatile u32 *)0x06063424;
        }
        r5 = (u8 *)(base + (id & 0xdfff) * 0x3c);
        v[0] = (*(s16 *)(p + 0x20) - *(s16 *)(r5 + 0x20)) * 0x10000;
        v[1] = (*(s16 *)(p + 0x22) - *(s16 *)(r5 + 0x22)) * 0x10000;
        v[2] = (*(s16 *)(p + 0x24) - *(s16 *)(r5 + 0x24)) * 0x10000;
        FUN_060156b2();
        s1st_09B54((int)*(s16 *)(r5 + 0x2a));
        s1st_09ADC((int)*(s16 *)(r5 + 0x28));
        s1st_09A64((int)*(s16 *)(r5 + 0x26));
        t1 = s1st_slDivFX(*(s32 *)(r5 + 0x34),0x10000);
        t2 = s1st_slDivFX(*(s32 *)(r5 + 0x30),0x10000);
        t0 = s1st_slDivFX(*(s32 *)(r5 + 0x2c),0x10000);
        FUN_0601572c(t0,t2,t1);
        s1st_slCalcPoint(v[0],v[1],v[2],v);
        FUN_0601568c();
        ang_a = *(s16 *)(p + 0x26) - *(s16 *)(r5 + 0x26);
        ang_b = *(s16 *)(p + 0x28) - *(s16 *)(r5 + 0x28);
        ang_c = *(s16 *)(p + 0x2a) - *(s16 *)(r5 + 0x2a);
        sc0 = s1st_slDivFX(*(s32 *)(r5 + 0x2c),*(s32 *)(p + 0x2c));
        sc1 = s1st_slDivFX(*(s32 *)(r5 + 0x30),*(s32 *)(p + 0x30));
        sc2 = s1st_slDivFX(*(s32 *)(r5 + 0x34),*(s32 *)(p + 0x34));
      }
    }
    if (e[3] == 1) {
      rec[0] = v[0];
      rec[1] = v[1];
      rec[2] = v[2];
      *(s16 *)((u8 *)rec + 0xc) = ang_a;
      *(s16 *)((u8 *)rec + 0xe) = ang_b;
      *(s16 *)((u8 *)rec + 0x10) = ang_c;
      rec[5] = sc0;
      rec[6] = sc1;
      rec[7] = sc2;
      rec[8] = saved & 0x7fffffff;
    }
    else {
      obj[3] = v[0];
      obj[4] = v[1];
      obj[5] = v[2];
      *(s16 *)((u8 *)obj + 6) = ang_a;
      *(s16 *)((u8 *)obj + 8) = ang_b;
      *(s16 *)((u8 *)obj + 10) = ang_c;
      obj[7] = sc0;
      obj[8] = sc1;
      obj[9] = sc2;
      obj[0x16] = saved & 0x7fffffff;
      obj[0] = *(s32 *)(e + 4);
      *(s16 *)((u8 *)obj + 4) = 0;
      *((u8 *)obj + 0x5c) = 3;
      obj[0xd] = 0x40000;
      obj[0xe] = 0x20000;
      obj[0x13] = 0x20000;
      obj[0x12] = 0x4000;
      obj[0xf] = 0x80000000;
      obj[0x10] = 0x80000000;
      obj[0x11] = 0x80000000;
      obj[10] = 0;
      obj[0xb] = 0;
      obj[0xc] = 0;
      obj[0x14] = obj[4];
    }
next:
    e = e + 8;
    o = o + 0x38;
    ret = (int)*(s16 *)e;
  } while (ret != -1);
  return ret;
}

ORIG(0x0605F344) void f_0605F344(short *param_1,int param_2)
{
  /* funcdiff: --args 0x06090000,0x06091000 --stub 0600FB90=0,0601565C=0,0601568C=0,060156C6=0,0601572C=0 --nargs 0600FB90=0,0601565C=0,0601568C=0,060156C6=1,0601572C=3 --set 06090000=00000001000000000001ff0000000000fffd0000000000000003010100000000ffff000000000000,06091000=0000ff0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000006092000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000609204000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000006092080,06092000=00010000000010002000030001000200fd0000000001000000020000000100000001000000010000,06092040=00020000000020002000030002000200fd0000000001000000040000000100000001000000020000,06092080=00030000000030002000030003000200fd0000000001000000060000000100000001000000030000 */
  /* stale 1ST addresses stubbed with their argument counts (0601572C is reached through the callee at 0605F650); a valid list and table so the loop runs both kinds of record */
  /* stale 1ST addresses stubbed with their argument counts; a valid list and table so the loop runs both kinds of record */
  u32 pipe_frame[8];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023A38) - (*(volatile u32 *)0x06023A28),(*(volatile u32 *)0x06023A30) - (*(volatile u32 *)0x06023A20));
  FUN_060156c6(0);
  s1st_slLookAt(0x6023a30,0x6023a20,(int)(*(volatile s16 *)0x0602396C));
  FUN_0601565c();
  FUN_0600fb90();
  s1st_0A274(0x6063600);
  FUN_0601568c();
  if (*param_1 != -1) {
    sVar2 = *param_1;
    iVar5 = param_2;
    do {
      if (sVar2 != -3) {
        if (*(char *)((int)param_1 + 3) == '\x01') {
          puVar3 = *(undefined4 **)(iVar5 + 0x34);
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = *puVar3;
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = puVar3[1];
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = puVar3[2];
          (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = *(undefined2 *)(puVar3 + 3);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)((int)puVar3 + 0xe);
          (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(undefined2 *)(puVar3 + 4);
          (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = puVar3[5];
          (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = puVar3[6];
          (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = puVar3[7];
        }
        else {
          iVar4 = *(int *)(iVar5 + 0x34);
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = *(undefined4 *)(iVar4 + 0xc);
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = *(undefined4 *)(iVar4 + 0x10);
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = *(undefined4 *)(iVar4 + 0x14);
          (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = *(undefined2 *)(iVar4 + 6);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)(iVar4 + 8);
          (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(undefined2 *)(iVar4 + 10);
          (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = *(undefined4 *)(iVar4 + 0x1c);
          (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = *(undefined4 *)(iVar4 + 0x20);
          (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = *(undefined4 *)(iVar4 + 0x24);
        }
        FUN_0601565c();
        if (*(char *)(iVar5 + 2) != -1) {
          s1st_CC60(param_2 + *(char *)(iVar5 + 2) * 0x38 + 4);
        }
        if (*(char *)(iVar5 + 3) != '\0') {
          (*(short *)((u8 *)pipe_frame + 0x1A)) = (*(short *)((u8 *)pipe_frame + 0x1A)) + (short)iVar1;
        }
        f_0605F650(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)),&(*(undefined4 *)((u8 *)pipe_frame + 0xC)));
        s1st_0A274(iVar5 + 4);
        FUN_0601568c();
      }
      param_1 = param_1 + 4;
      sVar2 = *param_1;
      iVar5 = iVar5 + 0x38;
    } while (sVar2 != -1);
  }
  return;
}

ORIG(0x0605F650) void f_0605F650(int *param_1,short *param_2,undefined4 *param_3)
{
  /* funcdiff: --stub 0601572C=0 --nargs 0601572C=3 */
  /* 0601572C is an older 1ST address landing mid-function now: stubbed, its three arguments compare */
  s1st_slTranslate(*param_1,param_1[1],param_1[2]);
  if (param_2[2] != 0) {
    s1st_09B54((int)param_2[2]);
  }
  if (param_2[1] != 0) {
    s1st_09ADC((int)param_2[1]);
  }
  if (*param_2 != 0) {
    s1st_09A64((int)*param_2);
  }
  FUN_0601572c(*param_3,param_3[1],param_3[2]);
  asm volatile("");
  return;
}

ORIG(0x06060110) void f_06060110(int param_1,int *param_2,undefined4 *param_3,short *param_4)
{
  /* funcdiff: --stub 0601565C=0,0601572C=0,0601577C=0,0601568C=0 --nargs 0601565C=0,0601572C=3,0601577C=1,0601568C=0 */
  /* those four are older 1ST addresses landing mid-function now: stubbed, their arguments compare */
  if (param_1 != 0) {
    FUN_0601565c();
    s1st_slTranslate(*param_2,param_2[1],param_2[2]);
    if (param_4[2] != 0) {
      s1st_09B54((int)param_4[2]);
    }
    if (param_4[1] != 0) {
      s1st_09ADC((int)param_4[1]);
    }
    if (*param_4 != 0) {
      s1st_09A64((int)*param_4);
    }
    FUN_0601572c(*param_3,param_3[1],param_3[2]);
    FUN_0601577c(param_1);
    FUN_0601568c();
  }
  return;
}

ORIG(0x060601A8) undefined4 f_060601A8(int param_1,int param_2)
{
  /* funcdiff: --stub 06016F10=0 --nargs 06016F10=3 */
  /* 06016F10 is an older 1ST address landing mid-function now: stubbed, its three arguments compare */
  (*(volatile u16 *)0x06063408) = (u16)param_2;
  (*(volatile u16 *)0x0606340A) = (u16)param_2;
  (*(volatile u16 *)0x0606340C) = (u16)param_2;
  (*(volatile u16 *)0x0606340E) = (u16)param_2;
  return FUN_06016f10(0x6063408,(s16)param_1 * 8 + 0x25c7ff00,8);
}

ORIG(0x06060998) void f_06060998(void)
{
  /* funcdiff: --stub 06014324=0,06014390=0,06016E40=0 --nargs 06014324=3,06014390=3,06016E40=3 --set 060214F6=0A60 */
  /* older 1ST addresses landing mid-function now: stubbed, their arguments compare; the set presses three pad buttons so the counters change */
  /* those are older 1ST addresses landing mid-function now: stubbed, their arguments compare */
  int iVar1;
  
  if (((*(volatile s16 *)0x060214F6) & 0x800) != 0) {
    (*(volatile s8 *)0x06063368) = '\0';
    (*(volatile s8 *)0x06063369) = '\0';
    (*(volatile s8 *)0x0606336A) = '\0';
  }
  if (((*(volatile s32 *)0x0606336C) == 0) || (((*(volatile s16 *)0x060214F6) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x060214F6) & 0x40) == 0) {
      if (((*(volatile s16 *)0x060214F6) & 0x400) != 0) {
        (*(volatile s8 *)0x06063368) = (*(volatile s8 *)0x06063368) + -1;
      }
    }
    else {
      (*(volatile s8 *)0x06063368) = (*(volatile s8 *)0x06063368) + '\x01';
    }
    (*(volatile s32 *)0x0606336C) = 4;
  }
  if (((*(volatile s32 *)0x06063370) == 0) || (((*(volatile s16 *)0x060214F6) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x060214F6) & 0x20) == 0) {
      if (((*(volatile s16 *)0x060214F6) & 0x100) != 0) {
        (*(volatile s8 *)0x06063369) = (*(volatile s8 *)0x06063369) + -1;
      }
    }
    else {
      (*(volatile s8 *)0x06063369) = (*(volatile s8 *)0x06063369) + '\x01';
    }
    (*(volatile s32 *)0x06063370) = 4;
  }
  if (((*(volatile s32 *)0x06063374) == 0) || (((*(volatile s16 *)0x060214F6) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x060214F6) & 0x10) == 0) {
      if (((*(volatile s16 *)0x060214F6) & 0x200) != 0) {
        (*(volatile s8 *)0x0606336A) = (*(volatile s8 *)0x0606336A) + -1;
      }
    }
    else {
      (*(volatile s8 *)0x0606336A) = (*(volatile s8 *)0x0606336A) + '\x01';
    }
    (*(volatile s32 *)0x06063374) = 4;
  }
  if (0 < (*(volatile s32 *)0x0606336C)) {
    (*(volatile s32 *)0x0606336C) = (*(volatile s32 *)0x0606336C) + -1;
  }
  if (0 < (*(volatile s32 *)0x06063370)) {
    (*(volatile s32 *)0x06063370) = (*(volatile s32 *)0x06063370) + -1;
  }
  if (0 < (*(volatile s32 *)0x06063374)) {
    (*(volatile s32 *)0x06063374) = (*(volatile s32 *)0x06063374) + -1;
  }
  FUN_06014324(0x6060980,0x18,0x14);
  FUN_06014390((int)(*(volatile s8 *)0x06063368),0x18,0x15);
  FUN_06014324(0x6060988,0x18,0x16);
  FUN_06014390((int)(*(volatile s8 *)0x06063369),0x18,0x17);
  FUN_06014324(0x6060990,0x18,0x18);
  FUN_06014390((int)(*(volatile s8 *)0x0606336A),0x18,0x19);
  iVar1 = 0;
  FUN_06016e40(0x60646d0,*(undefined4 *)((*(volatile u32 *)0x06063428) + 0x3c),0x200);
  do {
    f_060608E8((int)(*(volatile s8 *)0x06063368),(int)(*(volatile s8 *)0x06063369),(int)(*(volatile s8 *)0x0606336A),iVar1 * 2 + 0x60646d0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x100);
  return;
}

ORIG(0x06060BC8) void f_06060BC8(void)
{
  /* funcdiff: --stub 06014324=0,06014390=0 --nargs 06014324=3,06014390=3 --set 060214F6=0A60 */
  /* older 1ST addresses landing mid-function now: stubbed, their arguments compare; the set presses three pad buttons so the counters change */
  /* those are older 1ST addresses landing mid-function now: stubbed, their arguments compare */
  bool bVar1;
  short *psVar2;
  int iVar3;
  uint a1;
  uint a1_00;
  uint a1_01;
  
  bVar1 = **(short **)((*(volatile u32 *)0x06063428) + 0x1c) == -1;
  if (((*(volatile s16 *)0x060214F6) & 0x800) != 0) {
    (*(volatile u8 *)0x06063378) = '\0';
    (*(volatile u8 *)0x06063379) = '\0';
    (*(volatile u8 *)0x0606337A) = '\0';
  }
  if (((*(volatile s32 *)0x0606337C) == 0) || (((*(volatile s16 *)0x060214F6) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x060214F6) & 0x40) == 0) {
      if (((*(volatile s16 *)0x060214F6) & 0x400) != 0) {
        (*(volatile u8 *)0x06063378) = (*(volatile u8 *)0x06063378) + '\x01';
      }
    }
    else {
      (*(volatile u8 *)0x06063378) = (*(volatile u8 *)0x06063378) + -1;
    }
    (*(volatile s32 *)0x0606337C) = 4;
  }
  if (((*(volatile s32 *)0x06063380) == 0) || (((*(volatile s16 *)0x060214F6) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x060214F6) & 0x20) == 0) {
      if (((*(volatile s16 *)0x060214F6) & 0x100) != 0) {
        (*(volatile u8 *)0x06063379) = (*(volatile u8 *)0x06063379) + '\x01';
      }
    }
    else {
      (*(volatile u8 *)0x06063379) = (*(volatile u8 *)0x06063379) + -1;
    }
    (*(volatile s32 *)0x06063380) = 4;
  }
  if (((*(volatile s32 *)0x06063384) == 0) || (((*(volatile s16 *)0x060214F6) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x060214F6) & 0x10) == 0) {
      if (((*(volatile s16 *)0x060214F6) & 0x200) != 0) {
        (*(volatile u8 *)0x0606337A) = (*(volatile u8 *)0x0606337A) + '\x01';
      }
    }
    else {
      (*(volatile u8 *)0x0606337A) = (*(volatile u8 *)0x0606337A) + -1;
    }
    (*(volatile s32 *)0x06063384) = 4;
  }
  if (0 < (*(volatile s32 *)0x0606337C)) {
    (*(volatile s32 *)0x0606337C) = (*(volatile s32 *)0x0606337C) + -1;
  }
  if (0 < (*(volatile s32 *)0x06063380)) {
    (*(volatile s32 *)0x06063380) = (*(volatile s32 *)0x06063380) + -1;
  }
  if (0 < (*(volatile s32 *)0x06063384)) {
    (*(volatile s32 *)0x06063384) = (*(volatile s32 *)0x06063384) + -1;
  }
  iVar3 = *(int *)((*(volatile u32 *)0x06063428) + 0x1c);
  a1 = (int)*(short *)(iVar3 + 0x12) + (int)(*(volatile u8 *)0x06063378) & 0x1f;
  a1_01 = (int)*(short *)(iVar3 + 0x14) + (int)(*(volatile u8 *)0x06063379) & 0x1f;
  if (bVar1) {
    psVar2 = (short *)(*(int *)((*(volatile u32 *)0x06063428) + 0xc) + 0xc);
  }
  else {
    psVar2 = (short *)(iVar3 + 0x16);
  }
  a1_00 = (int)*psVar2 + (int)(*(volatile u8 *)0x0606337A) & 0x1f;
  s1st_set_sys_byte(5,a1);
  s1st_set_sys_byte(1,a1_01);
  if (bVar1) {
    FUN_06014324(0x6060ba4,0x18,0x14);
    FUN_06014390(a1 + 1,0x18,0x15);
    FUN_06014390(0x1f - a1,0x14,0x15);
    s1st_set_sys_byte(-5,a1_00);
  }
  else {
    s1st_set_sys_byte(-7,a1_00);
    FUN_06014324(0x6060ba4,0x18,0x14);
    FUN_06014390(a1 + 1,0x18,0x15);
    FUN_06014390(0x1f - a1,0x14,0x15);
    FUN_06014324(0x6060bb0,0x18,0x16);
    FUN_06014390(a1_01 + 1,0x18,0x17);
    FUN_06014390(0x1f - a1_01,0x14,0x17);
  }
  FUN_06014324(0x6060bbc,0x18,0x18);
  FUN_06014390(a1_00 + 1,0x18,0x19);
  FUN_06014390(0x1f - a1_00,0x14,0x19);
  return;
}

ORIG(0x06060E90) void f_06060E90(void)
{
  /* funcdiff: --stub 06010D10=0,06010DC0=0,06011250=0,060140CC=0,0601429C=0,06014324=0,0602A330=0,0602A33C=0,06070060=0,06070138=0x060E0000/0x060E1000,06070198=0,060702C4=0,060702D0=0,060702DC=0 --nargs 06010D10=2,06010DC0=1,06011250=1,060140CC=0,0601429C=2,06014324=3,0602A330=0,0602A33C=0,06070060=1,06070138=1,06070198=2,060702C4=2,060702D0=3,060702DC=0 --set 060214E8=0800 */
  /* older 1ST addresses (landing mid-function now) and the X022 exports are stubbed, their arguments compare; the pad bit set lets the wait loop end at once; camera_follow_obj reads r4 and r5 only (the original passes whatever its registers hold: 62 and 0 left from the earlier calls) */
  u32 pipe_frame[18];
  int iVar1;
  
  f_060615F8((u8 *)pipe_frame,0x6060e48,0xe);
  x002_cutscene_begin();
  x022_cutscene_start((int)pipe_frame);
  x022_actor_wait_move(0x3e,0);
  (*(volatile u32 *)0x060648D0) = x022_say_at(0x3d);
  (*(volatile u32 *)0x060648D4) = x022_say_at(0x3e);
  *(undefined1 *)((*(volatile u32 *)0x060648D0) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x060648D4) + 0x5d) = 0;
  iVar1 = (*(volatile u32 *)0x060648D0);
  *(undefined4 *)((*(volatile u32 *)0x060648D0) + 0xc) = (*(volatile u32 *)0x06023A30);
  *(undefined4 *)(iVar1 + 0x10) = (*(volatile u32 *)0x06023A34);
  *(undefined4 *)(iVar1 + 0x14) = (*(volatile u32 *)0x06023A38);
  iVar1 = (*(volatile u32 *)0x060648D4);
  *(undefined4 *)((*(volatile u32 *)0x060648D4) + 0xc) = (*(volatile u32 *)0x06023A20);
  *(undefined4 *)(iVar1 + 0x10) = (*(volatile u32 *)0x06023A24);
  *(undefined4 *)(iVar1 + 0x14) = (*(volatile u32 *)0x06023A28);
  x022_camera_follow_obj(0x3e,0);
  ((s32 (*)())0x060702D0)((*(volatile u32 *)0x060648D0),(*(volatile u32 *)0x060648D4),0);
  FUN_0601429c((*(volatile u32 *)0x06023A40),(*(volatile u32 *)0x06023A44));
  FUN_060140cc();
  FUN_06010d10(FN(0x06061208),0x100);
  while (((*(volatile u16 *)0x060214E8) & 0x800) == 0) {
    FUN_06011250(1);
  }
  iVar1 = 7;
  do {
    FUN_06014324((*(u8 *volatile *)0x0606338C),0x10,iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x19);
  FUN_06010dc0(FN(0x06061208));
  x022_camrig_start();
  x002_cutscene_end();
  return;
}

ORIG(0x06061208) void f_06061208(void)
{
  /* funcdiff: --stub 06014324=0,06014358=0,06014390=0 --nargs 06014324=3,06014358=3,06014390=3 */
  /* those are older 1ST addresses landing mid-function now: stubbed, their arguments compare */
  bool bVar1;
  char cVar2;
  int iVar3;
  ushort uVar5;
  dword dVar4;
  
  if (((*(volatile u16 *)0x060214E8) & 0x10) == 0) {
    (*(volatile s8 *)0x06063391) = '\0';
  }
  else if ((*(volatile s8 *)0x06063391) == '\0') {
    (*(volatile s8 *)0x06063390) = (*(volatile s8 *)0x06063390) == '\0';
    (*(volatile s8 *)0x06063391) = '\x01';
  }
  cVar2 = '\0';
  if ((((*(volatile u16 *)0x060214E8) & 0x200) != 0) && (cVar2 = (*(volatile s8 *)0x06063393), (*(volatile s8 *)0x06063393) == '\0')) {
    (*(volatile s8 *)0x06063392) = (*(volatile s8 *)0x06063392) == '\0';
    cVar2 = '\x01';
  }
  (*(volatile s8 *)0x06063393) = cVar2;
  if ((*(volatile s8 *)0x06063390) == '\0') {
    f_06060FDC((u16)((*(volatile u16 *)0x060214E8)),(*(volatile u32 *)0x060648D4));
    uVar5 = (*(volatile u16 *)0x060214F6);
  }
  else {
    f_06060FDC((u16)((*(volatile u16 *)0x060214F6)),(*(volatile u32 *)0x060648D4));
    uVar5 = (*(volatile u16 *)0x060214E8);
  }
  f_06060FDC((u16)(uVar5),(*(volatile u32 *)0x060648D0));
  iVar3 = 7;
  if ((*(volatile s8 *)0x06063392) == '\0') {
    if ((*(volatile s8 *)0x06063390) == '\0') {
      FUN_06014324(0x6061148,0x15,7);
      dVar4 = 0x6061150;
    }
    else {
      FUN_06014324(0x6061150,0x15,7);
      dVar4 = 0x6061148;
    }
    FUN_06014324(dVar4,0x15,0xc);
    FUN_06014324(0x6061158,0x1c,7);
    iVar3 = *(int *)((*(volatile u32 *)0x060648D0) + 0xc);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_06014390((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,8);
    FUN_06014324(0x6061160,0x15,8);
    iVar3 = *(int *)((*(volatile u32 *)0x060648D0) + 0x10);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_06014390((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,9);
    FUN_06014324(0x6061168,0x15,9);
    iVar3 = *(int *)((*(volatile u32 *)0x060648D0) + 0x14);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_06014390((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,10);
    FUN_06014324(0x6061170,0x15,10);
    FUN_06014324(0x6061178,0x1c,0xc);
    iVar3 = *(int *)((*(volatile u32 *)0x060648D4) + 0xc);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_06014390((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,0xd);
    FUN_06014324(0x6061180,0x15,0xd);
    iVar3 = *(int *)((*(volatile u32 *)0x060648D4) + 0x10);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_06014390((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,0xe);
    FUN_06014324(0x6061188,0x15,0xe);
    iVar3 = *(int *)((*(volatile u32 *)0x060648D4) + 0x14);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_06014390((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,0xf);
    FUN_06014324(0x6061190,0x15,0xf);
    FUN_06014358((int)*(*(s16 *volatile *)0x0603CA20),0x1c,0x11);
    FUN_06014324(0x6061198,0x10,0x11);
    FUN_06014358((int)(*(s16 *volatile *)0x0603CA20)[1],0x1c,0x12);
    FUN_06014324(0x60611a4,0x10,0x12);
    iVar3 = *(*(s32 *volatile *)0x0603CA2C);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_06014390((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,0x13);
    FUN_06014324(0x60611b0,0x10,0x13);
    FUN_06014324(0x60611bc,0x10,0x15);
    FUN_06014324(0x60611d4,0x10,0x16);
    FUN_06014324(0x60611e4,0x10,0x17);
    FUN_06014324(0x60611f8,0x10,0x18);
  }
  else {
    bVar1 = false;
    do {
      if (!bVar1) {
        FUN_06014324((*(u8 *volatile *)0x0606338C),0x10,iVar3);
      }
      iVar3 = iVar3 + 1;
      bVar1 = iVar3 == 0x16;
    } while (iVar3 < 0x19);
    FUN_06014324(0x6061138,0x10,0x16);
  }
  return;
}

ORIG(0x060614F0) void f_060614F0(int param_1,int param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 06010D10=0,06010DC0=0,06011250=0,06014324=0,060702C4=0,060702D0=0,060702DC=0 --nargs 06010D10=2,06010DC0=1,06011250=1,06014324=3,060702C4=4,060702D0=3,060702DC=0 --set 060214E8=0800 */
  /* older 1ST addresses (landing mid-function now) and the X022 exports are stubbed, their arguments compare; the pad bit set lets the wait loop end at once */
  int iVar1;
  
  x022_camera_follow_obj(param_1,param_2,param_3,param_4);
  (*(volatile u32 *)0x060648D0) = param_1;
  (*(volatile u32 *)0x060648D4) = param_2;
  ((s32 (*)())0x060702D0)(param_1,param_2,0);
  FUN_06010d10(FN(0x06061208),0x100);
  while (((*(volatile u16 *)0x060214E8) & 0x800) == 0) {
    FUN_06011250(1);
  }
  iVar1 = 7;
  do {
    FUN_06014324((*(u8 *volatile *)0x0606338C),0x10,iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x19);
  FUN_06010dc0(FN(0x06061208));
  x022_camrig_start();
  return;
}


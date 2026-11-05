/* X1BTL99.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define dbg_24 ((s32 (*)())0x06040024)
#define dbg_30 ((s32 (*)())0x06040030)
#define dbg_3C ((s32 (*)())0x0604003C)
#define x005_field_12 ((s32 (*)())0x06040108)
#define x005_field_6 ((s32 (*)())0x06040048)
#define FUN_060042f8 ((s32 (*)())0x060042F8)
#define FUN_060086c0 ((s32 (*)())0x060086C0)
#define FUN_060086ec ((s32 (*)())0x060086EC)
#define FUN_0600a43c ((s32 (*)())0x0600A43C)
#define FUN_0600a874 ((s32 (*)())0x0600A874)
#define FUN_0600a880 ((s32 (*)())0x0600A880)
#define FUN_0600a8b8 ((s32 (*)())0x0600A8B8)
#define FUN_0600cae4 ((s32 (*)())0x0600CAE4)
#define FUN_0600ce28 ((s32 (*)())0x0600CE28)
#define FUN_060108b4 ((s32 (*)())0x060108B4)
#define FUN_06014a98 ((s32 (*)())0x06014A98)
#define FUN_060180ac ((s32 (*)())0x060180AC)
#define FUN_06018118 ((s32 (*)())0x06018118)
#define FUN_06019278 ((s32 (*)())0x06019278)
#define FUN_060192a8 ((s32 (*)())0x060192A8)
#define FUN_060192e0 ((s32 (*)())0x060192E0)
#define FUN_06019754 ((s32 (*)())0x06019754)
#define FUN_0601a9cc ((s32 (*)())0x0601A9CC)
#define FUN_0602c884 ((s32 (*)())0x0602C884)
#define FUN_0602c890 ((s32 (*)())0x0602C890)
#define FUN_0602c89c ((s32 (*)())0x0602C89C)
#define FUN_0602c8a8 ((s32 (*)())0x0602C8A8)
#define FUN_0602c9c8 ((s32 (*)())0x0602C9C8)
#define FUN_06040090 ((s32 (*)())0x06040090)
#define FUN_060400f0 ((s32 (*)())0x060400F0)
#define FUN_06040150 ((s32 (*)())0x06040150)
#define FUN_06048024 ((s32 (*)())0x06048024)
#define FUN_0605800c ((s32 (*)())0x0605800C)
#define FUN_0605803c ((s32 (*)())0x0605803C)
#define f_060606D0 ((s32 (*)())0x060606D0)
#define f_06060914 ((s32 (*)())0x06060914)
#define f_060610F4 ((s32 (*)())0x060610F4)
#define f_0606115C ((s32 (*)())0x0606115C)
#define f_060611DC ((s32 (*)())0x060611DC)
#define f_06061310 ((s32 (*)())0x06061310)
#define f_060613B0 ((s32 (*)())0x060613B0)
#define f_060615E0 ((s32 (*)())0x060615E0)
byte f_0605E12C(void);
uint f_0605E174(undefined4 param_1,undefined4 param_2);
int f_0605E1D0(void);
void f_0605E230(void);
void f_0605E2C0(int param_1,int param_2);
void f_0605E310(int param_1,int param_2);
undefined4 f_0605E36C(void);
undefined4 f_0605E394(void);
undefined4 f_0605E3BC(void);
undefined4 f_0605E43C(void);
undefined4 f_0605E4B4(void);
undefined4 f_0605E4D8(word param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
void f_0605E6D0(void);
undefined4 f_0605E784(void);
undefined4 f_0605E7B8(int param_1);
undefined4 f_0605E864(int param_1);
void f_0605EE14(short *param_1,int param_2);
void f_0605EF98(short *param_1,int param_2);
void f_0605F15C(void);
void f_0605F1DC(int *param_1);
void f_0605F360(int *param_1);
dword f_0605F3B0(int param_1);
void f_0605F40C(int param_1,undefined4 param_2,undefined4 param_3);
void f_0605F448(int param_1);
void f_0605F488(int param_1,int param_2);
undefined4 f_0605F4C0(int param_1);
void f_0605F4F8(int param_1);
undefined4 f_0605F540(int param_1);
void f_0605F578(int param_1,int param_2,undefined4 param_3);
void f_0605F5E0(undefined4 param_1,int param_2);
void f_0605F64C(int param_1);
undefined4 f_0605F6AC(void);
void f_0605F84C(void);
short * f_0605F8C8(word param_1);
undefined1 f_0605F98C(short param_1);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) char f_0605FA04(short param_1,int param_2,short param_3,int param_4);
int f_0605FBA0(int param_1,undefined4 param_2);

ORIG(0x0605E12C) byte f_0605E12C(void)
{
  byte bVar1;
  int iVar2;
  byte bVar3;
  
  iVar2 = FUN_0602c884();
  bVar1 = *(byte *)((uint)*(byte *)(iVar2 + 0x7e) * 0x40 + (uint)*(byte *)(iVar2 + 0x7c) + 0x60b8000
                   );
  bVar3 = 0;
  if (bVar1 >> 4 == 1) {
    bVar3 = bVar1 & 0xf;
  }
  return bVar3;
}

ORIG(0x0605E174) uint f_0605E174(undefined4 param_1,undefined4 param_2)
{
  byte bVar1;
  int iVar2;
  int extraout_r2;
  int extraout_r3;
  uint uVar3;
  uint uVar4;
  code *pcVar5;
  
  iVar2 = FUN_0602c884();
  uVar4 = 0;
  pcVar5 = (code *)0x6022f6a;
  (*(code *)0x6022f6a)(*(undefined1 *)(iVar2 + 0x7e),param_2,0);
  uVar3 = (uint)*(byte *)(extraout_r2 + 0x7c);
  (*pcVar5)();
  bVar1 = *(byte *)((uVar3 & 0x3f) + extraout_r3 * 0x40 + 0x60b8000);
  if (bVar1 >> 4 == 2) {
    uVar4 = bVar1 & 0xf;
  }
  return uVar4;
}

ORIG(0x0605E1D0) int f_0605E1D0(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = FUN_0602c890(0x22d);
  if (iVar1 == 0) {
    iVar3 = 999;
  }
  else {
    iVar1 = 0x80;
    do {
      iVar2 = FUN_0602c884(iVar1);
      if ((*(short *)(iVar2 + 0x4c) == 0xe) && (0 < *(short *)(iVar2 + 0x82))) {
        iVar3 = iVar3 + 1;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0xa3);
  }
  return iVar3;
}

ORIG(0x0605E230) void f_0605E230(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = FUN_0602c884(iVar2);
    if ((*(char *)(iVar1 + 0x98) == '\x04') && (0 < *(short *)(iVar1 + 0x82))) {
      x012_find_boss();
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x3c);
  iVar2 = 0x80;
  do {
    iVar1 = FUN_0602c884(iVar2);
    if ((*(char *)(iVar1 + 0x98) == '\x04') && (0 < *(short *)(iVar1 + 0x82))) {
      *(short *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xa3);
  return;
}

ORIG(0x0605E2C0) void f_0605E2C0(int param_1,int param_2)
{
  FUN_0602c89c(0x22d);
  *(undefined1 *)(param_2 * 0x80 + param_1 * 2 + 0x60b6001) = 2;
  *(undefined1 *)(param_2 * 0x40 + param_1 + 0x60b8000) = 0x1a;
  return;
}

ORIG(0x0605E310) void f_0605E310(int param_1,int param_2)
{
  FUN_0602c8a8(0x22d);
  *(undefined1 *)(param_2 * 0x80 + param_1 * 2 + 0x60b6001) = 0;
  *(undefined1 *)(param_2 * 0x40 + param_1 + 0x60b8000) = 0x3b;
  return;
}

ORIG(0x0605E36C) undefined4 f_0605E36C(void)
{
  undefined4 uVar1;
  
  uVar1 = FUN_060180ac(0x6060360,10,10);
  return uVar1;
}

ORIG(0x0605E394) undefined4 f_0605E394(void)
{
  undefined4 uVar1;
  
  uVar1 = FUN_060180ac(0x6060388,10,10);
  return uVar1;
}

ORIG(0x0605E3BC) undefined4 f_0605E3BC(void)
{
  undefined4 uVar1;
  
  uVar1 = FUN_060180ac(0x60603b0,10,10);
  return uVar1;
}

ORIG(0x0605E43C) undefined4 f_0605E43C(void)
{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = FUN_0605800c(4);
  iVar2 = f_060613B0(0xc5);
  dbg_24();
  *(undefined2 *)(iVar2 + 8) = *(undefined2 *)(iVar1 + 8);
  *(undefined1 *)(iVar2 + 0x5d) = *(undefined1 *)(iVar1 + 0x5d);
  FUN_06040090(iVar1);
  piVar3 = (int *)FUN_0605803c(4);
  *piVar3 = iVar2;
  return 0;
}

ORIG(0x0605E4B4) undefined4 f_0605E4B4(void)
{
  undefined4 uVar1;
  
  uVar1 = FUN_060180ac(0x60604a8,10,10);
  return uVar1;
}

ORIG(0x0605E4D8) undefined4 f_0605E4D8(word param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  if ((param_1 == 0x80) && (*(byte *)((*(volatile u32 *)0x0602C854) + 0x11f) < 5)) {
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    *param_5 = 0xffff;
    param_5[1] = 0xffff;
    return 1;
  }
  return 0;
}

ORIG(0x0605E6D0) void f_0605E6D0(void)
{
  int iVar1;
  
  (*(byte *volatile *)0x06063838) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06063838) & 2) == 0) {
    (*(volatile u32 *)0x06063834) = 0x29210c;
    (*(volatile u16 *)0x06063830) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06063834) = 0x60a000c;
    (*(volatile u16 *)0x06063830) = (*(volatile s16 *)0x060A0008);
  }
  f_0606115C();
  f_060611DC(0x6063188);
  f_060615E0(0x66,0x200000);
  FUN_06048024(0x60631d0);
  iVar1 = f_060613B0(10000);
  *(dword *)(iVar1 + 0xc) = 0x4e200000;
  *(dword *)(iVar1 + 0x3c) = 0x4e200000;
  iVar1 = f_060613B0(0xc5);
  *(dword *)(iVar1 + 0xc) = 0x4e200000;
  *(dword *)(iVar1 + 0x3c) = 0x4e200000;
  return;
}

ORIG(0x0605E784) undefined4 f_0605E784(void)
{
  f_060606D0();
  FUN_06014a98(0x6061224,0x100);
  FUN_06014a98(0x60616ac,10);
  return 0;
}

ORIG(0x0605E7B8) undefined4 f_0605E7B8(int param_1)
{
  int iVar1;
  int iVar2;
  dword dVar3;
  code *pcVar4;
  int iVar5;
  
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
    iVar5 = (int)(short)((uint)iVar2 >> 0x10);
    iVar2 = FUN_0600a880(iVar1 * iVar1 + iVar5 * iVar5);
    if (iVar2 < *(short *)(param_1 + 0x68)) {
      iVar2 = 1;
    }
    else {
      dVar3 = 0x100000;
      pcVar4 = (code *)0x6023024;
      (*(code *)0x6023024)(iVar1 * 0x100000,(int)*(short *)(param_1 + 0x68));
      (*pcVar4)(iVar5 * dVar3);
      dbg_30();
      iVar2 = 2;
    }
    x005_field_6(param_1,iVar2);
  }
  return 1;
}

ORIG(0x0605E864) undefined4 f_0605E864(int param_1)
{
  short sVar1;
  short sVar2;
  word wVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_1 + 0x6c);
  if (iVar4 != 0) {
    *(byte *)(param_1 + 0x62) = *(byte *)(param_1 + 0x62) & 0xfe;
    sVar2 = FUN_0600a8b8(*(int *)(iVar4 + 0x14) - *(int *)(param_1 + 0x14),
                         *(int *)(iVar4 + 0xc) - *(int *)(param_1 + 0xc));
    sVar1 = *(short *)(param_1 + 8);
    wVar3 = sVar2 - sVar1;
    if (wVar3 != 0) {
      if ((short)0x1000 < (short)wVar3) {
        wVar3 = 0x1000;
      }
      if ((short)wVar3 < (short)0xf000) {
        wVar3 = 0xf000;
      }
      *(short *)(param_1 + 8) = wVar3 + sVar1;
    }
  }
  return 1;
}

ORIG(0x0605EE14) void f_0605EE14(short *param_1,int param_2)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  short sVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  
  sVar1 = FUN_0600a8b8((*(volatile u32 *)0x06024538) - (*(volatile u32 *)0x06024528),(*(volatile u32 *)0x06024530) - (*(volatile u32 *)0x06024520));
  FUN_060192e0(0);
  FUN_060086ec(0x6024530,0x6024520,(int)(*(volatile s16 *)0x0602446E));
  FUN_06019278();
  FUN_060108b4();
  FUN_0600a43c(0x6063a10);
  FUN_060192a8();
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
        FUN_06019278();
        if (*(char *)(iVar5 + 2) != -1) {
          FUN_0600ce28(param_2 + *(char *)(iVar5 + 2) * 0x38 + 4);
        }
        if (*(char *)(iVar5 + 3) != '\0') {
          (*(short *)((u8 *)pipe_frame + 0x1A)) = (*(short *)((u8 *)pipe_frame + 0x1A)) + sVar1;
        }
        f_060610F4(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)),&(*(undefined4 *)((u8 *)pipe_frame + 0xC)));
        FUN_0600a43c(iVar5 + 4);
        FUN_060192a8();
      }
      param_1 = param_1 + 4;
      sVar2 = *param_1;
      iVar5 = iVar5 + 0x38;
    } while (sVar2 != -1);
  }
  return;
}

ORIG(0x0605EF98) void f_0605EF98(short *param_1,int param_2)
{
  u32 pipe_frame[20];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_0602c890(0x113);
  if (iVar1 != 1) {
    FUN_06019278();
    (*(int *)((u8 *)pipe_frame + 0x18)) = *(short *)((*(volatile u32 *)0x06063838) + 0x10) * 0x20000;
    (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(*(volatile s16 *)0x06063A00) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x20)) = (int)(*(volatile s16 *)0x06063A44) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x24)) = (int)(*(volatile s16 *)0x06063A08) << 0x10;
    iVar1 = (int)(*(volatile s16 *)0x06063A0A);
    if (*param_1 != -1) {
      do {
        if (-1 < *param_1) {
          FUN_0600ce28(param_2 + 4);
          if ((*(volatile s8 *)0x06063A46) == '\x01') {
            FUN_06019278();
            FUN_060086c0(0,0,0,&(*(int *)((u8 *)pipe_frame + 0xC)));
            FUN_0600ce28(0x6063a10);
            FUN_060086c0((*(int *)((u8 *)pipe_frame + 0xC)),(*(undefined4 *)((u8 *)pipe_frame + 0x10)),(*(int *)((u8 *)pipe_frame + 0x14)),&(*(int *)((u8 *)pipe_frame + 0xC)));
            FUN_060192a8();
            if (((((*(int *)((u8 *)pipe_frame + 0xC)) < (*(int *)((u8 *)pipe_frame + 0x1C))) || ((*(int *)((u8 *)pipe_frame + 0x14)) < (*(int *)((u8 *)pipe_frame + 0x20)))) || ((*(int *)((u8 *)pipe_frame + 0x24)) < (*(int *)((u8 *)pipe_frame + 0xC)))) ||
               (iVar1 << 0x10 < (*(int *)((u8 *)pipe_frame + 0x14)))) goto LAB_0605f096;
          }
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0;
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0;
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0;
          iVar2 = FUN_0600cae4(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x18)));
          if (-1 < iVar2) {
            if (*(char *)((int)param_1 + 3) == '\x01') {
              iVar2 = *(int *)(*(int *)(param_2 + 0x34) + 0x20);
            }
            else {
              if (*(short *)(*(int *)(param_2 + 0x34) + 0x68) != 0) goto LAB_0605f096;
              iVar2 = *(int *)(*(int *)(param_2 + 0x34) + 0x58);
            }
            if (iVar2 != 0) {
              FUN_06019754();
            }
          }
        }
LAB_0605f096:
        param_1 = param_1 + 4;
        param_2 = param_2 + 0x38;
      } while (*param_1 != -1);
    }
    FUN_060192a8();
  }
  return;
}

ORIG(0x0605F15C) void f_0605F15C(void)
{
  int iVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06063A04) = 0x6057000;
  iVar2 = 0;
  iVar1 = 0;
  do {
    iVar2 = iVar2 + 1;
    *(dword *)((*(volatile u32 *)0x06063A04) + iVar1 + 0x1c) = 0x7fffffff;
    iVar1 = iVar1 + 0x24;
  } while (iVar2 < 0x60);
  return;
}

ORIG(0x0605F1DC) void f_0605F1DC(int *param_1)
{
  int iVar1;
  
  (*(volatile u8 *)0x06063A46) = 0;
  iVar1 = *param_1;
  (*(volatile u32 *)0x06063A40) = param_1;
  while (iVar1 != 0) {
    f_06060914(*param_1,param_1[1],param_1[2],param_1[3],param_1[4]);
    param_1 = param_1 + 5;
    iVar1 = *param_1;
  }
  return;
}

ORIG(0x0605F360) void f_0605F360(int *param_1)
{
  int iVar1;
  
  iVar1 = *param_1;
  (*(volatile u32 *)0x06063A40) = param_1;
  while (iVar1 != 0) {
    f_06061310(*param_1,param_1[1]);
    param_1 = param_1 + 5;
    iVar1 = *param_1;
  }
  return;
}

ORIG(0x0605F3B0) dword f_0605F3B0(int param_1)
{
  code *pcVar1;
  dword dVar2;
  int iVar3;
  
  if (param_1 < 10000) {
    pcVar1 = (code *)0x6061268;
    iVar3 = (int)(short)param_1;
  }
  else {
    iVar3 = param_1 + -10000;
    pcVar1 = (code *)0x60612c0;
  }
  dVar2 = (*pcVar1)(iVar3);
  if (dVar2 == 0) {
    FUN_060180ac(0x6061394,10,10);
    FUN_06018118(param_1,10,0xb);
    dVar2 = 0x60637b4;
  }
  return dVar2;
}

ORIG(0x0605F40C) void f_0605F40C(int param_1,undefined4 param_2,undefined4 param_3)
{
  code *pcVar1;
  int iVar2;
  
  if (param_1 < 10000) {
    pcVar1 = (code *)0x6061268;
    param_1 = (int)(short)param_1;
  }
  else {
    param_1 = param_1 + -10000;
    pcVar1 = (code *)0x60612c0;
  }
  iVar2 = (*pcVar1)(param_1);
  if (iVar2 != 0) {
    *(undefined4 *)(iVar2 + 0x38) = param_3;
    *(undefined4 *)(iVar2 + 0x34) = param_2;
  }
  return;
}

ORIG(0x0605F448) void f_0605F448(int param_1)
{
  code *pcVar1;
  int iVar2;
  
  if (param_1 < 10000) {
    pcVar1 = (code *)0x6061268;
    param_1 = (int)(short)param_1;
  }
  else {
    param_1 = param_1 + -10000;
    pcVar1 = (code *)0x60612c0;
  }
  iVar2 = (*pcVar1)(param_1);
  if (iVar2 != 0) {
    dbg_3C();
  }
  return;
}

ORIG(0x0605F488) void f_0605F488(int param_1,int param_2)
{
  code *pcVar1;
  int a0;
  
  if (param_1 < 10000) {
    pcVar1 = (code *)0x6061268;
    param_1 = (int)(short)param_1;
  }
  else {
    param_1 = param_1 + -10000;
    pcVar1 = (code *)0x60612c0;
  }
  a0 = (*pcVar1)(param_1);
  if (a0 != 0) {
    x005_field_12(a0,param_2);
  }
  return;
}

ORIG(0x0605F4C0) undefined4 f_0605F4C0(int param_1)
{
  code *pcVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (param_1 < 10000) {
    pcVar1 = (code *)0x6061268;
    param_1 = (int)(short)param_1;
  }
  else {
    param_1 = param_1 + -10000;
    pcVar1 = (code *)0x60612c0;
  }
  iVar2 = (*pcVar1)(param_1);
  uVar3 = 0;
  if (iVar2 != 0) {
    uVar3 = FUN_06040150(iVar2);
  }
  return uVar3;
}

ORIG(0x0605F4F8) void f_0605F4F8(int param_1)
{
  code *pcVar1;
  int iVar2;
  
  if (param_1 < 10000) {
    pcVar1 = (code *)0x6061268;
    param_1 = (int)(short)param_1;
  }
  else {
    param_1 = param_1 + -10000;
    pcVar1 = (code *)0x60612c0;
  }
  iVar2 = (*pcVar1)(param_1);
  if (iVar2 != 0) {
    dbg_30();
  }
  return;
}

ORIG(0x0605F540) undefined4 f_0605F540(int param_1)
{
  code *pcVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (param_1 < 10000) {
    pcVar1 = (code *)0x6061268;
    param_1 = (int)(short)param_1;
  }
  else {
    param_1 = param_1 + -10000;
    pcVar1 = (code *)0x60612c0;
  }
  iVar2 = (*pcVar1)(param_1);
  uVar3 = 0;
  if (iVar2 != 0) {
    uVar3 = FUN_060400f0(iVar2);
  }
  return uVar3;
}

ORIG(0x0605F578) void f_0605F578(int param_1,int param_2,undefined4 param_3)
{
  code *pcVar1;
  int a0;
  int a1;
  
  if (param_1 < 10000) {
    pcVar1 = (code *)0x6061268;
    param_1 = (int)(short)param_1;
  }
  else {
    param_1 = param_1 + -10000;
    pcVar1 = (code *)0x60612c0;
  }
  a1 = param_2;
  a0 = (*pcVar1)(param_1);
  if (a0 != 0) {
    x005_field_12(a0,a1);
    *(undefined4 *)(a0 + 0x28) = 0;
    *(undefined4 *)(a0 + 0x2c) = 0;
    *(undefined4 *)(a0 + 0x30) = 0;
    *(int *)(a0 + 0xc) = param_2;
    *(undefined4 *)(a0 + 0x14) = param_3;
    *(dword *)(a0 + 0x3c) = 0x80000000;
    *(dword *)(a0 + 0x40) = 0x80000000;
    *(dword *)(a0 + 0x3c) = 0x80000000;
  }
  return;
}

ORIG(0x0605F5E0) void f_0605F5E0(undefined4 param_1,int param_2)
{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  
  puVar4 = (undefined4 *)0x60642a0;
  if (param_2 < 0) {
    param_2 = param_2 + 0x1ff;
  }
  iVar2 = 0;
  (*(code *)0x6022f86)(param_2);
  iVar3 = 0;
  do {
    iVar2 = (int)(short)((short)iVar2 + (short)param_2);
    uVar1 = FUN_060042f8(iVar2);
    uVar1 = FUN_0600a874(param_1,uVar1);
    *puVar4 = uVar1;
    iVar3 = iVar3 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar3 < 0x200);
  return;
}

ORIG(0x0605F64C) void f_0605F64C(int param_1)
{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  piVar1 = (int *)0x6063aa0;
  iVar5 = (int)(short)((ushort)((uint)(*(volatile s32 *)0x060637AC) >> 0x10) & 0x1ff);
  (*(volatile s32 *)0x060637AC) = (*(volatile s32 *)0x060637AC) + param_1;
  iVar3 = 0;
  piVar4 = (int *)0x6024790;
  piVar2 = (int *)(iVar5 * 4 + 0x60642a0);
  do {
    iVar5 = iVar5 + 1;
    *piVar1 = *piVar4 + *piVar2;
    piVar1 = piVar1 + 1;
    piVar2 = piVar2 + 1;
    if (0x1ff < iVar5) {
      iVar5 = 0;
      piVar2 = (int *)0x60642a0;
    }
    iVar3 = iVar3 + 1;
    piVar4 = piVar4 + 1;
  } while (iVar3 < 0x200);
  return;
}

ORIG(0x0605F6AC) undefined4 f_0605F6AC(void)
{
  undefined4 uVar1;
  
  uVar1 = FUN_0601a9cc(0x25e20000,0x6063aa0,0x800);
  return uVar1;
}

ORIG(0x0605F84C) void f_0605F84C(void)
{
  int iVar1;
  int *piVar2;
  
  if ((*(int *)((*(volatile u32 *)0x06064AA0) + (*(volatile u32 *)0x06064AD0) * 4) != -1) && ((*(volatile u32 *)0x06064AA0) != 0)) {
    iVar1 = 0;
    if ((*(volatile u32 *)0x06063A90) == 0) {
      piVar2 = (int *)0x6064ab0;
      do {
        if (*piVar2 != 0) {
          *(short *)(*piVar2 + 2) = (short)*(undefined4 *)((*(volatile u32 *)0x06064AA0) + (*(volatile u32 *)0x06064AD0) * 4);
        }
        iVar1 = iVar1 + 1;
        piVar2 = piVar2 + 1;
      } while (iVar1 < 8);
      (*(volatile u32 *)0x06063A90) = *(int *)((*(volatile u32 *)0x06064AD0) * 4 + (*(volatile u32 *)0x06064AA0) + 4);
      (*(volatile u32 *)0x06064AD0) = (*(volatile u32 *)0x06064AD0) + 2;
    }
    else {
      (*(volatile u32 *)0x06063A90) = (*(volatile u32 *)0x06063A90) + -1;
    }
  }
  return;
}

ORIG(0x0605F8C8) short * f_0605F8C8(word param_1)
{
  int iVar1;
  short *psVar2;
  word wVar3;
  short sVar4;
  int iVar5;
  
  if (0x7f < (short)param_1) {
    wVar3 = 0x80;
    iVar5 = 0;
    do {
      psVar2 = *(short **)((*(volatile u32 *)0x0606312C) + iVar5 * 4);
      if (psVar2 != (short *)0x0) {
        sVar4 = 0;
        if (0 < *psVar2) {
          do {
            iVar1 = (int)sVar4;
            if ((-1 < psVar2[iVar1 * 0x1a + 5]) && (-1 < psVar2[iVar1 * 0x1a + 6])) {
              if (wVar3 == param_1) {
                return psVar2 + iVar1 * 0x1a + 5;
              }
              wVar3 = wVar3 + 1;
            }
            sVar4 = sVar4 + 1;
          } while (sVar4 < *psVar2);
        }
      }
      iVar5 = (int)(short)((short)iVar5 + 1);
    } while (iVar5 < 4);
  }
  return (short *)0x0;
}

ORIG(0x0605F98C) undefined1 f_0605F98C(short param_1)
{
  u32 pipe_frame[43];   /* the stack locals at Ghidra's offsets */
  short sVar2;
  int iVar1;
  
  sVar2 = FUN_0602c9c8();
  iVar1 = x012_ai_strategy_item((int)param_1,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x90)),0,0);
  if (iVar1 == 1) {
    iVar1 = 0;
    if (((short *)((u8 *)pipe_frame + 0x90))[0] < 1) {
      return 0;
    }
    do {
      if (((short *)((u8 *)pipe_frame + 0x0))[iVar1] == sVar2) {
        return 1;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < ((short *)((u8 *)pipe_frame + 0x90))[0]);
  }
  return 0;
}

ORIG(0x0605FA04) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) char f_0605FA04(short param_1,int param_2,short param_3,int param_4)
{
  u32 pipe_frame[84];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar2;
  int iVar3;
  int unaff_r8;
  char cVar4;
  uint a0;
  int a0_00;
  
  a0_00 = (int)param_1;
  sVar2 = (short)param_2;
  iVar3 = (int)param_3;
  (*(int *)((u8 *)pipe_frame + 0x124)) = iVar3;
  iVar1 = (*(code *)0x60618c8)(a0_00);
  if (iVar1 == 0) {
    cVar4 = '\0';
  }
  else {
    x012_monster(a0_00,param_2,iVar3,param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),
                 (*(int *)((u8 *)pipe_frame + 0xC)));
    cVar4 = '\0';
    a0 = (int)*(char *)((*(int *)((u8 *)pipe_frame + 0x124)) * 4 + iVar1 + 0x13) & 0x7f;
    iVar3 = x012_ai_strategy_item
                      (a0,(int)&(*(u8 *)((u8 *)pipe_frame + 0x0)),(int)&(*(short *)((u8 *)pipe_frame + 0x120)),(int)((short *)((u8 *)pipe_frame + 0x90)),(int)&(*(short *)((u8 *)pipe_frame + 0x122)));
    if (iVar3 == 1) {
      iVar3 = 0x200;
      switch(*(undefined1 *)((*(volatile u32 *)0x0602C854) + 0x101)) {
      case 1:
        iVar3 = 0x200;
        break;
      case 2:
        iVar3 = 0x210;
        break;
      case 3:
        iVar3 = 0x250;
        break;
      case 4:
        iVar3 = 0x260;
      }
      FUN_0602c89c(iVar3 + a0);
      unaff_r8 = 0;
      if (0 < (*(short *)((u8 *)pipe_frame + 0x120))) {
        do {
          if (*(short *)(&(*(u8 *)((u8 *)pipe_frame + 0x0)) + unaff_r8 * 2) == sVar2) {
            cVar4 = '\x01';
            break;
          }
          unaff_r8 = (int)(short)((short)unaff_r8 + 1);
        } while (unaff_r8 < (*(short *)((u8 *)pipe_frame + 0x120)));
      }
      if (cVar4 == '\0') {
        unaff_r8 = 0;
        if (0 < (*(short *)((u8 *)pipe_frame + 0x122))) {
          do {
            if (((short *)((u8 *)pipe_frame + 0x90))[unaff_r8] == sVar2) {
              cVar4 = '\x01';
              break;
            }
            unaff_r8 = (int)(short)((short)unaff_r8 + 1);
          } while (unaff_r8 < (*(short *)((u8 *)pipe_frame + 0x122)));
        }
      }
    }
    if (cVar4 == '\x01') {
      (*(code *)0x6061ba0)(1,(*(int *)((u8 *)pipe_frame + 0x124)));
    }
    else if (((int)*(char *)(unaff_r8 * 4 + iVar1 + 0x13) & 0x80U) != 0) {
      (*(code *)0x6061ba0)(1,unaff_r8);
    }
    x012_unit_slot_param(a0_00);
  }
  return cVar4;
}

ORIG(0x0605FBA0) int f_0605FBA0(int param_1,undefined4 param_2)
{
  switch(param_2) {
  case 0:
    return param_1;
  case 6:
    param_1 = param_1 << 2;
  case 4:
    param_1 = param_1 << 2;
  case 2:
    return param_1 << 2;
  case 7:
    param_1 = param_1 << 2;
  case 5:
    param_1 = param_1 << 2;
  case 3:
    param_1 = param_1 << 2;
  case 1:
    return param_1 << 1;
  case 0xe:
    param_1 = param_1 << 2;
  case 0xc:
    param_1 = param_1 << 2;
  case 10:
    param_1 = param_1 << 2;
  case 8:
    return param_1 << 8;
  case 0xf:
    param_1 = param_1 << 2;
  case 0xd:
    param_1 = param_1 << 2;
  case 0xb:
    param_1 = param_1 << 2;
  case 9:
    return param_1 << 9;
  case 0x16:
    param_1 = param_1 << 2;
  case 0x14:
    param_1 = param_1 << 2;
  case 0x12:
    param_1 = param_1 << 2;
  case 0x10:
    return param_1 << 0x10;
  case 0x17:
    param_1 = param_1 << 2;
  case 0x15:
    param_1 = param_1 << 2;
  case 0x13:
    param_1 = param_1 << 2;
  case 0x11:
    return param_1 << 0x11;
  case 0x1e:
    param_1 = param_1 << 2;
  case 0x1c:
    param_1 = param_1 << 2;
  case 0x1a:
    param_1 = param_1 << 2;
  case 0x18:
    return param_1 << 0x18;
  case 0x1f:
    param_1 = param_1 << 2;
  case 0x1d:
    param_1 = param_1 << 2;
  case 0x1b:
    param_1 = param_1 << 2;
  case 0x19:
    return param_1 << 0x19;
  default:
    return 0;
  }
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E524(short param_1);

ORIG(0x0605E524) undefined4 f_0605E524(short param_1)
{
  /* Ghidra's two switches printed one case label three times; both give these values */
  int iVar1;
  int iVar2;

  iVar2 = (int)param_1;
  if (iVar2 < 0x8e) {
    if (iVar2 < 0x87) {
      return 0;
    }
    iVar1 = FUN_0602c884(iVar2);
    if ((ushort)(*(byte *)(iVar1 + 0x98) - 1) < 4) {
      return 0;
    }
    iVar1 = FUN_0602c890(0x204);
    if ((iVar1 != 0) || (4 < *(byte *)((*(volatile u32 *)0x0602C854) + 0x11f))) {
      switch(iVar2) {
      case 0x87:
      case 0x88:
      case 0x89:
        return 0x14;
      case 0x8a:
      case 0x8b:
        return 0xf;
      case 0x8c:
      case 0x8d:
        return 7;
      }
    }
  }
  return 0;
}


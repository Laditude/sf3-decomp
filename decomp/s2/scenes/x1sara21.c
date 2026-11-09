/* X1SARA21.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0606108C ((s32 (*)())FN(0x0606108C))
#define f_06061104 ((s32 (*)())FN(0x06061104))
undefined4 f_0605E06C(int param_1);
undefined4 f_0605E220(int param_1);
undefined4 f_0605E3D4(int param_1);
undefined4 f_0605E588(int param_1);
undefined4 f_0605E73C(int param_1);
undefined4 f_0605E8F0(int param_1);
undefined4 f_0605EAA4(int param_1);
undefined4 f_0605EC58(int param_1);
undefined4 f_0605EE0C(int param_1);
undefined4 f_0605EFC0(int param_1);
undefined4 f_0605F174(int param_1);
undefined4 f_0605F328(int param_1);
undefined4 f_0605F4DC(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062E20) < 1) {
LAB_0605e098:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605e0a4:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062E20) = (*(volatile s32 *)0x06062E20) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062E20) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605e0a4;
    }
    if ((*(volatile s32 *)0x06062E20) < 4) goto LAB_0605e098;
    (*(volatile s32 *)0x06062E20) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062E24) < 0x14) {
LAB_0605e11e:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062E24) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605e140;
    }
    if (0x2c < (*(volatile s32 *)0x06062E24)) {
      if ((*(volatile s32 *)0x06062E24) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605e140;
      }
      if (0x45 < (*(volatile s32 *)0x06062E24)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062E24) = (*(volatile s32 *)0x06062E24) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062E24) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062E24) = 0;
        return 1;
      }
      goto LAB_0605e11e;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605e140:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062E24) = (*(volatile s32 *)0x06062E24) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605E220) undefined4 f_0605E220(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062E34) < 1) {
LAB_0605e24c:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605e258:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062E34) = (*(volatile s32 *)0x06062E34) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062E34) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605e258;
    }
    if ((*(volatile s32 *)0x06062E34) < 4) goto LAB_0605e24c;
    (*(volatile s32 *)0x06062E34) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062E38) < 0x14) {
LAB_0605e2d2:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062E38) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605e2f4;
    }
    if (0x2c < (*(volatile s32 *)0x06062E38)) {
      if ((*(volatile s32 *)0x06062E38) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605e2f4;
      }
      if (0x45 < (*(volatile s32 *)0x06062E38)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062E38) = (*(volatile s32 *)0x06062E38) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062E38) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062E38) = 0;
        return 1;
      }
      goto LAB_0605e2d2;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605e2f4:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062E38) = (*(volatile s32 *)0x06062E38) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605E3D4) undefined4 f_0605E3D4(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062E48) < 1) {
LAB_0605e400:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605e40c:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062E48) = (*(volatile s32 *)0x06062E48) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062E48) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605e40c;
    }
    if ((*(volatile s32 *)0x06062E48) < 4) goto LAB_0605e400;
    (*(volatile s32 *)0x06062E48) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062E4C) < 0x14) {
LAB_0605e486:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062E4C) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605e4a8;
    }
    if (0x2c < (*(volatile s32 *)0x06062E4C)) {
      if ((*(volatile s32 *)0x06062E4C) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605e4a8;
      }
      if (0x45 < (*(volatile s32 *)0x06062E4C)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062E4C) = (*(volatile s32 *)0x06062E4C) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062E4C) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062E4C) = 0;
        return 1;
      }
      goto LAB_0605e486;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605e4a8:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062E4C) = (*(volatile s32 *)0x06062E4C) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605E588) undefined4 f_0605E588(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062E5C) < 1) {
LAB_0605e5b4:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605e5c0:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062E5C) = (*(volatile s32 *)0x06062E5C) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062E5C) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605e5c0;
    }
    if ((*(volatile s32 *)0x06062E5C) < 4) goto LAB_0605e5b4;
    (*(volatile s32 *)0x06062E5C) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062E60) < 0x14) {
LAB_0605e63a:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062E60) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605e65c;
    }
    if (0x2c < (*(volatile s32 *)0x06062E60)) {
      if ((*(volatile s32 *)0x06062E60) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605e65c;
      }
      if (0x45 < (*(volatile s32 *)0x06062E60)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062E60) = (*(volatile s32 *)0x06062E60) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062E60) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062E60) = 0;
        return 1;
      }
      goto LAB_0605e63a;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605e65c:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062E60) = (*(volatile s32 *)0x06062E60) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605E73C) undefined4 f_0605E73C(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062E70) < 1) {
LAB_0605e768:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605e774:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062E70) = (*(volatile s32 *)0x06062E70) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062E70) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605e774;
    }
    if ((*(volatile s32 *)0x06062E70) < 4) goto LAB_0605e768;
    (*(volatile s32 *)0x06062E70) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062E74) < 0x14) {
LAB_0605e7ee:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062E74) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605e810;
    }
    if (0x2c < (*(volatile s32 *)0x06062E74)) {
      if ((*(volatile s32 *)0x06062E74) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605e810;
      }
      if (0x45 < (*(volatile s32 *)0x06062E74)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062E74) = (*(volatile s32 *)0x06062E74) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062E74) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062E74) = 0;
        return 1;
      }
      goto LAB_0605e7ee;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605e810:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062E74) = (*(volatile s32 *)0x06062E74) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605E8F0) undefined4 f_0605E8F0(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062E84) < 1) {
LAB_0605e91c:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605e928:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062E84) = (*(volatile s32 *)0x06062E84) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062E84) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605e928;
    }
    if ((*(volatile s32 *)0x06062E84) < 4) goto LAB_0605e91c;
    (*(volatile s32 *)0x06062E84) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062E88) < 0x14) {
LAB_0605e9a2:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062E88) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605e9c4;
    }
    if (0x2c < (*(volatile s32 *)0x06062E88)) {
      if ((*(volatile s32 *)0x06062E88) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605e9c4;
      }
      if (0x45 < (*(volatile s32 *)0x06062E88)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062E88) = (*(volatile s32 *)0x06062E88) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062E88) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062E88) = 0;
        return 1;
      }
      goto LAB_0605e9a2;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605e9c4:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062E88) = (*(volatile s32 *)0x06062E88) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605EAA4) undefined4 f_0605EAA4(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062E98) < 1) {
LAB_0605ead0:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605eadc:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062E98) = (*(volatile s32 *)0x06062E98) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062E98) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605eadc;
    }
    if ((*(volatile s32 *)0x06062E98) < 4) goto LAB_0605ead0;
    (*(volatile s32 *)0x06062E98) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062E9C) < 0x14) {
LAB_0605eb56:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062E9C) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605eb78;
    }
    if (0x2c < (*(volatile s32 *)0x06062E9C)) {
      if ((*(volatile s32 *)0x06062E9C) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605eb78;
      }
      if (0x45 < (*(volatile s32 *)0x06062E9C)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062E9C) = (*(volatile s32 *)0x06062E9C) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062E9C) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062E9C) = 0;
        return 1;
      }
      goto LAB_0605eb56;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605eb78:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062E9C) = (*(volatile s32 *)0x06062E9C) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605EC58) undefined4 f_0605EC58(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062EAC) < 1) {
LAB_0605ec84:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605ec90:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062EAC) = (*(volatile s32 *)0x06062EAC) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062EAC) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605ec90;
    }
    if ((*(volatile s32 *)0x06062EAC) < 4) goto LAB_0605ec84;
    (*(volatile s32 *)0x06062EAC) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062EB0) < 0x14) {
LAB_0605ed0a:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062EB0) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605ed2c;
    }
    if (0x2c < (*(volatile s32 *)0x06062EB0)) {
      if ((*(volatile s32 *)0x06062EB0) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605ed2c;
      }
      if (0x45 < (*(volatile s32 *)0x06062EB0)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062EB0) = (*(volatile s32 *)0x06062EB0) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062EB0) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062EB0) = 0;
        return 1;
      }
      goto LAB_0605ed0a;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605ed2c:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062EB0) = (*(volatile s32 *)0x06062EB0) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605EE0C) undefined4 f_0605EE0C(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062EC0) < 1) {
LAB_0605ee38:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605ee44:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062EC0) = (*(volatile s32 *)0x06062EC0) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062EC0) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605ee44;
    }
    if ((*(volatile s32 *)0x06062EC0) < 4) goto LAB_0605ee38;
    (*(volatile s32 *)0x06062EC0) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062EC4) < 0x14) {
LAB_0605eebe:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062EC4) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605eee0;
    }
    if (0x2c < (*(volatile s32 *)0x06062EC4)) {
      if ((*(volatile s32 *)0x06062EC4) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605eee0;
      }
      if (0x45 < (*(volatile s32 *)0x06062EC4)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062EC4) = (*(volatile s32 *)0x06062EC4) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062EC4) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062EC4) = 0;
        return 1;
      }
      goto LAB_0605eebe;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605eee0:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062EC4) = (*(volatile s32 *)0x06062EC4) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605EFC0) undefined4 f_0605EFC0(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062ED4) < 1) {
LAB_0605efec:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605eff8:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062ED4) = (*(volatile s32 *)0x06062ED4) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062ED4) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605eff8;
    }
    if ((*(volatile s32 *)0x06062ED4) < 4) goto LAB_0605efec;
    (*(volatile s32 *)0x06062ED4) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062ED8) < 0x14) {
LAB_0605f072:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062ED8) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605f094;
    }
    if (0x2c < (*(volatile s32 *)0x06062ED8)) {
      if ((*(volatile s32 *)0x06062ED8) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605f094;
      }
      if (0x45 < (*(volatile s32 *)0x06062ED8)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062ED8) = (*(volatile s32 *)0x06062ED8) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062ED8) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062ED8) = 0;
        return 1;
      }
      goto LAB_0605f072;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605f094:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062ED8) = (*(volatile s32 *)0x06062ED8) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605F174) undefined4 f_0605F174(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062EE8) < 1) {
LAB_0605f1a0:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605f1ac:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062EE8) = (*(volatile s32 *)0x06062EE8) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062EE8) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605f1ac;
    }
    if ((*(volatile s32 *)0x06062EE8) < 4) goto LAB_0605f1a0;
    (*(volatile s32 *)0x06062EE8) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062EEC) < 0x14) {
LAB_0605f226:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062EEC) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605f248;
    }
    if (0x2c < (*(volatile s32 *)0x06062EEC)) {
      if ((*(volatile s32 *)0x06062EEC) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605f248;
      }
      if (0x45 < (*(volatile s32 *)0x06062EEC)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062EEC) = (*(volatile s32 *)0x06062EEC) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062EEC) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062EEC) = 0;
        return 1;
      }
      goto LAB_0605f226;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605f248:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062EEC) = (*(volatile s32 *)0x06062EEC) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605F328) undefined4 f_0605F328(int param_1)
{
  word wVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(volatile s32 *)0x06062EFC) < 1) {
LAB_0605f354:
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -0x2000;
    iVar4 = *(int *)(param_1 + 0x20);
    wVar1 = 0x800;
LAB_0605f360:
    *(int *)(param_1 + 0x20) = iVar4 + (short)wVar1;
    (*(volatile s32 *)0x06062EFC) = (*(volatile s32 *)0x06062EFC) + 1;
  }
  else {
    if ((*(volatile s32 *)0x06062EFC) < 3) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x2000;
      wVar1 = 0xf800;
      iVar4 = *(int *)(param_1 + 0x20);
      goto LAB_0605f360;
    }
    if ((*(volatile s32 *)0x06062EFC) < 4) goto LAB_0605f354;
    (*(volatile s32 *)0x06062EFC) = 0;
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
  }
  if ((*(volatile s32 *)0x06062F00) < 0x14) {
LAB_0605f3da:
    wVar1 = 0x222;
  }
  else {
    if ((*(volatile s32 *)0x06062F00) < 0x19) {
      uVar2 = s1st_rand16();
      uVar3 = s1st_rand16();
      iVar4 = (int)uVar2 >> 4;
      goto LAB_0605f3fc;
    }
    if (0x2c < (*(volatile s32 *)0x06062F00)) {
      if ((*(volatile s32 *)0x06062F00) < 0x32) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        iVar4 = (int)uVar2 >> 4;
        goto LAB_0605f3fc;
      }
      if (0x45 < (*(volatile s32 *)0x06062F00)) {
        uVar2 = s1st_rand16();
        uVar3 = s1st_rand16();
        uVar2 = ((int)uVar2 >> 4) +
                (((int)uVar2 >> 4) / 3 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                -3 + ((int)uVar3 >> 4) +
                     (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) +
                     (uint)((uVar3 & 0x80000000) != 0)) * -3;
        (*(volatile s32 *)0x06062F00) = (*(volatile s32 *)0x06062F00) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
        if ((*(volatile s32 *)0x06062F00) < 0x4b) {
          return 1;
        }
        (*(volatile s32 *)0x06062F00) = 0;
        return 1;
      }
      goto LAB_0605f3da;
    }
    wVar1 = 0xfbbc;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + wVar1;
  uVar2 = s1st_rand16();
  uVar3 = s1st_rand16();
  iVar4 = (int)uVar2 >> 4;
LAB_0605f3fc:
  uVar2 = iVar4 + (iVar4 / 3 + (iVar4 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -3 +
          ((int)uVar3 >> 4) +
          (((int)uVar3 >> 4) / 3 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0)) * -3;
  (*(volatile s32 *)0x06062F00) = (*(volatile s32 *)0x06062F00) + 1 + ((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1);
  return 1;
}

ORIG(0x0605F4DC) undefined4 f_0605F4DC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x803);
  if (iVar2 == 0) {
    x002_prefetch_exit(1);
    x002_cutscene_begin();
    x022_actor_set_pos(0x16,0x3c90000,0x2290000);
    x022_actor_set_pos(0x17,0x3c90000,0x2290000);
    x022_actor_run_script_tgt(0x17,0x16,0x6063e58);
    x022_actor_set_anim(0x16,2);
    x022_actor_set_anim(0x17,2);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0xc000;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_camera_follow(0x16,0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_actor_run_script(0x16,0x60632ec);
    x022_camera_follow(0x16,1);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[10] = 0x888;
    puVar1[1] = 0x2000;
    x022_actor_wait_script(0x16);
    x022_actor_set_pos(0x3f,0x6290000,0x3750000);
    x022_actor_run_script(0x3f,0x6062e50);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[10] = 0xccc;
    puVar1[1] = 0xe000;
    x022_actor_run_script(0x16,0x6063318);
    x022_actor_wait_script(0x16);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[10] = 0x1111;
    puVar1[1] = 0xa000;
    x022_actor_run_script(0x16,0x6063330);
    x022_actor_wait_script(0x16);
    x022_actor_set_anim(0x16,1);
    x022_actor_turn_to(0x16,-0x2000);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
    x022_actor_run_script(0x17,0x6063b60);
    x022_actor_set_anim(0x17,2);
    x022_actor_walk_to(0x17,0x5f80000,0x2b00000);
    x022_actor_wait_move(0x17);
    x022_actor_set_anim(0x17,1);
    x022_actor_turn_to(0x17,-0x2000);
    x022_wait(0x3c);
    (*(volatile u32 *)0x06023B04) = 0x998;
    x022_actor_turn_toward(0x16,0x17);
    x022_wait(10);
    x022_say(0x16,0x80);
    x022_actor_run_script(0x47,0x6063b60);
    x022_actor_run_script(0x48,0x6063b60);
    x022_actor_run_script(0x49,0x6063b60);
    x022_actor_run_script(0x41,0x6063b60);
    x022_actor_run_script(0x42,0x6063b60);
    x022_actor_run_script(0x43,0x6063b60);
    x022_actor_run_script(0x44,0x6063b60);
    x022_actor_run_script(0x3e,0x6063b60);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_wait(10);
    x022_say(0x17,0x80);
    x022_wait(5);
    x022_actor_boing(0x16,1);
    x022_wait(10);
    x022_actor_set_anim(0x16,4);
    x022_actor_wait_anim(0x16);
    x022_say(0x16,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x17,4);
    x022_actor_wait_anim(0x17);
    x022_actor_turn_toward(0x17,0x16);
    x022_wait(10);
    x022_say(0x17,0x80);
    x022_wait(0x1e);
    x022_actor_turn_to(0x16,-0x6000);
    x022_wait(3);
    x022_actor_turn_to(0x16,0x6000);
    x022_wait(0x1e);
    x022_actor_turn_to(0x16,-0x6000);
    x022_wait(3);
    x022_actor_turn_to(0x16,-0x2000);
    x022_wait(0x14);
    x022_actor_turn_to(0x16,0x2000);
    x022_wait(3);
    x022_actor_turn_to(0x16,0x4000);
    x022_wait(0x1e);
    x022_say(0x16,0x80);
    x022_actor_boing(0x17,1);
    x022_wait(10);
    x022_actor_turn_to(0x17,0x6000);
    x022_wait(3);
    x022_actor_turn_to(0x17,-0x6000);
    x022_wait(10);
    x022_actor_turn_to(0x17,-0x2000);
    x022_wait(0x14);
    x022_say(0x17,0x80);
    x022_actor_turn_to(0x16,-0x8000);
    x022_wait(3);
    x022_actor_turn_to(0x16,-0x4000);
    x022_wait(3);
    x022_actor_turn_to(0x16,0);
    x022_wait(0x1e);
    x022_actor_boing(0x16,1);
    x022_wait(0xf);
    x022_say(0x16,0x80);
    x022_actor_turn_to(0x17,-0x2000);
    x022_wait(3);
    x022_actor_turn_to(0x17,0);
    x022_wait(3);
    x022_actor_set_anim(0x17,2);
    x022_actor_walk_to(0x17,0x5f80000,0x2d00000);
    x022_actor_wait_move(0x17);
    x022_actor_set_anim(0x17,1);
    x022_actor_turn_toward(0x17,0x16);
    x022_wait(10);
    x022_actor_set_anim(0x17,3);
    x022_actor_wait_anim(0x17);
    x022_say(0x17,0x80);
    x022_actor_boing(0x16,1);
    x022_wait(10);
    x022_say(0x16,0x80);
    x022_wait(5);
    x022_actors_face_each_other(0x16,0x17);
    x022_wait(0x14);
    x022_actor_set_anim(0x17,3);
    x022_actor_set_anim(0x16,3);
    x022_actor_wait_anim(0x16);
    x022_wait(10);
    x022_actor_turn_to(0x17,0);
    x022_actor_turn_to(0x16,0);
    x022_wait(10);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
    x022_actor_set_speed(0x17,0x90000,0x30000);
    x022_actor_set_anim(0x17,2);
    x022_actor_run_script(0x17,0x6063348);
    x022_wait(5);
    x022_actor_set_speed(0x16,0x90000,0x30000);
    x022_actor_set_anim(0x16,2);
    x022_actor_run_script(0x16,0x60633b0);
    x022_actor_wait_script(0x16);
    x022_actor_set_anim(0x16,1);
    x022_actor_set_anim(0x17,1);
    x022_wait(10);
    x022_actor_run_script_tgt(0x16,0x10017,0x6063e6c);
    x022_wait(0x14);
    x022_actor_balloon(0x17,8);
    x022_wait(0xf);
    x022_actor_boing(0x17,1);
    x022_wait(0xf);
    x022_actor_balloon(0x16,7);
    x022_wait(0x14);
    x022_actor_turn_toward(0x17,0x16);
    x022_wait(10);
    x022_say(0x17,0x80);
    x022_wait(10);
    x022_actor_boing(0x16,1);
    x022_wait(0x1e);
    x022_actor_set_anim(0x16,4);
    x022_actor_wait_anim(0x16);
    x022_say(0x16,0x80);
    x022_wait(10);
    x022_wait(0x14);
    x022_actor_boing(0x16,1);
    x022_actor_set_anim(0x16,3);
    x022_actor_wait_anim(0x16);
    x022_say(0x16,0x80);
    x022_actor_turn_toward(0x17,0x16);
    x022_wait(0x1e);
    x022_actor_set_anim(0x17,3);
    x022_actor_wait_anim(0x17);
    x022_say(0x17,0x80);
    x022_actor_set_anim(0x16,3);
    x022_actor_set_anim(0x17,3);
    x022_actor_wait_anim(0x17);
    x022_actor_turn_to(0x17,-0x4000);
    x022_wait(10);
    x022_actor_set_speed(0x17,0x80000,0x40000);
    x022_actor_set_anim(0x17,2);
    x022_actor_walk_to(0x17,0x5270000,0x52b0000);
    x022_actor_set_speed(0x16,0x80000,0x40000);
    x022_actor_set_anim(0x16,2);
    x022_actor_walk_to(0x16,0x52f0000,0x5260000);
    x022_actor_wait_move(0x16);
    x022_actor_set_anim(0x16,1);
    x022_actor_balloon(0x17,0);
    x022_actor_set_anim(0x17,1);
    s1st_sound_cmd(0);
    s1st_sound_cmd(0x26e);
    x022_actor_hop(0x16,2);
    iVar2 = x022_actor_get(0x16);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
    x022_actor_walk_to(0x16,0x54e0000,0x5280000);
    x022_actor_wait_move(0x16);
    iVar2 = x022_actor_get(0x16);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
    x022_wait(10);
    x022_actor_boing(0x16,2);
    x022_actor_wait_script(0x16);
    x022_actor_set_anim(0x16,4);
    x022_actor_wait_anim(0x16);
    x022_actor_boing(0x16,1);
    x022_actor_wait_script(0x16);
    x022_actor_turn_toward(0x16,0x17);
    x022_actor_balloon(0x16,9);
    x022_say(0x16,0x80);
    x022_actor_turn_toward(0x17,0x16);
    x022_wait(10);
    x022_actor_boing(0x17,2);
    x022_actor_wait_script(0x17);
    x022_wait(10);
    x022_actor_set_anim(0x17,2);
    x022_actor_walk_to(0x17,0x52b0000,0x5060000);
    x022_actor_wait_move(0x17);
    x022_actor_set_anim(0x17,1);
    x022_actor_turn_to(0x17,-0x5000);
    x022_say(0x17,0x80);
    x022_wait(10);
    x022_actor_balloon(0x16,7);
    x022_wait(0x1e);
    x022_actor_set_speed(0x16,0x20000,0x10000);
    x022_actor_set_anim(0x16,2);
    x022_actor_walk_to(0x16,0x5420000,0x5070000);
    x022_actor_wait_move(0x16);
    x022_actor_set_anim(0x16,1);
    x022_actor_turn_to(0x16,-0x5000);
    x022_wait(0x14);
    x022_actor_balloon(0x16,0);
    x022_wait(0xf);
    s1st_sound_cmd(0x11);
    x022_actor_set_pos(0x4b,0x3d00000,0x4900000);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[10] = 0x2aaa;
    puVar1[1] = 0xe000;
    x022_camera_set_speed(0xa0000,0x50000);
    x022_camera_follow(0x4b,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actor_turn_to(0x4b,0x4000);
    x022_wait(0x1e);
    x022_actor_turn_to(0x4b,-0x8000);
    x022_wait(3);
    x022_actor_turn_to(0x4b,-0x4000);
    x022_wait(0x1e);
    x022_actor_turn_to(0x4b,-0x8000);
    x022_wait(0x1e);
    x022_say(0x16,0x80);
    x022_wait(10);
    x022_actor_turn_to(0x4b,0x4000);
    x022_wait(0x1e);
    x022_actor_turn_to(0x4b,-0x8000);
    x022_wait(3);
    x022_actor_turn_to(0x4b,-0x4000);
    x022_actor_set_pos(0x4c,0x30b0000,0x4140000);
    x022_wait(0x1e);
    x022_actor_turn_to(0x4b,-0x8000);
    x022_wait(10);
    x022_actor_turn_to(0x4b,-0x6000);
    x022_wait(3);
    x022_actor_boing(0x4b,1);
    x022_wait(10);
    x022_actor_set_anim(0x4b,4);
    x022_actor_wait_anim(0x4b);
    x022_say(0x4b,0x80);
    x022_actor_set_anim(0x4c,2);
    x022_actor_walk_to(0x4c,0x3900000,0x4900000);
    x022_actor_wait_move(0x4c);
    x022_actor_set_anim(0x4c,1);
    x022_actors_face_each_other(0x4c,0x4b);
    x022_wait(3);
    x022_actor_set_anim(0x4c,3);
    x022_actor_wait_anim(0x4c);
    x022_say(0x4c,0x80);
    x022_say(0x16,0x80);
    x022_actor_boing(0x4b,1);
    x022_wait(10);
    x022_say(0x4b,0x80);
    x022_actor_set_anim(0x4c,4);
    x022_actor_wait_anim(0x4c);
    x022_say(0x4c,0x80);
    x022_actor_boing(0x4b,1);
    x022_wait(10);
    x022_actor_set_anim(0x4b,4);
    x022_actor_wait_anim(0x4b);
    x022_say(0x4b,0x80);
    x022_actor_set_anim(0x4c,3);
    x022_actor_wait_anim(0x4c);
    x022_say(0x4c,0x80);
    x022_actor_boing(0x4b,1);
    x022_wait(0x1e);
    x022_actor_set_anim(0x4b,3);
    x022_actor_wait_anim(0x4b);
    x022_wait(10);
    x022_say(0x4b,0x80);
    x022_wait(0xf);
    x022_actor_set_anim(0x4c,3);
    x022_actor_wait_anim(0x4c);
    x022_actor_set_anim(0x4b,3);
    x022_actor_wait_anim(0x4b);
    x022_actor_turn_to(0x4c,-0x6000);
    x022_wait(10);
    x022_actor_set_anim(0x4c,2);
    x022_actor_walk_to(0x4c,0x30b0000,0x4140000);
    x022_actor_wait_move(0x4c);
    x022_actor_set_anim(0x4c,1);
    x022_actor_run_script(0x4b,0x6063b60);
    x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    x022_actor_set_anim(0x4b,4);
    x022_actor_wait_anim(0x4b);
    x022_actor_turn_to(0x4b,0);
    x022_wait(0x1e);
    x022_say(-1,0x80);
    iVar2 = x022_actor_get(0x4b);
    *(undefined1 *)(iVar2 + 0x62) = 0;
    x022_actor_set_anim(0x4b,2);
    x022_actor_walk_to(0x4b,0x3d00000,0x4700000);
    x022_actor_wait_move(0x4b);
    x022_actor_set_anim(0x4b,1);
    x022_wait(0x1e);
    f_0606108C(0x27d,0x6062f10);
    f_06061104(0x27d);
    x022_wait(0xf);
    x022_actor_set_anim(0x4b,3);
    x022_actor_wait_anim(0x4b);
    x022_actor_set_speed(0x4b,0x20000,0x10000);
    x022_actor_set_anim(0x4b,2);
    x022_actor_walk_to(0x4b,0x3d00000,0x4b00000);
    x022_actor_wait_move(0x4b);
    x022_actor_set_anim(0x4b,1);
    x022_camera_move(0x3d00000,-1,0x4b00000,1);
    x022_actor_set_pos(0x4b,0x10000000,0x10000000);
    x022_wait(0x14);
    f_0606108C(0x27d,0x6062f84);
    f_06061104(0x27d);
    x022_wait(0x1e);
    s1st_sound_cmd(0xf0);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
    x022_camera_move(0x4fd0000,-1,0x4c90000,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actor_boing(0x17,1);
    x022_actor_wait_script(0x17);
    x022_actor_boing(0x16,1);
    x022_actor_wait_script(0x16);
    x022_wait(0xf);
    x022_actors_face_each_other(0x16,0x17);
    x022_wait(10);
    x022_actor_set_anim(0x16,4);
    x022_actor_wait_anim(0x16);
    x022_say(0x16,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x17,4);
    x022_actor_wait_anim(0x17);
    x022_say(0x17,0x80);
    x022_wait(0x14);
    x022_actor_set_anim(0x16,4);
    x022_actor_wait_anim(0x16);
    x022_wait(0x1e);
    x022_actor_boing(0x16,1);
    x022_actor_wait_script(0x16);
    x022_wait(0x1e);
    x022_actor_turn_toward(0x16,0x17);
    x022_say(0x16,0x80);
    x022_wait(10);
    x022_actor_boing(0x17,1);
    x022_actor_wait_script(0x17);
    x022_wait(10);
    x022_say(0x17,0x80);
    x022_actor_set_anim(0x16,4);
    x022_actor_wait_anim(0x16);
    x022_say(0x16,0x80);
    x022_actor_boing(0x17,1);
    x022_wait(10);
    x022_actor_turn_to(0x17,0x16);
    x022_wait(10);
    x022_say(0x17,0x80);
    x022_actor_boing(0x16,2);
    x022_actor_wait_script(0x16);
    x022_wait(10);
    x022_say(0x16,0x80);
    x022_actor_balloon(0x17,0);
    x022_wait(10);
    x022_actor_set_anim(0x16,3);
    x022_actor_wait_anim(0x16);
    x022_wait(5);
    x022_actor_balloon(0x17,8);
    x022_wait(0x14);
    x022_actor_set_anim(0x17,3);
    x022_actor_wait_anim(0x17);
    x022_say(0x17,0x80);
    x022_wait(5);
    x022_actor_hop(0x16,1);
    x022_wait(0x1e);
    x022_actor_set_speed(0x17,0x80000,0x40000);
    x022_actor_set_speed(0x16,0x80000,0x40000);
    x022_actor_run_script_tgt(0x17,0x16,0x6063e58);
    x022_actor_run_script(0x16,0x6063418);
    x022_wait(0x1e);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x8290;
    x022_wait(0x78);
    x022_actor_set_pos(0x4a,0x53c0000,0x5ec0000);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[10] = 0x5555;
    puVar1[1] = 0;
    x022_camera_set_speed(0xc0000,0x60000);
    x022_camera_follow(0x4a,1);
    x022_camera_wait();
    x022_wait(0x1e);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    *(undefined4 *)((*(s16 *volatile *)0x0603CA80) + 8) = 0x3c;
    (*(volatile u32 *)0x06023AF4) = 0x3c;
    *(dword *)(puVar1 + 2) = 0xfeaaaaab;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_flag_set(0x803);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    x002_cutscene_end();
  }
  return 0;
}


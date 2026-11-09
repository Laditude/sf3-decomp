/* X1YAMIDA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F55C ((s32 (*)())FN(0x0605F55C))
#define f_0605F5F4 ((s32 (*)())FN(0x0605F5F4))
#define f_0605F66C ((s32 (*)())FN(0x0605F66C))
#define f_0605FE38 ((s32 (*)())FN(0x0605FE38))
void f_0605E06C(void);
void f_0605E33C(void);
undefined4 f_0605E56C(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  switch(*(uint *)((*(volatile u32 *)0x0602A06C) + 0x18) & 0xf) {
  case 1:
    x002_flag_set(0x2c5);
    x022_wait(4);
    f_0605FE38(0x39,0x2f,0xd,0x2f,6,0xe);
    iVar1 = f_0605F55C(0x11f);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x120);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x121);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x122);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x123);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x124);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x125);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x126);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x127);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x128);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x129);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x12a);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(299);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(300);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x12d);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x12e);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    x002_flag_set(0x2c1);
    break;
  case 2:
    x002_flag_set(0x2c6);
    x022_wait(4);
    f_0605FE38(0x31,0x35,7,0x35,7,10);
    x002_flag_set(0x2c2);
    iVar1 = f_0605F55C(0x25);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x24);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x23);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x22);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x21);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x20);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x3b);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x11e);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    break;
  case 3:
    x002_flag_set(0x2c7);
    x022_wait(4);
    f_0605FE38(2,2,2,0x30,6,9);
    x002_flag_set(0x2c3);
    iVar1 = f_0605F55C(0x115);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x116);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x117);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x118);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x119);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x11a);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x11b);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x11c);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x11d);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x114);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F55C(0x11e);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    break;
  case 4:
    x002_flag_set(0x2c8);
    x022_wait(4);
    f_0605FE38(2,0xd,2,0x3a,5,3);
    x002_flag_set(0x2c4);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E33C) void f_0605E33C(void)
{
  word wVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  
  x002_cutscene_begin();
  uVar2 = *(*(u32 *volatile *)0x0602A06C) & 0xf;
  if (uVar2 == 2) {
    iVar3 = x002_flag_test(0x321);
    if (iVar3 != 0) goto LAB_0605e51c;
    x002_flag_set(0x321);
    s1st_sound_cmd(0x231);
    x022_wait(8);
    s1st_sound_cmd(0x21f);
    f_0605F5F4(0x25,0x6061e9c);
    f_0605F5F4(0x24,0x6061e9c);
    f_0605F5F4(0x23,0x6061e9c);
    f_0605F5F4(0x22,0x6061e9c);
    f_0605F5F4(0x21,0x6061e9c);
    f_0605F5F4(0x20,0x6061e9c);
    uVar4 = 0x3b;
LAB_0605e504:
    f_0605F5F4(uVar4,0x6061e9c);
    wVar1 = 0x11e;
  }
  else {
    if (2 < uVar2) {
      if ((uVar2 != 3) || (iVar3 = x002_flag_test(0x322), iVar3 != 0)) goto LAB_0605e51c;
      x002_flag_set(0x322);
      s1st_sound_cmd(0x231);
      x022_wait(8);
      s1st_sound_cmd(0x21f);
      f_0605F5F4(0x115,0x6061e9c);
      f_0605F5F4(0x116,0x6061e9c);
      f_0605F5F4(0x117,0x6061e9c);
      f_0605F5F4(0x118,0x6061e9c);
      f_0605F5F4(0x119,0x6061e9c);
      f_0605F5F4(0x11a,0x6061e9c);
      f_0605F5F4(0x11b,0x6061e9c);
      f_0605F5F4(0x11c,0x6061e9c);
      f_0605F5F4(0x11d,0x6061e9c);
      uVar4 = 0x114;
      goto LAB_0605e504;
    }
    if ((uVar2 != 1) || (iVar3 = x002_flag_test(800), iVar3 != 0)) goto LAB_0605e51c;
    x002_flag_set(800);
    s1st_sound_cmd(0x231);
    x022_wait(8);
    s1st_sound_cmd(0x21f);
    f_0605F5F4(0x11f,0x6061e9c);
    f_0605F5F4(0x120,0x6061e9c);
    f_0605F5F4(0x121,0x6061e9c);
    f_0605F5F4(0x122,0x6061e9c);
    f_0605F5F4(0x123,0x6061e9c);
    f_0605F5F4(0x124,0x6061e9c);
    f_0605F5F4(0x125,0x6061e9c);
    f_0605F5F4(0x126,0x6061e9c);
    f_0605F5F4(0x127,0x6061e9c);
    f_0605F5F4(0x128,0x6061e9c);
    f_0605F5F4(0x129,0x6061e9c);
    f_0605F5F4(0x12a,0x6061e9c);
    f_0605F5F4(299,0x6061e9c);
    f_0605F5F4(300,0x6061e9c);
    f_0605F5F4(0x12d,0x6061e9c);
    wVar1 = 0x12e;
  }
  f_0605F5F4(wVar1,0x6061e9c);
  f_0605F66C(wVar1);
  s1st_sound_cmd(0xfb);
LAB_0605e51c:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E56C) undefined4 f_0605E56C(void)
{
  int iVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    x002_flag_set(0x2c0);
    x002_flag_set(0x2c1);
    x002_flag_set(0x2c2);
    x002_flag_set(0x2c3);
    x002_flag_set(0x2c4);
    x002_flag_set(0x2c5);
    x002_flag_set(0x2c6);
    x002_flag_set(0x2c7);
    x002_flag_set(0x2c8);
  }
  else {
    x002_cutscene_begin();
    iVar1 = f_0605F55C(0x11f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x120);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x121);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x122);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x123);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x124);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x125);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x126);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x127);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x128);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x129);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x12a);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(299);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(300);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x12d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x12e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x25);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x24);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x23);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x22);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x21);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x20);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x3b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x115);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x116);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x117);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x118);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x119);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x11a);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x11b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x11c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x11d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x114);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F55C(0x11e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    (*(volatile u8 *)0x060B82CE) = 0x31;
    (*(volatile u8 *)0x060B80CA) = 0x32;
    (*(volatile u8 *)0x060B81C5) = 0x33;
    (*(volatile u8 *)0x060B8102) = 0x34;
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
      (*(volatile u8 *)0x060B8250) = 0x21;
      (*(volatile u8 *)0x060B8288) = 0x22;
      (*(volatile u8 *)0x060B81C8) = 0x22;
      (*(volatile u8 *)0x060B818C) = 0x22;
      (*(volatile u8 *)0x060B8383) = 0x23;
    }
    x002_cutscene_end();
  }
  return 0;
}


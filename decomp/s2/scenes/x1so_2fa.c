/* X1SO_2FA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define f_0605F4A4 ((s32 (*)())FN(0x0605F4A4))
#define f_0605F53C ((s32 (*)())FN(0x0605F53C))
#define f_0605F5B4 ((s32 (*)())FN(0x0605F5B4))
#define f_06060A00 ((s32 (*)())FN(0x06060A00))
#define f_06060C24 ((s32 (*)())FN(0x06060C24))
undefined4 f_0605E06C(void);
undefined4 f_0605E084(void);
undefined4 f_0605E09C(void);
undefined4 f_0605E0B4(void);
undefined4 f_0605E0CC(void);
undefined4 f_0605E0E4(void);
void f_0605E140(void);
void f_0605E188(void);
void f_0605E20C(void);
void f_0605E290(void);
void f_0605E314(void);
void f_0605E3F8(void);
void f_0605E454(void);
undefined4 f_0605E4B0(void);
void f_0605E508(void);
void f_0605E61C(void);
void f_0605E77C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060C24(0x9e5);
  return uVar1;
}

ORIG(0x0605E084) undefined4 f_0605E084(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060C24(0x9e6);
  return uVar1;
}

ORIG(0x0605E09C) undefined4 f_0605E09C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060C24(0x9e7);
  return uVar1;
}

ORIG(0x0605E0B4) undefined4 f_0605E0B4(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060C24(0x9e8);
  return uVar1;
}

ORIG(0x0605E0CC) undefined4 f_0605E0CC(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060C24(0x9e9);
  return uVar1;
}

ORIG(0x0605E0E4) undefined4 f_0605E0E4(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060C24(0x9ea);
  return uVar1;
}

ORIG(0x0605E140) void f_0605E140(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06060A00(1,800,0xb98);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E188) void f_0605E188(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F53C(0x227,0x6061e14);
    f_0605F5B4(0x227);
    iVar1 = f_0605F4A4(0x227);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x201);
  }
  return;
}

ORIG(0x0605E20C) void f_0605E20C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F53C(0x226,0x6061db4);
    f_0605F5B4(0x226);
    iVar1 = f_0605F4A4(0x226);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

ORIG(0x0605E290) void f_0605E290(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F53C(0x226,0x6061e14);
    f_0605F5B4(0x226);
    iVar1 = f_0605F4A4(0x226);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

ORIG(0x0605E314) void f_0605E314(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_cutscene_begin();
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_0605F53C(0x225,0x6061db4);
    f_0605F5B4(0x225);
    x002_flag_clear(0x8f7);
    x002_flag_clear(0x8f9);
    x002_flag_set(0x8f8);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3900000,0x4900000);
    x022_wait(10);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605E3F8) void f_0605E3F8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_flag_clear(0x8f8);
  x002_flag_clear(0x8f9);
  x002_flag_set(0x8f7);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E454) void f_0605E454(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_flag_clear(0x8f7);
  x002_flag_clear(0x8f8);
  x002_flag_set(0x8f9);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4B0) undefined4 f_0605E4B0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3bd);
  if (iVar1 == 1) {
    x022_cutscene_start(0x6060e0c);
    x022_set_talk(0x6061028);
  }
  f_0605E508();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E508) void f_0605E508(void)
{
  int iVar1;
  
  if ((1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 5U)) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 7)
     ) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    iVar1 = x002_flag_test(0x3bd);
    if (iVar1 == 1) {
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
    }
  }
  return;
}

ORIG(0x0605E61C) void f_0605E61C(void)
{
  undefined4 pipe_r0;
  undefined1 *puVar1;
  int iVar2;
  
  iVar2 = 0;
  puVar1 = (undefined1 *)0x60620e0;
  do {
    *puVar1 = 0xfc;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 1;
  } while (iVar2 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
  case 3:
    (*(volatile u16 *)0x060620D8) = 0;
    (*(volatile u16 *)0x060620DA) = 0x2b9;
    goto LAB_0605e6a8;
  case 2:
  case 4:
    (*(volatile u16 *)0x060620D8) = 0x45d;
    break;
  case 5:
  case 6:
  case 7:
    (*(volatile u16 *)0x060620D8) = 0x2b9;
    (*(volatile u16 *)0x060620DA) = 0x45d;
    goto LAB_0605e6a8;
  default:
    (*(volatile u16 *)0x060620D8) = 0;
  }
  (*(volatile u16 *)0x060620DA) = 0x800;
LAB_0605e6a8:
  (*(volatile u16 *)0x060620DE) = 0x800;
  (*(volatile u16 *)0x060620DC) = 0;
  pipe_r0 = ((s32 (*)())s1st_0CE84)(0x60620e0);
  return;
}

ORIG(0x0605E77C) void f_0605E77C(void)
{
  short sVar1;
  short sVar2;
  uint uVar3;
  byte *pbVar4;
  int a0;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  a0 = 0;
  uVar5 = (uint)(*(volatile u16 *)0x06062180);
  iVar6 = (*(volatile u32 *)0x06062184);
  if (uVar5 != 0) {
    do {
      iVar7 = 0;
      do {
        uVar3 = *(uint *)(iVar6 + iVar7 * 4) & 0x7fffffff;
        sVar1 = (short)*(undefined4 *)(uVar3 + 0xc);
        sVar2 = 0;
        if (0 < sVar1) {
          pbVar4 = (byte *)(*(int *)(uVar3 + 0x10) + 1);
          do {
            sVar2 = sVar2 + 1;
            *pbVar4 = *pbVar4 | 8;
            pbVar4 = pbVar4 + 0xc;
          } while (sVar2 < sVar1);
        }
        iVar7 = (int)(short)((short)iVar7 + 1);
      } while (iVar7 < 8);
      a0 = (int)(short)((short)a0 + 1);
      iVar6 = iVar6 + 0x3c;
    } while (a0 < (int)uVar5);
  }
  s1st_debug_print_dec(a0,0x18,0x18);
  return;
}


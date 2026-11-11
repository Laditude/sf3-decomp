/* X1D_PORT.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define x006_texanim_pause ((s32 (*)())0x06043DE4)
#define x006_texanim_set_frame ((s32 (*)())0x06043DF0)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F8E0 ((s32 (*)())FN(0x0605F8E0))
#define f_0605F978 ((s32 (*)())FN(0x0605F978))
#define f_0605F9B8 ((s32 (*)())FN(0x0605F9B8))
#define f_0605F9F0 ((s32 (*)())FN(0x0605F9F0))
#define f_06060DAC ((s32 (*)())FN(0x06060DAC))
void f_0605E06C(void);
undefined4 f_0605E0E8(void);
void f_0605E1D4(void);
void f_0605E24C(void);
void f_0605E308(void);
void f_0605E380(void);
void f_0605E3FC(void);
void f_0605E478(void);
void f_0605E4F4(void);
void f_0605E570(void);
void f_0605E5EC(void);
void f_0605E668(void);
void f_0605E6E4(void);
void f_0605E7E4(int param_1,short param_2);
void f_0605E954(int param_1);
void f_0605E9A4(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x022_actor_turn_toward(0x47,7);
  x022_actor_boing(0x47,2);
  x022_say(0x47,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x990;
  }
  x022_say(0x47,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0E8) undefined4 f_0605E0E8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 == 0) {
    f_0605F9B8(0x15c);
    f_0605F9B8(0x15e);
    f_0605F9B8(0x160);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    f_06060DAC();
  }
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0xc14);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
  }
  else {
    iVar1 = x002_flag_test(0xc15);
    if (iVar1 == 0) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
    x022_set_talk(0x6061c1c);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E1D4) void f_0605E1D4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_camera_yaw_to(0,0x32);
  f_0605F978(0x231,0x6062d3c);
  f_0605F9F0(0x231);
  x022_actor_run_script(7,0x60616b0);
  iVar1 = f_0605F8E0(0x231);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E24C) void f_0605E24C(void)
{
  int iVar1;
  undefined4 uVar2;
  
  x002_cutscene_begin();
  x022_camera_yaw_to(0x5a0000,0x32);
  f_0605F978(0x230,0x6062d3c);
  f_0605F9F0(0x230);
  iVar1 = f_0605F8E0(0x230);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_run_script(7,0x60616e8);
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0xc14);
    if (iVar1 == 0) {
      uVar2 = 0xd;
    }
    else {
      uVar2 = 2;
    }
  }
  else {
    iVar1 = x002_flag_test(0xc15);
    if (iVar1 == 0) {
      uVar2 = 0xe;
    }
    else {
      uVar2 = 2;
    }
  }
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = uVar2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E308) void f_0605E308(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_camera_yaw_to(0,0x32);
  f_0605F978(0x1de,0x6062d9c);
  f_0605F9F0(0x1de);
  x022_actor_run_script(7,0x60616b0);
  iVar1 = f_0605F8E0(0x1de);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E380) void f_0605E380(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_camera_yaw_to(0xb40000,0x32);
  f_0605F978(0x1da,0x6062d9c);
  f_0605F9F0(0x1da);
  x022_actor_run_script(7,0x6061758);
  iVar1 = f_0605F8E0(0x1da);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3FC) void f_0605E3FC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_camera_yaw_to(0x10e0000,0x32);
  f_0605F978(0x1db,0x6062d3c);
  f_0605F9F0(0x1db);
  x022_actor_run_script(7,0x6061720);
  iVar1 = f_0605F8E0(0x1db);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E478) void f_0605E478(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_camera_yaw_to(0xb40000,0x32);
  f_0605F978(0x1d8,0x6062d9c);
  f_0605F9F0(0x1d8);
  x022_actor_run_script(7,0x6061758);
  iVar1 = f_0605F8E0(0x1d8);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4F4) void f_0605E4F4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_camera_yaw_to(0xb40000,0x32);
  f_0605F978(0x1d9,0x6062d9c);
  f_0605F9F0(0x1d9);
  x022_actor_run_script(7,0x6061758);
  iVar1 = f_0605F8E0(0x1d9);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E570) void f_0605E570(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_camera_yaw_to(0xb40000,0x32);
  f_0605F978(0x1dd,0x6062d9c);
  f_0605F9F0(0x1dd);
  x022_actor_run_script(7,0x6061758);
  iVar1 = f_0605F8E0(0x1dd);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5EC) void f_0605E5EC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_camera_yaw_to(0xb40000,0x32);
  f_0605F978(0x1dc,0x6062d9c);
  f_0605F9F0(0x1dc);
  x022_actor_run_script(7,0x6061758);
  iVar1 = f_0605F8E0(0x1dc);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E668) void f_0605E668(void)
{
  x002_cutscene_begin();
  x022_camera_yaw_to(0x10e0000,0x32);
  f_0605F978(0x1d6,0x6062d3c);
  f_0605F978(0x1d7,0x6062d9c);
  x022_actor_run_script(7,0x6061720);
  f_0605F9F0(0x1d6);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6E4) void f_0605E6E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_camera_yaw_to(0x5a0000,0x32);
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0xc14);
    if (iVar1 != 0) {
      f_0605F978(0x1d4,0x6062d9c);
      f_0605F978(0x1d5,0x6062d3c);
      f_0605F9F0(0x1d4);
      x022_actor_run_script(7,0x60616e8);
      *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x92d;
    x022_say(-1,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7E4) void f_0605E7E4(int param_1,short param_2)
{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = (int)param_2;
  if (*(short *)(param_1 + 0x6a) != 0) {
    *(short *)(param_1 + 0x6a) = 0;
    uVar1 = s1st_rand16();
    *(ushort *)(param_1 + 0x66) =
         (short)((int)uVar1 >> 4) +
         ((short)(((int)uVar1 >> 4) / 0x2d) + (short)((int)uVar1 >> 0x1f) +
         (ushort)((uVar1 & 0x80000000) != 0)) * -0x2d;
  }
  if (*(short *)(param_1 + 0x68) != 0) {
    x006_texanim_set_frame(iVar3,4);
    *(short *)(param_1 + 0x68) = 0;
    *(undefined4 *)(param_1 + 0x54) = 0;
  }
  if (*(int *)(param_1 + 0x54) == 0) {
    iVar2 = x006_texanim_pause(iVar3,0);
    if (iVar2 == 0x10) {
      x006_texanim_pause(iVar3,1);
      *(int *)(param_1 + 0x54) = 1;
    }
  }
  iVar3 = s1st_cos((int)(*(volatile u16 *)0x06061DFC));
  iVar2 = iVar3 + 0x10000;
  if (iVar2 < 0) {
    iVar2 = iVar3 + 0x1000f;
  }
  *(dword *)(param_1 + 0x1c) = (iVar2 >> 4) + 0x10000;
  iVar3 = s1st_sin((int)(*(volatile u16 *)0x06061DFC));
  iVar2 = iVar3 + 0x10000;
  if (iVar2 < 0) {
    iVar2 = iVar3 + 0x1000f;
  }
  *(dword *)(param_1 + 0x24) = (iVar2 >> 4) + 0x10000;
  iVar3 = s1st_cos((int)(*(volatile u16 *)0x06061DFE));
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0x1f;
  }
  *(dword *)(param_1 + 0x20) = (iVar3 >> 5) + 0xcccc;
  (*(volatile u16 *)0x06061DFC) = (*(volatile u16 *)0x06061DFC) + 0x5b0;
  (*(volatile u16 *)0x06061DFE) = (*(volatile u16 *)0x06061DFE) + 0x1111;
  return;
}

ORIG(0x0605E954) void f_0605E954(int param_1)
{
  short sVar1;
  short *psVar2;
  
  if (*(short *)(param_1 + 0x6a) < (short)0xa0) {
    sVar1 = *(short *)(param_1 + 0x68) + 2;
  }
  else {
    sVar1 = *(short *)(param_1 + 0x68) + -2;
  }
  *(short *)(param_1 + 0x68) = sVar1;
  psVar2 = (short *)(param_1 + 0x6a);
  sVar1 = *psVar2;
  *psVar2 = sVar1 + 1;
  if ((short)0x13f < (short)(sVar1 + 1)) {
    *psVar2 = 0;
    *(undefined2 *)(param_1 + 0x68) = 0;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) - *(short *)(param_1 + 0x68);
  return;
}

ORIG(0x0605E9A4) void f_0605E9A4(int param_1)
{
  short sVar1;
  int iVar2;
  undefined2 *puVar3;
  word *pwVar4;
  short *psVar5;
  
  psVar5 = (short *)(param_1 + 0x68);
  iVar2 = s1st_cos((int)*psVar5);
  puVar3 = (undefined2 *)(param_1 + 10);
  pwVar4 = (word *)(param_1 + 0x6a);
  iVar2 = s1st___sdivsi3(iVar2,(int)(short)*pwVar4);
  *puVar3 = (short)iVar2;
  sVar1 = *psVar5;
  *psVar5 = sVar1 + 0x400U;
  if ((word)(sVar1 + 0x400U) == 0) {
    iVar2 = s1st_rand_n(0x100);
    if (iVar2 < 0xb5) {
      if (iVar2 < 0x65) {
        *pwVar4 = 0x100;
      }
      else {
        *pwVar4 = 0x80;
      }
    }
    else {
      *pwVar4 = 0x40;
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E79C(void);

ORIG(0x0605E79C) int f_0605E79C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_camera_yaw_to(0xb40000,0x28);
  x022_actor_run_script(7,0x6061758);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E918(int param_1);

ORIG(0x0605E918) void f_0605E918(int param_1)
{
  f_0605E7E4(param_1,0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E92C(int param_1);

ORIG(0x0605E92C) void f_0605E92C(int param_1)
{
  f_0605E7E4(param_1,1);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E940(int param_1);

ORIG(0x0605E940) void f_0605E940(int param_1)
{
  f_0605E7E4(param_1,2);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EBC4 ((s32 (*)())FN(0x0605EBC4))
#define f_0605F54C ((s32 (*)())FN(0x0605F54C))
#define f_0605F5CC ((s32 (*)())FN(0x0605F5CC))
#define f_0605FC10 ((s32 (*)())FN(0x0605FC10))
#define f_060601B0 ((s32 (*)())FN(0x060601B0))
void f_0605EA14(void);

__attribute__((optimize("no-optimize-sibling-calls")))
void f_0605EA14(void);
ORIG(0x0605EA14) void f_0605EA14(void)
{
  char *p;
  int iVar1;
  
  p = (char *)*(*(u32 *volatile *)0x00290000);
  (*(char *volatile *)0x060632C8) = p;
  if ((((int)*p & 2U) == 0) || (((int)*p & 0x80U) != 0)) {
    (*(volatile u32 *)0x060632C4) = 0x29210c;
    (*(volatile u16 *)0x060632C0) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x060632C4) = 0x60a000c;
    (*(volatile u16 *)0x060632C0) = (*(volatile u16 *)0x060A0008);
  }
  f_0605F54C();
  f_0605F5CC(0x6062018);
  f_0605FC10((int)(char)*(volatile u16 *)(*(int *)((*(char *volatile *)0x060632C8) + 0xc) + 0xc));
  f_060601B0();
  iVar1 = f_0605F8E0(0x15c);
  *(volatile u32 *)(iVar1 + 0x70) = FN(0x0605E92C);
  iVar1 = f_0605F8E0(0x15e);
  *(volatile u32 *)(iVar1 + 0x70) = FN(0x0605E940);
  iVar1 = f_0605F8E0(0x160);
  *(volatile u32 *)(iVar1 + 0x70) = FN(0x0605E918);
  f_0605EBC4(2,2,2);
  return;
}


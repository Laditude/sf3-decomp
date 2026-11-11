/* X12BAL_3.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x006_set_rect ((s32 (*)())0x06043E08)
#define f_0605EE58 ((s32 (*)())FN(0x0605EE58))
#define f_0605EED8 ((s32 (*)())FN(0x0605EED8))
#define f_0605F284 ((s32 (*)())FN(0x0605F284))
#define f_0605F2FC ((s32 (*)())FN(0x0605F2FC))
#define f_0605F3B4 ((s32 (*)())FN(0x0605F3B4))
#define f_0605FB70 ((s32 (*)())FN(0x0605FB70))
#define f_0605FC70 ((s32 (*)())FN(0x0605FC70))
void f_0605E06C(int param_1,int param_2,int param_3,int param_4);
void f_0605E0CC(int param_1,int param_2,int param_3,int param_4);
void f_0605E130(void);
void f_0605E14C(void);
void f_0605E164(void);
void f_0605E180(void);
void f_0605E198(void);
void f_0605E1B0(void);
int f_0605E1C8(void);
int f_0605E1F4(void);
undefined4 f_0605E228(void);
void f_0605E24C(undefined4 param_1,int param_2,undefined2 param_3);
void f_0605E2AC(undefined4 param_1,int param_2,undefined2 param_3);
void f_0605E30C(void);
int f_0605E35C(void);
int f_0605E3B0(void);
int f_0605E404(void);
void f_0605E458(void);

ORIG(0x0605E06C) void f_0605E06C(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  
  iVar1 = x022_actor_get(param_1);
  if (param_2 == -1) {
    param_2 = *(int *)(iVar1 + 0xc);
  }
  if (param_3 == -1) {
    param_3 = *(int *)(iVar1 + 0x10);
  }
  if (param_4 == -1) {
    param_4 = *(int *)(iVar1 + 0x14);
  }
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_actor_set_pos(param_1,param_2,param_4);
  *(int *)(iVar1 + 0x10) = param_3;
  return;
}

ORIG(0x0605E0CC) void f_0605E0CC(int param_1,int param_2,int param_3,int param_4)
{
  int a0;
  
  a0 = x022_actor_get(param_1);
  if (param_2 == -1) {
    param_2 = *(int *)(a0 + 0xc);
  }
  if (param_3 == -1) {
    param_3 = *(int *)(a0 + 0x10);
  }
  if (param_4 == -1) {
    param_4 = *(int *)(a0 + 0x14);
  }
  *(undefined1 *)(a0 + 0x5d) = 0;
  *(undefined1 *)(a0 + 99) = 0;
  *(undefined4 *)(a0 + 0x28) = 0;
  *(undefined4 *)(a0 + 0x2c) = 0;
  *(undefined4 *)(a0 + 0x30) = 0;
  x005_obj_move_to(a0,param_2,param_3,param_4);
  return;
}

ORIG(0x0605E130) void f_0605E130(void)
{
  undefined4 uVar1;
  
  f_0605E24C(0x6d,0x201,0xffffc000);
  return;
}

ORIG(0x0605E14C) void f_0605E14C(void)
{
  undefined4 uVar1;
  
  f_0605E24C(0x6c,0x202,0);
  return;
}

ORIG(0x0605E164) void f_0605E164(void)
{
  undefined4 uVar1;
  
  f_0605E24C(0x6e,0x203,0x4000);
  return;
}

ORIG(0x0605E180) void f_0605E180(void)
{
  undefined4 uVar1;
  
  f_0605E24C(0x71,0x204,0);
  return;
}

ORIG(0x0605E198) void f_0605E198(void)
{
  undefined4 uVar1;
  
  f_0605E24C(0x70,0x205,0);
  return;
}

ORIG(0x0605E1B0) void f_0605E1B0(void)
{
  undefined4 uVar1;
  
  f_0605E24C(0x6f,0x206,0);
  return;
}

ORIG(0x0605E1C8) int f_0605E1C8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FC70(0x9ca);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1F4) int f_0605E1F4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FB70(1,0x77,0x2d,0x2e,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E228) undefined4 f_0605E228(void)
{
  x002_flag_set(0x20a);
  x002_flag_set(0x20b);
  return 0;
}

ORIG(0x0605E24C) void f_0605E24C(undefined4 param_1,int param_2,undefined2 param_3)
{
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = param_3;
  s1st_sound_cmd(0x234);
  f_0605F284(param_1,0x605fd08);
  f_0605F2FC(param_1);
  f_0605F3B4(param_1,0x10000000,0x10000000);
  x002_flag_set(param_2);
  return;
}

ORIG(0x0605E2AC) void f_0605E2AC(undefined4 param_1,int param_2,undefined2 param_3)
{
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = param_3;
  s1st_sound_cmd(0x234);
  f_0605F284(param_1,0x605fd2c);
  f_0605F2FC(param_1);
  f_0605F3B4(param_1,0x10000000,0x10000000);
  x002_flag_set(param_2);
  return;
}

ORIG(0x0605E30C) void f_0605E30C(void)
{
  f_0605F3B4(0x70,0x3500000,0x5400000);
  s1st_sound_cmd(0x235);
  f_0605F284(0x70,0x605fd2c);
  f_0605F2FC(0x70);
  s1st_sound_cmd(0x222);
  return;
}

ORIG(0x0605E35C) int f_0605E35C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9c0;
  x022_actors_face_each_other(0x3d,0x14);
  x022_say(0x3d,0x80);
  x002_flag_set(0x280);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E3B0) int f_0605E3B0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9c2;
  x022_actors_face_each_other(0x3e,0x14);
  x022_say(0x3e,0x80);
  x002_flag_set(0x281);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E404) int f_0605E404(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9c4;
  x022_actors_face_each_other(0x3f,0x14);
  x022_say(0x3f,0x80);
  x002_flag_set(0x282);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E458) void f_0605E458(void)
{
  undefined4 pipe_r0;
  dword a0;
  
  (*(byte *volatile *)0x060611C8) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x060611C8) & 2) == 0) {
    (*(volatile u32 *)0x060611C4) = 0x29210c;
    (*(volatile u16 *)0x060611C0) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x060611C4) = 0x60a000c;
    (*(volatile u16 *)0x060611C0) = (*(volatile s16 *)0x060A0008);
  }
  f_0605EE58();
  f_0605EED8(0x606047c);
  if ((*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) || (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5)) {
    x006_set_rect(1,0,900,0x800,0x800);
    a0 = 0x6060508;
  }
  else {
    x006_set_rect(1,0,0,0x800,900);
    a0 = 0x6060518;
  }
  pipe_r0 = ((s32 (*)())s1st_0CE84)(a0);
  return;
}


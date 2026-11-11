/* X1DUIN2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define f_0605F62C ((s32 (*)())FN(0x0605F62C))
#define f_0605F6C4 ((s32 (*)())FN(0x0605F6C4))
#define f_0605F73C ((s32 (*)())FN(0x0605F73C))
#define f_06060B88 ((s32 (*)())FN(0x06060B88))
#define f_06060DAC ((s32 (*)())FN(0x06060DAC))
undefined4 f_0605E0CC(void);
void f_0605E1BC(void);
void f_0605E200(void);
void f_0605E284(void);
void f_0605E308(void);
void f_0605E38C(void);
void f_0605E410(void);
int f_0605E494(void);
int f_0605E510(void);
void f_0605E58C(void);
undefined4 f_0605E668(void);
void f_0605E6A0(int param_1);

ORIG(0x0605E0CC) undefined4 f_0605E0CC(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060DAC(0xffffffff);
  return uVar1;
}

ORIG(0x0605E1BC) void f_0605E1BC(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06060B88(3,100,0xb8b);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E200) void f_0605E200(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F6C4(0x9d,0x6061f48);
    f_0605F73C(0x9d);
    iVar1 = f_0605F62C(0x9d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x201);
  }
  return;
}

ORIG(0x0605E284) void f_0605E284(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F6C4(0x9e,0x6061f48);
    f_0605F73C(0x9e);
    iVar1 = f_0605F62C(0x9e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

ORIG(0x0605E308) void f_0605E308(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F6C4(0xb7,0x6061f48);
    f_0605F73C(0xb7);
    iVar1 = f_0605F62C(0xb7);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605E38C) void f_0605E38C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F6C4(0xbd,0x6061f48);
    f_0605F73C(0xbd);
    iVar1 = f_0605F62C(0xbd);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605E410) void f_0605E410(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F6C4(0x8e,0x6061f48);
    f_0605F73C(0x8e);
    iVar1 = f_0605F62C(0x8e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x205);
  }
  return;
}

ORIG(0x0605E494) int f_0605E494(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_set_class(0x43,3, 0x99a, 0x991);
  x022_actor_turn_to(0x43,-0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E510) int f_0605E510(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_level_to(0x44,0x67, 0x9c7, 0x991);
  x022_actor_turn_to(0x44,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E58C) void f_0605E58C(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
      x022_actor_set_pos(0x47,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
      x022_actor_set_pos(0x49,0x10000000,0x10000000);
    }
  }
  return;
}

ORIG(0x0605E668) undefined4 f_0605E668(void)
{
  x002_cutscene_begin();
  x022_actor_run_script(0x41,0x6060e44);
  f_0605E58C();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E6A0) void f_0605E6A0(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x060612F8));
  iVar1 = s1st_slMulFX(0x28f,iVar1);
  *(short *)(param_1 + 6) = (short)iVar1;
  (*(volatile s16 *)0x060612F8) = (*(volatile s16 *)0x060612F8) + 0x3000;
  return;
}


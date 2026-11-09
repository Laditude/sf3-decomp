/* X1BOCHIM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605EEB4 ((s32 (*)())FN(0x0605EEB4))
#define f_0605EF34 ((s32 (*)())FN(0x0605EF34))
#define f_0605F2DC ((s32 (*)())FN(0x0605F2DC))
#define f_0605F6B8 ((s32 (*)())FN(0x0605F6B8))
void f_0605E084(void);
undefined4 f_0605E3D4(void);
void f_0605E420(void);
void f_0605E500(void);

ORIG(0x0605E084) void f_0605E084(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0xb,0x80);
  x022_wait(10);
  x022_actor_boing(0xb,1);
  x022_wait(10);
  x022_actor_turn_toward(0xb,0);
  x022_wait(10);
  x022_say(0xb,0x80);
  x022_wait(10);
  x022_actor_boing(0xb,1);
  x022_wait(10);
  x022_actor_set_anim(0xb,4);
  x022_actor_wait_anim(0xb);
  x022_wait(10);
  x022_say(0xb,0x80);
  x022_wait(10);
  (*(code *)0x27180e0)(0xb,0x81);
  x022_say(0xb,0x80);
  x022_wait(10);
  x022_actor_set_anim(0xb,3);
  x022_actor_wait_anim(0xb);
  x022_wait(10);
  x022_actor_set_anim(0xb,2);
  iVar1 = x022_actor_get(0);
  if (iVar1 != 0) {
    x022_actor_walk_to(0xb,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_wait_move(0xb);
  x022_actor_set_pos(0xb,0x10000000,0x10000000);
  x002_cutscene_end();
  x002_flag_set(0x42e);
  return;
}

ORIG(0x0605E3D4) undefined4 f_0605E3D4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x44c);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x42e), iVar1 == 0)) {
    x022_actor_set_pos(0xb,0x48e0000,0x3950000);
  }
  f_0605E420();
  return 0;
}

ORIG(0x0605E420) void f_0605E420(void)
{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar3 = 0;
  do {
    iVar2 = x002_flag_test(iVar3 + 0x43d);
    if (iVar2 != 0) {
      iVar4 = iVar4 + 1;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 10);
  iVar3 = x002_flag_test(0x44c);
  if (iVar3 != 0) {
    iVar4 = iVar4 + 1;
  }
  iVar3 = 0;
  bVar1 = iVar4 < 1;
  do {
    if (bVar1) {
      x002_flag_set(iVar3 + 0x280);
      x002_flag_set(iVar3 + 0x201);
    }
    else {
      f_0605F6B8(*(undefined4 *)(iVar3 * 4 + 0x605fed0));
    }
    iVar3 = iVar3 + 1;
    bVar1 = iVar4 <= iVar3;
  } while (iVar3 < 0xb);
  return;
}

ORIG(0x0605E500) void f_0605E500(void)
{
  undefined4 uVar1;
  
  (*(byte *volatile *)0x06060898) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06060898) & 2) == 0) {
    (*(volatile u32 *)0x06060894) = 0x29210c;
    (*(volatile u16 *)0x06060890) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06060894) = 0x60a000c;
    (*(volatile u16 *)0x06060890) = (*(volatile s16 *)0x060A0008);
  }
  f_0605EEB4();
  f_0605EF34(0x605ff5c);
  x006_set_hooks(0x605ffec);
  uVar1 = f_0605F2DC(0x83,0x100000);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F144 ((s32 (*)())FN(0x0605F144))
#define f_0605F1BC ((s32 (*)())FN(0x0605F1BC))
void f_0605E1A4(void);
void f_0605E260(void);
void f_0605E31C(void);

ORIG(0x0605E1A4) void f_0605E1A4(void)
{
  x002_prefetch_exit(1);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605F144(0xaf,0x60607b4);
  f_0605F144(0xb0,0x60607e4);
  f_0605F1BC(0xb0);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3c00000,0x2880000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E260) void f_0605E260(void)
{
  x002_prefetch_exit(2);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F144(0xb1,0x60607b4);
  f_0605F144(0xb2,0x60607e4);
  f_0605F1BC(0xb2);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2c80000,0x3400000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x0605E31C) void f_0605E31C(void)
{
  x002_prefetch_exit(3);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605F144(0x97,0x60607e4);
  f_0605F144(0x98,0x60607b4);
  f_0605F1BC(0x98);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4400000,0x5380000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}


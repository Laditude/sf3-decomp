/* X1SARA23.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FA3C ((s32 (*)())FN(0x0605FA3C))
#define f_0605FAB4 ((s32 (*)())FN(0x0605FAB4))
void f_0605E3F4(void);
void f_0605E4BC(void);
void f_0605E580(void);
void f_0605E644(void);
void f_0605E708(void);
void f_0605E7CC(void);
int f_0605E890(void);
void f_0605E8D8(void);
void f_0605E9AC(void);
void f_0605EA70(void);
undefined4 f_0605EB44(void);

ORIG(0x0605E3F4) void f_0605E3F4(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  f_0605FA3C(299,0x60621a0);
  f_0605FA3C(0x12a,0x6062200);
  f_0605FAB4(0x12a);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3e00000,0x2400000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E4BC) void f_0605E4BC(void)
{
  x002_prefetch_exit(2);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  f_0605FA3C(0x178,0x6062200);
  f_0605FAB4(0x178);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x49c0000,0x39c0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x305);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x0605E580) void f_0605E580(void)
{
  x002_prefetch_exit(3);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605FA3C(0x18d,0x60621a0);
  f_0605FAB4(0x18d);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3e00000,0x3100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x304);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

ORIG(0x0605E644) void f_0605E644(void)
{
  x002_prefetch_exit(4);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  f_0605FA3C(399,0x60621a0);
  f_0605FAB4(399);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3040000,0x2fc0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x309);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  return;
}

ORIG(0x0605E708) void f_0605E708(void)
{
  x002_prefetch_exit(5);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605FA3C(0x282,0x60621a0);
  f_0605FAB4(0x282);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2700000,0x1c00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x306);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  return;
}

ORIG(0x0605E7CC) void f_0605E7CC(void)
{
  x002_prefetch_exit(6);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  f_0605FA3C(0x284,0x6062200);
  f_0605FAB4(0x284);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2ba0000,0x2800000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x308);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  return;
}

ORIG(0x0605E890) int f_0605E890(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97a;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E8D8) void f_0605E8D8(void)
{
  x002_prefetch_exit(8);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FA3C(0x147,0x60621a0);
  f_0605FA3C(0x146,0x6062200);
  f_0605FAB4(0x146);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3d00000,0x4500000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x30b);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  return;
}

ORIG(0x0605E9AC) void f_0605E9AC(void)
{
  x002_prefetch_exit(10);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FA3C(0x3a8,0x60621a0);
  f_0605FAB4(0x3a8);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2500000,0x4900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x30d);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  return;
}

ORIG(0x0605EA70) void f_0605EA70(void)
{
  x002_prefetch_exit(0xb);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605FA3C(0x341,0x60621a0);
  f_0605FA3C(0x340,0x6062200);
  f_0605FAB4(0x340);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2400000,0x6500000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x300);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  return;
}

ORIG(0x0605EB44) undefined4 f_0605EB44(void)
{
  int iVar1;
  
  x022_actor_set_speed(0x43,0x90000,0x40000);
  x022_actor_set_speed(0x44,0x90000,0x40000);
  x022_actor_set_speed(0x45,0x90000,0x40000);
  iVar1 = x022_actor_get(0x43);
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  iVar1 = x022_actor_get(0x44);
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  iVar1 = x022_actor_get(0x45);
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  iVar1 = x022_actor_get(0x43);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x43);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x022_actor_get(0x44);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x44);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x022_actor_get(0x45);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x45);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_run_script(0x43,0x60622ac);
  x022_actor_run_script(0x44,0x60622c8);
  x022_actor_run_script(0x45,0x60622e4);
  iVar1 = x022_actor_get(0x44);
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  return 0;
}


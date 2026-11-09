/* X1SAR_W5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EF34 ((s32 (*)())0x0605EF34)
#define f_06060504 ((s32 (*)())FN(0x06060504))
#define f_0606057C ((s32 (*)())FN(0x0606057C))
int f_0605E06C(void);
void f_0605E0DC(void);
void f_0605E140(void);
void f_0605E1A4(void);
void f_0605E284(void);
void f_0605E34C(void);
void f_0605E404(void);
void f_0605E4BC(void);
void f_0605E580(void);
void f_0605E638(void);
void f_0605E6F0(void);
void f_0605E7A8(void);
void f_0605E860(void);
void f_0605E918(void);
void f_0605EA04(void);
void f_0605EABC(void);
void f_0605EB80(void);
void f_0605EC38(void);
void f_0605ECFC(void);
undefined4 f_0605EE24(void);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x022_actor_get(0x14);
  if ((*(int *)(iVar1 + 0xc) + 0xfb1fffffU < 0x5fffff) &&
     (*(int *)(iVar1 + 0x14) + 0xfb5fffffU < 0x1fffff)) {
    uVar2 = 0x10;
  }
  else {
    if (0x7ffffe < *(int *)(iVar1 + 0xc) + 0xfb1fffffU) {
      return iVar1;
    }
    if (0x3ffffe < *(int *)(iVar1 + 0x14) + 0xfb5fffffU) {
      return iVar1;
    }
    uVar2 = 0x11;
  }
  *(*(u32 *volatile *)0x0602A06C) = uVar2;
  return iVar1;
}

ORIG(0x0605E0DC) void f_0605E0DC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2ff);
  if ((iVar1 != 1) && (iVar1 = x002_flag_test(0x2fe), iVar1 != 1)) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actor_run_script(0x4b,0x6061f94);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E140) void f_0605E140(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2ff);
  if ((iVar1 != 0) && (iVar1 = x002_flag_test(0x2fe), iVar1 != 0)) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actor_run_script(0x4b,0x6062134);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E1A4) void f_0605E1A4(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x974;
  x022_say(0x4b,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x4b,0x14);
  x022_wait(10);
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x4b,3);
  x022_wait(10);
  x022_actor_run_script(0x4b,0x6061f40);
  x022_wait(0x14);
  x022_say(0x4b,0x80);
  x022_actor_run_script(0x4b,0x6063224);
  iVar1 = x022_actor_get(0x4b);
  *(dword *)(iVar1 + 0x1c) = 0x10000;
  iVar1 = x022_actor_get(0x4b);
  *(dword *)(iVar1 + 0x20) = 0x10000;
  x022_actor_turn_to(0x4b,0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E284) void f_0605E284(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  f_06060504(0x135,0x6063d44);
  f_06060504(0x134,0x6063da4);
  f_0606057C(0x134);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3690000,0x1d60000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E34C) void f_0605E34C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060504(0x196,0x6063d44);
  f_0606057C(0x196);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4ab0000,0x1200000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E404) void f_0605E404(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  f_06060504(0x194,0x6063da4);
  f_0606057C(0x194);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x45d0000,0x1e00000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4BC) void f_0605E4BC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060504(0x14c,0x6063d44);
  f_06060504(0x14d,0x6063da4);
  f_0606057C(0x14d);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3700000,0x2de0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E580) void f_0605E580(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06060504(0x392,0x6063da4);
  f_0606057C(0x392);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x59f0000,0x2280000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E638) void f_0605E638(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  f_06060504(0x38c,0x6063da4);
  f_0606057C(0x38c);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x51e0000,0x29f0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6F0) void f_0605E6F0(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  f_06060504(0x38e,0x6063da4);
  f_0606057C(0x38e);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4bc0000,0x3000000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7A8) void f_0605E7A8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7000;
  f_06060504(0x1c5,0x6063da4);
  f_0606057C(0x1c5);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x37c0000,0x3fe0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E860) void f_0605E860(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06060504(0x1c7,0x6063d44);
  f_0606057C(0x1c7);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x29e0000,0x3110000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E918) void f_0605E918(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3be);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x993;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
    f_06060504(0x172,0x6063d44);
    f_06060504(0x173,0x6063da4);
    f_0606057C(0x173);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x2bb0000,0x41a0000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA04) void f_0605EA04(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06060504(0x315,0x6063d44);
  f_0606057C(0x315);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5520000,0x44e0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EABC) void f_0605EABC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060504(0x3c3,0x6063d44);
  f_06060504(0x3c4,0x6063da4);
  f_0606057C(0x3c4);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x53d0000,0x6010000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB80) void f_0605EB80(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xf);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  f_06060504(0x192,0x6063da4);
  f_0606057C(0x192);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4e50000,0xa90000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC38) void f_0605EC38(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0x10);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060504(0x27d,0x6062188);
  f_0606057C(0x27d);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3d00000,0x4b00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECFC) void f_0605ECFC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_actor_set_pos(0x14,0x3d00000,0x4b00000);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_06060504(0x27d,0x6062188);
  f_0606057C(0x27d);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3d00000,0x4900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  f_06060504(0x27d,0x60621f8);
  f_0606057C(0x27d);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EE24) undefined4 f_0605EE24(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_debug_print(0x605ee08,0,0x14);
  iVar1 = x002_flag_test(0x8d4);
  if (iVar1 == 0) {
    iVar1 = x022_actor_get(0x4f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    s1st_task_add(FN(0x0605E06C),0x100);
  }
  else {
    iVar1 = x002_flag_test(0x3be);
    if (iVar1 == 0) {
      x022_cutscene_start(0x6062684);
      x022_set_talk(0x6062b70);
      iVar1 = x022_actor_get(0x4a);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      x022_actor_run_script(0x3e,0x6061f40);
    }
    else {
      x022_cutscene_start(0x60627ec);
      x022_set_talk(0x6062d80);
      iVar1 = x022_actor_get(0x48);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0x10) {
      f_0605ECFC();
    }
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0x11) {
    f_0605EF34();
  }
  x002_cutscene_end();
  return 0;
}


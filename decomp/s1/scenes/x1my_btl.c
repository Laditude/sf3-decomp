/* X1MY_BTL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605EF44 ((s32 (*)())FN(0x0605EF44))
#define f_0605EFBC ((s32 (*)())FN(0x0605EFBC))
void f_0605E098(void);
void f_0605E140(void);
void f_0605E294(void);

ORIG(0x0605E098) void f_0605E098(void)
{
  x002_cutscene_begin();
  f_0605EF44(0xa7,0x605f468);
  f_0605EF44(0xa8,0x605f444);
  s1st_sound_cmd(0x234);
  f_0605EFBC(0xa7);
  f_0605EFBC(0xa8);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4030000,0x1900000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E140) void f_0605E140(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x39a);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9f0;
    x022_say_keep(0x9ef,0x80);
    x022_wait(10);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x9f2;
      x022_say(0x9ef,0x80);
      x022_wait(10);
      x022_actor_set_speed(0,0x20000,0x10000);
      x022_actor_set_anim(0,2);
      x022_actor_walk_to(0,0x55e0000,0x3810000);
      x022_actor_wait_move(0);
      x022_actor_set_anim(0,1);
      goto LAB_0605e214;
    }
    x022_say(0x9ef,0x80);
    x022_wait(10);
  }
  f_0605EF44(0xa9,0x605f468);
  f_0605EF44(0xaa,0x605f444);
  s1st_sound_cmd(0x234);
  f_0605EFBC(0xa9);
  f_0605EFBC(0xaa);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5dc0000,0x3810000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
LAB_0605e214:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E294) void f_0605E294(void)
{
  x002_cutscene_begin();
  f_0605EF44(0x1e8,0x605f468);
  s1st_sound_cmd(0x234);
  f_0605EFBC(0x1e8);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5140000,0x20e0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}


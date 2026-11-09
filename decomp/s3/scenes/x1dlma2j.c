/* X1DLMA2J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-03: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E3CC ((s32 (*)())FN(0x0605E3CC))
#define f_0605E574 ((s32 (*)())FN(0x0605E574))
#define f_0605E694 ((s32 (*)())FN(0x0605E694))
void f_0605E148(void);
void f_0605E1F4(void);
undefined4 f_0605E29C(void);

ORIG(0x0605E148) void f_0605E148(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x2d,7);
  (*(volatile u32 *)0x06023B04) = 0x9d5;
  iVar1 = f_0605E694(3);
  x003_msg_arg_set(iVar1,5);
  x022_say_keep(0x2d,0x80);
  x022_say_keep(0x2d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9d4;
    x022_say_keep(0x2d,0x80);
  }
  else {
    x022_say_keep(0x2d,0x80);
    x022_say_keep(0x2d,0x80);
    x022_say_keep(0x2d,0x80);
    x022_say(0x2d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1F4) void f_0605E1F4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9d4;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = f_0605E574(0x3d,0x9c0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06061D30);
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E29C) undefined4 f_0605E29C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_flag_set(0x201);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 10) {
    iVar1 = x002_flag_test(0xca1);
    if (iVar1 == 1) {
      f_0605E3CC(0x6061b38,1);
      x022_actor_set_pos(0x13,0x10000000,0x10000000);
      x022_actor_set_pos(10,0x10000000,0x10000000);
    }
  }
  x022_set_talk(0x6061d70);
  (*(volatile u32 *)0x06061D30) = 0x9c0;
  x002_cutscene_end();
  return 0;
}


/* X1FNK1_J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E6A0 ((s32 (*)())FN(0x0605E6A0))
#define f_0605FD24 ((s32 (*)())FN(0x0605FD24))
void f_0605E15C(void);
undefined4 f_0605E2B0(void);

ORIG(0x0605E15C) void f_0605E15C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x2d,7);
  (*(volatile u32 *)0x06023B04) = 0xa0d;
  iVar1 = f_0605E6A0(3);
  x003_msg_arg_set(iVar1,5);
  x022_say_keep(0x2d,0x80);
  x022_say_keep(0x2d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0xa0c;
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

ORIG(0x0605E2B0) undefined4 f_0605E2B0(void)
{
  x002_cutscene_begin();
  f_0605FD24(0x77,0x500000,0xb00000);
  f_0605FD24(0x78,0x700000,0xb00000);
  f_0605FD24(0x79,0x900000,0xb00000);
  f_0605FD24(0x7c,0xb00000,0xb00000);
  f_0605FD24(0x7b,0xd00000,0xb00000);
  f_0605FD24(0x7a,0xf00000,0xb00000);
  f_0605FD24(0x7f,0x1100000,0xb00000);
  f_0605FD24(0x7e,0x1300000,0xb00000);
  f_0605FD24(0x7d,0x1500000,0xb00000);
  x002_cutscene_end();
  return 0;
}


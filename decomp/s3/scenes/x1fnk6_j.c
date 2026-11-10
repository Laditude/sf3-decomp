/* X1FNK6_J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E67C ((s32 (*)())FN(0x0605E67C))
void f_0605E15C(void);

ORIG(0x0605E15C) void f_0605E15C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x2d,7);
  (*(volatile u32 *)0x06023B04) = 0xa0d;
  iVar1 = f_0605E67C(3);
  x003_msg_arg_set(iVar1,5);
  x022_say_keep(0x2d,0x80);
  x022_say_keep(0x2d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x979;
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E2B0(void);

ORIG(0x0605E2B0) undefined4 f_0605E2B0(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,0603D258=0 --nargs 0602A330=0,0602A33C=0,0603D258=1 --stub-captured */
  /* the sprite load wait (1ST, in the HQ member loader) never completes in the test: stubbed, so both versions run on past it instead of stopping at the step limit in different phases of its loop */
  u8 *gs;

  x002_cutscene_begin();
  x002_flag_set(0x201);
  gs = (u8 *)(*(volatile u32 *)0x0602A054);
  if (*(short *)(gs + 0x12) == 10) {
    sc_hq_members_heads((u8 *)0x6061d4c, *(u8 *)(gs + 0x102));
  }
  else {
    sc_hq_members((u8 *)0x6061b84, *(u8 *)(gs + 0x102));
  }
  (*(volatile u32 *)0x06061E6C) = 0x9f8;
  x002_cutscene_end();
  return 0;
}


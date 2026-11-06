/* X1HOME.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
void f_0605E0DC(void);

ORIG(0x0605E0DC) void f_0605E0DC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x022_actor_turn_toward(0x3e,0);
  x022_say_keep(0x3e,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98f;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x990;
  }
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3e,0);
  x002_cutscene_end();
  return;
}


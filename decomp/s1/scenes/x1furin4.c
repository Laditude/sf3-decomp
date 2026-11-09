/* X1FURIN4.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
void f_0605E0A8(void);
undefined4 f_0605E2F0(void);

ORIG(0x0605E0A8) void f_0605E0A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x9ae;
  x022_say(0x41,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9af;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b0;
  }
  x022_say(0x41,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2F0) undefined4 f_0605E2F0(void)
{
  short sVar1;
  
  x022_actor_run_script(0x44,0x60600a8);
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if ((((1 < (ushort)(sVar1 - 1U)) && (1 < (ushort)(sVar1 - 3U))) && (sVar1 != 5)) && (sVar1 != 0xf)
     ) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  if ((*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 7) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xc)) {
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 10) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xb) {
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
  }
  return 0;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605F5A0) void sc_card_stile_draw(void)
{
    s1st_05544(0x06060D2C, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605F5C8) void sc_card_end_draw(void)
{
    s1st_05544(0x06060D4C, MEM32(0x06023A18) + 0xA0000);
}

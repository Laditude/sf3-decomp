/* X1RINCHR.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
void f_0605E5A4(void);
undefined4 f_0605E6FC(void);

ORIG(0x0605E5A4) void f_0605E5A4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x40,0);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x970;
  x022_say_keep(0x40,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x971;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x972;
  }
  x022_say(0x40,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6FC) undefined4 f_0605E6FC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x394);
  if (iVar1 != 0) {
    x022_cutscene_start(0x6060ad4);
    x022_set_talk(0x6060c0c);
  }
  x002_cutscene_end();
  return 0;
}


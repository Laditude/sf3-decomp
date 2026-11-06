/* X1BAL_1.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E0BC(void);
int f_0605E120(void);

ORIG(0x0605E0BC) int f_0605E0BC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x966;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_actor_turn_toward(0x3d,0);
  x022_say(0x3d,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E120) int f_0605E120(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x967;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  x022_actor_turn_toward(0x3e,0);
  x022_say(0x3e,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}


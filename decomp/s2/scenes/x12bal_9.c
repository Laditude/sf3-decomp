/* X12BAL_9.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E07C(void);
int f_0605E0DC(void);

ORIG(0x0605E07C) int f_0605E07C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_set_class(0x3d,2, 0x9aa, 0x9a1);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0DC) int f_0605E0DC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_level_to(0x3e,0x66, 0x9d7, 0x9a1);
  iVar1 = x002_cutscene_end();
  return iVar1;
}


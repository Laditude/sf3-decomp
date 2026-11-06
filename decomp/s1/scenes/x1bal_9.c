/* X1BAL_9.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E090(void);
int f_0605E0E4(void);

ORIG(0x0605E090) int f_0605E090(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_set_class(0x3d,2, 0x998, 0x98f);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0E4) int f_0605E0E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x3e,0x66, 0x9c5, 0x98f);
  iVar1 = x002_cutscene_end();
  return iVar1;
}


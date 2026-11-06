/* X1BAL_8.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E080(void);
int f_0605E0E4(void);
int f_0605E148(void);

ORIG(0x0605E080) int f_0605E080(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0);
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b9;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9bc;
  }
  x022_say(0x3d,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0E4) int f_0605E0E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3e,0);
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9ba;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9bd;
  }
  x022_say(0x3e,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E148) int f_0605E148(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0,0x3f);
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9bb;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9be;
  }
  x022_say(0x3f,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}


/* X12BAL_4.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F750 ((s32 (*)())FN(0x0605F750))
void f_0605E078(void);
int f_0605E150(void);
undefined4 f_0605E1B0(void);

ORIG(0x0605E078) void f_0605E078(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x991;
  x022_actors_face_each_other(0x3d,0x14);
  x022_say_keep(0x3d,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x992;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x993;
  }
  x022_say(0x3d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E150) int f_0605E150(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F750(1,0x11,0x25,0x26,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1B0) undefined4 f_0605E1B0(void)
{
  undefined2 *puVar1;
  
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xeaab;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  return 0;
}


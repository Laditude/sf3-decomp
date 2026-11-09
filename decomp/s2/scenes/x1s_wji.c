/* X1S_WJI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E324 ((s32 (*)())FN(0x0605E324))
#define f_0605E59C ((s32 (*)())FN(0x0605E59C))
void f_0605E148(void);
undefined4 f_0605E238(void);

ORIG(0x0605E148) void f_0605E148(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x991;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = f_0605E59C(0x3d,0x97e);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x0605FA24);
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E238) undefined4 f_0605E238(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605E324(0x605f85c);
  iVar1 = x002_flag_test(0x801);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x800);
    if (iVar1 == 0) {
      x022_set_talk(0x605fa4c);
      (*(volatile u32 *)0x0605FA24) = 0x966;
    }
    else {
      x022_set_talk(0x605faa0);
      (*(volatile u32 *)0x0605FA24) = 0x968;
    }
  }
  else {
    iVar1 = x002_flag_test(0x843);
    if (iVar1 == 0) {
      x022_set_talk(0x605fb0c);
      (*(volatile u32 *)0x0605FA24) = 0x96a;
    }
    else {
      x022_set_talk(0x605fb78);
      (*(volatile u32 *)0x0605FA24) = 0x96e;
    }
  }
  x002_cutscene_end();
  return 0;
}


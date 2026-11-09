/* X1BAL_4.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F5C8 ((s32 (*)())FN(0x0605F5C8))
void f_0605E088(void);
int f_0605E190(void);
undefined4 f_0605E1F0(void);

ORIG(0x0605E088) void f_0605E088(void)
{
  x002_cutscene_begin();
  if ((ushort)(*(short *)((*(volatile u32 *)0x0603CA80) + 2) - 0xaabU) < 0x6aaa) {
    x022_camera_set_speed(0x1e0000,0x1e0000);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa2dd;
  }
  x022_actor_run_script(0x3e,0x605f880);
  x022_actor_turn_toward(0x3e,0);
  (*(volatile u32 *)0x06023B04) = 0x972;
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3e,-0x4000);
  x022_actor_run_script(0x3e,0x605f7d0);
  x022_camera_reset_speed();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E190) int f_0605E190(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F5C8(1,0x11,0x25,0x26,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1F0) undefined4 f_0605E1F0(void)
{
  undefined2 *puVar1;
  
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xeaab;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  return 0;
}


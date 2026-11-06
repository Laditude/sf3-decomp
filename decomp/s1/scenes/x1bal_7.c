/* X1BAL_7.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E08C(void);
void f_0605E0EC(void);

ORIG(0x0605E08C) undefined4 f_0605E08C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    x022_load_char_sprites(0x605f1a8,0x278000);
    s1st_load_wait();
    x022_actors_add(0x605f13c);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605E0EC) void f_0605E0EC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b2;
    x022_say(5,0x80);
    x022_actor_turn_toward(5,0);
    x022_say(5,0x80);
    x022_actor_set_anim(5,3);
    x022_actor_wait_anim(5);
    x022_say(5,0x80);
    x022_actor_set_anim(5,4);
    x022_actor_wait_anim(5);
    x022_say(5,0x80);
    x022_actor_set_anim(5,4);
    x022_actor_wait_anim(5);
    x022_wait(0x1e);
    x022_actor_turn_to(5,-0x8000);
    x022_say(5,0x80);
    x002_flag_set(0x280);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b7;
    x022_say(5,0x80);
  }
  x002_cutscene_end();
  return;
}


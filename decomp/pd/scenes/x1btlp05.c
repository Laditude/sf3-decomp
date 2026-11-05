/* X1BTLP05.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define x006_light_tint ((s32 (*)())0x06043E2C)
undefined4 f_0605EC48(void);

ORIG(0x0605EC48) undefined4 f_0605EC48(void)
{
  s1st_DEC0(0x100000);
  x006_light_tint(-8,-5,-4);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  return 0;
}


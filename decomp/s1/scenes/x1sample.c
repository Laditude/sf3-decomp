/* X1SAMPLE.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E094(void);

ORIG(0x0605E094) void f_0605E094(void)
{
  (*(volatile u32 *)0x060214C8) = FN1ST(0x06011684);
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605FD94) void sc_card_stile_draw(void)
{
    s1st_05544(0x06062E30, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605FDBC) void sc_card_end_draw(void)
{
    s1st_05544(0x06062E50, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06060140) void sc_list_draw_06060140(void)
{
    s1st_05544(0x06062E70, MEM32(0x06023A18) + 0xA0000);
}

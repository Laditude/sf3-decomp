/* X1OP201.BIN: the scene's own code (the rest is the library's) */
#include "scene.h"

/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605FB1C) void sc_card_stile_draw(void)
{
    s1st_05544(0x06060F30, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605FB44) void sc_card_end_draw(void)
{
    s1st_05544(0x06060F50, MEM32(0x06023A18) + 0xA0000);
}

/* X1ASPI_C.BIN: Aspia's church (the church itself is lib_town1.c's). Its gold window and curse lifting are twins of
 * X1BEERCH's with other messages: they use lib_scn01.c's S01_GOLD_WIN_OPEN and S01_CURSE_LIFT. */
#include "scene.h"

/* the gold window (messages 0xA14, 0xA15) */
ORIG(0x0605E098) void aspc_gold_win_open(s32 x, s32 y)
{
    S01_GOLD_WIN_OPEN(x, y, 0xA14, sc_gold_win);
}

/* a curse lifted (list messages 0xA11) */
ORIG(0x0605E56C) s32 aspc_curse_lift(s32 id)
{
    S01_CURSE_LIFT(id, 0xA11);
}

/* the church (actor 61, messages from 0xA1A) in a cutscene */
ORIG(0x0605F280) s32 aspc_church(void)
{
    x002_cutscene_begin();
    sc_church(61, 0xA1A);
    return x002_cutscene_end();
}

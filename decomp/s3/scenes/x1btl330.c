/* X1BTL330.BIN: the scene's own code (S3 battle scene; tools/decomp/scenes.py) */
#include "scene.h"
#define monsters_boost sc_btl330_0606210C   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

#define B330_GS             ((u8 *)MEM32(0x0602A054))   /* the game state: +0x101 the front */
#define b330_unit_record    CALLF(0x0602A084, u8 *, (s32))
#define b330_unit_recalc    CALLF(0x0602A1B0, s32, (s32))


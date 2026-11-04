/* X1BTL338.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
s32 f_06060B10(void);

ORIG(0x06060B10) s32 f_06060B10(void)
{
    s32 k;
    u8 *rec;

    for (k = 0; k <= 59; k++) {
        rec = (u8 *)x002_get_unit_record(k + 0x80);
        MEM8(rec + 5) = 0xFF;
        if (MEM8(rec + 0x99) == 1) {
            MEM16(rec + 74) = 0;
            MEM16(rec + 76) = 0;
            MEM8(rec + 19) = MEM8(rec + 19) + 17;
            x002_unit_recalc(k + 0x80);
        }
    }
    return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_06060C48(s16 id, u8 *out);

ORIG(0x06060C48) void f_06060C48(s16 id, u8 *out)
{
    s32 k;

    x002_get_unit_record(id);
    for (k = 0; k <= 15; k++)
        MEM16(out + k * 2) = 0xFFFF;
    if (id == 0x80) {
        MEM16(out + 12) = 0x40;
        MEM16(out + 14) = 0x40;
    } else if ((u16)(id - 0x81) <= 1) {
        MEM16(out + 10) = 0x40;
        MEM16(out + 12) = 0x40;
    } else if ((u16)(id - 0x83) <= 9) {
        MEM16(out + 18) = 0x40;
    } else {
        for (k = 1; k <= 9; k++)
            if (k != 1)
                MEM16(out + k * 2) = 0x40;
    }
}


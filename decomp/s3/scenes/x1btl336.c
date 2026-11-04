/* X1BTL336.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_06060B10(void);
void f_06060C48(int param_1, short *out);

ORIG(0x06060B10) void f_06060B10(void)
{
  int i;
  u8 *rec;
  
  i = 0;
  do {
    rec = (u8 *)x002_get_unit_record(i + 0x80);
    rec[5] = 0xff;
    if (rec[0x99] == 1) {
      *(u16 *)(rec + 0x4a) = 0;
      *(u16 *)(rec + 0x4c) = 0;
      rec[0x13] = rec[0x13] + 0x1c;
      x002_unit_recalc(i + 0x80);
    }
    i = (short)(i + 1);
  } while (i < 0x3c);
  return;
}

ORIG(0x06060C48) void f_06060C48(int param_1, short *out)
{
  int id;
  int i;
  
  id = (short)param_1;
  x002_get_unit_record(id);
  i = 0;
  do {
    out[i] = -1;
    i = (short)(i + 1);
  } while (i < 0x10);
  if (id == 0x80) {
    out[7] = 0x40;
    return;
  }
  if (((unsigned short)(id - 0x81) < 2) || (id == 0x83)) {
    out[5] = 0x40;
    out[2] = 0x40;
      out[6] = 0x40;
    return;
  }
  if ((unsigned short)(id - 0x84) <= 11) {
    out[9] = 0x40;
    return;
  }
  for (i = 2; i <= 9; i++) {
    out[i] = 0x40;
  }
  return;
}


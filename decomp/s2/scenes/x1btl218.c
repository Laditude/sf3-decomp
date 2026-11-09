/* X1BTL218.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FF24 ((s32 (*)())FN(0x0605FF24))
#define f_0605FFB4 ((s32 (*)())FN(0x0605FFB4))
#define f_060602B4 ((s32 (*)())FN(0x060602B4))
#define f_06061C60 ((s32 (*)())FN(0x06061C60))
#define f_06061D3C ((s32 (*)())FN(0x06061D3C))
#define f_06062E38 ((s32 (*)())FN(0x06062E38))
undefined4 f_0605E614(void);
undefined4 f_060607EC(void);
undefined4 f_06061AC8(void);

ORIG(0x0605E614) undefined4 f_0605E614(void)
{
  x002_flag_set(0x206);
  return 0;
}

ORIG(0x060607EC) undefined4 f_060607EC(void)
{
  f_0605FF24();
  s1st_task_add(FN(0x060612A8),0x100);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    f_06062E38();
    f_060602B4();
    s1st_task_add(FN(0x06060420),0x100);
    s1st_task_add(FN(0x060607B0),10);
  }
  else {
    f_0605FFB4();
    s1st_task_add(FN(0x060600E0),0x100);
    s1st_task_add(FN(0x060607B0),10);
    *(*(s8 *volatile *)0x06067994) = *(*(s8 *volatile *)0x06067994) & 0xfb;
  }
  return 0;
}

ORIG(0x06061AC8) undefined4 f_06061AC8(void)
{
  int iVar1;
  undefined1 uVar2;
  
  f_06061C60();
  iVar1 = x002_get_unit_record(0x20);
  uVar2 = f_06061D3C();
  *(undefined1 *)(iVar1 + 0x47) = uVar2;
  iVar1 = x002_get_unit_record(0x80);
  *(undefined1 *)(iVar1 + 4) = 0;
  iVar1 = x002_get_unit_record(0x81);
  *(undefined1 *)(iVar1 + 4) = 0;
  x002_flag_clear(0x24e);
  iVar1 = x002_get_unit_record(0x86);
  *(undefined1 *)(iVar1 + 0x9a) = 9;
  iVar1 = x002_get_unit_record(0x87);
  *(undefined1 *)(iVar1 + 0x9a) = 9;
  return 1;
}


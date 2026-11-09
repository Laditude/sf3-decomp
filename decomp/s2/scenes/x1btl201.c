/* X1BTL201.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E36C ((s32 (*)())FN(0x0605E36C))
undefined4 f_0605E264(void);
undefined4 f_060605B0(short param_1);
undefined4 f_06060654(void);

ORIG(0x0605E264) undefined4 f_0605E264(void)
{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 0;
  f_0605E36C();
  iVar4 = 0x80;
  do {
    iVar2 = x002_get_unit_record(iVar4);
    if (((*(byte *)(iVar2 + 0x98) != 0) && (*(byte *)(iVar2 + 0x98) < 0x80)) &&
       (0 < *(short *)(iVar2 + 0x82))) {
      cVar1 = *(char *)(iVar2 + 0x97);
      if ((((cVar1 != '\0') && (cVar1 != '\x03')) &&
          ((cVar1 != '\a' && ((cVar1 != '\b' && (cVar1 != '\t')))))) &&
         (uVar3 = x012_unit_slot_flags(iVar4), (uVar3 & 0x40) == 0)) {
        iVar5 = iVar5 + 1;
      }
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0xbc);
  if ((iVar5 == 0) &&
     (iVar4 = x002_get_unit_record((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)),
     *(short *)(iVar4 + 0x82) != 0)) {
    x002_prefetch_exit(1);
  }
  return 0;
}

ORIG(0x060605B0) undefined4 f_060605B0(short param_1)
{
  int iVar1;
  
  if (param_1 == 0x83) {
    iVar1 = x002_get_unit_record(0x83);
    if ((*(uint *)(iVar1 + 0x74) & 0xf) == 1) {
      *(byte *)(iVar1 + 0x46) = *(byte *)(iVar1 + 0x46) & 0x7f;
    }
  }
  else if ((param_1 == 0x82) && (2 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f))) {
    x012_unit_set_ai_mode(0x82,0xf);
  }
  return 0;
}

ORIG(0x06060654) undefined4 f_06060654(void)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(0x83);
  *(byte *)(iVar1 + 0x46) = *(byte *)(iVar1 + 0x46) & 0x80;
  return 1;
}


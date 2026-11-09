/* X1HNEND.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_CB28 ((s32 (*)())0x0600CB28)
#define s1st_CCD4 ((s32 (*)())0x0600CCD4)
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define s1st_E5EC ((s32 (*)())0x0600E5EC)
#define x006_light_get ((s32 (*)())0x06043E5C)
#define f_0605E134 ((s32 (*)())0x0605E134)
#define f_060608B8 ((s32 (*)())FN(0x060608B8))
undefined4 f_0605E06C(void);
void f_0605EEA8(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  
  s1st_E5EC(0,8,0x13f,0xe7,0x2800,0xa0,0x78);
  s1st_CCD4(0,8,0x13f,0xe7);
  s1st_CB28(5,0xc);
  s1st_CB28(1,0xc);
  x002_flag_set(0x13f);
  s1st_DEC0(0x10);
  x002_flag_clear(0x13f);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    f_060608B8();
    iVar1 = x006_light_get();
    (*(volatile u32 *)0x06062EB0) = iVar1;
    *(word *)(iVar1 + 0x1c) = 0x100;
    *(undefined2 *)(iVar1 + 0x1e) = 0xff80;
  }
  else {
    f_0605E134();
  }
  return 0;
}

ORIG(0x0605EEA8) void f_0605EEA8(void)
{
  int iVar1;
  
  x002_flag_set(0x13c);
  iVar1 = x022_actor_get(0x40);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(0x41);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(0x20);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(7);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(0x3e);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(0x3d);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  return;
}


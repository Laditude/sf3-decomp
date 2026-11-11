/* X1BTLP03.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define f_0605F8B0 ((s32 (*)())FN(0x0605F8B0))
#define f_06060630 ((s32 (*)())FN(0x06060630))
#define f_06060970 ((s32 (*)())FN(0x06060970))
#define f_06060CD4 ((s32 (*)())FN(0x06060CD4))
undefined4 f_0605E854(void);
void f_0605FBB0(void);
undefined4 f_06060F98(short param_1);

ORIG(0x0605E854) undefined4 f_0605E854(void)
{
  int iVar1;
  
  s1st_DEC0(0x100000);
  iVar1 = f_0605F8B0(0x2000);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x006_light_tint(-4,-5,-4);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  f_06060630(0x26,0x34,6,0x34,7,2);
  f_06060CD4(0x26,0x34,6,0x34,7,2);
  f_06060970(0x26,0x34,6,0x34,7,2);
  f_06060630(0x28,0x36,8,0x36,3,2);
  f_06060CD4(0x28,0x36,8,0x36,3,2);
  f_06060970(0x28,0x36,8,0x36,3,2);
  f_06060630(0x26,0x38,6,0x38,7,2);
  f_06060CD4(0x26,0x38,6,0x38,7,2);
  f_06060970(0x26,0x38,6,0x38,7,2);
  x006_invalidate_stream();
  x006_rebuild_blocks();
  return 0;
}

ORIG(0x0605FBB0) void f_0605FBB0(void)
{
  if ((*(volatile s8 *)0x060FFC13) == '\0') {
    s1st_dma_copy(0x25e20000,0x6064f70,0x9f7);
  }
  return;
}

ORIG(0x06060F98) undefined4 f_06060F98(short param_1)
{
  word wVar1;
  int iVar2;
  int a0;
  
  a0 = (int)param_1;
  switch(a0) {
  case 0x81:
  case 0x82:
    wVar1 = 0x80;
    goto LAB_06060fd2;
  case 0x83:
    wVar1 = 0x81;
LAB_06060fd2:
    iVar2 = x002_get_unit_record((int)(short)wVar1);
    if (*(short *)(iVar2 + 0x82) < 1) {
      x012_unit_set_ai_mode(a0,2);
    }
    break;
  case 0x84:
    iVar2 = x002_get_unit_record(0x82);
    if (*(short *)(iVar2 + 0x82) < 1) {
      x012_unit_set_ai_mode(a0,2);
      iVar2 = x002_get_unit_record(0x80);
      if (*(short *)(iVar2 + 0x82) < 1) {
        x012_unit_set_ai_mode(a0,0xf);
      }
    }
    break;
  case 0x85:
    iVar2 = x002_get_unit_record(0x83);
    if (*(short *)(iVar2 + 0x82) < 1) {
      x012_unit_set_ai_mode(a0,2);
      iVar2 = x002_get_unit_record(0x81);
      if (*(short *)(iVar2 + 0x82) < 1) {
        x012_unit_set_ai_mode(a0,0xf);
      }
    }
  }
  return 0;
}


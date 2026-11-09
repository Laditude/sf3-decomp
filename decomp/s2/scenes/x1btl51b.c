/* X1BTL51B.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605EFB0 ((s32 (*)())FN(0x0605EFB0))
#define f_0605F030 ((s32 (*)())FN(0x0605F030))
#define f_0605F578 ((s32 (*)())FN(0x0605F578))
#define f_0605F674 ((s32 (*)())FN(0x0605F674))
#define f_0605FBCC ((s32 (*)())FN(0x0605FBCC))
undefined4 f_0605E1B8(void);
void f_0605E5A0(void);

ORIG(0x0605E1B8) undefined4 f_0605E1B8(void)
{
  (*(volatile u8 *)0x060B8E54) = 0x31;
  (*(volatile u8 *)0x060B8E94) = 0x31;
  (*(volatile u8 *)0x060B8AD6) = 0x12;
  (*(volatile u8 *)0x060B8B16) = 0x12;
  (*(volatile u8 *)0x060B8DCB) = 0x13;
  (*(volatile u8 *)0x060B8DCA) = 0x13;
  (*(volatile u8 *)0x060B8C08) = 0x14;
  (*(volatile u8 *)0x060B8C48) = 0x14;
  s1st_sound_cmd(0x22c);
  return 0;
}

ORIG(0x0605E5A0) void f_0605E5A0(void)
{
  undefined4 pipe_r0;
  
  (*(char *volatile *)0x06061CA8) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x06061CA8) & 2U) == 0) || (((int)*(*(char *volatile *)0x06061CA8) & 0x80U) != 0)) {
    (*(volatile u32 *)0x060619C8) = 0x29210c;
    (*(volatile u16 *)0x060618A0) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x060619C8) = 0x60a000c;
    (*(volatile u16 *)0x060618A0) = (*(volatile s16 *)0x060A0008);
  }
  f_0605EFB0();
  f_0605F030(0x606097c);
  f_0605F674();
  f_0605FBCC();
  f_0605F578(0x189,0xc0000);
  pipe_r0 = ((s32 (*)())x006_set_hooks)(0x60609ec);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E06C(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  int iVar2;
  dword a2;

  dword a2_00;


  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x012_unit_path_to_partial(0x14,0x40000,0x20000);
  x012_e36(0x14,2);
  a2_00 = 0x7400000;
  a2 = a2_00;
  x012_AI(0x14,0x2900000,0x7400000);
  x012_unit_slot_flags(0x14);
  iVar2 = 1;
  x012_e36(0x14,1);
  iVar1 = x012_unit_path_to(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x012_unit_path_to(0x14);
  iVar2 = 0x4000;
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x012_unit_slot_param(0x14, 0x4000);
  x012_cost_fill(10);
  iVar1 = x012_unit_path_to(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x012_e36(0x14,2);
  x012_AI(0x14,0x2700000,0x7400000);
  x012_unit_slot_flags(0x14);
  iVar1 = 1;
  x012_e36(0x14,1);
  x012_cost_fill(1);
  iVar1 = x012_unit_path_to(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x012_path_dirs(0x14,0x6060720);
  iVar1 = 2;
  x012_e36(0x14,2);
  x012_cost_fill(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}


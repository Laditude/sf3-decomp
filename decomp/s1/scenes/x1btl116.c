/* X1BTL116.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605E9B8 ((s32 (*)())0x0605E9B8)
#define f_0605FD5C ((s32 (*)())0x0605FD5C)
#define f_0605FDD4 ((s32 (*)())0x0605FDD4)
#define f_0605FEF4 ((s32 (*)())0x0605FEF4)
undefined4 f_0605E4B0(void);
undefined4 f_0605E64C(void);
undefined4 f_0605EEB8(short param_1);

ORIG(0x0605E4B0) undefined4 f_0605E4B0(void)
{
  u32 pipe_frame[11];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0xA)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = 3;
  (*(undefined2 *)((u8 *)pipe_frame + 0xE)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = 0xffff;
  x007_map_reset();
  iVar1 = x002_flag_test(0x48e);
  if (iVar1 == 0) {
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x012_battle_deploy();
    ((s32 (*)())f_0605E9B8)();
    x002_flag_set(0x48e);
  }
  else {
    iVar1 = x002_flag_test(0x48f);
    if (iVar1 == 0) {
      f_0605FD5C(0x73,0x606035c);
      f_0605FD5C(0x72,0x6060338);
      f_0605FD5C(0x75,0x606035c);
      f_0605FD5C(0x74,0x6060338);
      f_0605FDD4(0x73);
      f_0605FDD4(0x72);
      f_0605FDD4(0x75);
      f_0605FDD4(0x74);
    }
  }
  (*(code *)0x2431250)(0x153,0);
  x002_scene_load_files(1);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  s1st_hook_reset();
  s1st_task_off();
  s1st_callbacks_reset();
  x002_scene_load_files(2);
  iVar1 = x002_flag_test(0x131);
  if (iVar1 != 0) {
    x002_scene_load_files(0xc);
  }
  s1st_dsp_release();
  s1st_load_wait();
  return 0;
}

ORIG(0x0605E64C) undefined4 f_0605E64C(void)
{
  int iVar1;
  
  s1st_debug_print(0x605e63c,0,10);
  s1st_debug_print_dec
            ((int)*(short *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c),0,0xb);
  iVar1 = f_0605FEF4();
  if (iVar1 != 0) {
    iVar1 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar1 + 0x99) = 0;
  }
  return 0;
}

ORIG(0x0605EEB8) undefined4 f_0605EEB8(short param_1)
{
  int iVar1;
  
  iVar1 = (int)param_1;
  if (iVar1 < 0x8e) {
    if (iVar1 < 0x86) {
      return 0;
    }
    iVar1 = x002_get_unit_record(iVar1);
    if ((ushort)(*(byte *)(iVar1 + 0x98) - 1) < 4) {
      return 0;
    }
    iVar1 = x012_AI(0,0,0,0,0);
    if ((iVar1 == 1) || (iVar1 = x012_AI(1,0,0,0,0), iVar1 == 1)) {
      return 1;
    }
  }
  return 0;
}


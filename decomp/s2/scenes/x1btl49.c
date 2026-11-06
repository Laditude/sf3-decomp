/* X1BTL49.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E5C8(undefined4 param_1,undefined4 param_2,int param_3,int param_4,int param_5);

ORIG(0x0605E5C8) int f_0605E5C8(undefined4 param_1,undefined4 param_2,int param_3,int param_4,int param_5)
{
  int iVar1;
  dword a1;
  int in_pr;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  a1 = 0x60609f8;
  x012_path_dirs(0x14,0x60609f8,param_3,param_4,in_pr,param_5);
  s1st_sound_cmd(0x20c);
  x012_cost_fill(10,a1,param_3,param_4,in_pr,param_5);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_E590 ((s32 (*)())0x0600E590)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x006_texanim_pause ((s32 (*)())0x06043DE4)
#define f_0605E06C ((s32 (*)())0x0605E06C)
#define f_0605E1A0 ((s32 (*)())0x0605E1A0)
#define f_0605F4E4 ((s32 (*)())0x0605F4E4)
undefined4 f_0605E078(void);

ORIG(0x0605E078) undefined4 f_0605E078(void)
{
  int iVar1;
  undefined1 uVar2;
  
  iVar1 = x002_flag_test(0x844);
  if (iVar1 == 0) {
    x006_light_tint(-7,-7,-3);
    x002_flag_set(0x111);
    s1st_wait_frames(1);
    x002_flag_clear(0x111);
  }
  else {
    (*(volatile u16 *)0x060FFDA0) = 0x2024;
    f_0605E06C(0);
    s1st_E590(0x42);
    s1st_set_sys_byte(-7,0);
    s1st_set_sys_byte(5,0xf);
    x003_cursor_colour(0);
    x006_texanim_pause(0x1b,1);
  }
  iVar1 = x002_flag_test(0x852);
  uVar2 = 0;
  if (iVar1 == 0) {
    iVar1 = f_0605F4E4(0x90);
  }
  else {
    (*(volatile u8 *)0x060B6F2F) = 0;
    (*(volatile u8 *)0x060B8797) = 0x3b;
    iVar1 = f_0605F4E4(8);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F4E4(0x8f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F4E4(0x90);
    uVar2 = 3;
  }
  *(undefined1 *)(iVar1 + 0x5c) = uVar2;
  iVar1 = f_0605F4E4(0x91);
  *(undefined1 *)(iVar1 + 0x5c) = uVar2;
  iVar1 = x002_flag_test(0x844);
  if (iVar1 == 0) {
    f_0605E1A0();
  }
  else {
    s1st_sound_cmd(0x20);
  }
  return 0;
}


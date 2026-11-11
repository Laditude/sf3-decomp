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
  x012_path_dirs(0x14,0x60609f8,param_3,param_4);
  s1st_sound_cmd(0x20c);
  x012_cost_fill(10,a1,param_3,param_4);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_E590 ((s32 (*)())FN1ST(0x0600E590))
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x006_texanim_pause ((s32 (*)())0x06043DE4)
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
#define f_0605E1A0 ((s32 (*)())FN(0x0605E1A0))
#define f_0605F4E4 ((s32 (*)())FN(0x0605F4E4))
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070474 ((s32 (*)())0x06070474)
#undef f_0605E1A0
void f_0605E1A0(void);

ORIG(0x0605E1A0) void f_0605E1A0(void)
{
  /* funcdiff: --stub 06070000=0,06070030=0,06070060=0,06070294=0x060E0000,0607027C=0,06070150=0x060E0000,060701E0=0,060701B0=0,0607018C=0,06070198=0,06070210=0,060700E4=0,060701BC=0,06070474=0,06070264=0,060702A0=0,060701F8=0,0607024C=0,060701A4=0,06070168=0,0605F4E4=0x060E0000,06014090=0,0602A330=0,0602A33C=0 --nargs 06014090=0,0602A330=0,0602A33C=0,06070000=1,06070030=2,06070060=1,06070294=0,0607027C=4,06070150=1,060701E0=2,060701B0=2,0607018C=3,06070198=1,06070210=2,060700E4=2,060701BC=1,06070474=2,06070264=2,060702A0=4,060701F8=2,0607024C=2,060701A4=3,06070168=2,0605F4E4=1 */  /* cutscene engine calls (the exports after the cutscene begin) stubbed with their real argument counts; actor_get and camera_obj answer a scratch address; the cutscene begin/end and the fade wait are stubbed so the grid runs to the end instead of stopping in their waits */
  u32 pipe_frame[3];   /* the stack locals at Ghidra's offsets */
  s16 *list = (s16 *)pipe_frame;
  s16 *cam;
  u16 *obj;
  int iVar2;

  list[0] = 0x15;
  list[1] = 1;
  list[2] = -1;
  x002_cutscene_begin();
  s1st_sound_cmd(0x2a);
  x012_range_from_cost((int)list,0x250000);
  x012_battle_deploy(0x6060998);
  iVar2 = x012_occ_build();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x012_ai_return_home_ex(0x2900000,0xff380000,0x1500000,0);
  cam = (*(s16 *volatile *)0x0603CA80);
  cam[1] = 0;
  obj = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  cam[1] = 0x71c7;
  *obj = *cam;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x012_unit_path_to(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x15);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_0605F4E4(8);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e);
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_cost_fill(0x18);
  iVar2 = x012_unit_path_to(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2700000,0x1900000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_cost_fill(8);
  x012_unit_slot_param(0x3d, 0x4000);
  iVar2 = x012_unit_path_to(0x15);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x012_e36(0x15,2);
  x012_AI(0x15,0x2b00000,0x1900000);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15,1);
  x012_cost_fill(8);
  x012_unit_slot_param(0x15, -0x4000);
  x012_unit_slot_param(0x14, -0x8000);
  (*(volatile u32 *)0x06023B04) = 0x9a0;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  x012_unit_slot_param(0x15, -0x2000);
  x012_cost_fill(0x18);
  x012_unit_slot_param(0x15, -0x6000);
  x012_cost_fill(0x18);
  x012_unit_slot_param(0x15, -0x2000);
  x012_cost_fill(0x18);
  x012_unit_slot_param(0x15, 0x0);
  x012_cost_fill(0x10);
  FUN_06070474(0x15, 0x0);
  x012_cost_fill(0x18);
  x012_e19(0x15,0x80);
  x012_unit_slot_param(0x14, 0x0);
  x012_unit_slot_param(0x3d, 0x0);
  x012_ai_follow_order(0x20000,0x10000);
  x012_ai_return_home_ex(0x2900000,0xff380000,0x1d00000,1);
  x012_occ_get(0x80000,0xc0000, 0x40, 0x0);
  x012_cost_fill(0x30);
  x012_e19(0x3d,0x80);
  x012_ai_return_home_ex(0x2900000,0xff380000,0x1700000,1);
  x012_occ_get(0xfff80000,0xfff40000, 0x30, 0x0);
  x012_cost_fill(0x30);
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15);
  x012_e19(0x15,0x80);
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  x012_e36(0x14,3);
  x012_e36(0x15,3);
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(0x18);
  iVar2 = x012_occ_build();
  *(undefined1 *)(iVar2 + 0x5d) = 3;
  x012_ai_strategy_magic(0x14,1);
  x012_e36(0x15,2);
  x012_AI(0x15,0x2900000,0x1b00000);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15,1);
  x012_ai_strategy_item(0x15,0x10000000,0x10000000);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2900000,0x1b00000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  x012_e36(0x14,2);
  x012_AI(0x14,0x2900000,0x2500000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  x012_path_dirs(0x14,0x606096c);
  x012_e36(0x14,2);
  x012_AI(0x14,0x2d00000,0x2500000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  iVar2 = x012_unit_path_to(0x14);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  s1st_sound_cmd(0xf0);
  x002_flag_set(0x11a);
  x002_flag_set(0x844);
  return;
}


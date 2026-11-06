/* X1STAMP.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_E590 ((s32 (*)())0x0600E590)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E06C ((s32 (*)())0x0605E06C)
#define f_0605E078 ((s32 (*)())0x0605E078)
#define f_0605EBE0 ((s32 (*)())0x0605EBE0)
#define f_0605F3E0 ((s32 (*)())0x0605F3E0)
#define f_06060854 ((s32 (*)())0x06060854)
#define f_060608EC ((s32 (*)())0x060608EC)
#define f_06060964 ((s32 (*)())0x06060964)
#define f_06060A1C ((s32 (*)())0x06060A1C)
void f_0605E084(void);
void f_0605E0F4(void);
void f_0605E204(void);
void f_0605E314(void);
void f_0605E5AC(void);
void f_0605E670(void);
void f_0605E748(void);
void f_0605E7B8(void);
void f_0605E898(void);
void f_0605E978(void);
void f_0605EA20(void);
undefined4 f_0605EAD4(void);
void f_0605F1D0(int param_1,undefined4 param_2,undefined2 param_3);
void f_0605F234(void);

ORIG(0x0605E084) void f_0605E084(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0x14);
  (*(volatile u32 *)0x06023B04) = 0x9a9;
  x022_say(0x41,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x9ab;
  }
  x022_say(0x41,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0F4) void f_0605E0F4(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060A1C(0xac,0x10000000,0x10000000);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2900000,0x4100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,-0x4000);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xfffb0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  x022_actor_run_script(0x14,0x6061c30);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E204) void f_0605E204(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06060A1C(0xa8,0x10000000,0x10000000);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3700000,0x4100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0x4000);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xfffb0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  x022_actor_run_script(0x14,0x6061c30);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E314) void f_0605E314(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4700000,0x3700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xfffb0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  x022_actor_run_script(0x14,0x6061c30);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5AC) void f_0605E5AC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_060608EC(0xa2,0x6063158);
  f_06060964(0xa2);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4100000,0x4f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E670) void f_0605E670(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  f_060608EC(0xa6,0x60631b8);
  f_060608EC(0xa7,0x6063158);
  f_06060964(0xa6);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4100000,0x2f20000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E748) void f_0605E748(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x022_actor_get(0x14);
  iVar2 = x002_flag_test(0x2ff);
  if (((iVar2 == 0) && (*(int *)(iVar1 + 0xc) + 0xfcefffffU < 0x5fffff)) &&
     (*(int *)(iVar1 + 0x14) + 0xfb2fffffU < 0x5fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x10;
    (*(volatile u32 *)0x060620FC) = 0;
    s1st_task_remove(0x605e748);
  }
  return;
}

ORIG(0x0605E7B8) void f_0605E7B8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_set_speed(0x43,0x40000,0x20000);
  x022_actor_set_speed(0x44,0x40000,0x20000);
  x022_actor_set_speed(0x45,0x40000,0x20000);
  x022_actor_run_script(0x43,0x6061c70);
  x022_actor_run_script(0x44,0x6061c70);
  x022_actor_run_script(0x45,0x6061c70);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x3300000,0x5f00000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x2d00000,0x5900000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x3700000,0x4500000);
  x002_flag_set(0x2ff);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E898) void f_0605E898(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_set_speed(0x43,0x40000,0x20000);
  x022_actor_set_speed(0x44,0x40000,0x20000);
  x022_actor_set_speed(0x45,0x40000,0x20000);
  x022_actor_run_script(0x43,0x6061cdc);
  x022_actor_run_script(0x44,0x6061cdc);
  x022_actor_run_script(0x45,0x6061cdc);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x3300000,0x4f00000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x3300000,0x5100000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x3500000,0x4f00000);
  x002_flag_set(0x2fe);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E978) void f_0605E978(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2fe);
  if (iVar1 == 1) {
    iVar1 = x022_actor_get(0x43);
    if ((((int)0xfffaffff < *(int *)(iVar1 + 0x10)) &&
        (iVar1 = x022_actor_get(0x44), (int)0xfffaffff < *(int *)(iVar1 + 0x10))) &&
       (iVar1 = x022_actor_get(0x45), (int)0xfffaffff < *(int *)(iVar1 + 0x10))) {
      x002_flag_clear(0x2ff);
      x002_flag_clear(0x2fe);
      x022_actor_run_script(0x43,0x6061d84);
      x022_actor_run_script(0x44,0x6061d84);
      x022_actor_run_script(0x45,0x6061d84);
      iVar1 = x022_actor_get(0x43);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) & 0xbf;
      iVar1 = x022_actor_get(0x44);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) & 0xbf;
      iVar1 = x022_actor_get(0x45);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) & 0xbf;
    }
  }
  return;
}

ORIG(0x0605EA20) void f_0605EA20(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2ff);
  if (iVar1 == 1) {
    iVar1 = x022_actor_get(0x43);
    if (*(int *)(iVar1 + 0x10) < (int)0xff380001) {
      x022_actor_run_script(0x43,0x6061d3c);
      x022_actor_run_script(0x44,0x6061d3c);
      x022_actor_run_script(0x45,0x6061d3c);
      iVar1 = x022_actor_get(0x43);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      iVar1 = x022_actor_get(0x43);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      iVar1 = x022_actor_get(0x44);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      iVar1 = x022_actor_get(0x44);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      iVar1 = x022_actor_get(0x45);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      iVar1 = x022_actor_get(0x45);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    }
  }
  return;
}

ORIG(0x0605EAD4) undefined4 f_0605EAD4(void)
{
  int iVar1;
  
  iVar1 = f_06060854(0xe3);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_06060854(0xe2);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x002_cutscene_begin();
  s1st_debug_print(0x605eacc,0,9);
  iVar1 = x022_actor_get(0x43);
  s1st_debug_print_hex(*(int *)(iVar1 + 0x18),0,10);
  s1st_task_add(0x605e748,0x100);
  x002_cutscene_end();
  (*(volatile u16 *)0x060FFDA0) = 0x2024;
  f_0605E06C(0);
  s1st_E590(0x42);
  s1st_set_sys_byte(-7,0);
  s1st_set_sys_byte(5,0xf);
  x003_cursor_colour(0);
  f_0605F3E0(4,4,4);
  iVar1 = x002_flag_test(0x873);
  if (iVar1 == 0) {
    f_06060A1C(0x400e,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    f_0605EBE0();
  }
  return 0;
}

ORIG(0x0605F1D0) void f_0605F1D0(int param_1,undefined4 param_2,undefined2 param_3)
{
  int iVar1;
  undefined2 *puVar2;
  
  f_0605E078(0x25e59c00);
  s1st_E590(0x52);
  f_0605E06C(0x10);
  s1st_set_sys_byte(5,(u8)(param_1));
  x003_cursor_colour(1);
  puVar2 = (undefined2 *)0x25f00600;
  iVar1 = 0;
  do {
    *puVar2 = param_3;
    iVar1 = iVar1 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar1 < 0xf0);
  return;
}

ORIG(0x0605F234) void f_0605F234(void)
{
  (*(volatile u16 *)0x060FFDA0) = 0x2024;
  f_0605E06C(0);
  s1st_E590(0x42);
  s1st_set_sys_byte(-7,0);
  s1st_set_sys_byte(5,0);
  x003_cursor_colour(0);
  return;
}


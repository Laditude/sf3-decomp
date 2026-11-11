/* X1MAYA2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define x022_scene_files_12 ((s32 (*)())0x06070054)
#define f_0605FC98 ((s32 (*)())FN(0x0605FC98))
#define f_06060BD0 ((s32 (*)())FN(0x06060BD0))
#define f_0606140C ((s32 (*)())FN(0x0606140C))
#define f_06062EF0 ((s32 (*)())FN(0x06062EF0))
#define f_0606308C ((s32 (*)())FN(0x0606308C))
#define f_060630E8 ((s32 (*)())FN(0x060630E8))
#define f_06063124 ((s32 (*)())FN(0x06063124))
#define f_0606319C ((s32 (*)())FN(0x0606319C))
#define f_060631D4 ((s32 (*)())FN(0x060631D4))
#define f_0606321C ((s32 (*)())FN(0x0606321C))
void f_0605EA9C(void);
void f_0605F448(void);
void f_0605F53C(void);
void f_0605F630(void);
void f_0605F744(void);
void f_0605F7D4(void);
undefined4 f_0605FAF0(void);
void f_0605FD34(int param_1);
void f_0605FEC0(void);
void f_0606147C(int param_1,int param_2);
void f_060615C0(void);
void f_06061614(void);
void f_06061644(short param_1,ushort param_2,ushort param_3,ushort param_4);
void f_06061690(short param_1);
void f_060616FC(short param_1);
void f_06061768(short param_1);
void f_060617D8(short param_1,short param_2,short param_3,short param_4,short param_5,short param_6);

ORIG(0x0605EA9C) void f_0605EA9C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0x10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06063124(0xd0,0x60649ec);
  f_0606319C(0xd0);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x700000,0x2b00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F448) void f_0605F448(void)
{
  int iVar1;
  
  s1st_task_remove(FN(0x0605FDD0));
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0x11);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  f_06063124(0xd1,0x60649ec);
  f_0606319C(0xd1);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2500000,0x600000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x11;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F53C) void f_0605F53C(void)
{
  int iVar1;
  
  s1st_task_remove(FN(0x0605FDD0));
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0x12);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  f_06063124(0xd2,0x60649ec);
  f_0606319C(0xd2);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1f00000,0x600000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x12;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F630) void f_0605F630(void)
{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x96b;
  x022_actor_turn_toward(0x42,7);
  x022_wait(10);
  x022_say(0x42,0x80);
  x022_wait(10);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camera_move(0x3300000,0xfed40000,0x1900000,1);
  x022_camera_yaw_to(0x2d0000,0x28);
  x022_camera_wait();
  x022_wait(0x1e);
  iVar1 = x022_actor_get(7);
  uVar3 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = x022_actor_get(7);
  uVar2 = *(undefined4 *)(iVar1 + 0x10);
  iVar1 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)uVar2 >> 0x10) << 0x10,
                   (int)(short)((uint)uVar3 >> 0x10) << 0x10,1);
  x022_camera_yaw_to(0xffd30000,0x28);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_say(0x42,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F744) void f_0605F744(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x96e;
  x022_actor_turn_toward(0x44,7);
  x022_wait(10);
  x022_say(0x44,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
  }
  x022_say(0x44,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F7D4) void f_0605F7D4(void)
{
  int iVar1;
  undefined4 uVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_yaw_to(0xa00000,0x50);
  s1st_sound_cmd(0x209);
  x022_wait(5);
  s1st_sound_cmd(0x20b);
  iVar1 = f_0606308C(0x6f);
  uVar2 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = f_0606308C(0x6f);
  f_060631D4(0x6f,((short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) + 0x70) * 0x10000,
             (int)(short)((uint)uVar2 >> 0x10) << 0x10);
  f_0606321C(0x6f);
  (*(volatile u32 *)0x06023B04) = 0x974;
  x022_camera_follow(0x47,1);
  x022_camera_wait();
  x022_actor_turn_toward(0x47,7);
  x022_wait(10);
  x022_actor_boing(0x47,3);
  x022_wait(10);
  s1st_sound_cmd(0x218);
  x022_actor_hop(0x47,2);
  x022_actor_turn_toward(7,0x47);
  x022_wait(5);
  x022_say(0x47,0x80);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3300000,0x2300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,-0x8000);
  x022_actor_set_speed(0x47,0x100000,0x80000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3300000,0x2100000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_speed(0x47,0x20000,0x10000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3500000,0x2100000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_wait(10);
  x022_actor_turn_toward(0x47,7);
  x022_wait(10);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x47,2);
  x022_wait(10);
  x022_actor_boing(0x47,3);
  x022_wait(10);
  x022_actor_set_speed(0x47,0x20000,0x10000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3700000,0x2100000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_boing(0x47,2);
  x022_wait(10);
  iVar1 = x022_actor_get(0x47);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_walk_to(0x47,0x2f00000,0x2100000);
  f_060630E8(0x6f,0x20000,0x10000);
  iVar1 = f_0606308C(0x6f);
  uVar2 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = f_0606308C(0x6f);
  f_060631D4(0x6f,((short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) + -0x70) * 0x10000,
             (int)(short)((uint)uVar2 >> 0x10) << 0x10);
  f_0606321C(0x6f);
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x47);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_turn_toward(0x47,7);
  x022_wait(10);
  x022_actor_turn_toward(7,0x47);
  x022_actor_boing(0x47,3);
  x022_wait(10);
  x022_actor_set_speed(0x47,0x80000,0x40000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x2900000,0x2500000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_turn_to(0x47,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FAF0) undefined4 f_0605FAF0(void)
{
  int iVar1;
  
  x002_flag_clear(0x12f);
  x002_flag_set(0x201);
  s1st_sound_cmd(0x293);
  x002_cutscene_begin();
  f_0605FC98();
  iVar1 = f_0606308C(0x6f);
  *(dword *)(iVar1 + 0x18) = 0x200000;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0x10) {
    x002_flag_clear(0x201);
    f_060617D8(0x21,0x24,1,0x24,8,9);
  }
  if ((ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 0x11U) < 2) {
    x002_flag_clear(0x201);
  }
  s1st_task_add(FN(0x0605FDD0),0x100);
  x002_cutscene_end();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xe) {
    s1st_sound_cmd(0x2a);
    s1st_wait_frames(5);
    f_060615C0();
    f_06062EF0(0,0xe9,2,8);
    f_06062EF0(1,0xe9,4,4);
    iVar1 = (*(volatile u32 *)0x06065FD8);
    if ((*(volatile s32 *)0x06065FD8) < 0) {
      iVar1 = (*(volatile u32 *)0x06065FD8) + 7;
    }
    f_06062EF0(1,0xe9,6,iVar1 >> 3 & 0xffff);
    f_06062EF0(0,0x11b,2,8);
    f_06062EF0(1,0x11b,4,4);
    iVar1 = (*(volatile u32 *)0x06065FD8);
    if ((*(volatile s32 *)0x06065FD8) < 0) {
      iVar1 = (*(volatile u32 *)0x06065FD8) + 7;
    }
    f_06062EF0(1,0x11b,6,(iVar1 >> 3) + 1U & 0xffff);
    s1st_task_add(FN(0x06061614),0);
    x006_light_tint(-8,-6,-2);
    f_0606140C(0xfffffff0,0xfffffff9,0xfffffffe);
    f_0605FEC0();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xf) {
    f_06060BD0();
  }
  return 0;
}

ORIG(0x0605FD34) void f_0605FD34(int param_1)
{
  int iVar1;
  
  *(dword *)(&(*(volatile u8 *)0x06066900) + param_1 * 0x20) = 0xffb00000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  for (iVar1 = *(int *)(&(*(volatile u8 *)0x06066900) + param_1 * 0x20); (int)0xff380000 < iVar1;
      iVar1 = *(int *)(&(*(volatile u8 *)0x06066900) + iVar1)) {
    iVar1 = param_1 * 0x20;
    *(dword *)(&(*(volatile u8 *)0x06066900) + iVar1) = *(int *)(&(*(volatile u8 *)0x06066900) + iVar1) - 0x60000;
    x022_wait(1);
  }
  *(dword *)(&(*(volatile u8 *)0x06066900) + param_1 * 0x20) = 0xfed40000;
  return;
}

ORIG(0x0605FEC0) void f_0605FEC0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6064fb0,0x230000);
  s1st_load_wait();
  x022_cutscene_start(0x6064f08);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camera_move(0x1d00000,0xffe00000,0x2900000,0);
  iVar1 = x022_actor_get(0x37);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_0606308C(0x6e);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_0606308C(0xe9);
  *(undefined1 *)(iVar1 + 0x5c) = 3;
  iVar1 = f_0606308C(0x11b);
  *(undefined1 *)(iVar1 + 0x5c) = 3;
  (*(volatile u32 *)0x06023B04) = 0x979;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x14);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x28,1);
  x022_actor_boing(0x2b,1);
  x022_wait(0x14);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_balloon(0x28,7);
  x022_wait(0x1e);
  x022_actor_run_script_arg(0x28,0x4000,0x60649d4);
  x022_wait(10);
  x022_actor_run_script_arg(0x28,-0x8000,0x60649d4);
  x022_wait(4);
  x022_actor_run_script_arg(0x28,-0x4000,0x60649d4);
  x022_wait(10);
  x022_actor_run_script_arg(0x28,-0x8000,0x60649d4);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x28,0,0x60649d4);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_rotate(0x230000,0,0x46,0);
  x022_camera_move(0x1900000,0xffc00000,0x3500000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_actor_boing(7,2);
  x022_actor_boing(0x20,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x2b,2);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_actor_run_script_arg(0x20,0,0x60649d4);
  x022_actor_run_script_arg(0x1f,0,0x60649d4);
  x022_actor_run_script_arg(0x2b,0,0x60649d4);
  x022_actor_run_script_arg(0x3d,0,0x60649d4);
  x022_wait(0x14);
  f_0606147C(0xb,3);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_run_script_tgt(0x1f,0x10007,0x60649c0);
  x022_wait(0x1e);
  x022_actor_turn_to(7,0);
  x022_actor_run_script_arg(0x1f,0,0x60649d4);
  x022_wait(0x14);
  x022_camera_rotate(0xffce0000,0,0x50,0);
  x022_wait(0x14);
  x022_camera_move(0x1d00000,0,0x2900000,1);
  x022_camera_wait();
  x022_wait(0x28);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_run_script_tgt(0x1f,0x10007,0x60649c0);
  x022_actor_run_script_tgt(0x28,0x1002b,0x60649c0);
  x022_actor_run_script_tgt(0x2b,0x10028,0x60649c0);
  x022_wait(0x1e);
  x022_actor_turn_to(7,0);
  x022_actor_run_script_arg(0x1f,0,0x60649d4);
  x022_actor_run_script_arg(0x28,0,0x60649d4);
  x022_actor_run_script_arg(0x2b,0,0x60649d4);
  x022_wait(0x3c);
  x022_actor_boing(0x20,3);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_wait(10);
  f_06061690(0);
  f_06061690(1);
  x022_actor_balloon(0x28,7);
  x022_actor_balloon(0x2b,7);
  x022_wait(0x1e);
  x022_actor_run_script_tgt(0x28,0x1002b,0x60649c0);
  x022_actor_run_script_tgt(0x2b,0x10028,0x60649c0);
  x022_wait(0x14);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x28,0,0x60649d4);
  x022_actor_run_script_arg(0x2b,0,0x60649d4);
  x022_wait(10);
  f_060616FC(0);
  x022_wait(0x1e);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_run_script_tgt(0x1f,0x10007,0x60649c0);
  x022_wait(0x14);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_say_keep(0x1f,0x80);
  x022_wait(10);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    x022_wait(10);
    x022_actor_boing(0x3d,2);
    x022_actor_wait_script(0x3d);
    x022_say(0x3d,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x982;
    x022_wait(10);
    x022_actor_boing(0x3d,2);
    x022_actor_wait_script(0x3d);
    x022_say(0x3d,0x80);
  }
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x983;
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_actor_run_script_arg(0x1f,0,0x60649d4);
  x022_wait(0x14);
  f_06061768(0);
  x022_wait(10);
  f_06063124(0xa0,0x60649ec);
  x022_wait(0x1e);
  iVar1 = x022_actor_get(0x37);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_walk_to(0x37,0x1d00000,0x2f00000);
  x022_actor_wait_move(0x37);
  x022_wait(0x1e);
  x022_actor_run_script_arg(0x37,0x4000,0x60649d4);
  x022_wait(10);
  x022_actor_run_script_arg(0x37,-0x8000,0x60649d4);
  x022_wait(4);
  x022_actor_run_script_arg(0x37,-0x4000,0x60649d4);
  x022_wait(0x14);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0x37,0x10007,0x60649c0);
  x022_wait(0x14);
  x022_actor_boing(0x37,2);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0x37,0x10007,0x60649c0);
  x022_actor_set_speed(0x37,0x40000,0x20000);
  x022_actor_walk_to(0x37,0x1c00000,0x2f00000);
  x022_actor_wait_move(0x37);
  x022_actor_walk_to(0x37,0x1900000,0x2e00000);
  x022_actor_wait_move(0x37);
  x022_actor_walk_to(0x37,0x1700000,0x2b00000);
  x022_actor_wait_move(0x37);
  x022_actor_walk_to(0x37,0x1700000,0x2600000);
  x022_actor_wait_move(0x37);
  x022_wait(0x14);
  x022_say(0x37,0x80);
  x022_actor_turn_to(7,-0x5000);
  x022_actor_run_script_arg(0x20,-0x5000,0x60649d4);
  x022_actor_run_script_arg(0x1f,-0x5000,0x60649d4);
  x022_actor_run_script_arg(0x28,-0x5000,0x60649d4);
  x022_actor_run_script_arg(0x2b,-0x5000,0x60649d4);
  x022_actor_run_script_arg(0x3d,-0x5000,0x60649d4);
  x022_wait(0x14);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_boing(0x37,2);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_wait(0x14);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_wait(10);
  x022_actor_run_script_tgt(0x37,0x10007,0x60649c0);
  x022_actor_walk_to(0x37,0x1b00000,0x2400000);
  x022_actor_wait_move(0x37);
  x022_actor_walk_to(0x37,0x1d00000,0x2400000);
  x022_actor_wait_move(0x37);
  x022_actor_walk_to(0x37,0x2000000,0x2500000);
  x022_actor_wait_move(0x37);
  x022_actor_walk_to(0x37,0x2300000,0x2600000);
  x022_actor_wait_move(0x37);
  x022_wait(0x14);
  x022_say(0x37,0x80);
  x022_actor_turn_to(7,0x7000);
  x022_actor_run_script_arg(0x20,0x7000,0x60649d4);
  x022_actor_run_script_arg(0x1f,0x7000,0x60649d4);
  x022_actor_run_script_arg(0x28,0x7000,0x60649d4);
  x022_actor_run_script_arg(0x2b,0x7000,0x60649d4);
  x022_actor_run_script_arg(0x3d,0x7000,0x60649d4);
  x022_wait(0x14);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actor_boing(0x37,2);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_wait(0x14);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_wait(10);
  x022_actor_run_script_tgt(0x37,0x10007,0x60649c0);
  x022_actor_walk_to(0x37,0x2300000,0x2a00000);
  x022_actor_wait_move(0x37);
  x022_actor_walk_to(0x37,0x2200000,0x2d00000);
  x022_actor_wait_move(0x37);
  x022_actor_walk_to(0x37,0x2000000,0x2e00000);
  x022_actor_wait_move(0x37);
  x022_actor_walk_to(0x37,0x1d00000,0x2f00000);
  x022_actor_wait_move(0x37);
  x022_actor_turn_to(7,0);
  x022_actor_run_script_arg(0x20,0,0x60649d4);
  x022_actor_run_script_arg(0x1f,0,0x60649d4);
  x022_actor_run_script_arg(0x28,0,0x60649d4);
  x022_actor_run_script_arg(0x2b,0,0x60649d4);
  x022_actor_run_script_arg(0x3d,0,0x60649d4);
  x022_wait(10);
  x022_actor_boing(0x37,2);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_run_script_tgt(0x1f,0x10007,0x60649c0);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x37);
  x022_actor_run_script_tgt(0x1f,0x10037,0x60649c0);
  x022_wait(0x14);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_wait(10);
  x022_actor_balloon(0x37,7);
  x022_wait(0x1e);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_set_speed(0x37,0x40000,0x20000);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_actor_run_script_tgt(0x37,0x10007,0x60649c0);
  x022_actor_walk_to(0x37,0x1d00000,0x3000000);
  x022_actor_wait_move(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(0x14);
  x022_actor_boing(0x37,2);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_run_script_tgt(0x20,0x1003d,0x60649c0);
  x022_actor_run_script_tgt(0x1f,0x1003d,0x60649c0);
  x022_actor_run_script_tgt(0x28,0x1003d,0x60649c0);
  x022_actor_run_script_tgt(0x2b,0x1003d,0x60649c0);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_actor_boing(0x20,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x28,2);
  x022_actor_boing(0x2b,2);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x37);
  x022_actor_run_script_tgt(0x20,0x10037,0x60649c0);
  x022_actor_run_script_tgt(0x28,0x10037,0x60649c0);
  x022_actor_run_script_tgt(0x1f,0x10037,0x60649c0);
  x022_actor_run_script_tgt(0x2b,0x10037,0x60649c0);
  x022_actor_run_script_tgt(0x3d,0x10037,0x60649c0);
  x022_wait(0x14);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_run_script_tgt(0x1f,0x10007,0x60649c0);
  x022_wait(0x1e);
  x022_actor_turn_toward(7,0x37);
  x022_actor_run_script_tgt(0x1f,0x10037,0x60649c0);
  x022_wait(0x14);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(0x14);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_e6();
  x022_actor_turn_toward(7,0x3d);
  x022_actor_run_script_tgt(0x3d,0x10007,0x60649c0);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(0x14);
  x022_actor_set_speed(0x20,0x30000,0x10000);
  x022_actor_set_speed(0x1f,0x30000,0x10000);
  x022_actor_set_speed(0x28,0x30000,0x10000);
  x022_actor_set_speed(0x2b,0x30000,0x10000);
  x022_actor_set_speed(0x3d,0x30000,0x10000);
  x022_actor_run_script_tgt(0x20,0x10007,0x60649c0);
  x022_actor_run_script_tgt(0x1f,0x10007,0x60649c0);
  x022_actor_run_script_tgt(0x28,0x10007,0x60649c0);
  x022_actor_run_script_tgt(0x2b,0x10007,0x60649c0);
  x022_actor_run_script_tgt(0x3d,0x10007,0x60649c0);
  x022_wait(0x14);
  x022_actor_walk_to(0x20,0x1d00000,0x2900000);
  x022_actor_walk_to(0x1f,0x1d00000,0x2900000);
  x022_actor_walk_to(0x28,0x1d00000,0x2900000);
  x022_actor_walk_to(0x2b,0x1d00000,0x2900000);
  x022_actor_walk_to(0x3d,0x1d00000,0x2900000);
  x022_wait(10);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_actor_set_pos(0x28,0x10000000,0x10000000);
  x022_actor_set_pos(0x2b,0x10000000,0x10000000);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x37);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_boing(0x37,2);
  x022_actor_wait_script(0x37);
  x022_wait(10);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1500000,0x2900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_boing(0x37,3);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1500000,0x1f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_pos(7,0x10000000,0x10000000);
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_scene_files_12();
  s1st_load_wait();
  x002_flag_set(0x11a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  return;
}

ORIG(0x0606147C) void f_0606147C(int param_1,int param_2)
{
  int iVar1;
  
  s1st_task_remove(FN(0x0605FDD0));
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_prefetch_exit(param_1);
  s1st_sound_cmd(0x230);
  for (iVar1 = *(int *)(&(*(volatile u8 *)0x06066900) + param_2 * 0x20); iVar1 < 1;
      iVar1 = *(int *)(&(*(volatile u8 *)0x06066900) + iVar1)) {
    iVar1 = param_2 * 0x20;
    *(dword *)(&(*(volatile u8 *)0x06066900) + iVar1) = *(int *)(&(*(volatile u8 *)0x06066900) + iVar1) + 0x40000;
    x022_wait(1);
  }
  s1st_sound_cmd(0x209);
  for (iVar1 = *(int *)(&(*(volatile u8 *)0x06066900) + param_2 * 0x20); (int)0xfff5ffff < iVar1;
      iVar1 = *(int *)(&(*(volatile u8 *)0x06066900) + iVar1)) {
    iVar1 = param_2 * 0x20;
    *(dword *)(&(*(volatile u8 *)0x06066900) + iVar1) = *(int *)(&(*(volatile u8 *)0x06066900) + iVar1) - 0x20000;
    x022_wait(1);
  }
  for (iVar1 = *(int *)(&(*(volatile u8 *)0x06066900) + param_2 * 0x20); iVar1 < 1;
      iVar1 = *(int *)(&(*(volatile u8 *)0x06066900) + iVar1)) {
    iVar1 = param_2 * 0x20;
    *(dword *)(&(*(volatile u8 *)0x06066900) + iVar1) = *(int *)(&(*(volatile u8 *)0x06066900) + iVar1) + 0x10000;
    x022_wait(1);
  }
  x022_wait(2);
  s1st_sound_cmd(0x209);
  *(undefined4 *)(&(*(volatile u8 *)0x06066900) + param_2 * 0x20) = 0;
  x022_wait(0x14);
  return;
}

ORIG(0x060615C0) void f_060615C0(void)
{
  int iVar1;
  word *pwVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06065FD8) = s1st_vdp1_slot_alloc(iVar1,8,8,2,0x60b0000,0);
  iVar1 = 0;
  pwVar2 = (word *)0x6065fc0;
  do {
    *pwVar2 = 0x2108;
    iVar1 = iVar1 + 1;
    pwVar2 = pwVar2 + 1;
  } while (iVar1 < 8);
  return;
}

ORIG(0x06061614) void f_06061614(void)
{
  undefined2 uVar1;
  int iVar2;
  undefined2 *puVar3;
  int iVar4;
  
  iVar4 = 0;
  if ((*(volatile u8 *)0x060FFC13) == '\0') {
    puVar3 = (undefined2 *)0x6065fc0;
    do {
      iVar2 = iVar4 * 2;
      iVar4 = iVar4 + 1;
      uVar1 = *puVar3;
      puVar3 = puVar3 + 1;
      *(undefined2 *)((*(volatile u32 *)0x06065FD8) + iVar2) = uVar1;
    } while (iVar4 < 8);
  }
  return;
}

ORIG(0x06061644) void f_06061644(short param_1,ushort param_2,ushort param_3,ushort param_4)
{
  int iVar1;
  ushort uVar2;
  
  uVar2 = param_2 & 0x1f | (param_4 & 0x1f) << 10 | (param_3 & 0x1f) << 5;
  *(ushort *)(param_1 * 8 + 0x6065fc0) = uVar2;
  iVar1 = param_1 * 8;
  *(ushort *)(&(*(volatile u8 *)0x06065FC2) + iVar1) = uVar2;
  *(ushort *)(iVar1 + 0x6065fc4) = uVar2;
  *(ushort *)(iVar1 + 0x6065fc6) = uVar2;
  return;
}

ORIG(0x06061690) void f_06061690(short param_1)
{
  int iVar1;
  int a0;
  int iVar2;
  
  a0 = 0;
  iVar2 = 0;
  do {
    iVar1 = s1st_cos(a0);
    iVar1 = iVar1 * 0x14;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xffff;
    }
    iVar1 = (int)(char)((char)((uint)iVar1 >> 0x10) + '\b');
    f_06061644((int)param_1,iVar1,iVar1,iVar1);
    a0 = (int)(short)((short)a0 + 0x2d8);
    x022_wait(1);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x2d);
  return;
}

ORIG(0x060616FC) void f_060616FC(short param_1)
{
  int iVar1;
  int a0;
  int iVar2;
  
  a0 = 0;
  iVar2 = 0;
  do {
    iVar1 = s1st_cos(a0);
    iVar1 = iVar1 * 0x14;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xffff;
    }
    iVar1 = (int)(char)((char)((uint)iVar1 >> 0x10) + '\b');
    f_06061644((int)param_1,iVar1,iVar1,iVar1);
    a0 = (int)(short)((short)a0 + 0x2d8);
    x022_wait(1);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x17);
  return;
}

ORIG(0x06061768) void f_06061768(short param_1)
{
  int iVar1;
  word wVar2;
  int iVar3;
  
  wVar2 = 0x416c;
  iVar3 = 0;
  do {
    iVar1 = s1st_cos((int)(short)wVar2);
    iVar1 = iVar1 * 0x14;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xffff;
    }
    iVar1 = (int)(char)((char)((uint)iVar1 >> 0x10) + '\b');
    f_06061644((int)param_1,iVar1,iVar1,iVar1);
    wVar2 = wVar2 + 0x2d8;
    x022_wait(1);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x17);
  return;
}

ORIG(0x060617D8) void f_060617D8(short param_1,short param_2,short param_3,short param_4,short param_5,short param_6)
{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  ushort *puVar4;
  undefined1 *puVar5;
  int iVar6;
  int iVar7;
  undefined1 *puVar8;
  
  iVar6 = 0;
  if (0 < param_6) {
    do {
      iVar7 = 0;
      if (0 < param_5) {
        do {
          iVar2 = (0x3f - (short)(param_2 + (short)iVar6)) * 0x40 +
                  (int)(short)(param_1 + (short)iVar7);
          iVar3 = (0x3f - (short)(param_4 + (short)iVar6)) * 0x40 +
                  (int)(short)(param_3 + (short)iVar7);
          puVar4 = (ushort *)(iVar3 * 2 + 0x60b6000);
          puVar8 = (undefined1 *)(iVar2 * 4 + 0x60b2000);
          *puVar4 = *(ushort *)(iVar2 * 2 + 0x60b6000) & 0xff00 | *puVar4 & 0xff;
          iVar2 = 0;
          puVar5 = (undefined1 *)(iVar3 * 4 + 0x60b2000);
          do {
            uVar1 = *puVar8;
            puVar8 = puVar8 + 1;
            iVar2 = iVar2 + 1;
            *puVar5 = uVar1;
            puVar5 = puVar5 + 1;
          } while (iVar2 < 4);
          iVar7 = iVar7 + 1;
        } while (iVar7 < param_5);
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 < param_6);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E1C0 ((s32 (*)())FN(0x0605E1C0))
void f_0605E374(void);

ORIG(0x0605E374) void f_0605E374(void)
{
  s1st_task_remove(FN(0x0605FDD0));
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_task_remove(FN(0x0605FDD0));
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605E1C0();
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2f00000,0x900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,0x4000);
  s1st_sound_cmd(0x230);
  while ((*(volatile s32 *)0x060669E0) < 1) {
    (*(volatile s32 *)0x060669E0) = (*(volatile s32 *)0x060669E0) + 0x40000;
    x022_wait(1);
  }
  s1st_sound_cmd(0x209);
  while (-0xa0001 < (*(volatile s32 *)0x060669E0)) {
    (*(volatile s32 *)0x060669E0) = (*(volatile s32 *)0x060669E0) - 0x20000;
    x022_wait(1);
  }
  while ((*(volatile s32 *)0x060669E0) < 1) {
    (*(volatile s32 *)0x060669E0) = (*(volatile s32 *)0x060669E0) + 0x10000;
    x022_wait(1);
  }
  x022_wait(2);
  s1st_sound_cmd(0x209);
  (*(volatile s32 *)0x060669E0) = 0;
  x022_wait(0x14);
  f_06063124(0x99,0x60649ec);
  f_0606319C(0x99);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3300000,0x900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E53C(void);

ORIG(0x0605E53C) void f_0605E53C(void)
{
  s1st_task_remove(FN(0x0605FDD0));
  (*(volatile u16 *)0x060669CC) = 0;
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  f_0605E1C0();
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2d00000,0x1900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,0x4000);
  s1st_sound_cmd(0x230);
  while ((*(volatile s32 *)0x060669C0) < 1) {
    (*(volatile s32 *)0x060669C0) = (*(volatile s32 *)0x060669C0) + 0x40000;
    x022_wait(1);
  }
  s1st_sound_cmd(0x209);
  while (-0xa0001 < (*(volatile s32 *)0x060669C0)) {
    (*(volatile s32 *)0x060669C0) = (*(volatile s32 *)0x060669C0) - 0x20000;
    x022_wait(1);
  }
  while ((*(volatile s32 *)0x060669C0) < 1) {
    (*(volatile s32 *)0x060669C0) = (*(volatile s32 *)0x060669C0) + 0x10000;
    x022_wait(1);
  }
  x022_wait(2);
  s1st_sound_cmd(0x209);
  (*(volatile s32 *)0x060669C0) = 0;
  x022_wait(0x14);
  f_06063124(0x93,0x60649ec);
  f_0606319C(0x93);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3100000,0x1900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E70C(void);

ORIG(0x0605E70C) void f_0605E70C(void)
{
  s1st_task_remove(FN(0x0605FDD0));
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x022_actor_set_speed(7,0x20000,0x10000);
  f_0605E1C0();
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2700000,0xf00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,-0x8000);
  s1st_sound_cmd(0x230);
  while ((*(volatile s32 *)0x06066A00) < 1) {
    (*(volatile s32 *)0x06066A00) = (*(volatile s32 *)0x06066A00) + 0x40000;
    x022_wait(1);
  }
  s1st_sound_cmd(0x209);
  while (-0xa0001 < (*(volatile s32 *)0x06066A00)) {
    (*(volatile s32 *)0x06066A00) = (*(volatile s32 *)0x06066A00) - 0x20000;
    x022_wait(1);
  }
  while ((*(volatile s32 *)0x06066A00) < 1) {
    (*(volatile s32 *)0x06066A00) = (*(volatile s32 *)0x06066A00) + 0x10000;
    x022_wait(1);
  }
  x022_wait(2);
  s1st_sound_cmd(0x209);
  (*(volatile s32 *)0x06066A00) = 0;
  x022_wait(0x14);
  f_06063124(0xcf,0x60649ec);
  f_0606319C(0xcf);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2700000,0xb00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E8D0(void);

ORIG(0x0605E8D0) void f_0605E8D0(void)
{
  s1st_task_remove(FN(0x0605FDD0));
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  f_0605E1C0();
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1100000,0x2f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,-0x4000);
  s1st_sound_cmd(0x230);
  while ((*(volatile s32 *)0x06066900) < 1) {
    (*(volatile s32 *)0x06066900) = (*(volatile s32 *)0x06066900) + 0x40000;
    x022_wait(1);
  }
  s1st_sound_cmd(0x209);
  while (-0xa0001 < (*(volatile s32 *)0x06066900)) {
    (*(volatile s32 *)0x06066900) = (*(volatile s32 *)0x06066900) - 0x20000;
    x022_wait(1);
  }
  while ((*(volatile s32 *)0x06066900) < 1) {
    (*(volatile s32 *)0x06066900) = (*(volatile s32 *)0x06066900) + 0x10000;
    x022_wait(1);
  }
  x022_wait(2);
  s1st_sound_cmd(0x209);
  (*(volatile s32 *)0x06066900) = 0;
  x022_wait(0x14);
  f_06063124(0xcd,0x60649ec);
  f_0606319C(0xcd);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0xd00000,0x2f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EB74(void);

ORIG(0x0605EB74) void f_0605EB74(void)
{
  s1st_task_remove(FN(0x0605FDD0));
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605E1C0();
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2f00000,0x3400000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,0x4000);
  s1st_sound_cmd(0x230);
  while ((*(volatile s32 *)0x060669A0) < 1) {
    (*(volatile s32 *)0x060669A0) = (*(volatile s32 *)0x060669A0) + 0x40000;
    x022_wait(1);
  }
  s1st_sound_cmd(0x209);
  while (-0xa0001 < (*(volatile s32 *)0x060669A0)) {
    (*(volatile s32 *)0x060669A0) = (*(volatile s32 *)0x060669A0) - 0x20000;
    x022_wait(1);
  }
  while ((*(volatile s32 *)0x060669A0) < 1) {
    (*(volatile s32 *)0x060669A0) = (*(volatile s32 *)0x060669A0) + 0x10000;
    x022_wait(1);
  }
  x022_wait(2);
  s1st_sound_cmd(0x209);
  (*(volatile s32 *)0x060669A0) = 0;
  x022_wait(0x14);
  f_06063124(0xce,0x60649ec);
  f_0606319C(0xce);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3300000,0x3400000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605ED38(void);

ORIG(0x0605ED38) void f_0605ED38(void)
{
  s1st_task_remove(FN(0x0605FDD0));
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605E1C0();
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0xf00000,0xf00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,-0x4000);
  s1st_sound_cmd(0x230);
  while ((*(volatile s32 *)0x06066920) < 1) {
    (*(volatile s32 *)0x06066920) = (*(volatile s32 *)0x06066920) + 0x40000;
    x022_wait(1);
  }
  s1st_sound_cmd(0x209);
  while (-0xa0001 < (*(volatile s32 *)0x06066920)) {
    (*(volatile s32 *)0x06066920) = (*(volatile s32 *)0x06066920) - 0x20000;
    x022_wait(1);
  }
  while ((*(volatile s32 *)0x06066920) < 1) {
    (*(volatile s32 *)0x06066920) = (*(volatile s32 *)0x06066920) + 0x10000;
    x022_wait(1);
  }
  x022_wait(2);
  s1st_sound_cmd(0x209);
  (*(volatile s32 *)0x06066920) = 0;
  f_06063124(0x85,0x60649ec);
  x022_wait(0x14);
  f_0606319C(0x85);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0xb00000,0xf00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EEFC(void);

ORIG(0x0605EEFC) void f_0605EEFC(void)
{
  s1st_task_remove(FN(0x0605FDD0));
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605E1C0();
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1100000,0x1700000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,0);
  s1st_sound_cmd(0x230);
  while ((*(volatile s32 *)0x06066940) < 1) {
    (*(volatile s32 *)0x06066940) = (*(volatile s32 *)0x06066940) + 0x40000;
    x022_wait(1);
  }
  s1st_sound_cmd(0x209);
  while (-0xa0001 < (*(volatile s32 *)0x06066940)) {
    (*(volatile s32 *)0x06066940) = (*(volatile s32 *)0x06066940) - 0x20000;
    x022_wait(1);
  }
  while ((*(volatile s32 *)0x06066940) < 1) {
    (*(volatile s32 *)0x06066940) = (*(volatile s32 *)0x06066940) + 0x10000;
    x022_wait(1);
  }
  x022_wait(2);
  s1st_sound_cmd(0x209);
  (*(volatile s32 *)0x06066940) = 0;
  f_06063124(0x8c,0x60649ec);
  x022_wait(0x14);
  f_0606319C(0x8c);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1100000,0x1b00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F0C0(void);

ORIG(0x0605F0C0) void f_0605F0C0(void)
{
  s1st_task_remove(FN(0x0605FDD0));
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605E1C0();
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1d00000,0x2f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,0);
  s1st_sound_cmd(0x230);
  while ((*(volatile s32 *)0x06066960) < 1) {
    (*(volatile s32 *)0x06066960) = (*(volatile s32 *)0x06066960) + 0x40000;
    x022_wait(1);
  }
  s1st_sound_cmd(0x209);
  while (-0xa0001 < (*(volatile s32 *)0x06066960)) {
    (*(volatile s32 *)0x06066960) = (*(volatile s32 *)0x06066960) - 0x20000;
    x022_wait(1);
  }
  while ((*(volatile s32 *)0x06066960) < 1) {
    (*(volatile s32 *)0x06066960) = (*(volatile s32 *)0x06066960) + 0x10000;
    x022_wait(1);
  }
  x022_wait(2);
  s1st_sound_cmd(0x209);
  (*(volatile s32 *)0x06066960) = 0;
  x022_wait(0x14);
  f_06063124(0xa0,0x60649ec);
  f_0606319C(0xa0);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1d00000,0x3300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F284(void);

ORIG(0x0605F284) void f_0605F284(void)
{
  s1st_task_remove(FN(0x0605FDD0));
  x002_flag_clear(0x141);
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605E1C0();
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2b40000,0x2f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,0);
  s1st_sound_cmd(0x230);
  while ((*(volatile s32 *)0x06066980) < 1) {
    (*(volatile s32 *)0x06066980) = (*(volatile s32 *)0x06066980) + 0x40000;
    x022_wait(1);
  }
  s1st_sound_cmd(0x209);
  while (-0xa0001 < (*(volatile s32 *)0x06066980)) {
    (*(volatile s32 *)0x06066980) = (*(volatile s32 *)0x06066980) - 0x20000;
    x022_wait(1);
  }
  while ((*(volatile s32 *)0x06066980) < 1) {
    (*(volatile s32 *)0x06066980) = (*(volatile s32 *)0x06066980) + 0x10000;
    x022_wait(1);
  }
  x022_wait(2);
  s1st_sound_cmd(0x209);
  (*(volatile s32 *)0x06066980) = 0;
  x022_wait(0x14);
  f_06063124(0xa6,0x60649ec);
  f_0606319C(0xa6);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2b40000,0x3300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605FDD0(void);

ORIG(0x0605FDD0) void f_0605FDD0(void)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06064F00));
  (*(volatile u32 *)0x06066920) = iVar1 * 0x10 + 0xfed40000;
  (*(volatile u32 *)0x06066960) = (*(volatile u32 *)0x06066920);
  (*(volatile u32 *)0x060669E0) = (*(volatile u32 *)0x06066920);
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06064F02));
  (*(volatile u32 *)0x06066940) = iVar1 * 0x10 + 0xfed40000;
  (*(volatile u32 *)0x06066980) = (*(volatile u32 *)0x06066940);
  (*(volatile u32 *)0x060669C0) = (*(volatile u32 *)0x06066940);
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06064F04));
  (*(volatile u32 *)0x06066900) = iVar1 * 0x10 + 0xfed40000;
  (*(volatile u32 *)0x060669A0) = (*(volatile u32 *)0x06066900);
  (*(volatile u32 *)0x06066A00) = (*(volatile u32 *)0x06066900);
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06064F06));
  (*(volatile u32 *)0x060669C0) = iVar1 * 4 + 0xfed40000;
  (*(volatile u16 *)0x06064F00) = (*(volatile u16 *)0x06064F00) + 0x16c;
  (*(volatile u16 *)0x06064F02) = (*(volatile u16 *)0x06064F02) + 0x16c;
  (*(volatile u16 *)0x06064F04) = (*(volatile u16 *)0x06064F04) + 0x16c;
  (*(volatile u16 *)0x06064F06) = (*(volatile u16 *)0x06064F06) + 0x2000;
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06066900) = 0;
    (*(volatile u32 *)0x06066A00) = 0;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605FC98
void f_0605FC98(void);

ORIG(0x0605FC98) void f_0605FC98(void)
{
  int iVar1;
  int iVar2;

  iVar1 = 0;
  do {
    *(dword *)(&(*(volatile u8 *)0x06066900) + iVar1 * 0x20) = 0xfed40000;
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (iVar1 < 10);
  iVar2 = (int)(*(volatile s16 *)((*(volatile u32 *)0x0602A054) + 0x12));
  if (iVar2 == 4) {
    f_0605FD34(7);
  } else if (iVar2 == 5) {
    f_0605FD34(6);
  } else if (iVar2 == 6) {
    f_0605FD34(8);
  } else if (iVar2 == 7) {
    f_0605FD34(0);
  } else if (iVar2 == 8) {
    f_0605FD34(5);
  } else if (iVar2 == 9) {
    f_0605FD34(1);
  } else if (iVar2 == 10) {
    f_0605FD34(2);
  } else if (iVar2 == 0xb) {
    f_0605FD34(3);
  } else if (iVar2 == 0xc) {
    f_0605FD34(4);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_06060BD0
void f_06060BD0(void);

ORIG(0x06060BD0) void f_06060BD0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6065070,0x230000);
  s1st_load_wait();
  x022_cutscene_start(0x6064fc8);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x20);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x28);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  s1st_sound_cmd(0x107);
  s1st_jingle_wait();
  x002_play_scene_music();
  x022_camera_move(0x1100000,-1,0x700000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x996;
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1100000,0x700000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_speed(0x20,0x30000,0x10000);
  x022_actor_set_speed(0x28,0x30000,0x10000);
  x022_actor_set_speed(0x1f,0x30000,0x10000);
  x022_actor_set_speed(0x2b,0x30000,0x10000);
  x022_actor_set_speed(0x3d,0x30000,0x10000);
  iVar1 = x022_actor_get(0x20);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x28);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_walk_to(0x20,0xf00000,0x900000);
  x022_actor_walk_to(0x28,0xf00000,0x500000);
  x022_actor_walk_to(0x1f,0x1100000,0x900000);
  x022_actor_walk_to(0x2b,0xf00000,0x700000);
  x022_actor_walk_to(0x3d,0x1100000,0x500000);
  x022_wait(0xe);
  x022_actor_run_script_arg(0x20,0x4000,0x60649d4);
  x022_actor_run_script_arg(0x28,0x4000,0x60649d4);
  x022_actor_run_script_arg(0x1f,0x4000,0x60649d4);
  x022_actor_run_script_arg(0x2b,0x4000,0x60649d4);
  x022_actor_run_script_arg(0x3d,0x4000,0x60649d4);
  x022_wait(0x1e);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_actor_run_script_tgt(0x28,0x1002b,0x60649c0);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0x2b,0x10028,0x60649c0);
  x022_wait(10);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_wait(10);
  x022_actor_run_script_tgt(0x20,0x10007,0x60649c0);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_say(0x37,0x80);
  x022_actor_walk_to(0x37,0x1100000,0x1100000);
  x022_actor_wait_move(0x37);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_actor_run_script_tgt(0x20,0x10037,0x60649c0);
  x022_wait(10);
  x022_camera_rotate(0,0x780000,0x3c,0);
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_actor_turn_toward(7,0x37);
  x022_actor_run_script_tgt(0x28,0x10037,0x60649c0);
  x022_actor_run_script_tgt(0x1f,0x10037,0x60649c0);
  x022_actor_run_script_tgt(0x2b,0x10037,0x60649c0);
  x022_actor_run_script_tgt(0x3d,0x10037,0x60649c0);
  x022_wait(0x14);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(0x1e);
  x022_actor_boing(0x20,3);
  x022_actor_boing(0x37,3);
  x022_wait(0x1e);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0x37,0x1001f,0x60649c0);
  x022_wait(10);
  x022_actor_boing(0x37,2);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_run_script_tgt(0x1f,0x1003d,0x60649c0);
  x022_wait(0x1e);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(0x1e);
  x022_actor_turn_toward(7,0x37);
  x022_actor_run_script_tgt(0x1f,0x10037,0x60649c0);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_actor_boing(0x20,2);
  x022_actor_boing(0x28,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x2b,2);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x20,0x10007,0x60649c0);
  x022_actor_run_script_tgt(0x1f,0x10007,0x60649c0);
  x022_actor_run_script_tgt(0x28,0x10007,0x60649c0);
  x022_actor_run_script_tgt(0x2b,0x10007,0x60649c0);
  x022_actor_run_script_tgt(0x3d,0x10007,0x60649c0);
  x022_wait(10);
  x022_actor_walk_to(0x20,0x1100000,0x700000);
  x022_actor_walk_to(0x1f,0x1100000,0x700000);
  x022_actor_walk_to(0x28,0x1100000,0x700000);
  x022_actor_walk_to(0x2b,0x1100000,0x700000);
  x022_actor_walk_to(0x3d,0x1100000,0x700000);
  x022_wait(10);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_actor_set_pos(0x28,0x10000000,0x10000000);
  x022_actor_set_pos(0x2b,0x10000000,0x10000000);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x37,0,0x60649d4);
  x022_wait(10);
  x022_actor_set_speed(0x37,0x40000,0x20000);
  x022_actor_walk_to(0x37,0x1100000,0x1300000);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x37,-0x8000,0x60649d4);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_camera_follow(7,1);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1100000,0x1100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_run_script_arg(0x37,0,0x60649d4);
  x022_actor_run_script_tgt(7,0x37,0x6064a1c);
  x022_actor_walk_to(0x37,0x1100000,0x1d00000);
  x022_actor_wait_move(0x37);
  x022_actor_walk_to(0x37,0x1500000,0x2100000);
  x022_actor_wait_move(0x37);
  x022_actor_walk_to(0x37,0x1500000,0x2f00000);
  x022_actor_wait_move(0x37);
  x022_actor_run_script_arg(0x37,-0x4000,0x60649d4);
  x022_actor_walk_to(0x37,0xf00000,0x2f00000);
  x022_actor_wait_move(0x37);
  x022_actor_stop(7);
  x022_actor_set_anim(7,1);
  x022_actor_run_script_arg(0x37,-0x8000,0x60649d4);
  x022_wait(0x14);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  f_0605E1C0();
  x022_wait(10);
  f_0606147C(7,0);
  x022_actor_run_script_arg(0x37,0x4000,0x60649d4);
  x022_wait(0x14);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x37,-0x4000,0x60649d4);
  x022_wait(10);
  f_06063124(0xcd,0x60649ec);
  x022_wait(0x1e);
  x022_actor_walk_to(0x37,0xd00000,0x2f00000);
  x022_actor_wait_move(0x37);
  x022_actor_set_pos(0x37,0x10000000,0x10000000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0xd00000,0x2f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_sound_cmd(0x20c);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  x002_cutscene_end();
  return;
}


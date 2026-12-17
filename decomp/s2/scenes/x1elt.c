/* X1ELT.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F3D4 ((s32 (*)())FN(0x0605F3D4))
#define f_0605FD5C ((s32 (*)())FN(0x0605FD5C))
#define f_0605FDDC ((s32 (*)())FN(0x0605FDDC))
#define f_06060188 ((s32 (*)())FN(0x06060188))
#define f_06060200 ((s32 (*)())FN(0x06060200))
#define f_06060420 ((s32 (*)())FN(0x06060420))
#define f_0606091C ((s32 (*)())FN(0x0606091C))
#define f_06060D70 ((s32 (*)())FN(0x06060D70))
void f_0605E100(void);
void f_0605E188(void);
void f_0605E24C(void);
void f_0605E318(void);
void f_0605E3DC(void);
void f_0605E4A0(void);
void f_0605E564(void);
void f_0605E628(void);
undefined4 f_0605E700(void);
void f_0605E7A8(void);
void f_0605E844(void);
void f_0605F188(int param_1);
void f_0605F270(void);

ORIG(0x0605E100) void f_0605E100(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,0x14);
  (*(volatile u32 *)0x06023B04) = 0x978;
  x022_say(0x43,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x97a;
  }
  x022_say(0x43,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E188) void f_0605E188(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060188(0x195,0x6062afc);
  f_06060200(0x195);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3f00000,0x3e00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E24C) void f_0605E24C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_flag_set(0x280);
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  f_06060188(0x196,0x6062afc);
  f_06060200(0x196);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3f00000,0x2900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E318) void f_0605E318(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060188(0x194,0x6062afc);
  f_06060200(0x194);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2b00000,0x4800000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3DC) void f_0605E3DC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060188(0x193,0x6062b5c);
  f_06060200(0x193);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3600000,0x4d00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4A0) void f_0605E4A0(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06060188(0x136,0x6062afc);
  f_06060200(0x136);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3300000,0x3400000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E564) void f_0605E564(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06060188(0x197,0x6062afc);
  f_06060200(0x197);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5100000,0x3200000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E628) void f_0605E628(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7000;
  f_06060188(0x114,0x6062b5c);
  f_06060188(0x102,0x6062afc);
  f_06060200(0x114);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4920000,0x28e0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E700) undefined4 f_0605E700(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x8a0);
  if (iVar1 == 0) {
    /* (17 Dec 2026, sycl2) the Synchronology (SYC8 "A)": the games' own start cards after its chapter 4 left out, until its
     * order has chapters after 4): no S2 "Chapter 4" card here */
    if (!bank_sync_on()) f_0606091C(4,0);
    iVar1 = x022_actor_get(0x14);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    f_0605E844();
  }
  else {
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
    x022_actor_set_pos(0x15,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x3b8);
  if (iVar1 == 1) {
    x022_set_talk(0x6061c40);
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E7A8) void f_0605E7A8(void)
{
  short sVar1;
  
  (*(volatile s16 *)0x06061E16) = (*(volatile s16 *)0x06061E16) + 1;
  (*(volatile s16 *)0x06061E14) = (*(volatile s16 *)0x06061E14) + 1;
  if ((*(volatile s16 *)0x06061E14) < (short)0x10e) {
    sVar1 = *(short *)((*(volatile u32 *)0x0603CA80) + 2) + 0xb6;
    *(short *)((*(volatile u32 *)0x0603CA80) + 2) = sVar1;
    *(short *)((*(volatile u32 *)0x0603CA20) + 2) = sVar1;
  }
  else {
    s1st_task_remove(FN(0x0605E7A8));
  }
  return;
}

ORIG(0x0605E844) void f_0605E844(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x022_actor_set_pos(0x46,0x3700000,0x4900000);
  x022_actor_turn_to(0x46,0x4000);
  x022_actor_set_pos(0x44,0x2f00000,0x4d00000);
  x022_actor_run_script(0x44,0x6061fdc);
  x022_actor_set_pos(0x41,0x2700000,0x3500000);
  x022_actor_run_script(0x41,0x6061fdc);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move(0x4500000,0,0x5700000,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_debug_print(0x605e804,0,0x11);
  x022_camera_set_speed(0x60000,0x30000);
  s1st_task_add(FN(0x0605E7A8),0x100);
  x022_camera_move(0x4700000,0xffce0000,0x4f00000,1);
  x022_camera_wait();
  s1st_debug_print(0x605e80c,0,0x11);
  x022_camera_move(0x4b00000,0xff9c0000,0x3d00000,1);
  x022_camera_wait();
  s1st_debug_print(0x605e814,0,0x11);
  x022_camera_move(0x4700000,0xff6a0000,0x3100000,1);
  x022_camera_wait();
  s1st_debug_print(0x605e81c,0,0x11);
  x022_camera_move(0x3900000,0xff6a0000,0x2b00000,1);
  x022_camera_wait();
  s1st_debug_print(0x605e824,0,0x11);
  x022_camera_move(0x2f00000,0xff9c0000,0x2f00000,1);
  x022_camera_wait();
  s1st_debug_print(0x605e82c,0,0x11);
  x022_camera_move(0x2d00000,0xffce0000,0x3900000,1);
  x022_camera_wait();
  x022_camera_move(0x3300000,0,0x4500000,1);
  x022_camera_wait();
  s1st_debug_print(0x605e834,0,0x11);
  x022_camera_set_speed(0x30000,0x18000);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move(0x3f20000,0,0x4b00000,1);
  x022_camera_rotate(0xa0000,0,100,0);
  x022_camera_wait();
  s1st_debug_print(0x605e83c,0,0x11);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(0x14);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  x022_actor_balloon(0x47,8);
  x022_wait(0x1e);
  x022_actor_boing(0x15,2);
  x022_wait(0x14);
  x022_actor_turn_to(0x15,0x3000);
  x022_wait(0x14);
  x022_actor_balloon(0x46,8);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x47,0x46);
  x022_wait(0x14);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_wait(0x14);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  x022_actor_balloon(0x46,9);
  x022_wait(0x1e);
  x022_actor_boing(0x46,2);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x47,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x47);
  x022_actor_turn_toward(0x47,0x15);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x46);
  x022_actor_turn_toward(0x47,0x46);
  x022_wait(0x14);
  x022_actor_balloon(0x15,9);
  x022_wait(0x1e);
  x022_actor_boing(0x46,2);
  x022_wait(10);
  iVar2 = x022_actor_get(0x46);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x3600000,0x4900000);
  x022_actor_wait_move(0x46);
  x022_actor_set_anim(0x46,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x46);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(0x14);
  x022_actor_boing(0x47,2);
  x022_wait(0x14);
  x022_actor_balloon(0x47,5);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x47,0x15);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x47);
  x022_actor_set_anim(0x47,4);
  x022_actor_wait_anim(0x47);
  x022_wait(0x14);
  x022_actor_turn_to(0x46,0x3000);
  x022_wait(0x14);
  x022_actor_balloon(0x46,0);
  x022_wait(0x14);
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x46,3);
  x022_wait(0x14);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x47,0);
  x022_wait(0x14);
  x022_actor_turn_to(0x15,0x3000);
  x022_actor_turn_to(0x47,0x3000);
  x022_wait(0x14);
  x022_camera_rotate(0xfff50000,0,0x3c,0);
  x022_camera_move(0x5710000,0xff9c0000,0x5130000,1);
  x022_camera_wait();
  x022_actor_boing(0x45,3);
  x022_wait(10);
  x022_actor_balloon(0x45,0);
  x022_wait(10);
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x45,3);
  x022_wait(0x14);
  x022_camera_move(0x4ae0000,0xffa00000,0x5000000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  x022_wait(0x1e);
  x022_actor_boing(0x46,2);
  x022_wait(10);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x5500000,0x4700000);
  x022_actor_wait_move(0x46);
  x022_actor_set_anim(0x46,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x4ae0000,0x5000000);
  x022_actor_wait_move(0x46);
  x022_actor_set_anim(0x46,1);
  x022_camera_follow(0x46,1);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x71c;
  puVar1[1] = 0x8000;
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x4fa0000,0x5530000);
  x022_actor_wait_move(0x46);
  x022_actor_set_anim(0x46,1);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x52c0000,0x5300000);
  x022_actor_wait_move(0x46);
  x022_actor_set_anim(0x46,1);
  x022_actor_turn_toward(0x45,0x46);
  x022_wait(10);
  x022_actor_boing(0x45,2);
  x022_wait(0x14);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x5460000,0x5140000);
  x022_actor_wait_move(0x45);
  x022_actor_set_anim(0x45,1);
  x022_actor_boing(0x45,2);
  x022_wait(0x14);
  x022_actor_turn_to(0x45,0x3000);
  x022_wait(10);
  x022_actor_set_anim(0x45,5);
  x022_wait(0x1e);
  x022_actor_boing(0x45,2);
  x022_wait(10);
  x022_actor_set_anim(0x45,6);
  x022_wait(0x14);
  x022_actor_set_anim(0x45,1);
  x022_actor_turn_toward(0x45,0x46);
  x022_wait(10);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x53d0000,0x5430000);
  x022_actor_wait_move(0x46);
  x022_actor_set_anim(0x46,1);
  x022_wait(10);
  x022_actor_set_anim(0x46,5);
  x022_wait(0x1e);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x5710000,0x5130000);
  x022_actor_wait_move(0x45);
  x022_actor_set_anim(0x45,1);
  x022_actor_turn_to(0x45,0x3000);
  x022_wait(10);
  x022_camera_move(0x3b00000,0,0x4b00000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  x022_camera_wait();
  x022_wait(10);
  x022_actor_turn_toward(0x47,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x47,4);
  x022_actor_wait_anim(0x47);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x47);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x002_prefetch_exit(2);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  x022_camera_follow(0x15,1);
  x022_actor_set_speed(0x15,0x40000,0x20000);
  x022_actor_set_speed(0x47,0x30000,0x10000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3300000,0x4100000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3500000,0x4500000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(10);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3300000,0x4100000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_turn_toward(0x47,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x47,4);
  x022_actor_wait_anim(0x47);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x47);
  x022_wait(10);
  x022_actor_set_anim(10,3);
  x022_actor_wait_anim(10);
  x022_wait(10);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3100000,0x4300000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_speed(0x47,0x40000,0x20000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2900000,0x2d00000);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0xe38;
  puVar1[1] = 0x9000;
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x2b00000,0x2b00000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_anim(0x15,1);
  x022_actor_turn_to(0x15,0x1000);
  x022_actor_turn_to(0x47,0x1000);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x47);
  x022_actor_turn_toward(0x47,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x15,4);
  x022_actor_set_anim(0x47,4);
  x022_actor_wait_anim(0x47);
  x022_actor_set_anim(0x15,1);
  x022_wait(10);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x2700000,0x2700000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_pos(0x47,0x10000000,0x10000000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2700000,0x2700000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_flag_set(0x11a);
  return;
}

ORIG(0x0605F188) void f_0605F188(int param_1)
{
  int iVar1;
  undefined2 *puVar2;
  
  if ((*(volatile s32 *)0x06061E20) < 0xa0) {
    iVar1 = s1st_cos((int)(*(volatile s16 *)0x06061E1C));
    puVar2 = (undefined2 *)(param_1 + 10);
    iVar1 = s1st___sdivsi3(iVar1,(*(volatile s32 *)0x06061E20));
    *puVar2 = (short)iVar1;
  }
  else {
    *(undefined2 *)(param_1 + 10) = 0;
  }
  (*(volatile s16 *)0x06061E1C) = (*(volatile s16 *)0x06061E1C) + 0x800;
  if ((*(volatile s16 *)0x06061E1C) == 0) {
    (*(volatile s32 *)0x06061E20) = (*(volatile s32 *)0x06061E20) + 0x10;
    if ((*(volatile s32 *)0x06061E20) == 0x100) {
      (*(volatile s32 *)0x06061E20) = 0x40;
    }
  }
  return;
}

ORIG(0x0605F270) void f_0605F270(void)
{
  undefined4 uVar1;
  
  (*(char *volatile *)0x060630C8) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x060630C8) & 2U) == 0) || (((int)*(*(char *volatile *)0x060630C8) & 0x80U) != 0)) {
    (*(volatile u32 *)0x060630C4) = 0x29210c;
    (*(volatile u16 *)0x060630C0) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x060630C4) = 0x60a000c;
    (*(volatile u16 *)0x060630C0) = (*(volatile s16 *)0x060A0008);
  }
  f_0605FD5C();
  f_0605FDDC(0x6061ef4);
  f_06060420();
  f_06060D70();
  uVar1 = f_0605F3D4(1,1,1);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E078(void);

ORIG(0x0605E078) void f_0605E078(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0x14);
  (*(volatile u32 *)0x06023B04) = 0x96a;
  x022_say(0x41,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x96c;
  }
  x022_say(0x41,0x80);
  x002_cutscene_end();
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x06060898) void sc_card_stile_draw(void)
{
    s1st_05544(0x06062E60, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x060608C0) void sc_card_end_draw(void)
{
    s1st_05544(0x06062E80, MEM32(0x06023A18) + 0xA0000);
}

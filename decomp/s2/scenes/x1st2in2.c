/* X1ST2IN2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "rogan_joins.h"    /* OPT_ROGAN_JOINS: ROGAN_ABSENT (the joined flag hides him as flag 0x518 clear does) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_06060544 ((s32 (*)())FN(0x06060544))
#define f_060605DC ((s32 (*)())FN(0x060605DC))
#define f_06060654 ((s32 (*)())FN(0x06060654))
#define f_06060968 ((s32 (*)())FN(0x06060968))
#define f_06061AA0 ((s32 (*)())FN(0x06061AA0))
void f_0605E06C(void);
void f_0605E178(void);
void f_0605E1FC(void);
void f_0605E280(void);
void f_0605E304(void);
void f_0605E388(void);
void f_0605E40C(void);
void f_0605E490(void);
void f_0605E514(void);
void f_0605E598(void);
void f_0605E61C(void);
void f_0605E6A0(void);
void f_0605E724(void);
void f_0605E7CC(void);
void f_0605E8E4(void);
void f_0605EA54(void);
void f_0605EB08(void);
void f_0605F69C(void);
void f_06061920(int param_1,dword param_2);
void f_060619D8(uint param_1,short param_2,short param_3);
void f_06061BC4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
int f_06061CC4(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4c,0x14);
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x975;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9ae;
  }
  x022_say(0x4c,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E178) void f_0605E178(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x19f,0x606334c);
    f_06060654(0x19f);
    iVar1 = f_06060544(0x19f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

ORIG(0x0605E1FC) void f_0605E1FC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1a0,0x606334c);
    f_06060654(0x1a0);
    iVar1 = f_06060544(0x1a0);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605E280) void f_0605E280(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1a1,0x606334c);
    f_06060654(0x1a1);
    iVar1 = f_06060544(0x1a1);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605E304) void f_0605E304(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1a2,0x606334c);
    f_06060654(0x1a2);
    iVar1 = f_06060544(0x1a2);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x205);
  }
  return;
}

ORIG(0x0605E388) void f_0605E388(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1a3,0x606334c);
    f_06060654(0x1a3);
    iVar1 = f_06060544(0x1a3);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x206);
  }
  return;
}

ORIG(0x0605E40C) void f_0605E40C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1a4,0x606334c);
    f_06060654(0x1a4);
    iVar1 = f_06060544(0x1a4);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x207);
  }
  return;
}

ORIG(0x0605E490) void f_0605E490(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x208);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1a6,0x606334c);
    f_06060654(0x1a6);
    iVar1 = f_06060544(0x1a6);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x208);
  }
  return;
}

ORIG(0x0605E514) void f_0605E514(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x209);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1a5,0x606334c);
    f_06060654(0x1a5);
    iVar1 = f_06060544(0x1a5);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x209);
  }
  return;
}

ORIG(0x0605E598) void f_0605E598(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20a);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1a7,0x606334c);
    f_06060654(0x1a7);
    iVar1 = f_06060544(0x1a7);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x20a);
  }
  return;
}

ORIG(0x0605E61C) void f_0605E61C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20b);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1a8,0x606334c);
    f_06060654(0x1a8);
    iVar1 = f_06060544(0x1a8);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x20b);
  }
  return;
}

ORIG(0x0605E6A0) void f_0605E6A0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20c);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1a9,0x606334c);
    f_06060654(0x1a9);
    iVar1 = f_06060544(0x1a9);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x20c);
  }
  return;
}

ORIG(0x0605E724) void f_0605E724(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20d);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1ab,0x60633ac);
    f_060605DC(0x1aa,0x606334c);
    f_06060654(0x1aa);
    iVar1 = f_06060544(0x1ab);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_06060544(0x1aa);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x20d);
  }
  return;
}

ORIG(0x0605E7CC) void f_0605E7CC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20f);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060605DC(0x1ad,0x60633ac);
    f_060605DC(0x1ac,0x606334c);
    f_06060654(0x1ac);
    iVar1 = f_06060544(0x1ac);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_06060544(0x1ad);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x20f);
  }
  return;
}

ORIG(0x0605E8E4) void f_0605E8E4(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06061AA0(1,1000,0xb9d);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA54) void f_0605EA54(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    x022_cutscene_start(0x6062038);
  }
  iVar1 = x002_flag_test(0x945);
  if (iVar1 == 0) {
    iVar1 = x022_actor_get(0x52);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x15);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x50);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x51);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  else {
    x022_actor_set_pos(0x52,0x10000000,0x10000000);
    x022_actor_set_pos(0x15,0x10000000,0x10000000);
    x022_actor_set_pos(0x50,0x10000000,0x10000000);
    x022_actor_set_pos(0x51,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x518);
  ROGAN_ABSENT(iVar1);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x4f,0x10000000,0x10000000);
  }
  return;
}

ORIG(0x0605EB08) void f_0605EB08(void)
{
  int iVar1;
  code *pcVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x976;
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camera_yaw_to(0,0x3c);
  x022_wait(0x3c);
  x022_camera_set_speed(0x30000,0x18000);
  x022_camera_follow(0x4d,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x4d,2);
  x022_wait(0x14);
  s1st_sound_cmd(0xf0);
  x022_say(0x4d,0x80);
  s1st_sound_cmd(0x24);
  x022_wait(0x14);
  x022_camera_rotate(0,0xb40000,0x78,0);
  x022_wait(0x82);
  x022_camera_follow(0x14,1);
  x022_wait(0x3c);
  x022_actor_set_speed(0x14,0x30000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0xf00000,0x7100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(10);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0xf00000,0xff9c0000,0x7300000,1);
  x022_camera_rotate(0x20000,0x280000,0x78,0);
  x022_wait(0x78);
  x022_camera_wait();
  iVar1 = x022_actor_get(0x52);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x52);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x52,2);
  x022_actor_walk_to(0x52,0x1100000,0x7000000);
  x022_actor_wait_move(0x52);
  x022_actor_set_anim(0x52,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x52);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  iVar1 = x022_actor_get(0x15);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x15);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0xd00000,0x7000000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x15);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(0x14);
  x022_actor_turn_toward(0x4e,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x4e,3);
  x022_actor_wait_anim(0x4e);
  x022_wait(10);
  x022_say(0x4e,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x4d,3);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x52,3);
  x022_wait(10);
  x022_say(0x52,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x4d,0x4e);
  x022_actor_turn_toward(0x4e,0x4d);
  x022_wait(0x14);
  x022_actor_turn_to(0x4d,-0x8000);
  x022_actor_turn_toward(0x4e,0x52);
  x022_wait(0x14);
  x022_say(0x4e,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x4d,4);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x52,3);
  x022_actor_wait_anim(0x52);
  x022_wait(10);
  x022_say(0x52,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x4d,3);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_actor_set_anim(0x52,3);
  x022_actor_wait_anim(0x52);
  x022_wait(10);
  x022_say(0x52,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x4e,2);
  x022_wait(0x14);
  x022_actor_set_anim(0x4e,4);
  x022_actor_wait_anim(0x4e);
  x022_wait(10);
  x022_say(0x4e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x4d,2);
  x022_wait(10);
  x022_actor_turn_toward(0x4d,0x4e);
  x022_wait(10);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x4e,0x4d);
  x022_wait(10);
  x022_actor_set_anim(0x4e,3);
  x022_actor_wait_anim(0x4e);
  x022_wait(10);
  x022_actor_turn_to(0x4d,-0x8000);
  x022_wait(10);
  x022_actor_turn_toward(0x4e,0x52);
  x022_wait(0x14);
  x022_actor_set_anim(0x52,3);
  x022_actor_wait_anim(0x52);
  x022_wait(10);
  x022_say(0x52,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x4d,0x4e);
  x022_actor_turn_toward(0x4e,0x4d);
  x022_wait(10);
  x022_actor_turn_toward(0x4d,0x52);
  x022_actor_turn_toward(0x4e,0x52);
  x022_wait(0x14);
  x022_say(0x4e,0x80);
  x022_wait(0x14);
  x022_camera_move(0xf00000,0xff9c0000,0x7300000,1);
  x022_camera_rotate(0,0xffab0000,0x78,0);
  x022_wait(0x82);
  x022_actor_boing(0x52,3);
  x022_wait(0x14);
  x022_actor_turn_toward(0x4e,0x4d);
  x022_wait(0x14);
  x022_actor_set_anim(0x4d,3);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_actor_turn_to(0x4d,-0x1000);
  x022_wait(0x28);
  x022_actor_boing(0x4d,2);
  x022_wait(10);
  x022_actor_turn_toward(0x4d,0x52);
  x022_wait(10);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x52,3);
  x022_wait(0x14);
  x022_actor_set_anim(0x52,3);
  x022_actor_wait_anim(0x52);
  x022_wait(10);
  x022_say(0x52,0x80);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x4d,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x4d,3);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_say_keep(0x4d,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x985;
    pcVar2 = (code *)0x602a0a8;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x986;
    pcVar2 = (code *)0x602a09c;
  }
  (*pcVar2)(0x946);
  x022_wait(10);
  x022_actor_set_anim(0x4d,3);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x987;
  x022_actor_set_anim(0x4d,3);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x52,2);
  x022_actor_boing(0x15,2);
  x022_wait(0x14);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x52,0);
  x022_actor_balloon(0x15,0);
  x022_wait(100);
  x022_actor_set_anim(0x4d,4);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x4d);
  x022_actor_turn_toward(0x15,0x4d);
  x022_actor_set_anim(0x4d,4);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x52);
  x022_wait(10);
  x022_actor_turn_toward(0x52,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x4d);
  x022_actor_turn_toward(0x52,0x4d);
  x022_wait(0x14);
  x022_actor_set_anim(0x4d,3);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x4d,-0x1000);
  x022_wait(0x14);
  x022_actor_set_anim(0x4d,5);
  x022_actor_wait_anim(0x4d);
  x022_actor_run_script(0x4d,0x6061d5c);
  x022_wait(0x1e);
  x022_say(0x4d,0x80);
  x022_wait(0x1e);
  x022_actor_run_script(0x4d,0x606282c);
  iVar1 = x022_actor_get(0x4d);
  *(dword *)(iVar1 + 0x1c) = 0x10000;
  iVar1 = x022_actor_get(0x4d);
  *(dword *)(iVar1 + 0x20) = 0x10000;
  iVar1 = x022_actor_get(0x4d);
  *(dword *)(iVar1 + 0x24) = 0x10000;
  x022_wait(5);
  x022_actor_set_anim(0x4d,6);
  x022_actor_wait_anim(0x4d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x4d,0x14);
  x022_wait(0x14);
  x022_say_keep(0x4d,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98d;
    pcVar2 = (code *)0x602a0a8;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98f;
    pcVar2 = (code *)0x602a09c;
  }
  (*pcVar2)(0x947);
  x022_actor_set_anim(0x4e,3);
  x022_actor_wait_anim(0x4e);
  x022_wait(10);
  x022_say(0x4e,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x52,3);
  x022_actor_wait_anim(0x52);
  x022_wait(10);
  x022_say(0x52,0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x991;
  x022_actor_set_anim(0x4d,3);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_say(0x50,0x80);
  x022_wait(0x14);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x52,0);
  x022_actor_balloon(0x15,0);
  x022_camera_move(0x390000,0xff9c0000,0x7100000,1);
  x022_camera_rotate(0,0x690000,0x78,0);
  x022_wait(0x82);
  x022_actor_set_pos(0x50,0x900000,0x7300000);
  x022_actor_set_pos(0x51,0x900000,0x7300000);
  x022_actor_turn_to(0x50,0x3000);
  x022_wait(10);
  s1st_sound_cmd(0x222);
  iVar1 = x022_actor_get(0x51);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x51,0);
  x022_wait(4);
  x022_actor_set_anim(0x50,3);
  x022_actor_set_anim(0x51,1);
  x022_wait(9);
  iVar1 = x022_actor_get(0x50);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x51);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(0x1e);
  x022_camera_move(0xb00000,0xff9c0000,0x7100000,1);
  x022_actor_turn_toward(0x4d,0x50);
  x022_actor_turn_toward(0x4e,0x50);
  x022_actor_turn_toward(0x14,0x50);
  x022_actor_turn_toward(0x52,0x50);
  x022_actor_turn_toward(0x15,0x50);
  x022_wait(0x14);
  x022_say(0x50,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x50,1);
  x022_actor_set_anim(0x4d,3);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x50,2);
  x022_wait(0x14);
  x022_actor_turn_to(0x50,0x4000);
  x022_wait(0x14);
  x022_say(0x50,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x50);
  x022_actor_turn_toward(0x15,0x50);
  x022_wait(0x14);
  x022_actor_boing(0x50,2);
  x022_wait(0x14);
  x022_say(0x50,0x80);
  x022_wait(0x50);
  x022_actor_turn_toward(0x4d,0x14);
  x022_wait(0x14);
  x022_say(0x4d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x4d);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_say(0x50,0x80);
  x022_wait(0x14);
  x022_camera_follow(0x14,1);
  x022_camera_rotate(0xfffe0000,0,0x3c,0);
  x022_wait(0x3c);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x52,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x52,3);
  x022_actor_wait_anim(0x52);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x52);
  x022_say(0x52,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x4d);
  x022_actor_turn_toward(0x52,0x4d);
  x022_actor_turn_toward(0x15,0x4d);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x52,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x14);
  s1st_sound_cmd(0xf0);
  iVar1 = x022_actor_get(0x52);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x52,2);
  x022_actor_walk_to(0x52,0xf00000,0x7100000);
  x022_actor_wait_move(0x52);
  x022_actor_set_anim(0x52,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x52);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x52,0x10000000,0x10000000);
  iVar1 = x022_actor_get(0x15);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0xf00000,0x7100000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x15);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x002_play_scene_music();
  return;
}

ORIG(0x0605F69C) void f_0605F69C(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6063678;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    iVar5 = 0;
    puVar2 = (undefined1 *)0x6063678;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
  }
  else {
    (*(volatile u8 *)0x06063678) = 1;
    (*(volatile u8 *)0x06063679) = 1;
    (*(volatile u8 *)0x0606367A) = 1;
    (*(volatile u8 *)0x0606367C) = 1;
    (*(volatile u8 *)0x0606367D) = 1;
    (*(volatile u8 *)0x0606367E) = 1;
    (*(volatile u8 *)0x06063680) = 1;
    (*(volatile u8 *)0x06063681) = 1;
    (*(volatile u8 *)0x06063682) = 1;
  }
  (*(volatile s16 *)0x06063674) = 4;
  (*(volatile s16 *)0x06063670) = 4;
  (*(volatile s16 *)0x06063676) = -1;
  (*(volatile s16 *)0x06063672) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6063678);
      if (*pcVar4 == '\0') {
        cVar3 = -0x10;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06063670)) {
          (*(volatile s16 *)0x06063670) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x06063672) < iVar7) {
          (*(volatile s16 *)0x06063672) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x06063674)) {
          (*(volatile s16 *)0x06063674) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x06063676) < iVar5) {
          (*(volatile s16 *)0x06063676) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x06063670) == 4) {
    (*(volatile s16 *)0x06063674) = 0;
    (*(volatile s16 *)0x06063670) = 0;
    (*(volatile s16 *)0x06063676) = 0x800;
    (*(volatile s16 *)0x06063672) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06063670) = (*(volatile s16 *)0x06063670) * 0x200;
    (*(volatile s16 *)0x06063672) = ((*(volatile s16 *)0x06063672) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06063676);
    (*(volatile s16 *)0x06063676) = (4 - (*(volatile s16 *)0x06063674)) * 0x200;
    (*(volatile s16 *)0x06063674) = sVar1 * 0x200;
    s1st_0CE84(0x6063678);
  }
  return;
}

ORIG(0x06061920) void f_06061920(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0x9b6;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

ORIG(0x060619D8) void f_060619D8(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9b5,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x9b4,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06061BC4) void f_06061BC4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0x9b6;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06062824) = 0;
  s1st_task_add(FN(0x060609E4),0x100);
  (*(volatile u32 *)0x06063650) = param_2;
  (*(volatile u32 *)0x06063654) = param_3;
  (*(volatile u32 *)0x06063658) = param_4;
  f_06060968(0x6063650);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06063654) = param_4;
  (*(volatile u32 *)0x06063658) = param_3;
  f_06060968(0x6063650);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x060609E4));
  return;
}

ORIG(0x06061CC4) int f_06061CC4(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6063664) + 0x9b4;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E0E8(void);

ORIG(0x0605E0E8) void f_0605E0E8(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,060605DC=0,06060654=0,06060544=0x060E0000,0605EB08=0 --nargs 0602A330=0,0602A33C=0,060605DC=2,06060654=1,06060544=1,0605EB08=0 */  /* cutscene: begin/end and the children (their own C is tested on its own) are stubbed, 06060544 answers a scratch address, so the calls and their arguments are compared */
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_060605DC(0x19e,0x606334c);
    f_06060654(0x19e);
    iVar1 = f_06060544(0x19e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x002_flag_test(0x945);
    if (iVar1 == 0) {
      f_0605EB08();
      x002_flag_set(0x945);
    }
    x002_cutscene_end();
    x002_flag_set(0x201);
  }
  return;
}


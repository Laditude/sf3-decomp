/* X1D_FACT.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define x006_texanim_pause ((s32 (*)())0x06043DE4)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605F128 ((s32 (*)())FN(0x0605F128))
#define f_0605F4C8 ((s32 (*)())FN(0x0605F4C8))
#define f_0606027C ((s32 (*)())FN(0x0606027C))
#define f_06060314 ((s32 (*)())FN(0x06060314))
#define f_0606038C ((s32 (*)())FN(0x0606038C))
void f_0605E06C(void);
void f_0605E944(void);
void f_0605E994(void);
void f_0605EA04(void);
void f_0605EA64(void);
void f_0605EAC8(void);
void f_0605EB30(void);
void f_0605ED98(void);
undefined4 f_0605EF38(void);
int f_0605F10C(void);
void f_0605F1DC(void);
void f_0605F28C(void);
void f_0605F330(void);
void f_0605F368(void);
void f_0605F3B0(void);
void f_0605F414(void);
undefined4 f_0605F558(void);
void f_06062400(void);
void f_06062610(undefined4 param_1,uint param_2);
void f_060626C8(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  code *pcVar2;
  undefined4 uVar3;
  
  iVar1 = x002_flag_test(0xc03);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    iVar1 = x022_camera_obj();
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    (*(volatile u32 *)0x06023B04) = 0x971;
    x022_actor_set_pos(0x41,0x3b00000,0x6700000);
    x022_actor_turn_toward(0x3d,7);
    x022_wait(0x14);
    x022_actor_boing(0x3d,2);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_balloon(0x3d,0);
    x022_wait(10);
    x022_actor_boing(0x3d,2);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_hop(0x3d,3);
    x022_wait(10);
    x022_actor_run_script_arg(0x3d,-0x3000,0x6063968);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_set_speed(0x3d,0xa0000,0x50000);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3700000,0x6700000);
    x022_camera_move(0x3700000,0,0x6700000,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
    x022_camera_wait();
    x022_wait(10);
    x022_actor_run_script_arg(0x3d,-0x4000,0x6063968);
    x022_actor_set_anim(0x3d,1);
    x022_wait(10);
    x022_actor_boing(0x3d,1);
    s1st_sound_cmd(0x251);
    x022_wait(8);
    x022_actor_boing(0x3d,1);
    s1st_sound_cmd(0x251);
    x022_wait(0x14);
    x022_actor_boing(0x3d,1);
    s1st_sound_cmd(0x251);
    x022_wait(0xc);
    x022_actor_boing(0x3d,1);
    s1st_sound_cmd(0x251);
    x022_wait(0x12);
    s1st_sound_cmd(0x261);
    x022_wait(0x14);
    x022_actor_run_script_arg(0x3d,0,0x6063968);
    x022_wait(1);
    x022_actor_set_speed(0x3d,0x40000,0x20000);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3700000,0x6900000);
    x022_wait(10);
    x022_actor_run_script_arg(0x3d,-0x8000,0x6063968);
    x022_wait(10);
    x022_actor_set_anim(0x3d,1);
    x022_wait(1);
    f_0605E944();
    x022_wait(0xe);
    x022_actor_set_speed(0x3e,0x100000,0x80000);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x3f00000,0x6500000);
    x022_actor_set_speed(0x3f,0x100000,0x80000);
    x022_actor_set_anim(0x3f,2);
    x022_actor_walk_to(0x3f,0x3b00000,0x6700000);
    x022_actor_set_speed(0x40,0x100000,0x80000);
    x022_actor_set_anim(0x40,2);
    x022_actor_walk_to(0x40,0x3d00000,0x6500000);
    x022_wait(0xc);
    x022_actor_run_script_arg(0x3e,-0x8000,0x6063968);
    x022_actor_run_script_arg(0x40,-0x8000,0x6063968);
    x022_actor_set_anim(0x3e,1);
    x022_actor_set_anim(0x40,1);
    s1st_sound_cmd(0x217);
    x022_actor_hop(0x3f,3);
    x022_wait(0xe);
    iVar1 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x022_wait(1);
    s1st_sound_cmd(0x231);
    iVar1 = x022_actor_get(0x41);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    x022_wait(0x14);
    x022_actor_boing(0x41,2);
    x022_wait(0x1e);
    x022_actor_boing(0x41,3);
    x022_wait(0x28);
    iVar1 = x022_actor_get(0x41);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_wait(1);
    iVar1 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    x022_wait(0x14);
    x022_actor_balloon(0x3f,8);
    x022_wait(10);
    x022_actor_boing(0x3f,3);
    x022_wait(0x1e);
    x022_actor_set_speed(0x3f,0x20000,0x10000);
    x022_actor_set_anim(0x3f,2);
    x022_actor_walk_to(0x3f,0x3b00000,0x6500000);
    x022_actor_set_anim(0x3f,1);
    x022_wait(10);
    x022_camera_move(0x3d00000,0,0x6100000,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
    x022_camera_wait();
    x022_wait(10);
    x022_actor_boing(0x3e,2);
    x022_say(0x3e,0x80);
    x022_wait(1);
    x022_actor_run_script_arg(0x3f,0x4000,0x6063968);
    x022_wait(10);
    x022_actor_run_script_arg(0x3f,-0x8000,0x6063968);
    x022_wait(4);
    x022_actor_run_script_arg(0x3f,-0x4000,0x6063968);
    x022_wait(10);
    x022_actor_run_script_arg(0x3f,-0x8000,0x6063968);
    x022_wait(10);
    x022_actor_boing(0x3f,2);
    x022_say(0x3f,0x80);
    x022_wait(10);
    x022_actor_set_speed(0x40,0x40000,0x20000);
    x022_actor_set_anim(0x40,2);
    x022_actor_walk_to(0x40,0x3d00000,0x6300000);
    x022_wait(10);
    x022_actor_run_script_arg(0x40,0,0x6063968);
    x022_wait(10);
    x022_actor_set_anim(0x40,1);
    x022_actor_boing(0x40,2);
    x022_say(0x40,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3e,3);
    x022_actor_set_anim(0x3f,3);
    x022_wait(0x1e);
    x022_actor_run_script_arg(0x3d,0x7000,0x6063968);
    x022_actor_set_anim(0x3d,4);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_balloon(0x3e,0);
    x022_actor_balloon(0x3f,0);
    x022_actor_balloon(0x40,0);
    x022_wait(10);
    x022_actor_hop(0x3e,3);
    x022_actor_hop(0x3f,3);
    x022_actor_hop(0x40,3);
    x022_wait(10);
    x022_actor_run_script_tgt(0x3e,0x1003d,0x6063954);
    x022_actor_run_script_tgt(0x3f,0x1003d,0x6063954);
    x022_actor_run_script_tgt(0x40,0x1003d,0x6063954);
    x022_wait(0x14);
    x022_actor_boing(0x3e,2);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_wait(10);
    x022_actor_boing(0x3d,2);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_boing(0x3f,2);
    x022_say(0x3f,0x80);
    x022_wait(10);
    x022_actor_run_script_tgt(0x3e,0x10040,0x6063954);
    x022_actor_run_script_tgt(0x40,0x1003e,0x6063954);
    x022_wait(10);
    x022_actor_set_anim(0x40,4);
    x022_say(0x40,0x80);
    x022_wait(10);
    x022_actor_run_script_tgt(0x40,0x1003f,0x6063954);
    x022_actor_run_script_tgt(0x3f,0x10040,0x6063954);
    x022_wait(10);
    x022_actor_set_anim(0x40,3);
    x022_actor_set_anim(0x3f,3);
    x022_wait(0x1e);
    x022_actor_run_script_arg(0x3e,-0x8000,0x6063968);
    x022_actor_run_script_arg(0x3f,-0x8000,0x6063968);
    x022_actor_run_script_arg(0x40,-0x8000,0x6063968);
    x022_wait(10);
    x022_actor_set_speed(0x3e,0x40000,0x20000);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x3f00000,0x6100000);
    x022_actor_set_speed(0x3f,0x40000,0x20000);
    x022_actor_set_anim(0x3f,2);
    x022_actor_walk_to(0x3f,0x3b00000,0x6100000);
    x022_actor_set_speed(0x40,0x40000,0x20000);
    x022_actor_set_anim(0x40,2);
    x022_actor_walk_to(0x40,0x3d00000,0x6100000);
    x022_wait(0x1e);
    x022_actor_run_script_arg(0x3d,-0x8000,0x6063968);
    x022_actor_set_speed(0x3d,0x40000,0x20000);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3900000,0x6300000);
    x022_wait(0x14);
    x022_actor_set_anim(0x3d,1);
    x022_wait(1);
    x022_actor_run_script_arg(0x3d,0x7000,0x6063968);
    x022_wait(10);
    x022_actor_boing(0x3d,2);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3e,1);
    x022_actor_set_anim(0x3f,1);
    x022_actor_set_anim(0x40,1);
    x022_wait(1);
    x022_actor_boing(0x3e,2);
    x022_actor_boing(0x3f,2);
    x022_actor_boing(0x40,2);
    x022_wait(10);
    x022_actor_run_script_tgt(0x3e,0x1003d,0x6063954);
    x022_actor_run_script_tgt(0x3f,0x1003d,0x6063954);
    x022_actor_run_script_tgt(0x40,0x1003d,0x6063954);
    x022_wait(0x14);
    x022_actor_set_anim(0x3e,3);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_run_script_tgt(0x3f,0x10040,0x6063954);
    x022_actor_run_script_tgt(0x40,0x1003f,0x6063954);
    x022_wait(10);
    x022_actor_set_anim(0x3f,3);
    x022_actor_set_anim(0x40,3);
    x022_wait(0x1e);
    x022_actor_run_script_arg(0x3e,-0x8000,0x6063968);
    x022_actor_run_script_arg(0x3f,-0x8000,0x6063968);
    x022_actor_run_script_arg(0x40,-0x8000,0x6063968);
    x022_wait(10);
    x022_actor_set_speed(0x3e,0x40000,0x20000);
    x022_actor_set_speed(0x3f,0x40000,0x20000);
    x022_actor_set_speed(0x40,0x40000,0x20000);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x3f00000,0x5600000);
    x022_wait(8);
    x022_actor_set_anim(0x40,2);
    x022_actor_walk_to(0x40,0x3f00000,0x5600000);
    x022_wait(8);
    x022_actor_set_anim(0x3f,2);
    x022_actor_walk_to(0x3f,0x3f00000,0x5600000);
    x022_wait(0x1e);
    x022_actor_run_script_arg(0x3e,-0x4000,0x6063968);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x3300000,0x5600000);
    x022_wait(8);
    x022_actor_run_script_arg(0x40,-0x4000,0x6063968);
    x022_actor_set_anim(0x40,2);
    x022_actor_walk_to(0x40,0x3300000,0x5600000);
    x022_wait(8);
    x022_actor_run_script_arg(0x3f,-0x4000,0x6063968);
    x022_actor_set_anim(0x3f,2);
    x022_actor_walk_to(0x3f,0x3300000,0x5600000);
    x022_wait(0x3c);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_boing(0x3d,2);
    x022_say(0x3d,0x80);
    x022_wait(10);
    pcVar2 = (code *)0x602a09c;
    uVar3 = 0xc03;
  }
  else {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x97f;
    x022_actor_turn_toward(0x3d,7);
    x022_say(0x3d,0x80);
    pcVar2 = (code *)0x6070000;
    uVar3 = 1;
  }
  (*pcVar2)(uVar3);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E944) void f_0605E944(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    f_06060314(0x79,0x606289c);
    f_06060314(0x7a,0x606289c);
    f_0606038C(0x7a);
    x002_flag_set(0x201);
  }
  return;
}

ORIG(0x0605E994) void f_0605E994(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xc03);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x3d4), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x970;
    x022_say(-1,0x80);
    x022_wait(1);
  }
  else {
    f_0605E944();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA04) void f_0605EA04(void)
{
  bool bVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = (int *)f_0606027C(0xdc);
  iVar3 = f_0606027C(0xdc);
  if (*(int *)(*piVar2 + *(short *)(iVar3 + 4) * 4) == 0x10) {
    bVar1 = (*(volatile u8 *)0x06063234) == '\x1e';
    (*(volatile u8 *)0x06063234) = (*(volatile u8 *)0x06063234) + '\x01';
    if (bVar1) {
      (*(volatile u8 *)0x06063234) = '\0';
      s1st_sound_cmd(0x202);
    }
  }
  return;
}

ORIG(0x0605EA64) void f_0605EA64(void)
{
  x002_cutscene_begin();
  x022_actor_set_anim(0x42,0);
  x022_actor_turn_toward(0x42,7);
  (*(volatile u32 *)0x06023B04) = 0x998;
  x022_say(0x42,0x80);
  x022_actor_turn_to(0x42,0);
  x022_actor_set_anim(0x42,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAC8) void f_0605EAC8(void)
{
  x002_cutscene_begin();
  x022_actor_set_anim(0x43,0);
  x022_actor_turn_toward(0x43,7);
  (*(volatile u32 *)0x06023B04) = 0x999;
  x022_say(0x43,0x80);
  x022_actor_turn_to(0x43,-0x4000);
  x022_actor_set_anim(0x43,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB30) void f_0605EB30(void)
{
  word *pwVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x002_flag_set(0x211);
  (*(volatile u8 *)0x06063234) = 0;
  x022_actor_run_script(0x3f,0x6062940);
  (*(volatile u32 *)0x06023B04) = 0x994;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x2b00000,-1,0x5100000,1);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xf000;
  pwVar1[1] = 0xe000;
  f_0605F330();
  f_0605F368();
  iVar2 = x022_actor_get(7);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(7,0x2b00000,0x4d00000);
  x022_say(0x3f,0x80);
  s1st_task_add(FN(0x0605EA04),0x100);
  f_0606038C(0xdc);
  f_0605F3B0();
  x002_flag_clear(0x211);
  x022_actor_stop(0x3f);
  x022_wait(5);
  x022_actor_turn_to(0x3f,-0x4000);
  x022_wait(10);
  x022_actor_turn_to(0x3f,-0x6000);
  x022_wait(10);
  x022_actor_turn_to(0x3f,-0x4000);
  x022_wait(10);
  x022_actor_balloon(0x3f,8);
  x022_actor_turn_to(0x3f,0x2000);
  x022_actor_hop(0x3f,2);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x2d00000,0x5100000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  iVar2 = x022_actor_get(7);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x2d00000,0x5300000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_boing(0x3f,3);
  f_0605F414();
  s1st_task_remove(FN(0x0605EA04));
  f_0606038C(0xdb);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x2d00000,0x5100000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x2900000,0x5100000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_turn_toward(0x3f,7);
  x022_actor_boing(0x3f,1);
  x022_say(0x3f,0x80);
  x022_actor_wait_script(0x3f);
  x022_actor_turn_to(0x3f,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED98) void f_0605ED98(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x992;
  x022_camera_yaw_to(0xb40000,0x32);
  x022_camera_follow(0x3e,1);
  x022_wait(0x1e);
  x022_say(0x3e,0x80);
  x022_actor_run_script(0x3e,0x60628e4);
  x022_camera_wait();
  x022_actor_wait_script(0x3e);
  x022_actor_balloon(0x3e,0);
  x022_actor_hop(0x3e,1);
  x022_actor_turn_toward(0x3e,7);
  x022_actor_boing(0x3e,2);
  x022_say(0x3e,0x80);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_actor_turn_to(0x3e,0x4000);
  x022_wait(0x14);
  x022_actor_run_script(0x3e,0x60628cc);
  (*(volatile u32 *)0x06023B04) = 0x992;
  x022_actor_boing(0x3e,2);
  x022_say(0x3e,0x80);
  x022_actor_wait_script(0x3e);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EF38) undefined4 f_0605EF38(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 == 0) {
    x006_texanim_pause(0,(uint)(iVar1 == 0));
    x006_texanim_pause(1,1);
    f_0605F10C();
    iVar1 = x002_flag_test(0xc03);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x3d,0x3900000,0x6500000);
      x022_actor_turn_to(0x3d,-0x8000);
    }
    iVar1 = f_0606027C(0xd3);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xd4);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xd5);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xd6);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xd7);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xd8);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xd9);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xda);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xdb);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xdc);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xdd);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xde);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xdf);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  else {
    iVar1 = f_0606027C(0xda);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xdb);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xdc);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xdd);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xde);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0xdf);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x022_cutscene_start(0x606312c);
    x022_set_talk(0x6063238);
    s1st_sound_cmd(0x27e);
    f_0605F128();
  }
  (*(volatile u8 *)0x060B8858) = 0x11;
  (*(volatile u8 *)0x060B8859) = 0x11;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F10C) int f_0605F10C(void)
{
  int iVar1;
  
  iVar1 = (*(code *)((u32)0x06070150))(0x41);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  return iVar1;
}

ORIG(0x0605F1DC) void f_0605F1DC(void)
{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    piVar1 = *(int **)(iVar3 * 4 + 0x6065d10);
    if (*(int *)(*piVar1 + *(short *)(piVar1 + 1) * 4) == 0x10) {
      iVar2 = (&(*(volatile u8 *)0x060632CC))[iVar3 * 2];
      (&(*(volatile u8 *)0x060632CC))[iVar3 * 2] = iVar2 + 1;
      if (3 < iVar2 + 1) {
        iVar2 = x002_flag_test(0x211);
        if (iVar2 != 0) {
          x002_flag_set(0x203);
          x002_flag_set(0x202);
          goto LAB_0605f256;
        }
        (&(*(volatile u8 *)0x060632CC))[iVar3 * 2] = 0;
      }
      f_06060314(*(undefined4 *)(iVar3 * 8 + 0x60632c8),
                 *(undefined4 *)((&(*(volatile u8 *)0x060632CC))[iVar3 * 2] * 4 + 0x6063340));
    }
LAB_0605f256:
    iVar3 = (int)(char)((char)iVar3 + '\x01');
    if (2 < iVar3) {
      return;
    }
  } while( true );
}

ORIG(0x0605F28C) void f_0605F28C(void)
{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar4 = 3;
  do {
    piVar2 = *(int **)(iVar4 * 4 + 0x6065d10);
    if (*(int *)(*piVar2 + *(short *)(piVar2 + 1) * 4) == 0x10) {
      iVar1 = x002_flag_test(0x203);
      if (iVar1 == 0) {
        puVar3 = (undefined4 *)(iVar4 * 8 + 0x60632c8);
        iVar1 = f_0606027C(*puVar3);
        *(undefined1 *)(iVar1 + 0x5c) = 3;
        f_06060314(*puVar3,*(undefined4 *)((&(*(volatile u8 *)0x060632CC))[iVar4 * 2] * 4 + 0x6063340));
      }
      else {
        iVar1 = f_0606027C(*(undefined4 *)(iVar4 * 8 + 0x60632c8));
        *(undefined1 *)(iVar1 + 0x5c) = 0;
      }
    }
    iVar4 = (int)(char)((char)iVar4 + '\x01');
  } while (iVar4 < 7);
  return;
}

ORIG(0x0605F330) void f_0605F330(void)
{
  int iVar1;
  
  x002_flag_set(0x211);
  do {
    x022_wait(1);
    iVar1 = x002_flag_test(0x202);
  } while (iVar1 == 0);
  return;
}

ORIG(0x0605F368) void f_0605F368(void)
{
  f_06060314(0xdc,0x6062dfc);
  f_06060314(0xdd,0x6062e78);
  f_06060314(0xde,0x6062efc);
  f_06060314(0xdf,0x6062f80);
  return;
}

ORIG(0x0605F3B0) void f_0605F3B0(void)
{
  f_06060314(0xd3,0x6062b34);
  (*(volatile u32 *)0x060632CC) = 0;
  x022_wait(0x1e);
  f_06060314(0xd4,0x6062b8c);
  (*(volatile u32 *)0x060632D4) = 3;
  x022_wait(0x1e);
  f_06060314(0xd5,0x6062b74);
  (*(volatile u32 *)0x060632DC) = 2;
  return;
}

ORIG(0x0605F414) void f_0605F414(void)
{
  x002_flag_clear(0x202);
  x002_flag_clear(0x203);
  f_06060314(0xdc,0x6063004);
  x022_wait(0xf);
  f_06060314(0xd6,0x6062c40);
  (*(volatile u32 *)0x060632E4) = 5;
  f_06060314(0xd7,0x6062bc4);
  (*(volatile u32 *)0x060632EC) = 4;
  f_06060314(0xd8,0x6062d74);
  (*(volatile u32 *)0x060632F4) = 7;
  f_06060314(0xd9,0x6062cdc);
  (*(volatile u32 *)0x060632FC) = 6;
  f_06060314(0xdd,0x6063004);
  x022_wait(0x1e);
  f_06060314(0xde,0x6063004);
  x022_wait(0x1e);
  f_06060314(0xdf,0x6063004);
  return;
}

ORIG(0x0605F558) undefined4 f_0605F558(void)
{
  int iVar1;
  
  f_0605F4C8();
  s1st_task_add(FN(0x0605FFF4),0x100);
  s1st_task_add(FN(0x06060FF8),0x100);
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 == 0) {
    iVar1 = f_0606027C(0x99);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606027C(0x9a);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  else {
    f_060626C8();
  }
  return 0;
}

ORIG(0x06062400) void f_06062400(void)
{
  uint uVar1;
  int iVar2;
  undefined2 uVar3;
  uint uVar4;
  uint uVar5;
  undefined2 *puVar6;
  uint uVar7;
  uint uVar8;
  
  uVar5 = 0;
  do {
    uVar8 = 0;
    puVar6 = (undefined2 *)(uVar5 * 0x100 + 0x606469c);
    do {
      if (uVar5 == 0) {
        uVar7 = 0;
        if (0x75 < (int)uVar8) {
          uVar7 = uVar8 - 0x75;
        }
        uVar1 = uVar8 - 0x20;
        if ((int)uVar1 < 0) {
          uVar1 = 0;
        }
        if (0x14 < (int)uVar1) {
          uVar1 = 0x14;
        }
        uVar4 = uVar8 - 0x10;
        if (0x18 < (int)uVar4) {
          uVar4 = 0x18;
        }
        if ((int)uVar4 < 0) {
          uVar4 = 0;
        }
      }
      else {
        uVar7 = 0;
        if (0x75 < (int)uVar8) {
          uVar7 = uVar8 - 0x75;
        }
        uVar4 = uVar8 - 10;
        if (0x18 < (int)uVar4) {
          uVar4 = 0x18;
        }
        if ((uVar8 & 1) == 0) {
          uVar4 = uVar4 - 2;
        }
        iVar2 = uVar8 - 0x10;
        if (iVar2 < 0) {
          iVar2 = uVar8 - 0xd;
        }
        uVar1 = (iVar2 >> 2) + 6;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        if ((uVar8 & 1) == 0) {
          uVar1 = uVar1 - 2;
        }
      }
      uVar7 = (uVar7 & 0x1f) << 10 | (uVar1 & 0x1f) << 5 | uVar4 & 0x1f | 0x8000;
      uVar3 = (undefined2)uVar7;
      if (uVar7 == 0x8000) {
        uVar3 = 0;
      }
      *puVar6 = uVar3;
      uVar8 = uVar8 + 1;
      puVar6 = puVar6 + 1;
    } while (0x7f >= (int)uVar8);
    uVar5 = uVar5 + 1 & 0xffff;
  } while (uVar5 <= (0x7f < (int)uVar8));
  return;
}

ORIG(0x06062610) void f_06062610(undefined4 param_1,uint param_2)
{
  int iVar1;
  
  (*(volatile u32 *)0x06065CC8) = (int)(param_2 + ((param_2 & 0x80000000) != 0)) >> 1;
  iVar1 = (*(volatile u32 *)0x06065CC8);
  if ((*(volatile u32 *)0x06065CC8) < 0) {
    iVar1 = (*(volatile u32 *)0x06065CC8) + 0xf;
  }
  (*(volatile u32 *)0x06065CC8) = (*(volatile u32 *)0x06065CC8) + (iVar1 >> 4) * -0x10;
  (*(volatile u32 *)0x06065CA4) = (*(volatile u32 *)0x060645A4);
  (*(volatile u32 *)0x06065CA8) = (*(volatile u32 *)0x0606489C) + (*(volatile u32 *)0x06065CC8) * 0x20;
  (*(volatile u32 *)0x06065CB0) = (0x10 - (*(volatile u32 *)0x06065CC8)) * 0x10;
  (*(volatile u32 *)0x06065CB4) = 0;
  (*(volatile u32 *)0x06065CBC) = (*(volatile u32 *)0x060645A4) + (0xf - (*(volatile u32 *)0x06065CC8)) * 0x20;
  (*(volatile u32 *)0x06065CC0) = (*(volatile u32 *)0x0606489C);
  (*(volatile u32 *)0x06065CC4) = (*(volatile u32 *)0x0606489C);
  (*(volatile u32 *)0x06065CC8) = (*(volatile u32 *)0x06065CC8) * 0x10;
  (*(volatile u32 *)0x06065CCC) = 0;
  (*(volatile u32 *)0x06065CD0) = 0;
  (*(volatile u32 *)0x06065CD4) = (*(volatile u32 *)0x0606489C);
  (*(volatile u32 *)0x06065CD8) = (*(volatile u32 *)0x0606489C);
  (*(volatile u32 *)0x06065CAC) = (*(volatile u32 *)0x06065CA8);
  (*(volatile u32 *)0x06065CDC) = s1st_tex_addr(0x2e);
  (*(volatile u32 *)0x06065CE0) = 0x100;
  (*(volatile u32 *)0x06065CE4) = 3;
  (*(volatile u32 *)0x06065CE8) = 0;
  return;
}

ORIG(0x060626C8) void f_060626C8(void)
{
  int iVar1;
  dword a2;
  dword a1;
  uint uVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060645A4) = s1st_vdp1_slot_alloc(iVar1,0x10,0x10,1,0,0x10);
  s1st_dsp_job_new(0x11,0x606454c,FN(0x060624E0),1);
  s1st_dsp_job_chain(0x22,0x6064574,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06064608) = s1st_vdp1_slot_alloc(iVar1,0x18,0x30,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0606489C) = s1st_vdp1_slot_alloc(iVar1,0x18,0x30,1,0,0x10);
  s1st_dsp_job_new(0x11,0x60645b0,FN(0x060624E0),1);
  s1st_dsp_job_chain(0x22,0x60645d8,0);
  a1 = 0x6065ca4;
  (*(volatile u32 *)0x06065CF0) = (*(volatile u32 *)0x06064608);
  (*(volatile u32 *)0x06065CEC) = (*(volatile u32 *)0x06064608);
  (*(volatile u32 *)0x06065CF4) = s1st_tex_addr(0x40);
  (*(volatile u32 *)0x06065CF8) = 0x480;
  (*(volatile u32 *)0x06065CFC) = 3;
  (*(volatile u32 *)0x06065D00) = 1;
  uVar2 = 0;
  f_06062400();
  do {
    a2 = 0;
    if (uVar2 == 0) {
      a2 = FN(0x06062610);
    }
    s1st_dsp_job_chain(0x33,a1,a2);
    uVar2 = uVar2 + 1;
    a1 = a1 + 0x18;
  } while (uVar2 < 4);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605EEB0(void);

ORIG(0x0605EEB0) int f_0605EEB0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x996;
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  *(*(u16 *volatile *)0x0603CA80) = 0xf000;
  x022_camera_yaw_to(0x5a0000,0x18);
  x022_wait(0x18);
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  x022_actor_wait_script(0x41);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605F128
void f_0605F128(void);

ORIG(0x0605F128) void f_0605F128(void)
{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    puVar2 = (undefined4 *)(iVar3 * 8 + 0x60632c8);
    uVar1 = f_0606027C(*puVar2);
    *(undefined4 *)(iVar3 * 4 + 0x6065d10) = uVar1;
    f_06060314(*puVar2,*(undefined4 *)(iVar3 * 4 + 0x6063318));
    iVar3 = (int)(char)((char)iVar3 + '\x01');
  } while (iVar3 < 7);
  iVar3 = 0;
  do {
    puVar2 = (undefined4 *)(iVar3 * 8 + 0x60632c8);
    f_0606038C(*puVar2);
    f_06060314(*puVar2,*(undefined4 *)(*(u32 *)(iVar3 * 8 + 0x60632cc) * 4 + 0x6063340));
    iVar3 = (int)(char)((char)iVar3 + '\x01');
  } while (iVar3 < 7);
  s1st_task_add(FN(0x0605F1DC),0x100);
  s1st_task_add(FN(0x0605F28C),0x100);
  return;
}


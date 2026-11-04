/* X1FUTTO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())0x060152A0)
#define s1st_dsp_job_new ((s32 (*)())0x06015174)
#define s1st_tex_addr ((s32 (*)())0x06013BEC)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F30C ((s32 (*)())0x0605F30C)
#define f_060603D0 ((s32 (*)())0x060603D0)
#define f_06060448 ((s32 (*)())0x06060448)
undefined4 f_0605E06C(void);
void f_0605E178(void);
void f_0605E7E4(void);
void f_0605E8A8(void);
void f_0605E978(void);
void f_0605ECF0(void);
void f_0605F0D4(int param_1);
void f_0605F174(int param_1);
void f_0605F218(int param_1);
undefined4 f_0605F3E4(void);
void f_06061CBC(void);
void f_06061EF8(int *param_1,int param_2);
void f_060621E0(undefined4 param_1,int param_2);
void f_060622D0(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  code *pcVar2;
  
  iVar1 = x002_flag_test(0xc1a);
  if (iVar1 == 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
      (*(volatile u8 *)0x060B82A4) = 0x2a;
      (*(volatile u8 *)0x060B8423) = 0x27;
      (*(volatile u8 *)0x060B869B) = 0x2b;
      (*(volatile u8 *)0x060B86DB) = 0x2b;
      (*(volatile u8 *)0x060B86EE) = 0x2c;
      (*(volatile u8 *)0x060B896C) = 0x29;
      (*(volatile u8 *)0x060B899B) = 0x26;
      (*(volatile u8 *)0x060B8A5E) = 0x25;
      (*(volatile u8 *)0x060B8B69) = 0x2d;
      (*(volatile u8 *)0x060B8CDD) = 0x24;
      (*(volatile u8 *)0x060B8D62) = 0x28;
      return 0;
    }
    iVar1 = x002_flag_test(0xc1b);
    if (iVar1 == 0) {
      x002_flag_clear(0x12f);
      f_0605E178();
      x002_flag_set(0xc1b);
      (*(volatile u8 *)0x060B82A4) = 0x2a;
      (*(volatile u8 *)0x060B8423) = 0x27;
      (*(volatile u8 *)0x060B869B) = 0x2b;
      (*(volatile u8 *)0x060B86DB) = 0x2b;
      (*(volatile u8 *)0x060B86EE) = 0x2c;
      (*(volatile u8 *)0x060B896C) = 0x29;
      (*(volatile u8 *)0x060B899B) = 0x26;
      (*(volatile u8 *)0x060B8A5E) = 0x25;
      (*(volatile u8 *)0x060B8B69) = 0x2d;
      (*(volatile u8 *)0x060B8CDD) = 0x24;
      (*(volatile u8 *)0x060B8D62) = 0x28;
      return 0;
    }
    pcVar2 = (code *)0x605e178;
  }
  else {
    x002_cutscene_begin();
    x022_cutscene_start(0x606295c);
    x022_set_talk(0x6062c14);
    pcVar2 = (code *)0x602a33c;
  }
  (*pcVar2)();
  (*(volatile u8 *)0x060B8CDD) = 0x24;
  (*(volatile u8 *)0x060B8A5E) = 0x25;
  (*(volatile u8 *)0x060B899B) = 0x26;
  (*(volatile u8 *)0x060B8423) = 0x27;
  (*(volatile u8 *)0x060B8D62) = 0x28;
  (*(volatile u8 *)0x060B896C) = 0x29;
  (*(volatile u8 *)0x060B82A4) = 0x2a;
  (*(volatile u8 *)0x060B869B) = 0x2b;
  (*(volatile u8 *)0x060B86DB) = 0x2b;
  (*(volatile u8 *)0x060B86EE) = 0x2c;
  (*(volatile u8 *)0x060B8B69) = 0x2d;
  return 0;
}

ORIG(0x0605E178) void f_0605E178(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_load_char_sprites(0x6062f1c,0x260000);
  s1st_load_wait();
  x022_actors_add(0x6062e44);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x41);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x20);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x2d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x45);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  (*(volatile u32 *)0x06023B04) = 0x967;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2b00000,0x5d00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x41);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x20);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x2d);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_speed(0x1f,0x40000,0x20000);
  x022_actor_set_speed(0x41,0x40000,0x20000);
  x022_actor_set_speed(0x20,0x40000,0x20000);
  x022_actor_set_speed(0x2d,0x40000,0x20000);
  x022_actor_walk_to(0x1f,0x2b00000,0x5f00000);
  x022_actor_walk_to(0x41,0x2b00000,0x5b00000);
  x022_actor_walk_to(0x20,0x2900000,0x5e00000);
  x022_actor_walk_to(0x2d,0x2900000,0x5c00000);
  x022_wait(10);
  x022_actor_run_script_arg(0x1f,0x4000,0x606353c);
  x022_actor_run_script_arg(0x41,0x4000,0x606353c);
  x022_actor_run_script_arg(0x20,0x4000,0x606353c);
  x022_actor_run_script_arg(0x2d,0x4000,0x606353c);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_run_script_tgt(0x1f,0x10007,0x6063528);
  x022_actor_run_script_tgt(0x41,0x10007,0x6063528);
  x022_actor_run_script_tgt(0x20,0x10007,0x6063528);
  x022_actor_run_script_tgt(0x2d,0x10007,0x6063528);
  x022_wait(0x14);
  x022_actor_set_anim(0x41,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x2d,3);
  x022_wait(0x14);
  x022_actor_turn_to(7,0x4000);
  x022_wait(10);
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_run_script_arg(0x1f,0x4000,0x606353c);
  x022_actor_run_script_arg(0x41,0x4000,0x606353c);
  x022_actor_run_script_arg(0x20,0x4000,0x606353c);
  x022_actor_run_script_arg(0x2d,0x4000,0x606353c);
  x022_wait(1);
  x022_camera_rotate(0,0xff9c0000,0x3c,0);
  x022_camera_move(0x3400000,0xff800000,0x5f00000,1);
  x022_camera_wait();
  x022_wait(0x50);
  x022_camera_rotate(0,0xff8d0000,0x3c,0);
  x022_camera_move(0x3400000,0xff800000,0x5f00000,1);
  x022_camera_wait();
  x022_wait(0x5a);
  x022_actor_boing(0x2d,2);
  x022_say(0x2d,0x80);
  x022_wait(10);
  x022_camera_rotate(0,0x2d0000,0x3c,0);
  x022_camera_move(0x4500000,0,0x5d00000,1);
  x022_camera_wait();
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x45);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_wait(10);
  x022_actor_set_speed(0x45,0x80000,0x40000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x4f00000,0x5300000);
  x022_wait(10);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x4900000,0x5900000);
  x022_wait(0x1e);
  x022_actor_set_speed(0x42,0x80000,0x40000);
  x022_actor_set_speed(0x43,0x80000,0x40000);
  x022_actor_set_speed(0x44,0x80000,0x40000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x4b00000,0x5c00000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_actor_run_script_tgt(0x42,0x10045,0x6063528);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x4800000,0x5d00000);
  x022_actor_wait_move(0x43);
  x022_actor_set_anim(0x43,1);
  x022_actor_run_script_tgt(0x43,0x10045,0x6063528);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x4500000,0x5c00000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44,1);
  x022_actor_run_script_tgt(0x44,0x10045,0x6063528);
  x022_wait(10);
  x022_actor_boing(0x42,3);
  x022_actor_hop(0x43,3);
  x022_actor_balloon(0x44,8);
  x022_wait(0x1e);
  x022_actor_boing(0x45,2);
  x022_say(0x45,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x45,3);
  x022_wait(0x1e);
  x022_actor_boing(0x42,2);
  x022_actor_boing(0x43,2);
  x022_actor_boing(0x44,2);
  x022_wait(0x14);
  x022_actor_set_speed(0x45,0x80000,0x40000);
  x022_actor_set_speed(0x42,0x80000,0x40000);
  x022_actor_set_speed(0x43,0x80000,0x40000);
  x022_actor_set_speed(0x44,0x80000,0x40000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x4f00000,0x4900000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x4f00000,0x4900000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x4f00000,0x4900000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x4f00000,0x4900000);
  x022_wait(0x3c);
  x022_actor_set_pos(0x45,0x10000000,0x10000000);
  x022_actor_set_pos(0x42,0x10000000,0x10000000);
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  x022_wait(10);
  x022_camera_rotate(0,0xa50000,0x3c,0);
  x022_camera_move(0x2900000,0,0x5d00000,1);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x41,3);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0x1f,0x10007,0x6063528);
  x022_actor_turn_toward(7,0x1f);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_wait(0x1e);
  x022_actor_turn_to(7,0x4000);
  x022_actor_walk_to(0x1f,0x2b00000,0x5d00000);
  x022_actor_walk_to(0x41,0x2b00000,0x5d00000);
  x022_actor_walk_to(0x20,0x2b00000,0x5d00000);
  x022_actor_walk_to(0x2d,0x2b00000,0x5d00000);
  x022_wait(10);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_actor_set_pos(0x2d,0x10000000,0x10000000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7E4) void f_0605E7E4(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xc1a);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9ba;
  }
  x022_say(0x8d9,0x80);
  x022_wait(1);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2700000,0x5e00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8A8) void f_0605E8A8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xc1a);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96d;
    x022_say(0x8d9,0x80);
    x022_wait(1);
    x022_actor_set_speed(7,0x40000,0x20000);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x5d00000,0x1d00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    x022_wait(1);
  }
  else {
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E978) void f_0605E978(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x2d0000,0x1e);
  x022_actor_turn_to(7,0x2000);
  x022_wait(0x14);
  f_060603D0(0,0x6063dd0);
  f_060603D0(1,0x6063e30);
  f_06060448(1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECF0) void f_0605ECF0(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,7);
  (*(volatile u32 *)0x06023B04) = 0x99a;
  x022_say(0x44,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x99c;
  }
  x022_say(0x44,0x80);
  x022_actor_turn_to(0x44,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F0D4) void f_0605F0D4(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_slAtan(*(int *)(param_1 + 0x30),*(int *)(param_1 + 0x28));
  *(word *)(param_1 + 8) = (short)iVar1 + 0x4000;
  return;
}

ORIG(0x0605F174) void f_0605F174(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_slAtan(*(int *)(param_1 + 0x30),*(int *)(param_1 + 0x28));
  *(word *)(param_1 + 8) = (short)iVar1 + 0x4000;
  return;
}

ORIG(0x0605F218) void f_0605F218(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_slAtan(*(int *)(param_1 + 0x30),*(int *)(param_1 + 0x28));
  *(word *)(param_1 + 8) = (short)iVar1 + 0x4000;
  return;
}

ORIG(0x0605F3E4) undefined4 f_0605F3E4(void)
{
  f_0605F30C();
  s1st_task_add(0x60600b0,0x100);
  s1st_task_add(0x60608b4,0x100);
  s1st_task_add(0x605f544,0x100);
  s1st_task_add(0x605f65c,0);
  f_060622D0();
  return 0;
}

ORIG(0x06061CBC) void f_06061CBC(void)
{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  ushort *puVar7;
  int iVar8;
  ushort *puVar9;
  
  iVar8 = 0;
  puVar9 = (ushort *)0x606434c;
  do {
    uVar6 = 0;
    puVar7 = puVar9;
    do {
      if (iVar8 == 0) {
        uVar4 = uVar6 + 0xb;
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        uVar5 = uVar6 & 1;
        if (uVar5 == 0) {
          uVar4 = uVar4 - 2;
        }
        uVar1 = uVar6;
        if ((int)uVar6 < 0) {
          uVar1 = uVar6 + 3;
        }
        uVar1 = ((int)uVar1 >> 2) + 3;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        if (uVar5 == 0) {
          uVar1 = uVar1 - 2;
        }
        uVar2 = uVar6;
        if ((int)uVar6 < 0) {
          uVar2 = uVar6 + 3;
        }
        uVar2 = ((int)uVar2 >> 2) + 6;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        if (uVar5 == 0) {
          uVar2 = uVar2 - 2;
        }
        uVar5 = uVar2;
        if ((int)uVar1 < 0) {
          uVar1 = uVar1 + 3;
        }
      }
      else {
        uVar1 = uVar6 - 0x40;
        if ((int)uVar1 < 0) {
          uVar1 = 0;
        }
        uVar2 = uVar1 + ((uVar1 & 0x80000000) != 0);
        uVar5 = (int)uVar2 >> 1;
        iVar3 = uVar1 * 3;
        if (iVar3 < 0) {
          iVar3 = iVar3 + 7;
        }
        uVar4 = iVar3 >> 3;
        uVar1 = uVar5;
        if ((int)uVar5 < 0) {
          uVar1 = uVar5 + 3;
        }
      }
      *puVar7 = (ushort)(((int)(((uVar4 & 0x80000000) != 0) + uVar4) >> 1 & 0x1fU) << 10) |
                (ushort)(((int)(((uVar2 & 0x80000000) != 0) + uVar5) >> 1 & 0x1fU) << 5) |
                (ushort)(uVar1 >> 2) & 0x1f | 0x8000;
      uVar6 = uVar6 + 1;
      puVar7 = puVar7 + 1;
    } while (0x7f >= (int)uVar6);
    puVar9 = puVar9 + 0x80;
    iVar8 = iVar8 + 1;
  } while (iVar8 <= (int)(uint)(0x7f < (int)uVar6));
  return;
}

ORIG(0x06061EF8) void f_06061EF8(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int a1;
  bool bVar6;
  
  a1 = param_1[8];
  iVar3 = param_1[9];
  if (param_2 == 0) {
    iVar2 = 0;
    bVar6 = a1 * iVar3 < 1;
    if (!bVar6) {
      do {
        iVar1 = iVar2 * 4;
        iVar2 = iVar2 + 1;
        *(undefined2 *)(*param_1 + iVar1) = 0;
        *(undefined2 *)(iVar1 + *param_1 + 2) = 0;
      } while (iVar2 < a1 * iVar3);
      bVar6 = a1 * iVar3 < 1;
    }
    if (!bVar6) {
      iVar2 = 0;
      do {
        iVar1 = iVar2 * 4;
        *(word *)(iVar1 + param_1[5]) = 0xf5;
        *(word *)(param_1[5] + iVar1 + 2) = 0x300;
        if (iVar2 < a1 * 2) {
          *(undefined2 *)(param_1[5] + iVar1 + 2) = 0x28;
          *(word *)(iVar1 + param_1[5]) = 0xfe;
        }
        if (a1 * (iVar3 + -1) <= iVar2) {
          *(undefined2 *)(param_1[5] + iVar1 + 2) = 10;
          *(undefined2 *)(iVar1 + param_1[5]) = 0x28;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < a1 * iVar3);
    }
  }
  else {
    iVar3 = 0;
    do {
      iVar2 = s1st___sdivsi3(param_2 * 2,a1);
      uVar4 = (param_2 * 2 - iVar2 * a1) + a1;
      iVar2 = s1st_rand16();
      iVar5 = uVar4 * 4;
      *(ushort *)(iVar5 + *param_1 + 2) = ((ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar2 = s1st_rand16();
      iVar1 = (uVar4 ^ 1) * 4;
      *(ushort *)(iVar1 + *param_1 + 2) = ((ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar2 = s1st_rand16();
      *(ushort *)(*param_1 + iVar5) = ((ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iVar2 = s1st_rand16();
      iVar3 = iVar3 + 1;
      *(ushort *)(*param_1 + iVar1) = ((ushort)iVar2 & 0xf) * 0x40 + 0x1080;
    } while (iVar3 < 1);
  }
  return;
}

ORIG(0x060621E0) void f_060621E0(undefined4 param_1,int param_2)
{
  int iVar1;
  
  iVar1 = param_2;
  if (param_2 < 0) {
    iVar1 = param_2 + 0x1f;
  }
  param_2 = param_2 + (iVar1 >> 5) * -0x20;
  (*(volatile u32 *)0x06065D8C) = (*(volatile u32 *)0x060641B0);
  (*(volatile u32 *)0x06065D90) = param_2 * 0x40 + (*(volatile u32 *)0x0606454C);
  (*(volatile u32 *)0x06065D98) = (0x20 - param_2) * 0x20;
  (*(volatile u32 *)0x06065D9C) = 0;
  (*(volatile u32 *)0x06065DA4) = (*(volatile u32 *)0x060641B0) + (0x1f - param_2) * 0x40;
  (*(volatile u32 *)0x06065DA8) = (*(volatile u32 *)0x0606454C);
  (*(volatile u32 *)0x06065DAC) = (*(volatile u32 *)0x0606454C);
  (*(volatile u32 *)0x06065DB0) = param_2 * 0x20;
  (*(volatile u32 *)0x06065DB4) = 0;
  (*(volatile u32 *)0x06065DB8) = 0;
  (*(volatile u32 *)0x06065D94) = (*(volatile u32 *)0x06065D90);
  (*(volatile u32 *)0x06065DBC) = s1st_tex_addr(0x47);
  (*(volatile u32 *)0x06065DC0) = (*(volatile u32 *)0x0606454C);
  (*(volatile u32 *)0x06065DC4) = s1st_tex_addr(0x1b);
  (*(volatile u32 *)0x06065DC8) = 0x400;
  (*(volatile u32 *)0x06065DCC) = 2;
  (*(volatile u32 *)0x06065DD0) = 0;
  return;
}

ORIG(0x060622D0) void f_060622D0(void)
{
  int iVar1;
  dword a2;
  dword a1;
  uint uVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06064124) = s1st_vdp1_slot_alloc(iVar1,0x10,0x10,1,0,0x10);
  s1st_dsp_job_new(0x11,0x60640cc,0x6061dcc,1);
  s1st_dsp_job_chain(0x22,0x60640f4,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060641B0) = s1st_vdp1_slot_alloc(iVar1,0x20,0x20,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060641EC) = s1st_vdp1_slot_alloc(iVar1,0x20,0x20,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0606454C) = s1st_vdp1_slot_alloc(iVar1,0x20,0x20,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06064554) = s1st_vdp1_slot_alloc(iVar1,0x20,0x20,1,0,0x10);
  s1st_dsp_job_chain(0x11,0x6064130,0x6061dcc);
  s1st_dsp_job_chain(0x11,0x6064158,0x606205c);
  s1st_dsp_job_chain(0x22,0x6064180,0);
  s1st_dsp_job_chain(0x22,0x60641bc,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06064278) = s1st_vdp1_slot_alloc(iVar1,0x40,0x20,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060642B4) = s1st_vdp1_slot_alloc(iVar1,0x40,0x20,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06064550) = s1st_vdp1_slot_alloc(iVar1,0x40,0x20,1,0,0x10);
  s1st_dsp_job_new(0x11,0x60641f8,0x6061ef8,1);
  s1st_dsp_job_new(0x11,0x6064220,0x6061dcc,1);
  s1st_dsp_job_chain(0x22,0x6064248,0);
  s1st_dsp_job_chain(0x22,0x6064284,0);
  f_06061CBC();
  a1 = 0x6065d5c;
  (*(volatile u32 *)0x06065D60) = (*(volatile u32 *)0x06064124);
  (*(volatile u32 *)0x06065D5C) = s1st_tex_addr(0x45);
  (*(volatile u32 *)0x06065D64) = s1st_tex_addr(0x44);
  (*(volatile u32 *)0x06065D64) = (*(volatile u32 *)0x06065D64) + 0x200;
  (*(volatile u32 *)0x06065D68) = 0x100;
  (*(volatile u32 *)0x06065D6C) = 2;
  (*(volatile u32 *)0x06065D70) = 1;
  (*(volatile u32 *)0x06065D78) = (*(volatile u32 *)0x060641B0);
  (*(volatile u32 *)0x06065D74) = s1st_tex_addr(0x48);
  (*(volatile u32 *)0x06065D7C) = (*(volatile u32 *)0x06064554);
  (*(volatile u32 *)0x06065D80) = 0x400;
  (*(volatile u32 *)0x06065D84) = 3;
  (*(volatile u32 *)0x06065D88) = 1;
  (*(volatile u32 *)0x06065E08) = (*(volatile u32 *)0x060641EC);
  (*(volatile u32 *)0x06065E04) = (*(volatile u32 *)0x06064554);
  (*(volatile u32 *)0x06065E0C) = s1st_tex_addr(0x46);
  (*(volatile u32 *)0x06065E10) = 0x400;
  (*(volatile u32 *)0x06065E14) = 3;
  (*(volatile u32 *)0x06065E18) = 1;
  (*(volatile u32 *)0x06065E20) = (*(volatile u32 *)0x060641EC);
  (*(volatile u32 *)0x06065E1C) = (*(volatile u32 *)0x06064554);
  (*(volatile u32 *)0x06065E24) = s1st_tex_addr(0x51);
  (*(volatile u32 *)0x06065E28) = 0x400;
  (*(volatile u32 *)0x06065E2C) = 3;
  (*(volatile u32 *)0x06065E30) = 1;
  (*(volatile u32 *)0x06065DD8) = (*(volatile u32 *)0x060642B4);
  (*(volatile u32 *)0x06065DD4) = s1st_tex_addr(0x4a);
  (*(volatile u32 *)0x06065DDC) = (*(volatile u32 *)0x06064550);
  (*(volatile u32 *)0x06065DE0) = 0x800;
  (*(volatile u32 *)0x06065DE4) = 3;
  (*(volatile u32 *)0x06065DE8) = 1;
  (*(volatile u32 *)0x06065DF0) = (*(volatile u32 *)0x06064278);
  (*(volatile u32 *)0x06065DEC) = (*(volatile u32 *)0x06064550);
  (*(volatile u32 *)0x06065DF4) = s1st_tex_addr(0x49);
  (*(volatile u32 *)0x06065DF8) = 0x800;
  (*(volatile u32 *)0x06065DFC) = 3;
  (*(volatile u32 *)0x06065E00) = 1;
  uVar2 = 1;
  do {
    a1 = a1 + 0x18;
    a2 = 0;
    if (uVar2 == 2) {
      a2 = 0x60621e0;
    }
    s1st_dsp_job_chain(0x33,a1,a2);
    uVar2 = uVar2 + 1;
  } while (uVar2 < 9);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E9FC(void);
int f_0605EA7C(void);
int f_0605EAF0(void);
int f_0605EB70(void);
int f_0605EBF0(void);
int f_0605EC70(void);
int f_0605ED7C(void);
int f_0605EDD8(void);
int f_0605EE38(void);
int f_0605EE98(void);
int f_0605EEF8(void);
int f_0605EF54(void);
int f_0605EFB4(void);
int f_0605F014(void);
int f_0605F074(void);

ORIG(0x0605E9FC) int f_0605E9FC(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9ae;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x993;
  }
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,-0x8000);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605EA7C) int f_0605EA7C(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,7);
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9af;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x994;
  }
  x022_say(0x3e,0x80);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605EAF0) int f_0605EAF0(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x40,7);
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b0;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x996;
  }
  x022_say(0x40,0x80);
  x022_actor_turn_to(0x40,-0x8000);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605EB70) int f_0605EB70(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,7);
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b1;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x997;
  }
  x022_say(0x41,0x80);
  x022_actor_turn_to(0x41,-0x8000);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605EBF0) int f_0605EBF0(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,7);
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b2;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x998;
  }
  x022_say(0x42,0x80);
  x022_actor_turn_to(0x42,-0x8000);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605EC70) int f_0605EC70(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,7);
  uVar1 = x002_force_nibble_get(0xbc);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x999;
  }
  x022_say(0x43,0x80);
  x022_actor_turn_to(0x43,-0x8000);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605ED7C) int f_0605ED7C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0,0x1e);
  x022_wait(0x14);
  x022_actor_run_script(7,0x6062670);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EDD8) int f_0605EDD8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0xb40000,0x1e);
  x022_wait(0x14);
  x022_actor_run_script(7,0x6062718);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EE38) int f_0605EE38(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0xb40000,0x1e);
  x022_wait(0x14);
  x022_actor_run_script(7,0x6062718);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EE98) int f_0605EE98(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0xb40000,0x1e);
  x022_wait(0x14);
  x022_actor_run_script(7,0x6062718);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EEF8) int f_0605EEF8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0,0x1e);
  x022_wait(0x14);
  x022_actor_run_script(7,0x6062670);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EF54) int f_0605EF54(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x5a0000,0x1e);
  x022_wait(0x14);
  x022_actor_run_script(7,0x60626a8);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EFB4) int f_0605EFB4(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x10e0000,0x1e);
  x022_wait(0x14);
  x022_actor_run_script(7,0x60626e0);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F014) int f_0605F014(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x10e0000,0x1e);
  x022_wait(0x14);
  x022_actor_run_script(7,0x60626e0);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F074) int f_0605F074(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x5a0000,0x1e);
  x022_wait(0x14);
  x022_actor_run_script(7,0x60626a8);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605F0F8(void);

ORIG(0x0605F0F8) undefined4 f_0605F0F8(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = s1st_rand16();
  iVar2 = s1st_rand16();
  (*(volatile u32 *)0x06062F94) = (iVar1 + iVar2) * -0xa0 + 0x6180000;
  iVar1 = s1st_rand16();
  iVar2 = s1st_rand16();
  (*(volatile u32 *)0x06062F98) = (iVar1 + iVar2) * -0x10 - 0x7c0000;
  iVar1 = s1st_rand16();
  iVar2 = s1st_rand16();
  (*(volatile u32 *)0x06062F9C) = (iVar1 + iVar2) * -0xa0 + 0x3e80000;
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605F198(void);

ORIG(0x0605F198) undefined4 f_0605F198(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = s1st_rand16();
  iVar2 = s1st_rand16();
  (*(volatile u32 *)0x06063018) = (iVar1 + iVar2) * -0xa0 + 0x44c0000;
  iVar1 = s1st_rand16();
  iVar2 = s1st_rand16();
  (*(volatile u32 *)0x0606301C) = (iVar1 + iVar2) * -0x20 - 0xd00000;
  iVar1 = s1st_rand16();
  iVar2 = s1st_rand16();
  (*(volatile u32 *)0x06063020) = (iVar1 + iVar2) * -0xa0 + 0x4c40000;
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605F23C(void);

ORIG(0x0605F23C) undefined4 f_0605F23C(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = s1st_rand16();
  iVar2 = s1st_rand16();
  (*(volatile u32 *)0x0606309C) = (iVar1 + iVar2) * -0x50 + 0x3fc0000;
  iVar1 = s1st_rand16();
  iVar2 = s1st_rand16();
  (*(volatile u32 *)0x060630A0) = (iVar1 + iVar2) * -0x20 - 0xa80000;
  iVar1 = s1st_rand16();
  iVar2 = s1st_rand16();
  (*(volatile u32 *)0x060630A4) = (iVar1 + iVar2) * -0x50 + 0x4740000;
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())0x06009D0C)
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define s1st_E590 ((s32 (*)())0x0600E590)
#define f_0605F4D4 ((s32 (*)())0x0605F4D4)
#define f_0605FFA4 ((s32 (*)())0x0605FFA4)
#define f_06060024 ((s32 (*)())0x06060024)
#define f_06060868 ((s32 (*)())0x06060868)
#undef f_0605F30C
void f_0605F30C(void);

ORIG(0x0605F30C) void f_0605F30C(void)
{
  
  (*(u8 *volatile *)0x06066E50) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((((int)(char)*(*(u8 *volatile *)0x06066E50) & 2U) == 0) || (((int)(char)*(*(u8 *volatile *)0x06066E50) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06066248) = 0x29210c;
    (*(volatile u16 *)0x06066040) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06066248) = 0x60a000c;
    (*(volatile u16 *)0x06066040) = (*(volatile u16 *)0x060A0008);
  }
  f_0605FFA4();
  f_06060024(0x6063188);
  f_06060868();
  f_0605F4D4(5,8,4);
  *(*(u8 *volatile *)0x06066E50) = *(*(u8 *volatile *)0x06066E50) & 0xf7;
  s1st_09D0C(1,3);
  s1st_DEC0(1);
  s1st_E590(0x43);
  s1st_set_sys_byte(1,0x15);
  s1st_A234(0,0);
  s1st_0D108(1,0xe);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())0x060057E0)
void f_0605F558(void);

ORIG(0x0605F558) void f_0605F558(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  dword *pdVar6;
  int *piVar7;
  
  if ((int)0x2000000 < (*(volatile s32 *)0x06063214)) {
    (*(volatile s32 *)0x06063214) = 0;
  }
  if ((*(volatile s32 *)0x0606320C) < (int)0xfe000000) {
    (*(volatile s32 *)0x0606320C) = 0;
  }
  if (0 < (*(volatile s32 *)0x06063210)) {
    (*(volatile s32 *)0x06063210) = 0;
  }
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x0606321A));
  iVar3 = 0;
  piVar7 = (int *)0x6066250;
  pdVar6 = (dword *)&(*(volatile u32 *)0x06066258);
  iVar5 = 0;
  sVar4 = 0;
  do {
    iVar2 = s1st_cos((int)(short)((*(volatile s16 *)0x06063218) + sVar4));
    sVar4 = sVar4 + 0x80;
    *piVar7 = (*(volatile s32 *)0x06063214) + iVar2 * 0x18;
    iVar2 = iVar3 * 0x10000;
    piVar7 = piVar7 + 3;
    iVar3 = iVar3 + 1;
    *(int *)(iVar5 + 0x6066254) = iVar2 + (*(volatile s32 *)0x0606320C) + iVar1 * 0x10;
    *pdVar6 = 0x10000;
    pdVar6 = pdVar6 + 3;
    iVar5 = iVar5 + 0xc;
  } while (iVar3 < 0xf0);
  (*(volatile s16 *)0x06063218) = (*(volatile s16 *)0x06063218) + 0xb6;
  (*(volatile s16 *)0x0606321A) = (*(volatile s16 *)0x0606321A) + 0x16c;
  (*(volatile u32 *)0x06063208) = (*(volatile u32 *)0x06063208) ^ 1;
  return;
}


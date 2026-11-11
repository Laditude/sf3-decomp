/* X1TAID00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_obj_set_script ((s32 (*)())0x06070414)
#define f_0605E0AC ((s32 (*)())FN(0x0605E0AC))
undefined4 f_0605E06C(void);
void f_0605E180(int param_1);
void f_0605E1C0(int param_1);
void f_0605E218(void);
void f_0605ECA8(int param_1);
void f_0605F088(void);
void f_0605F65C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  code *pcVar2;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 3) {
    pcVar2 = (code *)FN(0x0605ED30);
  }
  else {
    iVar1 = x002_flag_test(0x840);
    if (iVar1 != 0) {
      return 0;
    }
    pcVar2 = (code *)FN(0x0605E218);
  }
  (*pcVar2)();
  return 0;
}

ORIG(0x0605E180) void f_0605E180(int param_1)
{
  uint uVar1;
  int iVar2;
  
  uVar1 = s1st_cos((int)(*(volatile s16 *)0x06062B40));
  iVar2 = ((int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1) + 0x8000;
  *(int *)(param_1 + 0x1c) = iVar2;
  *(int *)(param_1 + 0x20) = iVar2;
  (*(volatile s16 *)0x06062B40) = (*(volatile s16 *)0x06062B40) + 0x800;
  return;
}

ORIG(0x0605E1C0) void f_0605E1C0(int param_1)
{
  uint uVar1;
  int iVar2;
  
  uVar1 = s1st_cos((int)(*(volatile s16 *)0x06062BB8));
  iVar2 = ((int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1) + 0x6666;
  *(int *)(param_1 + 0x1c) = iVar2;
  *(int *)(param_1 + 0x20) = iVar2;
  (*(volatile s16 *)0x06062BB8) = (*(volatile s16 *)0x06062BB8) + 0x800;
  return;
}

ORIG(0x0605E218) void f_0605E218(void)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  word *pwVar4;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6062d88,0x254000);
  s1st_load_wait();
  x022_cutscene_start(0x6062c20);
  x022_camera_move(0xd00000,-1,0x1100000,0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar4 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar4 = 0xa000;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar3 = x022_camera_obj();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  f_0605E0AC(0x20);
  iVar3 = x005_obj_alloc();
  (*(volatile u32 *)0x06063E88) = iVar3;
  if (iVar3 == 0) {
    s1st_debug_print(0x605e200,0x18,0x18);
  }
  else {
    *(dword *)(iVar3 + 0x58) = 0x6062b2c;
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    x005_obj_set_script((*(volatile u32 *)0x06063E88),0x6063010);
  }
  iVar3 = x005_obj_alloc();
  (*(volatile u32 *)0x06063E8C) = iVar3;
  if (iVar3 == 0) {
    s1st_debug_print(0x605e200,0x18,0x18);
  }
  else {
    *(dword *)(iVar3 + 0x58) = 0x6062b2c;
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    x005_obj_set_script((*(volatile u32 *)0x06063E8C),0x6063010);
  }
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_boing(0x16,1);
  x022_say(0x16,0x80);
  x022_wait(0x10);
  x022_actor_boing(0x17,1);
  x022_say(0x17,0x80);
  x022_wait(0x10);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actors_face_each_other(0x16,0x17);
  x022_wait(0x10);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x18);
  x022_actor_turn_to(0x16,0x4000);
  x022_actor_turn_to(0x17,0x4000);
  x022_actor_turn_to(0x3d,0x4000);
  x022_actor_turn_to(0x14,0x4000);
  x022_actor_set_pos(0x44,0x1700000,0x300000);
  iVar3 = x022_actor_get(0x44);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
  iVar3 = x022_actor_get(0x44);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
  iVar3 = x022_actor_get(0x44);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  s1st_sound_cmd(0x24f);
  x022_wait(0x10);
  x022_say(0x44,0x80);
  x022_wait(0x18);
  x005_camera_shake(0x20000,0x10);
  s1st_sound_cmd(0x274);
  x022_wait(0x30);
  x005_camera_shake(0,0);
  x022_wait(0x10);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x17,1);
  x022_wait(0xc);
  x022_actor_turn_to(0x1b,0x6000);
  x022_actor_turn_to(0x14,0x6000);
  x022_actor_turn_to(0x15,0x6000);
  x022_actor_turn_to(0x3d,0x6000);
  x022_actor_turn_to(0x16,0x6000);
  x022_actor_turn_to(0x17,0x6000);
  x022_wait(0x10);
  iVar3 = x022_camera_obj();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  x022_camera_move(0x1700000,0,0x300000,1);
  x022_camera_yaw_to(0xff5b0000,0x23);
  x022_camera_wait();
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfeaaaaab;
  x022_wait(0x10);
  x022_say(0x3d,0x80);
  x022_actor_run_script(0x1c,0x6062830);
  x022_actor_run_script(0x41,0x6062830);
  iVar3 = x022_actor_get(0x1c);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
  iVar3 = x022_actor_get(0x1c);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
  iVar3 = x022_actor_get(0x41);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
  iVar3 = x022_actor_get(0x41);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
  iVar3 = x022_actor_get(0x41);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x42);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x022_actor_set_anim(0x41,0);
  x022_actor_set_anim(0x42,0);
  x022_say(0x1c,0x80);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  x022_say(0x14,0x80);
  s1st_sound_cmd(0x24f);
  x022_actor_run_script(0x1c,0x606285c);
  x022_actor_run_script(0x41,0x606285c);
  x022_camera_set_speed(0x100000,0x80000);
  x022_camera_move(0x2700000,0xff600000,0x500000,1);
  x022_camera_yaw_to(0xaf0000,0x11);
  x022_wait(0x20);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfeaaaaab;
  s1st_sound_cmd(0x24b);
  x022_obj_set_script((*(volatile u32 *)0x06063E88),0x6062b44);
  x022_obj_set_script((*(volatile u32 *)0x06063E8C),0x6062bbc);
  iVar3 = x022_actor_get(0x1c);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x41);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_run_script(0x41,0x6063010);
  x022_actor_set_anim(0x41,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x41,2);
  x022_wait(10);
  x022_actor_run_script(0x41,0x60628ac);
  x022_actor_run_script(0x1c,0x60628ac);
  x022_wait(0x10);
  iVar3 = x022_actor_get(0x41);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) & 0xbf;
  iVar3 = x022_actor_get(0x1c);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) & 0xbf;
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x2900000,0xff800000,0x300000,1);
  x022_actor_wait_script(0x1c);
  x022_actor_set_anim(0x41,3);
  x022_actor_turn_to(0x1c,-0x8000);
  x022_wait(0x10);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  x022_wait(0x20);
  x022_actor_set_anim(0x41,4);
  x022_wait(0xc);
  iVar3 = x022_actor_get(0x1c);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(0x41);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x022_wait(0x18);
  x022_actor_turn_to(0x1c,0);
  x022_wait(0x10);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_say(0x1c,0x80);
  x022_wait(8);
  x022_actor_boing(0x1c,1);
  x022_wait(0x18);
  x022_actor_turn_to(0x1c,0x4000);
  x022_wait(0x18);
  x022_actor_turn_to(0x1c,-0x4000);
  x022_wait(0x10);
  x022_actor_balloon(0x1c,0);
  x022_actor_boing(0x1c,1);
  x022_wait(0x18);
  x022_say(0x1c,0x80);
  x022_camera_set_speed(0x100000,0x80000);
  x022_camera_move(0x1700000,0,0x300000,1);
  x022_camera_rotate(0xfff80000,0x410000,0x23,0);
  x022_wait(0x18);
  x022_camera_wait();
  x022_actor_boing(0x44,1);
  x022_wait(0x18);
  x022_actor_walk_to(0x44,0x1700000,0x2c0000);
  x022_actor_wait_move(0x44);
  x022_wait(0x20);
  x022_actor_boing(0x44,2);
  x022_wait(0x20);
  x022_actor_walk_to(0x44,0x1700000,0x280000);
  x022_actor_wait_move(0x44);
  x022_wait(0x18);
  x022_actor_walk_to(0x44,0x1700000,0x240000);
  x022_actor_wait_move(0x44);
  x022_camera_yaw_to(0xa80000,0x30);
  x022_wait(0x20);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfd555556;
  x022_wait(0x18);
  x022_actor_boing(0x1b,1);
  x022_wait(0x10);
  x022_say(0x1b,0x80);
  iVar3 = x022_actor_get(0x1b);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
  iVar3 = x022_actor_get(0x1b);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
  x022_actor_run_script(0x1b,0x6062970);
  x022_wait(0xc);
  x022_camera_yaw_to(0xff880000,0x30);
  x022_wait(0x10);
  x022_actor_wait_script(0x1b);
  x022_actor_run_script(0x1b,0x6062a00);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfeaaaaab;
  x022_actor_boing(0x44,2);
  x022_wait(0x18);
  x022_actor_set_speed(0x44,0x20000,0x10000);
  iVar3 = x022_actor_get(0x44);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x44,0x1700000,0x140000);
  x022_wait(8);
  x022_actor_run_script(0x44,0x6062aa0);
  x022_actor_balloon(0x1b,0);
  x022_wait(0x18);
  x022_actor_run_script(0x1b,0x6062a30);
  x022_actor_wait_script(0x1b);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfd000000;
  x022_wait(0x10);
  x022_actor_set_speed(0x1c,0x80000,0x40000);
  x022_actor_set_anim(0x1c,2);
  x022_actor_walk_to(0x1c,0x2300000,0x700000);
  x022_actor_wait_move(0x1c);
  x022_actor_set_anim(0x1c,1);
  x022_actor_turn_to(0x1c,-0x4000);
  x022_say(0x1c,0x80);
  x022_actor_balloon(0x1c,0);
  x022_actor_set_pos(0x42,0x2300000,0x700000);
  x022_wait(0x18);
  iVar3 = x022_actor_get(0x1c);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x42);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_set_anim(0x42,2);
  x022_wait(8);
  iVar3 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x022_actor_set_pos(0x3e,0x2100000,0x700000);
  x022_actor_turn_to(0x3e,0x4000);
  s1st_sound_cmd(0x22f);
  iVar3 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_run_script(0x3e,0x60639a4);
  x022_actor_set_speed(0x42,0x20000,0x10000);
  x022_actor_walk_to(0x42,0x2500000,0x700000);
  x022_wait(0x1e);
  x022_actor_walk_to(0x42,0x2700000,0x700000);
  x022_wait(0x16);
  x022_actor_set_pos(0x1c,0x2700000,0x700000);
  iVar3 = x022_actor_get(0x42);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x1c);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_boing(0x1c,1);
  x022_wait(0x20);
  x022_actor_turn_to(0x1c,0);
  x022_wait(0x10);
  x022_camera_set_speed(0x100000,0x80000);
  x022_camera_move(0x2700000,0xff800000,0x700000,1);
  x022_camera_rotate(0x80000,0x870000,0x18,0);
  x022_wait(0x10);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  iVar3 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x022_actor_set_pos(0x3f,0x2b00000,0xd00000);
  x022_actor_turn_to(0x3f,-0x8000);
  s1st_sound_cmd(0x22f);
  iVar3 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_run_script(0x3f,0x60639a4);
  x022_wait(0x10);
  iVar3 = x022_actor_get(0x40);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x022_actor_set_pos(0x40,0x2700000,0x300000);
  x022_actor_turn_to(0x40,0);
  s1st_sound_cmd(0x22f);
  iVar3 = x022_actor_get(0x40);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_run_script(0x40,0x60639a4);
  x022_wait(0x30);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  x022_camera_move(0xd00000,0xffa00000,0x1100000,0);
  *(*(u16 *volatile *)0x0603CA20) = *(*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_actor_boing(0x16,1);
  x022_wait(0x10);
  x022_say(0x16,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x002_flag_set(0x840);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECA8) void f_0605ECA8(int param_1)
{
  bool bVar1;
  int iVar2;
  byte bVar3;
  int a0;
  int iVar4;
  int iVar5;
  byte *pbVar6;
  int iVar7;
  
  iVar7 = 0;
  iVar2 = x022_actor_get(param_1);
  bVar1 = false;
  iVar5 = 0;
  pbVar6 = (byte *)(iVar2 + 0x5c);
  do {
    if (iVar5 == 5) {
      iVar7 = 7;
    }
    iVar4 = 0;
    iVar2 = iVar5 * 2 + iVar7 + 4;
    if (0 < iVar2) {
      do {
        a0 = 1;
        if (bVar1) {
          bVar3 = *pbVar6 & 0xfe;
        }
        else {
          a0 = 6 - iVar5;
          bVar3 = *pbVar6 | 1;
        }
        *pbVar6 = bVar3;
        x022_wait(a0);
        iVar4 = iVar4 + 1;
        bVar1 = (bool)(bVar1 ^ 1);
      } while (iVar4 < iVar2);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 6);
  return;
}

ORIG(0x0605F088) void f_0605F088(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x1c);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x3f,1);
  x022_wait(0x20);
  (*(volatile u32 *)0x06023B04) = 0x978;
  x022_say(0x1c,0x80);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3f,1);
  x022_wait(0x20);
  x022_actor_boing(0x16,1);
  x022_wait(0x10);
  x022_say(0x16,0x80);
  x022_actor_boing(0x3f,1);
  x022_wait(0x10);
  x022_say(0x1c,0x80);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x15,0x3e);
  x022_say(0x14,0x80);
  x022_wait(0x18);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3f,1);
  x022_wait(0x20);
  x022_actor_boing(0x1c,2);
  x022_wait(0x20);
  x022_say(0x1c,0x80);
  x022_actor_set_anim(0x3e,1);
  x022_wait(0x18);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,1);
  x022_wait(0x10);
  x022_say(0x3d,0x80);
  x022_wait(0x18);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x1c,1);
  x022_wait(0x10);
  x022_actor_set_anim(0x3e,1);
  x022_say(0x1c,0x80);
  x022_actor_boing(0x3f,1);
  x022_wait(0x1c);
  x022_actor_set_anim(0x3f,2);
  x022_wait(0x12);
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x1c);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_wait(8);
  x022_actor_turn_to(0x1c,0);
  x022_wait(0x10);
  x022_actor_turn_to(0x1c,0x2000);
  x022_wait(0x10);
  x022_actor_turn_to(0x1c,0);
  x022_wait(0x10);
  x022_actor_turn_to(0x1c,0x2000);
  x022_wait(8);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x17,1);
  x022_actor_boing(0x1b,1);
  x022_wait(0x30);
  x022_actor_set_anim(0x14,4);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x1c);
  x022_actor_boing(0x1c,1);
  x022_wait(0x18);
  x022_actor_set_anim(0x1c,4);
  x022_actor_wait_anim(0x1c);
  x022_wait(0x30);
  x022_actor_turn_toward(0x1c,0x3e);
  x022_wait(0x20);
  x022_actor_set_anim(0x3e,5);
  x022_actor_boing(0x3e,3);
  x022_wait(0x20);
  x022_actor_balloon(0x1c,0);
  x022_actor_boing(0x1c,1);
  x022_actor_boing(0x3e,3);
  x022_wait(0x18);
  x022_actor_set_anim(0x3e,1);
  x022_wait(4);
  iVar1 = x022_actor_get(0x1c);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x3f,1);
  x022_wait(0x18);
  x022_actor_turn_to(0x1c,0x4000);
  x022_actor_set_anim(0x3e,6);
  x022_wait(0x30);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x10);
  x022_say(0x3e,0x80);
  x022_wait(8);
  f_0605ECA8(0x3e);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_wait(0x20);
  x022_actor_boing(0x3f,2);
  x022_wait(0x30);
  x022_actor_boing(0x3f,2);
  x022_wait(0x30);
  x022_say(0x1c,0x80);
  x022_actor_boing(0x14,1);
  x022_wait(0x10);
  x022_say(0x14,0x80);
  x022_actor_boing(0x3f,1);
  x022_wait(0x20);
  x022_actor_boing(0x17,1);
  x022_wait(0x10);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_actor_boing(0x3f,2);
  x022_wait(0x30);
  x022_actors_face_each_other(0x16,0x17);
  x022_wait(0x10);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_say(0x16,0x80);
  x022_wait(0x18);
  x022_actor_set_anim(0x3f,2);
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x1c);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_speed(0x1c,0x20000,0x10000);
  x022_wait(0x10);
  x022_actor_set_anim(0x1c,2);
  x022_actor_walk_to(0x1c,0x1700000,0x300000);
  x022_wait(0x18);
  x022_actor_turn_to(0x16,-0x8000);
  x022_actor_turn_to(0x17,-0x8000);
  x022_actor_wait_move(0x1c);
  x022_actor_set_anim(0x1c,1);
  x022_actor_turn_to(0x1c,-0x8000);
  x022_wait(0x20);
  x022_actor_boing(0x1c,1);
  x022_wait(0x20);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x20);
  x022_actor_turn_toward(0x14,0x1c);
  x022_actor_turn_toward(0x15,0x1c);
  x022_wait(0x10);
  x022_actor_set_anim(0x1c,3);
  x022_actor_wait_anim(0x1c);
  x022_wait(0x10);
  x022_actor_turn_to(0x1c,0);
  x022_actor_boing(0x1c,1);
  x022_wait(0x10);
  x022_say(0x1c,0x80);
  x022_actor_boing(0x14,1);
  x022_wait(0x18);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x1c,4);
  x022_actor_wait_anim(0x1c);
  x022_say(0x1c,0x80);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_set_anim(0x1b,3);
  x022_actor_set_anim(0x1c,3);
  x022_actor_wait_anim(0x1c);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x1700000,0x900000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1700000,0x900000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x1700000,0x900000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_pos(0x16,0x10000000,0x10000000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x1700000,0x900000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_pos(0x17,0x10000000,0x10000000);
  x022_actor_set_anim(0x1b,2);
  x022_actor_walk_to(0x1b,0x1700000,0x900000);
  x022_actor_wait_move(0x1b);
  x022_actor_set_anim(0x1b,1);
  x022_actor_set_pos(0x1b,0x10000000,0x10000000);
  x022_actor_set_anim(0x1c,2);
  x022_actor_walk_to(0x1c,0x1700000,0x900000);
  x022_actor_wait_move(0x1c);
  x022_actor_set_anim(0x1c,1);
  x022_actor_set_pos(0x1c,0x10000000,0x10000000);
  return;
}

ORIG(0x0605F65C) void f_0605F65C(void)
{
  (*(volatile u32 *)0x06023B04) = 0x98c;
  x022_actor_boing(0x3e,1);
  x022_wait(0x20);
  x022_actor_set_anim(0x3e,6);
  x022_wait(0x14);
  x022_camera_yaw_to(0xffd00000,0x40);
  x022_wait(0x12);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,1);
  x022_wait(0x18);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_wait(0x20);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x16,1);
  x022_wait(0x10);
  x022_say(0x16,0x80);
  x022_actor_boing(0x3e,1);
  x022_wait(0x10);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x15,0x3e);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x3e,1);
  x022_wait(0x20);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,1);
  x022_wait(0x18);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,1);
  x022_wait(0x20);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x18);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x16,1);
  x022_wait(0x10);
  x022_say(0x16,0x80);
  x022_actor_boing(0x3e,2);
  x022_wait(0x30);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3e,2);
  x022_wait(0x20);
  x022_actor_boing(0x3e,1);
  x022_wait(0x18);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,6);
  x022_wait(0x26);
  x022_say(0x3e,0x80);
  x022_wait(8);
  f_0605ECA8(0x3e);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x30);
  x022_actor_turn_toward(0x14,0x8000);
  x022_actor_turn_toward(0x15,0x8000);
  x022_wait(0x18);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1700000,0x700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(0x10);
  x022_actor_boing(0x17,1);
  x022_wait(0x18);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_actor_boing(0x3d,1);
  x022_wait(0x18);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x15,0x4000);
  x022_wait(0x10);
  x022_say(0x15,0x80);
  x022_actor_turn_to(0x14,0x4000);
  x022_wait(0x10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_actor_turn_to(0x3d,0x4000);
  x022_wait(0x10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x1b,0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_set_anim(0x1b,3);
  x022_actor_wait_anim(0x1b);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x1700000,0x700000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1700000,0x700000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x1700000,0x700000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_pos(0x16,0x10000000,0x10000000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x1700000,0x700000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_pos(0x17,0x10000000,0x10000000);
  x022_actor_set_anim(0x1b,2);
  x022_actor_walk_to(0x1b,0x1700000,0x700000);
  x022_actor_wait_move(0x1b);
  x022_actor_set_anim(0x1b,1);
  x022_actor_set_pos(0x1b,0x10000000,0x10000000);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605ED30(void);

ORIG(0x0605ED30) void f_0605ED30(void)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  code *pcVar4;
  word *pwVar5;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6062fc0,0x24c000);
  s1st_load_wait();
  x022_cutscene_start(0x6062ed0);
  x022_camera_move(0x1700000,-1,0x500000,0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  pwVar5 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar5 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar5 = 0x9dde;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar3 = x022_camera_obj();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  x022_actor_run_script(0x1b,0x6062d98);
  x022_actor_run_script(0x3e,0x6062dc0);
  iVar3 = x022_actor_get(0x1b);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
  iVar3 = x022_actor_get(0x1b);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
  iVar3 = x022_actor_get(0x3e);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
  iVar3 = x022_actor_get(0x3e);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
  iVar3 = x022_actor_get(0x3e);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3e,2);
  iVar3 = x002_flag_test(0x842);
  if (iVar3 == 0) {
    x022_actor_set_pos(0x1c,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  else {
    iVar3 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    x022_actor_set_anim(0x3f,0);
  }
  s1st_sound_cmd(0xf);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_run_script(0x1b,0x6062de8);
  x022_actor_run_script(0x3e,0x6062de8);
  x022_actor_wait_script(0x1b);
  iVar3 = x002_flag_test(0x842);
  if (iVar3 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x975;
    x022_actor_boing(0x1c,((s32)(iVar3 == 1)));
    x022_wait(0x10);
    x022_say(0x1c,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x976;
  }
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x1b,3);
  x022_actor_wait_anim(0x1b);
  x022_say(0x1b,0x80);
  x022_actor_run_script(0x1b,0x6062e18);
  x022_actor_run_script(0x3e,0x6062e18);
  x022_wait(0x20);
  iVar3 = x022_actor_get(0x1b);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) & 0xbf;
  x022_wait(8);
  iVar3 = x002_flag_test(0x842);
  if (iVar3 == 1) {
    x022_actor_turn_to(0x1c,0x4000);
    x022_actor_set_speed(0x1c,0x20000,0x10000);
    iVar3 = x022_actor_get(0x1c);
    *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
    x022_actor_set_anim(0x1c,2);
    x022_actor_walk_to(0x1c,0x1500000,0x500000);
    x022_actor_wait_move(0x1c);
    x022_actor_set_anim(0x1c,1);
    x022_wait(1);
    iVar3 = x022_actor_get(0x1c);
    *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  }
  x022_camera_yaw_to(0xffc00000,0x50);
  x022_actor_wait_script(0x1b);
  iVar3 = x002_flag_test(0x842);
  if (iVar3 == 0) {
    x022_actor_turn_to(0x3e,-0x4000);
  }
  x022_actor_run_script(0x1b,0x6062e48);
  x022_wait(0x20);
  iVar3 = x002_flag_test(0x842);
  if (iVar3 == 1) {
    pcVar4 = (code *)FN(0x0605F088);
  }
  else {
    pcVar4 = (code *)FN(0x0605F65C);
  }
  (*pcVar4)();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}


/* X1SO_1FA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_unit_obj ((s32 (*)())0x0605450C)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605F154 ((s32 (*)())FN(0x0605F154))
#define f_0605F4FC ((s32 (*)())FN(0x0605F4FC))
#define f_0605F528 ((s32 (*)())FN(0x0605F528))
#define f_06060290 ((s32 (*)())FN(0x06060290))
#define f_06060308 ((s32 (*)())FN(0x06060308))
undefined4 f_0605E264(void);
undefined4 f_0605E364(int param_1);
undefined4 f_0605E448(int param_1);
void f_0605E52C(void);
void f_0605E70C(void);
void f_0605E7D0(void);
undefined4 f_0605E92C(void);
void f_0605E9CC(void);
void f_0605EA3C(void);
void f_0605EB04(void);
void f_0605EBFC(void);
void f_0605EDB0(void);

ORIG(0x0605E264) undefined4 f_0605E264(void)
{
  uint uVar1;
  int iVar2;
  
  uVar1 = s1st_rand16();
  (*(volatile u32 *)0x06061960) = ((int)uVar1 >> 4) +
                 (((int)uVar1 >> 4) / 0x2c + ((int)uVar1 >> 0x1f) +
                 (uint)((uVar1 & 0x80000000) != 0)) * -0x2c + 4;
  uVar1 = s1st_rand16();
  (*(volatile u32 *)0x060619EC) = ((int)uVar1 >> 4) +
                 (((int)uVar1 >> 4) / 0x2c + ((int)uVar1 >> 0x1f) +
                 (uint)((uVar1 & 0x80000000) != 0)) * -0x2c + 4;
  uVar1 = s1st_rand16();
  (*(volatile u32 *)0x06061A80) = ((int)uVar1 >> 4) +
                 (((int)uVar1 >> 4) / 0x2c + ((int)uVar1 >> 0x1f) +
                 (uint)((uVar1 & 0x80000000) != 0)) * -0x2c + 4;
  uVar1 = s1st_rand16();
  (*(volatile u32 *)0x06061B0C) = ((int)uVar1 >> 4) +
                 (((int)uVar1 >> 4) / 0x2c + ((int)uVar1 >> 0x1f) +
                 (uint)((uVar1 & 0x80000000) != 0)) * -0x2c + 4;
  iVar2 = s1st_rand_n(2);
  if (iVar2 < 1) {
    (*(volatile u32 *)0x060618D4) = 0xc0020000;
  }
  else {
    (*(volatile u32 *)0x060618D4) = 0xc0060000;
  }
  return 0;
}

ORIG(0x0605E364) undefined4 f_0605E364(int param_1)
{
  word wVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = s1st_rand16();
  (*(volatile u32 *)0x06061BE8) = ((int)uVar2 >> 4) +
                 (((int)uVar2 >> 4) / 0x2c + ((int)uVar2 >> 0x1f) +
                 (uint)((uVar2 & 0x80000000) != 0)) * -0x2c + 4;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)0x06061CFC) = ((int)uVar2 >> 4) +
                 (((int)uVar2 >> 4) / 0x2c + ((int)uVar2 >> 0x1f) +
                 (uint)((uVar2 & 0x80000000) != 0)) * -0x2c + 4;
  iVar3 = s1st_rand_n(2);
  if (iVar3 < 1) {
    *(dword *)(param_1 + 0x34) = 0x10000;
    *(dword *)(param_1 + 0x38) = 0x10000;
    (*(volatile u32 *)0x06061B88) = 0xc0;
    (*(volatile u32 *)0x06061C9C) = 0xc0;
    wVar1 = 0xfeab;
  }
  else {
    *(dword *)(param_1 + 0x34) = 0x20000;
    *(dword *)(param_1 + 0x38) = 0x20000;
    (*(volatile u32 *)0x06061B88) = 0x60;
    (*(volatile u32 *)0x06061C9C) = 0x60;
    wVar1 = 0xfd56;
  }
  (*(volatile u32 *)0x06061B78) = (int)(short)wVar1;
  (*(volatile u32 *)0x06061C8C) = (int)(short)wVar1;
  return 0;
}

ORIG(0x0605E448) undefined4 f_0605E448(int param_1)
{
  word wVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = s1st_rand16();
  (*(volatile u32 *)0x06061E60) = ((int)uVar2 >> 4) +
                 (((int)uVar2 >> 4) / 0x2c + ((int)uVar2 >> 0x1f) +
                 (uint)((uVar2 & 0x80000000) != 0)) * -0x2c + 4;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)0x06061F74) = ((int)uVar2 >> 4) +
                 (((int)uVar2 >> 4) / 0x2c + ((int)uVar2 >> 0x1f) +
                 (uint)((uVar2 & 0x80000000) != 0)) * -0x2c + 4;
  iVar3 = s1st_rand_n(2);
  if (iVar3 < 1) {
    *(dword *)(param_1 + 0x34) = 0x10000;
    *(dword *)(param_1 + 0x38) = 0x10000;
    (*(volatile u32 *)0x06061E00) = 0xc0;
    (*(volatile u32 *)0x06061F14) = 0xc0;
    wVar1 = 0xfeab;
  }
  else {
    *(dword *)(param_1 + 0x34) = 0x20000;
    *(dword *)(param_1 + 0x38) = 0x20000;
    (*(volatile u32 *)0x06061E00) = 0x60;
    (*(volatile u32 *)0x06061F14) = 0x60;
    wVar1 = 0xfd56;
  }
  (*(volatile u32 *)0x06061DF0) = (int)(short)wVar1;
  (*(volatile u32 *)0x06061F04) = (int)(short)wVar1;
  return 0;
}

ORIG(0x0605E52C) void f_0605E52C(void)
{
  int iVar1;
  int obj;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  obj = x008_unit_obj(0x14);
  iVar3 = 0;
  iVar4 = (int)(short)((uint)*(undefined4 *)((*(volatile u32 *)0x06063E10) + 0xc) >> 0x10);
  iVar5 = (int)(short)((uint)*(undefined4 *)((*(volatile u32 *)0x06063E10) + 0x14) >> 0x10);
  do {
    if ((*(volatile u32 *)0x06063E10) == *(int *)(iVar3 * 4 + 0x6063e18)) break;
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 10);
  sVar2 = (short)((s32)(*(short *)((*(volatile u32 *)0x06063E10) + 8)) >> 12);   /* the original calls SHC's shift helper 0x06020DF4 (>> 12) */
  if (sVar2 == 4) {
    iVar4 = (short)((uint)*(undefined4 *)(obj + 0xc) >> 0x10) + -0x20;
  }
  else if (sVar2 == -8) {
    iVar5 = (short)((uint)*(undefined4 *)(obj + 0x14) >> 0x10) + 0x20;
  }
  else if (sVar2 == -4) {
    iVar4 = (short)((uint)*(undefined4 *)(obj + 0xc) >> 0x10) + 0x20;
  }
  else if (sVar2 == 0) {
    iVar5 = (short)((uint)*(undefined4 *)(obj + 0x14) >> 0x10) + -0x20;
  }
  iVar3 = iVar3 + 0x3d;
  x002_cutscene_begin();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_stop(iVar3);
  x022_actor_run_script(iVar3,0x60621bc);
  x022_actor_set_anim(iVar3,0);
  x022_actor_balloon(iVar3,0);
  x022_wait(0x14);
  x022_actor_balloon(0x14,8);
  x022_wait(0x14);
  iVar1 = x022_actor_get(iVar3);
  *(undefined4 *)(iVar1 + 0x6c) = 0x3333;
  x022_actor_turn_toward(iVar3,0x14);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(iVar3,0x80);
  x022_actor_set_speed(iVar3,0x20000,0x10000);
  x022_actor_set_anim(iVar3,2);
  x022_actor_walk_to(iVar3,iVar4 << 0x10,iVar5 << 0x10);
  x022_actor_wait_move(iVar3);
  x022_actor_set_anim(iVar3,1);
  x022_actors_face_each_other(iVar3,0x14);
  x022_say(iVar3,0x80);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x002_flag_clear(0x8d8);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x14;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E70C) void f_0605E70C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  f_06060290(0x109,0x6063b80);
  f_06060290(0x10a,0x6063b20);
  f_06060308(0x109);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3900000,0x5100000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7D0) void f_0605E7D0(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3be);
  if (iVar1 == 1) {
    x002_prefetch_exit(5);
    f_06060290(0x108,0x6063b20);
    f_06060290(0x106,0x6063b80);
    f_06060308(0x108);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3900000,0x6300000);
    x022_wait(10);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99b;
    f_06060290(0x108,0x60615d4);
    f_06060290(0x106,0x60615f8);
    f_06060308(0x108);
    x022_actor_balloon(0x14,0);
    x022_wait(5);
    s1st_sound_cmd(0x20e);
    f_06060290(0x108,0x60615f8);
    f_06060290(0x106,0x60615d4);
    f_06060308(0x108);
    x022_wait(0x14);
    x022_say(-1,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E92C) undefined4 f_0605E92C(void)
{
  int iVar1;
  int iVar2;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3bd);
  if (iVar1 == 0) {
    iVar1 = 0x3d;
    f_0605F154();
    do {
      iVar2 = x022_actor_get(iVar1);
      if (iVar2 != 0) {
        f_0605F4FC(iVar2);
        *(int *)(iVar1 * 4 + 0x6063d24) = iVar2;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < 0x47);
    iVar1 = x022_actor_get(0x47);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  else {
    x022_cutscene_start(0x60623e4);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E9CC) void f_0605E9CC(void)
{
  int iVar1;
  code *pcVar2;
  
  iVar1 = x002_flag_test(0x3bd);
  if (iVar1 != 1) {
    x002_cutscene_begin();
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    iVar1 = x002_flag_test(0x8d6);
    if (iVar1 == 0) {
      pcVar2 = (code *)FN(0x0605EB04);
    }
    else {
      pcVar2 = (code *)FN(0x0605EA3C);
    }
    (*pcVar2)();
    x002_flag_set(0x8d8);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605EA3C) void f_0605EA3C(void)
{
  f_0605EBFC();
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x022_actor_boing(0x42,2);
  x022_wait(0x14);
  x022_say(0x42,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x47,2);
  x022_wait(0x14);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x42,2);
  x022_wait(0x14);
  x022_say(0x42,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x47,2);
  x022_wait(0x14);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x42,2);
  x022_wait(0x14);
  x022_say(0x42,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x47,2);
  x022_wait(0x14);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  f_0605EDB0();
  return;
}

ORIG(0x0605EB04) void f_0605EB04(void)
{
  f_0605EBFC();
  (*(volatile u32 *)0x06023B04) = 0x994;
  x022_actor_boing(0x42,2);
  x022_wait(0x14);
  x022_say(0x42,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x47,2);
  x022_wait(0x14);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x42,2);
  x022_wait(0x14);
  x022_say(0x42,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x47,2);
  x022_wait(0x14);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x42,2);
  x022_wait(0x14);
  x022_say(0x42,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x47,0x4000);
  x022_wait(10);
  x022_actor_turn_to(0x47,-0x4000);
  x022_wait(10);
  x022_actor_turn_toward(0x47,0x42);
  x022_wait(10);
  x022_actor_boing(0x47,2);
  x022_wait(0x14);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  f_0605EDB0();
  return;
}

ORIG(0x0605EBFC) void f_0605EBFC(void)
{
  int iVar1;
  
  x022_camera_yaw_to(0x2d0000,0x3c);
  x022_wait(0x3c);
  iVar1 = x022_actor_get(0x42);
  *(undefined4 *)(iVar1 + 0x6c) = 0;
  iVar1 = x022_actor_get(0x42);
  *(undefined4 *)(iVar1 + 0x70) = 0;
  x022_actor_run_script(0x42,0x6063000);
  x022_actor_set_pos(0x42,0x5100000,0x2d00000);
  x022_actor_turn_to(0x42,0x4000);
  x022_actor_boing(0x14,3);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x6100000,0x3700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x1000);
  x022_wait(0x14);
  x022_actor_balloon(0x14,8);
  x022_wait(0x1e);
  x022_camera_set_speed(0x40000,0x20000);
  iVar1 = x022_actor_get(0x47);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_camera_follow(0x47,1);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x71c;
  *(word *)(iVar1 + 2) = 0x3000;
  x022_camera_wait();
  x022_wait(0x28);
  x022_actor_set_speed(0x47,0x30000,0x10000);
  x022_actor_set_speed(0x42,0x30000,0x10000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x5500000,0x2b00000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x5900000,0x2d00000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_actor_set_anim(0x47,1);
  x022_actor_turn_toward(0x42,0x47);
  x022_actor_turn_toward(0x47,0x42);
  x022_wait(0x14);
  return;
}

ORIG(0x0605EDB0) void f_0605EDB0(void)
{
  int iVar1;
  
  x022_actor_boing(0x42,2);
  x022_wait(10);
  x022_actor_boing(0x47,2);
  x022_wait(10);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x5d00000,0x2cd0000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x5500000,0x2d00000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_turn_to(0x42,-0x4000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x4f00000,0x3300000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x4100000,0x3300000);
  x022_wait(10);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_follow(0x14,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x022_wait(0x1e);
  x022_actor_turn_to(0x42,-0x4000);
  iVar1 = x022_actor_get(0x42);
  *(dword *)(iVar1 + 0x6c) = 0x10000;
  x022_camera_wait();
  iVar1 = x022_actor_get(0x47);
  f_0605F528(iVar1);
  x022_actor_set_pos(0x47,0x10000000,0x10000000);
  x022_wait(0x1e);
  x022_actor_run_script(0x42,0x606161c);
  return;
}


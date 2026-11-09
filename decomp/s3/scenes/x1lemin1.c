/* X1LEMIN1.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E1A4 ((s32 (*)())FN(0x0605E1A4))
#define f_060606E8 ((s32 (*)())FN(0x060606E8))
void f_0605E238(void);
void f_0605FA88(void);
undefined4 f_0605FB90(void);
void f_0605FC78(void);
void f_0605FCEC(void);
void f_0605FE40(void);
int f_06060024(void);
void f_06060078(void);

ORIG(0x0605E238) void f_0605E238(void)
{
  int unaff_r8;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    (*(volatile u32 *)0x06023B04) = 0x98d;
    unaff_r8 = 0xf6;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    (*(volatile u32 *)0x06023B04) = 0x98e;
    unaff_r8 = 0xf0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x03') {
    (*(volatile u32 *)0x06023B04) = 0x98f;
    unaff_r8 = 0xb4;
  }
  x022_say(unaff_r8 + 0x800,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FA88) void f_0605FA88(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x970;
  x022_actors_face_each_other((*(volatile u32 *)0x06065CD0),0x47);
  x022_wait(5);
  x022_say(0x47,0x80);
  iVar1 = x022_ask_yes_no((*(volatile u32 *)0x06065CD0),0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x972;
  }
  x022_say(0x47,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FB90) undefined4 f_0605FB90(void)
{
  uint uVar1;
  
  x002_cutscene_begin();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    (*(volatile u32 *)0x06065CD4) = x022_actor_get(0);
    (*(volatile u32 *)0x06065CD0) = 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    (*(volatile u32 *)0x06065CD4) = x022_actor_get(0x14);
    (*(volatile u32 *)0x06065CD0) = 0x14;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x03') {
    (*(volatile u32 *)0x06065CD4) = x022_actor_get(7);
    (*(volatile u32 *)0x06065CD0) = 7;
  }
  f_060606E8((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12));
  s1st_task_add(FN(0x060601C8),0x100);
  f_0605E1A4();
  uVar1 = x002_force_nibble_get(0x9c);
  if ((uVar1 & 7) != 0) {
    x022_actor_set_pos(0x27,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605FC78) void f_0605FC78(void)
{
  x002_cutscene_begin();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    f_0605FCEC();
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    f_0605FE40();
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x03') {
    f_06060078();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FCEC) void f_0605FCEC(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x998;
  x022_camera_yaw_to(0x280000,0x28);
  x022_wait(0x28);
  x022_actor_set_speed(0,0x40000,0x20000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6b00000,0x6d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0,0x27);
  x022_wait(10);
  x022_say(0x27,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x27,3);
  x022_wait(10);
  x022_actor_turn_toward(0x27,0);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x27,2);
  x022_wait(0x14);
  x022_say_keep(0x27,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    x022_say(0x27,0x80);
    x022_wait(0x14);
    iVar1 = 3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99b;
    x022_say(0x27,0x80);
    x022_wait(0x14);
    iVar1 = 4;
  }
  x022_actor_set_anim(0,iVar1);
  x022_actor_wait_anim(0);
  x022_wait(10);
  x022_actor_boing(0x27,2);
  x022_wait(10);
  x022_actor_turn_to(0x27,0x5000);
  return;
}

ORIG(0x0605FE40) void f_0605FE40(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x9a0;
  x022_camera_yaw_to(0x280000,0x28);
  x022_wait(0x28);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x6b00000,0x6d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x14,0x27);
  x022_wait(10);
  x022_say(0x27,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x27,3);
  x022_wait(10);
  x022_actor_turn_toward(0x27,0x14);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x27,2);
  x022_wait(0x14);
  x022_say_keep(0x27,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a3;
  }
  x022_actor_boing(0x27,2);
  x022_wait(10);
  x022_say(0x27,0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x9a4;
  x022_actor_boing(0x27,2);
  x022_wait(10);
  x022_say(0x27,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x27,2);
  x022_wait(10);
  x022_say(0x27,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_join_force(0x27,1);
  x003_msg_arg_set(8,5);
  x022_actor_boing(0x27,2);
  x022_wait(10);
  x022_say(0x27,0x80);
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x14);
  x022_actor_set_speed(0x27,0x40000,0x20000);
  x022_actor_walk_to(0x27,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x27);
  x022_actor_set_pos(0x27,0x10000000,0x10000000);
  x002_flag_set(0xcad);
  return;
}

ORIG(0x06060024) int f_06060024(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x002_force_list(0,0);
  iVar2 = x002_flag_test(0x831);
  if (((iVar2 != 0) && (iVar2 = x002_flag_test(0x8f2), iVar2 != 0)) &&
     (iVar2 = x002_flag_test(0x8f3), iVar2 == 0)) {
    iVar1 = iVar1 + 1;
  }
  return 0x14 - iVar1;
}

ORIG(0x06060078) void f_06060078(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x99c;
  x022_camera_yaw_to(0x280000,0x28);
  x022_wait(0x28);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x6b00000,0x6d00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(7,0x27);
  x022_wait(10);
  x022_say(0x27,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x27,3);
  x022_wait(10);
  x022_actor_turn_toward(0x27,7);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x27,2);
  x022_wait(0x14);
  x022_say_keep(0x27,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    x022_say(0x27,0x80);
    x022_wait(0x14);
    iVar1 = 3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99b;
    x022_say(0x27,0x80);
    x022_wait(0x14);
    iVar1 = 4;
  }
  x022_actor_set_anim(7,iVar1);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_boing(0x27,2);
  x022_wait(10);
  x022_actor_turn_to(0x27,0x5000);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_060604BC(char param_1);

ORIG(0x060604BC) void f_060604BC(char param_1)
{
  int iVar1;
  int iVar3;
  int lo;
  int hi;

  iVar3 = 0;
  do {
    iVar1 = x022_actor_get(*(int *)(iVar3 * 4 + 0x606403c));
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x18);
  iVar3 = x022_actor_get(0x27);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  if (0xd < (int)param_1 - 1U) return;
  switch(param_1) {
  case 1:
    iVar3 = x022_actor_get(*(int *)0x606403c);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    break;
  case 6: lo = 1; hi = 6; goto range;
  case 7: lo = 7; hi = 11; goto range;
  case 8: lo = 12; hi = 13; goto range;
  case 9: lo = 14; hi = 15; goto range;
  case 10: lo = 16; hi = 17; goto range;
  case 11: lo = 18; hi = 19; goto range;
  case 12:
    iVar3 = 20;
    do {
      iVar1 = x022_actor_get(*(int *)(iVar3 * 4 + 0x606403c));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar3 = (int)(short)((short)iVar3 + 1);
    } while (iVar3 < 22);
    iVar3 = x022_actor_get(0x27);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    break;
  case 13:
    iVar3 = x022_actor_get(*(int *)0x6064094);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    break;
  case 14:
    iVar3 = x022_actor_get(*(int *)0x6064098);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    break;
  default:
    break;
  }
  return;
range:
  iVar3 = lo;
  do {
    iVar1 = x022_actor_get(*(int *)(iVar3 * 4 + 0x606403c));
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 <= hi);
}


/* X1ELTIN2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E4C8 ((s32 (*)())FN(0x0605E4C8))
#define f_0605FC68 ((s32 (*)())FN(0x0605FC68))
#define f_0605FD00 ((s32 (*)())FN(0x0605FD00))
#define f_0605FD78 ((s32 (*)())FN(0x0605FD78))
#define f_0606008C ((s32 (*)())FN(0x0606008C))
void f_0605E230(void);
void f_0605E338(void);
void f_0605E3BC(void);
undefined4 f_0605E440(void);
void f_0605E918(void);
void f_06061044(int param_1,dword param_2);
void f_060610FC(uint param_1,short param_2,short param_3);
void f_060612E8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
int f_060613E8(int param_1);

ORIG(0x0605E230) void f_0605E230(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FD00(0x157,0x60622dc);
    f_0605FD78(0x157);
    iVar1 = f_0605FC68(0x157);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605E338) void f_0605E338(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FD00(0x158,0x60622dc);
    f_0605FD78(0x158);
    iVar1 = f_0605FC68(0x158);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605E3BC) void f_0605E3BC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FD00(0x155,0x60622dc);
    f_0605FD78(0x155);
    iVar1 = f_0605FC68(0x155);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x201);
  }
  return;
}

ORIG(0x0605E440) undefined4 f_0605E440(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x8a2);
  if (iVar1 == 0) {
    f_0605E4C8();
    x002_flag_set(0x8a2);
  }
  else {
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x15,0x10000000,0x10000000);
    x022_actor_set_pos(0x1d,0x10000000,0x10000000);
    x022_actor_set_pos(0x20,0x10000000,0x10000000);
    x022_actor_set_anim(0x3d,2);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E918) void f_0605E918(void)
{
  int iVar1;
  code *pcVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x8d8;
  x022_wait(10);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_wait(10);
  x022_say(0x1d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_turn_toward(0x1d,0x20);
  x022_actor_turn_toward(0x20,0x1d);
  x022_wait(0x14);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x15,-0x8000);
  x022_actor_turn_to(0x1d,-0x8000);
  x022_actor_turn_to(0x20,-0x8000);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(10);
  x022_actor_turn_to(0x15,-0x8000);
  x022_actor_turn_to(0x14,-0x8000);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3f,0x14);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x97a;
  x022_say_keep(0x3f,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    x022_wait(10);
    x022_actor_turn_to(0x3f,-0x7000);
    x022_actor_boing(0x3d,2);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(0x14);
    x022_actor_set_anim(0x14,3);
    x022_actor_set_anim(0x15,3);
    x022_actor_set_anim(0x1d,3);
    x022_actor_set_anim(0x20,3);
    x022_actor_set_anim(0x3f,3);
    x022_actor_wait_anim(0x3f);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0x15,1);
    x022_actor_set_anim(0x1d,1);
    x022_actor_set_anim(0x20,1);
    x022_wait(0x14);
    x022_say(0x15,0x80);
    x022_wait(10);
    x022_actor_boing(0x3d,2);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    pcVar2 = (code *)0x602a0a8;
  }
  else {
    x022_actor_turn_to(0x3f,-0x7000);
    (*(volatile u32 *)0x06023B04) = 0x97e;
    x022_actor_boing(0x3d,2);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(0x14);
    x022_actor_set_anim(0x14,3);
    x022_actor_set_anim(0x15,3);
    x022_actor_set_anim(0x1d,3);
    x022_actor_set_anim(0x20,3);
    x022_actor_set_anim(0x3f,3);
    x022_actor_wait_anim(0x3f);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0x15,1);
    x022_actor_set_anim(0x1d,1);
    x022_actor_set_anim(0x20,1);
    x022_wait(0x14);
    x022_actor_boing(0x3d,2);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    pcVar2 = (code *)0x602a09c;
  }
  (*pcVar2)(0x8a5);
  (*(volatile u32 *)0x06023B04) = 0x980;
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,0x4000);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_camera_move(0x1b00000,-1,0x6b00000,1);
  x022_camera_wait();
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfeaaaaab;
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfe000000;
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_boing(0x1d,2);
  x022_wait(10);
  x022_say(0x1d,0x80);
  x022_wait(10);
  iVar1 = x002_flag_test(0x8b0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x983;
    x022_actor_turn_to(0x3d,0);
    x022_wait(10);
    x022_say(0x3d,0x80);
    iVar1 = 10;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x984;
    x022_actor_turn_to(0x3d,0);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(0x14);
    x022_actor_set_anim(0x15,3);
    x022_actor_wait_anim(0x15);
    x022_actor_set_anim(0x3f,3);
    x022_actor_wait_anim(0x3f);
    x022_actor_set_anim(0x1d,3);
    x022_actor_wait_anim(0x1d);
    x022_actor_set_anim(0x20,3);
    x022_actor_wait_anim(0x20);
    iVar1 = 0x14;
  }
  x022_wait(iVar1);
  return;
}

ORIG(0x06061044) void f_06061044(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa46;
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

ORIG(0x060610FC) void f_060610FC(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0xa45,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa44,0xa0,0x90,1);
  }
  return;
}

ORIG(0x060612E8) void f_060612E8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa46;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x060617B4) = 0;
  s1st_task_add(FN(0x06060108),0x100);
  (*(volatile u32 *)0x060625E0) = param_2;
  (*(volatile u32 *)0x060625E4) = param_3;
  (*(volatile u32 *)0x060625E8) = param_4;
  f_0606008C(0x60625e0);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x060625E4) = param_4;
  (*(volatile u32 *)0x060625E8) = param_3;
  f_0606008C(0x60625e0);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x06060108));
  return;
}

ORIG(0x060613E8) int f_060613E8(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x60625f4) + 0xa44;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E4C8
void f_0605E4C8(void);

ORIG(0x0605E4C8) void f_0605E4C8(void)
{
  undefined2 *puVar1;
  int iVar2;
  /* funcdiff: --stub 0605E918=0,06014260=0,06014090=0,06070000=0,060700E4=0,06070150=0x60e0000,0607018C=0,06070198=0,060701A4=0,060701B0=0,060701BC=0,060701E0=0,060701F8=0,06070210=0,0607024C=0 --nargs 0605E918=0,06014260=2,06014090=0,06070000=1,060700E4=2,06070150=1,0607018C=3,06070198=1,060701A4=3,060701B0=2,060701BC=1,060701E0=2,060701F8=2,06070210=2,0607024C=2 --stub-captured */
  /* the cutscene's engine calls stubbed as the pipeline does, plus the fade in (a real one waits for vblanks and both runs stop inside it at the step limit); the child cutscene at 0605E918 is stubbed (tested on its own: only its call is compared here) */
  x022_actor_set_pos(0x14,0x700000,0x7000000);
  x022_actor_turn_to(0x14,0x4000);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x1d,0x10000000,0x10000000);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  (*(volatile u32 *)0x06023B04) = 0x96b;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1000000,0x6d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,-0x8000);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_pos(0x3f,0x1000000,0x6d00000);
  x022_actor_set_pos(0x15,0x1000000,0x6d00000);
  x022_actor_set_pos(0x1d,0x1000000,0x6d00000);
  x022_actor_set_pos(0x20,0x1000000,0x6d00000);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  iVar2 = x022_actor_get(0x1d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  iVar2 = x022_actor_get(0x20);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x15,0xe00000,0x6d00000);
  x022_actor_walk_to(0x1d,0x1100000,0x6f00000);
  x022_actor_walk_to(0x20,0xf00000,0x6f00000);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x1200000,0x6d00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(5);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_anim(0x1d,1);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_to(0x3f,-0x7000);
  x022_actor_turn_to(0x15,-0x8000);
  x022_actor_turn_to(0x1d,-0x8000);
  x022_actor_turn_to(0x20,-0x8000);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(0x14);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x15,-0x8000);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_set_anim(0x15,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  iVar2 = x002_flag_test(0x81d);
  if (iVar2 == 0) {
    f_0605E918();
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x986;
    x022_say(0x3d,0x80);
    x022_wait(0x14);
  }
  (*(volatile u32 *)0x06023B04) = 0x985;
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  iVar2 = x022_actor_get(0x1d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  iVar2 = x022_actor_get(0x20);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x15,0x1000000,0x6d00000);
  x022_actor_walk_to(0x1d,0x1000000,0x6d00000);
  x022_actor_walk_to(0x20,0x1000000,0x6d00000);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x1000000,0x6d00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x1d,0x10000000,0x10000000);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  return;
}


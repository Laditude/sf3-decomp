/* X1ST2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E280 ((s32 (*)())FN(0x0605E280))
#define f_0605F684 ((s32 (*)())FN(0x0605F684))
#define f_0605F6FC ((s32 (*)())FN(0x0605F6FC))
void f_0605E06C(void);
void f_0605E108(void);
void f_0605E1C4(void);
void f_0605E2BC(void);
void f_0605E344(void);
void f_0605E414(void);
void f_0605E4D8(void);
void f_0605E59C(void);
void f_0605E660(void);
void f_0605E738(void);
undefined4 f_0605E810(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x979;
  x022_say(0x3f,0x80);
  x022_actor_turn_toward(0x3f,0x14);
  x022_wait(5);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x002_flag_set(0x280);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E108) void f_0605E108(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0x14);
  iVar1 = f_0605E280();
  if (iVar1 == 1) {
    iVar1 = x002_flag_test(0x3c3);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x97e;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9a0;
    }
  }
  else {
    iVar1 = x002_flag_test(0x3c3);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x980;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9a2;
    }
  }
  x022_say(0x41,0x80);
  x022_actor_turn_to(0x41,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1C4) void f_0605E1C4(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,0x14);
  iVar1 = f_0605E280();
  if (iVar1 == 1) {
    iVar1 = x002_flag_test(0x3c3);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x97f;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9a1;
    }
  }
  else {
    iVar1 = x002_flag_test(0x3c3);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x981;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9a3;
    }
  }
  x022_say(0x42,0x80);
  x022_actor_turn_to(0x42,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2BC) void f_0605E2BC(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,0x14);
  (*(volatile u32 *)0x06023B04) = 0x982;
  x022_say(0x43,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x984;
  }
  x022_say(0x43,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E344) void f_0605E344(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F684(0xb3,0x6061c0c);
  f_0605F6FC(0xb3);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4700000,0x5900000);
  x022_wait(10);
  x002_flag_set(0x941);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E414) void f_0605E414(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F684(0xb7,0x6061c6c);
  f_0605F6FC(0xb7);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4100000,0x6300000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4D8) void f_0605E4D8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F684(0xb6,0x6061c6c);
  f_0605F6FC(0xb6);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4300000,0x4f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E59C) void f_0605E59C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F684(0xb5,0x6061c6c);
  f_0605F6FC(0xb5);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3300000,0x6100000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E660) void f_0605E660(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x945);
  if (iVar1 != 0) {
    x002_flag_set(0x138);
    x002_cutscene_begin();
    x002_prefetch_exit(5);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    f_0605F684(0x2c5,0x6061c6c);
    f_0605F6FC(0x2c5);
    x022_wait(10);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3b00000,0x3d00000);
    x022_wait(10);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E738) void f_0605E738(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x945);
  if (iVar1 != 0) {
    x002_flag_set(0x138);
    x002_cutscene_begin();
    x002_prefetch_exit(0xb);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    f_0605F684(0x2c7,0x6061c6c);
    f_0605F6FC(0x2c7);
    x022_wait(10);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x2100000,0x3100000);
    x022_wait(10);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E810) undefined4 f_0605E810(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 1) {
    x022_cutscene_start(0x6060c88);
  }
  iVar1 = x002_flag_test(0x945);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x47,0x3d00000,0x3f00000);
    x022_actor_turn_to(0x47,0);
  }
  x002_cutscene_end();
  return 0;
}


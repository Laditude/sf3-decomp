/* X1SARA6.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F7BC ((s32 (*)())FN(0x0605F7BC))
#define f_0605F834 ((s32 (*)())FN(0x0605F834))
#define f_0605F8EC ((s32 (*)())FN(0x0605F8EC))
void f_0605E0B0(void);
void f_0605E500(void);
int f_0605EA00(void);
undefined4 f_0605EB00(void);

ORIG(0x0605E0B0) void f_0605E0B0(void)
{
  word wVar1;
  int iVar2;
  code *pcVar3;
  
  x002_cutscene_begin();
  iVar2 = x002_flag_test(0x412);
  if (iVar2 == 0) {
    x022_actor_turn_toward(0x41,0);
    (*(volatile u32 *)0x06023B04) = 0x96a;
    x022_say(0x41,0x80);
    iVar2 = x022_ask_yes_no(0,0);
    if (iVar2 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x96b;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x96c;
    }
    x022_say(0x41,0x80);
    wVar1 = 0xa000;
    pcVar3 = (code *)0x6070210;
  }
  else {
    iVar2 = x002_flag_test(0x435);
    if (iVar2 == 0) {
      iVar2 = x022_actor_get(0x43);
      *(undefined1 *)(iVar2 + 0x5d) = 0;
      iVar2 = x022_actor_get(0x44);
      *(undefined1 *)(iVar2 + 0x5d) = 0;
      iVar2 = x022_actor_get(0x45);
      *(undefined1 *)(iVar2 + 0x5d) = 0;
      iVar2 = x022_actor_get(0x46);
      *(undefined1 *)(iVar2 + 0x5d) = 0;
      s1st_sound_cmd(0xf0);
      x022_wait(0x14);
      s1st_sound_cmd(0xf);
      (*(volatile u32 *)0x06023B04) = 0x96d;
      x022_say(0x41,0x80);
      x022_wait(0x14);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
      x022_camera_follow(0x41,1);
      x022_actor_set_anim(0x41,2);
      x022_actor_walk_to(0x41,0x2440000,0x3a00000);
      x022_actor_wait_move(0x41);
      x022_actor_set_anim(0x41,1);
      x022_actor_turn_to(0x41,-0x4000);
      x022_wait(0x14);
      x022_actor_boing(0x41,2);
      x022_wait(0x14);
      f_0605F7BC(0x3b6,0x6060f54);
      f_0605F834(0x3b6);
      f_0605F8EC(0x3b6,0x10000000,0x10000000);
      x022_actor_set_anim(0x41,2);
      x022_actor_walk_to(0x41,0x2740000,0x3c00000);
      x022_actor_wait_move(0x41);
      x022_actor_set_anim(0x41,1);
      x022_actor_turn_to(0x41,-0x8000);
      *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfd000000;
      x022_camera_move(0x2440000,-1,0x3200000,1);
      x022_actor_run_script(0x43,0x605fe30);
      x022_actor_run_script(0x44,0x605ff30);
      x022_actor_run_script(0x45,0x6060028);
      x022_actor_run_script(0x46,0x6060128);
      x022_actor_wait_script(0x46);
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
      *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfe000000;
      x022_camera_follow(0x41,1);
      x022_camera_wait();
      x022_actor_turn_toward(0x41,0);
      x022_wait(0x1e);
      (*(volatile u32 *)0x06023B04) = 0x96e;
      x022_say(0x41,0x80);
      x002_flag_set(0x435);
      x002_flag_set(0x201);
      goto LAB_0605e35a;
    }
    (*(volatile u32 *)0x06023B04) = 0x96f;
    wVar1 = 0x80;
    pcVar3 = (code *)0x60700e4;
  }
  (*pcVar3)(0x41,(int)(short)wVar1);
LAB_0605e35a:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E500) void f_0605E500(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x435);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98a;
    x022_say(-1,0x80);
  }
  else {
    iVar1 = x002_flag_test(0x201);
    if (iVar1 == 0) {
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
      f_0605F7BC(0x3b6,0x6060f54);
      f_0605F834(0x3b6);
      f_0605F8EC(0x3b6,0x10000000,0x10000000);
      x002_flag_set(0x201);
    }
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA00) int f_0605EA00(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98a;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EB00) undefined4 f_0605EB00(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x435);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x41,0x2740000,0x3c00000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
    x002_flag_clear(0x201);
  }
  return 0;
}


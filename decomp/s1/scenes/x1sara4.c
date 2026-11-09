/* X1SARA4.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EE44 ((s32 (*)())FN(0x0605EE44))
#define f_060605F4 ((s32 (*)())FN(0x060605F4))
#define f_0606066C ((s32 (*)())FN(0x0606066C))
#define f_06060724 ((s32 (*)())FN(0x06060724))
void f_0605E0B8(int param_1,int param_2);
int f_0605F054(void);
int f_0605F108(void);
void f_0605F204(void);
void f_0605F2FC(void);
void f_0605F650(void);
undefined4 f_0605F73C(void);

ORIG(0x0605E0B8) void f_0605E0B8(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x060608D8) != 0) {
    x003_window_close_se((*(volatile u32 *)0x060608D8));
    (*(volatile u32 *)0x060608D8) = 0;
  }
  (*(volatile u32 *)0x060608D8) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x991,(*(volatile u32 *)0x060608D8),0,-1);
  x003_print_msg(0x992,(*(volatile u32 *)0x060608D8),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x060608D8),8,0xf);
  return;
}

ORIG(0x0605F054) int f_0605F054(void)
{
  short sVar1;
  int iVar2;
  
  x002_cutscene_begin();
  iVar2 = x022_actor_get(0);
  sVar1 = *(short *)(iVar2 + 8);
  iVar2 = (int)sVar1;
  if (iVar2 < 0) {
    iVar2 = -iVar2;
  }
  if (iVar2 < 0x2000) {
    x022_actor_turn_toward(0x47,0);
    f_0605EE44(0x47,0xa1f);
  }
  else {
    iVar2 = (int)(short)(sVar1 + 0xc000);
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    if (0x1fff < iVar2) {
      iVar2 = (int)(short)(sVar1 + 0x4000);
      if (iVar2 < 0) {
        iVar2 = -iVar2;
      }
      if (0x1fff < iVar2) goto LAB_0605f0c8;
    }
    x022_actor_turn_toward(0x47,0);
    (*(volatile u32 *)0x06023B04) = 0x970;
    x022_say(0x47,0x80);
  }
  x022_actor_turn_to(0x47,-0x8000);
LAB_0605f0c8:
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605F108) int f_0605F108(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x49,0);
  (*(volatile u32 *)0x06023B04) = 0x972;
  x022_say(0x49,0x80);
  x022_actor_turn_to(0x49,0x6000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F204) void f_0605F204(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x434);
  if (iVar1 == 0) {
    x002_prefetch_exit(2);
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
    f_060605F4(0x25d,0x6061aa0);
    f_060605F4(0x25c,0x6061a70);
    f_0606066C(0x25c);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x5c00000,0x5200000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  }
  else {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x98c;
    x022_say(1,0x80);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F2FC) void f_0605F2FC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x434);
  if (iVar1 == 0) {
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    f_060605F4(0x1a5,0x6061a70);
    f_0606066C(0x1a5);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x5f00000,0x4100000);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x022_wait(0xf);
    f_060605F4(0x1a5,0x6061aa0);
    f_060605F4(0x1a4,0x6061a70);
    f_0606066C(0x1a4);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x5f00000,0x3d00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,0);
    x022_wait(5);
    f_060605F4(0x1a4,0x6061aa0);
    f_0606066C(0x1a4);
    x022_actor_turn_to(0,-0x8000);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98c;
    x022_say(1,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F650) void f_0605F650(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x434);
  if (iVar1 == 0) {
    x002_prefetch_exit(1);
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
    f_060605F4(0x25b,0x6061aa0);
    f_060605F4(0x25a,0x6061a70);
    f_0606066C(0x25a);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2400000,0x5200000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98c;
    x022_say(1,0x80);
  }
  return;
}

ORIG(0x0605F73C) undefined4 f_0605F73C(void)
{
  int iVar1;
  
  x002_flag_set(0x201);
  f_06060724(0x4af,0x10000000,0x10000000);
  f_06060724(0x4b0,0x10000000,0x10000000);
  x022_actor_set_pos(0x47,0x10000000,0x10000000);
  iVar1 = x002_flag_test(0x433);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    x022_actor_set_pos(0x4b,0x10000000,0x10000000);
    iVar1 = 0x4c;
  }
  else {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    iVar1 = 0x3f;
  }
  x022_actor_set_pos(iVar1,0x10000000,0x10000000);
  iVar1 = x002_flag_test(0x434);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    iVar1 = x002_flag_test(0x411);
    if (iVar1 == 0) {
      x022_actor_set_pos(0x4d,0x2700000,0x5100000);
      x022_actor_run_script_tgt(0x4d,0,0x60613dc);
      x022_actor_set_speed(0x4d,0x80000,0x30000);
    }
  }
  return 0;
}


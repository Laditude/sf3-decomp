/* X1GDI6.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F1B4 ((s32 (*)())FN(0x0605F1B4))
#define f_0605F22C ((s32 (*)())FN(0x0605F22C))
void f_0605E07C(void);
void f_0605E184(void);
int f_0605E29C(void);
int f_0605E30C(void);
undefined4 f_0605E37C(void);
void f_0605E440(void);

ORIG(0x0605E07C) void f_0605E07C(void)
{
  int iVar1;
  byte bVar2;
  
  iVar1 = x002_flag_test(0x423);
  bVar2 = iVar1 == 1;
  iVar1 = x002_flag_test(0x424);
  if (iVar1 == 1) {
    bVar2 = bVar2 + 1;
  }
  iVar1 = x002_flag_test(0x425);
  if (iVar1 == 1) {
    bVar2 = bVar2 + 1;
  }
  iVar1 = x002_flag_test(0x426);
  if (iVar1 == 1) {
    bVar2 = bVar2 + 1;
  }
  iVar1 = x002_flag_test(0x427);
  if (iVar1 == 1) {
    bVar2 = bVar2 + 1;
  }
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    if (bVar2 < 3) {
      (*(volatile u32 *)0x06023B04) = 0x983;
      x022_say(0x42,0x80);
      x022_actor_run_script(0x42,0x6060494);
      x022_actor_wait_script(0x42);
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x98f;
    }
    x022_say(0x42,0x80);
    x002_flag_set(0x280);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x985;
    x022_say(0x42,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E184) void f_0605E184(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F1B4(0x82,0x605fd38);
  f_0605F22C(0x82);
  s1st_sound_cmd(0x23e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1300000,0x3900000);
  x002_flag_set(0x11a);
  x002_flag_set(0x101);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E29C) int f_0605E29C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,0);
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_set_class(0x47,4, 0x999, 0x990);
  x022_actor_turn_to(0x47,-0x8000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E30C) int f_0605E30C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x48,0);
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x48,0x68, 0x9c6, 0x990);
  x022_actor_turn_to(0x48,-0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E37C) undefined4 f_0605E37C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0);
  s1st_sound_cmd(0x22b);
  f_0605E440();
  iVar1 = x002_flag_test(0x423);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x424);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x425);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x426);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x427);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E440) void f_0605E440(void)
{
  int iVar1;
  code *pcVar2;
  dword dVar3;
  dword dVar4;
  
  s1st_debug_print(0x605e434,0,0xf);
  iVar1 = x022_actor_get(0);
  s1st_debug_print_dec(*(int *)(iVar1 + 0x34),0,0x10);
  iVar1 = x002_flag_test(0x45e);
  if (iVar1 == 1) {
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x49,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_run_script_tgt(0x49,0,0x60601c0);
    dVar3 = 0x80000;
    pcVar2 = (code *)0x607015c;
    dVar4 = 0x40000;
  }
  else {
    dVar3 = 0x10000000;
    pcVar2 = (code *)0x60701a4;
    dVar4 = dVar3;
  }
  (*pcVar2)(0x49,dVar3,dVar4);
  return;
}


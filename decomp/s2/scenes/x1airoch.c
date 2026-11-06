/* X1AIROCH.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F328 ((s32 (*)())0x0605F328)
#define f_060609AC ((s32 (*)())0x060609AC)
int f_0605E074(void);
void f_0605E160(void);
void f_0605E1F4(void);
void f_0605E2F8(void);
void f_0605E5A0(int param_1,int param_2);

ORIG(0x0605E074) int f_0605E074(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F328(0x3d,0xa21);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E160) void f_0605E160(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0x14);
  (*(volatile u32 *)0x06023B04) = 0x97d;
  x022_say(0x3e,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x97f;
  }
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3e,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1F4) void f_0605E1F4(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,0x14);
  (*(volatile u32 *)0x06023B04) = 0x983;
  x022_say(0x42,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x985;
  }
  x022_say(0x42,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2F8) void f_0605E2F8(void)
{
  u32 pipe_frame[28];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  
  f_060609AC(((undefined1 *)((u8 *)pipe_frame + 0x0)),0x605e2b0,0xe);
  x002_cutscene_begin();
  x022_actor_set_pos(0x14,0x5a00000,0x5400000);
  x022_actors_add((int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
  x002_flag_clear(0x901);
  (*(volatile u32 *)0x06023B04) = 0x986;
  iVar3 = x022_actor_get(0x43);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0xa000;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x44,3);
  x022_actor_wait_anim(0x44);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x14,3);
  s1st_sound_cmd(0x100);
  s1st_wait_frames(0x40);
  x022_actor_run_script(0x43,0x60615c0);
  iVar3 = x022_actor_get(0x43);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  s1st_jingle_wait();
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x43,3);
  x022_say(0x43,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x43,0x14);
  x022_actor_turn_toward(0x44,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x43);
  x022_wait(10);
  x022_say(0x44,0x80);
  x022_actor_set_anim(0x43,3);
  x022_actor_wait_anim(0x43);
  x022_say(0x43,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_actor_set_anim(0x43,3);
  x022_actor_wait_anim(0x43);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x6600000,0x5200000);
  x022_wait(0x14);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x5900000,0x51c0000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44,1);
  x022_actor_turn_toward(0x14,0x43);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x6600000,0x5000000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5900000,0x51c0000);
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  x022_actor_wait_move(0x14);
  x022_actor_turn_toward(0x14,0x3d);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5A0) void f_0605E5A0(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06060BB8) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06060BB8));
    (*(volatile u32 *)0x06060BB8) = 0;
  }
  (*(volatile u32 *)0x06060BB8) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x993,(*(volatile u32 *)0x06060BB8),0,-1);
  x003_print_msg(0x994,(*(volatile u32 *)0x06060BB8),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06060BB8),8,0xf);
  return;
}


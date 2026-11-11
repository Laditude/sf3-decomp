/* X1B_LAND.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_060605EC ((s32 (*)())FN(0x060605EC))
#define f_06060664 ((s32 (*)())FN(0x06060664))
#define f_06060C34 ((s32 (*)())FN(0x06060C34))
void f_0605E06C(void);
void f_0605E0D8(void);
void f_0605E144(void);
void f_0605E230(void);
void f_0605E354(void);
void f_0605E478(void);
void f_0605E55C(void);
void f_0605E620(void);
void f_0605E6E4(void);
void f_0605E7AC(void);
void f_0605E870(void);
void f_0605E934(void);
void f_0605E9F8(void);
void f_0605EABC(void);
int f_0605EB90(void);
undefined4 f_0605EC3C(void);
void f_0605ED5C(void);
void f_0605EDB8(void);
void f_0605F740(int param_1);
void f_060610F8(undefined4 param_1,uint param_2);
void f_06061394(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4d,0x14);
  (*(volatile u32 *)0x06023B04) = 0x9ab;
  x022_say(0x4d,0x80);
  x022_actor_turn_to(0x4d,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0D8) void f_0605E0D8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4d,0x14);
  (*(volatile u32 *)0x06023B04) = 0x9ac;
  x022_say(0x4d,0x80);
  x022_actor_turn_to(0x4d,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E144) void f_0605E144(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) - 0xcccc;
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) - 0xcccc;
  x022_actor_set_pos(0x14,0x6100000,0x4900000);
  x022_actor_set_speed(0x14,0xc0000,0x60000);
  x022_actor_run_script(0x14,0x60614d0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_walk_to(0x14,0x5e00000,0x4900000);
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xffec0000;
  x022_wait(0x14);
  x022_actor_wait_script(0x14);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x1c) = 0x10000;
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x20) = 0x10000;
  return;
}

ORIG(0x0605E230) void f_0605E230(void)
{
  int iVar1;
  
  f_060605EC(0x1ed,0x6061618);
  f_06060664(0x1ed);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) - 0xcccc;
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) - 0xcccc;
  x022_actor_set_pos(0x14,0x5d00000,0x4600000);
  x022_actor_set_speed(0x14,0xa0000,0x50000);
  x022_actor_run_script(0x14,0x60614d0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_walk_to(0x14,0x5b00000,0x4700000);
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xffec0000;
  f_060605EC(0x1ed,0x6061644);
  x022_wait(0x14);
  x022_actor_wait_script(0x14);
  f_06060664(0x1ed);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x1c) = 0x10000;
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x20) = 0x10000;
  return;
}

ORIG(0x0605E354) void f_0605E354(void)
{
  undefined2 *puVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_actor_set_pos(0x14,0x6b00000,0x3900000);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_060605EC(0x2e3,0x6061538);
  f_06060664(0x2e3);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x6b00000,0x3500000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  f_060605EC(0x2e3,0x60615a8);
  f_06060664(0x2e3);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E478) void f_0605E478(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_060605EC(0x1ed,0x6061618);
  f_06060664(0x1ed);
  x022_actor_set_speed(0x14,0x80000,0x40000);
  x022_actor_walk_to(0x14,0x5d00000,0x4680000);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xffec0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  x022_actor_run_script(0x14,0x6061504);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E55C) void f_0605E55C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xd);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060605EC(0x2e3,0x6061538);
  f_06060664(0x2e3);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x6b00000,0x3900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E620) void f_0605E620(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060605EC(0x14f,0x6062ce8);
  f_06060664(0x14f);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2900000,0x3700000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6E4) void f_0605E6E4(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060605EC(0x2c4,0x6062c88);
  f_06060664(0x151);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4a00000,0x4300000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7AC) void f_0605E7AC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060605EC(0x150,0x6062ce8);
  f_06060664(0x150);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3500000,0x2900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E870) void f_0605E870(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060605EC(0x151,0x6062ce8);
  f_06060664(0x151);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3f00000,0x2700000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E934) void f_0605E934(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060605EC(0x152,0x6062ce8);
  f_06060664(0x152);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4700000,0x3500000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9F8) void f_0605E9F8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  f_060605EC(0x141,0x6062ce8);
  f_06060664(0x141);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4d00000,0x5300000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EABC) void f_0605EABC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_060605EC(0x159,0x6062ce8);
  f_060605EC(0x15a,0x6062c88);
  f_06060664(0x15a);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5b00000,0x3e00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB90) int f_0605EB90(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  x022_camera_follow(0x14,1);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4c00000,0x300000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_wait(0x50);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EC3C) undefined4 f_0605EC3C(void)
{
  short sVar1;
  int iVar2;
  code *pcVar3;
  
  x002_cutscene_begin();
  x022_actor_set_pos(0x4e,0x10000000,0x10000000);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x1d,0x10000000,0x10000000);
  iVar2 = x022_actor_get(0x4f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x002_flag_test(0x81b);
  if (iVar2 == 0) {
    x022_set_talk(0x6061c88);
  }
  iVar2 = x002_flag_test(0x860);
  if (iVar2 == 0) {
    f_0605EDB8();
  }
  iVar2 = x002_flag_test(0x860);
  if (iVar2 == 1) {
    x022_actor_set_pos(0x3d,0x2100000,0x3f00000);
    x022_actor_set_pos(0x3e,0x2100000,0x3d00000);
    x022_actor_turn_to(0x3d,0x4000);
    x022_actor_turn_to(0x3e,0x4000);
  }
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 0xc) {
    pcVar3 = (code *)FN(0x0605E230);
  }
  else if (sVar1 < 0xd) {
    if (sVar1 != 0xb) goto LAB_0605ecf4;
    pcVar3 = (code *)FN(0x0605E144);
  }
  else {
    if (sVar1 != 0xd) goto LAB_0605ecf4;
    pcVar3 = (code *)FN(0x0605E354);
  }
  (*pcVar3)();
LAB_0605ecf4:
  (*(volatile u8 *)0x060B84F4) = 0x3e;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605ED5C) void f_0605ED5C(void)
{
  short sVar1;
  
  (*(volatile s16 *)0x06061EDE) = (*(volatile s16 *)0x06061EDE) + 1;
  (*(volatile s16 *)0x06061EDC) = (*(volatile s16 *)0x06061EDC) + 1;
  if ((*(volatile s16 *)0x06061EDC) < (short)0x23a) {
    sVar1 = *(short *)((*(volatile u32 *)0x0603CA80) + 2) - 0xb6;
    *(short *)((*(volatile u32 *)0x0603CA80) + 2) = sVar1;
    *(short *)((*(volatile u32 *)0x0603CA20) + 2) = sVar1;
  }
  else {
    s1st_task_remove(FN(0x0605ED5C));
  }
  return;
}

ORIG(0x0605EDB8) void f_0605EDB8(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_set_pos(0x14,0xf00000,0x3f00000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move((*(volatile u32 *)0x06061E14) << 0x10,0xff880000,(*(volatile u32 *)0x06061E18) << 0x10,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  iVar2 = 1;
  s1st_task_add(FN(0x0605ED5C),0x100);
  x022_camera_set_speed(0x80000,0x40000);
  do {
    x022_camera_move(*(int *)(iVar2 * 8 + 0x6061e14) << 0x10,0xff880000,
                     (&(*(volatile u32 *)0x06061E18))[iVar2 * 2] << 0x10,1);
    x022_camera_wait();
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0x19);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x2500000,0,0x3e00000,1);
  x022_camera_wait();
  x022_wait(0x50);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2500000,0x3e00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x4000);
  x022_wait(10);
  x022_actor_set_pos(0x15,0x2500000,0x3e00000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2700000,0x3c00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_turn_to(0x15,-0x4000);
  x022_actor_set_pos(0x4e,0x2500000,0x3e00000);
  x022_actor_set_anim(0x4e,2);
  x022_actor_walk_to(0x4e,0x2700000,0x4000000);
  x022_actor_wait_move(0x4e);
  x022_actor_set_anim(0x4e,1);
  x022_actor_turn_to(0x4e,-0x4000);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_actor_turn_to(0x3d,0x4000);
  x022_actor_turn_to(0x3e,0x4000);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x4e);
  x022_actor_turn_toward(0x4e,0x15);
  x022_wait(10);
  x022_actor_turn_to(0x15,-0x4000);
  x022_actor_turn_to(0x4e,-0x4000);
  x022_wait(10);
  x022_say(0x4e,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_wait(10);
  x022_actor_turn_to(0x3d,0x4000);
  x022_actor_turn_to(0x3e,0x4000);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x4e,0x15);
  x022_actor_turn_toward(0x15,0x4e);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x15,-0x4000);
  x022_actor_turn_to(0x4e,-0x4000);
  x022_wait(10);
  x022_actor_boing(0x15,1);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x14,0x4000);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x4e,0x14);
  x022_wait(10);
  x022_camera_follow(0x14,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xc000;
  x022_actor_set_speed(0x4e,0x20000,0x10000);
  x022_actor_set_speed(0x15,0x20000,0x10000);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x4e,2);
  x022_actor_walk_to(0x4e,0x2a00000,0x4000000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2a00000,0x3c00000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2b00000,0x3e00000);
  x022_actor_set_anim(0x4e,2);
  x022_actor_walk_to(0x4e,0x2a00000,0x4000000);
  x022_actor_wait_move(0x4e);
  x022_actor_set_anim(0x4e,1);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2a00000,0x3c00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2b00000,0x3e00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,-0x4000);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x4e,0x14);
  x022_wait(10);
  x022_actor_boing(0x15,1);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x4e,3);
  x022_actor_wait_anim(0x4e);
  x022_wait(10);
  x022_say(0x4e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_boing(0x3e,3);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x4000);
  x022_actor_turn_to(0x15,-0x4000);
  x022_actor_turn_to(0x4e,-0x4000);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_actor_turn_to(0x3d,0x4000);
  x022_actor_turn_to(0x3e,0x4000);
  x022_wait(10);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x2100000,0x3f00000);
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x2100000,0x3d00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x4000);
  x022_actor_turn_to(0x15,-0x4000);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_portrait_preload(0x15);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  s1st_sound_cmd(0x218);
  x022_actor_hop(0x3d,1);
  x022_actor_hop(0x3e,1);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,1);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x4e,0x14);
  x022_wait(10);
  x022_actor_boing(0x4e,2);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x4e);
  x022_actor_turn_toward(0x15,0x4e);
  x022_wait(10);
  x022_actor_set_anim(0x4e,3);
  x022_actor_wait_anim(0x4e);
  x022_wait(10);
  x022_say(0x4e,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x4000);
  x022_actor_turn_to(0x4e,-0x4000);
  x022_actor_turn_to(0x15,-0x4000);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  x022_wait(0x2d);
  x022_actor_set_pos(0x1d,0x2b00000,0x3e00000);
  x022_actor_turn_to(0x1d,-0x4000);
  iVar2 = x022_actor_get(0x1d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x2900000,0x3e00000);
  x022_actor_wait_move(0x1d);
  x022_actor_set_anim(0x1d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x1d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_turn_toward(0x15,0x1d);
  x022_actor_turn_toward(0x4e,0x1d);
  x022_wait(10);
  x022_actor_turn_toward(0x1d,0x14);
  x022_wait(10);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(10);
  x022_actor_turn_toward(0x4e,0x14);
  x022_actor_turn_toward(0x14,0x4e);
  x022_wait(10);
  s1st_sound_cmd(0x200);
  x022_actor_balloon(0x15,6);
  x022_actor_balloon(0x4e,6);
  x022_actor_balloon(0x14,6);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x1d);
  x022_actor_turn_toward(0x4e,0x1d);
  x022_actor_turn_toward(0x15,0x1d);
  x022_wait(10);
  x022_actor_boing(0x1d,2);
  x022_wait(10);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x4e,0x14);
  x022_wait(10);
  x022_say(0x4e,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x4e);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x1d,0x14);
  x022_actor_set_speed(0x4e,0x30000,0x10000);
  x022_actor_set_speed(0x15,0x30000,0x10000);
  x022_actor_set_speed(0x1d,0x30000,0x10000);
  iVar2 = x022_actor_get(0x4e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  iVar2 = x022_actor_get(0x1d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x4e,2);
  x022_actor_walk_to(0x4e,0x2b00000,0x3e00000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2b00000,0x3e00000);
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x2b00000,0x3e00000);
  x022_actor_wait_move(0x1d);
  x022_actor_set_anim(0x1d,1);
  x022_actor_set_pos(0x4e,0x10000000,0x10000000);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x1d,0x10000000,0x10000000);
  x002_flag_set(0x860);
  return;
}

ORIG(0x0605F740) void f_0605F740(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if ((*(volatile u16 *)0x06061EE0) == 0) {
    (*(volatile s32 *)0x06061EE4) = 0;
  }
  uVar1 = s1st_cos((int)(short)(*(volatile u16 *)0x06061EE0));
  iVar2 = uVar1 * 0x80 + 0x1900000;
  *(int *)(param_1 + 0x14) = iVar2;
  *(int *)(param_1 + 0x44) = iVar2;
  *(dword *)(param_1 + 0x24) = ((int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1) + 0x8000;
  if (0x4000 < (*(volatile u16 *)0x06061EE0)) {
    if ((*(volatile s32 *)0x06061EE4) < 0x60) {
      *(dword *)(param_1 + 0x24) = (*(volatile s32 *)0x06061EE4) * -0x2aa + 0x10000;
      (*(volatile s32 *)0x06061EE4) = (*(volatile s32 *)0x06061EE4) + 1;
    }
    else {
      *(undefined4 *)(param_1 + 0x24) = 0;
    }
  }
  if ((*(volatile u16 *)0x06061EE0) < 0x7001) {
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  else {
    *(dword *)(param_1 + 0x10) = 0xd8f00000;
  }
  (*(volatile u16 *)0x06061EE0) = (*(volatile u16 *)0x06061EE0) + 0x80;
  return;
}

ORIG(0x060610F8) void f_060610F8(undefined4 param_1,uint param_2)
{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  (*(volatile u32 *)0x06064888) =
       param_2 + ((int)param_2 / 0x18 + ((int)param_2 >> 0x1f) + (uint)((param_2 & 0x80000000) != 0)
                 ) * -0x18;
  (*(volatile u32 *)0x06064864) = (*(volatile u32 *)0x06062DA0);
  (*(volatile u32 *)0x06064868) = (*(volatile u32 *)0x06064888) * 0x30 + (*(volatile u32 *)0x06063124);
  (*(volatile u32 *)0x06064870) = (0x18 - (*(volatile u32 *)0x06064888)) * 0x18;
  (*(volatile u32 *)0x06064880) = (*(volatile u32 *)0x06063124);
  (*(volatile u32 *)0x06064884) = (*(volatile u32 *)0x06063124);
  (*(volatile u32 *)0x06064874) = 0;
  (*(volatile u32 *)0x0606487C) = (*(volatile u32 *)0x06062DA0) + (0x17 - (*(volatile u32 *)0x06064888)) * 0x30;
  (*(volatile u32 *)0x06064888) = (*(volatile u32 *)0x06064888) * 0x18;
  (*(volatile u32 *)0x0606488C) = 0;
  (*(volatile u32 *)0x06064890) = 0;
  (*(volatile u32 *)0x0606486C) = (*(volatile u32 *)0x06064868);
  (*(volatile u32 *)0x06064894) = s1st_tex_addr(0x57);
  (*(volatile u32 *)0x06064898) = (*(volatile u32 *)0x06063124);
  (*(volatile u32 *)0x0606489C) = s1st_tex_addr(0x1e);
  (*(volatile u32 *)0x060648A0) = 0x240;
  (*(volatile u32 *)0x060648A4) = 1;
  (*(volatile u32 *)0x060648A8) = 0;
  (*(volatile u32 *)0x060648B0) = (*(volatile u32 *)0x06062DA0);
  (*(volatile u32 *)0x060648AC) = s1st_tex_addr(0x57);
  (*(volatile u32 *)0x060648B4) = s1st_tex_addr(0x4c);
  (*(volatile u32 *)0x060648B8) = 0x240;
  (*(volatile u32 *)0x060648BC) = 2;
  (*(volatile u32 *)0x060648C0) = 1;
  (*(volatile u32 *)0x060648C8) = (*(volatile u32 *)0x06062E04);
  (*(volatile u32 *)0x060648C4) = s1st_tex_addr(0x4f);
  (*(volatile u32 *)0x060648CC) = s1st_tex_addr(0x50);
  (*(volatile u32 *)0x060648D0) = 0x240;
  (*(volatile u32 *)0x060648D4) = 2;
  (*(volatile u32 *)0x060648D8) = 1;
  (*(volatile u32 *)0x060648E0) = (*(volatile u32 *)0x06062E04);
  (*(volatile u32 *)0x060648DC) = s1st_tex_addr(0x4f);
  (*(volatile u32 *)0x060648E4) = s1st_tex_addr(0x4d);
  (*(volatile u32 *)0x060648E4) = (*(volatile u32 *)0x060648E4) + 0x480;
  (*(volatile u32 *)0x060648E8) = 0x240;
  (*(volatile u32 *)0x060648EC) = 2;
  (*(volatile u32 *)0x060648F0) = 1;
  (*(volatile u32 *)0x060648F8) = (*(volatile u32 *)0x06062E40);
  (*(volatile u32 *)0x060648F4) = s1st_tex_addr(0x58);
  (*(volatile u32 *)0x060648FC) = s1st_tex_addr(0x17);
  (*(volatile u32 *)0x060648FC) = (*(volatile u32 *)0x060648FC) + 0x300;
  (*(volatile u32 *)0x06064900) = 0x180;
  (*(volatile u32 *)0x06064904) = 2;
  (*(volatile u32 *)0x06064908) = 1;
  if ((int)param_2 < 0) {
    param_2 = param_2 + 3;
  }
  uVar2 = (int)param_2 >> 2;
  iVar3 = 0x18 - (uVar2 + ((int)uVar2 / 0x18 + ((int)param_2 >> 0x1f) +
                          (uint)((uVar2 & 0x80000000) != 0)) * -0x18);
  (*(volatile u32 *)0x06064910) = s1st_tex_addr(0x57);
  (*(volatile u32 *)0x0606490C) = (*(volatile u32 *)0x06062DA0) + iVar3 * 0x30;
  (*(volatile u32 *)0x06064914) = s1st_tex_addr(0x1f);
  (*(volatile u32 *)0x06064918) = (0x18 - iVar3) * 0x18;
  (*(volatile u32 *)0x0606491C) = 2;
  (*(volatile u32 *)0x06064920) = 0;
  (*(volatile u32 *)0x06064928) = s1st_tex_addr(0x57);
  (*(volatile u32 *)0x06064924) = (*(volatile u32 *)0x06062DA0);
  iVar1 = s1st_tex_addr(0x1f);
  (*(volatile u32 *)0x0606492C) = (0x18 - iVar3) * 0x30 + iVar1;
  (*(volatile u32 *)0x06064930) = iVar3 * 0x18;
  (*(volatile u32 *)0x06064934) = 2;
  (*(volatile u32 *)0x06064938) = 0;
  return;
}

ORIG(0x06061394) void f_06061394(void)
{
  int iVar1;
  dword a2;
  dword a1;
  uint uVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06062DA0) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063124) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  s1st_dsp_job_new(0x11,0x6062d48,FN(0x06060E2C),1);
  s1st_dsp_job_chain(0x22,0x6062d70,0);
  uVar2 = 0;
  a1 = 0x6064864;
  do {
    a2 = 0;
    if (uVar2 == 0) {
      a2 = FN(0x060610F8);
    }
    s1st_dsp_job_chain(0x33,a1,a2);
    uVar2 = uVar2 + 1;
    a1 = a1 + 0x18;
  } while (uVar2 < 9);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06062E04) = s1st_vdp1_slot_alloc(iVar1,0x30,0xc,1,0,0x10);
  s1st_dsp_job_chain(0x11,0x6062dac,FN(0x06060E2C));
  s1st_dsp_job_chain(0x22,0x6062dd4,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06062E40) = s1st_vdp1_slot_alloc(iVar1,0x20,0xc,1,0,0x10);
  s1st_dsp_job_chain(0x22,0x6062e10,0);
  s1st_dsp_job_chain(0x11,0x6062e4c,FN(0x06060F58));
  (*(volatile u32 *)0x06062EA4) = s1st_tex_addr(0x3d);
  s1st_dsp_job_chain(0x22,0x6062e74,0);
  f_06060C34();
  return;
}


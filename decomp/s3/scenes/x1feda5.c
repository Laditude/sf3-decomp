/* X1FEDA5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define x022_actor_balloon ((s32 (*)())0x06070474)
undefined4 f_0605E0E4(void);
void f_0605E140(void);
void f_0605E9E0(void);

ORIG(0x0605E0E4) undefined4 f_0605E0E4(void)
{
  int iVar1;
  
  s1st_sound_cmd(0x28f);
  s1st_wait_frames(2);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    iVar1 = x002_flag_test(0xc98);
    if (iVar1 == 0) {
      f_0605E140();
      x002_flag_set(0xc98);
    }
  }
  return 0;
}

ORIG(0x0605E140) void f_0605E140(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_load_char_sprites(0x6061714,0x220000);
  s1st_load_wait();
  x022_cutscene_start(0x6061684);
  x022_camera_move(0x1900000,-1,0x1300000,0);
  x022_camera_rotate(0xfffb0000,0,0,0);
  x022_camera_wait();
  iVar1 = x022_actor_get(0x20);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x28);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  (*(volatile u32 *)0x06023B04) = 0x972;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_set_speed(7,0x30000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1900000,0x1300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_speed(0x20,0x40000,0x20000);
  x022_actor_set_speed(0x28,0x40000,0x20000);
  x022_actor_set_speed(0x1f,0x40000,0x20000);
  x022_actor_set_speed(0x2b,0x40000,0x20000);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  iVar1 = x022_actor_get(0x20);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x28);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_walk_to(0x20,0x1700000,0x1500000);
  x022_actor_walk_to(0x28,0x1700000,0x1100000);
  x022_actor_walk_to(0x1f,0x1900000,0x1500000);
  x022_actor_walk_to(0x2b,0x1700000,0x1300000);
  x022_actor_walk_to(0x3d,0x1900000,0x1100000);
  x022_wait(10);
  x022_actor_run_script_arg(0x20,0x4000,0x6061a80);
  x022_actor_run_script_arg(0x28,0x4000,0x6061a80);
  x022_actor_run_script_arg(0x1f,0x4000,0x6061a80);
  x022_actor_run_script_arg(0x2b,0x4000,0x6061a80);
  x022_actor_run_script_arg(0x3d,0x4000,0x6061a80);
  x022_wait(0x1e);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actor_run_script_arg(0x20,0,0x6061a80);
  x022_wait(1);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x1700000,0x1700000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_run_script_arg(0x20,0x4000,0x6061a80);
  x022_wait(0x14);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x1b00000,0x1700000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_wait(10);
  x022_actor_run_script_arg(0x20,-0x8000,0x6061a80);
  x022_wait(10);
  x022_actor_run_script_arg(0x20,0x4000,0x6061a80);
  x022_wait(4);
  x022_actor_run_script_arg(0x20,0,0x6061a80);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_actor_run_script(7,0x6061600);
  x022_actor_run_script(0x28,0x6061600);
  x022_actor_run_script(0x1f,0x6061600);
  x022_actor_run_script(0x2b,0x6061600);
  x022_actor_run_script(0x3d,0x6061600);
  x022_wait(1);
  x022_actor_run_script_arg(0x20,0x4000,0x6061a80);
  x022_wait(0x1e);
  x022_actor_balloon(0x20,0);
  x022_wait(0x1e);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_actor_run_script_tgt(0x20,0x10007,0x6061a6c);
  x022_wait(10);
  x022_actor_run_script(7,0x6061760);
  x022_actor_run_script(0x28,0x6061760);
  x022_actor_run_script(0x1f,0x6061760);
  x022_actor_run_script(0x2b,0x6061760);
  x022_actor_run_script(0x3d,0x6061760);
  x022_say(0x20,0x80);
  x022_actor_boing(7,1);
  x022_actor_boing(0x28,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x2b,1);
  x022_actor_boing(0x3d,1);
  x022_wait(0x14);
  x022_actor_turn_to(7,0x4000);
  x022_actor_run_script_arg(0x20,0x4000,0x6061a80);
  x022_actor_run_script_arg(0x28,0x4000,0x6061a80);
  x022_actor_run_script_arg(0x1f,0x4000,0x6061a80);
  x022_actor_run_script_arg(0x2b,0x4000,0x6061a80);
  x022_actor_run_script_arg(0x3d,0x4000,0x6061a80);
  x022_wait(10);
  x022_camera_move(0x2d00000,-1,0x1100000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_say(7,0x80);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_camera_follow(7,1);
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actor_run_script_tgt(0x1f,0x10007,0x6061a6c);
  x022_wait(0x14);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_run_script_tgt(0x3d,0x1001f,0x6061a6c);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x3d,0x10007,0x6061a6c);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_run_script_tgt(0x20,0x1003d,0x6061a6c);
  x022_actor_run_script_tgt(0x28,0x1003d,0x6061a6c);
  x022_actor_run_script_tgt(0x1f,0x1003d,0x6061a6c);
  x022_actor_run_script_tgt(0x2b,0x1003d,0x6061a6c);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x2b,3);
  x022_wait(0x1e);
  x022_actor_set_speed(0x20,0x80000,0x40000);
  x022_actor_set_speed(0x1f,0x40000,0x20000);
  x022_actor_set_speed(0x28,0x40000,0x20000);
  x022_actor_set_speed(0x2b,0x40000,0x20000);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  x022_actor_run_script_tgt(0x20,0x10007,0x6061a6c);
  x022_actor_run_script_tgt(0x1f,0x10007,0x6061a6c);
  x022_actor_run_script_tgt(0x28,0x10007,0x6061a6c);
  x022_actor_run_script_tgt(0x2b,0x10007,0x6061a6c);
  x022_actor_run_script_tgt(0x3d,0x10007,0x6061a6c);
  x022_wait(0x14);
  x022_actor_walk_to(0x20,0x1900000,0x1300000);
  x022_actor_walk_to(0x1f,0x1900000,0x1300000);
  x022_actor_walk_to(0x28,0x1900000,0x1300000);
  x022_actor_walk_to(0x2b,0x1900000,0x1300000);
  x022_actor_walk_to(0x3d,0x1900000,0x1300000);
  x022_wait(0xe);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_actor_set_pos(0x28,0x10000000,0x10000000);
  x022_actor_set_pos(0x2b,0x10000000,0x10000000);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_wait(0x14);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2900000,0x1300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_sound_cmd(0x20c);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9E0) void f_0605E9E0(void)
{
  int iVar1;
  dword dVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  
  switch((*(volatile u8 *)0x060632B0)) {
  case 0:
    (*(volatile u32 *)0x0606174C) = (*(volatile u32 *)0x0606174C) - 0x20000;
    dVar2 = 0xc0000;
    break;
  case 1:
    (*(volatile u32 *)0x0606174C) = (*(volatile u32 *)0x0606174C) - 0x10000;
    dVar2 = 0x10000;
    break;
  case 2:
    (*(volatile u32 *)0x0606174C) = (*(volatile u32 *)0x0606174C) - 0x80000;
    dVar2 = 0x20000;
    break;
  case 3:
    (*(volatile u32 *)0x0606174C) = (*(volatile u32 *)0x0606174C) - 0xc0000;
    dVar2 = 0x30000;
    break;
  default:
    goto switchD_0605ea06_default;
  }
  (*(volatile u32 *)0x06061750) = (*(volatile u32 *)0x06061750) + dVar2;
switchD_0605ea06_default:
  if ((int)0x1ffffff < (*(volatile s32 *)0x06061750)) {
    (*(volatile u32 *)0x06061750) = (*(volatile u32 *)0x06061750) + 0xfe000000;
  }
  if ((*(volatile s32 *)0x0606174C) < (int)0xff000000) {
    (*(volatile u32 *)0x0606174C) = (*(volatile u32 *)0x0606174C) + 0x1000000;
  }
  (*(volatile u16 *)0x06061754) = 0;
  iVar3 = 0;
  piVar6 = (int *)0x60626b0;
  piVar5 = (int *)&(*(volatile u32 *)0x060626B8);
  iVar4 = 0;
  do {
    iVar1 = s1st_sin((int)(*(volatile u16 *)0x06061754));
    *piVar6 = (0x10000U - iVar1) * 200 + (*(volatile u32 *)0x06061750);
    *(int *)(iVar4 + 0x60626b4) = iVar3 * 0x10000 + (*(volatile u32 *)0x0606174C);
    iVar1 = s1st_sin((int)(*(volatile u16 *)0x06061754));
    iVar1 = s1st_slDivFX(0x10000,0x10000 - iVar1);
    *piVar5 = 0x18000 - iVar1;
    piVar5 = piVar5 + 3;
    piVar6 = piVar6 + 3;
    iVar3 = iVar3 + 1;
    (*(volatile u16 *)0x06061754) = (*(volatile u16 *)0x06061754) + 0x51;
    iVar4 = iVar4 + 0xc;
  } while (iVar3 < 0xf0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_CD5C ((s32 (*)())FN1ST(0x0600CD5C))
#define s1st_D108 ((s32 (*)())FN1ST(0x0600D108))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define f_0605F49C ((s32 (*)())FN(0x0605F49C))
#define f_0605F51C ((s32 (*)())FN(0x0605F51C))
#define f_0605FB60 ((s32 (*)())FN(0x0605FB60))
#define f_06060100 ((s32 (*)())FN(0x06060100))
void f_0605E868(void);

ORIG(0x0605E868) void f_0605E868(void)
{
  (*(u32 *volatile *)0x060632B4) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x060632B4) & 2U) == 0) || (((int)*(*(char *volatile *)0x060632B4) & 0x80U) != 0)) {
    (*(volatile u32 *)0x060626A4) = 0x29210c;
    (*(volatile u16 *)0x060626A0) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x060626A4) = 0x60a000c;
    (*(volatile u16 *)0x060626A0) = (*(volatile u16 *)0x060A0008);
  }
  f_0605F49C();
  f_0605F51C(0x6061730);
  f_0605FB60((int)(char)*(undefined2 *)(*(int *)(*(int *volatile *)0x060632B4 + 3) + 0xc));
  f_06060100();
  *(*(byte **)0x060632B4) = *(*(byte **)0x060632B4) & 0xf7;
  s1st_CD5C(0);
  s1st_09D0C(1,3);
  s1st_DEC0(1);
  s1st_A234(0,0);
  s1st_D108(1,0xe);
  (*(volatile u8 *)0x060632B0) = 3;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E944(void);

ORIG(0x0605E944) undefined4 f_0605E944(void)
{
  f_0605E868();
  s1st_task_add(FN(0x0605F5A8),0x100);
  s1st_task_add(FN(0x0606014C),0x100);
  s1st_task_add(FN(0x0605E990),0x100);
  s1st_task_add(FN(0x0605EB54),0);
  return 0;
}


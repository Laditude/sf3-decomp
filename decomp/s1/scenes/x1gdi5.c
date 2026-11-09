/* X1GDI5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0606027C ((s32 (*)())FN(0x0606027C))
#define f_060602F4 ((s32 (*)())FN(0x060602F4))
#define f_060603AC ((s32 (*)())FN(0x060603AC))
int f_0605E0E4(void);
void f_0605E14C(void);
void f_0605E210(void);
void f_0605E30C(void);
void f_0605E3F4(void);
undefined4 f_0605E438(void);
void f_0605E5E0(void);
void f_0605EBD0(void);
int f_06060588(int param_1,int param_2);

ORIG(0x0605E0E4) int f_0605E0E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  iVar1 = f_06060588(0x3d,0xa4b);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x972;
    x022_say(0x3d,0x80);
  }
  x022_actor_turn_to(0x3d,-0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E14C) void f_0605E14C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x022_camera_wait();
  f_0606027C(0x69,0x606084c);
  f_060602F4(0x69);
  s1st_sound_cmd(0x23e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1700000,0x3900000);
  x002_flag_set(0x101);
  x002_flag_set(0x11a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E210) void f_0605E210(void)
{
  int iVar1;
  undefined4 uVar2;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x389);
  if (iVar1 == 0) {
    iVar1 = 2;
  }
  else {
    iVar1 = 4;
  }
  x002_prefetch_exit(iVar1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x022_camera_wait();
  f_0606027C(0x6a,0x60608e4);
  f_060602F4(0x6a);
  s1st_sound_cmd(0x23e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4900000,0x3900000);
  iVar1 = x002_flag_test(0x389);
  if (iVar1 == 0) {
    x002_flag_set(0x101);
    x002_flag_set(0x11a);
    uVar2 = 2;
  }
  else {
    x002_flag_set(0x101);
    uVar2 = 4;
  }
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = uVar2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E30C) void f_0605E30C(void)
{
  bool bVar1;
  int iVar2;
  
  x002_cutscene_begin();
  iVar2 = x002_flag_test(0x457);
  bVar1 = true;
  if (iVar2 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x97b;
    x022_say_keep(3,0x80);
    x022_wait(10);
    iVar2 = x022_ask_yes_no(0,0);
    x022_wait(2);
    if ((char)iVar2 == '\0') {
      (*(volatile u32 *)0x06023B04) = 0x97c;
      x022_say(2,0x80);
      bVar1 = true;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x97d;
      x022_say(1,0x80);
      x022_wait(10);
      x022_actor_set_anim(0,2);
      x022_actor_walk_to(0,0x2700000,0x3500000);
      x022_actor_wait_move(0);
      x022_actor_set_anim(0,1);
      bVar1 = (char)iVar2 == '\0';
    }
  }
  if (bVar1) {
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3F4) void f_0605E3F4(void)
{
  uint uVar1;
  undefined4 pipe_r0;
  
  uVar1 = x002_force_nibble_get(0x18);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98e;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x979;
  }
  pipe_r0 = ((s32 (*)())x022_say)(8,0x80);
  return;
}

ORIG(0x0605E438) undefined4 f_0605E438(void)
{
  int iVar1;
  uint uVar2;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0);
  s1st_sound_cmd(0x22b);
  f_0605EBD0();
  iVar1 = x002_flag_test(0x389);
  if (iVar1 == 0) {
    uVar2 = x002_force_nibble_get(0x18);
    if ((uVar2 & 7) == 0) {
      x022_actor_set_pos(6,0x10000000,0x10000000);
    }
    uVar2 = x002_force_nibble_get(0x10);
    if ((uVar2 & 7) == 0) {
      x022_actor_set_pos(4,0x10000000,0x10000000);
    }
  }
  else {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(2,0x10000000,0x10000000);
    x022_actor_set_pos(3,0x10000000,0x10000000);
    x022_actor_set_pos(1,0x10000000,0x10000000);
    x022_actor_set_pos(5,0x10000000,0x10000000);
    x022_actor_set_pos(4,0x10000000,0x10000000);
    x022_actor_set_pos(8,0x10000000,0x10000000);
    x022_actor_set_pos(7,0x10000000,0x10000000);
    x022_actor_set_pos(6,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x457);
  if (iVar1 != 0) {
    f_060603AC(0xf5,0x10000000,0x10000000);
    f_060603AC(0xf7,0x10000000,0x10000000);
    iVar1 = x002_flag_test(0x389);
    if (iVar1 != 0) {
      f_060603AC(0xf6,0x10000000,0x10000000);
      f_060603AC(0xf8,0x10000000,0x10000000);
    }
  }
  iVar1 = x002_flag_test(0x457);
  if (iVar1 == 0) {
    x022_actor_set_pos(0,0x2900000,0x3500000);
    x022_actor_turn_to(0,-0x4000);
    (*(volatile u32 *)0x06023B04) = 0x966;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    f_0605E5E0();
    x002_flag_set(0x457);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x972;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E5E0) void f_0605E5E0(void)
{
  uint uVar1;
  uint uVar2;
  
  uVar1 = x002_force_nibble_get(0x18);
  uVar1 = uVar1 & 7;
  uVar2 = x002_force_nibble_get(0x10);
  uVar2 = uVar2 & 7;
  x022_actor_turn_toward(2,3);
  x022_wait(10);
  x022_say(2,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(3,2);
  x022_wait(10);
  x022_say(3,0x80);
  x022_wait(0x14);
  x022_actor_boing(2,1);
  x022_wait(10);
  x022_actor_turn_toward(2,0);
  x022_wait(10);
  x022_say(2,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_actor_turn_toward(0,2);
  x022_actor_turn_toward(1,2);
  x022_wait(10);
  x022_actor_set_anim(2,4);
  x022_wait(10);
  x022_actor_set_anim(2,4);
  x022_wait(10);
  x022_actor_set_anim(2,1);
  x022_say(2,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(1,4);
  x022_wait(10);
  x022_actor_set_anim(1,1);
  x022_say(1,0x80);
  x022_wait(0x14);
  x022_actor_boing(2,1);
  x022_wait(10);
  x022_say(2,0x80);
  x022_wait(0x14);
  x022_actor_boing(0,1);
  x022_wait(0x14);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_say(0,0x80);
  x022_wait(0x14);
  x022_actor_boing(0,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(2,1);
  x022_actor_boing(3,1);
  x022_actor_boing(7,1);
  if (uVar1 != 0) {
    x022_actor_boing(6,1);
  }
  if (uVar2 != 0) {
    x022_actor_boing(4,1);
  }
  x022_actor_boing(5,1);
  x022_actor_boing(8,1);
  x022_wait(0x20);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(0x3d,0);
  if (uVar2 != 0) {
    x022_actor_turn_toward(4,5);
    x022_actor_turn_toward(5,4);
  }
  x022_actor_turn_toward(2,3);
  x022_actor_turn_toward(3,2);
  if (uVar1 != 0) {
    x022_actor_turn_toward(7,6);
    x022_actor_turn_toward(6,7);
  }
  x022_wait(0x20);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(2,3);
  x022_actor_set_anim(3,3);
  if (uVar2 != 0) {
    x022_actor_set_anim(4,3);
  }
  x022_actor_set_anim(5,3);
  x022_actor_set_anim(7,3);
  if (uVar1 != 0) {
    x022_actor_set_anim(6,3);
  }
  x022_actor_set_anim(8,3);
  x022_wait(0x20);
  x022_actor_set_anim(2,1);
  x022_actor_set_anim(3,1);
  if (uVar2 != 0) {
    x022_actor_set_anim(4,1);
  }
  x022_actor_set_anim(5,1);
  x022_actor_set_anim(7,1);
  if (uVar1 != 0) {
    x022_actor_set_anim(6,1);
  }
  x022_actor_set_anim(8,1);
  x022_actor_turn_to(0,-0x4000);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_actor_turn_to(2,0x4000);
  x022_actor_turn_to(3,0x4000);
  if (uVar2 != 0) {
    x022_actor_turn_to(4,-0x4000);
  }
  x022_actor_turn_to(5,-0x4000);
  x022_actor_turn_to(7,0x4000);
  if (uVar1 != 0) {
    x022_actor_turn_to(6,0x4000);
  }
  x022_wait(0x20);
  x022_actor_boing(1,1);
  x022_actor_run_script(1,0x6061344);
  x022_actor_wait_script(1);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x20);
  x022_actor_set_anim(1,3);
  x022_wait(10);
  x022_actor_set_anim(1,1);
  x022_say(1,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x2500000,0x3d00000);
  x022_actor_wait_move(1);
  f_0606027C(0xf5,0x606097c);
  f_060602F4(0xf5);
  f_060603AC(0xf5,0x10000000,0x10000000);
  x022_wait(10);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x2700000,0x3700000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  x022_actor_wait_move(1);
  x022_actor_turn_to(2,-0x8000);
  x022_wait(0x14);
  f_0606027C(0xf7,0x60609c8);
  f_060602F4(0xf7);
  f_060603AC(0xf7,0x10000000,0x10000000);
  x022_actor_turn_toward(2,1);
  x022_actor_turn_toward(1,2);
  x022_wait(10);
  x022_actor_walk_to(1,0x2700000,0x3b00000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  x022_wait(10);
  x022_actor_turn_to(0,-0x8000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_turn_to(2,-0x8000);
  x022_actor_turn_to(3,-0x8000);
  if (uVar2 != 0) {
    x022_actor_turn_to(4,-0x8000);
  }
  x022_actor_turn_to(5,-0x8000);
  x022_actor_turn_to(7,-0x8000);
  if (uVar1 != 0) {
    x022_actor_turn_to(6,-0x8000);
  }
  x022_actor_turn_to(8,-0x8000);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(2,3);
  x022_actor_set_anim(3,3);
  if (uVar2 != 0) {
    x022_actor_set_anim(4,3);
  }
  x022_actor_set_anim(5,3);
  x022_actor_set_anim(7,3);
  if (uVar1 != 0) {
    x022_actor_set_anim(6,3);
  }
  x022_actor_set_anim(8,3);
  x022_wait(10);
  x022_actor_set_anim(2,1);
  x022_actor_set_anim(3,1);
  if (uVar2 != 0) {
    x022_actor_set_anim(4,1);
  }
  x022_actor_set_anim(5,1);
  x022_actor_set_anim(7,1);
  if (uVar1 != 0) {
    x022_actor_set_anim(6,1);
  }
  x022_actor_set_anim(8,1);
  x022_actor_turn_to(0,-0x4000);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_actor_turn_to(2,0x4000);
  x022_actor_turn_to(3,0x4000);
  if (uVar2 != 0) {
    x022_actor_turn_to(4,-0x4000);
  }
  x022_actor_turn_to(5,-0x4000);
  x022_actor_turn_to(7,0x4000);
  if (uVar1 != 0) {
    x022_actor_turn_to(6,0x4000);
  }
  x022_actor_turn_to(8,-0x4000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_turn_to(1,-0x8000);
  x022_wait(10);
  x022_actor_turn_toward(0,0x3d);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2700000,0x3500000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2700000,0x3900000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  return;
}

ORIG(0x0605EBD0) void f_0605EBD0(void)
{
  int iVar1;
  undefined4 uVar2;
  code *pcVar3;
  dword dVar4;
  dword dVar5;
  
  iVar1 = x002_flag_test(0x45e);
  if (iVar1 == 1) {
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x3e,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_run_script_tgt(0x3e,0,0x6061070);
    dVar4 = 0x80000;
    pcVar3 = (code *)0x607015c;
    dVar5 = 0x40000;
  }
  else {
    dVar4 = 0x10000000;
    pcVar3 = (code *)0x60701a4;
    dVar5 = dVar4;
  }
  uVar2 = (*pcVar3)(0x3e,dVar4,dVar5);
  return;
}

ORIG(0x06060588) int f_06060588(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  (*(code *)0x2431260)(0x15f,0x6078000);
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  iVar1 = 10;
  s1st_debug_print(0x6060580,10,0xf);
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0xa44);
      break;
    case 2:
      (*(code *)0x27191d4)(param_2 + 6,0xa44);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = (*(code *)0x2431270)(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( true );
}


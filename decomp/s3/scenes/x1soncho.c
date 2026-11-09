/* X1SONCHO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0606004C ((s32 (*)())FN(0x0606004C))
#define f_06060B18 ((s32 (*)())FN(0x06060B18))
undefined4 f_0605E06C(void);
undefined4 f_0605E084(void);
undefined4 f_0605E09C(void);
undefined4 f_0605E0B4(void);
undefined4 f_0605E0CC(void);
undefined4 f_0605E0E4(void);
undefined4 f_0605E2DC(void);
void f_0605E310(void);
void f_0605EA58(void);
void f_0605F0A0(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060B18(0xa0b);
  return uVar1;
}

ORIG(0x0605E084) undefined4 f_0605E084(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060B18(0xa0c);
  return uVar1;
}

ORIG(0x0605E09C) undefined4 f_0605E09C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060B18(0xa0d);
  return uVar1;
}

ORIG(0x0605E0B4) undefined4 f_0605E0B4(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060B18(0xa0e);
  return uVar1;
}

ORIG(0x0605E0CC) undefined4 f_0605E0CC(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060B18(0xa08);
  return uVar1;
}

ORIG(0x0605E0E4) undefined4 f_0605E0E4(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060B18(0xa09);
  return uVar1;
}

ORIG(0x0605E2DC) undefined4 f_0605E2DC(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xf) {
    f_0605E310();
  }
  else if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0x10) {
    f_0605EA58();
  }
  return 0;
}

ORIG(0x0605E310) void f_0605E310(void)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  word *pwVar5;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x60626f4,0x241000);
  s1st_load_wait();
  x022_cutscene_start(0x60625bc);
  x022_camera_move(0x2f00000,-1,0x5300000,0);
  puVar2 = (*(u16 *volatile *)0x0603CA80);
  pwVar5 = (*(u16 *volatile *)0x0603CA80) + 1;
  *pwVar5 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar5 = 0x3333;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  iVar3 = x022_actor_get(0x20);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x28);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x40);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9c9;
  iVar3 = x022_actor_get(0x37);
  iVar4 = x022_actor_get(0x3d);
  *(int *)(iVar3 + 0x6c) = iVar4;
  x022_actor_run_script(0x37,0x6062cf0);
  iVar3 = x022_actor_get(0x37);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x37,0x3100000,0x5700000);
  x022_actor_wait_move(0x37);
  x022_actor_run_script(0x37,0x60629e4);
  x022_say(0x37,0x80);
  x022_camera_rotate(0,0xff4c0000,0x48,0);
  x022_wait(0xf);
  iVar3 = x022_actor_get(0x20);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(0x28);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(0x40);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(0x20);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x20,0x3500000,0x5500000);
  iVar3 = x022_actor_get(0x1f);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x1f,0x3300000,0x5100000);
  iVar3 = x022_actor_get(0x28);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x28,0x3500000,0x5100000);
  iVar3 = x022_actor_get(0x2b);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x2b,0x3500000,0x5300000);
  iVar3 = x022_actor_get(0x40);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x40,0x3300000,0x5500000);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3d,0x37);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_actor_boing(7,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_actor_walk_to(0x3e,0x3000000,0x4e00000);
  x022_actor_walk_to(0x3f,0x2c00000,0x4e00000);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_wait(8);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_wait(0x1e);
  x022_actor_turn_to(0x3e,0x2000);
  x022_actor_turn_to(0x3f,0x2000);
  iVar3 = x022_actor_get(0x3e);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x3e,0x2f00000,0x4d00000);
  iVar3 = x022_actor_get(0x3f);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x3f,0x2b00000,0x4d00000);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x40,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_wait_anim(0x28);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0xf);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_wait(0x18);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  s1st_sound_cmd(0x235);
  x022_wait(0x1e);
  (*(volatile u32 *)0x060622F0) = 6;
  s1st_task_add(FN(0x0605F0A0),0x100);
  x022_actor_turn_toward(0x28,0x3e);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x28,0x2b);
  x022_say(0x28,0x80);
  (*(volatile u32 *)0x060622F0) = 4;
  x005_camera_shake(0x30000,8);
  x022_wait(0x2d);
  x005_camera_shake(0x10000,8);
  (*(volatile u32 *)0x060622F0) = 2;
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say_keep(0x3d,0x80);
  iVar3 = x022_ask_yes_no(7,0);
  iVar4 = 4;
  if (iVar3 == 0) {
    iVar4 = 3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9db;
  }
  x022_actor_set_anim(0x3d,iVar4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  (*(volatile u32 *)0x06023B04) = 0x9dc;
  x022_actor_set_anim(7,4);
  x022_actor_wait_anim(7);
  x022_say(7,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_actors_face_each_other(0x2b,0x28);
  x022_wait(0x18);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(0xf);
  x022_actor_run_script(0x40,0x6062288);
  x022_actor_wait_script(0x40);
  x022_wait(0xf);
  x022_actor_boing(7,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x2b,1);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_actor_turn_to(0x20,0);
  x022_actor_turn_to(0x2b,0);
  x022_actor_turn_to(0x28,0);
  x022_wait(0xf);
  x022_actor_run_script(0x20,0x6062288);
  x022_wait(0xf);
  x022_actor_run_script(7,0x6062288);
  x022_actor_run_script(0x1f,0x6062288);
  x022_wait(0xf);
  x022_actor_run_script(0x2b,0x6062288);
  x022_actor_run_script(0x28,0x6062288);
  x022_actor_wait_script(0x28);
  x022_wait(0xf);
  x022_actors_face_each_other(0x3d,0x37);
  x022_wait(0x18);
  x022_actor_walk_to(0x37,0x2500000,0x5300000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x2500000,0x5300000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA58) void f_0605EA58(void)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  word *pwVar4;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6062844,0x241000);
  s1st_load_wait();
  x022_cutscene_start(0x606270c);
  x022_camera_move(0x3300000,-1,0x5300000,0);
  puVar2 = (*(u16 *volatile *)0x0603CA80);
  pwVar4 = (*(u16 *volatile *)0x0603CA80) + 1;
  *pwVar4 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar4 = 0x3333;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9de;
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_say(0x40,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_actor_turn_toward(0x37,0x3d);
  x022_say(0x37,0x80);
  x022_actor_turn_toward(0x3d,0x37);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(0x3d,0x3f);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_actor_set_speed(0x3f,0x40000,0x20000);
  x022_actor_run_script(0x3f,0x606285c);
  x022_wait(0x1e);
  s1st_sound_cmd(0x234);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3d,0x37);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(7,1);
  x022_actor_wait_script(7);
  x022_say(7,0x80);
  x022_actor_turn_toward(0x37,7);
  x022_actor_set_anim(0x37,3);
  x022_actor_wait_anim(0x37);
  x022_say(0x37,0x80);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_actor_turn_toward(0x37,0x20);
  x022_say(0x37,0x80);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_actor_set_anim(0x37,3);
  x022_actor_wait_anim(0x37);
  x022_actors_face_each_other(7,0x1f);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(5);
  x022_actor_set_anim(7,3);
  x022_wait(2);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_join_force(0x37,1);
  x022_actor_set_anim(0x37,3);
  x022_actor_wait_anim(0x37);
  x022_say(0x37,0x80);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_actor_turn_toward(0x28,0x2b);
  x022_actor_set_anim(0x28,3);
  x022_actor_wait_anim(0x28);
  x022_say(0x28,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x3f);
  x022_say(0x3d,0x80);
  x022_actor_set_speed(0x3f,0x80000,0x40000);
  x022_actor_run_script(0x3f,0x60628f4);
  x022_actor_wait_script(0x3f);
  x022_actor_boing(0x3f,3);
  x022_actor_wait_script(0x3f);
  x022_actors_face_each_other(0x3f,0x3d);
  x022_wait(10);
  x022_actor_balloon(0x3f,8);
  x022_wait(0x14);
  x022_actor_balloon(0x3d,7);
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x28,1);
  x022_actor_boing(0x2b,1);
  x022_actor_boing(0x37,1);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_balloon(0x3e,8);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_balloon(0x3e,8);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x3c);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_actor_turn_toward(0x2b,0x3d);
  x022_say(0x2b,0x80);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x28,0x3d);
  x022_actor_set_anim(0x28,4);
  x022_actor_wait_anim(0x28);
  x022_say_keep(0x28,0x80);
  iVar3 = x022_ask_yes_no(7,0);
  if (iVar3 != 0) {
    (*(volatile u32 *)0x06023B04) = 0xa01;
  }
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  (*(volatile u32 *)0x06023B04) = 0xa02;
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_actor_turn_toward(0x40,7);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_turn_toward(0x40,0x3d);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_run_script(0x1f,0x6062258);
  x022_actor_run_script(0x20,0x6062258);
  x022_actor_run_script(0x28,0x6062258);
  x022_actor_run_script(0x2b,0x6062258);
  x022_actor_run_script(0x37,0x6062258);
  x022_actor_run_script(0x40,0x6062258);
  x022_actor_wait_script(0x37);
  x002_cutscene_end();
  x002_cutscene_begin();
  iVar3 = f_0606004C(0x9e);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x002_flag_set(0x203);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F0A0) void f_0605F0A0(void)
{
  if ((*(volatile u32 *)0x06062958) == 0) {
    s1st_sound_cmd(0x24c);
    (*(volatile u32 *)0x06062958) = (*(volatile u32 *)0x060622F0);
  }
  else {
    (*(volatile u32 *)0x06062958) = (*(volatile u32 *)0x06062958) + -1;
  }
  return;
}


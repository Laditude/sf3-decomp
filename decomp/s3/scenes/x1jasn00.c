/* X1JASN00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-03: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())0x060057E0)
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x022_spotlight ((s32 (*)())0x06070408)
#define f_06060CB0 ((s32 (*)())0x06060CB0)
#define f_06061438 ((s32 (*)())0x06061438)
#define f_06061F40 ((s32 (*)())0x06061F40)
#define f_060622EC ((s32 (*)())0x060622EC)
undefined4 f_0605E06C(void);
void f_0605E10C(void);
void f_0605E13C(void);
void f_0605EC80(int param_1);
undefined4 f_06061D9C(int param_1);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  short sVar1;
  int iVar2;
  code *pcVar3;
  
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 0) {
    x002_cutscene_begin();
    x022_cutscene_start(0x6063d68);
    pcVar3 = (code *)0x602a33c;
  }
  else if (sVar1 == 1) {
    x002_cutscene_begin();
    x022_cutscene_start(0x6063db0);
    iVar2 = x022_actor_get(0x3d);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
    iVar2 = x022_actor_get(0x3d);
    *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
    pcVar3 = (code *)0x602a33c;
  }
  else {
    if (sVar1 == 4) {
      return 0;
    }
    if (sVar1 == 5) {
      pcVar3 = (code *)0x605e13c;
    }
    else {
      if (sVar1 != 6) {
        return 0;
      }
      pcVar3 = (code *)0x605ece0;
    }
  }
  (*pcVar3)();
  return 0;
}

ORIG(0x0605E10C) void f_0605E10C(void)
{
  if ((*(volatile u16 *)0x06063DE0) == 0) {
    s1st_sound_cmd(0x21d);
    (*(volatile u16 *)0x06063DE0) = 0x1e;
  }
  else {
    (*(volatile u16 *)0x06063DE0) = (*(volatile u16 *)0x06063DE0) + -1;
  }
  return;
}

ORIG(0x0605E13C) void f_0605E13C(void)
{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  x002_cutscene_begin();
  x022_tint_begin();
  x022_load_char_sprites(0x6063f04,0x230000);
  s1st_load_wait();
  x022_cutscene_start(0x6063de4);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x1b00000,0xff400000,0x6d00000,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf556;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  (*(volatile u32 *)0x06065360) = x022_spotlight(0x2198);
  *(undefined1 *)((*(volatile u32 *)0x06065360) + 0x5c) = 0;
  s1st_wait_frames(5);
  f_06061438(0x3c,0,0xc,8,3,3);
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x41);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x42);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  s1st_sound_cmd(0x11);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9a4;
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_say(0x2b,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  iVar2 = x022_actor_get(0x3f);
  iVar3 = x022_actor_get(0x40);
  x022_camrig_start();
  s1st_wait_frames(1);
  x022_camrig_bind(iVar2,iVar3,1);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(7,4);
  x022_actor_wait_anim(7);
  x022_say(7,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x1e);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(7,1);
  x022_actor_boing(0x1f,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(7,0x3e);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_actor_set_anim(0x3e,4);
  x022_wait(0x2d);
  x022_say(0x20,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x28,0x1f);
  x022_say(0x28,0x80);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_actor_turn_toward(0x2b,7);
  x022_say(0x2b,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  iVar4 = f_06060CB0(0x70);
  *(undefined1 *)(iVar4 + 0x5c) = 3;
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,5);
  x022_wait(0x1e);
  x022_actor_boing(0x28,1);
  x022_actor_boing(0x2b,1);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(7,1);
  x022_actor_boing(0x3d,1);
  x022_wait(0xf);
  x022_actor_turn_to(0x28,-0x8000);
  x022_actor_turn_to(0x2b,-0x8000);
  x022_actor_turn_to(0x20,-0x8000);
  x022_obj_set_pos3(iVar2,0x9b0000,0xfe7e0000,0x7d90000);
  x022_obj_set_pos3(iVar3,0x1cb0000,0xff880000,0x4c20000);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_actor_turn_to(7,-0x8000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(0x2d);
  x022_obj_move_frames(iVar3,0x1a70000,0xfebc0000,0x4c20000,0x5a);
  x022_obj_wait_move(iVar3);
  x022_actor_set_anim(0x3e,4);
  x022_say(0x3d,0x80);
  x022_obj_move_frames(iVar2,0x1190000,0xfe9b0000,0x6570000,0x5a);
  x022_say(0x3e,0x80);
  x022_obj_wait_move(iVar2);
  x022_wait(0xf);
  x022_obj_set_pos3(iVar2,0x2240000,0xfe4f0000,0x51b0000);
  x022_obj_set_pos3(iVar3,0x1b00000,0xff400000,0x6d00000);
  x022_actor_turn_to(0x28,0);
  x022_actor_turn_to(0x2b,0);
  x022_actor_turn_to(0x20,0);
  x022_actor_turn_to(0x1f,0);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x3d,0);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x20,0x4000);
  x022_wait(0xf);
  x022_actor_turn_to(0x20,-0x6000);
  x022_wait(0xf);
  x022_actor_turn_to(0x20,0x6000);
  x022_wait(0xf);
  x022_actor_turn_to(0x20,-0x4000);
  x022_wait(0xf);
  x022_actor_turn_to(0x20,0);
  x022_say(0x20,0x80);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x28,0x20);
  x022_actor_turn_toward(0x2b,0x20);
  x022_actor_set_anim(0x28,4);
  x022_actor_set_anim(0x2b,4);
  x022_actor_wait_anim(0x2b);
  x022_actor_set_anim(0x28,1);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_wait(0xf);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(0xf);
  x022_actor_turn_to(0x3d,0x4000);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_obj_move_frames(iVar2,0x2110000,0xfe7d0000,0x4b30000,0x1e);
  x022_obj_move_frames(iVar3,0x29b0000,0xff8c0000,0x69e0000,0x1e);
  x022_obj_wait_move(iVar2);
  x022_obj_wait_move(iVar3);
  x022_obj_move_frames(iVar2,0x2390000,0xfecc0000,0x5420000,0x3c);
  x022_say(0x3d,0x80);
  x022_obj_wait_move(iVar2);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_obj_move_frames(iVar2,0x2240000,0xfe4f0000,0x51b0000,0x2d);
  x022_obj_move_frames(iVar3,0x1b00000,0xff400000,0x6d00000,0x2d);
  x022_actor_turn_to(0x28,0);
  x022_actor_turn_to(0x2b,0);
  x022_obj_wait_move(iVar2);
  x022_obj_wait_move(iVar3);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_set_anim(7,1);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_set_anim(0x3e,2);
  x022_wait(0x1e);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_obj_move_frames(iVar2,0x2a10000,0xfe600000,0x56c0000,0x1e);
  x022_obj_move_frames(iVar3,0x1ac0000,0xff410000,0x6cf0000,0x1e);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x3d,0);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x1b00000,0x6900000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(0x1e);
  x022_obj_wait_move(iVar2);
  x022_obj_wait_move(iVar3);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x1b00000,0x6a00000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_wait(0x1e);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_wait(0x1e);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  s1st_sound_cmd(0xf0);
  x022_wait(0x1e);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_wait(0xf);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_run_script(0x1f,0x6063c9c);
  iVar3 = x022_actor_get(0x41);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_set_anim(0x41,1);
  x022_wait(0x3c);
  x022_fade_color(0x20,0x20,0x20);
  s1st_task_add(0x605e10c,0x100);
  iVar3 = x022_actor_get(0x1f);
  f_06061D9C(iVar3);
  x022_actor_sprite_mode(0x41,1);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(0x1e);
  iVar3 = x022_actor_get(0x41);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x42);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_sprite_mode(0x42,1);
  x022_actor_set_anim(0x42,1);
  x022_wait(0x1e);
  x005_camera_shake(0x20000,8);
  x022_wait(0x1e);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(0x3e,3);
  s1st_task_remove(0x605e10c);
  x022_wait(0x1e);
  s1st_sound_cmd(0x215);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  x022_fade_color(0xff,0xff,0xff);
  x022_wait(0x1e);
  x022_obj_move_frames(iVar2,0xce0000,0xfd810000,0x3910000,0x20);
  s1st_sound_cmd(0x283);
  f_06061F40();
  s1st_fade_wait();
  x022_wait(0xb4);
  x002_flag_set(0x100);
  x022_tint_end();
  x022_camrig_stop();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC80) void f_0605EC80(int param_1)
{
  int iVar1;
  int iVar2;
  
  *(short *)(param_1 + 10) = *(short *)(param_1 + 10) + 0x16c;
  iVar1 = s1st_cos((int)(*(volatile u16 *)0x06064088));
  iVar2 = iVar1 + 0x10000;
  if (iVar2 < 0) {
    iVar2 = iVar1 + 0x1001f;
  }
  iVar1 = *(int *)(param_1 + 0x54) + (iVar2 >> 5);
  *(int *)(param_1 + 0x1c) = iVar1;
  *(int *)(param_1 + 0x20) = iVar1;
  (*(volatile u16 *)0x06064088) = (*(volatile u16 *)0x06064088) + 0x2000;
  return;
}

ORIG(0x06061D9C) undefined4 f_06061D9C(int param_1)
{
  short sVar1;
  int iVar2;
  
  sVar1 = 0;
  (*(volatile u32 *)0x060654AC) = 0;
  (*(volatile u8 *)0x060654B0) = 0;
  (*(volatile u16 *)0x0606440C) = 0;
  (*(volatile u8 *)0x0606440E) = 0;
  (*(volatile u16 *)0x06065424) = 0;
  (*(volatile u32 *)0x0606543C) = *(undefined4 *)(param_1 + 0xc);
  (*(volatile u32 *)0x06065440) = *(int *)(param_1 + 0x10) - 0x320000;
  (*(volatile u32 *)0x06065444) = *(undefined4 *)(param_1 + 0x14);
  (*(volatile u32 *)0x06064414) = 0x500000;
  (*(volatile u32 *)0x06064420) = 0x500000;
  (*(volatile u32 *)0x0606442C) = 0;
  (*(volatile u32 *)0x06064438) = 0;
  (*(volatile u32 *)0x0606542C) = 0;
  (*(volatile u32 *)0x06065430) = 0;
  (*(volatile u32 *)0x06065434) = 0;
  iVar2 = 0;
  do {
    *(undefined4 *)(iVar2 + 0x606544c) = 0;
    *(undefined4 *)(iVar2 + 0x6065450) = 0;
    *(dword *)(iVar2 + 0x6065454) = 0x10000;
    sVar1 = sVar1 + 1;
    iVar2 = sVar1 * 0xc;
  } while (sVar1 < 10);
  (*(volatile u16 *)0x060653E4) = 0;
  (*(volatile u16 *)0x060653E6) = 0;
  (*(volatile u16 *)0x06065414) = 0x4000;
  (*(volatile u16 *)0x060653E8) = 0x4000;
  (*(volatile u16 *)0x060653EA) = 0;
  (*(volatile u16 *)0x060653EC) = 0;
  (*(volatile u16 *)0x06065416) = 0xc000;
  (*(volatile u16 *)0x060653EE) = 0xc000;
  (*(volatile u16 *)0x060653F0) = 0;
  (*(volatile u16 *)0x060653F2) = 0x2000;
  (*(volatile u16 *)0x06065418) = 0x31c7;
  (*(volatile u16 *)0x060653F4) = 0x31c7;
  (*(volatile u16 *)0x060653F6) = 0;
  (*(volatile u16 *)0x060653F8) = 0x2000;
  (*(volatile u16 *)0x0606541A) = 0xce39;
  (*(volatile u16 *)0x060653FA) = 0xce39;
  (*(volatile u16 *)0x060653FC) = 0;
  (*(volatile u16 *)0x060653FE) = 0xe000;
  (*(volatile u16 *)0x0606541C) = 0x238e;
  (*(volatile u16 *)0x06065400) = 0x238e;
  (*(volatile u16 *)0x06065402) = 0;
  (*(volatile u16 *)0x06065404) = 0xe000;
  (*(volatile u16 *)0x0606541E) = 0xdc72;
  (*(volatile u16 *)0x06065406) = 0xdc72;
  (*(volatile u16 *)0x06065408) = 0;
  (*(volatile u16 *)0x0606540A) = 0x4000;
  (*(volatile u16 *)0x06065420) = 0x1555;
  (*(volatile u16 *)0x0606540C) = 0x1555;
  (*(volatile u16 *)0x0606540E) = 0;
  (*(volatile u16 *)0x06065410) = 0x4000;
  (*(volatile u16 *)0x06065422) = 0xeaab;
  (*(volatile u16 *)0x06065412) = 0xeaab;
  f_060622EC();
  s1st_task_add(0x6061fd0,0x100);
  return 0;
}


/* X1PARIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605E484 ((s32 (*)())FN(0x0605E484))
#define f_06060F90 ((s32 (*)())FN(0x06060F90))
#define f_06061028 ((s32 (*)())FN(0x06061028))
#define f_060610A0 ((s32 (*)())FN(0x060610A0))
void f_0605E06C(void);
undefined4 f_0605E194(void);
void f_0605E240(void);
void f_0605E3D4(int *param_1,int *param_2,undefined4 param_3,int param_4);
void f_0605E4EC(void);
void f_0605E61C(void);
void f_0605EB50(void);
void f_0605EDA0(void);
void f_0605F4E0(void);
uint f_0605FB5C(void);
void f_0605FC38(void);
void f_0605FD58(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06061028(0xbc,0x6064240);
  f_060610A0(0xbc);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5320000,0x2cf0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E194) undefined4 f_0605E194(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    s1st_DEC0(1);
    f_0605E61C();
    x002_flag_set(0xc67);
    x002_flag_set(0xc6e);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    f_0605EB50();
    x002_flag_set(0xc67);
  }
  iVar1 = x002_flag_test(0xc67);
  if (iVar1 == 0) {
    s1st_DEC0(1);
    f_0605E240();
  }
  x002_cutscene_end();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    s1st_DEC0(1);
  }
  return 0;
}

ORIG(0x0605E240) void f_0605E240(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  s1st_sound_cmd(0x21b);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x3400000,0,0x4c00000,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_prefetch_exit(3);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x9f4;
  puVar1[1] = 0x7000;
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move(0x5000000,0xffb00000,0x3400000,1);
  x022_camera_wait();
  x022_wait(0x3c);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x5200000,0,0x2e00000,1);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x888;
  puVar1[1] = 0x3000;
  x022_wait(0x28);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xff380000;
  *(undefined4 *)(puVar1 + 8) = 0x104;
  x022_wait(0x96);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x101);
  x002_flag_clear(0xc67);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

ORIG(0x0605E3D4) void f_0605E3D4(int *param_1,int *param_2,undefined4 param_3,int param_4)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  piVar2 = param_2;
  if (0 < param_4) {
    do {
      x022_actor_set_speed(*piVar2,0x60000,0x30000);
      iVar1 = x022_actor_get(7);
      if (iVar1 != 0) {
        x022_actor_set_pos(*piVar2,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
      }
      x022_actor_walk_to(*piVar2,*param_1 << 0x10,param_1[1] << 0x10);
      iVar3 = iVar3 + 1;
      param_1 = param_1 + 2;
      piVar2 = piVar2 + 1;
    } while (iVar3 < param_4);
  }
  iVar3 = 0;
  if (0 < param_4) {
    do {
      x022_actor_wait_move(*param_2);
      iVar1 = x022_actor_get(*param_2);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
      iVar1 = *param_2;
      param_2 = param_2 + 1;
      x022_actor_set_anim(iVar1,1);
      iVar3 = iVar3 + 1;
    } while (iVar3 < param_4);
  }
  return;
}

ORIG(0x0605E4EC) void f_0605E4EC(void)
{
  int iVar1;
  int iVar2;
  int a0;
  
  s1st_set_sys_byte(1,6);
  s1st_wait_frames(8);
  s1st_set_sys_byte(1,5);
  s1st_wait_frames(8);
  s1st_sound_cmd(0x21b);
  (*(volatile u8 *)0x06065400) = 2;
  s1st_set_sys_byte(1,4);
  s1st_wait_frames(8);
  s1st_set_sys_byte(1,3);
  x022_wait(8);
  (*(volatile u8 *)0x06065400) = 3;
  s1st_set_sys_byte(1,2);
  s1st_wait_frames(8);
  iVar1 = x022_actor_get(0x38);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  s1st_set_sys_byte(1,1);
  iVar1 = 0;
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x3d00000,-1,0x4d00000,1);
  x022_camera_yaw_to(0xb40000,100);
  do {
    s1st_sound_cmd(0x259);
    a0 = iVar1 + 0x3e;
    iVar2 = x022_actor_get(a0);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    iVar2 = x022_actor_get(a0);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
    iVar2 = x022_actor_get(a0);
    *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
    iVar2 = s1st_rand_n(10);
    x022_wait(iVar2 + 4);
    iVar1 = (int)(char)((char)iVar1 + '\x01');
  } while (iVar1 < 0x12);
  (*(volatile u8 *)0x06065400) = 0;
  x022_camera_set_speed(0x40000,0x20000);
  return;
}

ORIG(0x0605E61C) void f_0605E61C(void)
{
  u32 pipe_frame[26];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0x1f;
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0x3d;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0x28;
  (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = 0x2b;
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = 0x470;
  (*(undefined4 *)((u8 *)pipe_frame + 0x18)) = 0x2d0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x1C)) = 0x4b0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x28)) = 0x2b0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x2C)) = 0x490;
  (*(undefined4 *)((u8 *)pipe_frame + 0x30)) = 0x2a0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x3C)) = 0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x20)) = (*(undefined4 *)((u8 *)pipe_frame + 0x18));
  (*(undefined4 *)((u8 *)pipe_frame + 0x24)) = (*(undefined4 *)((u8 *)pipe_frame + 0x14));
  (*(undefined4 *)((u8 *)pipe_frame + 0x34)) = (*(undefined4 *)((u8 *)pipe_frame + 0x1C));
  (*(undefined4 *)((u8 *)pipe_frame + 0x38)) = (*(undefined4 *)((u8 *)pipe_frame + 0x28));
  s1st_sound_cmd(0x28f);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x022_load_char_sprites(0x606350c,0x240000);
  s1st_load_wait();
  x022_actors_add(0x60632b4);
  iVar1 = x022_actor_get(0x38);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x40);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x41);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x42);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x43);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x44);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x45);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x46);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x47);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x48);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x49);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4a);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4c);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4e);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  s1st_set_sys_byte(1,8);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_06061028(0xbc,0x6064240);
  f_060610A0(0xbc);
  (*(volatile u32 *)0x06023B04) = 0x98a;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4900000,0x2c00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  iVar1 = f_06060F90(0xbc);
  *(undefined1 *)(iVar1 + 0x5c) = 3;
  f_06061028(0xbc,0x60642a0);
  f_0605E3D4(&(*(undefined4 *)((u8 *)pipe_frame + 0x14)),&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),0,5);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4900000,0x2e00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_run_script(7,0x60630f0);
  x022_wait(7);
  x022_actor_run_script(0x3d,0x60630f0);
  x022_wait(5);
  x022_actor_run_script(0x20,0x60630f0);
  x022_wait(3);
  x022_actor_run_script(0x28,0x60630f0);
  x022_wait(7);
  x022_actor_run_script(0x2b,0x60630f0);
  x022_wait(5);
  x022_actor_run_script(7,0x60630f0);
  x022_wait(7);
  x022_actor_run_script(0x3d,0x60630f0);
  x022_wait(5);
  x022_actor_run_script(0x20,0x60630f0);
  x022_wait(3);
  x022_actor_run_script(0x28,0x60630f0);
  x022_wait(7);
  x022_actor_run_script(0x2b,0x60630f0);
  x022_wait(0x5a);
  x022_say(0x28,0x80);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  s1st_set_sys_byte(1,7);
  x022_say_face(0x38,0x80,0xe6);
  x022_actor_stop(0x3d);
  x022_actor_stop(0x28);
  x022_actor_stop(7);
  x022_actor_stop(0x1f);
  x022_actor_stop(0x20);
  x022_actor_stop(0x2b);
  x022_actors_face_each_other(7,0x1f);
  x022_actors_face_each_other(0x2b,0x28);
  x022_wait(0x14);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_to(0x20,0);
  x022_actor_turn_to(0x2b,0);
  x022_actor_turn_to(0x28,0);
  x022_camera_set_speed(0x100000,0x80000);
  x022_camera_move(0x3d00000,-1,0x5100000,1);
  x022_wait(0x14);
  x022_camera_wait();
  x022_say(7,0x80);
  x022_say_face(0x38,0x80,0xe6);
  f_0605E4EC();
  x022_actor_set_anim(0x38,4);
  x022_actor_wait_anim(0x38);
  x022_say_face(0x38,0x80,0xe6);
  x022_wait(0x10);
  x022_actor_set_anim(0x38,3);
  x022_actor_wait_anim(0x38);
  x022_say_face(0x38,0x80,0xe6);
  x022_camera_move(0x4900000,-1,0x2d00000,0);
  x022_actor_boing(0x1f,1);
  x022_say(0x1f,0x80);
  x022_actor_wait_script(0x1f);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3d,0);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x28,0);
  x022_actor_turn_to(0x20,0);
  x022_actor_turn_to(0x28,0);
  x022_actor_turn_to(0x2b,0);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  return;
}

ORIG(0x0605EB50) void f_0605EB50(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  undefined4 uVar2;
  
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0x1f;
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0x3d;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0x28;
  (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = 0x2b;
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = 0x38;
  (*(undefined4 *)((u8 *)pipe_frame + 0x18)) = 0;
  uVar2 = 5;
  x022_camera_move(0x3d00000,-1,0x5100000,0);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  x022_load_char_sprites(0x60635fc,0x240000);
  s1st_load_wait();
  x022_actors_add(0x6063524);
  x022_actor_turn_toward(0x20,0x38);
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0xc) = *(int *)(iVar1 + 0xc) + 0x200000;
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + 0x180000;
  iVar1 = x005_obj_create(0x1196,0x100000,0,0x10000);
  (*(volatile u32 *)0x060645E4) = iVar1;
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0x1c) = 0;
    *(undefined4 *)(iVar1 + 0x20) = 0;
    *(undefined4 *)(iVar1 + 0x24) = 0;
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    *(undefined1 *)((*(volatile u32 *)0x060645E4) + 0x61) = 0;
    *(byte *)((*(volatile u32 *)0x060645E4) + 0x62) = *(byte *)((*(volatile u32 *)0x060645E4) + 0x62) | 2;
    *(byte *)((*(volatile u32 *)0x060645E4) + 0x5c) = *(byte *)((*(volatile u32 *)0x060645E4) + 0x5c) | 0x40;
    x005_obj_set_script((*(volatile u32 *)0x060645E4),0x6063170);
  }
  (*(volatile u16 *)0x060645E0) = 0;
  iVar1 = x002_flag_test(0xc6f);
  if (iVar1 == 0) {
    s1st_sound_cmd(0x3e);
    iVar1 = x022_actor_get(0x38);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    f_0605F4E0();
  }
  else {
    s1st_sound_cmd(0x2a);
    iVar1 = x022_actor_get(0x3e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    uVar2 = 6;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    f_0605EDA0();
  }
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  f_0605E484(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),uVar2);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3d00000,0x5d00000);
  x022_wait(0x14);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x0605EDA0) void f_0605EDA0(void)
{
  int iVar1;
  
  x022_actor_turn_toward(7,0x38);
  x022_actor_turn_toward(0x1f,0x38);
  x022_actor_turn_toward(0x20,0x38);
  x022_actor_turn_toward(0x3d,0x38);
  x022_actor_turn_toward(0x28,0x38);
  x022_actor_turn_toward(0x2b,0x38);
  (*(volatile u32 *)0x06023B04) = 0x997;
  x022_actor_boing(0x38,1);
  x022_actor_wait_script(0x38);
  x022_say_face(0x38,0x80,0xe6);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x38);
  x022_actor_turn_toward(0x1f,0x38);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_set_anim(0x38,4);
  x022_actor_wait_anim(0x38);
  x022_say_face(0x38,0x80,0xe6);
  x022_actor_set_anim(0x2b,3);
  x022_say(0x2b,0x80);
  x022_actor_wait_anim_id(0x2b,3);
  x022_actor_balloon(0x38,7);
  x022_actor_boing(0x38,1);
  x022_actor_wait_script(0x38);
  x022_say_face(0x38,0x80,0xe6);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(10);
  x022_actor_boing(0x28,2);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_wait(10);
  x022_actor_turn_toward(0x28,0x38);
  x022_actor_turn_toward(0x2b,0x38);
  x022_say(0x28,0x80);
  x022_actor_balloon(0x38,8);
  x022_actor_boing(0x38,3);
  x022_actor_wait_script(0x38);
  x022_actor_turn_toward(0x20,0x38);
  x022_actor_set_anim(0x20,3);
  x022_say(0x20,0x80);
  x022_actor_wait_anim_id(0x20,3);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_turn_toward(7,0x38);
  x022_actor_turn_toward(0x1f,0x38);
  x022_actor_balloon(0x38,0);
  x022_wait(0x10);
  x022_actor_set_anim(0x38,4);
  x022_actor_wait_anim(0x38);
  x022_say_face(0x38,0x80,0xe6);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x38,3);
  x022_actor_wait_anim(0x38);
  x022_say_face(0x38,0x80,0xe6);
  x022_actor_balloon(0x28,0);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x38,0x28);
  x022_actor_set_anim(0x38,4);
  x022_actor_wait_anim(0x38);
  x022_say_face(0x38,0x80,0xe6);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3d00000,0x5100000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_turn_toward(0x1f,0x38);
  x022_say(0x1f,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x38,3);
  x022_actor_wait_anim(0x38);
  x022_actor_set_anim(0x38,2);
  x022_actor_walk_to(0x38,0x3d00000,0x5300000);
  x022_actor_wait_move(0x38);
  x022_actor_set_anim(0x38,1);
  x022_wait(0x1e);
  x022_actor_balloon(0x1f,5);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(10);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_boing(0x1f,2);
  x022_say(0x1f,0x80);
  (*(volatile u16 *)0x060645E0) = 1;
  s1st_task_add(FN(0x0605FB5C),0x100);
  s1st_task_add(FN(0x0605FC38),0x100);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0,0,0x1f);
  s1st_fade_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0x1f,0x1f,0);
  s1st_fade_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0,0x1f,0);
  s1st_fade_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0x1f,0,0);
  s1st_fade_wait();
  x022_wait(0x1e);
  s1st_task_remove(FN(0x0605FC38));
  s1st_task_remove(FN(0x0605FB5C));
  iVar1 = (*(volatile u32 *)0x060645E4);
  *(dword *)((*(volatile u32 *)0x060645E4) + 0xc) = 0x10000000;
  *(dword *)(iVar1 + 0x14) = 0x10000000;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  (*(volatile u32 *)0x06023AF4) = 0x78;
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x022_actor_set_anim(0x2b,3);
  x022_say(0x2b,0x80);
  x022_actor_wait_anim_id(0x2b,3);
  x022_actor_boing(0x38,2);
  x022_actor_wait_script(0x38);
  x022_wait(0x14);
  x022_actor_boing(0x28,2);
  x022_say(0x28,0x80);
  x022_actor_wait_script(0x28);
  x022_say(0x38,0x80);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_actors_face_each_other(7,0x3d);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x38);
  x022_actor_turn_toward(0x3d,0x38);
  x022_actor_turn_toward(0x28,0x38);
  x022_actor_turn_toward(0x2b,0x38);
  x022_wait(0x14);
  x022_actor_boing(0x20,1);
  x022_say(0x20,0x80);
  x022_actor_wait_script(0x20);
  x022_actor_balloon(0x38,8);
  x022_actor_boing(0x38,1);
  x022_actor_wait_script(0x38);
  x022_say(0x38,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_boing(0x38,1);
  x022_say(0x38,0x80);
  x022_actor_wait_script(0x38);
  x022_actor_set_anim(0x1f,3);
  x022_say(0x1f,0x80);
  x022_actor_wait_anim_id(0x1f,3);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3b00000,0x4f00000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(0x1e);
  x022_actor_balloon(0x38,6);
  x022_actor_boing(0x38,2);
  x022_actor_wait_script(0x38);
  x022_say(0x38,0x80);
  x022_actor_turn_toward(7,0x38);
  x022_actor_turn_toward(0x1f,0x38);
  x022_actor_turn_toward(0x3d,0x38);
  x022_wait(0x10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_set_anim(0x38,2);
  x022_actor_walk_to(0x38,0x3d00000,0x5100000);
  x022_actor_wait_move(0x38);
  x022_actor_set_anim(0x38,1);
  x022_say(0x38,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x38);
  x022_actor_turn_toward(0x1f,0x38);
  x022_actor_balloon(7,7);
  x022_actor_balloon(0x1f,7);
  x022_wait(10);
  x022_actor_boing(0x38,2);
  x022_actor_wait_script(0x38);
  x022_say(0x38,0x80);
  x022_actor_boing(7,1);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x10);
  x022_actor_turn_toward(0x1f,0x38);
  x022_actor_turn_toward(7,0x38);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_join_force(0x38,1);
  x022_actor_set_anim(0x38,3);
  x022_say(0x38,0x80);
  x022_actor_wait_anim_id(0x38,3);
  return;
}

ORIG(0x0605F4E0) void f_0605F4E0(void)
{
  int iVar1;
  char cVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x9b4;
  x022_actor_turn_toward(7,0x3e);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_turn_toward(0x20,0x3e);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x28,0x3e);
  x022_actor_turn_toward(0x2b,0x3e);
  x022_say_face(0x3e,0x80,0xe6);
  x022_say_face(0x3e,0x80,0xe6);
  x022_actor_boing(0x28,1);
  x022_say(0x28,0x80);
  x022_actor_wait_script(0x28);
  x022_say_face(0x3e,0x80,0xe6);
  x022_actor_boing(0x2b,2);
  x022_say(0x2b,0x80);
  x022_actor_wait_script(0x2b);
  x022_say_face(0x3e,0x80,0xe6);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_say_face(0x3e,0x80,0xe6);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x38);
  x022_actor_turn_toward(0x1f,0x38);
  x022_say_face(0x3e,0x80,0xe6);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_say_face(0x3e,0x80,0xe6);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_balloon(0x3f,0);
  x022_wait(0x14);
  x022_say_face(0x3e,0x80,0xe6);
  x022_actor_boing(0x28,1);
  x022_say(0x28,0x80);
  x022_actor_wait_script(0x28);
  x022_actor_balloon(0x3f,8);
  x022_wait(0x14);
  x022_actor_set_anim(0x20,3);
  x022_say(0x20,0x80);
  x022_actor_wait_anim_id(0x20,3);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x38);
  x022_actor_turn_toward(0x1f,0x38);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_say_face(0x3e,0x80,0xe6);
  x022_actor_boing(7,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x2b,1);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xe6);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x38);
  x022_actor_turn_toward(0x1f,0x38);
  x022_say_face(0x3e,0x80,0xe6);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3d00000,0x5300000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_wait(0x1e);
  x022_actor_balloon(0x1f,5);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_actor_set_anim(0x1f,4);
  x022_say(0x1f,0x80);
  x022_actor_wait_anim_id(0x1f,4);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  iVar1 = x022_actor_get(0x1f);
  *(dword *)((*(volatile u32 *)0x060645E4) + 0x10) = *(int *)(iVar1 + 0x10) - 0x140000;
  (*(volatile u16 *)0x060645E0) = 1;
  s1st_task_add(FN(0x0605FB5C),0x100);
  s1st_task_add(FN(0x0605FC38),0x100);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0,0,0x1f);
  s1st_fade_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0x1f,0x1f,0);
  s1st_fade_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0,0x1f,0);
  s1st_fade_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0x1f,0,0);
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u16 *)0x060645E0) = 1;
  s1st_task_add(FN(0x0605FB5C),0x100);
  s1st_task_add(FN(0x0605FC38),0x100);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0,0,0x1f);
  s1st_fade_wait();
  x022_wait(0x18);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0x1f,0x1f,0);
  s1st_fade_wait();
  x022_wait(0x18);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0,0x1f,0);
  s1st_fade_wait();
  x022_wait(0x18);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0x1f,0,0);
  s1st_fade_wait();
  x022_wait(0x18);
  s1st_task_remove(FN(0x0605FC38));
  s1st_task_remove(FN(0x0605FB5C));
  iVar1 = (*(volatile u32 *)0x060645E4);
  *(dword *)((*(volatile u32 *)0x060645E4) + 0xc) = 0x10000000;
  *(dword *)(iVar1 + 0x14) = 0x10000000;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  (*(volatile u32 *)0x06023AF4) = 0x78;
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x022_actor_boing(0x3e,3);
  x022_say_face(0x3e,0x80,0x38);
  x022_actor_set_anim(0x2b,3);
  x022_say(0x2b,0x80);
  x022_actor_wait_anim_id(0x2b,3);
  x022_actor_boing(0x3e,3);
  x022_actor_balloon(0x3f,8);
  x022_say_face(0x3e,0x80,0x38);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_boing(0x3e,3);
  cVar2 = '\0';
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0x38);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_say_face(0x3e,0x80,0x38);
  x022_actor_boing(0x3e,3);
  x022_actor_wait_script(0x3e);
  x022_actor_sprite_mode(0x3e,1);
  x022_wait(0x1e);
  iVar1 = x022_actor_get(0x3e);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  do {
    *(undefined1 *)(iVar1 + 0x5c) = 0x41;
    x022_wait(2);
    *(undefined1 *)(iVar1 + 0x5c) = 0x40;
    x022_wait(2);
    cVar2 = cVar2 + '\x01';
  } while (cVar2 < '\x0f');
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_wait(0x5a);
  x022_actor_boing(0x1f,3);
  x022_actor_wait_script(0x1f);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3d00000,0x5300000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3d,7);
  x022_wait(10);
  x022_say(0x3d,0x80);
  return;
}

ORIG(0x0605FB5C) uint f_0605FB5C(void)
{
  uint uVar1;
  int iVar2;
  
  iVar2 = (*(volatile u32 *)0x060645E4);
  uVar1 = (uint)(*(volatile u16 *)0x060645E0);
  if (uVar1 == 2) {
    *(int *)((*(volatile u32 *)0x060645E4) + 0x1c) = *(int *)((*(volatile u32 *)0x060645E4) + 0x1c) + 0x400;
    *(int *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) + 0x400;
    *(int *)(iVar2 + 0x24) = *(int *)(iVar2 + 0x24) + 0x400;
    if (*(int *)(iVar2 + 0x1c) < (int)0xa000) {
      return 2;
    }
    (*(volatile u16 *)0x060645E0) = 3;
    return 2;
  }
  if (uVar1 < 3) {
    if (uVar1 != 1) {
      return uVar1;
    }
    iVar2 = x022_actor_get(0x1f);
    *(dword *)((*(volatile u32 *)0x060645E4) + 0xc) = *(int *)(iVar2 + 0xc) + 0x140000;
    iVar2 = x022_actor_get(0x1f);
    *(dword *)((*(volatile u32 *)0x060645E4) + 0x10) = *(int *)(iVar2 + 0x10) - 0x280000;
    uVar1 = x022_actor_get(0x1f);
    iVar2 = (*(volatile u32 *)0x060645E4);
    *(undefined4 *)((*(volatile u32 *)0x060645E4) + 0x14) = *(undefined4 *)(uVar1 + 0x14);
    *(dword *)(iVar2 + 0x3c) = 0x80000000;
    *(dword *)(iVar2 + 0x40) = 0x80000000;
    *(dword *)(iVar2 + 0x44) = 0x80000000;
  }
  else {
    if (uVar1 != 3) {
      return uVar1;
    }
    *(int *)((*(volatile u32 *)0x060645E4) + 0x1c) = *(int *)((*(volatile u32 *)0x060645E4) + 0x1c) + -0x400;
    *(int *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) + -0x400;
    *(int *)(iVar2 + 0x24) = *(int *)(iVar2 + 0x24) + -0x400;
    uVar1 = 3;
    if (0x6000 < *(int *)(iVar2 + 0x1c)) {
      return 3;
    }
  }
  (*(volatile u16 *)0x060645E0) = 2;
  return uVar1;
}

ORIG(0x0605FC38) void f_0605FC38(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  
  iVar5 = 0x3e;
  iVar1 = x002_flag_test(0xc6f);
  if (iVar1 != 0) {
    iVar5 = 0x38;
  }
  if ((*(volatile u8 *)0x06063634) == '\0') {
    iVar1 = x005_obj_create(0x1196,*(int *)((*(volatile u32 *)0x060645E4) + 0xc),*(int *)((*(volatile u32 *)0x060645E4) + 0x10),
                            *(int *)((*(volatile u32 *)0x060645E4) + 0x14));
    if (iVar1 != 0) {
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      psVar4 = (short *)(iVar1 + 0x6a);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      *(dword *)(iVar1 + 0x34) = 0x40000;
      *(dword *)(iVar1 + 0x38) = 0x20000;
      *(undefined4 *)(iVar1 + 0x1c) = 0x4000;
      *(undefined4 *)(iVar1 + 0x20) = 0x4000;
      *(undefined4 *)(iVar1 + 0x24) = 0x4000;
      *(undefined2 *)(iVar1 + 0x68) = 0;
      *psVar4 = 0;
      iVar2 = x022_actor_get(iVar5);
      iVar3 = s1st_cos((int)*psVar4);
      *(int *)(iVar1 + 0x3c) = *(int *)(iVar2 + 0xc) + iVar3 * 0x18;
      *(dword *)(iVar1 + 0x40) = 0xff7c0000;
      iVar5 = x022_actor_get(iVar5);
      iVar2 = s1st_sin((int)*psVar4);
      *(int *)(iVar1 + 0x44) = *(int *)(iVar5 + 0x14) + iVar2 * 0x18;
      *(dword *)(iVar1 + 0x70) = FN(0x0605FD58);
      x005_obj_set_script(iVar1,0x6063610);
    }
  }
  (*(volatile u8 *)0x06063634) = (*(volatile u8 *)0x06063634) + '\x01';
  if ('\x03' < (*(volatile s8 *)0x06063634)) {
    (*(volatile u8 *)0x06063634) = '\0';
  }
  return;
}

ORIG(0x0605FD58) void f_0605FD58(int param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  
  iVar5 = 0x3e;
  iVar2 = x002_flag_test(0xc6f);
  if (iVar2 != 0) {
    iVar5 = 0x38;
  }
  sVar1 = *(short *)(param_1 + 0x68);
  if (sVar1 < 0xb) {
    *(short *)(param_1 + 0x68) = sVar1 + 1;
  }
  else {
    psVar4 = (short *)(param_1 + 0x6a);
    *psVar4 = *psVar4 + 0x1999;
    iVar2 = x022_actor_get(iVar5);
    iVar3 = s1st_cos((int)*psVar4);
    *(int *)(param_1 + 0xc) = *(int *)(iVar2 + 0xc) + iVar3 * 0x18;
    *(dword *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 0x29000;
    iVar2 = x022_actor_get(iVar5);
    iVar5 = s1st_sin((int)*psVar4);
    *(int *)(param_1 + 0x14) = *(int *)(iVar2 + 0x14) + iVar5 * 0x18;
    *(dword *)(param_1 + 0x3c) = 0x80000000;
    *(dword *)(param_1 + 0x40) = 0x80000000;
    *(dword *)(param_1 + 0x44) = 0x80000000;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E130(void);

ORIG(0x0605E130) int f_0605E130(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0xa43;
  x022_say(0x8b4,0x80);
  x022_actor_run_script(7,0x60630d0);
  x022_actor_wait_script(7);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_D108 ((s32 (*)())FN1ST(0x0600D108))
#define s1st_E590 ((s32 (*)())FN1ST(0x0600E590))
#define f_0606007C ((s32 (*)())FN(0x0606007C))
#define f_06060BFC ((s32 (*)())FN(0x06060BFC))
#define f_06060C7C ((s32 (*)())FN(0x06060C7C))
#define f_060612C0 ((s32 (*)())FN(0x060612C0))
#define f_06061BDC ((s32 (*)())FN(0x06061BDC))
void f_0605FE0C(void);

ORIG(0x0605FE0C) void f_0605FE0C(void)
{
  (*(u8 *volatile *)0x06065404) = (u8 *)*(*(u32 *volatile *)0x00290000);
  if ((((int)(char)*(*(u8 *volatile *)0x06065404) & 2U) == 0) || (((int)(char)*(*(u8 *volatile *)0x06065404) & 0x80U) != 0)) {
    (*(volatile u32 *)0x060647F4) = 0x29210c;
    (*(volatile u16 *)0x060647F0) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x060647F4) = 0x60a000c;
    (*(volatile u16 *)0x060647F0) = (*(volatile u16 *)0x060A0008);
  }
  f_06060BFC();
  f_06060C7C(0x6063648);
  f_060612C0((int)(char)*(undefined2 *)(*(int *)((*(u8 *volatile *)0x06065404) + 0xc) + 0xc));
  f_06061BDC();
  *(*(u8 *volatile *)0x06065404) = *(*(u8 *volatile *)0x06065404) & 0xfb;
  s1st_DEC0(0x100000);
  *(*(u8 *volatile *)0x06065404) = *(*(u8 *volatile *)0x06065404) & 0xf7;
  s1st_09D0C(1,3);
  s1st_DEC0(0x10000);
  s1st_E590(0x43);
  s1st_set_sys_byte(1,0x15);
  s1st_A234(0,0);
  s1st_D108(1,0xe);
  f_0606007C(5,0xffffffff,7);
  (*(volatile u8 *)0x06065400) = 0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605FF1C(void);

ORIG(0x0605FF1C) undefined4 f_0605FF1C(void)
{
  f_0605FE0C();
  s1st_task_add(FN(0x06060D08),0x100);
  s1st_task_add(FN(0x06061C28),0x100);
  s1st_task_add(FN(0x060600F0),0x100);
  s1st_task_add(FN(0x060602B4),0);
  s1st_task_add(FN(0x06061290),0);
  return 0;
}


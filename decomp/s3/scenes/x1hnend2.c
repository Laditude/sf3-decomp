/* X1HNEND2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-03: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_0A274 ((s32 (*)())0x0600A274)
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_C91C ((s32 (*)())0x0600C91C)
#define s1st_CB28 ((s32 (*)())0x0600CB28)
#define s1st_CC60 ((s32 (*)())0x0600CC60)
#define s1st_CCD4 ((s32 (*)())0x0600CCD4)
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define s1st_E5EC ((s32 (*)())0x0600E5EC)
#define s1st_sin ((s32 (*)())0x06005804)
#define s1st_sprite ((s32 (*)())0x06015740)
#define x006_4851C ((s32 (*)())0x06043E8C)
#define x006_gouraud_build ((s32 (*)())0x06043D84)
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_light_get ((s32 (*)())0x06043E5C)
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define x006_map_get_block ((s32 (*)())0x06043D90)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define x006_stream_busy ((s32 (*)())0x06043DA8)
#define FUN_06020dda ((s32 (*)())0x06020DDA)
#define f_0605ED5C ((s32 (*)())0x0605ED5C)
#define f_0605F9F4 ((s32 (*)())0x0605F9F4)
#define f_0605FA74 ((s32 (*)())0x0605FA74)
#define f_0605FD88 ((s32 (*)())0x0605FD88)
#define f_06060050 ((s32 (*)())0x06060050)
#define f_0606086C ((s32 (*)())0x0606086C)
#define f_06060C6C ((s32 (*)())0x06060C6C)
#define f_060614DC ((s32 (*)())0x060614DC)
void f_0605E078(void);
undefined4 f_0605E174(void);
void f_0605E32C(void);
void f_0605E938(void);
void f_0605EBA0(void);
void f_0605EC10(void);
void f_0605EC60(void);
undefined4 f_0605EF4C(int param_1);
void f_0605EFD0(void);
undefined4 f_0605F058(void);
void f_060600B8(void);
void f_06060348(void);
void f_06060448(void);
void f_060605C4(void);

ORIG(0x0605E078) void f_0605E078(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0x5a0000,0x14);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x8c0000,0x5f20000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x022_wait(0x14);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E174) undefined4 f_0605E174(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  s1st_E5EC(0,8,0x13f,0xe7,0x2800,0xa0,0x78);
  s1st_CCD4(0,8,0x13f,0xe7);
  s1st_CB28(5,0xc);
  s1st_CB28(1,0xc);
  x002_flag_set(0x13f);
  s1st_DEC0(0x10);
  x002_flag_clear(0x13f);
  s1st_wait_frames(2);
  x006_invalidate_stream();
  x006_rebuild_blocks();
  s1st_sound_cmd(0x285);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    f_06060C6C();
    iVar2 = x006_light_get();
    (*(volatile u32 *)0x06063FE0) = iVar2;
    *(word *)(iVar2 + 0x1c) = 0x100;
    *(undefined2 *)(iVar2 + 0x1e) = 0xff80;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    s1st_sound_cmd(0x2b);
    f_0605E32C();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    f_0605ED5C();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xb) {
    x002_cutscene_begin();
    s1st_task_add(0x605ee38,0x100);
    x022_actor_set_pos(7,0xb50000,0x50d0000);
    puVar1 = (*(u16 *volatile *)0x0603CA80);
    (*(u16 *volatile *)0x0603CA80)[1] = 0x2000;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
    x022_camera_move(0xb50000,-1,0x50d0000,0);
    x002_cutscene_end();
  }
  x002_cutscene_begin();
  f_0605EC10();
  (*(volatile u8 *)0x060B8BC4) = 0x21;
  (*(volatile u8 *)0x060B8BC3) = 0x21;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E32C) void f_0605E32C(void)
{
  word *pwVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  
  uVar4 = 0;
  x002_cutscene_begin();
  x022_load_char_sprites(0x6062d38,0x267000);
  s1st_load_wait();
  x022_actors_add(0x6062ae0);
  do {
    piVar3 = (int *)(uVar4 * 4 + 0x6063f90);
    *piVar3 = uVar4 + 0x41;
    iVar2 = x022_actor_get(uVar4 + 0x41);
    *(undefined4 *)(uVar4 * 4 + 0x6063f40) = *(undefined4 *)(iVar2 + 0xc);
    iVar2 = x022_actor_get(*piVar3);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
    iVar2 = x022_actor_get(*piVar3);
    *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
    x022_actor_set_anim(*piVar3,0);
    iVar2 = x022_actor_get(*piVar3);
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    iVar2 = x022_actor_get(*piVar3);
    *(undefined4 *)(iVar2 + 0x1c) = 0x1999;
    iVar2 = x022_actor_get(*piVar3);
    *(undefined4 *)(iVar2 + 0x20) = 0x1999;
    iVar2 = x022_actor_get(*piVar3);
    *(undefined4 *)(iVar2 + 0x24) = 0x1999;
    iVar2 = x022_actor_get(*piVar3);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 0x14);
  f_0605EBA0();
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06063F20) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06063F24) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06063F28) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06063F2C) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06063F30) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06063F34) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  s1st_task_add(0x605ec60,0x100);
  iVar2 = f_0605FD88(0x25);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x3d);
  *(word *)(iVar2 + 8) = 0xf000;
  x022_actor_set_pos(0x3e,0xd00000,0x4410000);
  iVar2 = x022_actor_get(0x3e);
  *(undefined2 *)(iVar2 + 8) = 0;
  x022_actor_set_pos(7,0x9a0000,0x5170000);
  iVar2 = x022_actor_get(7);
  *(word *)(iVar2 + 8) = 0x8000;
  x022_actor_set_pos(0x40,0x8a0000,0x5470000);
  iVar2 = x022_actor_get(0x40);
  *(word *)(iVar2 + 8) = 0x8000;
  x022_actor_set_pos(0x1f,0x6f0000,0x5830000);
  iVar2 = x022_actor_get(0x1f);
  *(word *)(iVar2 + 8) = 0x8000;
  iVar2 = x002_flag_test(0x81b);
  if (iVar2 == 0) {
    x022_actor_set_pos(0x2a,0x620000,0x5b40000);
    iVar2 = x022_actor_get(0x2a);
    *(word *)(iVar2 + 8) = 0x8000;
  }
  else {
    iVar2 = x022_actor_get(0x2a);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
  }
  iVar2 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(u32 *volatile *)0x0603CA80);
  pwVar1[8] = 0;
  pwVar1[9] = 0x1e;
  *pwVar1 = 0xec00;
  pwVar1[1] = 0x17f4;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  pwVar1 = (*(u32 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u32 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar1 + 2) = 0xfd560000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfd560000;
  x022_camera_move(0xa10000,0,0x5530000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x3c);
  (*(volatile u32 *)0x06023B04) = 0x96b;
  x022_say(0x1f,0x80);
  x022_actor_turn_toward(0x40,0x1f);
  x022_wait(0x14);
  x022_say(0x40,0x80);
  x022_wait(0x1e);
  x022_actor_boing(7,1);
  x022_actor_wait_script(7);
  x022_say(7,0x80);
  x022_wait(5);
  x022_actor_turn_toward(0x20,7);
  x022_wait(10);
  x022_actor_set_anim(0x20,3);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x20);
  x022_wait(0x14);
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_actor_turn_toward(0x40,0x20);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x40);
  x022_say(0x20,0x80);
  x002_prefetch_exit(1);
  x022_wait(0x14);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  uVar4 = 0;
  iVar2 = x006_light_get();
  (*(volatile u32 *)0x06063FE0) = iVar2;
  *(word *)(iVar2 + 0x1c) = 0x100;
  *(undefined2 *)(iVar2 + 0x1e) = 0xff80;
  s1st_debug_print_dec((int)(short)*(word *)(iVar2 + 0x1c),0x13,0x13);
  s1st_debug_print_dec((int)*(short *)((*(volatile u32 *)0x06063FE0) + 0x1e),0x13,0x14);
  pwVar1 = (*(u32 *volatile *)0x0603CA80);
  pwVar1[8] = 0;
  pwVar1[9] = 0x3c;
  x022_camera_set_speed(0x30000,0x18000);
  pwVar1 = (*(u32 *volatile *)0x0603CA80);
  *(*(u32 *volatile *)0x0603CA80) = 0xfdb0;
  pwVar1[1] = 0x7c48;
  *(dword *)(pwVar1 + 2) = 0xfce40000;
  x022_camera_move(0x870000,0xffa90000,0x46e0000,1);
  x022_camera_wait();
  do {
    piVar3 = (int *)(uVar4 * 4 + 0x6063f90);
    iVar2 = x022_actor_get(*piVar3);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    iVar2 = x022_actor_get(*piVar3);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
    iVar2 = x022_actor_get(*piVar3);
    *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 0x14);
  x022_wait(0x5a);
  x022_camera_set_speed(0x100000,0x10000);
  x022_camera_move(0x870000,0xffd00000,0x17f60000,1);
  x022_wait(300);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x78);
  x022_wait(0x5a);
  s1st_sound_cmd(0xf0);
  x022_wait(0x1e);
  s1st_sound_cmd(0xfb);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_flag_set(0x13f);
  *(*(u8 *volatile *)0x06063FF8) = *(*(u8 *volatile *)0x06063FF8) & 0xf7;
  s1st_DEC0(0x10000);
  x002_flag_clear(0x13f);
  x002_flag_set(0x113);
  f_0606086C(1,0);
  *(*(u8 *volatile *)0x06063FF8) = *(*(u8 *volatile *)0x06063FF8) & 8;
  x002_flag_clear(0x113);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E938) void f_0605E938(void)
{
  int iVar1;
  uint uVar2;
  undefined1 uVar3;
  
  if ((*(volatile u32 *)0x06063F20) < 0x10f) {
    iVar1 = f_0605FD88(0x2c);
    uVar3 = 0;
  }
  else {
    iVar1 = f_0605FD88(0x2c);
    uVar3 = 3;
  }
  *(undefined1 *)(iVar1 + 0x5c) = uVar3;
  if ((*(volatile u32 *)0x06063F24) < 0x10f) {
    iVar1 = f_0605FD88(0x2b);
    uVar3 = 0;
  }
  else {
    iVar1 = f_0605FD88(0x2b);
    uVar3 = 3;
  }
  *(undefined1 *)(iVar1 + 0x5c) = uVar3;
  if ((*(volatile u32 *)0x06063F28) < 0x10f) {
    iVar1 = f_0605FD88(0x2a);
    uVar3 = 0;
  }
  else {
    iVar1 = f_0605FD88(0x2a);
    uVar3 = 3;
  }
  *(undefined1 *)(iVar1 + 0x5c) = uVar3;
  if ((*(volatile u32 *)0x06063F2C) < 0x10f) {
    iVar1 = f_0605FD88(0x29);
    uVar3 = 0;
  }
  else {
    iVar1 = f_0605FD88(0x29);
    uVar3 = 3;
  }
  *(undefined1 *)(iVar1 + 0x5c) = uVar3;
  if ((*(volatile u32 *)0x06063F30) < 0x10f) {
    iVar1 = f_0605FD88(0x27);
    uVar3 = 0;
  }
  else {
    iVar1 = f_0605FD88(0x27);
    uVar3 = 3;
  }
  *(undefined1 *)(iVar1 + 0x5c) = uVar3;
  if ((*(volatile u32 *)0x06063F34) < 0x10f) {
    iVar1 = f_0605FD88(0x28);
    uVar3 = 0;
  }
  else {
    iVar1 = f_0605FD88(0x28);
    uVar3 = 3;
  }
  *(undefined1 *)(iVar1 + 0x5c) = uVar3;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)0x06063F20) =
       (*(volatile u32 *)0x06063F20) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -10;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)0x06063F24) =
       (*(volatile u32 *)0x06063F24) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -10;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)0x06063F28) =
       (*(volatile u32 *)0x06063F28) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -10;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)0x06063F2C) =
       (*(volatile u32 *)0x06063F2C) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -10;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)0x06063F30) =
       (*(volatile u32 *)0x06063F30) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -10;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)0x06063F34) =
       (*(volatile u32 *)0x06063F34) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -10;
  if (300 < (*(volatile u32 *)0x06063F20)) {
    (*(volatile u32 *)0x06063F20) = -300;
  }
  if (300 < (*(volatile u32 *)0x06063F24)) {
    (*(volatile u32 *)0x06063F24) = -300;
  }
  if (300 < (*(volatile u32 *)0x06063F28)) {
    (*(volatile u32 *)0x06063F28) = -300;
  }
  if (300 < (*(volatile u32 *)0x06063F2C)) {
    (*(volatile u32 *)0x06063F2C) = -300;
  }
  if (300 < (*(volatile u32 *)0x06063F30)) {
    (*(volatile u32 *)0x06063F30) = -300;
  }
  if (300 < (*(volatile u32 *)0x06063F34)) {
    (*(volatile u32 *)0x06063F34) = -300;
  }
  return;
}

ORIG(0x0605EBA0) void f_0605EBA0(void)
{
  int iVar1;
  
  x002_flag_set(0x13c);
  iVar1 = x022_actor_get(0x3d);
  *(dword *)(iVar1 + 0x54) = 0x60643e0;
  iVar1 = x022_actor_get(0x3e);
  *(dword *)(iVar1 + 0x54) = 0x60643e0;
  iVar1 = x022_actor_get(0x20);
  *(dword *)(iVar1 + 0x54) = 0x60643e0;
  iVar1 = x022_actor_get(7);
  *(dword *)(iVar1 + 0x54) = 0x60643e0;
  iVar1 = x022_actor_get(0x40);
  *(dword *)(iVar1 + 0x54) = 0x60643e0;
  iVar1 = x022_actor_get(0x2a);
  *(dword *)(iVar1 + 0x54) = 0x60643e0;
  iVar1 = x022_actor_get(0x1f);
  *(dword *)(iVar1 + 0x54) = 0x60643e0;
  return;
}

ORIG(0x0605EC10) void f_0605EC10(void)
{
  int iVar1;
  
  x002_flag_set(0x13c);
  iVar1 = x022_actor_get(0x3d);
  *(dword *)(iVar1 + 0x54) = 0x60643e0;
  iVar1 = x022_actor_get(0x3e);
  *(dword *)(iVar1 + 0x54) = 0x60643e0;
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0x54) = 0x60643e0;
  iVar1 = x022_actor_get(7);
  *(dword *)(iVar1 + 0x54) = 0x60643e0;
  return;
}

ORIG(0x0605EC60) void f_0605EC60(void)
{
  int iVar1;
  uint uVar2;
  int *piVar3;
  uint uVar4;
  
  uVar4 = 0;
  do {
    iVar1 = s1st_rand_n(100);
    if (iVar1 < 3) {
      piVar3 = (int *)(uVar4 * 4 + 0x6063f90);
      iVar1 = x022_actor_get(*piVar3);
      uVar2 = s1st_rand16();
      *(uint *)(iVar1 + 0xc) =
           *(int *)(uVar4 * 4 + 0x6063f40) +
           (uVar2 + ((int)uVar2 / 0x14 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                    -0x14 + -0x28) * 0x10000;
      iVar1 = x022_actor_get(*piVar3);
      *(dword *)(iVar1 + 0x3c) = 0x80000000;
      iVar1 = x022_actor_get(*piVar3);
      uVar2 = s1st_rand16();
      *(uint *)(iVar1 + 0x10) =
           -(uVar2 + ((int)uVar2 / 0x50 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0))
                     * -0x50) - 0x960000;
      iVar1 = x022_actor_get(*piVar3);
      *(dword *)(iVar1 + 0x40) = 0x80000000;
      x022_actor_set_anim(*piVar3,1);
    }
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 0x14);
  return;
}

ORIG(0x0605EF4C) undefined4 f_0605EF4C(int param_1)
{
  x005_obj_move_to(param_1,0xb50000,0xfff60000,0x50d0000);
  return 0;
}

ORIG(0x0605EFD0) void f_0605EFD0(void)
{
  (*(volatile u16 *)0x06062F3C) = (*(volatile u16 *)0x06062F3C) + 1;
  x006_light_set_vector
            ((int)*(short *)((*(volatile u32 *)0x06063FF8) + 0x50) << 0x10,
             (int)*(short *)((*(volatile u32 *)0x06063FF8) + 0x4e) << 0x10,(*(volatile u32 *)0x06062F44));
  (*(volatile u32 *)0x06062F40) = (*(volatile u32 *)0x06062F40) + 0x2666;
  (*(volatile u32 *)0x06062F44) = (*(volatile u32 *)0x06062F44) + (*(volatile u32 *)0x06062D8C);
  if ((int)0x1ffffff < (*(volatile u32 *)0x06062F44)) {
    (*(volatile u32 *)0x06062F44) = (*(volatile u32 *)0x06062F44) + 0xfc000000;
  }
  if ((int)0x75300000 < (*(volatile u32 *)0x06062F40)) {
    (*(volatile u32 *)0x06062F40) = 0;
  }
  if ((int)0x75300000 < (*(volatile u32 *)0x06062F44)) {
    (*(volatile u32 *)0x06062F44) = 0;
  }
  return;
}

ORIG(0x0605F058) undefined4 f_0605F058(void)
{
  undefined4 pipe_r0;
  
  (*(char *volatile *)0x06063FF8) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x06063FF8) & 2U) == 0) || (((int)*(*(char *volatile *)0x06063FF8) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06063FF4) = 0x29210c;
    (*(volatile u16 *)0x06063FF0) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06063FF4) = 0x60a000c;
    (*(volatile u16 *)0x06063FF0) = (*(volatile u16 *)0x060A0008);
  }
  f_0605F9F4();
  f_0605FA74(0x6062e74);
  x006_set_hooks(0x6062f48);
  f_060614DC();
  pipe_r0 = ((s32 (*)())s1st_DEC0)(1);
  return pipe_r0;
}

ORIG(0x060600B8) void f_060600B8(void)
{
  u32 pipe_frame[29];   /* the stack locals at Ghidra's offsets */
  short *psVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  short sVar5;
  int *piVar6;
  ushort *puVar7;
  int *piVar8;
  int *piVar9;
  short *psVar10;
  
  f_060605C4();
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)0x06063FF8) + 0x10) * 0x20000;
  iVar2 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar2;
  iVar2 = 0;
  pcVar4 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar5 = 0;
  do {
    if ((ushort)((sVar5 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999) {
      *pcVar4 = '\x01';
    }
    else {
      *pcVar4 = '\0';
    }
    sVar5 = sVar5 + 0x2000;
    iVar2 = iVar2 + 1;
    pcVar4 = pcVar4 + 1;
  } while (iVar2 < 8);
  s1st_15620();
  s1st_09ADC((int)*(short *)((*(volatile u32 *)0x06063FF8) + 0x30));
  piVar6 = (*(volatile u32 *)0x06063FF4);
  if ((*(volatile u32 *)0x06063FF4) < 0x6000000) {
    piVar6 = (int *)((uint)(*(volatile u32 *)0x06063FF4) | 0x20000000);
  }
  (*(int *)((u8 *)pipe_frame + 0x24)) = (*(volatile u16 *)0x06064380) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x28)) = (*(volatile u16 *)0x060643C4) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(volatile u16 *)0x06064388) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x30)) = (*(volatile u16 *)0x0606438A) * -0x10000;
  iVar2 = (int)(*(volatile u16 *)0x06063FF0);
  if (iVar2 != 0) {
    (*(undefined2 * *)((u8 *)pipe_frame + 0x34)) = &(*(undefined2 *)((u8 *)pipe_frame + 0xC));
    (*(short * *)((u8 *)pipe_frame + 0x38)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar7 = (ushort *)((int)piVar6 + 0x3a);
    (*(undefined2 * *)((u8 *)pipe_frame + 0x3C)) = (undefined2 *)((int)piVar6 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x40)) = piVar6 + 10;
    (*(undefined2 * *)((u8 *)pipe_frame + 0x44)) = (undefined2 *)((int)piVar6 + 0x26);
    psVar10 = (short *)((int)piVar6 + 0x22);
    piVar9 = piVar6 + 9;
    piVar8 = piVar6 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)piVar8 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar10 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar9 << 0x10;
      if ((0 < *piVar6) &&
         (((*(volatile u8 *)0x060643C8) != '\x01' ||
          (((((*(int *)((u8 *)pipe_frame + 0x0)) <= (*(int *)((u8 *)pipe_frame + 0x24)) && ((*(int *)((u8 *)pipe_frame + 0x8)) <= (*(int *)((u8 *)pipe_frame + 0x28)))) && ((*(int *)((u8 *)pipe_frame + 0x2C)) <= (*(int *)((u8 *)pipe_frame + 0x0)))) &&
           ((*(int *)((u8 *)pipe_frame + 0x30)) <= (*(int *)((u8 *)pipe_frame + 0x8)))))))) {
        *(*(undefined2 * *)((u8 *)pipe_frame + 0x34)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x44));
        psVar1 = (*(short * *)((u8 *)pipe_frame + 0x38));
        *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x40));
        (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x3C));
        s1st_CC60(0x60643e0);
        s1st_09ADC((int)*(short *)((*(volatile u32 *)0x06063FF8) + 0x30));
        iVar3 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar3) {
          if ((*puVar7 & 8) != 0) {
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *psVar1 + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          (*(int *)((u8 *)pipe_frame + 0x48)) = iVar3;
          f_06060050(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar6 + 0xb,(*(undefined2 * *)((u8 *)pipe_frame + 0x34)));
          iVar3 = (*(int *)((u8 *)pipe_frame + 0x48));
          FUN_06020dda();
          if (7 < iVar3) {
            iVar3 = 7;
          }
          if ((((int)(short)*puVar7 & 0x10U) == 0) || (((char *)((u8 *)pipe_frame + 0x14))[(int)(short)*puVar7 & 7] != '\0')) {
            s1st_sprite(piVar6[iVar3]);
          }
        }
      }
      iVar2 = iVar2 + -1;
      puVar7 = puVar7 + 0x1e;
      psVar10 = psVar10 + 0x1e;
      piVar9 = piVar9 + 0xf;
      piVar8 = piVar8 + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x3C)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x3C)) + 0x1e;
      piVar6 = piVar6 + 0xf;
      (*(int * *)((u8 *)pipe_frame + 0x40)) = (*(int * *)((u8 *)pipe_frame + 0x40)) + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x44)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x44)) + 0x1e;
    } while (iVar2 != 0);
  }
  s1st_15650();
  return;
}

ORIG(0x06060348) void f_06060348(void)
{
  u32 pipe_frame[20];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  short *psVar3;
  dword a0;
  
  f_060605C4();
  iVar1 = x002_flag_test(0x111);
  if (iVar1 == 1) {
    x006_gouraud_build();
  }
  ((dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  iVar1 = 0;
  a0 = 0x604af80;
  psVar3 = (short *)0x604ad00;
  do {
    if (-1 < *psVar3) {
      ((int *)((u8 *)pipe_frame + 0x0))[0] = (int)psVar3[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x24)) = (int)psVar3[2] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[2] = (int)psVar3[3] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[1] = 0;
      (*(int *)((u8 *)pipe_frame + 0x20)) = ((int *)((u8 *)pipe_frame + 0x0))[0];
      (*(int *)((u8 *)pipe_frame + 0x28)) = ((int *)((u8 *)pipe_frame + 0x0))[2];
      s1st_CC60(0x60643e0);
      if ((psVar3[1] < (short)0x56a) && (iVar2 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x20)),0xb40000), -1 < iVar2)) {
        f_06060050(((int *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_sprite(a0);
      }
    }
    a0 = a0 + 0x14;
    iVar1 = iVar1 + 1;
    psVar3 = psVar3 + 5;
  } while (iVar1 < 0x40);
  return;
}

ORIG(0x06060448) void f_06060448(void)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  dword dVar6;
  dword a0;
  
  iVar1 = x006_stream_busy();
  if (iVar1 != 0) {
    (*(volatile u8 *)0x06062F74) = '\x01';
  }
  iVar1 = 0;
  x006_4851C();
  ((dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  a0 = 0x2beee0;
  dVar6 = 0x2be7d8;
  psVar5 = (short *)0x2bfa98;
  do {
    if (-1 < *psVar5) {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)psVar5[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)psVar5[2] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)psVar5[3] << 0x10;
      s1st_CC60(0x60643e0);
      iVar2 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x0)),0x500000);
      if ((*(volatile u8 *)0x06062F74) != '\0') {
        iVar3 = (int)psVar5[3];
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0x1f;
        }
        iVar4 = (int)psVar5[1];
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x1f;
        }
        iVar3 = x006_map_get_block((int)(short)(iVar4 >> 5),(int)(short)(iVar3 >> 5));
        if (iVar3 == 0) goto LAB_06060554;
        *(undefined2 *)(dVar6 + 8) = *(undefined2 *)(iVar3 + 8);
        *(undefined2 *)(dVar6 + 4) = *(undefined2 *)(iVar3 + 4);
        *(undefined2 *)(dVar6 + 2) = *(undefined2 *)(iVar3 + 2);
      }
      if (((psVar5[1] < (short)0x56a) && (-1 < iVar2)) && (*(short *)(dVar6 + 2) != 0xff)) {
        f_06060050(&(*(int *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_sprite(a0);
      }
    }
LAB_06060554:
    a0 = a0 + 0x14;
    dVar6 = dVar6 + 0xc;
    iVar1 = iVar1 + 1;
    psVar5 = psVar5 + 4;
    if (0x95 < iVar1) {
      if ('\0' < (*(volatile u8 *)0x06062F74)) {
        (*(volatile u8 *)0x06062F74) = (*(volatile u8 *)0x06062F74) + -1;
      }
      return;
    }
  } while( true );
}

ORIG(0x060605C4) void f_060605C4(void)
{
  int iVar1;
  int iVar2;
  
  x006_light_get();
  s1st_15620();
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile u16 *)0x06023A1C));
  iVar1 = s1st_sin((int)(*(volatile u16 *)0x06062F72));
  iVar1 = s1st_slMulFX(iVar1,0x18000);
  iVar2 = s1st_sin((int)(*(volatile u16 *)0x06062F70));
  iVar2 = s1st_slMulFX(iVar2,0x19999);
  s1st_slTranslate(0,iVar2,iVar1);
  s1st_0A274(0x60643e0);
  s1st_15650();
  (*(volatile u16 *)0x06062F70) = (*(volatile u16 *)0x06062F70) + 0x2d8;
  (*(volatile u16 *)0x06062F72) = (*(volatile u16 *)0x06062F72) + 0x2d8;
  (*(volatile u16 *)0x06062F76) = (*(volatile u16 *)0x06062F76) + 0x1b4;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E114(void);

ORIG(0x0605E114) int f_0605E114(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_flag_set(0xc9f);
  x022_actors_face_each_other(0x3d,7);
  (*(volatile u32 *)0x06023B04) = 0x971;
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,-0x8000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EE38(void);

static inline __attribute__((always_inline)) s32 s1st_asr7_20DFE(s32 v)
{
    register s32 r4 __asm__("r4") = v;
    __asm__ volatile("jsr @%1\n\tnop" : "+r"(r4) : "r"(0x06020DFE) : "pr", "t");
    return r4;
}
ORIG(0x0605EE38) void f_0605EE38(void)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = s1st_rand_n(100);
  if (iVar1 < 0x50) {
    iVar1 = s1st_rand16();
    iVar2 = s1st_asr7_20DFE((iVar1 < 0) ? iVar1 + 0x7f : iVar1);
    iVar2 = (iVar1 - iVar2 * 0x80 + 0x4cd) * 0x10000;
    uVar3 = s1st_rand16();
    iVar4 = s1st_rand16();
    iVar5 = s1st_asr7_20DFE((iVar4 < 0) ? iVar4 + 0x7f : iVar4);
    iVar1 = x005_obj_create(0x1191,(iVar4 - iVar5 * 0x80 + 0x75) * 0x10000,
                            -(((int)uVar3 % 0x60)) * 0x10000,iVar2);
    if (iVar1 != 0) {
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      *(undefined1 *)(iVar1 + 0x61) = 0;
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      *(dword *)(iVar1 + 0x34) = 0x80000;
      *(dword *)(iVar1 + 0x38) = 0x10000;
      *(undefined2 *)(iVar1 + 0x68) = 0;
      *(dword *)(iVar1 + 0x70) = 0x605ef9c;
      x005_obj_set_script(iVar1,0x6062d48);
    }
  }
  return;
}


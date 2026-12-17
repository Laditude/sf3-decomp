/* X1HNEND.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "widescreen.h"    /* the window: OPT_WIDESCREEN_352 at 352, the PC widened by its pad (WIDE_WIN_X0, WIDE_WIN_X1, WIDE_CX) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_CB28 ((s32 (*)())FN1ST(0x0600CB28))
#define s1st_CCD4 ((s32 (*)())FN1ST(0x0600CCD4))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_E5EC ((s32 (*)())FN1ST(0x0600E5EC))
#define x006_light_get ((s32 (*)())0x06043E5C)
#define f_0605E134 ((s32 (*)())FN(0x0605E134))
#define f_060608B8 ((s32 (*)())FN(0x060608B8))
undefined4 f_0605E06C(void);
void f_0605EEA8(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  
  s1st_E5EC(WIDE_WIN_X0,8,WIDE_WIN_X1,0xe7,0x2800,WIDE_CX,0x78);
  s1st_CCD4(0,8,WIDE_X1,0xe7);
  s1st_CB28(5,0xc);
  s1st_CB28(1,0xc);
  x002_flag_set(0x13f);
  s1st_DEC0(0x10);
  x002_flag_clear(0x13f);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    f_060608B8();
    iVar1 = x006_light_get();
    (*(volatile u32 *)0x06062EB0) = iVar1;
    *(word *)(iVar1 + 0x1c) = 0x100;
    *(undefined2 *)(iVar1 + 0x1e) = 0xff80;
  }
  else {
    f_0605E134();
  }
  return 0;
}

ORIG(0x0605EEA8) void f_0605EEA8(void)
{
  int iVar1;
  
  x002_flag_set(0x13c);
  iVar1 = x022_actor_get(0x40);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(0x41);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(0x20);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(7);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(0x3e);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  iVar1 = x022_actor_get(0x3d);
  *(dword *)(iVar1 + 0x54) = 0x60632b0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605FDCC ((s32 (*)())FN(0x0605FDCC))
#undef f_0605E134
void f_0605E134(void);

ORIG(0x0605E134) void f_0605E134(void)
{
  u16 *pwVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  
  uVar4 = 0;
  x002_cutscene_begin();
  x022_load_char_sprites(0x6061c48,0x25887c);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[0] = 0xfc5a;
  pwVar1[1] = 0xcfa8;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar1 + 2) = 0xf7f80000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xf7f80000;
  x022_camera_move(0xff5a0000,0,0xfe3e0000,0);
  x022_actor_set_pos(0x14,0x10000000,0x10000000);
  do {
    piVar3 = (int *)(uVar4 * 4 + 0x6062e60);
    *piVar3 = uVar4 + 0x42;
    iVar2 = x022_actor_get(uVar4 + 0x42);
    *(undefined4 *)(uVar4 * 4 + 0x6062e10) = *(undefined4 *)(iVar2 + 0xc);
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
  s1st_load_wait();
  x022_actors_add(0x6061c00);
  f_0605EEA8();
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06062DF0) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06062DF4) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06062DF8) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06062DFC) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06062E00) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  uVar4 = s1st_rand16();
  (*(volatile u32 *)0x06062E04) =
       uVar4 + ((int)uVar4 / 300 + ((int)uVar4 >> 0x1f) + (uint)((uVar4 & 0x80000000) != 0)) * -300
       + -600;
  iVar2 = f_0605FDCC(0x2c);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_0605FDCC(0x2b);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_0605FDCC(0x2a);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_0605FDCC(0x29);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_0605FDCC(0x27);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_0605FDCC(0x28);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x14);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x20);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0x271);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x100;
  *(u32 *)((u8 *)pwVar1 + 16) = 0x78;
  pwVar1[1] = 0xf4a0;
  x022_camera_move(0xd50000,0xffd00000,0xfe0000,1);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  x022_camera_wait();
  x022_camera_move(0xd50000,0xffd00000,0x47c0000,1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  x022_camera_wait();
  x022_actor_balloon(0x41,0);
  x022_wait(0x1e);
  x022_actor_boing(0x41,1);
  x022_actor_wait_script(0x41);
  x022_wait(0x14);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x4000;
  pwVar1[1] = 0x7a48;
  x022_camera_move(0x870000,0xffa90000,0x46e0000,1);
  uVar4 = 0;
  x022_camera_wait();
  do {
    piVar3 = (int *)(uVar4 * 4 + 0x6062e60);
    iVar2 = x022_actor_get(*piVar3);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    iVar2 = x022_actor_get(*piVar3);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
    iVar2 = x022_actor_get(*piVar3);
    *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 0x14);
  s1st_task_add(FN(0x0605EF18),0x100);
  x022_wait(0x1e);
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_wait(0x3c);
  x022_actor_balloon(0x41,5);
  x022_wait(0x1e);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_wait(5);
  x022_actor_turn_toward(0x41,0x40);
  (*(volatile u32 *)0x06023B04) = 0xa08;
  x022_say(0x41,0x80);
  x022_wait(0xf);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x2000;
  pwVar1[1] = 0x42d4;
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_actor_balloon(0x40,0);
  x022_wait(0x14);
  x022_actor_turn_to(0x40,-0x8000);
  x022_say(0x40,0x80);
  x022_wait(0x14);
  x022_say(0x20,0x80);
  s1st_sound_cmd(0x234);
  iVar2 = f_0605FDCC(0x25);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_turn_to(0x40,-0x1000);
  x022_wait(10);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xaaa;
  x022_camera_move(0x730000,0xffa90000,0x5ef0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_pos(0x20,0x8c0000,0x5f20000);
  iVar2 = x022_actor_get(0x20);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_speed(0x20,0x40000,0x20000);
  x022_actor_run_script(0x20,0x6061c54);
  x022_wait(0x1e);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(u32 *)((u8 *)pwVar1 + 16) = 0x3c;
  x022_camera_set_speed(0x80000,0x40000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[0] = 0xfd00;
  pwVar1[1] = 0x7a48;
  *(dword *)(pwVar1 + 2) = 0xfce40000;
  x022_camera_move(0x870000,0xffa90000,0x46e0000,1);
  uVar4 = 0;
  x022_camera_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0x2b);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(0xf);
  x022_actor_turn_to(0x20,0);
  x022_say(0x20,0x80);
  do {
    iVar2 = x022_actor_get(*(int *)(uVar4 * 4 + 0x6062e60));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA80);
    uVar4 = uVar4 + 1 & 0xff;
  } while (0x13 >= uVar4);
  *(u32 *)((u8 *)pwVar1 + 16) = 0x1e;
  *pwVar1 = 0xec00;
  pwVar1[1] = 0x17f4;
  *(dword *)(pwVar1 + 2) = 0xfd560000;
  x022_camera_move(0xa10000,0,0x5530000,(uint)(0x13 < uVar4));
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actor_set_pos(7,0x8c0000,0x5f20000);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_run_script(7,0x6061c9c);
  x022_actor_wait_script(7);
  x022_actor_turn_to(7,-0x8000);
  x022_wait(0x14);
  x022_actor_boing(7,1);
  x022_actor_wait_script(7);
  x022_actor_balloon(7,0);
  x022_actor_set_pos(0x3f,0x8c0000,0x5f20000);
  iVar2 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x6c0000,0x5f20000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_wait(0xf);
  x022_actor_turn_to(0x20,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x7a0000,0x5770000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x8a0000,0x5470000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_actor_set_pos(0x3d,0x8c0000,0x5f20000);
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x6c0000,0x5f20000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x6c0000,0x5d20000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x3d,-0x8000);
  iVar2 = x002_flag_test(0x81b);
  if (iVar2 == 0) {
    x022_actor_set_pos(0x3e,0x8c0000,0x5f20000);
    iVar2 = x022_actor_get(0x3e);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x6c0000,0x5f20000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_actor_turn_to(0x3e,-0x8000);
  }
  x022_wait(0x14);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  iVar2 = x002_flag_test(0x81b);
  if (iVar2 != 0) {
    x022_actor_run_script(0x3e,0x6061d2c);
  }
  x022_actor_run_script(0x3d,0x6061cf8);
  x022_actor_wait_script(0x3d);
  x022_wait(0x28);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_say_face(0x3d,0x80,0x1f);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x1e);
  x022_actor_boing(7,1);
  x022_actor_wait_script(7);
  x022_say(7,0x80);
  x022_wait(5);
  x022_actor_turn_toward(0x20,7);
  x022_wait(10);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x20);
  x022_wait(0x1e);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_wait(10);
  x022_actor_turn_toward(0x3f,0x20);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x3f);
  x022_say(0x20,0x80);
  x002_prefetch_exit(1);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  iVar2 = x006_light_get();
  (*(volatile u32 *)0x06062EB0) = iVar2;
  *(word *)(iVar2 + 0x1c) = 0x100;
  *(undefined2 *)(iVar2 + 0x1e) = 0xff80;
  s1st_debug_print_dec((int)(short)*(word *)(iVar2 + 0x1c),0x13,0x13);
  s1st_debug_print_dec((int)*(short *)((*(volatile u32 *)0x06062EB0) + 0x1e),0x13,0x14);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(u32 *)((u8 *)pwVar1 + 16) = 0x3c;
  uVar4 = 0;
  x022_camera_set_speed(0x30000,0x18000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[0] = 0xfdb0;
  pwVar1[1] = 0x7c48;
  *(dword *)(pwVar1 + 2) = 0xfce40000;
  x022_camera_move(0x870000,0xffa90000,0x46e0000,1);
  x022_camera_wait();
  do {
    piVar3 = (int *)(uVar4 * 4 + 0x6062e60);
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
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}


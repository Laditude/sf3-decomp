/* X1HNEND2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "widescreen.h"    /* the window: OPT_WIDESCREEN_352 at 352, the PC widened by its pad (WIDE_WIN_X0, WIDE_WIN_X1, WIDE_CX) */
#define f_0605E938 sc_hnend2_0605E938   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605EC60 sc_hnend2_0605EC60   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605F058 sc_hnend2_0605F058   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_060600B8 sc_hnend2_060600B8   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_06060348 sc_hnend2_06060348   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_06060448 sc_hnend2_06060448   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_060605C4 sc_hnend2_060605C4   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-03: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_C91C ((s32 (*)())FN1ST(0x0600C91C))
#define s1st_CB28 ((s32 (*)())FN1ST(0x0600CB28))
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_CCD4 ((s32 (*)())FN1ST(0x0600CCD4))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_E5EC ((s32 (*)())FN1ST(0x0600E5EC))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define s1st_sprite ((s32 (*)())FN1ST(0x06015740))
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
#define f_0605ED5C ((s32 (*)())FN(0x0605ED5C))
#define f_0605F9F4 ((s32 (*)())FN(0x0605F9F4))
#define f_0605FA74 ((s32 (*)())FN(0x0605FA74))
#define f_0605FD88 ((s32 (*)())FN(0x0605FD88))
#define f_06060050 ((s32 (*)())FN(0x06060050))
#define f_0606086C ((s32 (*)())FN(0x0606086C))
#define f_06060C6C ((s32 (*)())FN(0x06060C6C))
#define f_060614DC ((s32 (*)())FN(0x060614DC))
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
  
  s1st_E5EC(WIDE_WIN_X0,8,WIDE_WIN_X1,0xe7,0x2800,WIDE_CX,0x78);
  s1st_CCD4(0,8,WIDE_X1,0xe7);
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
    s1st_task_add(FN(0x0605EE38),0x100);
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
  s1st_task_add(FN(0x0605EC60),0x100);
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
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];  /* the yaw, s16 at +2 (was read as the
                                                                           * u32 at +4: 11 Nov 2026) */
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
  *(*(u16 *volatile *)0x0603CA80) = 0xfdb0;   /* the pitch, s16 at +0 (was stored as a u32 over the yaw: 11 Nov 2026) */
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
  /* (17 Dec 2026, sycl2) the Synchronology (the owner's SYC8 "A)": the games' own start cards after its chapter 4 are left
   * out too, until its order has chapters after 4): no S3 "Chapter 1" card here (S3 plays in the Synchronology after
   * switch 37) */
  if (!bank_sync_on()) f_0606086C(1,0);
  *(*(u8 *volatile *)0x06063FF8) = *(*(u8 *volatile *)0x06063FF8) & 8;
  x002_flag_clear(0x113);
  x002_cutscene_end();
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
  if ((int)0x1ffffff < (*(volatile s32 *)0x06062F44)) {
    (*(volatile u32 *)0x06062F44) = (*(volatile u32 *)0x06062F44) + 0xfc000000;
  }
  if ((int)0x75300000 < (*(volatile s32 *)0x06062F40)) {
    (*(volatile u32 *)0x06062F40) = 0;
  }
  if ((int)0x75300000 < (*(volatile s32 *)0x06062F44)) {
    (*(volatile u32 *)0x06062F44) = 0;
  }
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
    iVar2 = iVar1 / 0x80;
    iVar2 = (iVar1 - iVar2 * 0x80 + 0x4cd) * 0x10000;
    uVar3 = s1st_rand16();
    iVar4 = s1st_rand16();
    iVar5 = iVar4 / 0x80;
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
      *(dword *)(iVar1 + 0x70) = FN(0x0605EF9C);
      x005_obj_set_script(iVar1,0x6062d48);
    }
  }
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x060607E8) void sc_card_stile_draw(void)
{
    s1st_05544(0x06063EC8, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06060810) void sc_card_end_draw(void)
{
    s1st_05544(0x06063EE8, MEM32(0x06023A18) + 0xA0000);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06061004 ((s32 (*)())FN(0x06061004))
#undef f_0605ED5C
void f_0605ED5C(void);

ORIG(0x0605ED5C) void f_0605ED5C(void)
{
  /* funcdiff: --stub 060111C0=0,06014090=0,0602A330=0,06070000=0,0607027C=0,06070354=0,06061004=0,060128E8=0 --nargs 060111C0=1,06014090=0,0602A330=0,06070000=1,0607027C=4,06070354=3,06061004=4,060128E8=1 --stub-captured */
  /* the cutscene's endless loop: the waits and the effect call in it stubbed so both versions run the same calls to the step limit (the effect's two stack arguments, 0x140000 and 0x5b, are checked in the disassembly) */
  undefined2 *puVar1;
  
  x002_cutscene_begin();
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0xb50000,-1,0x50d0000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  do {
    s1st_sound_cmd(0x215);
    f_06061004(0xb50000,0,0x50d0000,0x200000,0x140000,0x5b);
    s1st_wait_frames(0x14);
    (*(volatile u32 *)0x06023AF4) = 0x1e;
    x022_fade_color(0,0,0);
    s1st_fade_wait();
    x022_wait(0x28);
  } while( true );
}


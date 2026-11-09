/* X1RAIL1.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_060601F0 ((s32 (*)())FN(0x060601F0))
#define f_06060268 ((s32 (*)())FN(0x06060268))
void f_0605E0C4(void);
void f_0605E158(void);
void f_0605E21C(void);
void f_0605E2E4(void);
void f_0605E3AC(void);
void f_0605E474(void);
void f_0605E53C(void);
void f_0605E604(void);
void f_0605E6C8(void);
void f_0605E790(void);
void f_0605E858(void);
void f_0605E920(void);
void f_0605E9E8(void);
void f_0605EAB0(void);
void f_0605EB74(void);
void f_0605EC3C(void);
void f_0605ED98(void);
void f_0605EE60(void);
void f_0605F020(void);
void f_0605F098(void);
void f_0605F128(void);

ORIG(0x0605E0C4) void f_0605E0C4(void)
{
  x002_cutscene_begin();
  s1st_sound_cmd(0x236);
  (*(volatile u32 *)0x06023B04) = 0x9af;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    x022_wait(1);
  }
  (*(volatile u16 *)0x060214AC) = 0;
  while ((*(volatile u16 *)0x060214AC) == 0) {
    x022_wait(1);
  }
  x003_windows_close_all();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E158) void f_0605E158(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x002_flag_set(0x28a);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1aa,0x6060bd4);
  f_06060268(0x1aa);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6400000,0x5000000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E21C) void f_0605E21C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x002_flag_set(0x289);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1a9,0x6060bd4);
  f_06060268(0x1a9);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6c00000,0x4800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2E4) void f_0605E2E4(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x002_flag_set(0x286);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1ab,0x6060bd4);
  f_06060268(0x1ab);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4100000,0x2c00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3AC) void f_0605E3AC(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x002_flag_set(0x287);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1a7,0x6060bd4);
  f_06060268(0x1a7);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6a00000,0x3000000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E474) void f_0605E474(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x002_flag_set(0x285);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1a6,0x6060bd4);
  f_06060268(0x1a6);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1e00000,0x5200000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E53C) void f_0605E53C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0x11);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x002_flag_set(0x28e);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1b0,0x6060bd4);
  f_06060268(0x1b0);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3300000,0x4400000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x11;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E604) void f_0605E604(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x002_flag_set(0x28c);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1af,0x6060bd4);
  f_06060268(0x1af);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3c00000,0x3c00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6C8) void f_0605E6C8(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x002_flag_set(0x283);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1a4,0x6060bd4);
  f_06060268(0x1a4);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2400000,0x4800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E790) void f_0605E790(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x002_flag_set(0x282);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1a3,0x6060bd4);
  f_06060268(0x1a3);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2400000,0x4000000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E858) void f_0605E858(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x002_flag_set(0x281);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1a2,0x6060bd4);
  f_06060268(0x1a2);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2400000,0x3800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E920) void f_0605E920(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x002_flag_set(0x284);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1a5,0x6060bd4);
  f_06060268(0x1a5);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2700000,0x3400000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9E8) void f_0605E9E8(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xd);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x002_flag_set(0x28f);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1b3,0x6060bd4);
  f_06060268(0x1b3);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5e00000,0x2a00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAB0) void f_0605EAB0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xe);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x002_flag_set(0x28b);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1ad,0x6060bd4);
  f_06060268(0x1ad);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5a00000,0x4000000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB74) void f_0605EB74(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0x12);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
  x002_flag_set(0x28d);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1b2,0x6060bd4);
  f_06060268(0x1b2);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3600000,0x3e00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x12;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC3C) void f_0605EC3C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x386);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    x022_load_char_sprites(0x60610e0,0x270000);
    iVar1 = x002_flag_test(0x41d);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x41c);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x966;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x9ad;
      }
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9b0;
    }
    x022_wait(4);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x4d00000,0x2600000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    s1st_load_wait();
    x022_actors_add(0x60610b0);
    x022_actor_set_pos(2,0x4d00000,0x2600000);
    x022_actor_set_anim(2,2);
    x022_actor_walk_to(2,0x4d00000,0x2900000);
    x022_actor_wait_move(2);
    x022_actor_set_anim(2,1);
    x022_actors_face_each_other(0,2);
    x022_say(2,0x80);
    x022_actor_set_anim(2,2);
    x022_actor_walk_to(2,0x4d00000,0x2600000);
    x022_actor_wait_move(2);
    x022_actor_set_anim(2,1);
    x022_actor_set_pos(2,0x10000000,0x10000000);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605ED98) void f_0605ED98(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xf);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x002_flag_set(0x288);
  s1st_sound_cmd(0x234);
  f_060601F0(0x1a8,0x6060bd4);
  f_06060268(0x1a8);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6800000,0x3a00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EE60) void f_0605EE60(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x386);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    x002_prefetch_exit(0x10);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x002_flag_set(0x290);
    s1st_sound_cmd(0x232);
    f_060601F0(0x286,0x6060bf8);
    f_060601F0(0x287,0x6060bd4);
    f_06060268(0x287);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2200000,0x7900000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x10;
  }
  else {
    x002_cutscene_begin();
    s1st_sound_cmd(0x236);
    (*(volatile u32 *)0x06023B04) = 0x9af;
    x022_say(-1,0x80);
    while ((*(volatile u16 *)0x060214AC) != 0) {
      x022_wait(1);
    }
    (*(volatile u16 *)0x060214AC) = 0;
    while ((*(volatile u16 *)0x060214AC) == 0) {
      x022_wait(1);
    }
    x003_windows_close_all();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F020) void f_0605F020(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  (*(volatile u32 *)0x06023B04) = 0x967;
  x022_say_keep(0x3d,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x968;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x969;
  }
  x022_say(0x3d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F098) void f_0605F098(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3f,0);
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96b;
    x022_say(0x3f,0x80);
    x022_wait(0x1e);
    x022_say(0x3f,0x80);
    x002_flag_set(0x280);
  }
  (*(volatile u32 *)0x06023B04) = 0x96d;
  x022_say(0x3f,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F128) void f_0605F128(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x972;
  x022_actors_face_each_other(0x44,0);
  x022_say_keep(0x44,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  x022_say(0x44,0x80);
  x022_actor_turn_to(0x44,-0x8000);
  x002_cutscene_end();
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x060608F0) void sc_card_stile_draw(void)
{
    s1st_05544(0x06061F1C, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06060918) void sc_card_end_draw(void)
{
    s1st_05544(0x06061F3C, MEM32(0x06023A18) + 0xA0000);
}

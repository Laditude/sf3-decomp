/* X1ASPI_H.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E820 ((s32 (*)())FN(0x0605E820))
#define f_0605EBE8 ((s32 (*)())FN(0x0605EBE8))
void f_0605E080(void);
void f_0605E134(word param_1,int param_2,int param_3);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(1,0);
  iVar1 = f_0605EBE8(1,0xa08);
  if (iVar1 == 0) {
    x022_actors_face_each_other(1,0);
    (*(volatile u32 *)0x06023B04) = 0x9cc;
    x022_say(1,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E134) void f_0605E134(word param_1,int param_2,int param_3)
{
  if (param_1 == 0xe1) {
    f_0605E820();
    x002_remove_item(param_2,param_3);
    x002_flag_set(0x46f);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EAA0 ((s32 (*)())FN(0x0605EAA0))
#define f_0605F044 ((s32 (*)())FN(0x0605F044))
undefined4 f_0605E174(void);
void f_0605E1E8(void);

ORIG(0x0605E174) undefined4 f_0605E174(void)
{
  int iVar1;
  code *pcVar2;
  
  iVar1 = x002_flag_test(0x45e);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x468);
  if (iVar1 == 0) {
    pcVar2 = (code *)FN(0x0605E1E8);
  }
  else {
    x002_cutscene_begin();
    f_0605EAA0(0x6060070);
    (*(volatile u32 *)0x06023AA4) = 0x6060070;
    pcVar2 = (code *)0x602a33c;
  }
  (*pcVar2)();
  return 0;
}

ORIG(0x0605E1E8) void f_0605E1E8(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  /* (17 Dec 2026, sycl2) the Synchronology (the owner's SYC8 "A)": the games' own start cards after its chapter 4 are left
   * out too, until its order has chapters after 4): no S1 "Chapter 4" card here (after the Synchronology's "Chapter 4 End") */
  if (!bank_sync_on()) f_0605F044(4,0);
  x002_play_scene_music();
  f_0605EAA0(0x6060070);
  x022_actors_add(0x6060268);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_pos(4,0x10000000,0x10000000);
  x022_actor_set_pos(6,0x10000000,0x10000000);
  x022_actor_set_pos(7,0x10000000,0x10000000);
  x022_actor_set_pos(0xb,0x10000000,0x10000000);
  x022_actor_set_pos(0xc,0x10000000,0x10000000);
  x022_actor_set_pos(0xd,0x10000000,0x10000000);
  x022_actor_set_pos(0xe,0x10000000,0x10000000);
  x022_actor_set_pos(0xf,0x10000000,0x10000000);
  x022_actor_set_pos(0x10,0x10000000,0x10000000);
  x022_actor_set_pos(0x11,0x10000000,0x10000000);
  x022_actor_set_pos(0x12,0x10000000,0x10000000);
  x022_actor_set_pos(0x13,0x10000000,0x10000000);
  iVar2 = x022_actor_get(0);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_set_pos(0,0x4d00000,0x2b00000);
  x022_actor_set_pos(2,0x4d00000,0x2b00000);
  x022_actor_set_pos(3,0x4b00000,0x2b00000);
  x022_actor_set_pos(5,0x4f00000,0x2f00000);
  x022_actor_set_pos(8,0x4b00000,0x3100000);
  x022_actor_set_pos(9,0x4900000,0x2d00000);
  x022_actor_set_pos(10,0x4900000,0x2f00000);
  x022_actor_set_pos(0x39,0x4f00000,0x2d00000);
  x022_actor_turn_to(2,0);
  x022_actor_turn_to(3,0);
  x022_actor_turn_to(5,-0x4000);
  x022_actor_turn_to(8,-0x8000);
  x022_actor_turn_to(9,0x4000);
  x022_actor_turn_to(10,0x4000);
  x022_actor_turn_to(0x39,-0x4000);
  iVar2 = x022_actor_get(9);
  *(dword *)(iVar2 + 0x50) = 0x140000;
  iVar2 = x022_actor_get(0x39);
  *(dword *)(iVar2 + 0x50) = 0x140000;
  x022_actor_set_anim(2,1);
  x022_actor_set_anim(3,1);
  x022_actor_set_anim(5,1);
  x022_actor_set_anim(8,1);
  x022_actor_set_anim(9,1);
  x022_actor_set_anim(10,1);
  x022_actor_set_anim(0x39,1);
  (*(volatile u32 *)0x06023B04) = 0x9b5;
  x022_camera_follow(0,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_turn_toward(2,3);
  x022_say(2,0x80);
  x022_actor_turn_toward(3,2);
  x022_say(3,0x80);
  x022_actor_boing(5,1);
  x022_actor_boing(8,1);
  x022_actor_boing(9,1);
  x022_actor_boing(10,1);
  x022_actor_boing(0x39,1);
  x022_wait(0xf);
  x022_actor_turn_to(2,0);
  x022_actor_turn_to(3,0);
  x022_actor_boing(5,2);
  x022_say(5,0x80);
  x022_actor_boing(10,2);
  x022_wait(0xf);
  x022_actor_boing(8,2);
  x022_say(8,0x80);
  x022_actor_boing(2,2);
  x022_say(2,0x80);
  x022_actor_boing(2,2);
  x022_say(9,0x80);
  x022_actor_boing(2,2);
  x022_say(5,0x80);
  x022_actor_boing(2,1);
  x022_actor_boing(3,1);
  x022_actor_boing(8,1);
  x022_actor_boing(9,1);
  x022_actor_boing(0x39,1);
  x022_wait(0xf);
  x022_actor_turn_to(10,-0x4000);
  x022_wait(0xf);
  x022_actor_boing(10,2);
  x022_wait(0xf);
  x022_actor_turn_toward(3,10);
  x022_actor_boing(3,2);
  x022_wait(0xf);
  x022_actor_boing(0x39,2);
  x022_say(0x18,0x80);
  x022_actor_boing(2,1);
  x022_actor_boing(5,1);
  x022_actor_boing(8,1);
  x022_actor_boing(9,1);
  x022_wait(0xf);
  x022_actor_boing(10,2);
  x022_wait(0xf);
  x022_actor_boing(10,2);
  x022_wait(0xf);
  x022_actor_boing(3,2);
  x022_wait(0xf);
  x022_actor_turn_toward(2,0x39);
  x022_actor_boing(2,2);
  x022_say(2,0x80);
  x022_actor_boing(0x39,2);
  x022_wait(0xf);
  x022_actor_turn_to(0x39,0);
  x022_wait(0xf);
  x022_actor_boing(0x39,2);
  x022_actor_turn_to(0x39,0);
  x022_wait(0xf);
  x022_actor_boing(2,1);
  x022_actor_boing(5,1);
  x022_actor_boing(8,1);
  x022_actor_boing(9,1);
  x022_say(0x18,0x80);
  x022_actor_boing(2,1);
  x022_actor_boing(5,1);
  x022_actor_boing(8,1);
  x022_actor_boing(9,1);
  x022_wait(0xf);
  x022_actor_boing(0x39,2);
  x022_wait(0xf);
  x022_actor_boing(9,2);
  x022_say(9,0x80);
  x022_actor_boing(10,2);
  x022_actor_set_anim(10,2);
  x022_actor_walk_to(10,0x4700000,0x2f00000);
  x022_actor_wait_move(10);
  x022_actor_set_anim(10,1);
  x022_wait(0xf);
  x022_actor_boing(3,2);
  x022_say(3,0x80);
  x022_actor_turn_toward(2,3);
  x022_actor_turn_toward(5,3);
  x022_actor_turn_toward(8,3);
  x022_actor_turn_toward(9,3);
  x022_actor_turn_toward(0x39,3);
  x022_wait(0xf);
  x022_actor_turn_toward(3,5);
  x022_wait(0xf);
  x022_actor_turn_toward(2,10);
  x022_actor_turn_toward(3,10);
  x022_actor_turn_toward(5,10);
  x022_actor_turn_toward(8,10);
  x022_actor_turn_toward(9,10);
  x022_actor_turn_toward(0x39,10);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x5000;
  x022_wait(0xf);
  x022_actor_boing(10,2);
  x022_say(10,0x80);
  x022_actors_face_each_other(2,3);
  x022_actors_face_each_other(9,0x39);
  x022_actor_turn_toward(5,9);
  x022_wait(0xf);
  x022_actor_turn_toward(2,10);
  x022_actor_turn_toward(3,10);
  x022_actor_turn_toward(5,10);
  x022_actor_turn_toward(8,10);
  x022_actor_turn_toward(9,10);
  x022_actor_turn_toward(0x39,10);
  x022_wait(0xf);
  x022_actor_boing(9,2);
  x022_say(9,0x80);
  x022_actor_turn_toward(10,9);
  x022_say(10,0x80);
  x022_actor_boing(5,2);
  x022_say(5,0x80);
  x022_actor_turn_toward(10,5);
  x022_actor_boing(10,2);
  x022_say(10,0x80);
  x022_actor_boing(2,2);
  x022_actor_boing(3,2);
  x022_actor_boing(5,2);
  x022_actor_boing(8,2);
  x022_actor_boing(9,2);
  x022_actor_boing(0x39,2);
  x022_wait(0xf);
  x022_actor_boing(9,2);
  x022_say(9,0x80);
  x022_actor_turn_toward(10,9);
  x022_actor_boing(10,2);
  x022_say(10,0x80);
  x022_actor_boing(3,2);
  x022_say(3,0x80);
  x022_actor_turn_toward(10,3);
  x022_actor_boing(10,2);
  x022_actor_boing(2,1);
  x022_actor_boing(3,1);
  x022_actor_boing(5,1);
  x022_actor_boing(8,1);
  x022_actor_boing(9,1);
  x022_actor_boing(0x39,1);
  x022_wait(0xf);
  x022_actor_turn_toward(0x39,9);
  x022_actor_boing(0x39,2);
  x022_say(0x18,0x80);
  x022_actor_turn_toward(9,0x39);
  x022_actor_boing(9,2);
  x022_say(9,0x80);
  x022_actor_boing(0x39,2);
  x022_actor_turn_toward(0x39,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x39,5);
  x022_wait(0xf);
  x022_actor_turn_toward(0x39,9);
  x022_say(0x18,0x80);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605EFC0) void sc_card_stile_draw(void)
{
    s1st_05544(0x06060B78, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605EFE8) void sc_card_end_draw(void)
{
    s1st_05544(0x06060B98, MEM32(0x06023A18) + 0xA0000);
}

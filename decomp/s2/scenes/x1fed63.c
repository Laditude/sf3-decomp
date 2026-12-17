/* X1FED63.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EBE0(void);

ORIG(0x0605EBE0) void f_0605EBE0(void)
{
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = *(short *)((*(volatile u32 *)0x060613A4) + 8) + 0x800;
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605E140) void sc_card_stile_draw(void)
{
    s1st_05544(0x060612E8, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605E168) void sc_card_end_draw(void)
{
    s1st_05544(0x06061308, MEM32(0x06023A18) + 0xA0000);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605E1C4 ((s32 (*)())FN(0x0605E1C4))
void f_0605E494(void);

ORIG(0x0605E494) void f_0605E494(void)
{
  struct { s32 p[4][3]; s32 out[9][3]; s32 *ptr; s32 *ptr2; s16 *ptr3; } fr;   /* the original's 0xA8-byte frame */
  word *pwVar1;
  int iVar2;
  int iVar3;

  x002_cutscene_begin();
  /* (17 Dec 2026, sycl2) the Synchronology (SYC8 "A)": the games' own start cards after its chapter 4 left out, until its
   * order has chapters after 4): no S2 "Chapter 5" card here */
  if (!bank_sync_on()) f_0605E1C4(5,0);
  fr.p[0][0] = 0x2110000;
  fr.p[0][1] = 0xff100000;
  fr.p[0][2] = 0x3d00000;
  fr.p[1][0] = 0x2bf0000;
  fr.p[1][1] = 0xfed40000;
  fr.p[1][2] = 0x3d30000;
  fr.p[2][0] = 0x3380000;
  fr.p[2][1] = 0xff100000;
  fr.p[2][2] = 0x3800000;
  fr.p[3][0] = 0x39a0000;
  fr.p[3][1] = 0xff100000;
  fr.p[3][2] = 0x2bf0000;
  fr.ptr = fr.out[0];
  /* 0600D1F4(p0, p1, p2, p3, t, out): a point on the path at t (16.16); the fifth and sixth arguments are pushed */
  ((void (*)())FN1ST(0x0600D1F4))(fr.p[0],fr.p[1],fr.p[2],fr.p[3],0x1999,fr.ptr);
  ((void (*)())FN1ST(0x0600D1F4))(fr.p[0],fr.p[1],fr.p[2],fr.p[3],0x3333,fr.out[1]);
  ((void (*)())FN1ST(0x0600D1F4))(fr.p[0],fr.p[1],fr.p[2],fr.p[3],0x4ccc,fr.out[2]);
  ((void (*)())FN1ST(0x0600D1F4))(fr.p[0],fr.p[1],fr.p[2],fr.p[3],0x6666,fr.out[3]);
  fr.p[0][0] = fr.p[1][0];
  fr.p[0][1] = fr.p[1][1];
  fr.p[0][2] = fr.p[1][2];
  fr.p[1][0] = fr.p[2][0];
  fr.p[1][1] = fr.p[2][1];
  fr.p[1][2] = fr.p[2][2];
  fr.p[2][0] = 0x3da0000;
  fr.p[2][1] = 0xff100000;
  fr.p[2][2] = 0x2bf0000;
  fr.p[3][0] = 0x36d0000;
  fr.p[3][1] = 0xff100000;
  fr.p[3][2] = 0x1b10000;
  ((void (*)())FN1ST(0x0600D1F4))(fr.p[0],fr.p[1],fr.p[2],fr.p[3],0x8000,fr.out[4]);
  ((void (*)())FN1ST(0x0600D1F4))(fr.p[0],fr.p[1],fr.p[2],fr.p[3],0x9999,fr.out[5]);
  ((void (*)())FN1ST(0x0600D1F4))(fr.p[0],fr.p[1],fr.p[2],fr.p[3],0xb333,fr.out[6]);
  ((void (*)())FN1ST(0x0600D1F4))(fr.p[0],fr.p[1],fr.p[2],fr.p[3],0xcccc,fr.ptr + 21);
  fr.ptr2 = fr.ptr + 24;
  ((void (*)())FN1ST(0x0600D1F4))(fr.p[0],fr.p[1],fr.p[2],fr.p[3],0xe666,fr.ptr2);
  (*(volatile u32 *)0x060613A4) = x022_actor_get(0x3d);
  x022_actor_set_pos(0x3d,0x2110000,0x3d00000);
  iVar2 = (*(volatile u32 *)0x060613A4);
  *(dword *)((*(volatile u32 *)0x060613A4) + 0x10) = 0xff3c0000;
  *(dword *)(iVar2 + 0x40) = 0xff3c0000;
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_actor_set_speed(0x3d,0x30000,0x10000);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_actor_set_pos(0x14,0x5f20000,0x31f0000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x3db0000,0xff370000,0x4670000,0);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x78);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  pwVar1[4] = 0;
  pwVar1[5] = 10;
  pwVar1[10] = 0x900;
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move(0x27d0000,0xff370000,0x1a30000,1);
  x022_wait(0x96);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xf600;
  pwVar1[1] = 0xf000;
  x022_camera_move(0x1720000,0xff370000,0x2690000,1);
  x022_wait(0x5a);
  x022_camera_move(0x16d0000,0xff370000,0x33b0000,1);
  x022_wait(0x3c);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  fr.ptr3 = (*(s16 *volatile *)0x0603CA80) + 10;
  *fr.ptr3 = 0x700;
  *pwVar1 = 0xec00;
  pwVar1[1] = 0x4000;
  x022_camera_follow(0x3d,1);
  x022_camera_wait();
  s1st_task_add(FN(0x0605EBE0),0x100);
  x002_prefetch_exit(0xf);
  x022_wait(0x1e);
  (*(volatile u8 *)0x060613A0) = 0x28;
  s1st_task_add(FN(0x0605EC00),0x100);
  x022_actor_set_anim(0x3d,2);
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 0;
  x005_obj_move_to((*(volatile u32 *)0x060613A4),0x2110000,0xfee80000,0x3d00000);
  x005_obj_wait_move((*(volatile u32 *)0x060613A4));
  (*(volatile u8 *)0x060613A0) = 5;
  iVar3 = 0;
  iVar2 = 0;
  do {
    x005_obj_move_to((*(volatile u32 *)0x060613A4),fr.out[iVar3][0],fr.out[iVar3][1],fr.out[iVar3][2]);
    x005_obj_wait_move((*(volatile u32 *)0x060613A4));
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 0xc;
  } while (iVar3 < 9);
  s1st_task_remove(FN(0x0605EBE0));
  (*(s16 *volatile *)0x0603CA80)[10] = 0x800;
  x022_camera_set_speed(0x20000,0x10000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  x022_camera_move(0x3300000,0xff340000,0x1a80000,1);
  (*(volatile u8 *)0x060613A0) = 5;
  x005_obj_move_to((*(volatile u32 *)0x060613A4),0x3730000,0xff100000,0x1cf0000);
  x005_obj_wait_move((*(volatile u32 *)0x060613A4));
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 4;
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 0;
  x005_obj_move_to((*(volatile u32 *)0x060613A4),0x3630000,0xff240000,0x1cf0000);
  x005_obj_wait_move((*(volatile u32 *)0x060613A4));
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 4;
  x022_actor_turn_to(0x3d,-0x6000);
  x022_wait(0x1e);
  x022_actor_run_script(0x3d,0x6060cc4);
  x022_actor_wait_script(0x3d);
  x022_wait(0x14);
  x022_actor_balloon(0x3d,8);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  (*(volatile u8 *)0x060613A0) = 0x28;
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 0;
  x005_obj_move_to((*(volatile u32 *)0x060613A4),0x3630000,0xff100000,0x1cf0000);
  x005_obj_wait_move((*(volatile u32 *)0x060613A4));
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 4;
  (*(volatile u8 *)0x060613A0) = 5;
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 0;
  x005_obj_move_to((*(volatile u32 *)0x060613A4),0x34e0000,0xff100000,0x1cb0000);
  x005_obj_wait_move((*(volatile u32 *)0x060613A4));
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 4;
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 0;
  x005_obj_move_to((*(volatile u32 *)0x060613A4),0x33e0000,0xff2e0000,0x1cb0000);
  x005_obj_wait_move((*(volatile u32 *)0x060613A4));
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 4;
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(0x1e);
  x022_actor_run_script(0x3d,0x6060cc4);
  x022_actor_wait_script(0x3d);
  x022_wait(0x14);
  x022_actor_balloon(0x3d,8);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  (*(volatile u8 *)0x060613A0) = 0x28;
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 0;
  x005_obj_move_to((*(volatile u32 *)0x060613A4),0x33e0000,0xff100000,0x1cb0000);
  x005_obj_wait_move((*(volatile u32 *)0x060613A4));
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 4;
  (*(volatile u8 *)0x060613A0) = 5;
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 0;
  x005_obj_move_to((*(volatile u32 *)0x060613A4),0x3290000,0xff100000,0x1cf0000);
  x005_obj_wait_move((*(volatile u32 *)0x060613A4));
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 4;
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 0;
  x005_obj_move_to((*(volatile u32 *)0x060613A4),0x3190000,0xff2e0000,0x1cf0000);
  x005_obj_wait_move((*(volatile u32 *)0x060613A4));
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 4;
  x022_wait(10);
  x022_actor_turn_to(0x3d,-0x2000);
  x022_wait(0x1e);
  x022_actor_run_script(0x3d,0x6060cc4);
  x022_actor_wait_script(0x3d);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x1e);
  x022_actor_turn_to(0x3d,-0x6000);
  x022_wait(3);
  (*(volatile u8 *)0x060613A0) = 0x28;
  x022_actor_run_script(0x3d,0x60605e0);
  *(undefined1 *)((*(volatile u32 *)0x060613A4) + 0x5d) = 0;
  x005_obj_move_to((*(volatile u32 *)0x060613A4),0x3090000,0xff380000,0x1af0000);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),0x3c);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605EC00));
  x002_flag_set(0x100);
  x002_flag_set(0x11a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  x002_cutscene_end();
  return;
}


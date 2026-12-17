/* X1OP201.BIN: the scene's own code (the rest is the library's) */
#include "scene.h"

/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605FB1C) void sc_card_stile_draw(void)
{
    s1st_05544(0x06060F30, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605FB44) void sc_card_end_draw(void)
{
    s1st_05544(0x06060F50, MEM32(0x06023A18) + 0xA0000);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_CC7C ((s32 (*)())FN1ST(0x0600CC7C))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define f_0605FBA0 ((s32 (*)())FN(0x0605FBA0))
undefined4 f_0605E1CC(void);

ORIG(0x0605E1CC) undefined4 f_0605E1CC(void)
{
  u16 *pwVar1;
  int iVar2;
  
  x002_cutscene_begin();
  /* (16 Dec 2026, sycl) the Synchronology: its own Chapter 1 card in place of this one (the owner's 15 Dec order: "Chapter 1
   * Start" first; SYC1 "A)": Scenario 1's card style), shown by X002 at the cut's start (sync_chapters.h) */
  if (!bank_sync_on()) f_0605FBA0(1,0);
  x002_play_scene_music();
  s1st_load_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  iVar2 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x2f;
  *(undefined2 *)(iVar2 + 0x12) = 1;
  x002_scene_load_files(0);
  x002_scene_load_files(1);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0,0xff800000,0,0);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6002;
  *pwVar1 = 0xe800;
  *(dword *)(pwVar1 + 2) = 0xfed40000;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  *(*(u32 *volatile *)0x0603CA2C) = *(undefined4 *)(pwVar1 + 2);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x100;
  *(u32 *)((u8 *)pwVar1 + 16) = 0x80;
  x022_camera_set_speed(0x50000,0x28000);
  (*(volatile u32 *)0x06023AF4) = 0x5a;
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 0xc) = 0xfe000000;
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x62) = 0;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_actor_run_script(0x3d,0x6060a30);
  iVar2 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar2 + 0x62) = 0;
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_actor_run_script(0x3e,0x6060b5c);
  iVar2 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar2 + 0x62) = 0;
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_actor_run_script(0x3f,0x6060c88);
  x022_wait(1);
  x002_flag_set(0x134);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(u32 *)((u8 *)pwVar1 + 8) = 0x20;
  s1st_CC7C(0xc80000);
  iVar2 = x022_actor_get((u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)));
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_camera_move(0x4eb0000,-1,0x23e0000,1);
  x022_wait(0x16);
  iVar2 = 0;
  do {
    (*(u16 *volatile *)0x0603CA80)[0] = (*(u16 *volatile *)0x0603CA80)[0] - 0x10;
    x022_wait(1);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x80);
  x022_wait(0x3c);
  x022_camera_set_speed(0x40000,0x20000);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xff060000;
  x022_wait(0x4b);
  x002_flag_clear(0x134);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x700;
  pwVar1[1] = 0x8000;
  x022_wait(3);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x1000;
  x022_camera_set_speed(0x20000,0x10000);
  x022_wait(0x1e);
  x022_camera_set_speed(0x10000,0x8000);
  x022_camera_move(0x51b0000,-1,0x1fe0000,1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xc000;
  x022_wait(0x3c);
  x022_camera_set_speed(0x8000,0x4000);
  x022_camera_move(0x4eb0000,-1,0x1ee0000,1);
  iVar2 = 0;
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  do {
    (*(u16 *volatile *)0x0603CA80)[0] = (*(u16 *volatile *)0x0603CA80)[0] - 0x10;
    x022_wait(1);
    iVar2 = iVar2 + 1;
  } while (0x3b >= iVar2);
  x022_camera_move(0x4eb0000,-1,0x1fe0000,((s32)(0x3b < iVar2)));
  (*(u16 *volatile *)0x0603CA80)[1] = 0xdb57;
  x022_wait(0xf);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xff6a0000;
  x022_wait(0x2d);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),0x1e);
  s1st_fade_wait();
  x002_flag_set(0x100);
  x002_flag_set(0x11a);
  x002_cutscene_end();
  return 0;
}


/* X1OP101.BIN: the scene's own code (the rest is the library's) */
#include "scene.h"

/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605F78C) void sc_card_stile_draw(void)
{
    s1st_05544(0x060603E4, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605F7B4) void sc_card_end_draw(void)
{
    s1st_05544(0x06060404, MEM32(0x06023A18) + 0xA0000);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_CC7C ((s32 (*)())FN1ST(0x0600CC7C))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define f_0605F810 ((s32 (*)())FN(0x0605F810))
undefined4 f_0605E074(void);

#define CAMB (*(volatile u32 *)0x0603CA80)
#define CAMH(o) (*(volatile u16 *)(CAMB + (o)))
#define CAMW(o) (*(volatile u32 *)(CAMB + (o)))
ORIG(0x0605E074) undefined4 f_0605E074(void)
{
  int iVar2;
  int i;

  x002_cutscene_begin();
  /* (16 Dec 2026, sycl) the Synchronology: no card here (the owner's 15 Dec order: its "Chapter 1 Start" at the cut's start in
   * place of the two scenarios' Chapter 1 banners; X002 shows it, sync_chapters.h) */
  if (!bank_sync_on()) f_0605F810(1,0);
  x002_play_scene_music();
  s1st_load_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  iVar2 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x27;
  *(undefined2 *)(iVar2 + 0x12) = 1;
  x002_scene_load_files(0);
  x002_scene_load_files(1);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0,0xff800000,0,0);
  CAMH(2) = 0x6002;
  CAMH(0) = 0xe800;
  CAMW(4) = 0xfed40000;
  *(*(u16 *volatile *)0x0603CA20) = CAMH(0);
  (*(u16 *volatile *)0x0603CA20)[1] = CAMH(2);
  *(*(u32 *volatile *)0x0603CA2C) = CAMW(4);
  CAMH(20) = 0x100;
  CAMW(16) = 0x80;
  x022_camera_set_speed(0x50000,0x28000);
  (*(volatile u32 *)0x06023AF4) = 0x5a;
  CAMW(24) = 0xfe000000;
  x022_wait(1);
  x002_flag_set(0x134);
  CAMW(8) = 0x20;
  s1st_CC7C(0xc80000);
  iVar2 = x022_actor_get((u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)));
  *(undefined1 *)(iVar2 + 0x5c) = 0;
#if OPT_CAMPAIGN_SELECT
  /* (28 Nov 2026, DECISIONS round 54; the Synchronology 30 Nov 2026, round 57 / 59 S1O1) With the Campaign select (the all-in-one
   * Definitive, whose S1 campaign and Synchronology both come through here) S1's opening skips the camera's flight over the
   * overworld to the floating city (everything below: the pitch loops, the two approaches, the white fade that ends them is
   * this scene's last act) and goes on at once to scene 39 (X1OP102), whose own first part is the flyover of Saraband's Republic
   * district with the actors walking about, then the masked monk and the flower girl. This scene keeps what it sets up for the
   * next one (the scene's music, the next scene 0x27.1 and its files, the camera's fields 39 does not set itself: the pitch
   * CAMH(0) where the approach's two loops leave it, 0xE800 - 0x10 * (0x80 + 0x3C), CAMW(8), CAMW(24), the fade length 30
   * its fade-in uses, the sight setting 1ST 0x0600CC7C, the leader's sprite shown) and ends at once. The chapter 1 card is not
   * this function's (f_0605F810(1, 0) above starts its task; it runs its own time). Not in S1's own disc or Standalone (the
   * switch is off: the original approach) */
  {
    CAMH(0) = 0xe800 - 0x10 * (0x80 + 0x3c);
    (*(volatile u32 *)0x06023AF4) = 0x1e;
    x002_flag_clear(0x134);
    x002_cutscene_end();
    return 0;
  }
#endif
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_camera_move(0x4eb0000,-1,0x23e0000,1);
  x022_wait(0x16);
  for (i = 0; i < 0x80; i++) {
    CAMH(0) = CAMH(0) - 0x10;
    x022_wait(1);
  }
  x022_wait(0x3c);
  x022_camera_set_speed(0x40000,0x20000);
  CAMW(4) = 0xff060000;
  x022_wait(0x4b);
  x002_flag_clear(0x134);
  CAMH(20) = 0x700;
  CAMH(2) = 0x8000;
  x022_wait(3);
  CAMH(20) = 0x1000;
  x022_camera_set_speed(0x20000,0x10000);
  x022_wait(0x1e);
  x022_camera_set_speed(0x10000,0x8000);
  x022_camera_move(0x51b0000,-1,0x1fe0000,1);
  CAMH(2) = 0xc000;
  x022_wait(0x3c);
  x022_camera_set_speed(0x8000,0x4000);
  x022_camera_move(0x4eb0000,-1,0x1ee0000,1);
  CAMH(2) = 0;
  for (i = 0; i < 0x3c; i++) {
    CAMH(0) = CAMH(0) - 0x10;
    x022_wait(1);
  }
  x022_camera_move(0x4eb0000,-1,0x1fe0000,1);
  CAMH(2) = 0x1357;
  x022_wait(0x2d);
  CAMW(4) = 0xff6a0000;
  x022_wait(0x32);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x100);
  x002_cutscene_end();
  return 0;
}


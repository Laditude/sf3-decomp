/* X1EV210.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_sound_pump ((s32 (*)())FN1ST(0x0601293C))
#define f_060610CC ((s32 (*)())FN(0x060610CC))
undefined4 f_0605E084(void);
void f_0605E134(void);
void f_0605EB38(void);
void f_0605F300(void);
void f_0605F7C8(void);

ORIG(0x0605E084) undefined4 f_0605E084(void)
{
  int iVar1;
  undefined4 uVar2;

  /* (BANK_SYNC, 27 Nov 2026: the waterfall's retry, sync_fall.h) back after a battle of the waterfall was lost once it had
   * been resumed: parts A-C and battle B10 again, as the first time (B10's won flag 0x3B2 too, when it had been won).
   * (22 Dec 2026, wfp1) the retry's mark is the waterfall's first switch's (SYNC_FALL_FIRST, W1) + 1 */
  if (bank_cut_in(SYNC_FALL_FIRST)) {
    x002_flag_clear(0x854);
    x002_flag_clear(0x855);
    x002_flag_clear(0x856);
    x002_flag_clear(0x3b2);
  }
  iVar1 = x002_flag_test(0x854);
  if (iVar1 == 0) {
    f_0605E134();
    /* (BANK_SYNC, 22 Dec 2026, wfp1: the owner's new order, W2) part A left after Medion's 0x8D2 for Synbios's battle B15:
     * its move made, flag 0x854 and the exit left for its second half (S2 back here after switch W3, SYNC_CUT_S1_EDMUND) */
    if (bank_cut_due(SYNC_CUT_S2_PARTA)) return 0;
    x002_flag_set(0x854);
    uVar2 = 1;
  }
  else {
    iVar1 = x002_flag_test(0x855);
    if (iVar1 == 0) {
      f_0605EB38();
      x002_flag_set(0x855);
      uVar2 = 1;
    }
    else {
      iVar1 = x002_flag_test(0x856);
      if (iVar1 == 0) {
        f_0605F300();
        x002_flag_set(0x856);
        uVar2 = 1;
      }
      else {
        iVar1 = x002_flag_test(0x858);
        if (iVar1 != 0) {
          return 0;
        }
        f_0605F7C8();
        /* (BANK_SYNC, 27 Nov 2026) part D left before its chapter end for S1's: its move made, flag 0x858 and the exit
         * left for its other half (S2 back here after switch SYNC_CUT_S2_PARTD + 2) */
        if (bank_cut_due(SYNC_CUT_S2_PARTD)) return 0;
        x002_flag_set(0x858);
        uVar2 = 2;
      }
    }
  }
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = uVar2;
  return 0;
}

ORIG(0x0605E134) void f_0605E134(void)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int sy;
  int ff;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6062b88,0x267500);
  s1st_load_wait();
  x022_cutscene_start(0x6062ba8);
  /* (BANK_SYNC, 22 Dec 2026, wfp1: the owner's new order, the spec's steps 2 and 6; answers_123.md) in the Synchronology
   * Edmund (actor 0x4D) is not in this scene: put off the map at its start (both halves), his commands below left out
   * (his walk_to would bring him back). The second half (S2 back after switch W3, the mark of SYNC_CUT_S1_EDMUND: not
   * cleared here, B15's resume takes it) runs unseen from the start (X022's skip to no message, the display off: after
   * x022_cutscene_start, whose x022_begin clears the skip flag) to the cut point below */
  sy = bank_sync_on();
  ff = bank_cut_due(SYNC_CUT_S1_EDMUND);
  /* (22 Dec 2026, wfp3: WO9 "A)") a save of the old orders (made inside B15 before the ambush: the first half was never shown)
   * shows the whole scene after the ambush's cut: B15's slot 16 marked it (sync_fall.h sync_old_s1), taken here */
#if BANK_SYNC && OPT_SCENARIO_BANKS
  if (ff && BANK_DONE_BIT(SYNC_OLD_PARTA)) {
    BANK_DONE_BYTE(SYNC_OLD_PARTA) &= ~(1 << (SYNC_OLD_PARTA & 7));
    ff = 0;
  }
#endif
  if (sy) x022_actor_set_pos(0x4d,0x10000000,0x10000000);
  if (ff) bank_ff_start(0x7FFF);
  iVar3 = x022_actor_get(0);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(1);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x4e);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x40);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
  iVar3 = x022_actor_get(0x40);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
  iVar3 = x022_actor_get(0x41);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
  iVar3 = x022_actor_get(0x41);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
  x022_camera_follow(0x14,0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar3 = x022_camera_obj();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1d00000,0x3100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(0x1e);
  x022_actor_boing(0x14,1);
  x022_wait(0xc);
  iVar3 = x022_actor_get(0x14);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x15,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
  }
  iVar3 = x022_actor_get(0x14);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x16,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
  }
  iVar3 = x022_actor_get(0x14);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x17,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
  }
  iVar3 = x022_actor_get(0x14);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x1b,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
  }
  iVar3 = x022_actor_get(0x14);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x3d,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
  }
  x022_actor_walk_to(0x15,0x1b00000,0x3100000);
  x022_actor_walk_to(0x17,0x1b00000,0x2f00000);
  x022_actor_walk_to(0x16,0x1d00000,0x2f00000);
  x022_actor_walk_to(0x1b,0x1f00000,0x2f00000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1f00000,0x3100000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_anim(0x1b,1);
  x022_actor_set_anim(0x17,1);
  x022_actor_turn_to(0x15,0);
  x022_actor_turn_to(0x16,0);
  x022_actor_turn_to(0x17,0);
  x022_actor_turn_to(0x1b,0);
  x022_actor_turn_to(0x3d,0);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_boing(0x1b,2);
  x022_actor_wait_script(0x1b);
  x022_say(0x1b,0x80);
  x022_wait(0x10);
  x022_camera_move(0x2b00000,-1,0x4f00000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  x022_wait(0x2d);
  x022_say(0x15,0x80);
  x022_camera_follow(0x42,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  x022_wait(0x1e);
  x022_camera_follow(0x40,1);
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  x022_camera_move(0x3d00000,-1,0x5300000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xc000;
  x022_wait(0x1e);
  x022_actor_boing(0x4c,1);
  x022_wait(0x14);
  if (!sy) x022_actor_boing(0x4d,1);
  x022_wait(0x14);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_boing(0x4c,1);
  x022_wait(0x1e);
  if (!sy) x022_actor_boing(0x4d,1);
  x022_wait(0x1e);
  x022_say(0x16,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_boing(0x4c,1);
  x022_wait(0x1e);
  if (!sy) x022_actor_boing(0x4d,1);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  /* (BANK_SYNC, wfp1) Zero's 0x8D0 (C 0x96A) left out in the Synchronology, the message counter kept (the next line is
   * 0x8D1 either way) */
  if (sy) (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
  else x022_say(0x1b,0x80);
  x022_actor_set_pos(0x3f,0x3700000,0x6100000);
  x022_actor_walk_to(0x3f,0x3900000,0x5300000);
  x022_actor_boing(0x4c,2);
  if (!sy) x022_actor_boing(0x4d,2);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_actor_turn_to(0x4c,-0x4000);
  if (!sy) x022_actor_turn_to(0x4d,-0x4000);
  x022_actor_turn_to(0x3e,-0x4000);
  x022_actor_wait_move(0x3f);
  x022_actor_turn_to(0x3f,0x4000);
  x022_actor_boing(0x3f,2);
  x022_wait(0x1e);
  x022_actor_boing(0x4c,2);
  if (!sy) x022_actor_boing(0x4d,2);
  x022_actor_boing(0x3e,2);
  x022_wait(0x10);
  x022_say(0x17,0x80);
  x022_actor_boing(0x4c,2);
  if (!sy) x022_actor_boing(0x4d,2);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(0x10);
  x022_actor_walk_to(0x3f,0x3900000,0x6700000);
  x022_wait(0x10);
  x022_actor_turn_to(0x4c,-0x8000);
  if (!sy) x022_actor_turn_to(0x4d,-0x2000);
  x022_actor_turn_to(0x3e,0x4000);
  x022_wait(0x14);
  x022_actor_boing(0x4c,1);
  if (!sy) x022_actor_boing(0x4d,1);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(0x10);
  x022_actor_set_speed(0x4c,0x40000,0x20000);
  if (!sy) x022_actor_set_speed(0x4d,0x40000,0x20000);
  x022_actor_set_anim(0x4c,2);
  x022_actor_walk_to(0x4c,0x5300000,0x5300000);
  if (!sy) x022_actor_set_anim(0x4d,2);
  if (!sy) x022_actor_walk_to(0x4d,0x5500000,0x5300000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x3f00000,0x4f00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x3f00000,0x4900000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x2d00000,0x4100000);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_say(0x14,0x80);
  x022_wait(0x10);
  /* (BANK_SYNC, wfp1: W2, the spec's step 3) the first visit stops after Medion's 0x8D2 ". . . . . . .!" (C 0x96C) and its
   * 16-frame wait, before Synbios is placed: a fade to black, the mark (the second half due after W3) and the move (S2
   * comes back here, BANK_TR_HOLD 102.1; the dispatcher leaves flag 0x854 and the exit); S1 plays battle B15 from its
   * start. The second visit (the spec's step 6) ends its unseen run here (the screen faded to black, the display on), and
   * fades in once Synbios is placed and the camera on him: shown from his walk-in and Zero's 0x8D3 (C 0x96D) to the
   * part's end */
  if (bank_cut_out(SYNC_CUT_S2_PARTA)) {
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    bank_cut_move(255, 1);
    x002_cutscene_end();
    return;
  }
  if (ff) {
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    bank_ff_end();
  }
  x022_actor_set_pos(0,0x2300000,0x5b00000);
  iVar3 = x022_actor_get(0);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  x022_camera_follow(0,1);
  if (ff) s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));   /* (BANK_SYNC) as he walks in */
  x022_actor_walk_to(0,0x2900000,0x5900000);
  x022_actor_wait_move(0);
  x022_actor_turn_to(0,0x4000);
  x022_wait(0x18);
  x022_actor_boing(0,1);
  x022_actor_set_pos(1,0x2900000,0x5900000);
  x022_actor_set_pos(0x4e,0x2900000,0x5900000);
  iVar3 = x022_actor_get(0x4e);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(1);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_walk_to(1,0x2700000,0x5b00000);
  x022_actor_walk_to(0x4e,0x2700000,0x5700000);
  x022_actor_wait_move(1);
  x022_actors_face_each_other(1,0x4e);
  x022_wait(0x18);
  x022_actor_turn_to(1,0x4000);
  x022_actor_turn_to(0x4e,0x4000);
  x022_say(0x1b,0x80);
  x022_wait(0x28);
  x022_actor_set_pos(0x3e,0x2200000,0x4500000);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_wait(1);
  x022_say(0x3e,0x80);
  x022_camera_follow(0x3e,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  x022_wait(0x1e);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(0x48,0x49);
  x022_actors_face_each_other(0x4a,0x4b);
  x022_wait(0x14);
  x022_actor_turn_to(0x48,0);
  x022_actor_turn_to(0x49,0);
  x022_actor_turn_to(0x4a,0);
  x022_actor_turn_to(0x4b,0);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x48,1);
  x022_actor_boing(0x49,1);
  x022_actor_boing(0x4a,1);
  x022_actor_boing(0x4b,1);
  x022_actor_set_speed(0x48,0x40000,0x20000);
  x022_actor_set_speed(0x49,0x40000,0x20000);
  x022_actor_set_speed(0x4a,0x40000,0x20000);
  x022_actor_set_speed(0x4b,0x40000,0x20000);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x1f00000,0x4700000);
  x022_actor_wait_move(0x48);
  x022_actor_set_anim(0x48,1);
  x022_actor_set_pos(0x48,0x10000000,0x10000000);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x1f00000,0x3f00000);
  x022_actor_wait_move(0x49);
  x022_actor_set_anim(0x49,1);
  x022_wait(3);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x1f00000,0x4700000);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x1f00000,0x3f00000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_wait(3);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x1f00000,0x4700000);
  x022_actor_set_anim(0x4b,2);
  x022_actor_walk_to(0x4b,0x1f00000,0x3f00000);
  x022_actor_wait_move(0x4b);
  x022_actor_set_anim(0x4b,1);
  x022_actor_set_pos(0x49,0x10000000,0x10000000);
  x022_wait(3);
  x022_actor_set_anim(0x4b,2);
  x022_actor_walk_to(0x4b,0x1f00000,0x4700000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  x022_actor_wait_move(0x4b);
  x022_actor_set_pos(0x4b,0x10000000,0x10000000);
  x022_wait(0x1e);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3e,2);
  x022_say(0x3e,0x80);
  x022_say(0x15,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_turn_toward(0x3e,0x14);
  x022_wait(0x14);
  iVar3 = x022_actor_get(0x3e);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x2200000,0x4700000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(1);
  iVar3 = x022_actor_get(0x3e);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x022_say(0x3e,0x80);
  x022_say(0x14,0x80);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3e,-0x4000);
  x022_wait(0x14);
  x022_actor_turn_to(0x3e,-0x4000);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0x14);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x6000;
  x022_camera_follow(0x14,1);
  x022_wait(0x1e);
  x022_actor_boing(0x16,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x16,0x14);
  x022_say(0x16,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_turn_to(0x14,0);
  x022_wait(0x18);
  x022_say(0x14,0x80);
  x022_actor_boing(0x1b,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1b,0x14);
  x022_say(0x1b,0x80);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x10);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x10);
  x002_cutscene_end();
  return;
}

/* (22 Dec 2026, wfw1: WP2 B, WP2r A; f_0605EB38's last stop below) both waterfall battles on (W4 done, no end yet) in the
 * Synchronology (ff) and B15's 0x19 on slot 0 (1ST's SND_CUR(0), 0x06023850); 0 without the Synchronology */
#if BANK_SYNC && OPT_SCENARIO_BANKS
#define EV210_SONG_GOES_ON(ff) ((ff) && BANK_DONE_BIT(SYNC_FALL_BOTH) && !BANK_DONE_BIT(SYNC_FALL_END1) \
                                && *(volatile u32 *)0x06023850 == 0x19)
#else
#define EV210_SONG_GOES_ON(ff) 0
#endif
ORIG(0x0605EB38) void f_0605EB38(void)
{
  int iVar1;
  int ff;

  x002_cutscene_begin();
  x022_load_char_sprites(0x6062b88,0x267500);
  s1st_load_wait();
  x022_cutscene_start(0x6062e18);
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
  (*(volatile u32 *)0x06023B04) = 0x97d;
  x022_camera_follow(0x3e,0);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(0x10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x18);
  x022_say(0x48,0x80);
  /* (BANK_SYNC, 22 Dec 2026, wfp1: the owner's new order, the spec's step 10; answers_123.md) in the Synchronology, after
   * Grantack's 0x8E5 "The Edmund army appears to be folding under our offensive!" (C 0x97F) the commander's 0x90B (C
   * 0x9A5, the line before the part's last; his hop and wait as there), then the rest unseen: 0x8E6-0x90A and 0x90C (the
   * trap, Edmund, "flanked": S1 showed them), X022's skip to no message with the screen faded out (the display on, the
   * screen stays faded: the battle's own fade-in follows). Everything the scene does to the battle still happens (its
   * placings, flags 0x109 and the exit to 16.0); its music left out (the user 20 Nov: "Music and sound change should also
   * be cut if they're after the specified line"), its last stop (0xF0) kept */
  ff = bank_sync_on();
  if (ff) {
    x022_actor_boing(0x3e,1);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x9a5;
    x022_say(0x3e,0x80);
    (*(volatile u32 *)0x06023B04) = 0x980;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    BANK_SKIP_MSG = 0x7FFF;
  }
  x022_wait(0x18);
  x022_say(0x41,0x80);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_actor_turn_to(0x3e,0x2000);
  x022_camera_follow(0x49,1);
  x022_wait(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  x022_camera_wait();
  x022_wait(0x3c);
  x022_say(0x3d,0x80);
  x022_say(0x42,0x80);
  if (!ff) s1st_sound_cmd(0xf0);
  x022_say_face(1,0x80,1);
  if (!ff) s1st_sound_cmd(0x13);
  x022_actor_set_speed(0x42,0x40000,0x20000);
  x022_actor_set_pos(0x42,0x6100000,0x5300000);
  x022_wait(1);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x5500000,0x5300000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_actor_turn_to(0x42,-0x6000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_camera_follow(0x42,1);
  x022_camera_wait();
  x022_actor_boing(0x42,2);
  x022_say(0x42,0x80);
  x022_wait(0x10);
  x022_actor_boing(0x42,2);
  x022_say(0x42,0x80);
  x022_say_face(1,0x80,1);
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  x022_wait(0x2d);
  x022_say_face(0,0x80,0);
  x022_actor_boing(0x42,2);
  x022_say(0x42,0x80);
  x022_actor_boing(0x42,2);
  x022_say(0x42,0x80);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x42,2);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x5300000,0x5100000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_say(0x42,0x80);
  x022_actor_boing(0x42,2);
  x022_say(0x42,0x80);
  x022_actor_turn_toward(0x41,0x42);
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  x022_camera_move(0x5300000,-1,0x5500000,1);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x5100000,0x5500000);
  x022_actor_wait_move(0x41);
  x022_actor_set_anim(0x41,1);
  x022_say(0x41,0x80);
  x022_camera_follow(0,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  x022_camera_wait();
  x022_wait(0x3c);
  iVar1 = x002_flag_test(0x42a);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x992;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x990;
  }
  x022_say_face(0,0x80,0);
  x022_say(0x41,0x80);
  (*(volatile u32 *)0x06023B04) = 0x994;
  x022_say(0x42,0x80);
  x022_say_face(1,0x80,1);
  x022_actor_boing(0,2);
  x022_actor_turn_to(0,-0x6000);
  x022_actor_turn_to(1,-0x4000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_camera_move(0x2900000,-1,0x4500000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x022_camera_wait();
  x022_wait(0x3c);
  x022_say(0x41,0x80);
  x022_say(0x42,0x80);
  x022_actor_set_speed(0x43,0x40000,0x20000);
  x022_actor_set_speed(0x44,0x40000,0x20000);
  x022_actor_set_speed(0x45,0x40000,0x20000);
  x022_actor_set_speed(0x46,0x40000,0x20000);
  x022_actor_set_speed(0x47,0x40000,0x20000);
  x022_actor_set_pos(0x43,0x1f00000,0x4700000);
  x022_actor_set_pos(0x44,0x1f00000,0x4700000);
  x022_actor_set_pos(0x45,0x1f00000,0x4700000);
  x022_actor_set_pos(0x46,0x1f00000,0x4900000);
  x022_actor_set_pos(0x47,0x1f00000,0x4900000);
  x022_wait(1);
  iVar1 = x022_actor_get(0x43);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x2d00000,0x4300000);
  x022_wait(0x10);
  iVar1 = x022_actor_get(0x44);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x2d00000,0x4500000);
  x022_wait(0x10);
  iVar1 = x022_actor_get(0x45);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x2b00000,0x4500000);
  x022_wait(10);
  iVar1 = x022_actor_get(0x46);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x2900000,0x4500000);
  x022_wait(0x10);
  iVar1 = x022_actor_get(0x47);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x2700000,0x4500000);
  x022_actor_wait_move(0x43);
  x022_actor_set_anim(0x43,1);
  x022_actor_set_anim(0x44,1);
  x022_actor_set_anim(0x45,1);
  x022_actor_set_anim(0x46,1);
  x022_actor_set_anim(0x47,1);
  x022_actor_turn_to(0x43,0x4000);
  x022_actor_turn_to(0x44,0x4000);
  x022_actor_turn_to(0x45,0x4000);
  x022_actor_turn_to(0x46,0x4000);
  x022_actor_turn_to(0x47,0x4000);
  x022_say(0x41,0x80);
  x022_camera_follow(0x41,1);
  x022_wait(0x10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actors_face_each_other(0x41,0x42);
  x022_say(0x42,0x80);
  if (!ff) s1st_sound_cmd(0x17);
  s1st_sound_pump();
  s1st_load_wait();
  x022_say(0x14,0x80);
  x022_actor_boing(0x41,2);
  x022_actor_turn_toward(0x42,0x47);
  x022_actor_turn_toward(0x41,0x47);
  x022_say(0x41,0x80);
  x022_say(0x14,0x80);
  x022_actor_boing(0x42,2);
  x022_say(0x48,0x80);
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  x022_say(0x15,0x80);
  iVar1 = x022_actor_get(0x41);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x5300000,0x5500000);
  x022_actor_wait_move(0x41);
  x022_actor_set_anim(0x41,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x41);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  iVar1 = x022_actor_get(0x42);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x5500000,0x5300000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x42);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_boing(0x42,2);
  x022_say(0x42,0x80);
  x022_say(0x14,0x80);
  x022_actor_boing(0x3d,1);
  x022_say(0x3d,0x80);
  x022_camera_follow(0x3e,1);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_actor_turn_to(0x3e,-0x8000);
  x022_wait(0x3c);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(0xc);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_say(0x48,0x80);
  /* (22 Dec 2026, wfw1: the owner's WP2 "B)", "in this Waterfall case they have the same track", and WP2r "A)": "both play
   * 0x19 while both battles are on"; wfw1_p15_w's song check) the event's last stop is not asked while both waterfall
   * battles are on (W4 done, no end yet: this event leads into B10's first start, alternation switch A1 #1) with B15's 0x19
   * playing on slot 0 (1ST SND_CUR(0)): the field's 0x19 goes on into B10, whose own request (1st.c SYNC_SONG: 0x19) is then
   * the song playing, dropped. Until this date the fade-out stopped 0x19 and B10 started it again (82 frames of silence at
   * A1 #1). Anything else (not the Synchronology, B10 after an end, another song playing): the stop as before */
  if (!EV210_SONG_GOES_ON(ff))
    s1st_sound_cmd(0xf0);
  x002_flag_set(0x109);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  iVar1 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x10;
  *(undefined2 *)(iVar1 + 0x12) = 0;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F300) void f_0605F300(void)
{
  int iVar1;
  
  int ff;
  x002_cutscene_begin();
  x022_cutscene_start(0x6062fc8);
  /* (BANK_SYNC, 22 Dec 2026, wfp1: the owner's new order, the spec's step 12 with WO1 "A)"; answers_123.md) part C on its
   * own triggers (region 7 or the commander at 1 HP: X1BTL210), in the Synchronology unseen from its start (X022's skip,
   * the display off: after x022_cutscene_start, whose x022_begin clears the skip flag) to the camera move before "Damned
   * Empire... Set us up..." (0x918, C 0x9B2), shown from there to its end: 0x90D-0x917 (the soldiers, Edmund, his fall,
   * Garzel's "One problem down": S1 shows them) unseen; the barrier ends as in the original */
  ff = bank_sync_on();
  if (ff) bank_ff_start(0x7FFF);
  /* (BANK_SYNC, 22 Dec 2026, wfp2: WP1, the lead's decision under the owner's rule of 20 Nov 2026, "music and sound changes
   * after the specified line are cut too"; docs/SYNC_BATTLES.md: "staging, music and sound go") the unseen stretch asks for
   * neither its music nor its sound effects (each s1st_sound_cmd below under !ff): the battle's song plays on, no effects in
   * the black; the shown part from 0x918 has the original's sound */
  x022_camera_follow(0x3e,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x9a7;
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(0x10);
  x022_actor_turn_to(0x3e,0x2000);
  x022_wait(0x10);
  x022_say(0x3e,0x80);
  x022_wait(0x18);
  x022_camera_follow(0x41,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actor_boing(0x42,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x42,0x41);
  x022_say(0x42,0x80);
  x022_actor_boing(0x41,2);
  x022_actor_turn_toward(0x41,0x42);
  x022_say(0x41,0x80);
  x022_actor_turn_to(0x41,-0x4000);
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  x022_actor_boing(0x42,2);
  x022_say(0x42,0x80);
  if (!ff) s1st_sound_cmd(0x16);
  s1st_sound_pump();
  s1st_load_wait();
  x022_actor_set_speed(0x42,0x40000,0x20000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x4d00000,0x5300000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_actor_boing(0x42,2);
  x022_actor_turn_toward(0x41,0x42);
  x022_actor_boing(0x41,2);
  x022_actor_turn_to(0x42,-0x8000);
  x022_wait(10);
  x022_actor_set_speed(0x41,0x40000,0x20000);
  iVar1 = x022_actor_get(0x41);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x4f00000,0x5500000);
  x022_actor_wait_move(0x41);
  x022_actor_set_anim(0x41,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x41);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_turn_toward(0x42,0x41);
  x022_say(0x41,0x80);
  x022_actor_boing(0x41,2);
  x022_wait(0xf);
  x022_actor_set_speed(0x41,0x80000,0x40000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x4d00000,0x5300000);
  x022_actor_wait_move(0x41);
  x022_actor_set_anim(0x41,1);
  if (!ff) s1st_sound_cmd(0x218);
  /* (BANK_SYNC, wfs3's fix A) no white flash in the unseen run (the display off does not hide it) */
  if (!ff) x022_flash(4);
  x022_actor_set_speed(0x42,0x80000,0x40000);
  iVar1 = x022_actor_get(0x42);
  *(int *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) + -0x1000;
  iVar1 = x022_actor_get(0x42);
  *(int *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) + -0x1000;
  iVar1 = x022_actor_get(0x42);
  *(int *)(iVar1 + 0x24) = *(int *)(iVar1 + 0x24) + -0x1000;
  iVar1 = x022_actor_get(0x42);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x42);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x022_actor_get(0x42);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x4b00000,0x5000000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x42);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(0xf);
  if (!ff) s1st_sound_cmd(0x22e);
  x022_actor_turn_toward(0x42,0x41);
  x022_wait(10);
  x022_actor_run_script(0x42,0x6063204);
  x022_say(0x42,0x80);
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  x022_say(0x42,0x80);
  if (!ff) s1st_sound_cmd(0xf0);
  x022_wait(0x3c);
  x022_actor_run_script(0x42,0x6062aa8);
  x022_wait(0x10);
  iVar1 = x022_actor_get(0x42);
  x005_obj_set_sprite(iVar1,0x12e);
  x022_actor_set_anim(0x42,3);
  if (!ff) s1st_sound_cmd(0x246);
  x022_wait(0x28);
  if (!ff) s1st_sound_cmd(0x270);
  x022_actor_set_pos(0x42,0x10000000,0x10000000);
  x022_wait(0x3c);
  x022_actor_boing(0x41,2);
  x022_wait(0xf);
  if (!ff) {
    s1st_sound_cmd(0xf1);
    s1st_sound_cmd(0x19);
  }
  x022_actor_turn_to(0x41,-0x4000);
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  if (ff) bank_ff_end();                                 /* (BANK_SYNC) the other half shown from here */
  x022_camera_follow(0x3e,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  x022_wait(0x28);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_say(0x3e,0x80);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x002_flag_set(0x109);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  iVar1 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x10;
  *(undefined2 *)(iVar1 + 0x12) = 0;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F7C8) void f_0605F7C8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6062b9a,0x250000);
  s1st_load_wait();
  x022_cutscene_start(0x60630a0);
  /* (BANK_SYNC, 27 Nov 2026: the waterfall, transitions_flow_2026-11-22 17) part D's other half, S2 back after S1's chapter
   * end (the cut below marked it): S2's chapter end alone, from the music's fade (the screen black from X002's scene load) */
  if (bank_cut_in(SYNC_CUT_S2_PARTD)) goto chapter_end;
  x022_camera_follow(0x14,0);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  s1st_sound_cmd(0xf);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_camera_wait();
  (*(volatile u32 *)0x06023B04) = 0x9cd;
  x022_actor_turn_to(0x17,0);
  x022_wait(0xf);
  x022_say(0x17,0x80);
  x022_actor_turn_to(0x16,0);
  x022_wait(0xf);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_wait(0xf);
  x022_say(0x16,0x80);
  x022_actor_turn_toward(0x14,0x16);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x17,2);
  x022_actor_turn_toward(0x17,0x14);
  x022_wait(0xf);
  x022_say(0x17,0x80);
  x022_actor_turn_toward(0x3d,0x17);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_actors_face_each_other(0x15,0x3d);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x17,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0xf);
  x022_actor_turn_to(0x16,-0x8000);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x17,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3f00000,0x3100000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x4100000,0x3100000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x4000000,0x3100000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x3e00000,0x3100000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x3d00000,0x3100000);
  x022_wait(0x14);
chapter_end:
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  /* (BANK_SYNC, 27 Nov 2026: the waterfall, transitions_flow_2026-11-22 16-17; the user 20 Nov: "Once Synbios' scene blacks
   * out, then Medion's post-battle scene plays, then Synbios chapter end plays, then Medion's, the heal affects both, the save
   * appears from Medion's perspective only") Medion's side stops at the blackout after Campbell's 0x93D (C 0x9D7), before
   * S2's chapter end: the switch's move (S2 comes back to this scene, BANK_TR_HOLD, for the chapter end above); S1's chapter
   * end plays in between (X1END3). Nothing before the chapter end writes saved state */
  if (bank_cut_out(SYNC_CUT_S2_PARTD)) {
    bank_cut_move(255, 1);
    x002_cutscene_end();
    return;
  }
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  s1st_sound_cmd(0xfb);
  /* (16 Dec 2026, sycl) the Synchronology's chapter 4 end (the owner's SYC4 "A)": "the new Chapter 4 End takes the place of both
   * games' own ends there (heal both, one save as Medion)"; SYC2 "B)"): S2's chapter 2 end shows nothing here (no summary, card
   * or jingle, so no flag 0x119); its flags (0x859) are set as before. The chapter 4 end plays at switch 30, before this scene
   * comes back (sync_chapters.h): its summaries, card, jingle, both forces healed and the save as Medion */
  if (!bank_sync_on()) {
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x003_msg_window(0x9d8,0xa0,100,0x101);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_060610CC(2,1);
  }
  (*(volatile u16 *)0x060FFDA0) = 0x2024;
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  iVar1 = x002_force_nibble_get(0x2c);
  if (iVar1 != 0) {
    x002_flag_set(0x859);
  }
  x002_cutscene_end();
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x06061048) void sc_card_stile_draw(void)
{
    s1st_05544(0x06064174, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06061070) void sc_card_end_draw(void)
{
    s1st_05544(0x06064194, MEM32(0x06023A18) + 0xA0000);
}

/* X1RINJIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605ED60 ((s32 (*)())FN(0x0605ED60))
int f_0605E080(void);
int f_0605E13C(void);
undefined4 f_0605E190(void);
int f_0605EBE8(int param_1,int param_2,int *param_3,int param_4);
int f_0605EC74(int param_1,dword param_2,int param_3,undefined4 param_4,undefined4 param_5);
int f_0605EEA8(int param_1,int param_2);

ORIG(0x0605E080) int f_0605E080(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(1,0);
  iVar1 = f_0605EEA8(1,0x9b9);
  if (iVar1 == 0) {
    x002_flag_test(0x394);
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06060590);
    x022_say(1,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E13C) int f_0605E13C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3e,0);
  s1st_sound_cmd(0x243);
  (*(volatile u32 *)0x06023B04) = 0x99f;
  x022_say(0x3e,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E190) undefined4 f_0605E190(void)
{
  int iVar1;
  uint uVar2;
  code *pcVar3;
  
  iVar1 = x002_flag_test(0x45e);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x52a);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0x52b), iVar1 != 0)) {
    x002_cutscene_begin();
    f_0605ED60(0x6060398);
    (*(volatile u32 *)0x06023AA4) = 0x6060398;
    iVar1 = x002_flag_test(0x394);
    if (iVar1 == 0) {
      x022_set_talk(0x60605a4);
      (*(volatile u32 *)0x06060590) = 0x966;
      uVar2 = x002_force_nibble_get(0x38);
      if ((uVar2 & 7) != 0) {
        x022_actor_run_script(0xe,0x60602b8);
      }
    }
    else {
      x022_set_talk(0x606067c);
      (*(volatile u32 *)0x06060590) = 0x990;
    }
    pcVar3 = (code *)0x602a33c;
  }
  else {
    pcVar3 = (code *)FN(0x0605E274);
  }
  (*pcVar3)();
  return 0;
}

ORIG(0x0605EBE8) int f_0605EBE8(int param_1,int param_2,int *param_3,int param_4)
{
  u32 pipe_frame[41];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int a0;
  
  iVar1 = x002_give_item(param_2,param_1);
  if (iVar1 < 0) {
    if (param_3 == (int *)0x0) {
      param_4 = bank_s1_force_list(0,((int *)((u8 *)pipe_frame + 0x0)));
      param_3 = ((int *)((u8 *)pipe_frame + 0x0));
    }
    iVar1 = 0;
    param_2 = -1;
    if (0 < param_4) {
      do {
        a0 = *param_3;
        param_3 = param_3 + 1;
        iVar2 = x002_force_nibble_get(a0 << 2);
        if ((iVar2 != 0) && (iVar2 = x002_give_item(a0,param_1), -1 < iVar2)) {
          return a0;
        }
        iVar1 = iVar1 + 1;
        param_2 = -1;
      } while (iVar1 < param_4);
    }
  }
  return param_2;
}

ORIG(0x0605EC74) int f_0605EC74(int param_1,dword param_2,int param_3,undefined4 param_4,undefined4 param_5)
{
  int a0;
  
  a0 = f_0605EBE8(param_1,param_3,param_4,param_5);
  if (a0 < 0) {
    return -1;
  }
  if (param_2 == 0) {
    x003_msg_arg_set(param_3,1);
    x003_msg_arg_set(param_1,2);
    param_2 = 0x9cb;
  }
  else if (param_2 == 0xffffffff) goto LAB_0605ecc6;
  x003_msg_window(param_2,0xa0,0x78,1);
LAB_0605ecc6:
  s1st_sound_cmd(0x108);
  s1st_jingle_wait();
  x003_windows_close_all();
  if (a0 != param_3) {
    x003_msg_arg_set(param_1,2);
    x003_msg_arg_set(param_3,1);
    x003_msg_arg_set(a0,1);
    x003_msg_window(0x98f,0xa0,0x78,1);
  }
  return param_3;
}

ORIG(0x0605EEA8) int f_0605EEA8(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s1_file_load_wait(0x15f,0x6078000);
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  iVar1 = 10;
  s1st_debug_print(0x605eea0,10,0xf);
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0x9a0);
      break;
    case 2:
      bank_s1_zero(param_2 + 6,0x9a0);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = bank_s1_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( true );
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EB70 ((s32 (*)())FN(0x0605EB70))
#define f_0605F340 ((s32 (*)())FN(0x0605F340))
void f_0605E274(void);

ORIG(0x0605E274) void f_0605E274(void)
{
  u32 pipe_frame[65];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 5;
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 8;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 9;
  x002_cutscene_begin();
  /* (17 Dec 2026, sycl2) the Synchronology (SYC8 "A)": the games' own start cards after its chapter 4 left out, until its
   * order has chapters after 4): no S1 "Chapter 5" card here */
  if (!bank_sync_on()) f_0605F340(5,0);
  x002_play_scene_music();
  f_0605ED60(0x6060398);
  x022_actor_set_pos(0,0x10000000,0x10000000);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_pos(2,0x10000000,0x10000000);
  x022_actor_set_pos(3,0x10000000,0x10000000);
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
  x022_actor_set_pos(5,0x48d0000,0x30e0000);
  x022_actor_set_pos(8,0x4ee0000,0x2ed0000);
  x022_actor_set_pos(9,0x4f60000,0x30f0000);
  x022_actor_set_pos(0x3d,0x4af0000,0x3320000);
  x022_actor_set_pos(10,0x4ad0000,0x2a90000);
  x022_actor_turn_to(5,0x2000);
  x022_actor_turn_to(8,-0x2000);
  x022_actor_turn_to(9,-0x4000);
  x022_actor_turn_to(0x3d,0x4000);
  x022_actor_turn_to(10,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  (*(undefined2 * *)((u8 *)pipe_frame + 0x100)) = (*(undefined2 *volatile *)0x0603CA20);
  *(*(undefined2 *volatile *)0x0603CA20) = *puVar1;
  (*(undefined2 * *)((u8 *)pipe_frame + 0xFC)) = (*(undefined2 *volatile *)0x0603CA20) + 1;
  *(*(undefined2 * *)((u8 *)pipe_frame + 0xFC)) = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x4be0000,-1,0x2db0000,0);
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  x022_actor_run_script_tgt(5,0x1003d,0x60608c4);
  x022_actor_run_script_tgt(9,0x1003d,0x60608c4);
  x022_actor_run_script_tgt(10,0x1003d,0x60608c4);
  x022_actor_run_script_tgt(8,0x1003d,0x60608c4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  iVar2 = x002_flag_test(0x518);
  if ((iVar2 != 0) && (iVar2 = f_0605EB70(0xe2,&(*(int *)((u8 *)pipe_frame + 0xF4)),&(*(int *)((u8 *)pipe_frame + 0xF8))), iVar2 != 0)) {
    x002_remove_item((*(int *)((u8 *)pipe_frame + 0xF4)),(*(int *)((u8 *)pipe_frame + 0xF8)));
    x022_actor_boing(9,2);
    x022_actor_run_script_tgt(9,0x1003d,0x60608c4);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x975;
    x022_say(9,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x4d00000,0x3300000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_toward(0x3d,9);
    x022_wait(10);
    x022_say(-1,0x80);
    x022_wait(10);
    x022_actor_boing(0x3d,2);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
  }
  x022_actor_boing(9,2);
  x022_actor_run_script_tgt(9,0x1003d,0x60608c4);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x978;
  x022_say(9,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(9,2);
  x022_actor_run_script_tgt(9,0x1003d,0x60608c4);
  x022_wait(10);
  x022_say(9,0x80);
  x022_wait(10);
  x022_actor_boing(8,2);
  x022_actor_run_script_tgt(8,0x10009,0x60608c4);
  x022_wait(10);
  x022_say(8,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,8);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_boing(9,1);
  x022_wait(10);
  x022_say(9,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,9);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_run_script(0x3d,0x6060b84);
  x022_actor_wait_script(0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,10);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_portrait_preload(0x3d);
  x022_wait(10);
  x022_actor_boing(10,1);
  x022_wait(10);
  x022_say(10,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_run_script_tgt(9,0x1003d,0x60608c4);
  x022_actor_run_script_tgt(10,0x1003d,0x60608c4);
  x022_actor_run_script_tgt(8,0x1003d,0x60608c4);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4700000,0x3300000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4700000,0x2b00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4900000,0x2b00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actors_face_each_other(0x3d,10);
  x022_actor_run_script_tgt(10,0x1003d,0x60608c4);
  x022_wait(10);
  iVar2 = ((s32 (*)())f_0605EC74)(0xef,0x97f,10,&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),3);
  /* option FIX_ELBESEM_ORB (the user's "method 3", 12 Nov 2026): when no bag in the list (Kahn's, then characters 5, 8, 9)
   * has room, the original shows the Duke's "keep this with your deposits" lines and puts S1's bound Orb (0xE5) in the
   * depot, where it doesn't work. Here Kahn's last bag slot (+0x36) goes to the depot and the same hand-over runs
   * again, as it would with a free slot (the Orb 0xEF to Kahn, "handed the Elbesem Orb", the jingle) */
  if (OPT_FIX_ELBESEM_ORB && iVar2 == -1) {
    s16 *orb_slot = (s16 *)(x002_get_unit_record(10) + 0x36);
    x002_depot_add(*orb_slot & 0x1ff);
    *orb_slot = 0;
    iVar2 = ((s32 (*)())f_0605EC74)(0xef,0x97f,10,&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),3);
  }
  if (iVar2 == -1) {
    (*(volatile u32 *)0x06023B04) = 0x97f;
    x022_say(-1,0x80);
    (*(volatile u32 *)0x06023B04) = 0x98e;
    x022_say(0x3d,0x80);
    /* S1's own item: the bound Orb (S1 0xE5) goes to storage when Kahn's bag is full, a known S1 bug left as S1 has
     * it (12 Nov 2026: SF3X's fix, the working Orb 0xEF here, taken out of the port; the fix is a builder item) */
    x002_depot_add(BANK_ITEM_S1(ITEM_S1_ELBESEM_ORB_BOUND));
  }
  x022_wait(10);
  x022_actor_boing(10,2);
  x022_actor_run_script_tgt(10,0x1003d,0x60608c4);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x980;
  x022_say(10,0x80);
  x022_portrait_preload(0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_portrait_preload(8);
  x022_wait(10);
  x022_actor_boing(9,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(8,1);
  x022_actor_boing(5,1);
  x022_actor_run_script_tgt(9,0x1003d,0x60608c4);
  x022_actor_run_script_tgt(8,0x1003d,0x60608c4);
  x022_actor_run_script_tgt(5,0x1003d,0x60608c4);
  x022_wait(0x28);
  x022_actor_boing(8,2);
  x022_actor_run_script_tgt(8,0x1003d,0x60608c4);
  x022_wait(10);
  x022_say(8,0x80);
  x022_portrait_preload(10);
  x022_wait(10);
  x022_actor_boing(10,1);
  x022_actor_run_script_tgt(10,0x1003d,0x60608c4);
  x022_wait(10);
  x022_say(10,0x80);
  x022_portrait_preload(9);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(10,2);
  x022_actor_run_script_tgt(10,0x1003d,0x60608c4);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4700000,0x2b00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4700000,0x3300000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4b00000,0x3300000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_portrait_preload(5);
  x022_wait(10);
  x022_wait(10);
  x022_actor_boing(9,2);
  x022_actor_run_script_tgt(9,0x1003d,0x60608c4);
  x022_wait(10);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4c00000,0x3d00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_wait(0x2d);
  x022_actor_run_script(9,0x6060794);
  x022_actor_run_script(8,0x6060794);
  x022_actor_run_script(5,0x6060794);
  x022_actor_run_script(10,0x6060794);
  x022_actor_turn_to(5,0x6000);
  x022_wait(10);
  x022_say(5,0x80);
  x022_portrait_preload(10);
  x022_wait(10);
  x022_actor_turn_toward(10,5);
  x022_wait(10);
  x022_say(10,0x80);
  x022_portrait_preload(9);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(8,1);
  x022_actor_boing(5,1);
  x022_wait(10);
  x022_actor_boing(9,1);
  x022_wait(10);
  x022_actor_boing(9,2);
  x022_wait(10);
  x022_say(9,0x80);
  x022_portrait_preload(5);
  x022_wait(10);
  x022_actor_boing(5,2);
  x022_wait(10);
  x022_say(5,0x80);
  x022_portrait_preload(8);
  x022_wait(10);
  x022_actor_boing(8,1);
  x022_wait(10);
  x022_actor_turn_to(8,-0x4000);
  x022_wait(10);
  x022_say(8,0x80);
  x022_portrait_preload(10);
  x022_wait(10);
  x022_actor_boing(10,2);
  x022_wait(10);
  x022_say(10,0x80);
  x022_portrait_preload(9);
  x022_wait(10);
  x022_actor_boing(9,2);
  x022_wait(10);
  x022_actor_turn_to(9,-0x6000);
  x022_wait(10);
  x022_say(9,0x80);
  x022_portrait_preload(5);
  x022_wait(10);
  x022_actor_boing(5,1);
  x022_wait(10);
  x022_say(5,0x80);
  x022_wait(10);
  x022_actor_boing(9,1);
  x022_actor_boing(8,1);
  x022_actor_boing(10,1);
  x022_wait(10);
  x022_actor_turn_toward(9,0);
  x022_actor_turn_toward(5,0);
  x022_actor_turn_toward(8,0);
  x022_actor_turn_toward(10,0);
  x022_wait(0x1e);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  x002_flag_set(0x52b);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605F2BC) void sc_card_stile_draw(void)
{
    s1st_05544(0x06060FA4, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605F2E4) void sc_card_end_draw(void)
{
    s1st_05544(0x06060FC4, MEM32(0x06023A18) + 0xA0000);
}

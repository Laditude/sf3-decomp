/* X1BTL124.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605EF40 ((s32 (*)())FN(0x0605EF40))
undefined4 f_0605E258(void);
void f_0605E7D4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E978(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E258) undefined4 f_0605E258(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x549);
  if (iVar1 == 0) {
    x007_map_reset();
    x022_load_char_sprites(0x60608f8,0x2d0000);
    x022_cutscene_start(0x06060898);
    ((s32 (*)())f_0605E7D4)();
    x002_flag_set(0x549);
    bank_s1_file_load(0x153,0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    iVar1 = x002_flag_test(0x131);
    if (iVar1 != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
  }
  return 0;
}

ORIG(0x0605E7D4) void f_0605E7D4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int a1;
  int a1_00;
  int unaff_r14;
  int in_pr;
  
  (*(volatile u32 *)0x06023B04) = 0x985;
  x012_ai_follow_order(0xe0000,0x70000,param_3,param_4);
  iVar1 = 1;
  x012_ai_strategy_magic(0,1,param_3,param_4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x012_occ_clear();
  x012_cost_fill(0x20,iVar1,param_3,param_4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(5,iVar1,param_3,param_4);
  a1_00 = 0x80;
  iVar1 = a1_00;
  x012_e19(1,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 1;
  x012_unit_set_trigger_mask(0,1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = a1_00;
  x012_e19(0,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 0;
  x012_unit_set_trigger_mask(0x3d,0);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = a1_00;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(1,0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = 4;
  x012_e36(1,4);
  x012_unit_set_ai_mode(1,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = a1_00;
  x012_e19(1,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 1;
  x012_unit_set_trigger_mask(0x3d,1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = a1_00;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  a1 = -0x8000;
  iVar1 = a1;
  x012_unit_slot_param(0x3d,-0x8000);
  x012_cost_fill(10,iVar1,param_3,param_4);
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,a1_00,param_3,param_4);
  x012_unit_slot_param(0,-0x8000);
  x012_unit_slot_param(1,-0x8000);
  x012_cost_fill(5,a1,param_3,param_4);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_cost_fill(0x1e,iVar1,param_3,param_4);
  return;
}

ORIG(0x0605E978) void f_0605E978(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword a1;
  int a3;
  int iVar2;
  dword a2;
  int unaff_r12;
  int unaff_r13;
  int unaff_r14;
  int in_pr;
  
  (*(volatile u32 *)0x06023B04) = 0x996;
  x012_ai_follow_order(0xe0000,0x70000,param_3,param_4);
  iVar1 = 1;
  x012_ai_strategy_magic(0,1,param_3,param_4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x012_occ_clear();
  x012_cost_fill(0x20,iVar1,param_3,param_4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar2 = 0x80;
  iVar1 = iVar2;
  x012_e19(1,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 0;
  x012_monster(1,0,param_3,param_4);
  x012_cost_fill(5,iVar1,param_3,param_4);
  x012_e36(1,3);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_cost_fill(0xf,iVar1,param_3,param_4);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x3d,-0x8000);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  x012_unit_set_trigger_mask(1,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 0;
  x012_monster(1,0,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  x012_unit_set_trigger_mask(1,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = iVar2;
  x012_e19(1,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 0;
  x012_unit_set_trigger_mask(0x3d,0);
  x012_cost_fill(0x1e,iVar1,param_3,param_4);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 4;
  x012_e36(1,4);
  x012_unit_set_ai_mode(1,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = iVar2;
  x012_e19(1,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x3d,-0x8000);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 0;
  x012_monster(1,0,param_3,param_4);
  x012_cost_fill(0xf,iVar1,param_3,param_4);
  x012_unit_set_trigger_mask(1,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = iVar2;
  x012_e19(0,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(0x1e,iVar1,param_3,param_4);
  iVar1 = 0;
  x012_unit_set_trigger_mask(0x3d,0);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar2,param_3,param_4);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  iVar1 = 1;
  x012_monster(0,1,param_3,param_4);
  x012_cost_fill(5,iVar1,param_3,param_4);
  x012_e36(0,3);
  iVar1 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4);
  x012_e36(0,2);
  a2 = 0x10000;
  x012_AI(0,0x3f00000,0x10000,param_4);
  x012_e36(0x3d,2);
  a1 = 0x4100000;
  x012_AI(0x3d,0x4100000,0x10000,param_4);
  x012_cost_fill(0x1e,a1,a2,param_4);
  x012_e36(1,2);
  x012_AI(1,0x3f00000,0x2100000,param_4);
  x012_unit_slot_flags(1);
  x012_e36(1,1);
  x012_e36(1,2);
  x012_AI(1,0x3f00000,0x10000,param_4);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_sound_cmd(0xf0);
  s1st_fade_wait();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  a3 = 0x101;
  iVar1 = 0xa0;
  x003_msg_window(0x99f,0xa0,100,0x101);
  x003_msg_window(0x9a0,0xa0,100,0x101);
  iVar2 = 100;
  x003_msg_window(0x9a1,0xa0,100,0x101);
  x012_cost_fill(10,iVar1,iVar2,a3);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  /* (18 Dec 2026, syc12) the Synchronology (the owner's SYC11 "A)"): no S1 "Chapter 5 End" card or jingle;
   * the summary above shows, and what the card leaves is done (scene.h SYNC_OWN_END_CARD_S1: no fade length store, as S1's card; flag 0x119, the heal and the save offer) */
  if (bank_sync_on()) SYNC_OWN_END_CARD_S1(); else f_0605EF40(5,1);
  x002_play_scene_music();
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  x002_flag_set(0x11a);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060394 ((s32 (*)())FN(0x06060394))
undefined4 f_0605E3F4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E470(int param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E3F4) undefined4 f_0605E3F4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  u32 v;
  
  x002_cutscene_begin();
  if (x002_flag_test(0x281) == 0) {
    if (x002_flag_test(0x280) == 0) {
      v = 0x9a2;
    }
    else {
      v = 0x9a3;
    }
  }
  else {
    v = 0x9a4;
  }
  ((volatile u32 *)0x06023AF0)[5] = v;
  x022_say(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E470) undefined4 f_0605E470(int param_1,undefined4 param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 06070150=0x060E0000,06070168=0,060701A4=0,06070180=0,0607027C=0,060700E4=0,06070000=0 --nargs 06070150=1,06070168=2,060701A4=3,06070180=1,0607027C=4,060700E4=2,06070000=1 */
  /* the cutscene's calls are X022 exports (stubbed, argument counts real) so the grid runs the whole sequence; the actor pointer answers a scratch address */
  s16 xy[2];   /* the unit's cell, filled by f_06060394 (the original's 4-byte frame) */
  s16 *p;
  int id;
  int x;
  int z;
  int ret;

  p = (s16 *)0x060C8000;
  ret = 0;
  if (param_1 == 2) {
    x002_cutscene_begin();
    p = p + 1;
    f_06060394(0x80,&xy[0],&xy[1]);
    x = (xy[0] * 0x20 + 0x10) * 0x10000;
    z = (xy[1] * 0x20 + 0x10) * 0x10000;
    x022_camera_move(x,-1,z,1);
    x022_wait(0x1e);
    x022_actor_set_pos(0x80,x,z);
    x022_actor_run_script(0x80,0x6060788);
    s1st_sound_cmd(0x227);
    x022_actor_wait_script(0x80);
    ((volatile u32 *)0x06023AF0)[5] = 0x991;
    x022_say(0x3c,0x80);
    x022_wait(10);
    x022_say(0,0x80);
    x022_wait(10);
    x022_say(0x3c,0x80);
    x022_wait(10);
    x022_say(0,0x80);
    x022_wait(10);
    x022_say(0x3c,0x80);
    id = *p++;
    while (id != -1) {
      f_06060394(id,&xy[0],&xy[1]);
      x = (xy[0] * 0x20 + 0x10) * 0x10000;
      z = (xy[1] * 0x20 + 0x10) * 0x10000;
      x022_camera_move(x,-1,z,1);
      x022_wait(0x14);
      x022_actor_set_pos(id,x,z);
      x022_actor_run_script(id,0x6060788);
      s1st_sound_cmd(0x226);
      x022_wait(0x14);
      id = *p++;
    }
    x002_cutscene_end();
    ret = 1;
    x002_flag_set(0x281);
  }
  else if (param_1 > 2) {
    if (param_1 == 3) {
      id = *p++;
      if (id != -1) {
        do {
          f_06060394(id,&xy[0],&xy[1]);
          x = (xy[0] * 0x20 + 0x10) * 0x10000;
          z = (xy[1] * 0x20 + 0x10) * 0x10000;
          x002_cutscene_begin();
          x022_camera_move(x,-1,z,1);
          x022_wait(0x14);
          x022_actor_set_pos(id,x,z);
          x022_actor_run_script(id,0x6060788);
          s1st_sound_cmd(0x226);
          x022_wait(0x14);
          x002_cutscene_end();
          id = *p++;
        } while (id != -1);
      }
      ret = 1;
    }
  }
  else if (param_1 == 1) {
    x002_cutscene_begin();
    id = *p++;
    if (id != -1) {
      do {
        s32 a;
        f_06060394(id,&xy[0],&xy[1]);
        x = (xy[0] * 0x20 + 0x10) * 0x10000;
        z = (xy[1] * 0x20 + 0x10) * 0x10000;
        x022_camera_move(x,-1,z,1);
        x022_wait(0x14);
        x022_actor_set_pos(id,x,z);
        a = x022_actor_get(id);
        *(u32 *)(a + 0x40) = *(u32 *)(a + 0x10);
        x022_actor_run_script(id,0x6060788);
        s1st_sound_cmd(0x226);
        x022_wait(0x14);
        id = *p++;
      } while (id != -1);
    }
    ((volatile u32 *)0x06023AF0)[5] = 0x98b;
    x022_say(0x3c,0x80);
    x022_wait(10);
    x022_say(1,0x80);
    x022_wait(10);
    x022_say(0,0x80);
    x022_wait(10);
    x022_say(0x3c,0x80);
    x022_wait(10);
    x022_say(1,0x80);
    x022_wait(10);
    x022_say(0x3c,0x80);
    x022_wait(10);
    x002_cutscene_end();
    ret = 1;
    x002_flag_set(0x280);
  }
  return ret;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605EEBC) void sc_card_stile_draw(void)
{
    s1st_05544(0x06061ED8, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605EEE4) void sc_card_end_draw(void)
{
    s1st_05544(0x06061EF8, MEM32(0x06023A18) + 0xA0000);
}

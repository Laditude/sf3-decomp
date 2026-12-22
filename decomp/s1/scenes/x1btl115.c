/* X1BTL115.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "split.h"         /* (BANK_SYNC) the Synchronology's split battles: split_arm */
#include "sync_fall.h"     /* (BANK_SYNC) the waterfall's retry: sync_fall_retry */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_print_str ((s32 (*)())FN1ST(0x0600D298))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_060612C8 ((s32 (*)())FN(0x060612C8))
void f_0605E258(int param_1,int param_2,int param_3,int param_4);
undefined4 f_0605E2A0(void);
int f_0605E3F8(int param_1);
void f_0605E454(void);
undefined1 f_0605F2BC(short param_1);
undefined4 f_0605F450(short param_1);
undefined4 f_0605F560(short param_1,int param_2,int param_3,undefined2 *param_4,int param_5);

ORIG(0x0605E258) void f_0605E258(int param_1,int param_2,int param_3,int param_4)
{
  int in_pr;
  
  x012_e36(param_1,2);
  x012_AI(param_1,param_2 << 0x10,param_3 << 0x10,param_4);
  x012_unit_slot_flags(param_1);
  x012_e36(param_1,1);
  return;
}

ORIG(0x0605E2A0) undefined4 f_0605E2A0(void)
{
  int iVar1;

  iVar1 = x002_flag_test(0x582);
  if (iVar1 == 0) {
    f_0605E454();
  }
  return 0;
}

/* slot 10, the battle lost (X007 at a result 2; the original's does nothing). (BANK_SYNC, 27 Nov 2026: the waterfall's
 * retry, sync_fall.h) battle B15 lost after it came back from its record: the whole waterfall again from the first switch
 * (the user, round 45 "b)"), Medion's force (2) healed; S1 then goes its own way back to the battle (its defeat exit,
 * Vagabond 98.6). (28 Nov 2026) Lost after battle B10 was won first (the end E1's bit, SYNC_FALL_WON): B10 stays won, B15
 * alone again, whole (round 48 WF4). (22 Dec 2026, wfp1: the owner's new order) B15 comes back from its record at switch
 * W4 (SYNC_FALL_BOTH); lost before its ambush (W3 not done) it is the game's own defeat, W1 and W2 staying done (WO5r "A)").
 * (22 Dec 2026, wfp3: WO3 "B)") lost while both battles are on: both start again from the alternation's start (sync_fall.h
 * sync_fall_retry: the restart copy into the home, B10 from its start, the restart's mark for slot 16); S1 goes its own way
 * back to the battle (Vagabond, the defeat exit), the game's own defeat for the fallen side (WX4 pending) */
ORIG(0x0605E344) undefined4 f_0605E344(void)
{
  if (bank_done(SYNC_FALL_BOTH)) sync_fall_retry(2);
  return 0;
}

ORIG(0x0605E3F8) int f_0605E3F8(int param_1)
{
  int iVar1;
  short sVar2;
  undefined4 uVar3;
  undefined1 uVar4;
  
  if ((param_1 < 0x3c) && (iVar1 = x002_get_unit_record(param_1), *(char *)(iVar1 + 0x97) == '\0'))
  {
    if (*(char *)(iVar1 + 0x51) == '\x05') {
      uVar4 = *(undefined1 *)(iVar1 + 0x7e);
      uVar3 = 0;
    }
    else {
      uVar4 = *(undefined1 *)(iVar1 + 0x7e);
      uVar3 = 2;
    }
    sVar2 = f_060612C8(uVar3,*(undefined1 *)(iVar1 + 0x7c),uVar4);
    return (int)sVar2;
  }
  return 0;
}

ORIG(0x0605E454) void f_0605E454(void)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  int a1;
  undefined2 *a3;
  int a3_00;
  int unaff_r14;
  int in_pr;
  
  x007_map_reset();
  dVar3 = 0x2d0000;
  x012_range_from_cost(0x60615f0,0x2d0000);
  dVar2 = 0x60615fc;
  x022_cutscene_start(0x060615FC);
  (*(volatile u32 *)0x06023B04) = 0x985;
  iVar1 = x012_occ_build(dVar2,dVar3);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  dVar3 = 0x3700000;
  dVar2 = dVar3;
  x012_ai_return_home_ex(0x3d00000,0xc00000,0x3700000,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3);
  x012_ai_follow_order(0x10000,0x10000,dVar2,(int)a3);
  a3_00 = 1;
  a1 = 0;
  x012_ai_return_home_ex(0x3d00000,0,0x3700000,1);
  x012_occ_clear();
  iVar1 = 0xa0;
  x012_cost_fill(0xa0,a1,dVar3,a3_00);
  x012_unit_move_range(iVar1,a1,dVar3);
  iVar1 = 1;
  x012_ai_strategy_magic(0,1,dVar3,a3_00);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  x012_occ_clear();
  x012_cost_fill(0x3c,iVar1,dVar3,a3_00);
  x012_unit_has_held_triggers(1, 0x2);
  x012_e19(1,0x80,dVar3,a3_00);
  x012_e36(0,3);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(0x1e,iVar1,dVar3,a3_00);
  iVar1 = 0;
  x012_unit_slot_param(1,0x0);
  x012_cost_fill(0xf,iVar1,dVar3,a3_00);
  iVar1 = 0x4000;
  x012_unit_slot_param(1,0x4000);
  x012_cost_fill(0x1e,iVar1,dVar3,a3_00);
  x012_unit_set_trigger_mask(1,0);
  x012_e19(1,0x80,dVar3,a3_00);
  iVar1 = 2;
  x012_unit_has_held_triggers(0, 0x2);
  x012_cost_fill(0x1e,iVar1,dVar3,a3_00);
  x012_unit_set_trigger_mask(0,0x3d);
  x012_e19(0,0x80,dVar3,a3_00);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_unit_set_trigger_mask(0x3d,0);
  x012_e19(0x3d,0x80,dVar3,a3_00);
  x012_e19(0x3e,0x80,dVar3,a3_00);
  x012_unit_has_held_triggers(1, 0x1);
  x012_unit_has_held_triggers(0, 0x1);
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_unit_set_trigger_mask(1,0x3e);
  x012_unit_set_trigger_mask(0,0x3e);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(0x3d,0x3e);
  x012_cost_fill(0x1e,iVar1,dVar3,a3_00);
  iVar1 = 1;
  x012_ai_strategy_magic(0x3e,1,dVar3,a3_00);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  x012_occ_clear();
  x012_cost_fill(0x5a,iVar1,dVar3,a3_00);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_e19(0x3e,0x80,dVar3,a3_00);
  x012_e19(1,0x80,dVar3,a3_00);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_e19(0x3e,0x80,dVar3,a3_00);
  x012_e19(0,0x80,dVar3,a3_00);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_e19(0x3e,0x80,dVar3,a3_00);
  iVar1 = 0;
  x012_unit_slot_param(0x3e,0x0);
  x012_cost_fill(0xf,iVar1,dVar3,a3_00);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x3e,-0x8000);
  x012_cost_fill(0xf,iVar1,dVar3,a3_00);
  x012_unit_set_trigger_mask(0x3e,0);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_e19(0x3e,0x80,dVar3,a3_00);
  iVar1 = 1;
  x012_ai_strategy_magic(0,1,dVar3,a3_00);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  x012_occ_clear();
  x012_cost_fill(0x5a,iVar1,dVar3,a3_00);
  x012_unit_set_trigger_mask(1,0);
  x012_e19(1,0x80,dVar3,a3_00);
  x012_unit_set_trigger_mask(0,0x3d);
  x012_e19(0,0x80,dVar3,a3_00);
  x012_unit_set_trigger_mask(0x3d,0);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_e19(0x3d,0x80,dVar3,a3_00);
  iVar1 = 0x270;
  ((s32 (*)())f_0605E258)(0x3d,0xb0, 0x270);
  x012_e19(0x3d,0x80,iVar1,a3_00);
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
  return;
}

ORIG(0x0605F2BC) undefined1 f_0605F2BC(short param_1)
{
  u32 pipe_frame[43];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = (int)param_1;
  if (iVar3 < 0x9a) {
    if (iVar3 < 0x94) {
      return 0;
    }
    iVar3 = x002_get_unit_record(iVar3);
    if (*(byte *)(iVar3 + 0x98) < 0x80) {
      return 0;
    }
    ((short *)((u8 *)pipe_frame + 0x90))[0] = 0;
    iVar3 = x012_AI(1,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x90)),0,0);
    if ((short)iVar3 == 1) {
      bVar1 = false;
      iVar3 = 0;
      if (0 < ((short *)((u8 *)pipe_frame + 0x90))[0]) {
        do {
          iVar2 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar3]);
          if (*(char *)(iVar2 + 0x51) == '\x05') {
            iVar2 = x002_flag_test(0x11e);
            bVar1 = true;
            if (iVar2 != 0) {
              iVar2 = s1st_text_cell_addr(10,10);
              s1st_print_str(0x605f2b4,iVar2);
              s1st_wait_frames(10);
            }
          }
          iVar3 = (int)(short)((short)iVar3 + 1);
        } while (iVar3 < ((short *)((u8 *)pipe_frame + 0x90))[0]);
      }
      if (bVar1) {
        return 1;
      }
    }
    ((short *)((u8 *)pipe_frame + 0x90))[0] = 0;
    iVar3 = x012_AI(3,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x90)),0,0);
    if ((short)iVar3 == 1) {
      bVar1 = false;
      iVar3 = 0;
      if (0 < ((short *)((u8 *)pipe_frame + 0x90))[0]) {
        do {
          iVar2 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar3]);
          if (*(char *)(iVar2 + 0x51) != '\x05') {
            iVar2 = x002_flag_test(0x11e);
            if (iVar2 != 0) {
              iVar2 = s1st_text_cell_addr(10,0xb);
              s1st_print_str(0x605f2b8,iVar2);
              s1st_wait_frames(10);
            }
            bVar1 = true;
          }
          iVar3 = (int)(short)((short)iVar3 + 1);
        } while (iVar3 < ((short *)((u8 *)pipe_frame + 0x90))[0]);
      }
      if (!bVar1) {
        return 0;
      }
      return 1;
    }
  }
  return 0;
}

ORIG(0x0605F450) undefined4 f_0605F450(short param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int a0;
  
  a0 = (int)param_1;
  uVar2 = x012_e41(a0);
  uVar3 = 0;
  if ((uVar2 & 6) == 0) {
    ((short *)((u8 *)pipe_frame + 0x90))[0] = 0;
    iVar4 = x012_AI(5,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x90)),0,0);
    if ((short)iVar4 == 1) {
      bVar1 = false;
      iVar4 = 0;
      if (0 < ((short *)((u8 *)pipe_frame + 0x90))[0]) {
        do {
          iVar5 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar4]);
          if (*(char *)(iVar5 + 0x51) == '\x05') {
            bVar1 = true;
          }
          iVar4 = (int)(short)((short)iVar4 + 1);
        } while (iVar4 < ((short *)((u8 *)pipe_frame + 0x90))[0]);
      }
      if (!bVar1) {
        return 1;
      }
      ((short *)((u8 *)pipe_frame + 0x90))[0] = 0;
      iVar4 = x012_AI(3,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x90)),0,0);
      if ((short)iVar4 == 1) {
        bVar1 = false;
        iVar4 = 0;
        if (0 < ((short *)((u8 *)pipe_frame + 0x90))[0]) {
          do {
            iVar5 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar4]);
            if (*(char *)(iVar5 + 0x51) == '\x05') {
              bVar1 = true;
            }
            iVar4 = (int)(short)((short)iVar4 + 1);
          } while (iVar4 < ((short *)((u8 *)pipe_frame + 0x90))[0]);
        }
        if (!bVar1) {
          uVar2 = x012_e41(a0);
          x012_unit_set_trigger_mask(a0,uVar2 & 6);
          return 0;
        }
      }
    }
    uVar3 = 1;
  }
  return uVar3;
}

ORIG(0x0605F560) undefined4 f_0605F560(short param_1,int param_2,int param_3,undefined2 *param_4,int param_5)
{
  u32 pipe_frame[82];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int a0;
  
  a0 = (int)param_1;
  iVar1 = x002_get_unit_record(9);
  uVar2 = 0;
  if (0 < *(short *)(iVar1 + 0x82)) {
    x012_unit_move_range(a0,param_2,param_3);
    iVar1 = x012_list_targets_for(a0,-1,-1,param_2,param_3,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((undefined1 *)((u8 *)pipe_frame + 0x90)));
    iVar1 = (int)(short)iVar1;
    if ((0 < iVar1) && (iVar3 = 0, 0 < iVar1)) {
      do {
        if (((short *)((u8 *)pipe_frame + 0x0))[iVar3] == 9) {
          *param_4 = 0;
          param_4[4] = 9;
          param_4[5] = 0xffff;
          param_4[3] = 1;
          x012_ai_move_to_attack(a0,param_2,param_3,(int)param_4,param_5);
          return 1;
        }
        iVar3 = (int)(short)((short)iVar3 + 1);
      } while (iVar3 < iVar1);
    }
    {
      /* 9 Nov 2026: the four record reads are the cart call's stack arguments (it takes eleven); the C passed four */
      int a126 = *(u8 *)(x002_get_unit_record(a0) + 0x7e);
      int a124 = *(u8 *)(x002_get_unit_record(a0) + 0x7c);
      int n126 = *(u8 *)(x002_get_unit_record(9) + 0x7e);
      int n124 = *(u8 *)(x002_get_unit_record(9) + 0x7c);
      (*(code *)0x2718480)(a0,param_2,param_3,param_4,param_5,n124,n126,a124,a126,2,1);
    }
    uVar2 = 1;
  }
  return uVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_sound_pump ((s32 (*)())FN1ST(0x0601293C))
#define x007_unit_obj_replace ((s32 (*)())0x06054638)
#define FUN_0607045c ((s32 (*)())0x0607045C)
#define FUN_06070480 ((s32 (*)())0x06070480)
undefined4 f_0605E3B4(int param_1);
void f_0605E7D4(void);
void f_0605ED78(void);
undefined4 f_0605E2C8(int param_1);
undefined4 f_0605E3B0(void);

ORIG(0x0605E3B4) undefined4 f_0605E3B4(int param_1)
{
  int iVar1;
  undefined4 uVar2;
  
  if (param_1 == 1) {
    iVar1 = x002_flag_test(0x280);
    uVar2 = 0;
    if (iVar1 == 0) {
      f_0605E7D4();
      x002_flag_set(0x280);
      uVar2 = 1;
      /* (BANK_SYNC, wfp1) the ambush cut after Edmund's 0x872 (W3): the arrived units appear at their cells (X007's spawn,
       * the screen black) instead of walking there, and the battle ends (61) and waits in its record; their walk comes
       * after the tail, at the resume (f_0605E2C8) */
      if (bank_cut_due(SYNC_CUT_S1_EDMUND)) uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* Leaders Speak (OPT_LEADERS_SPEAK; the user, 26 Nov 2026, round 39 "a)": "Synbios says Scenario 2's line that matches
 * your answer"): Garzel's "Put down your weapons ... and hand over Benetram!" (0x9A3) asks the Yes/No (x022_ask_yes_no:
 * 0 Yes, sets flag 0x42A; 1 No, clears it), then Synbios's silent line 0x9A4 (the disc's 0x86F). S2's X1EV210 shows
 * X5B210EV 0x8F6 with flag 0x42A, 0x8F8 without. The build step (tools/text/leaders_speak.py, data/text/leaders_speak.csv)
 * puts S2's Yes line at 0x9A4 and appends its No line to the bank at LS_NO_MSG (the bank's next id), which a No shows */
#define LS_NO_MSG 0x9ee
/* (BANK_SYNC, the Synchronology, 22 Dec 2026, wfp1: the owner's new order, the spec's step 8) the ambush's tail, from
 * Dantares's 0x873 "The gods! We've been flanked!" (C 0x9A8) to Benetram's 0x881 (C 0x9B6): Medion's arrival from S1's
 * side, Edmund's men 0x94-0x98 walking in (their scripts place them), the arrival's music (0x17), the places written back
 * (X022 export 96), sound 0xF0, the scene music, the cutscene's end. In the ambush (f_0605E7D4) as the original has it;
 * in the Synchronology's build its own function (slot 6's, f_0605E2C8), played there too at battle B15's resume after
 * switch W4 */
static inline __attribute__((always_inline)) void ambush_tail(void)
{
  int iVar2;
  dword dVar3;
  int iVar4;
  int a3;
  dword dVar5;
  int a1 = 0x80;
  int iVar6;

  x012_e19(1,0x80);
  x012_unit_has_held_triggers(0, 0x2);
  x012_unit_slot_param(0, -0x8000);
  dVar3 = 0xb00000;
  iVar6 = 1;
  iVar2 = -1;
  x012_ai_return_home_ex(0x1500000,-1,0xb00000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  x012_occ_clear();
  x012_cost_fill(0x3c);
  x012_e19(0x80,0x80);
  x012_e19(0x99,0x80);
  dVar5 = 0x20000;
  x012_unit_path_to_partial(0x94,0x40000,0x20000);
  x012_unit_path_to_partial(0x95,0x40000,0x20000);
  x012_unit_path_to_partial(0x96,0x40000,0x20000);
  x012_unit_path_to_partial(0x97,0x40000,0x20000);
  x012_unit_path_to_partial(0x98,0x40000,0x20000);
  dVar3 = 0x6061488;
  x012_path_dirs(0x94,0x6061488);
  x012_cost_fill(0xf);
  dVar3 = 0x60614cc;
  x012_path_dirs(0x95,0x60614cc);
  x012_cost_fill(0xf);
  dVar3 = 0x60614f4;
  x012_path_dirs(0x96,0x60614f4);
  x012_cost_fill(0xf);
  dVar3 = 0x606151c;
  x012_path_dirs(0x97,0x606151c);
  x012_cost_fill(0xf);
  dVar3 = 0x6061544;
  x012_path_dirs(0x98,0x6061544);
  x012_ai_return_home(0x98);
  x012_unit_slot_param(0x94, 0x2000);
  x012_unit_slot_param(0x95,0x2000);
  x012_unit_slot_param(0x96,0x2000);
  x012_unit_slot_param(0x97,0x2000);
  x012_unit_slot_param(0x98,0x2000);
  x012_e19(0x80,0x80);
  dVar3 = 0x2600000;
  a3 = 1;
  iVar2 = -1;
  x012_ai_return_home_ex(0x4700000,-1,0x2600000,1);
  x012_occ_clear();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  x012_occ_clear();
  x012_cost_fill(0x3c);
  x012_monster(0x80,0x99);
  x012_e19(0x99,0x80);
  s1st_sound_cmd(0x17);
  s1st_sound_pump();
  s1st_load_wait();
  x012_e19(0x814,0x80);
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_unit_set_trigger_mask(0x99,0x98);
  x012_unit_set_trigger_mask(0x80,0x98);
  x012_e19(0x80,0x80);
  x012_e19(0x814,0x80);
  x012_unit_has_held_triggers(0x99, 0x2);
  x012_e19(0x8c7,0x80);
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_e19(0x80,0x80);
  iVar2 = a1;
  x012_e19(0x815,0x80);
  iVar2 = x012_unit_path_to(0x80);
  iVar4 = 0x290;
  iVar6 = 0x470;
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  ((s32 (*)())f_0605E258)(0x80, 0x470, 0x290);
  x012_cost_fill(1);
  iVar2 = x012_unit_path_to(0x80);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_unit_has_held_triggers(0x80, 0x2);
  iVar2 = a1;
  x012_e19(0x80,0x80);
  iVar2 = x012_unit_path_to(0x99);
  iVar4 = 0x230;
  iVar6 = 0x4b0;
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  ((s32 (*)())f_0605E258)(0x99, 0x4b0, 0x230);
  x012_cost_fill(1);
  iVar2 = x012_unit_path_to(0x99);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_unit_has_held_triggers(0x99, 0x2);
  x012_e19(0x99,0x80);
  x012_e19(0x814,0x80);
  x012_e19(0x3c,0x80);
  FUN_06070480(0x80);
  FUN_06070480(0x99);
  FUN_06070480(0x94);
  FUN_06070480(0x95);
  FUN_06070480(0x96);
  FUN_06070480(0x97);
  FUN_06070480(0x98);
  s1st_sound_cmd(0xf0);
  x012_cost_fill(0x1e);
  x002_play_scene_music();
  x002_cutscene_end();
}

ORIG(0x0605E7D4) void f_0605E7D4(void)
{
  code *pcVar1;
  int iVar2;
  dword dVar3;

  int iVar4;
  int a3;
  dword dVar5;
  int a1;



  int iVar6;

  
  x002_cutscene_begin();
  dVar3 = 0x2900000;
  iVar6 = 0x80;
  x012_ai_strategy_item(0x80,0x4900000,0x2900000);
  x012_unit_slot_param(0x80, -0x4000);
  (*(volatile u32 *)0x06023B04) = 0x994;
  x012_e19(0x80,0x80);
  iVar2 = 1;
  x012_ai_strategy_magic(0x80,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  x012_occ_clear();
  x012_cost_fill(0x5a);
  x012_e19(0x3c,0x80);
  x012_e19(0x99,0x80);
  s1st_sound_cmd(0xf0);
  x012_e19(1,0x80);
  s1st_sound_cmd(0x13);
  dVar5 = 0x20000;
  dVar3 = 0x40000;
  x012_unit_path_to_partial(0x80,0x40000,0x20000);
  x012_unit_path_to_partial(0x99,0x40000,0x20000);
  iVar2 = x012_unit_path_to(0x99);
  *(dword *)(iVar2 + 0x10) = 0xffe00000;
  dVar5 = 0x2300000;
  dVar3 = 0x5300000;
  x012_ai_strategy_item(0x99,0x5300000,0x2300000);
  x012_cost_fill(1);
  x012_e36(0x99,2);
  x012_AI(0x99,0x4b00000,0x2300000);
  x012_unit_slot_flags(0x99);
  x012_e36(0x99,1);
  dVar3 = 0x2600000;
  iVar4 = 1;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  x012_ai_return_home_ex(0x4700000,-1,0x2600000,1);
  x012_occ_clear();
  x012_unit_has_held_triggers(0x99, 0x2);
  x012_e19(0x99,0x80);
  x012_unit_has_held_triggers(0x99, 0x2);
  x012_e19(0x99,0x80);
  x012_e19(1,0x80);
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_e19(0x80,0x80);
  x012_cost_fill(0x2d);
  x012_e19(0,0x80);
  x012_unit_has_held_triggers(0x99, 0x2);
  x012_e19(0x99,0x80);
  x012_unit_has_held_triggers(0x99, 0x2);
  x012_e19(0x99,0x80);
  x012_e19(0x3c,0x80);
  x012_unit_has_held_triggers(0x99, 0x2);
  iVar2 = 0x230;
  ((s32 (*)())f_0605E258)(0x99,0x490, 0x230);
  x012_e19(0x99,0x80);
  x012_unit_has_held_triggers(0x99, 0x2);
  x012_e19(0x99,0x80);
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_e19(0x80,0x80);
  iVar4 = 1;
  x012_ai_return_home_ex(0x4700000,-1,0x2600000,1);
  iVar6 = 0x290;
  ((s32 (*)())f_0605E258)(0x80,0x470, 0x290);
  x012_list_spell_targets(0x80,0x80);
  iVar2 = 1;
  x012_ai_strategy_magic(0,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  x012_occ_clear();
  x012_cost_fill(0x3c);
  iVar2 = FUN_0607045c(0,0);
  if (iVar2 == 0) {
    x012_e19(0,0x80);
    (*(volatile u32 *)0x06023B04) = 0x9a5;
    x012_e19(0x80,0x80);
    pcVar1 = (code *)0x602a09c;
  }
  else {
    if (OPT(LEADERS_SPEAK)) (*(volatile u32 *)0x06023B04) = LS_NO_MSG;   /* Leaders Speak: S2's No line */
    x012_e19(0,0x80);
    (*(volatile u32 *)0x06023B04) = 0x9a6;
    x012_e19(0x80,0x80);
    pcVar1 = (code *)0x602a0a8;
  }
  (*pcVar1)(0x42a);
  (*(volatile u32 *)0x06023B04) = 0x9a7;
  a1 = 0x80;
  x012_e19(0x99,0x80);
  /* (BANK_SYNC, 22 Dec 2026, wfp1: the owner's new order, W3: the spec's step 4; answers_123.md) Synbios's side stops after
   * Edmund's 0x872 "If you won't listen to reason, you leave me no choice. To arms, my men! Advance on the enemy!" (C
   * 0x9A7), before Dantares's 0x873: a fade to black, Garzel's and Edmund's places written back (X022 export 96: the rest
   * of the scene's write-backs are the tail's), the record armed (X007 ends the battle after slot 17, 61, and keeps it),
   * the mark (the tail due at the resume, f_0605E2C8; S2's part A knows its second visit by it) and the move (S1 comes
   * back to this battle, BANK_TR_HOLD 20.1). Nothing runs unseen: the tail waits for switch W4 */
#if BANK_SYNC
  if (bank_cut_out(SYNC_CUT_S1_EDMUND)) {
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    FUN_06070480(0x80);
    FUN_06070480(0x99);
    split_arm();
    bank_cut_move(255, 1);
    /* (22 Dec 2026, wfp5: T8, docs/SYNC_BATTLES.md "Phase 5") only the cutscene module's own end (X022, the module at
     * 0x06070000: its export 2, which X002's export 69 calls first): X002's export 69 would then read X012 back over it
     * (24 sectors, about 27 frames of black), which nothing runs before the battle ends here (61), and the switch's scene
     * load reads a module set over that place again (X002: the bank changed; S2's field scene: X022 there). The arrived
     * units' spawn and X007's end of the battle call no X012 function */
    ((void (*)(void))0x06070018)();
    return;
  }
  f_0605E2C8(-1);                                  /* the tail (its own function in the Synchronology's build) */
#else
  ambush_tail();
#endif
  return;
}

/* slot 6, before a unit's turn (X007: on a fresh start, or once under flag 0x147; the original's does nothing). (BANK_SYNC,
 * 22 Dec 2026, wfp1: the owner's new order, the spec's step 8) the ambush's tail (ambush_tail): param_1 -1 from the ambush
 * itself; at battle B15's resume after switch W4 (the mark of SYNC_CUT_S1_EDMUND, taken here; flag 0x147 from slot 16),
 * before the turn of the unit that was waiting when the reinforcements arrived: a cutscene with the camera and the music as
 * the ambush left them at its cut (its last camera move and turn; song 0x13, which played from Dantares's first line),
 * the tail, then the arrived units 0x94-0x99 walk to their cells as X007 walks them after slot 17 (x007_units_walk_home:
 * X005 script 0x0605D6B0, X007's data, and the move to the cell's centre, each waited for) */
#if BANK_SYNC
#define X007_WALK_HOME_SCRIPT 0x0605D6B0
#define x007_unit_obj ((s32 (*)())0x0605450C)      /* X007 export 1 */
#endif
ORIG(0x0605E2C8) undefined4 f_0605E2C8(int param_1)
{
#if BANK_SYNC
  int i;
  int o;
  u8 *r;
  if (param_1 >= 0) {
    if (!bank_cut_in(SYNC_CUT_S1_EDMUND)) return 0;
    x002_cutscene_begin();
    x012_ai_return_home_ex(0x4700000,-1,0x2600000,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
    x012_occ_clear();
    s1st_sound_cmd(0xf0);
    s1st_sound_cmd(0x13);
    (*(volatile u32 *)0x06023B04) = 0x9a8;
  }
  ambush_tail();
  if (param_1 >= 0) {
    for (i = 0x94; i <= 0x99; i++) {
      o = x007_unit_obj(i);
      if (!o) continue;
      r = (u8 *)x002_get_unit_record(i);
      x005_obj_set_script(o, X007_WALK_HOME_SCRIPT);
      x005_obj_move_to(o, r[0x7C] * 0x200000 + 0x100000, 0, r[0x7E] * 0x200000 + 0x100000);
    }
    for (i = 0x94; i <= 0x99; i++) {
      o = x007_unit_obj(i);
      if (o) x005_obj_wait_move(o);
    }
    sync_rst_take();              /* (wfp3: WO3 B) the restart copy: B15 as it stands right after the ambush's tail */
  }
#endif
  return 0;
}

/* slot 16, the map set up again (X007's x007_map_return and export 17, after the units' objects; the original's does
 * nothing). (BANK_SYNC, wfp1) at battle B15's resume after W4 (its record applied: flag 0x109; the tail due): Edmund's men
 * 0x94-0x98 out of sight as X007 had them when the reinforcements arrived (x007_units_hidden: x, z and the move target's
 * 0x80000000; the tail's scripts place them), and flag 0x147, so slot 6 runs before the waiting unit's turn */
ORIG(0x0605E3B0) undefined4 f_0605E3B0(void)
{
#if BANK_SYNC
  int i;
  int o;
  sync_old_s1(x002_flag_test(0x280));   /* (wfp3: WO9 A) a save of the old orders: its done bits read in this order
                                         * (sync_fall.h; 0x280: the ambush played) */
  if (bank_cut_in(SYNC_FALL_RETRY))
    sync_restart_forces();        /* (wfp3: WO3 B) the restart's set-up (from the copy, or fresh): both forces healed */
  if (bank_cut_due(SYNC_CUT_S1_EDMUND) && x002_flag_test(0x109)) {
    for (i = 0x94; i <= 0x98; i++) {
      o = x007_unit_obj(i);
      if (!o) continue;
      *(u32 *)(o + 12) = 0x80000000;
      *(u32 *)(o + 20) = 0x80000000;
      *(u32 *)(o + 60) = 0x80000000;
      *(u32 *)(o + 68) = 0x80000000;
    }
    x002_flag_set(0x147);
  }
#endif
  return 0;
}

ORIG(0x0605ED78) void f_0605ED78(void)
{
  int iVar1;
  dword dVar2;
  int iVar3;

  dword dVar4;
  int a1;
  int iVar5;
  dword a2;

  int a1_00;

  
  x002_cutscene_begin();
  a1 = 0x80;
  x012_ai_strategy_item(0x80,0x4900000,0x2900000);
  dVar2 = 0x2300000;
  iVar5 = 0x99;
  x012_ai_strategy_item(0x99,0x4b00000,0x2300000);
  x012_unit_slot_param(0x80, -0x4000);
  x012_unit_slot_param(0x99, -0x4000);
  (*(volatile u32 *)0x06023B04) = 0x9b7;
  iVar1 = 1;
  x012_ai_strategy_magic(0x99,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  x012_occ_clear();
  x012_cost_fill(0x3c);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x99, 0x2);
  x012_cost_fill(0xf);
  x012_unit_set_trigger_mask(0x99,0x80);
  x012_e19(0x99,0x80);
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_unit_set_trigger_mask(0x80,0x99);
  x012_e19(0x80,0x80);
  x012_unit_slot_param(0x80, -0x4000);
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_e19(0x80,0x80);
  x012_unit_has_held_triggers(0x99, 0x2);
  x012_e19(0x99,0x80);
  s1st_sound_cmd(0x16);
  s1st_sound_pump();
  s1st_load_wait();
  dVar4 = 0x20000;
  a2 = 0x40000;
  x012_unit_path_to_partial(0x99,0x40000,0x20000);
  a1_00 = 0x470;
  iVar3 = 0x270;
  ((s32 (*)())f_0605E258)(0x99,0x470, 0x270);
  x012_unit_set_trigger_mask(0x80,0x99);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_cost_fill(0x1e);
  dVar2 = a2;
  x012_unit_path_to_partial(0x80,0x40000,0x20000);
  iVar1 = x012_unit_path_to(0x80);
  iVar3 = 0x2b0;
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  iVar1 = a1_00;
  ((s32 (*)())f_0605E258)(0x80,0x470,0x2b0);
  x012_cost_fill(1);
  iVar1 = x012_unit_path_to(0x80);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x012_unit_set_trigger_mask(0x99,0x80);
  x012_e19(0x80,0x80);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_cost_fill(0xf);
  dVar2 = 0x80000;
  x012_unit_path_to_partial(0x80,0x80000,0x40000);
  iVar1 = a1_00;
  ((s32 (*)())f_0605E258)(0x80,0x470,0x270);
  s1st_sound_cmd(0x218);
  x012_tile_is_free(4);
  x012_unit_path_to_partial(0x99,0x80000,0x40000);
  iVar1 = x012_unit_path_to(0x99);
  iVar3 = 0x200;
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  ((s32 (*)())f_0605E258)(0x99,0x470,0x200);
  x012_cost_fill(1);
  iVar1 = x012_unit_path_to(0x99);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x012_cost_fill(0xf);
  s1st_sound_cmd(0x22e);
  dVar2 = 0x606156c;
  x012_path_dirs(0x99,0x606156c);
  x012_cost_fill(5);
  iVar1 = x012_unit_path_to(0x99);
  x005_obj_set_sprite(iVar1,0x138);
  x012_e36(0x99,1);
  iVar1 = a1;
  x012_unit_set_trigger_mask(0x99,0x80);
  x012_cost_fill(10);
  x012_path_dirs(0x99,0x60613f8);
  s1st_sound_cmd(0xf0);
  x012_e19(0x99,0x80);
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_e19(0x80,0x80);
  x012_e19(0x99,0x80);
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfeaaaaab;
  iVar1 = x012_occ_build();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_cost_fill(0x3c);
  dVar2 = 0x6061594;
  x012_path_dirs(0x99,0x6061594);
  x012_cost_fill(0x14);
  iVar1 = x012_unit_path_to(0x99);
  x005_obj_set_sprite(iVar1,0x12e);
  x012_e36(0x99,3);
  s1st_sound_cmd(0x246);
  x012_ai_follow_order(0x10000,0x10000);
  dVar4 = 0x2100000;
  dVar2 = 0x900000;
  iVar5 = 1;
  x012_ai_return_home_ex(0x4700000,0x900000,0x2100000,1);
  x012_cost_fill(0x96);
  s1st_sound_cmd(0x23e);
  dVar4 = 0x10000000;
  dVar2 = dVar4;
  x012_ai_strategy_item(0x99,0x10000000,0x10000000);
  x007_unit_obj_replace(0x99);
  iVar1 = x002_get_unit_record(0x99);
  *(undefined1 *)(iVar1 + 0x99) = 0;
  iVar1 = x002_get_unit_record(0x99);
  *(undefined1 *)(iVar1 + 0x98) = 0;
  x012_cost_fill(0x3c);
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfd000000;
  x012_cost_fill(0x1e);
  iVar1 = 1;
  x012_ai_strategy_magic(0x80,1);
  x012_occ_clear();
  x012_cost_fill(0x1e);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_cost_fill(0xf);
  x012_unit_slot_param(0x80, -0x4000);
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_e19(0x80,0x80);
  FUN_06070480(0x80);
  FUN_06070480(0x99);
  x002_play_scene_music();
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F6AC ((s32 (*)())FN(0x0605F6AC))
undefined4 f_0605E2D0(int param_1);
undefined4 f_0605E354(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F1A4(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5);

ORIG(0x0605E2D0) undefined4 f_0605E2D0(int param_1)
{
  /* funcdiff: --stub 0605ED78=0,0605F6AC=0 */  /* the two child cutscenes stubbed; their calls are compared, only they do not run */
  int iVar1;
  
  iVar1 = f_0605E3F8(param_1);
  if (iVar1 != 0) {
    x002_flag_set(0x282);
  }
  iVar1 = x002_flag_test(0x281);
  if (((iVar1 == 0) && (iVar1 = x002_flag_test(0x280), iVar1 != 0)) &&
     (iVar1 = x002_flag_test(0x282), iVar1 != 0)) {
    f_0605ED78();
    x002_flag_set(0x281);
  }
  f_0605F6AC();
  return 0;
}

ORIG(0x0605E354) undefined4 f_0605E354(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,060700E4=0 --nargs 060700E4=2 */  /* cutscene begin/end and e19 stubbed so the grid runs to the return */
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9ec;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9ed;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F1A4) undefined4 f_0605F1A4(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)
{
  int iVar5;
  
  iVar5 = (s16)param_1;
  if (iVar5 == 0x84) {
    if ((s16)x012_AI(3,0,0,0,0) == 1) {
      asm volatile("");
      x012_unit_set_ai_mode(iVar5,0);
      return 0;
    }
    if (f_0605F450(iVar5) != 0) {
      return 1;
    }
  }
  else if (iVar5 == 0x85) {
    if ((s16)x012_AI(3,0,0,0,0) == 1) {
      asm volatile("");
      x012_unit_set_ai_mode(iVar5,0);
      return 0;
    }
    if (f_0605F450(iVar5) != 0) {
      return 1;
    }
  }
  else if (iVar5 == 0x83) {
    if ((x012_e41(iVar5) & 1) != 0) {
      return 0;
    }
    if ((s16)x012_AI(6,0,0,0,0) == 1) {
      asm volatile("");
      x012_unit_set_ai_mode(iVar5,0);
      x012_unit_set_trigger_mask(iVar5,x012_e41(iVar5) & 1);
      return 0;
    }
    if (f_0605F450(iVar5) != 0) {
      return 1;
    }
  }
  else {
    return 0;
  }
  return f_0605F560(iVar5,param_2,param_3,param_4,param_5);
}


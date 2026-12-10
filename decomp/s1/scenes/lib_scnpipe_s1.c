/* lib_scnpipe_s1.c: functions two or more of S1's scene files share (the batches' PAIR and LIB lines), drafted from Ghidra's
 * export by tools/decomp/ghidra2c.py and tested by tools/decomp/scene_pipe.py, which appends them here; to be named
 * and read. Each block is written from the file its batch names (s1_<file>_<address>; files are S1's); the in-file addresses it uses
 * are LIBSYMs (s1s_<file>_<address>, or the name a lib file already gives the address). Ghidra's types carry a gh_
 * prefix here (ghidra.h's own names would reach every file compiled after this one). */
#include "scene.h"
#include "map_header.h"   /* MAPHDR_S12: the header offsets the original code names, on the converted maps (wtr1) */
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 5): SPELL_ICON_TAB_ADDR */
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

#pragma GCC diagnostic push
#pragma GCC diagnostic warning "-Wint-conversion"
#pragma GCC diagnostic warning "-Wincompatible-pointer-types"
#ifndef GH_CONCAT44
typedef unsigned char gh_undefined, gh_undefined1, gh_byte;
typedef unsigned short gh_undefined2, gh_word, gh_ushort;
typedef unsigned int gh_undefined4, gh_dword, gh_uint;
typedef unsigned long long gh_undefined8, gh_ulonglong;
typedef long long gh_longlong;
typedef int gh_bool;
typedef s32 gh_code();
#define GH_CONCAT44(hi, lo) (((unsigned long long)(u32)(hi) << 32) | (u32)(lo))
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1AS_OKU ---- */
extern void s1_as_oku_0605E07C(int param_1,int param_2,int param_3,int param_4);
extern void s1_as_oku_0605E0DC(int param_1,int param_2,int param_3,int param_4);
extern void s1_as_oku_0605EB14(void);
/* X1AS_OKU 0x0605E07C: LIB, 4 files */
LIB(X1AS_OKU, 0x0605E07C) void s1_as_oku_0605E07C(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  
  iVar1 = x022_actor_get(param_1);
  if (param_2 == -1) {
    param_2 = *(int *)(iVar1 + 0xc);
  }
  if (param_3 == -1) {
    param_3 = *(int *)(iVar1 + 0x10);
  }
  if (param_4 == -1) {
    param_4 = *(int *)(iVar1 + 0x14);
  }
  *(gh_undefined1 *)(iVar1 + 0x5d) = 0;
  x022_actor_set_pos(param_1,param_2,param_4);
  *(int *)(iVar1 + 0x10) = param_3;
  return;
}

/* X1AS_OKU 0x0605E0DC: LIB, 4 files */
LIB(X1AS_OKU, 0x0605E0DC) void s1_as_oku_0605E0DC(int param_1,int param_2,int param_3,int param_4)
{
  int a0;
  
  a0 = x022_actor_get(param_1);
  if (param_2 == -1) {
    param_2 = *(int *)(a0 + 0xc);
  }
  if (param_3 == -1) {
    param_3 = *(int *)(a0 + 0x10);
  }
  if (param_4 == -1) {
    param_4 = *(int *)(a0 + 0x14);
  }
  *(gh_undefined1 *)(a0 + 0x5d) = 0;
  *(gh_undefined1 *)(a0 + 99) = 0;
  *(gh_undefined4 *)(a0 + 0x28) = 0;
  *(gh_undefined4 *)(a0 + 0x2c) = 0;
  *(gh_undefined4 *)(a0 + 0x30) = 0;
  x005_obj_move_to(a0,param_2,param_3,param_4);
  return;
}

/* X1AS_OKU 0x0605EB14: LIB, 19 files */
LIBSYM(X1AS_OKU, 0x0605F4A0) extern u8 s1s_as_oku_0605F4A0[];
LIBSYM(X1AS_OKU, 0x0605F520) extern u8 s1s_as_oku_0605F520[];
LIBSYM(X1AS_OKU, 0x0605F9B8) extern u8 s1s_as_oku_0605F9B8[];
LIBSYM(X1AS_OKU, 0x06060748) extern u8 s1s_as_oku_06060748[];
LIBSYM(X1AS_OKU, 0x060607F8) extern u8 s1s_as_oku_060607F8[];
LIBSYM(X1AS_OKU, 0x060607FC) extern u8 s1s_as_oku_060607FC[];
LIBSYM(X1AS_OKU, 0x06060800) extern u8 s1s_as_oku_06060800[];
LIB(X1AS_OKU, 0x0605EB14) void s1_as_oku_0605EB14(void)
{
  gh_undefined4 uVar1;
  
  (*(gh_byte *volatile *)((u32)((u32)&s1s_as_oku_06060800))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(gh_byte *volatile *)((u32)((u32)&s1s_as_oku_06060800))) & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_as_oku_060607FC))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_as_oku_060607F8))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_as_oku_060607FC))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_as_oku_060607F8))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_as_oku_0605F4A0))();
  ((s32 (*)())((u32)&s1s_as_oku_0605F520))(((u32)((u32)&s1s_as_oku_06060748)));
  uVar1 = ((s32 (*)())((u32)&s1s_as_oku_0605F9B8))();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ASPI_H ---- */
extern int s1_aspi_h_0605E0E0(void);
extern void s1_aspi_h_0605E820(void);
extern void s1_aspi_h_0605EAA0(short *param_1);
extern int s1_aspi_h_0605EBE8(int param_1,int param_2);
/* X1ASPI_H 0x0605E0E0: LIB, 2 files */
LIB(X1ASPI_H, 0x0605E0E0) int s1_aspi_h_0605E0E0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3e,0);
  (*(volatile u32 *)0x06023B04) = 0x9e6;
  s1st_sound_cmd(0x243);
  x022_say(0x3e,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1ASPI_H 0x0605E820: LIB, 2 files */
LIBSYM(X1ASPI_H, 0x06060368) extern u8 s1s_aspi_h_06060368[];
LIBSYM(X1ASPI_H, 0x06060498) extern u8 s1s_aspi_h_06060498[];
LIB(X1ASPI_H, 0x0605E820) void s1_aspi_h_0605E820(void)
{
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3e,0);
  (*(volatile u32 *)0x06023B04) = 0x9e7;
  x022_say(0x3e,0x80);
  x022_say(-1,0x80);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_wait(0x3c);
  x022_actor_boing(0x3e,2);
  x022_actor_turn_toward(0x3e,0);
  s1st_sound_cmd(0x243);
  x022_say(0x3e,0x80);
  x022_say(-1,0x80);
  x022_wait(0x1e);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x3e,1);
  x022_wait(0x1e);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x3e,1);
  x022_wait(0x1e);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x3e,1);
  x022_wait(0x3c);
  s1st_sound_cmd(0x218);
  x022_actor_walk_to(0x3e,0x3500000,0x4300000);
  x022_actor_hop(0x3e,4);
  x022_actor_set_pos(0x3f,0x3700000,0x4100000);
  x022_actor_hop(0x3f,2);
  x022_wait(5);
  s1st_sound_cmd(0x243);
  x022_wait(5);
  s1st_sound_cmd(0x20f);
  x022_wait(0x32);
  x022_actor_run_script_tgt(0,0x1003f,((u32)((u32)&s1s_aspi_h_06060498)));
  x022_actor_boing(0x3f,2);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x3c00000,0x4000000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(0xf);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_wait(0xf);
  x022_actor_turn_to(0x3f,0);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3f,0);
  x022_wait(0x1e);
  x022_actor_boing(0x3f,2);
  x022_wait(0xf);
  s1st_sound_cmd(0x24d);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x4300000,0x3900000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(2);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x4b00000,0x3900000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(2);
  x022_actor_run_script(0,((u32)((u32)&s1s_aspi_h_06060368)));
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x4b00000,0x3900000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

/* X1ASPI_H 0x0605EAA0: LIB, 10 files */
LIBSYM(X1ASPI_H, 0x0605EA74) extern u8 s1s_aspi_h_0605EA74[];
LIB(X1ASPI_H, 0x0605EAA0) void s1_aspi_h_0605EAA0(short *param_1)
{
  u32 pipe_frame[41];   /* the stack locals at Ghidra's offsets */
  gh_word *pwVar1;
  short *psVar2;
  int iVar3;
  short *psVar4;
  gh_uint a0;
  gh_undefined4 *puVar5;
  int iVar6;
  gh_undefined4 uVar7;
  int iVar8;
  gh_dword a0_00;
  short *psVar9;
  
  psVar9 = ((short *)((u8 *)pipe_frame + 0x0));
  x002_flag_set(0x22e);
  (*(int *)((u8 *)pipe_frame + 0x78)) = bank_s1_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  a0_00 = 0x290000;
  iVar8 = 0;
  pwVar1 = (gh_word *)(param_1 + 1);
  psVar4 = param_1;
  do {
    if (*psVar4 == -1) break;
    *pwVar1 = 0x1103;
    iVar8 = iVar8 + 1;
    pwVar1 = pwVar1 + 0xc;
    psVar4 = psVar4 + 0xc;
  } while (iVar8 < 0x3c);
  iVar8 = 0;
  if (0 < (*(int *)((u8 *)pipe_frame + 0x78))) {
    do {
      a0 = (gh_uint)*psVar9;
      if (a0 != *(gh_byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
        iVar3 = 0;
        psVar2 = param_1 + 1;
        psVar4 = param_1;
        do {
          if ((int)*psVar4 == 0xffffffff) {
            iVar3 = 0x3c;
            break;
          }
          if ((int)*psVar4 == a0) {
            *psVar2 = -1;
            break;
          }
          iVar3 = iVar3 + 1;
          psVar2 = psVar2 + 0xc;
          psVar4 = psVar4 + 0xc;
        } while (iVar3 < 0x3c);
        if (iVar3 < 0x3c) {
          puVar5 = (gh_undefined4 *)(bank_s1_x008_parts + a0 * 0x34);
          iVar3 = x002_promotion_tier(a0);
          iVar6 = puVar5[iVar3 * 4 + 2];
          uVar7 = puVar5[iVar3 * 4 + 1];
          a0_00 = a0_00 - iVar6;
          s1st_debug_print_hex(a0_00,0x20,2);
          bank_s1_file_load_cb(*puVar5,a0_00,uVar7,iVar6,((u32)((u32)&s1s_aspi_h_0605EA74)),a0_00);
        }
      }
      iVar8 = iVar8 + 1;
      psVar9 = psVar9 + 1;
    } while (iVar8 < (*(int *)((u8 *)pipe_frame + 0x78)));
  }
  s1st_load_wait();
  iVar8 = ((s32 (*)())0x06054530)();
  ((s32 (*)())0x06054518)((int)param_1,iVar8);
  return;
}

/* X1ASPI_H 0x0605EBE8: LIB, 3 files */
LIBSYM(X1ASPI_H, 0x0605EBE0) extern u8 s1s_aspi_h_0605EBE0[];
LIB(X1ASPI_H, 0x0605EBE8) int s1_aspi_h_0605EBE8(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s1_file_load_wait(0x15f,0x6078000);
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  iVar1 = 10;
  s1st_debug_print(((u32)((u32)&s1s_aspi_h_0605EBE0)),10,0xf);
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0x9ef);
      break;
    case 2:
      bank_s1_zero(param_2 + 6,0x9ef);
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
  } while( 1 );
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ASPI_C ---- */
extern void s1_aspi_c_0605E0CC(void);
extern void s1_aspi_c_0605E29C(void);
extern void s1_aspi_c_0605E2CC(void);
extern void s1_aspi_c_0605E2FC(void);
extern gh_undefined4 s1_aspi_c_0605E458(void);
extern gh_undefined4 s1_aspi_c_0605E9D4(void);
extern int s1_aspi_c_0605EC7C(void);
extern gh_undefined4 s1_aspi_c_0605ECE8(void);
/* X1ASPI_C 0x0605E0CC: LIB, 3 files */
LIBSYM(X1ASPI_C, 0x0605FD60) extern u8 s1s_aspi_c_0605FD60[];
LIBSYM(X1ASPI_C, 0x0605FDD8) extern u8 s1s_aspi_c_0605FDD8[];
LIBSYM(X1ASPI_C, 0x060603C8) extern u8 s1s_aspi_c_060603C8[];
LIBSYM(X1ASPI_C, 0x060603EC) extern u8 s1s_aspi_c_060603EC[];
LIB(X1ASPI_C, 0x0605E0CC) void s1_aspi_c_0605E0CC(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  ((s32 (*)())((u32)&s1s_aspi_c_0605FD60))(0x2c,((u32)((u32)&s1s_aspi_c_060603EC)));
  ((s32 (*)())((u32)&s1s_aspi_c_0605FD60))(0x2d,((u32)((u32)&s1s_aspi_c_060603C8)));
  ((s32 (*)())((u32)&s1s_aspi_c_0605FDD8))(0x2c);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6a00000,0x5200000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

/* X1ASPI_C 0x0605E29C: LIB, 14 files */
LIB(X1ASPI_C, 0x0605E29C) void s1_aspi_c_0605E29C(void)
{
  bank_s1_file_load(0x15e,0x28c000);
  bank_s1_file_load(0x162,0x6078000);
  return;
}

/* X1ASPI_C 0x0605E2CC: LIB, 14 files */
LIB(X1ASPI_C, 0x0605E2CC) void s1_aspi_c_0605E2CC(void)
{
  bank_s1_file_load(0x161,0x6088000);
  bank_s1_file_load(0x9c,0x2d0000);
  return;
}

/* X1ASPI_C 0x0605E2FC: LIB, 14 files */
LIB(X1ASPI_C, 0x0605E2FC) void s1_aspi_c_0605E2FC(void)
{
  bank_s1_file_load(0x158,0x6088000);
  bank_s1_file_load(0xb3,0x2d0000);
  return;
}

/* X1ASPI_C 0x0605E458: LIB, 14 files */
LIBSYM(X1ASPI_C, 0x0605E190) extern u8 s1s_aspi_c_0605E190[];
LIBSYM(X1ASPI_C, 0x0605E1BC) extern u8 s1s_aspi_c_0605E1BC[];
LIBSYM(X1ASPI_C, 0x0605E244) extern u8 s1s_aspi_c_0605E244[];
LIBSYM(X1ASPI_C, 0x06060E38) extern u8 s1s_aspi_c_06060E38[];
LIBSYM(X1ASPI_C, 0x06060E44) extern u8 s1s_aspi_c_06060E44[];
LIB(X1ASPI_C, 0x0605E458) gh_undefined4 s1_aspi_c_0605E458(void)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  gh_uint a0;
  short *psVar3;
  gh_bool bVar4;
  
  psVar3 = ((short *)((u8 *)pipe_frame + 0x0));
  x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38))) + 1,0x5a,0x14,0x81);
  (*(int *)((u8 *)pipe_frame + 0x80)) = bank_s1_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  (*(int *)((u8 *)pipe_frame + 0x7C)) = 0;
  bVar4 = 0;
  if (0 < (*(int *)((u8 *)pipe_frame + 0x80))) {
    do {
      iVar1 = x002_get_unit_record((int)*psVar3);
      (*(short * *)((u8 *)pipe_frame + 0x84)) = (short *)(iVar1 + 0x82);
      if (*(*(short * *)((u8 *)pipe_frame + 0x84)) == 0) {
        bVar4 = 1;
        iVar2 = 0;
        if (CLS_GT31(CLS_REC((u8 *)iVar1))) {
          iVar2 = 10;
        }
        a0 = ((gh_uint)*(gh_byte *)(iVar1 + 0x13) + iVar2) * 0x14;
        if (9999 < a0) {
          a0 = 9999;
        }
        x003_msg_arg_set((int)*psVar3,1);
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E44))),0x5a,0x14,0x81);
        x003_msg_arg_set((int)*psVar3,1);
        x003_msg_arg_set(a0,5);
        ((s32 (*)())((u32)&s1s_aspi_c_0605E1BC))(0xf0,0x98);
        iVar2 = (*(gh_code *)0x28c030)((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E44))) + 1,100);
        if (iVar2 == 0) {
          x003_windows_close_all();
          if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < (int)a0) {
            iVar1 = (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E44))) + 2;
            goto LAB_0605e620;
          }
          ((s32 (*)())((u32)&s1s_aspi_c_0605E190))(-a0);
          *(*(short * *)((u8 *)pipe_frame + 0x84)) = *(short *)(iVar1 + 0x10);
          *(gh_undefined1 *)(iVar1 + 0x84) = *(gh_undefined1 *)(iVar1 + 0x12);
          *(gh_undefined1 *)(iVar1 + 0xa3) = 0;
          *(gh_undefined1 *)(iVar1 + 0xa6) = 0;
          x002_unit_recalc((int)*psVar3);
          s1st_sound_cmd(0x100);
          s1st_wait_frames(2);
          s1st_jingle_wait();
          ((s32 (*)())((u32)&s1s_aspi_c_0605E1BC))(0xf0,0x98);
          x003_msg_arg_set((int)*psVar3,1);
          x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E44))) + 3,0x5a,0x14,0x81);
        }
        else {
          x003_windows_close_all();
          iVar1 = (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38))) + 3;
LAB_0605e620:
          x003_msg_window(iVar1,0x5a,0x14,0x81);
        }
        ((s32 (*)())((u32)&s1s_aspi_c_0605E244))();
      }
      (*(int *)((u8 *)pipe_frame + 0x7C)) = (*(int *)((u8 *)pipe_frame + 0x7C)) + 1;
      psVar3 = psVar3 + 1;
    } while ((*(int *)((u8 *)pipe_frame + 0x7C)) < (*(int *)((u8 *)pipe_frame + 0x80)));
  }
  if (!bVar4) {
    x003_msg_arg_set((int)((short *)((u8 *)pipe_frame + 0x0))[0],1);
    x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38))) + 2,0x5a,0x14,0x81);
  }
  return 0;
}

/* X1ASPI_C 0x0605E9D4: LIB, 14 files */
LIBSYM(X1ASPI_C, 0x0605E190) extern u8 s1s_aspi_c_0605E190[];
LIBSYM(X1ASPI_C, 0x0605E1BC) extern u8 s1s_aspi_c_0605E1BC[];
LIBSYM(X1ASPI_C, 0x0605E244) extern u8 s1s_aspi_c_0605E244[];
LIBSYM(X1ASPI_C, 0x0605E698) extern u8 s1s_aspi_c_0605E698[];
extern int s1_aspi_c_0605E964(int param_1);
LIBSYM(X1ASPI_C, 0x06060E38) extern u8 s1s_aspi_c_06060E38[];
LIBSYM(X1ASPI_C, 0x06060E40) extern u8 s1s_aspi_c_06060E40[];
LIBSYM(X1ASPI_C, 0x06060E50) extern u8 s1s_aspi_c_06060E50[];
LIB(X1ASPI_C, 0x0605E9D4) gh_undefined4 s1_aspi_c_0605E9D4(void)
{
  u32 pipe_frame[42];   /* the stack locals at Ghidra's offsets */
  gh_bool bVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  short *psVar5;
  int iVar6;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar1 = 0;
  x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38))) + 1,0x5a,0x14,0x81);
  (*(int *)((u8 *)pipe_frame + 0x7C)) = bank_s1_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar6 = 0;
  if (0 < (*(int *)((u8 *)pipe_frame + 0x7C))) {
    do {
      iVar2 = x002_get_unit_record((int)*psVar4);
      if ((*(char *)(iVar2 + 0xa6) != '\0') && (*(short *)(iVar2 + 0x82) != 0)) {
        bVar1 = 1;
        iVar2 = ((s32 (*)())((u32)&s1_aspi_c_0605E964))((int)*psVar4);
        x003_msg_arg_set((int)*psVar4,1);
        x003_msg_arg_set((int)*psVar4,1);
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E50))),0x5a,0x14,0x81);
        x003_msg_arg_set((int)*psVar4,1);
        x003_msg_arg_set(iVar2,5);
        ((s32 (*)())((u32)&s1s_aspi_c_0605E1BC))(0xf0,0x98);
        iVar3 = (*(gh_code *)0x28c030)((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E50))) + 1,100);
        if (iVar3 == 0) {
          x003_windows_close_all();
          if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < iVar2) {
            iVar2 = (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E50))) + 2;
            goto LAB_0605eaee;
          }
          ((s32 (*)())((u32)&s1s_aspi_c_0605E698))((int)*psVar4);
        }
        else {
          x003_windows_close_all();
          iVar2 = (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38))) + 3;
LAB_0605eaee:
          x003_msg_window(iVar2,0x5a,0x14,0x81);
        }
        ((s32 (*)())((u32)&s1s_aspi_c_0605E244))();
      }
      iVar6 = iVar6 + 1;
      psVar4 = psVar4 + 1;
    } while (iVar6 < (*(int *)((u8 *)pipe_frame + 0x7C)));
  }
  iVar6 = 0;
  if (0 < (*(int *)((u8 *)pipe_frame + 0x7C))) {
    do {
      iVar2 = x002_get_unit_record((int)*psVar5);
      if ((*(char *)(iVar2 + 0xa3) != '\0') && (*(short *)(iVar2 + 0x82) != 0)) {
        bVar1 = 1;
        x003_msg_arg_set((int)*psVar5,1);
        x003_msg_arg_set((int)*psVar5,1);
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E40))),0x5a,0x14,0x81);
        ((s32 (*)())((u32)&s1s_aspi_c_0605E1BC))(0xf0,0x98);
        x003_msg_arg_set((int)*psVar5,1);
        x003_msg_arg_set(10,5);
        iVar3 = (*(gh_code *)0x28c030)((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E40))) + 1,100);
        if (iVar3 == 0) {
          x003_windows_close_all();
          if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < 10) {
            iVar2 = (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E40))) + 2;
            goto LAB_0605ebec;
          }
          s1st_sound_cmd(0x101);
          *(char *)(iVar2 + 0xa3) = '\0';
          ((s32 (*)())((u32)&s1s_aspi_c_0605E190))(0xfffffff6);
          ((s32 (*)())((u32)&s1s_aspi_c_0605E1BC))(0xf0,0x98);
          x003_msg_arg_set((int)*psVar5,1);
          s1st_jingle_wait();
          x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E40))) + 3,0x5a,0x14,0x81);
        }
        else {
          x003_windows_close_all();
          iVar2 = (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38))) + 3;
LAB_0605ebec:
          x003_msg_window(iVar2,0x5a,0x14,0x81);
        }
        ((s32 (*)())((u32)&s1s_aspi_c_0605E244))();
      }
      iVar6 = iVar6 + 1;
      psVar5 = psVar5 + 1;
    } while (iVar6 < (*(int *)((u8 *)pipe_frame + 0x7C)));
  }
  if (!bVar1) {
    x003_msg_arg_set((int)((short *)((u8 *)pipe_frame + 0x0))[0],1);
    x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38))) + 2,0x5a,0x14,0x81);
  }
  return 0;
}

/* X1ASPI_C 0x0605EC7C: LIB, 14 files */
LIB(X1ASPI_C, 0x0605EC7C) int s1_aspi_c_0605EC7C(void)
{
  short ids[62];
  int iVar1;
  int iVar2;
  short *psVar3;
  int iVar5;
  
  iVar1 = bank_s1_force_list(0,ids);
  iVar5 = 0;
  for (psVar3 = ids; psVar3 < ids + iVar1; psVar3++) {
    iVar2 = x002_get_unit_record((int)*psVar3);
    if ((CLS_LE31(CLS_REC((u8 *)iVar2))) &&
       (iVar2 = x002_get_unit_record((int)*psVar3), 9 < *(gh_byte *)(iVar2 + 0x13))) {
      iVar5 = iVar5 + 1;
    }
  }
  return iVar5;
}

/* X1ASPI_C 0x0605ECE8: LIB, 14 files */
extern void s1_aspi_c_0605F0D8(void);
LIBSYM(X1ASPI_C, 0x06060530) extern u8 s1s_aspi_c_06060530[];
LIBSYM(X1ASPI_C, 0x06060E4C) extern u8 s1s_aspi_c_06060E4C[];
LIB(X1ASPI_C, 0x0605ECE8) gh_undefined4 s1_aspi_c_0605ECE8(void)
{
  u32 pipe_frame[42];   /* the stack locals at Ghidra's offsets */
  gh_bool bVar1;
  int iVar2;
  int a0;
  gh_byte *pbVar3;
  int iVar4;
  
  iVar4 = 0;
  (*(int *)((u8 *)pipe_frame + 0x7C)) = x002_flag_test(0x22e);
  iVar2 = ((s32 (*)())s1_aspi_c_0605EC7C)(((short *)((u8 *)pipe_frame + 0x0)));
  if (iVar2 == 0) {
    x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E4C))),0x5a,0x14,0x81);
    return 0;
  }
  bank_s1_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  x002_flag_set(0x22e);
  (*(gh_code *)0x28c00c)(1);
LAB_0605ed42:
  iVar2 = ((s32 (*)())s1_aspi_c_0605EC7C)(((short *)((u8 *)pipe_frame + 0x0)));
  if (iVar2 == 0) {
LAB_0605eee4:
    (*(gh_code *)0x28c024)(1);
    if ((*(int *)((u8 *)pipe_frame + 0x7C)) != 0) {
      return 0;
    }
    x002_flag_clear(0x22e);
    return 0;
  }
  x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E4C))) + 1,(int)(*(volatile s16 *)((u32)((u32)&s1s_aspi_c_06060530))),0x14,0x81);
  do {
    iVar4 = (*(gh_code *)0x28c018)(6,iVar4,0);
    x003_windows_close_all();
    if (iVar4 == -1) goto LAB_0605eee4;
    (*(gh_code *)0x28c024)(0);
    a0 = (int)((short *)((u8 *)pipe_frame + 0x0))[iVar4];
    iVar2 = x002_get_unit_record(a0);
    pbVar3 = (gh_byte *)(iVar2 + 0x78);
    if (CLS_GT31(CLS_P78(pbVar3))) {
      x003_msg_arg_set(a0,(gh_uint)(CLS_GT31(CLS_P78(pbVar3))));
      iVar2 = (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E4C))) + 2;
    }
    else if (*(gh_byte *)(iVar2 + 0x13) < 10) {
      x003_msg_arg_set(a0,1);
      iVar2 = (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E4C))) + 3;
    }
    else {
      bVar1 = *(short *)(iVar2 + 0x82) == 0;
      if (!bVar1) break;
      x003_msg_arg_set(a0,(gh_uint)bVar1);
      iVar2 = (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E4C))) + 4;
    }
    x003_msg_window(iVar2,0x5a,0x14,0x81);
    bank_s1_x008_tex_free();
  } while( 1 );
  ((s32 (*)())0x06054584)();
  (*(gh_code *)0x28c03c)(iVar4,CLS_PROMO1(CLS_P78(pbVar3)));
  x003_msg_arg_set(a0,1);
  x003_msg_arg_set(CLS_PROMO1(CLS_P78(pbVar3)),3);
  iVar2 = (*(gh_code *)0x28c030)((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E4C))) + 5,0x69);
  if (iVar2 == 0) {
    (*(gh_code *)0x28c024)(1);
    x003_msg_arg_set(a0,1);
    x003_msg_arg_set((gh_uint)CLS_P78(pbVar3),3);
    x003_msg_arg_set(CLS_PROMO1(CLS_P78(pbVar3)),3);
    x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E4C))) + 6,0x5a,0x14,0x81);
    x003_msg_arg_set(a0,1);
    x003_msg_arg_set(CLS_PROMO1(CLS_P78(pbVar3)),3);
    s1st_sound_cmd(0x106);
    x033_set_class(a0,CLS_PROMO1(CLS_P78(pbVar3)));
    if (a0 == 0) {
      ((s32 (*)())((u32)&s1_aspi_c_0605F0D8))();
    }
    s1st_jingle_wait();
    x003_windows_close_all();
    x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E4C))) + 7,0x5a,0x14,0x81);
  }
  (*(gh_code *)0x28c024)(0);
  bank_s1_x008_tex_free();
  goto LAB_0605ed42;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BAKA ---- */
extern int s1_baka_0605E448(void);
extern void s1_baka_0605E99C(int param_1,int param_2);
/* X1BAKA 0x0605E448: LIB, 2 files */
LIBSYM(X1BAKA, 0x0605F728) extern u8 s1s_baka_0605F728[];
LIB(X1BAKA, 0x0605E448) int s1_baka_0605E448(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_baka_0605F728))(0x45,0xa21);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1BAKA 0x0605E99C: LIB, 3 files */
LIBSYM(X1BAKA, 0x0606161C) extern u8 s1s_baka_0606161C[];
LIB(X1BAKA, 0x0605E99C) void s1_baka_0605E99C(int param_1,int param_2)
{
  if ((*(volatile u32 *)((u32)((u32)&s1s_baka_0606161C))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_baka_0606161C))));
    (*(volatile u32 *)((u32)((u32)&s1s_baka_0606161C))) = 0;
  }
  (*(volatile u32 *)((u32)((u32)&s1s_baka_0606161C))) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x993,(*(volatile u32 *)((u32)((u32)&s1s_baka_0606161C))),0,-1);
  x003_print_msg(0x994,(*(volatile u32 *)((u32)((u32)&s1s_baka_0606161C))),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)((u32)((u32)&s1s_baka_0606161C))),8,0xf);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1A_RM02 ---- */
extern int s1_a_rm02_0605E3CC(void);
/* X1A_RM02 0x0605E3CC: LIB, 3 files */
LIBSYM(X1A_RM02, 0x0605F978) extern u8 s1s_a_rm02_0605F978[];
LIB(X1A_RM02, 0x0605E3CC) int s1_a_rm02_0605E3CC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_a_rm02_0605F978))(6,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1A_RM01 ---- */
extern int s1_a_rm01_0605E3B0(void);
extern int s1_a_rm01_0605E3D8(void);
extern int s1_a_rm01_0605E400(void);
extern int s1_a_rm01_0605E428(void);
extern int s1_a_rm01_0605E480(void);
extern int s1_a_rm01_0605E4AC(void);
extern void s1_a_rm01_0605E880(void);
extern gh_undefined4 s1_a_rm01_0605EA60(void);
/* X1A_RM01 0x0605E3B0: LIB, 6 files */
LIBSYM(X1A_RM01, 0x0605FB14) extern u8 s1s_a_rm01_0605FB14[];
LIB(X1A_RM01, 0x0605E3B0) int s1_a_rm01_0605E3B0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_a_rm01_0605FB14))(3,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1A_RM01 0x0605E3D8: LIB, 7 files */
LIBSYM(X1A_RM01, 0x0605FB14) extern u8 s1s_a_rm01_0605FB14[];
LIB(X1A_RM01, 0x0605E3D8) int s1_a_rm01_0605E3D8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_a_rm01_0605FB14))(4,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1A_RM01 0x0605E400: LIB, 3 files */
LIBSYM(X1A_RM01, 0x0605FB14) extern u8 s1s_a_rm01_0605FB14[];
LIB(X1A_RM01, 0x0605E400) int s1_a_rm01_0605E400(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_a_rm01_0605FB14))(5,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1A_RM01 0x0605E428: LIB, 16 files */
LIBSYM(X1A_RM01, 0x0605FF24) extern u8 s1s_a_rm01_0605FF24[];
LIB(X1A_RM01, 0x0605E428) int s1_a_rm01_0605E428(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_a_rm01_0605FF24))(0x7ff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1A_RM01 0x0605E480: LIB, 2 files */
LIBSYM(X1A_RM01, 0x0605FEB8) extern u8 s1s_a_rm01_0605FEB8[];
LIB(X1A_RM01, 0x0605E480) int s1_a_rm01_0605E480(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_a_rm01_0605FEB8))(0x982);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1A_RM01 0x0605E4AC: LIB, 2 files */
LIBSYM(X1A_RM01, 0x0605FEB8) extern u8 s1s_a_rm01_0605FEB8[];
LIB(X1A_RM01, 0x0605E4AC) int s1_a_rm01_0605E4AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_a_rm01_0605FEB8))(0x983);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1A_RM01 0x0605E880: LIB, 2 files */
LIBSYM(X1A_RM01, 0x06060C94) extern u8 s1s_a_rm01_06060C94[];
LIBSYM(X1A_RM01, 0x06060C96) extern u8 s1s_a_rm01_06060C96[];
LIBSYM(X1A_RM01, 0x06060C98) extern u8 s1s_a_rm01_06060C98[];
LIBSYM(X1A_RM01, 0x06060C9A) extern u8 s1s_a_rm01_06060C9A[];
LIBSYM(X1A_RM01, 0x06060C9C) extern u8 s1s_a_rm01_06060C9C[];
LIBSYM(X1A_RM01, 0x06060C9D) extern u8 s1s_a_rm01_06060C9D[];
LIBSYM(X1A_RM01, 0x06060C9E) extern u8 s1s_a_rm01_06060C9E[];
LIBSYM(X1A_RM01, 0x06060CA0) extern u8 s1s_a_rm01_06060CA0[];
LIBSYM(X1A_RM01, 0x06060CA1) extern u8 s1s_a_rm01_06060CA1[];
LIBSYM(X1A_RM01, 0x06060CA2) extern u8 s1s_a_rm01_06060CA2[];
LIB(X1A_RM01, 0x0605E880) void s1_a_rm01_0605E880(void)
{
  short sVar1;
  gh_undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_a_rm01_06060C9C));
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_a_rm01_06060C9C));
    break;
  case 2:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_a_rm01_06060C9D));
    break;
  case 3:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_a_rm01_06060C9E));
    break;
  case 4:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_a_rm01_06060CA0));
    break;
  case 5:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_a_rm01_06060CA1));
    break;
  case 6:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_a_rm01_06060CA2));
    break;
  case 7:
    (*(volatile u8 *)((u32)((u32)&s1s_a_rm01_06060CA2 + 0x2))) = 1;
    (*(volatile u8 *)((u32)((u32)&s1s_a_rm01_06060CA2 + 0x3))) = 1;
    goto LAB_0605e90a;
  default:
    iVar5 = 0;
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_a_rm01_06060C9C));
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e90a;
  }
  *puVar2 = 1;
LAB_0605e90a:
  (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C98))) = 4;
  (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C94))) = 4;
  (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C9A))) = -1;
  (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C96))) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + ((u32)((u32)&s1s_a_rm01_06060C9C)));
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C94)))) {
          (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C94))) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C96))) < iVar7) {
          (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C96))) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C98)))) {
          (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C98))) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C9A))) < iVar5) {
          (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C9A))) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C94))) == 4) {
    (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C98))) = 0;
    (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C94))) = 0;
    (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C9A))) = 0x800;
    (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C96))) = 0x800;
  }
  else {
    (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C94))) = (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C94))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C96))) = ((*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C96))) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C9A)));
    (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C9A))) = (4 - (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C98)))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s1s_a_rm01_06060C98))) = sVar1 * 0x200;
    ((s32 (*)())FN1ST(0x0600CE84))(((u32)((u32)&s1s_a_rm01_06060C9C)));
  }
  return;
}

/* X1A_RM01 0x0605EA60: LIB, 21 files */
LIBSYM(X1A_RM01, 0x0605E814) extern u8 s1s_a_rm01_0605E814[];
LIBSYM(X1A_RM01, 0x0605EA08) extern u8 s1s_a_rm01_0605EA08[];
LIBSYM(X1A_RM01, 0x0605F484) extern u8 s1s_a_rm01_0605F484[];
LIB(X1A_RM01, 0x0605EA60) gh_undefined4 s1_a_rm01_0605EA60(void)
{
  ((s32 (*)())((u32)&s1s_a_rm01_0605E814))();
  s1st_task_add(((u32)((u32)&s1s_a_rm01_0605F484)),0x100);
  s1_a_rm01_0605E880();
  s1st_task_add(((u32)((u32)&s1s_a_rm01_0605EA08)),0x100);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BALCHR ---- */
extern int s1_balchr_0605E084(void);
extern void s1_balchr_0605E33C(int param_1,int param_2);
/* X1BALCHR 0x0605E084: LIB, 2 files */
LIBSYM(X1BALCHR, 0x0605F0C8) extern u8 s1s_balchr_0605F0C8[];
LIB(X1BALCHR, 0x0605E084) int s1_balchr_0605E084(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_balchr_0605F0C8))(0x3d,0xa20);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1BALCHR 0x0605E33C: LIB, 2 files */
LIBSYM(X1BALCHR, 0x0606066C) extern u8 s1s_balchr_0606066C[];
LIB(X1BALCHR, 0x0605E33C) void s1_balchr_0605E33C(int param_1,int param_2)
{
  if ((*(volatile u32 *)((u32)((u32)&s1s_balchr_0606066C))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_balchr_0606066C))));
    (*(volatile u32 *)((u32)((u32)&s1s_balchr_0606066C))) = 0;
  }
  (*(volatile u32 *)((u32)((u32)&s1s_balchr_0606066C))) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x992,(*(volatile u32 *)((u32)((u32)&s1s_balchr_0606066C))),0,-1);
  x003_print_msg(0x993,(*(volatile u32 *)((u32)((u32)&s1s_balchr_0606066C))),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)((u32)((u32)&s1s_balchr_0606066C))),8,0xf);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BAL_1 ---- */
extern void s1_bal_1_0605F488(gh_uint param_1,short param_2,short param_3);
extern int s1_bal_1_0605F774(int param_1);
/* X1BAL_1 0x0605F488: LIB, 5 files */
LIB(X1BAL_1, 0x0605F488) void s1_bal_1_0605F488(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test(a0);
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((int)uVar1,1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9f1,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x9f0,0xa0,0x90,1);
  }
  return;
}

/* X1BAL_1 0x0605F774: LIB, 5 files */
LIBSYM(X1BAL_1, 0x06060138) extern u8 s1s_bal_1_06060138[];
LIB(X1BAL_1, 0x0605F774) int s1_bal_1_0605F774(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s1s_bal_1_06060138))) + 0x9f0;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ASCASL ---- */
extern int s1_ascasl_0605E900(void);
extern gh_undefined4 s1_ascasl_0605F310(int param_1);
extern void s1_ascasl_0605F4D4(void);
extern int s1_ascasl_0605F528(gh_ushort *param_1,gh_ushort *param_2,int param_3,int param_4,int param_5);
extern void s1_ascasl_0605FC00(gh_ushort *param_1,int param_2);
extern void s1_ascasl_0605FE84(int *param_1);
extern void s1_ascasl_06060094(int param_1,int param_2);
extern void s1_ascasl_060602F8(void);
extern void s1_ascasl_06060584(int param_1,gh_dword param_2);
extern void s1_ascasl_06060704(int param_1,gh_undefined4 param_2,short param_3);
extern void s1_ascasl_06060774(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_undefined4 param_5,short param_6);
extern void s1_ascasl_06060828(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5);
/* X1ASCASL 0x0605E900: LIB, 2 files */
LIBSYM(X1ASCASL, 0x06060928) extern u8 s1s_ascasl_06060928[];
LIB(X1ASCASL, 0x0605E900) int s1_ascasl_0605E900(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_ascasl_06060928))(0x9d7);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1ASCASL 0x0605F310: LIB, 132 files */
LIB(X1ASCASL, 0x0605F310) gh_undefined4 s1_ascasl_0605F310(int param_1)
{
  int iVar1;
  int iVar2;
  gh_dword dVar3;
  gh_code *pcVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = *(int *)(param_1 + 0x6c);
  if (iVar2 != 0) {
    iVar1 = *(int *)(iVar2 + 0xc) - *(int *)(param_1 + 0xc);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xffff;
    }
    iVar1 = (int)(short)((gh_uint)iVar1 >> 0x10);
    iVar2 = *(int *)(iVar2 + 0x14) - *(int *)(param_1 + 0x14);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xffff;
    }
    iVar6 = (int)(short)((gh_uint)iVar2 >> 0x10);
    iVar2 = ((s32 (*)())FN1ST(0x0600A6B8))(iVar1 * iVar1 + iVar6 * iVar6);
    if (iVar2 < *(short *)(param_1 + 0x68)) {
      iVar2 = 1;
    }
    else {
      dVar3 = 0x100000;
      pcVar4 = (gh_code *)0x6020e14;
      iVar2 = s1st___sdivsi3(iVar1 * 0x100000,(int)*(short *)(param_1 + 0x68));
      iVar5 = *(int *)(param_1 + 0xc) + iVar2;
      iVar1 = (*pcVar4)(iVar6 * dVar3);
      x005_obj_move_to(param_1,iVar5,*(int *)(param_1 + 0x10),
                       *(int *)(param_1 + 0x14) + iVar1);
      iVar2 = 2;
    }
    x005_obj_set_anim(param_1,iVar2);
  }
  return 1;
}

/* X1ASCASL 0x0605F4D4: LIB, 6 files */
LIB(X1ASCASL, 0x0605F4D4) void s1_ascasl_0605F4D4(void)
{
  gh_undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())((s32 (*)())0x06043E14))(0x1e0);
  return;
}

/* X1ASCASL 0x0605F528: LIB, 157 files */
LIBSYM(X1ASCASL, 0x0605F514) extern u8 s1s_ascasl_0605F514[];
LIBSYM(X1ASCASL, 0x0605FE30) extern u8 s1s_ascasl_0605FE30[];
LIBSYM(X1ASCASL, 0x06061A3C) extern u8 s1s_ascasl_06061A3C[];
LIBSYM(X1ASCASL, 0x06061DD4) extern u8 s1s_ascasl_06061DD4[];
LIB(X1ASCASL, 0x0605F528) int s1_ascasl_0605F528(gh_ushort *param_1,gh_ushort *param_2,int param_3,int param_4,int param_5)
{
  u32 pipe_frame[30];   /* the stack locals at Ghidra's offsets */
  int a1;
  int a0;
  int iVar1;
  gh_uint *puVar2;
  gh_undefined4 *puVar3;
  
  (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)0x0;
  puVar3 = (gh_undefined4 *)0x0;
  if (*param_1 == 0xffff) {
    iVar1 = -1;
  }
  else {
    (*(short * *)((u8 *)pipe_frame + 0x38)) = &(*(short *)((u8 *)pipe_frame + 0x18));
    (*(short * *)((u8 *)pipe_frame + 0x3C)) = &(*(short *)((u8 *)pipe_frame + 0x1A));
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x20)) = param_1;
    (*(int *)((u8 *)pipe_frame + 0x24)) = param_3;
    (*(int *)((u8 *)pipe_frame + 0x28)) = param_4;
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = param_1;
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = param_2;
    do {
      if (*(char *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 3) == '\x01') {
        (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)((s32 (*)())((u32)&s1s_ascasl_0605FE30))();
        if ((*(int * *)((u8 *)pipe_frame + 0x2C)) != (int *)0x0) {
          *(int **)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1a) = (*(int * *)((u8 *)pipe_frame + 0x2C));
          goto LAB_0605f5d0;
        }
        *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = 0xfffd;
LAB_0605f5c2:
        s1st_debug_print(((u32)((u32)&s1s_ascasl_0605F514)),0x18,0x18);
      }
      else {
        puVar3 = (gh_undefined4 *)x005_obj_alloc();
        if (puVar3 == (gh_undefined4 *)0x0) {
          *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = 0xfffd;
          goto LAB_0605f5c2;
        }
        *(gh_undefined4 **)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1a) = puVar3;
LAB_0605f5d0:
        *(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40));
        *(gh_undefined1 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 1) = *(gh_undefined1 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1);
        *(gh_undefined1 *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) = 0;
        if (*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) == 0xfffe) {
          puVar3[0x16] = 0;
          puVar3[3] = (*(int *)((u8 *)pipe_frame + 0x24));
          puVar3[4] = (*(int *)((u8 *)pipe_frame + 0x28));
          puVar3[5] = param_5;
          puVar3[0xf] = (*(int *)((u8 *)pipe_frame + 0x24));
          puVar3[0x10] = (*(int *)((u8 *)pipe_frame + 0x28));
          puVar3[0x11] = param_5;
          *(gh_undefined2 *)((int)puVar3 + 6) = 0;
          *(gh_word *)(puVar3 + 2) = 0x8000;
          *(gh_undefined2 *)((int)puVar3 + 10) = 0;
          puVar3[7] = 0x10000;
          puVar3[8] = 0x10000;
          puVar3[9] = 0x10000;
          *puVar3 = *(gh_undefined4 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 2);
          *(gh_undefined2 *)(puVar3 + 1) = 0;
          *(gh_undefined1 *)(puVar3 + 0x17) = 3;
          puVar3[0xd] = 0x40000;
          puVar3[0xe] = 0x20000;
          puVar3[0x13] = 0x20000;
          puVar3[0x12] = 0x4000;
          puVar3[0x14] = (*(int *)((u8 *)pipe_frame + 0x28));
        }
        else {
          iVar1 = (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061A3C)));
          if ((*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) & 0x2000) != 0) {
            iVar1 = (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061DD4)));
          }
          puVar2 = (gh_uint *)(iVar1 + ((int)(short)*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) & 0xdfffU) * 0x3c);
          if ((*(gh_ushort *)((int)puVar2 + 0x3a) & 8) != 0) {
            *(gh_byte *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) = *(gh_byte *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) | 1;
          }
          (*(gh_uint *)((u8 *)pipe_frame + 0x30)) = *puVar2;
          *puVar2 = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) | 0x80000000;
          if (*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) == -1) {
            (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar2 + 8) * -0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*(short *)((int)puVar2 + 0x22) << 0x10;
            (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar2 + 9) * -0x10000;
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar2 + 0x26);
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar2 + 10) + 0x8000;
LAB_0605f86c:
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar2 + 0x2a);
            (*(gh_uint *)((u8 *)pipe_frame + 0xC)) = puVar2[0xb];
            (*(gh_uint *)((u8 *)pipe_frame + 0x10)) = puVar2[0xc];
            (*(gh_uint *)((u8 *)pipe_frame + 0x14)) = puVar2[0xd];
          }
          else {
            if ((*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] == 0xfffe) {
              (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar2 + 8) * -0x10000 - (*(int *)((u8 *)pipe_frame + 0x24));
              (*(int *)((u8 *)pipe_frame + 0x4)) = *(short *)((int)puVar2 + 0x22) * 0x10000 - (*(int *)((u8 *)pipe_frame + 0x28));
              (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar2 + 9) * -0x10000 - param_5;
              ((s32 (*)())0x06015676)();
              ((s32 (*)())0x06009ADC)(-0x8000);
              s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
              ((s32 (*)())0x06015650)();
              *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar2 + 0x26);
              *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar2 + 10);
              goto LAB_0605f86c;
            }
            iVar1 = (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061A3C)));
            if (((*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] & 0x2000) != 0) {
              iVar1 = (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061DD4)));
            }
            iVar1 = iVar1 + ((int)(short)(*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] & 0xdfffU) * 0x3c;
            (*(int *)((u8 *)pipe_frame + 0x0)) = ((int)*(short *)(puVar2 + 8) - (int)*(short *)(iVar1 + 0x20)) * 0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = ((int)*(short *)((int)puVar2 + 0x22) - (int)*(short *)(iVar1 + 0x22)) *
                        0x10000;
            (*(int *)((u8 *)pipe_frame + 0x8)) = ((int)*(short *)(puVar2 + 9) - (int)*(short *)(iVar1 + 0x24)) * 0x10000;
            ((s32 (*)())0x06015676)();
            (*(short * *)((u8 *)pipe_frame + 0x34)) = (short *)(iVar1 + 0x2a);
            ((s32 (*)())FN1ST(0x06009B54))((int)*(*(short * *)((u8 *)pipe_frame + 0x34)));
            ((s32 (*)())0x06009ADC)((int)*(short *)(iVar1 + 0x28));
            (*(short * *)((u8 *)pipe_frame + 0x4C)) = (short *)(iVar1 + 0x26);
            ((s32 (*)())0x06009A64)((int)*(*(short * *)((u8 *)pipe_frame + 0x4C)));
            (*(int *)((u8 *)pipe_frame + 0x48)) = s1st_slDivFX(*(int *)(iVar1 + 0x34),0x10000);
            a1 = s1st_slDivFX(*(int *)(iVar1 + 0x30),0x10000);
            a0 = s1st_slDivFX(*(int *)(iVar1 + 0x2c),0x10000);
            s1st_slScale(a0,a1,(*(int *)((u8 *)pipe_frame + 0x48)));
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
            ((s32 (*)())0x06015650)();
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar2 + 0x26) - *(*(short * *)((u8 *)pipe_frame + 0x4C));
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar2 + 10) - *(short *)(iVar1 + 0x28);
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar2 + 0x2a) - *(*(short * *)((u8 *)pipe_frame + 0x34));
            (*(gh_uint *)((u8 *)pipe_frame + 0xC)) = s1st_slDivFX(*(int *)(iVar1 + 0x2c),puVar2[0xb]);
            (*(gh_uint *)((u8 *)pipe_frame + 0x10)) = s1st_slDivFX(*(int *)(iVar1 + 0x30),puVar2[0xc]);
            (*(gh_uint *)((u8 *)pipe_frame + 0x14)) = s1st_slDivFX(*(int *)(iVar1 + 0x34),puVar2[0xd]);
          }
          if (*(char *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 3) == '\x01') {
            *(*(int * *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x0));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[1] = (*(int *)((u8 *)pipe_frame + 0x4));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[2] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 3) = *(*(short * *)((u8 *)pipe_frame + 0x38));
            *(short *)((int)(*(int * *)((u8 *)pipe_frame + 0x2C)) + 0xe) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 4) = (*(short *)((u8 *)pipe_frame + 0x1C));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[5] = (*(gh_uint *)((u8 *)pipe_frame + 0xC));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[6] = (*(gh_uint *)((u8 *)pipe_frame + 0x10));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[7] = (*(gh_uint *)((u8 *)pipe_frame + 0x14));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[8] = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
          }
          else {
            puVar3[3] = (*(int *)((u8 *)pipe_frame + 0x0));
            puVar3[4] = (*(int *)((u8 *)pipe_frame + 0x4));
            puVar3[5] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((int)puVar3 + 6) = *(*(short * *)((u8 *)pipe_frame + 0x38));
            *(short *)(puVar3 + 2) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)((int)puVar3 + 10) = (*(short *)((u8 *)pipe_frame + 0x1C));
            puVar3[7] = (*(gh_uint *)((u8 *)pipe_frame + 0xC));
            puVar3[8] = (*(gh_uint *)((u8 *)pipe_frame + 0x10));
            puVar3[9] = (*(gh_uint *)((u8 *)pipe_frame + 0x14));
            puVar3[0x16] = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
            *puVar3 = *(gh_undefined4 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 2);
            *(gh_undefined2 *)(puVar3 + 1) = 0;
            *(gh_undefined1 *)(puVar3 + 0x17) = 3;
            puVar3[0xd] = 0x40000;
            puVar3[0xe] = 0x20000;
            puVar3[0x13] = 0x20000;
            puVar3[0x12] = 0x4000;
            puVar3[0xf] = puVar3[3];
            puVar3[0x10] = puVar3[4];
            puVar3[0x11] = puVar3[5];
            puVar3[0x14] = puVar3[4];
            *(gh_undefined2 *)(puVar3 + 0x1a) = 0;
          }
        }
      }
      (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 4;
      (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1c;
      iVar1 = (int)(short)*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40));
    } while (iVar1 != -1);
  }
  return iVar1;
}

/* X1ASCASL 0x0605FC00: LIB, 157 files */
LIBSYM(X1ASCASL, 0x06061A40) extern u8 s1s_ascasl_06061A40[];
LIBSYM(X1ASCASL, 0x06061DC8) extern u8 s1s_ascasl_06061DC8[];
LIBSYM(X1ASCASL, 0x06061DD0) extern u8 s1s_ascasl_06061DD0[];
LIBSYM(X1ASCASL, 0x06061DD2) extern u8 s1s_ascasl_06061DD2[];
LIBSYM(X1ASCASL, 0x06061DD8) extern u8 s1s_ascasl_06061DD8[];
LIBSYM(X1ASCASL, 0x06061E0C) extern u8 s1s_ascasl_06061E0C[];
LIBSYM(X1ASCASL, 0x06061E0E) extern u8 s1s_ascasl_06061E0E[];
LIB(X1ASCASL, 0x0605FC00) void s1_ascasl_0605FC00(gh_ushort *param_1,int param_2)
{
  u32 pipe_frame[20];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = x002_flag_test(0x113);
  if (iVar1 != 1) {
    ((s32 (*)())0x06015620)();
    iVar1 = *(short *)((*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061A40))) + 0x10) * 0x20000;
    (*(int *)((u8 *)pipe_frame + 0x18)) = (int)(*(volatile s16 *)((u32)((u32)&s1s_ascasl_06061DC8))) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(*(volatile s16 *)((u32)((u32)&s1s_ascasl_06061E0C))) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x20)) = (int)(*(volatile s16 *)((u32)((u32)&s1s_ascasl_06061DD0))) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x24)) = (int)(*(volatile s16 *)((u32)((u32)&s1s_ascasl_06061DD2))) << 0x10;
    if (*param_1 != 0xffff) {
      do {
        if (-1 < (short)*param_1) {
          ((s32 (*)())FN1ST(0x0600CC60))(param_2 + 4);
          if ((*(volatile s8 *)((u32)((u32)&s1s_ascasl_06061E0E))) == '\x01') {
            ((s32 (*)())0x06015620)();
            s1st_slCalcPoint(0,0,0,(int)&(*(int *)((u8 *)pipe_frame + 0xC)));
            ((s32 (*)())FN1ST(0x0600CC60))(((u32)((u32)&s1s_ascasl_06061DD8)));
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0xC)),(*(int *)((u8 *)pipe_frame + 0x10)),(*(int *)((u8 *)pipe_frame + 0x14)),(int)&(*(int *)((u8 *)pipe_frame + 0xC)));
            ((s32 (*)())0x06015650)();
            if (((((*(int *)((u8 *)pipe_frame + 0xC)) < (*(int *)((u8 *)pipe_frame + 0x18))) || ((*(int *)((u8 *)pipe_frame + 0x14)) < (*(int *)((u8 *)pipe_frame + 0x1C)))) || ((*(int *)((u8 *)pipe_frame + 0x20)) < (*(int *)((u8 *)pipe_frame + 0xC)))) ||
               ((*(int *)((u8 *)pipe_frame + 0x24)) < (*(int *)((u8 *)pipe_frame + 0x14)))) goto LAB_0605fd64;
          }
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x0)) = 0;
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x4)) = 0;
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x8)) = 0;
          if (*(char *)((int)param_1 + 3) == '\x01') {
            iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(gh_undefined4 *)((u8 *)pipe_frame + 0x0)),iVar1);
            if (-1 < iVar2) {
              iVar2 = *(int *)(*(int *)(param_2 + 0x34) + 0x20);
LAB_0605fd4e:
              if ((iVar2 != 0) && (iVar2 - 0x200001U < 0x5eeffff)) {
                s1st_slPutPolygon(iVar2);
              }
            }
          }
          else {
            iVar3 = *(int *)(param_2 + 0x34);
            iVar2 = iVar1;
            if ((*param_1 & 0x2000) != 0) {
              iVar2 = *(int *)(iVar3 + 0x18);
            }
            iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(gh_undefined4 *)((u8 *)pipe_frame + 0x0)),iVar2);
            if ((-1 < iVar2) && (*(short *)(iVar3 + 0x68) == 0)) {
              iVar2 = *(int *)(iVar3 + 0x58);
              goto LAB_0605fd4e;
            }
          }
        }
LAB_0605fd64:
        param_1 = param_1 + 4;
        param_2 = param_2 + 0x38;
      } while (*param_1 != 0xffff);
    }
    ((s32 (*)())0x06015650)();
  }
  return;
}

/* X1ASCASL 0x0605FE84: LIB, 157 files */
LIBSYM(X1ASCASL, 0x06061A40) extern u8 s1s_ascasl_06061A40[];
LIBSYM(X1ASCASL, 0x06061DD4) extern u8 s1s_ascasl_06061DD4[];
LIBSYM(X1ASCASL, 0x06061E08) extern u8 s1s_ascasl_06061E08[];
LIBSYM(X1ASCASL, 0x06061E0E) extern u8 s1s_ascasl_06061E0E[];
LIB(X1ASCASL, 0x0605FE84) void s1_ascasl_0605FE84(int *param_1)
{
  int iVar1;
  
  (*(volatile u8 *)((u32)((u32)&s1s_ascasl_06061E0E))) = 0;
  if (((int)*(*(s8 *volatile *)((u32)((u32)&s1s_ascasl_06061A40))) & 0x80U) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061DD4))) = 0x29210c;
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061DD4))) = 0x60a000c;
  }
  iVar1 = *param_1;
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061E08))) = param_1;
  while (iVar1 != 0) {
    s1_ascasl_0605F528(*param_1,param_1[1],param_1[2],param_1[3],param_1[4]);
    param_1 = param_1 + 5;
    iVar1 = *param_1;
  }
  return;
}

/* X1ASCASL 0x06060094: LIB, 159 files */
LIBSYM(X1ASCASL, 0x0605FF38) extern u8 s1s_ascasl_0605FF38[];
LIBSYM(X1ASCASL, 0x0605FF90) extern u8 s1s_ascasl_0605FF90[];
LIB(X1ASCASL, 0x06060094) void s1_ascasl_06060094(int param_1,int param_2)
{
  gh_code *pcVar1;
  int a0;
  
  if (param_1 < 0x4000) {
    pcVar1 = (gh_code *)((u32)((u32)&s1s_ascasl_0605FF38));
    param_1 = (int)(short)param_1;
  }
  else {
    param_1 = param_1 + -0x4000;
    pcVar1 = (gh_code *)((u32)((u32)&s1s_ascasl_0605FF90));
  }
  a0 = (*pcVar1)(param_1);
  if (a0 != 0) {
    x005_obj_set_script(a0,param_2);
  }
  return;
}

/* X1ASCASL 0x060602F8: LIB, 107 files */
LIBSYM(X1ASCASL, 0x06061E68) extern u8 s1s_ascasl_06061E68[];
LIB(X1ASCASL, 0x060602F8) void s1_ascasl_060602F8(void)
{
  gh_undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())s1st_dma_copy)(0x25e20000,((u32)((u32)&s1s_ascasl_06061E68)),0x800);
  return;
}

/* X1ASCASL 0x06060584: LIB, 35 files */
LIB(X1ASCASL, 0x06060584) void s1_ascasl_06060584(int param_1,gh_dword param_2)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 9) {
      param_2 = iVar2 + 0x8f6;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2bf);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2bf);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

/* X1ASCASL 0x06060704: LIB, 35 files */
LIBSYM(X1ASCASL, 0x0606063C) extern u8 s1s_ascasl_0606063C[];
LIB(X1ASCASL, 0x06060704) void s1_ascasl_06060704(int param_1,gh_undefined4 param_2,short param_3)
{
  x002_flag_set(param_1 + 0x2bf);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  ((s32 (*)())((u32)&s1s_ascasl_0606063C))(param_2,(int)param_3,0x1b);
  x002_flag_clear(param_1 + 0x2bf);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

/* X1ASCASL 0x06060774: LIB, 35 files */
LIBSYM(X1ASCASL, 0x0606041C) extern u8 s1s_ascasl_0606041C[];
LIBSYM(X1ASCASL, 0x06060498) extern u8 s1s_ascasl_06060498[];
LIBSYM(X1ASCASL, 0x0606063C) extern u8 s1s_ascasl_0606063C[];
LIBSYM(X1ASCASL, 0x06061984) extern u8 s1s_ascasl_06061984[];
LIBSYM(X1ASCASL, 0x06061988) extern u8 s1s_ascasl_06061988[];
LIB(X1ASCASL, 0x06060774) void s1_ascasl_06060774(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_undefined4 param_5,short param_6)
{
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061984))) = 0;
  s1st_task_add(((u32)((u32)&s1s_ascasl_06060498)),0x100);
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061988))) = param_2;
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061988 + 0x4))) = param_3;
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061988 + 0x8))) = param_4;
  ((s32 (*)())((u32)&s1s_ascasl_0606041C))(((u32)((u32)&s1s_ascasl_06061988)));
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  ((s32 (*)())((u32)&s1s_ascasl_0606063C))(param_5,(int)param_6,0x1b);
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061988 + 0x4))) = param_4;
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061988 + 0x8))) = param_3;
  ((s32 (*)())((u32)&s1s_ascasl_0606041C))(((u32)((u32)&s1s_ascasl_06061988)));
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(((u32)((u32)&s1s_ascasl_06060498)));
  return;
}

/* X1ASCASL 0x06060828: LIB, 35 files */
LIBSYM(X1ASCASL, 0x0606041C) extern u8 s1s_ascasl_0606041C[];
LIBSYM(X1ASCASL, 0x06060498) extern u8 s1s_ascasl_06060498[];
LIBSYM(X1ASCASL, 0x06061984) extern u8 s1s_ascasl_06061984[];
LIBSYM(X1ASCASL, 0x0606199C) extern u8 s1s_ascasl_0606199C[];
LIB(X1ASCASL, 0x06060828) void s1_ascasl_06060828(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 8) {
      param_5 = iVar2 + 0x8f6;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061984))) = 0;
  s1st_task_add(((u32)((u32)&s1s_ascasl_06060498)),0x100);
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_0606199C))) = param_2;
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_0606199C + 0x4))) = param_3;
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_0606199C + 0x8))) = param_4;
  ((s32 (*)())((u32)&s1s_ascasl_0606041C))(((u32)((u32)&s1s_ascasl_0606199C)));
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_0606199C + 0x4))) = param_4;
  (*(volatile u32 *)((u32)((u32)&s1s_ascasl_0606199C + 0x8))) = param_3;
  ((s32 (*)())((u32)&s1s_ascasl_0606041C))(((u32)((u32)&s1s_ascasl_0606199C)));
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(((u32)((u32)&s1s_ascasl_06060498)));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BAR01 ---- */
extern void s1_bar01_0605F928(gh_undefined4 param_1,gh_uint param_2);
/* X1BAR01 0x0605F928: LIB, 2 files */
LIBSYM(X1BAR01, 0x0605F920) extern u8 s1s_bar01_0605F920[];
LIBSYM(X1BAR01, 0x06060914) extern u8 s1s_bar01_06060914[];
LIBSYM(X1BAR01, 0x0606304C) extern u8 s1s_bar01_0606304C[];
LIB(X1BAR01, 0x0605F928) void s1_bar01_0605F928(gh_undefined4 param_1,gh_uint param_2)
{
  int iVar1;
  int iVar2;
  gh_uint uVar3;
  
  ((s32 (*)())FN1ST(0x0600FF80))(0xf);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))));
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -2);
  iVar2 = (*(volatile u32 *)((u32)((u32)&s1s_bar01_0605F920)));
  uVar3 = param_2 & 0x3f;
  iVar1 = uVar3 * (*(volatile u32 *)((u32)((u32)&s1s_bar01_0605F920))) * 2;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x4))) = (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x4))) + iVar1;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -2);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x8))) = (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x8))) + iVar1;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0xC))) = (0x40 - uVar3) * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))));
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x18))) = (0x3f - uVar3) * iVar2 * 2 + (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x18)));
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -2);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -2);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x28))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x24))) = uVar3 * 0x40;
  uVar3 = param_2 * 2 & 0x3f;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -1);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -2);
  iVar1 = uVar3 * iVar2 * 2;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x34))) = (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x34))) + iVar1;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -3);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x38))) = (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x38))) + iVar1;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x3C))) = (0x40 - uVar3) * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x40))) = 3;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -1);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x48))) = (0x3f - uVar3) * iVar2 * 2 + (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x48)));
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -2);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -3);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x54))) = uVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x58))) = 3;
  uVar3 = param_2 * 5 & 0x3f;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x60))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))));
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x64))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -3);
  iVar1 = uVar3 * iVar2 * 2;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x64))) = (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x64))) + iVar1;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x68))) = ((s32 (*)())FN1ST(0x06013BEC))(4);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x68))) = (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x68))) + iVar1;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x6C))) = (0x40 - uVar3) * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x70))) = 1;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x78))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))));
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x78))) = (0x3f - uVar3) * iVar2 * 2 + (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x78)));
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x7C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((u32)((u32)&s1s_bar01_06060914))) + -3);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x80))) = ((s32 (*)())FN1ST(0x06013BEC))(4);
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x84))) = uVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_bar01_0606304C + 0x88))) = 1;
  ((s32 (*)())FN1ST(0x0600FF80))(0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BOCHI ---- */
extern void s1_bochi_0605EC38(void);
extern gh_undefined4 s1_bochi_0605EE24(void);
extern int s1_bochi_0605FED4(short param_1,short param_2);
extern void s1_bochi_0605FF58(short *param_1);
/* X1BOCHI 0x0605EC38: LIB, 3 files */
LIBSYM(X1BOCHI, 0x0605FBE8) extern u8 s1s_bochi_0605FBE8[];
LIBSYM(X1BOCHI, 0x060609C0) extern u8 s1s_bochi_060609C0[];
LIBSYM(X1BOCHI, 0x06061290) extern u8 s1s_bochi_06061290[];
LIB(X1BOCHI, 0x0605EC38) void s1_bochi_0605EC38(void)
{
  ((s32 (*)())0x06043E44)((*(volatile s32 *)((u32)((u32)&s1s_bochi_060609C0))),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s1s_bochi_06061290))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s1s_bochi_060609C0))));
  (*(volatile s32 *)((u32)((u32)&s1s_bochi_060609C0))) = (*(volatile s32 *)((u32)((u32)&s1s_bochi_060609C0))) + 0xccc;
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s1s_bochi_060609C0)))) {
    (*(volatile s32 *)((u32)((u32)&s1s_bochi_060609C0))) = 0;
  }
  ((s32 (*)())((u32)&s1s_bochi_0605FBE8))(0x8000);
  return;
}

/* X1BOCHI 0x0605EE24: LIB, 2 files */
LIBSYM(X1BOCHI, 0x0605ECA4) extern u8 s1s_bochi_0605ECA4[];
LIBSYM(X1BOCHI, 0x0605EE00) extern u8 s1s_bochi_0605EE00[];
LIBSYM(X1BOCHI, 0x0605F844) extern u8 s1s_bochi_0605F844[];
LIBSYM(X1BOCHI, 0x0605FC48) extern u8 s1s_bochi_0605FC48[];
LIB(X1BOCHI, 0x0605EE24) gh_undefined4 s1_bochi_0605EE24(void)
{
  ((s32 (*)())((u32)&s1s_bochi_0605ECA4))();
  s1st_task_add(((u32)((u32)&s1s_bochi_0605F844)),0x100);
  s1st_task_add(((u32)((u32)&s1s_bochi_0605FC48)),10);
  s1st_task_add(((u32)((u32)&s1s_bochi_0605EE00)),10);
  return 0;
}

/* X1BOCHI 0x0605FED4: LIB, 10 files */
LIB(X1BOCHI, 0x0605FED4) int s1_bochi_0605FED4(short param_1,short param_2)
{
  gh_word wVar1;
  gh_uint uVar2;
  gh_uint uVar3;
  int iVar4;
  gh_uint uVar5;
  int iVar6;
  
  iVar6 = (int)param_1;
  iVar4 = -(int)param_2;
  uVar5 = iVar4 + 0x3f;
  uVar2 = uVar5;
  if ((int)uVar5 < 0) {
    uVar2 = iVar4 + 0x42;
  }
  if (iVar6 < 0) {
    iVar6 = iVar6 + 3;
  }
  uVar3 = uVar5;
  if ((int)uVar5 < 0) {
    uVar3 = iVar4 + 0x42;
  }
  iVar4 = (uVar5 - (uVar3 & 0xfffffffc)) * 4 + (int)(param_1 % 4) +
          (((int)uVar2 >> 2) * 0x10 + (iVar6 >> 2)) * 0x10;
  if (iVar4 < 0x1000) {
    wVar1 = *(gh_word *)((*(volatile u32 *)0x00292010) + iVar4 * 2);
  }
  else {
    wVar1 = 0xff;
  }
  return (int)(short)wVar1;
}

/* X1BOCHI 0x0605FF58: LIB, 10 files */
LIBSYM(X1BOCHI, 0x06061290) extern u8 s1s_bochi_06061290[];
LIB(X1BOCHI, 0x0605FF58) void s1_bochi_0605FF58(short *param_1)
{
  int iVar1;
  gh_uint uVar2;
  gh_uint uVar3;
  gh_uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short *psVar8;
  short *psVar9;
  
  iVar6 = (*(volatile u32 *)0x00292010);
  if ((*(*(s8 *volatile *)((u32)((u32)&s1s_bochi_06061290))) & 2) != 0) {
    iVar5 = 0;
    psVar9 = param_1 + 1;
    psVar8 = param_1 + 2;
    do {
      if (*param_1 == -1) break;
      iVar1 = -(int)*psVar8;
      uVar4 = iVar1 + 0x3f;
      uVar2 = uVar4;
      if ((int)uVar4 < 0) {
        uVar2 = iVar1 + 0x42;
      }
      iVar7 = (int)*psVar9;
      if (iVar7 < 0) {
        iVar7 = iVar7 + 3;
      }
      uVar3 = uVar4;
      if ((int)uVar4 < 0) {
        uVar3 = iVar1 + 0x42;
      }
      *(short *)(iVar6 + ((((int)uVar2 >> 2) * 0x10 + (iVar7 >> 2)) * 0x10 +
                         (uVar4 - (uVar3 & 0xfffffffc)) * 4 + (int)(*psVar9 % 4)) * 2) = *param_1;
      psVar9 = psVar9 + 3;
      psVar8 = psVar8 + 3;
      iVar5 = iVar5 + 1;
      param_1 = param_1 + 3;
    } while (iVar5 < 0x1000);
    iVar6 = 0;
    do {
      *(gh_undefined1 *)(iVar6 + 0x60b9000) = 0xff;
      iVar6 = iVar6 + 1;
    } while (iVar6 < 0x1000);
    ((s32 (*)())0x06043E38)();
    ((s32 (*)())0x06043D48)(4);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL02 ---- */
extern void s1_btl02_0605E080(int param_1);
extern void s1_btl02_0605E0B8(int param_1);
extern void s1_btl02_0605F214(void);
extern void s1_btl02_0605F2F4(void);
/* X1BTL02 0x0605E080: LIB, 2 files */
LIBSYM(X1BTL02, 0x06060594) extern u8 s1s_btl02_06060594[];
LIB(X1BTL02, 0x0605E080) void s1_btl02_0605E080(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl02_06060594))));
  *(gh_dword *)(param_1 + 0x10) = iVar1 - 0xbbccccU;
  *(gh_dword *)(param_1 + 0x40) = iVar1 - 0xbbccccU;
  (*(volatile s16 *)((u32)((u32)&s1s_btl02_06060594))) = (*(volatile s16 *)((u32)((u32)&s1s_btl02_06060594))) + 0x444;
  return;
}

/* X1BTL02 0x0605E0B8: LIB, 2 files */
LIBSYM(X1BTL02, 0x0606068C) extern u8 s1s_btl02_0606068C[];
LIB(X1BTL02, 0x0605E0B8) void s1_btl02_0605E0B8(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl02_0606068C))));
  *(gh_dword *)(param_1 + 0x10) = iVar1 - 0xbb6666U;
  *(gh_dword *)(param_1 + 0x40) = iVar1 - 0xbb6666U;
  (*(volatile s16 *)((u32)((u32)&s1s_btl02_0606068C))) = (*(volatile s16 *)((u32)((u32)&s1s_btl02_0606068C))) + 0x444;
  return;
}

/* X1BTL02 0x0605F214: LIB, 5 files */
LIBSYM(X1BTL02, 0x06060160) extern u8 s1s_btl02_06060160[];
LIBSYM(X1BTL02, 0x06060CA8) extern u8 s1s_btl02_06060CA8[];
LIBSYM(X1BTL02, 0x06060CAC) extern u8 s1s_btl02_06060CAC[];
LIBSYM(X1BTL02, 0x06060CB0) extern u8 s1s_btl02_06060CB0[];
LIBSYM(X1BTL02, 0x060614DC) extern u8 s1s_btl02_060614DC[];
LIBSYM(X1BTL02, 0x06061564) extern u8 s1s_btl02_06061564[];
LIB(X1BTL02, 0x0605F214) void s1_btl02_0605F214(void)
{
  int iVar1;
  short sVar2;
  
  sVar2 = (*(volatile s16 *)((u32)((u32)&s1s_btl02_06060CA8))) +
          ((*(volatile s16 *)((u32)((u32)&s1s_btl02_06060CA8))) / 0x2e + ((*(volatile s16 *)((u32)((u32)&s1s_btl02_06060CA8))) >> 0xf) +
          (gh_ushort)(((int)(*(volatile s16 *)((u32)((u32)&s1s_btl02_06060CA8))) & 0x80000000U) != 0)) * -0x2e;
  (*(volatile s16 *)((u32)((u32)&s1s_btl02_06060CA8))) = (*(volatile s16 *)((u32)((u32)&s1s_btl02_06060CA8))) + 1;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(short)(sVar2 * 0x590));
  (*(volatile u32 *)((u32)((u32)&s1s_btl02_060614DC))) = s1st_slMulFX(0x10000,iVar1 + 0x10000);
  ((s32 (*)())0x06043E44)
            ((*(volatile s32 *)((u32)((u32)&s1s_btl02_06060CB0))),
             (*(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl02_06061564))) + MAPHDR_S12(0x46)) + 6) * 0x10000 -
             ((int)((((*(volatile u32 *)((u32)((u32)&s1s_btl02_060614DC))) & 0x80000000) != 0) + (*(volatile u32 *)((u32)((u32)&s1s_btl02_060614DC)))) >> 1),
             (*(volatile s32 *)((u32)((u32)&s1s_btl02_06060CAC))) + (*(volatile u32 *)((u32)((u32)&s1s_btl02_060614DC))));
  (*(volatile s32 *)((u32)((u32)&s1s_btl02_06060CAC))) = (*(volatile s32 *)((u32)((u32)&s1s_btl02_06060CAC))) + 0xccc;
  (*(volatile s32 *)((u32)((u32)&s1s_btl02_06060CB0))) = (*(volatile s32 *)((u32)((u32)&s1s_btl02_06060CB0))) + 0x51e;
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s1s_btl02_06060CAC)))) {
    (*(volatile s32 *)((u32)((u32)&s1s_btl02_06060CAC))) = 0;
  }
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s1s_btl02_06060CB0)))) {
    (*(volatile s32 *)((u32)((u32)&s1s_btl02_06060CB0))) = 0;
  }
  ((s32 (*)())((u32)&s1s_btl02_06060160))(0x10000);
  return;
}

/* X1BTL02 0x0605F2F4: LIB, 3 files */
LIBSYM(X1BTL02, 0x0605FCCC) extern u8 s1s_btl02_0605FCCC[];
LIBSYM(X1BTL02, 0x0605FD4C) extern u8 s1s_btl02_0605FD4C[];
LIBSYM(X1BTL02, 0x0605FEC4) extern u8 s1s_btl02_0605FEC4[];
LIBSYM(X1BTL02, 0x060600F4) extern u8 s1s_btl02_060600F4[];
LIBSYM(X1BTL02, 0x06060C6C) extern u8 s1s_btl02_06060C6C[];
LIBSYM(X1BTL02, 0x06060CB4) extern u8 s1s_btl02_06060CB4[];
LIBSYM(X1BTL02, 0x0606155C) extern u8 s1s_btl02_0606155C[];
LIBSYM(X1BTL02, 0x06061560) extern u8 s1s_btl02_06061560[];
LIBSYM(X1BTL02, 0x06061564) extern u8 s1s_btl02_06061564[];
LIB(X1BTL02, 0x0605F2F4) void s1_btl02_0605F2F4(void)
{
  int iVar1;
  
  (*(gh_byte *volatile *)((u32)((u32)&s1s_btl02_06061564))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(gh_byte *volatile *)((u32)((u32)&s1s_btl02_06061564))) & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl02_06061560))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl02_0606155C))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl02_06061560))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl02_0606155C))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl02_0605FCCC))();
  ((s32 (*)())((u32)&s1s_btl02_0605FD4C))(((u32)((u32)&s1s_btl02_06060C6C)));
  ((s32 (*)())((u32)&s1s_btl02_060600F4))(0x66,0x200000);
  ((s32 (*)())0x06043D24)(((u32)((u32)&s1s_btl02_06060CB4)));
  iVar1 = ((s32 (*)())((u32)&s1s_btl02_0605FEC4))(0x4000);
  *(gh_dword *)(iVar1 + 0xc) = 0x4e200000;
  *(gh_dword *)(iVar1 + 0x3c) = 0x4e200000;
  iVar1 = ((s32 (*)())((u32)&s1s_btl02_0605FEC4))(0xc5);
  *(gh_dword *)(iVar1 + 0xc) = 0x4e200000;
  *(gh_dword *)(iVar1 + 0x3c) = 0x4e200000;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL04A ---- */
extern void s1_btl04a_0605E470(void);
/* X1BTL04A 0x0605E470: LIB, 2 files */
LIBSYM(X1BTL04A, 0x0605EE20) extern u8 s1s_btl04a_0605EE20[];
LIBSYM(X1BTL04A, 0x0605EEA0) extern u8 s1s_btl04a_0605EEA0[];
LIBSYM(X1BTL04A, 0x0605F248) extern u8 s1s_btl04a_0605F248[];
LIBSYM(X1BTL04A, 0x0605F968) extern u8 s1s_btl04a_0605F968[];
LIBSYM(X1BTL04A, 0x0605F988) extern u8 s1s_btl04a_0605F988[];
LIBSYM(X1BTL04A, 0x0606022C) extern u8 s1s_btl04a_0606022C[];
LIBSYM(X1BTL04A, 0x06060230) extern u8 s1s_btl04a_06060230[];
LIBSYM(X1BTL04A, 0x06060234) extern u8 s1s_btl04a_06060234[];
LIB(X1BTL04A, 0x0605E470) void s1_btl04a_0605E470(void)
{
  gh_undefined4 pipe_r0;
  
  (*(gh_byte *volatile *)((u32)((u32)&s1s_btl04a_06060234))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(gh_byte *volatile *)((u32)((u32)&s1s_btl04a_06060234))) & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl04a_06060230))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl04a_0606022C))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl04a_06060230))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl04a_0606022C))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl04a_0605EE20))();
  ((s32 (*)())((u32)&s1s_btl04a_0605EEA0))(((u32)((u32)&s1s_btl04a_0605F968)));
  ((s32 (*)())((u32)&s1s_btl04a_0605F248))(0x66,0x200000);
  pipe_r0 = ((s32 (*)())((s32 (*)())0x06043D24))(((u32)((u32)&s1s_btl04a_0605F988)));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL019 ---- */
extern void s1_btl019_0605E4CC(void);
extern void s1_btl019_0605E4E4(void);
/* X1BTL019 0x0605E4CC: LIB, 13 files */
LIBSYM(X1BTL019, 0x0605F328) extern u8 s1s_btl019_0605F328[];
LIB(X1BTL019, 0x0605E4CC) void s1_btl019_0605E4CC(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&s1s_btl019_0605F328))(0x20000);
  return;
}

/* X1BTL019 0x0605E4E4: LIB, 7 files */
LIBSYM(X1BTL019, 0x0605EE94) extern u8 s1s_btl019_0605EE94[];
LIBSYM(X1BTL019, 0x0605EF14) extern u8 s1s_btl019_0605EF14[];
LIBSYM(X1BTL019, 0x0605F2BC) extern u8 s1s_btl019_0605F2BC[];
LIBSYM(X1BTL019, 0x0605F83C) extern u8 s1s_btl019_0605F83C[];
LIBSYM(X1BTL019, 0x0605F854) extern u8 s1s_btl019_0605F854[];
LIBSYM(X1BTL019, 0x0605F8F0) extern u8 s1s_btl019_0605F8F0[];
LIBSYM(X1BTL019, 0x0605F8F4) extern u8 s1s_btl019_0605F8F4[];
LIBSYM(X1BTL019, 0x0605F8F8) extern u8 s1s_btl019_0605F8F8[];
LIB(X1BTL019, 0x0605E4E4) void s1_btl019_0605E4E4(void)
{
  gh_undefined4 uVar1;
  
  (*(gh_byte *volatile *)((u32)((u32)&s1s_btl019_0605F8F8))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(gh_byte *volatile *)((u32)((u32)&s1s_btl019_0605F8F8))) & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl019_0605F8F4))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl019_0605F8F0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl019_0605F8F4))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl019_0605F8F0))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl019_0605EE94))();
  ((s32 (*)())((u32)&s1s_btl019_0605EF14))(((u32)((u32)&s1s_btl019_0605F83C)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&s1s_btl019_0605F854)));
  uVar1 = ((s32 (*)())((u32)&s1s_btl019_0605F2BC))(0x41,0x200000);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL06 ---- */
extern void s1_btl06_0605E3AC(int param_1);
extern void s1_btl06_0605E3E0(void);
extern void s1_btl06_0605E438(void);
/* X1BTL06 0x0605E3AC: LIB, 3 files */
LIBSYM(X1BTL06, 0x0605F8BC) extern u8 s1s_btl06_0605F8BC[];
LIB(X1BTL06, 0x0605E3AC) void s1_btl06_0605E3AC(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl06_0605F8BC))));
  *(gh_dword *)(param_1 + 0x20) = iVar1 + 0x20000;
  (*(volatile s16 *)((u32)((u32)&s1s_btl06_0605F8BC))) = (*(volatile s16 *)((u32)((u32)&s1s_btl06_0605F8BC))) + 0x2d8;
  return;
}

/* X1BTL06 0x0605E3E0: LIB, 3 files */
LIBSYM(X1BTL06, 0x0605F29C) extern u8 s1s_btl06_0605F29C[];
LIBSYM(X1BTL06, 0x0605F930) extern u8 s1s_btl06_0605F930[];
LIBSYM(X1BTL06, 0x060601E0) extern u8 s1s_btl06_060601E0[];
LIB(X1BTL06, 0x0605E3E0) void s1_btl06_0605E3E0(void)
{
  ((s32 (*)())0x06043E44)
            ((int)*(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl06_060601E0))) + MAPHDR_S12(0x44)) << 0x10,
             (int)*(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl06_060601E0))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s1s_btl06_0605F930))));
  (*(volatile s32 *)((u32)((u32)&s1s_btl06_0605F930))) = (*(volatile s32 *)((u32)((u32)&s1s_btl06_0605F930))) + -0x1999;
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s1s_btl06_0605F930)))) {
    (*(volatile s32 *)((u32)((u32)&s1s_btl06_0605F930))) = 0;
  }
  ((s32 (*)())((u32)&s1s_btl06_0605F29C))(0x20000);
  return;
}

/* X1BTL06 0x0605E438: LIB, 5 files */
LIBSYM(X1BTL06, 0x0605EE08) extern u8 s1s_btl06_0605EE08[];
LIBSYM(X1BTL06, 0x0605EE88) extern u8 s1s_btl06_0605EE88[];
LIBSYM(X1BTL06, 0x0605F230) extern u8 s1s_btl06_0605F230[];
LIBSYM(X1BTL06, 0x0605F8F4) extern u8 s1s_btl06_0605F8F4[];
LIBSYM(X1BTL06, 0x0605F908) extern u8 s1s_btl06_0605F908[];
LIBSYM(X1BTL06, 0x0605F934) extern u8 s1s_btl06_0605F934[];
LIBSYM(X1BTL06, 0x060601D8) extern u8 s1s_btl06_060601D8[];
LIBSYM(X1BTL06, 0x060601DC) extern u8 s1s_btl06_060601DC[];
LIBSYM(X1BTL06, 0x060601E0) extern u8 s1s_btl06_060601E0[];
LIB(X1BTL06, 0x0605E438) void s1_btl06_0605E438(void)
{
  gh_byte bVar1;
  gh_dword dVar2;
  
  (*(gh_byte *volatile *)((u32)((u32)&s1s_btl06_060601E0))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(gh_byte *volatile *)((u32)((u32)&s1s_btl06_060601E0))) & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl06_060601DC))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl06_060601D8))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl06_060601DC))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl06_060601D8))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl06_0605EE08))();
  bVar1 = *(gh_byte *)((*(volatile u32 *)0x0602A054) + 0x101);
  if (bVar1 == 1) {
    dVar2 = ((u32)((u32)&s1s_btl06_0605F8F4));
  }
  else {
    if (bVar1 != 4) goto LAB_0605e48c;
    dVar2 = ((u32)((u32)&s1s_btl06_0605F908));
  }
  ((s32 (*)())((u32)&s1s_btl06_0605EE88))(dVar2);
LAB_0605e48c:
  ((s32 (*)())0x06043D24)(((u32)((u32)&s1s_btl06_0605F934)));
  ((s32 (*)())((u32)&s1s_btl06_0605F230))(0x41,0x200000);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL101 ---- */
extern void s1_btl101_0605ECD4(int param_1);
extern void s1_btl101_0605ED4C(int param_1);
/* X1BTL101 0x0605ECD4: LIB, 3 files */
LIBSYM(X1BTL101, 0x06061414) extern u8 s1s_btl101_06061414[];
LIBSYM(X1BTL101, 0x06061418) extern u8 s1s_btl101_06061418[];
LIB(X1BTL101, 0x0605ECD4) void s1_btl101_0605ECD4(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl101_06061414))));
  iVar1 = s1st___sdivsi3(iVar1 - 0x10000,(*(volatile u32 *)((u32)((u32)&s1s_btl101_06061418))));
  *(short *)(param_1 + 6) = (short)iVar1;
  (*(volatile s16 *)((u32)((u32)&s1s_btl101_06061414))) = (*(volatile s16 *)((u32)((u32)&s1s_btl101_06061414))) + 0x200;
  if ((*(volatile s16 *)((u32)((u32)&s1s_btl101_06061414))) == 0) {
    iVar1 = s1st_rand_n(0x100);
    (*(volatile u32 *)((u32)((u32)&s1s_btl101_06061418))) = 0x18;
    if ((iVar1 < 0xe1) && ((*(volatile u32 *)((u32)((u32)&s1s_btl101_06061418))) = 0x40, 0xa0 < iVar1)) {
      (*(volatile u32 *)((u32)((u32)&s1s_btl101_06061418))) = 0x30;
    }
  }
  return;
}

/* X1BTL101 0x0605ED4C: LIB, 3 files */
LIBSYM(X1BTL101, 0x0606143C) extern u8 s1s_btl101_0606143C[];
LIBSYM(X1BTL101, 0x06061440) extern u8 s1s_btl101_06061440[];
LIB(X1BTL101, 0x0605ED4C) void s1_btl101_0605ED4C(int param_1)
{
  int iVar1;
  short sVar2;
  
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl101_0606143C))));
  iVar1 = s1st___sdivsi3(iVar1 - 0x10000,(*(volatile u32 *)((u32)((u32)&s1s_btl101_06061440))));
  *(short *)(param_1 + 6) = (short)iVar1;
  sVar2 = (*(volatile s16 *)((u32)((u32)&s1s_btl101_0606143C))) + 0x200;
  (*(volatile s16 *)((u32)((u32)&s1s_btl101_0606143C))) = sVar2;
  if (sVar2 == 0) {
    iVar1 = s1st_rand_n(0x100);
    if (iVar1 < 0xe1) {
      if (iVar1 < 0xa1) {
        (*(volatile u32 *)((u32)((u32)&s1s_btl101_06061440))) = 0x40;
      }
      else {
        (*(volatile u32 *)((u32)((u32)&s1s_btl101_06061440))) = 0x30;
      }
    }
    else {
      (*(volatile u32 *)((u32)((u32)&s1s_btl101_06061440))) = 0x20;
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL03 ---- */
extern void s1_btl03_0605E084(gh_undefined4 param_1,int param_2,int param_3,int param_4);
extern void s1_btl03_0605E130(gh_undefined4 param_1,int param_2,int param_3,int param_4);
extern void s1_btl03_0605E1DC(gh_undefined4 param_1,int param_2,int param_3,int param_4);
extern void s1_btl03_0605E288(gh_undefined4 param_1,int param_2,int param_3,int param_4);
/* X1BTL03 0x0605E084: LIB, 3 files */
LIB(X1BTL03, 0x0605E084) void s1_btl03_0605E084(gh_undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  int unaff_r10;
  int in_pr;
  
  x002_cutscene_begin();
  x012_cost_fill(2,param_2,param_3,param_4);
  (*(volatile u32 *)0x06023B04) = 0x909;
  x012_e19(-1,0x80,param_3,param_4);
  iVar2 = 2;
  x012_e36(0,2);
  iVar1 = x012_unit_path_to(0,iVar2,param_3,param_4);
  iVar1 = *(int *)(iVar1 + 0x14);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = x012_unit_path_to(0,iVar2,param_3,param_4);
  iVar2 = *(int *)(iVar2 + 0xc);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  x012_AI(0,(int)(short)((gh_uint)iVar2 >> 0x10) << 0x10,
          ((short)((gh_uint)iVar1 >> 0x10) + -0x20) * 0x10000,param_4,in_pr);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

/* X1BTL03 0x0605E130: LIB, 3 files */
LIB(X1BTL03, 0x0605E130) void s1_btl03_0605E130(gh_undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x012_cost_fill(2);
  (*(volatile u32 *)0x06023B04) = 0x909;
  x012_e19(-1,0x80);
  iVar2 = 2;
  x012_e36(0,2);
  iVar1 = x012_unit_path_to(0,iVar2);
  iVar1 = *(int *)(iVar1 + 0x14);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = x012_unit_path_to(0,iVar2);
  iVar2 = *(int *)(iVar2 + 0xc);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  x012_AI(0,((short)((gh_uint)iVar2 >> 0x10) + -0x20) * 0x10000,
          (int)(short)((gh_uint)iVar1 >> 0x10) << 0x10);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

/* X1BTL03 0x0605E1DC: LIB, 3 files */
LIB(X1BTL03, 0x0605E1DC) void s1_btl03_0605E1DC(gh_undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x012_cost_fill(2);
  (*(volatile u32 *)0x06023B04) = 0x909;
  x012_e19(-1,0x80);
  iVar2 = 2;
  x012_e36(0,2);
  iVar1 = x012_unit_path_to(0,iVar2);
  iVar1 = *(int *)(iVar1 + 0x14);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = x012_unit_path_to(0,iVar2);
  iVar2 = *(int *)(iVar2 + 0xc);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  x012_AI(0,(int)(short)((gh_uint)iVar2 >> 0x10) << 0x10,
          ((short)((gh_uint)iVar1 >> 0x10) + 0x20) * 0x10000);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

/* X1BTL03 0x0605E288: LIB, 3 files */
LIB(X1BTL03, 0x0605E288) void s1_btl03_0605E288(gh_undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x012_cost_fill(2);
  (*(volatile u32 *)0x06023B04) = 0x909;
  x012_e19(-1,0x80);
  iVar2 = 2;
  x012_e36(0,2);
  iVar1 = x012_unit_path_to(0,iVar2);
  iVar1 = *(int *)(iVar1 + 0x14);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = x012_unit_path_to(0,iVar2);
  iVar2 = *(int *)(iVar2 + 0xc);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  x012_AI(0,((short)((gh_uint)iVar2 >> 0x10) + 0x20) * 0x10000,
          (int)(short)((gh_uint)iVar1 >> 0x10) << 0x10);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL103 ---- */
extern gh_byte s1_btl103_0605E258(int param_1);
extern void s1_btl103_0605E37C(void);
extern void s1_btl103_0605E410(int param_1,int param_2);
extern short * s1_btl103_06060B08(gh_word param_1);
extern int s1_btl103_06060DE0(void);
extern int s1_btl103_06060E64(short param_1,short param_2,short param_3);
/* X1BTL103 0x0605E258: LIB, 23 files */
LIB(X1BTL103, 0x0605E258) gh_byte s1_btl103_0605E258(int param_1)
{
  gh_byte bVar1;
  int iVar2;
  gh_byte bVar3;
  
  iVar2 = x002_get_unit_record(param_1);
  bVar1 = *(gh_byte *)((gh_uint)*(gh_byte *)(iVar2 + 0x7e) * 0x40 + (gh_uint)*(gh_byte *)(iVar2 + 0x7c) + 0x60b8000
                   );
  bVar3 = 0;
  if (bVar1 >> 4 == 1) {
    bVar3 = bVar1 & 0xf;
  }
  return bVar3;
}

/* X1BTL103 0x0605E37C: LIB, 20 files */
LIB(X1BTL103, 0x0605E37C) void s1_btl103_0605E37C(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if ((*(char *)(iVar1 + 0x98) == '\x04') && (0 < *(short *)(iVar1 + 0x82))) {
      x012_unit_move_to_group((int)(short)iVar2,(int)*(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102),-1);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x3c);
  iVar2 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if ((*(char *)(iVar1 + 0x98) == '\x04') && (0 < *(short *)(iVar1 + 0x82))) {
      *(short *)(iVar1 + 0x82) = 0;
      *(gh_undefined1 *)(iVar1 + 0x99) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xbc);
  return;
}

/* X1BTL103 0x0605E410: LIB, 23 files */
LIB(X1BTL103, 0x0605E410) void s1_btl103_0605E410(int param_1,int param_2)
{
  x002_flag_set(0x22d);
  *(gh_undefined1 *)(param_2 * 0x80 + param_1 * 2 + 0x60b6001) = 2;
  *(gh_undefined1 *)(param_2 * 0x40 + param_1 + 0x60b8000) = 0x1a;
  return;
}

/* X1BTL103 0x06060B08: LIB, 10 files */
LIBSYM(X1BTL103, 0x06062918) extern u8 s1s_btl103_06062918[];
LIB(X1BTL103, 0x06060B08) short * s1_btl103_06060B08(gh_word param_1)
{
  int iVar1;
  gh_word wVar2;
  short sVar3;
  int iVar4;
  short *psVar5;
  
  wVar2 = 0x80;
  iVar4 = 0;
  do {
    psVar5 = *(short **)((*(u8 *volatile *)((u32)((u32)&s1s_btl103_06062918))) + iVar4 * 4);
    if (psVar5 != (short *)0x0) {
      sVar3 = 0;
      if (0 < *psVar5) {
        do {
          iVar1 = (int)sVar3;
          if ((-1 < psVar5[iVar1 * 0x1a + 5]) && (-1 < psVar5[iVar1 * 0x1a + 6])) {
            if ((wVar2 == param_1) ||
               ((psVar5[iVar1 * 0x1a + 5] == 0x5b &&
                (*(gh_byte *)(psVar5 + iVar1 * 0x1a + 0xb) == param_1)))) {
              return psVar5 + iVar1 * 0x1a + 5;
            }
            wVar2 = wVar2 + 1;
          }
          sVar3 = sVar3 + 1;
        } while (sVar3 < *psVar5);
      }
    }
    iVar4 = (int)(short)((short)iVar4 + 1);
    if (3 < iVar4) {
      return (short *)0x0;
    }
  } while( 1 );
}

/* X1BTL103 0x06060DE0: LIB, 4 files */
LIBSYM(X1BTL103, 0x06062918) extern u8 s1s_btl103_06062918[];
LIB(X1BTL103, 0x06060DE0) int s1_btl103_06060DE0(void)
{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(int *)((*(u8 *volatile *)((u32)((u32)&s1s_btl103_06062918))) + iVar1 * 4) != 0) {
      return (int)(short)((short)iVar1 + 1);
    }
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (iVar1 < 4);
  return 0;
}

/* X1BTL103 0x06060E64: LIB, 4 files */
LIBSYM(X1BTL103, 0x06060E3C) extern u8 s1s_btl103_06060E3C[];
LIB(X1BTL103, 0x06060E64) int s1_btl103_06060E64(short param_1,short param_2,short param_3)
{
  int iVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  int a0;
  
  a0 = (int)param_2;
  iVar4 = (int)param_3;
  if (((param_1 == -1) || (iVar1 = ((s32 (*)())((u32)&s1s_btl103_06060E3C))(*(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x101)), iVar1 == 0))
     || (*(short *)(iVar1 + 2) < param_1)) {
    iVar4 = 0;
  }
  else {
    iVar1 = iVar1 + param_1 * 0x12;
    if (*(char *)(iVar1 + 0xeaa) == '\x03') {
      iVar4 = x012_monster(a0,iVar4,(int)*(short *)(iVar1 + 0xeac),(int)*(short *)(iVar1 + 0xeae),
                           (int)*(short *)(iVar1 + 0xeb0),(int)*(short *)(iVar1 + 0xeb2),
                           (int)*(short *)(iVar1 + 0xeb4),(int)*(short *)(iVar1 + 0xeb6));
      sVar3 = (short)iVar4;
    }
    else {
      iVar2 = x012_monster(a0,iVar4,(int)*(short *)(iVar1 + 0xeac),(int)*(short *)(iVar1 + 0xeae),
                           (int)*(short *)(iVar1 + 0xeb0),(int)*(short *)(iVar1 + 0xeb2),
                           (int)*(short *)(iVar1 + 0xeb8),(int)*(short *)(iVar1 + 0xeba));
      if ((short)iVar2 == 1) {
        return 1;
      }
      iVar4 = x012_monster(a0,iVar4,(int)*(short *)(iVar1 + 0xeb4),(int)*(short *)(iVar1 + 0xeb6),
                           (int)*(short *)(iVar1 + 0xeb0),(int)*(short *)(iVar1 + 0xeb2),
                           (int)*(short *)(iVar1 + 0xeb8),(int)*(short *)(iVar1 + 0xeba));
      sVar3 = (short)iVar4;
    }
    iVar4 = (int)sVar3;
  }
  return iVar4;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL102 ---- */
extern void s1_btl102_06060450(int param_1,int param_2,gh_dword param_3,int param_4);
extern void s1_btl102_060609B0(void);
extern void s1_btl102_06061EAC(void);
/* X1BTL102 0x06060450: LIB, 2 files */
LIB(X1BTL102, 0x06060450) void s1_btl102_06060450(int param_1,int param_2,gh_dword param_3,int param_4)
{
  /* An actor blinks out of sight (off the map) and back at cell (param_2, param_3), ever faster, then is parked
   * off the map: X022 35 actor_set_pos and 0 wait (r4-r6 and r4 only; param_4 is not read). Written again (6 Nov
   * 2026) so it fits its slot: in the overflow area (0x025C0000) the S1 port's actor lookup (cart 0x024354D4, X022
   * calls for ids 61-90) doesn't find an S1 scene among the callers' return addresses, takes S3's table and finds
   * no actor, so nothing blinked and the actor stayed on the map. */
  int n, i;

  for (n = 6; n > 1; n--) {
    x022_actor_set_pos(param_1, 0x10000000, 0x10000000);
    for (i = 0; i < 2; i++) x022_wait(1);
    x022_actor_set_pos(param_1, (u32)param_2 << 16, (u32)param_3 << 16);
    for (i = 0; i < n; i++) x022_wait(1);
  }
  for (i = 0; i < 12; i++) {
    x022_actor_set_pos(param_1, 0x10000000, 0x10000000);
    x022_wait(1);
    x022_actor_set_pos(param_1, (u32)param_2 << 16, (u32)param_3 << 16);
    x022_wait(1);
  }
  x022_actor_set_pos(param_1, 0x10000000, 0x10000000);
  x022_wait(1);
}

/* X1BTL102 0x060609B0: LIB, 2 files */
LIBSYM(X1BTL102, 0x06061894) extern u8 s1s_btl102_06061894[];
LIBSYM(X1BTL102, 0x06063F70) extern u8 s1s_btl102_06063F70[];
LIBSYM(X1BTL102, 0x06063F74) extern u8 s1s_btl102_06063F74[];
LIBSYM(X1BTL102, 0x06063F78) extern u8 s1s_btl102_06063F78[];
LIBSYM(X1BTL102, 0x06065790) extern u8 s1s_btl102_06065790[];
LIB(X1BTL102, 0x060609B0) void s1_btl102_060609B0(void)
{
  (*(volatile s16 *)((u32)((u32)&s1s_btl102_06063F70))) = (*(volatile s16 *)((u32)((u32)&s1s_btl102_06063F70))) + 1;
  ((s32 (*)())0x06043E44)((*(volatile s32 *)((u32)((u32)&s1s_btl102_06063F78))),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl102_06065790))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s1s_btl102_06063F74))));
  (*(volatile s32 *)((u32)((u32)&s1s_btl102_06063F74))) = (*(volatile s32 *)((u32)((u32)&s1s_btl102_06063F74))) + 0x2666;
  (*(volatile s32 *)((u32)((u32)&s1s_btl102_06063F78))) = (*(volatile s32 *)((u32)((u32)&s1s_btl102_06063F78))) + -0x4ccc;
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s1s_btl102_06063F74)))) {
    (*(volatile s32 *)((u32)((u32)&s1s_btl102_06063F74))) = 0;
  }
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s1s_btl102_06063F78)))) {
    (*(volatile s32 *)((u32)((u32)&s1s_btl102_06063F78))) = 0;
  }
  ((s32 (*)())((u32)&s1s_btl102_06061894))(0x10000);
  return;
}

/* X1BTL102 0x06061EAC: LIB, 10 files */
LIB(X1BTL102, 0x06061EAC) void s1_btl102_06061EAC(void)
{
  int iVar1;
  int a0;
  
  a0 = 0x80;
  do {
    iVar1 = x002_get_unit_record(a0);
    if ((*(short *)(iVar1 + 0x82) < 1) && (MON_LEGACY((char *)iVar1) == '_')) {
      iVar1 = x012_unit_slot_param(a0);
      x002_flag_set((int)(short)iVar1);
    }
    a0 = (int)(short)((short)a0 + 1);
  } while (a0 < 0xbc);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL105 ---- */
extern void s1_btl105_0605E59C(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
extern gh_undefined1 s1_btl105_0605E6E4(int param_1,int *param_2,int *param_3);
/* X1BTL105 0x0605E59C: LIB, 4 files */
LIBSYM(X1BTL105, 0x06061080) extern u8 s1s_btl105_06061080[];
LIB(X1BTL105, 0x0605E59C) void s1_btl105_0605E59C(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = param_5;
  (*(int *)((u8 *)pipe_frame + 0xC)) = param_1;
  if (0 < param_6) {
    do {
      while( 1 ) {
        iVar1 = s1st_rand16();
        if (iVar1 < iVar2) {
          ((s32 (*)())0x06015676)();
          s1st_slTranslate((*(int *)((u8 *)pipe_frame + 0xC)),param_2,param_3);
          iVar1 = s1st_rand16();
          ((s32 (*)())0x06009ADC)((int)(short)iVar1);
          iVar1 = s1st_rand16();
          ((s32 (*)())0x06009A64)((int)(short)iVar1);
          iVar1 = s1st_rand16();
          iVar1 = s1st_slMulFX(iVar1,param_4);
          s1st_slCalcPoint(0,0,iVar1,(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
          ((s32 (*)())0x06015650)();
          iVar1 = x005_obj_create(0x1186,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)));
          if (iVar1 != 0) {
            x005_obj_set_script(iVar1,((u32)((u32)&s1s_btl105_06061080)));
            *(gh_undefined1 *)(iVar1 + 0x5d) = 0;
            s1st_sound_cmd(0x223);
          }
        }
        if (iVar2 < (int)0x10000) break;
        iVar2 = iVar2 - 0x10000;
      }
      s1st_wait_frames(1);
      iVar3 = iVar3 + 1;
      iVar2 = param_5;
    } while (iVar3 < param_6);
  }
  return;
}

/* X1BTL105 0x0605E6E4: LIB, 6 files */
LIB(X1BTL105, 0x0605E6E4) gh_undefined1 s1_btl105_0605E6E4(int param_1,int *param_2,int *param_3)
{
  u32 pipe_frame[41];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  gh_undefined1 uVar6;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  uVar6 = 0;
  iVar1 = bank_s1_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar5 = 0;
  if (0 < iVar1) {
    do {
      iVar2 = x002_get_unit_record((int)*psVar4);
      iVar3 = 0;
      do {
        if (*(short *)(iVar2 + 0x30) == param_1) {
          *param_2 = (int)*psVar4;
          *param_3 = iVar3;
          uVar6 = 1;
          break;
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + 2;
      } while (iVar3 < 4);
      iVar5 = iVar5 + 1;
      psVar4 = psVar4 + 1;
    } while (iVar5 < iVar1);
  }
  return uVar6;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL110 ---- */
extern void s1_btl110_0605F4D8(int param_1);
extern void s1_btl110_0605F6E0(void);
extern void s1_btl110_0605F834(void);
/* X1BTL110 0x0605F4D8: LIB, 2 files */
LIBSYM(X1BTL110, 0x06062A98) extern u8 s1s_btl110_06062A98[];
LIBSYM(X1BTL110, 0x06062A9A) extern u8 s1s_btl110_06062A9A[];
LIBSYM(X1BTL110, 0x06063850) extern u8 s1s_btl110_06063850[];
LIBSYM(X1BTL110, 0x06063F5C) extern u8 s1s_btl110_06063F5C[];
LIB(X1BTL110, 0x0605F4D8) void s1_btl110_0605F4D8(int param_1)
{
  int iVar1;
  int iVar2;
  short sVar3;
  
  sVar3 = (*(volatile s16 *)((u32)((u32)&s1s_btl110_06063F5C))) +
          ((*(volatile s16 *)((u32)((u32)&s1s_btl110_06063F5C))) / 10 + ((*(volatile s16 *)((u32)((u32)&s1s_btl110_06063F5C))) >> 0xf) +
          (gh_ushort)(((int)(*(volatile s16 *)((u32)((u32)&s1s_btl110_06063F5C))) & 0x80000000U) != 0)) * -10;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(short)((*(volatile s16 *)((u32)((u32)&s1s_btl110_06063850))) + (*(volatile s16 *)((u32)((u32)&s1s_btl110_06062A98)))));
  iVar2 = iVar1 + -0x8000;
  if (iVar2 < 0) {
    iVar2 = iVar1 + -0x7ff1;
  }
  iVar1 = (iVar2 >> 4) + sVar3 * 0x51e;
  *(gh_dword *)(param_1 + 0x1c) = iVar1 + 0x10000;
  iVar1 = iVar1 + 0x8000;
  *(int *)(param_1 + 0x20) = iVar1;
  *(int *)(param_1 + 0x24) = iVar1;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(short)((*(volatile s16 *)((u32)((u32)&s1s_btl110_06063850))) + (*(volatile s16 *)((u32)((u32)&s1s_btl110_06062A98)))));
  iVar1 = *(int *)(param_1 + 0x50) + (iVar1 + 0x10000U) * (sVar3 * 2 + 4);
  *(int *)(param_1 + 0x10) = iVar1;
  *(int *)(param_1 + 0x40) = iVar1;
  *(short *)(param_1 + 6) = (*(volatile s16 *)((u32)((u32)&s1s_btl110_06062A9A)));
  (*(volatile s16 *)((u32)((u32)&s1s_btl110_06062A98))) = (*(volatile s16 *)((u32)((u32)&s1s_btl110_06062A98))) + 0x91;
  (*(volatile s16 *)((u32)((u32)&s1s_btl110_06062A9A))) = (*(volatile s16 *)((u32)((u32)&s1s_btl110_06062A9A))) + 0x5b;
  (*(volatile s16 *)((u32)((u32)&s1s_btl110_06063850))) = (*(volatile s16 *)((u32)((u32)&s1s_btl110_06063850))) + 0x1000;
  (*(volatile s16 *)((u32)((u32)&s1s_btl110_06063F5C))) = (*(volatile s16 *)((u32)((u32)&s1s_btl110_06063F5C))) + 1;
  return;
}

/* X1BTL110 0x0605F6E0: LIB, 2 files */
LIBSYM(X1BTL110, 0x06060B20) extern u8 s1s_btl110_06060B20[];
LIBSYM(X1BTL110, 0x06060BA0) extern u8 s1s_btl110_06060BA0[];
LIBSYM(X1BTL110, 0x06062D9C) extern u8 s1s_btl110_06062D9C[];
LIBSYM(X1BTL110, 0x06062F7C) extern u8 s1s_btl110_06062F7C[];
LIBSYM(X1BTL110, 0x06063844) extern u8 s1s_btl110_06063844[];
LIBSYM(X1BTL110, 0x06063848) extern u8 s1s_btl110_06063848[];
LIBSYM(X1BTL110, 0x0606384C) extern u8 s1s_btl110_0606384C[];
LIBSYM(X1BTL110, 0x06063854) extern u8 s1s_btl110_06063854[];
LIBSYM(X1BTL110, 0x06063F54) extern u8 s1s_btl110_06063F54[];
LIBSYM(X1BTL110, 0x06063F58) extern u8 s1s_btl110_06063F58[];
LIBSYM(X1BTL110, 0x06064664) extern u8 s1s_btl110_06064664[];
LIBSYM(X1BTL110, 0x06064668) extern u8 s1s_btl110_06064668[];
LIBSYM(X1BTL110, 0x06064704) extern u8 s1s_btl110_06064704[];
LIB(X1BTL110, 0x0605F6E0) void s1_btl110_0605F6E0(void)
{
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  gh_byte *pbVar7;

  pbVar7 = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  (*(gh_byte *volatile *)((u32)((u32)&s1s_btl110_06063F58))) = pbVar7;
  if ((*pbVar7 & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl110_0606384C))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl110_06063844))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl110_0606384C))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl110_06063844))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl110_06060B20))();
  ((s32 (*)())((u32)&s1s_btl110_06060BA0))(((u32)((u32)&s1s_btl110_06062D9C)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&s1s_btl110_06062F7C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl110_06064664))) = 0x180000;
  (*(volatile u16 *)((u32)((u32)&s1s_btl110_06064704))) = 0x388;
  (*(volatile u16 *)((u32)((u32)&s1s_btl110_06064668))) = 0x630;
  (*(volatile u8 *)((u32)((u32)&s1s_btl110_06063F54))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl110_06063848))) = 0;
  iVar4 = 0;
  iVar3 = 0;
  do {
    iVar5 = *(int *)(iVar3 + ((u32)((u32)&s1s_btl110_06063854 + 0x34)));
    *(gh_ushort *)(iVar5 + 0x66) = iVar4 % 3;
    iVar3 = iVar3 + 0x38;
    iVar6 = iVar4 % 10;
    iVar2 = *(int *)(iVar5 + 0xc) + 0xc0000U + iVar6 * 0x100000;
    *(int *)(iVar5 + 0xc) = iVar2;
    *(int *)(iVar5 + 0x3c) = iVar2;
    iVar4 = iVar4 + 1;
    iVar2 = *(int *)(iVar5 + 0x10) + iVar6 * 0x30000;
    *(int *)(iVar5 + 0x10) = iVar2;
    *(int *)(iVar5 + 0x40) = iVar2;
  } while ((int)iVar4 < 0x14);
  s1st_sound_cmd(0xf2);
  s1st_sound_cmd(0x22b);
  return;
}

/* X1BTL110 0x0605F834: LIB, 2 files */
LIBSYM(X1BTL110, 0x06063850) extern u8 s1s_btl110_06063850[];
LIBSYM(X1BTL110, 0x06063F5C) extern u8 s1s_btl110_06063F5C[];
LIB(X1BTL110, 0x0605F834) void s1_btl110_0605F834(void)
{
  (*(volatile u16 *)((u32)((u32)&s1s_btl110_06063850))) = 0;
  (*(volatile u16 *)((u32)((u32)&s1s_btl110_06063F5C))) = 0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL107 ---- */
extern gh_undefined4 s1_btl107_0605F04C(void);
extern gh_undefined4 s1_btl107_0605F508(void);
extern void s1_btl107_0605F678(int param_1,int param_2);
/* X1BTL107 0x0605F04C: LIB, 2 files */
LIBSYM(X1BTL107, 0x0605F6E8) extern u8 s1s_btl107_0605F6E8[];
LIB(X1BTL107, 0x0605F04C) gh_undefined4 s1_btl107_0605F04C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x300);
  if (iVar1 != 0) {
    x002_flag_clear(0x300);
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s1s_btl107_0605F6E8))(0);
    x002_cutscene_end();
  }
  return 0;
}

/* X1BTL107 0x0605F508: LIB, 2 files */
LIBSYM(X1BTL107, 0x0605F6E8) extern u8 s1s_btl107_0605F6E8[];
LIB(X1BTL107, 0x0605F508) gh_undefined4 s1_btl107_0605F508(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s1s_btl107_0605F6E8))(0);
    x002_cutscene_end();
  }
  return 0;
}

/* X1BTL107 0x0605F678: LIB, 3 files */
LIB(X1BTL107, 0x0605F678) void s1_btl107_0605F678(int param_1,int param_2)
{
  *(gh_undefined1 *)(param_2 * 0x80 + param_1 * 2 + 0x60b6001) = 2;
  *(gh_undefined1 *)(param_2 * 0x40 + param_1 + 0x60b8000) = 0x11;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL109 ---- */
extern gh_undefined4 s1_btl109_0605E4B0(int param_1);
extern void s1_btl109_0605F960(int param_1);
extern void s1_btl109_0605FA90(void);
extern void s1_btl109_0605FF08(void);
extern void s1_btl109_06060028(void);
extern void s1_btl109_060601B4(void);
extern void s1_btl109_060603A0(void);
/* X1BTL109 0x0605E4B0: LIB, 3 files */
LIB(X1BTL109, 0x0605E4B0) gh_undefined4 s1_btl109_0605E4B0(int param_1)
{
  if ((int)0xffbfffff < *(int *)(param_1 + 0x10)) {
    *(gh_dword *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) - 0x10000;
    return 0;
  }
  return 1;
}

/* X1BTL109 0x0605F960: LIB, 4 files */
LIBSYM(X1BTL109, 0x060645E4) extern u8 s1s_btl109_060645E4[];
LIB(X1BTL109, 0x0605F960) void s1_btl109_0605F960(int param_1)
{
  int iVar1;
  
  if (*(int *)(param_1 + 0xc) < (int)0x600000) {
    iVar1 = (*(volatile u32 *)((u32)((u32)&s1s_btl109_060645E4))) + *(int *)(param_1 + 0xc);
  }
  else {
    iVar1 = 0;
  }
  *(int *)(param_1 + 0xc) = iVar1;
  *(int *)(param_1 + 0x3c) = iVar1;
  return;
}

/* X1BTL109 0x0605FA90: LIB, 2 files */
LIBSYM(X1BTL109, 0x06060E58) extern u8 s1s_btl109_06060E58[];
LIBSYM(X1BTL109, 0x06060ED8) extern u8 s1s_btl109_06060ED8[];
LIBSYM(X1BTL109, 0x06060F8C) extern u8 s1s_btl109_06060F8C[];
LIBSYM(X1BTL109, 0x06063534) extern u8 s1s_btl109_06063534[];
LIBSYM(X1BTL109, 0x060635FC) extern u8 s1s_btl109_060635FC[];
LIBSYM(X1BTL109, 0x06063620) extern u8 s1s_btl109_06063620[];
LIBSYM(X1BTL109, 0x06063ED4) extern u8 s1s_btl109_06063ED4[];
LIBSYM(X1BTL109, 0x06063ED8) extern u8 s1s_btl109_06063ED8[];
LIBSYM(X1BTL109, 0x06063EDC) extern u8 s1s_btl109_06063EDC[];
LIBSYM(X1BTL109, 0x060645E4) extern u8 s1s_btl109_060645E4[];
LIBSYM(X1BTL109, 0x060645E8) extern u8 s1s_btl109_060645E8[];
LIBSYM(X1BTL109, 0x06064684) extern u8 s1s_btl109_06064684[];
LIB(X1BTL109, 0x0605FA90) void s1_btl109_0605FA90(void)
{
  int iVar1;
  
  (*(gh_byte *volatile *)((u32)((u32)&s1s_btl109_06063EDC))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(gh_byte *volatile *)((u32)((u32)&s1s_btl109_06063EDC))) & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl109_06063ED8))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl109_06063ED4))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl109_06063ED8))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl109_06063ED4))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl109_06060E58))();
  ((s32 (*)())((u32)&s1s_btl109_06060ED8))(((u32)((u32)&s1s_btl109_06063534)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&s1s_btl109_060635FC)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl109_060645E4))) = 0x180000;
  (*(volatile u16 *)((u32)((u32)&s1s_btl109_06064684))) = 0x168;
  (*(volatile u16 *)((u32)((u32)&s1s_btl109_060645E8))) = 0x460;
  iVar1 = x002_flag_test(0x280);
  if ((iVar1 != 0) || (iVar1 = x002_flag_test(0x389), iVar1 != 0)) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl109_06063620))) = 0x13880000;
    x002_flag_set(0x2a0);
    iVar1 = ((s32 (*)())((u32)&s1s_btl109_06060F8C))(0x90);
    if (iVar1 != 0) {
      *(gh_dword *)(iVar1 + 0xc) = 0x4e200000;
      *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    }
  }
  return;
}

/* X1BTL109 0x0605FF08: LIB, 7 files */
LIBSYM(X1BTL109, 0x0605FC5C) extern u8 s1s_btl109_0605FC5C[];
LIBSYM(X1BTL109, 0x060645E8) extern u8 s1s_btl109_060645E8[];
LIBSYM(X1BTL109, 0x060645F4) extern u8 s1s_btl109_060645F4[];
LIBSYM(X1BTL109, 0x06064624) extern u8 s1s_btl109_06064624[];
LIBSYM(X1BTL109, 0x06064654) extern u8 s1s_btl109_06064654[];
LIBSYM(X1BTL109, 0x06064684) extern u8 s1s_btl109_06064684[];
LIB(X1BTL109, 0x0605FF08) void s1_btl109_0605FF08(void)
{
  u32 pipe_frame[19];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  gh_dword a0;
  short *psVar3;
  gh_dword a0_00;
  
  s1_btl109_060601B4();
  iVar1 = x002_flag_test(0x111);
  if (iVar1 == 1) {
    ((s32 (*)())0x06043D84)();
  }
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  iVar1 = 0;
  a0_00 = X006_WIN_MODELS;
  psVar3 = (short *)X006_WIN_PLACES;
  do {
    if (-1 < *psVar3) {
      ((int *)((u8 *)pipe_frame + 0x0))[0] = (int)psVar3[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x24)) = (int)psVar3[2] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[2] = (int)psVar3[3] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[1] = 0;
      if (((int *)((u8 *)pipe_frame + 0x0))[0] < (int)(*(volatile s16 *)((u32)((u32)&s1s_btl109_06064684))) << 0x10) {
        a0 = ((u32)((u32)&s1s_btl109_060645F4));
      }
      else if (((int *)((u8 *)pipe_frame + 0x0))[0] < (int)(*(volatile s16 *)((u32)((u32)&s1s_btl109_060645E8))) << 0x10) {
        a0 = ((u32)((u32)&s1s_btl109_06064624));
      }
      else {
        a0 = ((u32)((u32)&s1s_btl109_06064654));
      }
      (*(int *)((u8 *)pipe_frame + 0x20)) = ((int *)((u8 *)pipe_frame + 0x0))[0];
      (*(int *)((u8 *)pipe_frame + 0x28)) = ((int *)((u8 *)pipe_frame + 0x0))[2];
      ((s32 (*)())FN1ST(0x0600CC60))(a0);
      iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x20)),0xb40000);
      if (-1 < iVar2) {
        ((s32 (*)())((u32)&s1s_btl109_0605FC5C))(((int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_slPutPolygon(a0_00);
      }
    }
    a0_00 = a0_00 + 0x14;
    iVar1 = iVar1 + 1;
    psVar3 = psVar3 + 5;
  } while (iVar1 < X006_N);
  return;
}

/* X1BTL109 0x06060028: LIB, 7 files */
LIBSYM(X1BTL109, 0x0605FC5C) extern u8 s1s_btl109_0605FC5C[];
LIBSYM(X1BTL109, 0x060645E8) extern u8 s1s_btl109_060645E8[];
LIBSYM(X1BTL109, 0x060645F4) extern u8 s1s_btl109_060645F4[];
LIBSYM(X1BTL109, 0x06064624) extern u8 s1s_btl109_06064624[];
LIBSYM(X1BTL109, 0x06064654) extern u8 s1s_btl109_06064654[];
LIBSYM(X1BTL109, 0x06064684) extern u8 s1s_btl109_06064684[];
LIB(X1BTL109, 0x06060028) void s1_btl109_06060028(void)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  gh_dword a0;
  int iVar3;
  short *psVar4;
  gh_dword dVar5;
  gh_dword a0_00;
  int iVar6;
  
  ((s32 (*)())0x06043E8C)();
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  iVar6 = 0;
  a0_00 = 0x2beee0;
  dVar5 = 0x2be7d8;
  psVar4 = (short *)0x2bfa98;
  do {
    if (-1 < *psVar4) {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)psVar4[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)psVar4[2] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)psVar4[3] << 0x10;
      if ((*(int *)((u8 *)pipe_frame + 0x0)) < (int)(*(volatile s16 *)((u32)((u32)&s1s_btl109_06064684))) << 0x10) {
        a0 = ((u32)((u32)&s1s_btl109_060645F4));
      }
      else if ((*(int *)((u8 *)pipe_frame + 0x0)) < (int)(*(volatile s16 *)((u32)((u32)&s1s_btl109_060645E8))) << 0x10) {
        a0 = ((u32)((u32)&s1s_btl109_06064624));
      }
      else {
        a0 = ((u32)((u32)&s1s_btl109_06064654));
      }
      ((s32 (*)())FN1ST(0x0600CC60))(a0);
      iVar1 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),0x500000);
      iVar2 = ((s32 (*)())0x06043DA8)();
      if (iVar2 != 0) {
        iVar2 = (int)psVar4[3];
        if (iVar2 < 0) {
          iVar2 = iVar2 + 0x1f;
        }
        iVar3 = (int)psVar4[1];
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0x1f;
        }
        iVar2 = ((s32 (*)())0x06043D90)((int)(short)(iVar3 >> 5),(int)(short)(iVar2 >> 5));
        if (iVar2 == 0) goto LAB_06060148;
        *(gh_undefined2 *)(dVar5 + 8) = *(gh_undefined2 *)(iVar2 + 8);
        *(gh_undefined2 *)(dVar5 + 4) = *(gh_undefined2 *)(iVar2 + 4);
        *(gh_undefined2 *)(dVar5 + 2) = *(gh_undefined2 *)(iVar2 + 2);
      }
      if ((-1 < iVar1) && (*(short *)(dVar5 + 2) != 0xff)) {
        ((s32 (*)())((u32)&s1s_btl109_0605FC5C))(&(*(int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_slPutPolygon(a0_00);
      }
    }
LAB_06060148:
    a0_00 = a0_00 + 0x14;
    dVar5 = dVar5 + 0xc;
    iVar6 = iVar6 + 1;
    psVar4 = psVar4 + 4;
    if (0x95 < iVar6) {
      return;
    }
  } while( 1 );
}

/* X1BTL109 0x060601B4: LIB, 6 files */
LIBSYM(X1BTL109, 0x0606361C) extern u8 s1s_btl109_0606361C[];
LIBSYM(X1BTL109, 0x0606361E) extern u8 s1s_btl109_0606361E[];
LIBSYM(X1BTL109, 0x06063620) extern u8 s1s_btl109_06063620[];
LIBSYM(X1BTL109, 0x06063624) extern u8 s1s_btl109_06063624[];
LIBSYM(X1BTL109, 0x060645F4) extern u8 s1s_btl109_060645F4[];
LIBSYM(X1BTL109, 0x06064624) extern u8 s1s_btl109_06064624[];
LIBSYM(X1BTL109, 0x06064654) extern u8 s1s_btl109_06064654[];
LIB(X1BTL109, 0x060601B4) void s1_btl109_060601B4(void)
{
  int iVar1;
  int iVar2;
  int a1;
  gh_dword dVar3;
  gh_uint uVar4;
  
  uVar4 = (*(volatile u32 *)((u32)((u32)&s1s_btl109_06063624))) % 0xb4;
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  dVar3 = 0xcccc;
  if (uVar4 < 3) {
    dVar3 = 0x26666;
  }
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361E))));
  iVar1 = s1st_slMulFX(iVar1,0x18000);
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361C))));
  iVar2 = s1st_slMulFX(iVar2,dVar3);
  s1st_slTranslate(0,iVar2,iVar1);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s1s_btl109_060645F4)));
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  dVar3 = 0xcccc;
  if (uVar4 - 0x1b < 3) {
    dVar3 = 0x26666;
  }
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(short)((*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361E))) + 0x8000));
  iVar1 = s1st_slMulFX(iVar1,0x18000);
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((int)(short)((*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361C))) + 0x8000));
  iVar2 = s1st_slMulFX(iVar2,dVar3);
  s1st_slTranslate(0,iVar2,iVar1);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s1s_btl109_06064624)));
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  dVar3 = 0xcccc;
  if (uVar4 - 0x36 < 3) {
    dVar3 = 0x26666;
  }
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361E))));
    iVar2 = s1st_slMulFX(iVar1,0x18000);
    iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361C))));
    a1 = s1st_slMulFX(iVar1,dVar3);
    iVar1 = 0;
  }
  else {
    iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361E))));
    iVar2 = s1st_slMulFX(iVar1,0x18000);
    iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361C))));
    a1 = s1st_slMulFX(iVar1,dVar3);
    iVar1 = (*(volatile u32 *)((u32)((u32)&s1s_btl109_06063620)));
  }
  s1st_slTranslate(iVar1,a1,iVar2);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s1s_btl109_06064654)));
  ((s32 (*)())0x06015650)();
  (*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361C))) = (*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361C))) + 0x4000;
  (*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361E))) = (*(volatile s16 *)((u32)((u32)&s1s_btl109_0606361E))) + 0x222;
  (*(volatile u32 *)((u32)((u32)&s1s_btl109_06063624))) = (*(volatile u32 *)((u32)((u32)&s1s_btl109_06063624))) + 1;
  return;
}

/* X1BTL109 0x060603A0: LIB, 7 files */
LIBSYM(X1BTL109, 0x06063628) extern u8 s1s_btl109_06063628[];
LIBSYM(X1BTL109, 0x0606362C) extern u8 s1s_btl109_0606362C[];
LIBSYM(X1BTL109, 0x06063EDC) extern u8 s1s_btl109_06063EDC[];
LIBSYM(X1BTL109, 0x060645E4) extern u8 s1s_btl109_060645E4[];
LIB(X1BTL109, 0x060603A0) void s1_btl109_060603A0(void)
{
  short sVar1;
  gh_dword dVar2;
  
  if ((*(volatile u8 *)((u32)((u32)&s1s_btl109_0606362C))) == 0) {
    sVar1 = *(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl109_06063EDC))) + MAPHDR_S12(0x46));
    dVar2 = 0xffff8000;
  }
  else {
    dVar2 = 0x8000;
    sVar1 = *(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl109_06063EDC))) + MAPHDR_S12(0x46));
  }
  ((s32 (*)())0x06043E44)
            ((*(volatile s32 *)((u32)((u32)&s1s_btl109_06063628))),sVar1 * 0x10000 + dVar2,(int)*(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl109_06063EDC))) + MAPHDR_S12(0x48)) << 0x10);
  (*(volatile s32 *)((u32)((u32)&s1s_btl109_06063628))) = (*(volatile s32 *)((u32)((u32)&s1s_btl109_06063628))) + (*(volatile s32 *)((u32)((u32)&s1s_btl109_060645E4)));
  (*(volatile u8 *)((u32)((u32)&s1s_btl109_0606362C))) = (*(volatile u8 *)((u32)((u32)&s1s_btl109_0606362C))) ^ 1;
  if ((*(volatile s32 *)((u32)((u32)&s1s_btl109_060645E4))) * 0x2aa < (*(volatile s32 *)((u32)((u32)&s1s_btl109_06063628)))) {
    (*(volatile s32 *)((u32)((u32)&s1s_btl109_06063628))) = 0;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL111 ---- */
extern gh_undefined4 s1_btl111_0605E86C(void);
/* X1BTL111 0x0605E86C: LIB, 2 files */
LIBSYM(X1BTL111, 0x0605EE50) extern u8 s1s_btl111_0605EE50[];
LIB(X1BTL111, 0x0605E86C) gh_undefined4 s1_btl111_0605E86C(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&s1s_btl111_0605EE50))();
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL114 ---- */
extern void s1_btl114_0605EF00(int param_1,int param_2);
extern void s1_btl114_06060880(void);
extern void s1_btl114_060608C8(void);
extern void s1_btl114_06060A20(int param_1,gh_uint param_2);
extern void s1_btl114_0606178C(void);
extern void s1_btl114_06061C94(gh_undefined4 param_1,gh_uint param_2);
/* X1BTL114 0x0605EF00: LIB, 2 files */
LIB(X1BTL114, 0x0605EF00) void s1_btl114_0605EF00(int param_1,int param_2)
{
  *(gh_undefined1 *)(param_2 * 0x80 + param_1 * 2 + 0x60b6001) = 0;
  *(gh_undefined1 *)(param_2 * 0x40 + param_1 + 0x60b8000) = 0x32;
  return;
}

/* X1BTL114 0x06060880: LIB, 2 files */
LIBSYM(X1BTL114, 0x06065368) extern u8 s1s_btl114_06065368[];
LIBSYM(X1BTL114, 0x060669C0) extern u8 s1s_btl114_060669C0[];
LIB(X1BTL114, 0x06060880) void s1_btl114_06060880(void)
{
  ((s32 (*)())0x06043E44)
            ((int)*(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl114_060669C0))) + MAPHDR_S12(0x44)) << 0x10,
             (int)*(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl114_060669C0))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s1s_btl114_06065368))));
  (*(volatile s32 *)((u32)((u32)&s1s_btl114_06065368))) = (*(volatile s32 *)((u32)((u32)&s1s_btl114_06065368))) + -0x1999;
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s1s_btl114_06065368)))) {
    (*(volatile s32 *)((u32)((u32)&s1s_btl114_06065368))) = 0;
  }
  return;
}

/* X1BTL114 0x060608C8: LIB, 2 files */
LIBSYM(X1BTL114, 0x06061364) extern u8 s1s_btl114_06061364[];
LIBSYM(X1BTL114, 0x060613E4) extern u8 s1s_btl114_060613E4[];
LIBSYM(X1BTL114, 0x06061454) extern s32 s1s_btl114_06061454();   /* a function, named so (not the name above + an offset) so that relinking moves it (9 Nov 2026) */
LIBSYM(X1BTL114, 0x06065340) extern u8 s1s_btl114_06065340[];
LIBSYM(X1BTL114, 0x06065354) extern u8 s1s_btl114_06065354[];
LIBSYM(X1BTL114, 0x0606536C) extern u8 s1s_btl114_0606536C[];
LIBSYM(X1BTL114, 0x060669B8) extern u8 s1s_btl114_060669B8[];
LIBSYM(X1BTL114, 0x060669BC) extern u8 s1s_btl114_060669BC[];
LIBSYM(X1BTL114, 0x060669C0) extern u8 s1s_btl114_060669C0[];
LIBSYM(X1BTL114, 0x060669C4) extern u8 s1s_btl114_060669C4[];
LIB(X1BTL114, 0x060608C8) void s1_btl114_060608C8(void)
{
  (*(char *volatile *)((u32)((u32)&s1s_btl114_060669C0))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s1s_btl114_060669C0))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s1s_btl114_060669C0))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl114_060669BC))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl114_060669B8))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl114_060669BC))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl114_060669B8))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl114_06061364))();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x01') {
    ((s32 (*)())((u32)&s1s_btl114_060613E4))(((u32)((u32)&s1s_btl114_06065340)));
    (*(volatile u32 *)((u32)((u32)&s1s_btl114_060669C4))) = 1;
    s1_btl114_06060A20(0x61,0x78);
    s1_btl114_06060A20(0x5f,0x78);
    s1_btl114_06060A20(99,0x78);
    s1_btl114_06060A20(0x67,0x78);
    s1_btl114_06060A20(0x65,0x78);
    s1_btl114_06060A20(0x69,0x78);
    s1_btl114_06060A20(0x6b,0x78);
    s1_btl114_06060A20(0x6d,0x78);
    s1_btl114_06060A20(0x71,0x78);
    s1_btl114_06060A20(0x6f,0x78);
    s1_btl114_06060A20(0x77,0x78);
    s1_btl114_06060A20(0x79,0x78);
    s1_btl114_06060A20(0x81,0x78);
    ((s32 (*)())0x06043D24)(((u32)((u32)&s1s_btl114_0606536C)));
  }
  else if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    ((s32 (*)())((u32)&s1s_btl114_060613E4))(((u32)((u32)&s1s_btl114_06065354)));
    (*(volatile u32 *)((u32)((u32)&s1s_btl114_060669C4))) = 4;
  }
  return;
}

/* X1BTL114 0x06060A20: LIB, 2 files */
LIBSYM(X1BTL114, 0x060669BC) extern u8 s1s_btl114_060669BC[];
LIB(X1BTL114, 0x06060A20) void s1_btl114_06060A20(int param_1,gh_uint param_2)
{
  int iVar1;
  int *piVar2;
  gh_ushort *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  gh_ushort *puVar7;
  
  iVar5 = 0;
  piVar2 = (int *)((*(volatile u32 *)((u32)((u32)&s1s_btl114_060669BC))) + param_1 * 0x3c);
  do {
    iVar4 = *(int *)(*piVar2 + 0xc);
    iVar6 = 0;
    iVar1 = *(int *)(*piVar2 + 0x10);
    if (0 < iVar4) {
      puVar3 = (gh_ushort *)(iVar1 + 4);
      puVar7 = (gh_ushort *)(iVar1 + 2);
      do {
        if (*puVar7 == param_2) {
          *puVar3 = *puVar3 | 0x40;
        }
        puVar3 = puVar3 + 6;
        iVar6 = iVar6 + 1;
        puVar7 = puVar7 + 6;
      } while (iVar6 < iVar4);
    }
    iVar5 = iVar5 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar5 < 8);
  return;
}

/* X1BTL114 0x0606178C: LIB, 2 files */
LIBSYM(X1BTL114, 0x06065584) extern u8 s1s_btl114_06065584[];
LIB(X1BTL114, 0x0606178C) void s1_btl114_0606178C(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  gh_ushort uVar3;
  int iVar4;
  int iVar5;
  gh_uint uVar6;
  gh_uint uVar7;
  
  iVar5 = 0;
  do {
    uVar7 = 0;
    do {
      if (iVar5 == 0) {
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 7;
        }
        uVar6 = ((int)uVar1 >> 3) + 0x17;
        if (0x1f < (int)uVar6) {
          uVar6 = 0x1f;
        }
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        iVar4 = (int)uVar1 >> 2;
        if (0x1f < iVar4) {
          iVar4 = 0x1f;
        }
        uVar3 = (gh_ushort)iVar4;
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        uVar1 = ((int)uVar1 >> 2) + (uVar7 & 1) + 2;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
LAB_060618f4:
        uVar3 = (gh_ushort)((uVar6 & 0x1f) << 10) | (gh_ushort)((uVar1 & 0x1f) << 5) | uVar3 & 0x1f |
                0x8000;
      }
      else {
        if (iVar5 == 1) {
          uVar1 = uVar7 - 0x40;
        }
        else {
          uVar1 = 0x75 - uVar7;
        }
        uVar3 = 0;
        if ((-1 < (int)uVar1) && ((0x31 < (int)uVar1 || ((uVar1 & 8) != 0)))) {
          uVar6 = uVar1;
          if ((int)uVar1 < 0) {
            uVar6 = uVar1 + 3;
          }
          uVar6 = ((int)uVar6 >> 2) + 0x19;
          if (0x1f < (int)uVar6) {
            uVar6 = 0x1f;
          }
          uVar2 = uVar1;
          if ((int)uVar1 < 0) {
            uVar2 = uVar1 + 3;
          }
          iVar4 = (int)uVar2 >> 2;
          if (0x17 < iVar4) {
            iVar4 = 0x17;
          }
          uVar3 = (gh_ushort)iVar4;
          uVar2 = uVar1;
          if ((int)uVar1 < 0) {
            uVar2 = uVar1 + 3;
          }
          uVar1 = ((int)uVar2 >> 2) + (uVar1 & 1) + 3;
          if (0x19 < (int)uVar1) {
            uVar1 = 0x19;
          }
          goto LAB_060618f4;
        }
      }
      *(gh_ushort *)(iVar5 * 0x100 + ((u32)((u32)&s1s_btl114_06065584)) + uVar7 * 2) = uVar3;
      uVar7 = uVar7 + 1;
    } while ((int)uVar7 < 0x80);
    iVar5 = iVar5 + 1;
    if (2 < iVar5) {
      return;
    }
  } while( 1 );
}

/* X1BTL114 0x06061C94: LIB, 2 files */
LIBSYM(X1BTL114, 0x06066884) extern u8 s1s_btl114_06066884[];
LIBSYM(X1BTL114, 0x060669A4) extern u8 s1s_btl114_060669A4[];
LIBSYM(X1BTL114, 0x060669A8) extern u8 s1s_btl114_060669A8[];
LIB(X1BTL114, 0x06061C94) void s1_btl114_06061C94(gh_undefined4 param_1,gh_uint param_2)
{
  int iVar1;
  gh_uint uVar2;
  int iVar3;
  
  ((s32 (*)())FN1ST(0x0600FF80))(0xf);
  iVar3 = (int)(((param_2 & 0x80000000) != 0) + param_2) >> 1;
  iVar1 = iVar3;
  if (iVar3 < 0) {
    iVar1 = iVar3 + 0x1f;
  }
  iVar3 = iVar3 + (iVar1 >> 5) * -0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A4))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A8))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x4))) = (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x4))) + iVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A8))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x8))) = (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x8))) + iVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0xC))) = (0x20 - iVar3) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A4))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x18))) = (0x1f - iVar3) * 0x40 + (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x18)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A8))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A8))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x24))) = iVar3 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x28))) = 0;
  uVar2 = param_2;
  if ((int)param_2 < 0) {
    uVar2 = param_2 + 0x1f;
  }
  iVar1 = param_2 + ((int)uVar2 >> 5) * -0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A4 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A8))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x34))) = (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x34))) + iVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A4))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x38))) = (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x38))) + iVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x3C))) = (0x20 - iVar1) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x40))) = 2;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A4 + 0x2))));
  iVar3 = (0x1f - iVar1) * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x48))) = (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x48))) + iVar3;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A8))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A4))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x58))) = 2;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x54))) = iVar1 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x60))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A4))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x64))) = ((s32 (*)())FN1ST(0x06013BEC))(0x7b);
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x64))) = (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x64))) + 0x140;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x68))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A8 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x6C))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x70))) = 3;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x74))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x78))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A8 + 0x6))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x78))) = (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x78))) + iVar3;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x7C))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A8 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x80))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A8 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x88))) = 4;
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_06066884 + 0x84))) = iVar1 * 0x20;
  ((s32 (*)())FN1ST(0x0600FF80))(0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL115 ---- */
extern void s1_btl115_0606055C(void);
extern void s1_btl115_060606C8(int *param_1,gh_uint param_2);
extern void s1_btl115_060607FC(int *param_1,int param_2);
/* X1BTL115 0x0606055C: LIB, 6 files */
LIBSYM(X1BTL115, 0x06062E00) extern u8 s1s_btl115_06062E00[];
LIB(X1BTL115, 0x0606055C) void s1_btl115_0606055C(void)
{
  gh_ushort uVar1;
  gh_uint uVar2;
  gh_uint uVar3;
  gh_ushort uVar5;
  int iVar4;
  gh_uint uVar6;
  int iVar7;
  gh_uint uVar8;
  
  iVar7 = 0;
  do {
    uVar8 = 0;
    do {
      if (iVar7 == 0) {
        uVar2 = uVar8;
        if ((int)uVar8 < 0) {
          uVar2 = uVar8 + 3;
        }
        uVar2 = ((int)uVar2 >> 2) + 3;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        uVar3 = uVar8;
        if ((int)uVar8 < 0) {
          uVar3 = uVar8 + 3;
        }
        uVar6 = ((int)uVar3 >> 2) + (uVar8 & 1) + 1;
        if (0x1f < (int)uVar6) {
          uVar6 = 0x1f;
        }
        uVar5 = (gh_ushort)((uVar2 & 0x1f) << 10) | (gh_ushort)((uVar6 & 0x1f) << 5);
        uVar1 = (gh_ushort)((int)uVar3 >> 2) & 0x1f;
      }
      else {
        uVar2 = uVar8 - 0x40;
        if ((int)uVar2 < 0) {
          uVar2 = 0;
        }
        iVar4 = uVar2 * 3;
        if (iVar4 < 0) {
          iVar4 = iVar4 + 3;
        }
        uVar3 = iVar4 >> 2;
        if (0x1f < (int)uVar3) {
          uVar3 = 0x1f;
        }
        uVar2 = (int)(((uVar2 & 0x80000000) != 0) + uVar2) >> 1 & 0x1f;
        uVar1 = (gh_ushort)uVar2;
        uVar5 = (gh_ushort)((uVar3 & 0x1f) << 10) | (gh_ushort)(uVar2 << 5);
      }
      *(gh_ushort *)(iVar7 * 0x100 + ((u32)((u32)&s1s_btl115_06062E00)) + uVar8 * 2) = uVar5 | uVar1 | 0x8000;
      uVar8 = uVar8 + 1;
    } while ((int)uVar8 < 0x80);
    iVar7 = iVar7 + 1;
  } while (iVar7 < 2);
  return;
}

/* X1BTL115 0x060606C8: LIB, 7 files */
LIB(X1BTL115, 0x060606C8) void s1_btl115_060606C8(int *param_1,gh_uint param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int a1;
  
  iVar5 = param_1[8];
  iVar6 = param_1[9];
  if (param_2 == 0) {
    for (iVar4 = 0; iVar4 < iVar5 * iVar6; iVar4 = iVar4 + 1) {
      iVar3 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar4 * 4) = ((gh_ushort)iVar3 & 0x3ff) - 2000;
      *(gh_undefined2 *)(*param_1 + iVar4 * 4 + 2) = 0;
    }
    iVar4 = 0;
    if (0 < iVar5 * iVar6) {
      do {
        iVar3 = iVar4 * 4;
        *(gh_word *)(iVar3 + param_1[5]) = 0xff;
        *(gh_word *)(param_1[5] + iVar3 + 2) = 0xb4;
        if ((iVar4 < iVar5) || (iVar5 * (iVar6 + -1) <= iVar4)) {
          *(gh_word *)(param_1[5] + iVar3 + 2) = 0xb4;
          *(gh_word *)(iVar3 + param_1[5]) = 0xf0;
        }
        iVar4 = iVar4 + 1;
      } while (iVar4 < iVar5 * iVar6);
    }
    *(gh_undefined2 *)param_1[5] = 0;
    *(gh_undefined2 *)(param_1[5] + 2) = 0x10;
    iVar5 = iVar5 * iVar6 * 4;
    *(gh_undefined2 *)(param_1[5] + iVar5 + -4) = 0;
    *(gh_undefined2 *)(iVar5 + param_1[5] + -2) = 0x10;
  }
  else {
    iVar4 = 0;
    if ((param_2 & 1) == 0) {
      do {
        iVar4 = iVar4 + 1;
        iVar3 = s1st_rand16();
        a1 = iVar5 * iVar6;
        iVar1 = s1st___sdivsi3(iVar3,a1);
        iVar2 = s1st_rand16();
        *(gh_ushort *)((iVar3 - iVar1 * a1) * 4 + *param_1 + 2) = ((gh_ushort)iVar2 & 0x1f) * 0x80 - 0x7c0
        ;
        s1st_rand16();
      } while (iVar4 < 2);
    }
  }
  return;
}

/* X1BTL115 0x060607FC: LIB, 4 files */
LIB(X1BTL115, 0x060607FC) void s1_btl115_060607FC(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  gh_uint uVar3;
  int a1;
  int iVar4;
  gh_bool bVar5;
  int iVar6;
  int iStack_28;
  
  a1 = param_1[8];
  iVar4 = param_1[9];
  if (param_2 == 0) {
    iVar2 = 0;
    bVar5 = a1 * iVar4 < 1;
    if (!bVar5) {
      do {
        iVar1 = iVar2 * 4;
        iVar2 = iVar2 + 1;
        *(gh_undefined2 *)(*param_1 + iVar1) = 0;
        *(gh_undefined2 *)(iVar1 + *param_1 + 2) = 0;
      } while (iVar2 < a1 * iVar4);
      bVar5 = a1 * iVar4 < 1;
    }
    if (!bVar5) {
      iVar2 = 0;
      do {
        iVar1 = iVar2 * 4;
        *(gh_word *)(iVar1 + param_1[5]) = 0xff;
        *(gh_word *)(param_1[5] + iVar1 + 2) = 0x80;
        if (iVar2 < a1) {
          *(gh_undefined2 *)(param_1[5] + iVar1 + 2) = 0x28;
          *(gh_undefined2 *)(iVar1 + param_1[5]) = 0x28;
        }
        if (a1 * (iVar4 + -1) <= iVar2) {
          *(gh_undefined2 *)(param_1[5] + iVar1 + 2) = 0x28;
          *(gh_word *)(iVar1 + param_1[5]) = 0xf0;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < a1 * iVar4);
    }
  }
  else {
    iStack_28 = 0;
    do {
      iVar2 = s1st_rand16();
      iVar1 = s1st___sdivsi3(iVar2,a1);
      iVar6 = a1 * (iVar4 + -1);
      uVar3 = iVar6 + (iVar2 - iVar1 * a1);
      iVar2 = s1st_rand16();
      *(gh_ushort *)(uVar3 * 4 + *param_1 + 2) = ((gh_ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar2 = s1st_rand16();
      *(gh_ushort *)((uVar3 ^ 1) * 4 + *param_1 + 2) = ((gh_ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar2 = s1st_rand16();
      iVar1 = s1st___sdivsi3(iVar2,a1);
      uVar3 = iVar6 + (iVar2 - iVar1 * a1);
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + uVar3 * 4) = ((gh_ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + (uVar3 ^ 1) * 4) = ((gh_ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iVar2 = param_2 * 2;
      iVar1 = s1st___sdivsi3(iVar2,a1);
      uVar3 = iVar6 + (iVar2 - iVar1 * a1);
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + uVar3 * 4) = ((gh_ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + (uVar3 ^ 1) * 4) = ((gh_ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iStack_28 = iStack_28 + 1;
    } while (iStack_28 < 1);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL116 ---- */
extern void s1_btl116_0605EF60(void);
/* X1BTL116 0x0605EF60: LIB, 2 files */
LIBSYM(X1BTL116, 0x0605FACC) extern u8 s1s_btl116_0605FACC[];
LIBSYM(X1BTL116, 0x0605FB4C) extern u8 s1s_btl116_0605FB4C[];
LIBSYM(X1BTL116, 0x0605FC00) extern u8 s1s_btl116_0605FC00[];
LIBSYM(X1BTL116, 0x0605FFE0) extern u8 s1s_btl116_0605FFE0[];
LIBSYM(X1BTL116, 0x06061C88) extern u8 s1s_btl116_06061C88[];
LIBSYM(X1BTL116, 0x06061D40) extern u8 s1s_btl116_06061D40[];
LIBSYM(X1BTL116, 0x060625E4) extern u8 s1s_btl116_060625E4[];
LIBSYM(X1BTL116, 0x060625E8) extern u8 s1s_btl116_060625E8[];
LIBSYM(X1BTL116, 0x060625EC) extern u8 s1s_btl116_060625EC[];
LIB(X1BTL116, 0x0605EF60) void s1_btl116_0605EF60(void)
{
  int iVar1;
  
  (*(char *volatile *)((u32)((u32)&s1s_btl116_060625EC))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s1s_btl116_060625EC))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s1s_btl116_060625EC))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl116_060625E8))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl116_060625E4))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl116_060625E8))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl116_060625E4))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl116_0605FACC))();
  ((s32 (*)())((u32)&s1s_btl116_0605FB4C))(((u32)((u32)&s1s_btl116_06061C88)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&s1s_btl116_06061D40)));
  ((s32 (*)())((u32)&s1s_btl116_0605FFE0))(0x41,0x200000);
  iVar1 = x002_flag_test(0x48f);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())((u32)&s1s_btl116_0605FC00))(0x72);
    if (iVar1 != 0) {
      *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0x4000;
    }
    iVar1 = ((s32 (*)())((u32)&s1s_btl116_0605FC00))(0x73);
    if (iVar1 != 0) {
      *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0xc000;
    }
    iVar1 = ((s32 (*)())((u32)&s1s_btl116_0605FC00))(0x74);
    if (iVar1 != 0) {
      *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0x4000;
    }
    iVar1 = ((s32 (*)())((u32)&s1s_btl116_0605FC00))(0x75);
    if (iVar1 != 0) {
      *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0xc000;
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL118 ---- */
extern void s1_btl118_06060898(int *param_1,int param_2);
/* X1BTL118 0x06060898: LIB, 4 files */
LIB(X1BTL118, 0x06060898) void s1_btl118_06060898(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  gh_uint uVar6;
  int a1;
  int iVar7;
  gh_bool bVar8;
  int iVar9;
  int iStack_24;
  
  a1 = param_1[8];
  iVar7 = param_1[9];
  if (param_2 == 0) {
    iVar9 = a1 * iVar7;
    iVar3 = 0;
    bVar8 = iVar9 < 1;
    if (!bVar8) {
      iVar5 = 0;
      do {
        iVar4 = iVar3 * 4;
        iVar3 = iVar3 + 1;
        iVar2 = *param_1;
        iVar1 = s1st___sdivsi3(iVar5,iVar9);
        *(short *)(iVar2 + iVar4) = (short)iVar1;
        *(gh_undefined2 *)(*param_1 + iVar4 + 2) = 0;
        iVar5 = iVar5 + 0x1000;
      } while (iVar3 < iVar9);
      bVar8 = a1 * iVar7 < 1;
    }
    iVar9 = 0;
    if (!bVar8) {
      do {
        iVar3 = iVar9 * 4;
        *(gh_word *)(iVar3 + param_1[5]) = 0xff;
        *(gh_word *)(param_1[5] + iVar3 + 2) = 0x80;
        if (iVar9 < a1) {
          *(gh_undefined2 *)(param_1[5] + iVar3 + 2) = 0x28;
          *(gh_undefined2 *)(iVar3 + param_1[5]) = 0x28;
        }
        if (a1 * (iVar7 + -1) <= iVar9) {
          *(gh_undefined2 *)(param_1[5] + iVar3 + 2) = 0x28;
          *(gh_word *)(iVar3 + param_1[5]) = 0xf0;
        }
        iVar9 = iVar9 + 1;
      } while (iVar9 < a1 * iVar7);
    }
  }
  else {
    iStack_24 = 0;
    do {
      iVar9 = s1st_rand16();
      iVar3 = s1st___sdivsi3(iVar9,a1);
      iVar5 = a1 * (iVar7 + -1);
      uVar6 = (iVar9 - iVar3 * a1) + iVar5;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(uVar6 * 4 + *param_1 + 2) = ((gh_ushort)iVar9 & 0x1f) * 0x80 - 0x7c0;
      iVar9 = s1st_rand16();
      *(gh_ushort *)((uVar6 ^ 1) * 4 + *param_1 + 2) = ((gh_ushort)iVar9 & 0x1f) * 0x80 - 0x7c0;
      iVar9 = s1st_rand16();
      iVar3 = s1st___sdivsi3(iVar9,a1);
      uVar6 = (iVar9 - iVar3 * a1) + iVar5;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + uVar6 * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + (uVar6 ^ 1) * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iVar9 = param_2 * 2;
      iVar3 = s1st___sdivsi3(iVar9,a1);
      uVar6 = (iVar9 - iVar3 * a1) + iVar5;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + uVar6 * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + (uVar6 ^ 1) * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iStack_24 = iStack_24 + 1;
    } while (iStack_24 < 1);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL121 ---- */
extern gh_undefined4 s1_btl121_0605EC14(void);
extern void s1_btl121_0605FA58(void);
extern void s1_btl121_0605FF0C(gh_undefined4 param_1,gh_uint param_2);
extern void s1_btl121_060600D4(void);
/* X1BTL121 0x0605EC14: LIB, 5 files */
LIBSYM(X1BTL121, 0x0605EB88) extern u8 s1s_btl121_0605EB88[];
LIBSYM(X1BTL121, 0x0605F634) extern u8 s1s_btl121_0605F634[];
LIBSYM(X1BTL121, 0x0606028C) extern u8 s1s_btl121_0606028C[];
LIB(X1BTL121, 0x0605EC14) gh_undefined4 s1_btl121_0605EC14(void)
{
  ((s32 (*)())((u32)&s1s_btl121_0605EB88))();
  s1st_task_add(((u32)((u32)&s1s_btl121_0605F634)),0x100);
  s1st_task_add(((u32)((u32)&s1s_btl121_0606028C)),10);
  s1_btl121_060600D4();
  return 0;
}

/* X1BTL121 0x0605FA58: LIB, 2 files */
LIBSYM(X1BTL121, 0x06061E4C) extern u8 s1s_btl121_06061E4C[];
LIB(X1BTL121, 0x0605FA58) void s1_btl121_0605FA58(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  gh_ushort uVar3;
  gh_uint uVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = 0;
  do {
    uVar4 = 0;
    do {
      if (iVar5 == 0) {
        uVar1 = uVar4;
        if ((int)uVar4 < 0) {
          uVar1 = uVar4 + 3;
        }
        uVar1 = ((int)uVar1 >> 2) + 7;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar2 = uVar4;
        if ((int)uVar4 < 0) {
          uVar2 = uVar4 + 3;
        }
        iVar6 = (int)uVar2 >> 2;
        if (0x1f < iVar6) {
          iVar6 = 0x1f;
        }
        uVar2 = uVar4;
        if ((int)uVar4 < 0) {
          uVar2 = uVar4 + 3;
        }
        uVar2 = ((int)uVar2 >> 2) + (uVar4 & 1) + 2;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        uVar3 = (gh_ushort)((uVar1 & 0x1f) << 10) | (gh_ushort)((uVar2 & 0x1f) << 5) |
                (gh_ushort)iVar6 & 0x1f | 0x8000;
      }
      else {
        if (iVar5 == 1) {
          uVar1 = uVar4 - 0x40;
        }
        else {
          uVar1 = 0x75 - uVar4;
        }
        uVar3 = 0;
        if (((-1 < (int)uVar1) && (uVar3 = 0xffff, (int)uVar1 < 0x32)) && ((uVar1 & 8) == 0)) {
          uVar3 = 0;
        }
      }
      *(gh_ushort *)(iVar5 * 0x100 + ((u32)((u32)&s1s_btl121_06061E4C)) + uVar4 * 2) = uVar3;
      uVar4 = uVar4 + 1;
    } while ((int)uVar4 < 0x80);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 3);
  return;
}

/* X1BTL121 0x0605FF0C: LIB, 2 files */
LIBSYM(X1BTL121, 0x0606494C) extern u8 s1s_btl121_0606494C[];
LIBSYM(X1BTL121, 0x06065734) extern u8 s1s_btl121_06065734[];
LIBSYM(X1BTL121, 0x0606573A) extern u8 s1s_btl121_0606573A[];
LIB(X1BTL121, 0x0605FF0C) void s1_btl121_0605FF0C(gh_undefined4 param_1,gh_uint param_2)
{
  gh_uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  ((s32 (*)())FN1ST(0x0600FF80))(0xf);
  uVar1 = param_2;
  if ((int)param_2 < 0) {
    uVar1 = param_2 + 3;
  }
  iVar3 = (int)uVar1 >> 2;
  iVar2 = iVar3;
  if (iVar3 < 0) {
    iVar2 = iVar3 + 0x1f;
  }
  iVar3 = iVar3 + (iVar2 >> 5) * -0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl121_06065734))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl121_0606573A))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x4))) = (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x4))) + iVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl121_0606573A))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x8))) = (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x8))) + iVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0xC))) = (0x20 - iVar3) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl121_06065734))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x18))) = (0x1f - iVar3) * 0x40 + (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x18)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl121_0606573A))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl121_0606573A))));
  iVar4 = (int)(((param_2 & 0x80000000) != 0) + param_2) >> 1;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x24))) = iVar3 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x28))) = 0;
  iVar2 = iVar4;
  if (iVar4 < 0) {
    iVar2 = iVar4 + 0x1f;
  }
  iVar4 = iVar4 + (iVar2 >> 5) * -0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl121_06065734 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl121_0606573A))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x34))) = (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x34))) + iVar4 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))(0x53);
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x38))) = (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x38))) + iVar4 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x3C))) = (0x20 - iVar4) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x40))) = 2;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl121_06065734 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x48))) = (0x1f - iVar4) * 0x40 + (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x48)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl121_0606573A))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))(0x53);
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x54))) = iVar4 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x58))) = 2;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x60))) = ((s32 (*)())FN1ST(0x06013BEC))(0x53);
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x64))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl121_06065734 + 0x4))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x68))) = ((s32 (*)())FN1ST(0x06013BEC))(0x54);
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x6C))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x70))) = 4;
  (*(volatile u32 *)((u32)((u32)&s1s_btl121_0606494C + 0x74))) = 0;
  ((s32 (*)())FN1ST(0x0600FF80))(0);
  return;
}

/* X1BTL121 0x060600D4: LIB, 2 files */
LIBSYM(X1BTL121, 0x0605FBC0) extern u8 s1s_btl121_0605FBC0[];
LIBSYM(X1BTL121, 0x06061BEC) extern u8 s1s_btl121_06061BEC[];
LIBSYM(X1BTL121, 0x06061C64) extern u8 s1s_btl121_06061C64[];
LIBSYM(X1BTL121, 0x0606494C) extern u8 s1s_btl121_0606494C[];
LIBSYM(X1BTL121, 0x06065734) extern u8 s1s_btl121_06065734[];
LIB(X1BTL121, 0x060600D4) void s1_btl121_060600D4(void)
{
  gh_uint uVar1;
  int iVar2;
  gh_dword dVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = 0;
  do {
    uVar1 = s1st_vdp1_slot_find_free();
    *(short *)(iVar4 * 2 + ((u32)((u32)&s1s_btl121_06065734))) = (short)uVar1;
    s1st_vdp1_slot_alloc(uVar1 & 0xffff,0x20,0x20,1,0,0x10);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 4);
  iVar4 = 0;
  dVar3 = ((u32)((u32)&s1s_btl121_06061C64));
  iVar5 = 0;
  do {
    ((s32 (*)())FN1ST(0x06015174))(0x11,iVar5 + ((u32)((u32)&s1s_btl121_06061BEC)),((u32)((u32)&s1s_btl121_0605FBC0)),1);
    iVar2 = ((s32 (*)())FN1ST(0x06013BEC))((int)*(gh_undefined2 *)(iVar4 * 2 + ((u32)((u32)&s1s_btl121_06065734))));
    *(int *)(dVar3 + 0x30) = iVar2;
    ((s32 (*)())FN1ST(0x060152A0))(0x22,dVar3,0);
    dVar3 = dVar3 + 0x3c;
    iVar4 = iVar4 + 1;
    iVar5 = iVar5 + 0x28;
  } while (2 >= iVar4);
  ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s1s_btl121_0606494C)),((u32)(&s1_btl121_0605FF0C)),((s32)(2 < iVar4)));
  iVar4 = 1;
  dVar3 = ((u32)((u32)&s1s_btl121_0606494C));
  do {
    *(gh_undefined4 *)(dVar3 + 0x2c) = 0;
    ((s32 (*)())FN1ST(0x060152A0))(0x33,dVar3 + 0x18,0);
    iVar4 = iVar4 + 1;
    dVar3 = dVar3 + 0x18;
  } while (iVar4 < 5);
  s1_btl121_0605FA58();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL122 ---- */
extern void s1_btl122_0605FE94(void);
extern gh_uint s1_btl122_0605FF10(void);
extern gh_undefined4 s1_btl122_0605FFCC(void);
extern void s1_btl122_06060378(void);
extern void s1_btl122_06060448(int *param_1,int param_2);
extern void s1_btl122_06060640(void);
extern gh_uint s1_btl122_0606150C(short param_1);
/* X1BTL122 0x0605FE94: LIB, 3 files */
LIBSYM(X1BTL122, 0x0606008C) extern u8 s1s_btl122_0606008C[];
LIBSYM(X1BTL122, 0x06064630) extern u8 s1s_btl122_06064630[];
LIBSYM(X1BTL122, 0x06064634) extern u8 s1s_btl122_06064634[];
LIBSYM(X1BTL122, 0x06064638) extern u8 s1s_btl122_06064638[];
LIBSYM(X1BTL122, 0x0606546C) extern u8 s1s_btl122_0606546C[];
LIB(X1BTL122, 0x0605FE94) void s1_btl122_0605FE94(void)
{
  (*(volatile s16 *)((u32)((u32)&s1s_btl122_06064630))) = (*(volatile s16 *)((u32)((u32)&s1s_btl122_06064630))) + 1;
  ((s32 (*)())0x06043E44)((*(volatile s32 *)((u32)((u32)&s1s_btl122_06064638))),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl122_0606546C))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s1s_btl122_06064634))));
  (*(volatile s32 *)((u32)((u32)&s1s_btl122_06064634))) = (*(volatile s32 *)((u32)((u32)&s1s_btl122_06064634))) + 0x2666;
  (*(volatile s32 *)((u32)((u32)&s1s_btl122_06064638))) = (*(volatile s32 *)((u32)((u32)&s1s_btl122_06064638))) + 0x6666;
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s1s_btl122_06064634)))) {
    (*(volatile s32 *)((u32)((u32)&s1s_btl122_06064634))) = 0;
  }
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s1s_btl122_06064638)))) {
    (*(volatile s32 *)((u32)((u32)&s1s_btl122_06064638))) = 0;
  }
  ((s32 (*)())((u32)&s1s_btl122_0606008C))(0xcccc);
  return;
}

/* X1BTL122 0x0605FF10: LIB, 2 files */
LIBSYM(X1BTL122, 0x06060020) extern u8 s1s_btl122_06060020[];
LIBSYM(X1BTL122, 0x060610E4) extern u8 s1s_btl122_060610E4[];
LIBSYM(X1BTL122, 0x06061164) extern u8 s1s_btl122_06061164[];
LIBSYM(X1BTL122, 0x06064608) extern u8 s1s_btl122_06064608[];
LIBSYM(X1BTL122, 0x0606461C) extern u8 s1s_btl122_0606461C[];
LIBSYM(X1BTL122, 0x0606463C) extern u8 s1s_btl122_0606463C[];
LIBSYM(X1BTL122, 0x06065464) extern u8 s1s_btl122_06065464[];
LIBSYM(X1BTL122, 0x06065468) extern u8 s1s_btl122_06065468[];
LIBSYM(X1BTL122, 0x0606546C) extern u8 s1s_btl122_0606546C[];
LIB(X1BTL122, 0x0605FF10) gh_uint s1_btl122_0605FF10(void)
{
  gh_uint uVar1;
  gh_code *pcVar2;
  gh_dword dVar3;
  
  (*(char *volatile *)((u32)((u32)&s1s_btl122_0606546C))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s1s_btl122_0606546C))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s1s_btl122_0606546C))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl122_06065468))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl122_06065464))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl122_06065468))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl122_06065464))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl122_060610E4))();
  uVar1 = (gh_uint)*(gh_byte *)((*(volatile u32 *)0x0602A054) + 0x101);
  if (uVar1 == 1) {
    ((s32 (*)())((u32)&s1s_btl122_06061164))(((u32)((u32)&s1s_btl122_06064608)));
    ((s32 (*)())((u32)&s1s_btl122_06060020))(0x106,0xc0000);
    dVar3 = ((u32)((u32)&s1s_btl122_0606463C));
    pcVar2 = (gh_code *)0x6043d24;
  }
  else {
    if (uVar1 != 4) {
      return uVar1;
    }
    dVar3 = ((u32)((u32)&s1s_btl122_0606461C));
    pcVar2 = (gh_code *)((u32)((u32)&s1s_btl122_06061164));
  }
  uVar1 = (*pcVar2)(dVar3);
  return uVar1;
}

/* X1BTL122 0x0605FFCC: LIB, 2 files */
LIBSYM(X1BTL122, 0x060600EC) extern u8 s1s_btl122_060600EC[];
LIBSYM(X1BTL122, 0x060611D4) extern u8 s1s_btl122_060611D4[];
LIB(X1BTL122, 0x0605FFCC) gh_undefined4 s1_btl122_0605FFCC(void)
{
  s1_btl122_0605FF10();
  s1st_task_add(((u32)((u32)&s1s_btl122_060611D4)),0x100);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x01') {
    s1st_task_add(((u32)((u32)&s1s_btl122_060600EC)),10);
    s1_btl122_06060640();
  }
  return 0;
}

/* X1BTL122 0x06060378: LIB, 2 files */
LIBSYM(X1BTL122, 0x060647F4) extern u8 s1s_btl122_060647F4[];
LIB(X1BTL122, 0x06060378) void s1_btl122_06060378(void)
{
  int iVar1;
  gh_uint uVar2;
  int iVar3;
  gh_uint uVar4;
  gh_ushort uVar5;
  int iVar6;
  gh_ushort *puVar7;
  int iVar8;
  gh_ushort *puVar9;
  int iVar10;
  
  iVar6 = 0;
  puVar9 = (gh_ushort *)((u32)((u32)&s1s_btl122_060647F4));
  do {
    iVar8 = 0;
    puVar7 = puVar9;
    do {
      if (iVar6 == 0) {
        uVar5 = 0xffff;
        if (((int)(iVar8 - 0x40U) < 0x29) || ((iVar8 - 0x40U & 4) != 0)) goto LAB_0606041a;
        *puVar7 = 0;
      }
      else {
        iVar1 = iVar8 + -0x48;
        if (iVar1 < 0) {
          iVar1 = 0;
        }
        iVar10 = iVar1 * 9;
        iVar3 = iVar10;
        if (iVar10 < 0) {
          iVar3 = iVar10 + 0xf;
        }
        iVar3 = iVar3 >> 4;
        if (0x1f < iVar3) {
          iVar3 = 0x1f;
        }
        if (iVar10 < 0) {
          iVar10 = iVar10 + 0xf;
        }
        uVar4 = iVar10 >> 4;
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        iVar1 = iVar1 * 0xc;
        if (iVar1 < 0) {
          iVar1 = iVar1 + 0xf;
        }
        uVar2 = iVar1 >> 4;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        uVar5 = (gh_ushort)((uVar2 & 0x1f) << 10) | (gh_ushort)((uVar4 & 0x1f) << 5) |
                (gh_ushort)iVar3 & 0x1f | 0x8000;
LAB_0606041a:
        *puVar7 = uVar5;
      }
      iVar8 = iVar8 + 1;
      puVar7 = puVar7 + 1;
    } while (0x7f >= iVar8);
    puVar9 = puVar9 + 0x80;
    iVar6 = iVar6 + 1;
    if ((int)(gh_uint)(0x7f < iVar8) < iVar6) {
      return;
    }
  } while( 1 );
}

/* X1BTL122 0x06060448: LIB, 2 files */
LIB(X1BTL122, 0x06060448) void s1_btl122_06060448(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  gh_uint uVar6;
  int a1;
  int iVar7;
  gh_bool bVar8;
  int iVar9;
  int iStack_24;
  
  a1 = param_1[8];
  iVar7 = param_1[9];
  if (param_2 == 0) {
    iVar9 = a1 * iVar7;
    iVar3 = 0;
    bVar8 = iVar9 < 1;
    if (!bVar8) {
      iVar5 = 0;
      do {
        iVar4 = iVar3 * 4;
        iVar3 = iVar3 + 1;
        iVar2 = *param_1;
        iVar1 = s1st___sdivsi3(iVar5,iVar9);
        *(short *)(iVar2 + iVar4) = (short)iVar1;
        *(gh_undefined2 *)(*param_1 + iVar4 + 2) = 0;
        iVar5 = iVar5 + 0x1000;
      } while (iVar3 < iVar9);
      bVar8 = a1 * iVar7 < 1;
    }
    iVar9 = 0;
    if (!bVar8) {
      do {
        iVar3 = iVar9 * 4;
        *(gh_word *)(iVar3 + param_1[5]) = 0xff;
        *(gh_undefined2 *)(param_1[5] + iVar3 + 2) = 0x40;
        if (iVar9 < a1) {
          *(gh_undefined2 *)(param_1[5] + iVar3 + 2) = 0x28;
          *(gh_undefined2 *)(iVar3 + param_1[5]) = 0x28;
        }
        if (a1 * (iVar7 + -1) <= iVar9) {
          *(gh_undefined2 *)(param_1[5] + iVar3 + 2) = 0x28;
          *(gh_word *)(iVar3 + param_1[5]) = 0xf0;
        }
        iVar9 = iVar9 + 1;
      } while (iVar9 < a1 * iVar7);
    }
  }
  else {
    iStack_24 = 0;
    do {
      iVar9 = s1st_rand16();
      iVar3 = s1st___sdivsi3(iVar9,a1);
      iVar5 = a1 * (iVar7 + -1);
      uVar6 = (iVar9 - iVar3 * a1) + iVar5;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(uVar6 * 4 + *param_1 + 2) = ((gh_ushort)iVar9 & 0x1f) * 0x80 - 0x7c0;
      iVar9 = s1st_rand16();
      *(gh_ushort *)((uVar6 ^ 1) * 4 + *param_1 + 2) = ((gh_ushort)iVar9 & 0x1f) * 0x80 - 0x7c0;
      iVar9 = s1st_rand16();
      iVar3 = s1st___sdivsi3(iVar9,a1);
      uVar6 = (iVar9 - iVar3 * a1) + iVar5;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + uVar6 * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + (uVar6 ^ 1) * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iVar9 = param_2 * 2;
      iVar3 = s1st___sdivsi3(iVar9,a1);
      uVar6 = (iVar9 - iVar3 * a1) + iVar5;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + uVar6 * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + (uVar6 ^ 1) * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iStack_24 = iStack_24 + 1;
    } while (iStack_24 < 1);
  }
  return;
}

/* X1BTL122 0x06060640: LIB, 2 files */
LIBSYM(X1BTL122, 0x06064654) extern u8 s1s_btl122_06064654[];
LIBSYM(X1BTL122, 0x0606467C) extern u8 s1s_btl122_0606467C[];
LIBSYM(X1BTL122, 0x060647E4) extern u8 s1s_btl122_060647E4[];
LIBSYM(X1BTL122, 0x060652F4) extern u8 s1s_btl122_060652F4[];
LIB(X1BTL122, 0x06060640) void s1_btl122_06060640(void)
{
  int iVar1;
  gh_dword a1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  s1_btl122_06060378();
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s1s_btl122_06064654)),((u32)(&s1_btl122_06060448)),1);
  iVar3 = 0;
  do {
    ((s32 (*)())FN1ST(0x060152A0))(0x22,iVar3 + ((u32)((u32)&s1s_btl122_0606467C)),0);
    iVar1 = ((s32 (*)())FN1ST(0x06013BEC))((int)*(gh_undefined2 *)(iVar2 * 2 + ((u32)((u32)&s1s_btl122_060647E4))));
    *(int *)((int)&(*(volatile u32 *)((u32)((u32)&s1s_btl122_0606467C + 0x30))) + iVar3) = iVar1;
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x3c;
  } while (iVar2 < 1);
  iVar2 = 0;
  a1 = ((u32)((u32)&s1s_btl122_060652F4));
  do {
    *(gh_undefined4 *)(a1 + 0x10) = 2;
    *(gh_undefined4 *)(a1 + 0x14) = 1;
    ((s32 (*)())FN1ST(0x060152A0))(0x33,a1,0);
    iVar2 = iVar2 + 1;
    a1 = a1 + 0x18;
  } while (iVar2 < 2);
  (*(volatile u32 *)((u32)((u32)&s1s_btl122_060652F4))) = ((s32 (*)())FN1ST(0x06013BEC))(0x4b);
  (*(volatile u32 *)((u32)((u32)&s1s_btl122_060652F4 + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))(0x4d);
  (*(volatile u32 *)((u32)((u32)&s1s_btl122_060652F4 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0x19);
  (*(volatile u32 *)((u32)((u32)&s1s_btl122_060652F4 + 0xC))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s1s_btl122_060652F4 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))(0x4c);
  (*(volatile u32 *)((u32)((u32)&s1s_btl122_060652F4 + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))(0x4d);
  (*(volatile u32 *)((u32)((u32)&s1s_btl122_060652F4 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0x48);
  (*(volatile u32 *)((u32)((u32)&s1s_btl122_060652F4 + 0x24))) = 0x400;
  return;
}

/* X1BTL122 0x0606150C: LIB, 2 files */
LIBSYM(X1BTL122, 0x060647EC) extern u8 s1s_btl122_060647EC[];
LIB(X1BTL122, 0x0606150C) gh_uint s1_btl122_0606150C(short param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  short sVar3;
  int iVar1;
  gh_uint uVar2;
  int iVar4;
  int iVar5;
  int iVar6;
  
  sVar3 = bank_s1_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar6 = (int)sVar3;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x18) == 0x16) {
    iVar1 = x002_flag_test(0x42d);
    iVar5 = 0;
    if (iVar1 == 0) {
      if (0 < iVar6) {
        do {
          iVar1 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar5]);
          iVar4 = 0;
          do {
            if (*(short *)(iVar4 * 2 + iVar1 + 0x30) == param_1) {
LAB_060615dc:
              uVar2 = x002_flag_set(0x290);
              return uVar2;
            }
            iVar4 = (int)(short)((short)iVar4 + 1);
          } while (iVar4 < 4);
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < iVar6);
      }
      goto LAB_06061650;
    }
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x18) == 0x1b) {
    iVar1 = x002_flag_test(0x521);
    iVar5 = 0;
    if (iVar1 == 0) {
      if (0 < iVar6) {
        do {
          iVar1 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar5]);
          iVar4 = 0;
          do {
            if (*(short *)(iVar4 * 2 + iVar1 + 0x30) == param_1) goto LAB_060615dc;
            iVar4 = (int)(short)((short)iVar4 + 1);
          } while (iVar4 < 4);
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < iVar6);
      }
      goto LAB_06061650;
    }
  }
  if (((*(short *)((*(volatile u32 *)0x0602A054) + 0x18) != 0x1b) &&
      (iVar1 = 0, *(short *)((*(volatile u32 *)0x0602A054) + 0x18) != 0x16)) && (0 < iVar6)) {
    do {
      iVar5 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar1]);
      uVar2 = 0;
      do {
        if (*(short *)(uVar2 * 2 + iVar5 + 0x30) == param_1) {
          return uVar2;
        }
        uVar2 = (gh_uint)(short)((short)uVar2 + 1);
      } while ((int)uVar2 < 4);
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < iVar6);
  }
LAB_06061650:
  iVar6 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar6);
    if ((*(short *)((*(volatile u32 *)0x0602A054) + 0x18) == 0x1b) || (*(short *)((*(volatile u32 *)0x0602A054) + 0x18) == 0x16)) {
      iVar5 = 0;
      do {
        if (MON_LEGACY((char *)iVar1) == *(char *)(iVar5 + ((u32)((u32)&s1s_btl122_060647EC)))) {
          *(gh_undefined1 *)(iVar1 + 0x98) = 0;
          *(gh_undefined1 *)(iVar1 + 0x99) = 0;
          *(gh_undefined2 *)(iVar1 + 0x82) = 0;
        }
        iVar5 = (int)(short)((short)iVar5 + 1);
      } while (iVar5 < 6);
    }
    uVar2 = (gh_uint)*(gh_byte *)(iVar1 + 0x97);
    if (uVar2 != 9) {
      uVar2 = (gh_uint)*(gh_byte *)(iVar1 + 0x98);
      if (uVar2 == 4) {
        *(gh_byte *)(iVar1 + 0x98) = 0;
        *(gh_undefined1 *)(iVar1 + 0x99) = 0;
        uVar2 = 0x82;
        *(gh_undefined2 *)(iVar1 + 0x82) = 0;
      }
    }
    iVar6 = (int)(short)((short)iVar6 + 1);
  } while (iVar6 < 0xbc);
  return uVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL123 ---- */
extern void s1_btl123_0605F76C(void);
extern gh_undefined4 s1_btl123_0605F784(void);
extern void s1_btl123_060608F4(void);
extern void s1_btl123_06060BAC(void);
/* X1BTL123 0x0605F76C: LIB, 2 files */
LIBSYM(X1BTL123, 0x06060608) extern u8 s1s_btl123_06060608[];
LIB(X1BTL123, 0x0605F76C) void s1_btl123_0605F76C(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&s1s_btl123_06060608))(0xcccc);
  return;
}

/* X1BTL123 0x0605F784: LIB, 2 files */
LIBSYM(X1BTL123, 0x06060174) extern u8 s1s_btl123_06060174[];
LIBSYM(X1BTL123, 0x060601F4) extern u8 s1s_btl123_060601F4[];
LIBSYM(X1BTL123, 0x0606059C) extern u8 s1s_btl123_0606059C[];
LIBSYM(X1BTL123, 0x06061298) extern u8 s1s_btl123_06061298[];
LIBSYM(X1BTL123, 0x06061374) extern u8 s1s_btl123_06061374[];
LIBSYM(X1BTL123, 0x060636D8) extern u8 s1s_btl123_060636D8[];
LIBSYM(X1BTL123, 0x06063762) extern u8 s1s_btl123_06063762[];
LIBSYM(X1BTL123, 0x0606379C) extern u8 s1s_btl123_0606379C[];
LIBSYM(X1BTL123, 0x060637D0) extern u8 s1s_btl123_060637D0[];
LIBSYM(X1BTL123, 0x06064494) extern u8 s1s_btl123_06064494[];
LIBSYM(X1BTL123, 0x06064498) extern u8 s1s_btl123_06064498[];
LIBSYM(X1BTL123, 0x0606449C) extern u8 s1s_btl123_0606449C[];
LIB(X1BTL123, 0x0605F784) gh_undefined4 s1_btl123_0605F784(void)
{
  int iVar1;
  gh_undefined4 uVar2;
  
  (*(gh_byte *volatile *)((u32)((u32)&s1s_btl123_0606449C))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(gh_byte *volatile *)((u32)((u32)&s1s_btl123_0606449C))) & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064498))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl123_06064494))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064498))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl123_06064494))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl123_06060174))();
  ((s32 (*)())((u32)&s1s_btl123_060601F4))(((u32)((u32)&s1s_btl123_0606379C)));
  ((s32 (*)())((u32)&s1s_btl123_0606059C))(0x106,0xc0000);
  ((s32 (*)())0x06043D24)(((u32)((u32)&s1s_btl123_060637D0)));
  iVar1 = x002_flag_test(0x280);
  uVar2 = 0;
  if (iVar1 != 0) {
    ((s32 (*)())((u32)&s1s_btl123_06061298))(((u32)((u32)&s1s_btl123_060636D8)));
    uVar2 = ((s32 (*)())((u32)&s1s_btl123_06061374))(((u32)((u32)&s1s_btl123_06063762)));
  }
  return uVar2;
}

/* X1BTL123 0x060608F4: LIB, 2 files */
LIBSYM(X1BTL123, 0x06063908) extern u8 s1s_btl123_06063908[];
LIB(X1BTL123, 0x060608F4) void s1_btl123_060608F4(void)
{
  gh_uint uVar1;
  int iVar2;
  int iVar3;
  gh_uint uVar4;
  gh_ushort uVar5;
  int iVar6;
  gh_ushort *puVar7;
  int iVar8;
  gh_ushort *puVar9;
  
  iVar6 = 0;
  puVar9 = (gh_ushort *)((u32)((u32)&s1s_btl123_06063908));
  do {
    iVar8 = 0;
    puVar7 = puVar9;
    do {
      if (iVar6 == 0) {
        uVar5 = 0xffff;
        if (((int)(iVar8 - 0x40U) < 0x29) || ((iVar8 - 0x40U & 4) != 0)) goto LAB_06060986;
        *puVar7 = 0;
      }
      else {
        uVar1 = iVar8 - 0x40;
        if ((int)uVar1 < 0) {
          uVar1 = 0;
        }
        iVar3 = uVar1 * 3;
        iVar2 = iVar3;
        if (iVar3 < 0) {
          iVar2 = iVar3 + 3;
        }
        iVar2 = iVar2 >> 2;
        if (0x1f < iVar2) {
          iVar2 = 0x1f;
        }
        if (iVar3 < 0) {
          iVar3 = iVar3 + 3;
        }
        uVar4 = iVar3 >> 2;
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        uVar1 = (int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar5 = (gh_ushort)((uVar1 & 0x1f) << 10) | (gh_ushort)((uVar4 & 0x1f) << 5) |
                (gh_ushort)iVar2 & 0x1f | 0x8000;
LAB_06060986:
        *puVar7 = uVar5;
      }
      iVar8 = iVar8 + 1;
      puVar7 = puVar7 + 1;
    } while (0x7f >= iVar8);
    puVar9 = puVar9 + 0x80;
    iVar6 = iVar6 + 1;
    if ((int)(gh_uint)(0x7f < iVar8) < iVar6) {
      return;
    }
  } while( 1 );
}

/* X1BTL123 0x06060BAC: LIB, 2 files */
LIBSYM(X1BTL123, 0x060609B4) extern u8 s1s_btl123_060609B4[];
LIBSYM(X1BTL123, 0x060637E8) extern u8 s1s_btl123_060637E8[];
LIBSYM(X1BTL123, 0x06063810) extern u8 s1s_btl123_06063810[];
LIBSYM(X1BTL123, 0x06063888) extern u8 s1s_btl123_06063888[];
LIBSYM(X1BTL123, 0x06064408) extern u8 s1s_btl123_06064408[];
LIB(X1BTL123, 0x06060BAC) void s1_btl123_06060BAC(void)
{
  int iVar1;
  gh_dword a1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  s1_btl123_060608F4();
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s1s_btl123_060637E8)),((u32)((u32)&s1s_btl123_060609B4)),1);
  iVar3 = 0;
  do {
    ((s32 (*)())FN1ST(0x060152A0))(0x22,iVar3 + ((u32)((u32)&s1s_btl123_06063810)),0);
    iVar1 = ((s32 (*)())FN1ST(0x06013BEC))((int)*(gh_undefined2 *)(iVar2 * 2 + ((u32)((u32)&s1s_btl123_06063888))));
    *(int *)((int)&(*(volatile u32 *)((u32)((u32)&s1s_btl123_06063810 + 0x30))) + iVar3) = iVar1;
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x3c;
  } while (iVar2 < 2);
  iVar2 = 0;
  a1 = ((u32)((u32)&s1s_btl123_06064408));
  do {
    *(gh_undefined4 *)(a1 + 0x10) = 2;
    *(gh_undefined4 *)(a1 + 0x14) = 1;
    ((s32 (*)())FN1ST(0x060152A0))(0x33,a1,0);
    iVar2 = iVar2 + 1;
    a1 = a1 + 0x18;
  } while (iVar2 < 4);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408))) = ((s32 (*)())FN1ST(0x06013BEC))(0);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))(8);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(6);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0xC))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))(0x26);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))(0x29);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0x11);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x24))) = 0x200;
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))(0x27);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))(8);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))(0x13);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x3C))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))(0x28);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))(8);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))(0x15);
  (*(volatile u32 *)((u32)((u32)&s1s_btl123_06064408 + 0x54))) = 0x400;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL126 ---- */
extern void s1_btl126_0605E828(void);
/* X1BTL126 0x0605E828: LIB, 2 files */
LIBSYM(X1BTL126, 0x0605F328) extern u8 s1s_btl126_0605F328[];
LIBSYM(X1BTL126, 0x0605F3A8) extern u8 s1s_btl126_0605F3A8[];
LIBSYM(X1BTL126, 0x0605F750) extern u8 s1s_btl126_0605F750[];
LIBSYM(X1BTL126, 0x0606135C) extern u8 s1s_btl126_0606135C[];
LIBSYM(X1BTL126, 0x0606139C) extern u8 s1s_btl126_0606139C[];
LIBSYM(X1BTL126, 0x06061C44) extern u8 s1s_btl126_06061C44[];
LIBSYM(X1BTL126, 0x06061C48) extern u8 s1s_btl126_06061C48[];
LIBSYM(X1BTL126, 0x06061C4C) extern u8 s1s_btl126_06061C4C[];
LIB(X1BTL126, 0x0605E828) void s1_btl126_0605E828(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&s1s_btl126_06061C4C))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s1s_btl126_06061C4C))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s1s_btl126_06061C4C))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl126_06061C48))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl126_06061C44))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl126_06061C48))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl126_06061C44))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl126_0605F328))();
  ((s32 (*)())((u32)&s1s_btl126_0605F3A8))(((u32)((u32)&s1s_btl126_0606135C)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&s1s_btl126_0606139C)));
  uVar1 = ((s32 (*)())((u32)&s1s_btl126_0605F750))(0x41,0x200000);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL127 ---- */
extern gh_undefined4 s1_btl127_0605E258(void);
extern gh_uint s1_btl127_0605ED94(void);
extern void s1_btl127_06060368(void);
extern void s1_btl127_06060468(int *param_1,int param_2);
extern void s1_btl127_0606073C(gh_undefined4 param_1,int param_2);
extern void s1_btl127_060607FC(void);
/* X1BTL127 0x0605E258: LIB, 2 files */
LIB(X1BTL127, 0x0605E258) gh_undefined4 s1_btl127_0605E258(void)
{
  x002_flag_set(0x22d);
  return 0;
}

/* X1BTL127 0x0605ED94: LIB, 2 files */
LIBSYM(X1BTL127, 0x0605F8A4) extern u8 s1s_btl127_0605F8A4[];
LIBSYM(X1BTL127, 0x0605F924) extern u8 s1s_btl127_0605F924[];
LIBSYM(X1BTL127, 0x06063300) extern u8 s1s_btl127_06063300[];
LIBSYM(X1BTL127, 0x06063328) extern u8 s1s_btl127_06063328[];
LIBSYM(X1BTL127, 0x060658B4) extern u8 s1s_btl127_060658B4[];
LIBSYM(X1BTL127, 0x060658B8) extern u8 s1s_btl127_060658B8[];
LIBSYM(X1BTL127, 0x060658BC) extern u8 s1s_btl127_060658BC[];
LIB(X1BTL127, 0x0605ED94) gh_uint s1_btl127_0605ED94(void)
{
  gh_uint uVar1;
  gh_dword dVar2;
  
  (*(char *volatile *)((u32)((u32)&s1s_btl127_060658BC))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s1s_btl127_060658BC))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s1s_btl127_060658BC))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl127_060658B8))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl127_060658B4))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl127_060658B8))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl127_060658B4))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl127_0605F8A4))();
  uVar1 = (gh_uint)*(gh_byte *)((*(volatile u32 *)0x0602A054) + 0x101);
  if (uVar1 == 1) {
    dVar2 = ((u32)((u32)&s1s_btl127_06063300));
  }
  else {
    if (uVar1 != 4) {
      return uVar1;
    }
    dVar2 = ((u32)((u32)&s1s_btl127_06063328));
  }
  uVar1 = ((s32 (*)())((u32)&s1s_btl127_0605F924))(dVar2);
  return uVar1;
}

/* X1BTL127 0x06060368: LIB, 3 files */
LIBSYM(X1BTL127, 0x06063DD0) extern u8 s1s_btl127_06063DD0[];
LIB(X1BTL127, 0x06060368) void s1_btl127_06060368(void)
{
  gh_uint uVar1;
  int iVar2;
  int iVar3;
  gh_uint uVar4;
  gh_ushort *puVar5;
  gh_uint uVar6;
  gh_ushort uVar7;
  int iVar8;
  gh_ushort *puVar9;
  
  iVar8 = 0;
  puVar9 = (gh_ushort *)((u32)((u32)&s1s_btl127_06063DD0));
  do {
    uVar6 = 0;
    puVar5 = puVar9;
    do {
      if (iVar8 == 0) {
        uVar1 = uVar6;
        if ((int)uVar6 < 0) {
          uVar1 = uVar6 + 3;
        }
        uVar1 = (int)uVar1 >> 2;
        iVar2 = uVar6 * 3;
        if (iVar2 < 0) {
          iVar2 = iVar2 + 0xf;
        }
        iVar2 = iVar2 >> 4;
        uVar4 = uVar1 + (uVar6 & 1) + 8;
        if (0x1f < iVar2) {
          iVar2 = 0x1f;
        }
        if (iVar2 < 0) {
          iVar2 = 0;
        }
        uVar7 = (gh_ushort)iVar2;
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        if ((int)uVar4 < 0) {
          uVar4 = 0;
        }
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        if (-1 < (int)uVar1) goto LAB_0606041e;
        uVar1 = 0;
      }
      else {
        uVar4 = uVar6 - 0x40;
        if ((int)uVar4 < 0) {
          uVar4 = 0;
        }
        iVar2 = uVar4 * 3;
        iVar3 = iVar2;
        if (iVar2 < 0) {
          iVar3 = iVar2 + 7;
        }
        uVar7 = (gh_ushort)(iVar3 >> 3);
        uVar4 = ((int)(((uVar4 & 0x80000000) != 0) + uVar4) >> 1) + 4;
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        if (iVar2 < 0) {
          iVar2 = iVar2 + 3;
        }
        uVar1 = iVar2 >> 2;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
LAB_0606041e:
        uVar1 = uVar1 & 0x1f;
      }
      *puVar5 = (gh_ushort)(uVar1 << 10) | (gh_ushort)((uVar4 & 0x1f) << 5) | uVar7 & 0x1f | 0x8000;
      uVar6 = uVar6 + 1;
      puVar5 = puVar5 + 1;
    } while (0x7f >= (int)uVar6);
    puVar9 = puVar9 + 0x80;
    iVar8 = iVar8 + 1;
    if ((int)(gh_uint)(0x7f < (int)uVar6) < iVar8) {
      return;
    }
  } while( 1 );
}

/* X1BTL127 0x06060468: LIB, 3 files */
LIB(X1BTL127, 0x06060468) void s1_btl127_06060468(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int a1;
  
  iVar5 = param_1[8];
  iVar6 = param_1[9];
  if (param_2 == 0) {
    for (iVar3 = 0; iVar3 < iVar5 * iVar6; iVar3 = iVar3 + 1) {
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar3 * 4) = ((gh_ushort)iVar2 & 0x3ff) - 0x200;
      *(gh_undefined2 *)(*param_1 + iVar3 * 4 + 2) = 0;
    }
    iVar3 = 0;
    if (0 < iVar5 * iVar6) {
      do {
        iVar2 = iVar3 * 4;
        *(gh_word *)(iVar2 + param_1[5]) = 0xff;
        *(gh_undefined2 *)(param_1[5] + iVar2 + 2) = 0x50;
        if ((iVar3 < iVar5) || (iVar5 * (iVar6 + -1) <= iVar3)) {
          *(gh_word *)(param_1[5] + iVar2 + 2) = 0xb4;
          *(gh_word *)(iVar2 + param_1[5]) = 0xf0;
        }
        iVar3 = iVar3 + 1;
      } while (iVar3 < iVar5 * iVar6);
    }
    *(gh_undefined2 *)param_1[5] = 0;
    *(gh_undefined2 *)(param_1[5] + 2) = 0x10;
    iVar5 = iVar5 * iVar6 * 4;
    *(gh_undefined2 *)(param_1[5] + iVar5 + -4) = 0;
    *(gh_undefined2 *)(iVar5 + param_1[5] + -2) = 0x10;
  }
  else {
    iVar3 = s1st___sdivsi3(0x1400,iVar5 * iVar6);
    iVar2 = s1st___sdivsi3(param_2,iVar3);
    iVar4 = 0;
    if (param_2 == iVar2 * iVar3) {
      do {
        iVar4 = iVar4 + 1;
        iVar3 = s1st_rand16();
        a1 = iVar5 * iVar6;
        iVar2 = s1st___sdivsi3(iVar3,a1);
        iVar1 = s1st_rand16();
        *(gh_ushort *)((iVar3 - iVar2 * a1) * 4 + *param_1 + 2) = ((gh_ushort)iVar1 & 0x1f) * 0x80 - 0x7c0
        ;
        s1st_rand16();
      } while (iVar4 < 2);
    }
  }
  return;
}

/* X1BTL127 0x0606073C: LIB, 3 files */
LIBSYM(X1BTL127, 0x06063D50) extern u8 s1s_btl127_06063D50[];
LIBSYM(X1BTL127, 0x060647D0) extern u8 s1s_btl127_060647D0[];
LIB(X1BTL127, 0x0606073C) void s1_btl127_0606073C(gh_undefined4 param_1,int param_2)
{
  gh_uint uVar1;
  
  ((s32 (*)())FN1ST(0x0600FF80))(0xf);
  if (param_2 < 0) {
    param_2 = param_2 + 7;
  }
  uVar1 = param_2 >> 3 & 0x1f;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x4))) = (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x4))) + uVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x8))) = (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x8))) + uVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0xC))) = (0x20 - uVar1) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x18))) = (0x1f - uVar1) * 0x40 + (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x18)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x24))) = uVar1 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x28))) = 0;
  ((s32 (*)())FN1ST(0x0600FF80))(0);
  return;
}

/* X1BTL127 0x060607FC: LIB, 2 files */
LIBSYM(X1BTL127, 0x060605B8) extern u8 s1s_btl127_060605B8[];
LIBSYM(X1BTL127, 0x06063B5C) extern u8 s1s_btl127_06063B5C[];
LIBSYM(X1BTL127, 0x06063BD4) extern u8 s1s_btl127_06063BD4[];
LIBSYM(X1BTL127, 0x06063C88) extern u8 s1s_btl127_06063C88[];
LIBSYM(X1BTL127, 0x06063CD8) extern u8 s1s_btl127_06063CD8[];
LIBSYM(X1BTL127, 0x06063D50) extern u8 s1s_btl127_06063D50[];
LIBSYM(X1BTL127, 0x06063D54) extern u8 s1s_btl127_06063D54[];
LIBSYM(X1BTL127, 0x060647D0) extern u8 s1s_btl127_060647D0[];
LIBSYM(X1BTL127, 0x06065830) extern u8 s1s_btl127_06065830[];
LIB(X1BTL127, 0x060607FC) void s1_btl127_060607FC(void)
{
  int iVar1;
  int iVar2;
  gh_dword a1;
  int iVar3;
  
  (*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50))) = 0x1f;
  iVar2 = 0;
  a1 = ((u32)((u32)&s1s_btl127_06063BD4));
  iVar3 = 0;
  do {
    ((s32 (*)())FN1ST(0x06015174))(0x11,iVar3 + ((u32)((u32)&s1s_btl127_06063B5C)),((u32)(&s1_btl127_06060468)),1);
    iVar1 = ((s32 (*)())FN1ST(0x06013BEC))((int)*(gh_undefined2 *)(iVar2 * 2 + ((u32)((u32)&s1s_btl127_06063D50))));
    *(int *)(a1 + 0x30) = iVar1;
    ((s32 (*)())FN1ST(0x06015174))(0x22,a1,0,1);
    a1 = a1 + 0x3c;
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x28;
  } while (iVar2 < 1);
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x14))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0xC))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x18))) = (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x18))) + 0x7c0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D50 + 0x2))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x24))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x28))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_060647D0 + 0x2C))) = 0;
  ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s1s_btl127_060647D0)),((u32)(&s1_btl127_0606073C)),1);
  iVar2 = 0;
  iVar3 = 0;
  do {
    ((s32 (*)())FN1ST(0x060152A0))(0x33,iVar3 + ((u32)((u32)&s1s_btl127_060647D0)),0);
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x18;
  } while (iVar2 < 2);
  s1_btl127_06060368();
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s1s_btl127_06063C88)),((u32)((u32)&s1s_btl127_060605B8)),1);
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_06063CD8 + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D54))));
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s1s_btl127_06063CD8)),0);
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_06065830 + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((int)(*(volatile u16 *)((u32)((u32)&s1s_btl127_06063D54))));
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_06065830))) = ((s32 (*)())FN1ST(0x06013BEC))(0x30);
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_06065830 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0xc);
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_06065830 + 0xC))) = 0x200;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_06065830 + 0x10))) = 3;
  (*(volatile u32 *)((u32)((u32)&s1s_btl127_06065830 + 0x14))) = 1;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl127_06065830)),0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL130 ---- */
extern gh_undefined4 s1_btl130_0605E360(void);
/* X1BTL130 0x0605E360: LIB, 3 files */
LIB(X1BTL130, 0x0605E360) gh_undefined4 s1_btl130_0605E360(void)
{
  int iVar1;
  int a0;
  
  a0 = 0x81;
  do {
    iVar1 = x002_get_unit_record(a0);
    *(gh_undefined1 *)(iVar1 + 0x47) = 0;
    a0 = (int)(short)((short)a0 + 1);
  } while (a0 < 0xbc);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL129 ---- */
extern void s1_btl129_0605E72C(int param_1);
extern void s1_btl129_0605E818(void);
extern void s1_btl129_0605E894(void);
extern void s1_btl129_0605EA18(void);
extern gh_undefined4 s1_btl129_0605EA3C(void);
/* X1BTL129 0x0605E72C: LIB, 2 files */
LIBSYM(X1BTL129, 0x0606179C) extern u8 s1s_btl129_0606179C[];
LIBSYM(X1BTL129, 0x0606179E) extern u8 s1s_btl129_0606179E[];
LIBSYM(X1BTL129, 0x060617A0) extern u8 s1s_btl129_060617A0[];
LIBSYM(X1BTL129, 0x060621B4) extern u8 s1s_btl129_060621B4[];
LIB(X1BTL129, 0x0605E72C) void s1_btl129_0605E72C(int param_1)
{
  gh_bool bVar1;
  int iVar2;
  gh_ushort uVar3;
  gh_ushort *puVar4;
  short sVar5;
  
  *(gh_dword *)(param_1 + 0x20) = 0x9999;
  iVar2 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl129_0606179C))));
  iVar2 = s1st_slMulFX(0x51e,iVar2);
  *(gh_dword *)(param_1 + 0x1c) = iVar2 + 0x10000;
  iVar2 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl129_0606179E))));
  iVar2 = s1st_slMulFX(0x51e,iVar2);
  *(gh_dword *)(param_1 + 0x24) = iVar2 + 0x10000;
  iVar2 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s1s_btl129_060617A0))));
  iVar2 = s1st_slMulFX(0xc4,iVar2);
  *(gh_word *)(param_1 + 8) = (short)iVar2 + 0x8000;
  (*(volatile s16 *)((u32)((u32)&s1s_btl129_0606179C))) = (*(volatile s16 *)((u32)((u32)&s1s_btl129_0606179C))) + 0x222;
  (*(volatile s16 *)((u32)((u32)&s1s_btl129_0606179E))) = (*(volatile s16 *)((u32)((u32)&s1s_btl129_0606179E))) + 0x38e;
  iVar2 = (int)(*(volatile s16 *)((u32)((u32)&s1s_btl129_0606179E)));
  bVar1 = -1 < iVar2;
  (*(volatile s16 *)((u32)((u32)&s1s_btl129_060617A0))) = (*(volatile s16 *)((u32)((u32)&s1s_btl129_060617A0))) + 0x5b;
  if (!bVar1) {
    iVar2 = -iVar2;
    bVar1 = -1 < iVar2;
  }
  if (!bVar1) {
    iVar2 = iVar2 + 0x1fff;
  }
  /* SHC helper 0x06020DF2: arithmetic shift right 13; r3 = 0 is set in its call delay slot */
  sVar5 = (short)((s32)iVar2 >> 13);
  uVar3 = sVar5 + 2U & 0x1f;
  puVar4 = (gh_ushort *)((u32)((u32)&s1s_btl129_060621B4));
  iVar2 = 0;
  do {
    *puVar4 = uVar3 << 5 | 0x4000 | uVar3;
    iVar2 = iVar2 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar2 < 0x10);
  return;
}

/* X1BTL129 0x0605E818: LIB, 2 files */
LIBSYM(X1BTL129, 0x0605FB7C) extern u8 s1s_btl129_0605FB7C[];
LIBSYM(X1BTL129, 0x06061880) extern u8 s1s_btl129_06061880[];
LIBSYM(X1BTL129, 0x06061884) extern u8 s1s_btl129_06061884[];
LIBSYM(X1BTL129, 0x06061888) extern u8 s1s_btl129_06061888[];
LIBSYM(X1BTL129, 0x060621FC) extern u8 s1s_btl129_060621FC[];
LIB(X1BTL129, 0x0605E818) void s1_btl129_0605E818(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x581);
  if (iVar1 == 0) {
    ((s32 (*)())0x06043E44)
              ((*(volatile s32 *)((u32)((u32)&s1s_btl129_06061884))),(*(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl129_060621FC))) + MAPHDR_S12(0x46)) - (*(volatile u32 *)((u32)((u32)&s1s_btl129_06061888)))) * 0x10000,
               (int)*(short *)((*(volatile u32 *)((u32)((u32)&s1s_btl129_060621FC))) + MAPHDR_S12(0x48)) << 0x10);
    (*(volatile s32 *)((u32)((u32)&s1s_btl129_06061884))) = (*(volatile s32 *)((u32)((u32)&s1s_btl129_06061884))) - (*(volatile s32 *)((u32)((u32)&s1s_btl129_06061880)));
    if ((int)0x40000000 < (*(volatile s32 *)((u32)((u32)&s1s_btl129_06061884)))) {
      (*(volatile s32 *)((u32)((u32)&s1s_btl129_06061884))) = (*(volatile s32 *)((u32)((u32)&s1s_btl129_06061884))) + -0x4000;
    }
    ((s32 (*)())((u32)&s1s_btl129_0605FB7C))(0x20000);
  }
  return;
}

/* X1BTL129 0x0605E894: LIB, 2 files */
LIBSYM(X1BTL129, 0x0605EB34) extern u8 s1s_btl129_0605EB34[];
LIBSYM(X1BTL129, 0x0605EBB4) extern u8 s1s_btl129_0605EBB4[];
LIBSYM(X1BTL129, 0x0605F6E8) extern u8 s1s_btl129_0605F6E8[];
LIBSYM(X1BTL129, 0x0605F768) extern u8 s1s_btl129_0605F768[];
LIBSYM(X1BTL129, 0x0605F8E0) extern u8 s1s_btl129_0605F8E0[];
LIBSYM(X1BTL129, 0x0605F978) extern u8 s1s_btl129_0605F978[];
LIBSYM(X1BTL129, 0x0605FAA8) extern u8 s1s_btl129_0605FAA8[];
LIBSYM(X1BTL129, 0x0605FB10) extern u8 s1s_btl129_0605FB10[];
LIBSYM(X1BTL129, 0x060617A4) extern u8 s1s_btl129_060617A4[];
LIBSYM(X1BTL129, 0x0606181C) extern u8 s1s_btl129_0606181C[];
LIBSYM(X1BTL129, 0x0606188C) extern u8 s1s_btl129_0606188C[];
LIBSYM(X1BTL129, 0x060621A4) extern u8 s1s_btl129_060621A4[];
LIBSYM(X1BTL129, 0x060621A8) extern u8 s1s_btl129_060621A8[];
LIBSYM(X1BTL129, 0x060621B4) extern u8 s1s_btl129_060621B4[];
LIBSYM(X1BTL129, 0x060621F8) extern u8 s1s_btl129_060621F8[];
LIBSYM(X1BTL129, 0x060621FC) extern u8 s1s_btl129_060621FC[];
LIB(X1BTL129, 0x0605E894) void s1_btl129_0605E894(void)
{
  int iVar1;
  gh_word *pwVar2;
  
  (*(char *volatile *)((u32)((u32)&s1s_btl129_060621FC))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s1s_btl129_060621FC))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s1s_btl129_060621FC))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl129_060621F8))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl129_060621A4))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl129_060621F8))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl129_060621A4))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_btl129_0605EB34))();
  ((s32 (*)())((u32)&s1s_btl129_0605F6E8))();
  ((s32 (*)())((u32)&s1s_btl129_0605F768))(((u32)((u32)&s1s_btl129_0606181C)));
  ((s32 (*)())((u32)&s1s_btl129_0605FB10))(0x41,0x200000);
  ((s32 (*)())0x06043D24)(((u32)((u32)&s1s_btl129_0606188C)));
  iVar1 = s1st_vdp1_slot_find_free();
  pwVar2 = (gh_word *)((u32)((u32)&s1s_btl129_060621B4));
  (*(volatile u32 *)((u32)((u32)&s1s_btl129_060621A8))) = s1st_vdp1_slot_alloc(iVar1,8,8,2,((u32)((u32)&s1s_btl129_060621B4)),0);
  iVar1 = 0;
  do {
    *pwVar2 = 0x4042;
    iVar1 = iVar1 + 1;
    pwVar2 = pwVar2 + 1;
  } while (iVar1 < 0x10);
  ((s32 (*)())((u32)&s1s_btl129_0605EBB4))(0,(*(volatile u32 *)((u32)((u32)&s1s_btl129_060621A8))));
  ((s32 (*)())((u32)&s1s_btl129_0605EBB4))(1,(*(volatile u32 *)((u32)((u32)&s1s_btl129_060621A8))) + 8);
  ((s32 (*)())((u32)&s1s_btl129_0605EBB4))(2,(*(volatile u32 *)((u32)((u32)&s1s_btl129_060621A8))) + 0x10);
  iVar1 = ((s32 (*)())((u32)&s1s_btl129_0605F8E0))(0x2000);
  *(gh_dword *)(iVar1 + 0x18) = 0x1680000;
  iVar1 = ((s32 (*)())((u32)&s1s_btl129_0605F8E0))(0x2001);
  *(gh_dword *)(iVar1 + 0x18) = 0x1680000;
  iVar1 = ((s32 (*)())((u32)&s1s_btl129_0605F8E0))(0x2002);
  *(gh_dword *)(iVar1 + 0x18) = 0x1680000;
  ((s32 (*)())((u32)&s1s_btl129_0605FAA8))(0x2001,0x10000000,0x10000000);
  ((s32 (*)())((u32)&s1s_btl129_0605FAA8))(0x2002,0x10000000,0x10000000);
  iVar1 = x002_flag_test(0x39b);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39c), iVar1 == 0)) {
    ((s32 (*)())((u32)&s1s_btl129_0605F978))(0x4003,((u32)((u32)&s1s_btl129_060617A4)));
  }
  return;
}

/* X1BTL129 0x0605EA18: LIB, 2 files */
LIBSYM(X1BTL129, 0x060621A8) extern u8 s1s_btl129_060621A8[];
LIBSYM(X1BTL129, 0x060621B4) extern u8 s1s_btl129_060621B4[];
LIB(X1BTL129, 0x0605EA18) void s1_btl129_0605EA18(void)
{
  gh_undefined2 uVar1;
  gh_undefined2 *puVar2;
  int iVar3;
  gh_undefined2 *puVar4;
  
  iVar3 = 0;
  puVar2 = (gh_undefined2 *)((u32)((u32)&s1s_btl129_060621B4));
  puVar4 = (*(volatile u32 *)((u32)((u32)&s1s_btl129_060621A8)));
  do {
    uVar1 = *puVar2;
    puVar2 = puVar2 + 1;
    iVar3 = iVar3 + 1;
    *puVar4 = uVar1;
    puVar4 = puVar4 + 1;
  } while (iVar3 < 0x20);
  return;
}

/* X1BTL129 0x0605EA3C: LIB, 2 files */
LIBSYM(X1BTL129, 0x0605F7D8) extern u8 s1s_btl129_0605F7D8[];
LIBSYM(X1BTL129, 0x0605FBDC) extern u8 s1s_btl129_0605FBDC[];
LIBSYM(X1BTL129, 0x06061760) extern u8 s1s_btl129_06061760[];
LIBSYM(X1BTL129, 0x06061880) extern u8 s1s_btl129_06061880[];
LIBSYM(X1BTL129, 0x0606189C) extern u8 s1s_btl129_0606189C[];
LIBSYM(X1BTL129, 0x060621F4) extern u8 s1s_btl129_060621F4[];
LIB(X1BTL129, 0x0605EA3C) gh_undefined4 s1_btl129_0605EA3C(void)
{
  int iVar1;
  
  s1_btl129_0605E894();
  s1st_task_add(((u32)((u32)&s1s_btl129_0605F7D8)),0x100);
  s1st_task_add(((u32)((u32)&s1s_btl129_0605FBDC)),10);
  s1st_task_add(((u32)(&s1_btl129_0605EA18)),10);
  s1st_sound_cmd(0x228);
  iVar1 = x002_flag_test(0x39c);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0x46b), iVar1 != 0)) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl129_06061880))) = 0x2000;
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl129_06061880))) = 0x100000;
  }
  iVar1 = x005_obj_alloc();
  (*(volatile u32 *)((u32)((u32)&s1s_btl129_060621F4))) = iVar1;
  if (iVar1 != 0) {
    iVar1 = (*(volatile u32 *)((u32)((u32)&s1s_btl129_060621F4)));
    *(gh_undefined1 *)(iVar1 + 0x5c) = 2;
    *(gh_dword *)(iVar1 + 0x58) = ((u32)((u32)&s1s_btl129_06061760));
    *(gh_undefined4 *)(iVar1 + 0x1c) = 0x800;
    *(gh_dword *)(iVar1 + 0x20) = 0x80000;
    x005_obj_set_script(iVar1,((u32)((u32)&s1s_btl129_0606189C)));
    iVar1 = (*(volatile u32 *)((u32)((u32)&s1s_btl129_060621F4)));
    *(gh_dword *)(iVar1 + 0xc) = 0x40000000;
    *(gh_dword *)(iVar1 + 0x10) = 0xff5d0000;
    *(gh_dword *)(iVar1 + 0x14) = 0x3900000;
    *(gh_dword *)(iVar1 + 0x44) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL14 ---- */
extern void s1_btl14_0605E1A4(void);
/* X1BTL14 0x0605E1A4: LIB, 3 files */
LIB(X1BTL14, 0x0605E1A4) void s1_btl14_0605E1A4(void)
{
  int iVar1;
  int in_r7;
  int iVar2;
  int in_pr;
  
  iVar2 = 0;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if ((*(char *)(iVar1 + 0x98) == '\x04') && (0 < *(short *)(iVar1 + 0x82))) {
      x012_path_xy((int)(short)iVar2,(gh_uint)*(gh_byte *)((*(volatile u32 *)0x0602A054) + 0x102),-1,in_r7);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x3c);
  iVar2 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if ((*(char *)(iVar1 + 0x98) == '\x04') && (0 < *(short *)(iVar1 + 0x82))) {
      *(short *)(iVar1 + 0x82) = 0;
      *(gh_undefined1 *)(iVar1 + 0x99) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xbc);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL128 ---- */
extern void s1_btl128_06060320(void);
extern void s1_btl128_060603A0(gh_ushort param_1,gh_uint param_2);
extern void s1_btl128_060603C4(short param_1,gh_ushort param_2,short param_3,gh_ushort param_4);
extern void s1_btl128_060616F4(int *param_1,int param_2);
/* X1BTL128 0x06060320: LIB, 3 files */
LIBSYM(X1BTL128, 0x06066910) extern u8 s1s_btl128_06066910[];
LIBSYM(X1BTL128, 0x06066A9C) extern u8 s1s_btl128_06066A9C[];
LIBSYM(X1BTL128, 0x06066AA0) extern u8 s1s_btl128_06066AA0[];
LIB(X1BTL128, 0x06060320) void s1_btl128_06060320(void)
{
  int iVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  
  if (((int)*(*(s8 *volatile *)((u32)((u32)&s1s_btl128_06066910))) & 0x80U) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066A9C))) = 0x29210c;
    (*(volatile s16 *)((u32)((u32)&s1s_btl128_06066AA0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066A9C))) = 0x60a000c;
    (*(volatile s16 *)((u32)((u32)&s1s_btl128_06066AA0))) = (*(volatile s16 *)0x060A0008);
  }
  iVar1 = ((s32 (*)())0x06043D30)();
  iVar4 = (int)(*(volatile s16 *)((u32)((u32)&s1s_btl128_06066AA0)));
  iVar2 = 0;
  if (0 < iVar4) {
    sVar3 = 0;
    do {
      s1_btl128_060603C4(0,(int)sVar3,3,(short)iVar1);
      iVar2 = iVar2 + 1;
      sVar3 = (short)iVar2;
    } while (iVar2 < iVar4);
  }
  return;
}

/* X1BTL128 0x060603A0: LIB, 3 files */
LIB(X1BTL128, 0x060603A0) void s1_btl128_060603A0(gh_ushort param_1,gh_uint param_2)
{
  gh_undefined4 uVar1;
  
  s1_btl128_060603C4(1,(int)(short)(param_1 & 0xdfff),6,param_2 >> 3 & 0xffff);
  return;
}

/* X1BTL128 0x060603C4: LIB, 3 files */
LIBSYM(X1BTL128, 0x06066A9C) extern u8 s1s_btl128_06066A9C[];
LIBSYM(X1BTL128, 0x06066AA0) extern u8 s1s_btl128_06066AA0[];
LIB(X1BTL128, 0x060603C4) void s1_btl128_060603C4(short param_1,gh_ushort param_2,short param_3,gh_ushort param_4)
{
  int iVar1;
  gh_ushort *puVar2;
  gh_byte *pbVar3;
  gh_ushort *puVar4;
  gh_ushort *puVar5;
  int iVar6;
  gh_uint *puVar7;
  int iVar8;
  int iVar9;
  
  if ((short)(param_2 & 0xdfff) <= (*(volatile s16 *)((u32)((u32)&s1s_btl128_06066AA0)))) {
    iVar8 = 0;
    puVar7 = (gh_uint *)((*(volatile u32 *)((u32)((u32)&s1s_btl128_06066A9C))) + (short)(param_2 & 0xdfff) * 0x3c);
    do {
      iVar9 = 0;
      iVar6 = (int)(short)*(gh_undefined4 *)((*puVar7 & 0x7fffffff) + 0xc);
      iVar1 = *(int *)((*puVar7 & 0x7fffffff) + 0x10);
      if (0 < iVar6) {
        puVar2 = (gh_ushort *)(iVar1 + 8);
        puVar5 = (gh_ushort *)(iVar1 + 4);
        puVar4 = (gh_ushort *)(iVar1 + 2);
        pbVar3 = (gh_byte *)(iVar1 + 1);
        do {
          if (param_3 == 2) {
            if (param_1 == 0) {
              *pbVar3 = *pbVar3 & (gh_byte)~param_4;
            }
            else {
              *pbVar3 = *pbVar3 | (gh_byte)param_4;
            }
          }
          else if (param_3 == 3) {
            if (param_1 == 0) {
              *puVar4 = *puVar4 + param_4;
            }
            else {
              *puVar4 = param_4;
            }
          }
          else if (param_3 == 4) {
            if (param_1 == 0) {
              *puVar5 = *puVar5 & ~param_4;
            }
            else {
              *puVar5 = *puVar5 | param_4;
            }
          }
          else if (param_3 == 6) {
            *puVar2 = param_4;
          }
          iVar9 = iVar9 + 1;
          puVar2 = puVar2 + 6;
          puVar5 = puVar5 + 6;
          puVar4 = puVar4 + 6;
          pbVar3 = pbVar3 + 0xc;
        } while (iVar9 < iVar6);
      }
      iVar8 = iVar8 + 1;
      puVar7 = puVar7 + 1;
    } while (iVar8 < 8);
  }
  return;
}

/* X1BTL128 0x060616F4: LIB, 2 files */
LIB(X1BTL128, 0x060616F4) void s1_btl128_060616F4(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  gh_uint uVar3;
  int a1;
  int iVar4;
  gh_bool bVar5;
  int iVar6;
  int iStack_28;
  
  a1 = param_1[8];
  iVar4 = param_1[9];
  if (param_2 == 0) {
    iVar2 = 0;
    bVar5 = a1 * iVar4 < 1;
    if (!bVar5) {
      do {
        iVar1 = iVar2 * 4;
        iVar2 = iVar2 + 1;
        *(gh_undefined2 *)(*param_1 + iVar1) = 0;
        *(gh_undefined2 *)(iVar1 + *param_1 + 2) = 0;
      } while (iVar2 < a1 * iVar4);
      bVar5 = a1 * iVar4 < 1;
    }
    if (!bVar5) {
      iVar2 = 0;
      do {
        iVar1 = iVar2 * 4;
        *(gh_word *)(iVar1 + param_1[5]) = 0xff;
        *(gh_word *)(param_1[5] + iVar1 + 2) = 0x200;
        if (iVar2 < a1) {
          *(gh_undefined2 *)(param_1[5] + iVar1 + 2) = 0x28;
          *(gh_undefined2 *)(iVar1 + param_1[5]) = 0x28;
        }
        if (a1 * (iVar4 + -1) <= iVar2) {
          *(gh_undefined2 *)(param_1[5] + iVar1 + 2) = 0x28;
          *(gh_word *)(iVar1 + param_1[5]) = 0xf0;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < a1 * iVar4);
    }
  }
  else {
    iStack_28 = 0;
    do {
      iVar2 = s1st_rand16();
      iVar1 = s1st___sdivsi3(iVar2,a1);
      iVar6 = a1 * (iVar4 + -1);
      uVar3 = iVar6 + (iVar2 - iVar1 * a1);
      iVar2 = s1st_rand16();
      *(gh_ushort *)(uVar3 * 4 + *param_1 + 2) = ((gh_ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar2 = s1st_rand16();
      *(gh_ushort *)((uVar3 ^ 1) * 4 + *param_1 + 2) = ((gh_ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar2 = s1st_rand16();
      iVar1 = s1st___sdivsi3(iVar2,a1);
      uVar3 = iVar6 + (iVar2 - iVar1 * a1);
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + uVar3 * 4) = ((gh_ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + (uVar3 ^ 1) * 4) = ((gh_ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iVar2 = param_2 * 2;
      iVar1 = s1st___sdivsi3(iVar2,a1);
      uVar3 = iVar6 + (iVar2 - iVar1 * a1);
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + uVar3 * 4) = ((gh_ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + (uVar3 ^ 1) * 4) = ((gh_ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iStack_28 = iStack_28 + 1;
    } while (iStack_28 < 1);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1CHUR01 ---- */
extern void s1_chur01_0605E3E0(void);
/* X1CHUR01 0x0605E3E0: LIB, 2 files */
LIBSYM(X1CHUR01, 0x0605F0E4) extern u8 s1s_chur01_0605F0E4[];
LIBSYM(X1CHUR01, 0x0605F15C) extern u8 s1s_chur01_0605F15C[];
LIBSYM(X1CHUR01, 0x06060D00) extern u8 s1s_chur01_06060D00[];
LIBSYM(X1CHUR01, 0x06060D30) extern u8 s1s_chur01_06060D30[];
LIB(X1CHUR01, 0x0605E3E0) void s1_chur01_0605E3E0(void)
{
  x002_prefetch_exit(1);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  ((s32 (*)())((u32)&s1s_chur01_0605F0E4))(0x2c,((u32)((u32)&s1s_chur01_06060D30)));
  ((s32 (*)())((u32)&s1s_chur01_0605F0E4))(0x2d,((u32)((u32)&s1s_chur01_06060D00)));
  ((s32 (*)())((u32)&s1s_chur01_0605F15C))(0x2d);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6a80000,0x51c0000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1EKI ---- */
extern int s1_eki_0605E14C(void);
extern int s1_eki_0605E178(void);
extern int s1_eki_0605E1A4(void);
extern void s1_eki_0605FF54(gh_uint param_1,short param_2,short param_3);
extern int s1_eki_06060240(int param_1);
/* X1EKI 0x0605E14C: LIB, 4 files */
LIB(X1EKI, 0x0605E14C) int s1_eki_0605E14C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1_eki_06060240(0x9b3);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1EKI 0x0605E178: LIB, 4 files */
LIB(X1EKI, 0x0605E178) int s1_eki_0605E178(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1_eki_06060240(0x9b4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1EKI 0x0605E1A4: LIB, 4 files */
LIB(X1EKI, 0x0605E1A4) int s1_eki_0605E1A4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1_eki_06060240(0x9b5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1EKI 0x0605FF54: LIB, 2 files */
LIB(X1EKI, 0x0605FF54) void s1_eki_0605FF54(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9b7,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x9b6,0xa0,0x90,1);
  }
  return;
}

/* X1EKI 0x06060240: LIB, 2 files */
LIBSYM(X1EKI, 0x06060BC4) extern u8 s1s_eki_06060BC4[];
LIB(X1EKI, 0x06060240) int s1_eki_06060240(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s1s_eki_06060BC4))) + 0x9b6;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1GDI4 ---- */
extern void s1_gdi4_0605E7F4(void);
/* X1GDI4 0x0605E7F4: LIB, 2 files */
LIBSYM(X1GDI4, 0x0605F1BC) extern u8 s1s_gdi4_0605F1BC[];
LIBSYM(X1GDI4, 0x0605F23C) extern u8 s1s_gdi4_0605F23C[];
LIBSYM(X1GDI4, 0x06061448) extern u8 s1s_gdi4_06061448[];
LIBSYM(X1GDI4, 0x060614C0) extern u8 s1s_gdi4_060614C0[];
LIBSYM(X1GDI4, 0x06061D7C) extern u8 s1s_gdi4_06061D7C[];
LIBSYM(X1GDI4, 0x06061D80) extern u8 s1s_gdi4_06061D80[];
LIBSYM(X1GDI4, 0x06061D84) extern u8 s1s_gdi4_06061D84[];
LIBSYM(X1GDI4, 0x06061F9C) extern u8 s1s_gdi4_06061F9C[];
LIBSYM(X1GDI4, 0x06061FA0) extern u8 s1s_gdi4_06061FA0[];
LIBSYM(X1GDI4, 0x0606203C) extern u8 s1s_gdi4_0606203C[];
LIB(X1GDI4, 0x0605E7F4) void s1_gdi4_0605E7F4(void)
{
  gh_byte *pbVar1;

  pbVar1 = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  (*(gh_byte *volatile *)((u32)((u32)&s1s_gdi4_06061D84))) = pbVar1;
  if ((*pbVar1 & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_gdi4_06061D80))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_gdi4_06061D7C))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_gdi4_06061D80))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_gdi4_06061D7C))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_gdi4_0605F1BC))();
  ((s32 (*)())((u32)&s1s_gdi4_0605F23C))(((u32)((u32)&s1s_gdi4_06061448)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&s1s_gdi4_060614C0)));
  (*(volatile u32 *)((u32)((u32)&s1s_gdi4_06061F9C))) = 0x180000;
  (*(volatile u16 *)((u32)((u32)&s1s_gdi4_0606203C))) = 0x15e;
  (*(volatile u16 *)((u32)((u32)&s1s_gdi4_06061FA0))) = 0x460;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1GDI5 ---- */
extern int s1_gdi5_0605E090(void);
/* X1GDI5 0x0605E090: LIB, 2 files */
LIB(X1GDI5, 0x0605E090) int s1_gdi5_0605E090(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x98b;
  s1st_sound_cmd(0x243);
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1HNSN00 ---- */
extern gh_undefined4 s1_hnsn00_0605E090(void);
extern int s1_hnsn00_0605E0B4(void);
/* X1HNSN00 0x0605E090: LIB, 2 files */
LIB(X1HNSN00, 0x0605E090) gh_undefined4 s1_hnsn00_0605E090(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x500);
  if (iVar1 == 0) {
    s1_hnsn00_0605E0B4();
  }
  return 0;
}

/* X1HNSN00 0x0605E0B4: LIB, 2 files */
LIB(X1HNSN00, 0x0605E0B4) int s1_hnsn00_0605E0B4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_set(0x500);
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1HEYA2 ---- */
extern int s1_heya2_0605E09C(void);
extern int s1_heya2_0605E0C4(void);
/* X1HEYA2 0x0605E09C: LIB, 12 files */
LIBSYM(X1HEYA2, 0x0605F650) extern u8 s1s_heya2_0605F650[];
LIB(X1HEYA2, 0x0605E09C) int s1_heya2_0605E09C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_heya2_0605F650))(1,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1HEYA2 0x0605E0C4: LIB, 7 files */
LIBSYM(X1HEYA2, 0x0605F650) extern u8 s1s_heya2_0605F650[];
LIB(X1HEYA2, 0x0605E0C4) int s1_heya2_0605E0C4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_heya2_0605F650))(2,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1FURIN2 ---- */
extern int s1_furin2_0605E958(void);
extern int s1_furin2_0605E984(void);
extern int s1_furin2_0605E9B0(void);
extern int s1_furin2_0605E9DC(void);
extern int s1_furin2_0605EA08(void);
extern int s1_furin2_0605EA44(void);
extern int s1_furin2_0605EA78(void);
extern void s1_furin2_0605F62C(void);
extern void s1_furin2_06060E80(gh_uint param_1,short param_2,short param_3);
extern int s1_furin2_0606116C(int param_1);
/* X1FURIN2 0x0605E958: LIB, 3 files */
LIB(X1FURIN2, 0x0605E958) int s1_furin2_0605E958(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1_furin2_0606116C(0x9b6);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1FURIN2 0x0605E984: LIB, 3 files */
LIB(X1FURIN2, 0x0605E984) int s1_furin2_0605E984(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1_furin2_0606116C(0x9b7);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1FURIN2 0x0605E9B0: LIB, 3 files */
LIB(X1FURIN2, 0x0605E9B0) int s1_furin2_0605E9B0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1_furin2_0606116C(0x9b8);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1FURIN2 0x0605E9DC: LIB, 4 files */
LIB(X1FURIN2, 0x0605E9DC) int s1_furin2_0605E9DC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1_furin2_0606116C(0x9b9);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1FURIN2 0x0605EA08: LIB, 3 files */
LIBSYM(X1FURIN2, 0x06060FB8) extern u8 s1s_furin2_06060FB8[];
LIB(X1FURIN2, 0x0605EA08) int s1_furin2_0605EA08(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_furin2_06060FB8))(1,0x179,0x55,0x56,1000,0x7ab);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1FURIN2 0x0605EA44: LIB, 3 files */
LIBSYM(X1FURIN2, 0x0606106C) extern u8 s1s_furin2_0606106C[];
LIB(X1FURIN2, 0x0605EA44) int s1_furin2_0605EA44(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_furin2_0606106C))(2,0x90,0x55,0x56,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1FURIN2 0x0605EA78: LIB, 2 files */
LIBSYM(X1FURIN2, 0x06060DC8) extern u8 s1s_furin2_06060DC8[];
LIB(X1FURIN2, 0x0605EA78) int s1_furin2_0605EA78(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_furin2_06060DC8))(0xf,0x9bc);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1FURIN2 0x0605F62C: LIB, 3 files */
LIBSYM(X1FURIN2, 0x06061E40) extern u8 s1s_furin2_06061E40[];
LIBSYM(X1FURIN2, 0x06061E42) extern u8 s1s_furin2_06061E42[];
LIBSYM(X1FURIN2, 0x06061E44) extern u8 s1s_furin2_06061E44[];
LIBSYM(X1FURIN2, 0x06061E46) extern u8 s1s_furin2_06061E46[];
LIBSYM(X1FURIN2, 0x06061E48) extern u8 s1s_furin2_06061E48[];
LIBSYM(X1FURIN2, 0x06061E4B) extern u8 s1s_furin2_06061E4B[];
LIBSYM(X1FURIN2, 0x06061E4C) extern u8 s1s_furin2_06061E4C[];
LIBSYM(X1FURIN2, 0x06061E57) extern u8 s1s_furin2_06061E57[];
LIB(X1FURIN2, 0x0605F62C) void s1_furin2_0605F62C(void)
{
  short sVar1;
  gh_undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_furin2_06061E48));
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 0xd:
    (*(volatile u8 *)((u32)((u32)&s1s_furin2_06061E4C + 0x5))) = 1;
    (*(volatile u8 *)((u32)((u32)&s1s_furin2_06061E4C + 0x6))) = 1;
    (*(volatile u8 *)((u32)((u32)&s1s_furin2_06061E4C + 0x9))) = 1;
    (*(volatile u8 *)((u32)((u32)&s1s_furin2_06061E4C + 0xA))) = 1;
    goto LAB_0605f6d2;
  case 6:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_furin2_06061E57));
    break;
  case 7:
  case 0xc:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_furin2_06061E4C));
    break;
  case 8:
  case 9:
    (*(volatile u8 *)((u32)((u32)&s1s_furin2_06061E4C + 0x4))) = 1;
    (*(volatile u8 *)((u32)((u32)&s1s_furin2_06061E4C + 0x8))) = 1;
    goto LAB_0605f6d2;
  case 10:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_furin2_06061E48));
    break;
  case 0xb:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_furin2_06061E4B));
    break;
  default:
    iVar5 = 0;
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_furin2_06061E48));
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605f6d2;
  }
  *puVar2 = 1;
LAB_0605f6d2:
  (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E44))) = 4;
  (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E40))) = 4;
  (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E46))) = -1;
  (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E42))) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + ((u32)((u32)&s1s_furin2_06061E48)));
      if (*pcVar4 == '\0') {
        cVar3 = -0x38;
      }
      else {
        if (iVar7 < (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E40)))) {
          (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E40))) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E42))) < iVar7) {
          (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E42))) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E44)))) {
          (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E44))) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E46))) < iVar5) {
          (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E46))) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E40))) == 4) {
    (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E44))) = 0;
    (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E40))) = 0;
    (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E46))) = 0x800;
    (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E42))) = 0x800;
  }
  else {
    (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E40))) = (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E40))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E42))) = ((*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E42))) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E46)));
    (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E46))) = (4 - (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E44)))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s1s_furin2_06061E44))) = sVar1 * 0x200;
    ((s32 (*)())FN1ST(0x0600CE84))(((u32)((u32)&s1s_furin2_06061E48)));
  }
  return;
}

/* X1FURIN2 0x06060E80: LIB, 3 files */
LIB(X1FURIN2, 0x06060E80) void s1_furin2_06060E80(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9be,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x9bd,0xa0,0x90,1);
  }
  return;
}

/* X1FURIN2 0x0606116C: LIB, 3 files */
LIBSYM(X1FURIN2, 0x06061E34) extern u8 s1s_furin2_06061E34[];
LIB(X1FURIN2, 0x0606116C) int s1_furin2_0606116C(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s1s_furin2_06061E34))) + 0x9bd;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1JOUSAI ---- */
extern void s1_jousai_060600C8(int *param_1,int param_2);
extern void s1_jousai_060602F0(int *param_1,int param_2);
/* X1JOUSAI 0x060600C8: LIB, 3 files */
LIBSYM(X1JOUSAI, 0x06061824) extern u8 s1s_jousai_06061824[];
LIB(X1JOUSAI, 0x060600C8) void s1_jousai_060600C8(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  gh_code *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int a1;
  
  iVar5 = param_1[8];
  iVar7 = param_1[9];
  if (param_2 == 0) {
    for (iVar6 = 0; iVar6 < iVar5 * iVar7; iVar6 = iVar6 + 1) {
      iVar1 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar6 * 4) = ((gh_ushort)iVar1 & 0x3ff) - 2000;
      *(gh_undefined2 *)(*param_1 + iVar6 * 4 + 2) = 0;
    }
    if (param_1 == (int *)((u32)((u32)&s1s_jousai_06061824))) {
      /* its +0x14 a pointer, read by longs (mov.l @(20,r9)): the draft read a byte (9 Nov 2026, a fixer) */
      iVar6 = 0;
      if (0 < iVar5 * iVar7) {
        do {
          iVar1 = iVar6 * 4;
          *(gh_word *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s1s_jousai_06061824 + 0x14)))) = 0xff;
          *(gh_word *)((*(volatile u32 *)((u32)((u32)&s1s_jousai_06061824 + 0x14))) + iVar1 + 2) = 0x200;
          if (iVar6 < iVar5) {
            *(gh_word *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s1s_jousai_06061824 + 0x14)))) = 0xfa;
            *(gh_undefined2 *)((*(volatile u32 *)((u32)((u32)&s1s_jousai_06061824 + 0x14))) + iVar1 + 2) = 0x10;
          }
          if (iVar5 * (iVar7 + -1) < iVar6) {
            *(gh_word *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s1s_jousai_06061824 + 0x14)))) = 200;
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < iVar5 * iVar7);
      }
    }
    else {
      iVar6 = 0;
      if (0 < iVar5 * iVar7) {
        do {
          iVar1 = iVar6 * 4;
          *(gh_word *)(iVar1 + param_1[5]) = 0xff;
          *(gh_word *)(param_1[5] + iVar1 + 2) = 0xb4;
          if ((iVar6 < iVar5) || (iVar5 * (iVar7 + -1) <= iVar6)) {
            *(gh_word *)(param_1[5] + iVar1 + 2) = 0xb4;
            *(gh_word *)(iVar1 + param_1[5]) = 0xf0;
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < iVar5 * iVar7);
      }
      *(gh_undefined2 *)param_1[5] = 0;
      *(gh_undefined2 *)(param_1[5] + 2) = 0x10;
      iVar5 = iVar5 * iVar7 * 4;
      *(gh_undefined2 *)(param_1[5] + iVar5 + -4) = 0;
      *(gh_undefined2 *)(iVar5 + param_1[5] + -2) = 0x10;
    }
  }
  else {
    iVar6 = 0;
    if (param_1 == (int *)((u32)((u32)&s1s_jousai_06061824))) {
      do {
        iVar6 = iVar6 + 1;
        iVar7 = s1st_rand16();
        iVar1 = s1st___sdivsi3(iVar7,iVar5);
        iVar2 = s1st_rand16();
        iVar1 = (iVar7 - iVar1 * iVar5) * 4;
        *(gh_ushort *)((*(volatile u32 *)((u32)((u32)&s1s_jousai_06061824))) + iVar1) = ((gh_ushort)iVar2 & 0x1f) * 0x40 + 0xd80;
        iVar7 = s1st_rand16();
        *(gh_ushort *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s1s_jousai_06061824))) + 2) = ((gh_ushort)iVar7 & 0x1f) * 0x80 - 0x7c0;
      } while (iVar6 < 1);
    }
    else {
      if (((*(volatile s16 *)0x060214AC) & 8) == 0) {
        pcVar4 = (gh_code *)0x6020e14;
        iVar6 = s1st___sdivsi3(0x1400,iVar5 * iVar7);
        iVar1 = (*pcVar4)(param_2,iVar6);
        if (param_2 != iVar1 * iVar6) {
          return;
        }
      }
      iVar6 = 0;
      do {
        iVar6 = iVar6 + 1;
        iVar1 = s1st_rand16();
        a1 = iVar5 * iVar7;
        iVar2 = s1st___sdivsi3(iVar1,a1);
        iVar3 = s1st_rand16();
        *(gh_ushort *)((iVar1 - iVar2 * a1) * 4 + *param_1 + 2) = ((gh_ushort)iVar3 & 0x1f) * 0x80 - 0x7c0
        ;
      } while (iVar6 < 2);
    }
  }
  return;
}

/* X1JOUSAI 0x060602F0: LIB, 3 files */
LIB(X1JOUSAI, 0x060602F0) void s1_jousai_060602F0(int *param_1,int param_2)
{
  int iVar1;
  gh_uint uVar2;
  int a1;
  gh_code *pcVar3;
  int iVar4;
  gh_uint uVar5;
  int iVar6;
  
  uVar5 = param_1[8];
  iVar6 = param_1[9];
  if (param_2 == 0) {
    for (iVar4 = 0; iVar4 < (int)(uVar5 * iVar6); iVar4 = iVar4 + 1) {
      iVar1 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar4 * 4) = ((gh_ushort)iVar1 & 0x3ff) - 2000;
      *(gh_undefined2 *)(*param_1 + iVar4 * 4 + 2) = 0;
    }
    iVar4 = 0;
    if (0 < (int)(uVar5 * iVar6)) {
      do {
        iVar1 = iVar4 * 4;
        iVar4 = iVar4 + 1;
        *(gh_word *)(param_1[5] + iVar1) = 0xfa;
        *(gh_word *)(param_1[5] + iVar1 + 2) = 0x17c;
      } while (iVar4 < (int)(uVar5 * iVar6));
    }
  }
  else {
    if (((*(volatile s16 *)0x060214AC) & 8) == 0) {
      pcVar3 = (gh_code *)0x6020e14;
      iVar6 = s1st___sdivsi3(0x1400,uVar5 * iVar6);
      iVar4 = (*pcVar3)(param_2,iVar6);
      if (param_2 != iVar4 * iVar6) {
        return;
      }
    }
    iVar6 = 0;
    do {
      iVar4 = s1st_rand16();
      uVar2 = uVar5;
      if ((int)uVar5 < 0) {
        uVar2 = uVar5 + 3;
      }
      a1 = (int)uVar2 >> 2;
      iVar1 = s1st___sdivsi3(iVar4,a1);
      iVar4 = iVar4 - iVar1 * a1;
      uVar2 = uVar5;
      if ((int)uVar5 < 0) {
        uVar2 = uVar5 + 3;
      }
      iVar1 = s1st_rand16();
      iVar6 = iVar6 + 1;
      *(gh_ushort *)
       ((iVar4 + ((int)(uVar5 + ((uVar5 & 0x80000000) != 0)) >> 1) +
        (((int)uVar2 >> 2) + iVar4) * uVar5) * 4 + *param_1 + 2) =
           ((gh_ushort)iVar1 & 0x1f) * 0x80 - 0x7c0;
    } while (iVar6 < 1);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1MARO2 ---- */
extern void s1_maro2_06060188(gh_uint param_1,short param_2,short param_3);
extern int s1_maro2_06060474(int param_1);
/* X1MARO2 0x06060188: LIB, 2 files */
LIB(X1MARO2, 0x06060188) void s1_maro2_06060188(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9f9,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x9f8,0xa0,0x90,1);
  }
  return;
}

/* X1MARO2 0x06060474: LIB, 2 files */
LIBSYM(X1MARO2, 0x0606138C) extern u8 s1s_maro2_0606138C[];
LIB(X1MARO2, 0x06060474) int s1_maro2_06060474(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s1s_maro2_0606138C))) + 0x9f8;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1MARO_H ---- */
extern gh_undefined4 s1_maro_h_06060638(int param_1);
/* X1MARO_H 0x06060638: LIB, 5 files */
LIBSYM(X1MARO_H, 0x0606162C) extern u8 s1s_maro_h_0606162C[];
LIB(X1MARO_H, 0x06060638) gh_undefined4 s1_maro_h_06060638(int param_1)
{
  gh_undefined4 uVar1;
  
  if (param_1 == -1) {
    param_1 = s1st_rand_n(9);
  }
  bank_s1_voice_play(0x145,*(gh_undefined4 *)(param_1 * 4 + ((u32)((u32)&s1s_maro_h_0606162C))));
  uVar1 = (*(gh_code *)0x60c0118)();
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1MY_RM ---- */
extern int s1_my_rm_0605E15C(void);
extern gh_undefined4 s1_my_rm_0605F680(gh_undefined4 param_1);
extern void s1_my_rm_0605FB44(void);
extern int s1_my_rm_0605FF94(int param_1,int param_2,gh_undefined4 *param_3);
extern gh_undefined4 s1_my_rm_060602D0(int param_1,int param_2);
extern gh_undefined1 s1_my_rm_06060318(int param_1);
/* X1MY_RM 0x0605E15C: LIB, 2 files */
LIBSYM(X1MY_RM, 0x06062C40) extern u8 s1s_my_rm_06062C40[];
LIB(X1MY_RM, 0x0605E15C) int s1_my_rm_0605E15C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_my_rm_06062C40))(3,2000,0x7ad);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1MY_RM 0x0605F680: LIB, 3 files */
LIBSYM(X1MY_RM, 0x0605F874) extern u8 s1s_my_rm_0605F874[];
LIBSYM(X1MY_RM, 0x0605FB20) extern u8 s1s_my_rm_0605FB20[];
LIBSYM(X1MY_RM, 0x0605FBD0) extern u8 s1s_my_rm_0605FBD0[];
LIBSYM(X1MY_RM, 0x06060DE0) extern u8 s1s_my_rm_06060DE0[];
LIBSYM(X1MY_RM, 0x06064178) extern u8 s1s_my_rm_06064178[];
LIBSYM(X1MY_RM, 0x0606417C) extern u8 s1s_my_rm_0606417C[];
LIBSYM(X1MY_RM, 0x06064768) extern u8 s1s_my_rm_06064768[];
LIB(X1MY_RM, 0x0605F680) gh_undefined4 s1_my_rm_0605F680(gh_undefined4 param_1)
{
  int iVar1;
  
  ((s32 (*)())FN1ST(0x060146C4))();
  s1st_wait_frames(2);
  (*(volatile u32 *)((u32)((u32)&s1s_my_rm_0606417C))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_my_rm_06064178))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_my_rm_06064768))) = param_1;
  ((s32 (*)())((u32)&s1s_my_rm_06060DE0))(1);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x11c) == '\0') {
    iVar1 = ((s32 (*)())((u32)&s1s_my_rm_0605FBD0))();
    if (iVar1 != 0) {
      x002_flag_set(0x310);
      x002_flag_set(0x210);
    }
  }
  else {
    iVar1 = x002_flag_test(0x210);
    if (iVar1 == 0) {
      ((s32 (*)())((u32)&s1s_my_rm_0605F874))();
    }
    else {
      ((s32 (*)())((u32)&s1s_my_rm_0605FB20))();
    }
  }
  return 0;
}

/* X1MY_RM 0x0605FB44: LIB, 3 files */
LIB(X1MY_RM, 0x0605FB44) void s1_my_rm_0605FB44(void)
{
  s1st_sound_cmd(0x250);
  s1st_wait_frames(7);
  s1st_sound_cmd(0x250);
  s1st_wait_frames(0x15);
  s1st_sound_cmd(0x251);
  s1st_wait_frames(7);
  s1st_sound_cmd(0x250);
  s1st_wait_frames(7);
  s1st_sound_cmd(0x251);
  s1st_wait_frames(0x28);
  s1st_sound_cmd(0x219);
  s1st_wait_frames(9);
  s1st_sound_cmd(0x219);
  s1st_wait_frames(9);
  s1st_sound_cmd(0x219);
  s1st_wait_frames(10);
  s1st_sound_cmd(0x219);
  s1st_wait_frames(0xf);
  s1st_sound_cmd(0x219);
  s1st_wait_frames(0x28);
  s1st_sound_cmd(0x215);
  s1st_wait_frames(0x1e);
  return;
}

/* X1MY_RM 0x0605FF94: LIB, 3 files */
LIBSYM(X1MY_RM, 0x0605FF7C) extern u8 s1s_my_rm_0605FF7C[];
LIBSYM(X1MY_RM, 0x0605FF88) extern u8 s1s_my_rm_0605FF88[];
LIBSYM(X1MY_RM, 0x06063C4C) extern u8 s1s_my_rm_06063C4C[];
LIBSYM(X1MY_RM, 0x06063C50) extern u8 s1s_my_rm_06063C50[];
LIBSYM(X1MY_RM, 0x06063C54) extern u8 s1s_my_rm_06063C54[];
LIB(X1MY_RM, 0x0605FF94) int s1_my_rm_0605FF94(int param_1,int param_2,gh_undefined4 *param_3)
{
  u32 pipe_frame[35];   /* the stack locals at Ghidra's offsets */
  gh_byte bVar1;
  short sVar2;
  int iVar3;
  short *psVar4;
  short *psVar5;
  gh_uint *puVar6;
  gh_uint a0;
  int iVar7;
  int iVar8;
  int iVar9;
  gh_bool bVar10;
  gh_bool bVar11;
  
  puVar6 = ((gh_uint *)((u8 *)pipe_frame + 0x0));
  (*(int *)((u8 *)pipe_frame + 0x54)) = 0;
  ((gh_uint *)((u8 *)pipe_frame + 0x44))[2] = param_2;
  (*(gh_undefined4 * *)((u8 *)pipe_frame + 0x50)) = param_3;
  (*(int *)((u8 *)pipe_frame + 0x5C)) = x002_get_unit_record(param_2);
  iVar3 = x002_item_data((u8)((gh_uint)(gh_byte)*(gh_undefined2 *)((*(int *)((u8 *)pipe_frame + 0x5C)) + 0x2c)));
  ((gh_uint *)((u8 *)pipe_frame + 0x44))[0] = (gh_uint)*(gh_byte *)(iVar3 + 2);
  iVar3 = x002_item_data((u8)((gh_uint)(gh_byte)*(gh_undefined2 *)((*(int *)((u8 *)pipe_frame + 0x5C)) + 0x2e)));
  iVar8 = 0;
  ((gh_uint *)((u8 *)pipe_frame + 0x44))[1] = (gh_uint)*(gh_byte *)(iVar3 + 2);
  do {
    a0 = (gh_uint)*(gh_byte *)((*(int *)((u8 *)pipe_frame + 0x5C)) + iVar8 + 0x5a);
    *puVar6 = a0;
    s1st_debug_print_dec((u8)(a0),10,iVar8 + 5);
    iVar8 = iVar8 + 1;
    puVar6 = puVar6 + 1;
  } while (iVar8 < 8);
  (*(gh_undefined4 *)((u8 *)pipe_frame + 0x20)) = 0x81;
  s1st_debug_print_dec(param_1,0,10);
  s1st_debug_print_dec(((gh_uint *)((u8 *)pipe_frame + 0x44))[2],0,0xb);
  s1st_debug_print_dec(((gh_uint *)((u8 *)pipe_frame + 0x44))[0],0,0xd);
  s1st_debug_print_dec(((gh_uint *)((u8 *)pipe_frame + 0x44))[1],0,0xe);
  s1st_debug_print_dec((*(volatile u32 *)((u32)((u32)&s1s_my_rm_06063C4C))),0,0x10);
  psVar4 = (short *)((*(volatile u32 *)((u32)((u32)&s1s_my_rm_06063C4C))) * 0x28 + ((u32)((u32)&s1s_my_rm_06063C50)));
  bVar11 = 0;
  sVar2 = *psVar4;
  iVar3 = (*(volatile u32 *)((u32)((u32)&s1s_my_rm_06063C4C)));
  while (sVar2 == param_1) {
    iVar8 = 0;
    puVar6 = ((gh_uint *)((u8 *)pipe_frame + 0x0));
    do {
      if ((int)psVar4[1] == *(int *)((int)puVar6 + 0x44)) {
        bVar11 = 1;
        break;
      }
      iVar8 = iVar8 + 1;
      puVar6 = (gh_uint *)((int)puVar6 + 4);
    } while (iVar8 < 2);
    bVar10 = !bVar11;
    if (!bVar10) goto LAB_060600b6;
    psVar4 = psVar4 + 0x14;
    iVar3 = iVar3 + 1;
    sVar2 = *psVar4;
  }
  bVar10 = !bVar11;
LAB_060600b6:
  bVar11 = 0;
  if (bVar10) {
    psVar4 = (short *)((*(volatile u32 *)((u32)((u32)&s1s_my_rm_06063C4C))) * 0x28 + ((u32)((u32)&s1s_my_rm_06063C50)));
    bVar10 = 0;
    sVar2 = *psVar4;
    iVar3 = (*(volatile u32 *)((u32)((u32)&s1s_my_rm_06063C4C)));
    while (sVar2 == param_1) {
      s1st_debug_print(((u32)((u32)&s1s_my_rm_0605FF7C)),0xf,0xf);
      iVar8 = 0;
      puVar6 = ((gh_uint *)((u8 *)pipe_frame + 0x0));
      do {
        if ((int)psVar4[1] == *puVar6) {
          bVar10 = 1;
          break;
        }
        iVar8 = iVar8 + 1;
        puVar6 = puVar6 + 1;
      } while (iVar8 < 9);
      bVar11 = !bVar10;
      if (!bVar11) goto LAB_06060128;
      psVar4 = psVar4 + 0x14;
      iVar3 = iVar3 + 1;
      sVar2 = *psVar4;
    }
    bVar11 = !bVar10;
  }
LAB_06060128:
  iVar8 = 0;
  if (!bVar11) {
    iVar8 = iVar3;
  }
  iVar3 = 0;
  do {
    s1st_debug_print_dec((int)*(short *)(iVar3 * 4 + iVar8 * 0x28 + ((u32)((u32)&s1s_my_rm_06063C54))),0,iVar3 + 0x12);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 8);
  do {
    iVar9 = 0;
    iVar3 = 0;
    psVar4 = ((short *)((u8 *)pipe_frame + 0x24));
    do {
      (*(int *)((u8 *)pipe_frame + 0x60)) = iVar3 * 4 + iVar8 * 0x28 + ((u32)((u32)&s1s_my_rm_06063C50));
      iVar7 = (int)(short)(&(*(volatile s16 *)((u32)((u32)&s1s_my_rm_06063C54))))[iVar8 * 0x14 + iVar3 * 2];
      if (iVar7 == 0) break;
      (*(int *)((u8 *)pipe_frame + 0x58)) = x002_can_equip(((gh_uint *)((u8 *)pipe_frame + 0x44))[2],iVar7);
      s1st_debug_print_dec((*(int *)((u8 *)pipe_frame + 0x58)),0x19,iVar3 + 3);
      if ((*(int *)((u8 *)pipe_frame + 0x58)) == 0) {
        psVar5 = psVar4 + 1;
        *psVar4 = (&(*(volatile s16 *)((u32)((u32)&s1s_my_rm_06063C54))))[iVar8 * 0x14 + iVar3 * 2];
        iVar9 = iVar9 + 1;
        psVar4 = psVar4 + 2;
        *psVar5 = *(short *)((*(int *)((u8 *)pipe_frame + 0x60)) + 6);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 8);
    if (iVar9 != 0) break;
    bVar1 = *(gh_byte *)((*(int *)((u8 *)pipe_frame + 0x5C)) + 0x78);
    if (WIDE_SEL(CLASSES, 0x1f < bVar1, CLS_GT31(CLS_REC(((u8 *)(*(int *)((u8 *)pipe_frame + 0x5C))))))) break;
    (*(int *)((u8 *)pipe_frame + 0x54)) = 1;
    WIDE_SEL(CLASSES, (void)(*(gh_byte *)((*(int *)((u8 *)pipe_frame + 0x5C)) + 0x78) = bVar1 + 0x20), (void)CLS_TRY(((u8 *)(*(int *)((u8 *)pipe_frame + 0x5C)))));
  } while( 1 );
  if ((*(int *)((u8 *)pipe_frame + 0x54)) != 0) {
    WIDE_SEL(CLASSES, (void)(*(char *)((*(int *)((u8 *)pipe_frame + 0x5C)) + 0x78) = *(char *)((*(int *)((u8 *)pipe_frame + 0x5C)) + 0x78) + -0x20), (void)CLS_UNDO(((u8 *)(*(int *)((u8 *)pipe_frame + 0x5C)))));
  }
  if (iVar9 == 0) {
    s1st_debug_print(((u32)((u32)&s1s_my_rm_0605FF88)),0xf,0xf);
    iVar3 = 0;
  }
  else {
    iVar7 = 0;
    iVar3 = 0;
    *(*(gh_undefined4 * *)((u8 *)pipe_frame + 0x50)) = *(gh_undefined4 *)(((u8 *)((u32)((u32)&s1s_my_rm_06063C54 + 0x20))) + iVar8 * 0x28);
    if (0 < iVar9) {
      psVar4 = ((short *)((u8 *)pipe_frame + 0x24));
      do {
        iVar7 = iVar7 + psVar4[1];
        s1st_debug_print_dec((int)psVar4[1],0x19,iVar3 + 0x10);
        iVar3 = iVar3 + 1;
        psVar4 = psVar4 + 2;
      } while (iVar3 < iVar9);
    }
    iVar3 = s1st_rand_n(iVar7);
    s1st_debug_print_dec(iVar7,0xf,0x12);
    s1st_debug_print_dec(iVar3,0xf,0x13);
    iVar8 = 0;
    if (0 < iVar9) {
      psVar4 = ((short *)((u8 *)pipe_frame + 0x24));
      do {
        bVar11 = iVar3 <= psVar4[1];
        iVar3 = iVar3 - psVar4[1];
        if (bVar11) break;
        iVar8 = iVar8 + 1;
        psVar4 = psVar4 + 2;
      } while (iVar8 < iVar9);
    }
    iVar3 = (int)((short *)((u8 *)pipe_frame + 0x24))[iVar8 * 2];
    s1st_debug_print_dec(iVar3,0xf,0x14);
  }
  return iVar3;
}

/* X1MY_RM 0x060602D0: LIB, 3 files */
LIBSYM(X1MY_RM, 0x06063C4C) extern u8 s1s_my_rm_06063C4C[];
LIBSYM(X1MY_RM, 0x06064150) extern u8 s1s_my_rm_06064150[];
LIB(X1MY_RM, 0x060602D0) gh_undefined4 s1_my_rm_060602D0(int param_1,int param_2)
{
  short sVar1;
  gh_bool bVar2;
  short *psVar3;
  short *psVar4;
  
  psVar4 = (short *)((*(volatile u32 *)((u32)((u32)&s1s_my_rm_06063C4C))) * 0xc + ((u32)((u32)&s1s_my_rm_06064150)));
  sVar1 = *psVar4;
  bVar2 = 0;
  do {
    if (sVar1 != param_1) {
LAB_060602fc:
      if (bVar2) {
        return 1;
      }
      return 0;
    }
    psVar3 = psVar4 + 1;
    psVar4 = psVar4 + 6;
    if (*psVar3 == param_2) {
      bVar2 = 1;
      goto LAB_060602fc;
    }
    sVar1 = *psVar4;
  } while( 1 );
}

/* X1MY_RM 0x06060318: LIB, 3 files */
LIBSYM(X1MY_RM, 0x06063C4C) extern u8 s1s_my_rm_06063C4C[];
LIBSYM(X1MY_RM, 0x06063C50) extern u8 s1s_my_rm_06063C50[];
LIBSYM(X1MY_RM, 0x06064150) extern u8 s1s_my_rm_06064150[];
LIB(X1MY_RM, 0x06060318) gh_undefined1 s1_my_rm_06060318(int param_1)
{
  int iVar1;
  short *psVar2;
  int iVar3;
  
  psVar2 = (short *)((u32)((u32)&s1s_my_rm_06063C50));
  iVar3 = 0;
  if ((*(volatile s16 *)((u32)((u32)&s1s_my_rm_06063C50))) != 0) {
    iVar1 = (int)(*(volatile s16 *)((u32)((u32)&s1s_my_rm_06063C50)));
    do {
      psVar2 = psVar2 + 0x14;
      if (iVar1 == param_1) {
        (*(volatile u32 *)((u32)((u32)&s1s_my_rm_06063C4C))) = iVar3;
        return 1;
      }
      iVar1 = (int)*psVar2;
      iVar3 = iVar3 + 1;
    } while (iVar1 != 0);
  }
  psVar2 = (short *)((u32)((u32)&s1s_my_rm_06064150));
  iVar3 = 0;
  if ((*(volatile s16 *)((u32)((u32)&s1s_my_rm_06064150))) != 0) {
    iVar1 = (int)(*(volatile s16 *)((u32)((u32)&s1s_my_rm_06064150)));
    do {
      psVar2 = psVar2 + 6;
      if (iVar1 == param_1) {
        (*(volatile u32 *)((u32)((u32)&s1s_my_rm_06063C4C))) = iVar3;
        return 2;
      }
      iVar1 = (int)*psVar2;
      iVar3 = iVar3 + 1;
    } while (iVar1 != 0);
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1OBAKE ---- */
extern void s1_obake_0605E0B0(void);
extern void s1_obake_0605E15C(void);
extern void s1_obake_0605E204(void);
extern void s1_obake_0605E2B0(void);
extern void s1_obake_0605E35C(void);
extern void s1_obake_0605E408(void);
extern void s1_obake_0605F404(void);
/* X1OBAKE 0x0605E0B0: LIB, 2 files */
LIBSYM(X1OBAKE, 0x0605F124) extern u8 s1s_obake_0605F124[];
LIBSYM(X1OBAKE, 0x0605F19C) extern u8 s1s_obake_0605F19C[];
LIBSYM(X1OBAKE, 0x06060734) extern u8 s1s_obake_06060734[];
LIB(X1OBAKE, 0x0605E0B0) void s1_obake_0605E0B0(void)
{
  x002_prefetch_exit(1);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  ((s32 (*)())((u32)&s1s_obake_0605F124))(0xdb,((u32)((u32)&s1s_obake_06060734)));
  ((s32 (*)())((u32)&s1s_obake_0605F19C))(0xdb);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1f80000,0x2000000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

/* X1OBAKE 0x0605E15C: LIB, 2 files */
LIBSYM(X1OBAKE, 0x0605F124) extern u8 s1s_obake_0605F124[];
LIBSYM(X1OBAKE, 0x0605F19C) extern u8 s1s_obake_0605F19C[];
LIBSYM(X1OBAKE, 0x06060734) extern u8 s1s_obake_06060734[];
LIB(X1OBAKE, 0x0605E15C) void s1_obake_0605E15C(void)
{
  x002_prefetch_exit(2);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  ((s32 (*)())((u32)&s1s_obake_0605F124))(0,((u32)((u32)&s1s_obake_06060734)));
  ((s32 (*)())((u32)&s1s_obake_0605F19C))(0);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3900000,0x29e0000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

/* X1OBAKE 0x0605E204: LIB, 2 files */
LIBSYM(X1OBAKE, 0x0605F124) extern u8 s1s_obake_0605F124[];
LIBSYM(X1OBAKE, 0x0605F19C) extern u8 s1s_obake_0605F19C[];
LIBSYM(X1OBAKE, 0x06060734) extern u8 s1s_obake_06060734[];
LIB(X1OBAKE, 0x0605E204) void s1_obake_0605E204(void)
{
  x002_prefetch_exit(3);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  ((s32 (*)())((u32)&s1s_obake_0605F124))(0xda,((u32)((u32)&s1s_obake_06060734)));
  ((s32 (*)())((u32)&s1s_obake_0605F19C))(0xda);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5380000,0x3000000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

/* X1OBAKE 0x0605E2B0: LIB, 2 files */
LIBSYM(X1OBAKE, 0x0605F124) extern u8 s1s_obake_0605F124[];
LIBSYM(X1OBAKE, 0x0605F19C) extern u8 s1s_obake_0605F19C[];
LIBSYM(X1OBAKE, 0x06060734) extern u8 s1s_obake_06060734[];
LIB(X1OBAKE, 0x0605E2B0) void s1_obake_0605E2B0(void)
{
  x002_prefetch_exit(4);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  ((s32 (*)())((u32)&s1s_obake_0605F124))(0xd9,((u32)((u32)&s1s_obake_06060734)));
  ((s32 (*)())((u32)&s1s_obake_0605F19C))(0xd9);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5b80000,0x3780000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  return;
}

/* X1OBAKE 0x0605E35C: LIB, 2 files */
LIBSYM(X1OBAKE, 0x0605F124) extern u8 s1s_obake_0605F124[];
LIBSYM(X1OBAKE, 0x0605F19C) extern u8 s1s_obake_0605F19C[];
LIBSYM(X1OBAKE, 0x06060734) extern u8 s1s_obake_06060734[];
LIB(X1OBAKE, 0x0605E35C) void s1_obake_0605E35C(void)
{
  x002_prefetch_exit(5);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  ((s32 (*)())((u32)&s1s_obake_0605F124))(0xd8,((u32)((u32)&s1s_obake_06060734)));
  ((s32 (*)())((u32)&s1s_obake_0605F19C))(0xd8);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5c80000,0x2d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  return;
}

/* X1OBAKE 0x0605E408: LIB, 2 files */
LIBSYM(X1OBAKE, 0x0605F124) extern u8 s1s_obake_0605F124[];
LIBSYM(X1OBAKE, 0x0605F19C) extern u8 s1s_obake_0605F19C[];
LIBSYM(X1OBAKE, 0x06060734) extern u8 s1s_obake_06060734[];
LIB(X1OBAKE, 0x0605E408) void s1_obake_0605E408(void)
{
  x002_prefetch_exit(6);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  ((s32 (*)())((u32)&s1s_obake_0605F124))(0xd7,((u32)((u32)&s1s_obake_06060734)));
  ((s32 (*)())((u32)&s1s_obake_0605F19C))(0xd7);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5c80000,0x2200000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  return;
}

/* X1OBAKE 0x0605F404: LIB, 2 files */
LIBSYM(X1OBAKE, 0x060609EC) extern u8 s1s_obake_060609EC[];
LIB(X1OBAKE, 0x0605F404) void s1_obake_0605F404(void)
{
  gh_uint uVar1;
  int iVar2;
  gh_ushort uVar3;
  int iVar4;
  int iVar5;
  gh_uint uVar6;
  gh_uint uVar7;
  gh_ushort *puVar8;
  gh_ushort *puVar9;
  
  iVar5 = 0;
  puVar9 = (gh_ushort *)((u32)((u32)&s1s_obake_060609EC));
  do {
    uVar7 = 0;
    puVar8 = puVar9;
    do {
      if (iVar5 == 0) {
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        uVar6 = ((int)uVar1 >> 2) + 9;
        if (0x1f < (int)uVar6) {
          uVar6 = 0x1f;
        }
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        iVar4 = (int)uVar1 >> 2;
        if (0x1f < iVar4) {
          iVar4 = 0x1f;
        }
        uVar3 = (gh_ushort)iVar4;
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        iVar4 = (int)uVar1 >> 2;
        iVar2 = (uVar7 & 1) + 4;
LAB_0605f49a:
        uVar1 = iVar4 + iVar2;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar3 = (gh_ushort)((uVar6 & 0x1f) << 10) | (gh_ushort)((uVar1 & 0x1f) << 5) | uVar3 & 0x1f |
                0x8000;
      }
      else if (iVar5 == 1) {
        uVar1 = uVar7 - 0x40;
        uVar3 = 0;
        if (-1 < (int)uVar1) {
          if ((uVar1 & 8) == 0) goto LAB_0605f4ce;
          iVar4 = (int)(uVar1 + ((uVar1 & 0x80000000) != 0)) >> 1;
          uVar6 = iVar4 + 0x15;
          if (0x1f < (int)uVar6) {
            uVar6 = 0x1f;
          }
          iVar2 = iVar4 + 0x10;
          if (0x1f < iVar2) {
            iVar2 = 0x1f;
          }
          uVar3 = (gh_ushort)iVar2;
          iVar2 = (uVar1 & 1) + 0x13;
          goto LAB_0605f49a;
        }
      }
      else {
        uVar3 = 0xffff;
        if ((uVar7 + 10 & 0x20) == 0) {
LAB_0605f4ce:
          uVar3 = 0;
        }
      }
      *puVar8 = uVar3;
      uVar7 = uVar7 + 1;
      puVar8 = puVar8 + 1;
    } while ((int)uVar7 < 0x80);
    puVar9 = puVar9 + 0x80;
    iVar5 = iVar5 + 1;
    if (2 < iVar5) {
      return;
    }
  } while( 1 );
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1MY_BAR ---- */
extern void s1_my_bar_0605EB1C(void);
extern gh_undefined4 s1_my_bar_0605FA78(int param_1);
extern gh_undefined4 s1_my_bar_0605FAC0(int param_1);
extern void s1_my_bar_0605FAF0(int param_1);
extern int s1_my_bar_0605FB40(gh_undefined4 param_1,int param_2,gh_undefined4 param_3);
extern gh_undefined4 s1_my_bar_060602D4(int param_1,int param_2);
extern gh_undefined4 s1_my_bar_0606039C(int param_1,int param_2);
extern void s1_my_bar_060604D4(gh_undefined4 param_1,gh_undefined4 param_2);
extern void s1_my_bar_0606070C(void);
extern void s1_my_bar_0606075C(int param_1);
extern void s1_my_bar_06060994(int param_1);
extern void s1_my_bar_06060A24(int param_1,gh_undefined4 param_2);
extern void s1_my_bar_06060B08(void);
extern void s1_my_bar_06060B88(int param_1);
extern void s1_my_bar_060610F8(int param_1);
extern gh_undefined4 s1_my_bar_06061154(int param_1,gh_undefined4 param_2);
extern gh_undefined4 s1_my_bar_06061188(gh_uint param_1,int param_2,int param_3);
extern int s1_my_bar_06061240(gh_undefined4 param_1,gh_uint *param_2,int param_3,gh_uint param_4,int param_5,int param_6);
extern int s1_my_bar_06061974(gh_undefined4 param_1,int param_2);
extern gh_undefined4 s1_my_bar_06061CD4(void);
/* X1MY_BAR 0x0605EB1C: LIB, 3 files */
LIBSYM(X1MY_BAR, 0x06062DA8) extern u8 s1s_my_bar_06062DA8[];
LIBSYM(X1MY_BAR, 0x06062DAA) extern u8 s1s_my_bar_06062DAA[];
LIBSYM(X1MY_BAR, 0x06062DAC) extern u8 s1s_my_bar_06062DAC[];
LIBSYM(X1MY_BAR, 0x06062DAE) extern u8 s1s_my_bar_06062DAE[];
LIBSYM(X1MY_BAR, 0x06062DB0) extern u8 s1s_my_bar_06062DB0[];
LIBSYM(X1MY_BAR, 0x06062DB1) extern u8 s1s_my_bar_06062DB1[];
LIBSYM(X1MY_BAR, 0x06062DB2) extern u8 s1s_my_bar_06062DB2[];
LIBSYM(X1MY_BAR, 0x06062DB4) extern u8 s1s_my_bar_06062DB4[];
LIBSYM(X1MY_BAR, 0x06062DB5) extern u8 s1s_my_bar_06062DB5[];
LIB(X1MY_BAR, 0x0605EB1C) void s1_my_bar_0605EB1C(void)
{
  short sVar1;
  gh_undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_my_bar_06062DB0));
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_my_bar_06062DB0));
    break;
  case 2:
    (*(volatile u8 *)((u32)((u32)&s1s_my_bar_06062DB2))) = 2;
    goto LAB_0605ebcc;
  case 3:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_my_bar_06062DB4));
    break;
  case 4:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_my_bar_06062DB1));
    break;
  case 5:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_my_bar_06062DB1));
    break;
  case 6:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_my_bar_06062DB5));
    break;
  case 7:
  case 8:
  case 9:
    (*(volatile u8 *)((u32)((u32)&s1s_my_bar_06062DB5 + 0x1))) = 1;
    (*(volatile u8 *)((u32)((u32)&s1s_my_bar_06062DB5 + 0x5))) = 1;
    goto LAB_0605ebcc;
  case 10:
  case 0xb:
    (*(volatile u8 *)((u32)((u32)&s1s_my_bar_06062DB5 + 0x3))) = 1;
    (*(volatile u8 *)((u32)((u32)&s1s_my_bar_06062DB5 + 0x4))) = 1;
    (*(volatile u8 *)((u32)((u32)&s1s_my_bar_06062DB5 + 0x7))) = 1;
    (*(volatile u8 *)((u32)((u32)&s1s_my_bar_06062DB5 + 0x8))) = 1;
    goto LAB_0605ebcc;
  default:
    iVar5 = 0;
    puVar2 = (gh_undefined1 *)((u32)((u32)&s1s_my_bar_06062DB0));
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605ebcc;
  }
  *puVar2 = 1;
LAB_0605ebcc:
  (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAC))) = 4;
  (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DA8))) = 4;
  (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAE))) = -1;
  (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAA))) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + ((u32)((u32)&s1s_my_bar_06062DB0)));
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DA8)))) {
          (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DA8))) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAA))) < iVar7) {
          (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAA))) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAC)))) {
          (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAC))) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAE))) < iVar5) {
          (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAE))) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DA8))) == 4) {
    (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAC))) = 0;
    (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DA8))) = 0;
    (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAE))) = 0x800;
    (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAA))) = 0x800;
  }
  else {
    (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DA8))) = (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DA8))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAA))) = ((*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAA))) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAE)));
    (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAE))) = (4 - (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAC)))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06062DAC))) = sVar1 * 0x200;
    ((s32 (*)())FN1ST(0x0600CE84))(((u32)((u32)&s1s_my_bar_06062DB0)));
  }
  return;
}

/* X1MY_BAR 0x0605FA78: LIB, 5 files */
LIB(X1MY_BAR, 0x0605FA78) gh_undefined4 s1_my_bar_0605FA78(int param_1)
{
  int iVar1;
  gh_undefined4 uVar2;
  
  iVar1 = x002_get_unit_record(param_1);
  uVar2 = 1;
  if (*(short *)(iVar1 + 0x30) == 0) {
    iVar1 = x002_get_unit_record(param_1);
    uVar2 = 1;
    if (*(short *)(iVar1 + 0x2c) == 0) {
      iVar1 = x002_get_unit_record(param_1);
      uVar2 = 1;
      if (*(short *)(iVar1 + 0x2e) == 0) {
        uVar2 = 0;
      }
    }
  }
  return uVar2;
}

/* X1MY_BAR 0x0605FAC0: LIB, 5 files */
LIB(X1MY_BAR, 0x0605FAC0) gh_undefined4 s1_my_bar_0605FAC0(int param_1)
{
  int iVar1;
  gh_undefined4 uVar2;
  
  iVar1 = x002_get_unit_record(param_1);
  uVar2 = 1;
  if ((*(char *)(iVar1 + 0xa6) == '\0') && (uVar2 = 1, *(char *)(iVar1 + 0xa3) == '\0')) {
    uVar2 = 0;
  }
  return uVar2;
}

/* X1MY_BAR 0x0605FAF0: LIB, 5 files */
LIB(X1MY_BAR, 0x0605FAF0) void s1_my_bar_0605FAF0(int param_1)
{
  int iVar1;
  int a0;
  
  iVar1 = x002_get_unit_record(param_1);
  x003_text_style_reset();
  a0 = 3;
  if (*(short *)(iVar1 + 0x82) != 0) {
    iVar1 = s1_my_bar_0605FAC0(param_1);
    a0 = 5;
    if (iVar1 == 0) {
      return;
    }
  }
  x003_text_colour(a0);
  return;
}

/* X1MY_BAR 0x0605FB40: LIB, 5 files */
extern __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) gh_undefined4 s1_my_bar_0605FE14(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_undefined4 param_5);
LIBSYM(X1MY_BAR, 0x06062D7C) extern u8 s1s_my_bar_06062D7C[];
LIBSYM(X1MY_BAR, 0x06062D80) extern u8 s1s_my_bar_06062D80[];
LIBSYM(X1MY_BAR, 0x06062D84) extern u8 s1s_my_bar_06062D84[];
LIBSYM(X1MY_BAR, 0x06062D94) extern u8 s1s_my_bar_06062D94[];
LIBSYM(X1MY_BAR, 0x06062D9C) extern u8 s1s_my_bar_06062D9C[];
LIBSYM(X1MY_BAR, 0x06062DA0) extern u8 s1s_my_bar_06062DA0[];
LIBSYM(X1MY_BAR, 0x060630BC) extern u8 s1s_my_bar_060630BC[];
LIBSYM(X1MY_BAR, 0x06063168) extern u8 s1s_my_bar_06063168[];
LIBSYM(X1MY_BAR, 0x060632BC) extern u8 s1s_my_bar_060632BC[];
LIB(X1MY_BAR, 0x0605FB40) int s1_my_bar_0605FB40(gh_undefined4 param_1,int param_2,gh_undefined4 param_3)
{
  gh_bool bVar1;
  int iVar2;
  int iVar3;
  
  bVar1 = 0;
  ((s32 (*)())0x06054584)();
  iVar3 = 0;
  if (4 < param_2) {
    iVar3 = param_2 + -4;
  }
  iVar2 = 4;
  if (4 >= param_2) {
    iVar2 = param_2;
  }
  (*(gh_code *)0x6088048)();
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))) = x003_window_open(0xf8,0xb4,0x72,0x4e,0);
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))) == 0) goto LAB_0605fd96;
    ((s32 (*)())((u32)&s1_my_bar_0605FE14))((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),param_1,param_2,param_3,0);
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) = x003_window_open(0x2c,0xad,0x40,0x40,2);
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) == 0) goto LAB_0605fd96;
    (*(gh_code *)0x6088054)
              ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))),((u32)((u32)&s1s_my_bar_060632BC)),(int)*(short *)(param_2 * 2 + ((u32)((u32)&s1s_my_bar_060630BC))),0x20,0x20,0);
  }
  if (((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D7C))) != 0) ||
     ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D7C))) = x003_window_open(0x85,0xb4,0x54,0x4e,0), (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D7C))) != 0)) {
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) == 0) {
      (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) = x003_cursor_new((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D7C))),0,0x4e,0xf);
    }
    s1_my_bar_0606039C((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D7C))),iVar3);
    ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))),0,iVar2 * 0xf + 4,6);
    while( 1 ) {
      s1st_wait_frames(1);
      ((s32 (*)())FN1ST(0x06011564))();
      if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x060214B4)) != 0) break;
      if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x060214B4)) != 0) {
        s1st_load_wait();
        s1st_sound_cmd(0x201);
        goto LAB_0605fd96;
      }
      if ((((*(volatile u16 *)0x060214B4) & 0x1000) != 0) && (s1st_sound_cmd(0x200), param_2 != 0)) {
        iVar2 = iVar2 + -1;
        param_2 = param_2 + -1;
        bVar1 = 1;
      }
      if ((((*(volatile u16 *)0x060214B4) & 0x2000) != 0) && (s1st_sound_cmd(0x200), param_2 < (*(volatile s16 *)((u32)((u32)&s1s_my_bar_06063168))) + -1)) {
        iVar2 = iVar2 + 1;
        param_2 = param_2 + 1;
        bVar1 = 1;
      }
      if (bVar1) {
        if (iVar2 == -1) {
          iVar3 = iVar3 + -1;
          iVar2 = 0;
        }
        else if (iVar2 == 5) {
          iVar3 = iVar3 + 1;
          iVar2 = 4;
        }
        s1_my_bar_0606039C((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D7C))),iVar3);
        ((s32 (*)())((u32)&s1_my_bar_0605FE14))((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),param_1,param_2,param_3,1);
        (*(gh_code *)0x6088054)
                  ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))),((u32)((u32)&s1s_my_bar_060632BC)),(int)*(short *)(param_2 * 2 + ((u32)((u32)&s1s_my_bar_060630BC))),0x20,0x20,1);
        s1st_wait_frames(2);
        ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))),0,iVar2 * 0xf + 4,6);
        bVar1 = 0;
      }
    }
    param_2 = -1;
    s1st_load_wait();
    s1st_sound_cmd(0x201);
  }
LAB_0605fd96:
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))) = 0;
  }
  return param_2;
}

/* X1MY_BAR 0x060602D4: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x060630BC) extern u8 s1s_my_bar_060630BC[];
LIB(X1MY_BAR, 0x060602D4) gh_undefined4 s1_my_bar_060602D4(int param_1,int param_2)
{
  int iVar1;
  gh_byte *pbVar2;
  
  iVar1 = x002_get_unit_record((int)*(short *)(param_2 * 2 + ((u32)((u32)&s1s_my_bar_060630BC))));
  x003_window_remove_rect(param_1,0,0,*(short *)(param_1 + 8) + 0x12,*(short *)(param_1 + 10) + 8);
  pbVar2 = (gh_byte *)(iVar1 + 0x78);
  x003_print_msg(CLS_P78(pbVar2) + 0x19c,param_1,8,0x14);
  if ((CLS_LE31(CLS_P78(pbVar2))) && (9 < *(gh_byte *)(iVar1 + 0x13))) {
    ((s32 (*)())0x06054578)(param_1,3,0x28,0x30,5);
    x003_print_msg(CLS_PROMO1(CLS_P78(pbVar2)) + 0x19c,param_1,8,0x3a);
  }
  else {
    x003_print_msg(0x69,param_1,8,0x3a);
  }
  return 0;
}

/* X1MY_BAR 0x0606039C: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06062D9C) extern u8 s1s_my_bar_06062D9C[];
LIBSYM(X1MY_BAR, 0x06062DA0) extern u8 s1s_my_bar_06062DA0[];
LIBSYM(X1MY_BAR, 0x060630BC) extern u8 s1s_my_bar_060630BC[];
LIBSYM(X1MY_BAR, 0x06063168) extern u8 s1s_my_bar_06063168[];
LIB(X1MY_BAR, 0x0606039C) gh_undefined4 s1_my_bar_0606039C(int param_1,int param_2)
{
  short *psVar1;
  int iVar2;
  
  x003_window_clear(param_1);
  iVar2 = 0;
  do {
    if ((*(volatile s16 *)((u32)((u32)&s1s_my_bar_06063168))) <= iVar2) break;
    psVar1 = (short *)((iVar2 + param_2) * 2 + ((u32)((u32)&s1s_my_bar_060630BC)));
    s1_my_bar_0605FAF0((int)*psVar1);
    x003_msg_arg_set((int)*psVar1,1);
    x003_print_msg(0x134,param_1,6,(s16)((int)(short)((short)iVar2 * 0xf + 4)));
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 5);
  x003_text_style_reset();
  if (param_2 + 5 < (int)(*(volatile s16 *)((u32)((u32)&s1s_my_bar_06063168)))) {
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))) == 0) {
      (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))) = x003_cursor_new(param_1,1,0x4000,0);
      ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))),-0x2a,0x21,6);
    }
  }
  else if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))) = 0;
  }
  if (param_2 < 1) {
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))) != 0) {
      ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))));
      (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))) = 0;
    }
  }
  else if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))) = x003_cursor_new(param_1,1,0xc000,0);
    ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))),-0x2a,-0x21,6);
  }
  return 0;
}

/* X1MY_BAR 0x060604D4: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06062F7C) extern u8 s1s_my_bar_06062F7C[];
LIBSYM(X1MY_BAR, 0x06063188) extern u8 s1s_my_bar_06063188[];
LIB(X1MY_BAR, 0x060604D4) void s1_my_bar_060604D4(gh_undefined4 param_1,gh_undefined4 param_2)
{
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063188))) = param_2;
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) = param_1;
  return;
}

/* X1MY_BAR 0x0606070C: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06062D70) extern u8 s1s_my_bar_06062D70[];
LIBSYM(X1MY_BAR, 0x06062D74) extern u8 s1s_my_bar_06062D74[];
LIBSYM(X1MY_BAR, 0x06062D78) extern u8 s1s_my_bar_06062D78[];
LIB(X1MY_BAR, 0x0606070C) void s1_my_bar_0606070C(void)
{
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))) = 0;
  }
  return;
}

/* X1MY_BAR 0x0606075C: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06062D70) extern u8 s1s_my_bar_06062D70[];
LIBSYM(X1MY_BAR, 0x06062D74) extern u8 s1s_my_bar_06062D74[];
LIBSYM(X1MY_BAR, 0x06062D78) extern u8 s1s_my_bar_06062D78[];
LIB(X1MY_BAR, 0x0606075C) void s1_my_bar_0606075C(int param_1)
{
  gh_word wVar1;
  
  wVar1 = 0x71;
  if (param_1 != 0) {
    wVar1 = 0x9b;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))) != 0) {
    *(gh_word *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))) + 0xe) = wVar1;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))) != 0) {
    *(gh_word *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))) + 0xe) = wVar1;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))) != 0) {
    *(gh_word *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))) + 0xe) = wVar1;
    return;
  }
  return;
}

/* X1MY_BAR 0x06060994: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06062D74) extern u8 s1s_my_bar_06062D74[];
LIBSYM(X1MY_BAR, 0x06062F7C) extern u8 s1s_my_bar_06062F7C[];
LIB(X1MY_BAR, 0x06060994) void s1_my_bar_06060994(int param_1)
{
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))) = x003_window_open(0xaa,0x9b,0x3a,0x1c,0);
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))) == 0) {
      return;
    }
  }
  else {
    x003_window_clear((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))));
  }
  x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) + 1,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))),0,0);
  x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) + 2,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))),0x28,0xf);
  x003_print_number(param_1,2,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))),10,0xf);
  return;
}

/* X1MY_BAR 0x06060A24: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06062D78) extern u8 s1s_my_bar_06062D78[];
LIBSYM(X1MY_BAR, 0x06062F7C) extern u8 s1s_my_bar_06062F7C[];
LIB(X1MY_BAR, 0x06060A24) void s1_my_bar_06060A24(int param_1,gh_undefined4 param_2)
{
  gh_word wVar1;
  int a0;
  int a1;
  int iVar2;
  
  a0 = 0;
  iVar2 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc);
  a1 = 0;
  switch(param_2) {
  case 0:
  case 3:
    wVar1 = 0xb7;
    break;
  case 1:
  case 2:
  case 4:
  case 5:
    wVar1 = 0x10a;
    break;
  default:
    goto switchD_06060a4e_default;
  }
  a0 = (int)(short)wVar1;
  a1 = 0x9b;
switchD_06060a4e_default:
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))) = x003_window_open(a0,a1,0x54,0x1c,0);
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))) == 0) {
      return;
    }
  }
  else {
    x003_window_clear((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))));
  }
  x003_text_colour(6);
  x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) + 3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))),0,-1);
  x003_text_style_reset();
  x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) + 4,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))),0x48,0xf);
  x003_print_number(iVar2 - param_1,6,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))),8,0xf);
  return;
}

/* X1MY_BAR 0x06060B08: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06062D94) extern u8 s1s_my_bar_06062D94[];
LIBSYM(X1MY_BAR, 0x06062F8C) extern u8 s1s_my_bar_06062F8C[];
LIBSYM(X1MY_BAR, 0x060631CC) extern u8 s1s_my_bar_060631CC[];
LIB(X1MY_BAR, 0x06060B08) void s1_my_bar_06060B08(void)
{
  int a0;
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = 0;
  do {
    piVar2 = (int *)(iVar1 * 4 + ((u32)((u32)&s1s_my_bar_06062F8C)));
    if (*piVar2 != 0) {
      iVar3 = (short)iVar1 * 0x1c;
      a0 = *(int *)(iVar3 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4)));
      if (a0 != -1) {
        ((s32 (*)())FN1ST(0x060139F8))(a0);
        *(gh_undefined4 *)(iVar3 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4))) = 0xffffffff;
      }
      *piVar2 = 0;
    }
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (iVar1 < 7);
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) = 0;
  }
  return;
}

/* X1MY_BAR 0x06060B88: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06062D80) extern u8 s1s_my_bar_06062D80[];
LIBSYM(X1MY_BAR, 0x06062D88) extern u8 s1s_my_bar_06062D88[];
LIBSYM(X1MY_BAR, 0x06062D8C) extern u8 s1s_my_bar_06062D8C[];
LIBSYM(X1MY_BAR, 0x06062D90) extern u8 s1s_my_bar_06062D90[];
LIBSYM(X1MY_BAR, 0x06062D94) extern u8 s1s_my_bar_06062D94[];
LIBSYM(X1MY_BAR, 0x06062F8C) extern u8 s1s_my_bar_06062F8C[];
LIBSYM(X1MY_BAR, 0x060631CC) extern u8 s1s_my_bar_060631CC[];
LIBSYM(X1MY_BAR, 0x060632C0) extern u8 s1s_my_bar_060632C0[];
LIB(X1MY_BAR, 0x06060B88) void s1_my_bar_06060B88(int param_1)
{
  int a0;
  int iVar1;
  int iVar2;
  
  if ((param_1 != 0) && ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) != 0)) {
    s1st_load_wait();
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) = 0;
    ((s32 (*)())FN1ST(0x060139F8))((*(volatile u32 *)((u32)((u32)&s1s_my_bar_060632C0))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_060632C0))) = -1;
  }
  iVar1 = 0;
  do {
    if (*(int *)(iVar1 * 4 + ((u32)((u32)&s1s_my_bar_06062F8C))) != 0) {
      iVar2 = (short)iVar1 * 0x1c;
      a0 = *(int *)(iVar2 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4)));
      if (a0 != -1) {
        ((s32 (*)())FN1ST(0x060139F8))(a0);
        *(gh_undefined4 *)(iVar2 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4))) = 0xffffffff;
      }
    }
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (iVar1 < 7);
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))) != 0) {
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) != 0) {
      ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))));
      (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) = 0;
    }
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D8C))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D8C))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D8C))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D90))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D90))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D90))) = 0;
  }
  return;
}

/* X1MY_BAR 0x060610F8: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06062FEC) extern u8 s1s_my_bar_06062FEC[];
LIBSYM(X1MY_BAR, 0x060631CC) extern u8 s1s_my_bar_060631CC[];
LIB(X1MY_BAR, 0x060610F8) void s1_my_bar_060610F8(int param_1)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < param_1) {
    iVar1 = 0;
    do {
      ((s32 (*)())FN1ST(0x060139F8))(*(int *)(iVar1 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4))));
      ((s32 (*)())FN1ST(0x060139F8))(*(int *)(iVar1 + ((u32)((u32)&s1s_my_bar_06062FEC + 0x4))));
      *(gh_undefined4 *)(iVar1 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4))) = 0xffffffff;
      *(gh_undefined4 *)(iVar1 + ((u32)((u32)&s1s_my_bar_06062FEC + 0x4))) = 0xffffffff;
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 0x1c;
    } while (iVar2 < param_1);
  }
  return;
}

/* X1MY_BAR 0x06061154: LIB, 5 files */
LIB(X1MY_BAR, 0x06061154) gh_undefined4 s1_my_bar_06061154(int param_1,gh_undefined4 param_2)
{
  gh_undefined4 uVar1;
  
  x003_msg_window(param_1,0x5a,0x14,0x81);
  uVar1 = s1_my_bar_06061974(0,param_2);
  x003_windows_close_all();
  return uVar1;
}

/* X1MY_BAR 0x06061188: LIB, 5 files */
LIB(X1MY_BAR, 0x06061188) gh_undefined4 s1_my_bar_06061188(gh_uint param_1,int param_2,int param_3)
{
  short *psVar1;
  gh_undefined4 uVar2;
  gh_uint a0;
  
  a0 = param_1 & 0xff;
  psVar1 = (short *)x002_item_data((u8)(a0));
  if (param_3 == 1) {
    if (((((*(gh_byte *)((int)psVar1 + 3) & 1) == 0) || (uVar2 = 0, 1 < param_2)) &&
        (((*(gh_byte *)((int)psVar1 + 3) & 8) == 0 || (uVar2 = 0, 1 < param_2)))) &&
       (uVar2 = 0, *psVar1 != 0)) {
      uVar2 = 1;
    }
  }
  else {
    if (param_3 == 2) {
      if ((param_1 & 0x4000) != 0) {
        if ((*(gh_byte *)((int)psVar1 + 3) & 8) == 0) {
          return 1;
        }
        if (param_2 < 2) {
          return 0;
        }
        return 1;
      }
    }
    else if (param_3 == 4) {
      if (a0 < 0x68) {
        if (100 < a0) {
          return 1;
        }
        return 0;
      }
    }
    else {
      if (param_3 != 5) {
        return 1;
      }
      if (a0 == 0x66) {
        return 1;
      }
    }
    uVar2 = 0;
  }
  return uVar2;
}

/* X1MY_BAR 0x06061240: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x0606182C) extern u8 s1s_my_bar_0606182C[];
LIBSYM(X1MY_BAR, 0x06061914) extern u8 s1s_my_bar_06061914[];
LIBSYM(X1MY_BAR, 0x060631CC) extern u8 s1s_my_bar_060631CC[];
LIB(X1MY_BAR, 0x06061240) int s1_my_bar_06061240(gh_undefined4 param_1,gh_uint *param_2,int param_3,gh_uint param_4,int param_5,int param_6)
{
  u32 pipe_frame[197];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  gh_uint uVar5;
  gh_uint *puVar6;
  int *piVar7;
  gh_uint uVar8;
  
  (*(int *)((u8 *)pipe_frame + 0x2D8)) = param_6;
  if (8 < param_6) {
    param_6 = param_6 + -9;
  }
  (*(gh_undefined4 *)((u8 *)pipe_frame + 0x2C8)) = param_1;
  (*(gh_uint * *)((u8 *)pipe_frame + 0x2CC)) = param_2;
  (*(int *)((u8 *)pipe_frame + 0x2D0)) = param_3;
  (*(gh_uint *)((u8 *)pipe_frame + 0x2D4)) = param_4;
  ((s32 (*)())FN1ST(0x06012FF8))((*(volatile u32 *)0x06068024),(int)((char *)((u8 *)pipe_frame + 0x0)));
  (*(int *)((u8 *)pipe_frame + 0x2DC)) = 0;
  if ((int)(*(gh_uint *)((u8 *)pipe_frame + 0x2D4)) < (int)(param_5 + (*(gh_uint *)((u8 *)pipe_frame + 0x2D4)))) {
    (*(char * *)((u8 *)pipe_frame + 0x2E0)) = ((char *)((u8 *)pipe_frame + 0x84));
    piVar7 = (int *)((*(gh_uint *)((u8 *)pipe_frame + 0x2D4)) * 0x1c + ((u32)((u32)&s1s_my_bar_060631CC)));
    uVar5 = (*(gh_uint *)((u8 *)pipe_frame + 0x2D4));
    do {
      puVar6 = (*(gh_uint * *)((u8 *)pipe_frame + 0x2CC)) + 1;
      uVar8 = *(*(gh_uint * *)((u8 *)pipe_frame + 0x2CC));
      (*(gh_uint * *)((u8 *)pipe_frame + 0x2CC)) = puVar6;
      if ((uVar8 & 0xff) != 0) {
        if ((*(int *)((u8 *)pipe_frame + 0x2D8)) < 9) {
          piVar7[3] = (uVar5 - (*(gh_uint *)((u8 *)pipe_frame + 0x2D4))) * 0x1e + (*(int *)((u8 *)pipe_frame + 0x2D0)) + 0x10;
          iVar1 = 0xe;
        }
        else {
          iVar1 = 10;
          if (1 < (int)uVar5) {
            iVar1 = 0x18;
          }
          piVar7[3] = ((int)((uVar5 - (*(gh_uint *)((u8 *)pipe_frame + 0x2D4))) + (gh_uint)((uVar5 - (*(gh_uint *)((u8 *)pipe_frame + 0x2D4)) & 0x80000000) != 0)) >> 1
                      ) * 0x1e + (*(int *)((u8 *)pipe_frame + 0x2D0)) + iVar1 + 8;
          iVar1 = (uVar5 + ((int)(((uVar5 & 0x80000000) != 0) + uVar5) >> 1) * -2) * 0x19 + 0x1b;
        }
        piVar7[4] = iVar1;
        piVar7[5] = 0x18;
        piVar7[6] = 0x18;
        ((s32 (*)())FN1ST(0x06012FF8))(*(int *)((*(volatile u32 *)0x0606803C) + (uVar8 & 0xff) * 4) + 0x2d0000,(int)(*(char * *)((u8 *)pipe_frame + 0x2E0)));
        pcVar4 = (*(char * *)((u8 *)pipe_frame + 0x2E0));
        (*(char * *)((u8 *)pipe_frame + 0x2E8)) = ((char *)((u8 *)pipe_frame + 0x40));
        (*(char * *)((u8 *)pipe_frame + 0x2E4)) = ((char *)((u8 *)pipe_frame + 0x0));
        if ((((int)uVar5 < 2) &&
            ((*(char * *)((u8 *)pipe_frame + 0x2E4)) = ((char *)((u8 *)pipe_frame + 0x0)), iVar1 = s1_my_bar_06061188(uVar8,uVar5,param_6), iVar1 != 0)) &&
           ((*(int *)((u8 *)pipe_frame + 0x2D8)) < 9)) {
          iVar1 = 0;
          do {
            iVar2 = 0;
            do {
              pcVar3 = pcVar4;
              if (*(*(char * *)((u8 *)pipe_frame + 0x2E4)) != '\0') {
                *pcVar3 = *(*(char * *)((u8 *)pipe_frame + 0x2E4));
              }
              iVar2 = iVar2 + 1;
              (*(char * *)((u8 *)pipe_frame + 0x2E4)) = (*(char * *)((u8 *)pipe_frame + 0x2E4)) + 1;
              pcVar4 = pcVar3 + 1;
            } while (iVar2 < 8);
            iVar1 = iVar1 + 1;
            pcVar4 = pcVar3 + 0x11;
          } while (iVar1 < 8);
        }
        pcVar4 = (*(char * *)((u8 *)pipe_frame + 0x2E0)) + 0x180;
        if (((uVar8 & 0x4000) != 0) && (iVar1 = s1_my_bar_06061188(uVar8,uVar5,param_6), iVar1 != 0)) {
          iVar1 = 0;
          do {
            pcVar4 = pcVar4 + 0x10;
            iVar2 = 0;
            do {
              if (*(*(char * *)((u8 *)pipe_frame + 0x2E8)) != '\0') {
                *pcVar4 = *(*(char * *)((u8 *)pipe_frame + 0x2E8));
              }
              pcVar4 = pcVar4 + 1;
              iVar2 = iVar2 + 1;
              (*(char * *)((u8 *)pipe_frame + 0x2E8)) = (*(char * *)((u8 *)pipe_frame + 0x2E8)) + 1;
            } while (iVar2 < 8);
            iVar1 = iVar1 + 1;
          } while (iVar1 < 8);
        }
        if (piVar7[1] == -1) {
          /* r7 = 0 (the branch's delay slot) and 0x10000 pushed as a fifth argument, which 0x0606182C reads (6 Nov 2026,
             S1 fixer 02: without them the callee wrote a frame address into 0x060CA0BC) */
          ((s32 (*)())((u32)&s1s_my_bar_0606182C))((*(gh_undefined4 *)((u8 *)pipe_frame + 0x2C8)),piVar7,((char *)((u8 *)pipe_frame + 0x84)),0,0x10000);
        }
        else {
          ((s32 (*)())((u32)&s1s_my_bar_06061914))(piVar7,((char *)((u8 *)pipe_frame + 0x84)),0x10000,0);
        }
        iVar1 = s1_my_bar_06061188(uVar8,uVar5,param_6);
        if (iVar1 == 0) {
          *(int *)(*piVar7 + 0xc) = *(int *)(*piVar7 + 0xc) + -0x8000;
        }
        (*(int *)((u8 *)pipe_frame + 0x2DC)) = (*(int *)((u8 *)pipe_frame + 0x2DC)) + 1;
      }
      uVar5 = uVar5 + 1;
      piVar7 = piVar7 + 7;
    } while ((int)uVar5 < (int)(param_5 + (*(gh_uint *)((u8 *)pipe_frame + 0x2D4))));
  }
  return (*(int *)((u8 *)pipe_frame + 0x2DC));
}

/* X1MY_BAR 0x06061974: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06061DE8) extern u8 s1s_my_bar_06061DE8[];
LIBSYM(X1MY_BAR, 0x06062DA4) extern u8 s1s_my_bar_06062DA4[];
LIBSYM(X1MY_BAR, 0x06062DA5) extern u8 s1s_my_bar_06062DA5[];
LIBSYM(X1MY_BAR, 0x0606330C) extern u8 s1s_my_bar_0606330C[];
LIBSYM(X1MY_BAR, 0x06063310) extern u8 s1s_my_bar_06063310[];
LIBSYM(X1MY_BAR, 0x06063314) extern u8 s1s_my_bar_06063314[];
LIBSYM(X1MY_BAR, 0x06063318) extern u8 s1s_my_bar_06063318[];
LIBSYM(X1MY_BAR, 0x0606331C) extern u8 s1s_my_bar_0606331C[];
LIBSYM(X1MY_BAR, 0x06063320) extern u8 s1s_my_bar_06063320[];
LIBSYM(X1MY_BAR, 0x0606332C) extern u8 s1s_my_bar_0606332C[];
LIBSYM(X1MY_BAR, 0x06063334) extern u8 s1s_my_bar_06063334[];
LIBSYM(X1MY_BAR, 0x0606333C) extern u8 s1s_my_bar_0606333C[];
LIB(X1MY_BAR, 0x06061974) int s1_my_bar_06061974(gh_undefined4 param_1,int param_2)
{
  gh_bool bVar1;
  gh_bool bVar2;
  int iVar3;
  int iVar4;
  char cVar5;
  char cVar7;
  gh_dword dVar6;
  int *piVar8;
  int iVar9;
  gh_uint a4;
  gh_bool bVar10;
  
  cVar7 = '\0';
  (*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) = '\0';
  (*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA5))) = '\0';
  bVar1 = 0;
  bVar2 = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606330C))) = x003_element_alloc();
  if (((*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606330C))) == 0) || ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063310))) = x003_element_alloc(), (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063310))) == 0)) {
    iVar3 = -1;
  }
  else {
    *(gh_undefined2 *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606330C))) + 8) = 0x10;
    *(gh_undefined2 *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606330C))) + 10) = 0xc;
    *(gh_undefined2 *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063310))) + 8) = 0x10;
    *(gh_undefined2 *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063310))) + 10) = 0xc;
    iVar3 = 0;
    ((s32 (*)())FN1ST(0x06012FF8))(((u32)((u32)&s1s_my_bar_06063314)),0x60be000);
    do {
      iVar9 = 0;
      do {
        iVar4 = s1st_vdp1_slot_find_free();
        *(int *)(iVar3 * 8 + ((u32)((u32)&s1s_my_bar_0606333C)) + iVar9 * 4) = iVar4;
        iVar4 = s1st_vdp1_slot_alloc
                          (iVar4,0x20,0x18,2,iVar3 * 0x600 + iVar9 * 0x300 + 0x60be000,0x40);
        *(int *)(iVar3 * 8 + ((u32)((u32)&s1s_my_bar_0606332C)) + iVar9 * 4) = iVar4;
        iVar9 = (int)(char)((char)iVar9 + '\x01');
      } while (1 >= iVar9);
      iVar3 = (int)(char)((char)iVar3 + '\x01');
      a4 = (gh_uint)(1 < iVar9);
    } while ((int)a4 >= iVar3);
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063318))) = x003_window_open_se(0x6b,param_2,0x20,0x18,(gh_uint)((int)a4 < iVar3));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606331C))) = x003_window_open_se(0xd6,param_2,0x20,0x18,a4);
    iVar9 = x003_window_open_se(0xa0,param_2,0x30,0x10,0);
    iVar3 = (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063318)));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063320))) = iVar9;
    *(gh_undefined2 *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063318))) + 0x16) = 3;
    *(gh_undefined2 *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606331C))) + 0x16) = 4;
    *(gh_undefined2 *)(iVar9 + 0x16) = 5;
    ((s32 (*)())((u32)&s1s_my_bar_06061DE8))(iVar3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606330C))),(*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606333C))),(*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606332C))),0x20,0x18,0x60be000,0,0x10000);
    ((s32 (*)())((u32)&s1s_my_bar_06061DE8))((*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606331C))),(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063310))),(*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606333C + 0x8))),(*(volatile s32 *)((u32)((u32)&s1s_my_bar_06063334))),0x20,0x18,0x60be600,0,0x10000
              );
    x003_window_clear((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063320))));
    x003_text_style_reset();
    x003_print_msg(0x76,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063320))),8,0);
    do {
      cVar7 = cVar7 + '\x01';
      if ('\x06' < cVar7) {
        if ((*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) == '\0') {
          bVar10 = !bVar1;
          dVar6 = ((u32)((u32)&s1s_my_bar_0606332C));
          iVar3 = (*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606330C)));
          bVar1 = bVar10;
LAB_06061bae:
          *(short *)(iVar3 + 0x18) = (short)(*(int *)(dVar6 + (gh_uint)bVar10 * 4) >> 3);
        }
        else if ((*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) == '\x01') {
          bVar10 = !bVar2;
          dVar6 = ((u32)((u32)&s1s_my_bar_06063334));
          iVar3 = (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063310)));
          bVar2 = bVar10;
          goto LAB_06061bae;
        }
        cVar7 = '\0';
      }
      if ((*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA5))) == '\0') {
        iVar3 = *(int *)((*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) * 4 + ((u32)((u32)&s1s_my_bar_0606330C)));
        *(int *)(iVar3 + 0xc) = *(int *)(iVar3 + 0xc) + 0x1000;
      }
      if ((*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA5))) == '\x01') {
        iVar3 = *(int *)((*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) * 4 + ((u32)((u32)&s1s_my_bar_0606330C)));
        *(int *)(iVar3 + 0xc) = *(int *)(iVar3 + 0xc) + -0x1000;
      }
      iVar3 = (int)(*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4)));
      piVar8 = (int *)(iVar3 * 4 + ((u32)((u32)&s1s_my_bar_0606330C)));
      if ((int)0x14fff < *(int *)(*piVar8 + 0xc)) {
        (*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA5))) = '\x01';
      }
      if (*(int *)(*piVar8 + 0xc) < (int)0xffff) {
        (*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA5))) = '\0';
      }
      iVar9 = (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063310)));
      if ((iVar3 == 0) || (iVar9 = (*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606330C))), iVar3 == 1)) {
        *(gh_dword *)(iVar9 + 0xc) = 0x10000;
      }
      s1st_wait_frames(1);
      cVar5 = s1_my_bar_06061CD4();
    } while (-1 < cVar5);
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063318))));
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606331C))));
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063320))));
    s1st_wait_frames(1);
    ((s32 (*)())FN1ST(0x060139F8))((*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606333C))));
    ((s32 (*)())FN1ST(0x060139F8))((*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606333C + 0x4))));
    ((s32 (*)())FN1ST(0x060139F8))((*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606333C + 0x8))));
    ((s32 (*)())FN1ST(0x060139F8))((*(volatile u32 *)((u32)((u32)&s1s_my_bar_0606333C + 0xC))));
    if (cVar5 == -1) {
      iVar3 = (int)(*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4)));
    }
    else {
      iVar3 = 0;
      if (cVar5 == -2) {
        iVar3 = 1;
      }
    }
  }
  return iVar3;
}

/* X1MY_BAR 0x06061CD4: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06062DA4) extern u8 s1s_my_bar_06062DA4[];
LIBSYM(X1MY_BAR, 0x06063320) extern u8 s1s_my_bar_06063320[];
LIB(X1MY_BAR, 0x06061CD4) gh_undefined4 s1_my_bar_06061CD4(void)
{
  ((s32 (*)())FN1ST(0x06011564))();
  if (((*(volatile s16 *)0x060214B4) & 0x4000) != 0) {
    s1st_sound_cmd(0x201);
    if ((*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) == '\x01') {
      x003_window_clear((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063320))));
      x003_text_style_reset();
      x003_print_msg(0x76,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063320))),8,0);
    }
    if ((*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) < '\x01') {
      return 0;
    }
    (*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) = (*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) + -1;
    return 0;
  }
  if (((int)(short)(*(volatile s16 *)0x060214B4) & 0x8000U) == 0) {
    if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x0602114C)) != 0) {
      s1st_sound_cmd(0x201);
      return 0xffffffff;
    }
    if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x0602114C)) != 0) {
      s1st_sound_cmd(0x201);
      return 0xfffffffe;
    }
  }
  else {
    s1st_sound_cmd(0x201);
    if ((*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) == '\0') {
      x003_window_clear((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063320))));
      x003_text_style_reset();
      x003_print_msg(0x77,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06063320))),6,0);
    }
    if ((*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) < '\x01') {
      (*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) = (*(volatile s8 *)((u32)((u32)&s1s_my_bar_06062DA4))) + '\x01';
    }
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1OBCHUR ---- */
extern void s1_obchur_0605E0F0(void);
/* X1OBCHUR 0x0605E0F0: LIB, 2 files */
LIBSYM(X1OBCHUR, 0x0605FDC8) extern u8 s1s_obchur_0605FDC8[];
LIBSYM(X1OBCHUR, 0x0605FE40) extern u8 s1s_obchur_0605FE40[];
LIBSYM(X1OBCHUR, 0x06060498) extern u8 s1s_obchur_06060498[];
LIBSYM(X1OBCHUR, 0x060604C8) extern u8 s1s_obchur_060604C8[];
LIB(X1OBCHUR, 0x0605E0F0) void s1_obchur_0605E0F0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  ((s32 (*)())((u32)&s1s_obchur_0605FDC8))(0x2c,((u32)((u32)&s1s_obchur_060604C8)));
  ((s32 (*)())((u32)&s1s_obchur_0605FDC8))(0x2d,((u32)((u32)&s1s_obchur_06060498)));
  ((s32 (*)())((u32)&s1s_obchur_0605FE40))(0x2c);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6a00000,0x5200000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1OP102 ---- */
extern void s1_op102_0605EFFC(void);
/* X1OP102 0x0605EFFC: LIB, 4 files */
LIBSYM(X1OP102, 0x0605F9BC) extern u8 s1s_op102_0605F9BC[];
LIBSYM(X1OP102, 0x0605FA3C) extern u8 s1s_op102_0605FA3C[];
LIBSYM(X1OP102, 0x060606C8) extern u8 s1s_op102_060606C8[];
LIBSYM(X1OP102, 0x06060820) extern u8 s1s_op102_06060820[];
LIBSYM(X1OP102, 0x060610B0) extern u8 s1s_op102_060610B0[];
LIBSYM(X1OP102, 0x060610B4) extern u8 s1s_op102_060610B4[];
LIBSYM(X1OP102, 0x060610B8) extern u8 s1s_op102_060610B8[];
LIB(X1OP102, 0x0605EFFC) void s1_op102_0605EFFC(void)
{
  gh_undefined4 uVar1;
  
  (*(gh_byte *volatile *)((u32)((u32)&s1s_op102_060610B8))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(gh_byte *volatile *)((u32)((u32)&s1s_op102_060610B8))) & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_op102_060610B4))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_op102_060610B0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_op102_060610B4))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_op102_060610B0))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_op102_0605F9BC))();
  uVar1 = ((s32 (*)())((u32)&s1s_op102_0605FA3C))(((u32)((u32)&s1s_op102_060606C8)));
  (*(volatile u32 *)((u32)((u32)&s1s_op102_06060820))) = 0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1OP103 ---- */
extern int s1_op103_0605E080(void);
extern int s1_op103_0605E0AC(void);
extern int s1_op103_0605E698(void);
extern void s1_op103_06060138(void);
/* X1OP103 0x0605E080: LIB, 2 files */
LIB(X1OP103, 0x0605E080) int s1_op103_0605E080(void)
{
  int iVar1;
  
  x002_prefetch_exit(2);
  iVar1 = x002_flag_set(0x301);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return iVar1;
}

/* X1OP103 0x0605E0AC: LIB, 3 files */
LIB(X1OP103, 0x0605E0AC) int s1_op103_0605E0AC(void)
{
  int iVar1;
  
  x002_prefetch_exit(3);
  iVar1 = x002_flag_set(0x300);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return iVar1;
}

/* X1OP103 0x0605E698: LIB, 4 files */
LIBSYM(X1OP103, 0x060614A4) extern u8 s1s_op103_060614A4[];
LIB(X1OP103, 0x0605E698) int s1_op103_0605E698(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_op103_060614A4))(2,10,0x7a0);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1OP103 0x06060138: LIB, 4 files */
LIBSYM(X1OP103, 0x060624F8) extern u8 s1s_op103_060624F8[];
LIBSYM(X1OP103, 0x06062508) extern u8 s1s_op103_06062508[];
LIBSYM(X1OP103, 0x06062518) extern u8 s1s_op103_06062518[];
LIBSYM(X1OP103, 0x06062528) extern u8 s1s_op103_06062528[];
LIBSYM(X1OP103, 0x06062574) extern u8 s1s_op103_06062574[];
LIBSYM(X1OP103, 0x06062576) extern u8 s1s_op103_06062576[];
LIBSYM(X1OP103, 0x06062578) extern u8 s1s_op103_06062578[];
LIBSYM(X1OP103, 0x0606257A) extern u8 s1s_op103_0606257A[];
LIB(X1OP103, 0x06060138) void s1_op103_06060138(void)
{
  int iVar1;
  gh_dword a0;
  int a0_00;
  
  (*(volatile u16 *)((u32)((u32)&s1s_op103_06062574))) = 0;
  (*(volatile u16 *)((u32)((u32)&s1s_op103_06062576))) = 0;
  (*(volatile u16 *)((u32)((u32)&s1s_op103_06062578))) = 0x800;
  (*(volatile u16 *)((u32)((u32)&s1s_op103_0606257A))) = 0x800;
  a0_00 = 0x303;
  iVar1 = x002_flag_test(0x303);
  if (iVar1 == 0) {
    a0_00 = 0x302;
    iVar1 = x002_flag_test(0x302);
    if (iVar1 == 0) {
      a0_00 = 0x301;
      iVar1 = x002_flag_test(0x301);
      if (iVar1 == 0) {
        (*(volatile u16 *)((u32)((u32)&s1s_op103_06062576))) = 0x600;
        (*(volatile u16 *)((u32)((u32)&s1s_op103_0606257A))) = 0x7ff;
        a0 = ((u32)((u32)&s1s_op103_060624F8));
        a0_00 = 0x300;
      }
      else {
        (*(volatile u16 *)((u32)((u32)&s1s_op103_06062576))) = 0x400;
        (*(volatile u16 *)((u32)((u32)&s1s_op103_0606257A))) = 0x5ff;
        a0 = ((u32)((u32)&s1s_op103_06062508));
      }
    }
    else {
      (*(volatile u16 *)((u32)((u32)&s1s_op103_06062576))) = 0x200;
      (*(volatile u16 *)((u32)((u32)&s1s_op103_0606257A))) = 0x3ff;
      a0 = ((u32)((u32)&s1s_op103_06062518));
    }
  }
  else {
    (*(volatile u16 *)((u32)((u32)&s1s_op103_06062576))) = 0;
    (*(volatile u16 *)((u32)((u32)&s1s_op103_0606257A))) = 0x1ff;
    a0 = ((u32)((u32)&s1s_op103_06062528));
  }
  x002_flag_clear(a0_00);
  if (a0 != 0) {
    ((s32 (*)())FN1ST(0x0600CE84))(a0);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1RINJIN ---- */
extern int s1_rinjin_0605E0EC(void);
/* X1RINJIN 0x0605E0EC: LIB, 2 files */
LIBSYM(X1RINJIN, 0x0605EFDC) extern u8 s1s_rinjin_0605EFDC[];
LIBSYM(X1RINJIN, 0x06060594) extern u8 s1s_rinjin_06060594[];
LIB(X1RINJIN, 0x0605E0EC) int s1_rinjin_0605E0EC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0xe,0);
  ((s32 (*)())((u32)&s1s_rinjin_0605EFDC))(0xffffffff);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)((u32)((u32)&s1s_rinjin_06060594)));
  x022_say(0xe,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1RINO ---- */
extern void s1_rino_060607C0(int *param_1,int param_2);
/* X1RINO 0x060607C0: LIB, 2 files */
LIB(X1RINO, 0x060607C0) void s1_rino_060607C0(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  gh_code *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int a1;
  
  iVar6 = param_1[8];
  iVar7 = param_1[9];
  if (param_2 == 0) {
    for (iVar5 = 0; iVar5 < iVar6 * iVar7; iVar5 = iVar5 + 1) {
      iVar3 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar5 * 4) = ((gh_ushort)iVar3 & 0x3ff) - 2000;
      *(gh_undefined2 *)(*param_1 + iVar5 * 4 + 2) = 0;
    }
    iVar5 = 0;
    if (0 < iVar6 * iVar7) {
      do {
        iVar3 = iVar5 * 4;
        *(gh_word *)(iVar3 + param_1[5]) = 0xff;
        *(gh_word *)(param_1[5] + iVar3 + 2) = 0xb4;
        if ((iVar5 < iVar6) || (iVar6 * (iVar7 + -1) <= iVar5)) {
          *(gh_word *)(param_1[5] + iVar3 + 2) = 0xb4;
          *(gh_word *)(iVar3 + param_1[5]) = 0xf0;
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < iVar6 * iVar7);
    }
    *(gh_undefined2 *)param_1[5] = 0;
    *(gh_undefined2 *)(param_1[5] + 2) = 0x10;
    iVar6 = iVar6 * iVar7 * 4;
    *(gh_undefined2 *)(param_1[5] + iVar6 + -4) = 0;
    *(gh_undefined2 *)(iVar6 + param_1[5] + -2) = 0x10;
  }
  else {
    if (((*(volatile s16 *)0x060214AC) & 8) == 0) {
      pcVar4 = (gh_code *)0x6020e14;
      iVar5 = s1st___sdivsi3(0x1400,iVar6 * iVar7);
      iVar3 = (*pcVar4)(param_2,iVar5);
      if (param_2 != iVar3 * iVar5) {
        return;
      }
    }
    iVar5 = 0;
    do {
      iVar5 = iVar5 + 1;
      iVar3 = s1st_rand16();
      a1 = iVar6 * iVar7;
      iVar1 = s1st___sdivsi3(iVar3,a1);
      iVar2 = s1st_rand16();
      *(gh_ushort *)((iVar3 - iVar1 * a1) * 4 + *param_1 + 2) = ((gh_ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
    } while (iVar5 < 2);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1RINOIN ---- */
extern gh_undefined4 s1_rinoin_06062238(gh_undefined4 param_1,gh_uint *param_2,int param_3,int param_4,int param_5);
extern gh_undefined4 s1_rinoin_060624C0(gh_undefined4 param_1);
/* X1RINOIN 0x06062238: LIB, 2 files */
LIBSYM(X1RINOIN, 0x060620F0) extern u8 s1s_rinoin_060620F0[];
LIBSYM(X1RINOIN, 0x060621D8) extern u8 s1s_rinoin_060621D8[];
LIBSYM(X1RINOIN, 0x060625B0) extern u8 s1s_rinoin_060625B0[];
LIBSYM(X1RINOIN, 0x06065030) extern u8 s1s_rinoin_06065030[];
LIBSYM(X1RINOIN, 0x060650A0) extern u8 s1s_rinoin_060650A0[];
LIB(X1RINOIN, 0x06062238) gh_undefined4 s1_rinoin_06062238(gh_undefined4 param_1,gh_uint *param_2,int param_3,int param_4,int param_5)
{
  gh_dword dVar1;
  gh_uint *puVar2;
  gh_uint *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  dVar1 = ((u32)((u32)&s1s_rinoin_06065030));
  (*(volatile u32 *)((u32)((u32)&s1s_rinoin_06065030 + 0x10))) = param_4 + -0xc;
  (*(volatile u32 *)((u32)((u32)&s1s_rinoin_06065030 + 0x28))) = param_3 + -0x18;
  (*(volatile u32 *)((u32)((u32)&s1s_rinoin_06065030 + 0x44))) = param_3 + 0x18;
  (*(volatile u32 *)((u32)((u32)&s1s_rinoin_06065030 + 0x64))) = param_4 + 0xc;
  iVar5 = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_rinoin_06065030 + 0xC))) = param_3;
  (*(volatile u32 *)((u32)((u32)&s1s_rinoin_06065030 + 0x2C))) = param_4;
  (*(volatile u32 *)((u32)((u32)&s1s_rinoin_06065030 + 0x48))) = param_4;
  (*(volatile u32 *)((u32)((u32)&s1s_rinoin_06065030 + 0x60))) = param_3;
  ((s32 (*)())FN1ST(0x06012FF8))((*(volatile u32 *)0x06068000),0x60be180);
  puVar2 = (gh_uint *)((u32)((u32)&s1s_rinoin_060650A0));
  iVar4 = 0;
  puVar3 = param_2;
  do {
    *puVar2 = *puVar3 & 0xff;
    *(gh_undefined4 *)(dVar1 + 0x14) = 0x18;
    *(gh_undefined4 *)(dVar1 + 0x18) = 0x18;
    if ((param_5 == 1) || (param_5 == 3)) {
      iVar5 = *(int *)((*(volatile u32 *)0x0606803C) + *puVar2 * 4);
    }
    if ((param_5 == 2) || (param_5 == 4)) {
      iVar5 = *(int *)(SPELL_ICON_TAB_ADDR(*(volatile u32 *)0x06068030) + *puVar2 * 4) + 0xff8e;
    }
    ((s32 (*)())FN1ST(0x06012FF8))(iVar5 + 0x2d0000,0x60be480);
    (*(gh_code *)0x60680b4)(0x60be180,0x60be480,*puVar2 == 0);
    if ((param_5 == 1) || (param_5 == 3)) {
      ((s32 (*)())((u32)&s1s_rinoin_060625B0))((*(volatile u32 *)0x06068054),(s16)((int)(short)*(gh_undefined4 *)(iVar4 + (int)param_2)));
    }
    switch(param_5) {
    case 1:
    case 2:
      ((s32 (*)())((u32)&s1s_rinoin_060620F0))(param_1,dVar1,(*(volatile u32 *)0x06068054),0,0x10000);
      break;
    case 3:
    case 4:
      ((s32 (*)())((u32)&s1s_rinoin_060621D8))(dVar1,(*(volatile u32 *)0x06068054),0x10000);
    }
    dVar1 = dVar1 + 0x1c;
    puVar2 = puVar2 + 1;
    iVar4 = iVar4 + 4;
    iVar6 = iVar6 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar6 < 4);
  return 0;
}

/* X1RINOIN 0x060624C0: LIB, 2 files */
LIBSYM(X1RINOIN, 0x060650A0) extern u8 s1s_rinoin_060650A0[];
LIBSYM(X1RINOIN, 0x060650A4) extern u8 s1s_rinoin_060650A4[];
LIBSYM(X1RINOIN, 0x060650A8) extern u8 s1s_rinoin_060650A8[];
LIBSYM(X1RINOIN, 0x060650AC) extern u8 s1s_rinoin_060650AC[];
LIB(X1RINOIN, 0x060624C0) gh_undefined4 s1_rinoin_060624C0(gh_undefined4 param_1)
{
  ((s32 (*)())FN1ST(0x06011564))();
  if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x060214B4)) == 0) {
    if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x060214B4)) == 0) {
      if ((((*(volatile u16 *)0x060214B4) & 0x1000) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)((u32)((u32)&s1s_rinoin_060650A0))) != 0)) {
        param_1 = 0;
      }
      if ((((*(volatile u16 *)0x060214B4) & 0x4000) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)((u32)((u32)&s1s_rinoin_060650A4))) != 0)) {
        param_1 = 1;
      }
      if ((((int)(short)(*(volatile u16 *)0x060214B4) & 0x8000U) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)((u32)((u32)&s1s_rinoin_060650A8))) != 0)
         ) {
        param_1 = 2;
      }
      if ((((*(volatile u16 *)0x060214B4) & 0x2000) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)((u32)((u32)&s1s_rinoin_060650AC))) != 0)) {
        param_1 = 3;
      }
    }
    else {
      s1st_sound_cmd(0x201);
      param_1 = 0xfffffffe;
    }
  }
  else {
    s1st_sound_cmd(0x201);
    param_1 = 0xffffffff;
  }
  return param_1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SARA1 ---- */
extern void s1_sara1_0605E284(void);
extern void s1_sara1_0605E34C(void);
extern void s1_sara1_0605E43C(void);
extern void s1_sara1_0605E4F4(void);
extern void s1_sara1_0605E5AC(void);
extern void s1_sara1_0605E664(void);
extern void s1_sara1_0605E71C(void);
extern void s1_sara1_0605E7D8(void);
extern void s1_sara1_0605E8C8(void);
/* X1SARA1 0x0605E284: LIB, 2 files */
LIBSYM(X1SARA1, 0x0605F60C) extern u8 s1s_sara1_0605F60C[];
LIBSYM(X1SARA1, 0x0605F684) extern u8 s1s_sara1_0605F684[];
LIBSYM(X1SARA1, 0x06060ABC) extern u8 s1s_sara1_06060ABC[];
LIBSYM(X1SARA1, 0x06060AEC) extern u8 s1s_sara1_06060AEC[];
LIB(X1SARA1, 0x0605E284) void s1_sara1_0605E284(void)
{
  x002_prefetch_exit(2);
  x002_cutscene_begin();
  *(gh_undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(0x341,((u32)((u32)&s1s_sara1_06060ABC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(0x340,((u32)((u32)&s1s_sara1_06060AEC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F684))(0x340);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2400000,0x6500000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x300);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

/* X1SARA1 0x0605E34C: LIB, 2 files */
LIBSYM(X1SARA1, 0x0605F60C) extern u8 s1s_sara1_0605F60C[];
LIBSYM(X1SARA1, 0x0605F684) extern u8 s1s_sara1_0605F684[];
LIBSYM(X1SARA1, 0x06060ABC) extern u8 s1s_sara1_06060ABC[];
LIB(X1SARA1, 0x0605E34C) void s1_sara1_0605E34C(void)
{
  x002_prefetch_exit(3);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(0x3a8,((u32)((u32)&s1s_sara1_06060ABC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F684))(0x3a8);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2500000,0x4900000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x30d);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

/* X1SARA1 0x0605E43C: LIB, 2 files */
LIBSYM(X1SARA1, 0x0605F60C) extern u8 s1s_sara1_0605F60C[];
LIBSYM(X1SARA1, 0x0605F684) extern u8 s1s_sara1_0605F684[];
LIBSYM(X1SARA1, 0x06060AEC) extern u8 s1s_sara1_06060AEC[];
LIB(X1SARA1, 0x0605E43C) void s1_sara1_0605E43C(void)
{
  x002_prefetch_exit(4);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(0x284,((u32)((u32)&s1s_sara1_06060AEC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F684))(0x284);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2ba0000,0x2800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x308);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  return;
}

/* X1SARA1 0x0605E4F4: LIB, 2 files */
LIBSYM(X1SARA1, 0x0605F60C) extern u8 s1s_sara1_0605F60C[];
LIBSYM(X1SARA1, 0x0605F684) extern u8 s1s_sara1_0605F684[];
LIBSYM(X1SARA1, 0x06060ABC) extern u8 s1s_sara1_06060ABC[];
LIB(X1SARA1, 0x0605E4F4) void s1_sara1_0605E4F4(void)
{
  x002_prefetch_exit(5);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(0x282,((u32)((u32)&s1s_sara1_06060ABC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F684))(0x282);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2700000,0x1c00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x306);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  return;
}

/* X1SARA1 0x0605E5AC: LIB, 2 files */
LIBSYM(X1SARA1, 0x0605F60C) extern u8 s1s_sara1_0605F60C[];
LIBSYM(X1SARA1, 0x0605F684) extern u8 s1s_sara1_0605F684[];
LIBSYM(X1SARA1, 0x06060ABC) extern u8 s1s_sara1_06060ABC[];
LIB(X1SARA1, 0x0605E5AC) void s1_sara1_0605E5AC(void)
{
  x002_prefetch_exit(6);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(399,((u32)((u32)&s1s_sara1_06060ABC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F684))(399);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3040000,0x2fc0000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x309);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  return;
}

/* X1SARA1 0x0605E664: LIB, 2 files */
LIBSYM(X1SARA1, 0x0605F60C) extern u8 s1s_sara1_0605F60C[];
LIBSYM(X1SARA1, 0x0605F684) extern u8 s1s_sara1_0605F684[];
LIBSYM(X1SARA1, 0x06060ABC) extern u8 s1s_sara1_06060ABC[];
LIB(X1SARA1, 0x0605E664) void s1_sara1_0605E664(void)
{
  x002_prefetch_exit(7);
  x002_cutscene_begin();
  *(gh_undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(0x18d,((u32)((u32)&s1s_sara1_06060ABC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F684))(0x18d);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3e00000,0x3100000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x304);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  return;
}

/* X1SARA1 0x0605E71C: LIB, 3 files */
LIBSYM(X1SARA1, 0x0605F60C) extern u8 s1s_sara1_0605F60C[];
LIBSYM(X1SARA1, 0x0605F684) extern u8 s1s_sara1_0605F684[];
LIBSYM(X1SARA1, 0x06060ABC) extern u8 s1s_sara1_06060ABC[];
LIBSYM(X1SARA1, 0x06060AEC) extern u8 s1s_sara1_06060AEC[];
LIB(X1SARA1, 0x0605E71C) void s1_sara1_0605E71C(void)
{
  x002_prefetch_exit(1);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(299,((u32)((u32)&s1s_sara1_06060ABC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(0x12a,((u32)((u32)&s1s_sara1_06060AEC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F684))(0x12a);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3e00000,0x2400000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

/* X1SARA1 0x0605E7D8: LIB, 2 files */
LIBSYM(X1SARA1, 0x0605F60C) extern u8 s1s_sara1_0605F60C[];
LIBSYM(X1SARA1, 0x0605F684) extern u8 s1s_sara1_0605F684[];
LIBSYM(X1SARA1, 0x06060AEC) extern u8 s1s_sara1_06060AEC[];
LIB(X1SARA1, 0x0605E7D8) void s1_sara1_0605E7D8(void)
{
  x002_prefetch_exit(8);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(0x178,((u32)((u32)&s1s_sara1_06060AEC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F684))(0x178);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x49c0000,0x39c0000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x305);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  return;
}

/* X1SARA1 0x0605E8C8: LIB, 2 files */
LIBSYM(X1SARA1, 0x0605F60C) extern u8 s1s_sara1_0605F60C[];
LIBSYM(X1SARA1, 0x0605F684) extern u8 s1s_sara1_0605F684[];
LIBSYM(X1SARA1, 0x06060ABC) extern u8 s1s_sara1_06060ABC[];
LIBSYM(X1SARA1, 0x06060AEC) extern u8 s1s_sara1_06060AEC[];
LIB(X1SARA1, 0x0605E8C8) void s1_sara1_0605E8C8(void)
{
  x002_prefetch_exit(9);
  x002_cutscene_begin();
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(0x147,((u32)((u32)&s1s_sara1_06060ABC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F60C))(0x146,((u32)((u32)&s1s_sara1_06060AEC)));
  ((s32 (*)())((u32)&s1s_sara1_0605F684))(0x146);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3d00000,0x4500000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x30b);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SARA2 ---- */
extern void s1_sara2_0605E668(void);
extern void s1_sara2_0605E924(void);
extern void s1_sara2_0605F1B8(void);
/* X1SARA2 0x0605E668: LIB, 2 files */
LIBSYM(X1SARA2, 0x0605FDA4) extern u8 s1s_sara2_0605FDA4[];
LIBSYM(X1SARA2, 0x0605FE1C) extern u8 s1s_sara2_0605FE1C[];
LIBSYM(X1SARA2, 0x06061004) extern u8 s1s_sara2_06061004[];
LIB(X1SARA2, 0x0605E668) void s1_sara2_0605E668(void)
{
  x002_prefetch_exit(8);
  x002_cutscene_begin();
  *(gh_undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  ((s32 (*)())((u32)&s1s_sara2_0605FDA4))(0x489,((u32)((u32)&s1s_sara2_06061004)));
  ((s32 (*)())((u32)&s1s_sara2_0605FE1C))(0x489);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4a00000,0x4e80000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  return;
}

/* X1SARA2 0x0605E924: LIB, 2 files */
LIBSYM(X1SARA2, 0x0605FDA4) extern u8 s1s_sara2_0605FDA4[];
LIBSYM(X1SARA2, 0x0605FE1C) extern u8 s1s_sara2_0605FE1C[];
LIBSYM(X1SARA2, 0x06061004) extern u8 s1s_sara2_06061004[];
LIBSYM(X1SARA2, 0x06061034) extern u8 s1s_sara2_06061034[];
LIB(X1SARA2, 0x0605E924) void s1_sara2_0605E924(void)
{
  x002_cutscene_begin();
  *(gh_undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  ((s32 (*)())((u32)&s1s_sara2_0605FDA4))(0x1a4,((u32)((u32)&s1s_sara2_06061004)));
  ((s32 (*)())((u32)&s1s_sara2_0605FE1C))(0x1a4);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5f00000,0x3f00000);
  x022_wait(10);
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  x022_wait(0xf);
  ((s32 (*)())((u32)&s1s_sara2_0605FDA4))(0x1a4,((u32)((u32)&s1s_sara2_06061034)));
  ((s32 (*)())((u32)&s1s_sara2_0605FDA4))(0x1a5,((u32)((u32)&s1s_sara2_06061004)));
  ((s32 (*)())((u32)&s1s_sara2_0605FE1C))(0x1a5);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5f00000,0x4300000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_to(0,-0x8000);
  x022_wait(5);
  ((s32 (*)())((u32)&s1s_sara2_0605FDA4))(0x1a5,((u32)((u32)&s1s_sara2_06061034)));
  ((s32 (*)())((u32)&s1s_sara2_0605FE1C))(0x1a5);
  x022_actor_turn_to(0,0);
  x002_cutscene_end();
  return;
}

/* X1SARA2 0x0605F1B8: LIB, 2 files */
LIB(X1SARA2, 0x0605F1B8) void s1_sara2_0605F1B8(void)
{
  gh_word wVar1;
  int iVar2;
  gh_undefined4 pipe_r0;
  
  iVar2 = x005_camera_get_target();
  if (*(int *)(iVar2 + 0x10) < (int)0xffe00001) {
    wVar1 = 0x208;
  }
  else {
    wVar1 = 0x1e0;
  }
  pipe_r0 = ((s32 (*)())((s32 (*)())0x06043E14))((int)(short)wVar1);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SARA4 ---- */
extern int s1_sara4_0605F560(void);
/* X1SARA4 0x0605F560: LIB, 2 files */
LIB(X1SARA4, 0x0605F560) int s1_sara4_0605F560(void)
{
  int iVar1;
  int a0;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x434);
  a0 = 1;
  if (iVar1 == 0) {
    s1st_sound_cmd(0x236);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x973;
    a0 = -1;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  x022_say(a0,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1S_RM01 ---- */
extern void s1_s_rm01_0605E0E8(void);
extern void s1_s_rm01_0605E2E4(void);
extern void s1_s_rm01_0605E3C8(void);
extern void s1_s_rm01_0605E4AC(void);
extern void s1_s_rm01_0605E528(void);
extern void s1_s_rm01_0605E5A8(void);
extern void s1_s_rm01_0605E628(void);
extern void s1_s_rm01_0605E6A8(void);
/* X1S_RM01 0x0605E0E8: LIB, 2 files */
LIBSYM(X1S_RM01, 0x0605F634) extern u8 s1s_s_rm01_0605F634[];
LIBSYM(X1S_RM01, 0x0605F6AC) extern u8 s1s_s_rm01_0605F6AC[];
LIBSYM(X1S_RM01, 0x0605F764) extern u8 s1s_s_rm01_0605F764[];
LIBSYM(X1S_RM01, 0x06060C04) extern u8 s1s_s_rm01_06060C04[];
LIBSYM(X1S_RM01, 0x06060C34) extern u8 s1s_s_rm01_06060C34[];
LIB(X1S_RM01, 0x0605E0E8) void s1_s_rm01_0605E0E8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0);
    if (0xdffe < (gh_ushort)(*(short *)(iVar1 + 8) + 0xefffU)) {
      *(gh_undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
      ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1f5,((u32)((u32)&s1s_s_rm01_06060C34)));
      ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1f7,((u32)((u32)&s1s_s_rm01_06060C04)));
      ((s32 (*)())((u32)&s1s_s_rm01_0605F6AC))(0x1f7);
      ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1f5,0x10000000,0x10000000);
      ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1f7,0x10000000,0x10000000);
      x002_flag_set(0x201);
    }
    if ((gh_ushort)(*(short *)(iVar1 + 8) + 0x9000U) < 0x2001) {
      *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
      ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1f5,((u32)((u32)&s1s_s_rm01_06060C04)));
      ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1f7,((u32)((u32)&s1s_s_rm01_06060C34)));
      ((s32 (*)())((u32)&s1s_s_rm01_0605F6AC))(0x1f7);
      ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1f5,0x10000000,0x10000000);
      ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1f7,0x10000000,0x10000000);
      x002_flag_set(0x201);
    }
    x002_cutscene_end();
  }
  return;
}

/* X1S_RM01 0x0605E2E4: LIB, 2 files */
LIBSYM(X1S_RM01, 0x0605F634) extern u8 s1s_s_rm01_0605F634[];
LIBSYM(X1S_RM01, 0x0605F6AC) extern u8 s1s_s_rm01_0605F6AC[];
LIBSYM(X1S_RM01, 0x0605F764) extern u8 s1s_s_rm01_0605F764[];
LIBSYM(X1S_RM01, 0x06060C04) extern u8 s1s_s_rm01_06060C04[];
LIBSYM(X1S_RM01, 0x06060C34) extern u8 s1s_s_rm01_06060C34[];
LIB(X1S_RM01, 0x0605E2E4) void s1_s_rm01_0605E2E4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0);
    if ((gh_ushort)(*(short *)(iVar1 + 8) + 0xd000U) < 0x2001) {
      *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
      ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1f9,((u32)((u32)&s1s_s_rm01_06060C34)));
      ((s32 (*)())((u32)&s1s_s_rm01_0605F6AC))(0x1f9);
      ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1f9,0x10000000,0x10000000);
      x002_flag_set(0x203);
    }
    if ((gh_ushort)(*(short *)(iVar1 + 8) + 0x5000U) < 0x2001) {
      *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
      ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1f9,((u32)((u32)&s1s_s_rm01_06060C04)));
      ((s32 (*)())((u32)&s1s_s_rm01_0605F6AC))(0x1f9);
      ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1f9,0x10000000,0x10000000);
      x002_flag_set(0x203);
    }
    x002_cutscene_end();
  }
  return;
}

/* X1S_RM01 0x0605E3C8: LIB, 2 files */
LIBSYM(X1S_RM01, 0x0605F634) extern u8 s1s_s_rm01_0605F634[];
LIBSYM(X1S_RM01, 0x0605F6AC) extern u8 s1s_s_rm01_0605F6AC[];
LIBSYM(X1S_RM01, 0x0605F764) extern u8 s1s_s_rm01_0605F764[];
LIBSYM(X1S_RM01, 0x06060C04) extern u8 s1s_s_rm01_06060C04[];
LIBSYM(X1S_RM01, 0x06060C34) extern u8 s1s_s_rm01_06060C34[];
LIB(X1S_RM01, 0x0605E3C8) void s1_s_rm01_0605E3C8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0);
    if (0xdffe < (gh_ushort)(*(short *)(iVar1 + 8) + 0xefffU)) {
      *(gh_undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
      ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1fd,((u32)((u32)&s1s_s_rm01_06060C34)));
      ((s32 (*)())((u32)&s1s_s_rm01_0605F6AC))(0x1fd);
      ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1fd,0x10000000,0x10000000);
      x002_flag_set(0x204);
    }
    if ((gh_ushort)(*(short *)(iVar1 + 8) + 0x9000U) < 0x2001) {
      *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
      ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1fd,((u32)((u32)&s1s_s_rm01_06060C04)));
      ((s32 (*)())((u32)&s1s_s_rm01_0605F6AC))(0x1fd);
      ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1fd,0x10000000,0x10000000);
      x002_flag_set(0x204);
    }
    x002_cutscene_end();
  }
  return;
}

/* X1S_RM01 0x0605E4AC: LIB, 2 files */
LIBSYM(X1S_RM01, 0x0605F634) extern u8 s1s_s_rm01_0605F634[];
LIBSYM(X1S_RM01, 0x0605F6AC) extern u8 s1s_s_rm01_0605F6AC[];
LIBSYM(X1S_RM01, 0x0605F764) extern u8 s1s_s_rm01_0605F764[];
LIBSYM(X1S_RM01, 0x06060C34) extern u8 s1s_s_rm01_06060C34[];
LIB(X1S_RM01, 0x0605E4AC) void s1_s_rm01_0605E4AC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    *(gh_undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1ed,((u32)((u32)&s1s_s_rm01_06060C34)));
    ((s32 (*)())((u32)&s1s_s_rm01_0605F6AC))(0x1ed);
    ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1ed,0x10000000,0x10000000);
    x002_flag_set(0x205);
    x002_cutscene_end();
  }
  return;
}

/* X1S_RM01 0x0605E528: LIB, 2 files */
LIBSYM(X1S_RM01, 0x0605F634) extern u8 s1s_s_rm01_0605F634[];
LIBSYM(X1S_RM01, 0x0605F6AC) extern u8 s1s_s_rm01_0605F6AC[];
LIBSYM(X1S_RM01, 0x0605F764) extern u8 s1s_s_rm01_0605F764[];
LIBSYM(X1S_RM01, 0x06060C34) extern u8 s1s_s_rm01_06060C34[];
LIB(X1S_RM01, 0x0605E528) void s1_s_rm01_0605E528(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1e6,((u32)((u32)&s1s_s_rm01_06060C34)));
    ((s32 (*)())((u32)&s1s_s_rm01_0605F6AC))(0x1e6);
    ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1e6,0x10000000,0x10000000);
    x002_flag_set(0x206);
    x002_cutscene_end();
  }
  return;
}

/* X1S_RM01 0x0605E5A8: LIB, 2 files */
LIBSYM(X1S_RM01, 0x0605F634) extern u8 s1s_s_rm01_0605F634[];
LIBSYM(X1S_RM01, 0x0605F6AC) extern u8 s1s_s_rm01_0605F6AC[];
LIBSYM(X1S_RM01, 0x0605F764) extern u8 s1s_s_rm01_0605F764[];
LIBSYM(X1S_RM01, 0x06060C34) extern u8 s1s_s_rm01_06060C34[];
LIB(X1S_RM01, 0x0605E5A8) void s1_s_rm01_0605E5A8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1ef,((u32)((u32)&s1s_s_rm01_06060C34)));
    ((s32 (*)())((u32)&s1s_s_rm01_0605F6AC))(0x1ef);
    ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1ef,0x10000000,0x10000000);
    x002_flag_set(0x207);
    x002_cutscene_end();
  }
  return;
}

/* X1S_RM01 0x0605E628: LIB, 2 files */
LIBSYM(X1S_RM01, 0x0605F634) extern u8 s1s_s_rm01_0605F634[];
LIBSYM(X1S_RM01, 0x0605F6AC) extern u8 s1s_s_rm01_0605F6AC[];
LIBSYM(X1S_RM01, 0x0605F764) extern u8 s1s_s_rm01_0605F764[];
LIBSYM(X1S_RM01, 0x06060C34) extern u8 s1s_s_rm01_06060C34[];
LIB(X1S_RM01, 0x0605E628) void s1_s_rm01_0605E628(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x208);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(499,((u32)((u32)&s1s_s_rm01_06060C34)));
    ((s32 (*)())((u32)&s1s_s_rm01_0605F6AC))(499);
    ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(499,0x10000000,0x10000000);
    x002_flag_set(0x208);
    x002_cutscene_end();
  }
  return;
}

/* X1S_RM01 0x0605E6A8: LIB, 2 files */
LIBSYM(X1S_RM01, 0x0605F634) extern u8 s1s_s_rm01_0605F634[];
LIBSYM(X1S_RM01, 0x0605F6AC) extern u8 s1s_s_rm01_0605F6AC[];
LIBSYM(X1S_RM01, 0x0605F764) extern u8 s1s_s_rm01_0605F764[];
LIBSYM(X1S_RM01, 0x06060C34) extern u8 s1s_s_rm01_06060C34[];
LIB(X1S_RM01, 0x0605E6A8) void s1_s_rm01_0605E6A8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x209);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    ((s32 (*)())((u32)&s1s_s_rm01_0605F634))(0x1f0,((u32)((u32)&s1s_s_rm01_06060C34)));
    ((s32 (*)())((u32)&s1s_s_rm01_0605F6AC))(0x1f0);
    ((s32 (*)())((u32)&s1s_s_rm01_0605F764))(0x1f0,0x10000000,0x10000000);
    x002_flag_set(0x209);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1S_RM03 ---- */
extern int s1_s_rm03_0605E100(void);
extern int s1_s_rm03_0605E12C(void);
extern void s1_s_rm03_0605E400(void);
/* X1S_RM03 0x0605E100: LIB, 2 files */
LIBSYM(X1S_RM03, 0x0605F748) extern u8 s1s_s_rm03_0605F748[];
LIB(X1S_RM03, 0x0605E100) int s1_s_rm03_0605E100(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_s_rm03_0605F748))(7,5,0x7a1);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1S_RM03 0x0605E12C: LIB, 2 files */
LIBSYM(X1S_RM03, 0x0605F5C8) extern u8 s1s_s_rm03_0605F5C8[];
LIB(X1S_RM03, 0x0605E12C) int s1_s_rm03_0605E12C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_s_rm03_0605F5C8))(8,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1S_RM03 0x0605E400: LIB, 2 files */
LIBSYM(X1S_RM03, 0x06060484) extern u8 s1s_s_rm03_06060484[];
LIBSYM(X1S_RM03, 0x06060494) extern u8 s1s_s_rm03_06060494[];
LIBSYM(X1S_RM03, 0x060604E0) extern u8 s1s_s_rm03_060604E0[];
LIBSYM(X1S_RM03, 0x060604E2) extern u8 s1s_s_rm03_060604E2[];
LIBSYM(X1S_RM03, 0x060604E4) extern u8 s1s_s_rm03_060604E4[];
LIBSYM(X1S_RM03, 0x060604E6) extern u8 s1s_s_rm03_060604E6[];
LIB(X1S_RM03, 0x0605E400) void s1_s_rm03_0605E400(void)
{
  int iVar1;
  int a0;
  gh_dword a0_00;
  
  a0_00 = 0;
  (*(volatile u16 *)((u32)((u32)&s1s_s_rm03_060604E0))) = 0;
  (*(volatile u16 *)((u32)((u32)&s1s_s_rm03_060604E2))) = 0;
  (*(volatile u16 *)((u32)((u32)&s1s_s_rm03_060604E4))) = 0x800;
  (*(volatile u16 *)((u32)((u32)&s1s_s_rm03_060604E6))) = 0x800;
  iVar1 = x002_flag_test(0x30d);
  if (iVar1 == 0) {
    a0 = 0x30e;
    iVar1 = x002_flag_test(0x30e);
    if (iVar1 == 0) goto LAB_0605e46c;
    (*(volatile u16 *)((u32)((u32)&s1s_s_rm03_060604E0))) = 0x200;
    (*(volatile u16 *)((u32)((u32)&s1s_s_rm03_060604E4))) = 0x3ff;
    a0_00 = ((u32)((u32)&s1s_s_rm03_06060494));
  }
  else {
    (*(volatile u16 *)((u32)((u32)&s1s_s_rm03_060604E0))) = 0;
    (*(volatile u16 *)((u32)((u32)&s1s_s_rm03_060604E4))) = 0x1ff;
    a0_00 = ((u32)((u32)&s1s_s_rm03_06060484));
    a0 = 0x30d;
  }
  (*(volatile u16 *)((u32)((u32)&s1s_s_rm03_060604E6))) = 0x7ff;
  (*(volatile u16 *)((u32)((u32)&s1s_s_rm03_060604E2))) = 0x400;
  x002_flag_clear(a0);
LAB_0605e46c:
  if (a0_00 != 0) {
    ((s32 (*)())FN1ST(0x0600CE84))(a0_00);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1S_RM23 ---- */
extern int s1_s_rm23_0605E228(void);
/* X1S_RM23 0x0605E228: LIB, 2 files */
LIBSYM(X1S_RM23, 0x0605FA08) extern u8 s1s_s_rm23_0605FA08[];
LIB(X1S_RM23, 0x0605E228) int s1_s_rm23_0605E228(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_s_rm23_0605FA08))(0x992);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1S_RM22 ---- */
extern void s1_s_rm22_0605F908(gh_uint param_1,short param_2,short param_3);
extern int s1_s_rm22_0605FBF4(int param_1);
/* X1S_RM22 0x0605F908: LIB, 2 files */
LIB(X1S_RM22, 0x0605F908) void s1_s_rm22_0605F908(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x994,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x993,0xa0,0x90,1);
  }
  return;
}

/* X1S_RM22 0x0605FBF4: LIB, 2 files */
LIBSYM(X1S_RM22, 0x0606099C) extern u8 s1s_s_rm22_0606099C[];
LIB(X1S_RM22, 0x0605FBF4) int s1_s_rm22_0605FBF4(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s1s_s_rm22_0606099C))) + 0x993;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1S_RM02 ---- */
extern int s1_s_rm02_0605E200(void);
extern int s1_s_rm02_0605E254(void);
extern int s1_s_rm02_0605E2D4(void);
extern int s1_s_rm02_0605E300(void);
extern void s1_s_rm02_0605E6B4(void);
extern void s1_s_rm02_0605FA70(gh_uint param_1,short param_2,short param_3);
extern int s1_s_rm02_0605FD5C(int param_1);
/* X1S_RM02 0x0605E200: LIB, 2 files */
LIBSYM(X1S_RM02, 0x0605FB38) extern u8 s1s_s_rm02_0605FB38[];
LIB(X1S_RM02, 0x0605E200) int s1_s_rm02_0605E200(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_s_rm02_0605FB38))(3,5,0x7a2);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1S_RM02 0x0605E254: LIB, 2 files */
LIBSYM(X1S_RM02, 0x0605FB38) extern u8 s1s_s_rm02_0605FB38[];
LIB(X1S_RM02, 0x0605E254) int s1_s_rm02_0605E254(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s1s_s_rm02_0605FB38))(5,10,0x7a3);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1S_RM02 0x0605E2D4: LIB, 2 files */
LIB(X1S_RM02, 0x0605E2D4) int s1_s_rm02_0605E2D4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1_s_rm02_0605FD5C(0x995);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1S_RM02 0x0605E300: LIB, 2 files */
LIB(X1S_RM02, 0x0605E300) int s1_s_rm02_0605E300(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1_s_rm02_0605FD5C(0x996);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1S_RM02 0x0605E6B4: LIB, 2 files */
LIBSYM(X1S_RM02, 0x06060BE8) extern u8 s1s_s_rm02_06060BE8[];
LIBSYM(X1S_RM02, 0x06060BF8) extern u8 s1s_s_rm02_06060BF8[];
LIBSYM(X1S_RM02, 0x06060C08) extern u8 s1s_s_rm02_06060C08[];
LIBSYM(X1S_RM02, 0x06060C18) extern u8 s1s_s_rm02_06060C18[];
LIBSYM(X1S_RM02, 0x06060C28) extern u8 s1s_s_rm02_06060C28[];
LIBSYM(X1S_RM02, 0x06060C38) extern u8 s1s_s_rm02_06060C38[];
LIBSYM(X1S_RM02, 0x06060C48) extern u8 s1s_s_rm02_06060C48[];
LIBSYM(X1S_RM02, 0x06060C58) extern u8 s1s_s_rm02_06060C58[];
LIBSYM(X1S_RM02, 0x06060CC8) extern u8 s1s_s_rm02_06060CC8[];
LIBSYM(X1S_RM02, 0x06060CCA) extern u8 s1s_s_rm02_06060CCA[];
LIBSYM(X1S_RM02, 0x06060CCC) extern u8 s1s_s_rm02_06060CCC[];
LIBSYM(X1S_RM02, 0x06060CCE) extern u8 s1s_s_rm02_06060CCE[];
LIB(X1S_RM02, 0x0605E6B4) void s1_s_rm02_0605E6B4(void)
{
  int iVar1;
  int a0;
  gh_dword a0_00;
  
  a0_00 = 0;
  (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CC8))) = 0;
  (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCA))) = 0;
  (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCC))) = 0x800;
  (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCE))) = 0x800;
  iVar1 = x002_flag_test(0x304);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x305);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x306);
      if (iVar1 == 0) {
        iVar1 = x002_flag_test(0x307);
        if (iVar1 == 0) {
          iVar1 = x002_flag_test(0x308);
          if (iVar1 == 0) {
            iVar1 = x002_flag_test(0x309);
            if (iVar1 == 0) {
              iVar1 = x002_flag_test(0x30a);
              if (iVar1 == 0) {
                a0 = 0x30b;
                iVar1 = x002_flag_test(0x30b);
                if (iVar1 == 0) goto LAB_0605e83e;
                (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CC8))) = 0x200;
                (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCC))) = 0x3ff;
                (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCA))) = 0x200;
                (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCE))) = 0x400;
                a0_00 = ((u32)((u32)&s1s_s_rm02_06060C58));
              }
              else {
                (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CC8))) = 0;
                (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCC))) = 0x1ff;
                (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCA))) = 0x200;
                (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCE))) = 0x400;
                a0_00 = ((u32)((u32)&s1s_s_rm02_06060C48));
                a0 = 0x30a;
              }
            }
            else {
              (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CC8))) = 0x400;
              (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCC))) = 0x5ff;
              (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCA))) = 0x400;
              a0_00 = ((u32)((u32)&s1s_s_rm02_06060C38));
              a0 = 0x309;
              (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCE))) = 0x5ff;
            }
          }
          else {
            (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CC8))) = 0x200;
            (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCC))) = 0x3ff;
            (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCA))) = 0x400;
            (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCE))) = 0x5ff;
            a0_00 = ((u32)((u32)&s1s_s_rm02_06060C28));
            a0 = 0x308;
          }
        }
        else {
          (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CC8))) = 0;
          (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCC))) = 0x1ff;
          (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCA))) = 0x400;
          (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCE))) = 0x5ff;
          a0_00 = ((u32)((u32)&s1s_s_rm02_06060C18));
          a0 = 0x307;
        }
      }
      else {
        (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CC8))) = 0x400;
        (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCC))) = 0x5ff;
        (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCA))) = 0x600;
        (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCE))) = 0x7ff;
        a0_00 = ((u32)((u32)&s1s_s_rm02_06060C08));
        a0 = 0x306;
      }
    }
    else {
      (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CC8))) = 0x200;
      (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCC))) = 0x3ff;
      (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCA))) = 0x600;
      (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCE))) = 0x7ff;
      a0_00 = ((u32)((u32)&s1s_s_rm02_06060BF8));
      a0 = 0x305;
    }
  }
  else {
    (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CC8))) = 0;
    (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCC))) = 0x1ff;
    (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCA))) = 0x600;
    (*(volatile u16 *)((u32)((u32)&s1s_s_rm02_06060CCE))) = 0x7ff;
    a0_00 = ((u32)((u32)&s1s_s_rm02_06060BE8));
    a0 = 0x304;
  }
  x002_flag_clear(a0);
LAB_0605e83e:
  if (a0_00 != 0) {
    ((s32 (*)())FN1ST(0x0600CE84))(a0_00);
  }
  return;
}

/* X1S_RM02 0x0605FA70: LIB, 2 files */
LIB(X1S_RM02, 0x0605FA70) void s1_s_rm02_0605FA70(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x99d,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x99c,0xa0,0x90,1);
  }
  return;
}

/* X1S_RM02 0x0605FD5C: LIB, 2 files */
LIBSYM(X1S_RM02, 0x06060CBC) extern u8 s1s_s_rm02_06060CBC[];
LIB(X1S_RM02, 0x0605FD5C) int s1_s_rm02_0605FD5C(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s1s_s_rm02_06060CBC))) + 0x99c;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1TWN08B ---- */
extern gh_undefined4 s1_twn08b_06060058(void);
extern void s1_twn08b_060600CC(void);
/* X1TWN08B 0x06060058: LIB, 2 files */
LIB(X1TWN08B, 0x06060058) gh_undefined4 s1_twn08b_06060058(void)
{
  int iVar1;
  gh_byte bVar2;
  
  iVar1 = x002_flag_test(0x423);
  bVar2 = iVar1 == 1;
  iVar1 = x002_flag_test(0x424);
  if (iVar1 == 1) {
    bVar2 = bVar2 + 1;
  }
  iVar1 = x002_flag_test(0x425);
  if (iVar1 == 1) {
    bVar2 = bVar2 + 1;
  }
  iVar1 = x002_flag_test(0x426);
  if (iVar1 == 1) {
    bVar2 = bVar2 + 1;
  }
  iVar1 = x002_flag_test(0x427);
  if (iVar1 == 1) {
    bVar2 = bVar2 + 1;
  }
  if (bVar2 != 0) {
    if (bVar2 == 5) {
      return 2;
    }
    if (bVar2 < 5) {
      return 1;
    }
  }
  return 0;
}

/* X1TWN08B 0x060600CC: LIB, 2 files */
LIBSYM(X1TWN08B, 0x06060CAC) extern u8 s1s_twn08b_06060CAC[];
LIBSYM(X1TWN08B, 0x06060D2C) extern u8 s1s_twn08b_06060D2C[];
LIBSYM(X1TWN08B, 0x06060EA4) extern u8 s1s_twn08b_06060EA4[];
LIBSYM(X1TWN08B, 0x060618E4) extern u8 s1s_twn08b_060618E4[];
LIBSYM(X1TWN08B, 0x060620C4) extern u8 s1s_twn08b_060620C4[];
LIBSYM(X1TWN08B, 0x06062172) extern u8 s1s_twn08b_06062172[];
LIBSYM(X1TWN08B, 0x0606238C) extern u8 s1s_twn08b_0606238C[];
LIBSYM(X1TWN08B, 0x06062C94) extern u8 s1s_twn08b_06062C94[];
LIBSYM(X1TWN08B, 0x06062C95) extern u8 s1s_twn08b_06062C95[];
LIBSYM(X1TWN08B, 0x06062D0C) extern u8 s1s_twn08b_06062D0C[];
LIBSYM(X1TWN08B, 0x0606333C) extern u8 s1s_twn08b_0606333C[];
LIBSYM(X1TWN08B, 0x06063340) extern u8 s1s_twn08b_06063340[];
LIB(X1TWN08B, 0x060600CC) void s1_twn08b_060600CC(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  (*(gh_byte *volatile *)((u32)((u32)&s1s_twn08b_06063340))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(gh_byte *volatile *)((u32)((u32)&s1s_twn08b_06063340))) & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_twn08b_0606333C))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_twn08b_06062D0C))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_twn08b_0606333C))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_twn08b_06062D0C))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s1s_twn08b_06060CAC))();
  ((s32 (*)())((u32)&s1s_twn08b_06060D2C))(((u32)((u32)&s1s_twn08b_0606238C)));
  iVar1 = x002_flag_test(0x388);
  if (iVar1 == 0) {
    iVar1 = 0;
    do {
      iVar2 = ((s32 (*)())((u32)&s1s_twn08b_06060EA4))(iVar1 + 0x4000);
      if (iVar2 != 0) {
        iVar3 = *(int *)(iVar2 + 0xc) + 0xfb800000;
        *(int *)(iVar2 + 0xc) = iVar3;
        *(int *)(iVar2 + 0x3c) = iVar3;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < 5);
  }
  else {
    (*(volatile u8 *)((u32)((u32)&s1s_twn08b_06062C94))) = 7;
    iVar1 = 0;
    do {
      ((s32 (*)())((u32)&s1s_twn08b_060618E4))((s16)((int)(short)((short)iVar1 + 0x4000)),(s16)((int)(short)(((*(volatile u8 *)((u32)((u32)&s1s_twn08b_06062C94))) + 4) - (short)iVar1))
                 ,((u32)((u32)&s1s_twn08b_060620C4)));
      iVar1 = iVar1 + 1;
    } while (iVar1 < 5);
    (*(volatile u8 *)((u32)((u32)&s1s_twn08b_06062C95))) = 7;
    iVar1 = ((s32 (*)())((u32)&s1s_twn08b_06060EA4))(0x4e);
    *(gh_undefined2 *)(iVar1 + 8) = *(gh_undefined2 *)((gh_uint)(*(volatile u8 *)((u32)((u32)&s1s_twn08b_06062C95))) * 2 + ((u32)((u32)&s1s_twn08b_06062172)));
    iVar1 = ((s32 (*)())((u32)&s1s_twn08b_06060EA4))(0x50);
    *(gh_undefined2 *)(iVar1 + 8) = *(gh_undefined2 *)((gh_uint)(*(volatile u8 *)((u32)((u32)&s1s_twn08b_06062C95))) * 2 + ((u32)((u32)&s1s_twn08b_060620C4 + 0xAC)));
    iVar1 = ((s32 (*)())((u32)&s1s_twn08b_06060EA4))(0x51);
    *(gh_undefined2 *)(iVar1 + 8) = *(gh_undefined2 *)((gh_uint)(*(volatile u8 *)((u32)((u32)&s1s_twn08b_06062C95))) * 2 + ((u32)((u32)&s1s_twn08b_060620C4 + 0xAA)));
    iVar1 = ((s32 (*)())((u32)&s1s_twn08b_06060EA4))(0x52);
    *(gh_undefined2 *)(iVar1 + 8) = *(gh_undefined2 *)((gh_uint)(*(volatile u8 *)((u32)((u32)&s1s_twn08b_06062C95))) * 2 + ((u32)((u32)&s1s_twn08b_060620C4 + 0xA8)));
  }
  iVar1 = 0;
  do {
    iVar2 = ((s32 (*)())((u32)&s1s_twn08b_06060EA4))(iVar1 + 0x4005);
    if (iVar2 != 0) {
      iVar3 = *(int *)(iVar2 + 0xc) + 0x6400000;
      *(int *)(iVar2 + 0xc) = iVar3;
      *(int *)(iVar2 + 0x3c) = iVar3;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 5);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1TOUE00 ---- */
extern void s1_toue00_0605ED8C(int param_1);
/* X1TOUE00 0x0605ED8C: LIB, 2 files */
LIB(X1TOUE00, 0x0605ED8C) void s1_toue00_0605ED8C(int param_1)
{
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) - 0xb6;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1YAKA2 ---- */
extern void s1_yaka2_0605F268(gh_uint param_1,short param_2,short param_3);
extern int s1_yaka2_0605F554(int param_1);
/* X1YAKA2 0x0605F268: LIB, 4 files */
LIB(X1YAKA2, 0x0605F268) void s1_yaka2_0605F268(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x998,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x997,0xa0,0x90,1);
  }
  return;
}

/* X1YAKA2 0x0605F554: LIB, 4 files */
LIBSYM(X1YAKA2, 0x0605F6B0) extern u8 s1s_yaka2_0605F6B0[];
LIB(X1YAKA2, 0x0605F554) int s1_yaka2_0605F554(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s1s_yaka2_0605F6B0))) + 0x997;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ASPI_C ---- */
extern gh_undefined4 s1_aspi_c_0605E32C(void);
extern int s1_aspi_c_0605E964(int param_1);
extern void s1_aspi_c_0605F0D8(void);
/* X1ASPI_C 0x0605E32C: LIB, 14 files */
LIBSYM(X1ASPI_C, 0x06060E34) extern u8 s1s_aspi_c_06060E34[];
LIB(X1ASPI_C, 0x0605E32C) gh_undefined4 s1_aspi_c_0605E32C(void)
{
  int iVar1;
  char cVar2;
  
  ((s32 (*)())(&s1_aspi_c_0605E2CC))();
  iVar1 = (*(gh_code *)0x28c030)((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38 + 0x4))),0x73);
  if (iVar1 == 0) {
    x003_windows_close_all();
    *(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x14) = *(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10);
    s1st_load_wait();
    x022_portrait_close((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E34))));
    x002_flag_set(0x109);
    cVar2 = (*(gh_code *)0x608806c)();
    x002_flag_clear(0x109);
    if (cVar2 == '\0') {
      x022_portrait_open((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E34))),0x2c,0x34,0x80);
      iVar1 = (*(gh_code *)0x28c030)((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38 + 0x4))) + 1,0x73);
      if (iVar1 != 0) {
        x003_windows_close_all();
        *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x309;
        s1st_sound_cmd(0xf0);
        x022_wait(0x1e);
        return 0xffffffff;
      }
      goto LAB_0605e3e6;
    }
    x022_portrait_open((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E34))),0x2c,0x34,0x80);
  }
  else {
    x003_windows_close_all();
  }
  x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38))),0x5a,0x14,0x81);
LAB_0605e3e6:
  x003_windows_close_all();
  ((s32 (*)())(&s1_aspi_c_0605E2FC))();
  return 0;
}

/* X1ASPI_C 0x0605E964: LIB, 14 files */
LIB(X1ASPI_C, 0x0605E964) int s1_aspi_c_0605E964(int param_1)
{
  int iVar1;
  int iVar2;
  gh_ushort *puVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 0;
  iVar4 = 0;
  do {
    iVar1 = x002_get_unit_record(param_1);
    iVar1 = (int)*(gh_undefined2 *)(iVar4 * 2 + iVar1 + 0x2c);
    iVar2 = x002_item_data((u8)(iVar1));
    if ((*(gh_byte *)(iVar2 + 3) & 1) != 0) {
      puVar3 = (gh_ushort *)x002_item_data((u8)(iVar1));
      if (*puVar3 != 0) {
        iVar5 = iVar5 + (gh_uint)(*puVar3 >> 2);
      }
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 2);
  if (9999 < iVar5) {
    iVar5 = 9999;
  }
  return iVar5;
}

/* X1ASPI_C 0x0605F0D8: LIB, 14 files */
LIB(X1ASPI_C, 0x0605F0D8) void s1_aspi_c_0605F0D8(void)
{
  int a0;
  
  a0 = ((s32 (*)())0x0605450C)((u8)((int)*(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)));
  if (((a0 != 0) && ((*(gh_byte *)(a0 + 0x5c) & 0xf) == 1)) && (*(int *)(a0 + 0x58) != 0)) {
    *(gh_undefined4 *)(*(int *)(a0 + 0x58) + 0x24) = 0;
    ((s32 (*)())0x060545F0)((u8)((int)*(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)),1);
    s1st_load_wait();
    x005_obj_set_sprite(a0,-1);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1ASPI_H ---- */
extern void s1_aspi_h_0605F044(int param_1,int param_2);
/* X1ASPI_H 0x0605F044: LIB, 16 files */
LIBSYM(X1ASPI_H, 0x0605EEF8) extern u8 s1s_aspi_h_0605EEF8[];
LIBSYM(X1ASPI_H, 0x0605EFC0) extern u8 s1s_aspi_h_0605EFC0[];
LIBSYM(X1ASPI_H, 0x0605EFE8) extern u8 s1s_aspi_h_0605EFE8[];
LIBSYM(X1ASPI_H, 0x0605F010) extern u8 s1s_aspi_h_0605F010[];
LIBSYM(X1ASPI_H, 0x0605F028) extern u8 s1s_aspi_h_0605F028[];
LIBSYM(X1ASPI_H, 0x06060B78) extern u8 s1s_aspi_h_06060B78[];
LIBSYM(X1ASPI_H, 0x06060B98) extern u8 s1s_aspi_h_06060B98[];
LIB(X1ASPI_H, 0x0605F044) void s1_aspi_h_0605F044(int param_1,int param_2)
{
  int a0;
  int iVar1;
  int a0_00;
  int iVar2;
  
  a0 = s1st_vdp1_slot_find_free();
  iVar1 = s1st_vdp1_slot_alloc(a0,0x120,0x60,1,0,0x40);
  a0_00 = s1st_vdp1_slot_find_free();
  iVar2 = s1st_vdp1_slot_alloc(a0_00,0x30,0x30,1,0,0x40);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  if (param_1 < 1) {
    param_1 = 1;
  }
  if (7 < param_1) {
    param_1 = 7;
  }
  if (param_2 != 0) {
    if (iVar2 == 0) {
      s1st_debug_print(((u32)((u32)&s1s_aspi_h_0605F010)),10,10);
    }
    else {
      bank_s1_file_load_part_wait(0x132,iVar2,0,0x1200);
    }
  }
  s1st_wait_frames(1);
  if (iVar1 == 0) {
    s1st_debug_print(((u32)((u32)&s1s_aspi_h_0605F028)),10,0xb);
  }
  else {
    bank_s1_file_load_part_wait(0x132,iVar1,param_1 * 0xd800, 0xd800);
  }
  s1st_fade_wait();
  if (param_2 != 0) {
    ((s32 (*)())((u32)&s1s_aspi_h_0605EEF8))(((u32)((u32)&s1s_aspi_h_06060B98)),0,0x40,0x30,0x30,iVar2,0);
    s1st_task_add(((u32)((u32)&s1s_aspi_h_0605EFE8)),0x100);
  }
  ((s32 (*)())((u32)&s1s_aspi_h_0605EEF8))(((u32)((u32)&s1s_aspi_h_06060B78)),0,0xfffffff0,0x120,0x60,iVar1,0);
  s1st_task_add(((u32)((u32)&s1s_aspi_h_0605EFC0)),0x100);
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  s1st_wait_frames(1);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  if (param_2 == 0) {
    iVar1 = 0;
    if (param_1 == 7) {
      do {
        if ((*(volatile u16 *)0x060214AC) != 0) break;
        s1st_wait_frames(1);
        iVar1 = iVar1 + 1;
      } while (iVar1 < 300);
    }
    iVar1 = 0;
    do {
      if ((*(volatile u16 *)0x060214AC) != 0) break;
      s1st_wait_frames(1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x96);
  }
  else {
    s1st_sound_cmd(0);
    s1st_wait_frames(3);
    s1st_sound_cmd(0x102);
    s1st_jingle_wait();
    x002_flag_set(0x119);
  }
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&s1s_aspi_h_0605EFC0)));
  s1st_task_remove(((u32)((u32)&s1s_aspi_h_0605EFE8)));
  ((s32 (*)())FN1ST(0x060139F8))(a0);
  ((s32 (*)())FN1ST(0x060139F8))(a0_00);
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL111 ---- */
extern gh_undefined4 s1_btl111_0605E82C(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4);
/* X1BTL111 0x0605E82C: LIB, 2 files */
LIB(X1BTL111, 0x0605E82C) gh_undefined4 s1_btl111_0605E82C(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x990;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL108 ---- */
extern gh_undefined4 s1_btl108_0605F690(int param_1,int param_2,int param_3,int param_4);
/* X1BTL108 0x0605F690: LIB, 2 files */
LIB(X1BTL108, 0x0605F690) gh_undefined4 s1_btl108_0605F690(int param_1,int param_2,int param_3,int param_4)
{
  gh_dword dVar1;
  int a1;
  gh_dword dVar2;
  int a2;
  int iVar3;


  
  iVar3 = 0;
  do {
    dVar1 = 0x10000000;
    dVar2 = 0x10000000;
    x012_unit_path_to_partial(param_1,0x10000000,0x10000000,param_4);
    x012_cost_fill(1);
    a2 = param_3 << 0x10;
    a1 = param_2 << 0x10;
    x012_unit_path_to_partial(param_1,a1,a2);
    x012_cost_fill(1);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x10);
  dVar2 = 0x10000000;
  dVar1 = dVar2;
  x012_unit_path_to_partial(param_1,0x10000000,0x10000000);
  x012_cost_fill(1);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL118 ---- */
extern gh_undefined4 s1_btl118_0605E814(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4);
/* X1BTL118 0x0605E814: LIB, 2 files */
LIB(X1BTL118, 0x0605E814) gh_undefined4 s1_btl118_0605E814(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x991;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL128 ---- */
extern void s1_btl128_060618C4(gh_undefined4 param_1,int param_2);
extern void s1_btl128_060619D0(void);
/* X1BTL128 0x060618C4: LIB, 2 files */
LIBSYM(X1BTL128, 0x06064ECC) extern u8 s1s_btl128_06064ECC[];
LIBSYM(X1BTL128, 0x06064FA8) extern u8 s1s_btl128_06064FA8[];
LIBSYM(X1BTL128, 0x0606509C) extern u8 s1s_btl128_0606509C[];
LIBSYM(X1BTL128, 0x06066324) extern u8 s1s_btl128_06066324[];
LIB(X1BTL128, 0x060618C4) void s1_btl128_060618C4(gh_undefined4 param_1,int param_2)
{
  /* funcdiff: --nargs 0600FF80=1 */
  /* 0600FF80 sets the SR interrupt mask from r4 alone; r5-r7 are leftovers of the gh_code before it */
  gh_uint uVar1;
  
  ((s32 (*)())FN1ST(0x0600FF80))(0xf);
  uVar1 = param_2 * 2 & 0x1f;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064ECC)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x4))) = uVar1 * 0x40 + (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606509C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x1C))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606509C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x20))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606509C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x28))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x2C))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0xC))) = (0x20 - uVar1) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x30))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606509C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x34))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606509C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x24))) = uVar1 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x18))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064ECC))) + (0x1f - uVar1) * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x8))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x4)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))(0x42);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x3C))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x40))) = 1;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x44))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x48))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606509C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x4C))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606509C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))(0x36);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x54))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x58))) = 1;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x5C))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x60))) = ((s32 (*)())FN1ST(0x06013BEC))(0x36);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x64))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064FA8)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x68))) = ((s32 (*)())FN1ST(0x06013BEC))(0x37);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x6C))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x70))) = 1;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06066324 + 0x74))) = 0;
  ((s32 (*)())FN1ST(0x0600FF80))(0);
  return;
}

/* X1BTL128 0x060619D0: LIB, 2 files */
LIBSYM(X1BTL128, 0x06061454) extern u8 s1s_btl128_06061454[];
LIBSYM(X1BTL128, 0x060615C0) extern u8 s1s_btl128_060615C0[];
LIBSYM(X1BTL128, 0x06064E74) extern u8 s1s_btl128_06064E74[];
LIBSYM(X1BTL128, 0x06064E9C) extern u8 s1s_btl128_06064E9C[];
LIBSYM(X1BTL128, 0x06064F14) extern u8 s1s_btl128_06064F14[];
LIBSYM(X1BTL128, 0x06064F3C) extern u8 s1s_btl128_06064F3C[];
LIBSYM(X1BTL128, 0x0606509C) extern u8 s1s_btl128_0606509C[];
LIBSYM(X1BTL128, 0x060662DC) extern u8 s1s_btl128_060662DC[];
LIBSYM(X1BTL128, 0x06066324) extern u8 s1s_btl128_06066324[];
LIBSYM(X1BTL128, 0x0606685C) extern u8 s1s_btl128_0606685C[];
LIB(X1BTL128, 0x060619D0) void s1_btl128_060619D0(void)
{
  /* funcdiff: --nargs 0600FF80=1 */
  /* 0600FF80 sets the SR interrupt mask from r4 alone; r5-r7 are leftovers of the gh_code before it */
  int iVar1;
  gh_dword a1;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064E9C + 0x30))) = s1st_vdp1_slot_alloc(iVar1,0x20,0x20,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606509C))) = s1st_vdp1_slot_alloc(iVar1,0x20,0x20,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064E9C + 0x6C))) = s1st_vdp1_slot_alloc(iVar1,0x40,0x30,1,0,0x10);
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s1s_btl128_06064E74)),((u32)((u32)&s1s_btl128_060615C0)),1);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s1s_btl128_06064E9C)),0);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s1s_btl128_06064E9C + 0x3C)),0);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC))) = ((s32 (*)())FN1ST(0x06013BEC))(0x3e);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x4))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064E9C + 0x6C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0x35);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0xC))) = 0xc00;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x10))) = 1;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x14))) = 1;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl128_060662DC)),0);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))(0x3e);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x1C))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064E9C + 0x6C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0x38);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x24))) = 0xc00;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x28))) = 1;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x2C))) = 0;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl128_060662DC + 0x18)),0);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))(0x3d);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x30))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064E9C + 0x6C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))(0x3c);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x3C))) = 0xc00;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x40))) = 2;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_060662DC + 0x44))) = 0;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl128_060662DC + 0x30)),0);
  iVar1 = 0;
  a1 = ((u32)((u32)&s1s_btl128_06066324));
  do {
    if (iVar1 == 0) {
      ((s32 (*)())FN1ST(0x06015174))(0x33,a1,((u32)(&s1_btl128_060618C4)),1);
    }
    else {
      ((s32 (*)())FN1ST(0x060152A0))(0x33,a1,0);
    }
    iVar1 = iVar1 + 1;
    a1 = a1 + 0x18;
  } while (iVar1 < 5);
  ((s32 (*)())((u32)&s1s_btl128_06061454))();
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s1s_btl128_06064F14)),((u32)(&s1_btl128_060616F4)),1);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064F3C + 0x30))) = s1st_vdp1_slot_alloc(iVar1,0x20,0x10,1,0,0x10);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s1s_btl128_06064F3C)),0);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064F3C + 0x6C))) = ((s32 (*)())FN1ST(0x06013BEC))(0x41);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s1s_btl128_06064F3C + 0x3C)),0);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C + 0x4))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064F3C + 0x30)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C))) = ((s32 (*)())FN1ST(0x06013BEC))(0x3f);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0xd);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C + 0xC))) = 0x200;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C + 0x10))) = 2;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C + 0x14))) = 1;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl128_0606685C)),0);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C + 0x1C))) = (*(volatile u32 *)((u32)((u32)&s1s_btl128_06064F3C + 0x6C)));
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))(0x38);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0x40);
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C + 0x24))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C + 0x28))) = 2;
  (*(volatile u32 *)((u32)((u32)&s1s_btl128_0606685C + 0x2C))) = 0;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl128_0606685C + 0x18)),0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1MY_BAR ---- */
extern __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) gh_undefined4 s1_my_bar_0605FE14(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_undefined4 param_5);
extern int s1_my_bar_0605FE68(int param_1,int param_2,int param_3,gh_undefined4 param_4,gh_undefined4 param_5);
extern gh_undefined4 s1_my_bar_060601A4(int param_1,int param_2,gh_undefined4 param_3,int param_4,int param_5);
extern void s1_my_bar_060604E8(int param_1);
extern void s1_my_bar_060605E8(int param_1);
extern void s1_my_bar_0606079C(gh_undefined4 param_1);
extern void s1_my_bar_060607C0(gh_uint param_1,int param_2,int param_3,gh_undefined4 param_4);
extern int s1_my_bar_06060C78(int param_1,gh_undefined4 param_2);
extern gh_undefined4 s1_my_bar_06061524(int param_1,int param_2);
/* X1MY_BAR 0x0605FE14: LIB, 5 files */
LIB(X1MY_BAR, 0x0605FE14) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) gh_undefined4 s1_my_bar_0605FE14(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_undefined4 param_5)
{
  /* funcdiff: --steps 2000000 --stub 0605FE68=0,060601A4=0 */
  /* callee ((s32 (*)())(&s1_my_bar_06061240)) (merged LIB, outside this list) calls its sub-function without the original r7=0 and stacked 0x10000; stubbed, the call arguments are still compared */
  /* never returns in the grid (wait loops of a cutscene): both versions run to the same longer step limit */
  gh_code *pcVar1;
  
  switch(param_2) {
  case 0:
  case 3:
  case 5:
    pcVar1 = (gh_code *)((u32)(&s1_my_bar_0605FE68));
    break;
  case 1:
  case 2:
  case 4:
    pcVar1 = (gh_code *)((u32)(&s1_my_bar_060601A4));
    break;
  case 6:
    pcVar1 = (gh_code *)((u32)(&s1_my_bar_060602D4));
    break;
  default:
    goto switchD_0605fe2c_default;
  }
  (*pcVar1)(param_1,param_3,param_4,param_5,param_2);
switchD_0605fe2c_default:
  return 0;
}

/* X1MY_BAR 0x0605FE68: LIB, 5 files */
LIB(X1MY_BAR, 0x0605FE68) int s1_my_bar_0605FE68(int param_1,int param_2,int param_3,gh_undefined4 param_4,gh_undefined4 param_5)
{
  /* funcdiff: --steps 2000000 --stub 060601A4=0 */
  /* callee ((s32 (*)())(&s1_my_bar_06061240)) (merged LIB, outside this list) calls its sub-function without the original r7=0 and stacked 0x10000; stubbed, the call arguments are still compared */
  /* never returns in the grid (wait loops of a cutscene): both versions run to the same longer step limit */
  gh_undefined1 uVar1;
  gh_undefined1 uVar2;
  gh_undefined1 uVar3;
  gh_undefined1 uVar4;
  gh_undefined1 uVar5;
  gh_undefined2 uVar6;
  int iVar7;
  int iVar8;
  gh_undefined2 *puVar9;
  short *psVar10;
  gh_dword a0;
  gh_byte *pbVar11;
  gh_undefined2 uStack_3e;
  int iStack_3c;
  
  iVar7 = x002_item_equip_kind(param_3);
  psVar10 = (short *)(param_2 * 2 + ((u32)((u32)&s1s_my_bar_060630BC)));
  iVar8 = x002_get_unit_record((int)*psVar10);
  iStack_3c = x002_can_equip((int)*psVar10,param_3);
  if ((iStack_3c == 0) && (iVar7 != -1)) {
    x003_window_remove_rect(param_1,0,0,*(short *)(param_1 + 8) + 8,*(short *)(param_1 + 10) + 8);
    x003_text_style_reset();
    x003_print_msg(0x9c,param_1,10,0);
    x003_print_msg(0x9d,param_1,10,0xf);
    x003_print_msg(0x9e,param_1,10,0x1e);
    x003_print_msg(0xa1,param_1,10,0x2d);
    x003_print_msg(0x9f,param_1,10,0x3c);
    ((s32 (*)())0x06036950)(8);
    x003_print_number((u8)((int)*(gh_undefined1 *)(iVar8 + 0x85)),3,param_1,0x32,0);
    x003_print_number((u8)((int)*(gh_undefined1 *)(iVar8 + 0x86)),3,param_1,0x32,0xf);
    x003_print_number((u8)((int)*(gh_undefined1 *)(iVar8 + 0x87)),3,param_1,0x32,0x1e);
    x003_print_number((u8)((int)*(gh_undefined1 *)(iVar8 + 0x89)),3,param_1,0x32,0x2d);
    x003_print_number((u8)((int)*(gh_undefined1 *)(iVar8 + 0x88)),3,param_1,0x32,0x3c);
    uVar1 = *(gh_undefined1 *)(iVar8 + 0x85);
    uVar2 = *(gh_undefined1 *)(iVar8 + 0x86);
    uVar3 = *(gh_undefined1 *)(iVar8 + 0x87);
    uVar4 = *(gh_undefined1 *)(iVar8 + 0x89);
    uVar5 = *(gh_undefined1 *)(iVar8 + 0x88);
    puVar9 = (gh_undefined2 *)(iVar8 + iVar7 * 2 + 0x2c);
    uVar6 = *puVar9;
    uStack_3e = (gh_undefined2)param_3;
    *puVar9 = uStack_3e;
    x002_unit_recalc((int)*psVar10);
    iVar8 = x002_get_unit_record((int)*psVar10);
    bank_s1_x008_stat_pair(param_1,(u8)(*(gh_undefined1 *)(iVar8 + 0x85)),(u8)(uVar1),0,1,0);
    bank_s1_x008_stat_pair(param_1,(u8)(*(gh_undefined1 *)(iVar8 + 0x86)),(u8)(uVar2),1,1,0);
    bank_s1_x008_stat_pair(param_1,(u8)(*(gh_undefined1 *)(iVar8 + 0x87)),(u8)(uVar3),2,1,0);
    bank_s1_x008_stat_pair(param_1,(u8)(*(gh_undefined1 *)(iVar8 + 0x89)),uVar4,3,1,0);
    bank_s1_x008_stat_pair(param_1,(u8)(*(gh_undefined1 *)(iVar8 + 0x88)),uVar5,4,1,0);
    x003_text_style_reset();
    *(gh_undefined2 *)(iVar7 * 2 + iVar8 + 0x2c) = uVar6;
    x002_unit_recalc((int)*psVar10);
    goto LAB_0606016a;
  }
  if (iStack_3c == -1) {
    s1_my_bar_060601A4(param_1,param_2,param_3,param_4,param_5);
    iVar7 = ((s32 (*)())0x060545D8)((int)*(short *)(param_2 * 2 + ((u32)((u32)&s1s_my_bar_060630BC))),param_3);
    x003_text_style_reset();
    if (iVar7 == 0) {
      a0 = 0x810;
      iVar8 = 0x42;
      iVar7 = 10;
    }
    else {
      x003_msg_arg_set(iVar7,5);
      a0 = 0x80f;
      iVar8 = 0x42;
      iVar7 = 4;
    }
  }
  else {
    x003_window_remove_rect(param_1,0,0,*(short *)(param_1 + 8) + 0x12,*(short *)(param_1 + 10) + 8)
    ;
    x003_text_style_reset();
    pbVar11 = (gh_byte *)(iVar8 + 0x78);
    if (CLS_LE31(CLS_P78(pbVar11))) {
      CLS_TRY(pbVar11 - 0x78);
      iStack_3c = x002_can_equip((int)*(short *)(param_2 * 2 + ((u32)((u32)&s1s_my_bar_060630BC))),param_3);
      CLS_UNDO(pbVar11 - 0x78);
      if (iStack_3c != 0) goto LAB_0606015e;
      a0 = 0x821;
    }
    else {
LAB_0606015e:
      a0 = 0x819;
    }
    iVar8 = 0x28;
    iVar7 = 8;
  }
  x003_print_msg(a0,param_1,iVar7,iVar8);
LAB_0606016a:
  x003_text_style_reset();
  return iStack_3c;
}

/* X1MY_BAR 0x060601A4: LIB, 5 files */
LIB(X1MY_BAR, 0x060601A4) gh_undefined4 s1_my_bar_060601A4(int param_1,int param_2,gh_undefined4 param_3,int param_4,int param_5)
{
  /* funcdiff: --steps 2000000 --stub 06061240=0 */
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar1 = x002_get_unit_record((int)*(short *)(param_2 * 2 + ((u32)((u32)&s1s_my_bar_060630BC))));
  x003_window_remove_rect
            (param_1,0,0x10,*(short *)(param_1 + 8) + 0x12,*(short *)(param_1 + 10) + 8);
  iVar3 = 0;
  do {
    if ((*(gh_uint *)(iVar2 * 4 + ((u32)((u32)&s1s_my_bar_06062F8C))) & 0xff) != 0) {
      if (*(int *)(iVar3 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4))) != -1) {
        ((s32 (*)())FN1ST(0x060139F8))(*(int *)(iVar3 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4))));
        *(gh_undefined4 *)(iVar3 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4))) = 0xffffffff;
      }
    }
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x1c;
  } while (iVar2 < 7);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C))) = (int)*(short *)(iVar1 + 0x2c);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0x4))) = (int)*(short *)(iVar1 + 0x2e);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0x8))) = (int)*(short *)(iVar1 + 0x30);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0xC))) = (int)*(short *)(iVar1 + 0x32);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0x10))) = (int)*(short *)(iVar1 + 0x34);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0x14))) = (int)*(short *)(iVar1 + 0x36);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0x18))) = 0;
  if (param_4 == 0) {
    x003_text_colour(6);
    x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) + 5,param_1,0,-1);
    x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) + 6,param_1,0x36,-1);
    x003_text_style_reset();
  }
  ((s32 (*)())(&s1_my_bar_06061240))(param_1,((u32)((u32)&s1s_my_bar_06062F8C)),0,0,6,param_5 + 9);
  return 0;
}

/* the portrait word and the halfword set to 0x58 below, each through its own name (10 Nov 2026): in X1MY_BAR they
 * lie 0x1C past s1s_my_bar_06062F8C and 0xC4 past s1s_my_bar_060631CC, in X1MY_RM, X1MY_RM2, X1RINOIN and X1SHOP_T
 * elsewhere, so those copies stayed original while the block reached them as those names plus an offset */
LIBSYM(X1MY_BAR, 0x06062FA8) extern u8 s1s_my_bar_06062FA8[];
LIBSYM(X1MY_BAR, 0x06063290) extern u8 s1s_my_bar_06063290[];

/* X1MY_BAR 0x060604E8: LIB, 5 files */
LIB(X1MY_BAR, 0x060604E8) void s1_my_bar_060604E8(int param_1)
{
  int iVar1;
  short sVar2;
  int iVar3;
  
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D74))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D78))) = 0;
  if (param_1 == 0) {
    x022_portrait_open((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062FA8))),0x2a,0x34,0x80);
  }
  (*(volatile u16 *)((u32)((u32)&s1s_my_bar_06063290))) = 0x58;
  iVar1 = x002_flag_test(0x22e);
  (*(volatile u16 *)((u32)((u32)&s1s_my_bar_06063168))) = bank_s1_force_list(OPT_RESERVES_IN_SHOPS ? 0 : iVar1 == 0,((u32)((u32)&s1s_my_bar_060630BC)));
  (*(gh_code *)0x6088048)();
  iVar1 = 0;
  iVar3 = 0;
  do {
    *(gh_undefined4 *)(iVar3 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4))) = 0xffffffff;
    *(gh_undefined4 *)(iVar1 * 4 + ((u32)((u32)&s1s_my_bar_06062F8C))) = 0;
    sVar2 = (short)iVar1 + 1;
    iVar1 = (int)sVar2;
    iVar3 = sVar2 * 0x1c;
  } while (iVar1 < 7);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_060632BC + 0x4))) = 0xffffffff;
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D7C))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) = 0;
  return;
}

/* X1MY_BAR 0x060605E8: LIB, 5 files */
LIB(X1MY_BAR, 0x060605E8) void s1_my_bar_060605E8(int param_1)
{
  int a0;
  int iVar1;
  int *piVar2;
  int iVar3;
  
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062DA0))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D9C))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D7C))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D7C))));
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D7C))) = 0;
  }
  iVar1 = (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84)));
  if (iVar1 != 0) {
    x003_window_close_se(iVar1);
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))) = 0;
  }
  ((void (*)(int))bank_s1_x008_tex_free)(iVar1);
  iVar1 = 0;
  do {
    piVar2 = (int *)(iVar1 * 4 + ((u32)((u32)&s1s_my_bar_06062F8C)));
    if (*piVar2 != 0) {
      iVar3 = (short)iVar1 * 0x1c;
      a0 = *(int *)(iVar3 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4)));
      if (a0 != -1) {
        ((s32 (*)())FN1ST(0x060139F8))(a0);
        *(gh_undefined4 *)(iVar3 + ((u32)((u32)&s1s_my_bar_060631CC + 0x4))) = 0xffffffff;
      }
      *piVar2 = 0;
    }
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (iVar1 < 7);
  if (param_1 != 0) {
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) != 0) {
      x003_window_close_se((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))));
      s1st_load_wait();
      (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) = 0;
      if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_060632C0))) != -1) {
        ((s32 (*)())FN1ST(0x060139F8))((*(volatile u32 *)((u32)((u32)&s1s_my_bar_060632C0))));
      }
      (*(volatile u32 *)((u32)((u32)&s1s_my_bar_060632C0))) = -1;
    }
  }
  return;
}

/* X1MY_BAR 0x0606079C: LIB, 5 files */
LIB(X1MY_BAR, 0x0606079C) void s1_my_bar_0606079C(gh_undefined4 param_1)
{
  /* funcdiff: --steps 2000000 */
  /* never returns in the grid (wait loops of a cutscene): both versions run to the same longer step limit */
  gh_undefined4 uVar1;
  
  s1_my_bar_060607C0(param_1,1,0,2);
  uVar1 = ((s32 (*)())(&s1_my_bar_06060A24))(0,0);
  return;
}

/* X1MY_BAR 0x060607C0: LIB, 5 files */
LIB(X1MY_BAR, 0x060607C0) void s1_my_bar_060607C0(gh_uint param_1,int param_2,int param_3,gh_undefined4 param_4)
{
  /* funcdiff: --steps 2000000 */
  /* never returns in the grid (wait loops of a cutscene): both versions run to the same longer step limit */
  gh_ushort *puVar1;
  int iVar2;
  
  switch(param_3) {
  default:
    puVar1 = (gh_ushort *)x002_item_data((u8)(param_1 & 0xff));
    param_2 = (gh_uint)*puVar1 * param_2;
    iVar2 = 0x44;
    break;
  case 1:
    puVar1 = (gh_ushort *)x002_item_data((u8)(param_1 & 0xff));
    param_2 = (gh_uint)*puVar1 * param_2 * 3;
    goto LAB_06060820;
  case 2:
    puVar1 = (gh_ushort *)x002_item_data((u8)(param_1 & 0xff));
    param_2 = (gh_uint)*puVar1 * param_2;
LAB_06060820:
    if (param_2 < 0) {
      param_2 = param_2 + 3;
    }
    iVar2 = 0x96;
    param_2 = param_2 >> 2;
    break;
  case 4:
    puVar1 = (gh_ushort *)x002_item_data((u8)(param_1 & 0xff));
    iVar2 = 0x96;
    param_2 = (gh_uint)*puVar1 * param_2;
    break;
  case 5:
    puVar1 = (gh_ushort *)x002_item_data((u8)(param_1 & 0xff));
    iVar2 = 0x96;
    param_2 = (gh_uint)*puVar1 * param_2;
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))) = x003_window_open(iVar2,0x9b,0x72,0x1c,0);
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))) == 0) {
      return;
    }
  }
  else {
    x003_window_clear((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))));
  }
  if (param_1 == 0xffffffff) {
    return;
  }
  x003_print_msg((param_1 & 0xff) + 0x34a,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))),0,0);
  iVar2 = ((s32 (*)())(&s1_my_bar_06061188))(param_1,param_4,param_3);
  if (iVar2 == 0) {
    if (param_3 == 1) {
      x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) + 7,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))),6,0xf);
      return;
    }
    if (param_3 == 2) {
      x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) + 8,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))),6,0xf);
      return;
    }
    if (param_3 == 4) {
      x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) + 9,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))),6,0xf);
      return;
    }
    x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))),(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))),0,0xf);
    param_2 = 0;
  }
  else {
    if (param_3 == 4) {
      x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) + 10,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))),6,0xf);
      return;
    }
    x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))),(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))),0,0xf);
  }
  x003_print_number(param_2,7,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))),0x16,0xf);
  x003_print_msg((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F7C))) + 4,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D70))),0x5e,0xf);
  return;
}

/* X1MY_BAR 0x06060C78: LIB, 5 files */
LIB(X1MY_BAR, 0x06060C78) int s1_my_bar_06060C78(int param_1,gh_undefined4 param_2)
{
  /* funcdiff: --steps 2000000 */
  /* never returns in the grid (wait loops of a cutscene): both versions run to the same longer step limit */
  gh_bool bVar1;
  gh_bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  short *psVar7;
  gh_uint *puVar8;
  
  bVar1 = 1;
  psVar7 = (short *)(param_1 * 2 + ((u32)((u32)&s1s_my_bar_060630BC)));
  iVar3 = x002_get_unit_record((int)*psVar7);
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) = x003_window_open(0x2c,0xad,0x40,0x40,2);
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) == 0) {
      return -1;
    }
    (*(gh_code *)0x6088054)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))),((u32)((u32)&s1s_my_bar_060632BC)),(int)*psVar7,0x20,0x20,0);
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))) = x003_window_open(0x81,0xc6,0x4a,0x1c,0);
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))) == 0) {
      return -1;
    }
  }
  else {
    x003_window_remove_rect
              ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))),0,0,*(short *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))) + 8) + 0x12,
               *(short *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))) + 10) + 8);
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D8C))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D8C))) = x003_window_open(0xf5,0xc6,0x7e,0x1c,0);
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D8C))) == 0) {
      return -1;
    }
  }
  else {
    x003_window_remove_rect
              ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D8C))),0,0,*(short *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D8C))) + 8) + 0x12,
               *(short *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D8C))) + 10) + 8);
  }
  if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D90))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D90))) = x003_window_open(0xa0,0x77,300,0x10,0);
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D90))) == 0) {
      return -1;
    }
  }
  else {
    x003_window_remove_rect
              ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D90))),0,0,*(short *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D90))) + 8) + 0x12,
               *(short *)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D90))) + 10) + 8);
  }
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C))) = (int)*(short *)(iVar3 + 0x2c);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0x4))) = (int)*(short *)(iVar3 + 0x2e);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0x8))) = (int)*(short *)(iVar3 + 0x30);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0xC))) = (int)*(short *)(iVar3 + 0x32);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0x10))) = (int)*(short *)(iVar3 + 0x34);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0x14))) = (int)*(short *)(iVar3 + 0x36);
  (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0x18))) = 0;
  iVar4 = ((s32 (*)())(&s1_my_bar_06061240))((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))),((u32)((u32)&s1s_my_bar_06062F8C)),0,0,2,param_2);
  iVar5 = ((s32 (*)())(&s1_my_bar_06061240))((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D8C))),&(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062F8C + 0x8))),0,2,4,param_2);
  iVar3 = iVar4;
  if (iVar4 == 0) {
    x003_print_msg(0x818,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))),0,8);
    iVar3 = 0;
  }
  if (iVar5 == 0) {
    x003_print_msg(0x810,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D8C))),8,8);
  }
  else {
    iVar3 = 2;
  }
  ((s32 (*)())(&s1_my_bar_06060A24))(0,param_2);
  if (iVar5 + iVar4 != 0) {
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) == 0) {
      (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) = x003_cursor_new((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D88))),0,0x1c,0x1c);
    }
    piVar6 = (int *)(iVar3 * 4 + ((u32)((u32)&s1s_my_bar_06062F8C)));
    iVar4 = *piVar6;
    while (iVar4 == 0) {
      iVar3 = iVar3 + 1;
      piVar6 = piVar6 + 1;
      if (5 < iVar3) {
        iVar3 = 0;
        piVar6 = (int *)((u32)((u32)&s1s_my_bar_06062F8C));
      }
      iVar4 = *piVar6;
    }
    s1_my_bar_060607C0(*(gh_uint *)(iVar3 * 4 + ((u32)((u32)&s1s_my_bar_06062F8C))) & 0xff,1,param_2,2);
    s1st_wait_frames(1);
    bVar2 = 0;
    while( 1 ) {
      if (!bVar2) {
        x003_window_clear((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D90))));
        puVar8 = (gh_uint *)(iVar3 * 4 + ((u32)((u32)&s1s_my_bar_06062F8C)));
        s1_my_bar_060607C0((u8)(*puVar8),1,param_2,iVar3);
        x003_print_msg((*puVar8 & 0xff) + 0x216,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D90))),0,-1);
        iVar4 = 4;
        if (1 < iVar3) {
          iVar4 = 0x1e;
        }
        if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))) != 0) {
          ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D94))),iVar3 * 0x1e + iVar4,0,6);
        }
        bVar1 = 0;
      }
      s1st_wait_frames(1);
      ((s32 (*)())FN1ST(0x06011564))();
      iVar4 = iVar3;
      if ((((int)(short)(*(volatile s16 *)0x060214AE) & 0x8000U) != 0) && (iVar3 != -1)) {
        iVar4 = iVar3 + 1;
        s1st_sound_cmd(0x200);
        puVar8 = (gh_uint *)(iVar4 * 4 + ((u32)((u32)&s1s_my_bar_06062F8C)));
        if ((*puVar8 & 0xff) == 0) {
          iVar3 = iVar3 + 2;
          do {
            puVar8 = puVar8 + 1;
            iVar4 = iVar3;
            if (5 < iVar3) {
              iVar4 = 0;
              puVar8 = (gh_uint *)((u32)((u32)&s1s_my_bar_06062F8C));
            }
            iVar3 = iVar4 + 1;
          } while ((*puVar8 & 0xff) == 0);
        }
        bVar1 = 1;
      }
      if ((((*(volatile s16 *)0x060214AE) & 0x4000) != 0) && (iVar4 != -1)) {
        iVar4 = iVar4 + -1;
        s1st_sound_cmd(0x200);
        if (iVar4 < 0) {
          iVar4 = 5;
        }
        while (iVar3 = iVar4 + -1, (*(gh_uint *)(iVar4 * 4 + ((u32)((u32)&s1s_my_bar_06062F8C))) & 0xff) == 0) {
          iVar4 = iVar3;
          if (iVar3 < 0) {
            iVar4 = 5;
          }
        }
        bVar1 = 1;
      }
      if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x0602114C)) != 0) break;
      bVar2 = !bVar1;
      iVar3 = iVar4;
      if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x0602114C)) != 0) {
        s1st_sound_cmd(0x201);
        return -1;
      }
    }
    s1st_sound_cmd(0x201);
    return iVar4;
  }
  s1_my_bar_060607C0(0xffffffff,1,param_2,2);
  do {
    s1st_wait_frames(1);
    ((s32 (*)())FN1ST(0x06011564))();
    if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x0602114C)) != 0) break;
  } while ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x0602114C)) == 0);
  s1st_sound_cmd(0x201);
  return -1;
}

/* X1MY_BAR 0x06061524: LIB, 5 files */
LIBSYM(X1MY_BAR, 0x06061514) extern u8 s1s_my_bar_06061514[];
LIBSYM(X1MY_BAR, 0x0606151C) extern u8 s1s_my_bar_0606151C[];
LIB(X1MY_BAR, 0x06061524) gh_undefined4 s1_my_bar_06061524(int param_1,int param_2)
{
  /* funcdiff: --steps 2000000 */
  /* never returns in the grid (wait loops of a cutscene): both versions run to the same longer step limit */
  int iVar1;
  int iVar2;
  short *psVar3;
  gh_byte *pbVar4;
  
  psVar3 = (short *)(param_1 * 2 + ((u32)((u32)&s1s_my_bar_060630BC)));
  iVar1 = x002_get_unit_record((int)*psVar3);
  iVar2 = x033_promotion_preview((int)*psVar3);
  if (iVar2 != 0) {
    if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) == 0) {
      (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) = x003_window_open(0x2c,0xad,0x40,0x40,2);
      if ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))) == 0) {
        return 0;
      }
      (*(gh_code *)0x6088054)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D80))),((u32)((u32)&s1s_my_bar_060632BC)),(int)*psVar3,0x20,0x20,0);
    }
    if (((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))) != 0) ||
       ((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))) = x003_window_open(0xc6,0xb4,0xd6,0x4e,0), (*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))) != 0)) {
      psVar3 = (short *)(param_1 * 2 + ((u32)((u32)&s1s_my_bar_060630BC)));
      ((s32 (*)())(&s1_my_bar_0605FAF0))((int)*psVar3);
      x003_msg_arg_set((int)*psVar3,1);
      x003_print_msg(0x134,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),4,0);
      x003_text_style_reset();
      pbVar4 = (gh_byte *)(iVar1 + 0x78);
      x003_print_msg(CLS_P78(pbVar4) + 0x19c,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),8,0x14);
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),3,0x1e,0x30,5);
      x003_print_msg(CLS_PROMO1(CLS_P78(pbVar4)) + 0x19c,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),8,0x3a);
      x003_print_msg(CLS_PROMO1(CLS_P78(pbVar4)) + 0x19c,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),8,0x3a);
      x003_text_style_reset();
      x003_print_string(((u32)((u32)&s1s_my_bar_06061514)),(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0x5f,0);
      x003_print_string(((u32)((u32)&s1s_my_bar_0606151C)),(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0x5f,0xf);
      x003_print_msg(0x9c,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0x5f,0x1e);
      x003_print_msg(0x9d,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0x5f,0x2d);
      x003_print_msg(0x9e,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0x5f,0x3c);
      ((s32 (*)())0x06036950)(8);
      x003_print_number((int)*(short *)(iVar1 + 0x10),3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0x87,0);
      x003_print_number((u8)((gh_uint)*(gh_byte *)(iVar1 + 0x12)),3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0x87,0xf);
      x003_print_number((u8)((gh_uint)*(gh_byte *)(iVar1 + 0x85)),3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0x87,0x1e);
      x003_print_number((u8)((gh_uint)*(gh_byte *)(iVar1 + 0x86)),3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0x87,0x2d);
      x003_print_number((u8)((gh_uint)*(gh_byte *)(iVar1 + 0x87)),3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0x87,0x3c);
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0,0xaf,10,5);
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0,0xaf,0x19,5);
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0,0xaf,0x28,5);
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0,0xaf,0x37,5);
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),0,0xaf,0x46,5);
      x003_print_number((int)*(short *)(iVar1 + 0x10) + (int)*(short *)(iVar2 + 4),3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),
                        0xaf,0);
      x003_print_number((gh_uint)*(gh_byte *)(iVar1 + 0x12) + (int)*(short *)(iVar2 + 6),3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),
                        0xaf,0xf);
      x003_print_number((gh_uint)*(gh_byte *)(iVar1 + 0x85) + (int)*(short *)(iVar2 + 8),3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),
                        0xaf,0x1e);
      x003_print_number((gh_uint)*(gh_byte *)(iVar1 + 0x86) + (int)*(short *)(iVar2 + 10),3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),
                        0xaf,0x2d);
      x003_print_number((gh_uint)*(gh_byte *)(iVar1 + 0x87) + (int)*(short *)(iVar2 + 0xc),3,(*(volatile u32 *)((u32)((u32)&s1s_my_bar_06062D84))),
                        0xaf,0x3c);
      x003_text_style_reset();
    }
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL114 ---- */
extern gh_undefined4 s1_btl114_060609DC(u32 a, u32 b, u32 c, u32 d);
extern void s1_btl114_06061948(int *param_1,int param_2);
extern void s1_btl114_06061EBC(void);
/* X1BTL114 0x060609DC: LIB, 4 files */
LIB(X1BTL114, 0x060609DC) gh_undefined4 s1_btl114_060609DC(u32 a, u32 b, u32 c, u32 d)
{
  ((s32 (*)())(&s1_btl114_060608C8))(a, b, c, d);
  s1st_task_add((u32)s1s_btl114_06061454,0x100);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x01') {
    s1_btl114_06061EBC();
  }
  return 0;
}

/* X1BTL114 0x06061948: LIB, 4 files */
LIB(X1BTL114, 0x06061948) void s1_btl114_06061948(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  gh_code *pcVar5;
  int iVar6;
  int iVar7;
  int a1;
  
  iVar6 = param_1[8];
  iVar7 = param_1[9];
  if (param_2 == 0) {
    for (iVar1 = 0; iVar1 < iVar6 * iVar7; iVar1 = iVar1 + 1) {
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar1 * 4) = ((gh_ushort)iVar2 & 0x3ff) - 2000;
      *(gh_undefined2 *)(*param_1 + iVar1 * 4 + 2) = 0;
    }
    if (param_1 == (int *)((u32)((u32)&s1s_btl114_0606536C + 0x60))) {
      iVar1 = 0;
      if (0 < iVar6 * iVar7) {
        do {
          iVar2 = iVar1 * 4;
          *(gh_word *)(iVar2 + param_1[5]) = 0xff;
          *(gh_word *)(param_1[5] + iVar2 + 2) = 0x200;
          if (iVar1 < iVar6) {
            *(gh_word *)(iVar2 + param_1[5]) = 0xfa;
            *(gh_undefined2 *)(param_1[5] + iVar2 + 2) = 0x10;
          }
          if (iVar6 * (iVar7 + -1) < iVar1) {
            *(gh_word *)(iVar2 + param_1[5]) = 200;
          }
          iVar1 = iVar1 + 1;
        } while (iVar1 < iVar6 * iVar7);
      }
    }
    else {
      iVar1 = 0;
      if (0 < iVar6 * iVar7) {
        do {
          iVar2 = iVar1 * 4;
          *(gh_word *)(iVar2 + param_1[5]) = 0xff;
          *(gh_word *)(param_1[5] + iVar2 + 2) = 0xb4;
          if ((iVar1 < iVar6) || (iVar6 * (iVar7 + -1) <= iVar1)) {
            *(gh_word *)(param_1[5] + iVar2 + 2) = 0xb4;
            *(gh_word *)(iVar2 + param_1[5]) = 0xf0;
          }
          iVar1 = iVar1 + 1;
        } while (iVar1 < iVar6 * iVar7);
      }
      *(volatile gh_undefined2 *)param_1[5] = 0;
      *(volatile gh_undefined2 *)(param_1[5] + 2) = 0x10;
      iVar6 = iVar6 * iVar7 * 4;
      *(volatile gh_undefined2 *)(param_1[5] + iVar6 + -4) = 0;
      *(volatile gh_undefined2 *)(iVar6 + param_1[5] + -2) = 0x10;
    }
  }
  else if (param_1 == (int *)((u32)((u32)&s1s_btl114_0606536C + 0x60))) {
    iVar7 = 0;
    do {
      iVar7 = iVar7 + 1;
      iVar1 = s1st_rand16();
      iVar2 = s1st___sdivsi3(iVar1,iVar6);
      iVar3 = s1st_rand16();
      iVar2 = (iVar1 - iVar2 * iVar6) * 4;
      *(gh_ushort *)(*param_1 + iVar2) = ((gh_ushort)iVar3 & 0x1f) * 0x40 + 0xd80;
      iVar1 = s1st_rand16();
      *(gh_ushort *)(iVar2 + *param_1 + 2) = ((gh_ushort)iVar1 & 0x1f) * 0x80 - 0x7c0;
    } while (iVar7 < 2);
  }
  else {
    pcVar5 = (gh_code *)0x6020e14;
    iVar1 = s1st___sdivsi3(0x1400,iVar6 * iVar7);
    iVar2 = (*pcVar5)(param_2,iVar1);
    iVar3 = 0;
    if (param_2 == iVar2 * iVar1) {
      do {
        iVar3 = iVar3 + 1;
        iVar1 = s1st_rand16();
        a1 = iVar6 * iVar7;
        iVar2 = s1st___sdivsi3(iVar1,a1);
        iVar4 = s1st_rand16();
        *(gh_ushort *)((iVar1 - iVar2 * a1) * 4 + *param_1 + 2) = ((gh_ushort)iVar4 & 0x1f) * 0x80 - 0x7c0
        ;
      } while (iVar3 < 2);
    }
  }
  return;
}

/* X1BTL114 0x06061EBC: LIB, 2 files */
LIBSYM(X1BTL114, 0x0606549C) extern u8 s1s_btl114_0606549C[];
LIBSYM(X1BTL114, 0x060654A8) extern u8 s1s_btl114_060654A8[];
LIBSYM(X1BTL114, 0x060654D8) extern u8 s1s_btl114_060654D8[];
LIB(X1BTL114, 0x06061EBC) void s1_btl114_06061EBC(void)
{
  gh_undefined2 uVar1;
  int iVar2;
  int iVar3;
  gh_undefined2 *puVar4;
  gh_dword dVar5;
  int iVar6;
  
  iVar6 = 0;
  puVar4 = (gh_undefined2 *)((u32)((u32)&s1s_btl114_060669A4));
  do {
    iVar2 = s1st_vdp1_slot_find_free();
    *puVar4 = (short)iVar2;
    uVar1 = *puVar4;
    puVar4 = puVar4 + 1;
    s1st_vdp1_slot_alloc((u16)((int)uVar1),0x20,0x20,1,0,0x10);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 6);
  (*(volatile u16 *)((u32)((u32)&s1s_btl114_060669A8 + 0x2))) = 0x76;
  iVar2 = 0;
  dVar5 = ((u32)((u32)&s1s_btl114_0606536C + 0x88));
  iVar6 = 0;
  do {
    if ((iVar2 == 0) || (iVar2 == 2)) {
      ((s32 (*)())FN1ST(0x06015174))(0x11,iVar6 + ((u32)((u32)&s1s_btl114_0606536C + 0x10)),((u32)(&s1_btl114_06061948)),1);
    }
    iVar3 = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)*(gh_undefined2 *)(iVar2 * 2 + ((u32)((u32)&s1s_btl114_060669A4)))));
    *(int *)(dVar5 + 0x30) = iVar3;
    ((s32 (*)())FN1ST(0x06015174))(0x22,dVar5,0,1);
    dVar5 = dVar5 + 0x3c;
    iVar2 = iVar2 + 1;
    iVar6 = iVar6 + 0x28;
  } while (iVar2 < 3);
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_060654D8))) = ((s32 (*)())FN1ST(0x06013BEC))(0x75);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s1s_btl114_060654A8)),0);
  (*(volatile u32 *)((u32)((u32)&s1s_btl114_0606549C))) = ((s32 (*)())FN1ST(0x06013BEC))(0x77);
  ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s1s_btl114_06066884)),((u32)(&s1_btl114_06061C94)),1);
  iVar6 = 1;
  dVar5 = ((u32)((u32)&s1s_btl114_06066884));
  do {
    *(gh_undefined4 *)(dVar5 + 0x2c) = 0;
    ((s32 (*)())FN1ST(0x060152A0))(0x33,dVar5 + 0x18,0);
    iVar6 = iVar6 + 1;
    dVar5 = dVar5 + 0x18;
  } while (iVar6 < 5);
  ((s32 (*)())(&s1_btl114_0606178C))();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: X1BTL102 ---- */
extern int s1_btl102_0605E258(void);
/* X1BTL102 0x0605E258: LIB, 26 files */
LIB(X1BTL102, 0x0605E258) int s1_btl102_0605E258(void)
{
  /* funcdiff: --stub 0602A084=0x60e0000/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400/0x60e0100/0x60e0200/0x60e0300/0x60e0400,06070144=1 --nargs 06070144=1,0602A084=1 --set 060E0099=01,060E0182=0005,060E0197=01,060E0198=04,060E0282=0005,060E0297=05,060E0278=5A,060E0298=04,060E0378=00,060E0382=0005,060E0397=03,060E0398=04,060E0482=0005,060E0497=01,060E0498=7F */
  /* get_unit_record answers a boss record then 60 records (A: team 4 type 1 hp 5; B: type 5 with the Z flag; C: type 3; D: other team), find_boss answers 1: the loop and all branches run to the return */
  u8 cVar1;
  int iVar2;
  gh_uint a0;
  int iVar3;
  
  cVar1 = *(u8 *)((*(volatile u32 *)0x0602A054) + 0x101);
  if (cVar1 == 4) {
    cVar1 = *(u8 *)((*(volatile u32 *)0x0602A054) + 0x102);
  }
  iVar2 = x012_find_boss((s16)cVar1);
  iVar3 = 0;
  if ((((short)iVar2 != -1) &&
      (iVar2 = x002_get_unit_record((s16)((int)(short)iVar2)), iVar3 = 0, *(short *)(iVar2 + 0x82) < 1)) &&
     (*(char *)(iVar2 + 0x99) != '\0')) {
    iVar3 = 1;
    a0 = 0x80;
    do {
      iVar2 = x002_get_unit_record(a0);
      if (((*(u8 *)(iVar2 + 0x98) == 4) || (*(u8 *)(iVar2 + 0x98) == cVar1)) &&
         (0 < *(short *)(iVar2 + 0x82))) {
        switch(*(gh_undefined1 *)(iVar2 + 0x97)) {
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
          if (MON_LEGACY((char *)iVar2) == 'Z') goto LAB_0605e310;
          *(gh_undefined2 *)(iVar2 + 0x82) = 0;
          iVar3 = iVar3 + 1;
        }
      }
LAB_0605e310:
      a0 = a0 + 1 & 0xffff;
    } while (a0 < 0xbc);
  }
  return iVar3;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: X1BTL115 ---- */
extern gh_undefined4 s1_btl115_0605F804(void);
extern void s1_btl115_06060B30(gh_undefined4 param_1,gh_uint param_2);
extern void s1_btl115_06060D44(void);
/* X1BTL115 0x0605F804: LIB, 3 files */
LIBSYM(X1BTL115, 0x0605F798) extern u8 s1s_btl115_0605F798[];
LIBSYM(X1BTL115, 0x06060224) extern u8 s1s_btl115_06060224[];
LIB(X1BTL115, 0x0605F804) gh_undefined4 s1_btl115_0605F804(void)
{
  /* funcdiff: --nargs 0600FF80=1 */  /* the SR-mask routine reads r4 only; its caller B30 leaves other registers stale */
  ((s32 (*)())((u32)&s1s_btl115_0605F798))();
  s1st_task_add(((u32)((u32)&s1s_btl115_06060224)),0x100);
  s1st_sound_cmd(0x228);
  s1_btl115_06060D44();
  return 0;
}

/* X1BTL115 0x06060B30: LIB, 4 files */
LIBSYM(X1BTL115, 0x06062D68) extern u8 s1s_btl115_06062D68[];
LIBSYM(X1BTL115, 0x06062D6E) extern u8 s1s_btl115_06062D6E[];
LIBSYM(X1BTL115, 0x06065000) extern u8 s1s_btl115_06065000[];
LIB(X1BTL115, 0x06060B30) void s1_btl115_06060B30(gh_undefined4 param_1,gh_uint param_2)
{
  /* funcdiff: --nargs 0600FF80=1 */  /* the SR-mask routine reads r4 only */
  u32 *p = (u32 *)((u32)((u32)&s1s_btl115_06065000));
  u16 *t = (u16 *)((u32)((u32)&s1s_btl115_06062D68));
  gh_uint uVar1;
  
  ((s32 (*)())FN1ST(0x0600FF80))(0xf);
  uVar1 = param_2;
  if ((int)param_2 < 0) {
    uVar1 = param_2 + 3;
  }
  uVar1 = uVar1 >> 2 & 0x1f;
  p[0] = ((s32 (*)())FN1ST(0x06013BEC))(t[0]);
  p[1] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[1] = p[1] + uVar1 * 0x40;
  p[2] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[2] = p[2] + uVar1 * 0x40;
  p[3] = (0x20 - uVar1) * 0x20;
  p[4] = 0;
  p[6] = ((s32 (*)())FN1ST(0x06013BEC))(t[0]);
  p[6] = (0x1f - uVar1) * 0x40 + p[6];
  p[7] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[8] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[9] = uVar1 * 0x20;
  p[10] = 0;
  uVar1 = param_2 * 2 & 0x1f;
  p[12] = ((s32 (*)())FN1ST(0x06013BEC))(t[1]);
  p[13] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[13] = p[13] + uVar1 * 0x40;
  p[14] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  p[14] = p[14] + uVar1 * 0x40;
  p[15] = (0x20 - uVar1) * 0x20;
  p[16] = 2;
  p[18] = ((s32 (*)())FN1ST(0x06013BEC))(t[1]);
  p[18] = (0x1f - uVar1) * 0x40 + p[18];
  p[19] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[20] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  p[21] = uVar1 * 0x20;
  p[22] = 2;
  uVar1 = param_2 * 3 & 0x1f;
  p[25] = ((s32 (*)())FN1ST(0x06013BEC))(t[0]);
  p[24] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  p[24] = p[24] + uVar1 * 0x40;
  p[26] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  p[26] = p[26] + uVar1 * 0x40;
  p[27] = (0x20 - uVar1) * 0x20;
  p[28] = 3;
  p[31] = ((s32 (*)())FN1ST(0x06013BEC))(t[0]);
  p[31] = p[31] + (0x1f - uVar1) * 0x40;
  p[30] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  p[32] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  p[33] = uVar1 * 0x20;
  p[34] = 3;
  ((s32 (*)())FN1ST(0x0600FF80))(0);
  return;
}

/* X1BTL115 0x06060D44: LIB, 3 files */
LIBSYM(X1BTL115, 0x060609CC) extern u8 s1s_btl115_060609CC[];
LIBSYM(X1BTL115, 0x06062B38) extern u8 s1s_btl115_06062B38[];
LIBSYM(X1BTL115, 0x06062BB0) extern u8 s1s_btl115_06062BB0[];
LIBSYM(X1BTL115, 0x06062C64) extern u8 s1s_btl115_06062C64[];
LIBSYM(X1BTL115, 0x06062C8C) extern u8 s1s_btl115_06062C8C[];
LIBSYM(X1BTL115, 0x06062D04) extern u8 s1s_btl115_06062D04[];
LIBSYM(X1BTL115, 0x06062D2C) extern u8 s1s_btl115_06062D2C[];
LIBSYM(X1BTL115, 0x06062D68) extern u8 s1s_btl115_06062D68[];
LIBSYM(X1BTL115, 0x06062D6C) extern u8 s1s_btl115_06062D6C[];
LIBSYM(X1BTL115, 0x06062D6E) extern u8 s1s_btl115_06062D6E[];
LIBSYM(X1BTL115, 0x06062D70) extern u8 s1s_btl115_06062D70[];
LIBSYM(X1BTL115, 0x06062D72) extern u8 s1s_btl115_06062D72[];
LIBSYM(X1BTL115, 0x06062D76) extern u8 s1s_btl115_06062D76[];
LIBSYM(X1BTL115, 0x06062D7E) extern u8 s1s_btl115_06062D7E[];
LIBSYM(X1BTL115, 0x06062D86) extern u8 s1s_btl115_06062D86[];
LIBSYM(X1BTL115, 0x06065000) extern u8 s1s_btl115_06065000[];
LIBSYM(X1BTL115, 0x06065120) extern u8 s1s_btl115_06065120[];
LIBSYM(X1BTL115, 0x06065738) extern u8 s1s_btl115_06065738[];
LIBSYM(X1BTL115, 0x06066030) extern u8 s1s_btl115_06066030[];
LIB(X1BTL115, 0x06060D44) void s1_btl115_06060D44(void)
{
  /* funcdiff: --nargs 0600FF80=1 */  /* the SR-mask routine reads r4 only; its caller B30 leaves other registers stale */
  u32 *p = (u32 *)((u32)((u32)&s1s_btl115_06065000));
  u32 *r;
  u16 *t = (u16 *)((u32)((u32)&s1s_btl115_06062D68));
  int iVar1;
  gh_dword a1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  a1 = ((u32)((u32)&s1s_btl115_06062BB0));
  iVar2 = 0;
  do {
    ((s32 (*)())FN1ST(0x06015174))(0x11,iVar2 + ((u32)((u32)&s1s_btl115_06062B38)),((u32)(&s1_btl115_060606C8)),1);
    iVar1 = ((s32 (*)())FN1ST(0x06013BEC))(t[iVar3]);
    *(int *)(a1 + 0x30) = iVar1;
    ((s32 (*)())FN1ST(0x06015174))(0x22,a1,0,1);
    a1 = a1 + 0x3c;
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 0x28;
  } while (iVar3 < 2);
  p[0] = ((s32 (*)())FN1ST(0x06013BEC))(t[0]);
  p[1] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[2] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[4] = 0;
  p[5] = 0;
  p[3] = 0x400;
  p[6] = ((s32 (*)())FN1ST(0x06013BEC))(t[0]);
  p[6] = p[6] + 0x7c0;
  p[7] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[8] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[9] = 0;
  p[10] = 0;
  p[11] = 0;
  p[12] = ((s32 (*)())FN1ST(0x06013BEC))(t[1]);
  p[13] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[14] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  p[15] = 0x400;
  p[16] = 3;
  p[17] = 0;
  p[18] = ((s32 (*)())FN1ST(0x06013BEC))(t[1]);
  p[18] = p[18] + 0x7c0;
  p[19] = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  p[20] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  p[21] = 0;
  p[22] = 3;
  p[23] = 0;
  p[25] = ((s32 (*)())FN1ST(0x06013BEC))(t[0]);
  p[24] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  p[26] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  p[27] = 0x400;
  p[28] = 3;
  p[29] = 0;
  p[31] = ((s32 (*)())FN1ST(0x06013BEC))(t[0]);
  p[31] = p[31] + 0x7c0;
  p[30] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  p[32] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
  iVar2 = 0;
  p[33] = 0;
  p[34] = 3;
  p[35] = 0;
  r = p + 0x24;
  do {
    r[1] = ((s32 (*)())FN1ST(0x06013BEC))(t[iVar2 + 5]);
    r[0] = ((s32 (*)())FN1ST(0x06013BEC))(t[3]);
    r[2] = ((s32 (*)())FN1ST(0x06013BEC))(t[iVar2 + 11]);
    if (iVar2 == 5) {
      r[3] = 0x100;
    }
    else {
      r[3] = 0x400;
    }
    r[4] = 2;
    r[5] = 0;
    iVar2 = iVar2 + 1;
    r = r + 6;
  } while (5 >= iVar2);
  ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s1s_btl115_06065000)),((u32)(&s1_btl115_06060B30)),1);
  iVar3 = 1;
  iVar2 = 0x18;
  do {
    ((s32 (*)())FN1ST(0x060152A0))(0x33,iVar2 + ((u32)((u32)&s1s_btl115_06065000)),0);
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 0x18;
  } while (iVar3 < 4);
  *(u32 *)((u32)((u32)&s1s_btl115_06065120 + 0x4)) = ((s32 (*)())FN1ST(0x06013BEC))(t[7]);
  *(u32 *)((u32)((u32)&s1s_btl115_06065120)) = ((s32 (*)())FN1ST(0x06013BEC))(t[2]);
  *(u32 *)((u32)((u32)&s1s_btl115_06065120 + 0x8)) = ((s32 (*)())FN1ST(0x06013BEC))(0x21);
  *(u32 *)((u32)((u32)&s1s_btl115_06065120 + 0xC)) = 0x400;
  *(u32 *)((u32)((u32)&s1s_btl115_06065120 + 0x10)) = 1;
  *(u32 *)((u32)((u32)&s1s_btl115_06065120 + 0x14)) = 1;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl115_06065120)),0);
  iVar3 = 4;
  iVar2 = 0x60;
  do {
    ((s32 (*)())FN1ST(0x060152A0))(0x33,iVar2 + ((u32)((u32)&s1s_btl115_06065000)),0);
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 0x18;
  } while (iVar3 < 0xc);
  ((s32 (*)())(&s1_btl115_0606055C))();
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s1s_btl115_06062C64)),((u32)(&s1_btl115_060607FC)),1);
  *(u32 *)((u32)((u32)&s1s_btl115_06062C8C + 0x30)) = ((s32 (*)())FN1ST(0x06013BEC))(t[4]);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s1s_btl115_06062C8C)),0);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x4)) = ((s32 (*)())FN1ST(0x06013BEC))(t[4]);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738)) = ((s32 (*)())FN1ST(0x06013BEC))(0x1e);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x8)) = ((s32 (*)())FN1ST(0x06013BEC))(0);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x8)) = *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x8)) + 0x1400;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0xC)) = 0x200;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x10)) = 3;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x14)) = 0;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl115_06065738)),0);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x1C)) = ((s32 (*)())FN1ST(0x06013BEC))(t[4]);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x1C)) = *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x1C)) + 0x400;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x18)) = ((s32 (*)())FN1ST(0x06013BEC))(0x1d);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x20)) = ((s32 (*)())FN1ST(0x06013BEC))(0);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x20)) = *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x20)) + 0x1800;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x24)) = 0x400;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x28)) = 3;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x2C)) = 0;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl115_06065738 + 0x18)),0);
  *(u32 *)((u32)((u32)&s1s_btl115_06062C8C + 0x6C)) = ((s32 (*)())FN1ST(0x06013BEC))(t[4]);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s1s_btl115_06062C8C + 0x3C)),0);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x34)) = ((s32 (*)())FN1ST(0x06013BEC))(t[4]);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x30)) = ((s32 (*)())FN1ST(0x06013BEC))(0x20);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x38)) = ((s32 (*)())FN1ST(0x06013BEC))(1);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x38)) = *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x38)) + 0xa00;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x3C)) = 0x100;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x40)) = 3;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x44)) = 0;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl115_06065738 + 0x30)),0);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x4C)) = ((s32 (*)())FN1ST(0x06013BEC))(t[4]);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x4C)) = *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x4C)) + 0x200;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x48)) = ((s32 (*)())FN1ST(0x06013BEC))(0x1f);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x50)) = ((s32 (*)())FN1ST(0x06013BEC))(1);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x50)) = *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x50)) + 0xc00;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x54)) = 0x200;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x58)) = 3;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x5C)) = 0;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl115_06065738 + 0x48)),0);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x60)) = ((s32 (*)())FN1ST(0x06013BEC))(t[15]);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x60)) = *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x60)) + 0x200;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x64)) = ((s32 (*)())FN1ST(0x06013BEC))(t[4]);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x68)) = ((s32 (*)())FN1ST(0x06013BEC))(t[16]);
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x68)) = *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x68)) + 0x200;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x6C)) = 0x300;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x70)) = 2;
  *(u32 *)((u32)((u32)&s1s_btl115_06065738 + 0x74)) = 0;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl115_06065738 + 0x60)),0);
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s1s_btl115_06062D04)),((u32)((u32)&s1s_btl115_060609CC)),1);
  *(u32 *)((u32)((u32)&s1s_btl115_06062D2C + 0x30)) = ((s32 (*)())FN1ST(0x06013BEC))(t[4]);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s1s_btl115_06062D2C)),0);
  *(u32 *)((u32)((u32)&s1s_btl115_06066030)) = ((s32 (*)())FN1ST(0x06013BEC))(0x21);
  *(u32 *)((u32)((u32)&s1s_btl115_06066030 + 0x4)) = ((s32 (*)())FN1ST(0x06013BEC))(t[4]);
  *(u32 *)((u32)((u32)&s1s_btl115_06066030 + 0x8)) = ((s32 (*)())FN1ST(0x06013BEC))(0x22);
  *(u32 *)((u32)((u32)&s1s_btl115_06066030 + 0xC)) = 0x400;
  *(u32 *)((u32)((u32)&s1s_btl115_06066030 + 0x10)) = 1;
  *(u32 *)((u32)((u32)&s1s_btl115_06066030 + 0x14)) = 0;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s1s_btl115_06066030)),0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL103 ---- */
extern gh_undefined1 s1_btl103_06060BD8(int param_1);
extern int s1_btl103_06060C54(int param_1, int param_2, int param_3);
/* X1BTL103 0x06060BD8: LIB, 10 files */
LIB(X1BTL103, 0x06060BD8) gh_undefined1 s1_btl103_06060BD8(int param_1)
{
  u32 pipe_frame[37];   /* 148 bytes as the prologue: 72 halfwords of list, the count at +0x90 */
  s16 *list = (s16 *)pipe_frame;
  s16 *count = (s16 *)((u8 *)pipe_frame + 0x90);
  int iVar1;
  int iVar2;
  int n;

  iVar1 = x002_get_leader();
  count[0] = 0;
  iVar2 = x012_AI((s16)param_1, list, count, 0, 0);
  if ((short)iVar2 == 1) {
    n = count[0];
    if (n < 1) {
      return 0;
    }
    iVar2 = 0;
    do {
      if (list[iVar2] == (short)iVar1) {
        return 1;
      }
      iVar2++;
    } while (iVar2 < n);
  }
  return 0;
}

/* X1BTL103 0x06060C54: LIB, 10 files */
LIB(X1BTL103, 0x06060C54) int s1_btl103_06060C54(int param_1, int param_2, int param_3)
{
  /* funcdiff: --nargs 060718FC=1 */  /* e41 is called with the unit only; r5 is whatever the lookup function left there (compared in the lookup's own test) */
  u32 pipe_frame[74];   /* 296 bytes as the prologue: list at 0, list2 at +0x90, counts at +0x120/+0x122, unit at +0x124 */
  s16 *list = (s16 *)pipe_frame;
  s16 *list2 = (s16 *)((u8 *)pipe_frame + 0x90);
  s16 *cnt = (s16 *)((u8 *)pipe_frame + 0x120);
  s16 *cnt2 = (s16 *)((u8 *)pipe_frame + 0x122);
  int *unit = (int *)((u8 *)pipe_frame + 0x124);
  int a1;
  int a2;
  int rec;
  int mask;
  int found;
  int i;
  int n;
  int cell;

  *unit = (s16)param_1;
  a2 = (s16)param_2;
  rec = ((s32 (*)())(&s1_btl103_06060B08))(*unit);
  a1 = (s16)param_3;
  if (rec == 0) {
    return 0;
  }
  mask = (s16)x012_e41(*unit);
  found = 0;
  *cnt = 0;
  *cnt2 = 0;
  if ((s16)x012_AI((int)*(char *)(a1 * 4 + rec + 0x13) & 0x7f, list, cnt, list2, cnt2) == 1) {
    n = *cnt;
    if (0 < n) {
      i = 0;
      do {
        if (list[i] == a2) {
          found = 1;
          break;
        }
        i = (s16)(i + 1);
      } while (i < n);
    }
  }
  if (found == 0) {
    i = 0;
    if (i < *cnt2) {
      do {
        if (x002_flag_test(0x11e) != 0) {
          cell = s1st_text_cell(10, 11);
          ((s32 (*)())FN1ST(0x0600D2B4))(list2[i], cell);
          s1st_wait_frames(10);
        }
        if (list2[i] == a2) {
          found = 1;
          break;
        }
        i = (s16)(i + 1);
      } while (i < *cnt2);
    }
  }
  if (found == 1) {
    mask = (s16)(mask | ((s32 (*)())0x06020C6C)(1, a1));
  } else if ((*(char *)(a1 * 4 + rec + 0x13) & 0x80) != 0) {
    mask = (s16)(~((s32 (*)())0x06020C6C)(1, a1) & mask);
  }
  x012_unit_set_trigger_mask(*unit, mask);
  return found;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL109 ---- */
extern void s1_btl109_0605F980(int param_1);
extern void s1_btl109_0605FCC4(void);
/* X1BTL109 0x0605F980: LIB, 6 files */
LIBSYM(X1BTL109, 0x0606339C) extern u8 s1s_btl109_0606339C[];
LIBSYM(X1BTL109, 0x0606339E) extern u8 s1s_btl109_0606339E[];
LIB(X1BTL109, 0x0605F980) void s1_btl109_0605F980(int param_1)
{
  volatile s16 *a = (volatile s16 *)((u32)((u32)&s1s_btl109_0606339C));
  volatile s16 *b = (volatile s16 *)((u32)((u32)&s1s_btl109_0606339E));
  int s;
  int t;
  
  /* s / 150 and s / 120 as the original computes them: multiply-high, shift, plus one for a negative s */
  s = ((s32 (*)())FN1ST(0x06005804))((int)*a);
  *(gh_ushort *)(param_1 + 10) = (gh_ushort)(((int)(((long long)s * 0x1B4E81B5) >> 32) >> 4) + (int)((u32)s >> 31));
  s = ((s32 (*)())FN1ST(0x06005804))((int)*b);
  t = (int)(((long long)s * (s32)0x88888889) >> 32) + s;
  *(gh_ushort *)(param_1 + 8) = (gh_ushort)((t >> 6) + (int)((u32)s >> 31));
  *a = *a + 0x4000;
  *b = *b + 0x222;
  return;
}

/* X1BTL109 0x0605FCC4: LIB, 7 files */
LIB(X1BTL109, 0x0605FCC4) void s1_btl109_0605FCC4(void)
{
  u32 pipe_frame[13];   /* the original's 52-gh_byte frame (add -52 in the prologue) */
  int iVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  gh_dword a0;
  int *piVar5;
  gh_ushort *puVar6;
  int *piVar7;
  int *piVar8;
  short *psVar9;
  
  if ((*(*(s8 *volatile *)((u32)((u32)&s1s_btl109_06063EDC))) & 2) == 0) {
    ((s32 (*)())(&s1_btl109_060601B4))();
  }
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(s8 *volatile *)((u32)((u32)&s1s_btl109_06063EDC))) + 0x10) * 0x20000;
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar1;
  iVar1 = 0;
  pcVar3 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar4 = 0;
  do {
    *pcVar3 = (gh_ushort)((sVar4 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999;
    sVar4 = sVar4 + 0x2000;
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar1 < 8);
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x06009ADC)((int)*(short *)((*(s8 *volatile *)((u32)((u32)&s1s_btl109_06063EDC))) + 0x30));
  piVar5 = (*(volatile u32 *)((u32)((u32)&s1s_btl109_06063ED8)));
  if ((*(volatile u32 *)((u32)((u32)&s1s_btl109_06063ED8))) < 0x6000000) {
    piVar5 = (int *)((gh_uint)(*(volatile u32 *)((u32)((u32)&s1s_btl109_06063ED8))) | 0x20000000);
  }
  iVar1 = (int)(*(volatile s16 *)((u32)((u32)&s1s_btl109_06063ED4)));
  if (iVar1 != 0) {
    (*(short * *)((u8 *)pipe_frame + 0x24)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar6 = (gh_ushort *)((int)piVar5 + 0x3a);
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x28)) = (gh_undefined2 *)((int)piVar5 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x2C)) = piVar5 + 10;
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x30)) = (gh_undefined2 *)((int)piVar5 + 0x26);
    psVar9 = (short *)((int)piVar5 + 0x22);
    piVar8 = piVar5 + 9;
    piVar7 = piVar5 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)piVar7 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar9 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar8 << 0x10;
      if (0 < *piVar5) {
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x30));
        *(*(short * *)((u8 *)pipe_frame + 0x24)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x2C));
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x28));
        if ((*(volatile s16 *)((u32)((u32)&s1s_btl109_06064684))) * -0x10000 < (*(int *)((u8 *)pipe_frame + 0x0))) {
          a0 = ((u32)((u32)&s1s_btl109_060645F4));
        }
        else if ((*(volatile s16 *)((u32)((u32)&s1s_btl109_060645E8))) * -0x10000 < (*(int *)((u8 *)pipe_frame + 0x0))) {
          a0 = ((u32)((u32)&s1s_btl109_06064624));
        }
        else {
          a0 = ((u32)((u32)&s1s_btl109_06064654));
        }
        ((s32 (*)())FN1ST(0x0600CC60))(a0);
        ((s32 (*)())0x06009ADC)((int)*(short *)((*(s8 *volatile *)((u32)((u32)&s1s_btl109_06063EDC))) + 0x30));
        iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar2) {
          if ((*puVar6 & 8) != 0) {
            *(*(short * *)((u8 *)pipe_frame + 0x24)) = *(*(short * *)((u8 *)pipe_frame + 0x24)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          ((s32 (*)())((u32)&s1s_btl109_0605FC5C))(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar5 + 0xb,&(*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)));
          iVar2 = iVar2 >> 0x17;
          if (7 < iVar2) {
            iVar2 = 7;
          }
          if ((((int)(short)*puVar6 & 0x10U) == 0) || (((char *)((u8 *)pipe_frame + 0x14))[(int)(short)*puVar6 & 7] != '\0')) {
            s1st_slPutPolygon(piVar5[iVar2]);
          }
        }
      }
      iVar1 = iVar1 + -1;
      puVar6 = puVar6 + 0x1e;
      psVar9 = psVar9 + 0x1e;
      piVar8 = piVar8 + 0xf;
      piVar7 = piVar7 + 0xf;
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x28)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x28)) + 0x1e;
      piVar5 = piVar5 + 0xf;
      (*(int * *)((u8 *)pipe_frame + 0x2C)) = (*(int * *)((u8 *)pipe_frame + 0x2C)) + 0xf;
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x30)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x30)) + 0x1e;
    } while (iVar1 != 0);
  }
  ((s32 (*)())0x06015650)();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL124 ---- */
extern gh_undefined4 s1_btl124_0605E368(void);
/* X1BTL124 0x0605E368: LIB, 2 files */
LIBSYM(X1BTL124, 0x0605E978) extern u8 s1s_btl124_0605E978[];
LIBSYM(X1BTL124, 0x06060904) extern u8 s1s_btl124_06060904[];
LIBSYM(X1BTL124, 0x06060964) extern u8 s1s_btl124_06060964[];
LIB(X1BTL124, 0x0605E368) gh_undefined4 s1_btl124_0605E368(void)
{
  /* funcdiff: --stub 06070468=0,06070030=0,06070060=0,0605E978=0 --nargs 06070030=2,06070060=1,06070468=0 */  /* cutscene stubs: the calls' arguments are compared */
  bank_s1_file_load(0x15c,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  ((s32 (*)())0x06070468)();
  x022_load_char_sprites(((u32)((u32)&s1s_btl124_06060964)),0x2d0000);
  x022_cutscene_start(((u32)((u32)&s1s_btl124_06060904)));
  ((s32 (*)())((u32)&s1s_btl124_0605E978))();
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1ASPI_C ---- */
extern gh_undefined4 s1_aspi_c_0605EF48(int param_1,int param_2);
/* X1ASPI_C 0x0605EF48: LIB, 14 files */
LIB(X1ASPI_C, 0x0605EF48) gh_undefined4 s1_aspi_c_0605EF48(int param_1,int param_2)
{
  /* funcdiff: --stub 0028C000=-1,060368A8=0,060369D4=0,060120D8=0,060700F0=0,060700FC=0 --nargs 060368A8=4,060700F0=4,060700FC=1 */
  /* the church menu overlay is not loaded in this state and the message windows and portraits wait on the scene; they answer at once and the menu answers cancel so both versions return */
  int iVar1;
  int iVar2;
  gh_code *pcVar3;
  
  (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38))) = param_2 + 1;
  (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38 + 0x4))) = param_2 + 7;
  (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E44))) = param_2 + 9;
  (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E40))) = param_2 + 0xd;
  (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E50))) = param_2 + 0x11;
  (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E4C))) = param_2 + 0x18;
  (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E44 + 0x4))) = (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E34)));
  (*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E34))) = param_1;
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  ((s32 (*)())(&s1_aspi_c_0605E29C))();
  iVar1 = x002_flag_test(0x128);
  if (iVar1 != 0) {
    iVar1 = x002_get_unit_record(0xc);
    *(gh_undefined2 *)(iVar1 + 0x82) = 0;
    iVar1 = x002_get_unit_record(0xe);
    *(gh_undefined2 *)(iVar1 + 0x82) = 0;
  }
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = (*(gh_code *)0x28c000)();
    x003_windows_close_all();
    switch(iVar1) {
    case 0:
      pcVar3 = (gh_code *)((u32)(&s1_aspi_c_0605E458));
      break;
    case 1:
      pcVar3 = (gh_code *)((u32)(&s1_aspi_c_0605E9D4));
      break;
    case 2:
      pcVar3 = (gh_code *)((u32)(&s1_aspi_c_0605ECE8));
      break;
    case 3:
      iVar2 = ((s32 (*)())(&s1_aspi_c_0605E32C))();
      x003_windows_close_all();
      if (iVar2 != -1) goto switchD_0605eff2_default;
      goto LAB_0605f05c;
    case -1:
      x003_windows_close_all();
      x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38))) + 5,0x5a,0x14,0x81);
LAB_0605f05c:
      s1st_load_wait();
      x022_portrait_close((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E34))));
      return 0;
    default:
      goto switchD_0605eff2_default;
    }
    (*pcVar3)();
switchD_0605eff2_default:
    x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_aspi_c_06060E38))) + 4,0x5a,0x14,0x81);
    if (iVar1 == 3) {
      s1st_load_wait();
    }
  } while( 1 );
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1DREAM ---- */
extern gh_undefined4 s1_dream_0605F868(void);
/* X1DREAM 0x0605F868: LIB, 4 files */
LIBSYM(X1DREAM, 0x0606250C) extern u8 s1s_dream_0606250C[];
LIBSYM(X1DREAM, 0x06062510) extern u8 s1s_dream_06062510[];
LIBSYM(X1DREAM, 0x06062514) extern u8 s1s_dream_06062514[];
LIB(X1DREAM, 0x0605F868) gh_undefined4 s1_dream_0605F868(void)
{
  u32 v = 0x060102D6;
  u32 i = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_dream_0606250C))) = v;
  (*(volatile u32 *)((u32)((u32)&s1s_dream_06062510))) = FN1ST(0x06004042);
  (*(volatile u32 *)((u32)((u32)&s1s_dream_06062514))) = FN1ST(0x0600406C);
  (*(volatile u16 *)0x06004074) = (*(volatile s16 *)0x0600404A);
  do {
    u32 *p = (u32 *)((v & ~3U) + (0x56 + i) * 4);
    if (*p == 0x25fe0020) {
      *p = 0x25fe0040;
    }
    i++;
  } while (i < 4);
  return 0x56;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1OBAKE ---- */
extern void s1_obake_0605F868(gh_undefined4 param_1,int param_2);
extern void s1_obake_0605FA80(void);
/* X1OBAKE 0x0605F868: LIB, 2 files */
LIBSYM(X1OBAKE, 0x060634EC) extern u8 s1s_obake_060634EC[];
LIBSYM(X1OBAKE, 0x060642D4) extern u8 s1s_obake_060642D4[];
LIBSYM(X1OBAKE, 0x060642D8) extern u8 s1s_obake_060642D8[];
LIB(X1OBAKE, 0x0605F868) void s1_obake_0605F868(gh_undefined4 param_1,int param_2)
{
  int pipe_sh0;
  int pipe_sh1;
  int iVar1;


  
  ((s32 (*)())FN1ST(0x0600FF80))(0xf);
  iVar1 = param_2;
  if (param_2 < 0) {
    iVar1 = param_2 + 7;
  }
  iVar1 = iVar1 >> 3;
  pipe_sh0 = iVar1;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x3f;
  }
  iVar1 = (s32)(iVar1) >> 6;
  iVar1 = pipe_sh0 + iVar1 * -0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D4)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D8)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x4))) = (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x4))) + iVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D8)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x8))) = (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x8))) + iVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0xC))) = (0x40 - iVar1) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D4)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x18))) = (0x3f - iVar1) * 0x40 + (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x18)));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D8)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D8)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x24))) = iVar1 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x28))) = 0;
  if (param_2 < 0) {
    param_2 = param_2 + 3;
  }
  param_2 = param_2 >> 2;
  pipe_sh1 = param_2;
  if (param_2 < 0) {
    param_2 = param_2 + 0x3f;
  }
  param_2 = (s32)(param_2) >> 6;
  iVar1 = pipe_sh1 + param_2 * -0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D4 + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D8)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x34))) = (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x34))) + iVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D8 + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x38))) = (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x38))) + iVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x3C))) = (0x40 - iVar1) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x40))) = 2;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D4 + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x48))) = (0x3f - iVar1) * 0x40 + (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x48)));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D8)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D8 + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x54))) = iVar1 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x58))) = 2;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x60))) = ((s32 (*)())FN1ST(0x06013BEC))(0x52);
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x64))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s1s_obake_060642D8 + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x68))) = ((s32 (*)())FN1ST(0x06013BEC))(0xb);
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x6C))) = 0x800;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x70))) = 0;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x74))) = 1;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x78))) = ((s32 (*)())FN1ST(0x06013BEC))(0xb);
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x7C))) = ((s32 (*)())FN1ST(0x06013BEC))(0x53);
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x80))) = ((s32 (*)())FN1ST(0x06013BEC))(0x4b);
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x84))) = 0x800;
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x88))) = 4;
  ((s32 (*)())FN1ST(0x0600FF80))(0);
  return;
}

/* X1OBAKE 0x0605FA80: LIB, 2 files */
LIBSYM(X1OBAKE, 0x0605F504) extern u8 s1s_obake_0605F504[];
LIBSYM(X1OBAKE, 0x060634EC) extern u8 s1s_obake_060634EC[];
LIBSYM(X1OBAKE, 0x060642D4) extern u8 s1s_obake_060642D4[];
LIB(X1OBAKE, 0x0605FA80) void s1_obake_0605FA80(void)
{
  gh_uint uVar1;
  int iVar2;
  gh_dword dVar3;
  int iVar4;
  
  iVar4 = 0;
  do {
    uVar1 = s1st_vdp1_slot_find_free();
    *(short *)(iVar4 * 2 + ((u32)((u32)&s1s_obake_060642D4))) = (short)uVar1;
    s1st_vdp1_slot_alloc((u16)(uVar1 & 0xffff),0x20,0x40,1,0,0x10);
    iVar4 = iVar4 + 1;
  } while (3 >= iVar4);
  (*(volatile u16 *)((u32)((u32)&s1s_obake_060642D4 + 0x8))) = 0xb;
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s1s_obake_06060734 + 0x60)),((u32)((u32)&s1s_obake_0605F504)),((s32)(3 < iVar4)));
  iVar4 = 0;
  dVar3 = ((u32)((u32)&s1s_obake_06060734 + 0xD8));
  do {
    iVar2 = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)*(gh_undefined2 *)(iVar4 * 2 + ((u32)((u32)&s1s_obake_060642D4)))));
    *(int *)(dVar3 + 0x30) = iVar2;
    ((s32 (*)())FN1ST(0x060152A0))(0x22,dVar3,0);
    iVar4 = iVar4 + 1;
    dVar3 = dVar3 + 0x3c;
  } while (1 >= iVar4);
  (*(volatile u32 *)((u32)((u32)&s1s_obake_060634EC + 0x14))) = 0;
  ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s1s_obake_060634EC)),((u32)(&s1_obake_0605F868)),((s32)(1 < iVar4)));
  iVar4 = 1;
  dVar3 = ((u32)((u32)&s1s_obake_060634EC));
  do {
    *(gh_undefined4 *)(dVar3 + 0x2c) = 0;
    ((s32 (*)())FN1ST(0x060152A0))(0x33,dVar3 + 0x18,0);
    iVar4 = iVar4 + 1;
    dVar3 = dVar3 + 0x18;
  } while (iVar4 < 6);
  ((s32 (*)())(&s1_obake_0605F404))();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1ASCASL ---- */
extern void s1_ascasl_0606031C(void);
/* X1ASCASL 0x0606031C: LIB, 109 files */
LIB(X1ASCASL, 0x0606031C) void s1_ascasl_0606031C(void)
{
  int iVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  gh_ushort *puVar5;
  int iVar6;
  int iVar7;
  short *psVar8;
  gh_word *pwVar9;
  int iVar10;
  gh_word *pwVar11;
  gh_uint uVar12;
  
  s1st_set_sys_byte(-5,0x1f);
  iVar1 = 0;
  do {
    iVar6 = (int)(short)((short)iVar1 + 1);
    *(gh_undefined1 *)(iVar1 + ((u32)((u32)&s1s_ascasl_06061E0E + 0xA))) = 8;
    iVar1 = iVar6;
  } while (iVar6 < 0x40);
  iVar6 = 0;
  iVar1 = s1st_vdp1_slot_find_free();
  s1st_vdp1_slot_alloc((s16)((int)(short)iVar1),8,8,2,((u32)((u32)&s1s_ascasl_06061E0E + 0xA)),0);
  uVar12 = (gh_uint)(*(volatile u16 *)((u32)((u32)&s1s_ascasl_0606199C + 0x9C)));
  if (uVar12 != 0) {
    pwVar11 = (gh_word *)((*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061A3C))) + 0x38);
    iVar10 = (*(volatile u32 *)((u32)((u32)&s1s_ascasl_06061A3C)));
    do {
      if (*pwVar11 == 2000) {
        iVar7 = 0;
        do {
          iVar4 = *(int *)(iVar10 + iVar7 * 4);
          sVar3 = 0;
          sVar2 = (short)*(gh_undefined4 *)(iVar4 + 0xc);
          iVar4 = *(int *)(iVar4 + 0x10);
          if (0 < sVar2) {
            psVar8 = (short *)(iVar4 + 2);
            pwVar9 = (gh_word *)(iVar4 + 6);
            puVar5 = (gh_ushort *)(iVar4 + 4);
            do {
              *puVar5 = *puVar5 & 0xfff7 | 0x40;
              *pwVar9 = 0x4800;
              *psVar8 = (short)iVar1;
              sVar3 = sVar3 + 1;
              psVar8 = psVar8 + 6;
              pwVar9 = pwVar9 + 6;
              puVar5 = puVar5 + 6;
            } while (sVar3 < sVar2);
          }
          iVar7 = (int)(short)((short)iVar7 + 1);
        } while (iVar7 < 8);
      }
      pwVar11 = pwVar11 + 0x1e;
      iVar6 = (int)(short)((short)iVar6 + 1);
      iVar10 = iVar10 + 0x3c;
    } while (iVar6 < (int)uVar12);
  }
  (*(volatile u16 *)0x25F00010) = 0x8000;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL133 ---- */
extern gh_undefined4 s1_btl133_0605E2EC(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4);
/* X1BTL133 0x0605E2EC: LIB, 2 files */
LIB(X1BTL133, 0x0605E2EC) gh_undefined4 s1_btl133_0605E2EC(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x992;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BALCHR ---- */
extern gh_undefined4 s1_balchr_0605E818(int param_1);
/* X1BALCHR 0x0605E818: LIB, 2 files */
LIBSYM(X1BALCHR, 0x0605E310) extern u8 s1s_balchr_0605E310[];
LIBSYM(X1BALCHR, 0x0605E3E8) extern u8 s1s_balchr_0605E3E8[];
LIBSYM(X1BALCHR, 0x06060668) extern u8 s1s_balchr_06060668[];
LIBSYM(X1BALCHR, 0x06060F88) extern u8 s1s_balchr_06060F88[];
LIB(X1BALCHR, 0x0605E818) gh_undefined4 s1_balchr_0605E818(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,0028C018=-1,0028C024=0,060368A8=0,060369D4=0,06036914=0 --nargs 0028C00C=1,0028C048=2,0028C018=3,0028C024=1,060368A8=4,060369D4=0,06036914=2 */  /* X024 church menu is not loaded in the test state; answers -1 (cancel) */
  u32 pipe_frame[35];   /* the stack locals at Ghidra's offsets */
  gh_ushort uVar1;
  short sVar2;
  gh_bool bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  gh_ushort *puVar7;
  short *psVar8;
  gh_uint a0;
  int iVar9;
  gh_uint a1;
  gh_undefined4 uVar10;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar3 = 0;
  iVar4 = x002_flag_test(0x22e);
  x002_flag_set(0x22e);
  (*(gh_code *)0x28c00c)(1);
  (*(gh_code *)0x28c048)(0x98f,0x98f);
  iVar5 = bank_s1_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        bVar3 = 1;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  ((s32 (*)())((u32)&s1s_balchr_0605E3E8))(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    a1 = (gh_uint)*(short *)(iVar9 + iVar5 * 2 + 0x2c);
    a0 = a1 & 0xff;
    puVar7 = (gh_ushort *)x002_item_data((u8)(a0));
    uVar1 = *puVar7;
    iVar9 = x002_item_data((u8)(a0));
    if ((*(gh_byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar3) {
          iVar9 = x002_get_unit_record(param_1);
          *(gh_undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          break;
        }
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_balchr_06060F88))) + 4,(int)(*(volatile s16 *)((u32)((u32)&s1s_balchr_06060668))),0x14,0x81);
        x003_msg_arg_set((u8)(a0),2);
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_balchr_06060F88))) + 5,(int)(*(volatile s16 *)((u32)((u32)&s1s_balchr_06060668))),0x14,0x81);
        while( 1 ) {
          iVar9 = (*(gh_code *)0x28c018)(1,(u8)(*(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)),a1 & 0xff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(gh_code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_balchr_06060F88))) + 6,(int)(*(volatile s16 *)((u32)((u32)&s1s_balchr_06060668))),0x14,0x81);
            x003_windows_close_all();
            uVar10 = 0xffffffff;
            goto LAB_0605ea72;
          }
          sVar2 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar2);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          bank_s1_x008_tex_free();
          s1st_sound_cmd(0x202);
        }
        (*(gh_code *)0x28c024)(1);
        x002_give_item((int)sVar2,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(gh_undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      ((s32 (*)())((u32)&s1s_balchr_0605E310))(-(gh_uint)(uVar1 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(gh_undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  uVar10 = 0;
  s1st_sound_cmd(0x101);
  ((s32 (*)())(&s1_balchr_0605E33C))(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_balchr_06060F88))) + 3,0x5a,0x14,0x81);
LAB_0605ea72:
  if (iVar4 == 0) {
    x002_flag_clear(0x22e);
  }
  return uVar10;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BAKA ---- */
extern gh_undefined4 s1_baka_0605EE78(int param_1);
/* X1BAKA 0x0605EE78: LIB, 3 files */
LIBSYM(X1BAKA, 0x0605E970) extern u8 s1s_baka_0605E970[];
LIBSYM(X1BAKA, 0x0605EA48) extern u8 s1s_baka_0605EA48[];
LIBSYM(X1BAKA, 0x06061618) extern u8 s1s_baka_06061618[];
LIBSYM(X1BAKA, 0x06061F04) extern u8 s1s_baka_06061F04[];
LIB(X1BAKA, 0x0605EE78) gh_undefined4 s1_baka_0605EE78(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,0028C018=-1,0028C024=0,060368A8=0,060369D4=0,06036914=0 --nargs 0028C00C=1,0028C048=2,0028C018=3,0028C024=1,060368A8=4,060369D4=0,06036914=2 */  /* X024 church menu is not loaded in the test state; answers -1 (cancel) */
  u32 pipe_frame[35];   /* the stack locals at Ghidra's offsets */
  gh_ushort uVar1;
  short sVar2;
  gh_bool bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  gh_ushort *puVar7;
  short *psVar8;
  gh_uint a0;
  int iVar9;
  gh_uint a1;
  gh_undefined4 uVar10;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar3 = 0;
  iVar4 = x002_flag_test(0x22e);
  x002_flag_set(0x22e);
  (*(gh_code *)0x28c00c)(1);
  (*(gh_code *)0x28c048)(0x990,0x990);
  iVar5 = bank_s1_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        bVar3 = 1;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  ((s32 (*)())((u32)&s1s_baka_0605EA48))(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    a1 = (gh_uint)*(short *)(iVar9 + iVar5 * 2 + 0x2c);
    a0 = a1 & 0xff;
    puVar7 = (gh_ushort *)x002_item_data((u8)(a0));
    uVar1 = *puVar7;
    iVar9 = x002_item_data((u8)(a0));
    if ((*(gh_byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar3) {
          iVar9 = x002_get_unit_record(param_1);
          *(gh_undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          break;
        }
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_baka_06061F04))) + 4,(int)(*(volatile s16 *)((u32)((u32)&s1s_baka_06061618))),0x14,0x81);
        x003_msg_arg_set((u8)(a0),2);
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_baka_06061F04))) + 5,(int)(*(volatile s16 *)((u32)((u32)&s1s_baka_06061618))),0x14,0x81);
        while( 1 ) {
          iVar9 = (*(gh_code *)0x28c018)(1,(u8)(*(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)),a1 & 0xff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(gh_code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_baka_06061F04))) + 6,(int)(*(volatile s16 *)((u32)((u32)&s1s_baka_06061618))),0x14,0x81);
            x003_windows_close_all();
            uVar10 = 0xffffffff;
            goto LAB_0605f0d2;
          }
          sVar2 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar2);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          bank_s1_x008_tex_free();
          s1st_sound_cmd(0x202);
        }
        (*(gh_code *)0x28c024)(1);
        x002_give_item((int)sVar2,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(gh_undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      ((s32 (*)())((u32)&s1s_baka_0605E970))(-(gh_uint)(uVar1 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(gh_undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  uVar10 = 0;
  s1st_sound_cmd(0x101);
  ((s32 (*)())(&s1_baka_0605E99C))(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)((u32)((u32)&s1s_baka_06061F04))) + 3,0x5a,0x14,0x81);
LAB_0605f0d2:
  if (iVar4 == 0) {
    x002_flag_clear(0x22e);
  }
  return uVar10;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1SAMPLE ---- */
extern void s1_sample_06060184(int param_1,int param_2);
/* X1SAMPLE 0x06060184: LIB, 2 files */
LIBSYM(X1SAMPLE, 0x06060078) extern u8 s1s_sample_06060078[];
LIBSYM(X1SAMPLE, 0x06060140) extern u8 s1s_sample_06060140[];
LIBSYM(X1SAMPLE, 0x06060168) extern u8 s1s_sample_06060168[];
LIBSYM(X1SAMPLE, 0x06062E70) extern u8 s1s_sample_06062E70[];
LIB(X1SAMPLE, 0x06060184) void s1_sample_06060184(int param_1,int param_2)
{
  /* funcdiff: --stub 060111C0=0,06014090=0,06070000=0,060700E4=0 --nargs 060111C0=1,06014090=0,06070000=1,060700E4=2 --per-frame 060214AC=0000/0000/0001 --steps 2000000 */  /* the sample screen waits for a pad press and shows for up to 1800 frames; with the frame and fade waits and the speech calls answered and the pad register fed a release then a press, the grid runs to the return instead of stopping both versions at different places; the calls' arguments are compared */
  int a0;
  int iVar1;
  
  a0 = s1st_vdp1_slot_find_free();
  iVar1 = s1st_vdp1_slot_alloc(a0,0x120,0x60,1,0,0x40);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  if (param_1 < 0) {
    param_1 = 0;
  }
  if (3 < param_1) {
    param_1 = 3;
  }
  if (iVar1 == 0) {
    s1st_debug_print(((u32)((u32)&s1s_sample_06060168)),10,0xb);
  }
  else {
    bank_s1_file_load_part_wait(0x13e,iVar1,param_1 * 0x18800, 0x18800);
  }
  s1st_fade_wait();
  ((s32 (*)())((u32)&s1s_sample_06060078))(((u32)((u32)&s1s_sample_06062E70)),0,0,0xe0,0xe0,iVar1,0);
  s1st_task_add(((u32)((u32)&s1s_sample_06060140)),0x100);
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  s1st_wait_frames(1);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  if (param_2 != -1) {
    while ((*(volatile u16 *)0x060214AC) != 0) {
      s1st_wait_frames(1);
    }
    (*(volatile u16 *)0x060214AC) = 0;
    while ((*(volatile u16 *)0x060214AC) == 0) {
      s1st_wait_frames(1);
    }
    (*(volatile u32 *)0x06023B04) = param_2;
    x022_say(-1,0x80);
    x022_wait(10);
  }
  iVar1 = 0;
  do {
    if ((*(volatile u16 *)0x060214AC) != 0) break;
    s1st_wait_frames(1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x708);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&s1s_sample_06060140)));
  ((s32 (*)())FN1ST(0x060139F8))(a0);
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1BTL112 ---- */
extern void s1_btl112_0605FB30(void);
/* X1BTL112 0x0605FB30: LIB, 2 files */
LIBSYM(X1BTL112, 0x06060890) extern u8 s1s_btl112_06060890[];
LIBSYM(X1BTL112, 0x06060910) extern u8 s1s_btl112_06060910[];
LIBSYM(X1BTL112, 0x06060C50) extern u8 s1s_btl112_06060C50[];
LIBSYM(X1BTL112, 0x06060DA4) extern u8 s1s_btl112_06060DA4[];
LIBSYM(X1BTL112, 0x06060E28) extern u8 s1s_btl112_06060E28[];
LIBSYM(X1BTL112, 0x060610E4) extern u8 s1s_btl112_060610E4[];
LIBSYM(X1BTL112, 0x06062E44) extern u8 s1s_btl112_06062E44[];
LIBSYM(X1BTL112, 0x06062EF8) extern u8 s1s_btl112_06062EF8[];
LIBSYM(X1BTL112, 0x060637D4) extern u8 s1s_btl112_060637D4[];
LIBSYM(X1BTL112, 0x060638DC) extern u8 s1s_btl112_060638DC[];
LIBSYM(X1BTL112, 0x060638E4) extern u8 s1s_btl112_060638E4[];
LIBSYM(X1BTL112, 0x06063964) extern u8 s1s_btl112_06063964[];
LIBSYM(X1BTL112, 0x06063A6C) extern u8 s1s_btl112_06063A6C[];
LIBSYM(X1BTL112, 0x06063A74) extern u8 s1s_btl112_06063A74[];
LIBSYM(X1BTL112, 0x06063A78) extern u8 s1s_btl112_06063A78[];
LIBSYM(X1BTL112, 0x06063A7C) extern u8 s1s_btl112_06063A7C[];
LIBSYM(X1BTL112, 0x06063A84) extern u8 s1s_btl112_06063A84[];
LIBSYM(X1BTL112, 0x06063A94) extern u8 s1s_btl112_06063A94[];
LIB(X1BTL112, 0x0605FB30) void s1_btl112_0605FB30(void)
{
  int iVar1;
  gh_undefined2 uVar2;
  gh_word *pwVar3;
  short *psVar4;
  gh_ushort *puVar5;
  gh_undefined2 *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  (*(char *volatile *)((u32)((u32)&s1s_btl112_06063A7C))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s1s_btl112_06063A7C))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s1s_btl112_06063A7C))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s1s_btl112_06063A74))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl112_060638DC))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s1s_btl112_06063A74))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s1s_btl112_060638DC))) = (*(volatile s16 *)0x060A0008);
  }
  iVar7 = 0;
  ((s32 (*)())((u32)&s1s_btl112_06060890))();
  ((s32 (*)())((u32)&s1s_btl112_06060910))(((u32)((u32)&s1s_btl112_06062E44)));
  pwVar3 = (gh_word *)((u32)((u32)&s1s_btl112_06063A6C));
  do {
    *pwVar3 = 0x4210;
    iVar7 = iVar7 + 1;
    pwVar3 = pwVar3 + 1;
  } while (iVar7 < 4);
  iVar8 = 0;
  iVar7 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s1s_btl112_06063A78))) = s1st_vdp1_slot_alloc((s16)((int)(short)iVar7),8,8,2,((u32)((u32)&s1s_btl112_06063A6C)),0);
  pwVar3 = (gh_word *)((u32)((u32)&s1s_btl112_060638E4));
  do {
    *pwVar3 = 0x8000;
    iVar8 = iVar8 + 1;
    pwVar3 = pwVar3 + 1;
  } while (iVar8 < 0x40);
  iVar7 = s1st_vdp1_slot_find_free();
  s1st_vdp1_slot_alloc((s16)((int)(short)iVar7),8,8,1,((u32)((u32)&s1s_btl112_060638E4)),0);
  iVar8 = x002_flag_test(0x38c);
  if (iVar8 == 1) {
    x002_flag_set(0x280);
    ((s32 (*)())((u32)&s1s_btl112_06060E28))(((u32)((u32)&s1s_btl112_06062EF8)));
    iVar7 = x002_flag_test(0x42f);
    if (iVar7 == 1) {
      iVar7 = x002_flag_set(0x281);
    }
  }
  else {
    iVar10 = 0;
    iVar8 = 0x29;
    do {
      iVar9 = 6;
      puVar6 = (gh_undefined2 *)(iVar10 * 6 + ((u32)((u32)&s1s_btl112_06063A94)));
      do {
        puVar6[1] = (short)iVar9;
        puVar6[2] = (short)iVar8;
        uVar2 = ((s32 (*)())((u32)&s1s_btl112_06060DA4))((s16)((int)(short)iVar9),(s16)((int)(short)iVar8));
        *puVar6 = uVar2;
        puVar6 = puVar6 + 3;
        iVar9 = iVar9 + 1;
        iVar10 = iVar10 + 1;
      } while (iVar9 < 0xd);
      iVar8 = iVar8 + 1;
    } while (iVar8 < 0x2f);
    *(gh_undefined2 *)(iVar10 * 6 + ((u32)((u32)&s1s_btl112_06063A94))) = 0xffff;
    iVar10 = 0;
    iVar8 = 0x29;
    do {
      iVar9 = 6;
      puVar5 = (gh_ushort *)(iVar10 * 6 + ((u32)((u32)&s1s_btl112_060637D4)));
      do {
        puVar5[1] = (gh_ushort)iVar9;
        puVar5[2] = (gh_ushort)iVar8;
        iVar1 = iVar9 * 2;
        iVar10 = iVar10 + 1;
        iVar9 = iVar9 + 1;
        *puVar5 = (gh_ushort)*(gh_byte *)((0x3f - iVar8) * 0x80 + iVar1 + 0x60b6001);
        puVar5 = puVar5 + 3;
      } while (iVar9 < 0xd);
      iVar8 = iVar8 + 1;
    } while (iVar8 < 0x2f);
    *(gh_undefined2 *)(iVar10 * 6 + ((u32)((u32)&s1s_btl112_060637D4))) = 0xffff;
    iVar8 = x002_flag_test(0x280);
    iVar10 = 0;
    if (iVar8 == 0) {
      iVar8 = 0x29;
      do {
        iVar9 = 6;
        psVar4 = (short *)(iVar10 * 6 + ((u32)((u32)&s1s_btl112_06063964)));
        do {
          psVar4[1] = (short)iVar9;
          psVar4[2] = (short)iVar8;
          *psVar4 = (short)iVar7;
          psVar4 = psVar4 + 3;
          iVar9 = iVar9 + 1;
          iVar10 = iVar10 + 1;
        } while (iVar9 < 0xd);
        iVar8 = iVar8 + 1;
      } while (iVar8 < 0x2f);
      *(gh_undefined2 *)(iVar10 * 6 + ((u32)((u32)&s1s_btl112_06063964))) = 0xffff;
      ((s32 (*)())((u32)&s1s_btl112_06060E28))(((u32)((u32)&s1s_btl112_06063964)));
      iVar7 = ((s32 (*)())((u32)&s1s_btl112_060610E4))(0,6,0x29,0xc,0x2e);
    }
    else {
      ((s32 (*)())((u32)&s1s_btl112_06060C50))(99,20000,20000);
      iVar7 = ((s32 (*)())((u32)&s1s_btl112_06060C50))(0x62,20000,20000);
    }
    (*(volatile u16 *)((u32)((u32)&s1s_btl112_06063A84 + 0x2))) = 0x10;
    (*(volatile u16 *)((u32)((u32)&s1s_btl112_06063A84 + 0x4))) = 0x2e;
    (*(volatile u16 *)((u32)((u32)&s1s_btl112_06063A84))) = 0xff;
    (*(volatile u16 *)((u32)((u32)&s1s_btl112_06063A84 + 0x6))) = 0xffff;
  }
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1OP102 ---- */
extern void s1_op102_0605E074(int param_1);
/* X1OP102 0x0605E074: LIB, 2 files */
LIB(X1OP102, 0x0605E074) void s1_op102_0605E074(int param_1)
{
  /* funcdiff: --args 0x002D0000,0,0,0 */  /* the callback the port's file loader (02431248) calls with the address it loaded the sprite sheet to; the grid's junk sheet pointers make X005 turn words of the scene file's own gh_code into pointers in place */
  x005_sprite_register_sheet(param_1);
  asm volatile("");
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1BOCHI ---- */
extern int s1_bochi_06060034(short *param_1);
/* X1BOCHI 0x06060034: LIB, 10 files */
LIB(X1BOCHI, 0x06060034) int s1_bochi_06060034(short *param_1)
{
  /* funcdiff: --set 06030c50=00200005003f0041003f003ffffdfffb003d01010010003c00000001003f7ffe0003003effff00000000,060b4400=00200005003f0041003f003ffffdfffb003d01010010003c00000001003f7ffe0003003effff00000000 */  /* the grid's record pointer reads junk coordinates that write into the scene file's own gh_code; a short valid record list (value, x, y shorts, ffff ends) instead */
  gh_undefined1 uVar1;
  gh_uint uVar2;
  gh_undefined1 *puVar3;
  gh_uint uVar4;
  int iVar5;
  int iVar6;
  volatile gh_ushort *puVar7;
  gh_uint uVar8;
  short *psVar9;
  int iVar10;
  short *psVar11;
  int iVar12;
  int iVar13;
  
  if ((*(*(s8 *volatile *)((u32)((u32)&s1s_bochi_06061290))) & 2) == 0) {
    iVar6 = 0;
  }
  else {
    iVar13 = 0;
    psVar11 = param_1 + 1;
    psVar9 = param_1 + 2;
    do {
      uVar2 = (gh_uint)*param_1;
      if (uVar2 == 0xffffffff) {
        return -1;
      }
      puVar7 = (volatile gh_ushort *)(((0x3f - *psVar9) * 0x40 + (int)*psVar11) * 2 + 0x60b6000);
      *puVar7 = (gh_ushort)(((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1 & 0xffffU) << 8) |
                *puVar7 & 0xff;
      uVar1 = (gh_undefined1)((int)*param_1 + (gh_uint)(((int)*param_1 & 0x80000000U) != 0) >> 1);
      iVar6 = 0;
      puVar3 = (gh_undefined1 *)(((0x3f - *psVar9) * 0x40 + (int)*psVar11) * 4 + 0x60b2000);
      do {
        *puVar3 = uVar1;
        iVar6 = iVar6 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar6 < 4);
      iVar12 = (*(volatile u32 *)0x00292010) + 0xb600;
      iVar6 = -(int)*psVar9;
      uVar8 = iVar6 + 0x3f;
      uVar2 = uVar8;
      if ((int)uVar8 < 0) {
        uVar2 = iVar6 + 0x42;
      }
      iVar10 = (int)*psVar11;
      if (iVar10 < 0) {
        iVar10 = iVar10 + 3;
      }
      uVar4 = uVar8;
      if ((int)uVar8 < 0) {
        uVar4 = iVar6 + 0x42;
      }
      iVar6 = (uVar8 - (uVar4 & 0xfffffffc)) * 4 + (int)(*psVar11 % 4);
      iVar5 = iVar6;
      if (iVar6 < 0) {
        iVar5 = iVar6 + 3;
      }
      iVar6 = (((int)uVar2 >> 2) * 0x10 + (iVar10 >> 2)) * 0x19 + (iVar5 >> 2) + iVar6;
      *(gh_undefined1 *)(iVar12 + iVar6) = uVar1;
      iVar12 = iVar6 + iVar12;
      *(gh_undefined1 *)(iVar12 + 1) = uVar1;
      *(gh_undefined1 *)(iVar12 + 6) = uVar1;
      *(gh_undefined1 *)(iVar12 + 5) = uVar1;
      psVar11 = psVar11 + 3;
      psVar9 = psVar9 + 3;
      iVar13 = iVar13 + 1;
      param_1 = param_1 + 3;
    } while (iVar13 < 0x1000);
  }
  return iVar6;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1BTL114 ---- */
extern void s1_btl114_06061B68(int *param_1,int param_2);
/* X1BTL114 0x06061B68: LIB, 4 files */
LIB(X1BTL114, 0x06061B68) void s1_btl114_06061B68(int *param_1,int param_2)
{
  /* funcdiff: --set 060b4400=060e000000000000000000000000000000000000060e800000000000000000000000000800000008 */  /* the grid's pointer argument reads junk map sizes and the fill loop runs to the step limit; a valid structure instead (buffer pointers to scratch, an 8 by 8 map) */
  int iVar1;
  int a1;
  gh_code *pcVar3;
  int iVar4;
  int uVar5;
  int iVar6;
  
  uVar5 = param_1[8];
  iVar6 = param_1[9];
  if (param_2 == 0) {
    for (iVar4 = 0; iVar4 < (uVar5 * iVar6); iVar4 = iVar4 + 1) {
      iVar1 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar4 * 4) = ((gh_ushort)iVar1 & 0x3ff) - 2000;
      *(gh_undefined2 *)(*param_1 + iVar4 * 4 + 2) = 0;
    }
    iVar4 = 0;
    if (0 < (uVar5 * iVar6)) {
      do {
          iVar1 = iVar4 * 4;
        iVar4 = iVar4 + 1;
        *(gh_word *)(param_1[5] + iVar1) = 0xfa;
        *(gh_word *)(param_1[5] + iVar1 + 2) = 0x17c;
      } while (iVar4 < (uVar5 * iVar6));
    }
  }
  else {
    pcVar3 = (gh_code *)0x6020e14;
    iVar6 = s1st___sdivsi3(0x1400,uVar5 * iVar6);
    iVar4 = (*pcVar3)(param_2,iVar6);
    iVar1 = 0;
    if (param_2 == iVar4 * iVar6) {
      do {
        iVar6 = s1st_rand16();
        a1 = uVar5 / 4;
        iVar4 = s1st___sdivsi3(iVar6,a1);
        iVar6 = iVar6 - iVar4 * a1;
        iVar4 = s1st_rand16();
        iVar1 = iVar1 + 1;
        *(gh_ushort *)
         ((iVar6 + uVar5 / 2 + (uVar5 / 4 + iVar6) * uVar5) * 4 + *param_1 + 2) =
             ((gh_ushort)iVar4 & 0x1f) * 0x80 - 0x7c0;
      } while (iVar1 < 1);
    }
  }
  return;
}

/* ---- 10 Nov 2026, by hand: sc_view_rect_task (lib_town3.c) as 8 of S1's rooms (X1OP103, X1S_RM01-04, X1S_RM22, X1S_RM23, X1S_SHOP) have it ---- */
/* Their rectangle is x0, z0, x1, z1, where S3's (and the disc's other rooms') is x0, x1, z0, z1: lib_town3.c's
 * block, whose copy this is by its instructions, would bind its sc_view_rect at three addresses there and stays
 * original, as this one does in the other rooms; each copy links to the block that binds its names once */
LIBSYM(X1S_SHOP, 0x0605EEF0) extern void sc_view_set(s32 on, s32 a, s32 b, s32 c, s32 d);
LIBSYM(X1S_SHOP, 0x06060564) extern s16 s1s_view_rect_xz[4];     /* x0, z0, x1, z1 */
LIB(X1S_SHOP, 0x0605E3B4) void s1_view_rect_task_xz(void)
{
    x006_map_set_visible_rect(1, s1s_view_rect_xz[0], s1s_view_rect_xz[1], s1s_view_rect_xz[2], s1s_view_rect_xz[3]);
    sc_view_set(1, s1s_view_rect_xz[0], s1s_view_rect_xz[1], s1s_view_rect_xz[2], s1s_view_rect_xz[3]);
}

#pragma GCC diagnostic pop   /* scene_pipe.py adds its blocks above this line */
